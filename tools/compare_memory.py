"""Compares the game's memory in two runs (GT_RAM_DUMP), one with its local variables in the emulated stacks and one with them in the program's.

The stacks are left out: only the first run writes its variables there. And a word that holds the address of a variable is the same when it holds one
in both, whatever the address (a few frames stay in the emulated stack, at another depth). Everything else has to be equal.

Usage (from the repository root): .venv/bin/python -m tools.compare_memory RAM_A.bin RAM_B.bin STACKS_A.txt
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


def differences(a: bytes, b: bytes, stacks: Sequence[Range]) -> list[tuple[int, int, int]]:
    """(address, word of the first run, word of the second) for each word that is not the same; two sizes are one difference."""
    if len(a) != len(b):
        return [(BASE, len(a), len(b))]
    found = []
    for page in range(0, len(a), _PAGE):
        left, right = a[page:page + _PAGE], b[page:page + _PAGE]
        if left == right:
            continue
        words = len(left) // 4
        for index, (x, y) in enumerate(zip(struct.unpack(f"<{words}I", left), struct.unpack(f"<{words}I", right), strict=True)):
            address = BASE + page + 4 * index
            if x == y or _within(address, stacks) or _within(x, stacks) and _within(y, [NATIVE_STACKS, *stacks]):
                continue
            found.append((address, x, y))
    return found


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.compare_memory", description=__doc__.splitlines()[0])
    parser.add_argument("first", type=Path)
    parser.add_argument("second", type=Path)
    parser.add_argument("stacks", type=Path)
    args = parser.parse_args(argv)
    found = differences(args.first.read_bytes(), args.second.read_bytes(), read_stacks(args.stacks))
    if found:
        print(f"{len(found)} words differ: " + ", ".join(f"{address:08X} {x:08X} {y:08X}" for address, x, y in found[:4]))
    return 1 if found else 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
