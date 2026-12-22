"""Parse `.eh_frame` of the user's ELF and run its call-frame instructions (CFI).

Stage 0 of `docs/superpowers/specs/2026-12-21-synth-exceptions-design.md`. The guest unwinder (libgcc, recompiled) finds a
frame's size and the slots where its registers were saved from these tables; a decompiled body must lay its frame out the
same way (`tools.eh_audit` checks it). Reads only; nothing from the ELF is stored.

    fdes = fdes_of_elf(open("extracted/EBOOT.elf", "rb").read())
    fdes[0].start, fdes[0].frame_size, fdes[0].slots     # ELF vaddr, bytes, {register: offset from the frame's sp}
"""

from __future__ import annotations

import struct
from dataclasses import dataclass, field
from pathlib import Path

from tools.progress import LOAD_BASE

SP = 29  # MIPS $sp: the CFA register of every fixed-size frame
DW_EH_PE_OMIT = 0xFF


@dataclass(frozen=True)
class Fde:
    """One function's unwind info. `saved` maps a register to its offset from the CFA (negative)."""
    start: int
    size: int
    frame_size: int  # the largest CFA offset the CFI reaches (the epilogue's drop back to 0 does not count)
    saved: dict[int, int] = field(default_factory=dict)
    variable: bool = False  # the CFA is not sp-based (alloca / frame pointer): sizes and slots are not fixed

    @property
    def slots(self) -> dict[int, int]:
        """Register -> offset from the sp the body sets up (CFA = sp + frame_size), the offsets `GuestFrame::at` takes."""
        return {reg: self.frame_size + offset for reg, offset in self.saved.items()}


class _Reader:
    def __init__(self, data: bytes, pos: int = 0) -> None:
        self.data, self.pos = data, pos

    def take(self, fmt: str):
        size = struct.calcsize(fmt)
        if self.pos + size > len(self.data):
            raise ValueError("truncated .eh_frame")
        value, = struct.unpack_from(fmt, self.data, self.pos)
        self.pos += size
        return value

    def uleb(self) -> int:
        result = shift = 0
        while True:
            byte = self.take("<B")
            result |= (byte & 0x7F) << shift
            shift += 7
            if not byte & 0x80:
                return result

    def sleb(self) -> int:
        result = shift = 0
        while True:
            byte = self.take("<B")
            result |= (byte & 0x7F) << shift
            shift += 7
            if not byte & 0x80:
                return result - (1 << shift) if byte & 0x40 else result


@dataclass
class _Cie:
    code_align: int
    data_align: int
    ra_register: int
    fde_encoding: int
    has_augmentation_data: bool
    initial: bytes


def _pointer(reader: _Reader, encoding: int, section_vaddr: int) -> int:
    """A pointer of the given DW_EH_PE encoding (4-byte forms: the target is 32-bit)."""
    if encoding == DW_EH_PE_OMIT:
        return 0
    field_vaddr = section_vaddr + reader.pos
    fmt = {0x00: "<I", 0x03: "<I", 0x0B: "<i", 0x02: "<H", 0x0A: "<h"}.get(encoding & 0x0F)
    if fmt is None:
        raise ValueError(f"unsupported pointer encoding 0x{encoding:02X}")
    value = reader.take(fmt)
    if encoding & 0x70 == 0x10:
        value += field_vaddr
    elif encoding & 0x70:
        raise ValueError(f"unsupported pointer encoding 0x{encoding:02X}")
    return value & 0xFFFFFFFF


def _parse_cie(data: bytes, start: int, end: int, section_vaddr: int) -> _Cie:
    reader = _Reader(data, start)
    version = reader.take("<B")
    if version not in (1, 3):
        raise ValueError(f"CIE version {version}")
    augmentation = bytearray()
    while (byte := reader.take("<B")):
        augmentation.append(byte)
    code_align, data_align = reader.uleb(), reader.sleb()
    ra_register = reader.take("<B") if version == 1 else reader.uleb()
    encoding, has_data = 0x00, bool(augmentation.startswith(b"z"))
    if has_data:
        length = reader.uleb()
        after = reader.pos + length
        for letter in bytes(augmentation[1:]):
            if letter == ord("R"):
                encoding = reader.take("<B")
            elif letter == ord("L"):
                reader.take("<B")
            elif letter == ord("P"):
                _pointer(reader, reader.take("<B"), section_vaddr)
            elif letter != ord("S"):
                raise ValueError(f"augmentation letter {chr(letter)!r}")
        reader.pos = after
    return _Cie(code_align, data_align, ra_register, encoding, has_data, data[reader.pos:end])


def _run_cfi(program: bytes, cie: _Cie, state: dict) -> None:
    """Execute `program`; `state` keeps cfa_reg, cfa_offset, max_offset, saved, variable and the remembered stack."""
    reader = _Reader(program)

    def set_offset(reg: int, factored: int) -> None:
        state["saved"][reg] = factored * cie.data_align

    def set_cfa(reg: int | None, offset: int | None) -> None:
        if reg is not None:
            state["cfa_reg"] = reg
        if offset is not None:
            state["cfa_offset"] = offset
            if state["cfa_reg"] == SP:
                state["max_offset"] = max(state["max_offset"], offset)
        if state["cfa_reg"] != SP:
            state["variable"] = True

    while reader.pos < len(program):
        op = reader.take("<B")
        high, low = op & 0xC0, op & 0x3F
        if high == 0x40:  # advance_loc: the rows are not needed, only what gets saved
            continue
        if high == 0x80:
            set_offset(low, reader.uleb())
        elif high == 0xC0:  # restore: the unwinder already read the slot at the call sites before the epilogue
            continue
        elif op in (0x00, 0x2E):
            if op:
                reader.uleb()
        elif op == 0x01:
            reader.take("<I")
        elif op == 0x02:
            reader.take("<B")
        elif op == 0x03:
            reader.take("<H")
        elif op == 0x04:
            reader.take("<I")
        elif op == 0x05:
            reg = reader.uleb()
            set_offset(reg, reader.uleb())
        elif op in (0x06, 0x07, 0x08):
            reader.uleb()
        elif op == 0x09:
            reader.uleb(), reader.uleb()
        elif op == 0x0A:
            state["stack"].append((state["cfa_reg"], state["cfa_offset"]))
        elif op == 0x0B:
            if state["stack"]:
                state["cfa_reg"], state["cfa_offset"] = state["stack"].pop()
        elif op == 0x0C:
            reg = reader.uleb()
            set_cfa(reg, reader.uleb())
        elif op == 0x0D:
            set_cfa(reader.uleb(), None)
        elif op == 0x0E:
            set_cfa(None, reader.uleb())
        elif op == 0x0F:
            state["variable"] = True
            reader.pos += reader.uleb()
        elif op == 0x10:
            reader.uleb()
            reader.pos += reader.uleb()
        elif op == 0x11:
            reg = reader.uleb()
            set_offset(reg, reader.sleb())
        elif op == 0x12:
            reg = reader.uleb()
            set_cfa(reg, reader.sleb() * cie.data_align)
        elif op == 0x13:
            set_cfa(None, reader.sleb() * cie.data_align)
        elif op in (0x14, 0x15):
            reader.uleb()
            reader.uleb() if op == 0x14 else reader.sleb()
        elif op == 0x2F:
            reg = reader.uleb()
            set_offset(reg, -reader.uleb())
        else:
            raise ValueError(f"unknown CFA opcode 0x{op:02X}")


def parse_eh_frame(data: bytes, section_vaddr: int) -> list[Fde]:
    """Every FDE of an `.eh_frame` section (`section_vaddr` is needed for pc-relative pointers)."""
    cies: dict[int, _Cie] = {}
    fdes: list[Fde] = []
    pos = 0
    while pos + 4 <= len(data):
        length, = struct.unpack_from("<I", data, pos)
        if length == 0:
            break
        if length == 0xFFFFFFFF:
            raise ValueError("64-bit .eh_frame entry")
        end = pos + 4 + length
        if end > len(data):
            raise ValueError("truncated .eh_frame")
        id_pos = pos + 4
        cie_field, = struct.unpack_from("<I", data, id_pos)
        if cie_field == 0:
            cies[pos] = _parse_cie(data, id_pos + 4, end, section_vaddr)
        else:
            cie_at = id_pos - cie_field
            if cie_at not in cies:
                cies[cie_at] = _parse_cie_at(data, cie_at, section_vaddr)
            cie = cies[cie_at]
            reader = _Reader(data, id_pos + 4)
            start = _pointer(reader, cie.fde_encoding, section_vaddr)
            size = _pointer(reader, cie.fde_encoding & 0x0F, section_vaddr)
            if cie.has_augmentation_data:
                reader.pos += reader.uleb()
            state = {"cfa_reg": SP, "cfa_offset": 0, "max_offset": 0, "saved": {}, "variable": False, "stack": []}
            _run_cfi(cie.initial, cie, state)
            _run_cfi(data[reader.pos:end], cie, state)
            fdes.append(Fde(start, size, state["max_offset"], dict(state["saved"]), state["variable"]))
        pos = end
    return fdes


def _parse_cie_at(data: bytes, at: int, section_vaddr: int) -> _Cie:
    length, cie_id = struct.unpack_from("<II", data, at)
    if cie_id != 0:
        raise ValueError("FDE does not point at a CIE")
    return _parse_cie(data, at + 8, at + 4 + length, section_vaddr)


def rows_tsv(fdes: list[Fde], load_base: int = LOAD_BASE) -> str:
    """The table the host's unwind check reads (host/unwind_input.cpp): runtime start, size, frame size, variable CFA,
    and `register:offset from the frame's sp` for each saved slot."""
    return "".join(f"0x{f.start + load_base:08X}\t{f.size}\t{f.frame_size}\t{int(f.variable)}\t"
                   + ",".join(f"{reg}:{offset}" for reg, offset in sorted(f.slots.items())) + "\n" for f in fdes)


def write_rows(elf: Path, out: Path) -> int:
    """Write `rows_tsv` of the ELF's FDEs to `out`; returns how many."""
    fdes = fdes_of_elf(elf.read_bytes())
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(rows_tsv(fdes))
    return len(fdes)


def eh_frame_of(elf: bytes) -> tuple[bytes, int]:
    """(`.eh_frame` bytes, its ELF vaddr)."""
    from tools.family_members import _sections
    try:
        for name, s in _sections(elf):
            if name == b".eh_frame":
                return elf[s[4]:s[4] + s[5]], s[3]
    except (struct.error, IndexError, ValueError):
        pass
    raise ValueError("no .eh_frame section")


def fdes_of_elf(elf: bytes) -> list[Fde]:
    data, vaddr = eh_frame_of(elf)
    return parse_eh_frame(data, vaddr)
