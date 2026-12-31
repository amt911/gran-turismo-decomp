"""The words that the game gives to the fields of its classes.

The game registers the functions that load, read and write each attribute of a class (tools/registered.py). When one of them takes the value from one field of its
object, or puts it there, the field is that attribute. `--write` puts the lines in config/types_by_hand.tsv, makes the table and the headers again, and changes the
sources where the compiler misses a field. `--from FILE` does the same with what a model read: struct, field, name and why, one field in each line. A flag inside a word, a field of a part, two words for one field or two fields for one word give no name.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from collections import Counter, defaultdict, deque
from collections.abc import Iterable, Mapping, Sequence
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
from typing import Any

from tools import classes, types_header
from tools.equiv.tables import Rodata
from tools.names import TABLE as NAMES, Name, read_table
from tools.same_code import FLAGS, ROOT, _headers, _includes
from tools.types import BY_HAND, TABLE as TYPES, Types, compute, load_types, masked, of_the_repository, write_table

_KIND = {"reads": "get", "writes": "set", "loads": "load"}
_VERB = {kind: verb for verb, kind in _KIND.items()}
_FIELD = r"f[0-9A-F]+"
_BITS = re.compile(r"(?<!&)&(?!&) |(?<!\|)\|(?!\|)|\^|<<|>>|%")
_CASTS = re.compile(r"\b(?:static_cast<[\w:]+>|(?:std::)?bit_cast<[\w:]+>|pointer_cast<[\w:]+>|signed_of|bits_of|float_of|address_of|word)\(")
_DEFINITION = re.compile(r"^GT_FUNCTION\w*\(0x(\w{8})u, \w+, \w+, (\([^\n]*\))\) \{(.*?)^\}|^GT_FUNCTION\w*\(0x(\w{8})u, \w+, \w+, (\([^\n]*\))\) \{([^\n]*)\}$", re.M | re.S)
_MISSED = re.compile(r"^([^\s:]+):(\d+):(\d+): error: no member named '(\w+)' in '(?:gt::)?(?:game::)?(\w+?)(?:_at<\d+>)?'", re.M)
_WORDS = frozenset("""alignas alignof and asm auto bool break case catch char class const constexpr continue default delete do double else enum explicit export extern false float for friend goto if inline
    int long mutable namespace new not operator or private protected public register return short signed sizeof static struct switch template this throw true try typedef typeid typename union
    unsigned using virtual void volatile while xor errno assert stdin stdout stderr""".split())  # and the macros of C
_EMPTY = frozenset("value values object objects flag data first second third fourth fifth word words byte bytes field fields pointer thing other result argument parameter unknown".split())  # a name of only these says nothing


@dataclass(frozen=True)
class Said:
    owner: str
    word: str
    kind: str  # get, set or load


def said(names: Mapping[int, Name]) -> dict[int, Said]:
    """The functions of attributes and properties whose place in the class the game itself says."""
    out = {}
    for address, n in names.items():
        if n.kind == "game" and (m := re.search(r": the function that (reads|writes|loads) it", n.evidence)):
            kind = _KIND[m[1]]
            out[address] = Said(n.owner, re.sub(r"_\d+$", "", n.name.removeprefix(f"{kind}_")), kind)
    return out


def touched(kind: str, head: str, body: str) -> str | None:
    """The one field of the object that the value of the attribute comes from or goes to."""
    parameters = [m[1] for m in re.finditer(r"(?:Ptr<[\w:]+>|\w+) (\w+)(?=[,)])", head.replace("Game &game", ""))]
    if not parameters:
        return None
    me = parameters[0]
    if kind == "get" and (m := re.fullmatch(rf"\s*return {me} \+ (0x[0-9A-Fa-f]+|\d+)u;\s*", body)):
        return f"f{int(m[1], 0):X}"
    made = dict(re.findall(r"(?:^|[;{}(])\s*(?:const )?(?:u32|s32|float|auto|u16|u8|s16|s8|bool|Ptr<[\w:]+>) (\w+) = ([^;]*);", body))

    def whole(text: str) -> str:
        for _ in range(4):
            text = re.sub(r"(?<![\w>.])(\w+)\b", lambda m: f"({made[m[1]]})" if m[1] in made else m[0], text)
        return text

    if kind == "get":
        found: set[str] = set()
        for given in re.findall(r"\breturn ([^;]*);", body):
            text = whole(given)
            if f"{me}->" not in text:
                continue
            if _BITS.search(text) or re.search(rf"\w\([^()]*\b{me}->", _CASTS.sub("(", text)):
                return None
            found |= set(re.findall(rf"\b{me}->({_FIELD}(?:(?:->|\.|\[)\w+)?)", text))
    else:
        if len(parameters) < 2:
            return None
        value = re.compile(rf"\b{parameters[1]}\b")
        put = [(place, whole(text)) for place, text in re.findall(rf"\b{me}->({_FIELD}(?:(?:->|\.|\[)[\w\]]+)*) = ([^;]*);", body)]
        found = {place for place, text in put if value.search(text)}
        if any(_BITS.search(text) or kind == "set" and re.search(r"\w\(", _CASTS.sub("(", text)) for _, text in put if value.search(text)):
            return None
    return next(iter(found)) if len(found) == 1 and re.fullmatch(_FIELD, next(iter(found))) else None


def class_words(functions: Mapping[int, Said], places: Mapping[int, int]) -> tuple[dict[tuple[str, int], tuple[str, str]], list[str]]:
    """`places`: function -> where in the object the attribute is. Class and place -> the word and who says it; then what gives none."""
    words: dict[tuple[str, int], dict[str, list[int]]] = defaultdict(lambda: defaultdict(list))
    where: dict[tuple[str, str], set[int]] = defaultdict(set)
    for address, place in sorted(places.items()):
        one = functions[address]
        words[one.owner, place][one.word].append(address)
        where[one.owner, one.word].add(place)
    out, left = {}, {}
    for (owner, place), found in sorted(words.items()):
        found = {word: by for word, by in found.items() if f"{word}_x" not in found}  # the pair starts where its x is
        word, by = next(iter(found.items()))
        if len(found) > 1:
            left[f"{owner} {place:#x}: {', '.join(found)}"] = None
        elif len(many := where[owner, word]) > 1:
            left[f"{owner}: {word} is at {', '.join(f'{one:#x}' for one in sorted(many))}"] = None
        elif word in _WORDS:
            left[f"{owner} {place:#x}: {word} is a word of C++"] = None
        else:
            out[owner, place] = word, f"the attribute of {owner} that {' and '.join(f'{address:08X} {_VERB[functions[address].kind]}' for address in by)} (config/names.tsv)"
    return out, list(left)


def _line(name: str, parents: Mapping[str, str]) -> list[str]:
    out = [name]
    while (name := parents.get(name, "-")) != "-":
        out.append(name)
    return out


def struct_classes(parameters: Mapping[tuple[int, int], str], whose: Mapping[int, str], parents: Mapping[str, str]) -> dict[str, tuple[str, int]]:
    """Struct -> the highest class of the functions that receive it as their object, and the first of them. None when two of them have nothing to do with each other, nor when most of those who receive it are of no known class: it may be any object."""
    everywhere = Counter(parameters.values())
    met: dict[str, list[int]] = defaultdict(list)
    for (function, number), struct in sorted(parameters.items()):
        if number == 0 and (function in whose or struct in parents):
            met[struct].append(function)
    out = {}
    for struct, functions in met.items():
        names = {struct} if struct in parents else {whose[function] for function in functions}
        if highest := next((name for name in names if all(name in _line(one, parents) for one in names)), None):
            if struct not in parents and everywhere[struct] > 2 * len(functions):
                continue
            out[struct] = highest, functions[0]
    return out


def field_lines(words: Mapping[tuple[str, int], tuple[str, str]], structs: Mapping[str, tuple[str, int]], has: Mapping[str, Mapping[int, str]], parents: Mapping[str, str]) -> tuple[list[str], list[str]]:
    """The lines for types_by_hand.tsv: a class has the attributes of its parents in the same places. `has`: struct -> place -> the name of the field now."""
    lines, left = [], []
    for struct, (owner, function) in sorted(structs.items(), key=lambda one: (one[0].startswith("Object_"), one[0])):
        for place, now in sorted(has.get(struct, {}).items()):
            word, why = next((words[one, place] for one in _line(owner, parents) if (one, place) in words), ("", ""))
            if not word or not re.fullmatch(_FIELD, now):
                continue
            if word in has[struct].values():
                left.append(f"{struct} {place:#x}: it has a {word} already")
            else:
                lines.append(f"field\t{function:08X}.0\t{place:#x}\t{word}\t{why}")
    return lines, left


def model_lines(rows: Iterable[tuple[str, str, str, str]], places: Mapping[str, str], has: Mapping[str, Mapping[int, str]]) -> tuple[list[str], Counter[str]]:
    """The lines for what a model read (struct, field, name, why). `places`: struct -> how types_by_hand.tsv points at it. And why the others give none."""
    rows, lines, left = list(rows), [], Counter[str]()
    times = Counter((struct, word) for struct, _, word, _ in rows)
    for struct, field, word, why in rows:
        fields = has.get(struct, {})
        if fields.get(at := int(field[1:], 16)) != field:
            left["no such field now"] += 1
        elif struct not in places:
            left["no function has a pointer to it"] += 1
        elif not re.fullmatch(r"[a-z][a-z0-9_]*", word) or re.fullmatch(_FIELD, word):
            left["no name"] += 1
        elif word in _WORDS:
            left["a word of C++"] += 1
        elif all(part in _EMPTY for part in word.split("_")):
            left["says nothing"] += 1
        elif word in fields.values():
            left["it has a field with that name"] += 1
        elif times[struct, word] > 1:
            left["two fields with one name"] += 1
        else:
            lines.append(f"field\t{places[struct]}\t{at:#x}\t{word}\tread by a model: {why}")
    return lines, left


def places_of(types: Types) -> dict[str, str]:
    """Struct -> how types_by_hand.tsv points at it: a parameter, or what a function returns, or a variable, or the field of another that has a pointer to it."""
    places: dict[str, str] = {}
    for (function, number), struct in sorted(types.parameters.items(), key=lambda one: (one[0][1], one[0][0])):
        places.setdefault(struct, f"{function:08X}.{number}")
    for function, struct in sorted(types.results.items()):
        places.setdefault(struct, f"{function:08X}.result")
    for (function, name), lives in sorted(types.lives.items()):
        if (local := lives.get(0)) is not None and name.isidentifier():  # a line by hand means the first object that a variable holds
            places.setdefault(local, f"{function:08X}.{name}")
    places, waiting = {struct: of for struct, of in places.items() if struct in types.classes}, deque(places)
    while waiting:
        if (struct := waiting.popleft()) not in types.classes:
            continue
        for offset, field in sorted(types.classes[struct].fields.items()):
            to = field.kind[1:]
            if field.kind.startswith("*") and to in types.classes and to not in places:
                places[to] = f"{places[struct]}->{offset:#x}"
                waiting.append(to)
    return places


def struct_at(types: Types, of: str) -> str | None:
    """The struct that a line of types_by_hand.tsv points at."""
    base, *followed = of.split("->")
    function, _, which = base.partition(".")
    address = int(function, 16)
    struct = types.parameters.get((address, int(which))) if which.isdigit() else types.results.get(address) if which == "result" else types.lives.get((address, which), {}).get(0)
    for offset in followed:
        field = types.classes[struct].fields.get(int(offset, 0)) if struct in types.classes else None
        struct = field.kind[1:] if field and field.kind.startswith("*") else None
    return struct


def renames(texts: Mapping[str, str], errors: str, words: Mapping[tuple[str, str], str]) -> dict[str, str]:
    """The sources with the new name at each place where the compiler says that the struct has no such field."""
    lines = {path: text.split("\n") for path, text in texts.items()}
    for path, line, column, field, struct in sorted({m.groups() for m in _MISSED.finditer(errors)}, key=lambda one: (one[0], int(one[1]), -int(one[2]))):
        if (struct, field) not in words or path not in lines:
            continue
        text, at = lines[path][int(line) - 1], int(column) - 1
        if not text[at:].startswith(field):
            raise ValueError(f"{path}:{line}:{column}: there is no {field}")
        lines[path][int(line) - 1] = text[:at] + words[struct, field] + text[at + len(field):]
    return {path: "\n".join(text) for path, text in lines.items()}


def definitions(texts: Iterable[str]) -> dict[int, tuple[str, str]]:
    """Function -> its parameters and its body, without the comments."""
    return {int(m[1] or m[4], 16): (m[2] or m[5], m[3] or m[6]) for text in texts for m in _DEFINITION.finditer(masked(text))}


def _errors(path: str, headers: Path | None) -> str:  # pragma: no cover - the compiler over the real sources
    flags = [flag for flag in FLAGS if flag != "-S"]
    done = subprocess.run(["clang++", *flags, *_includes(ROOT), *(["-include-pch", str(headers)] if headers else []), "-fsyntax-only", "-ferror-limit=0", path], capture_output=True, text=True)
    return done.stderr


def _of_the_game(args: argparse.Namespace, types: Types) -> list[str]:  # pragma: no cover - over the whole game
    names = read_table(NAMES.read_text())
    functions, sources = said(names), [path.read_text() for path in sorted(Path("src").rglob("*.cpp"))]
    code, places = definitions(sources), {}
    for address, one in functions.items():
        if address in code and (field := touched(one.kind, *code[address])):
            places[address] = int(field[1:], 16)
    words, left = class_words(functions, places)
    table = classes.read_table(classes.TABLE.read_text())
    whose = classes.classes_of_functions(classes.load_program(args.elf, args.functions), table, sources, classes.GLOBALS.read_text())
    whose = {address: name for address, name in whose.items() if address in functions or address not in names or names[address].kind != "game"}
    parents = {c.name: c.parent for c in table.values()}
    structs = {name: of for name, of in struct_classes(types.parameters, whose, parents).items() if name in types.classes}
    lines, more = field_lines(words, structs, {name: {at: f.name for at, f in types.classes[name].fields.items()} for name in structs}, parents)
    print("\n".join([*left, *more, f"{len(functions)} functions of attributes, {len(places)} of one field: {len(words)} attributes with a place, {len(lines)} fields with their word, {len(left) + len(more)} left"]))
    return lines


def _leads(builder: Any, of: str) -> str | None:  # pragma: no cover - over the whole game
    """The struct that tools.types finds for a line by hand: a few results are of another function's object, and there it finds none."""
    try:
        return builder._class_of(of)
    except ValueError:
        return None


def _of_a_model(path: Path, builder: Any) -> list[str]:  # pragma: no cover - over the whole game
    types = builder.types
    places = {struct: of for struct, of in places_of(types).items() if _leads(builder, of) == struct}
    rows = [tuple(line.split("\t")[:4]) for line in path.read_text().splitlines()]
    lines, left = model_lines(rows, places, {name: {at: f.name for at, f in one.fields.items()} for name, one in types.classes.items()})
    print(f"{len(lines)} fields with a name; left: {dict(left)}")
    return lines


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.field_names", description=__doc__.splitlines()[0])
    parser.add_argument("--write", action="store_true", help="put them in the table, the headers and the sources; without it, count them")
    parser.add_argument("--from", type=Path, dest="read", help="struct, field, name and why, with tabs: what a model read, and not what the game says")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    rodata = Rodata.from_elf(args.elf.read_bytes())
    lines = _of_a_model(args.read, of_the_repository(BY_HAND, rodata)[1]) if args.read else _of_the_game(args, load_types(TYPES))
    if not args.write:
        return 0
    BY_HAND.write_text(BY_HAND.read_text() + "".join(f"{line}\n" for line in lines))
    after = compute(BY_HAND, rodata)
    TYPES.write_text(write_table(after))
    types_header.main([])
    new_names = {}
    for line in BY_HAND.read_text().splitlines():  # also the ones of another time, if it stopped before the sources
        if line.startswith("field\t"):
            _, of, offset, word, _ = line.split("\t")
            if struct := struct_at(after, of):
                new_names[struct, f"f{int(offset, 0):X}"] = word
    paths = [path for folder in ("src", "host", "tests") for path in sorted(Path(folder).rglob("*.cpp"))]
    using = re.compile(rf"\b(?:{'|'.join(sorted({field for _, field in new_names}))})\b")
    pending = {str(path): text for path in paths if using.search(text := path.read_text())}
    headers = _headers(ROOT)
    while pending:
        with ThreadPoolExecutor(6) as pool:
            found = dict(zip(pending, pool.map(lambda path: _errors(path, headers), pending), strict=True))
        new = {path: renames({path: text}, found[path], new_names)[path] for path, text in pending.items()}
        for path in [path for path in new if new[path] != pending[path]]:
            Path(path).write_text(new[path])
        pending = {path: text for path, text in new.items() if text != pending[path]}
    return 0


if __name__ == "__main__":
    sys.exit(main())
