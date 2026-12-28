"""No decompiled function may be registered over a Sony import stub.

`.sceStub.text` holds one 8-byte stub per imported function. In the ELF on disk each stub reads `jr $ra; nop`, so a
drafter (or tools.equiv, which reads the same bytes) sees an empty leaf. At run time the generated registry binds
each stub address to its HLE import (`import_N`, "lib::0xNID"), and a GT_DECOMP registration at that address replaces
the import with a function that does nothing. PR #1391 did this to 21 stubs: the boot check hung waiting for a file
seek that never came (docs/FINDINGS.md).

    .venv/bin/python -m tools.import_stubs [--elf extracted/EBOOT.elf] [--src src]

prints every registration inside the stubs and exits 1 when there is one.
"""
from __future__ import annotations

import argparse
import struct
from pathlib import Path
from typing import Sequence

from tools.family_members import _sections
from tools.progress import LOAD_BASE, registered_addresses


def stub_range(elf: bytes) -> tuple[int, int]:
    """Runtime [start, end) of `.sceStub.text`."""
    for name, header in _sections(elf):
        if name == b".sceStub.text":
            return LOAD_BASE + header[3], LOAD_BASE + header[3] + header[5]
    raise ValueError("no .sceStub.text section")


def imports_of(elf: bytes) -> list[tuple[int, str, int]]:
    """(stub, library, number) of each function that the program imports: the tables that the console's loader reads."""
    sections = list(_sections(elf))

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


def stub_registrations(src: Path, start: int, end: int) -> list[tuple[Path, int]]:
    """(file, runtime address) of every registration under `src` that lies in [start, end)."""
    return [(path, address)
            for path in sorted(src.rglob("*.cpp"))
            for address in registered_addresses(path.read_text())
            if start <= address < end]


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--src", type=Path, default=Path("src"))
    args = parser.parse_args(argv)
    start, end = stub_range(args.elf.read_bytes())
    found = stub_registrations(args.src, start, end)
    for path, address in found:
        print(f"{path}: 0x{address:08X} is an import stub (.sceStub.text); do not register it")
    return 1 if found else 0


if __name__ == "__main__":  # pragma: no cover
    raise SystemExit(main())
