"""The classes of the game: config/classes.tsv says what the objects of each method table are.

The game registers 199 classes of its scripts with their name as text (`ClassRecord_enlist`: record, name, bytes of an object, and three functions). The class is kept 0x14 bytes after the record, a function
gives it, and the place 0x24 of its method table (`get_class`) jumps to that function; the function that fills the class asks for its parent. So the name, the size, the table and the parent of these are read from
the program (kind `game`), never typed. The others are ours: what their methods do says what they are.

Usage (from the repository root, with the game of the user):
    .venv/bin/python -m tools.classes --check      the classes of the game in the table are the ones of the program; exit 1 when not
    .venv/bin/python -m tools.classes --write      writes them; the lines of ours stay
"""

from __future__ import annotations

import argparse
import struct
import sys
from collections import defaultdict
from collections.abc import Callable, Iterator, Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools.equiv.tables import Rodata
from tools.family_members import R_MIPS_HI16, _sections, elf_relocations
from tools.progress import LOAD_BASE, load_functions

TABLE = Path("config/classes.tsv")
ENLIST = 0x08A92114  # ClassRecord_enlist(record, name, bytes, creates, fills, ends)
CLASS_OF_A_RECORD, GET_CLASS = 0x14, 0x24
KINDS = ("game", "ours")
_HEAD = "# What the objects of each method table are (tools/classes.py). Kinds: game (named by the program), ours. Parent or size `-`: none, or not known.\n# table\tname\tparent\tsize\tkind\tevidence\n"
_LUI, _ADDIU, _LW, _J, _JAL, _RETURN = 15, 9, 35, 2, 3, 0x03E00008


@dataclass(frozen=True)
class GameClass:
    table: int
    name: str
    parent: str
    size: int  # bytes of an object, 0 when nobody knows
    kind: str
    evidence: str


def read_table(text: str) -> dict[int, GameClass]:
    table: dict[int, GameClass] = {}
    for number, line in enumerate(text.splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        columns = line.split("\t")
        if len(columns) != 6:
            raise ValueError(f"line {number}: {len(columns)} columns, not 6")
        address, name, parent, size, kind, evidence = columns
        if int(address, 16) in table or any(c.name == name for c in table.values()):
            raise ValueError(f"line {number}: {address if int(address, 16) in table else name} is there already")
        if kind not in KINDS:
            raise ValueError(f"line {number}: {kind} is no kind")
        if not evidence.strip():
            raise ValueError(f"line {number}: {name} has no evidence")
        table[int(address, 16)] = GameClass(int(address, 16), name, parent, 0 if size == "-" else int(size, 16), kind, evidence)
    return table


def table_text(table: Mapping[int, GameClass]) -> str:
    return _HEAD + "".join(f"{c.table:08X}\t{c.name}\t{c.parent}\t{f'{c.size:#x}' if c.size else '-'}\t{c.kind}\t{c.evidence}\n" for _, c in sorted(table.items()))


@dataclass
class Program:
    """What is read of the game: its code and where the read-only data points into it."""

    start: int
    words: Sequence[int]
    segments: Mapping[int, int]  # address of a `lui` that the loader completes -> what it adds
    functions: Mapping[int, int]  # address -> bytes
    text: Callable[[int], str | None]
    pointers: Mapping[int, int]  # address of a read-only word -> the function it points to
    moved: int = 0  # what the loader adds to where a jump goes

    def word(self, address: int) -> int:
        index = (address - self.start) // 4
        return self.words[index] if 0 <= index < len(self.words) else 0

    def target(self, jump: int) -> int:
        return ((jump & 0x3FFFFFF) << 2) + self.moved

    def upper(self, address: int) -> int:
        """What the `lui` at this address puts in its register."""
        return ((self.word(address) & 0xFFFF) << 16) + self.segments.get(address, 0)

    def calls(self, function: int) -> Iterator[tuple[int, dict[int, int]]]:
        """The functions that this one calls or goes on in, with the registers whose value its code says, read from top to bottom."""
        known = {0: 0}

        def step(address: int) -> None:
            word = self.word(address)
            operation, source, target = word >> 26, word >> 21 & 31, word >> 16 & 31
            if operation == _LUI:
                known[target] = self.upper(address)
            elif operation == _ADDIU and source in known:
                known[target] = known[source] + _signed(word)
            elif operation in (_ADDIU, _LW):
                known.pop(target, None)

        for address in range(function, function + self.functions[function], 4):
            operation = self.word(address) >> 26
            if operation in (_J, _JAL):
                step(address + 4)  # the instruction after a jump runs before it
                yield self.target(self.word(address)), dict(known)
            else:
                step(address)

    def given(self, function: int) -> int | None:
        """The global that a function of three instructions returns, also when it only jumps to that function."""
        for _ in range(3):
            word, last = self.word(function), self.word(function + 8)
            if word >> 26 == _J:
                function = self.target(word)
            elif word >> 26 == _LUI and self.word(function + 4) == _RETURN and last >> 26 == _LW:
                return self.upper(function) + _signed(last)
            else:
                break
        return None


def _signed(word: int) -> int:
    return (word & 0xFFFF) - (0x10000 if word & 0x8000 else 0)


def _tables(program: Program) -> dict[int, list[int]]:
    """The global that keeps a class -> the method tables whose place 0x24 gives it."""
    out: dict[int, list[int]] = defaultdict(list)
    for at, method in program.pointers.items():
        # get_class(self): the class that the object says it is (+0xC), or the one of its table
        if (program.word(method), program.word(method + 4)) == (0x8C82000C, 0x14400003) and program.word(method + 12) >> 26 == _J:
            if (kept := program.given(program.target(program.word(method + 12)))) is not None:
                out[kept].append(at - GET_CLASS)
    return out


def _parents(program: Program, fills: int, classes: Mapping[int, object], own: int) -> list[int]:
    """The other classes that the function that fills a class asks for, or the functions it calls."""
    asked = {}
    for function in [fills, *(called for called, _ in program.calls(fills) if called in program.functions)]:
        for called, _ in program.calls(function):
            if (kept := program.given(called)) in classes and kept != own:
                asked[kept] = None
    return list(asked)


def of_the_game(program: Program) -> dict[int, GameClass]:
    """The classes that the program registers with a name, by their method table."""
    records: dict[int, tuple[str, int, int, str]] = {}
    for function in program.functions:
        if not any(word >> 26 in (_J, _JAL) and program.target(word) == ENLIST for word in _words(program, function)):
            continue
        for called, known in program.calls(function):
            if called == ENLIST:
                name = program.text(known[5]) or ""
                records[known[4] + CLASS_OF_A_RECORD] = (name, known[6], known[8], f"the text at {known[5]:08X}, given to ClassRecord_enlist by {function:08X}")
    if not records:
        raise ValueError("the program registers no class")
    tables, out = _tables(program), {}
    for kept, (name, size, fills, evidence) in records.items():
        if len(tables.get(kept, [])) != 1:
            raise ValueError(f"{name}: {len(tables.get(kept, []))} method tables, not 1")
        if len(parents := _parents(program, fills, records, kept)) > 1:
            raise ValueError(f"{name}: {len(parents)} parents")
        out[tables[kept][0]] = GameClass(tables[kept][0], name, records[parents[0]][0] if parents else "-", size, "game", evidence)
    return dict(sorted(out.items()))


def _words(program: Program, function: int) -> Sequence[int]:
    first = (function - program.start) // 4
    return program.words[first:first + program.functions[function] // 4] if first >= 0 else []


def load_program(elf: Path, functions: Path) -> Program:
    image = elf.read_bytes()
    rodata = Rodata.from_elf(image)
    code = next(s for name, s in _sections(image) if name == b".text")

    def text(address: int) -> str | None:
        for start, size, offset in rodata.sections:
            if start <= address - LOAD_BASE < start + size:
                at = offset + address - LOAD_BASE - start
                return image[at:image.index(b"\0", at)].decode("ascii")
        return None

    return Program(
        code[3] + LOAD_BASE, struct.unpack_from(f"<{code[5] // 4}I", image, code[4]),
        {at + LOAD_BASE: rodata.segments[info >> 16 & 0xFF] + LOAD_BASE for at, info in elf_relocations(image).items() if info & 0xFF == R_MIPS_HI16},
        {at + LOAD_BASE: size for at, size in load_functions(functions).items()}, text,
        {at + LOAD_BASE: to for at in rodata.relocs if (to := rodata.code_pointer(at)) is not None}, LOAD_BASE)


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="The classes of the game (config/classes.tsv).")
    what = parser.add_mutually_exclusive_group(required=True)
    what.add_argument("--check", action="store_true")
    what.add_argument("--write", action="store_true")
    parser.add_argument("--table", type=Path, default=TABLE)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    now = read_table(args.table.read_text()) if args.table.is_file() else {}
    right = {table: c for table, c in now.items() if c.kind != "game"} | of_the_game(load_program(args.elf, args.functions))
    read_table(table_text(right))  # a class of ours with the name of one of the game is refused here
    if args.write:
        args.table.write_text(table_text(right))
    different = [] if args.write else [f"{c.table:08X} {c.name}: not what the program says" for c in sorted(set(right.values()) ^ set(now.values()), key=lambda c: (c.table, c.name))]
    print("\n".join([*different, f"{len(right)} classes, {sum(c.kind == 'game' for c in right.values())} with the name that the game gives them"]))
    return 1 if different else 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
