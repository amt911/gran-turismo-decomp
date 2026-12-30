"""Compares the game's memory in two runs (GT_RAM_DUMP), one with its local variables in the emulated stacks and one with them in the program's.

The stacks are left out: only the first run writes its variables there. And a word that holds the address of a variable is the same when it holds one
in both, whatever the address (a few frames stay in the emulated stack, at another depth), also when it is not at a multiple of four: a text copied with
more length than it has takes along what was in the frame. Everything else has to be equal.

--lists FILE leaves out more memory: that of the lists of commands, when the second run draws without them (GT_RAM_DUMP writes the file).

Usage (from the repository root): .venv/bin/python -m tools.compare_memory RAM_A.bin RAM_B.bin STACKS_A.txt [--lists LISTS_B.txt]
Exit 1 when something differs; prints the first words that do.
"""

from __future__ import annotations

import argparse
import struct
import sys
from collections.abc import Sequence
from pathlib import Path

BASE = 0x08800000  # where a dump starts (host/pad_script.cpp)
NATIVE_STACKS = (0x00100000, 0x04000000)  # host/game_window.hpp
_PAGE = 4096

Range = tuple[int, int]


def read_stacks(path: Path) -> list[Range]:
    return [(int(low, 16), int(high, 16)) for low, high in (line.split() for line in path.read_text().splitlines() if line.strip())]


def _within(value: int, ranges: Sequence[Range]) -> bool:
    return any(low <= value < high for low, high in ranges)


def _pointer_across(a: bytes, b: bytes, at: int, first: Sequence[Range], second: Sequence[Range]) -> bool:
    """Whether every byte that differs in the word at `at` belongs to one address of a variable that starts one to three bytes before or after it."""
    differ = [i for i in range(at, at + 4) if a[i] != b[i]]
    for start in range(max(at - 3, 0), min(at + 3, len(a) - 4) + 1):
        if differ[0] >= start and differ[-1] < start + 4:
            x, y = (int.from_bytes(memory[start:start + 4], "little") for memory in (a, b))
            if _within(x, first) and _within(y, second):
                return True
    return False


def differences(a: bytes, b: bytes, stacks: Sequence[Range], lists: Sequence[Range] = ()) -> list[tuple[int, int, int]]:
    """(address, word of the first run, word of the second) for each word that is not the same; two sizes are one difference."""
    if len(a) != len(b):
        return [(BASE, len(a), len(b))]
    found = []
    anywhere = [NATIVE_STACKS, *stacks]
    for page in range(0, len(a), _PAGE):
        left, right = a[page:page + _PAGE], b[page:page + _PAGE]
        if left == right:
            continue
        words = len(left) // 4
        for index, (x, y) in enumerate(zip(struct.unpack(f"<{words}I", left), struct.unpack(f"<{words}I", right), strict=True)):
            address = BASE + page + 4 * index
            if x == y or _within(address, stacks) or _within(address, lists) or _pointer_across(a, b, page + 4 * index, stacks, anywhere):
                continue
            found.append((address, x, y))
    return found


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.compare_memory", description=__doc__.splitlines()[0])
    parser.add_argument("first", type=Path)
    parser.add_argument("second", type=Path)
    parser.add_argument("stacks", type=Path)
    parser.add_argument("--lists", type=Path)
    args = parser.parse_args(argv)
    found = differences(args.first.read_bytes(), args.second.read_bytes(), read_stacks(args.stacks), read_stacks(args.lists) if args.lists else ())
    if found:
        print(f"{len(found)} words differ: " + ", ".join(f"{address:08X} {x:08X} {y:08X}" for address, x, y in found[:4]))
    return 1 if found else 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
