"""Rewrites the accesses of a function as fields: `float_at(game, word(game, self + 8u) + 0x6C4u)` → `self->state->speed`.

    .venv/bin/python -m tools.typed_memory [--keep ADDRESS...] [FILE...]    # the files of the blocks in config/types_by_hand.tsv, or some of them

The structs come from tools.types. Parameters and variables that point to an object take its type; what is not an access to a known field stays as it is
and is printed with the reason. Nothing else changes: the order of reads, writes and calls is the one in the source.
"""

from __future__ import annotations

import argparse
import re
from collections import Counter
from collections.abc import Collection, Mapping, Sequence
from dataclasses import dataclass, field
from functools import cache
from pathlib import Path

from tools import types_header
from tools.direct_calls import arguments, closing
from tools.equiv.tables import Rodata
from tools.types import (BY_HAND, ELF, GAME_MEMORY, READS, ROOT, WIDTH, WRITES, Builder, Function, Hand, Place, _CALL, _CHARACTER, _FUNCTION, _NUMBER, _inner,
                         _split, _statement_end, _ternary, _terms, analyse, expand_accessors, method_tables, of_the_repository, one_declaration_each, masked, with_characters, write_table)

HEADER = '#include "gt/types/%s"\n'
_DECLARED = re.compile(r"(?<![\w.>])(const )?u32 (\w+) = ")
_LITERAL_AFTER = re.compile(r" ?(?:==|!=|<=|>=|<|>|&|\||\^|\+|-|\*|/|%) (?:0x[0-9A-Fa-f]+|\d+)u\b(?! \*)")

_TYPE = r"(?:(?:std::)?u?int\d+(?:_t)?|[us](?:8|16|32|64)|float|double|bool|auto|Single|Ptr<\w+>)"
_LITERAL = re.compile(r"\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])'")
_OPERAND = re.compile(rf"(?:static_cast|std::bit_cast)<({_TYPE.replace('auto|', '')}|std::uint32_t|std::int32_t)>(?=\()|(?<![\w.])(\d[\w.]*)|(?<![\w.>:])((?:\w+::)*[A-Za-z_]\w*)(\()?")
_KEPT = re.compile(_LITERAL.pattern + r"|//[^\n]*|/\*.*?\*/", re.DOTALL)  # what is never rewritten: texts, characters and comments
_COMMENT = re.compile(r"//|/\*")
_NULL = re.compile(r"0(?:x0+)?u?")
_FLOATS = {"psp_mul", "float_of", "sqrt", "sqrtf", "__builtin_sqrtf"}  # they give a float whatever they get


def _take_any(text: str) -> set[str]:
    """The functions of a file that take any type: they would take the reference to a field, not what is there."""
    text = masked(text)
    return (set(re.findall(r"\btemplate <(?!>)[^;{}]*?\b(\w+)\([^;{}]*\)[^;{}]*\{", text))
            | set(re.findall(r"^[\w:<>\[\] ]+ (\w+)\([^;{}()]*\bauto\b[^;{}()]*\)[^;{}]*\{", text, re.MULTILINE)))


@cache
def _templates() -> frozenset[str]:
    return frozenset().union(*(_take_any(path.read_text()) for path in [*(ROOT / "include/gt/game").glob("*.hpp"), *(ROOT / "host").glob("*.hpp")]))


@dataclass
class Result:
    text: str
    functions: list[int] = field(default_factory=list)
    fields: int = 0
    left: list[tuple[int, str, str]] = field(default_factory=list)  # function, why, the address
    used: set[str] = field(default_factory=set)  # the structs whose fields it reaches


@dataclass(frozen=True)
class Value:
    """How to write what is at a place: `self->state->speed`, and what it is."""

    text: str
    kind: str


class Rewriter:
    def __init__(self, builder: Builder, function: Function, text: str, templates: Collection[str] = ()) -> None:
        self.builder, self.types, self.solver = builder, builder.types, builder.solver
        self.f = function
        self.templates = templates
        self.text = text  # the body with its comments; the same length as function.body
        self.fields = 0
        self.used: set[str] = set()
        self.left: list[tuple[str, str]] = []
        self.rows: set[str] = set()  # variables, and functions that gave them, written out
        self.given = ""
        self.typed: dict[tuple[str, int], str] = {}  # a life of a variable → its class
        self.lambda_parameters: list[tuple[int, str]] = []  # where `u32` is, the class
        self.parameters = self.pointers(function)
        for n, kind in self.parameters.items():
            self._type(function.parameters[n][1], 0, kind)
        self.declared: dict[int, tuple[int, str]] = {}  # where `u32` is in a declaration → its end, the class
        for m in _DECLARED.finditer(function.body):
            life = next((n for start, n in function.versions.get(m[2], []) if start == _statement_end(function.body, m.end())), None)
            known = self._one_class(function, m[2], life) if life is not None else None
            if known and function.body[self._end(m.end())] == ";" and self._keeps_its_class(function, m[2], known):
                at = m.start() + len(m[1] or "")
                self.declared[at] = (at + 3, known)
                self._type(m[2], life, known)

        self.lambdas: dict[str, dict[int, str]] = {of: {} for of, *_ in function.inner}  # which parameters are pointers now, and to what
        self.changing = self._changing_lambdas(function.body)
        self.any_call = re.compile(_CALL.pattern.replace(r"\w+", rf"\w+(?=\(game[,)])|(?:{'|'.join(self.lambdas) or '(?!)'})").removesuffix(r"game(?=[,)])"))
        for of, start, _, parameters in function.inner:
            for m in re.finditer(r"\bu32 (\w+)", function.body[start:function.body.index(")", start)]):
                known = self.types.lives[function.address or 0, f"{m[1]}@{of}"].get(0)
                if known and ("u32", m[1]) in parameters and self._keeps_its_class(function, m[1], known):
                    self.lambda_parameters.append((start + m.start(), known))
                    self.typed[f"{m[1]}@{of}", 0] = known
                    self.lambdas[of][parameters.index(("u32", m[1]))] = known

    @staticmethod
    def _changing_lambdas(body: str) -> set[str]:
        """The lambdas of a body that write to memory or to a variable outside, or call what may."""
        inside = {}
        for m in re.finditer(r"\bconst auto (\w+) = \[[&=]*\]", body):
            start = body.index("{", m.end())
            inside[m[1]] = body[start:closing(body, start)]
        writes = re.compile(rf"\b(?!(?:{'|'.join(READS)})\()\w+\((?:game|rt|ctx)\b")
        out = set()
        for name, text in inside.items():
            changed = set(re.findall(r"(?<![\w.>])(\w+) (?:[-+*/%&|^]|<<|>>)?= |(?<![\w.>])(?:\+\+|--)(\w+)", text))
            own = set(re.findall(rf"\b{_TYPE} (\w+) = ", text))
            if writes.search(text) or {x or y for x, y in changed} - own:
                out.add(name)
        while more := {name for name, text in inside.items() if name not in out and re.search(rf"\b(?:{'|'.join(out) or '(?!)'})\(", text)}:
            out |= more
        return out

    def _may_change(self, text: str) -> bool:
        """It calls something that could write to memory."""
        return re.search(rf"\b(?!(?:{'|'.join(READS)})\()\w+\((?:game|rt|ctx)\b|\b(?:{'|'.join(self.changing) or '(?!)'})\(", text) is not None

    def _kinds(self, text: str, at: int) -> set[str]:
        """What the numbers of an expression are: `unsigned`, `signed`, `float` or `?`. What a call gets does not count, what it gives does."""
        out, after = set(), 0
        for m in _OPERAND.finditer(text):
            if m.start() < after:
                continue
            cast, number, name, called = m.groups()
            kind = cast
            if name and _CHARACTER.fullmatch(name):
                kind, name = "s32", None
            if number:
                kind = "float" if re.search(r"\.|[^xXa-fA-F\d]*f$", number) and not number.startswith(("0x", "0X")) else "u32" if number.lower().endswith("u") else "s32"
            elif called:
                short = name.rpartition("::")[2]
                kind = READS.get(short) or ("float" if short in _FLOATS else short if re.fullmatch(_TYPE, short) else "?")
                if kind == "auto":
                    kind = "?"
            elif name:
                kind = self._declared(name, at)
            if cast or called:
                after = closing(text, text.index("(", m.end() - (1 if called else 0))) + 1
            out.add("float" if kind in ("float", "double", "Single") else "unsigned" if kind == "bool" or re.match(r"u|std::uint|uint|Ptr", kind) else "signed" if re.match(r"s\d|int|std::int", kind) else "?")
        return out

    def _is_float(self, text: str, at: int) -> bool:
        kinds = self._kinds(text, at)
        return kinds == {"float"} or ("float" in kinds and not re.search(r"[<>=?]", text))  # one float makes the whole sum a float

    def _declared(self, name: str, at: int) -> str:
        """The type a variable was declared with."""
        found = re.findall(rf"\b({_TYPE})(?: const)? &?(?:\w+ = [^;]*?, )*{name}\b", self.f.body[:max(at, 0)])
        return found[-1] if found else next((kind for kind, one in self.f.parameters if one == name), "?")

    def _one_class(self, function: Function, name: str, first: int) -> str | None:
        """The class of a variable in all its lives. `first`: that of its declaration, 0 for a parameter."""
        known = self.types.lives[function.address or 0, name]
        found = {known[n] for _, n in function.versions.get(name, []) if function.scopes[name, n][0] == first and n in known}
        return found.pop() if len(found) == 1 else None

    def _type(self, name: str, first: int, kind: str) -> None:
        self.typed |= {(name, n): kind for _, n in self.f.versions.get(name, []) if self.f.scopes[name, n][0] == first}

    def _class_of(self, name: str, at: int) -> str | None:
        node = self.f.variable(name, at)
        return self.typed.get((str(node[2]), int(str(node[3])))) if node else None

    def _end(self, at: int) -> int:
        depth = 0
        while depth or self.f.body[at] not in ";,)":
            depth += {"(": 1, "[": 1, "{": 1, ")": -1, "]": -1, "}": -1}.get(self.f.body[at], 0)
            at += 1
        return at

    def _keeps_its_class(self, function: Function, name: str, known: str) -> bool:
        """It does not move, or only from object to object, and is never a number."""
        return self._only_points(function, name) and function.moves.get(name, self.types.bytes_of(known)) == self.types.bytes_of(known) > 0 and not (
            name in function.moves and not re.search(rf"(?<![\w.>]){name} \+= ", function.body))

    def _only_points(self, function: Function, name: str) -> bool:
        body = function.body
        if re.search(rf"(?<![\w.>]){name} (?:[&|^*/%]|<<|>>)= ", body):
            return False
        for m in re.finditer(rf"(?<![\w.>]){name} = (\w+)\(", body):
            if READS.get(m[1], "u32") != "u32" and body[closing(body, m.end() - 1) + 1] == ";":
                return False
        for m in _CALL.finditer(body) if f", {name}" in body else ():  # one that takes `u32 &` changes it
            callee = self.solver.by_key.get(function.calls.get(m[1], ""))
            changed = [n for n, (_, x) in enumerate(callee.parameters) if x.startswith("&")] if callee is not None else []
            if changed:
                given = arguments(body[m.end(1) + 1:closing(body, m.end(1))])[1:]
                if any(n < len(given) and given[n].strip() == name for n in changed):
                    return False
        for of, _, _, parameters in function.inner:
            changed = [n for n, (_, x) in enumerate(parameters) if x.startswith("&")]
            for m in re.finditer(rf"(?<![\w.>]){of}\(", body) if changed else ():
                given = arguments(body[m.end():closing(body, m.end() - 1)])
                if any(n < len(given) and given[n].strip() == name for n in changed):
                    return False
        return True

    def pointers(self, function: Function) -> dict[int, str]:
        """Which parameters of a function are pointers now, and to what."""
        out, number = {}, 0
        for n, (kind, name) in enumerate(function.parameters):
            known = self.types.parameter(function.address, number) if function.address is not None and kind == "u32" else None
            if known and (not name or self._keeps_its_class(function, name, known) and self._one_class(function, name, 0) == known):
                out[n] = known
            number += kind in ("u32", "s32")
        return out

    # places

    def class_at(self, place: Place) -> str | None:
        name = self.builder.names.get(self.solver.find(place.node))
        return name if name in self.types.classes or name in WIDTH else None

    def pointer(self, expression: str, at: int) -> tuple[str, str] | None:
        """A pointer to an object, as text that `->` can follow, and the class of the object."""
        term = _inner(expression)
        if re.fullmatch(r"\w+", term):
            if (kind := self._class_of(term, at)) is not None:
                return term, kind
            node = self.f.variable(term, at)
            known = self.class_at(Place(node)) if node is not None and node not in self.solver.aliases else None
            step = self.f.moves.get(term)
            if known is None or (step is not None and step != self.types.bytes_of(known)):
                return None
            return f"Ptr<{known}>({term})", known
        m = _CALL.match(term)
        if m is None or closing(term, m.end(1)) != len(term) - 1:
            known_place = self.solver._pointer(self.f, term, at)
            known = self.class_at(known_place) if known_place is not None and not known_place.offset and not known_place.stride else None
            return (f"Ptr<{known}>({self.translate(term, at)})", known) if known else None
        if m[1] == "word":
            value = self.value(arguments(term[m.end(1) + 1:-1])[1], at)
            return (value.text, value.kind[1:]) if value is not None and value.kind.startswith("*") else None
        known_place = self.solver._pointer(self.f, term, at)
        known = self.class_at(known_place) if known_place is not None else None
        return (f"Ptr<{known}>({self.translate(term, at)})", known) if known else None

    def split(self, expression: str, at: int) -> tuple[str, str, int, str, int] | None:
        """An address as base pointer, its class, a constant offset, an index and the size of what it counts."""
        base = index = None
        offset = stride = 0
        terms = self._written_out(_terms(expression), at)
        if terms is None:
            return None
        for term in terms:
            if _NUMBER.match(term):
                offset += int(term.rstrip("u"), 0)
            elif term in self.f.constants:
                offset += self.f.constants[term]
            elif scaled := self.solver._scaled(self.f, term, at):
                if index is not None:
                    return None
                sign = " * " if len(_split(term, " * ")) == 2 else " << "
                sides = [_inner(x) for x in _split(term, sign)]
                index, stride = sides[1] if sign == " * " and _NUMBER.match(sides[0]) else sides[0], scaled[0]
            elif base is None and (found := self.pointer(term, at)) is not None:
                base = found
            elif index is None and re.fullmatch(r"\w+", term) and self._class_of(term, at) is None:
                index, stride = term, 1
            else:
                return None
        if base is None:
            return None
        return base[0], base[1], offset, self.translate(index, at) if index is not None else "", stride

    def _written_out(self, terms: Sequence[str], at: int) -> list[str] | None:
        """A variable that points to a row of several arrays (`row = self + i * 4u`, then `row + 0x100u`, `row + 0x13A0u`), as what it stands for."""
        out: list[str] = []
        for term in terms:
            node = self.f.variable(term, at) if re.fullmatch(r"\w+", term) else None
            if node is None or node not in self.solver.aliases:
                out.append(term)
                continue
            meaning = self._definition(term, at)
            if meaning is None:
                return None
            out += _terms(meaning)
            self.rows |= {term, *re.findall(r"^(\w+)\(", self.given)}
        return out

    def _definition(self, name: str, at: int) -> str | None:
        """What a constant was given, if that expression still means the same at `at`."""
        body = self.f.body
        for m in reversed(list(re.finditer(rf"\bconst u32 {name} = ", body[:at]))):
            depth, scope = 0, m.end()
            while depth >= 0:  # to the end of the block it is declared in
                scope += 1
                depth += {"{": 1, "}": -1}.get(body[scope], 0)
            if scope < at:
                continue
            end = self._end(m.end())
            meaning = body[m.end():end]
            self.given = meaning
            call = re.fullmatch(r"(\w+)\((.*)\)", meaning)
            if call and call[1] in self.f.lambdas:
                names = next(x for of, _, _, x in self.f.inner if of == call[1])
                meaning = self.f.lambdas[call[1]]
                for (_, parameter), given in zip(names, arguments(call[2]), strict=True):
                    meaning = re.sub(rf"\b{parameter}\b", given if re.fullmatch(r"\w+", given) else f"({given})", meaning)
            changed = "|".join(re.findall(r"[A-Za-z_]\w*", meaning))
            if "(game" in meaning or re.search(rf"(?<![\w.>])(?:{changed}) (?:[-+*/%&|^]|<<|>>)?= |(?:\+\+|--)(?:{changed})\b|\b(?:{changed})(?:\+\+|--)", body[end:scope]):
                return None
            return meaning
        return None

    def member(self, name: str, offset: int, index: str, stride: int, wanted: str | None) -> tuple[str, str] | None:
        """The path from an object to what is at an offset of it: a number or a pointer, or the first object of class `wanted`."""
        self.used.add(name)
        for one in self.types.classes[name].fields.values():
            if not one.offset <= offset < one.offset + self.types.bytes_of(one.kind):
                continue
            element, _, count = one.kind.partition("[")
            path, inside = one.name, offset - one.offset
            if count:
                each = self.types.bytes_of(element)
                step, inside = divmod(inside, each)
                if stride and stride % each == 0:
                    operand = index if re.fullmatch(r"\w+|[^()]*\([^()]*\)", index) else f"({index})"
                    scaled = operand if stride != each or step else index
                    scaled += f" * {stride // each}u" if stride != each else ""
                    path += f"[{scaled} + {step}u]" if step else f"[{scaled}]"
                    index, stride = "", 0
                else:
                    path += f"[{step}u]"
            if inside == 0 and not stride and element == wanted:
                return path, element
            if element in self.types.classes:
                within = self.member(element, inside, index, stride, wanted)
                return (f"{path}.{within[0]}", within[1]) if within else None
            return (path, element) if inside == 0 and not stride else None
        return None

    def value(self, expression: str, at: int, wanted: str | None = None) -> Value | None:
        found = self.split(expression, at)
        if found is None:
            return None
        base, name, offset, index, stride = found
        if name in WIDTH:
            size = WIDTH[name]
            if offset % size or (stride and stride != size) or offset < 0:
                return None
            base = re.sub(r"^(Ptr<\w+>)\((.*)\)$", r"\1{\2}", base)  # with (), a statement that starts so declares an array
            index = index if offset < size or re.fullmatch(r"\w+|[^()]*\([^()]*\)", index) else f"({index})"
            step = " + ".join([*([index] if stride else []), *([f"{offset // size}u"] if offset else [])])
            return Value(f"{base}[{step}]" if step else f"*{base}", name)
        path = self.member(name, offset, index, stride, wanted)
        if path is None and stride and stride == self.types.classes[name].bytes:
            path = self.member(name, offset, "", 0, wanted)
            return Value(f"{base}[{index}].{path[0]}", path[1]) if path else None
        return Value(f"{base}->{path[0]}", path[1]) if path else None

    def object(self, expression: str, at: int, wanted: str) -> str | None:
        """An address where an object of a class is expected."""
        if (choice := _ternary(_inner(expression))) is not None:
            condition, *both = choice
            shown = ["nullptr" if _NULL.fullmatch(x.strip()) else self.object(x.strip(), at, wanted) for x in both]
            if set(shown) <= {None, "nullptr"}:
                return None
            shown = [x or self.translate(y.strip(), at) for x, y in zip(shown, both, strict=True)]  # each of the same type
            return f"{self.translate(condition, at)} ? " + " : ".join(x if x == "nullptr" or re.match(r"Ptr<|pointer_cast<|address_of\(", x) or self._class_of(x, at) == wanted else f"Ptr<{wanted}>({x})" for x in shown)
        whole = self.pointer(expression, at)
        if (own := re.match(r"(\w+)\(", _inner(expression))) and self._gives_a_pointer(own[1]) not in (None, wanted):
            return f"pointer_cast<{wanted}>({self.translate(_inner(expression), at)})"
        if whole is not None:
            if whole[1] == wanted:
                return whole[0] if not whole[0].startswith("Ptr<") else self.translate(expression, at)
            inner = self.member(whole[1], 0, "", 0, wanted) if whole[1] in self.types.classes else None
            if inner is not None and inner[1] == wanted:
                return f"address_of({whole[0]}->{inner[0]})"
            return f"pointer_cast<{wanted}>({whole[0]})"
        value = self.value(expression, at, wanted)
        if value is not None and value.kind == wanted:
            self.fields += 1
            return f"address_of({value.text})"
        return None

    # text

    def translate(self, text: str, at: int) -> str:
        """The expression with every access in it as a field. `at`: where it is in the body."""
        out, start = [], 0
        text = self._numbers(text, at)
        for m in self.any_call.finditer(text):
            if m.start() < start:
                continue
            end = closing(text, m.end(1)) + 1
            out += [text[start:m.start()], self._call(m[1], arguments(text[m.end(1) + 1:end - 1]), text[:m.start()], text[end:], at + m.start())]
            start = end
        return "".join([*out, text[start:]])

    def _gives_a_pointer(self, name: str) -> str | None:
        """What the pointer that a lambda returns now points to."""
        there = re.search(rf"\bauto {name} = \[[^\]]*\](?:\([^()]*\))?(?: mutable)? \{{", self.f.body)
        if there is None:
            return None
        inside = self.f.body[there.end():closing(self.f.body, there.end() - 1)]
        return next((kind for m in re.finditer(r"\breturn (\w+);", inside) if (kind := self._class_of(m[1], there.end() + m.start(1))) is not None), None)

    def _numbers(self, text: str, at: int) -> str:
        for end in reversed(self._pointers_or_numbers(text, at)):
            text = text[:end] + ".address" + text[end:]
        return text

    def _pointers_or_numbers(self, text: str, at: int | None = None) -> list[int]:
        """Where a pointer of `cond ? pointer : number` ends: that has no type, but its address has."""
        out = []
        for m in re.finditer(r" \? (\w+)(?= : )(?: : (\w+)(?=[,;)]|$))?|(?<= : )(\w+)(?=[,;)]|$)", text) if " ? " in text else ():
            places = [m.start(n) if at is None else at for n in (1, 2, 3)]
            kinds = [self._class_of(m[n], x) if m[n] else None for n, x in zip((1, 2, 3), places, strict=True)]
            if kinds[0] is None or kinds[0] != kinds[1]:
                out += [m.end(n) for n in (1, 2, 3) if kinds[n - 1] is not None and (n != 3 or " ? " in text[:m.start()].rpartition(";")[2])]
        return out

    def _call(self, name: str, given: list[str], before: str, after: str, at: int) -> str:
        """What to write for a call."""
        if name in self.lambdas and not (given and given[0].strip() == "game"):
            return f"{name}({', '.join(self._passed(name, given, self.lambdas[name], at))})"
        if name in READS:
            value = self.value(given[1], at)
            shown = self._read(name, value, before, after, at) if value is not None else None
            if shown is not None and name == "single_at":
                shown = f"Single({shown})"
            if shown is not None:
                self.fields += 1
                return shown
            self._leave(given[1], at)
        elif name in WRITES:
            value = self.value(given[1], at)
            first = value is not None and self._may_change(given[2]) and (value.text.count("->") > 1 or re.search(r"\[(?!\d+u\])", value.text) is not None)
            shown = self._write(name, value, given[2], at) if value is not None and not first and after.startswith(";") else None
            if shown is not None:
                self.fields += 1
                return shown
            self._leave(given[1], at, "read before a call that could change it" if first else "")
        return f"{name}({', '.join(['game', *self._passed(name, given[1:], self._wanted(name), at, 1)])})"

    def _passed(self, name: str, given: Sequence[str], wanted: Mapping[int, str], at: int, first: int = 0) -> list[str]:
        """The arguments of a call. `first`: the number of the first one given."""
        out = []
        for n, text in enumerate(given):
            new = self.object(text, at, wanted[n]) if n in wanted else None
            if new is None:
                new = self.translate(text, at)
                read = _CALL.match(text)
                if read and read[1] in READS and closing(text, read.end(1)) == len(text) - 1 and new != text and (
                        self._takes_any(name, n + first) or (n in wanted and READS[read[1]] != "u32")):
                    kind = {"u8": "u32", "u16": "u32", "s8": "s32", "s16": "s32"}.get(READS[read[1]], READS[read[1]])
                    new = new if new.startswith(f"{kind}(") else f"{kind}({new})"
            out.append(new)
        return out

    def _wanted(self, name: str) -> dict[int, str]:
        callee = self.solver.by_key.get(self.f.calls.get(name, ""))
        return self.pointers(callee) if callee is not None else {}

    def _read(self, name: str, value: Value, before: str, after: str, at: int) -> str | None:
        kind, text = value.kind, value.text
        asked = READS[name]
        if kind.startswith("*"):
            kind = "u32"
            if asked != "u32":
                return None
        if kind not in WIDTH or WIDTH[kind] != WIDTH[asked]:
            return None
        if kind != asked:
            if kind == "float":
                text = f"bits({text})" if asked == "u32" else f"signed_of(bits({text}))"
            elif asked == "float":
                text = f"float_of({text})" if kind == "u32" else f"float_of(u32({text}))"
            elif asked == "s32":
                text = f"signed_of({text})"
            else:
                text = f"{asked}({text})"
                if asked in ("u8", "u16") and self._needs_a_value(asked, before, after, at):
                    text = f"u32({text})"
            return text
        return f"{'u32' if asked in ('u8', 'u16') else 's32' if asked in ('s8', 's16') else asked}({text})" if self._needs_a_value(asked, before, after, at) else text

    def _needs_a_value(self, kind: str, before: str, after: str, at: int) -> bool:
        """A field is a reference to memory: some places need the number itself, and a byte would count as an `int` in some sums."""
        whole, following = before.rstrip() or "(", after or ")"  # nothing before or after: it is a whole argument
        alone = re.match(r" :|[,;)]", following) is not None  # nothing is computed with it
        if alone and (whole.endswith("?") or (whole.endswith(":") and not whole.endswith("::") and "?" in whole[-400:].rsplit(";", 1)[-1])):
            return True
        if alone and (re.search(r"\bauto \w+ =$", whole) or (whole.endswith("return") and self._in_a_lambda(at))):
            return True
        if alone and (m := re.search(r"([\w:]+)(?:<[\w:]+>)?\(((?:[^()]|\([^()]*\))*)$", whole)) and self._takes_any(m[1], len(arguments(m[2] + "x")) - 1):
            return True
        if kind not in ("u8", "u16"):
            return False
        rest = following[:self._length(following)]
        others = self._kinds(rest, at)
        if re.search(r"[(,=]$|return$", whole) and not re.search(r" - |/|%|<|>", rest) and not others & {"signed", "?"}:  # these come out the same from an `int`
            return False
        if re.search(r" [-+*&|^] $", before):  # the other side has the type of the sum
            return bool(self._kinds(self._operand_before(before.rstrip()[:-1].rstrip()), at) & {"signed", "?"})
        if _LITERAL_AFTER.match(following) and re.search(r"[(,=]$|return$|&&$|\|\|$", whole):
            return False
        return not (re.search(r"[(,=]$|return$", whole) and re.match(r"[),;]", following))

    def _takes_any(self, name: str, number: int) -> bool:
        """The parameter of a function is of any type."""
        if name.startswith("std::"):
            return name != "std::bit_cast"
        if (callee := self.solver.by_key.get(self.f.calls.get(name, ""))) is not None:
            return callee.address is not None and number > len(callee.parameters)
        for of, _, _, parameters in self.f.inner:
            if of == name:
                return number < len(parameters) and parameters[number][0] == "auto"
        return name.rpartition("::")[2] in self.templates

    def _in_a_lambda(self, at: int) -> bool:
        """What is returned at `at` gives the type of a lambda."""
        body, depth = self.f.body, 0
        for n in range(at - 1, 0, -1):
            depth += {"}": 1, "{": -1}.get(body[n], 0)
            if depth < 0:
                if re.search(r"\](?:\([^()]*\))?(?: mutable)? $", body[max(0, n - 400):n]):
                    return True
                if re.search(r"\]\([^()]*\)(?: mutable)? -> [\w:<>]+ $", body[max(0, n - 400):n]):
                    return False
                depth = 0
        return False

    @staticmethod
    def _operand_before(text: str) -> str:
        """The last operand of an expression."""
        at = len(text)
        while at and (text[at - 1] == ")" or re.match(r"[\w.:>\]]", text[at - 1])):
            if text[at - 1] in ")]":
                depth = 0
                while at:
                    at -= 1
                    depth += {")": 1, "]": 1, "(": -1, "[": -1}.get(text[at], 0)
                    if not depth:
                        break
            elif text[at - 1] == ">" and (m := re.search(r"<[\w:]+>$", text[:at])):
                at = m.start()
            elif text[at - 1] == ">":
                at -= 2
            else:
                at -= 1
        return text[at:]

    @staticmethod
    def _length(text: str) -> int:
        """Up to where the expression around goes on."""
        depth = 0
        for n, letter in enumerate(text):
            depth += {"(": 1, "[": 1, "{": 1, ")": -1, "]": -1, "}": -1}.get(letter, 0)
            if depth < 0 or (depth == 0 and letter in ",;?"):
                return n
        return len(text)

    def _write(self, name: str, value: Value, given: str, at: int) -> str | None:
        kind, target = value.kind, value.text
        asked = WRITES[name]
        given = given.strip()
        if kind.startswith("*"):
            if asked != "u32":
                return None
            return f"{target} = {self.object(given, at, kind[1:]) or self.translate(given, at)}"
        if kind not in WIDTH or WIDTH[kind] != WIDTH[asked]:
            return None
        new = self.translate(given, at)
        if name == "put_single":
            whole = re.match(r"Single\(", new)
            new = new[whole.end():-1] if whole and closing(new, whole.end() - 1) == len(new) - 1 else f"float({new})"
        if kind == "float" and asked == "u32":
            whole = re.match(r"std::bit_cast<(?:u32|std::uint32_t)>\(", given)
            if re.fullmatch(r"0(?:x0+)?u?", given):
                new = "0.0f"
            elif whole and closing(given, whole.end() - 1) == len(given) - 1 and self._is_float(given[whole.end():-1], at):
                new = self.translate(given[whole.end():-1], at)
            elif re.fullmatch(r"0x[0-9A-Fa-f]{8}u", given):
                new = f"float_of({given})"
            else:
                return f"bits({target}) = {new}"
        elif asked == "float" and kind != "float":
            return f"{target} = std::bit_cast<u32>({new})"
        for sign, looser in ((" + ", (" - ",)), (" - ", (" + ",)), (" * ", (" + ", " - ", " / ", " % ")), (" & ", (" | ", " ^ ")), (" | ", ())):
            own, _, more = new.partition(sign)
            if own in (target, f"u32({target})") and more and not self._may_change(more) and all(len(_split(more, x)) == 1 for x in (sign, *looser)):
                return f"{target} {sign.strip()}= {more}"
        return f"{target} = {new}"

    def _leave(self, expression: str, at: int, why: str = "") -> None:
        if why:
            pass
        elif re.search(r"frame\w*\.at\(|\bsp\b", expression):
            why = "the stack"
        elif any(int(x.rstrip("u"), 0) >= GAME_MEMORY if _NUMBER.match(x) else self.f.constants.get(x, 0) >= GAME_MEMORY for x in _terms(expression)):
            why = "a global"
        elif (place := self.solver.place(self.f, expression, at)) is None:
            why = "an address computed in another way"
        elif place.stride == 1:
            why = "an offset computed at run time"
        else:
            why = "no field there" if self.class_at(place) else "no struct"
        self.left.append((why, expression.strip()))

    def body(self) -> str:
        """The new body: each statement keeps its place, with its comments."""
        edits: list[tuple[int, int, str]] = []
        body, at = self.f.body, 0
        values: list[tuple[int, str]] = []  # where a pointer is given its value, and its class
        for start, (end, known) in self.declared.items():
            edits.append((start, end, f"Ptr<{known}>"))
            values.append((body.index("=", end) + 2, known))
        edits += [(start, start + 3, f"Ptr<{known}>") for start, known in self.lambda_parameters]
        for m in re.finditer(r"(?<![\w.>])(?<!u32 )(\w+) ([-+]?=) (?=\S)", body):
            known = self._class_of(m[1], m.start())
            if known and m[2] == "=":
                values.append((m.end(), known))
            elif known:
                step, size = body[m.end():self._end(m.end())], self.types.bytes_of(known)
                if _NUMBER.match(step) and int(step.rstrip("u"), 0) == size:
                    self.used.add(known)
                    edits.append((m.start(), m.end() + len(step), f"{m[2][0] * 2}{m[1]}"))
                elif size != 1:  # bytes are counted as they are
                    raise ValueError(f"{self.f.key}: {m[1]} moves {step}, but it points to {known}, of {size} bytes")
        own = sorted({start for start, *_ in edits} | {start for start, _ in values} | {m.start() for m in _COMMENT.finditer(self.text) if body[m.start()] == " "})
        for start, known in sorted(values):
            end = self._end(start)
            if not any(start < x < end for x in own) and (new := self.object(body[start:end], start, known)) is not None:
                edits.append((start, end, new))
        done = [(a, b) for a, b, _ in edits]
        for m in self.any_call.finditer(body):
            if m.start() < at or any(a <= m.start() < b for a, b in done):
                continue
            end = closing(body, m.end(1)) + 1
            if any(m.start() < x < end for x in own):  # statements inside, or a comment: only what is around them
                around = self._around(m[1], m.end(1) + 1, end, own)
                edits += around
                done += [(a, b) for a, b, _ in around]
                at = m.end(1) + 1
                continue
            new_call = self._call(m[1], arguments(body[m.end(1) + 1:end - 1]), body[:m.start()], body[end:], m.start())
            if new_call != body[m.start():end]:
                edits.append((m.start(), end, new_call))
            at = end
        edits += [(x, x, ".address") for x in self._pointers_or_numbers(body) if not any(a <= x <= b for a, b, _ in edits)]
        text, after = self.text, len(body)
        for start, end, new in sorted(edits, reverse=True):
            assert end <= after, f"{self.f.key}: two changes over each other at `{body[start:end][:60]}`"
            text, after = text[:start] + with_characters(new) + text[end:], start
        for name in sorted(self.rows, key=self.f.lambdas.__contains__):  # the functions last: the variables use them
            gone = rf"\n[ \t]*const auto {name} = \[[^\]]*\]\([^()]*\) \{{ [^{{}}]*\}};(?=[ \t]*\n)" if name in self.f.lambdas else rf"\n[ \t]*const u32 {name} = [^;,]*;(?=[ \t]*\n)"
            for m in reversed(list(re.finditer(gone, clean := masked(text)))):
                depth, scope = 0, m.end()
                while depth >= 0:
                    scope += 1
                    depth += {"{": 1, "}": -1}.get(clean[scope], 0)
                if not re.search(rf"\b{name}\b", clean[m.end():scope]):
                    text = text[:m.start()] + text[m.end():]
        path = r"(\*\w+|\*Ptr<\w+>\{\w+\}|(?:Ptr<\w+>\(\w+\)|[A-Za-z_]\w*(?:\[[^][()]*\])?)->[\w.]+(?:(?:\[[^][()]*\]|->|\.)[\w.]*)*)"
        text = re.sub(rf"std::bit_cast<(?:u32|std::uint32_t)>\({path}\)", r"bits(\1)", text)
        text = re.sub(rf"std::bit_cast<float>\((?:u32\({path}\)|{path})\)", lambda m: f"float_of({m[1] or m[2]})", text)
        text = re.sub(rf"std::bit_cast<float>\(bits\({path}\)\)", r"float(\1)", text)
        return re.sub(r"(?<![\w.>:])bits\((?=[\w<>(){}]*(?:->|\.|\[|\)))", "gt::bits(", text) if "bits" in self.f.versions or re.search(r"\b[us]32 bits\b", body) else text


    def _around(self, name: str, start: int, end: int, own: Sequence[int]) -> list[tuple[int, int, str]]:
        """The changes to a call that has statements inside one of its arguments: to the others, and to what is written before `= `."""
        body, places = self.f.body, []
        for one in _split(body[start:end - 1], ","):
            places.append((start + len(one) - len(one.lstrip()), start + len(one)))
            start += len(one) + 1
        inside = [any(a <= x < b for x in own) for a, b in places]
        first = places[0][0]
        if name in WRITES and len(places) == 3 and not inside[1] and body[end] == ";":
            at, to = places[2]
            value = self.value(body[slice(*places[1])], first)
            wanted = WRITES[name]
            if value is not None and (wanted == "u32" if value.kind.startswith("*") else value.kind == wanted) and value.text.count("->") == 1 and "[" not in value.text:
                self.fields += 1
                return [(first - len(name) - 1, at, f"{value.text} = "), (to, end, "")]
        game = body[slice(*places[0])] == "game"
        wanted_there = self._wanted(name) if game else self.lambdas.get(name, {})
        out = []
        for n, (a, b) in enumerate(places):
            if not inside[n] and not (game and n == 0):
                new = self._passed(name, [body[a:b]], {0: kind} if (kind := wanted_there.get(n - game)) else {}, a, n)[0]
                out.append((a, b, new))
        return out


def analyse_sources(sources: Mapping[str, str], rodata: Rodata | None = None, hand: Hand = Hand()) -> Builder:
    return analyse(sources, method_tables(sources, rodata) if rodata else {}, hand)


def structs() -> tuple[dict[str, str], Builder]:
    return of_the_repository(ROOT / BY_HAND, Rodata.from_elf((ROOT / ELF).read_bytes()))


def rewrite(source: str, file: str, builder: Builder, page_of: Mapping[str, str] | None = None, keep: Collection[int] = ()) -> Result:
    """The file with its functions of the block rewritten; those in `keep` stay as they are. `page_of`: the header of each struct."""
    text = expand_accessors(one_declaration_each(source))
    clean = masked(text)
    result = Result("")
    pieces, at = [], 0
    templates = _templates() | _take_any(source)
    for m in _FUNCTION.finditer(clean):
        address = int(m[1], 16)
        function = builder.solver.by_key.get(m[1])
        if function is None or address in keep:
            continue
        start, end = m.end() - 1, closing(clean, m.end() - 1) + 1
        assert function.body == clean[start:end], f"{m[1]}: the structs were computed from another version of {file}"
        one = Rewriter(builder, function, text[start:end], templates)
        new = one.body()
        assert sorted(_KEPT.findall(new)) == sorted(_KEPT.findall(text[start:end])), f"{m[1]}: a text, a character or a comment of {file} was lost"
        parts = m[4].split(",")  # the first is what follows `Game &game`: nothing
        for n, kind in one.parameters.items():
            parts[n + 1] = re.sub(r"\bu32\b", f"Ptr<{kind}>", parts[n + 1])
        listed = ",".join(parts)
        pieces += [text[at:m.start(4)], listed, text[m.end(4):start], new]
        at = end
        result.fields += one.fields
        result.used |= one.used
        result.left += [(address, why, what) for why, what in one.left]
        if new != text[start:end] or listed != m[4]:
            result.functions.append(address)
    result.text = _passed_on("".join([*pieces, text[at:]]) if result.functions else source, builder)
    if page_of and result.functions:
        first = result.text.index("#include")
        wanted = [HEADER % page for page in sorted({page_of[x] for x in result.used if x in page_of} or {"shared.hpp"})]
        result.text = result.text[:first] + "".join(x for x in wanted if x not in result.text) + result.text[first:]
    return result


def _passed_on(text: str, builder: Builder) -> str:
    """A function whose address is taken, for a table or a helper, shows plain addresses there: `with_words<func_08940100>`."""
    clean = masked(text)
    names = next(iter(builder.solver.by_key.values())).calls
    for m in reversed(list(re.finditer(r"(?<![\w.>&])&?(\w+)\b(?=[,)};\]])(?!,\s*(?:Void|Word|DoubleWord|Float),\s*\(Game &)", clean))):
        function = builder.solver.by_key.get(names.get(m[1], ""))
        if function is not None and function.address is not None and Rewriter(builder, function, function.body).parameters:
            text = text[:m.start()] + f"with_words<{m[1]}>" + text[m.end():]
    return text


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("files", nargs="*")
    parser.add_argument("--keep", nargs="*", default=[], help="functions to leave as they are")
    options = parser.parse_args(argv)
    sources, builder = structs()
    keep = {int(x, 16) for x in options.keep}
    page_of = types_header.page_of(write_table(builder.types))
    why: Counter[str] = Counter()
    total = 0
    for file in sorted({key.partition("@")[0] for key in sources}):
        if options.files and file not in options.files:
            continue
        path = Path(ROOT / file)
        result = rewrite(path.read_text(), file, builder, page_of, keep)
        path.write_text(result.text)
        total += result.fields
        for address, reason, what in result.left:
            why[reason] += 1
            print(f"{address:08X}\t{reason}\t{what}")
    print(f"{total} accesses are fields now; left: " + ", ".join(f"{n} {reason}" for reason, n in why.most_common()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
