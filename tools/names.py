"""What each function of the game is called, and how that is known (config/names.tsv).

One line for each function: address, name, class (`-` for none), kind and evidence. The kinds: `game`, a text or a table of the program says it; `library`, it
is a function whose source is public; `ours`, a description of what its code does. From the table this writes the name in every source that defines, calls or
mentions the function, and in config/symbol_addrs.txt (the lines marked with this table), from where tools.signature_header takes it. The functions that
another table names (config/render.tsv, config/platform.tsv, or by hand in config/symbol_addrs.txt) are not in this one.

Usage (from the repository root):
    .venv/bin/python -m tools.names --check      the table and the sources; exit 1 when something is not right
    .venv/bin/python -m tools.names --write      writes the names, then runs tools.signature_header

After a conflict: take main's sources and run --write.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from collections.abc import Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools import signature_header
from tools.signature_header import SYMBOLS, definitions, identifiers, with_marked
from tools.types import masked

TABLE = Path("config/names.tsv")
KINDS = ("game", "library", "ours")
PLACES = ("src", "include", "host", "tests")
_MARK = "// config/names.tsv"
_HEAD = "# What each function is called (tools/names.py). Class `-`: none. Kinds: game, library, ours.\n# address\tname\tclass\tkind\tevidence\n"
_DECLARED = re.compile(r"^GT_DECLARE\w*\(0x([0-9A-F]{8})u, (\w+),", re.MULTILINE)
_WORD = re.compile(r"\b[A-Za-z_]\w*")
_RESERVED = frozenset("""alignas alignof and and_eq asm auto bitand bitor bool break case catch char class compl concept const consteval constexpr constinit
continue decltype default delete do double else enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept not not_eq
nullptr operator or or_eq private protected public register requires return short signed sizeof static struct switch template this throw true try typedef typeid
typename union unsigned using virtual void volatile while xor xor_eq""".split())


_MADE = re.compile(r"(\w+?)_(?:address|body|direct|direct_registrar|entry|registrar)")  # what GT_DECLARE and GT_FUNCTION make of a name (host/direct_call.hpp)


@dataclass(frozen=True)
class Name:
    address: int
    name: str
    owner: str  # the class, or `-`
    kind: str
    evidence: str

    @property
    def identifier(self) -> str:
        return self.name if self.owner == "-" else f"{self.owner}_{self.name}"

    @property
    def symbol(self) -> str:
        return self.name if self.owner == "-" else f"{self.owner}::{self.name}"


def read_table(text: str) -> dict[int, Name]:
    table: dict[int, Name] = {}
    for number, line in enumerate(text.splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        parts = line.split("\t")
        if len(parts) != 5:
            raise ValueError(f"line {number}: {len(parts)} columns, not 5")
        address = int(parts[0], 16)
        if address in table:
            raise ValueError(f"line {number}: {address:08X} is there already")
        if parts[3] not in KINDS:
            raise ValueError(f"line {number}: the kind {parts[3]} is none of {', '.join(KINDS)}")
        table[address] = Name(address, *parts[1:])
    return table


def table_text(table: Mapping[int, Name]) -> str:
    return _HEAD + "".join(f"{a:08X}\t{n.name}\t{n.owner}\t{n.kind}\t{n.evidence}\n" for a, n in sorted(table.items()))


def declared(header: str) -> dict[int, str]:
    """The functions of a header of include/gt/functions/: also the ones that no source has yet."""
    return {int(address, 16): name for address, name in _DECLARED.findall(header)}


def changes_of(table: Mapping[int, Name], defined: Mapping[int, str], others: Mapping[int, str]) -> dict[str, str]:
    """From the name that each function has in the sources to the one it should have. One that nobody names goes back to its address."""
    wanted = {a: table[a].identifier if a in table else others.get(a, f"func_{a:08X}") for a in defined}
    by_address = {f"func_{a:08X}": name for a, name in wanted.items() if name != f"func_{a:08X}"}  # a source that a conflict brought back
    return by_address | {name: wanted[a] for a, name in defined.items() if name != wanted[a]}


def rename(text: str, changes: Mapping[str, str]) -> str:
    if not changes:
        return text
    changes = {**changes, **{f"{old}_address": f"{new}_address" for old, new in changes.items()}}  # tools.signature_header makes one for each function
    return _WORD.sub(lambda m: changes.get(m[0], m[0]), text)


def problems(table: Mapping[int, Name], defined: Mapping[int, str], others: Mapping[int, str], sources: Mapping[str, str]) -> list[str]:
    """`defined`: the name each address has in the sources now; `others`: the names of the other tables."""
    said = []
    theirs = {name: address for address, name in others.items()}
    all_names = {n.identifier for n in table.values()} | theirs.keys()
    for address, n in sorted(table.items()):
        where = f"{address:08X} {n.identifier}"
        if address not in defined:
            said.append(f"{where}: the game has no such function")
        if not n.evidence:
            said.append(f"{where}: no evidence")
        if not re.fullmatch(r"[A-Za-z]\w*" if n.kind == "game" else r"[a-z][a-z0-9_]*", n.name) or n.identifier in _RESERVED:
            said.append(f"{where}: {n.name} is no name")
        # the classes of the game's scripts start with h, m or st
        if n.owner != "-" and not re.fullmatch(r"(?:[hm]|st)?[A-Z]\w*", n.owner):
            said.append(f"{where}: {n.owner} is no class")
        if address in others:
            said.append(f"{where}: another table calls it {others[address]}")
        elif n.identifier in theirs:
            said.append(f"{where}: {theirs[n.identifier]:08X} is called {n.identifier} in another table")
        if (made := _MADE.fullmatch(n.identifier)) and made[1] in all_names:
            said.append(f"{where}: the declaration of {made[1]} makes that name too")
    said += [f"two functions are called {name}" for name, many in Counter(n.identifier for n in table.values()).items() if many > 1]
    # A name that is new must be nowhere yet: a local, a field or a macro with it would hide the function, or be hidden.
    new = {n.identifier for a, n in table.items() if defined.get(a) != n.identifier} - set(defined.values())
    if new:
        for path, text in sources.items():
            if new.isdisjoint(_WORD.findall(text)):
                continue
            for number, line in enumerate(masked(text).splitlines(), 1):
                said += [f"{path}:{number}: {name} is something else here" for name in sorted(new.intersection(_WORD.findall(line)))]
    return said


def symbols(text: str, table: Mapping[int, Name]) -> str:
    """config/symbol_addrs.txt with the names of this table, and no others that came from it."""
    return with_marked(text, _MARK, "".join(f"{n.symbol} = 0x{a:08X}; {_MARK}\n" for a, n in sorted(table.items())))


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.names", description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--write", action="store_true")
    args = parser.parse_args(argv)
    if args.check == args.write:
        parser.error("--check or --write")
    table = read_table(TABLE.read_text())
    paths = [p for place in PLACES for p in sorted(Path(place).rglob("*")) if p.suffix in (".cpp", ".hpp") and not p.is_relative_to(signature_header.OUT)]
    sources = {str(p): p.read_text() for p in paths}
    defined = {a: name for header in sorted(signature_header.OUT.glob("*.hpp")) for a, name in declared(header.read_text()).items()}
    defined |= {a: d.name for path, text in sources.items() if path.startswith("src/") for a, d in definitions(text).items()}
    before = SYMBOLS.read_text()
    by_hand = symbols(before, {})
    others = {a: name for a, name in identifiers(by_hand, defined).items() if name != f"func_{a:08X}"}
    said = problems(table, defined, others, sources)
    if said:
        print("\n".join(said))
        return 1
    changes = changes_of(table, defined, others)
    new = {path: after for path, text in sources.items() if (after := rename(text, changes)) != text}
    if (after := symbols(before, table)) != before:
        new[str(SYMBOLS)] = after
    if args.check:
        print("\n".join(f"{path} is not what the table says" for path in new) or f"{len(table)} names, all in the sources")
        return int(bool(new)) or signature_header.main(["--check"])
    for path, text in new.items():
        Path(path).write_text(text)
    print(f"{len(table)} names, {len(new)} files changed")
    return signature_header.main([])


if __name__ == "__main__":
    sys.exit(main())
