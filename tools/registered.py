"""The functions that the game registers with a name, and the ones that every class of its scripts has.

`config/names.tsv` gets a line for each (`--write`; `tools.names --write` then puts them in the sources). The text of the game is the name of an attribute or a method;
what makes, fills or gives a class has our word for it, with the class in front. What the code does not say for certain is listed and gets no name.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter, defaultdict
from collections.abc import Collection, Iterable, Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools.classes import CLASS_OF_A_RECORD, ENLIST, GET_CLASS, Program, load_program
from tools.names import TABLE, Name, read_table, table_text
from tools.signature_header import SYMBOLS

METHOD, ATTRIBUTE = "method", "attribute"
# register(owner, name, handler, ...): each keeps the handler under that name for the scripts
REGISTRARS = {0x08B87108: METHOD, 0x08B86FB0: METHOD, 0x08B878E8: ATTRIBUTE, 0x08B8D51C: ATTRIBUTE}


@dataclass(frozen=True)
class Handler:
    address: int
    text: str
    at: int  # where the text is
    kind: str
    by: int  # the function that registers it


def handlers(program: Program) -> list[Handler]:
    """In the order of the program. Left out: a call whose name or handler the code does not say."""
    out = []
    for function in program.functions:
        for called, known in program.calls(function):
            if called in REGISTRARS and known.get(6) in program.functions and 5 in known and (text := program.text(known[5])):
                out.append(Handler(known[6], text, known[5], REGISTRARS[called], function))
    return out


def owners_beside(found: Iterable[Handler], others: Mapping[int, str]) -> dict[int, str]:
    """For each function that registers: the one owner of all that it registers and has a name already."""
    beside: dict[int, set[str]] = defaultdict(set)
    for h in found:
        if h.address in others:
            beside[h.by].add(others[h.address].rpartition("::")[0])
    return {by: next(iter(owners)) for by, owners in beside.items() if len(owners) == 1 and not next(iter(owners)).startswith("adhoc_init")}


def parts(program: Program, known: Mapping[int, str], wanted: Collection[int]) -> dict[int, str]:
    """The owner of each wanted function: the one of those that call it, when they all have the same."""
    owners: dict[int, set[str]] = defaultdict(set)
    for function in program.functions:
        for called, _ in program.calls(function):
            if called in wanted:
                owners[called].add(known.get(function, ""))
    return {function: next(iter(many)) for function, many in owners.items() if len(many) == 1 and "" not in many}


def lines(found: Sequence[Handler], filled: Mapping[int, str], others: Mapping[int, str]) -> tuple[list[Name], list[tuple[int, str]]]:
    """`filled`: the class that each function fills; `others`: address -> `Owner::name` of the older tables. Gives the names, and what is left with why."""
    beside = owners_beside(found, others)
    of: dict[int, list[Handler]] = defaultdict(list)
    for h in found:
        if h.address not in others:
            of[h.address].append(h)
    names, left = {}, []
    for address, many in sorted(of.items()):
        owners = {filled.get(h.by) or beside.get(h.by, "") for h in many}
        first, texts = many[0], list(dict.fromkeys(h.text for h in many))
        if len(owners) != 1 or "" in owners:
            left.append((address, f"{', '.join(texts)}: registered for {', '.join(sorted(o or 'nobody known' for o in owners))}"))
        elif not re.fullmatch(r"[A-Za-z]\w*", first.text):
            left.append((address, f"{first.text!r} is no name"))
        else:
            (owner,) = owners
            also = "".join(f"; also {text}" for text in texts[1:])
            names[address] = (Name(address, first.text, owner, "game", f"the text at {first.at:08X}, an {first.kind} that {first.by:08X} registers for {owner}{also}".replace("an method", "a method")), first.kind)
    taken = Counter(n.identifier for n, _ in names.values()) + Counter(name.replace("::", "_") for name in others.values())
    return [n if taken[n.identifier] == 1 else Name(n.address, f"{n.name}_{kind}", n.owner, n.kind, n.evidence) for n, kind in names.values()], left


def roles(records: Iterable[tuple[int, str, int, int, int, int]], given: Mapping[str, int], methods: Mapping[str, int], others: Mapping[int, str]) -> list[Name]:
    """`records`: record, class, who enlists it, and what makes, fills and forgets it. `given`, `methods`: what gives each class, alone and as a method."""
    out: list[Name] = []
    for record, name, enlists, makes, fills, forgets in records:
        said = f"in the record {record:08X} of the class, by ClassRecord_enlist"
        for address, word, evidence in (
                (enlists, "enlist_class", f"calls ClassRecord_enlist for the record {record:08X}"), (makes, "make_class", f"the first function {said}"),
                (fills, "fill_class", f"the second function {said}"), (forgets, "forget_class", f"the third function {said}"),
                (given.get(name), "the_class", f"gives the word {record + CLASS_OF_A_RECORD:08X}, where the class is kept"),
                (methods.get(name), "get_class", f"place {GET_CLASS:02X} of the method table: the class that the object says, or this one")):
            if address and address not in others:
                out.append(Name(address, word, name, "ours", evidence))
    many = Counter(n.address for n in out)
    return [n for n in out if many[n.address] == 1]


def of_the_game(program: Program, others: Mapping[int, str]) -> tuple[list[Name], list[tuple[int, str]]]:  # pragma: no cover - the real program, in the test of the table
    records = []
    for function in program.functions:
        for called, known in program.calls(function):
            if called == ENLIST:
                records.append((known[4], program.text(known[5]) or "", function, known[7], known[8], known[9]))
    seen: dict[int, set[str]] = defaultdict(set)
    for _, name, _, _, fills, _ in records:
        for function in {fills, *(called for called, _ in program.calls(fills) if called in program.functions)}:
            seen[function].add(name)
    filled = {function: next(iter(names)) for function, names in seen.items() if len(names) == 1}
    kept = {record + CLASS_OF_A_RECORD: name for record, name, *_ in records}
    given: dict[str, list[int]] = defaultdict(list)
    for function, size in program.functions.items():
        if size == 12 and (name := kept.get(program.given(function) or 0)):
            given[name].append(function)
    methods: dict[str, set[int]] = defaultdict(set)
    for method in set(program.pointers.values()):
        if (program.word(method), program.word(method + 4)) == (0x8C82000C, 0x14400003) and program.word(method + 12) >> 26 == 2:
            if name := kept.get(program.given(program.target(program.word(method + 12))) or 0):
                methods[name].add(method)
    one = lambda many: {name: next(iter(where)) for name, where in many.items() if len(where) == 1}  # noqa: E731
    found = handlers(program)
    known = owners_beside(found, others) | filled
    filled = parts(program, known, {h.by for h in found} - set(known)) | filled
    names, left = lines(found, filled, others)
    taken = {n.address for n in names} | set(others)
    return names + [n for n in roles(records, one(given), one(methods), others) if n.address not in taken], left


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.registered", description=__doc__.splitlines()[0])
    parser.add_argument("--write", action="store_true", help="put them in config/names.tsv; without it, count them")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    table = read_table(TABLE.read_text())
    program = load_program(args.elf, args.functions)
    older = {int(m[2], 16): m[1] for m in re.finditer(r"^(\S+) = 0x([0-9A-F]{8});(?!.*config/names\.tsv)", SYMBOLS.read_text(), re.MULTILINE)}
    names, left = of_the_game(program, older)
    new = {n.address: n for n in names if n.address not in table}
    print("\n".join(f"{address:08X} {why}" for address, why in left))
    print(f"{len(names)} names ({sum(n.kind == 'game' for n in names)} of the game), {len(new)} not in the table, {len(left)} left")
    if args.write:
        TABLE.write_text(table_text(dict(sorted((table | new).items()))))
    return 0


if __name__ == "__main__":
    sys.exit(main())
