"""Names for the game's variables and tables: `g_08CDE09C` as `g_throttle_weight` (config/global_names.tsv).

A name keeps the word in front (`g_`, `data_`, `table_`, `methods_`, `text_`) that says what it is: a variable of the program is told apart from one of the function at
sight, and never hides behind it. The table of methods of a class that the game names itself is `methods_of_CLASS` (config/classes.tsv).

Usage (from the repository root): .venv/bin/python -m tools.global_names [--from FILE] [--write | --check]
--from FILE adds names: address, name, why, with tabs. What says nothing, two with one name, and a word that the sources already have are left out and listed.
--write puts the names in config/globals.tsv, its headers and every source. --check says whether they are there.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from collections.abc import Collection, Iterable, Mapping, Sequence
from dataclasses import dataclass, replace
from pathlib import Path

from tools.globals import HEADERS, TABLE, Global, headers, read_table, table_text
from tools.native_locals import of_the_repository

NAMES, CLASSES = Path("config/global_names.tsv"), Path("config/classes.tsv")
_NOTHING = {"value", "data", "global", "variable", "pointer", "ptr", "object", "unknown", "word", "byte", "table", "flag", "field", "methods", "text"}
_HEAD = "# The names of the variables and tables (tools/global_names.py). Kinds: game (named by the program), ours (what the code does with it).\n# address\tname\tkind\tevidence\n"


@dataclass(frozen=True)
class Name:
    address: int
    name: str
    kind: str
    evidence: str


def read_names(text: str) -> dict[int, Name]:
    rows = [line.split("\t") for line in text.splitlines() if line and not line.startswith("#")]
    return {int(a, 16): Name(int(a, 16), name, kind, why) for a, name, kind, why in rows}


def names_text(names: Mapping[int, Name]) -> str:
    return _HEAD + "".join(f"{n.address:08X}\t{n.name}\t{n.kind}\t{n.evidence}\n" for _, n in sorted(names.items()))


def words(sources: Iterable[str]) -> set[str]:
    return {w for s in sources for w in re.findall(r"[A-Za-z_]\w*", s)}


def _wrong(n: Name, table: Mapping[int, Global]) -> str:
    if n.address not in table:
        return "nobody uses that address"
    start = table[n.address].name.split("_")[0] + "_"
    if not n.name.startswith(start):
        return f"does not begin with {start}"
    rest = n.name.removeprefix(start)
    if not re.fullmatch(r"[A-Za-z]\w*|08[0-9A-F]{6}\w*", rest):
        return "is no word"
    return "says nothing" if rest in _NOTHING or re.search(r"0[89][0-9A-Fa-f]{6}", rest) else ""


def choose(new: Sequence[Name], table: Mapping[int, Global], old: Mapping[int, Name], taken: Collection[str]) -> tuple[dict[int, Name], list[tuple[Name, str]]]:
    """The new names that can stay, and the others with the reason."""
    times = Counter(n.name for n in new)
    has = {n.name for n in old.values()}
    good: dict[int, Name] = {}
    left = []
    for n in new:
        why = "has a name" if n.address in old else _wrong(n, table)
        if not why and (times[n.name] > 1 or n.name in has):
            why = "two with one name"
        if not why and n.name in taken:
            why = "the sources have that word"
        if why:
            left.append((n, why))
        else:
            good[n.address] = n
    return good, left


def renamed_table(table: Mapping[int, Global], names: Mapping[int, Name]) -> tuple[dict[int, Global], dict[str, str]]:
    """The table with the names, and which word becomes which in the sources."""
    changes = {table[a].name: n.name for a, n in names.items() if a in table and table[a].name != n.name}
    return {a: replace(g, name=names[a].name) if a in names else g for a, g in table.items()}, changes


def rename(source: str, changes: Mapping[str, str]) -> str:
    return re.sub(r"\b[a-z]+_\w+", lambda m: changes.get(m[0], m[0]), source)


def of_the_classes(text: str) -> list[Name]:
    rows = [line.split("\t") for line in text.splitlines() if line and not line.startswith("#")]
    return [Name(int(r[0], 16), f"methods_of_{r[1]}", r[4], f"the class {r[1]} (config/classes.tsv)") for r in rows]


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.global_names", description=__doc__.splitlines()[0])
    parser.add_argument("--from", dest="source", type=Path)
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args(argv)
    table = read_table(TABLE.read_text())
    names = read_names(NAMES.read_text()) if NAMES.exists() else {}
    paths = [*sorted(Path("src").rglob("*.cpp")), *sorted(Path("src").rglob("*.hpp")), *(p for p in sorted(Path("include").rglob("*.hpp")) if p.parent != HEADERS)]
    sources = {p: p.read_text() for p in paths}
    if args.check:
        changes = renamed_table(table, names)[1]
        lost = sorted(f"{a:08X}" for a in names if a not in table)
        old = sorted(words(sources.values()) & changes.keys())
        print(f"{len(names)} names; not in the table of variables: {len(changes)}, of an address that nobody uses: {len(lost)}, old words in the sources: {len(old)}", *lost[:5])
        return 1 if changes or lost or old else 0
    new = [n for n in of_the_classes(CLASSES.read_text()) if n.address in table]
    if args.source:
        rows = [line.split("\t") for line in args.source.read_text().splitlines() if line]
        new += [Name(int(a, 16), name, "ours", why) for a, name, why in rows]
    good, left = choose([n for n in new if n.address not in names or n.name != names[n.address].name], table, names, words(sources.values()))
    names |= good
    print(f"{len(good)} new names, {len(names)} in all; left out: {dict(Counter(why for _, why in left))}")
    for n, why in left[:12]:
        print(f"  {n.address:08X} {n.name}: {why}")
    if args.write:
        table, changes = renamed_table(table, names)
        NAMES.write_text(names_text(names))
        TABLE.write_text(table_text(table))
        for name, text in headers(table, of_the_repository().page).items():
            (HEADERS / name).write_text(text)
        for path, source in sources.items():
            if (after := rename(source, changes)) != source:
                path.write_text(after)
    return 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
