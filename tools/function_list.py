"""Complete Ghidra's function list: the functions it never made and the parts of functions it left out.

`recomp/analysis/functions.tsv` comes from Ghidra (tools/ghidra_scripts/ExportFunctions.java). Ghidra makes a function where a call or
its own heuristics lead it, so a function that only a table points at, or that nothing points at, can be missing; and where it did not
read a jump table, the `case` bodies are outside the size it gives. Both make the totals of tools.progress too small. This tool walks
the code of every listed function in the user's ELF (branches, jump tables through the relocations, calls that never return), and
what no walk covers is a part of the function before it or a function of its own.

  .venv/bin/python -m tools.function_list           # write config/function_list.txt (addresses and sizes, no game bytes)
  .venv/bin/python -m tools.function_list --check   # fail when the committed file is not what the ELF gives

`tools.progress.load_functions` applies that file to every list it reads, so all the tools see the same functions.
"""

from __future__ import annotations

import argparse
import bisect
import struct
import sys
from collections.abc import Callable, Collection, Iterable, Mapping, Sequence
from dataclasses import dataclass, field
from pathlib import Path

LOAD_BASE = 0x08804000
OUT = Path(__file__).resolve().parents[1] / "config" / "function_list.txt"

# Calls that do not come back, by ELF vaddr: what follows one is no longer this function. The rest is worked out from the code
# (a function none of whose paths returns).
NEVER_RETURN = {
    0x35E498: "__cxa_throw",
    0x35E50C: "__cxa_rethrow",
    0x371710: "_Unwind_Resume",  # its `jr $ra` goes to a landing pad: ra and sp come from the unwound context
    0x37734C: "longjmp",
    0x476AA8: "sceKernelExitThread",
    0x476908: "sceKernelStopUnloadSelfModuleWithStatus",
    0x4768B8: "sceKernelExitGame",
}

# Listed by Ghidra, but read as the end of the function before it (the reason is written to the file's readers in the spec
# 2026-12-22-last-functions-design.md, group H: it uses t2, which only that function sets, and nothing points at it).
PARTS = {0x380938}

_JR_RA = 0x03E00008
_S_REGISTERS = frozenset(range(16, 24)) | {30}
_SP, _RA = 29, 31


@dataclass(frozen=True)
class Text:
    """`.text` and what its relocations say about addresses (ELF vaddrs)."""
    words: Sequence[int]
    base: int
    pointers: Mapping[int, int] = field(default_factory=dict)  # data address -> the .text address its word holds
    high: Mapping[int, int] = field(default_factory=dict)      # site of a relocated lui -> segment base
    low: Mapping[int, int] = field(default_factory=dict)       # site of a relocated %lo -> segment base

    def word(self, address: int) -> int:
        return self.words[(address - self.base) // 4]

    @property
    def end(self) -> int:
        return self.base + 4 * len(self.words)


@dataclass(frozen=True)
class Walk:
    visited: frozenset[int]
    returns: bool                 # some path returns, tail-calls a function that does, or runs into the limit
    tails: frozenset[int]         # targets of `j` outside [start, limit)
    branches: frozenset[int] = frozenset()  # targets of conditional branches outside it: the compiler makes none to another function


def _signed(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


def _branch(word: int, address: int) -> tuple[int, bool] | None:
    """(target, always taken) of a conditional branch, or None."""
    op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    if op in (4, 20):
        always = rs == rt
    elif op in (5, 6, 7, 21, 22, 23) or (op == 1 and rt in (0, 1, 2, 3)) or (op in (0x11, 0x12) and rs == 8):
        always = op == 1 and rs == 0 and rt in (1, 3)
    else:
        return None
    return address + 4 + 4 * _signed(word & 0xFFFF), always


def _table(text: Text, jump: int, start: int, limit: int) -> list[int]:
    """The targets of the jump table read before the `jr` at `jump`: the words from an address built just before it, as long as they
    point into the function, and no more than the `sltiu` before the `jr` lets through (the next function's table may follow)."""
    sites = range(max(start, jump - 4 * 24), jump, 4)
    highs = {((text.word(s) & 0xFFFF) << 16) + text.high[s] for s in sites if s in text.high}
    bound = next((text.word(s) & 0xFFFF for s in reversed(sites) if text.word(s) >> 26 == 0x0B), limit)
    targets: list[int] = []
    for s in sites:
        if s not in text.low:
            continue
        for high in highs:
            at = high + _signed(text.word(s) & 0xFFFF)
            end = at + 4 * bound
            while at < end and start < text.pointers.get(at, 0) < limit:
                targets.append(text.pointers[at])
                at += 4
    return targets


def _adjusts_this(text: Text, at: int, target: int) -> bool:
    """True at `j target; addiu a0, a0, N`, a secondary base's entry to a function that starts right behind it and its sisters."""
    thunks = range(at, target, 8)
    return 0 < target - at < 0x80 and (target - at) % 8 == 0 and target < text.end and all(
        text.word(k) == text.word(at) and text.word(k + 4) >> 16 == 0x2484 for k in thunks)


def walk(text: Text, start: int, limit: int, never_return: Collection[int]) -> Walk:
    """The code reached from `start` without leaving [start, limit)."""
    visited: set[int] = set()
    tails: set[int] = set()
    branches: set[int] = set()
    returns = False
    work = [start]
    while work:
        at = work.pop()
        while True:
            if at in visited:
                break
            if not start <= at < limit:
                returns = True
                break
            visited.add(at)
            word = text.word(at)
            op = word >> 26
            jump_register = op == 0 and word & 0x3F == 8
            branch = _branch(word, at)
            if (jump_register or branch or op in (2, 3) or (op == 0 and word & 0x3F == 9)) and at + 4 < limit:
                visited.add(at + 4)  # the delay slot
            if word == _JR_RA:
                returns = True
                break
            if jump_register:
                cases = _table(text, at, start, limit)
                work.extend(cases)
                returns = returns or not cases
                break
            if op == 2:
                target = (word & 0x3FFFFFF) << 2
                adjusts_this = at == start and _adjusts_this(text, at, target)
                if start <= target < limit and not adjusts_this:
                    work.append(target)
                else:
                    tails.add(target)
                    returns = returns or target not in never_return
                break
            if branch:
                target, always = branch
                if start <= target < limit:
                    work.append(target)
                else:
                    (tails if always else branches).add(target)
                    returns = True
                if always:
                    break
                at += 8
            elif op == 3:
                if (word & 0x3FFFFFF) << 2 in never_return:
                    break
                at += 8
            elif op == 0 and word & 0x3F == 9:
                at += 8
            else:
                at += 4
    return Walk(frozenset(visited), returns, frozenset(tails), frozenset(branches))


# vadd/vsub.., vmul/vdot.., vcmp/vmin.., the VFPU4 group, the prefixes and vfim, the matrix group, vflush: their fields name VFPU registers
_VFPU_ARITHMETIC = frozenset({0x18, 0x19, 0x1B, 0x34, 0x37, 0x3C, 0x3F})


def _reads(word: int) -> set[int]:
    """The general registers an instruction reads (enough of the instruction set to find a use of s0-s7 or fp)."""
    op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    if op == 0:
        return {rt} if word & 0x3F in (0, 2, 3) else {rs, rt}
    if op in (2, 3, 0x0F):
        return set()
    if op in (4, 5, 20, 21, 0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x38):
        return {rs, rt}
    if op == 0x11:  # COP1: mtc1 / ctc1 read rt
        return {rt} if rs in (4, 6) else set()
    if op == 0x1F:  # ext reads rs, ins also the register it puts the bits in, and seb, seh, wsbw... read rt
        return {0: {rs}, 4: {rs, rt}, 0x20: {rt}}.get(word & 0x3F, set())
    if op in (0x12, 0x1C, 0x10) or op in _VFPU_ARITHMETIC:
        return set()
    return {rs}


def _writes(word: int) -> int:
    op = word >> 26
    if op == 0:
        return (word >> 11) & 31
    if op in (8, 9, 10, 11, 12, 13, 14, 15, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x30):
        return (word >> 16) & 31
    if op == 0x11 and (word >> 21) & 31 in (0, 2) or op == 0x12 and (word >> 21) & 31 == 3 or op == 0x1F and word & 0x3F in (0, 4):
        return (word >> 16) & 31  # mfc1, cfc1; mfv; ext, ins
    if op == 0x1F and word & 0x3F == 0x20:  # seb, seh, wsbw, bitrev...
        return (word >> 11) & 31
    return 0


def _reads_unset(text: Text, visited: Collection[int], start: int) -> bool:
    """True when some path from `start` reads a saved register before it sets it (a store to the stack aside: a function saves those).
    The paths are followed, not the addresses: a block that sets a register may lie behind the one that reads it."""
    reached: dict[int, frozenset[int]] = {}
    work = [(start, frozenset())]
    while work:
        at, written = work.pop()
        while at in visited:
            known = reached.get(at)
            if known is not None:
                if known <= written:
                    break
                written &= known
            reached[at] = written
            word = text.word(at)
            op = word >> 26
            targets, falls, slot = [], True, False
            if (branch := _branch(word, at)) is not None:
                targets, falls, slot = [branch[0]], not branch[1], True
            elif op == 2:
                targets, falls, slot = [(word & 0x3FFFFFF) << 2], False, True
            elif op == 3 or op == 0 and word & 0x3F in (8, 9):
                falls, slot = word & 0x3F != 8 or op == 3, True
            for site in (at, at + 4) if slot and at + 4 in visited else (at,):
                w = text.word(site)
                store_to_stack = w >> 26 == 0x2B and (w >> 21) & 31 == _SP
                if not store_to_stack and (_reads(w) & _S_REGISTERS) - written:
                    return True
                written |= {_writes(w)}
            work.extend((t, written) for t in targets)
            if not falls:
                break
            at += 8 if slot else 4
    return False


def continues(text: Text, addresses: Collection[int], owner_start: int, piece_start: int) -> bool:
    """True when code after a function's last reached instruction belongs to it: it uses a saved register it never set, it pops a stack
    frame it never pushed, or it goes back into the function. Such are a landing pad, a `case` whose table was not found, and the
    epilogue after a call that never returns."""
    if _reads_unset(text, addresses, piece_start):
        return True
    pushed = False
    for at in sorted(addresses):
        word = text.word(at)
        if word >> 16 == 0x27BD:  # addiu $sp, $sp, N
            pushed = pushed or _signed(word & 0xFFFF) < 0
            if not pushed:
                return True
        branch = _branch(word, at)
        target = branch[0] if branch else (word & 0x3FFFFFF) << 2 if word >> 26 == 2 else None
        if target is not None and owner_start < target < piece_start:
            return True
    return False


def _walk_all(text: Text, entries: Collection[int], limit_of: Callable[[int], int],
              never_return: Collection[int]) -> tuple[dict[int, Walk], set[int]]:
    """The code of every function in `entries`, and the calls that never return: the given ones and every function none of whose paths
    returns."""
    stop, walks = set(never_return), {}
    todo: Collection[int] = entries
    while todo:  # until no function is found to never return any more
        for address in todo:
            walks[address] = walk(text, address, limit_of(address), stop)
        new = {a for a, w in walks.items() if not w.returns} - stop
        stop |= new
        todo = entries if new else ()
    return walks, stop


def never_returning(text: Text, functions: Mapping[int, int], never_return: Collection[int] = tuple(NEVER_RETURN)) -> set[int]:
    """The calls that never return, given every function with its size. Without relocations in `text` a jump table counts as a return,
    so the answer only gets smaller."""
    inside = {a: a + size for a, size in functions.items() if size and text.base <= a and a + size <= text.end}
    return _walk_all(text, sorted(inside), inside.__getitem__, never_return)[1]


@dataclass(frozen=True)
class Entry:
    size: int
    evidence: str  # "" for a function the list already had


def complete(text: Text, listed: Mapping[int, int], ranges: Mapping[int, int] | None = None,
             never_return: Collection[int] = tuple(NEVER_RETURN), parts: Collection[int] = ()) -> dict[int, Entry]:
    """Every function of `text`: the listed ones with the size their code has, and the ones that are missing. `ranges` are the
    functions `.eh_frame` describes (start -> size); `parts` are listed addresses that start no function."""
    ranges = ranges or {}
    called = {(w & 0x3FFFFFF) << 2 for w in text.words if w >> 26 == 3}
    known = {a for a in listed if text.base <= a < text.end and a not in parts}
    entries = sorted(known | {a for a in called | set(ranges) if text.base <= a < text.end})

    def limit_of(address: int) -> int:
        i = bisect.bisect_right(entries, address)
        return entries[i] if i < len(entries) else text.end

    walks, stop = _walk_all(text, entries, limit_of, never_return)

    pointed = set(text.pointers.values())
    tails = {t for w in walks.values() for t in w.tails}
    found: dict[int, Entry] = {}
    for address in entries:
        limit = limit_of(address)
        end = max(max(walks[address].visited) + 4, address + min(ranges.get(address, 0), limit - address))
        owner, evidence = address, "" if address in known else "called" if address in called else ".eh_frame"
        while True:
            at = end
            while at < limit and text.word(at) == 0:
                at += 4
            if at >= limit:
                break
            piece = walk(text, at, limit, stop)
            if at in parts or continues(text, piece.visited, owner, at):
                end = max(piece.visited) + 4
                continue
            found[owner] = Entry(end - owner, evidence)
            owner, end = at, max(piece.visited) + 4
            evidence = "pointer" if at in pointed else "tail jump" if at in tails else "code after a function's end"
        found[owner] = Entry(end - owner, evidence)
    # the body of a loop whose head Ghidra took for a function: the head branches back to it, nothing else names it
    for target in {b for w in walks.values() for b in w.branches} - pointed - tails - called:
        if target in found and found[target].evidence:
            del found[target]
    return found


# --- the ELF -------------------------------------------------------------------------------------------------------------

_R_32, _R_HI16, _R_LO16 = 2, 5, 6
_PRX_RELOC = 0x700000A0


def outside_text(sections: Iterable[tuple[bytes, Sequence[int]]]) -> dict[int, Entry]:
    """The compiler's own `.init` and `.fini`: one function each."""
    return {s[3]: Entry(s[5], name.decode()) for name, s in sections if name in (b".init", b".fini")}


def read_text(elf: bytes) -> Text:
    from tools.family_members import _sections

    phoff, = struct.unpack_from("<I", elf, 28)
    phentsize, phnum = struct.unpack_from("<HH", elf, 42)
    segments = [struct.unpack_from("<I", elf, phoff + i * phentsize + 8)[0] for i in range(phnum)]
    sections = _sections(elf)
    loaded = [(s[3], s[3] + s[5], s[4]) for _, s in sections if s[1] == 1 and s[3] != 0 or s[1] == 1 and s[5] != 0]
    code = next(s for name, s in sections if name == b".text")
    base, offset, size = code[3], code[4], code[5]

    def file_offset(address: int) -> int | None:
        return next((o + address - a for a, b, o in loaded if a <= address < b), None)

    pointers: dict[int, int] = {}
    high: dict[int, int] = {}
    low: dict[int, int] = {}
    for _, s in sections:
        if s[1] != _PRX_RELOC:
            continue
        for at, info in struct.iter_unpack("<II", elf[s[4]:s[4] + s[5] // 8 * 8]):
            kind, site, to = info & 0xFF, at + segments[(info >> 8) & 0xFF], segments[(info >> 16) & 0xFF]
            if kind == _R_HI16:
                high[site] = to
            elif kind == _R_LO16:
                low[site] = to
            elif kind == _R_32 and not base <= site < base + size and (where := file_offset(site)) is not None:
                target = struct.unpack_from("<I", elf, where)[0] + to
                if base <= target < base + size and target % 4 == 0:
                    pointers[site] = target
    return Text(struct.unpack_from(f"<{size // 4}I", elf, offset), base, pointers, high, low)


# --- config/function_list.txt --------------------------------------------------------------------------------------------

_HEADER = """\
# What Ghidra's function list lacks (tools/function_list.py writes this file; do not edit it). ADDRESS<TAB>SIZE<TAB>why, runtime
# addresses: a function it does not have, and why it is one; the right size of one it has ("size"); 0 for what is no function.
# made for a list of {count} functions
"""


def write_list(path: Path, listed: Mapping[int, int], found: Mapping[int, Entry], text_end: int = 1 << 32) -> None:
    """Only the differences with `listed`. Entries at or past `text_end` (import stubs, outside `.text`) stay as they are."""
    lines = []
    for address in sorted(set(found) | {a for a in listed if a < text_end}):
        entry = found.get(address)
        if entry is None:
            lines.append(f"{address + LOAD_BASE:08X}\t0\tnot a function")
        elif entry.evidence or entry.size != listed[address]:
            lines.append(f"{address + LOAD_BASE:08X}\t{entry.size}\t{entry.evidence or 'size'}")
    path.write_text(_HEADER.format(count=len(listed)) + "\n".join(lines) + "\n")


def read_list(path: Path) -> tuple[int, dict[int, int]]:
    """(how many functions the list it completes has, {ELF vaddr: size, 0 for no function})."""
    count, fixes = 0, {}
    for line in path.read_text().splitlines():
        if line.startswith("# made for a list of "):
            count = int(line.split()[6])
        elif line and not line.startswith("#"):
            address, size, _ = line.split("\t")
            fixes[int(address, 16) - LOAD_BASE] = int(size)
    return count, fixes


def main(argv: Sequence[str] | None = None) -> int:
    from tools.eh_frames import fdes_of_elf
    from tools.family_members import _sections
    from tools.progress import load_functions

    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    parser.add_argument("--out", type=Path, default=OUT)
    parser.add_argument("--check", action="store_true", help="compare with the file instead of writing it")
    args = parser.parse_args(argv)
    elf = args.elf.read_bytes()
    listed = load_functions(args.functions, None)
    text = read_text(elf)
    found = complete(text, listed, {fde.start: fde.size for fde in fdes_of_elf(elf)}, parts=PARTS) | outside_text(_sections(elf))
    out = args.out
    if args.check:
        out = args.out.with_suffix(".check")
    try:
        write_list(out, listed, found, text.end)
        if args.check:
            same = args.out.is_file() and args.out.read_text() == out.read_text()
            print("up to date" if same else f"{args.out} is not what the ELF gives: run .venv/bin/python -m tools.function_list")
            return 0 if same else 1
    finally:
        if args.check:
            out.unlink(missing_ok=True)
    new = [entry for entry in found.values() if entry.evidence]
    print(f"{len(new)} functions added ({sum(entry.size for entry in new)} bytes), {len(found)} in all")
    return 0


if __name__ == "__main__":
    sys.exit(main())
