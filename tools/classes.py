"""The classes of the game: config/classes.tsv says what the objects of each method table are.

The game registers 199 classes of its scripts with their name as text (`ClassRecord_enlist`: record, name, bytes of an object, and three functions). The class is kept 0x14 bytes after the record, a function
gives it, and the place 0x24 of its method table (`get_class`) jumps to that function; the function that fills the class asks for its parent. So the name, the size, the table and the parent of these are read from
the program (kind `game`), never typed. The others are ours: what their methods do says what they are.

Usage (from the repository root, with the game of the user):
    .venv/bin/python -m tools.classes --check      the classes of the game in the table are the ones of the program; exit 1 when not
    .venv/bin/python -m tools.classes --write      writes them; the lines of ours stay
    .venv/bin/python -m tools.classes --structs    gives the struct of each class its name and its size, in the tables, the headers and the sources, and lists what is left
"""

from __future__ import annotations

import argparse
import re
import struct
import sys
import tempfile
from collections import Counter, defaultdict
from collections.abc import Callable, Collection, Iterable, Iterator, Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools import names as names_table
from tools import signature_header, types_header
from tools.equiv.tables import Rodata
from tools.family_members import R_MIPS_HI16, _sections, elf_relocations
from tools.names import Name, rename
from tools.progress import LOAD_BASE, load_functions
from tools.types import BY_HAND, TABLE as TYPES, Types, compute, load_types, write_table

TABLE = Path("config/classes.tsv")
GLOBALS = Path("config/globals.tsv")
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
        """The functions that this one calls or goes on in, with the registers whose value its code says, read from top to bottom.

        A register is forgotten when something else may have written it: another instruction, a call, or another way to the same place."""
        known = {0: 0}
        end = function + self.functions[function]
        met = {address + 4 + 4 * _signed(word) for address in range(function, end, 4) if _branches(word := self.word(address))}

        def step(address: int) -> None:
            word = self.word(address)
            operation, source, target = word >> 26, word >> 21 & 31, word >> 16 & 31
            value = None
            if operation == _LUI:
                value = self.upper(address)
            elif operation == _ADDIU and source in known:
                value = known[source] + _signed(word)
            elif operation == 0 and word & 63 in (0x21, 0x25) and 0 in (source, target):  # move
                value, target = known.get(source or target), word >> 11 & 31
            elif operation in (0, 28, 31):
                target = word >> 11 & 31 or target
            elif not (8 <= operation < 16 or 32 <= operation < 40 or operation in (16, 17, 18)):
                return  # writes no register of these
            if target:
                known.pop(target, None)
                if value is not None:
                    known[target] = value

        done = False
        for address in range(function, end, 4):
            if done:
                done = False
                continue
            if address in met:
                known = {0: 0}
            operation = self.word(address) >> 26
            if operation in (_J, _JAL):
                step(address + 4)  # the instruction after a jump runs before it
                done = True
                yield self.target(self.word(address)), dict(known)
                known = {register: value for register, value in known.items() if register == 0 or 16 <= register < 24 or register == 30}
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


def _branches(word: int) -> bool:
    operation = word >> 26
    return operation in (1, 4, 5, 6, 7, 20, 21, 22, 23) or operation in (17, 18) and word >> 21 & 31 == 8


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


def starts_of_tables(text: str) -> list[int]:
    """The method tables that the sources use (config/globals.tsv)."""
    return [int(line.split("\t")[0], 16) for line in text.splitlines() if "\tmethods_" in line]


def methods(program: Program, tables: Collection[int]) -> dict[int, list[int]]:
    """The functions of each table: it goes on until a word that points to no function, or until another table starts."""
    starts, out = set(tables), {}
    for table in sorted(starts):
        at = table if table in program.pointers else table + 4  # the first word can be how far the whole object is
        out[table] = []
        while at in program.pointers and (at == table or at not in starts):
            out[table].append(program.pointers[at])
            at += 4
    return out


def _line(name: str, parents: Mapping[str, str]) -> list[str]:
    """The class, its parent, the parent of that one..."""
    out = []
    while name in parents:
        out.append(name)
        name = parents[name]
    return out


def owners(tables: Mapping[int, Sequence[int]], classes: Mapping[int, GameClass]) -> dict[int, str]:
    """The class of each function: the highest one that has it, when all the others that have it come from that one. A function that two
    children share and their parent does not have belongs to neither."""
    parents = {c.name: c.parent for c in classes.values()}
    having: dict[int, dict[str, None]] = defaultdict(dict)
    for table, functions in tables.items():
        if table in classes:
            for function in functions:
                having[function][classes[table].name] = None
    out = {}
    for function, names in having.items():
        if (highest := next((name for name in names if all(name in _line(one, parents) for one in names)), None)) is not None:
            out[function] = highest
    return out


_DEFINITION = re.compile(r"^GT_FUNCTION\(0x(\w{8})u, \w+, \w+, \(Game &game, (?:Ptr<[\w:]+>|u32) (\w+)[^\n]*\) \{$(.*?)^\}", re.M | re.S)


def builders(sources: Iterable[str], classes: Mapping[int, GameClass]) -> dict[int, str]:
    """The constructors and destructors: they put a method table at the start of the object they receive. Both also put the ones of the parents, so
    the class is the lowest of those."""
    parents, out = {c.name: c.parent for c in classes.values()}, {}
    by_table = {f"{address:08X}": c.name for address, c in classes.items()} | {f"of_{c.name}": c.name for c in classes.values()}  # config/global_names.tsv
    for text in sources:
        for address, first, body in _DEFINITION.findall(text):
            objects = "|".join([first, *re.findall(rf"\bPtr<[\w:]+> (\w+) = {first};", body)])
            put = re.findall(rf"\b(?:{objects})->f0 = (?:pointer_cast<[\w:]+>\()?methods_(\w+)|\b\w+\(game, (?:{objects}), methods_(\w+)", body)
            names = {name for one, other in put if (name := by_table.get(one or other)) is not None}
            if (lowest := next((name for name in names if names <= set(_line(name, parents))), None)) is not None:
                out[int(address, 16)] = lowest
    return out


def joined(in_tables: Mapping[int, str], built: Mapping[int, str]) -> dict[int, str]:
    """`owners` and `builders` together. Where they differ the table is right: the compiler took the write of the own table out of some destructors, and what is left is
    the one of the parent. So when a class is the parent of such a one, a function that is in no table and puts its table can be of either: nothing is said of it."""
    either = {name for function, name in built.items() if in_tables.get(function, name) != name}
    return {function: name for function, name in built.items() if name not in either} | dict(in_tables)


def registered_for(names: Mapping[int, Name], classes: Mapping[int, GameClass]) -> dict[int, str]:
    """What the game registers with a text for one of its classes (tools/registered.py)."""
    known = {c.name for c in classes.values()}
    return {address: n.owner for address, n in names.items() if n.kind == "game" and n.owner in known}


def classes_of_functions(program: Program, classes: Mapping[int, GameClass], sources: Iterable[str], globals_table: str) -> dict[int, str]:
    """Function -> its class, for all the game."""
    in_tables = owners(methods(program, {*starts_of_tables(globals_table), *classes}), classes)
    said = registered_for(names_table.read_table(names_table.TABLE.read_text()), classes)
    return said | joined(in_tables, builders(sources, classes))


# --- one struct for each class ---------------------------------------------------------------------------------------------


def lines_by_hand(classes: Mapping[int, GameClass], whose: Mapping[int, str], types: Types) -> tuple[list[str], list[str]]:
    """The lines for config/types_by_hand.tsv: the struct that most functions of a class receive as their object is the one of the class. Then what is left
    without one and why: nothing is guessed."""
    named, parents = {c.name: c for c in classes.values()}, {c.name: c.parent for c in classes.values()}
    receive: dict[str, list[int]] = defaultdict(list)
    for (function, number), struct_name in sorted(types.parameters.items()):
        if number == 0 and function in whose and struct_name.startswith("Object_"):
            receive[struct_name].append(function)
    of_a_class: dict[str, list[str]] = defaultdict(list)
    left = []
    for struct_name, functions in receive.items():
        names = {whose[function] for function in functions}
        highest = next((name for name in names if all(name in _line(one, parents) for one in names)), None)
        if highest is None:
            left.append(f"{struct_name}: of {', '.join(sorted(names))}")
        elif (end := max((at + types.bytes_of(f.kind) for at, f in types.classes[struct_name].fields.items()), default=0)) > named[highest].size:
            left.append(f"{struct_name}: {end:#x} bytes, and {highest} has {named[highest].size:#x}")
        else:
            of_a_class[highest].append(struct_name)
    lines = []
    for name, structs in sorted(of_a_class.items()):
        others = sorted(structs, key=lambda one: (-len(receive[one]), one))
        if name not in types.classes:
            first = others.pop(0)
            lines.append(f"class\t{receive[first][0]:08X}.0\t{name}\t{named[name].size:#x}\tthe class of the table {named[name].table:08X} (config/classes.tsv)")
        left += [f"{one}: another struct of {name} ({len(receive[one])} methods)" for one in others]
    return lines, left


def joins(classes: Mapping[int, GameClass], whose: Mapping[int, str], types: Types) -> tuple[list[str], list[str]]:
    """The `join` lines for config/types_by_hand.tsv: every other struct that the functions of a class receive as their object, when it says nothing else of a
    place than the struct of the class. The ones of more functions go first, and count for the next. Then the others and why."""
    sizes, parents = {c.name: c.size for c in classes.values()}, {c.name: c.parent for c in classes.values()}
    receive: dict[str, list[int]] = defaultdict(list)
    of: dict[str, int] = {}
    for (function, number), struct_name in sorted(types.parameters.items()):
        if number == 0 and struct_name in sizes:
            of.setdefault(struct_name, function)
        elif number == 0 and function in whose and struct_name.startswith("Object_"):
            receive[struct_name].append(function)
    fields = {name: {at: f.kind for at, f in types.classes[name].fields.items()} for name in of}
    lines, left = [], []
    for struct_name, functions in sorted(receive.items(), key=lambda one: (-len(one[1]), one[0])):
        names = {whose[function] for function in functions}
        highest = next((name for name in names if all(name in _line(one, parents) for one in names)), None)
        mine = {at: f.kind for at, f in types.classes[struct_name].fields.items()}
        end = max((at + types.bytes_of(kind) for at, kind in mine.items()), default=0)
        if highest is None:
            left.append(f"{struct_name}: of {', '.join(sorted(names))}")
        elif highest not in of:
            left.append(f"{struct_name}: {highest} has no struct")
        elif end > sizes[highest]:
            left.append(f"{struct_name}: {end:#x} bytes, and {highest} has {sizes[highest]:#x}")
        elif against := next(((at, kind, there) for at, kind in mine.items() for place, there in fields[highest].items()
                              if (at, kind) != (place, there) and at < place + types.bytes_of(there) and place < at + types.bytes_of(kind)), None):
            left.append(f"{struct_name}: {against[1]} at {against[0]:#x}, where {highest} has {against[2]}")
        else:
            fields[highest] |= mine
            lines.append(f"join\t{of[highest]:08X}.0\t{functions[0]:08X}.0\tboth receive an object of {highest}, and no field of one says something else of the other")
    return lines, left


def changed_by(lines: Iterable[str], before: Types, after: Types) -> list[str]:
    """The joins after which a struct does not have one of its fields, or has it of another kind: it is in something bigger that the other one has there.
    When only the struct of a class loses something, all the joins of that class."""
    def shape(types: Types, kind: str) -> str:
        name = kind.split("[")[0].lstrip("*")
        return kind.replace(name, "struct") if name in types.classes else kind

    def loses(line: str, column: int) -> bool:
        at = int(line.split("\t")[column][:8], 16), 0
        now = after.classes[after.parameters[at]].fields
        return any(place not in now or shape(before, f.kind) != shape(after, now[place].kind) for place, f in before.classes[before.parameters[at]].fields.items())

    lines = list(lines)
    return [line for line in lines if loses(line, 2)] or [line for line in lines if loses(line, 1)]


def with_lines(text: str, lines: Sequence[str]) -> str:
    return "".join(f"{line}\n" for line in [*(one for one in text.splitlines() if not one.startswith("class\t")), *lines])


def renamed(before: Types, after: Types, asked: Collection[str], together: Collection[str] = ()) -> dict[str, str]:
    """The structs that have another name now. Only the ones asked for and what is inside them can: anything else is an error.
    `together`: the ones that may be one struct now, with the fields of all, and so may what they have inside or point to."""
    out: dict[str, str] = {}
    together, reached = set(), list(together)
    while reached:
        if (one := reached.pop()) not in together and one in before.classes:
            together.add(one)
            reached += [f.kind.split("[")[0].lstrip("*") for f in before.classes[one].fields.values()]
    pending = [(before.parameters[at], after.parameters.get(at, "nothing")) for at in before.parameters] + [(before.results[at], after.results.get(at, "nothing")) for at in before.results]
    while pending:
        old, new = pending.pop()
        if old in out or old not in before.classes:
            if out.get(old, old) != new:
                raise ValueError(f"{old}: {out.get(old, old)} in one place and {new} in another")
            continue
        out[old] = new
        if new not in after.classes or old != new and old not in together and not any(new == one or new.startswith(f"{one}_") for one in asked):
            raise ValueError(f"{old} is {new} now, and nobody asked for that")
        was, now = before.classes[old].fields, after.classes[new].fields
        if was.keys() != now.keys() and not (old in together and was.keys() <= now.keys()):
            raise ValueError(f"{old}: its fields are not the same")
        for at, one in was.items():
            (kind, *many), (kind_now, *many_now) = one.kind.split("["), now[at].kind.split("[")
            same = kind.lstrip("*") in before.classes or kind == kind_now
            if not same or many != many_now or kind.startswith("*") != kind_now.startswith("*"):
                raise ValueError(f"{old} at {at:#x}: {one.kind} is {now[at].kind} now")
            pending.append((kind.lstrip("*"), kind_now.lstrip("*")))
    met: dict[str, set[int]] = defaultdict(set)
    for old in out.keys() & together:
        met[out[old]] |= before.classes[old].fields.keys()
    for new, places in met.items():
        if extra := after.classes[new].fields.keys() - places:
            raise ValueError(f"{new} has a field at {min(extra):#x} that nobody had")
    many = Counter(new for old, new in out.items() if old not in together) + Counter(met.keys())
    if twice := next((new for new, count in many.items() if count > 1), None):
        raise ValueError(f"{', '.join(sorted(old for old, new in out.items() if new == twice))}: all are {twice} now")
    return {old: new for old, new in out.items() if old != new}


def name_structs(program: Program, table: Mapping[int, GameClass], elf: Path, join: bool = False) -> list[str]:  # pragma: no cover - over the whole game, more than a minute
    """`join`: also the other structs of each class. Writes the lines by hand, the table of structs, the headers and the sources."""
    paths = [path for folder in ("src", "host", "include/gt/game", "include/gt/globals", "tests") for path in sorted(Path(folder).rglob("*.[ch]pp"))]
    sources = [path.read_text() for path in sorted(Path("src").rglob("*.cpp"))]
    before = load_types(TYPES)
    whose = classes_of_functions(program, table, sources, GLOBALS.read_text())
    for_scripts = {address for address, n in names_table.read_table(names_table.TABLE.read_text()).items() if n.kind == "game" and ": the function that " not in n.evidence}
    whose = {address: name for address, name in whose.items() if address not in for_scripts}  # what they receive first is where to leave the answer
    lines, left = joins(table, whose, before) if join else lines_by_hand(table, whose, before)
    now = BY_HAND.read_text()
    while True:
        by_hand = now + "".join(f"{line}\n" for line in lines) if join else with_lines(
            now, sorted({*(line for line in now.splitlines() if line.startswith("class\t")), *lines}, key=lambda line: line.split("\t")[2]))
        with tempfile.TemporaryDirectory() as folder:  # nothing is written before all is known to be right
            trial = Path(folder) / BY_HAND.name
            trial.write_text("".join(line for line in by_hand.splitlines(keepends=True) if not join or not line.startswith("field\t")))  # a field that is lost has no place for its name
            after = compute(trial, Rodata.from_elf(elf.read_bytes()))
            if not join or not (wrong := changed_by(lines, before, after)):
                trial.write_text(by_hand)
                after = compute(trial, Rodata.from_elf(elf.read_bytes()))
                break
        lines = [line for line in lines if line not in wrong]
        left += [f"{before.parameters[int(line.split(chr(9))[2][:8], 16), 0]}: with it a field is lost in {after.parameters[int(line.split(chr(9))[1][:8], 16), 0]}" for line in wrong]
    if join:
        one_of = lambda line, at: before.parameters[int(line.split("\t")[at][:8], 16), 0]  # noqa: E731
        changes = renamed(before, after, {one_of(line, 1) for line in lines}, {one_of(line, at) for line in lines for at in (1, 2)})
    else:
        changes = renamed(before, after, {line.split("\t")[2] for line in lines})
    BY_HAND.write_text(by_hand)
    TYPES.write_text(write_table(after))
    for path in [*paths, GLOBALS]:
        if (new := rename(old := path.read_text(), changes)) != old:
            path.write_text(new)
    types_header.main([])
    signature_header.main([])
    return [*left, f"{len(changes)} structs have another name"]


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
    what.add_argument("--structs", action="store_true", help="gives each class its struct: config/types_by_hand.tsv, config/types.tsv, the headers and the sources")
    what.add_argument("--join", action="store_true", help="joins the other structs that the functions of each class receive to the one of the class")
    parser.add_argument("--table", type=Path, default=TABLE)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    if args.structs or args.join:  # pragma: no cover
        print("\n".join(name_structs(load_program(args.elf, args.functions), read_table(args.table.read_text()), args.elf, args.join)))
        return 0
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
