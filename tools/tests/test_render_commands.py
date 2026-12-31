"""The game's graphics library writes its commands by their names (include/gt/render/commands.hpp) and keeps what it remembers in one struct
(include/gt/render/state.hpp): no number of a command and no distance into the state is left in its sources."""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
NAMES = ROOT / "include/gt/render/commands.hpp"
FIRST, END = 0x08B52000, 0x08B5A900  # the library

_NAME = re.compile(r"^    (\w+) = 0x([0-9A-F]{2}),", re.MULTILINE)
_FUNCTION = re.compile(r"^GT_FUNCTION\(0x([0-9A-F]{8})u", re.MULTILINE)
_COMMENT = re.compile(r"//[^\n]*")
_WORD = re.compile(r"\b0x([0-9A-F]{2})([0-9A-F]{6})u?\b( \|)?|\| 0x([0-9A-F]{2})0{6}u?\b")
_WHOLE = (0x04, 0x12)  # a draw and a format of the vertices come as one number with their value


def names() -> dict[int, str]:
    return {int(number, 16): name for name, number in _NAME.findall(NAMES.read_text())}


def pieces(source: str) -> list[tuple[int, str]]:
    """The text of each function of a source, with its address; what is before the first belongs to it, and what is between two to the second."""
    starts = [(match.start(), int(match[1], 16)) for match in _FUNCTION.finditer(source)]
    # A function ends at the first line that is only a closing brace.
    out, begin = [], 0
    for start, address in starts:
        end = source.find("\n}\n", start)
        end = len(source) if end < 0 else end + 3
        out.append((address, source[begin:end]))
        begin = end
    return out


def numbers(text: str, known: dict[int, str]) -> list[str]:
    """The words of `text` that are a command by its number: alone or with a value beside it."""
    found = []
    for match in _WORD.finditer(_COMMENT.sub("", text)):
        top, low = int(match[1] or match[4], 16), match[2] or "000000"
        if top in known and (low == "000000" or match[3] or top in _WHOLE):
            found.append(match[0].strip(" |"))
    return found


def test_a_number_is_found() -> None:
    known = names()
    assert known[0xDF] == "Blend" and known[0x0C] == "End" and len(known) > 70
    assert numbers("list->f0 = 0xDF000000u | (mode << 4u);\n", known) == ["0xDF000000u"]
    assert numbers("list->f0 = (first >> 8) | 0x44000000u;\n", known) == ["0x44000000u"]
    assert numbers("list->fC = 0x1280011Cu;\n", known) == ["0x1280011Cu"]
    assert numbers("// 0xDF000000u\nx = 0x08B52344u; y = 0x80000000u; z = render::command(Command::Blend, 0x32u);\n", known) == []


def test_the_library_has_no_number_of_a_command() -> None:
    known, functions, found = names(), 0, []
    for path in sorted((ROOT / "src").rglob("*.cpp")):
        for address, text in pieces(path.read_text()):
            if FIRST <= address < END:
                functions += 1
                found += [f"{path.name}, {address:08X}: {number}" for number in numbers(text, known)]
    assert functions == 392
    assert not found


STATE = range(0x08D6CE00, 0x08D6E0F0)
_ADDRESS = re.compile(r"(?<![0-9A-Za-z_])(?:0x|\w+_)(08D6[0-9A-F]{4})(?![0-9A-Fa-f])")
_OBJECT = re.compile(r"Ptr<render::(?:State|Matrices|VideoMemory|Light)> (\w+)")


def distances(function: str) -> list[str]:
    """What is added by number to the state or to a part of it, and the places inside the state by their address."""
    text = _COMMENT.sub("", function)
    names = "|".join({"&render_state", *_OBJECT.findall(text)})
    return re.findall(rf"(?<![\w>.])(?:{names}) \+ [0-9][0-9A-Fa-fx]*u?", text) + [m[0] for m in _ADDRESS.finditer(text) if int(m[1], 16) in STATE]


def test_a_distance_is_found() -> None:
    assert distances("Ptr<render::State> self) { put(game, self + 0x5Cu, 0u); return word(game, other + 0x5Cu); }") == ["self + 0x5Cu"]
    assert distances("put(game, &render_state + 0x2C4u, g_08D6CE5C); // 0x08D6CE6C") == ["&render_state + 0x2C4u", "g_08D6CE5C"]
    assert distances("x = g_08D6E0F0 + 0x08D6CDFCu; render_state->list = state + 4u;") == []


def test_the_state_of_the_library_is_one_struct() -> None:
    found = [f"{address:08X}: {what}" for path in sorted((ROOT / "src").rglob("*.cpp"))
             for address, text in pieces(path.read_text()) for what in distances(text)]
    assert not found, found[:10]
    inside = [line for line in (ROOT / "config/globals.tsv").read_text().splitlines() if line[:4] == "08D6" and int(line[:8], 16) in STATE]
    assert inside == ["08D6CE00\tglobal\trender::State\trender_state"]
