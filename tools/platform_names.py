"""The PSP's system functions by name: `platform::close(game, file)` where the code said `call_address(game, 0x08C7A840u, {file})`.

config/platform.tsv says what each of the imported functions is. The number of a system function is the start of the SHA-1 of its name, so a name can be
proven; a line whose name does not give its number says where the name comes from. From the table this writes include/gt/platform/ (one header for each
area, one inline function for each import: the same call as before) and rewrites the calls in the sources.

Usage (from the repository root):
    .venv/bin/python -m tools.platform_names --check              the table, the headers and the sources; exit 1 when something is not right
    .venv/bin/python -m tools.platform_names --headers            writes the headers
    .venv/bin/python -m tools.platform_names --write [FILE...]    rewrites the calls, and prints the ones that it leaves and why
"""

from __future__ import annotations

import argparse
import re
import struct
import sys
from collections import Counter
from collections.abc import Iterable, Mapping, Sequence
from pathlib import Path

from tools.family_members import _sections
from tools.platform_table import TABLE, WIDE, Import, number_of, read_table
from tools.progress import LOAD_BASE
from tools.types import masked

HEADERS = Path("include/gt/platform")
AREAS = {
    "threads": "Threads, what they wait for (semaphores, flags, mutexes) and interrupts.",
    "clock": "The time of day, the time since the start, alarms.",
    "memory": "Blocks of the console's memory, and the processor's cache.",
    "files": "Files, directories and the disc.",
    "modules": "The program and its modules.",
    "sound": "Sound: output, the mixer of voices (SAS), ATRAC3 and MP3.",
    "films": "Films: PSMF files and the MPEG decoder.",
    "fonts": "The console's fonts.",
    "screen": "The screen and the graphics chip's lists.",
    "controls": "Buttons and stick.",
    "dialogs": "The console's own dialogs: saved games, messages, network settings.",
    "network": "The network: access points and games between consoles.",
    "machine": "The console itself: power, USB, headphones, language of its menu.",
}
_TYPES = ("s32", "u32", *WIDE)
_CALL = re.compile(r"\b(?:gt::)?call_address\(game, 0x([0-9A-F]{8})u, \{")
_NUMBER = re.compile(r"\b0x([0-9A-F]{8})u?\b")
_LITERAL = re.compile(r"(0x[0-9A-Fa-f]+|\d+)u")
# What reads and changes nothing: an argument made only of these can go when the callee does not take it.
_PURE = frozenset("static_cast address_of later_argument signed_of bits pointer_cast word float_at u8_at s8_at u16_at s16_at at u32 s32 u64 Ptr".split())


def HEADER_OF(area: str) -> str:
    return f"gt/platform/{area}.hpp"


def cxx_name(sony: str) -> str:
    name = re.sub(r"^_*sce(?:Kernel|Io)?", "", sony)
    name = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", name)
    return re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", name).lower()


def imports_of(elf: bytes) -> list[tuple[int, str, int]]:
    """(stub, library, number) of each function that the program imports: the tables that the console's loader reads."""
    sections = [(name, header) for name, header in _sections(elf)]

    def place(address: int) -> int:
        return next(h[4] + address - h[3] for _, h in sections if h[3] and h[1] != 8 and h[3] <= address < h[3] + h[5])

    found = []
    table = next(h for name, h in sections if name.startswith(b".lib.stub") and h[5] > 8)
    at = table[4]
    while at < table[4] + table[5]:
        name, _, words, _, count, numbers, stubs = struct.unpack_from("<IIBBHII", elf, at)
        library = elf[place(name):].split(b"\0", 1)[0].decode()
        found += [(LOAD_BASE + stubs + 8 * n, library, struct.unpack_from("<I", elf, place(numbers) + 4 * n)[0]) for n in range(count)]
        at += words * 4
    return found


def problems(table: Mapping[int, Import], program: Iterable[tuple[int, str, int]]) -> list[str]:
    said = []
    imported = {stub: (library, number) for stub, library, number in program}
    for stub, i in sorted(table.items()):
        if stub not in imported:
            said.append(f"{stub:08X} {i.name}: the program does not import it")
        elif imported[stub] != (i.library, i.number):
            said.append(f"{stub:08X} {i.name}: the program imports {imported[stub][1]:08X} from {imported[stub][0]}")
        if i.name and (number_of(i.name) == i.number) != (i.proof == "sha1"):
            said.append(f"{stub:08X}: {i.name} " + ("does not give the number " if i.proof == "sha1" else "is proven, it gives the number ") + f"{i.number:08X}")
        if i.area not in AREAS:
            said.append(f"{stub:08X} {i.name}: no area {i.area}")
        said += [f"{stub:08X} {i.name}: no type {t}" for t in (i.result, *(a[0] for a in i.arguments or ())) if t not in _TYPES and (t, t) != (i.result, "void")]
    said += [f"{stub:08X}: imported by the program and not in the table" for stub in sorted(imported.keys() - table.keys())]
    return said + [f"two functions are called {name}" for name, n in Counter(i.cxx for i in table.values()).items() if n > 1]


# ---- The headers

def _function(i: Import) -> str:
    def text(values: str) -> str:
        call = f"call_address(game, stub::{i.cxx}, {values})"
        if i.result in WIDE:
            return f"{{\n    const GuestResult result = {call};\n    return " + ("static_cast<s64>(pair(result.v0, result.v1))" if i.result == "s64" else
                                                                            "pair(result.v0, result.v1)") + ";\n}"
        return {"void": f"{{ {call}; }}", "u32": f"{{ return {call}.v0; }}", "s32": f"{{ return signed_of({call}.v0); }}"}[i.result]

    comment = f"// {i.name}" if i.name else f"// {i.library} {i.number:08X}: {i.proof}"
    if i.name and i.proof != "sha1":
        comment += f" ({i.proof})"
    if i.arguments is None:
        return f"{comment}\ninline {i.result} {i.cxx}(Game &game, std::initializer_list<u32> arguments) {text('arguments')}\n"
    passed: list[str] = []
    for kind, name in i.arguments:
        if kind in WIDE:
            passed += ["0u"] * (len(passed) % 2) + [f"static_cast<u32>({name})", f"static_cast<u32>({name} >> 32)"]
        else:
            passed.append(name if kind == "u32" else f"static_cast<u32>({name})")
    if len(passed) > 8 and i.cxx not in BY_HAND:
        raise ValueError(f"{i.name}: the ninth argument goes on the stack")
    if i.cxx in BY_HAND:
        return f"{comment}\n{BY_HAND[i.cxx]}\n"
    return f"{comment}\ninline {i.result} {i.cxx}(Game &game{''.join(f', {t} {n}' for t, n in i.arguments)}) {text('{' + ', '.join(passed) + '}')}\n"


# The ninth argument is at the start of the caller's frame.
BY_HAND = {
    "net_adhoc_matching_create":
        "// (mode, max_peers, port, buffer_bytes, hello_delay, ping_delay, init_count, message_delay; the ninth, the handler, at the start of the caller's\n"
        "// frame in the emulated stack: the caller writes it there)\n"
        "inline s32 net_adhoc_matching_create(Game &game, s32 mode, s32 max_peers, s32 port, s32 buffer_bytes, s32 hello_delay, s32 ping_delay, s32 init_count,\n"
        "                                     s32 message_delay) {\n"
        "    return signed_of(call_address(game, stub::net_adhoc_matching_create, {static_cast<u32>(mode), static_cast<u32>(max_peers), static_cast<u32>(port),\n"
        "        static_cast<u32>(buffer_bytes), static_cast<u32>(hello_delay), static_cast<u32>(ping_delay), static_cast<u32>(init_count),\n"
        "        static_cast<u32>(message_delay)}).v0);\n}",
}


def _folded(line: str) -> str:
    """A line of a header in 160 columns: the body of a function on its own line, and that one broken after a comma."""
    if len(line) <= 160 or line.startswith("//"):
        return line
    if line.startswith("inline") and line.endswith("; }"):
        head, body = line[:-3].split(") { ", 1)
        return "\n".join(map(_folded, (f"{head}) {{", f"    {body};", "}")))
    at = line.rindex(", ", 0, 159) + 1
    return line[:at] + "\n" + _folded("        " + line[at + 1:])


def header(area: str, table: Mapping[int, Import]) -> str:
    mine = [i for _, i in sorted(table.items()) if i.area == area]
    numbers = "".join(f"inline constexpr u32 {i.cxx} = 0x{i.stub:08X}u;\n" for i in mine)
    return (f"// {AREAS[area]} Generated from config/platform.tsv (tools/platform_names.py).\n#pragma once\n\n#include \"gt/game/typed.hpp\"\n\n"
            f"namespace gt::platform {{\nusing namespace game::structured;\n\nnamespace stub {{\n{numbers}}}  // namespace stub\n\n"
            + "\n".join("\n".join(map(_folded, _function(i).split("\n"))) for i in mine) + "\n}  // namespace gt::platform\n")


# ---- The calls

def _close(text: str, at: int) -> int:
    """The place after the bracket that closes the one at `at`."""
    depth = 0
    for k in range(at, len(text)):
        depth += (text[k] in "([{") - (text[k] in ")]}")
        if depth == 0:
            return k + 1
    raise ValueError("a bracket that is not closed")


def _split(text: str) -> list[str]:
    parts, depth, start = [], 0, 0
    for k, c in enumerate(text):
        depth += (c in "([{") - (c in ")]}")
        if c == "," and depth == 0:
            parts.append(text[start:k].strip())
            start = k + 1
    return [*parts, last] if (last := text[start:].strip()) else parts


def _inside(value: str, wrapper: str) -> str | None:
    return value[len(wrapper) + 1:-1] if value.startswith(wrapper + "(") and _close(value, len(wrapper)) == len(value) else None


def _signed(value: str) -> str:
    if (inner := _inside(value, "static_cast<u32>")) is not None:
        return inner
    if (literal := _LITERAL.fullmatch(value)) is None:
        return value
    number = int(literal[1], 0)
    return literal[1] if number < 0x80000000 else str(number - 0x100000000)


def _arguments(i: Import, given: list[str]) -> str:
    """The arguments of the named call; raises ValueError with the reason when the call has to be written by hand."""
    if i.arguments is None:
        return "{" + ", ".join(given) + "}"
    taken: list[str] = []
    place = 0
    dropped: list[str] = []
    for kind, _ in i.arguments:
        if kind in WIDE and place % 2:
            dropped += given[place:place + 1]
            place += 1
        if len(given) < place + (2 if kind in WIDE else 1):
            raise ValueError(f"{len(given)} arguments of {len(i.arguments)}")
        if kind in WIDE:
            low, high = given[place:place + 2]
            whole = _inside(low, "static_cast<u32>")
            taken.append(low if high == "0u" else whole if whole is not None and high == f"static_cast<u32>({whole} >> 32)" else f"pair({low}, {high})")
            place += 2
        else:
            taken.append(_signed(given[place]) if kind == "s32" else given[place])
            place += 1
    for value in [*dropped, *given[place:]]:
        if any(name not in _PURE for name in re.findall(r"(\w+)(?:<[^<>()]*>)?\(", value)):
            raise ValueError("an argument that nobody reads has a call")
    return ", ".join(taken)


def _is_statement(code: str, start: int) -> bool:
    """Whether what starts at `start` is a whole statement: after another, or after the condition of an `if`, a `for` or a `while`."""
    before = code[:start].rstrip()
    if before.endswith((";", "{", "}")) or re.search(r"\belse$", before):
        return True
    if not before.endswith(")"):
        return False
    depth, at = 1, len(before) - 1
    while depth and at:
        at -= 1
        depth += (before[at] == ")") - (before[at] == "(")
    return re.search(r"\b(?:if|for|while)\s*$", before[:at]) is not None


def _named(i: Import, text: str, code: str, start: int) -> tuple[int, int, str]:
    """The piece of `text` to change around the call at `start`, and what goes there; raises ValueError with the reason."""
    brace = text.index("{", start)
    end = _close(text, brace)
    given = _split(text[brace + 1:end - 1])
    end = _close(text, text.index("(", start))
    word = m[0] if (m := re.match(r"\.\w+", text[end:])) else ""
    before = code[max(code.rfind(c, 0, start) for c in ";{}") + 1:start].rstrip()
    if word not in ("", ".v0"):
        raise ValueError(f"reads {word}")
    call = f"platform::{i.cxx}(game" + (", " + a if (a := _arguments(i, given)) else "") + ")"
    if not word:
        if before.endswith("(void)"):
            start = code.rindex("(void)", 0, start)
        if text[end:end + 1] != ";" or not _is_statement(code, start):
            raise ValueError("the whole result is used")
        return start, end, call
    end += len(word)
    if i.result == "void":
        raise ValueError("the result of a function without one")
    if i.result == "u32":
        return start, end, call
    if i.result == "s32":
        for wrapper in ("signed_of(", "static_cast<s32>("):
            if text.endswith(wrapper, 0, start) and text[end:end + 1] == ")":
                return start - len(wrapper), end + 1, call
        if (m := re.match(r" (==|!=) ((?:0x[0-9A-Fa-f]+|\d+)u)\b", text[end:])) and int(m[2][:-1], 0) < 0x80000000:
            return start, end + m.end(), f"{call} {m[1]} {m[2][:-1]}"
        if text[end:end + 1] == ";" and "auto" not in before and re.search(r"(?:^|[\w\])] )=$|\breturn$", before):
            return start, end, call
    return start, end, f"static_cast<u32>({call})"


def _with_headers(text: str, areas: set[str]) -> str:
    present = re.findall(r'^#include "gt/platform/(\w+)\.hpp"\n', text, re.M)
    text = re.sub(r'^#include "gt/platform/\w+\.hpp"\n', "", text, flags=re.M)
    lines = "".join(f'#include "{HEADER_OF(a)}"\n' for a in sorted({*areas, *present}))
    places = list(re.finditer(r'^#include "(?:gt/game/typed\.hpp|gt/[^"]+)"\n', text, re.M)) or list(re.finditer(r'^#include "[^"]+"\n', text, re.M))
    at = next((m.end() for m in places if "typed.hpp" in m[0]), places[-1].end() if places else 0)
    return text[:at] + lines + text[at:]


def rewrite(source: str, table: Mapping[int, Import]) -> tuple[str, list[str]]:
    """The source with its calls by name, and a line for each number of a system function that it leaves: where and why."""
    text, left, areas = source, [], set()
    code = masked(source)
    calls = {m.start(): int(m[1], 16) for m in _CALL.finditer(code)}
    targets = {m.start(1) for m in _CALL.finditer(code)}
    for m in _NUMBER.finditer(code):
        if int(m[1], 16) in table and m.start(1) not in targets:
            left.append((m.start(), f"0x{m[1]}, a number that is not a call"))
    for start, stub in sorted(calls.items(), reverse=True):
        if stub not in table:
            continue
        try:
            first, end, call = _named(table[stub], text, code, start)
        except ValueError as why:
            left.append((start, f"0x{stub:08X}, {why}"))
            continue
        text = text[:first] + call + text[end:]
        areas.add(table[stub].area)
    code = masked(text)
    text = _NUMBER.sub(lambda m: f"platform::{table[n].cxx}" if (n := int(m[1], 16)) in table and code[m.start()] == " " else m[0], text)
    if areas:
        text = _with_headers(text, areas)
    return text, [f"{source.count(chr(10), 0, at) + 1}: {why}" for at, why in sorted(left)]


def _end_of_block(code: str, at: int) -> int:
    depth = 0
    for k in range(at, len(code)):
        depth += (code[k] in "([{") - (code[k] in ")]}")
        if depth < 0:
            return k
    return len(code)


def _without_casts(source: str, signed: set[str]) -> str:
    """`signed_of(platform::open(…))` without its cast, and `platform::open(…) != 0u` compared with a number with a sign."""
    text = source
    for m in reversed(list(re.finditer(r"\bplatform::(\w+)\(", masked(source)))):
        if m[1] not in signed:
            continue
        end = _close(text, m.end() - 1)
        if (cast := re.search(r"\b(?:signed_of|static_cast<s32>)\($", text[:m.start()])) and text[end:end + 1] == ")":
            text = text[:cast.start()] + text[m.start():end] + text[end + 1:]
        elif (word := re.match(r" [=!]= (?:0x[0-9A-Fa-f]+|\d+)u\b", text[end:])) and int(word[0][4:-1], 0) < 0x80000000:
            text = text[:end + word.end() - 1] + text[end + word.end():]
    return text


def signed_results(source: str, table: Mapping[int, Import]) -> str:
    """`const u32 id = platform::open(…)` that is read as signed becomes `const s32 id`, and `signed_of(id) < 0` becomes `id < 0`. Only where every use of the
    variable means the same with a sign: compared with 0 or for equality, given to a function, returned, stored."""
    signed = {i.cxx for i in table.values() if i.result == "s32"}
    text = _without_casts(source, signed)
    source = text
    for m in reversed(list(re.finditer(r"\b(?:const )?(u32) (\w+) = platform::(\w+)\(", masked(source)))):
        if m[3] not in signed:
            continue
        code = masked(text)
        edits: list[tuple[int, int, str]] | None = [(m.start(1), m.end(1), "s32")]
        wrapped = False
        for use in re.finditer(rf"\b{m[2]}\b", code[m.end():_end_of_block(code, m.end() - 1 + _close(code[m.end() - 1:], 0))]):
            start, end = m.end() + use.start(), m.end() + use.end()
            before, after = code[:start].rstrip(), code[end:].lstrip()
            if wrapper := re.search(r"\b(?:signed_of|static_cast<s32>)\($", before):
                wrapped = True
                edits.append((wrapper.start(), end + 1, m[2]))
            elif literal := re.match(r" [=!]= ((?:0x[0-9A-Fa-f]+|\d+)u)\b", code[end:]):
                if int(literal[1][:-1], 0) < 0x80000000:
                    edits.append((end + literal.end() - 1, end + literal.end(), ""))
            elif not (re.search(r"[(,]$", before) and after[:1] in (",", ")") and not re.search(r">\($|\b(?:float|if|while|switch|u?s?(?:8|16|64))\($", before)
                      and _in_call(code, start) or re.search(r"\breturn$| =$", before) and after[:1] == ";" and "[&]" not in before[before.rfind(";"):]):
                edits = None
                break
        if edits and wrapped:
            for start, end, new in sorted(edits, reverse=True):
                text = text[:start] + new + text[end:]
    return text


def _in_call(code: str, at: int) -> bool:
    """Whether the innermost bracket around `at` is the one of a call: not a list `{…}`."""
    depth = 0
    for k in range(at - 1, -1, -1):
        depth += (code[k] in ")]}") - (code[k] in "([{")
        if depth < 0:
            return code[k] == "("
    return False


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - over the whole game
    parser = argparse.ArgumentParser(prog="tools.platform_names", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--headers", action="store_true")
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    args = parser.parse_args(argv)
    table = read_table(TABLE.read_text())
    if args.headers:
        HEADERS.mkdir(exist_ok=True)
        for area in AREAS:
            (HEADERS / f"{area}.hpp").write_text(header(area, table))
        return 0
    said = problems(table, imports_of(args.elf.read_bytes())) if args.elf.is_file() else [f"{args.elf} is not there: the table was not compared with it"]
    if args.check:
        said += [f"{HEADER_OF(a)} is not what the table says" for a in AREAS
                 if not (p := HEADERS / f"{a}.hpp").is_file() or p.read_text() != header(a, table)]
    for path in args.files or [*sorted(Path("src").rglob("*.cpp")), *sorted(Path("include/gt/game").glob("*.hpp"))]:
        source = path.read_text()
        text, left = rewrite(source, table)
        text = signed_results(text, table)
        if args.write and text != source:
            path.write_text(text)
        elif not args.write and text != source:
            said.append(f"{path}: calls the system by number")
        said += [f"{path}:{line}" for line in left]
    print(*said, f"{len(table)} functions, {len(said)} to look at", sep="\n")
    return 1 if said else 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
