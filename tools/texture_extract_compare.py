"""Compares the textures extracted from GT.VOL (gt_native --texture-extract) with the ones the running game dumped
(GT_TEXTURE_DUMP), the check of tools/texture_extract_check.sh.

- Names: how many of the dump's names the extraction gives too. The dump also holds what the game builds while it runs
  (car paint, menus, its own pictures), which no file holds, so not all of them; but a wrong field in the extraction
  (palette, format, size, pixels) changes every name it touches.
- Pixels: for a sample of the names both give, the extracted picture must equal the dumped one on every texel the dump
  kept (the dump leaves texels no draw samples transparent, all four bytes zero).

    .venv/bin/python -m tools.texture_extract_compare <extracted pack> <dumped pack> [--min-share 0.6] [--sample 300]
"""

from __future__ import annotations

import argparse
import random
import re
import struct
import sys
import zlib
from pathlib import Path

NAME = re.compile(r"^([0-9a-f]{24})\s*=\s*(.+?)\s*$")


def read_png_rgba(data: bytes) -> tuple[int, int, bytes]:
    """8-bit RGBA, non-interlaced PNG (what stb_image_write writes) to (width, height, pixels)."""
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG")
    pos, idat, width = 8, [], None
    while pos < len(data):
        length, kind = struct.unpack_from(">I4s", data, pos)
        body = data[pos + 8 : pos + 8 + length]
        if kind == b"IHDR":
            width, height, depth, color, _, _, interlace = struct.unpack(">IIBBBBB", body)
            if depth != 8 or color != 6 or interlace != 0:
                raise ValueError("only 8-bit RGBA, non-interlaced")
        elif kind == b"IDAT":
            idat.append(body)
        pos += 12 + length
    if width is None:
        raise ValueError("no IHDR")
    raw = zlib.decompress(b"".join(idat))
    stride = width * 4
    out = bytearray(stride * height)
    prev = bytearray(stride)
    for y in range(height):
        kind = raw[y * (stride + 1)]
        row = bytearray(raw[y * (stride + 1) + 1 : (y + 1) * (stride + 1)])
        if kind == 1:
            for i in range(4, stride):
                row[i] = (row[i] + row[i - 4]) & 0xFF
        elif kind == 2:
            for i in range(stride):
                row[i] = (row[i] + prev[i]) & 0xFF
        elif kind == 3:
            for i in range(stride):
                left = row[i - 4] if i >= 4 else 0
                row[i] = (row[i] + ((left + prev[i]) >> 1)) & 0xFF
        elif kind == 4:
            for i in range(stride):
                a = row[i - 4] if i >= 4 else 0
                b = prev[i]
                c = prev[i - 4] if i >= 4 else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                row[i] = (row[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 0xFF
        elif kind != 0:
            raise ValueError(f"unknown filter {kind}")
        out[y * stride : (y + 1) * stride] = row
        prev = row
    return width, height, bytes(out)


def pack_names(pack: Path) -> dict[str, Path]:
    """Every name the pack holds, with its picture: PNGs in the root, and [hashes] lines."""
    names = {p.stem: p for p in pack.glob("*.png")}
    ini = pack / "textures.ini"
    if ini.is_file():
        in_hashes = False
        for line in ini.read_text().splitlines():
            if line.startswith("["):
                in_hashes = line.lower().startswith("[hashes]")
            elif in_hashes and (m := NAME.match(line)):
                names.setdefault(m.group(1), pack / m.group(2))
    return names


def same_where_kept(extracted: bytes, dumped: bytes) -> tuple[bool, int]:
    """(equal on every texel the dump kept, texels compared)."""
    compared = 0
    for i in range(0, len(dumped), 4):
        texel = dumped[i : i + 4]
        if texel == b"\0\0\0\0":
            continue
        compared += 1
        if extracted[i : i + 4] != texel:
            return False, compared
    return True, compared


def compare(extracted: Path, dumped: Path, min_share: float, sample: int, seed: int = 1) -> tuple[bool, list[str]]:
    ours, theirs = pack_names(extracted), pack_names(dumped)
    both = sorted(set(ours) & set(theirs))
    share = len(both) / len(theirs) if theirs else 0.0
    report = [f"names: {len(both)} of the dump's {len(theirs)} ({share:.1%}) come out of the extraction too "
              f"(at least {min_share:.0%} needed); the extraction has {len(ours)}"]
    ok = bool(theirs) and share >= min_share
    picked = random.Random(seed).sample(both, min(sample, len(both)))
    bad, compared_texels, compared_pictures = [], 0, 0
    for name in picked:
        try:
            w1, h1, ours_px = read_png_rgba(ours[name].read_bytes())
            w2, h2, theirs_px = read_png_rgba(theirs[name].read_bytes())
        except (OSError, ValueError) as error:
            bad.append(f"{name}: {error}")
            continue
        if (w1, h1) != (w2, h2):
            bad.append(f"{name}: {w1}x{h1} extracted, {w2}x{h2} dumped")
            continue
        same, texels = same_where_kept(ours_px, theirs_px)
        compared_texels += texels
        compared_pictures += texels > 0
        if not same:
            bad.append(f"{name}: pixels differ ({ours[name]} vs {theirs[name]})")
    report.append(f"pixels: {len(picked) - len(bad)} of {len(picked)} sampled pictures equal on the texels the dump "
                  f"kept ({compared_texels} texels in {compared_pictures} pictures)")
    report += [f"  {line}" for line in bad[:20]]
    ok = ok and not bad and compared_pictures > 0
    return ok, report


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.texture_extract_compare", description=__doc__.split("\n\n")[0])
    parser.add_argument("extracted", type=Path)
    parser.add_argument("dumped", type=Path)
    parser.add_argument("--min-share", type=float, default=0.6)
    parser.add_argument("--sample", type=int, default=300)
    args = parser.parse_args(argv)
    ok, report = compare(args.extracted, args.dumped, args.min_share, args.sample)
    print("\n".join(report))
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
