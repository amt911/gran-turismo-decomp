"""Names and types for the game's variables, texts and tables: `word(game, 0x08D69174u)` as `g_08D69174` (include/gt/globals.hpp).

What is at an address is decided by how the code uses it: the width it is read and written with, the struct that a function takes there, a row
when an index is added to it. An address that is only passed on as a number is a text or a list of methods when the player's copy of the game
has one there, and bytes that nobody describes (`data_…`) otherwise. The result is config/globals.tsv, which can be corrected by hand (a name
with its evidence, another type): what is in it is kept. It says where a text is, never what it says.

Usage (from the repository root): .venv/bin/python -m tools.globals [--write | --check] [FILE.cpp ...]
--write adds the new addresses to the table, writes the headers in include/gt/globals/ and puts the names in the sources.
--check only compares the headers with the table.
"""

from __future__ import annotations

import argparse
import re
import struct
import sys
from collections import Counter, defaultdict
from collections.abc import Iterable, Mapping, Sequence
from dataclasses import dataclass, replace
from pathlib import Path

from tools.direct_calls import closing, scope_end
from tools.native_locals import _LOADS, _NUMBER, _RESULT, _STORES, _WIDTH, Known, Use, _kind, _use, number, of_the_repository, plain_addresses, read_known, takes_anything
from tools.progress import LOAD_BASE
from tools.types import masked

TABLE, HEADERS = Path("config/globals.tsv"), Path("include/gt/globals")
START, END = 0x08C87C40, 0x08D774AC  # .rodata ... .bss
TEXT_END = 0x4767DC                  # of .text, in the file
_LITERAL = re.compile(rf"\b0x08[0-9A-F]{{6}}u?\b(?: \+ ({_NUMBER})(?![\w.]| [*]))?")
_NAMED = re.compile(r"\bconst(?:expr|init)? (?:u32|std::uint32_t) (\w+) = $")


@dataclass(frozen=True)
class Global:
    address: int
    shape: str  # global: one object; table: a row of them, whose length nobody says
    kind: str
    name: str


def _index(code: str, start: int, end: int, address: int) -> Use | None:
    """`word(game, 0x… + i * 4u)`: an element of a row."""
    call = re.search(r"(?<![\w.:>])(\w+)\(game, $", code[max(0, start - 40):start])
    if not call or call[1] not in _LOADS and call[1] not in _STORES or code[end:end + 3] != " + ":
        return None
    begin, close = start - len(call[0]), closing(code, start - len("(game, "))
    depth, stop = 0, end + 3
    while stop < close and (depth or code[stop] != ","):
        depth += (code[stop] in "([{") - (code[stop] in ")]}")
        stop += 1
    load = call[1] in _LOADS
    kind = _LOADS[call[1]] if load else _STORES[call[1]]
    width = _WIDTH.get(kind) or int(kind) // 8
    inside = code[end + 3:stop]
    m = re.fullmatch(rf"([\w.>-]+|\([^()]*\)) \* {width}u?|\(([\w.>-]+) << {width.bit_length() - 1}u?\)", inside) if width > 1 else re.fullmatch(r"([\w.>-]+)", inside)
    if not m or load != (stop == close) or not load and code[close + 1:close + 2] != ";":
        return None
    index = next(g for g in m.groups() if g)
    index = index[1:-1] if index.startswith("(") else index
    return Use(address, begin, close + 1, "row load" if load else "row store", kind, (index, 0), (stop + 1, close))


def _assigned(code: str, start: int, known: Known) -> str:
    """The type of the field that `x->f0.f4 = ` before `start` writes, when it is a pointer."""
    before = code[max(0, start - 160):start]
    if target := re.search(r"\bPtr<([\w<>]+)>\([^()]*\)((?:(?:->|\.)\w+|\[[^\][]*\])+) = $", before):
        declared = [target[1]]
    elif not (target := re.search(r"\b(\w+)((?:(?:->|\.)\w+|\[[^\][]*\])*) = $", before)) or not (declared := re.findall(rf"\bPtr<([\w<>]+)> {target[1]}\b", code[:start])):
        return ""
    kind = f"Ptr<{declared[-1]}>"
    for step in re.findall(r"->\w+|\.\w+|\[", target[2]):
        if step == "[" and (row := re.fullmatch(r"(.+)\[\d+\]", kind)):
            kind = row[1]
            continue
        inside = re.fullmatch(r"Ptr<(.+)>", kind)
        kind = inside[1] if inside and step[0] in "-[" else kind
        if step != "[":
            kind = next((k for _, name, k in known.members.get(kind, []) if name == step.lstrip("->.")), "")
    return kind if kind.startswith("Ptr<") else ""


def find(source: str, known: Known) -> list[Use]:
    """Every address of data in a source; `to` of a "same" use is the text that says what is at the address without writing it."""
    clean = masked(source)
    takes = {**known.takes, **read_known([], [clean]).takes}
    uses: list[Use] = []
    for m in _LITERAL.finditer(clean):
        address = number(m[0].split(" ")[0]) + (number(m[1]) if m[1] else 0)
        if not START <= address < END:
            continue
        start, end = m.span()
        use = _index(clean, start, end, address) or _use(clean, start, end, address, address, takes)
        line = clean[clean.rfind("\n", 0, start) + 1:start]
        if made := re.search(r"\bPtr<([\w<>]+)>\($", line):
            if clean[end:end + 1] == ")":
                use = Use(address, start - len(made[0]), end + 1, "address", f"Ptr<{made[1]}>")
        elif (declared := re.search(r"\bPtr<([\w<>]+)> \w+ = $", line)) and clean[end:end + 1] == ";":
            use = Use(address, start, end, "address", f"Ptr<{declared[1]}>")
        elif use.what == "unknown" and clean[end:end + 1] == ";" and (field := _assigned(clean, start, known)):
            use = Use(address, start, end, "address", field)
        elif use.what == "unknown" and re.search(r"\? $", line) or re.search(r"\?[^;]* : $", line) and not re.search(r"\bcase\b", line):
            use = Use(address, start, end, "choice")
        elif use.what == "address" and (use.kind == "list" or takes_anything(clean, start, takes)):
            use = Use(address, start, end, "choice")
        elif (constant := _NAMED.search(line)) and clean[end:end + 1] == ";":
            use = Use(address, start, end, "unknown")
            for u in re.finditer(rf"(?<![\w.>])\b{constant[1]}\b(?: \+ ({_NUMBER})(?![\w.]| [*]))?", clean[end:scope_end(clean, end)]):
                if not u[1]:
                    seen = _index(clean, end + u.start(), end + u.end(), address) or _use(clean, end + u.start(), end + u.end(), address, address, takes)
                    seen.start = seen.end = -1
                    uses.append(seen)
        uses.append(use)
    return uses


def evidence(source: str, known: Known, into: dict[int, list[Use]] | None = None) -> dict[int, list[Use]]:
    found = defaultdict(list) if into is None else into
    for use in find(source, known):
        found[use.offset].append(use)
    return found


def _is_place(u: Use) -> bool:
    """Half an address, 0x08D40000, is a leftover of how the original loads one, unless something is read there or a function takes what is there."""
    return bool(u.offset & 0xFFFF) or u.what not in ("address", "unknown", "choice") or u.kind.startswith("Ptr<")


def _declare(address: int, uses: Sequence[Use], known: Known, content: str) -> Global:
    taken = Counter(m[1] for u in uses if u.what == "address" and (m := re.fullmatch(r"Ptr<(.+)>", u.kind)))
    taken.update(known.plain[u.to] for u in uses if u.what == "address" and u.to in known.plain)
    direct = [u for u in uses if u.what in ("load", "store")]
    rows = Counter({"8": "u8", "16": "u16"}.get(u.kind, u.kind) for u in uses if u.what.startswith("row"))
    kind = _kind(direct) or max((u.kind for u in direct if u.kind in _WIDTH), key=lambda k: _WIDTH[k], default=None) if direct else None
    here = f"{address:08X}"
    if content == "text" and not rows and (not direct or kind == "u8" and len(direct) < len(uses)):
        return Global(address, "table", "u8", f"text_{here}")
    if content.startswith("method"):
        return Global(address, "table", "u32", f"{content}_{here}")
    if rows:
        return Global(address, "table", rows.most_common(1)[0][0], f"table_{here}")
    for struct_, _ in sorted(taken.items(), key=lambda item: (-known.bytes_of(item[0]), -item[1], item[0])):
        first = known.member(struct_, 0) if struct_ in known.size else None
        if struct_ in known.size and address % 4 == 0 and (kind is None or first and (first[1] == kind or {first[1], kind} == {"float", "u32"})):
            return Global(address, "global", struct_, f"g_{here}")
    if kind:
        return Global(address, "global", kind, f"g_{here}")
    if scalars := [k for k, _ in taken.most_common() if k in _WIDTH or k.startswith("Ptr<")]:
        return Global(address, "table", scalars[0], f"table_{here}")
    return Global(address, "table", "u8", f"data_{here}")


def declare(found: Mapping[int, Sequence[Use]], known: Known, content: Mapping[int, str], old: Mapping[int, Global] | None = None) -> dict[int, Global]:
    """The variables of a table: what it had, and the new addresses."""
    return {**{a: _declare(a, uses, known, content.get(a, "")) for a, uses in sorted(found.items())
               if any(_is_place(u) for u in uses)}, **(old or {})}


def _written(g: Global, u: Use, known: Known, code: str) -> str:
    place = f"{g.name}[0u]" if g.shape == "table" else g.name
    at = g.name if g.shape == "table" else f"&{g.name}"
    if u.what.startswith("row"):
        if g.shape == "table" and (g.kind == u.kind or u.kind.isdigit() and _WIDTH.get(g.kind) == int(u.kind) // 8):
            return f"{g.name}[{u.to[0]}]"
        return ""
    if u.what in ("load", "store"):
        member = known.member(g.kind, 0) if g.kind in known.size else ("", g.kind)
        if member and (member[1] == u.kind or u.kind.isdigit() and _WIDTH.get(member[1]) == int(u.kind) // 8):
            return place + member[0].replace(".", "->", 1)
        if member and member[1] == "float" and u.kind == "u32":
            return f"bits({place}{member[0].replace('.', '->', 1)})"
        return ""
    if u.what == "choice":
        return f"{at if g.shape == 'table' else f'({at})'}.address"
    asked = re.fullmatch(r"Ptr<(.+)>", u.kind)
    return f"pointer_cast<{asked[1]}>({at})" if asked and asked[1] != g.kind else at


def convert(source: str, table: Mapping[int, Global], known: Known) -> str:
    edits: list[tuple[int, int, str]] = []
    pages: set[str] = set()
    space = "game::" if re.search(r"^namespace gt::(?!game\b)", source, re.M) and not re.search(r"\bnamespace (?:gt::)?game\b", source) else ""
    clean = masked(source)
    takes = {**known.takes, **read_known([], [clean]).takes}
    for u in find(source, known):
        if u.start < 0 or u.offset not in table or not _is_place(u):
            continue
        g = replace(table[u.offset], name=space + table[u.offset].name)
        pages.add(f"{u.offset >> 12:05X}")
        new = _written(g, u, known, clean)
        if not new:  # read with another width than the variable's: only the address is written another way
            literal = next(m for m in _LITERAL.finditer(clean, u.start) if m.start() >= u.start)
            edits.append((*literal.span(), g.name if g.shape == "table" else f"&{g.name}"))
        elif u.what.endswith("store"):
            edits += [(u.start, u.value[0], f"{new} ="), (u.value[1], u.end, "")]
        elif u.what.endswith("load") and (cast := re.search(r"std::bit_cast<(?:float|u32|std::uint32_t)>\($", clean[:u.start])) and clean[u.end:u.end + 1] == ")":
            plain = new[5:-1] if new.startswith("bits(") else f"bits({new})" if u.kind == "float" else ""
            edits.append((cast.start(), u.end + 1, plain) if plain else (u.start, u.end, f"static_cast<u32>({new})"))
        elif u.what.endswith("load") and takes_anything(clean, u.start, takes):
            edits.append((u.start, u.end, f"static_cast<{_RESULT[u.kind]}>({new})"))
        else:
            edits.append((u.start, u.end, new))
            if u.what.endswith("load") and (auto := re.search(r"\bauto \w+ = $", clean[:u.start])) and clean[u.end:u.end + 1] == ";":
                edits.append((auto.start(), auto.start() + 4, _RESULT[u.kind]))
    taken = re.search(r"[\w>*&] \*?&?bits\b *[=;,){]", clean)  # a variable called like the function
    for start, end, new in sorted(edits, reverse=True):
        source = source[:start] + (re.sub(r"\bbits\(", "gt::bits(", new) if taken else new) + source[end:]
    if wanted := "".join(line for page in sorted(pages) if (line := f'#include "gt/globals/{page}.hpp"\n') not in source):
        first = source.index("#include")
        source = source[:first] + wanted + source[first:]
    return source


def table_text(table: Mapping[int, Global]) -> str:
    return "# address\tshape\ttype\tname (tools/globals.py; what is here is kept)\n" + "".join(
        f"{g.address:08X}\t{g.shape}\t{g.kind}\t{g.name}\n" for _, g in sorted(table.items()))


def read_table(text: str) -> dict[int, Global]:
    rows = [line.split("\t") for line in text.splitlines() if line and not line.startswith("#")]
    return {int(a, 16): Global(int(a, 16), shape, kind, name) for a, shape, kind, name in rows}


def headers(table: Mapping[int, Global], pages: Mapping[str, str]) -> dict[str, str]:
    by_page: dict[str, list[Global]] = defaultdict(list)
    for address, g in sorted(table.items()):
        by_page[f"{address >> 12:05X}.hpp"].append(g)
    made = {}
    for page, inside in by_page.items():
        types = sorted({pages[k] for g in inside for k in re.findall(r"\w+", g.kind) if k in pages})
        by_hand = sorted({space for g in inside for space in re.findall(r"\b(\w+)::", g.kind)})  # render::State is in include/gt/render/state.hpp
        made[page] = ("// Written by tools/globals.py from config/globals.tsv; do not edit it.\n#pragma once\n\n#include \"gt/globals.hpp\"\n"
                      + "".join(f'#include "gt/{space}/state.hpp"\n' for space in by_hand) + "".join(f'#include "gt/types/{t}"\n' for t in types) + "\nnamespace gt::game {\n\n"
                      + "".join(f"GT_{g.shape.upper()}({g.kind}, {g.name}, 0x{g.address:08X}u);\n" for g in inside) + "\n}  // namespace gt::game\n")
    return made


def contents(elf: bytes, addresses: Iterable[int]) -> dict[int, str]:
    """Which addresses have a text or a list of methods in the player's copy of the game."""
    program, sections = struct.unpack_from("<II", elf, 28)
    count, = struct.unpack_from("<H", elf, 48)
    rows = [struct.unpack_from("<10I", elf, sections + 40 * i) for i in range(count)]
    segments = [struct.unpack_from("<8I", elf, program + 32 * i)[2] for i in range(struct.unpack_from("<H", elf, 44)[0])]
    size = max((r[3] + r[5] for r in rows if r[1] == 1), default=0)
    memory, pointers = bytearray(size), set()
    for r in rows:
        if r[1] == 1 and r[2] & 2:
            memory[r[3]:r[3] + r[5]] = elf[r[4]:r[4] + r[5]]
        if r[1] in (9, 0x700000A0):
            for at in range(r[4], r[4] + r[5], 8):
                offset, info = struct.unpack_from("<II", elf, at)
                if info & 0xFF == 2 and info >> 16 & 0xFF == 0 and info >> 8 & 0xFF < len(segments):
                    pointers.add(segments[info >> 8 & 0xFF] + offset)
    found = {}
    for address in addresses:
        at = address - LOAD_BASE
        if not 0 <= at < size:
            continue
        end = memory.find(b"\0", at)
        text = bytes(memory[at:end])
        if at in pointers and struct.unpack_from("<I", memory, at)[0] < TEXT_END:  # the first two words of a list, for the compiler, are before it
            alone = at + 8 <= size and not any(memory[at + 4:at + 8])  # a method and what to add to the object: how the compiler keeps a pointer to one
            found[address] = "method" if alone else "methods"
        elif len(text) > 1 and at not in pointers and all(32 <= c < 127 or c in b"\t\n\r" for c in text) and not any(memory[end:(end + 4) & ~3]):
            found[address] = "text"
    return found


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.globals", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    args = parser.parse_args(argv)
    known = of_the_repository()
    table = read_table(TABLE.read_text()) if TABLE.exists() else {}
    if args.check:
        now = {p.name: p.read_text() for p in HEADERS.glob("*.hpp")}
        made = headers(table, known.page)
        stale = sorted(name for name in {*now, *made} if now.get(name) != made.get(name))
        print(f"{len(table)} variables, {len(stale)} headers differ from the table", *stale[:10])
        return 1 if stale else 0
    paths = args.files or [*sorted(Path("src").rglob("*.cpp")), *sorted(Path("include/gt/game").glob("*.hpp"))]
    sources = {p: p.read_text() for p in paths}
    known.plain = plain_addresses(sources.values(), known)
    found: dict[int, list[Use]] = defaultdict(list)
    for source in sources.values():
        evidence(source, known, found)
    table = declare(found, known, contents(args.elf.read_bytes(), found), table)
    print(f"{sum(len([u for u in uses if u.start >= 0]) for uses in found.values())} uses of {len(found)} addresses")
    for (shape, name), count in Counter((g.shape, g.name.split("_")[0]) for a, g in table.items() if a in found).most_common():
        print(f"  {count} {shape} {name}")
    if args.write:
        TABLE.write_text(table_text(table))
        HEADERS.mkdir(exist_ok=True)
        for name, text in headers(table, known.page).items():
            (HEADERS / name).write_text(text)
        for path, source in sources.items():
            if (new := convert(source, table, known)) != source:
                path.write_text(new)
    return 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
