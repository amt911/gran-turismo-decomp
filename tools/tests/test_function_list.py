"""tools.function_list: the functions Ghidra's list lacks and the parts it left out of the ones it has."""

from pathlib import Path

import pytest

from tools import function_list as fl
from tools.function_list import Entry, Text, complete, never_returning, outside_text, read_list, write_list
from tools.progress import load_functions

ROOT = Path(__file__).resolve().parents[2]
JR, NOP, RET1 = 0x03E00008, 0, 0x24020001  # jr ra; nop; addiu v0, zero, 1
BASE = 0x1000


def jal(address: int) -> int:
    return 3 << 26 | address >> 2


def j(address: int) -> int:
    return 2 << 26 | address >> 2


def beq(offset: int, rs: int = 4) -> int:
    return 4 << 26 | rs << 21 | (offset & 0xFFFF)


def sizes(entries: dict[int, Entry]) -> dict[int, int]:
    return {a: e.size for a, e in entries.items()}


def test_code_after_a_functions_end_is_another_function():
    text = Text([JR, NOP, JR, RET1], BASE)
    assert complete(text, {BASE: 8}) == {BASE: Entry(8, ""), BASE + 8: Entry(8, "code after a function's end")}


def test_the_evidence_says_what_points_at_a_function():
    text = Text([JR, NOP, JR, RET1, JR, NOP, JR, RET1, jal(BASE + 0x30), NOP, j(BASE + 0x18), NOP, JR, NOP], BASE,
                pointers={0x9000: BASE + 8})
    found = complete(text, {BASE: 8, BASE + 0x10: 8, BASE + 0x20: 16})
    assert found[BASE + 8].evidence == "pointer"
    assert found[BASE + 0x18].evidence == "tail jump"
    assert found[BASE + 0x30].evidence == "called"


def test_an_epilogue_after_a_call_that_never_returns_belongs_to_the_function():
    # 08B77654 ends in sceKernelStopUnloadSelfModuleWithStatus; the epilogue behind it (lw ra; jr ra; addiu sp, 0x20) is dead code of it
    push, pop, load_ra = 0x27BDFFE0, 0x27BD0020, 0x8FBF0018
    text = Text([push, jal(0x476AA8), NOP, load_ra, JR, pop], BASE)
    assert complete(text, {BASE: 12}, never_return={0x476AA8}) == {BASE: Entry(24, "")}
    leaf_with_a_frame = Text([push, jal(0x476AA8), NOP, push, JR, pop], BASE)
    assert sizes(complete(leaf_with_a_frame, {BASE: 12}, never_return={0x476AA8})) == {BASE: 12, BASE + 12: 12}
    two_exits = Text([push, jal(0x476AA8), NOP, push, beq(2), NOP, JR, pop, JR, pop], BASE)
    assert sizes(complete(two_exits, {BASE: 12}, never_return={0x476AA8})) == {BASE: 12, BASE + 12: 28}


def test_a_thunk_that_adjusts_this_is_not_the_function_behind_it():
    # 08BAE590 `j 08BAE598; addiu a0, a0, -4` is the secondary base's entry; 08BAE598 is the destructor itself, with its own callers
    adjust, push, pop = 0x2484FFFC, 0x27BDFFE0, 0x27BD0020
    text = Text([j(BASE + 8), adjust, push, NOP, JR, pop], BASE, pointers={0x9000: BASE + 8, 0x9004: BASE})
    assert complete(text, {BASE: 24}) == {BASE: Entry(8, ""), BASE + 8: Entry(16, "pointer")}
    skipped = Text([j(BASE + 8), NOP, push, NOP, JR, pop], BASE)  # without the adjustment the jump is the compiler's
    assert sizes(complete(skipped, {BASE: 24})) == {BASE: 24}


def test_several_thunks_to_one_destructor_are_a_function_each():
    # 08BB8090: three entries, one for each secondary base, and the destructor at 08BB80A8 behind them
    push, pop = 0x27BDFFE0, 0x27BD0020
    text = Text([j(BASE + 0x18), 0x2484FFF4, j(BASE + 0x18), 0x2484FFF8, j(BASE + 0x18), 0x2484FFFC, push, NOP, JR, pop], BASE)
    assert sizes(complete(text, {BASE: 8})) == {BASE: 8, BASE + 8: 8, BASE + 0x10: 8, BASE + 0x18: 16}


def test_vfpu_arithmetic_names_no_saved_register():
    # 08AD4890 (vzero.q C110 and the like) was read as the end of 08AD47E4: the VFPU fields were taken for s0-s7
    vzero, vmov, vadd = 0xD0068085, 0xD0308089, 0x60728580
    assert not any(fl._reads(w) for w in (vzero, vmov, vadd))
    assert fl._reads(0xDA010000) == {16}     # lv.q C010, 0($s0) does
    text = Text([JR, NOP, vzero, vmov, vadd, JR, NOP], BASE)
    assert sizes(complete(text, {BASE: 28})) == {BASE: 8, BASE + 8: 20}


def test_a_register_set_in_a_block_further_on_is_set():
    # 08B31600: `j` to a block behind the return that sets s3 and jumps back to the one that reads it
    save, set_s3, read_s3 = 0xAFB30010, 0x24130001, 0x02602021   # sw s3, 0x10(sp); addiu s3, zero, 1; addu a0, s3, zero
    text = Text([JR, NOP, save, j(BASE + 0x20), NOP, read_s3, JR, NOP, set_s3, j(BASE + 0x14), NOP], BASE)
    assert sizes(complete(text, {BASE: 44})) == {BASE: 8, BASE + 8: 36}
    without = Text([JR, NOP, save, j(BASE + 0x20), NOP, read_s3, JR, NOP, NOP, j(BASE + 0x14), NOP], BASE)
    assert sizes(complete(without, {BASE: 44})) == {BASE: 44}


def test_the_body_of_a_loop_is_not_a_function():
    # 08BF9ED4: `j` to the loop's condition, which Ghidra lists as a function and which branches back to the body
    body = [NOP, NOP]
    text = Text([j(BASE + 0x10), NOP, *body, beq(-3), NOP, JR, NOP], BASE)
    assert sizes(complete(text, {BASE: 8, BASE + 0x10: 16})) == {BASE: 8, BASE + 0x10: 16}


def test_what_runs_before_and_after_the_program_counts_too():
    # .init calls the constructors of the globals and .fini their destructors: code of its own, outside .text
    section = lambda flags, start, size: (0, 1, flags, start, 0, size)
    sections = [(b".init", section(6, 0, 36)), (b".text", section(6, 0x28, 0x100)), (b".fini", section(6, 0x128, 28)), (b".data", section(3, 0x200, 8))]
    assert outside_text(sections) == {0: Entry(36, ".init"), 0x128: Entry(28, ".fini")}


def test_never_returning_works_out_the_callers_of_a_call_that_never_returns():
    text = Text([jal(0x476AA8), NOP, NOP, NOP, jal(BASE), NOP, NOP, NOP, JR, NOP, NOP, NOP, 0x01000008, NOP, NOP, NOP], BASE)
    functions = {BASE: 16, BASE + 0x10: 16, BASE + 0x20: 16, BASE + 0x30: 16, 0x9000: 8}   # the last lies outside the text
    # a jump through a register whose table is not known counts as a return
    assert never_returning(text, functions, {0x476AA8}) == {0x476AA8, BASE, BASE + 0x10}


def test_padding_belongs_to_no_function():
    text = Text([JR, NOP, NOP, NOP, JR, RET1, NOP, NOP], BASE)
    assert sizes(complete(text, {BASE: 8})) == {BASE: 8, BASE + 0x10: 8}


def test_a_branch_over_a_return_keeps_the_rest_in_the_function():
    text = Text([beq(3), NOP, JR, NOP, JR, RET1], BASE)
    assert sizes(complete(text, {BASE: 16})) == {BASE: 24}


def test_the_cases_of_a_jump_table_are_part_of_the_function():
    # lui v1; addiu v1, v1, %lo; addu; lw v0; jr v0; nop | case 0 | case 1 | another function a table points at
    words = [0x3C030000, 0x24634000, 0x00431021, 0x8C420000, 0x00400008, NOP, JR, NOP, JR, RET1, JR, NOP]
    pointers = {0x4000: BASE + 0x18, 0x4004: BASE + 0x20, 0x5000: BASE + 0x28}
    text = Text(words, BASE, pointers, high={BASE: 0}, low={BASE + 4: 0})
    found = complete(text, {BASE: 0x18})
    assert sizes(found) == {BASE: 0x28, BASE + 0x28: 8}
    assert found[BASE + 0x28].evidence == "pointer"


def test_a_register_set_by_an_allegrex_instruction_is_set():
    # 08892684, behind the thunk 08892678: `wsbw s7, v0; sll v1, s7, 2`. It was read as a use of the thunk's s7
    wsbw, ext, sll, use = 0x7C02B8E0, 0x7C700380, 0x00171880, 0x02002821  # ext s0, v1, 14, 1; addu a1, s0, zero
    for writes, reads in ((wsbw, sll), (ext, use)):
        text = Text([j(BASE + 0x100), NOP, writes, reads, JR, NOP], BASE)
        assert sizes(complete(text, {BASE: 8})) == {BASE: 8, BASE + 8: 16}


def test_an_instruction_that_puts_bits_in_a_register_reads_it_too():
    ins = 0x7C700384  # ins s0, v1: the other bits of s0 are the function's before it
    text = Text([JR, NOP, ins, JR, NOP], BASE)
    assert sizes(complete(text, {BASE: 8})) == {BASE: 20}


def test_the_table_of_the_next_function_is_not_part_of_this_one():
    # 08B1DA9C and 08B1DB70: their tables follow each other, and `sltiu v0, v1, 2` says where the first one ends
    lui, low, load, jr_a0, bound = 0x3C030000, 0x24639000, 0x8C640000, 0x00800008, 0x2C620002
    text = Text([bound, lui | 1, low, load, jr_a0, NOP, JR, NOP, JR, RET1, JR, NOP, JR, RET1], BASE,
                pointers={0x9000: BASE + 0x18, 0x9004: BASE + 0x20, 0x9008: BASE + 0x30}, high={BASE + 4: 0}, low={BASE + 8: 0})
    assert sizes(complete(text, {BASE: 0x20})) == {BASE: 0x28, BASE + 0x28: 8, BASE + 0x30: 8}


def test_a_call_that_never_returns_ends_the_function():
    text = Text([jal(0x2000), NOP, 0x3C020001, JR, NOP], BASE)
    assert sizes(complete(text, {BASE: 0x14}, never_return={0x2000})) == {BASE: 8, BASE + 8: 12}
    assert sizes(complete(text, {BASE: 0x14}, never_return=())) == {BASE: 0x14}


def test_a_function_whose_every_path_ends_in_such_a_call_never_returns_either():
    thrower, caller = BASE, BASE + 8
    text = Text([jal(0x2000), NOP, jal(thrower), NOP, JR, NOP], BASE)
    assert sizes(complete(text, {thrower: 8, caller: 16}, never_return={0x2000})) == {thrower: 8, caller: 8, BASE + 16: 8}


def test_code_that_uses_the_frame_of_the_function_before_it_is_its_landing_pad():
    pad = [0x02002021, jal(0x2000), NOP]  # move a0, s0: s0 was never set here
    text = Text([JR, NOP, *pad], BASE)
    assert sizes(complete(text, {BASE: 8}, never_return={0x2000})) == {BASE: 0x14}
    saved = Text([JR, NOP, 0xAFB00000, 0x00808021, 0x02002021, JR, NOP], BASE)  # sw s0, 0(sp); move s0, a0; move a0, s0
    assert sizes(complete(saved, {BASE: 8})) == {BASE: 8, BASE + 8: 0x14}


def test_code_that_goes_back_into_the_function_is_part_of_it():
    text = Text([NOP | 0x24020002, 0x24030003, JR, NOP, j(BASE + 4), NOP], BASE)
    assert sizes(complete(text, {BASE: 16})) == {BASE: 24}


def test_an_eh_frame_range_gives_the_size():
    text = Text([JR, NOP, JR, RET1, JR, NOP], BASE)
    found = complete(text, {BASE: 8}, ranges={BASE: 16, BASE + 16: 8})
    assert found == {BASE: Entry(16, ""), BASE + 16: Entry(8, ".eh_frame")}


def test_an_address_read_as_no_function_goes_to_the_one_before_it():
    text = Text([JR, NOP, JR, RET1, JR, NOP], BASE)
    found = complete(text, {BASE: 8, BASE + 8: 8, BASE + 16: 8}, parts={BASE + 8})
    assert sizes(found) == {BASE: 16, BASE + 16: 8}


def test_only_what_changes_is_written_and_read_back(tmp_path: Path):
    path = tmp_path / "function_list.txt"
    listed = {0x10: 8, 0x18: 12, 0x40: 8, 0x9000: 8}
    write_list(path, listed, {0x10: Entry(8, ""), 0x18: Entry(20, ""), 0x30: Entry(8, "pointer")}, text_end=0x8000)
    lines = [line for line in path.read_text().splitlines() if not line.startswith("#")]
    assert lines == ["08804018\t20\tsize", "08804030\t8\tpointer", "08804040\t0\tnot a function"]
    assert read_list(path) == (4, {0x18: 20, 0x30: 8, 0x40: 0})


def test_load_functions_applies_the_file_to_the_list_it_was_made_for(tmp_path: Path):
    fixes = tmp_path / "function_list.txt"
    write_list(fixes, {0x10: 8, 0x40: 8, 0x9000: 8}, {0x10: Entry(12, ""), 0x30: Entry(8, "pointer")}, text_end=0x8000)
    tsv = tmp_path / "functions.tsv"
    tsv.write_text("10\t8\n40\t8\n9000\t8\n")
    assert load_functions(tsv, fixes) == {0x10: 12, 0x30: 8, 0x9000: 8}
    tsv.write_text("10\t8\n40\t8\n")  # another list: left alone
    assert load_functions(tsv, fixes) == {0x10: 8, 0x40: 8}


@pytest.mark.skipif(not (ROOT / "extracted/EBOOT.elf").is_file() or not (ROOT / "recomp/analysis/functions.tsv").is_file(),
                    reason="needs the user's dump")
def test_the_committed_file_is_what_the_elf_gives():
    assert fl.main(["--check"]) == 0
