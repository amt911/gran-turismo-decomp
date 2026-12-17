"""tools.texture_extract_compare: extracted textures against the in-game dump, by name and by pixels."""

import struct
import zlib

import pytest

from tools import texture_extract_compare as tec


def paeth(a, b, c):
    p = a + b - c
    pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
    return a if pa <= pb and pa <= pc else b if pb <= pc else c


def png(width, height, pixels, filters=(0, 1, 2, 3, 4)):
    """An RGBA PNG whose rows use the given filter types in turn, so the reader's unfiltering is exercised."""
    stride = width * 4
    raw, prev = bytearray(), bytes(stride)
    for y in range(height):
        row = pixels[y * stride : (y + 1) * stride]
        kind = filters[y % len(filters)]
        out = bytearray()
        for i in range(stride):
            a = row[i - 4] if i >= 4 else 0
            b = prev[i]
            c = prev[i - 4] if i >= 4 else 0
            predictor = [0, a, b, (a + b) >> 1, paeth(a, b, c)][kind]
            out.append((row[i] - predictor) & 0xFF)
        raw += bytes([kind]) + out
        prev = row

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))

    header = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(bytes(raw))) + chunk(b"IEND", b"")


def picture(seed, width=4, height=5):
    return bytes((seed * 37 + i * 11) & 0xFF for i in range(width * height * 4))


N = [f"00000000{i:08x}0000abcd" for i in range(5)]


def make_pack(root, root_pngs=(), aliased=()):
    """root_pngs: [(name, pixels)] as root PNGs; aliased: [(name, folder, pixels)] as files under [hashes]."""
    root.mkdir()
    lines = ["[options]", "version = 1", "", "[hashes]"]
    for name, pixels in root_pngs:
        (root / f"{name}.png").write_bytes(png(4, 5, pixels))
    for name, folder, pixels in aliased:
        (root / folder).mkdir(parents=True, exist_ok=True)
        (root / folder / f"{name}.png").write_bytes(png(4, 5, pixels))
        lines.append(f"{name} = {folder}/{name}.png")
    lines += ["", "[hashranges]", ""]
    (root / "textures.ini").write_text("\n".join(lines))
    return root


def test_png_reader_undoes_every_filter():
    pixels = picture(3, 6, 7)
    assert tec.read_png_rgba(png(6, 7, pixels)) == (6, 7, pixels)
    with pytest.raises(ValueError):
        tec.read_png_rgba(b"not a png")


def test_png_reader_refuses_other_kinds():
    data = bytearray(png(4, 5, picture(1)))
    data[8 + 8 + 9] = 2  # IHDR colour type RGB
    with pytest.raises(ValueError, match="RGBA"):
        tec.read_png_rgba(bytes(data))


def test_passes_when_names_and_kept_texels_match(tmp_path):
    dumped_pixels = bytearray(picture(1))
    dumped_pixels[0:4] = b"\0\0\0\0"  # a texel the dump left transparent: not compared
    ours = make_pack(tmp_path / "ours", aliased=[(n, "car/hq/1", picture(i)) for i, n in enumerate(N)])
    theirs = make_pack(tmp_path / "theirs", root_pngs=[(N[1], bytes(dumped_pixels)), (N[2], picture(2))])
    ok, report = tec.compare(ours, theirs, min_share=0.6, sample=10)
    assert ok, report
    assert "2 of the dump's 2" in report[0]


def test_fails_when_too_few_names_match(tmp_path):
    ours = make_pack(tmp_path / "ours", aliased=[(N[0], "a", picture(0))])
    theirs = make_pack(tmp_path / "theirs", root_pngs=[(N[0], picture(0)), (N[3], picture(3)), (N[4], picture(4))])
    ok, report = tec.compare(ours, theirs, min_share=0.6, sample=10)
    assert not ok and "1 of the dump's 3" in report[0]


def test_fails_when_a_kept_texel_differs(tmp_path):
    changed = bytearray(picture(1))
    changed[9] ^= 0x40
    ours = make_pack(tmp_path / "ours", aliased=[(N[1], "a", bytes(changed))])
    theirs = make_pack(tmp_path / "theirs", root_pngs=[(N[1], picture(1))])
    ok, report = tec.compare(ours, theirs, min_share=0.5, sample=10)
    assert not ok and any("pixels differ" in line for line in report)


def test_fails_on_a_size_mismatch_or_an_unreadable_picture(tmp_path):
    ours = make_pack(tmp_path / "ours", aliased=[(N[1], "a", picture(1)), (N[2], "a", picture(2))])
    theirs = make_pack(tmp_path / "theirs", root_pngs=[(N[1], picture(1))])
    (theirs / f"{N[1]}.png").write_bytes(png(2, 10, picture(1)))
    (ours / "a" / f"{N[2]}.png").write_bytes(b"junk")
    (theirs / f"{N[2]}.png").write_bytes(png(4, 5, picture(2)))
    ok, report = tec.compare(ours, theirs, min_share=0.5, sample=10)
    assert not ok
    assert any("4x5 extracted, 2x10 dumped" in line for line in report)
    assert any("not a PNG" in line for line in report)


def test_main_prints_the_verdict(tmp_path, capsys):
    ours = make_pack(tmp_path / "ours", aliased=[(N[1], "a", picture(1))])
    theirs = make_pack(tmp_path / "theirs", root_pngs=[(N[1], picture(1))])
    assert tec.main([str(ours), str(theirs)]) == 0
    assert capsys.readouterr().out.strip().endswith("PASS")
    empty = make_pack(tmp_path / "empty")
    assert tec.main([str(ours), str(empty)]) == 1
