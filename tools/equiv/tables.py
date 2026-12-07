"""Jump tables of the original: the read-only words a `jr` through a loaded register can jump to.

A switch compiles to `lw $reg, %lo(table)($index_scaled); jr $reg` with the table in a read-only section (`.rodata`)
whose entries are relocated code addresses. The words are constants of the ELF, so the extracted original reads them
from here instead of from the harness's symbolic RAM (tools.equiv.extract._table_jump). Candidate tables are the
addresses the function's own relocated `lui`/`addiu`/load pairs build (as tools.disasm resolves them); each extends
over the consecutive words that are R_MIPS_32 relocations (code pointers), and ends at the first word that is not.
"""
from __future__ import annotations

import struct
from collections.abc import Mapping, Sequence
from dataclasses import dataclass

import rabbitizer

from tools.family_members import R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16, _sections, parse_relocations
from tools.progress import LOAD_BASE

SHT_PRX_RELOC = 0x700000A0
SHF_WRITE, SHF_ALLOC, SHF_EXEC = 1, 2, 4
MAX_ENTRIES = 4096


@dataclass
class Rodata:
    """The read-only, non-code sections of the ELF and the relocations that apply to them."""
    sections: list[tuple[int, int, int]]  # (vaddr, size, file offset)
    relocs: dict[int, int]                # vaddr -> r_info, every `.rel.*` section but `.text`'s
    segments: list[int]
    image: bytes

    @classmethod
    def from_elf(cls, elf: bytes) -> Rodata:
        sections = []
        relocs: dict[int, int] = {}
        for name, s in _sections(elf):
            if s[1] == SHT_PRX_RELOC and name != b".rel.text":
                relocs.update(parse_relocations(elf[s[4]:s[4] + s[5]]))
            elif s[2] & SHF_ALLOC and not s[2] & (SHF_WRITE | SHF_EXEC) and s[1] != 8 and s[3] and s[5]:
                sections.append((s[3], s[5], s[4]))
        phoff, = struct.unpack_from("<I", elf, 28)
        phentsize, phnum = struct.unpack_from("<HH", elf, 42)
        segments = [struct.unpack_from("<I", elf, phoff + i * phentsize + 8)[0] for i in range(phnum)]
        return cls(sections, relocs, segments, elf)

    def code_pointer(self, vaddr: int) -> int | None:
        """The runtime address the read-only word at ELF `vaddr` holds, when it is a relocated pointer; else None."""
        info = self.relocs.get(vaddr)
        if info is None or info & 0xFF != R_MIPS_32:
            return None
        for start, size, offset in self.sections:
            if start <= vaddr and vaddr + 4 <= start + size:
                word, = struct.unpack_from("<I", self.image, offset + vaddr - start)
                segment = (info >> 16) & 0xFF
                base = self.segments[segment] if segment < len(self.segments) else 0
                return (word + base + LOAD_BASE) & 0xFFFFFFFF
        return None

    def table(self, vaddr: int) -> dict[int, int]:
        """{runtime address of a word: the runtime address it points at} for the run of pointers starting at `vaddr`."""
        words: dict[int, int] = {}
        for n in range(MAX_ENTRIES):
            target = self.code_pointer(vaddr + 4 * n)
            if target is None:
                break
            words[vaddr + 4 * n + LOAD_BASE] = target
        return words


def function_tables(rodata: Rodata, words: Sequence[int], relocs: Mapping[int, int], address: int) -> dict[int, int]:
    """Every jump table the function's relocated address pairs point at (runtime address -> pointed-at address): the
    run of code pointers that point inside the function (past its entry), cut at the first one that does not (the run
    goes on into the next table's data). Tables whose targets lie elsewhere (a vtable a constructor stores) are no
    switch of this function."""
    high: dict[int, int] = {}
    tables: dict[int, int] = {}
    for index, word in enumerate(words):
        info = relocs.get(index, 0)
        kind = info & 0xFF
        segment = (info >> 16) & 0xFF
        base = rodata.segments[segment] if segment < len(rodata.segments) else 0
        instruction = rabbitizer.Instruction(word, vram=address + 4 * index, category=rabbitizer.InstrCategory.R4000ALLEGREX)
        if kind == R_MIPS_HI16:
            high[(word >> 16) & 31] = ((word & 0xFFFF) << 16) + base
        elif kind == R_MIPS_LO16 and instruction.readsRs() and instruction.rs.value in high:
            low = word & 0xFFFF
            low -= 0x10000 if low >= 0x8000 else 0
            run = {}
            for word_address, target in rodata.table((high[instruction.rs.value] + low) & 0xFFFFFFFF).items():
                if not address < target < address + 4 * len(words):
                    break  # a switch's cases are labels of its function: what follows is another table's data
                run[word_address] = target
            tables.update(run)
    return tables
