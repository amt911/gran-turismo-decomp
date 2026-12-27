"""Writes include/gt/types/: the structs of config/types.tsv in C++.

    .venv/bin/python -m tools.types_header          # after tools.types
    .venv/bin/python -m tools.types_header --check

`declared.hpp` has only their names, for the headers of the functions; `car_physics.hpp` has the fields. Where a name comes from is written in
config/types_by_hand.tsv.
"""

from __future__ import annotations

import argparse
from collections.abc import Mapping, Sequence
from pathlib import Path

from tools.types import ROOT, TABLE

OUT = Path("include/gt/types")
TOP = "// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.\n#pragma once\n\n"
Classes = dict[str, tuple[str, list[tuple[str, str, str]]]]  # name → size, fields (offset, kind, name)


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
    out: list[str] = []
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
        out.append(name)

    for name in classes:
        visit(name)
    return out


def structs(classes: Classes) -> str:
    text = [TOP, '#include "gt/types/declared.hpp"\n\nnamespace gt::game {\n\n']
    for name in _in_order(classes):
        size, fields = classes[name]
        members = "".join(f"    GT_MEMBER({_kind(kind)}, {field}, {offset});\n" for offset, kind, field in fields)
        text.append(f"GT_STRUCT({name}, {size}) {{\n    GT_STRUCT_BEGIN({name}, {size})\n{members}}};\n\n")
    return "".join([*text, "}  // namespace gt::game\n"])


def declared(classes: Classes) -> str:
    names = "".join(f"GT_STRUCT_DECLARE({name});\n" for name in sorted(classes))
    return f'{TOP}#include "gt/memory.hpp"\n\nnamespace gt::game {{\n\n{names}\n}}  // namespace gt::game\n'


def pages(table: str) -> Mapping[str, str]:
    classes = read_classes(table)
    return {"declared.hpp": declared(classes), "car_physics.hpp": structs(classes)}


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args(argv)
    out = ROOT / OUT
    text = pages((ROOT / TABLE).read_text())
    changed = [name for name, new in text.items() if not (out / name).exists() or (out / name).read_text() != new]
    if options.check:
        print(f"{OUT}: {'out of date, run python -m tools.types_header' if changed else 'up to date'}")
        return 1 if changed else 0
    out.mkdir(parents=True, exist_ok=True)
    for name in changed:  # an unchanged header keeps its date: nothing to compile again
        (out / name).write_text(text[name])
    print(f"{OUT}: {len(changed)} of {len(text)} headers written")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
