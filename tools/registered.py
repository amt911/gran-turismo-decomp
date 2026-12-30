"""The functions that the game registers with a name, and the ones that every class of its scripts has.

`config/names.tsv` gets a line for each (`--write`; `tools.names --write` then puts them in the sources). The text of the game is the name of an attribute or a method;
what makes, fills or gives a class has our word for it, with the class in front. What the code does not say for certain is listed and gets no name.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter, defaultdict
from collections.abc import Collection, Iterable, Iterator, Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools.classes import CLASS_OF_A_RECORD, ENLIST, GET_CLASS, GLOBALS, Program, load_program, starts_of_tables
from tools.classes import TABLE as CLASSES, read_table as read_classes
from tools.names import TABLE, Name, read_table, table_text
from tools.signature_header import SYMBOLS

FREES = frozenset({0x08A5BC54, 0x08A5BB84, 0x08B93554, 0x08B64654})  # free_memory, its two copies and operator_delete
PLACES = Path("config/class_places.tsv")
ENLIST_SETTING = 0x0897D534  # the same as ClassRecord_enlist for a plain object of settings: MTextSetting and MMovieSetting
METHOD, ATTRIBUTE = "method", "attribute"
READS, WRITES = "get", "set"  # the two functions of an attribute, when each is registered as what it is
LOADS = "load"  # the function that takes a property of a class from the file of a screen
SAID = {METHOD: ("a method", ""), ATTRIBUTE: ("an attribute", ""), READS: ("an attribute", ": the function that reads it"),
        WRITES: ("an attribute", ": the function that writes it"), LOADS: ("a property", ": the function that loads it")}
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


def by_pairs(program: Program, enlist: Collection[int] = ()) -> list[Handler]:
    """What is registered with C++ pointers to methods: register(owner, name, &pair) for a method, register(owner, name, &reads, &writes) for an attribute.

    `enlist`: the functions that enlist a class. What they register is no method: each takes from a stream one property of the object.
    A pair is a function and a number, in the read-only data; the program copies it to the stack and gives where it is there."""
    out = []
    for function, size in program.functions.items():
        if any(program.word(address) >> 26 == 3 for address in range(function, function + size, 4)):
            out += [Handler(address, text, at, kind, function) for text, at, pairs in _registered_pairs(program, function)
                    for address, kind in zip(pairs, (READS, WRITES) if len(pairs) == 2 else (LOADS if function in enlist else METHOD,), strict=True)]
    return out


def _registered_pairs(program: Program, function: int) -> Iterator[tuple[str, int, list[int]]]:
    known: dict[int, int] = {0: 0}
    places: dict[int, int] = {}  # register -> where in the stack it points
    loaded: dict[int, int] = {}  # register -> the function that it has from a pair
    stack: dict[int, int] = {}

    def step(address: int) -> None:
        word = program.word(address)
        operation, source, target = word >> 26, word >> 21 & 31, word >> 16 & 31
        offset = (word & 0xFFFF) - (0x10000 if word & 0x8000 else 0)
        if operation in (40, 41, 43, 57):  # a store
            if source == 29:
                stack.pop(offset & ~3, None)
                if operation == 43 and target in loaded:
                    stack[offset] = loaded[target]
            return
        if operation in (2, 3, 4, 5, 6, 7, 20, 21, 22, 23):
            return
        value = place = pair = None
        if operation == 15:
            value = program.upper(address)
        elif operation == 9:
            value, place = known[source] + offset if source in known else None, offset if source == 29 else None
        elif operation == 35 and source in known:
            pair = program.pointers.get(known[source] + offset)
        elif operation == 0:
            if word & 63 in (0x21, 0x25) and 0 in (source, target):
                value = known.get(source or target)
            target = word >> 11 & 31
        for table, new in ((known, value), (places, place), (loaded, pair)):
            table.pop(target, None)
            if new is not None:
                table[target] = new
        known[0] = 0

    for address in range(function, function + program.functions[function], 4):
        step(address)
        if program.word(address - 4) >> 26 != 3 or address == function:
            continue
        pairs = [stack.pop(places[register]) for register in (6, 7) if places.get(register) in stack]  # the instruction after the call ran before it
        if pairs and 6 in places and 5 in known and (text := program.text(known[5])):
            yield text, known[5], pairs
        for table in (known, places, loaded):
            for register in [r for r in table if r and not 16 <= r < 24]:
                del table[register]


def newer(names: Iterable[Name], table: Mapping[int, Name]) -> dict[int, Name]:
    """What goes in the table: a function without a name, and a name of the game for one that a model named."""
    return {n.address: n for n in names if n.address not in table or n.kind == "game" and "(read by a model" in table[n.address].evidence}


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
            word = f"{first.kind}_{first.text}" if first.kind in (READS, WRITES, LOADS) else first.text
            what, does = SAID[first.kind]
            names[address] = Name(address, word, owner, "game", f"the text at {first.at:08X}, {what} that {first.by:08X} registers for {owner}{does}{also}"), first.kind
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


def read_places(text: str) -> dict[tuple[str, int], tuple[str, str]]:
    """Base class and place -> word and evidence."""
    out: dict[tuple[str, int], tuple[str, str]] = {}
    for number, line in enumerate(text.splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        columns = line.split("\t")
        if len(columns) != 4 or not all(columns) or int(columns[1], 16) % 4:
            raise ValueError(f"line {number}: base, place, word and evidence")
        base, place, word, evidence = columns
        if (base, int(place, 16)) in out:
            raise ValueError(f"line {number}: {base} {place} is there already")
        out[base, int(place, 16)] = word, evidence
    return out


def place_names(places: Mapping[tuple[str, int], tuple[str, str]], tables: Mapping[str, Mapping[int, int]], parents: Mapping[str, str], others: Collection[int]) -> list[Name]:
    """`tables`: class -> place -> method. A method that a child inherits has the name of the class it comes from."""
    def above(name: str) -> list[str]:
        out = [name]
        while (name := parents.get(name, "-")) != "-":
            out.append(name)
        return out

    met: dict[int, set[tuple[str, int]]] = defaultdict(set)  # method -> its own classes, and the places
    for name, methods in tables.items():
        for place, method in methods.items():
            highest = name
            for one in above(name)[1:]:
                if tables.get(one, {}).get(place) != method:
                    break
                highest = one
            met[method].add((highest, place))
    out = []
    for method, where in sorted(met.items()):
        ((owner, place), *more) = where
        meaning = next((places[base, place] for base in above(owner) if (base, place) in places), None)
        if not more and meaning and method not in others:
            out.append(Name(method, meaning[0], owner, "ours", f"place {place:02X} of the method table: {meaning[1]}"))
    return out


def tables_put(program: Program, function: int) -> Iterator[int | None]:
    """The method tables that a function puts in the object it receives, in order: at its start, where a0 or a copy of it points."""
    known, objects = {0: 0}, {4}
    for address in range(function, function + program.functions[function], 4):
        word = program.word(address)
        if program.word(address - 8) >> 26 == 3 and address - 8 >= function:  # a call came back: what it may use for itself is lost
            known = {register: value for register, value in known.items() if register == 0 or 16 <= register < 24}
            objects = {register for register in objects if 16 <= register < 24}
        operation, source, target, result = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
        if operation == 43:  # sw
            if source in objects and word & 0xFFFF == 0:
                yield known.get(target)
            continue
        value, copies = None, False
        if operation == 15:
            value = program.upper(address)
        elif operation == 9 and source in known:
            value = known[source] + (word & 0xFFFF) - (0x10000 if word & 0x8000 else 0)
        elif operation == 0 and word & 63 in (0x21, 0x25) and 0 in (source, target):
            value, copies, target = known.get(source or target), (source or target) in objects, result
        elif operation == 0:
            target = result
        elif operation in (2, 3, 4, 5, 6, 7, 20, 21, 22, 23, 57):  # a call, a branch or a store of a float
            continue
        objects.discard(target)
        known.pop(target, None)
        if copies:
            objects.add(target)
        if value is not None:
            known[target] = value


def destructors(program: Program, starts: Iterable[int], classes: Mapping[int, str], frees: Collection[int], others: Collection[int]) -> list[Name]:
    """The first two places of every method table, when they put that same table in the object. A class nobody knows is called by its table."""
    in_places = Counter(program.pointers.values())
    out = []
    for table in sorted(starts):
        for place, word in ((0, "destroy"), (4, "destroy_and_free")):
            function = program.pointers.get(table + place)
            if function not in program.functions or function in others or in_places[function] > 1 or next(tables_put(program, function), None) != table:
                continue
            if place and not any(called in frees for called, _ in program.calls(function)):
                continue
            out.append(Name(function, word, classes.get(table, f"Class_{table:08X}"), "ours",
                            f"place {place:02X} of the method table {table:08X}, which it puts in the object first{', and then it frees the object' if place else ''}"))
    return out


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
    enlisted: dict[int, set[str]] = defaultdict(set)
    for _, name, enlists, *_ in records:
        enlisted[enlists].add(name)
    for function in program.functions:
        for called, known in program.calls(function):
            if called == ENLIST_SETTING and 5 in known and (name := program.text(known[5])):
                enlisted[function].add(name)
    filled |= {function: next(iter(names)) for function, names in enlisted.items() if len(names) == 1 and function not in filled}
    found = [*handlers(program), *by_pairs(program, enlisted)]
    known = owners_beside(found, others) | filled
    filled = parts(program, known, {h.by for h in found} - set(known)) | filled
    names, left = lines(found, filled, others)
    taken = {n.address for n in names} | set(others)
    names += [n for n in roles(records, one(given), one(methods), others) if n.address not in taken]
    classes = read_classes(CLASSES.read_text())
    starts = sorted({*starts_of_tables(GLOBALS.read_text()), *classes})
    tables = {}
    for table, a_class in classes.items():
        end = next((start for start in starts if start > table), table + 0x1000)
        tables[a_class.name] = {at - table: program.pointers[at] for at in range(table, end, 4) if at in program.pointers}
    taken = {n.address for n in names} | set(others)
    names += place_names(read_places(PLACES.read_text()), tables, {c.name: c.parent for c in classes.values()}, taken)
    taken = {n.address for n in names} | set(others)
    return names + destructors(program, starts, {t: c.name for t, c in classes.items()}, FREES, taken), left


def older_names() -> dict[int, str]:  # pragma: no cover
    """config/symbol_addrs.txt without what comes from config/names.tsv."""
    return {int(m[2], 16): m[1] for m in re.finditer(r"^(\S+) = 0x([0-9A-F]{8});(?!.*config/names\.tsv)", SYMBOLS.read_text(), re.MULTILINE)}


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.registered", description=__doc__.splitlines()[0])
    parser.add_argument("--write", action="store_true", help="put them in config/names.tsv; without it, count them")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    table = read_table(TABLE.read_text())
    program = load_program(args.elf, args.functions)
    names, left = of_the_game(program, older_names())
    new = newer(names, table)
    print("\n".join(f"{address:08X} {why}" for address, why in left))
    print(f"{len(names)} names ({sum(n.kind == 'game' for n in names)} of the game), {len(new)} not in the table, {len(left)} left")
    if args.write:
        TABLE.write_text(table_text(dict(sorted((table | new).items()))))
    return 0


if __name__ == "__main__":
    sys.exit(main())
