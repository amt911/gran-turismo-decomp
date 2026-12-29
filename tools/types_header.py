"""Writes include/gt/types/: the structs of config/types.tsv in C++.

    .venv/bin/python -m tools.types_header          # after tools.types
    .venv/bin/python -m tools.types_header --check
    .venv/bin/python -m tools.types_header --places x.cpp   # a source that compiles only when every field is in its place (the unit tests build it)

`declared.hpp` has only their names, for the headers of the functions; `car_physics.hpp` has the fields. Where a name comes from is written in
config/types_by_hand.tsv.
"""

from __future__ import annotations

import argparse
import re
from collections.abc import Iterable, Mapping, Sequence
from pathlib import Path

from tools.types import ROOT, TABLE, WIDTH

OUT = Path("include/gt/types")
TOP = "// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.\n#pragma once\n\n"
Classes = dict[str, tuple[str, list[tuple[str, str, str]]]]  # name → size, fields (offset, kind, name)
SHARED = "shared.hpp"


def read_classes(table: str) -> Classes:
    found: Classes = {}
    for row in (line.split("\t") for line in table.splitlines()):
        if row[0] == "class":
            found[row[1]] = (row[2], [])
        elif row[0] == "field":
            found[row[1]][1].append((row[2], row[3], row[4]))
    return found


def _kind(kind: str) -> str:
    element, bracket, count = kind.partition("[")
    return (f"Ptr<{element[1:]}>" if element.startswith("*") else element) + bracket + count


def _in_order(classes: Classes) -> list[str]:
    """Each struct after the ones it contains."""
    out: dict[str, None] = {}
    open_now: set[str] = set()

    def visit(name: str) -> None:
        if name in out:
            return
        if name in open_now:
            raise ValueError(f"{name} is inside itself")
        open_now.add(name)
        for _, kind, _ in classes[name][1]:
            if (inner := kind.partition("[")[0]) in classes:
                visit(inner)
        out[name] = None

    for name in classes:
        visit(name)
    return list(out)


def page_of(table: str) -> dict[str, str]:
    """The header of each struct: the one of the function that names it. What a struct of another header has inside goes to one that all include."""
    classes = read_classes(table)
    home = {row[1]: row[3][:4] + ".hpp" for row in (line.split("\t") for line in table.splitlines()) if row[0] == "class"}
    home |= {name: SHARED for name, page in home.items() if page == "0000.hpp"}
    for name in reversed(_in_order(classes)):  # each before the ones inside it
        for _, kind, _ in classes[name][1]:
            if (inner := kind.partition("[")[0]) in classes and home[inner] != home[name]:
                home[inner] = SHARED
    return home


def structs(classes: Classes, names: Iterable[str] | None = None, after: str = "declared.hpp") -> str:
    text = [TOP, f'#include "gt/types/{after}"\n\nnamespace gt::game {{\n\n']
    for name in _in_order(classes) if names is None else names:
        size, fields = classes[name]
        members = "".join(f"    GT_MEMBER({_kind(kind)}, {field}, {offset});\n" for offset, kind, field in fields)
        text.append(f"GT_STRUCT({name}, {size}) {{\n    GT_STRUCT_BEGIN({name}, {size})\n{members}}};\n\n")
    return "".join([*text, "}  // namespace gt::game\n"])


def declared(classes: Classes, written: Iterable[str] = ()) -> str:
    """The names of the structs; also those that a person writes in a header of their own (`render::State`)."""
    def block(space: str, names: Iterable[str]) -> str:
        return f"\nnamespace {space} {{\n\n" + "".join(f"GT_STRUCT_DECLARE({name});\n" for name in sorted(names)) + f"\n}}  // namespace {space}\n"

    spaces: dict[str, set[str]] = {}
    for name in written:
        space, _, last = name.rpartition("::")
        spaces.setdefault(f"gt::{space}", set()).add(last)
    return f'{TOP}#include "gt/memory.hpp"\n' + "".join(block(space, names) for space, names in sorted(spaces.items())) + block("gt::game", classes)


def pages(table: str) -> Mapping[str, str]:
    classes = read_classes(table)
    home = page_of(table)
    of: dict[str, list[str]] = {SHARED: []}
    for name in _in_order(classes):
        of.setdefault(home[name], []).append(name)
    written = {name for line in table.splitlines() for name in re.findall(r"[\w:]*\w::\w+", line)}
    return {"declared.hpp": declared(classes, written), **{page: structs(classes, names, "declared.hpp" if page == SHARED else SHARED) for page, names in sorted(of.items())}}


def _bytes(kind: str, classes: Classes) -> int:
    element, _, count = kind.partition("[")
    one = 4 if element.startswith("*") else WIDTH[element] if element in WIDTH else int(classes[element][0], 0)
    return one * (int(count.rstrip("]")) if count else 1)


def places(table: str) -> str:
    """A source in the plain form that says where each field is and how long. The checked form cannot be wrong there: its fields are their places."""
    classes = read_classes(table)
    headers = "".join(f'#include "gt/types/{page}"\n' for page in pages(table))
    text = [f"#define GT_PLAIN_MEMORY\n{headers}\n#include <cstddef>\n\n#define PLACE(type, field, at, bytes) static_assert(offsetof(type, field) == at && sizeof(type::field) == bytes)\n\nnamespace gt::game {{\n\n"]
    for name, (size, fields) in classes.items():
        text.append(f"static_assert(sizeof({name}) == {size});\n")
        text += [f"PLACE({name}, {field}, {offset}, {_bytes(kind, classes)});\n" for offset, kind, field in fields]
    return "".join([*text, "\n}  // namespace gt::game\n"])


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--places", type=Path, metavar="SOURCE")
    options = parser.parse_args(argv)
    if options.places is not None:
        options.places.write_text(places((ROOT / TABLE).read_text()))
        return 0
    out = ROOT / OUT
    text = pages((ROOT / TABLE).read_text())
    changed = [name for name, new in text.items() if not (out / name).exists() or (out / name).read_text() != new]
    gone = [x for x in out.glob("*.hpp") if x.name not in text]
    if options.check:
        print(f"{OUT}: {'out of date, run python -m tools.types_header' if changed or gone else 'up to date'}")
        return 1 if changed or gone else 0
    out.mkdir(parents=True, exist_ok=True)
    for name in changed:  # an unchanged header keeps its date: nothing to compile again
        (out / name).write_text(text[name])
    for page in gone:
        page.unlink()
    print(f"{OUT}: {len(changed)} of {len(text)} headers written")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
