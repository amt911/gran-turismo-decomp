"""Check that each decompiled body allocates the same stack frame as the original function.

The differential gate compares results and memory side effects, not where on the stack a function keeps its
locals, so a body whose `GuestFrame frame(ctx, N)` differs from the original's `addiu $sp, $sp, -N` still
passes it (FINDINGS, 2026-10-29). This audit reads the size from the ELF and reports every body that disagrees.

    .venv/bin/python -m tools.frame_audit [FILE.cpp ...]     # default: every src/**/*.cpp
"""

from __future__ import annotations

import argparse
import re
import sys
from collections.abc import Callable, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools.family_members import TextImage
from tools.progress import LOAD_BASE, load_functions

# The prologue allocates within the first few instructions; looking further would pick up the frame of a
# neighbour when functions.tsv merges several functions into one entry.
PROLOGUE_WORDS = 12

# `void func_ADDR(Runtime &rt, AllegrexContext &ctx) {` with or without the `psprecomp::` qualifiers; the body runs to the
# matching brace (one line for the old emitter-style bodies, many for structured ones).
# or `GT_FUNCTION(0xADDRu, name, Kind, (Game &game, ...)) {`, a function with real parameters (host/direct_call.hpp).
_BODY = re.compile(r"^(?:void func_([0-9A-F]{8})\((?:psprecomp::)?Runtime &rt, (?:psprecomp::)?AllegrexContext &ctx\)"
                   r"|GT_FUNCTION\(0x([0-9A-F]{8})u, \w+, \w+,\s*\([^()]*\)\)) \{", re.MULTILINE)
_NEXT_BODY = re.compile(r"^(?:void func_[0-9A-F]{8}\(|GT_FUNCTION\()", re.MULTILINE)
_FRAME = re.compile(r"\b(?:(?:Guest)?(?:Var|Variable)?Frame (?:frame|fixed)\((?:ctx|game), |GT_FRAME\()(0x[0-9A-F]+)u\)")
_VARIABLE = re.compile(r"\b(?:GuestVar|Variable)Frame \w+\(")
_SP_WRITE = re.compile(r"(?:gpr\[29\]|\bG\[29\])\s*(?:[-+]=|=(?!=))")
# A frame after the first whose size is computed: `GuestFrame list(ctx, <expression>)`, or `.emplace(ctx, <expression>)` of an optional one.
_RUN_TIME_FRAME = re.compile(r"(?:\b(?:Guest(?:Var)?)?Frame \w+|\.emplace)\((?:ctx|game), (?!(?:0x[0-9A-Fa-f]+|\d+)u?\))")
_ALLOCA = re.compile(r"\b\w+\.alloca_bytes\(\s*[^,()]*(?:\([^()]*\))?[^,()]*,\s*(0x[0-9A-Fa-f]+|\d+)u?\s*,\s*(\d+)u?\s*\)")


@dataclass(frozen=True)
class Body:
    size: int                                     # the first frame's `ctx, 0xN` size
    variable: bool                                # has a GuestVarFrame / VariableFrame
    allocas: tuple[tuple[int, int], ...] = ()     # (ADD, BITS) of each `NAME.alloca_bytes(n, ADD, BITS)`, in source order
    run_time_frame: bool = False                  # opens a further frame of computed size: the block, written with GuestFrame
    moves_sp: bool = False                        # the body writes the stack pointer itself (an emitter-style body): not audited here


def _body_text(source: str, open_brace: int) -> str:
    """The text from the body's `{` to its matching `}` (never past the next function's signature)."""
    limit = _NEXT_BODY.search(source, open_brace)
    end = limit.start() if limit else len(source)
    depth = 0
    for at in range(open_brace, end):
        if source[at] == "{":
            depth += 1
        elif source[at] == "}":
            depth -= 1
            if depth == 0:
                return source[open_brace:at + 1]
    return source[open_brace:end]


def declared_bodies(source: str) -> dict[int, Body]:
    """Runtime address → the first frame (GuestFrame or GuestVarFrame) and the allocas of each body that has one."""
    bodies: dict[int, Body] = {}
    for match in _BODY.finditer(source):
        text = _body_text(source, match.end() - 1)
        frame = _FRAME.search(text)
        if frame:
            allocas = tuple((int(add, 0), int(bits)) for add, bits in _ALLOCA.findall(text))
            bodies[int(match.group(1) or match.group(2), 16)] = Body(int(frame.group(1), 16), _VARIABLE.search(text) is not None, allocas,
                                                     _RUN_TIME_FRAME.search(text, frame.end()) is not None,
                                                     _SP_WRITE.search(text) is not None)
    return bodies


def declared_frames(source: str) -> dict[int, int]:
    """Runtime address → size of the first frame of each body that has one."""
    return {address: body.size for address, body in declared_bodies(source).items()}


def alloca_sites(words: Sequence[int]) -> list[tuple[int | None, int | None]]:
    """The run-time stack allocations of the original, in address order: one (ADD, BITS) per `subu $sp, $sp, $reg`, read from the
    `addiu $reg, $rs, ADD` and `ins $reg, $zero, 0, BITS` just before it (None where the subtrahend is built another way)."""
    sites: list[tuple[int | None, int | None]] = []
    for index, word in enumerate(words):
        if not (word >> 26 == 0 and (word >> 21) & 31 == 29 and (word >> 11) & 31 == 29 and word & 0x7FF == 0x23):
            continue
        register = (word >> 16) & 31
        add: int | None = None
        bits: int | None = None
        for before in words[max(0, index - 8):index][::-1]:
            if before >> 26 == 0x09 and (before >> 16) & 31 == register and add is None:
                add = before & 0xFFFF
            elif (before >> 26 == 0x1F and before & 0x3F == 4 and (before >> 16) & 31 == register
                  and (before >> 21) & 31 == 0 and (before >> 6) & 31 == 0 and bits is None):
                bits = ((before >> 11) & 31) + 1
        sites.append((add, bits) if add is not None and bits is not None else (None, None))
    return sites


def asm_frame(words: Sequence[int]) -> int | None:
    """Size of the first `addiu $sp, $sp, -N` in the prologue, or None for a leaf without a frame."""
    for word in words[:PROLOGUE_WORDS]:
        if word >> 16 == 0x27BD and word & 0x8000:
            return 0x10000 - (word & 0xFFFF)
    return None


def mismatches(declared: dict[int, int],
               words_of: Callable[[int], Sequence[int] | None]) -> list[tuple[int, int, int]]:
    """(address, original size, body size) for every body whose frame differs from a frame the original has."""
    wrong = []
    for address, size in sorted(declared.items()):
        words = words_of(address)
        original = asm_frame(words) if words else None
        if original is not None and original != size:
            wrong.append((address, original, size))
    return wrong


def alloca_problems(bodies: dict[int, Body], words_of: Callable[[int], Sequence[int] | None]) -> list[tuple[int, str]]:
    """(address, what is wrong) for every body whose run-time frame differs from the original's. The gate cannot see this: the alloca'd
    block lies in the dead stack window it ignores (FINDINGS), so the audit is the only check."""
    problems: list[tuple[int, str]] = []
    for address, body in sorted(bodies.items()):
        words = words_of(address)
        if not words:
            continue
        sites = alloca_sites(words)
        if body.moves_sp:
            continue
        if not body.variable:
            if sites and not body.run_time_frame:
                problems.append((address, f"the original allocates {len(sites)} run-time block(s) (subu $sp, $sp, $reg): "
                                          "use GuestVarFrame and frame.alloca_bytes(...)"))
            continue
        if not sites:
            problems.append((address, "GuestVarFrame, but the original has no run-time stack allocation (subu $sp, $sp, $reg)"))
        elif len(sites) != len(body.allocas):
            problems.append((address, f"the original has {len(sites)} alloca site(s), the body {len(body.allocas)} frame.alloca_bytes call(s)"))
        else:
            for number, (site, call) in enumerate(zip(sites, body.allocas, strict=True), 1):
                if site != (None, None) and site != call:
                    problems.append((address, f"alloca #{number}: asm ADD 0x{site[0]:X} BITS {site[1]}, body ADD 0x{call[0]:X} BITS {call[1]}"))
    return problems


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.frame_audit", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions-tsv", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    image = TextImage.from_elf(args.elf.read_bytes())
    sizes = load_functions(args.functions_tsv)

    def words_of(address: int) -> Sequence[int] | None:
        size = sizes.get(address - LOAD_BASE)
        return image.function(address - LOAD_BASE, size)[0] if size else None

    files = args.files or sorted(Path("src").rglob("*.cpp"))
    total = 0
    for path in files:
        bodies = declared_bodies(path.read_text())
        for address, original, size in mismatches({a: b.size for a, b in bodies.items()}, words_of):
            print(f"{path}: func_{address:08X} asm 0x{original:X} body 0x{size:X}")
            total += 1
        for address, what in alloca_problems(bodies, words_of):
            print(f"{path}: func_{address:08X} {what}")
            total += 1
    print(f"frame audit: {len(files)} files, {total} wrong")
    return 1 if total else 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
