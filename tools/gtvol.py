"""Reads GT.VOL, the game's volume (all its data files), and extracts files from it.

The format, as Nenkai's GTPSPVolTools (MIT, github.com/Nenkai/GTPSPVolTools) reads it, checked here against the user's
UCES-01245 v2.00 volume (docs/FACTS.md, "GT.VOL"):

- Header (block 0): magic 0x71D319F3, then fields at 0x04-0x24 passed through a 256-byte substitution table: the table of
  contents' block, the data's block (both after the header block, in 0x800-byte blocks), the page count and the table's
  length.
- Table of contents: the same substitution. A list of page offsets (u16, in 0x40-byte units), then the pages. A page
  starts with 12 bits (bit 0: index page, bits 1-11: entry count) and the 12-bit offsets of entries 1..n-1, packed
  little-endian. A folder page holds files and sub-folders; an index page splits a large folder into several pages.
- Integers in entries are bijective base 128, most significant group first: 0x80 0x1C is 156, not 28.
- File data is XORed with the table at the byte's offset in the volume (& 0xFF); a compressed file starts with
  C5 EE F7 FF, the negated size (little-endian), then raw deflate.

The table is not copied into the repo: it is read from the user's EBOOT (verified by hash in tools.extract), at
`SBOX_VADDR`. GTPSPVolTools names 0x08C92580 for the build it was written against; in v2.00 it sits at 0x08C92BC0
(found by its first bytes and checked: a permutation of 0-255 that decrypts the whole volume).

    .venv/bin/python -m tools.gtvol list    --vol GT.VOL [--elf extracted/EBOOT.elf]
    .venv/bin/python -m tools.gtvol extract --vol GT.VOL [--elf extracted/EBOOT.elf] --out DIR [--exclude PREFIX ...]
"""

from __future__ import annotations

import argparse
import struct
import sys
import zlib
from dataclasses import dataclass
from pathlib import Path

VOLUME_MAGIC = 0x71D319F3
COMPRESSED_MAGIC = 0xFFF7EEC5  # C5 EE F7 FF read little-endian
BLOCK = 0x800
SBOX_VADDR = 0x48EBC0  # ELF vaddr in the v2.00 EBOOT (runtime 0x08C92BC0, load base 0x08804000)


class VolumeError(Exception):
    pass


@dataclass(frozen=True)
class Entry:
    path: str
    offset: int  # from the start of the data area
    stored: int  # bytes in the volume
    size: int  # bytes once decompressed
    compressed: bool


def sbox_from_elf(elf: bytes) -> bytes:
    """The volume's 256-byte table, read from the EBOOT at SBOX_VADDR through the section headers."""
    shoff = struct.unpack_from("<I", elf, 0x20)[0]
    shentsize, shnum = struct.unpack_from("<HH", elf, 0x2E)
    for i in range(shnum):
        _, kind, _, addr, offset, size = struct.unpack_from("<IIIIII", elf, shoff + i * shentsize)
        if kind != 8 and size and addr <= SBOX_VADDR and SBOX_VADDR + 256 <= addr + size:  # 8: SHT_NOBITS
            table = elf[offset + SBOX_VADDR - addr : offset + SBOX_VADDR - addr + 256]
            if sorted(table) == list(range(256)):
                return bytes(table)
            raise VolumeError("the bytes at the volume table's address are not a table: is this the v2.00 EBOOT?")
    raise VolumeError("no section of the EBOOT holds the volume table's address")


def read_varint(buf: bytes, pos: int) -> tuple[int, int]:
    value = 0
    while True:
        byte = buf[pos]
        pos += 1
        value += byte & 0x7F
        if byte < 0x80:
            return value, pos
        value = (value + 1) << 7


class Volume:
    def __init__(self, path: Path, sbox: bytes):
        self.path = Path(path)
        self.sbox = sbox
        with self.path.open("rb") as f:
            head = f.read(0x40)
            if len(head) < 0x40 or struct.unpack_from("<I", head, 0)[0] != VOLUME_MAGIC:
                raise VolumeError(f"{self.path}: not a GT volume")
            fields = bytes(sbox[b] for b in head[0x04:0x24])
            toc_block, data_block, self.pages, toc_length = struct.unpack_from("<iiii", fields, 0x0C)
            self.toc_offset = (1 + toc_block) * BLOCK
            self.data_offset = (1 + toc_block + data_block) * BLOCK
            f.seek(self.toc_offset)
            self.toc = bytes(sbox[b] for b in f.read(toc_length))
        if len(self.toc) != toc_length:
            raise VolumeError(f"{self.path}: the table of contents is cut short")
        self.page_starts = struct.unpack_from(f"<{self.pages + 1}H", self.toc, 0)

    def entries(self) -> list[Entry]:
        found: list[Entry] = []
        self._walk(0, "", found, set())
        return found

    def _walk(self, page: int, folder: str, found: list[Entry], seen: set[int]) -> None:
        if page in seen or page >= self.pages:
            raise VolumeError(f"{self.path}: page {page} is out of range or reached twice")
        seen.add(page)
        toc = self.toc
        base = self.page_starts[page] * 0x40
        header = toc[base] | (toc[base + 1] << 8)
        count = (header >> 1) & 0x7FF

        def entry_at(i: int) -> int:
            if i == 0:
                return base + ((12 * count + 7) >> 3)
            q = base + (i * 12 >> 3)
            return base + (((toc[q] | (toc[q + 1] << 8)) >> ((i & 1) << 2)) & 0xFFF)

        if header & 1:  # index page: [page high byte, key, page low byte] per child page of the same folder
            for i in range(count):
                pos = entry_at(i)
                length, key_at = read_varint(toc, pos + 1)
                self._walk((toc[pos] << 8) | toc[key_at + length], folder, found, seen)
            return
        folders = []
        for i in range(count):
            pos = entry_at(i)
            flags = toc[pos]
            length, pos = read_varint(toc, pos + 1)
            name = toc[pos : pos + length].decode("ascii")
            pos += length
            path = f"{folder}/{name}" if folder else name
            if flags & 1:
                folders.append(((flags >> 2) << 8 | toc[pos], path))
                continue
            compressed = bool(flags & 2)
            offset, pos = read_varint(toc, pos)
            stored, pos = read_varint(toc, pos)
            size = stored
            if compressed:
                size, pos = read_varint(toc, pos)
            found.append(Entry(path, offset * 0x40, stored, size, compressed))
        for sub_page, path in folders:
            self._walk(sub_page, path, found, seen)

    def read(self, entry: Entry) -> bytes:
        start = self.data_offset + entry.offset
        with self.path.open("rb") as f:
            f.seek(start)
            raw = f.read(entry.stored)
        if len(raw) != entry.stored:
            raise VolumeError(f"{entry.path}: cut short")
        key = (self.sbox * ((len(raw) + 0x1FF) // 256 + 2))[start & 0xFF : (start & 0xFF) + len(raw)]
        plain = (int.from_bytes(raw, "little") ^ int.from_bytes(key, "little")).to_bytes(len(raw), "little")
        if not entry.compressed:
            return plain
        magic, negated = struct.unpack_from("<Ii", plain, 0) if len(plain) >= 8 else (0, 0)
        if magic != COMPRESSED_MAGIC or entry.size + negated != 0:
            raise VolumeError(f"{entry.path}: bad compression header")
        try:
            data = zlib.decompress(plain[8:], -15)
        except zlib.error as error:
            raise VolumeError(f"{entry.path}: {error}") from error
        if len(data) != entry.size:
            raise VolumeError(f"{entry.path}: {len(data)} bytes, the volume says {entry.size}")
        return data


def extract(volume: Volume, out: Path, exclude: tuple[str, ...] = ()) -> int:
    """Writes every file not under an `exclude` prefix to `out`; files already there are kept. Returns the count."""
    count = 0
    for entry in volume.entries():
        if entry.path.startswith(exclude):
            continue
        target = out / entry.path
        count += 1
        if target.is_file() and target.stat().st_size == entry.size:
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        part = target.with_name(target.name + ".part")
        part.write_bytes(volume.read(entry))
        part.replace(target)
    return count


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.gtvol", description=__doc__.split("\n\n")[0])
    parser.add_argument("command", choices=("list", "extract"))
    parser.add_argument("--vol", type=Path, required=True)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--out", type=Path)
    parser.add_argument("--exclude", action="append", default=[], help="skip paths starting with this (repeatable)")
    args = parser.parse_args(argv)
    try:
        volume = Volume(args.vol, sbox_from_elf(args.elf.read_bytes()))
        if args.command == "list":
            for entry in volume.entries():
                print(f"{entry.path}\t{entry.size}")
            return 0
        if args.out is None:
            parser.error("extract needs --out")
        print(f"{extract(volume, args.out, tuple(args.exclude))} files in {args.out}")
        return 0
    except (OSError, VolumeError) as error:
        print(f"tools.gtvol: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
