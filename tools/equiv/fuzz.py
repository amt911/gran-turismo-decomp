"""python -m tools.equiv.fuzz: differential fuzzing of a decompiled function against its recompiled original, for the
functions whose proof (python -m tools.equiv) cannot finish. Spec docs/superpowers/specs/2026-12-14-equiv-fuzz-design.md.

The program is the proof's own harness (tools.equiv.__main__.build_program), transformed (tools.equiv.fuzz_transform)
and compiled natively with libFuzzer around tools/equiv/fuzz_include/equiv_fuzz_main.cpp. FUZZED is not PROVEN: it is
listed in config/fuzzed.txt and reported apart.
"""
from __future__ import annotations

import shutil
import subprocess
from pathlib import Path
from typing import Literal

from tools import equiv
from tools.equiv.fuzz_transform import transform_harness, transform_runtime

FUZZ_INCLUDE = Path(__file__).resolve().parent / "fuzz_include"
CLANG = "clang++"
Kind = Literal["plain", "sabotage", "coverage"]
FLAGS = {
    "plain": ["-O1", "-g", "-fsanitize=fuzzer"],
    "sabotage": ["-O1", "-g", "-fsanitize=fuzzer", "-DEQUIV_SABOTAGE"],
    "coverage": ["-O0", "-g", "-fsanitize=fuzzer", "-fprofile-instr-generate", "-fcoverage-mapping"],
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
    command = [CLANG, "-std=c++20", "-w", *FLAGS[kind], "-include", str(FUZZ_INCLUDE / "equiv_fuzz_decl.hpp"),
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
