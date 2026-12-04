"""tools.import_stubs: no decompiled function may be registered over a Sony import stub (.sceStub.text)."""
import struct
from pathlib import Path

import pytest

from tools.import_stubs import main, stub_range, stub_registrations

REPO = Path(__file__).resolve().parents[2]
ELF = REPO / "extracted" / "EBOOT.elf"


def _elf_with_sections(sections: list[tuple[str, int, int]]) -> bytes:
    """A little-endian ELF32 holding only section headers: (name, sh_addr, sh_size) after the null section."""
    names = b"\0.shstrtab\0" + b"".join(n.encode() + b"\0" for n, _, _ in sections)
    strtab_offset = 52
    shoff = strtab_offset + len(names)
    header = bytearray(52)
    header[:4] = b"\x7fELF"
    struct.pack_into("<I", header, 32, shoff)
    struct.pack_into("<HHH", header, 46, 40, len(sections) + 2, 1)
    entries = [struct.pack("<10I", *([0] * 10)),
               struct.pack("<10I", 1, 3, 0, 0, strtab_offset, len(names), 0, 0, 1, 0)]
    name_offset = len(b"\0.shstrtab\0")
    for name, addr, size in sections:
        entries.append(struct.pack("<10I", name_offset, 1, 6, addr, 0, size, 0, 0, 4, 0))
        name_offset += len(name) + 1
    return bytes(header) + names + b"".join(entries)


def _registration(address: int) -> str:
    return f"NEW1(0x{address:08X}u, func_{address:08X}, Word);\n"


def test_stub_range_is_the_runtime_span_of_scestub_text():
    elf = _elf_with_sections([(".text", 0x28, 0x100), (".sceStub.text", 0x4767F8, 0xA48)])
    assert stub_range(elf) == (0x08C7A7F8, 0x08C7B240)


def test_stub_range_refuses_an_elf_without_stubs():
    with pytest.raises(ValueError, match="sceStub"):
        stub_range(_elf_with_sections([(".text", 0x28, 0x100)]))


def test_stub_registrations_lists_only_addresses_inside_the_stubs(tmp_path: Path):
    (tmp_path / "game").mkdir()
    (tmp_path / "game" / "a.cpp").write_text(_registration(0x08C7A7F0) + _registration(0x08C7A7F8))
    (tmp_path / "game" / "b.cpp").write_text(_registration(0x08C7B238) + _registration(0x08C7B240))
    found = stub_registrations(tmp_path, 0x08C7A7F8, 0x08C7B240)
    assert found == [(tmp_path / "game" / "a.cpp", 0x08C7A7F8), (tmp_path / "game" / "b.cpp", 0x08C7B238)]


def test_main_fails_and_names_each_stub_registration(tmp_path: Path, capsys):
    elf = tmp_path / "EBOOT.elf"
    elf.write_bytes(_elf_with_sections([(".sceStub.text", 0x4767F8, 0xA48)]))
    src = tmp_path / "src"
    src.mkdir()
    (src / "x.cpp").write_text(_registration(0x08C7ACB8))
    assert main(["--elf", str(elf), "--src", str(src)]) == 1
    out = capsys.readouterr().out
    assert "x.cpp" in out and "0x08C7ACB8" in out


def test_main_passes_a_tree_without_stub_registrations(tmp_path: Path):
    elf = tmp_path / "EBOOT.elf"
    elf.write_bytes(_elf_with_sections([(".sceStub.text", 0x4767F8, 0xA48)]))
    src = tmp_path / "src"
    src.mkdir()
    (src / "x.cpp").write_text(_registration(0x08C7A470))
    assert main(["--elf", str(elf), "--src", str(src)]) == 0


@pytest.mark.skipif(not ELF.exists(), reason="needs extracted/EBOOT.elf (tools.extract)")
def test_no_source_registers_a_function_over_an_import_stub():
    start, end = stub_range(ELF.read_bytes())
    assert (start, end) == (0x08C7A7F8, 0x08C7B240)
    assert stub_registrations(REPO / "src", start, end) == []
