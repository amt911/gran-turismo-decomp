"""Run ESBMC on a harness and read the verdict (spec § Bounds and verdicts; docs/FINDINGS.md, formal equivalence).

One verdict is up to five runs of the model checker, each with its own `timeout`:
1. the proof run: unwinding assertions off, the call bound an assumption. SUCCESSFUL -> PROVEN (bounded so far);
   FAILED -> DIFFERENT (every assertion left is an equality the gate also checks);
2. for DIFFERENT with `explain`, a bisection over the numbered checks names the failed equality (a counterexample
   trace over 32 MiB arrays takes longer than the proof, and so does a multi-property run);
3. for PROVEN, two twins that must FAIL, or the proof was vacuous (pruned paths prove anything) -> UNKNOWN:
   `-DEQUIV_REACH` (an assertion at the end of both runs) and `-DEQUIV_SABOTAGE` (s0 flipped on the decompiled side);
When the end is not reachable (every path pruned by the unwind bound: a loop with more trips), the loops the REACH run
cut are unwound one pass further, then to LOOP_FACTOR times the bound if cut again, and only those the end needs keep
it (a helper's fixed 8-trip loop needs 9 passes; a data loop raised with it made the solver run out of time and
memory); when that does not reach the end, the whole procedure is tried again with more unwinding and more modelled
calls (ESCALATION). The verdict reports the unwind it holds for, and the loops unwound past it.
   and, when the program does float arithmetic, `--nan-check -DEQUIV_NAN_HAZARD` (a NaN reaching a float operation: the
   model's NaN payload for an operation is not the hardware's, so a proof that did not see one is not sound -> UNKNOWN);
4. for PROVEN, the complete run: unwinding assertions on and the call bound asserted (`-DEQUIV_COMPLETE`); when it
   passes too, the proof holds for every loop trip count and call count, not only up to the bound.
"""
from __future__ import annotations

import os
import re
import resource
import shutil
import signal
import subprocess
import tempfile
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Literal

TABLE_ASSERTION = "equiv: jump table"  # tools.equiv.extract: the original's table lookup left the tables it knows
TABLE_UNKNOWN = ("the original's jump table index may leave the table (an assertion or a throw that never returns "
                 "in practice would end the function first); not shown to be a difference, and not proven equal")
TRACE_LIMIT = 64 * 1024
UNREACHABLE = "the end of both runs is not reachable (a loop past the unwind bound, or more calls than the oracle models)"
# (unwind, calls the oracle models) tried in turn while the end is unreachable: a loop past the unwind bound, or more
# calls than the oracle models, prunes every path; both cost time, so they grow only when needed.
ESCALATION = ((1, 16), (4, 16), (4, 64), (16, 64))
# A loop the unwind bound cut, as ESBMC reports it (on stderr, also under --result-only).
LOOP_CUT = re.compile(r"^Not unwinding loop (\d+) iteration", re.MULTILINE)
LOOP_FACTOR = 4  # a loop still cut one pass past the bound is unwound to this many times the bound
LOOP_ROUNDS = 6  # raising a loop can reach another one that cuts the end (a destructor's after its constructor's)
# --fp2bv: floats as bit vectors. The SMT float theory has one NaN and leaves its bits free per evaluation, so two
# copies of one NaN (a callee's $f0 in both runs, a register saved to memory and restored) cast to different words and
# a pass-through came out DIFFERENT (docs/FINDINGS.md, "free NaN bits"). As bit vectors a NaN keeps its bits through
# every copy, bit_cast, negation and fabs, exactly as the hardware.
FLAGS = ("--std", "c++20", "--no-bounds-check", "--no-pointer-check", "--no-div-by-zero-check", "--no-align-check",
         "--fp2bv")
NAN_HAZARD = ("a NaN can reach a float operation, and the payload it returns (the hardware's: the first NaN "
              "operand, quieted) is not modelled: equal in the model, not proven equal")
TRUNCATED = "[... counterexample truncated ...]\n"


@dataclass
class Verdict:
    verdict: Literal["PROVEN", "DIFFERENT", "UNKNOWN"]
    complete: bool = False
    unwind: int = 0
    seconds: float = 0.0
    reason: str = ""
    counterexample: str = ""
    calls: int = 0  # the calls the oracle modelled: a bounded proof holds for at most that many
    unwindset: str = ""  # loops unwound past `unwind` (ESBMC --unwindset), the only ones the end needed
    digest: str = ""  # sha256 of what was proved (tools.equiv.__main__): a verdict is tied to its sources
    resumed: bool = False  # read back from an earlier run (--resume), not run now


def _violated(text: str) -> str:
    """The message of the violated assertion ("equiv: v0"), or its text when it has none."""
    start = text.rfind("Violated property:")
    if start < 0:
        return ""
    block = text[start:].split("\n\n", 1)[0]
    message = re.search(r'"(equiv: [^"]*)"', block)
    if message:
        return message.group(1)
    assertion = re.search(r"^\s*(assertion .*)$", block, re.MULTILINE)
    return assertion.group(1).strip() if assertion else block.strip()


def _truncate(text: str, header: str = "") -> str:
    """`header` + `text` in at most TRACE_LIMIT bytes, keeping the end (the violated property comes after the trace)."""
    data = text.encode()
    room = TRACE_LIMIT - len(header.encode())
    if len(data) <= room:
        return header + text
    keep = room - len(TRUNCATED.encode())
    return header + TRUNCATED + data[-keep:].decode(errors="ignore")


def parse_output(text: str, returncode: int, unwinding_ok: bool) -> Verdict:
    """The verdict of one run; `unwinding_ok`: the run had unwinding assertions on."""
    if "VERIFICATION SUCCESSFUL" in text:
        return Verdict("PROVEN", complete=unwinding_ok)
    if "VERIFICATION FAILED" in text:
        return Verdict("DIFFERENT", reason=_violated(text), counterexample=_truncate(text))
    errors = [line.strip() for line in text.splitlines()
              if re.search(r":\d+:\d+: error:", line) or line.startswith("ERROR") or line.endswith(" ERROR")]
    if errors:
        return Verdict("UNKNOWN", reason="; ".join(errors[:5]))
    tail = " | ".join(line.strip() for line in text.strip().splitlines()[-3:])
    return Verdict("UNKNOWN", reason=f"no verdict (exit {returncode}): {tail}")


WALL_FACTOR = 6  # the clock bound of a run, in timeouts: a safety for a run stopped for good, never the verdict's


def _children_cpu() -> float:
    usage = resource.getrusage(resource.RUSAGE_CHILDREN)
    return usage.ru_utime + usage.ru_stime


def _limit_cpu(seconds: int) -> None:
    """In the child: SIGXCPU after `seconds` of CPU, SIGKILL 5 s later; no core file (ESBMC's would be gigabytes)."""
    resource.setrlimit(resource.RLIMIT_CPU, (seconds, seconds + 5))
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))


def _run(command: list[str], timeout: int) -> tuple[str, int, bool]:
    """(output, exit code, timed out). The timeout is CPU time, so a run that waits (stopped while a verdict's routes
    hold the CPU, or starved under SCHED_IDLE) is not cut short and the verdict does not depend on the machine's load.
    Its own session, so the clock bound (WALL_FACTOR timeouts) kills every process it started."""
    before = _children_cpu()
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                               errors="replace", start_new_session=True, preexec_fn=lambda: _limit_cpu(timeout))
    try:
        output, _ = process.communicate(timeout=timeout * WALL_FACTOR)
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)
        output, _ = process.communicate()
        return output, process.returncode, True
    except BaseException:  # Ctrl-C or SIGTERM of tools.equiv: the run's own session would outlive it
        os.killpg(process.pid, signal.SIGKILL)
        process.wait()
        raise
    # SIGXCPU is the soft limit; SIGKILL is the hard one only when the CPU was spent (otherwise: the OOM killer).
    spent = _children_cpu() - before
    return output, process.returncode, process.returncode == -signal.SIGXCPU or \
        (process.returncode == -signal.SIGKILL and spent >= timeout)


def _cut_loops(output: str) -> list[int]:
    """The loops a run cut at their unwind bound, each once, in the order ESBMC reached them."""
    return list(dict.fromkeys(int(loop) for loop in LOOP_CUT.findall(output)))


def _bisect(program: str, run) -> str:
    """The failed equality: halve the range of numbered checks (EQUIV_CHECK ids) still able to fail. A failing run
    is fast (the solver finds a model); a passing one costs about a proof."""
    messages: dict[int, str] = {}
    for number, message in re.findall(r'EQUIV_CHECK\((\d+), .*"(equiv: [^"]*)"\);', program):
        messages.setdefault(int(number), re.sub(r"^(equiv: vfpu(?: control)?) \d+$", r"\1", message))
    if not messages:
        return ""
    low, high = 0, max(messages) + 1
    while high - low > 1:
        middle = (low + high) // 2
        output, code, timed_out = run(f"-DEQUIV_ONLY_LO={low}", f"-DEQUIV_ONLY_HI={middle}")
        result = parse_output(output, code, False).verdict
        if timed_out or result == "UNKNOWN":
            return f"one of: {', '.join(messages[n] for n in range(low, high) if n in messages)}"
        if result == "DIFFERENT":
            high = middle
        else:
            low = middle
    return messages.get(low, "")


def check(program: str, include_dirs: list[Path], tool: Path, unwind: int = 8, timeout: int = 300,
          workdir: Path | None = None, slice_name: str | None = "gt-heavy.slice",
          defines: list[str] | None = None, explain: bool = False, complete: bool = True,
          float_operations: bool = True) -> Verdict:
    """Verdict for a complete harness program (decompiled source, extracted original, tools.equiv.harness text).
    `float_operations`: the program may compute with floats (a PROVEN then needs the NaN hazard run; a program that
    only moves them does not reach a float operation, and the run would only repeat the proof)."""
    started = time.monotonic()

    bound, max_calls = unwind, ESCALATION[0][1]
    raised: dict[int, int] = {}  # loop id -> its unwind, past the bound
    cut: list[int] = []  # the loops the last REACH run that missed the end cut

    def unwindset() -> str:
        return ",".join(f"{loop}:{times}" for loop, times in sorted(raised.items()))

    def done(verdict: Verdict) -> Verdict:
        verdict.unwind = bound
        verdict.unwindset = unwindset()
        verdict.calls = max_calls
        verdict.seconds = round(time.monotonic() - started, 1)
        return verdict

    if not Path(tool).exists():
        return done(Verdict("UNKNOWN", reason=f"model checker not found: {tool} (tools/setup.sh --with-equiv)"))
    if not os.access(tool, os.X_OK):
        return done(Verdict("UNKNOWN", reason=f"model checker not executable: {tool}"))
    directory = Path(workdir) if workdir else Path(tempfile.mkdtemp(prefix="equiv-"))
    source = directory / "harness.cpp"
    source.write_text(program)
    includes = [flag for path in include_dirs for flag in ("-I", str(path))]

    def run(*extra: str, unwinding: bool = False) -> tuple[str, int, bool]:
        # ESBMC asserts unwinding by default (it has no --unwinding-assertions option): only the off switch exists.
        command = [str(tool), str(source), *FLAGS, *includes, *(defines or []), f"-DEQUIV_MAX_CALLS={max_calls}",
                   "--unwind", str(bound), *(["--unwindset", unwindset()] if raised else []),
                   *([] if unwinding else ["--no-unwinding-assertions"]), *extra, "--result-only"]
        if slice_name and shutil.which("systemd-run"):
            command = ["systemd-run", "--user", "--scope", "--quiet", f"--slice={slice_name}", "--", *command]
        return _run(command, timeout)

    def attempt() -> Verdict:
        output, code, timed_out = run()
        if timed_out:
            return Verdict("UNKNOWN", reason=f"timeout after {timeout} s")
        verdict = parse_output(output, code, False)
        if verdict.verdict == "DIFFERENT" and TABLE_ASSERTION in program:
            # told apart by a twin that prunes the out-of-table lookups: if it proves equal, the difference is only
            # that index leaving the table (a path the original takes when a call that never returns does return)
            output, code, timed_out = run("-DEQUIV_NO_TABLE_FAIL")
            twin = Verdict("UNKNOWN") if timed_out else parse_output(output, code, False)
            if twin.verdict != "DIFFERENT":
                return Verdict("UNKNOWN", reason=TABLE_UNKNOWN if twin.verdict == "PROVEN" else
                               f"{TABLE_UNKNOWN}; the twin run without it gave no verdict")
        if verdict.verdict == "DIFFERENT":
            if explain:
                verdict.reason = _bisect(program, run)
            verdict.counterexample = (f"(harness: {source}; python -m tools.equiv ADDRESS --why names the failed "
                                      "equality, by bisection over the numbered checks)")
        elif verdict.verdict == "PROVEN":
            for define, what in (("-DEQUIV_REACH", UNREACHABLE), ("-DEQUIV_SABOTAGE", "the s0 sabotage is not caught")):
                output, code, timed_out = run(define)
                if timed_out:
                    return Verdict("UNKNOWN", reason=f"check {define} timed out after {timeout} s")
                if parse_output(output, code, False).verdict != "DIFFERENT":
                    if define == "-DEQUIV_REACH":
                        cut[:] = _cut_loops(output)
                    return Verdict("UNKNOWN", reason=f"vacuous proof: {what}")
            if float_operations:
                output, code, timed_out = run("-DEQUIV_NAN_HAZARD", "--nan-check")
                if timed_out:
                    return Verdict("UNKNOWN", reason=f"NaN hazard check timed out after {timeout} s")
                hazard = parse_output(output, code, False).verdict
                if hazard != "PROVEN":
                    return Verdict("UNKNOWN", reason=NAN_HAZARD if hazard == "DIFFERENT"
                                   else f"NaN hazard check: {parse_output(output, code, False).reason}")
            if complete:  # skipped in a big batch: a bounded proof already counts as verified
                output, code, timed_out = run("-DEQUIV_COMPLETE", unwinding=True)
                verdict.complete = not timed_out and parse_output(output, code, True).verdict == "PROVEN"
        return verdict

    def reach() -> bool:
        """The end is reachable (a REACH run that gave no answer counts as not); `cut` gets the loops that pruned it."""
        output, code, timed_out = run("-DEQUIV_REACH")
        if not timed_out and parse_output(output, code, False).verdict == "DIFFERENT":
            return True
        cut[:] = [] if timed_out else _cut_loops(output)
        return False

    def raise_cut_loops() -> bool:
        """Unwind past the bound only the loops that keep the end unreachable: the cut ones until the end is reached,
        then each one the end does not need back to the bound. REACH runs only, which find a path and are fast. A cut
        loop gets one pass more first: a data loop raised to 4 times the bound with the rest can exhaust the memory
        on its own (08C30DAC's REACH run: 5 GB in 114 s)."""
        for _ in range(LOOP_ROUNDS):
            first = [loop for loop in cut if loop not in raised]
            again = [loop for loop in cut if raised.get(loop) == bound + 1]
            if first:
                raised.update((loop, bound + 1) for loop in first)
            elif again:
                raised.update((loop, bound * LOOP_FACTOR) for loop in again)
            else:
                break
            if reach():
                for loop in sorted(raised):
                    times = raised.pop(loop)
                    if not reach():
                        raised[loop] = times
                return True
        raised.clear()
        return False

    # A loop past the unwind bound or more calls than the oracle models leaves no path to the end: retry with more.
    tried = []
    for factor, calls in ESCALATION:
        bound, max_calls = unwind * factor, calls
        raised.clear()
        tried.append(f"{bound}/{calls}")
        verdict = attempt()
        if verdict.reason == f"vacuous proof: {UNREACHABLE}" and raise_cut_loops():
            tried.append(f"{bound}/{calls} with loops {unwindset()}")
            verdict = attempt()
        if verdict.reason != f"vacuous proof: {UNREACHABLE}":
            break
    if len(tried) > 1 and verdict.reason == f"vacuous proof: {UNREACHABLE}":
        verdict.reason += f" with unwind/calls {', '.join(tried)}"
    return done(verdict)
