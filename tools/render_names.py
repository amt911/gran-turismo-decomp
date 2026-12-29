"""The game's graphics library by name: `render::set_scissor(game, …)` where the code said `func_08B58978(game, …)`.

The library is Sony's or the game's own: 377 functions in src/render/psp_lists/ that write commands for the graphics chip. config/render.tsv says what the
ones that the rest of the game calls are, and how that is known: `writes COMMAND...`, the commands that come out of it (host/tests/render_names_test.cpp calls
it and compares; one that only marks something as pending is followed by render::send_pending); `numbers: ...`, what it does to a matrix or a point, which the
same test compares; or `read: ...`, what its code does. One with `-` for a name keeps its address. From the table this writes include/gt/render/ (one header
for each source of the library, one inline function for each name: the place where another way of drawing goes), the names in config/symbol_addrs.txt and the
calls.

Usage (from the repository root):
    .venv/bin/python -m tools.render_names --check      the table, the headers and the sources; exit 1 when something is not right
    .venv/bin/python -m tools.render_names --write      writes the names of the library, the headers and the calls (then tools.signature_header)
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from collections.abc import Collection, Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools.platform_names import _folded
from tools.signature_header import KINDS, SYMBOLS, Definition, definitions
from tools.types import masked

TABLE = Path("config/render.tsv")
LIBRARY = Path("src/render/psp_lists")
HEADERS = Path("include/gt/render")
COMMANDS = HEADERS / "commands.hpp"
PREFIX = "PspLists_"
_MARK = "// config/render.tsv"
_HEAD = ("# The functions of the game's graphics library that the rest of the game calls (tools/render_names.py). Name `-`: it keeps its address. Result `void`: "
         "nobody reads what it gives.\n# address\tname\tresult\tevidence\n")
_RESULTS = {kind: result for result, kind in KINDS.items()}
_FUNCTION = re.compile(r"\bfunc_([0-9A-F]{8})\b")
_COMMAND = re.compile(r"(0x[0-9A-F]{2}|[A-Z]\w*)(?:\+(\d+))?(?:\*\d+)?(?:=\d+)?")


@dataclass(frozen=True)
class Function:
    address: int
    name: str
    result: str
    evidence: str

    @property
    def named(self) -> bool:
        return self.name != "-"


@dataclass(frozen=True)
class Place:
    """A function of the library: the source where it is and its definition."""

    area: str
    definition: Definition


def read_table(text: str) -> dict[int, Function]:
    table = {}
    for number, line in enumerate(text.splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        parts = line.split("\t")
        if len(parts) != 4:
            raise ValueError(f"line {number}: {len(parts)} columns, not 4")
        address = int(parts[0], 16)
        if address in table:
            raise ValueError(f"line {number}: {address:08X} is there already")
        table[address] = Function(address, *parts[1:])
    return table


def table_text(table: Mapping[int, Function]) -> str:
    return _HEAD + "".join(f"{a:08X}\t{f.name}\t{f.result}\t{f.evidence}\n" for a, f in sorted(table.items()))


def read_library(sources: Mapping[str, str]) -> dict[int, Place]:
    return {address: Place(area, found) for area, text in sources.items() for address, found in definitions(text).items()}


def commands_of(evidence: str) -> list[tuple[str, int]]:
    """The commands that `writes` names, each with what is added to it."""
    if evidence.split(" ")[0] != "writes":
        return []
    return [(m[1], int(m[2] or 0)) if (m := _COMMAND.fullmatch(word)) else (word, 0) for word in evidence.split()[1:]]


def problems(table: Mapping[int, Function], library: Mapping[int, Place], called: Collection[int], commands: Collection[str]) -> list[str]:
    said = []
    for address, f in sorted(table.items()):
        where = f"{address:08X} {f.name}" if f.named else f"{address:08X}"
        if address not in library:
            said.append(f"{where}: it is not a function of the library")
            continue
        if not f.evidence:
            said.append(f"{where}: no {'evidence' if f.named else 'reason'}")
        if not f.named:
            continue
        definition = library[address].definition
        if not re.fullmatch(r"[a-z][a-z0-9_]*", f.name):
            said.append(f"{f.name} is no name")
        elif definition.name != PREFIX + f.name:
            said.append(f"{f.name}: its source calls it {definition.name}")
        kind, *rest = f.evidence.split(" ", 1)
        if f.evidence and not (kind == "writes" or kind in ("numbers:", "read:") and rest):
            said.append(f"{f.name}: the evidence is `writes COMMAND...`, `numbers: ...` or `read: ...`")
        if kind == "writes" and not rest:
            said.append(f"{f.name}: it writes no command")
        said += [f"{f.name}: no command {name}" for name, _ in commands_of(f.evidence) if name not in commands and not re.fullmatch("0x[0-9A-F]{2}", name)]
        gives = _RESULTS[definition.kind]
        if f.result not in (gives, "void"):
            said.append(f"{f.name}: it gives {'nothing' if gives == 'void' else f'a {gives}'}")
    said += [f"{a:08X}: the game calls it and it is not in the table" for a in sorted(set(called) - table.keys())]
    return said + [f"two functions are called {name}" for name, n in Counter(f.name for f in table.values() if f.named).items() if n > 1]


def _of_the_game(kind: str) -> str:
    return re.sub(r"<([A-Z]\w*)>", r"<game::\1>", kind)


def header(area: str, about: str, table: Mapping[int, Function], library: Mapping[int, Place]) -> str:
    """`about`: the first line of the source, what the area is."""
    parts = []
    for address in sorted(a for a, f in table.items() if f.named and library[a].area == area):
        f, takes = table[address], library[address].definition.parameters
        typed = "".join(f", {_of_the_game(kind)} {name}" for kind, name in takes)
        call = f"game::{PREFIX}{f.name}(game{''.join(f', {name}' for _, name in takes)});"
        parts.append(f"// {f.evidence}\n" + _folded(f"inline {f.result} {f.name}(Game &game{typed}) {{ {'' if f.result == 'void' else 'return '}{call} }}") + "\n")
    return (f"// {about} Generated from config/render.tsv (tools/render_names.py).\n#pragma once\n\n"
            f'#include "gt/functions/08B5.hpp"\n#include "gt/render/state.hpp"\n\nnamespace gt::render {{\n\n' + "\n".join(parts) + "\n}  // namespace gt::render\n")


def rewrite(text: str, table: Mapping[int, Function], library: Mapping[int, Place], inside: bool = False) -> str:
    """The source with the names in its calls and its comments, and the headers that it needs then. `inside`: a source of the library."""
    areas = set()

    def name(m: re.Match[str]) -> str:
        f = table.get(int(m[1], 16))
        if f is None or not f.named:
            return m[0]
        areas.add(library[f.address].area)
        return f"{PREFIX}{f.name}" if inside else f"render::{f.name}"

    text = _FUNCTION.sub(name, text)
    if inside or not areas:
        return text
    if not re.search(r"\bfunc_08B5", masked(text)):
        text = text.replace('#include "gt/functions/08B5.hpp"\n', "")
    present = re.findall(r'^#include "gt/render/(\w+)\.hpp"\n', text, re.M)
    text = re.sub(r'^#include "gt/render/\w+\.hpp"\n', "", text, flags=re.M)
    lines = "".join(f'#include "gt/render/{a}.hpp"\n' for a in sorted({*areas, *present}))
    includes = list(re.finditer(r'^#include "([^"]+)"\n', text, re.M))
    at = max([m.end() for m in includes if m[1] < "gt/render/"], default=includes[0].start() if includes else 0)
    return text[:at] + lines + text[at:]


def symbols(text: str, table: Mapping[int, Function]) -> str:
    """config/symbol_addrs.txt with the names of the table, and no others that came from it."""
    kept = "".join(line for line in text.splitlines(keepends=True) if _MARK not in line)
    return kept + "".join(f"PspLists::{f.name} = 0x{a:08X}; {_MARK}\n" for a, f in sorted(table.items()) if f.named)


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.render_names", description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--write", action="store_true")
    args = parser.parse_args(argv)
    if args.check == args.write:
        parser.error("--check or --write")
    table = read_table(TABLE.read_text())
    said = []

    def put(path: Path, text: str) -> None:
        if path.is_file() and path.read_text() == text:
            return
        if args.write:
            path.write_text(text)
        else:
            said.append(f"{path} is not what the table says")

    inside = {path: path.read_text() for path in sorted(LIBRARY.glob("*.cpp"))}
    outside = [path for path in sorted(Path("src").rglob("*.cpp")) if path not in inside]
    library = read_library({path.stem: text for path, text in inside.items()})
    called = set()
    for path in outside:
        text = path.read_text()
        if "func_08B5" in text or PREFIX in text:
            code = masked(text)
            called |= {a for m in _FUNCTION.finditer(code) if (a := int(m[1], 16)) in library}
            said += [f"{path}: {m[0]}, outside the library its name is render::{m[1]}" for m in re.finditer(rf"\b{PREFIX}(\w+)", code)]
            put(path, rewrite(text, table, library))
    for path, text in inside.items():
        put(path, rewrite(text, table, library, inside=True))
    library = read_library({path.stem: path.read_text() for path in inside})
    commands = set(re.findall(r"^    ([A-Z]\w*) = 0x", COMMANDS.read_text(), re.M))
    said += problems(table, library, called, commands)
    for path, text in inside.items():
        if any(f.named and library[a].area == path.stem for a, f in table.items() if a in library):
            put(HEADERS / path.with_suffix(".hpp").name, header(path.stem, text.splitlines()[0].removeprefix("// "), table, library))
    put(SYMBOLS, symbols(SYMBOLS.read_text(), table))
    print(*said, f"{sum(f.named for f in table.values())} functions with a name, {len(said)} to look at", sep="\n")
    return 1 if said else 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
