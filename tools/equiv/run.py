"""Run ESBMC on a harness and read the verdict (spec § Bounds and verdicts; docs/FINDINGS.md, formal equivalence).

One verdict is up to five runs of the model checker, each with its own `timeout`:
1. the proof run: unwinding assertions off, the call bound an assumption. SUCCESSFUL -> PROVEN (bounded so far);
   FAILED -> DIFFERENT (every assertion left is an equality the gate also checks);
2. for DIFFERENT, a multi-property run that names the failed equality (no trace: too slow on 32 MiB arrays);
3. for PROVEN, two twins that must FAIL, or the proof was vacuous (pruned paths prove anything) -> UNKNOWN:
   `-DEQUIV_REACH` (an assertion at the end of both runs) and `-DEQUIV_SABOTAGE` (s0 flipped on the decompiled side);
4. for PROVEN, the complete run: unwinding assertions on and the call bound asserted (`-DEQUIV_COMPLETE`); when it
   passes too, the proof holds for every loop trip count and call count, not only up to the bound.
"""
from __future__ import annotations

import os
import re
import shutil
import signal
import subprocess
import tempfile
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Literal

TRACE_LIMIT = 64 * 1024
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


def _run(command: list[str], timeout: int) -> tuple[str, int, bool]:
    """(output, exit code, timed out). Its own session, so a timeout kills every process it started."""
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                               errors="replace", start_new_session=True)
    try:
        output, _ = process.communicate(timeout=timeout)
        return output, process.returncode, False
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)
        output, _ = process.communicate()
        return output, process.returncode, True


def check(program: str, include_dirs: list[Path], tool: Path, unwind: int = 8, timeout: int = 300,
          workdir: Path | None = None, slice_name: str | None = "gt-heavy.slice",
          defines: list[str] | None = None) -> Verdict:
    """Verdict for a complete harness program (decompiled source, extracted original, tools.equiv.harness text)."""
    started = time.monotonic()

    def done(verdict: Verdict) -> Verdict:
        verdict.unwind = unwind
        verdict.seconds = round(time.monotonic() - started, 1)
        return verdict

    if not Path(tool).exists():
        return done(Verdict("UNKNOWN", reason=f"model checker not found: {tool} (tools/setup.sh --with-equiv)"))
    directory = Path(workdir) if workdir else Path(tempfile.mkdtemp(prefix="equiv-"))
    source = directory / "harness.cpp"
    source.write_text(program)
    includes = [flag for path in include_dirs for flag in ("-I", str(path))]

    def run(*extra: str, trace: bool = False, unwinding: bool = False) -> tuple[str, int, bool]:
        # ESBMC asserts unwinding by default (it has no --unwinding-assertions option): only the off switch exists.
        command = [str(tool), str(source), *FLAGS, *includes, *(defines or []), "--unwind", str(unwind),
                   *([] if unwinding else ["--no-unwinding-assertions"]), *extra]
        if not trace:
            command.append("--result-only")
        if slice_name and shutil.which("systemd-run"):
            command = ["systemd-run", "--user", "--scope", "--quiet", f"--slice={slice_name}", "--", *command]
        return _run(command, timeout)

    output, code, timed_out = run()
    if timed_out:
        return done(Verdict("UNKNOWN", reason=f"timeout after {timeout} s"))
    verdict = parse_output(output, code, False)
    if verdict.verdict == "DIFFERENT":
        # Which equality fails: one claim at a time, stopping at the first violation, no trace (a trace over the
        # 32 MiB arrays takes longer than the proof; rerun ESBMC on harness.cpp without --result-only for it).
        output, code, timed_out = run("--multi-property", "--multi-fail-fast", "1")
        failed = [line.strip() for line in output.splitlines() if re.match(r"^\s*FAILED\s+\[", line)]
        if timed_out:
            verdict.counterexample = f"(the run naming the failed equality timed out after {timeout} s)"
        elif failed:
            message = re.search(r'"(equiv: [^"]*)"', failed[0])
            verdict.reason = message.group(1) if message else failed[0]
            verdict.counterexample = _truncate("\n".join(failed) + f"\n(harness: {source})\n")
    elif verdict.verdict == "PROVEN":
        for define, what in (("-DEQUIV_REACH", "the end of both runs is not reachable"),
                             ("-DEQUIV_SABOTAGE", "the s0 sabotage is not caught")):
            output, code, timed_out = run(define)
            if timed_out:
                return done(Verdict("UNKNOWN", reason=f"check {define} timed out after {timeout} s"))
            if parse_output(output, code, False).verdict != "DIFFERENT":
                return done(Verdict("UNKNOWN", reason=f"vacuous proof: {what}"))
        output, code, timed_out = run("-DEQUIV_COMPLETE", unwinding=True)
        verdict.complete = not timed_out and parse_output(output, code, True).verdict == "PROVEN"
    return done(verdict)
