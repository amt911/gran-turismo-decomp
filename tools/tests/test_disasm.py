"""tools.disasm: resolved branch targets, relocated address pairs, call targets and the command line."""

import struct
from pathlib import Path

from tools import disasm
from tools.family_members import R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16
from tools.progress import LOAD_BASE
from tools.tests.test_family_members import build_elf, pack


def test_resolve_branch_counts_from_the_delay_slot():
    assert disasm.resolve_branch("beqz $v0, . + 4 + (0xD << 2)", 0x08B54FBC) == "beqz $v0, -> 08B54FF4"
    assert disasm.resolve_branch("beq $a0, $v0, . + 4 + (0x4 << 2)", 0x08B55024) == "beq $a0, $v0, -> 08B55038"


def test_resolve_branch_handles_backward_branches_and_leaves_other_text_alone():
    assert disasm.resolve_branch("bnez $a1, . + 4 + (-0x7 << 2)", 0x08C437C4) == "bnez $a1, -> 08C437AC"
    assert disasm.resolve_branch("bnez $a1, . + 4 + (0xFFF9 << 2)", 0x08C437C4) == "bnez $a1, -> 08C437AC"
    assert disasm.resolve_branch("jr $ra", 0x100) == "jr $ra"


def test_disassemble_names_relocated_addresses_and_call_targets():
    lui = 0x3C020000 | 0x4D       # lui $v0, 0x4D
    lw = 0x8C440000 | 0x0300      # lw $a0, 0x300($v0)
    jal = 0x0C000000 | ((0x4000 + 0x10) >> 2)
    words = [lui, lw, jal]
    relocs = {0: R_MIPS_HI16 | (1 << 16), 1: R_MIPS_LO16, 2: R_MIPS_26}
    lines = disasm.disassemble(words, relocs, [0, 0x1000], 0x08804000)
    assert "[HI]" in lines[0]
    assert "[LO] = " in lines[1]
    assert lines[2].endswith("-> func_" + f"{0x4010 + LOAD_BASE:08X}")
    # a low half with no high half before it stays unresolved
    assert disasm.disassemble([lw], {0: R_MIPS_LO16}, [0], 0x08804000)[0].endswith("[LO]")


HI_A = R_MIPS_HI16 | (1 << 16)


def _note(lines: list[str], index: int) -> str:
    return lines[index].split("[LO]")[1].strip(" =") if "[LO]" in lines[index] else ""


def test_a_low_half_takes_the_high_half_that_reaches_it_not_the_last_one_in_the_text():
    # func_08AE3158: a branch jumps over code that loads another high half into the same register. In text order the lw
    # after it paired with that one and the C read a global 0x60000 away.
    words = [
        0x3C020001,  # 0: lui $v0, 1
        0x14800004,  # 1: bnez $a0, -> 6
        0x00000000,  # 2: nop
        0x3C020007,  # 3: lui $v0, 7
        0x03E00008,  # 4: jr $ra
        0x8C450010,  # 5: lw $a1, 0x10($v0)
        0x8C440020,  # 6: lw $a0, 0x20($v0)
    ]
    relocs = {0: HI_A, 3: HI_A, 5: R_MIPS_LO16, 6: R_MIPS_LO16}
    lines = disasm.disassemble(words, relocs, [0, 0], 0x08804000)
    assert _note(lines, 5) == f"0x{0x70010 + LOAD_BASE:08X}"
    assert _note(lines, 6) == f"0x{0x10020 + LOAD_BASE:08X}"


def test_two_high_halves_that_reach_one_low_half_are_both_shown():
    words = [
        0x10800003,  # 0: beqz $a0, -> 4
        0x3C020001,  # 1: lui $v0, 1 (the delay slot: both paths)
        0x3C020002,  # 2: lui $v0, 2
        0x00000000,  # 3: nop
        0x8C440020,  # 4: lw $a0, 0x20($v0)
    ]
    lines = disasm.disassemble(words, {1: HI_A, 2: HI_A, 4: R_MIPS_LO16}, [0, 0], 0x08804000)
    assert _note(lines, 4) == f"0x{0x10020 + LOAD_BASE:08X} or 0x{0x20020 + LOAD_BASE:08X}"


def test_a_high_half_survives_an_index_added_and_a_call_only_in_a_saved_register():
    words = [
        0x3C020001,  # 0: lui $v0, 1
        0x3C100003,  # 1: lui $s0, 3
        0x00431021,  # 2: addu $v0, $v0, $v1
        0x8C440020,  # 3: lw $a0, 0x20($v0)
        0x0C000000,  # 4: jal
        0x00000000,  # 5: nop
        0x8E050008,  # 6: lw $a1, 8($s0)
        0x24020001,  # 7: li $v0, 1
        0x8C440020,  # 8: lw $a0, 0x20($v0), whose high half is gone
    ]
    relocs = {0: HI_A, 1: HI_A, 3: R_MIPS_LO16, 6: R_MIPS_LO16, 8: R_MIPS_LO16}
    lines = disasm.disassemble(words, relocs, [0, 0], 0x08804000)
    assert _note(lines, 3) == f"0x{0x10020 + LOAD_BASE:08X}"
    assert _note(lines, 6) == f"0x{0x30008 + LOAD_BASE:08X}"
    assert lines[8].endswith("[LO]")


def test_the_bit_numbers_of_ins_are_not_a_register():
    # func_0898DB58: `ins $v0, $zero, 16, 1` has 16 where other instructions name their destination ($s0 is 16)
    words = [0x3C100001, 0x7C028404, 0x8E040020]
    lines = disasm.disassemble(words, {0: HI_A, 2: R_MIPS_LO16}, [0, 0], 0x08804000)
    assert _note(lines, 2) == f"0x{0x10020 + LOAD_BASE:08X}"
    # `seb $s0, $v0` does write it
    lines = disasm.disassemble([0x3C100001, 0x7C028420, 0x8E040020], {0: HI_A, 2: R_MIPS_LO16}, [0, 0], 0x08804000)
    assert lines[2].endswith("[LO]")


def test_a_jump_inside_the_function_carries_the_high_half():
    words = [
        0x3C020001,                                       # 0: lui $v0, 1
        0x08000000 | ((0x08804000 - LOAD_BASE + 24) >> 2),  # 1: j -> 6
        0x00000000,                                       # 2: nop
        0x3C020007,                                       # 3: lui $v0, 7 (nothing falls into it)
        0x03E00008,                                       # 4: jr $ra
        0x00000000,                                       # 5: nop
        0x8C440020,                                       # 6: lw $a0, 0x20($v0)
    ]
    lines = disasm.disassemble(words, {0: HI_A, 3: HI_A, 6: R_MIPS_LO16}, [0, 0], 0x08804000)
    assert _note(lines, 6) == f"0x{0x10020 + LOAD_BASE:08X}"


def test_code_no_branch_reaches_keeps_the_pairing_in_text_order():
    # the cases of a jump table: `jr $v1` names no target
    words = [0x3C100001, 0x00600008, 0x00000000, 0x8E040020]
    lines = disasm.disassemble(words, {0: HI_A, 3: R_MIPS_LO16}, [0, 0], 0x08804000)
    assert _note(lines, 3) == f"0x{0x10020 + LOAD_BASE:08X}"


def test_main_prints_a_function_and_a_free_range(tmp_path: Path, capsys):
    text = pack(0x03E00008, 0x00000000, 0x10400003, 0x00000000)
    elf = tmp_path / "x.elf"
    elf.write_bytes(build_elf(text, struct.pack("<II", 0, 0)))
    tsv = tmp_path / "functions.tsv"
    tsv.write_text("28\t8\n")
    assert disasm.main([f"{0x28 + LOAD_BASE:08X}", f"{0x30 + LOAD_BASE:08X}:2", "--elf", str(elf), "--functions-tsv", str(tsv)]) == 0
    out = capsys.readouterr().out
    assert "== func_" in out and "jr" in out and "-> " in out


def test_main_refuses_an_unknown_function(tmp_path: Path, capsys):
    elf = tmp_path / "x.elf"
    elf.write_bytes(build_elf(pack(0), struct.pack("<II", 0, 0)))
    tsv = tmp_path / "functions.tsv"
    tsv.write_text("28\t4\n")
    assert disasm.main([f"{0x100 + LOAD_BASE:08X}", "--elf", str(elf), "--functions-tsv", str(tsv)]) == 1
    assert "not a known function" in capsys.readouterr().err
