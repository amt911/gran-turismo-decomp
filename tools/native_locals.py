"""Names and types for the places of a stack frame: `put(game, frame.at(4u), x)` as `local_4 = x` (GT_LOCAL, include/gt/locals.hpp).

A place whose address nobody gets is a variable of the width it is read and written with. One whose address goes to a function is what that
function takes there (`Ptr<T>`), and the places after it are members of that T. When a function takes the address as a plain number, the place
is a variable only if the next place starts right after it: nobody says how long it is otherwise. What cannot be decided stays `frame.at(4u)`.

Usage (from the repository root): .venv/bin/python -m tools.native_locals [--write] [--keep LIST] [FILE.cpp ...]
--keep: a file with the addresses of functions to leave as they are. Prints how many places have a name and why the others do not.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter, defaultdict
from collections.abc import Collection, Iterable, Mapping, Sequence
from dataclasses import dataclass, field
from pathlib import Path

from tools.direct_calls import arguments, closing, scope_end
from tools.types import masked

_NUMBER = r"(?:0x[0-9A-Fa-f]+|\d+)u?"
_WIDTH = {"u32": 4, "s32": 4, "float": 4, "u16": 2, "s16": 2, "u8": 1, "s8": 1}
_LOADS = {"word": "u32", "float_at": "float", "u16_at": "u16", "s16_at": "s16", "u8_at": "u8", "s8_at": "s8"}
_STORES = {"put": "u32", "put_float": "float", "put16": "16", "put8": "8"}
_RESULT = {"u32": "u32", "float": "float", "u16": "u32", "s16": "s32", "u8": "u32", "s8": "s32"}  # what the accessor gives
_STRUCT = re.compile(r"^GT_STRUCT\((\w+), (\w+)\) \{(.*?)^\};", re.M | re.S)
_MEMBER = re.compile(r"GT_MEMBER\(([\w<>\[\]:]+), (\w+), (\w+)\);")
_DECLARED = re.compile(r"^GT_DECLARE(?:_VARIADIC)?\(0x\w+u, (\w+), \w+, \(Game &game(?:, )?([^()]*)\)", re.M)
_DEFINED = re.compile(r"^(?:GT_FUNCTION\(0x\w+u,\s*(\w+),\s*\w+,\s*\(Game &(?:game)?|(?:\[\[\w+\]\] )?(?:inline |static |constexpr )*[\w:<>]+ (\w+)\(Game &game)(?:,\s*)?([^()]*)\)", re.M)
_SHORT = re.compile(r"\bauto (\w+) = \[[^\]]*\]\(([^()]*)\)")
_FUNCTION = re.compile(r"^GT_FUNCTION\(0x([0-9A-F]{8})u,", re.M)
_FRAME = re.compile(rf"([ \t]*)GT_FRAME\(({_NUMBER})\);")
_LOCAL = re.compile(rf"\bGT_LOCAL\(([\w<>\[\]:]+), \w+, ({_NUMBER})\);")
_SAVED = re.compile(r"\b(?:Saved|SavedAndReloaded|SavedFloats)\b[^;{]*\bframe,|\bsave_floats\(game, frame,")


def number(text: str) -> int:
    return int(text.rstrip("u"), 0)


@dataclass
class Known:
    size: dict[str, int] = field(default_factory=dict)
    members: dict[str, list[tuple[int, str, str]]] = field(default_factory=dict)  # offset, name, type
    takes: dict[str, list[str]] = field(default_factory=dict)                     # what each function takes after `game`
    plain: dict[tuple[str, int], str] = field(default_factory=dict)               # what is at an address it takes as a number
    page: dict[str, str] = field(default_factory=dict)                            # the header of each struct

    def bytes_of(self, kind: str) -> int:
        row = re.fullmatch(r"(.+)\[(\d+)\]", kind)
        if row:
            return self.bytes_of(row[1]) * int(row[2])
        return 4 if kind.startswith("Ptr<") else _WIDTH.get(kind) or self.size.get(kind, 0)

    def member(self, kind: str, offset: int) -> tuple[str, str] | None:
        """How to write what is at an offset of a `kind`, and its type."""
        row = re.fullmatch(r"(.+)\[(\d+)\]", kind)
        if row:
            each = self.bytes_of(row[1])
            inner = self.member(row[1], offset % each) if each and offset < each * int(row[2]) else None
            return (f"[{offset // each}]{inner[0]}", inner[1]) if inner else None
        if kind not in self.members:
            return ("", kind) if offset == 0 else None
        for start, name, inside in self.members[kind]:
            if start <= offset < start + self.bytes_of(inside) and (found := self.member(inside, offset - start)):
                return f".{name}{found[0]}", found[1]
        return None


def _parameters(text: str) -> list[str]:
    return [re.sub(r"^const |\s*[&\w]*$", "", part.strip()) if " " in part.strip() else part.strip() for part in arguments(text)]


def read_known(types: Iterable[str], calls: Iterable[str]) -> Known:
    known = Known()
    for text in types:
        for name, size, inside in _STRUCT.findall(text):
            known.size[name] = number(size)
            known.members[name] = [(number(at), member, kind) for kind, member, at in _MEMBER.findall(inside)]
    for text in calls:
        for m in _DECLARED.finditer(text):
            known.takes[m[1]] = _parameters(m[2])
        for m in _DEFINED.finditer(text):
            known.takes[m[1] or m[2]] = _parameters(m[3])
        for m in _SHORT.finditer(text):
            known.takes[f"[]{m[1]}"] = _parameters(m[2])
    return known


@dataclass
class Use:
    offset: int
    start: int      # of the text that is replaced
    end: int
    what: str       # load, store, address, unknown
    kind: str = ""  # the width of a load or a store; the type that a function takes
    to: tuple[str, int] = ("", 0)  # the function that takes the address, and as which argument
    value: tuple[int, int] = (0, 0)
    root: int = -1  # the place whose address the text starts from


@dataclass
class Outcome:
    text: str
    named: int = 0
    left: Counter[str] = field(default_factory=Counter)


def _call_around(code: str, at: int) -> tuple[str, int, int] | None:
    """The function whose argument starts at `at`: its name, which argument after `game`, and where the arguments start."""
    depth, count, i = 0, 0, at - 1
    while i >= 0:
        c = code[i]
        if c in ")]}":
            depth += 1
        elif c in "([{":
            if depth == 0:
                break
            depth -= 1
        elif c == "," and depth == 0:
            count += 1
        elif c == ";" and depth == 0:
            return None
        i -= 1
    if i < 0 or code[i] != "(":
        return None
    name = re.search(r"([\w:]+)$", code[:i])
    return (name[1], count - 1, i) if name else None


def takes_anything(code: str, start: int, takes: Mapping[str, list[str]]) -> bool:
    """Is what starts there an argument for `auto... more`, or what a lambda returns? Both take the type they are given, so it must be a value."""
    if re.search(r"\[[^\][]*\](?:\([^()]*\))? (?:mutable )?\{[^{}]*\breturn $", code[max(0, start - 400):start]):
        return True
    call = _call_around(code, start)
    known = takes.get(call[0], []) if call else []
    return bool(call and known and known[-1] == "auto..." and call[1] >= len(known) - 1)


def _use(code: str, start: int, end: int, offset: int, root: int, takes: Mapping[str, list[str]]) -> Use:
    """What the expression code[start:end], the address of a place, is used for."""
    before, after = code[:start], code[end:end + 2]
    if (call := re.search(r"(?<![\w.:>])(\w+)\(game, $", before[-40:])) and (after[:1] == ")" and call[1] in _LOADS or after[:1] == "," and call[1] in _STORES):
        begin = start - len(call[0])
        close = closing(code, start - len("(game, "))
        if call[1] in _LOADS:
            return Use(offset, begin, close + 1, "load", _LOADS[call[1]], root=root)
        if re.search(r"(?:[;{})]|\belse|:|^)\s*$", code[:begin]) and code[close + 1:close + 2] == ";":
            return Use(offset, begin, close + 1, "store", _STORES[call[1]], value=(end + 1, close), root=root)
        return Use(offset, start, end, "unknown", root=root)
    if re.search(r"[(,{]\s*$", before) and re.match(r"\s*[,)}]", code[end:]):
        call_ = _call_around(code, start)
        short = takes.get(f"[]{call_[0]}") if call_ else None  # a lambda: `game` is not its first argument
        if call_ and short is not None and call_[1] + 1 < len(short):
            return Use(offset, start, end, "address", short[call_[1] + 1], root=root)
        if call_ and call_[0] in takes and 0 <= call_[1] < len(takes[call_[0]]):
            return Use(offset, start, end, "address", takes[call_[0]][call_[1]], (call_[0], call_[1]), root=root)
        if call_ is None and re.search(r" : \{[^{};]*$", before):
            return Use(offset, start, end, "address", "list", root=root)
        if call_ is None or not re.search(r"(?:cast<[^;]*>|Ptr<[^;]*>)$|\b(?:if|while|for|switch)$", code[:call_[2]].rstrip()):
            return Use(offset, start, end, "address", "", (call_[0], call_[1]) if call_ else ("", 0), root=root)
    if re.search(r"[!=]= $", before) or re.match(r" [!=]= ", code[end:]):
        return Use(offset, start, end, "address", "test", root=root)
    if before.endswith("return "):
        return Use(offset, start, end, "address", "", root=root)
    return Use(offset, start, end, "unknown", root=root)


@dataclass
class _Unit:
    """The frame's block, or one inside it that gives names to places."""
    start: int
    end: int
    uses: dict[int, list[Use]] = field(default_factory=lambda: defaultdict(list))
    names: dict[int, tuple[str, int, int]] = field(default_factory=dict)  # the place's name in the source and its declaration
    bad: set[int] = field(default_factory=set)


@dataclass
class _Scope:
    code: str      # masked, from after the frame to the end of its block
    size: int
    units: list[_Unit]
    saved: list[int]
    indexed: list[int]  # from each of these up to the next object, a place may be reached by an index
    named: list[tuple[int, int, int, str]] = field(default_factory=list)  # what has a name already: where the name holds, its place and its type


def _read(code: str, size: int, takes: Mapping[str, list[str]]) -> _Scope:
    scope = _Scope(code, size, [_Unit(0, len(code))], [], [])
    for m in _SAVED.finditer(code):
        end = code.find(";", m.end())
        inside = code[m.end():end]
        scope.saved += [number(o) for o in re.findall(rf"\{{\s*\d+u, ({_NUMBER})\}}", inside)] or [number(o) for o in re.findall(_NUMBER, inside)[:1]]
    scope.named = [(m.start(), scope_end(code, m.end()), number(m[2]), m[1]) for m in _LOCAL.finditer(code)]
    spans: list[tuple[int, int]] = []
    uses: list[tuple[Use, _Unit | None]] = []
    for m in re.finditer(rf"^[ \t]*const u32 (\w+) = frame\.at\(({_NUMBER})\);", code, re.M):
        name, offset, end = m[1], number(m[2]), scope_end(code, m.end())
        unit = next((u for u in scope.units if u.end == end), None)
        if unit is None:
            unit = _Unit(m.start(), end)
            scope.units.append(unit)
        spans.append((m.start(), m.end()))
        again = re.search(rf"(?:\b(?:u32|s32|float|auto|bool|int|\w+>) &?{name}\b)|\[{name}\b", code[m.end():end])
        if offset in unit.names or again:
            unit.bad.add(offset)
            continue
        unit.names[offset] = (name, m.start() + len(m[0]) - len(m[0].lstrip()), m.end())
        for u in re.finditer(rf"(?<![\w.>])\b{name}\b(?: \+ ({_NUMBER})(?![\w.]| [*]))?", code[m.end():end]):
            at = offset + (number(u[1]) if u[1] else 0)
            uses.append((_use(code, m.end() + u.start(), m.end() + u.end(), at, offset, takes), unit))
    for m in re.finditer(r"\bframe\.at\(", code):
        if any(a <= m.start() < b for a, b in spans):
            continue
        close = closing(code, m.end() - 1)
        inside = code[m.end():close]
        if not re.fullmatch(_NUMBER, inside):
            first = re.match(rf"({_NUMBER}) \+ ", inside)
            scope.indexed.append(number(first[1]) if first else 0)
            continue
        offset, end = number(inside), close + 1
        more = re.compile(rf" \+ ({_NUMBER})(?![\w.]| [*])").match(code, end)
        at = offset + (number(more[1]) if more else 0)
        end = more.end() if more else end
        if not more and re.match(r" [-+*]", code[end:end + 2]):
            scope.indexed.append(offset)
            continue
        uses.append((_use(code, m.start(), end, at, offset, takes), None))
    for use, unit in uses:
        if unit is None:  # the block around it that names the nearest place before it
            around = [u for u in scope.units if u.start <= use.start < u.end]
            unit = max(around, key=lambda u: (max((o for o in [*u.names, *u.bad] if o <= use.offset), default=-1), -u.start))
        unit.uses[use.offset].append(use)
    return scope


def plain_addresses(sources: Iterable[str], known: Known) -> dict[tuple[str, int], str]:
    """For each argument that is an address written as a number: what the function finds there, when that is one value and nothing else."""
    wanted: dict[tuple[str, int], set[str]] = {}
    passed: dict[tuple[str, int], set[tuple[str, int]]] = {}
    for source in sources:
        clean = masked(source)
        takes = {**known.takes, **read_known([], [clean]).takes}
        for m in _DEFINED.finditer(clean):
            opening = clean.find("{", m.end())
            code = clean[opening + 1:scope_end(clean, opening + 1)]
            for index, part in enumerate(arguments(m[3])):
                if not (named := re.fullmatch(r"(?:const )?u32 (\w+)", part)):
                    continue
                uses = [_use(code, u.start(), u.end(), 0, 0, takes) for u in re.finditer(rf"(?<![\w.>])\b{named[1]}\b", code)]
                key = (m[1] or m[2], index)
                known_uses = all(u.what in ("load", "store") or u.what == "address" and (u.to[0] or u.kind == "test") for u in uses)
                wanted[key] = {u.kind for u in uses if u.what in ("load", "store")} if known_uses else {"?"}
                passed[key] = {u.to for u in uses if u.to[0]}
                for u in uses:
                    if u.to[0] and u.kind.startswith("Ptr<"):
                        wanted[key].add(u.kind[4:-1])
                        passed[key].discard(u.to)
    while True:
        more = {key: wanted[key].union(*(wanted.get(to, {"?"}) for to in tos)) for key, tos in passed.items()}
        if all(more[key] == wanted[key] for key in more):
            break
        wanted.update(more)
    names = {**{kind: kind for kind in _WIDTH}, "8": "u8", "16": "u16"}
    return {key: names[next(iter(kinds))] for key, kinds in wanted.items() if len(kinds) == 1 and next(iter(kinds)) in names}


def _kind(uses: Sequence[Use]) -> str | None:
    """The one width a place is used with."""
    loads, stores = {u.kind for u in uses if u.what == "load"}, {u.kind for u in uses if u.what == "store"}
    if "float" in loads | stores:
        return "float" if loads | stores <= {"float", "u32"} else None
    if len(loads) > 1:
        return None
    if loads:
        kind = loads.pop()
        return kind if stores <= {kind, str(_WIDTH[kind] * 8)} else None
    if len(stores) != 1:
        return None
    kind = stores.pop()
    return {"8": "u8", "16": "u16"}.get(kind, kind)


@dataclass
class _Variable:
    offset: int
    kind: str
    name: str
    declared: tuple[int, int] | None
    uses: list[Use]


def _type(offset: int, limit: int, uses: Sequence[Use], kinds: Mapping[int, str], known: Known, size: int) -> tuple[str | None, str]:
    """The type of what is at an address that somebody gets, or why it has none."""
    taken = Counter(m[1] for u in uses if u.what == "address" and u.offset == offset and (m := re.fullmatch(r"Ptr<(.+)>", u.kind)))
    taken.update(known.plain[u.to] for u in uses if u.what == "address" and u.offset == offset and u.to in known.plain)
    why = "nobody says how long it is"
    inside = {u.offset for u in uses}
    for kind, _ in sorted(taken.items(), key=lambda item: (-known.bytes_of(item[0]), item[0] in _WIDTH, -item[1], item[0])):
        length = known.bytes_of(kind)
        if not length:
            why = "no such type"
        elif offset % (4 if length % 4 == 0 else 2 if length % 2 == 0 else 1) or offset + length > limit:
            why = "it shares its bytes"
        elif kind in _WIDTH and len(kinds) > 1 and all(k == kind for k in kinds.values()) and sorted({*kinds, *inside}) == list(range(offset, offset + length * len(kinds), length)):
            return f"{kind}[{len(kinds)}]", ""
        else:
            members = {p: known.member(kind, p - offset) for p in {*kinds, *inside - {offset}}}
            if all(m is not None and (p not in kinds or m[1] == kinds[p] or {m[1], kinds[p]} == {"float", "u32"}) for p, m in members.items()):
                return kind, ""
            why = "the type has no such member"
    if taken:
        return None, why
    if list(kinds) == [offset] and inside == {offset} and limit == offset + _WIDTH[kinds[offset]]:
        return kinds[offset], ""
    if kinds and (limit - offset) % 4 == 0 and set(kinds.values()) == {"u32"} and sorted({*kinds, *inside}) == list(kinds) == list(range(offset, limit, 4)):
        return f"u32[{(limit - offset) // 4}]", ""
    return None, why


def _variables(scope: _Scope, unit: _Unit, known: Known, left: Counter[str]) -> list[_Variable]:
    found: list[_Variable] = []

    def roots_of(units: Iterable[_Unit]) -> set[int]:
        return {u.root if u.root != u.offset or u.what not in ("load", "store") else -1 for one in units for uses in one.uses.values() for u in uses} - {-1}

    roots = sorted(roots_of([unit]))
    others = roots_of(u for u in scope.units if u.start <= unit.start and unit.end <= u.end or unit.start <= u.start and u.end <= unit.end)
    places = sorted({*unit.uses, *roots})
    named = [(offset, offset + known.bytes_of(kind)) for start, end, offset, kind in scope.named if start < unit.end and unit.start < end]
    ends = sorted({*scope.saved, *others, *(start for start, _ in named), scope.size})
    alone = {p: _kind(unit.uses[p]) for p in places if p not in roots}

    def variable(offset: int, kind: str, uses: list[Use]) -> None:
        name, start, end = unit.names.get(offset, (f"local_{offset:X}", 0, 0))
        if offset not in unit.names and re.search(rf"\b{name}\b", scope.code):
            left["its name is taken"] += len({u.offset for u in uses})
            return
        found.append(_Variable(offset, kind, name, (start, end) if offset in unit.names else None, uses))

    def early(offset: int) -> bool:
        """Is it, or what is in it, used before the line that names it?"""
        return offset in unit.names and any(u.start < unit.names[offset][1] for at, uses in unit.uses.items() for u in uses
                                            if at == offset or at > offset and not any(offset < r <= at for r in roots))

    done: set[int] = set()
    for offset in places:
        if offset in done:
            continue
        limit = min((e for e in ends if e > offset), default=offset)
        if any(start <= offset < end for start, end in named):
            left["there is a name for its bytes already"] += 1
            continue
        if offset not in roots:
            kind, end = alone[offset], offset + _WIDTH.get(alone[offset] or "", 4)
            if offset in unit.bad or early(offset):
                left["its address is used in another way"] += 1
            elif any(base <= offset and not any(base < x <= offset for x in [*ends, *roots]) for base in scope.indexed):
                left["an index may reach it"] += 1
            elif kind is None:
                left["two widths"] += 1
            elif offset % _WIDTH[kind] or end > limit or any(p != offset and p < end and offset < p + _WIDTH.get(k or "", 4) for p, k in alone.items()):
                left["it shares its bytes"] += 1
            else:
                variable(offset, kind, unit.uses[offset])
            continue
        group = [p for p in places if offset <= p < limit]
        done.update(group)
        uses = [u for p in group for u in unit.uses[p]]
        kinds = {p: _kind(unit.uses[p]) for p in group if any(u.what != "address" for u in unit.uses[p])}
        if any(offset <= base < limit for base in scope.indexed):
            left["an index may reach it"] += len(group)
        elif offset in unit.bad or early(offset) or any(u.what == "unknown" for u in uses):
            left["its address is used in another way"] += len(group)
        elif None in kinds.values():
            left["two widths"] += len(group)
        else:
            chosen, why = _type(offset, limit, uses, {p: str(k) for p, k in kinds.items()}, known, scope.size)
            if chosen:
                variable(offset, chosen, uses)
            elif offset == group[-1] and not kinds:
                left["only its address is used"] += 1
            else:
                left[why] += len(group)
    return found


def _literal(offset: int) -> str:
    return f"0x{offset:X}u" if offset > 9 else f"{offset}u"


def _written(v: _Variable, u: Use, known: Known) -> str:
    if u.what == "address":
        whole = u.offset == v.offset and not v.kind.endswith("]")
        member = ("", v.kind) if whole and u.kind == f"Ptr<{v.kind}>" else known.member(v.kind, u.offset - v.offset)
        if member is None or whole and u.kind != f"Ptr<{member[1]}>":  # the whole, for a function that calls it something else
            assert whole
            member = "", v.kind
        place, asked = v.name + member[0], re.fullmatch(r"Ptr<(.+)>", u.kind)
        if not asked:
            return f"address_of({place})" + (".address" if u.kind == "list" else "")
        return f"&{place}" if asked[1] == member[1] else f"pointer_cast<{asked[1]}>(&{place})"
    found = known.member(v.kind, u.offset - v.offset)
    assert found is not None
    place = v.name + found[0]
    if u.kind == "float" and found[1] == "u32":
        return f"float_of({place})" if u.what == "load" else place
    return f"bits({place})" if found[1] == "float" and u.kind == "u32" else place


def convert(source: str, known: Known, keep: Collection[int] = ()) -> Outcome:
    done = Outcome(source)
    clean = masked(source)
    used: set[str] = set()
    takes = {**known.takes, **read_known([], [clean]).takes}
    functions = [(m.start(), int(m[1], 16)) for m in _FUNCTION.finditer(clean)]
    for frame in reversed(list(_FRAME.finditer(clean))):
        address = next((a for at, a in reversed(functions) if at < frame.start()), 0)
        if address in keep:
            continue
        start, end = frame.end(), scope_end(clean, frame.end())
        scope = _read(clean[start:end], number(frame[2]), takes)
        variables = [v for unit in scope.units for v in _variables(scope, unit, known, done.left)]
        edits: list[tuple[int, int, str]] = []
        lines: dict[str, tuple[int, str]] = {}
        for v in variables:
            line = f"GT_LOCAL({v.kind}, {v.name}, {_literal(v.offset)});"
            if v.declared:
                edits.append((*v.declared, line))
            elif lines.setdefault(v.name, (v.offset, line)) != (v.offset, line):  # another block has another type there
                done.left["two types take its address"] += len({u.offset for u in v.uses})
                continue
            for u in v.uses:
                new = _written(v, u, known)
                if u.what == "store":
                    word = u.kind == "float" and (place := known.member(v.kind, u.offset - v.offset)) and place[1] == "u32"  # the bits, not the number
                    edits.append((u.start, u.value[0], f"{new} ="))
                    if word:
                        edits.append((u.value[0] + 1, u.value[0] + 1, "bits_of("))
                    edits.append((u.value[1], u.end, ")" if word else ""))
                elif u.what == "load" and (cast := re.search(r"std::bit_cast<(?:float|u32|std::uint32_t)>\($", scope.code[:u.start])) and scope.code[u.end:u.end + 1] == ")":
                    plain = new[new.index("(") + 1:-1] if new.startswith(("bits(", "float_of(")) else f"bits({new})" if u.kind == "float" else ""
                    edits.append((cast.start(), u.end + 1, plain) if plain else (u.start, u.end, f"static_cast<u32>({new})"))
                elif u.what == "load" and takes_anything(scope.code, u.start, takes):
                    edits.append((u.start, u.end, f"static_cast<{_RESULT[u.kind]}>({new})"))
                else:
                    edits.append((u.start, u.end, new))
                if u.what == "load" and (auto := re.search(r"\bauto \w+ = $", scope.code[:u.start])) and scope.code[u.end:u.end + 1] == ";":
                    edits.append((auto.start(), auto.start() + 4, _RESULT[u.kind]))
            done.named += len({u.offset for u in v.uses})
        for v in variables:  # its name was the address of the places after it too
            for m in re.finditer(rf"(?<![\w.>])\b{v.name}\b(?: \+ ({_NUMBER})(?![\w.]| [*]))?", scope.code[v.declared[1]:scope_end(scope.code, v.declared[1])]) if v.declared else ():
                at = v.declared[1] + m.start()
                if not any(a <= at < b for a, b, _ in edits):
                    edits.append((at, v.declared[1] + m.end(), f"frame.at({_literal(v.offset + (number(m[1]) if m[1] else 0))})"))
        body = done.text[start:end]
        for a, b, new in sorted(edits, reverse=True):
            body = body[:a] + new + body[b:]
        used |= {known.page[v.kind] for v in variables if v.kind in known.page}
        done.text = done.text[:start] + "".join(f"\n{frame[1]}{line}" for _, line in sorted(lines.values())) + body + done.text[end:]
    if wanted := "".join(line for page in sorted(used) if (line := f'#include "gt/types/{page}"\n') not in source):
        first = done.text.index("#include")
        done.text = done.text[:first] + wanted + done.text[first:]
    return done


def of_the_repository() -> Known:
    root = Path("include/gt")
    known = read_known((p.read_text() for p in sorted((root / "types").glob("*.hpp"))),
                      (p.read_text() for p in [*sorted((root / "functions").glob("*.hpp")), *sorted((root / "game").glob("*.hpp"))]))
    known.page = {name: p.name for p in sorted((root / "types").glob("*.hpp")) for name, _, _ in _STRUCT.findall(p.read_text())}
    return known


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.native_locals", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--keep", type=Path)
    args = parser.parse_args(argv)
    keep = {int(line.split()[0], 16) for line in args.keep.read_text().splitlines() if line.strip()} if args.keep else set()
    known = of_the_repository()
    known.plain = plain_addresses((p.read_text() for p in [*sorted(Path("src").rglob("*.cpp")), *sorted(Path("include/gt/game").glob("*.hpp"))]), known)
    print(f"{len(known.plain)} plain addresses whose value is known")
    named, left = 0, Counter[str]()
    for path in args.files or sorted(Path("src").rglob("*.cpp")):
        source = path.read_text()
        done = convert(source, known, keep)
        named += done.named
        left += done.left
        if args.write and done.text != source:
            path.write_text(done.text)
    print(f"{named} places have a name, {sum(left.values())} do not")
    for reason, count in left.most_common():
        print(f"  {count} {reason}")
    return 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
