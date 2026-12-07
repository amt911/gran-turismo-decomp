"""tools.equiv.tables: the jump tables of a function, read from the ELF's read-only data."""
import struct

from tools.equiv.tables import Rodata, function_tables
from tools.family_members import R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16

LOAD_BASE = 0x08804000
SHT_PROGBITS, SHT_NOBITS, SHT_PRX_RELOC = 1, 8, 0x700000A0
ALLOC, WRITE, EXEC = 2, 1, 4


def build_elf(sections: list[tuple[str, int, int, int, bytes]]) -> bytes:
    """A little-endian ELF32 with these sections: (name, type, flags, vaddr, content); no program headers."""
    names = b"\0.shstrtab\0" + b"".join(n.encode() + b"\0" for n, *_ in sections)
    body = bytearray(b"\0" * 52)
    body += names
    placed = []
    for _, _, _, _, content in sections:
        placed.append(len(body))
        body += content
    shoff = len(body)
    header = bytearray(52)
    header[:4] = b"\x7fELF"
    struct.pack_into("<I", header, 32, shoff)
    struct.pack_into("<HHH", header, 46, 40, len(sections) + 2, 1)
    entries = [struct.pack("<10I", *([0] * 10)), struct.pack("<10I", 1, 3, 0, 0, 52, len(names), 0, 0, 1, 0)]
    offset = len(b"\0.shstrtab\0")
    for (name, kind, flags, vaddr, content), at in zip(sections, placed):
        entries.append(struct.pack("<10I", offset, kind, flags, vaddr, at, len(content), 0, 0, 4, 0))
        offset += len(name) + 1
    return bytes(header[:52]) + bytes(body[52:]) + b"".join(entries)


def reloc(*pairs: tuple[int, int]) -> bytes:
    return b"".join(struct.pack("<II", vaddr, info) for vaddr, info in pairs)


TABLE_AT = 0x1000
# four words: three code pointers (relocated) and a float constant that is not
RODATA = struct.pack("<4I", 0x100, 0x120, 0x100, 0x3F800000)
ELF = build_elf([
    (".text", SHT_PROGBITS, ALLOC | EXEC, 0x28, b"\0" * 8),
    (".rodata", SHT_PROGBITS, ALLOC, TABLE_AT, RODATA),
    (".data", SHT_PROGBITS, ALLOC | WRITE, 0x2000, struct.pack("<2I", 0x100, 0x100)),
    (".bss", SHT_NOBITS, ALLOC | WRITE, 0x3000, b"\0" * 8),
    (".rel.text", SHT_PRX_RELOC, 0, 0, reloc()),
    (".rel.rodata", SHT_PRX_RELOC, 0, 0, reloc((TABLE_AT, R_MIPS_32), (TABLE_AT + 4, R_MIPS_32), (TABLE_AT + 8, R_MIPS_32))),
    (".rel.data", SHT_PRX_RELOC, 0, 0, reloc((0x2000, R_MIPS_32), (0x2004, R_MIPS_32))),
])


def test_a_table_is_the_run_of_relocated_words_in_read_only_data():
    rodata = Rodata.from_elf(ELF)
    assert rodata.table(TABLE_AT) == {TABLE_AT + LOAD_BASE: 0x100 + LOAD_BASE,
                                      TABLE_AT + 4 + LOAD_BASE: 0x120 + LOAD_BASE,
                                      TABLE_AT + 8 + LOAD_BASE: 0x100 + LOAD_BASE}  # the float word ends it


def test_a_table_from_the_middle_starts_at_that_word():
    assert list(Rodata.from_elf(ELF).table(TABLE_AT + 4)) == [TABLE_AT + 4 + LOAD_BASE, TABLE_AT + 8 + LOAD_BASE]


def test_writable_data_is_no_table():
    rodata = Rodata.from_elf(ELF)
    assert rodata.table(0x2000) == {} and rodata.code_pointer(0x2000) is None  # a pointer variable may change at run time


def test_an_unrelocated_word_is_no_code_pointer():
    assert Rodata.from_elf(ELF).code_pointer(TABLE_AT + 12) is None


def _lui(register: int, high: int) -> int:
    return (0x0F << 26) | (register << 16) | high


def _addiu(register: int, source: int, low: int) -> int:
    return (0x09 << 26) | (source << 21) | (register << 16) | (low & 0xFFFF)


def test_function_tables_follow_the_relocated_address_pairs_of_the_function():
    # lui v1, %hi(TABLE); addiu v1, v1, %lo(TABLE): the address the pair builds is the table's
    rodata = Rodata.from_elf(ELF)
    words = [_lui(3, 0), _addiu(3, 3, TABLE_AT)] + [0] * 14
    base = LOAD_BASE + 0x100 - 8  # the function whose range holds the pointed-at addresses 0x100 + LOAD_BASE (twice) and 0x120
    tables = function_tables(rodata, words, {0: R_MIPS_HI16, 1: R_MIPS_LO16}, base)
    assert set(tables.values()) == {0x100 + LOAD_BASE, 0x120 + LOAD_BASE}
    assert len(tables) == 3


def test_a_run_of_pointers_to_other_functions_is_no_jump_table():
    words = [_lui(3, 0), _addiu(3, 3, TABLE_AT), 0]
    assert function_tables(Rodata.from_elf(ELF), words, {0: R_MIPS_HI16, 1: R_MIPS_LO16}, 0x08900000) == {}


def test_an_unrelocated_pair_is_no_table():
    assert function_tables(Rodata.from_elf(ELF), [_lui(3, 0), _addiu(3, 3, TABLE_AT), 0], {}, 0x08900000) == {}


def test_a_pair_that_points_at_writable_data_finds_no_table():
    words = [_lui(3, 0), _addiu(3, 3, 0x2000), 0]
    assert function_tables(Rodata.from_elf(ELF), words, {0: R_MIPS_HI16, 1: R_MIPS_LO16}, 0x08900000) == {}


def test_a_run_is_cut_where_its_pointers_leave_the_function():
    # the words point at 0x100, 0x120, 0x100 (+ load base): the function holds only the first, so the run stops after it
    words = [_lui(3, 0), _addiu(3, 3, TABLE_AT), 0]
    base = LOAD_BASE + 0x100 - 8
    tables = function_tables(Rodata.from_elf(ELF), words, {0: R_MIPS_HI16, 1: R_MIPS_LO16}, base)
    assert tables == {TABLE_AT + LOAD_BASE: 0x100 + LOAD_BASE}
