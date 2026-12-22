"""tools.eh_frames: .eh_frame parser and CFI interpreter on hand-built byte blobs (no game bytes)."""

import struct

import pytest

from tools import eh_frames


def uleb(value: int) -> bytes:
    out = bytearray()
    while True:
        byte = value & 0x7F
        value >>= 7
        if value:
            out.append(byte | 0x80)
        else:
            out.append(byte)
            return bytes(out)


def sleb(value: int) -> bytes:
    out = bytearray()
    while True:
        byte = value & 0x7F
        value >>= 7
        if (value == 0 and not byte & 0x40) or (value == -1 and byte & 0x40):
            out.append(byte)
            return bytes(out)
        out.append(byte | 0x80)


def entry(cie_field: int, body: bytes) -> bytes:
    body += b"\0" * (-(len(body) + 8) % 4)  # pad so the whole entry is 4-aligned
    return struct.pack("<II", len(body) + 4, cie_field) + body


def cie(augmentation: bytes = b"zPLR", initial: bytes = b"\x0c\x1d\x00") -> bytes:
    """MIPS-like CIE: code align 1, data align -4, return address register 31."""
    data = b"\x01" + augmentation + b"\0" + uleb(1) + sleb(-4) + uleb(31)
    if augmentation.startswith(b"z"):
        extra = b""
        for letter in augmentation[1:]:
            if letter == ord("P"):
                extra += b"\x00" + struct.pack("<I", 0x12345678)  # absptr personality
            elif letter in (ord("L"), ord("R")):
                extra += b"\x00"
        data += uleb(len(extra)) + extra
    return entry(0, data + initial)


def fde(cie_offset: int, at: int, start: int, size: int, program: bytes, encoding_extra: bytes = b"\0\0\0\0") -> bytes:
    """An FDE placed at byte offset `at` of the section; absptr pc_begin, LSDA word as augmentation data."""
    body = struct.pack("<II", start, size) + uleb(len(encoding_extra)) + encoding_extra + program
    return entry(at + 4 - cie_offset, body)


ADVANCE4 = lambda n: b"\x04" + struct.pack("<I", n)  # noqa: E731
PROLOGUE = ADVANCE4(4) + b"\x0e\x10" + ADVANCE4(4) + b"\x9f\x04"  # sp -= 16 (CFA+16), ra at CFA-16


def section(*programs: tuple[int, int, bytes]) -> bytes:
    data = cie()
    for start, size, program in programs:
        data += fde(0, len(data), start, size, program)
    return data + b"\0\0\0\0"


def test_parse_reads_frame_size_and_saved_registers():
    program = (ADVANCE4(4) + b"\x0e\x30" + ADVANCE4(4) + b"\x9f\x01" + b"\x90\x02" + b"\x91\x03"
               + ADVANCE4(0x20) + b"\x0e\x00")
    fdes = eh_frames.parse_eh_frame(section((0x1000, 0x40, program)), 0x478430)
    assert len(fdes) == 1
    f = fdes[0]
    assert (f.start, f.size) == (0x1000, 0x40)
    assert f.frame_size == 0x30  # the largest CFA offset, not the 0 after the epilogue
    assert f.saved == {31: -4, 16: -8, 17: -12}  # data alignment -4 times the factored offset
    assert f.slots == {31: 0x2C, 16: 0x28, 17: 0x24}  # frame offset = size + saved offset
    assert not f.variable


def test_prologue_of_the_real_throw_helper_shape():
    fde_ = eh_frames.parse_eh_frame(section((0x356960, 0x34, PROLOGUE)), 0)[0]
    assert (fde_.frame_size, fde_.slots) == (16, {31: 0})


def test_restore_and_remember_state():
    program = (ADVANCE4(4) + b"\x0e\x20" + b"\x90\x01" + b"\x0a" + b"\xd0" + ADVANCE4(8) + b"\x0b")
    f = eh_frames.parse_eh_frame(section((0x1000, 0x40, program)), 0)[0]
    assert f.saved == {16: -4}  # restore dropped it, restore_state brought it back


def test_extended_offsets_and_args_size():
    program = (b"\x0e\x20" + b"\x05" + uleb(17) + uleb(2) + b"\x11" + uleb(18) + sleb(-3) + b"\x2e" + uleb(8))
    f = eh_frames.parse_eh_frame(section((0x1000, 0x40, program)), 0)[0]
    assert f.saved == {17: -8, 18: 12}


def test_frame_pointer_cfa_is_marked_variable():
    f = eh_frames.parse_eh_frame(section((0x1000, 0x40, b"\x0d\x1e")), 0)[0]
    assert f.variable


def test_pointer_encodings():
    data = cie(b"zR", b"\x0c\x1d\x00")
    # patch the R encoding byte to pcrel|sdata4 (0x1B): it is the last byte of the augmentation data
    marker = data.index(b"zR") + 2 + 1 + 1 + 1 + 1 + 1  # after "zR\0", code, data, ra, auglen
    data = data[:marker] + b"\x1b" + data[marker + 1:]
    at = len(data)
    pc_field = at + 8
    body = struct.pack("<i", 0x2000 - pc_field) + struct.pack("<I", 0x10) + uleb(0)
    data += entry(at + 4, body) + b"\0\0\0\0"
    assert eh_frames.parse_eh_frame(data, 0)[0].start == 0x2000


def test_unknown_opcode_and_truncated_entry_raise():
    with pytest.raises(ValueError, match="opcode"):
        eh_frames.parse_eh_frame(section((0x1000, 0x40, b"\x3f")), 0)
    with pytest.raises(ValueError):
        eh_frames.parse_eh_frame(cie()[:-2], 0)


def test_missing_section_is_an_error():
    with pytest.raises(ValueError, match="eh_frame"):
        eh_frames.eh_frame_of(b"\x7fELF" + b"\0" * 60)


@pytest.mark.needs_dump
def test_real_dump_has_774_fdes_and_the_throw_helper():
    from pathlib import Path
    elf = Path("extracted/EBOOT.elf")
    if not elf.exists():
        pytest.skip("no dump")
    fdes = eh_frames.fdes_of_elf(elf.read_bytes())
    assert len(fdes) == 774
    helper = {f.start: f for f in fdes}[0x356960]
    assert helper.frame_size == 16


def test_rows_tsv_holds_runtime_addresses_and_frame_offsets():
    fdes = eh_frames.parse_eh_frame(section((0x356960, 0x34, PROLOGUE)), 0)
    assert eh_frames.rows_tsv(fdes) == "0x08B5A960\t52\t16\t0\t31:0\n"


def test_write_rows_creates_the_file_from_the_elf(tmp_path, monkeypatch):
    monkeypatch.setattr(eh_frames, "fdes_of_elf", lambda data: eh_frames.parse_eh_frame(section((0x356960, 0x34, PROLOGUE)), 0))
    elf = tmp_path / "EBOOT.elf"
    elf.write_bytes(b"elf")
    out = tmp_path / "analysis" / "eh_rows.tsv"
    assert eh_frames.write_rows(elf, out) == 1
    assert out.read_text().startswith("0x08B5A960\t")
