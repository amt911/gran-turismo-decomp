"""Run ESBMC on a harness and read the verdict (spec § Bounds and verdicts; docs/FINDINGS.md, formal equivalence).

One verdict is up to five runs of the model checker, each with its own `timeout`:
1. the proof run: unwinding assertions off, the call bound an assumption. SUCCESSFUL -> PROVEN (bounded so far);
   FAILED -> DIFFERENT (every assertion left is an equality the gate also checks);
2. for DIFFERENT with `explain`, a bisection over the numbered checks names the failed equality (a counterexample
   trace over 32 MiB arrays takes longer than the proof, and so does a multi-property run);
3. for PROVEN, two twins that must FAIL, or the proof was vacuous (pruned paths prove anything) -> UNKNOWN:
   `-DEQUIV_REACH` (an assertion at the end of both runs) and `-DEQUIV_SABOTAGE` (s0 flipped on the decompiled side);
When the end is not reachable (every path pruned by the unwind bound: a loop with more trips), the whole procedure is
tried again with more unwinding and more modelled calls (ESCALATION); the verdict reports the unwind it holds for.
4. for PROVEN, the complete run: unwinding assertions on and the call bound asserted (`-DEQUIV_COMPLETE`); when it
   passes too, the proof holds for every loop trip count and call count, not only up to the bound.
When the proof run runs out of memory after symbolic execution (the solver's formula is too big), the numbered checks are
proved apart instead (`split`): ranges of checks, halved while they still run out of memory. Each part is the same
program, assumptions and bound; the checks of the other parts are left out, neither asserted nor assumed, so each part
proves its checks on every path the whole run covers, and the parts together prove at least what the whole run would:
PROVEN when every part is, DIFFERENT when one fails. The twins run too: the end reached with no check
on, the s0 sabotage caught by one part. A split proof stays bounded (no complete run).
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

TRACE_LIMIT = 64 * 1024
UNREACHABLE = "the end of both runs is not reachable (a loop past the unwind bound, or more calls than the oracle models)"
# (unwind, calls the oracle models) tried in turn while the end is unreachable: a loop past the unwind bound, or more
# calls than the oracle models, prunes every path; both cost time, so they grow only when needed.
ESCALATION = ((1, 16), (4, 16), (4, 64), (16, 64))
FLAGS = ("--std", "c++20", "--no-bounds-check", "--no-pointer-check", "--no-div-by-zero-check", "--no-align-check")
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
    digest: str = ""  # sha256 of what was proved (tools.equiv.__main__): a verdict is tied to its sources
    resumed: bool = False  # read back from an earlier run (--resume), not run now
    parts: int = 0  # > 0: the checks were proved apart, in this many parts (the whole run ran out of memory)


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


# Symbolic execution is over once ESBMC counts the verification conditions: a run killed after this line ran out of
# memory in the solver, where fewer assertions make a smaller formula; one killed before it would run out in every part.
SOLVER_PHASE = re.compile(r"^Generated \d+ VCC", re.MULTILINE)


def _check_messages(program: str) -> dict[int, str]:
    """The numbered checks (EQUIV_CHECK ids) of a harness and the equality each one names."""
    messages: dict[int, str] = {}
    for number, message in re.findall(r'EQUIV_CHECK\((\d+), .*"(equiv: [^"]*)"\);', program):
        messages.setdefault(int(number), re.sub(r"^(equiv: vfpu(?: control)?) \d+$", r"\1", message))
    return messages


def _out_of_memory(code: int, timed_out: bool) -> bool:
    """Killed without spending its CPU time: the cgroup's OOM killer (see _run)."""
    return code == -signal.SIGKILL and not timed_out


def _bisect(program: str, run, low: int = 0, high: int | None = None) -> str:
    """The failed equality: halve the range of numbered checks (EQUIV_CHECK ids) still able to fail, within
    [low, high) (default: all of them). A failing run is fast (the solver finds a model); a passing one costs about a
    proof."""
    messages = _check_messages(program)
    if not messages:
        return ""
    high = max(messages) + 1 if high is None else high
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
          split: bool = True) -> Verdict:
    """Verdict for a complete harness program (decompiled source, extracted original, tools.equiv.harness text)."""
    started = time.monotonic()

    bound, max_calls = unwind, ESCALATION[0][1]

    def done(verdict: Verdict) -> Verdict:
        verdict.unwind = bound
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
                   "--unwind", str(bound),
                   *([] if unwinding else ["--no-unwinding-assertions"]), *extra, "--result-only"]
        if slice_name and shutil.which("systemd-run"):
            command = ["systemd-run", "--user", "--scope", "--quiet", f"--slice={slice_name}", "--", *command]
        return _run(command, timeout)

    def different(verdict: Verdict, low: int = 0, high: int | None = None) -> Verdict:
        if explain:
            verdict.reason = _bisect(program, run, low, high) or verdict.reason
        verdict.counterexample = (f"(harness: {source}; python -m tools.equiv ADDRESS --why names the failed "
                                  "equality, by bisection over the numbered checks)")
        return verdict

    def only(low: int, high: int) -> tuple[str, str]:
        return f"-DEQUIV_ONLY_LO={low}", f"-DEQUIV_ONLY_HI={high}"

    def split_proof(messages: dict[int, str]) -> Verdict:
        """The checks proved apart (module docstring): depth first, halving a range that runs out of memory."""
        top = max(messages) + 1
        pending, parts = [(0, top // 2), (top // 2, top)], []
        while pending:
            low, high = pending.pop(0)
            output, code, timed_out = run(*only(low, high))
            if timed_out:
                return Verdict("UNKNOWN", reason=f"split proof: checks {low}-{high - 1} timed out after {timeout} s")
            if _out_of_memory(code, timed_out):
                if high - low > 1:
                    pending[:0] = [(low, (low + high) // 2), ((low + high) // 2, high)]
                    continue
                return Verdict("UNKNOWN", reason=f"split proof: out of memory on one check ({messages.get(low, low)})")
            part = parse_output(output, code, False)
            if part.verdict == "DIFFERENT":
                return different(part, low, high)
            if part.verdict == "UNKNOWN":
                return Verdict("UNKNOWN", reason=f"split proof: checks {low}-{high - 1}: {part.reason}")
            parts.append((low, high))
        output, code, timed_out = run("-DEQUIV_REACH", *only(0, 0))  # no check on: only the end is asserted
        if timed_out or _out_of_memory(code, timed_out):
            return Verdict("UNKNOWN", reason="split proof: check -DEQUIV_REACH " +
                           (f"timed out after {timeout} s" if timed_out else "ran out of memory"))
        if parse_output(output, code, False).verdict != "DIFFERENT":
            return Verdict("UNKNOWN", reason=f"vacuous proof: {UNREACHABLE}")
        s0 = [n for n, message in messages.items() if message == "equiv: gpr 16"]
        for low, high in sorted(parts, key=lambda part: not any(part[0] <= n < part[1] for n in s0)):
            output, code, timed_out = run("-DEQUIV_SABOTAGE", *only(low, high))
            if timed_out:
                return Verdict("UNKNOWN", reason=f"split proof: check -DEQUIV_SABOTAGE timed out after {timeout} s")
            if parse_output(output, code, False).verdict == "DIFFERENT":
                return Verdict("PROVEN", parts=len(parts))
        return Verdict("UNKNOWN", reason="vacuous proof: the s0 sabotage is not caught")

    def attempt() -> Verdict:
        output, code, timed_out = run()
        if timed_out:
            return Verdict("UNKNOWN", reason=f"timeout after {timeout} s")
        if split and _out_of_memory(code, timed_out) and SOLVER_PHASE.search(output):
            messages = _check_messages(program)
            if messages:
                return split_proof(messages)
        verdict = parse_output(output, code, False)
        if verdict.verdict == "DIFFERENT":
            different(verdict)
        elif verdict.verdict == "PROVEN":
            for define, what in (("-DEQUIV_REACH", UNREACHABLE), ("-DEQUIV_SABOTAGE", "the s0 sabotage is not caught")):
                output, code, timed_out = run(define)
                if timed_out:
                    return Verdict("UNKNOWN", reason=f"check {define} timed out after {timeout} s")
                if parse_output(output, code, False).verdict != "DIFFERENT":
                    return Verdict("UNKNOWN", reason=f"vacuous proof: {what}")
            if complete:  # skipped in a big batch: a bounded proof already counts as verified
                output, code, timed_out = run("-DEQUIV_COMPLETE", unwinding=True)
                verdict.complete = not timed_out and parse_output(output, code, True).verdict == "PROVEN"
        return verdict

    # A loop past the unwind bound or more calls than the oracle models leaves no path to the end: retry with more.
    tried = []
    for factor, calls in ESCALATION:
        bound, max_calls = unwind * factor, calls
        tried.append(f"{bound}/{calls}")
        verdict = attempt()
        if verdict.reason != f"vacuous proof: {UNREACHABLE}":
            break
    if len(tried) > 1 and verdict.reason == f"vacuous proof: {UNREACHABLE}":
        verdict.reason += f" with unwind/calls {', '.join(tried)}"
    return done(verdict)
