"""The structs of the game, computed from the code that uses them (docs/superpowers/specs/2026-12-27-typed-memory-design.md).

    .venv/bin/python -m tools.types             # writes config/types.tsv
    .venv/bin/python -m tools.types --check     # fails when the table is not what the sources and the lines by hand give
    .venv/bin/python -m tools.types --report    # what a person should look at: two widths, overlaps, parameters that take any object
    .venv/bin/python -m tools.types --seen NOTES...    # config/types_seen.txt from runs with GT_TYPE_NOTES: which classes the running game showed

An object is known by what is done with it: `put_float(game, self + 0x14u, x)` says that the object `self` points to has a float at 0x14.
Pointers that must be the same object are joined: an argument and the parameter it goes to, a variable and what is assigned to it, what a
function returns, a field read twice, the methods of one table. Only the blocks listed in config/types_by_hand.tsv are read, each at the commit
written there: once a source uses the structs it no longer shows where they come from.

The lines by hand (tab-separated, the last column is the reason) name an object by a pointer to it: `08940000.0` is the first integer
parameter of that function, `08940000.result` what it returns, `08940000.wheel` a variable of it, and `...->0x8` what the field at 8 points to.

    block FROM TO COMMIT    the functions to read             name OBJECT NAME            a name for its struct
    join OBJECT OBJECT      two pointers to the same class    field OBJECT OFFSET NAME    a name for a field
    split PARAMETER         it takes objects of any class     kind OBJECT OFFSET KIND     be16, float[3], [4] (the same, four of them)
    size OBJECT BYTES       known from an allocation
    class OBJECT NAME BYTES the two together, for a class of config/classes.tsv (tools.classes --structs writes these)
    words OBJECT            no struct: a pointer to it is a Ptr<u32>, one inside another struct is a word
    written OBJECT NAME     its struct is written by a person, in the header that the reason says: the table has only the pointers to it
"""

from __future__ import annotations

import argparse
import io
import re
import subprocess
import sys
import tarfile
from collections import ChainMap, Counter, defaultdict
from collections.abc import Collection, Iterable, Iterator, Mapping, Sequence
from dataclasses import dataclass, field
from pathlib import Path

from tools.direct_calls import arguments, closing
from tools.direct_calls import masked as without_text
from tools.equiv.tables import Rodata
from tools.progress import LOAD_BASE

ROOT = Path(__file__).resolve().parents[1]
TABLE = Path("config/types.tsv")
BY_HAND = Path("config/types_by_hand.tsv")
SEEN = Path("config/types_seen.txt")
ELF = Path("extracted/EBOOT.elf")

WIDTH = {"u8": 1, "s8": 1, "byte": 1, "u16": 2, "s16": 2, "half": 2, "be16": 2, "u32": 4, "s32": 4, "float": 4, "be32": 4}
READS = {"word": "u32", "float_at": "float", "single_at": "float", "u8_at": "u8", "s8_at": "s8", "u16_at": "u16", "s16_at": "s16", "s32_at": "s32"}
WRITES = {"put": "u32", "put_float": "float", "put_single": "float", "put8": "byte", "store8": "byte", "put16": "half", "store16": "half"}
CODE_END = LOAD_BASE + 0x4767DC  # .text (docs/FACTS.md)
GAME_MEMORY = 0x08000000  # an offset from here on is an address
# The evidence to join objects through a call. Measured with the whole game and what the running game showed: more joining mixes no classes, less leaves more pieces.
ENOUGH = 3  # two objects that have so many fields in common are of one class
MANY_FIELDS, FAR = 3, 0x10  # a function that knows so many fields, or one so far, does not take any object
INSIDE_MANY, INSIDE_FAR = 6, 0x40  # nor one that knows so much of what a field of it points to:
DEEPER = 1 << 24  # that counts as a field that is far
COMPARED = 40  # objects of a parameter compared with each other
DEEP = 12  # calls followed to see what is known of an object
COMMANDS = {"block": 3, "join": 2, "split": 1, "words": 1, "size": 2, "name": 2, "field": 3, "kind": 3, "written": 2, "class": 3}

_FUNCTION = re.compile(r"^GT_FUNCTION\(\s*0x([0-9A-F]{8})u,\s*(\w+),\s*(\w+),\s*\(Game &(?:game)?([^()]*)\)\) \{", re.MULTILINE)
_HELPER = re.compile(r"^(?:\[\[\w+\]\] )?(?:inline |static |constexpr )*[\w:<>]+ (\w+)\(Game &game([^()]*)\) \{", re.MULTILINE)
_NUMBER = re.compile(r"(?:0x[0-9A-Fa-f]+|\d+)u?$")
_CONSTANT = re.compile(r"\b(k\w+) = (0x[0-9A-Fa-f]+|\d+)u?;")
_CHANGING = re.compile(r"\b(\w+)(?: = \[[^\]]*\])?\(([^()]*\bu32 &[^()]*)\)[^;{]*\{")
_BLANK, _ELSE = re.compile(r"\s*"), re.compile(r"\s*else\b(\s*if (?=\())?")
_ASSIGNED = re.compile(r"(?<![\w.>])(?:const )?(u32 |(?:[su](?:8|16|32|64)|float|double|bool|auto|char|Single|std::\w+) )?(\w+)(?: = (?!=)|;)")
_CALL = re.compile(r"(?<![\w.:>])(\w+)\(game(?=[,)])")
_INNER = re.compile(r"\bauto (\w+) = \[[^\]]*\]\(([^()]*)\)(?: -> \w+)? \{")
_LAMBDA = re.compile(r"\bauto (\w+) = \[[^\]]*\]\([^()]*\)(?: -> \w+)? \{\s*return ([^;{}]+);\s*\}")
_CAST = re.compile(r"(?:static_cast<(?:u32|s32|std::uint32_t|std::int32_t)>|signed_of|unsigned_of)\(")

Node = tuple[object, ...]


@dataclass(frozen=True)
class Field:
    offset: int
    kind: str  # a number, `*Class`, `Class`, or one of them and `[count]`
    name: str


@dataclass
class Class:
    name: str
    bytes: int
    fields: dict[int, Field] = field(default_factory=dict)
    home: int = 0  # the function that names it: its header is the one of that address


@dataclass
class Types:
    classes: dict[str, Class] = field(default_factory=dict)
    parameters: dict[tuple[int, int], str] = field(default_factory=dict)
    results: dict[int, str] = field(default_factory=dict)
    generic: set[tuple[int, int]] = field(default_factory=set)
    locals: dict[tuple[int, str], str | None] = field(default_factory=dict)
    lives: dict[tuple[int, str], dict[int, str | None]] = field(default_factory=lambda: defaultdict(dict))  # the same for each of its lives (Function.versions)
    report: list[str] = field(default_factory=list)

    def parameter(self, address: int, number: int) -> str | None:
        return self.parameters.get((address, number))

    def returned(self, address: int) -> str | None:
        return self.results.get(address)

    def local(self, address: int, name: str) -> str | None:
        return self.locals.get((address, name))

    def any(self, address: int, number: int) -> bool:
        return (address, number) in self.generic

    def bytes_of(self, kind: str) -> int:
        element, _, count = kind.partition("[")
        size = 4 if element.startswith("*") else WIDTH.get(element) or self.classes[element].bytes
        return size * int(count.rstrip("]")) if count else size

    def path(self, name: str, offset: int) -> tuple[str, str] | None:
        """How to write the number or pointer at an offset of an object, and its kind."""
        for one in self.classes[name].fields.values():
            if not one.offset <= offset < one.offset + self.bytes_of(one.kind):
                continue
            element, _, count = one.kind.partition("[")
            path, inside = one.name, offset - one.offset
            if count:
                index, inside = divmod(inside, self.bytes_of(element))
                path += f"[{index}]"
            if element in self.classes:
                within = self.path(element, inside)
                return (f"{path}.{within[0]}", within[1]) if within else None
            return (path, element) if inside == 0 else None
        return None


@dataclass(frozen=True)
class Hand:
    lines: tuple[tuple[str, tuple[str, ...]], ...] = ()

    def of(self, command: str) -> Iterator[tuple[str, ...]]:
        return (rest for one, rest in self.lines if one == command)


def parse_hand(text: str) -> Hand:
    lines = []
    for line in text.splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        command, *rest = line.split("\t")
        if command not in COMMANDS:
            raise ValueError(f"{line}: there is no command {command}")
        if len(rest) != COMMANDS[command] + 1 or not rest[-1].strip():
            raise ValueError(f"{line}: {command} takes {COMMANDS[command]} columns and a reason")
        lines.append((command, tuple(rest[:-1])))
    return Hand(tuple(lines))


# --- reading the code -----------------------------------------------------------------------------------------------------


@dataclass
class Function:
    key: str  # the address, or the file and name of a helper
    address: int | None
    parameters: list[tuple[str, str]]
    body: str
    kind: str
    calls: Mapping[str, str]  # what a name called in this file stands for
    constants: dict[str, int]
    lambdas: dict[str, str] = field(default_factory=dict)  # `const auto wheel_of = [&](u32 i) { return ...; };`
    inner: list[tuple[str, int, int, list[tuple[str, str]]]] = field(default_factory=list)  # every lambda: its name, where its parameters and body are, and them
    moves: dict[str, int] = field(default_factory=dict)  # `wheel += 0x118u`: how far (1: not known)
    versions: dict[str, list[tuple[int, int]]] = field(default_factory=dict)  # variable → where each of its lives starts
    scopes: dict[tuple[str, int], tuple[int, int]] = field(default_factory=dict)  # a life → that of its declaration, and where the block of that ends
    changing: Mapping[str, set[int]] = field(default_factory=dict)  # what takes `u32 &`, and which arguments, from the last one: 1, 2…
    others: set[tuple[str, int]] = field(default_factory=set)  # lives of a number or a float of the same name as an address
    on_stack: set[str] = field(default_factory=set)  # variables that point to the function's own stack

    def variable(self, name: str, at: int) -> Node | None:
        for of, start, end, parameters in self.inner:
            if start <= at < end and any(name == x for _, x in parameters):
                return ("v", self.key, f"{name}@{of}", 0) if ("u32", name) in parameters else None
        lives = self.versions.get(name)
        if not lives:
            return None
        here = max((n for start, n in lives if start <= at < self.scopes[name, n][1]), default=lives[0][1])
        return ("v", self.key, name, here) if (name, here) not in self.others else None

    def block_end(self, at: int) -> int:
        """Where what is declared at `at` is known no more: the end of the block, or of the loop."""
        depth = 0
        for m in re.compile(r"[][(){}]").finditer(self.body, at):
            depth += 1 if m[0] in "([{" else -1
            if depth < 0:
                if m[0] == "}":
                    return m.end()
                if m[0] == ")":  # `for (u32 i = 0u; …) …`
                    at = m.end()
                    while True:  # and `else …`
                        at = _BLANK.match(self.body, at).end()  # type: ignore[union-attr]
                        at = closing(self.body, at) + 1 if self.body[at:at + 1] == "{" else _statement_end(self.body, at) + 1
                        other = _ELSE.match(self.body, at)
                        if other is None:
                            return at
                        at = closing(self.body, other.end()) + 1 if other[1] else other.end()
                depth = 0
        return len(self.body)


@dataclass(frozen=True)
class Place:
    """Where an expression points: an object, an offset in it and, for an element of an array, its size and how many there are."""

    node: Node
    offset: int = 0
    stride: int = 0
    count: int = 0


_TEXT = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(\\?)([^\n])'", re.DOTALL)
_CHARACTER = re.compile(r"\bQ(Q?)([0-9A-F]{2})\b")


def masked(text: str) -> str:
    """The code at the same offsets, without comments and strings. A character is written as a name: `'0'` is `Q30`, `'\\n'` is `QQ6E`."""
    out = without_text(text)
    for m in _TEXT.finditer(text):
        if m[2] and ord(m[2]) < 0x100:
            out = out[:m.start()] + f"{'QQ' if m[1] else 'Q'}{ord(m[2]):02X}" + out[m.end():]
    return out


def with_characters(text: str) -> str:
    return _CHARACTER.sub(lambda m: "'" + ("\\" if m[1] else "") + chr(int(m[2], 16)) + "'", text)


_SHORT_NAME = re.compile(r"[ \t]*const auto (\w+) = \[&\]\((?:u32|std::uint32_t) (\w+)\) \{ return (\w+)\(game, \2\); \};\n?")


def one_declaration_each(text: str) -> str:
    """`const u32 a = x, b = y;` as two declarations: each variable has a type of its own."""
    clean = masked(text)
    for m in reversed(list(re.finditer(r"^([ \t]*(?:constexpr |const )?u32 )\w+(?: =|,)", clean, re.M))):
        parts, start, end = [], m.end(1), m.end(1)
        while end < len(clean) and clean[end] not in ";)":
            end = _statement_end(clean, start)
            parts.append(text[start:end].strip())
            start = end + 1
        if clean[end:end + 1] != ";":  # parameters
            continue
        text = text[:m.start()] + ";\n".join(m[1] + part for part in parts) + text[end:]
    return text


def expand_accessors(text: str) -> str:
    """Some functions give a read a short name (`f(self + 8u)`); here it is written out. One that is also passed on stays."""
    at = 0
    clean = masked(text)
    while (m := _SHORT_NAME.search(clean, at)) is not None:
        end = _statement_end(clean, m.end()) if m[3] in READS else 0
        while end and clean[end] != "}":
            end = _statement_end(clean, end + 1)
        name = rf"(?<![\w.>:]){m[1]}\b"
        calls = [m.end() + x.start() for x in re.finditer(name + r"\(", clean[m.end():end])]
        if not end or len(re.findall(name, clean[m.end():end])) != len(calls):
            at = m.end()
            continue
        for call in reversed(calls):
            text = text[:call] + f"{m[3]}(game, " + text[call + len(m[1]) + 1:]
        text = text[:m.start()] + text[m.end():]
        clean = masked(text)
        at = m.start()
    return text


def _parameters(text: str) -> list[tuple[str, str]]:
    out = []
    for one in filter(None, (x.strip() for x in text.split(","))):
        words = one.split()
        out.append((words[0], words[1] if len(words) > 1 else "")) if len(words) <= 2 else out.append(("", ""))
    return out


def read_functions(sources: Mapping[str, str]) -> list[Function]:
    names: dict[str, str] = {}
    found = []
    for file, text in sources.items():
        clean = masked(text)
        values: dict[str, set[int]] = defaultdict(set)
        for m in _CONSTANT.finditer(clean):
            values[m[1]].add(int(m[2], 0))
        constants = {k: next(iter(v)) for k, v in values.items() if len(v) == 1}
        helpers = {}
        here = []
        for m in _HELPER.finditer(clean):
            helpers[m[1]] = f"{file}:{m[1]}"
            here.append((f"{file}:{m[1]}", None, m[2], "Word", m.end() - 1))
        for m in _FUNCTION.finditer(clean):
            names[m[2]] = m[1]
            here.append((m[1], int(m[1], 16), m[4], m[3], m.end() - 1))
        changing: dict[str, set[int]] = defaultdict(set)
        for m in _CHANGING.finditer(clean):
            given = m[2].split(",")
            changing[m[1]] |= {len(given) - n for n, x in enumerate(given) if re.match(r"\s*u32 &", x)}
        for key, address, parameters, kind, start in here:
            body = masked(expand_accessors(one_declaration_each(text[start:closing(clean, start) + 1])))
            found.append(Function(key, address, _parameters(parameters), body, kind, helpers, constants, {m[1]: m[2] for m in _LAMBDA.finditer(body)},
                                  [(m[1], m.start(2), closing(body, m.end() - 1), _parameters(m[2])) for m in _INNER.finditer(body)], changing=changing))
    for function in found:
        function.calls = ChainMap(function.calls, names)
    by_key = {f.key: f for f in found}
    pending = [f.key for f in found if f.address is not None]
    reached = set(pending)
    for key in pending:  # it grows: the helpers that these call, and those that those call
        called = {by_key[key].calls.get(m[1], "") for m in _CALL.finditer(by_key[key].body)}
        more = sorted(x for x in called if x in by_key and x not in reached)
        pending += more
        reached.update(more)
    return [f for f in found if f.key in reached]


def _statement_end(text: str, at: int) -> int:
    depth = 0
    while at < len(text):
        c = text[at]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth < 0:
                return at
        elif c in ",;" and depth == 0:
            return at
        at += 1
    return at


def _inner(expression: str) -> str:
    """Without the parentheses and conversions around it."""
    expression = expression.strip()
    while True:
        m = _CAST.match(expression)
        start = m.end() - 1 if m else 0
        if not expression[start:].startswith("(") or closing(expression, start) != len(expression) - 1:
            return expression
        expression = expression[start + 1:-1].strip()


def _split(expression: str, sign: str) -> list[str]:
    out, depth, start = [], 0, 0
    for i, c in enumerate(expression):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif depth == 0 and expression.startswith(sign, i):
            out.append(expression[start:i])
            start = i + len(sign)
    return [*out, expression[start:]]


def _ternary(expression: str) -> tuple[str, str, str] | None:
    """`a ? b : c`, where c can be another one."""
    parts = _split(expression, " ? ")
    if len(parts) < 2:
        return None
    condition, rest = parts[0], expression[len(parts[0]) + 3:]
    depth = level = 0
    for at, letter in enumerate(rest):
        depth += {"(": 1, "[": 1, "{": 1, ")": -1, "]": -1, "}": -1}.get(letter, 0)
        if not depth and rest.startswith(" ? ", at):
            level += 1
        elif not depth and rest.startswith(" : ", at):
            if not level:
                return condition, rest[:at], rest[at + 3:]
            level -= 1
    return None


def _choices(expression: str) -> list[str]:
    """What an expression can be: both sides of `a ? b : c`."""
    choice = _ternary(_inner(expression))
    return [expression] if choice is None else [x for side in choice[1:] for x in _choices(side)]


# What ends an operand of `*` or `<<` when it is not in parentheses: `a - n * 8` is not (a - n) * 8.
_LOOSER = {" * ": (" + ", " - ", " << ", " >> ", " & ", " | ", " ^ ", " ? "), " << ": (" & ", " | ", " ^ ", " ? ")}


def _terms(expression: str) -> list[str]:
    parts = _split(_inner(expression), " + ")
    return [_inner(parts[0])] if len(parts) == 1 else [x for part in parts for x in _terms(part)]


def _enough(knows: Collection[int], many: int = MANY_FIELDS, far: int = FAR) -> bool:
    return len(knows) >= many or max(knows, default=0) >= far


_LITTLE = r"(?!0x0[89A][0-9A-Fa-f]{6}u?\b|0u?\b)(?:0x[0-9A-Fa-f]+|\d+)u?(?![\w.])"
_COUNTED = re.compile(rf"(?<![\w.>])(?:(\w+) (?:\*|<<|>>|%|/) (?=\w)|(\w+) (?:==|!=|<=?|>=?) (?={_LITTLE})|\bfor \(u32 (\w+) = 0u;(?= ))")


class Solver:
    def __init__(self, functions: Sequence[Function], known: tuple[set[Node], set[Node]] = (set(), set())) -> None:
        self.functions = functions
        self.pointers, self.numbers = known  # what an earlier solver learned: which of two names in a sum is the pointer
        self.passed: list[tuple[Node, Node]] = []  # a variable, and the parameter or result it is
        self.shown: tuple[set[Node], set[Node]] = (set(), set())  # what the text itself says is a pointer, or a number
        self.by_key = {f.key: f for f in functions}
        self.parent: dict[Node, Node] = {}
        self.accesses: dict[Node, dict[int, Counter[str]]] = {}
        self.returned: dict[str, list[Place]] = {}  # of the functions that return different things
        self.arrays: dict[Node, dict[tuple[int, int], tuple[Counter[str], int]]] = {}
        self.links: dict[Node, dict[int, Node]] = {}
        self.parts: dict[Node, dict[tuple[int, int], tuple[Node, int]]] = {}
        self.aliases: dict[Node, Place] = {}  # `row = self + 4 * i`, used as `row + 0x10`, `row + 0x20`: arrays side by side
        self.limits: dict[Node, int] = {}  # an object that others hold side by side is no bigger than the distance between two of them
        self.sizes: dict[Node, int] = {}  # the elements of an array are as big as the step from one to the next
        self.pending: dict[tuple[str, int], list[Place]] = defaultdict(list)
        self.stores: list[tuple[str, Node, int]] = []  # function, object, the table it gets
        self.report: list[str] = []
        self.table: dict[Node, int] = {}  # the method table of an object: a class has one
        self.results: dict[str, list[Node]] = defaultdict(list)  # a function → what each call of it gave
        self.any_result: set[str] = set()  # functions that give any object

    # objects and their joins

    def find(self, node: Node) -> Node:
        root = node
        while (up := self.parent.setdefault(root, root)) != root:
            root = up
        while node != root:
            self.parent[node], node = root, self.parent[node]
        return root

    def union(self, one: Node, other: Node) -> bool:
        """Two pointers to the same object. Not if their method tables differ; what both point to is joined too, unless it cannot be the same."""
        todo = [(one, other, False)]
        while todo:
            x, y, inside = todo.pop()
            a, b = self.find(x), self.find(y)
            if a == b:
                continue
            if self.table.get(a, 0) != self.table.get(b, 0) and a in self.table and b in self.table or inside and self.clash(a, b):
                if not inside:
                    return False
                continue
            self.parent[b] = a
            for owned in (self.table, self.limits, self.sizes):
                if (known := owned.pop(b, None)) is not None:
                    owned[a] = min(known, owned.get(a, known))
            for offset, kinds in self.accesses.pop(b, {}).items():
                self.accesses.setdefault(a, {}).setdefault(offset, Counter()).update(kinds)
            for key, (kinds, count) in self.arrays.pop(b, {}).items():
                self._array(a, key, kinds, count)
            for offset, node in self.links.pop(b, {}).items():
                todo.append((self.links.setdefault(a, {}).setdefault(offset, node), node, True))
            for key, (node, count) in self.parts.pop(b, {}).items():
                todo.append((self._part(a, key, node, count), node, True))
        return True

    # evidence

    def compared(self, one: Node, other: Node) -> tuple[int, int]:
        """How many fields two objects have in common, beyond the first two words that any object has, and how many cannot be of one object."""
        if len(self.accesses.get(one, {})) > len(self.accesses.get(other, {})):
            one, other = other, one
        mine, others = self.accesses.get(one, {}), self.accesses.get(other, {})
        pointers = self.links.get(one, {}), self.links.get(other, {})
        same = different = 0
        for offset, kinds in mine.items():
            widths = {WIDTH[k] for k in kinds}
            if offset in others:
                if not widths & {WIDTH[k] for k in others[offset]} or offset in pointers[0] and set(others[offset]) == {"float"} or offset in pointers[1] and set(kinds) == {"float"}:
                    different += 1
                elif offset >= 8:
                    same += 1
            elif 4 in widths and any(offset + x in others for x in (1, 2, 3)) or widths == {1} and {WIDTH[k] for k in others.get(offset & ~3, {})} == {4}:
                different += 1
        return same, different

    def clash(self, one: Node, other: Node) -> bool:
        """They cannot be the same object."""
        a, b = self.find(one), self.find(other)
        if a in self.table and b in self.table and self.table[a] != self.table[b]:
            return True
        same, different = self.compared(a, b)
        if different and same < 4 * different:
            return True
        return any(x in self.limits and self.extent(y) > self.limits[x] for x, y in ((a, b), (b, a)))

    def _array(self, node: Node, key: tuple[int, int], kinds: Counter[str], count: int) -> None:
        before, known = self.arrays.setdefault(node, {}).get(key, (Counter(), 0))
        self.arrays[node][key] = (before + kinds, max(known, count))

    def _part(self, node: Node, key: tuple[int, int], inner: Node, count: int) -> Node:
        there, known = self.parts.setdefault(node, {}).get(key, (inner, 0))
        self.parts[node][key] = (there, max(known, count))
        if key[1]:
            self._limit(there, key[1])
        return there

    def _limit(self, node: Node, size: int, step: bool = False) -> None:
        root = self.find(node)
        for known in (self.limits, self.sizes) if step else (self.limits,):
            known[root] = min(size, known.get(root, size))

    def link(self, place: Place) -> Node | None:
        if place.stride:
            return None
        root = self.find(place.node)
        return self.links.setdefault(root, {}).setdefault(place.offset, ("f", root, place.offset))

    def same(self, node: Node, place: Place | None) -> None:
        """The pointer `node` points where `place` says."""
        if place is None:
            return
        if place.offset == 0 and not place.stride:
            self.union(node, place.node)
        elif place.stride != 1:
            root = self.find(place.node)
            self.union(self._part(root, (place.offset, place.stride), node, place.count), node)

    # one function

    def lives(self, f: Function) -> list[tuple[Node, str, int]]:
        """Splits each variable where a new value starts, and gives what is assigned to each."""
        f.versions = {name: [(0, 0)] for kind, name in f.parameters if kind == "u32"}
        f.scopes = {(name, 0): (0, len(f.body)) for name in f.versions}
        counts = Counter(dict.fromkeys(f.versions, 1))
        addresses = {*f.versions, *re.findall(r"\bu32 (\w+)(?: =|;)", f.body)}
        assigned = []
        for m in _ASSIGNED.finditer(f.body):
            declared, name = m[1], m[2]
            if (name not in f.versions if not declared else name not in addresses) or (m[0].endswith(";") and not declared):
                continue
            end = _statement_end(f.body, m.end()) if m[0].endswith("= ") else m.end()
            if declared:
                life = counts[name]
                counts[name] += 1
                f.versions.setdefault(name, []).append((end, life))
                f.scopes[name, life] = life, f.block_end(m.start())
                if declared != "u32 ":
                    f.others.add((name, life))
                elif m[0].endswith("= "):
                    assigned.append((("v", f.key, name, life), f.body[m.end():end], m.end()))
                continue
            current = f.variable(name, m.start())
            if current is None:
                continue
            before = f.body[:m.start()]
            straight = before.count("{") - before.count("}") == 1 and before.count("(") == before.count(")") and before.rstrip()[-1:] in "{};"
            life = int(str(current[3]))
            if straight and str(current[2]) == name:
                f.scopes[name, counts[name]] = f.scopes[name, life]
                life = counts[name]
                f.versions[name].append((end, life))
                counts[name] += 1
            assigned.append((("v", f.key, current[2], life), f.body[m.end():end], m.end()))
        for name in dict.fromkeys([*f.versions, *(x for *_, parameters in f.inner for _, x in parameters if x.isidentifier())]):
            steps = {str(int(x.rstrip("u"), 0)) if x[-1:].isdigit() or x[:-1].isalnum() else "?" for x in re.findall(rf"(?<![\w.>]){name} [+-]= ((?:0x[0-9A-Fa-f]+|\d+)u?(?=[;,)]))?", f.body)}
            steps |= {"1"} if re.search(rf"(?:\+\+|--){name}\b|(?<![\w.>]){name}(?:\+\+|--)", f.body) else set()
            if steps:
                f.moves[name] = int(next(iter(steps))) if len(steps) == 1 and next(iter(steps)).isdigit() else 1
        return [(node, one, at) for node, text, at in assigned for one in _choices(text)]

    def ordered(self, f: Function, terms: list[str], at: int) -> list[str] | None:
        """The terms of a sum with the pointer first: `index + table` is `table + index`. None: two names, and nothing says which one is the pointer."""
        plain = [n for n, x in enumerate(terms) if not _NUMBER.match(x) and x not in f.constants and self._scaled(f, x, at) is None]
        if len(plain) != 2 or not re.fullmatch(r"\w+", terms[plain[1]]):
            return terms
        if terms[plain[1]] in f.on_stack:
            return None
        first, second = (self._pointer(f, terms[n], at) for n in plain)
        if second is None or first is None:  # an `s32`: a number
            return terms
        one, other = ((x.node in self.pointers) - (x.node in self.numbers) for x in (first, second))
        if one == other or one < other and not re.fullmatch(r"\w+", terms[plain[0]]):
            return None
        if one < other:
            a, b = plain
            terms = [*terms[:a], terms[b], *terms[a + 1:b], terms[a], *terms[b + 1:]]
        return terms

    def place(self, f: Function, expression: str, at: int) -> Place | None:
        base: Place | None = None
        offset = stride = count = 0
        terms = self.ordered(f, _terms(expression), at)
        if terms is None:
            return None
        for term in terms:
            if _NUMBER.match(term):
                offset += int(term.rstrip("u"), 0)
            elif term in f.constants:
                offset += f.constants[term]
            elif scaled := self._scaled(f, term, at):
                if stride:
                    return None
                stride, count = scaled
            elif base is None:
                base = self._pointer(f, term, at)
                if base is None:
                    return None
            elif re.fullmatch(r"\w+", term) and not stride:
                stride, count = 1, self._bound(f, term, at)
            else:
                return None
        if base is None or (stride and base.stride and base.stride not in f.moves.values()) or offset >= GAME_MEMORY:  # an index in a table
            return None
        return Place(base.node, base.offset + offset, stride or base.stride, count or base.count)

    def _scaled(self, f: Function, term: str, at: int) -> tuple[int, int] | None:
        for sign in (" * ", " << "):
            raw = _split(term, sign)
            if len(raw) != 2 or any(len(_split(x, looser)) != 1 for x in raw for looser in _LOOSER[sign]):
                continue
            sides = [_inner(x) for x in raw]
            if sign == " * " and _NUMBER.match(sides[0]):
                sides.reverse()
            if _NUMBER.match(sides[1]):
                size = int(sides[1].rstrip("u"), 0)
                return (size if sign == " * " else 1 << size), self._bound(f, sides[0], at)
        return None

    @staticmethod
    def _bound(f: Function, index: str, at: int) -> int:
        """How many there are, when the loop around it says it."""
        found = None
        for found in re.finditer(rf"\bfor \((?:u32|s32) {re.escape(index)} = [^;]*; {re.escape(index)} (?:<|!=) (?:(0x[0-9A-Fa-f]+|\d+)u?\b)?", f.body[:at]):
            pass
        return int(found[1], 0) if found and found[1] else 0

    def _pointer(self, f: Function, term: str, at: int) -> Place | None:
        if re.fullmatch(r"\w+", term):
            node = f.variable(term, at)
            return self.aliases.get(node, Place(node, 0, f.moves.get(term, 0))) if node else None
        if (m := re.match(r"(\w+)\(", term)) and m[1] in f.lambdas and closing(term, m.end() - 1) == len(term) - 1:
            return self.place(f, f.lambdas[m[1]], at)
        m = _CALL.match(term)
        if m is None or closing(term, m.end(1)) != len(term) - 1:
            return None
        if m[1] == "word":
            inner = self.place(f, arguments(term[m.end(1) + 1:-1])[1], at)
            node = self.link(inner) if inner else None
            return Place(node) if node else None
        if m[1] not in f.calls:
            return None
        given: Node = ("c", f.key, at, term)
        if given not in self.parent:
            self.results[f.calls[m[1]]].append(self.find(given))
        return Place(given)

    def read(self, f: Function) -> None:
        stack = f.on_stack = set(re.findall(r"\bu32 (\w+) = \w*frame\w*\.at\(", f.body)) | set(re.findall(r"\bu32 (\w+) = \w+\.at\(", f.body))
        integers = [name for kind, name in f.parameters if kind in ("u32", "s32")]
        assigned = self.lives(f)
        for name in stack:
            f.versions.pop(name, None)
        for number, name in enumerate(integers):
            if name in f.versions:
                self.union(("p", f.key, number), ("v", f.key, name, 0))
        self._shown_by_use(f)
        for node, text, at in assigned:
            self._shown_by_value(node, text)
            if node[2] in stack:
                continue
            place = self.place(f, text, at)
            if place is not None and place.node[:3] == node[:3]:  # it moves along what it points to
                self.union(node, place.node)
                continue
            if place is not None and place.stride > 1:
                later = min((start for start, _ in f.versions.get(str(node[2]), []) if start > at + len(text)), default=len(f.body))
                used = [int(x.rstrip("u"), 0) for x in re.findall(rf"\b{node[2]} \+ ((?:0x[0-9A-Fa-f]+|\d+)u?)(?! \*)", f.body[at:later])]
                if max(used, default=0) >= place.stride:
                    self.aliases[node] = place
                    continue
            self.same(node, place)
        if f.kind not in ("Void", "Float"):
            returned = [self.place(f, m[1], m.start()) for m in re.finditer(r"\breturn ([^;]+);", f.body)
                        if m[1].count("(") == m[1].count(")")]  # else it is cut inside a function written there
            for m in re.finditer(r"\breturn ([^;]+);", f.body):
                self._shown_by_value(("r", f.key), m[1])
            places = list(dict.fromkeys(x for x in returned if x is not None))
            if len(places) == 1:
                self.same(("r", f.key), places[0])
            else:  # one of them can be what the register had
                self.returned[f.key] = places
                self.passed += [(x.node, ("r", f.key)) for x in places if not x.stride]
        for of, start, _, parameters in f.inner:
            for number, (kind, name) in enumerate(parameters):
                if kind == "u32" and (node := f.variable(name, start)) is not None:
                    self.union(("p", f"{f.key}@{of}", number), node)
            for m in re.finditer(rf"(?<![\w.>]){of}\(", f.body):
                for number, ((kind, _), text) in enumerate(zip(parameters, arguments(f.body[m.end():closing(f.body, m.end() - 1)]), strict=False)):
                    if kind == "u32" and text.strip():
                        self._passes(f, text, m.start(), (f"{f.key}@{of}", number))
        for m in _CALL.finditer(f.body):
            given = arguments(f.body[m.end(1) + 1:closing(f.body, m.end(1))])[1:]
            if m[1] in READS or m[1] in WRITES:
                self._access(f, m[1], given, m.start())
            elif (callee := self.by_key.get(f.calls.get(m[1], ""))) is not None:
                wanted = [kind in ("u32", "s32") for kind, _ in callee.parameters]
                number = 0
                for integer, text in zip(wanted, given, strict=False):
                    if integer:
                        self._passes(f, text, m.start(), (callee.key, number))
                    number += integer

    def _passes(self, f: Function, text: str, at: int, to: tuple[str, int]) -> None:
        self._shown_by_value(("p", *to), text)
        if (place := self.place(f, text, at)) is not None:
            self.pending[to].append(place)
            if not place.stride:
                self.passed.append((place.node, ("p", *to)))

    # which of two names in a sum is the pointer

    def _shown_by_value(self, node: Node, text: str) -> None:
        """A small number is no address, and neither is a product, a shift or a remainder."""
        text = _inner(text.strip())
        while (m := re.match(r"(?:static_cast<(?:u32|s32|std::uint32_t|std::int32_t|s16|s8)>|signed_of)\(", text)) and closing(text, m.end() - 1) == len(text) - 1:
            text = _inner(text[m.end():-1])
        if _NUMBER.match(text) and (value := int(text.rstrip("u"), 0)):
            self.shown[value < GAME_MEMORY].add(node)
        elif re.match(r"(?:u8|s8|u16|s16)_at\(", text) and closing(text, text.index("(")) == len(text) - 1:
            self.shown[1].add(node)
        elif not any(len(_split(text, x)) > 1 for x in (" + ", " - ", " & ", " | ", " ^ ", " ? ", " == ", " != ", " < ", " > ", " && ", " || ")) and any(
                len(_split(text, x)) > 1 for x in (" * ", " / ", " % ", " << ", " >> ")):
            self.shown[1].add(node)

    def _shown_by_use(self, f: Function) -> None:
        """What is multiplied, shifted, compared with a small number or counted from zero is a number."""
        for m in _COUNTED.finditer(f.body):
            name = next(x for x in m.groups() if x)
            if name in f.versions and (node := f.variable(name, m.end() - 1)) is not None:
                self.shown[1].add(node)

    def learned(self) -> tuple[set[Node], set[Node]]:
        """The variables that are a pointer and those that are a number: what the text says of them, of what they are joined with, and of what they are passed to."""
        said = [{self.find(x) for x in those} for those in self.shown]
        said[0] |= {self.find(x) for known in (self.accesses, self.arrays, self.links, self.table) for x, what in list(known.items()) if what}
        edges = [(self.find(x), self.find(to)) for x, to in self.passed]
        edges += [(self.find(x), self.find(("r", key))) for key, those in self.results.items() for x in those]
        inside = [(self.find(root), self.find(node), stride) for root, parts in list(self.parts.items()) for (_, stride), (node, _) in list(parts.items())]
        out: list[set[Node]] = []
        for number, known in enumerate(said):
            while True:  # what a function does with its parameter holds for all that is passed to it
                more = {x for x, to in edges if to in known} | {b for a, b, stride in inside if a in known and not (number and stride)} | {a for a, b, stride in inside if b in known and not (number and stride)}
                if more <= known:
                    break
                known |= more
            out.append(known)
        given: dict[Node, set[int]] = defaultdict(set)  # and what all its callers pass is what it gets
        for x, to in edges:
            given[to] |= {n for n in (0, 1) if x in out[n]}
        for to, kinds in given.items():
            if len(kinds) == 1 and not any(to in known for known in out):
                out[next(iter(kinds))].add(to)
        return {x for x in list(self.parent) if self.find(x) in out[0]}, {x for x in list(self.parent) if self.find(x) in out[1]}

    def _access(self, f: Function, name: str, given: list[str], at: int) -> None:
        place = self.place(f, given[0], at)
        if place is None:
            return
        kind = READS.get(name) or WRITES[name]
        root = self.find(place.node)
        if not place.stride:
            self.accesses.setdefault(root, {}).setdefault(place.offset, Counter())[kind] += 1
            if name == "put" and len(given) > 1:
                value = _inner(given[1])
                if place.offset == 0 and re.fullmatch(r"0x08C[0-9A-F]{5}u", value):
                    self.stores.append((f.key, place.node, int(value[:-1], 16)))
                elif (held := self.place(f, value, at)) is not None and (link := self.link(place)) is not None:
                    self.same(link, held)
        elif place.stride >= WIDTH[kind]:
            self._array(root, (place.offset, place.stride), Counter([kind]), place.count)

    # all together

    def solve(self, tables: Mapping[int, Sequence[int]], split: Iterable[tuple[str, int]], seen: Seen | None = None) -> set[tuple[str, int]]:
        self._methods(tables)
        self._seen(seen or {})
        for f in self.functions:
            self.read(f)
        self._stored_tables(tables)
        generic = set(split)
        for one in generic:
            if not self.pending.pop(one, None):
                raise ValueError(f"split {one[0]}.{one[1]}: nothing is passed to it")
        self._plain_first()
        return generic | self._through_calls()

    def _methods(self, tables: Mapping[int, Sequence[int]]) -> None:
        """The first parameter of a method is an object of its table."""
        owners: dict[int, list[int]] = defaultdict(list)
        for table, methods in tables.items():
            self.table[self.find(("t", table))] = table
            for method in dict.fromkeys(methods):
                owners[method].append(table)
        for method, of in owners.items():
            if (key := f"{method:08X}") in self.by_key:
                if len(of) == 1:
                    self.union(("t", of[0]), ("p", key, 0))
                else:
                    self.report.append(f"{key}: a method of {len(of)} tables, so its object is of a base class")

    def _seen(self, seen: Seen) -> None:
        """What the running game says: a function that got objects of one table takes that class."""
        for (address, number), found in sorted(seen.items()):
            key = f"{address:08X}"
            if key not in self.by_key or number >= sum(kind in ("u32", "s32") for kind, _ in self.by_key[key].parameters):
                continue
            if len(found) > 1:
                self.report.append(f"{key}.{number} gets objects of {len(found)} tables: it is of a base class")
                continue
            table = next(iter(found))
            name = [name for kind, name in self.by_key[key].parameters if kind in ("u32", "s32")][number]
            put = re.search(rf"\bput\(game, {re.escape(name)}, (0x08C[0-9A-F]{{5}})u\)", self.by_key[key].body)
            if put and int(put[1], 16) != table:  # it makes or destroys the part of the object that is of a base class
                self.report.append(f"{key}.{number} puts the table {put[1][2:]} in its object, but it gets objects of table {table:08X}: one derives from the other")
                continue
            root = self.find(("t", table))
            self.table.setdefault(root, table)
            if not self.union(root, ("p", key, number)):
                self.report.append(f"{key}.{number} is a method of table {self.table[self.find(('p', key, number))]:08X}, but it gets objects of table {table:08X}: one derives from the other")

    def _stored_tables(self, tables: Mapping[int, Sequence[int]]) -> None:
        """An object is of the table that a function puts in it: the last of a constructor, which starts with those of its bases, or its own in a destructor."""
        stored: dict[tuple[str, Node], list[int]] = defaultdict(list)
        for key, node, table in self.stores:
            if table in tables:
                stored[key, self.find(node)].append(table)
        for (key, node), those in stored.items():
            address = self.by_key[key].address
            own = [x for x in those if address in tables[x]]
            self.union(("t", (own or those[-1:])[0]), node)

    def _knowledge(self) -> dict[Node, set[int]]:
        """The offsets that a function, and those it hands the object to, know of it."""
        known: dict[Node, set[int]] = defaultdict(set)
        for root, fields in self.accesses.items():
            known[self.find(root)] |= set(fields)
        for root, arrays in self.arrays.items():
            known[self.find(root)] |= {offset + stride for offset, stride in arrays}
        for root, parts in self.parts.items():
            known[self.find(root)] |= {offset for offset, _ in parts}
        handed = [(self.find(("p", *one)), self.find(x.node), x.offset) for one, places in self.pending.items() for x in places if not x.stride]
        for _ in range(DEEP):
            changed = False
            for root, links in self.links.items():
                if DEEPER not in known.get(self.find(root), ()) and any(_enough(known.get(self.find(x), ()), INSIDE_MANY, INSIDE_FAR) for x in links.values() if self.find(x) != self.find(root)):
                    known[self.find(root)].add(DEEPER)
                    changed = True
            for inner, outer, offset in handed:
                more = {x + offset for x in known.get(inner, ())} - known[outer] if inner != outer else set()
                if more:
                    known[outer] |= more
                    changed = True
            if not changed:
                break
        return known

    def _through_calls(self) -> set[tuple[str, int]]:
        """Joins what a function gets with its parameter, and what it gives with what its callers do with it, where there is evidence for it.

        Allocators, copies and list helpers get and give any object: joining those would make one class of half the game."""
        known = self._knowledge()
        items: dict[Node, list[Place]] = {("p", *one): places for one, places in self.pending.items()}
        for key in sorted(self.results.keys() | self.returned.keys()):
            items["r", key] = [*self.returned.get(key, ()), *map(Place, self.results.get(key, ()))]
        knows = {one: known.get(self.find(one), set()) for one in items}
        self.anything: dict[Node, str] = {}
        for sure in (True, False, True, False):
            for unknown in (False, True):  # what only hands its pointer on or stores it comes last: by then the others may have shown that it is a list of numbers
                while self._round(items, knows, sure, unknown):
                    pass
                self._plain_first()
                for one in [x for x in items if x[0] == "p" and x[1:] not in self.pending]:
                    del items[one]
        for one, places in items.items():
            self.anything[one] = f"{len({self.find(x.node) for x in places})} different ones"
        for one, what in sorted(self.anything.items(), key=lambda x: str(x[0])):
            if one[0] == "p":
                self.report.append(f"{one[1]}.{one[2]} takes any object: it gets {what}")
            else:
                self.any_result.add(str(one[1]))
        self.pending.clear()
        return {(str(one[1]), int(str(one[2]))) for one in self.anything if one[0] == "p"}

    def _round(self, items: dict[Node, list[Place]], knows: Mapping[Node, set[int]], sure: bool, unknown: bool) -> bool:
        """Goes once over the parameters and results that are open; the settled ones leave the list. Whether anything was joined."""
        moved = False
        for one in list(items):
            if not unknown and not self._known(one) and not self.links.get(self.find(one)) or one[0] == "p" and self.plain(one):  # _plain_first takes the numbers
                continue
            settled, joined = self._settle(one, items[one], knows[one], sure)
            moved |= joined
            if settled:
                del items[one]
                if one[0] == "p":
                    self.pending.pop((str(one[1]), int(str(one[2]))), None)
        return moved

    def _settle(self, one: Node, places: Sequence[Place], knows: set[int], sure: bool) -> tuple[bool, bool]:
        """Whether it is decided what an item is, and whether something was joined."""
        own = self.find(one)
        inside = [x for x in places if x.offset or x.stride]
        others = [x for x in dict.fromkeys(self.find(x.node) for x in places if not x.offset and not x.stride) if x != own]
        tables = {self.table[x] for x in [own, *others] if x in self.table}
        if own not in self.table and len(tables) > 1:
            self.anything[one] = f"objects of {len(tables)} tables"
            return True, False
        joined = False
        enough = _enough(knows)
        if own in self.table:
            for other in others:
                if self.table.get(other, self.table[own]) != self.table[own]:
                    if sure:
                        return False, False
                    self.report.append(f"{_said(one)} gets objects of table {self.table[own]:08X}, but {_said(next(x.node for x in places if self.find(x.node) == other))} of another is passed to it")
            others = [x for x in others if self.table.get(x, self.table[own]) == self.table[own]]
        if inside and knows and len(others) > 1 and (sure or not enough):  # it is a part of other objects: what is bigger only starts with one
            self._give(one, inside)
            if self.find(one) in self.limits:
                self._give(one, [x for x in places if x not in inside and (self.find(x.node) in self.table) == (self.find(one) in self.table)])
            return True, True
        elif len(others) > 1 and (sure or not enough):
            for n, a in enumerate(others[:COMPARED]):
                for b in others[n + 1:COMPARED]:
                    if self.find(a) != self.find(b) and self.compared(self.find(a), self.find(b))[0] >= ENOUGH and not self.clash(a, b):
                        joined |= self.union(a, b)
            if len({self.find(x) for x in others}) > 1:
                return False, joined
        for other in others:
            if self.find(other) != self.find(own) and not self.clash(own, other):
                joined |= self.union(own, other)
        if inside and (knows or len(inside) == 1):
            self._give(one, inside)
            joined = True
        return True, joined

    def _give(self, node: Node, places: Sequence[Place]) -> None:
        """A parameter gets these: each is its object, or has it inside."""
        own = self.extent(node)
        offsets: dict[Node, set[int]] = defaultdict(set)
        for place in places:
            if not place.stride:
                offsets[self.find(place.node)].add(place.offset)
        for known in map(sorted, offsets.values()):
            for before, after in zip(known, known[1:], strict=False):
                if after - before >= own:
                    self._limit(node, after - before)
        for place in places:
            limit = self.limits.get(self.find(node))
            if limit and not place.offset and not place.stride and self.extent(place.node) > limit and self.extent(node) <= limit:
                self.union(self._part(self.find(place.node), (0, 0), node, 0), node)
            elif place.offset or place.stride or not self.clash(node, place.node):
                self.same(node, place)

    def extent(self, node: Node, seen: set[Node] | None = None) -> int:
        """How far the fields known so far of an object reach."""
        seen = set() if seen is None else seen
        root = self.find(node)
        seen.add(root)
        ends = [offset + max(WIDTH[k] for k in kinds) for offset, kinds in self.accesses.get(root, {}).items()]
        ends += [offset + stride * max(count, 1) for (offset, stride), (_, count) in self.arrays.get(root, {}).items()]
        for (offset, stride), (inner, count) in self.parts.get(root, {}).items():
            if self.find(inner) not in seen:
                ends.append(offset + (stride * max(count, 1) or self.extent(inner, seen)))
        return (max(ends, default=0) + 3) & ~3

    def first_elements(self) -> None:
        self._steps()
        self._starts()
        self._steps()

    def _starts(self) -> None:
        """The start of an array, or of another of its elements, points to an element."""
        for root in [x for x in list(self.parts) if self.find(x) == x]:
            for offset, stride in [x for x in self.parts.get(root, {}) if x[1]]:
                if self.find(root) != root or (offset, stride) not in self.parts[root]:
                    continue
                element, count = self.parts[root][offset, stride]
                for at, step in [x for x in self.parts[root] if not x[1] and x[0] >= offset]:
                    one = self.parts[root][at, step][0]
                    which, inside = divmod(at - offset, stride)
                    if not inside and which < max(count, 1) and self.extent(one) <= stride and self.find(one) not in (self.find(element), root):
                        self.union(element, one)

    def _steps(self) -> None:
        """A pointer from which one steps from element to element, and that has nothing beyond the first, points to an element."""
        todo = [x for x in dict.fromkeys([*self.parts, *self.arrays]) if self.find(x) == x]
        for root in todo:
            if self.find(root) != root:
                continue
            parts, arrays = self.parts.get(root, {}), self.arrays.get(root, {})
            strides = {stride for _, stride in parts if stride} | {stride for (_, stride), (kinds, _) in arrays.items() if stride > max(WIDTH[k] for k in kinds)}
            fields = [*self.accesses.get(root, {}), *(x for x, _ in parts), *(x for x, _ in arrays), *self.links.get(root, {})]
            if len(strides) != 1 or max(fields) >= max(strides):
                continue
            for offset, _ in [x for x in arrays if x[1] in strides]:
                self.accesses.setdefault(root, {}).setdefault(offset, Counter()).update(arrays.pop((offset, max(strides)))[0])
            for offset, _ in [x for x in parts if x[1]]:
                node, _ = parts.pop((offset, max(strides)))
                if offset:
                    self._part(root, (offset, 0), node, 0)
                else:
                    todo.append(self.find(node))
                    self.union(node, root)
            self._limit(root, max(strides), step=True)

    def _known(self, node: Node) -> bool:
        root = self.find(node)
        return bool(self.accesses.get(root) or self.arrays.get(root) or self.parts.get(root))

    def _plain_first(self) -> None:
        """A function that takes a number or a vector says what is there, not whose it is: its callers' objects stay apart."""
        while True:
            passed_on = {self.find(place.node) for places in self.pending.values() for place in places}
            ready = [one for one in self.pending if (own := self.find(("p", *one))) not in passed_on and self.plain(own)]
            if not ready:
                return
            for one in ready:
                name = str(self.plain(("p", *one)))
                for place in self.pending.pop(one):
                    root = self.find(place.node)
                    if name not in WIDTH and place.stride != 1:
                        key = (place.offset, place.stride)
                        there = self._part(root, key, ("p", *one), place.count)
                        if (self.plain(there) or "") < name:  # it was a Vector3 for another function
                            self.parts[root][key] = (("p", *one), place.count)
                    elif name in WIDTH and not place.stride:
                        self.accesses.setdefault(root, {}).setdefault(place.offset, Counter())[name] += 1
                    elif name in WIDTH and place.stride >= WIDTH[name]:
                        self._array(root, (place.offset, place.stride), Counter([name]), place.count)

    def plain(self, root: Node, around: frozenset[Node] = frozenset()) -> str | None:
        """The name of a pointer to numbers, or to a vector: it needs no struct of its own."""
        root = self.find(root)
        around |= {root}
        if self.links.get(root):
            return None
        fields: dict[int, Counter[str]] = {offset: Counter(kinds) for offset, kinds in self.accesses.get(root, {}).items()}
        arrays = dict(self.arrays.get(root, {}))
        for (offset, stride), (node, _) in self.parts.get(root, {}).items():
            inner = self.find(node)
            name = self.plain(inner, around) if inner not in around else None
            if name is None or stride and stride != WIDTH.get(name):
                return None
            if stride:
                arrays[offset, stride] = (Counter([name]), 0)
            for x in range(1 if name in WIDTH else int(name[-1])):
                fields.setdefault(offset + 4 * x, Counter())[name if name in WIDTH else "float"] += 1
        if not (fields or arrays):
            return None
        if 0 not in fields and all(offset for offset, _ in arrays):
            return None
        if (arrays or set(fields) == {0}) and self.sizes.get(root, 0) <= 4:
            kind, mixed = _usual(sum([*fields.values(), *(k for k, _ in arrays.values())], Counter()))
            size = WIDTH[kind]
            if mixed or any(x % size for x in fields) or any(stride != size or x % size for x, stride in arrays):
                return None
            return kind
        if set(fields) in ({0, 4, 8}, {0, 4, 8, 0xC}) and all(set(k) <= {"float", "u32"} for k in fields.values()) and sum("float" in k for k in fields.values()) > 1:
            return "Vector4" if 0xC in fields else "Vector3"
        return None


def _said(node: Node) -> str:
    """`08940000.0` for a parameter, `08940000.car` for a variable."""
    return ".".join(str(x) for x in node[1:3]) if node[0] in ("p", "v") else " ".join(map(str, node))


# --- from joined pointers to structs --------------------------------------------------------------------------------------


def _usual(kinds: Counter[str]) -> tuple[str, bool]:
    """The kind of a field from how it is accessed, and whether it is also accessed with another width."""
    widths: Counter[int] = Counter()
    for kind, n in kinds.items():
        widths[WIDTH[kind]] += n
    width = max(widths, key=lambda w: (widths[w], w))
    here = Counter({k: n for k, n in kinds.items() if WIDTH[k] == width})
    if width == 4:
        return ("float" if here["float"] else "s32" if here["s32"] and not here["u32"] else "u32"), len(widths) > 1
    unsigned, signed = ("u8", "s8") if width == 1 else ("u16", "s16")
    return (signed if here[signed] > here[unsigned] else unsigned), len(widths) > 1


def _vector(name: str, letters: str) -> Class:
    return Class(name, 4 * len(letters), {4 * i: Field(4 * i, "float", letter) for i, letter in enumerate(letters)})


VECTORS = {"Vector3": _vector("Vector3", "xyz"), "Vector4": _vector("Vector4", "xyzw")}  # three or four floats in a row, whoever uses them


class Builder:
    def __init__(self, solver: Solver, hand: Hand) -> None:
        self.solver = solver
        self.hand = hand
        self.types = Types(report=solver.report)
        self.names: dict[Node, str] = {}
        self.building: set[Node] = set()
        self.taken: Counter[str] = Counter()
        self.homes: dict[Node, int] = {}
        self.made: dict[str, Node] = {}  # struct → its object
        self.kinds: dict[tuple[Node, int], str] = {}

    def reference(self, text: str) -> Node:
        """The object of a line by hand."""
        base, *followed = text.split("->")
        address, _, which = base.partition(".")
        if address not in self.solver.by_key:
            raise ValueError(f"{text}: {address} is not a function of the blocks")
        f = self.solver.by_key[address]
        node: Node | None = ("p", address, int(which)) if which.isdigit() else ("r", address) if which == "result" else f.variable(which, len(f.body))
        if node is None:
            raise ValueError(f"{text}: there is no variable {which}")
        for offset in followed:
            node = self.solver.links.get(self.solver.find(node), {}).get(int(offset, 0))
            if node is None:
                raise ValueError(f"{text}: the field at {offset} is not used as a pointer")
        return self.solver.find(node)

    def build(self) -> Types:
        s = self.solver
        for one, other in self.hand.of("join"):
            a, b = self.reference(one), self.reference(other)
            if a == b:
                raise ValueError(f"join {one} {other}: they are already the same")
            s.union(a, b)
        s.first_elements()
        self._name()
        self.kinds = {(self.reference(of), int(offset, 0)): kind for of, offset, kind in self.hand.of("kind")}
        given = {self.reference(o): name for o, name in self.hand.of("name")}
        self.names |= given
        order = dict(self.names)
        for of, name, _ in self.hand.of("class"):  # they keep their place in the order: what is found out of the others does not change
            self.names[self.reference(of)] = name
        for root in sorted(self.names, key=lambda r: order.get(r, self.names[r])):
            if self.names[root] in VECTORS:
                self.types.classes[self.names[root]] = VECTORS[self.names[root]]
            elif not self._number(root):
                self._struct(root)
        if self.kinds:
            raise ValueError("; ".join(f"kind {self.names[root]} {offset:#x}: no field is accessed there" for root, offset in self.kinds))
        self._fit()
        self._pointers()
        for (of,) in self.hand.of("words"):
            self._words(self._class_of(of))
        for of, name in self.hand.of("written"):
            self._written(self._class_of(of), name)
        for of, offset, name in self.hand.of("field"):  # after `words`: some are inside a struct until then
            one = self.types.classes[self._class_of(of)]
            before = one.fields.get(int(offset, 0))
            if before is None:
                raise ValueError(f"field {of} {offset}: {one.name} has no field there")
            one.fields[before.offset] = Field(before.offset, before.kind, name)
        for of, size in [*self.hand.of("size"), *((of, size) for of, _, size in self.hand.of("class"))]:  # last: what became one word takes less in the struct where it is
            one = self.types.classes[self._class_of(of)]
            if int(size, 0) < (fields := max((offset + self.types.bytes_of(f.kind) for offset, f in one.fields.items()), default=0)):
                raise ValueError(f"size {of} {size}: its fields already take {fields:#x}")
            one.bytes = int(size, 0)
        return self.types

    def _written(self, computed: str, name: str) -> None:
        t = self.types
        for one in t.classes.values():
            for offset, f in list(one.fields.items()):
                if f.kind.partition("[")[0] == computed:
                    raise ValueError(f"{name} is inside {one.name}, at {offset:#x}: say what that is first")
                if f.kind.partition("[")[0] == f"*{computed}":
                    one.fields[offset] = Field(offset, f"*{name}" + f.kind[len(computed) + 1:], f.name)
        t.classes.pop(computed)
        for places in (t.parameters, t.results, t.locals, *t.lives.values()):
            for at in [at for at, kind in places.items() if kind == computed]:
                places[at] = name

    def _words(self, name: str) -> None:
        t = self.types
        length = t.classes.pop(name).bytes
        roots = {kind: root for root, kind in self.names.items()}
        for one in t.classes.values():
            for offset, f in list(one.fields.items()):
                one.fields[offset] = Field(offset, re.sub(rf"^(\*?){name}(?=\[|$)", r"\1u32", f.kind), f.name)
                if f.kind != name:
                    continue
                after = min((x for x in one.fields if x > offset), default=one.bytes)
                end = offset + 4
                for at, kinds in sorted(self.solver.accesses.get(self.solver.find(roots[one.name]), {}).items()) if one.name in roots else ():
                    kind = _usual(kinds)[0]
                    if end <= at and at + WIDTH[kind] <= min(offset + length, after):  # the words that were seen as its own
                        one.fields[at] = Field(at, kind, f"f{at:X}")
                        end = at + WIDTH[kind]
            one.fields = dict(sorted(one.fields.items()))
        for found in (t.parameters, t.results, t.locals, *t.lives.values()):
            found.update({key: "u32" for key, kind in found.items() if kind == name})  # type: ignore[attr-defined]

    def _fit(self) -> None:
        """What was built inside a struct can have grown since: every field in its place again, and out what is not aligned or is inside another."""
        t = self.types

        def align(kind: str) -> int:  # as include/gt/memory.hpp has it
            element = kind.partition("[")[0]
            size = t.classes[element].bytes if element in t.classes else WIDTH.get(element, 4)
            return 4 if size % 4 == 0 else 2 if size % 2 == 0 else 1

        changed = True
        while changed:
            changed = False
            for one in t.classes.values():
                end = 0
                for offset, inner in sorted(one.fields.items()):
                    why = "not aligned" if offset % align(inner.kind) else "inside the one before" if offset < end else ""
                    if not why and one.bytes % align(inner.kind):
                        why = f"in a struct of {one.bytes:#x} bytes"
                    if why:
                        self.solver.report.append(f"{one.name} +{offset:#x} is left out: {inner.kind} {why}")
                        del one.fields[offset]
                        changed = True
                        continue
                    end = offset + t.bytes_of(inner.kind)
                if end > one.bytes:
                    one.bytes = end + -end % 4 if any(align(x.kind) == 4 for x in one.fields.values()) else end
                    changed = True

    def _class_of(self, text: str) -> str:
        root = self.reference(text)
        if self.names.get(root) not in self.types.classes:
            raise ValueError(f"{text}: no field of it is used")
        return self.names[root]

    def _name(self) -> None:
        """A name that says where to find the object: the first function that gets it, or returns it, or has it in a variable."""
        s = self.solver
        best: dict[Node, tuple[int, str, str]] = {}
        for node in list(s.parent):
            key = str(node[1]) if node[0] in "prvc" else ""
            address = s.by_key[key].address if key in s.by_key else None
            if address is None:
                continue
            last = {"p": "" if node[-1] == 0 else f"_{node[-1]}", "r": "_result", "v": f"_{node[2] if len(node) > 2 else ''}", "c": "_given"}[str(node[0])]
            rank = ("prvc".index(str(node[0])), f"{address:08X}", last)
            root = s.find(node)
            if root not in best or rank < best[root]:
                best[root] = rank
        for root, (_, address, last) in sorted(best.items(), key=lambda x: (x[1], str(x[0]))):
            self.names[root] = self._unique(f"Object_{address}{last}".replace("@", "_"))
            self.homes[root] = int(address, 16)
        for root in dict.fromkeys(s.find(x) for x in list(s.parent)):
            if (plain := s.plain(root)) is not None:
                self.names[root] = plain
        while True:
            more: dict[Node, str] = {}
            for root in [x for x in self.names if s.find(x) == x and not self._number(x)]:
                for offset, node in s.links.get(root, {}).items():
                    if (to := s.find(node)) not in self.names and to not in more:
                        more[to] = self._unique(f"{self.names[root]}_{offset:X}")
                        self.homes[to] = self.homes[root]
            if not more:
                break
            self.names |= more

    def _unique(self, name: str) -> str:
        """A variable can hold one object and then another: the second is `..._v2`."""
        name += "_" * name.endswith("_at")  # include/gt/memory.hpp has `Name_at` for the fields of `Name`
        self.taken[name] += 1
        return name + (f"_v{self.taken[name]}" if self.taken[name] > 1 else "")

    def _number(self, root: Node) -> str | None:
        return name if (name := self.names.get(root)) in WIDTH else None

    def _used(self, root: Node) -> bool:
        s = self.solver
        return bool(s.accesses.get(root) or s.arrays.get(root) or any(s.find(node) != root for node, _ in s.parts.get(root, {}).values()))

    def _struct(self, root: Node) -> Class | None:
        s, name = self.solver, self.names.get(root)
        if name is None or not self._used(root):
            return None
        if name in VECTORS:
            return self.types.classes.setdefault(name, VECTORS[name])
        if s.find(self.made.setdefault(name, root)) != root:
            raise ValueError(f"{name} is the name of two structs")
        if name in self.types.classes:
            return self.types.classes[name]
        if root in self.building:
            return None
        self.building.add(root)
        own = {offset: Counter(kinds) for offset, kinds in s.accesses.get(root, {}).items()}
        arrays = dict(s.arrays.get(root, {}))
        parts = []
        inside = self._in_arrays(root)
        for offset, stride in sorted(arrays):  # elements that no pointer names
            kinds, count = arrays[offset, stride]
            if stride <= max(WIDTH[k] for k in kinds):
                continue
            place = next((n for n, x in enumerate(inside) if x[1] == stride and x[0] <= offset < x[0] + stride), None)
            if place is None:
                element: Node = ("e", root, offset, stride)
                self.names[s.find(element)] = self._unique(f"{name}_{offset:X}")
                self.homes[s.find(element)] = self.homes.get(root, 0)
                start = offset
                inside.append((start, stride, count, element))
            else:
                start, _, many, element = inside[place]
                inside[place] = (start, stride, max(many, count), element)
            s.accesses.setdefault(s.find(element), {}).setdefault(offset - start, Counter()).update(kinds)
        arrays = {key: value for key, value in arrays.items() if key[1] <= max(WIDTH[k] for k in value[0])}
        for (offset, stride), (_, count) in list(arrays.items()):  # clearing or copying byte by byte says nothing of the fields it goes over
            if any(offset <= at < offset + stride * max(count, 1) and WIDTH[_usual(kinds)[0]] > stride for at, kinds in own.items()):
                arrays.pop((offset, stride))
        stops = sorted({*own, *(x for x, _ in arrays), *(x[0] for x in inside)})
        for offset, stride, count, node in sorted(inside, key=lambda x: x[:2]):
            inner = s.find(node)
            if stride and self.kinds.get((root, offset), "").startswith("["):
                count = int(self.kinds.pop((root, offset))[1:-1])
            elif stride and not count:
                count = next((x - offset for x in stops if x >= offset + stride), 0) // stride
            if inner == root:  # a number that is counted up and stored again, or a pointer into a list
                continue
            if not self._used(inner) or self.names.get(inner) is None:
                continue
            if number := self._number(inner):  # it points at that number and at nothing around it
                if stride == WIDTH[number]:
                    kinds, many = arrays.get((offset, stride), (Counter(), 0))
                    arrays[offset, stride] = (kinds + Counter({number: 1}), max(many, count))
                else:
                    own.setdefault(offset, Counter())[number] += 1
                continue
            extent = stride * max(count, 1) if stride else s.extent(inner)
            each = stride or extent
            plain = self.names[inner] in VECTORS
            for at in [x for x in own if offset <= x < offset + extent]:
                if plain:
                    own.pop(at)
                    continue
                s.accesses.setdefault(inner, {}).setdefault((at - offset) % each, Counter()).update(own.pop(at))
            for at, size in [x for x in arrays if offset <= x[0] < offset + extent]:
                kinds, many = arrays.pop((at, size))
                if plain:
                    continue
                if size == stride:
                    s.accesses.setdefault(inner, {}).setdefault((at - offset) % each, Counter()).update(kinds)
                else:
                    s._array(inner, ((at - offset) % each, size), kinds, many)
            parts.append((offset, stride, count, inner))
        fields: dict[int, Field] = {}
        for offset, stride, count, inner in parts:
            built = self._struct(inner)
            if built is None:
                continue
            if stride:
                if built.bytes > stride:
                    s.report.append(f"{name} +{offset:#x}: elements of {stride:#x} bytes, but {built.name} has {built.bytes:#x}")
                    continue
                if built.bytes != stride and built.name in VECTORS:  # the elements have more than the vector
                    built = self.types.classes.setdefault(f"{name}_{offset:X}", Class(f"{name}_{offset:X}", stride, dict(built.fields)))
                built.bytes = stride
            fields[offset] = Field(offset, built.name + (f"[{max(count, 1)}]" if stride else ""), f"f{offset:X}")
        for offset, stride in sorted(arrays):  # nobody counts one thing: what follows it is its second element
            kinds, count = arrays.get((offset, stride), (Counter(), 0))
            if not kinds or stride != WIDTH[_usual(kinds)[0]]:
                continue
            total, reach, unknown = kinds, max(count, 1), not count
            n = 1
            while n < max(reach, 2) and (at := offset + n * stride) not in fields:
                inner_kinds, many = arrays.get((at, stride), (Counter(), 0))
                found = [x for x in (inner_kinds, own.get(at)) if x]
                if any(_usual(x)[0] != _usual(kinds)[0] for x in found) or not (found or n < reach):
                    break
                if inner_kinds:  # another array starts inside: this one goes as far
                    del arrays[at, stride]
                    unknown |= not many
                    reach = max(reach, n + many)
                elif unknown and n >= reach:
                    unknown = False
                total = sum((own.pop(at, Counter()), inner_kinds), total)
                n += 1
                reach = max(reach, n)
            arrays[offset, stride] = (total, 0 if unknown else reach)
        for (offset, stride), (kinds, count) in sorted(arrays.items()):
            kind, _ = _usual(kinds)
            if stride != WIDTH[kind]:
                continue
            stops = [x for x, k in own.items() if x > offset and (not count or _usual(k + kinds)[0] != kind or _usual(k)[0] != kind)]
            stops += [x for x in [*fields, *(o for o, _ in arrays)] if x > offset]
            room = (min(stops) - offset) // stride if stops else count or 1
            fields[offset] = Field(offset, f"{kind}[{min(count or room, room) or 1}]", f"f{offset:X}")
            for at in [x for x in own if offset <= x < offset + WIDTH[kind] * max(min(count or room, room), 1)]:
                own.pop(at)
        for offset, kinds in own.items():
            kind, mixed = _usual(kinds)
            if mixed:
                s.report.append(f"{name} +{offset:#x}: two widths, " + ", ".join(f"{k} {n}" for k, n in sorted(kinds.items())))
            target = s.links.get(root, {}).get(offset)
            if target is not None and kind == "u32" and self._used(s.find(target)) and s.find(target) in self.names:
                kind = "*" + self.names[s.find(target)]
            fields[offset] = Field(offset, kind, f"f{offset:X}")
        for of, offset in [x for x in self.kinds if x[0] == root and x[1] in fields]:
            kind = self.kinds.pop((of, offset))
            if fields[offset].kind == kind:
                raise ValueError(f"kind {name} {offset:#x} {kind}: that is what the code says already")
            fields[offset] = Field(offset, kind, fields[offset].name)
            for inner_offset in [x for x in fields if offset < x < offset + self.types.bytes_of(kind)]:
                del fields[inner_offset]
        made = Class(name, 0, home=self.homes.get(root, 0))
        end = 0
        for offset, one in sorted(fields.items()):
            if offset < end:
                last = max(x for x in made.fields if x < offset)
                s.report.append(f"{name} +{offset:#x} is inside +{last:#x}: {one.kind} in {made.fields[last].kind}")
                continue
            made.fields[offset] = one
            end = offset + self.types.bytes_of(one.kind)
        align = max((self._align(one.kind) for one in made.fields.values()), default=1)
        made.bytes = max((end + align - 1) & -align, s.sizes.get(root, 0))
        self.types.classes[name] = made
        self.building.discard(root)
        return made

    def _in_arrays(self, root: Node) -> list[tuple[int, int, int, Node]]:
        """The objects inside one, where `axles + 0x18` is the second of the array that starts at `axles`."""
        s = self.solver
        found = {key: (count, s.find(node)) for key, (node, count) in s.parts.get(root, {}).items()}
        strides = {(at, stride) for at, stride in s.arrays.get(root, {})}
        for (offset, stride), (_, inner) in sorted(found.items()):
            for each in sorted({size for at, size in strides if offset <= at < offset + size}):
                if not stride and found.get((offset + each, 0), (0, None))[1] == inner and (offset, 0) in found:
                    found[offset, each] = found.pop((offset, 0))
        for (offset, stride), (count, inner) in sorted(found.items()):
            for other in [x for x in found if stride and x[0] >= offset and x != (offset, stride) and found[x][1] == inner and x[1] in (0, stride)]:
                if (other[0] - offset) % stride == 0:
                    count = max(count, (other[0] - offset) // stride + max(found.pop(other)[0], 1))
                    found[offset, stride] = (count, inner)
        for (offset, stride), (count, inner) in sorted(found.items()):
            whole = next((x for x in sorted(found) if stride and x[1] == stride and x[0] < offset < x[0] + stride), None)
            if whole is not None and found[whole][1] != inner:  # it is inside each element
                s.union(s._part(s.find(found[whole][1]), (offset - whole[0], 0), inner, 0), inner)
                del found[offset, stride]
        return [(offset, stride, count, s.find(inner)) for (offset, stride), (count, inner) in sorted(found.items())]

    def _align(self, kind: str) -> int:
        element = kind.partition("[")[0]
        if element in self.types.classes:
            return max((self._align(one.kind) for one in self.types.classes[element].fields.values()), default=1)
        return WIDTH.get(element, 4)

    def _pointers(self) -> None:
        s, t = self.solver, self.types
        lives: dict[tuple[int, str], set[str | None]] = defaultdict(set)
        for node in list(s.parent):
            if node[0] not in ("p", "r", "v"):
                continue
            address = s.by_key[str(node[1])].address if str(node[1]) in s.by_key else None
            name = self.names.get(s.find(node))
            if address is None:
                continue
            known = name if name in t.classes or name in WIDTH and self._used(s.find(node)) else None
            if node[0] == "v":
                lives[address, str(node[2])].add(known)
                t.lives[address, str(node[2])][int(str(node[3]))] = known
            elif known and node[0] == "p":
                t.parameters[address, int(str(node[2]))] = known
            elif known:
                t.results[address] = known
        for node in s.aliases:
            if (address := s.by_key[str(node[1])].address) is not None:
                t.lives[address, str(node[2])][int(str(node[3]))] = None
        t.locals = {one: next(iter(names)) if len(names) == 1 else None for one, names in lives.items()}


Seen = Mapping[tuple[int, int], Mapping[int, int]]  # (function, parameter) → {method table: how many times an object of it}


def read_seen(text: str) -> dict[tuple[int, int], dict[int, int]]:
    """The lines that a run with GT_TYPE_NOTES writes (host/type_notes.hpp): `function parameter table count`."""
    out: dict[tuple[int, int], dict[int, int]] = {}
    for function, parameter, table, count in (line.split() for line in text.splitlines() if not line.startswith("#")):
        out.setdefault((int(function, 16), int(parameter)), {})[int(table, 16)] = int(count)
    return out


def added_up(runs: Iterable[Seen]) -> str:
    """The notes of several runs as the text of config/types_seen.txt."""
    total: Counter[tuple[int, int, int]] = Counter()
    for run in runs:
        for (function, parameter), found in run.items():
            total.update({(function, parameter, table): n for table, n in found.items()})
    return ("# What the first word of the objects passed to each function pointed to in the race routes (tools.types --seen): function parameter table count.\n" +
            "".join(f"{function:08X} {parameter} {table:08X} {n}\n" for (function, parameter, table), n in sorted(total.items())))


def with_methods(seen: Seen, rodata: Rodata) -> dict[tuple[int, int], dict[int, int]]:
    """Without what is no method table: the first word of an object can also point to a text or to a list."""
    def of_methods(table: int) -> bool:  # in a class with a base the first word can be an offset
        return any((to := rodata.code_pointer(table + at - LOAD_BASE)) is not None and LOAD_BASE <= to < CODE_END for at in (0, 4))

    kept = {one: {table: n for table, n in found.items() if of_methods(table)} for one, found in seen.items()}
    return {one: found for one, found in kept.items() if found}


def analyse(sources: Mapping[str, str], tables: Mapping[int, Sequence[int]] | None = None, hand: Hand = Hand(), seen: Seen | None = None) -> Builder:
    split = []
    for (one,) in hand.of("split"):
        address, _, number = one.partition(".")
        split.append((address, int(number)))
    before = Solver(read_functions(sources))  # a sum of two names says nothing until it is known which one is the pointer
    before.solve(tables or {}, split, seen)
    solver = Solver(read_functions(sources), before.learned())
    generic = solver.solve(tables or {}, split, seen)
    builder = Builder(solver, hand)
    builder.build().generic = {(address, number) for key, number in generic if key in solver.by_key and (address := solver.by_key[key].address) is not None}
    return builder


def solve(sources: Mapping[str, str], tables: Mapping[int, Sequence[int]] | None = None, hand: Hand = Hand(), seen: Seen | None = None) -> Types:
    return analyse(sources, tables, hand, seen).types


# --- the table ------------------------------------------------------------------------------------------------------------

_HEADING = "# tools/types.py writes this file from the code; do not edit it (names, joins and corrections: types_by_hand.tsv).\n"


def write_table(types: Types) -> str:
    out = [_HEADING]
    for name, one in sorted(types.classes.items()):
        out.append(f"class\t{name}\t{one.bytes:#x}\t{one.home:08X}\n")
        out += [f"field\t{name}\t{f.offset:#x}\t{f.kind}\t{f.name}\n" for _, f in sorted(one.fields.items())]
    out += [f"parameter\t{address:08X}\t{number}\t{name}\n" for (address, number), name in sorted(types.parameters.items())]
    out += [f"any\t{address:08X}\t{number}\n" for address, number in sorted(types.generic)]
    out += [f"result\t{address:08X}\t{name}\n" for address, name in sorted(types.results.items())]
    return "".join(out)


def load_types(path: Path = ROOT / TABLE) -> Types:
    types = Types()
    for line in path.read_text().splitlines():
        if line.startswith("#"):
            continue
        what, *rest = line.split("\t")
        if what == "class":
            types.classes[rest[0]] = Class(rest[0], int(rest[1], 0), home=int(rest[2], 16))
        elif what == "field":
            types.classes[rest[0]].fields[int(rest[1], 0)] = Field(int(rest[1], 0), rest[2], rest[3])
        elif what == "parameter":
            types.parameters[int(rest[0], 16), int(rest[1])] = rest[2]
        elif what == "any":
            types.generic.add((int(rest[0], 16), int(rest[1])))
        elif what == "result":
            types.results[int(rest[0], 16)] = rest[1]
        else:
            raise ValueError(f"{path}: {line}")
    return types


def method_tables(sources: Mapping[str, str], rodata: Rodata) -> dict[int, list[int]]:
    """The method tables that the sources put at the start of an object, read from the ELF; a table ends where the next begins."""
    stored = {int(x, 16) for text in sources.values() for x in re.findall(r"\bput\(game, [^,;]+, 0x(08[0-9A-F]{6})u\)", text)}
    out = {}
    for table in sorted(stored):
        methods, at = [], table
        while (method := rodata.code_pointer(at - LOAD_BASE)) is not None or at == table:
            if at != table and at in stored:
                break
            methods += [method] if method is not None else []
            at += 4
        if methods:
            out[table] = methods
    return out


def _sources_at(commit: str) -> Iterator[tuple[str, str]]:
    packed = subprocess.run(["git", "-C", str(ROOT), "archive", commit, "src"], check=True, capture_output=True).stdout
    with tarfile.open(fileobj=io.BytesIO(packed)) as archive:
        for member in archive:
            if member.name.endswith(".cpp") and (content := archive.extractfile(member)) is not None:
                yield member.name, content.read().decode()


def sources_of(hand: Hand) -> dict[str, str]:
    """The sources that define functions of the blocks, each with only those functions and the helpers of its file."""
    out: dict[str, str] = {}
    for first, last, commit in hand.of("block"):
        wanted = range(int(first, 16), int(last, 16))
        for file, text in _sources_at(commit):
            if not any(int(x, 16) in wanted for x in re.findall(r"^GT_FUNCTION\(0x([0-9A-F]{8})u", text, re.MULTILINE)):
                continue
            clean = masked(text)
            here = [(int(m[1], 16) in wanted, m.start(), closing(clean, m.end() - 1) + 1) for m in _FUNCTION.finditer(clean)]
            for inside, start, end in reversed(here):
                if not inside:
                    text = text[:start] + re.sub(r"[^\n]", " ", text[start:end]) + text[end:]
            out[f"{file}@{first}"] = text
    return out


def of_the_repository(by_hand: Path, rodata: Rodata) -> tuple[dict[str, str], Builder]:
    """The sources of the blocks and their structs: from the code, the lines by hand and what the running game showed."""
    hand = parse_hand(by_hand.read_text())
    sources = dict(sources_of(hand))
    seen = ROOT / SEEN
    return sources, analyse(sources, method_tables(sources, rodata), hand, with_methods(read_seen(seen.read_text()), rodata) if seen.exists() else {})


def compute(by_hand: Path, rodata: Rodata) -> Types:
    return of_the_repository(by_hand, rodata)[1].types


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--report", action="store_true")
    parser.add_argument("--seen", nargs="+", type=Path, metavar="NOTES", help="write config/types_seen.txt from the notes of some runs (GT_TYPE_NOTES)")
    options = parser.parse_args(argv)
    if options.seen:
        (ROOT / SEEN).write_text(added_up(read_seen(notes.read_text()) for notes in options.seen))
        return 0
    elf, table = ROOT / ELF, ROOT / TABLE
    types = compute(ROOT / BY_HAND, Rodata.from_elf(elf.read_bytes()) if elf.exists() else Rodata([], {}, [], b""))
    text = write_table(types)
    if options.report:
        print("\n".join(types.report))
    elif options.check:
        if not table.exists() or table.read_text() != text:
            print(f"{table} is out of date: run tools.types", file=sys.stderr)
            return 1
    else:
        table.write_text(text)
    print(f"{len(types.classes)} structs, {sum(len(c.fields) for c in types.classes.values())} fields, {len(types.parameters)} parameters, "
          f"{len(types.results)} results, {len(types.generic)} parameters of any object, {len(types.report)} things to look at")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
