"""Names for the functions that many classes have in the same shape: the same instructions with other constants.

`config/shapes.tsv` has a line for each shape: an example, the word that one of the functions it calls has in its name, and the word for this one. The class is the one of the
function called. The constructors come from the program: what is called with new memory, puts the table of a class in it, and the memory has the size of that class.
`--write` adds them to `config/names.tsv`; then `tools.names --write` puts them in the sources.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import defaultdict
from collections.abc import Collection, Iterable, Mapping, Sequence
from dataclasses import dataclass, replace
from pathlib import Path

from tools.classes import TABLE as CLASSES, GameClass, Program, _words, load_program, read_table as read_classes
from tools.names import TABLE, Name, read_table, table_text
from tools.registered import older_names, tables_put

RULES = Path("config/shapes.tsv")
ALLOCATE = frozenset({0x08A5BC20})  # allocate_memory(bytes, alignment)


@dataclass(frozen=True)
class Rule:
    example: int
    calls: str
    word: str
    evidence: str


def read_rules(text: str) -> list[Rule]:
    out = []
    for number, line in enumerate(text.splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        columns = line.split("\t")
        if len(columns) != 4 or not all(columns) or not re.fullmatch(r"[0-9A-F]{8}", columns[0]):
            raise ValueError(f"line {number}: example, calls, word and evidence")
        out.append(Rule(int(columns[0], 16), *columns[1:]))
    return out


def shape(words: Sequence[int]) -> tuple[int, ...]:
    """Without where the calls go and the constants. Branches stay, for they say how the function is made, and so does which side of a pointer received something is."""
    addresses = {word >> 16 & 31 for word in words if word >> 26 == 15}

    def one(word: int) -> int:
        operation, base = word >> 26, word >> 21 & 31
        if operation == 9 and 4 <= base < 8 and base not in addresses:
            return word & 0xFFFF8000
        return word & 0xFC000000 if operation in (2, 3) else word & 0xFFFF0000 if 8 <= operation < 16 or operation >= 32 else word

    return tuple(map(one, words))


def _numbered(found: Iterable[Name], taken: Collection[str]) -> list[Name]:
    """A second function with the same name gets _2."""
    out, used = [], set(taken)
    for name in found:
        n, first = 1, name
        while name.identifier in used:
            n += 1
            name = replace(first, name=f"{first.name}_{n}")
        used.add(name.identifier)
        out.append(name)
    return out


def _taken(table: Mapping[int, Name], others: Mapping[int, str]) -> set[str]:
    return {n.identifier for n in table.values()} | {name.replace("::", "_") for name in others.values()}


def by_shape(program: Program, rules: Sequence[Rule], table: Mapping[int, Name], others: Mapping[int, str]) -> list[Name]:
    """`others`: the older names. A rule can use the names that another one gives, wherever it is in the list."""
    for rule in rules:
        if rule.example not in program.functions:
            raise ValueError(f"{rule.example:08X} is no function")
    same: dict[tuple[int, ...], list[int]] = defaultdict(list)
    wanted = {shape(_words(program, rule.example)) for rule in rules}
    for function in sorted(program.functions):
        if (made := shape(_words(program, function))) in wanted:
            same[made].append(function)
    table, out = dict(table), []
    while True:
        found = {}
        for rule in rules:
            for function in same[shape(_words(program, rule.example))]:
                if function in table or function in others or function in found:
                    continue
                called = {t: table[t] for t, _ in program.calls(function) if t in table and re.fullmatch(rf"{rule.calls}(_\d+)?", table[t].name) and table[t].owner != "-"}
                if len({n.owner for n in called.values()}) == 1:
                    first = next(iter(called))
                    found[function] = Name(function, rule.word, called[first].owner, "ours", f"{rule.evidence}; it calls {first:08X}, and has the shape of {rule.example:08X}")
        if not found:
            return out
        new = _numbered((found[a] for a in sorted(found)), _taken(table, others))
        table |= {n.address: n for n in new}
        out += new


def constructors(program: Program, classes: Mapping[int, GameClass], allocate: Collection[int], others: Collection[int]) -> list[Name]:
    """What is called with memory that was just asked for, whose last table is the one of a class with that size."""
    sizes: dict[int, set[int | None]] = defaultdict(set)
    for function in program.functions:
        calls = list(program.calls(function))
        for (asks, known), (called, _) in zip(calls, calls[1:], strict=False):
            if asks in allocate and called in program.functions:
                sizes[called].add(known.get(4))
    out = []
    for function, asked in sorted(sizes.items()):
        a_class = classes.get(([None, *tables_put(program, function)])[-1] or 0)
        if function not in others and a_class and asked - {None} == {a_class.size}:
            out.append(Name(function, "construct", a_class.name, "ours", f"called with {a_class.size} bytes of new memory, the size of the class, and puts the table {a_class.table:08X} in it"))
    return out


def members(program: Program, table: Mapping[int, Name], others: Collection[int]) -> list[Name]:
    """What the function that fills a class goes on in: it registers the attributes and the methods."""
    out = []
    for address, name in table.items():
        if name.name == "fill_class":
            called = [t for t, _ in program.calls(address)]
            if len(called) == 1 and called[0] in program.functions and called[0] not in others and called[0] not in table:
                out.append(Name(called[0], "register_members", name.owner, "ours", f"what {address:08X}, that fills the class, goes on in: it registers its name, its parent and its members"))
    return out


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.shape_names", description=__doc__.splitlines()[0])
    parser.add_argument("--write", action="store_true", help="put them in config/names.tsv; without it, count them")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    table, others, program = read_table(TABLE.read_text()), older_names(), load_program(args.elf, args.functions)
    new = _numbered(constructors(program, read_classes(CLASSES.read_text()), ALLOCATE, {*table, *others}) + members(program, table, others), _taken(table, others))
    table |= {n.address: n for n in new}
    shaped = by_shape(program, read_rules(RULES.read_text()), table, others)
    table |= {n.address: n for n in shaped}
    count: dict[str, int] = defaultdict(int)
    for n in [*new, *shaped]:
        count[re.sub(r"_\d+$", "", n.name)] += 1
    print(", ".join(f"{word} {n}" for word, n in count.items()))
    print(f"{len(new) + len(shaped)} not in the table")
    if args.write:
        TABLE.write_text(table_text(dict(sorted(table.items()))))
    return 0


if __name__ == "__main__":
    sys.exit(main())
