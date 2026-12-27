"""python -m tools.equiv.fuzz: differential fuzzing of a decompiled function against its recompiled original, for the
functions whose proof (python -m tools.equiv) cannot finish. Spec docs/superpowers/specs/2026-12-14-equiv-fuzz-design.md.

The program is the proof's own harness (tools.equiv.__main__.build_program), transformed (tools.equiv.fuzz_transform)
and compiled natively with libFuzzer around tools/equiv/fuzz_include/equiv_fuzz_main.cpp. FUZZED is not PROVEN: it is
listed in config/fuzzed.txt and reported apart.
"""
from __future__ import annotations

import argparse
import json
import os
import random
import re
import shutil
import subprocess
import sys
import time
from collections.abc import Sequence
from dataclasses import asdict, dataclass, field
from datetime import date
from pathlib import Path
from typing import Literal

from tools import equiv
from tools.equiv.fuzz_transform import FormatChanged, infeasible_branch_lines, transform_harness, transform_runtime

FUZZ_INCLUDE = Path(__file__).resolve().parent / "fuzz_include"
CLANG = "clang++"
Kind = Literal["plain", "sabotage", "coverage"]
WRAP = "-fwrapv"  # as CMakeLists.txt builds the game: a signed sum that overflows wraps, like the PSP's
FLAGS = {
    "plain": ["-O1", "-g", "-fsanitize=fuzzer"],
    "sabotage": ["-O1", "-g", "-fsanitize=fuzzer", "-DEQUIV_SABOTAGE"],
    "coverage": ["-O0", "-g", "-fsanitize=fuzzer", "-fprofile-instr-generate", "-fcoverage-mapping",
                 "-DEQUIV_FUZZ_COVERAGE"],
}


class BuildFailed(Exception):
    """clang++ refused the fuzz program (the message is the compiler's first error)."""


def prepare(program: str, includes: list[Path], workdir: Path) -> tuple[Path, list[Path]]:
    """Write the fuzz copy of the harness and of the verification headers into workdir; return the harness path and
    the include directories to compile it with (the copy replaces tools/equiv/include: its headers include each
    other by quoted path, so they must move together)."""
    workdir.mkdir(parents=True, exist_ok=True)
    headers = workdir / "fuzz_include"
    if headers.exists():
        shutil.rmtree(headers)
    shutil.copytree(equiv.INCLUDE_DIR, headers)
    runtime = headers / "psprecomp" / "runtime.hpp"
    runtime.write_text(transform_runtime(runtime.read_text()))
    harness = workdir / "harness_fuzz.cpp"
    harness.write_text(transform_harness(program))
    resolved = [headers if Path(path).resolve() == equiv.INCLUDE_DIR.resolve() else Path(path) for path in includes]
    if headers not in resolved:
        resolved.insert(0, headers)
    return harness, resolved


def build(harness: Path, includes: list[Path], kind: Kind, max_calls: int = 64,
          defines: tuple[str, ...] = ()) -> Path:
    """Compile one fuzz binary next to the harness: fuzz, fuzz_sabotage or fuzz_coverage."""
    output = harness.parent / {"plain": "fuzz", "sabotage": "fuzz_sabotage", "coverage": "fuzz_coverage"}[kind]
    command = [CLANG, "-std=c++20", "-w", WRAP, *FLAGS[kind], "-include", str(FUZZ_INCLUDE / "equiv_fuzz_decl.hpp"),
               f'-DHARNESS="{harness}"', f"-DEQUIV_MAX_CALLS={max_calls}", *defines,
               *[flag for path in includes for flag in ("-I", str(path))],
               str(FUZZ_INCLUDE / "equiv_fuzz_main.cpp"), "-o", str(output)]
    try:
        result = subprocess.run(command, capture_output=True, text=True, timeout=900)
    except FileNotFoundError as error:
        raise BuildFailed(f"fuzz: {CLANG} -fsanitize=fuzzer unavailable ({error})") from error
    if result.returncode != 0:
        first = next((line for line in result.stderr.splitlines() if "error" in line), result.stderr.strip()[-300:])
        raise BuildFailed(f"fuzz: build failed: {first}")
    return output


LIBFUZZER = ["-timeout=120",  # wall-clock backstop only: the runtime times each run in CPU time
             "-len_control=0", "-max_len=4096", "-use_value_profile=1", "-print_final_stats=1"]
SABOTAGE_SECONDS = 60
NEAR_MISS, EXTRA_ROUNDS = 4, 1  # 600 s left 089865DC, 08C53ED0 and 08B26EB8 one branch side short
SEEDS, SEED_SIZE = 64, 4096  # long random inputs: from an empty corpus libFuzzer rarely grows one past the entry state
MISMATCH = re.compile(r"^MISMATCH (.*)$", re.MULTILINE)
QUOTED = re.compile(r'"(equiv: [^"]*)"')
EXECUTED = re.compile(r"stat::number_of_executed_units: (\d+)")


@dataclass
class FuzzVerdict:
    verdict: Literal["FUZZED", "DIFFERENT", "UNKNOWN"]
    reason: str = ""
    execs: int = 0
    seconds: float = 0.0
    branches: int = 0  # feasible branch sides of the original
    covered: int = 0
    missed_lines: list[int] = field(default_factory=list)
    sabotage_caught: bool = False
    digest: str = ""  # source_digest(): ties the verdict to the draft and to the fuzz runtime that gave it


def mismatch_message(output: str) -> str | None:
    """The difference a fuzz binary reported: the harness check's "equiv: ..." text, or the runtime's own."""
    match = MISMATCH.search(output)
    if not match:
        return None
    quoted = QUOTED.search(match.group(1))
    return quoted.group(1) if quoted else match.group(1).strip()


def executed_units(output: str) -> int:
    match = EXECUTED.search(output)
    return int(match.group(1)) if match else 0


def write_seeds(corpus: Path, address: int, count: int = SEEDS, size: int = SEED_SIZE) -> None:
    corpus.mkdir(parents=True, exist_ok=True)
    generator = random.Random(address)
    for n in range(count):
        (corpus / f"seed{n:03d}").write_bytes(generator.randbytes(size))


def branch_counts(export: dict, address: int, harness: str) -> list[tuple[int, int, int]]:
    """(line, true count, false count) of each branch of original_<ADDRESS> in the harness file (llvm-cov export)."""
    needle = f"original_{address:08X}"
    for function in export["data"][0]["functions"]:
        if needle in function["name"]:
            files = function["filenames"]
            return [(entry[0], entry[4], entry[5]) for entry in function["branches"]
                    if files[entry[6]] == harness]
    raise LookupError(f"fuzz: no coverage for {needle}")


def decide(mismatch: str | None, reproduced: bool, branches: list[tuple[int, int, int]], infeasible: set[int],
           sabotage_caught: bool) -> FuzzVerdict:
    """The verdict from one function's runs (spec: FUZZED needs 0 mismatches, every feasible branch side of the
    original covered and the sabotage caught; the true side of an ll/sc retry is the only infeasible one)."""
    if mismatch is not None:
        if reproduced:
            return FuzzVerdict("DIFFERENT", reason=mismatch)
        return FuzzVerdict("UNKNOWN", reason=f"fuzz: a mismatch did not reproduce: {mismatch}")
    sides = covered = 0
    missed: list[int] = []
    for line, taken, not_taken in branches:
        for side, count in (("true", taken), ("false", not_taken)):
            if side == "true" and line in infeasible and count == 0:
                continue
            sides += 1
            if count > 0:
                covered += 1
            elif line not in missed:
                missed.append(line)
    verdict = FuzzVerdict("FUZZED", branches=sides, covered=covered, missed_lines=missed,
                          sabotage_caught=sabotage_caught)
    if not sabotage_caught:
        verdict.verdict, verdict.reason = "UNKNOWN", "fuzz: sabotage not caught (the end of both runs was not reached)"
    elif missed:
        verdict.verdict = "UNKNOWN"
        verdict.reason = (f"fuzz: branches {covered}/{sides} of the original covered; missed at harness lines "
                          f"{', '.join(map(str, missed[:12]))}")
    return verdict


def runtime_hash() -> str:
    """The fuzz runtime, the harness transforms and this driver: a FUZZED record holds only for the code that made it."""
    import hashlib
    digest = hashlib.sha256()
    files = sorted(FUZZ_INCLUDE.iterdir()) + [Path(__file__).with_name("fuzz_transform.py"), Path(__file__)]
    for path in files:
        digest.update(path.name.encode() + b"\0" + path.read_bytes() + b"\0")
    return digest.hexdigest()


def source_digest(built) -> str:
    """What a FUZZED verdict holds for: tools.equiv's digest of the sources (default unwind) and the fuzz runtime."""
    from tools.equiv.__main__ import _digest, _headers
    return _digest(_digest(*built.digest_parts, "8", _headers()), runtime_hash())


def clang_version() -> str:
    try:
        result = subprocess.run([CLANG, "--version"], capture_output=True, text=True, timeout=60)
    except FileNotFoundError:
        return "clang++ missing"
    return result.stdout.splitlines()[0] if result.stdout else "clang++ unknown"


def _scoped(command: list[str], slice_name: str | None) -> list[str]:
    if slice_name and shutil.which("systemd-run"):
        return ["systemd-run", "--user", "--scope", "--quiet", f"--slice={slice_name}", "--", *command]
    return command


def _run(command: list[str], timeout: int, slice_name: str | None, env: dict | None = None) -> str:
    try:
        result = subprocess.run(_scoped(command, slice_name), capture_output=True, text=True, timeout=timeout,
                                env=env, errors="replace")
    except subprocess.TimeoutExpired as error:
        return (error.stderr or b"").decode(errors="replace") if isinstance(error.stderr, bytes) else (error.stderr or "")
    return result.stdout + result.stderr


def _fuzz(binary: Path, corpus: Path, artifacts: Path, seconds: int, slice_name: str | None) -> tuple[str, Path | None]:
    artifacts.mkdir(parents=True, exist_ok=True)
    for old in artifacts.glob("crash-*"):
        old.unlink()
    output = _run([str(binary), str(corpus), f"-max_total_time={seconds}", f"-artifact_prefix={artifacts}/",
                   *LIBFUZZER], seconds + 300, slice_name)
    crashes = sorted(artifacts.glob("crash-*"))
    return output, (crashes[0] if crashes else None)


def _coverage(binary: Path, corpus: Path, harness: Path, work: Path, address: int,
              slice_name: str | None) -> list[tuple[int, int, int]]:
    """Replay the corpus on the coverage build; the original's branch counts (ValueError, LookupError if unreadable)."""
    profile = work / "coverage.profraw"
    profile.unlink(missing_ok=True)
    # Per-input timeout as in the fuzz run, and a total well under the old 1800 s: one replay hung 20 min in a futex
    # wait. A killed replay leaves no profile, so the verdict is UNKNOWN (coverage unreadable), never FUZZED.
    _run([str(binary), "-runs=0", str(corpus), "-timeout=120"], 900, slice_name, env={**os.environ, "LLVM_PROFILE_FILE": str(profile)})
    merged = work / "coverage.profdata"
    _run(["llvm-profdata", "merge", "-o", str(merged), str(profile)], 600, None)
    exported = _run(["llvm-cov", "export", str(binary), f"-instr-profile={merged}", "-format=text", str(harness)],
                    600, None)
    return branch_counts(json.loads(exported[exported.index("{"):]), address, str(harness))


def fuzz_function(address: int, repo: Path, recomp: Path, file: Path | None, seconds: int,
                  slice_name: str | None = "gt-heavy.slice") -> FuzzVerdict:
    """Build, fuzz, check the sabotage and measure the original's branch coverage for one function. A near miss (at
    most NEAR_MISS branch sides uncovered, sabotage caught) gets EXTRA_ROUNDS more rounds of `seconds` on its corpus."""
    from tools.equiv.__main__ import Verdict, build_program  # the CLI module imports this one's siblings
    started = time.monotonic()
    built = build_program(address, repo, recomp, file, sabotage=False)
    if isinstance(built, Verdict):
        return FuzzVerdict("UNKNOWN", reason=built.reason)
    digest = source_digest(built)
    work = built.work / "fuzz"
    if work.exists():
        shutil.rmtree(work)
    try:
        harness, includes = prepare(built.program, built.includes, work)
        binaries = {kind: build(harness, includes, kind) for kind in ("plain", "sabotage", "coverage")}
    except (FormatChanged, BuildFailed) as error:
        return FuzzVerdict("UNKNOWN", reason=str(error), seconds=round(time.monotonic() - started, 1), digest=digest)
    corpus = work / "corpus"
    write_seeds(corpus, address)
    infeasible = infeasible_branch_lines(harness.read_text())
    execs, sabotage_caught = 0, False
    for round_number in range(1 + EXTRA_ROUNDS):
        output, crash = _fuzz(binaries["plain"], corpus, work / "artifacts", seconds, slice_name)
        execs += executed_units(output)
        mismatch = mismatch_message(output)
        if crash is not None or mismatch is not None:
            reproduced = False
            if crash is not None:
                replay = _run([str(binaries["plain"]), str(crash)], 120, slice_name)
                reproduced = mismatch is not None and mismatch_message(replay) == mismatch
                shutil.copy(crash, built.work / "fuzz-crash.bin")
            verdict = decide(mismatch or "fuzz: crash without a MISMATCH line", reproduced, [], set(), False)
            break
        if not sabotage_caught:  # from the plain run's corpus: it already reaches the deep paths
            sabotage_corpus = work / f"sabotage_corpus{round_number}"
            shutil.copytree(corpus, sabotage_corpus)
            _, sabotage_crash = _fuzz(binaries["sabotage"], sabotage_corpus, work / "sabotage_artifacts",
                                      SABOTAGE_SECONDS, slice_name)
            sabotage_caught = sabotage_crash is not None
        try:
            counts = _coverage(binaries["coverage"], corpus, harness, work, address, slice_name)
        except (ValueError, LookupError) as error:
            return FuzzVerdict("UNKNOWN", reason=f"fuzz: coverage unreadable ({error})", execs=execs,
                               seconds=round(time.monotonic() - started, 1), digest=digest)
        verdict = decide(None, False, counts, infeasible, sabotage_caught)
        if verdict.verdict != "UNKNOWN" or not sabotage_caught or verdict.branches - verdict.covered > NEAR_MISS:
            break
    verdict.execs = execs
    verdict.seconds = round(time.monotonic() - started, 1)
    verdict.digest = digest
    return verdict


def record(directory: Path, address: int, verdict: FuzzVerdict, tool: str, source: Path | None = None) -> Path:
    """recomp/analysis/equiv/<ADDR>.fuzz.json; `source` is the draft file fuzzed (None: the function under src/)."""
    directory.mkdir(parents=True, exist_ok=True)
    path = directory / f"{address:08X}.fuzz.json"
    path.write_text(json.dumps({"address": f"{address:08X}", **asdict(verdict), "tool": tool,
                                "source": str(source.resolve()) if source else None,
                                "date": date.today().isoformat()}, indent=1) + "\n")
    return path


def _line(address: int, verdict: FuzzVerdict, file: Path | None = None) -> str:
    """Summary row: address, verdict, executions, seconds, draft file ('' for src/), reason."""
    return f"{address:08X}\t{verdict.verdict}\t{verdict.execs}\t{verdict.seconds}\t{file or ''}\t{verdict.reason}"


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="python -m tools.equiv.fuzz", description=__doc__.splitlines()[0])
    parser.add_argument("address", nargs="?", help="runtime address (hex)")
    parser.add_argument("--file", type=Path, help="source file holding the decompiled function (default: under src/)")
    parser.add_argument("--seconds", type=int, default=600, help="fuzzing time per function")
    parser.add_argument("--batch", type=Path, help='file of "ADDRESS [SRC]" lines; an address may have several drafts')
    parser.add_argument("--summary", type=Path, help="TSV written by --batch")
    parser.add_argument("--resume", action="store_true", help="skip the addresses already in the summary")
    parser.add_argument("--stop", type=Path, help="--batch ends before the next function once this file exists")
    parser.add_argument("--repo", type=Path, default=equiv.REPO)
    parser.add_argument("--recomp", type=Path, help="recompiler output (default: REPO/recomp)")
    parser.add_argument("--slice", default="gt-heavy.slice", help="systemd slice for the fuzz runs ('' for none)")
    args = parser.parse_args(argv)
    recomp = (args.recomp or args.repo / "recomp").resolve()
    tool = clang_version()
    if args.batch:
        jobs = []
        for raw in args.batch.read_text().splitlines():
            parts = raw.split()
            if parts:
                jobs.append((int(parts[0], 16), Path(parts[1]) if len(parts) > 1 else None))
        done: set[tuple[int, str]] = set()  # (address, draft) already run
        fuzzed: set[int] = set()  # addresses with a FUZZED draft: their other drafts are skipped
        if args.resume and args.summary and args.summary.is_file():
            for row in (line.split("\t") for line in args.summary.read_text().splitlines() if line.strip()):
                done.add((int(row[0], 16), row[4] if len(row) > 5 else ""))
                if row[1] == "FUZZED":
                    fuzzed.add(int(row[0], 16))
        for address, file in jobs:
            if args.stop and args.stop.exists():
                break
            if address in fuzzed or (address, str(file or "")) in done:
                continue
            verdict = fuzz_function(address, args.repo, recomp, file, args.seconds, args.slice or None)
            record(recomp / "analysis" / "equiv", address, verdict, tool, file)
            if verdict.verdict == "FUZZED":
                fuzzed.add(address)
            line = _line(address, verdict, file)
            print(line, flush=True)
            if args.summary:
                with args.summary.open("a") as summary:
                    summary.write(line + "\n")
        return 0
    if not args.address:
        parser.error("an address or --batch is required")
    address = int(args.address, 16)
    verdict = fuzz_function(address, args.repo, recomp, args.file, args.seconds, args.slice or None)
    record(recomp / "analysis" / "equiv", address, verdict, tool, args.file)
    print(_line(address, verdict, args.file))
    return {"FUZZED": 0, "DIFFERENT": 1}.get(verdict.verdict, 2)


if __name__ == "__main__":
    sys.exit(main())
