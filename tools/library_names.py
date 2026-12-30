"""The methods of the classes of the C++ library, from the type names that the program keeps.

The word before a method table points to the type, and the type to its name (`St9exception`). `config/library_places.tsv` says which method the public library has in each place.
`--write` adds them to `config/names.tsv`, also over a `Class_ADDRESS`; then `tools.names --write` puts them in the sources.
"""

from __future__ import annotations

import argparse
import re
import struct
import sys
from collections import defaultdict
from collections.abc import Collection, Mapping, Sequence
from dataclasses import replace
from pathlib import Path

from tools.classes import Program, load_program
from tools.equiv.tables import Rodata
from tools.family_members import _sections
from tools.names import TABLE, Name, read_table, table_text
from tools.progress import LOAD_BASE
from tools.registered import older_names
from tools.shape_names import _numbered, _taken

LIBRARY = Path("config/library_places.tsv")
_TYPE = re.compile(rb"(?:N|S[a-z]|\d)\w*\d\w*")
_POINTER = 2  # R_MIPS_32


def tables_of(memory: bytes, pointers: Mapping[int, int], functions: Collection[int]) -> dict[int, str]:
    """The first method table of each type -> its name. `memory`: the program as it is loaded; `pointers`: where it has addresses -> what the loader adds to each."""
    def word(at: int) -> int:
        return struct.unpack_from("<I", memory, at)[0]

    def follow(at: int) -> int | None:
        return word(at) + pointers[at] if at in pointers and 0 <= word(at) + pointers[at] < len(memory) else None

    out = {}
    for at in pointers:
        if at < 4 or follow(at + 4) not in functions or word(at - 4) != 0:
            continue
        kind = follow(at)
        if kind is None or follow(kind) is None or (text := follow(kind + 4)) is None:
            continue
        name = memory[text:memory.index(b"\0", text)]
        if _TYPE.fullmatch(name):
            out[at + 4 + LOAD_BASE] = name.decode()
    return dict(sorted(out.items()))


def read_library(text: str) -> dict[tuple[str, int], tuple[str, str]]:
    """Type and place -> class and method."""
    out = {}
    for number, line in enumerate(text.splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        columns = line.split("\t")
        if len(columns) != 4 or not all(columns) or int(columns[1], 16) % 4:
            raise ValueError(f"line {number}: type, place, class and method")
        out[columns[0], int(columns[1], 16)] = columns[2], columns[3]
    return out


def names_of(program: Program, tables: Mapping[int, str], library: Mapping[tuple[str, int], tuple[str, str]], others: Collection[int]) -> list[Name]:
    met: dict[int, list[tuple[str, str, int, int, str]]] = defaultdict(list)
    for (kind, place), (owner, method) in library.items():
        for table, name in tables.items():
            if name == kind and (function := program.pointers.get(table + place)) in program.functions and function not in others:
                met[function].append((owner, method, table, place, kind))
    out = []
    for function, many in sorted(met.items()):
        if len({(owner, method) for owner, method, *_ in many}) == 1:
            owner, method, table, place, kind = min(many, key=lambda one: one[2])
            out.append(Name(function, method, owner, "library", f"libstdc++: place {place:02X} of the method table {table:08X}, whose type is called {kind}"))
    return _numbered(out, ())


def known_classes(table: Mapping[int, Name], tables: Mapping[int, str], library: Mapping[tuple[str, int], tuple[str, str]]) -> dict[int, Name]:
    """The names that say Class_ADDRESS for a table whose class is known now."""
    owners = {f"Class_{at:08X}": library[kind, 0][0] for at, kind in tables.items() if (kind, 0) in library}
    return {address: replace(n, owner=owners[n.owner]) for address, n in table.items() if n.owner in owners}


def loaded(elf: bytes) -> tuple[bytes, dict[int, int]]:  # pragma: no cover - the real program
    """What `tables_of` wants."""
    rodata = Rodata.from_elf(elf)
    parts = [(s[3], elf[s[4]:s[4] + s[5]]) for _, s in _sections(elf) if s[3] and s[1] != 8]
    memory = bytearray(max(start + len(part) for start, part in parts) + 4)
    for start, part in parts:
        memory[start:start + len(part)] = part
    return bytes(memory), {at: rodata.segments[info >> 16 & 0xFF] for at, info in rodata.relocs.items() if info & 0xFF == _POINTER and at + 4 <= len(memory)}


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.library_names", description=__doc__.splitlines()[0])
    parser.add_argument("--write", action="store_true", help="put them in config/names.tsv; without it, count them")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    table, others, program = read_table(TABLE.read_text()), older_names(), load_program(args.elf, args.functions)
    tables = tables_of(*loaded(args.elf.read_bytes()), {a - LOAD_BASE for a in program.functions})
    library = read_library(LIBRARY.read_text())
    kept = {a: n for a, n in table.items() if not n.owner.startswith("Class_")}
    found = names_of(program, tables, library, {*kept, *others})
    found = _numbered(found, _taken(kept, others))
    parts = known_classes({a: n for a, n in table.items() if a not in {f.address for f in found}}, tables, library)
    found += _numbered(parts.values(), _taken(kept, others) | {n.identifier for n in found})
    print(f"{len(tables)} tables of the library, {len(found)} names not in the table, {sum(n.address in table for n in found)} of them of a Class_ADDRESS")
    if args.write:
        TABLE.write_text(table_text(dict(sorted((table | {n.address: n for n in found}).items()))))
    return 0


if __name__ == "__main__":
    sys.exit(main())
