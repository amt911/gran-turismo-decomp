"""Disassemble one function of the EBOOT with the relocations applied and every branch target resolved.

The decomp is written from the asm (docs/agents/decomp-workflow.md), and a branch target counted by hand by `pc + 4 +
(offset << 2)` was once read one word off (FINDINGS: func_08B54FB8 sent a state to bit 7 instead of bit 10). This prints
the targets as absolute runtime addresses, resolves the `lui`/`addiu`/load pairs the ELF relocates to the address they
build, and names each `jal`/`j` target, so the reading never needs the arithmetic.

Usage (from the repository root; reads extracted/EBOOT.elf and recomp/analysis/functions.tsv):
  .venv/bin/python -m tools.disasm 08B54FB8 [08B54F54:12 ...]
An argument is a runtime address (hex, with or without 0x); `ADDR:N` shows N instructions of a place the function
list does not know (a function the recompiler never started at, a tail-call target).
"""

from __future__ import annotations

import argparse
import re
import sys
from collections.abc import Mapping, Sequence
from pathlib import Path

import rabbitizer

from tools.call_audit import is_branch, is_likely
from tools.family_members import R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, TextImage
from tools.progress import LOAD_BASE, load_functions

_BRANCH = re.compile(r"\. \+ 4 \+ \((-?0x[0-9A-Fa-f]+) << 2\)")


def resolve_branch(text: str, pc: int) -> str:
    """Replace the `. + 4 + (N << 2)` operand of a branch at `pc` by `-> ADDRESS` (the delay slot is at pc + 4)."""
    match = _BRANCH.search(text)
    if not match:
        return text
    offset = int(match[1], 16)
    if offset & 0x8000 and offset > 0:
        offset -= 0x10000
    return f"{text[:match.start()]}-> {pc + 4 + offset * 4 & 0xFFFFFFFF:08X}"


Highs = dict[int, frozenset[int]]  # register -> the relocated high halves it may hold
_SAVED = frozenset((*range(16, 24), 30))  # s0-s7, fp: what a call leaves alone


def _relocated_highs(words: Sequence[int], relocs: Mapping[int, int], segments: Sequence[int]) -> dict[int, int]:
    """Index of each `lui` the ELF relocates -> the high half it loads, with the base of the segment it is relative to."""
    out = {}
    for index, info in relocs.items():
        if info & 0xFF == R_MIPS_HI16 and 0 <= index < len(words):
            segment = (info >> 16) & 0xFF
            out[index] = ((words[index] & 0xFFFF) << 16) + (segments[segment] if segment < len(segments) else 0)
    return out


def _after(index: int, word: int, highs: Highs, loaded: Mapping[int, int]) -> Highs:
    """The high halves the registers hold after one instruction that is not a jump. A sum keeps those of its operands (an
    index added to a high half); any other write drops them."""
    op, rs, rt, rd = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
    out = dict(highs)
    if index in loaded:
        out[rt] = frozenset((loaded[index],))
    elif op == 0 and word & 63 in (0x20, 0x21):
        out[rd] = highs.get(rs, frozenset()) | highs.get(rt, frozenset())
    elif op in (0, 0x1C) or (op == 0x1F and word & 63 not in (0, 4)):
        out.pop(rd, None)
    elif op == 0x1F or 8 <= op <= 15 or 32 <= op <= 38 or (op == 0x11 and rs in (0, 2)):
        out.pop(rt, None)
    return out


def flow_highs(words: Sequence[int], relocs: Mapping[int, int], segments: Sequence[int], address: int) -> list[Highs]:
    """The high halves each register may hold before each instruction, followed through the branches and the jumps inside
    the function. In text order the last `lui` wins even when a jump goes past it: func_08AE3158 read a global 0x60000
    away that way. Code that nothing here reaches (the cases of a jump table) starts from the text order."""
    loaded = _relocated_highs(words, relocs, segments)
    text_order: list[Highs] = []
    seen: Highs = {}
    for index, word in enumerate(words):
        text_order.append(dict(seen))
        if index in loaded:
            seen[(word >> 16) & 31] = frozenset((loaded[index],))
    before: list[Highs | None] = [None] * len(words)
    work: list[int] = []

    def reach(index: int, highs: Highs, run: bool = True) -> None:
        if not 0 <= index < len(words):
            return
        old = before[index]
        new = dict(highs) if old is None else {r: old.get(r, frozenset()) | highs.get(r, frozenset())
                                               for r in old.keys() | highs.keys()}
        if new != old:
            before[index] = new
            if run:
                work.append(index)

    for start in range(len(words)):
        if before[start] is not None:
            continue
        reach(start, {} if start == 0 else text_order[start])
        while work:
            index = work.pop()
            word, highs = words[index], before[index] or {}
            op, function = word >> 26, word & 63
            call = op == 3 or (op == 0 and function == 9)
            branch = is_branch(word)
            if not (call or branch or op == 2 or (op == 0 and function == 8)):
                reach(index + 1, _after(index, word, highs, loaded))
                continue
            reach(index + 1, highs, run=False)  # the delay slot runs before the target
            slot = _after(index + 1, words[index + 1], highs, loaded) if index + 1 < len(words) else highs
            if call:
                reach(index + 2, {r: h for r, h in slot.items() if r in _SAVED})
            elif op == 2:
                reach((((word & 0x3FFFFFF) << 2) + LOAD_BASE - address) >> 2, slot)
            elif branch:
                offset = word & 0xFFFF
                reach(index + 1 + (offset - 0x10000 if offset & 0x8000 else offset), slot)
                if op != 4 or (word >> 16) & 0x3FF:  # `b` is beq $zero, $zero
                    reach(index + 2, highs if is_likely(word) else slot)
    return [highs or {} for highs in before]


def disassemble(words: Sequence[int], relocs: Mapping[int, int], segments: Sequence[int], address: int) -> list[str]:
    """One line per word of a function at runtime `address`: `PC: WORD  text  [note]`. `relocs` maps a word index to its
    r_info (low byte: type; bits 16-23: the segment the address is relative to) and `segments` holds each segment's
    p_vaddr."""
    rabbitizer.config.regNames_userFpcCsr = False
    highs = flow_highs(words, relocs, segments, address)
    lines = []
    for index, word in enumerate(words):
        pc = address + 4 * index
        instruction = rabbitizer.Instruction(word, vram=pc, category=rabbitizer.InstrCategory.R4000ALLEGREX)
        text = resolve_branch(instruction.disassemble(), pc)
        info = relocs.get(index, 0)
        kind = info & 0xFF
        note = ""
        if kind == R_MIPS_26:
            note = f"  -> func_{((word & 0x3FFFFFF) << 2) + LOAD_BASE:08X}"
        elif kind == R_MIPS_HI16:
            note = "  [HI]"
        elif kind == R_MIPS_LO16:
            low = word & 0xFFFF
            low -= 0x10000 if low >= 0x8000 else 0
            addresses = sorted({(high + low + LOAD_BASE) & 0xFFFFFFFF for high in highs[index].get((word >> 21) & 31, ())})
            note = "  [LO]" + (" = " + " or ".join(f"0x{a:08X}" for a in addresses) if addresses else "")
        lines.append(f"  {pc:08X}: {word:08X}  {text}{note}")
    return lines


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.disasm", description=__doc__.splitlines()[0])
    parser.add_argument("functions", nargs="+", metavar="ADDR[:N]")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions-tsv", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    image = TextImage.from_elf(args.elf.read_bytes())
    sizes = load_functions(args.functions_tsv)
    for argument in args.functions:
        text, _, count = argument.partition(":")
        vaddr = int(text, 16) - LOAD_BASE
        size = int(count) * 4 if count else sizes.get(vaddr)
        if size is None:
            print(f"error: {text} is not a known function; give ADDR:N", file=sys.stderr)
            return 1
        words, relocs = image.function(vaddr, size)
        print(f"== func_{vaddr + LOAD_BASE:08X} {len(words)} insns")
        print("\n".join(disassemble(words, relocs, image.segments, vaddr + LOAD_BASE)))
    return 0


if __name__ == "__main__":  # pragma: no cover
    raise SystemExit(main())
