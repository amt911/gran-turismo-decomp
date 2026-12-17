"""tools.gtvol: reads GT.VOL, the game's encrypted volume, with a volume built here under a made-up key table."""

import random
import struct
import zlib

import pytest

from tools import gtvol

SBOX = bytes(random.Random(7).sample(range(256), 256))  # a made-up table: the game's lives in the user's EBOOT
ENCRYPT = bytes(sorted(range(256), key=lambda i: SBOX[i]))  # SBOX[ENCRYPT[b]] == b


def varint(value):
    """The volume's variable-length integer (bijective base 128, most significant group first)."""
    groups = [value & 0x7F]
    value >>= 7
    while value:
        value -= 1
        groups.append(0x80 | (value & 0x7F))
        value >>= 7
    return bytes(reversed(groups))


def page(entries, index=False):
    """One table-of-contents page: 12-bit header (index flag, count), 12-bit offsets of entries 1..n-1, entries."""
    n = len(entries)
    if n == 0:
        return bytes(2)  # an empty folder: the header alone
    fields = [(n << 1) | int(index)]
    offset = (12 * n + 7) >> 3
    for entry in entries[:-1]:
        offset += len(entry)
        fields.append(offset)
    bits = 0
    for i, field in enumerate(fields):
        bits |= field << (12 * i)
    head = bits.to_bytes((12 * n + 7) >> 3, "little")
    return head + b"".join(entries)


def file_entry(name, offset, stored, size, compressed):
    out = bytes([int(compressed) << 1]) + varint(len(name)) + name.encode() + varint(offset // 0x40)
    if compressed:
        out += varint(stored)
    return out + varint(size)


def dir_entry(name, page_index):
    return bytes([1 | ((page_index >> 8) << 2)]) + varint(len(name)) + name.encode() + bytes([page_index & 0xFF])


def index_entry(key, page_index):
    return bytes([page_index >> 8]) + varint(len(key)) + key.encode() + bytes([page_index & 0xFF])


def build(tmp_path, files, root_index=False):
    """A volume holding `files` ({path: (content, compressed)}): root page, one sub-folder `sub`, and with
    `root_index` a root index page over two leaf pages, the way large folders are split."""
    data = bytearray()
    placed = {}
    for path, (content, compressed) in files.items():
        while len(data) % 0x40:
            data.append(0)
        if compressed:
            stored = struct.pack(">I", 0xC5EEF7FF) + struct.pack("<i", -len(content))
            packer = zlib.compressobj(9, zlib.DEFLATED, -15)
            stored += packer.compress(content) + packer.flush()
        else:
            stored = content
        placed[path] = (len(data), len(stored), len(content), compressed)
        data += stored

    def entries_for(names):
        return [file_entry(n.split("/")[-1], *placed[n]) for n in names]

    top = sorted(p for p in files if "/" not in p)
    sub = sorted(p for p in files if p.startswith("sub/"))
    pages = []
    if root_index:
        half = len(top) // 2
        pages.append(None)  # root index, filled below
        pages.append(page(entries_for(top[:half]) + [dir_entry("sub", 3)]))
        pages.append(page(entries_for(top[half:])))
        pages[0] = page([index_entry(top[half - 1], 1), index_entry(top[-1], 2)], index=True)
    else:
        pages.append(page(entries_for(top) + [dir_entry("sub", 3)]))
        pages.append(page([]))
        pages.append(page([]))
    pages.append(page(entries_for(sub)))

    toc = bytearray(struct.pack(f"<{len(pages) + 1}H", *([0] * (len(pages) + 1))))
    starts = []
    for p in pages:
        while len(toc) % 0x40:
            toc.append(0)
        starts.append(len(toc) // 0x40)
        toc += p
    starts.append((len(toc) + 0x3F) // 0x40)
    toc[: 2 * len(starts)] = struct.pack(f"<{len(starts)}H", *starts)
    toc_blocks = (len(toc) + 0x7FF) // 0x800

    header = bytearray(0x800)
    struct.pack_into("<I", header, 0, gtvol.VOLUME_MAGIC)
    fields = struct.pack("<IQiiiii", 0xDEADBEEF, 0, 0, toc_blocks, len(pages), len(toc), 1)
    header[4 : 4 + len(fields)] = bytes(ENCRYPT[b] for b in fields)
    volume = header + bytes(ENCRYPT[b] for b in toc) + bytes(toc_blocks * 0x800 - len(toc))
    data_start = len(volume)
    volume += bytes(b ^ SBOX[(data_start + i) & 0xFF] for i, b in enumerate(data))
    path = tmp_path / "GT.VOL"
    path.write_bytes(volume)
    return path


FILES = {
    "a.img": (b"alpha" * 40, True),
    "b.bin": (b"plain bytes", False),
    "c.dat": (bytes(range(256)) * 3, True),
    "d.txt": (b"x", False),
    "sub/e.img": (b"in a folder" * 9, True),
}


@pytest.mark.parametrize("root_index", [False, True])
def test_lists_and_reads_every_file(tmp_path, root_index):
    volume = gtvol.Volume(build(tmp_path, FILES, root_index), SBOX)
    entries = {e.path: e for e in volume.entries()}
    assert sorted(entries) == sorted(FILES)
    for path, (content, compressed) in FILES.items():
        assert entries[path].size == len(content)
        assert entries[path].compressed == compressed
        assert volume.read(entries[path]) == content


def test_varint_is_bijective_base_128():
    for value in (0, 1, 127, 128, 156, 294, 16511, 16512, 2**21 + 5):
        assert gtvol.read_varint(varint(value) + b"\xff", 0) == (value, len(varint(value)))
    assert gtvol.read_varint(bytes([0x80, 0x1C]), 0) == (156, 2)  # a GT.VOL offset: 0x80 0x1C is 156, not 28


def test_rejects_a_file_that_is_not_a_volume(tmp_path):
    path = tmp_path / "x.vol"
    path.write_bytes(b"\0" * 0x1000)
    with pytest.raises(gtvol.VolumeError, match="not a GT volume"):
        gtvol.Volume(path, SBOX)


def test_rejects_a_damaged_compressed_file(tmp_path):
    path = build(tmp_path, {"a.img": (b"alpha" * 40, True)})
    volume = gtvol.Volume(path, SBOX)
    (entry,) = volume.entries()
    raw = bytearray(path.read_bytes())
    start = volume.data_offset + entry.offset
    raw[start] ^= 0xFF  # breaks the compression header
    path.write_bytes(raw)
    with pytest.raises(gtvol.VolumeError, match="a.img"):
        gtvol.Volume(path, SBOX).read(entry)


def test_sbox_comes_from_the_eboot_at_its_address():
    elf = bytearray(0x600)
    struct.pack_into("<I", elf, 0x20, 0x400)  # e_shoff
    struct.pack_into("<HHH", elf, 0x2E, 0x28, 2, 0)  # e_shentsize, e_shnum, e_shstrndx
    # section 1: .rodata at vaddr 0x48EB00, file offset 0x40, 0x1C0 bytes long (holds 0x48EBC0 + 256)
    struct.pack_into("<IIIIII", elf, 0x428, 0, 1, 2, 0x48EB00, 0x40, 0x1C0)
    elf[0x40 + 0xC0 : 0x40 + 0xC0 + 256] = SBOX
    assert gtvol.sbox_from_elf(bytes(elf)) == SBOX
    elf[0x40 + 0xC0] ^= 1  # no longer a permutation
    with pytest.raises(gtvol.VolumeError, match="table"):
        gtvol.sbox_from_elf(bytes(elf))


def test_extract_writes_the_files_and_skips_excluded_prefixes(tmp_path):
    vol = build(tmp_path, FILES)
    out = tmp_path / "out"
    assert gtvol.extract(gtvol.Volume(vol, SBOX), out, exclude=("sub/",)) == 4
    assert (out / "a.img").read_bytes() == FILES["a.img"][0]
    assert not (out / "sub").exists()
    assert gtvol.extract(gtvol.Volume(vol, SBOX), out) == 5  # a second run fills in what is missing
    assert (out / "sub" / "e.img").read_bytes() == FILES["sub/e.img"][0]


def test_main_lists_and_extracts(tmp_path, monkeypatch, capsys):
    vol = build(tmp_path, FILES)
    monkeypatch.setattr(gtvol, "sbox_from_elf", lambda data: SBOX)
    elf = tmp_path / "EBOOT.elf"
    elf.write_bytes(b"elf")
    assert gtvol.main(["list", "--vol", str(vol), "--elf", str(elf)]) == 0
    listed = capsys.readouterr().out
    assert "sub/e.img" in listed and "a.img" in listed
    out = tmp_path / "files"
    assert gtvol.main(["extract", "--vol", str(vol), "--elf", str(elf), "--out", str(out), "--exclude", "sub/"]) == 0
    assert sorted(p.name for p in out.iterdir()) == ["a.img", "b.bin", "c.dat", "d.txt"]
    assert gtvol.main(["list", "--vol", str(tmp_path / "missing.vol"), "--elf", str(elf)]) == 2
