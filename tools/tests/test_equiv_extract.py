"""tools.equiv.extract: one game function out of a recompiled unit, with calls routed to the equivalence oracle."""
import re
import subprocess
from pathlib import Path

import pytest

from tools import equiv
from tools.equiv.extract import extract_function, find_unit, register_jumps_are_tail_calls, inline_branch_conditions, \
    registers_as_locals, register_jump_kinds
from tools.family_members import R_MIPS_HI16, R_MIPS_LO16

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"
UNIT = (FIXTURES / "unit_idioms.cpp").read_text()
REPO = Path(__file__).resolve().parents[2]


def test_straight_line_ends_at_jr_ra():
    e = extract_function(UNIT, 0x0B001000, 0x0B001010)
    assert e.unsupported == []
    assert e.calls == [] and e.continuations == []
    assert "void original_0B001000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx)" in e.code
    assert "LOCAL_DISPATCH" not in e.code and "local_pc" not in e.code
    assert "aot_mem.aot_load32(ctx.gpr[4] + static_cast<std::uint32_t>(8))" in e.code
    assert re.search(r"jump_target = ctx\.gpr\[31\];\s+ctx\.gpr\[2\] = .*\s+return;", e.code)


def test_jal_becomes_oracle_call_and_resumes_at_continuation():
    e = extract_function(UNIT, 0x0B002000, 0x0B002040)
    assert e.unsupported == []
    assert e.calls == [0x0B000000]
    assert e.continuations == [0x0B002018]
    assert "equiv_orig_call(rt, ctx, 0x0B000000u); goto L_0B002018;" in e.code
    assert "ctx.pc = 0x0B000000u" not in e.code


def test_prologue_spill_slots_are_reported():
    # s0 at sp+8, ra at sp+12 (stored after the prologue's sp adjustment, before the first call)
    assert extract_function(UNIT, 0x0B002000, 0x0B002040).spill_offsets == [8, 12]


def test_spill_in_the_delay_slot_of_the_first_branch_counts():
    e = extract_function(UNIT, 0x0B00E000, 0x0B00E040)
    assert e.unsupported == []
    assert e.spill_offsets == [16, 20, 24] and e.frame_size == 32
    assert "ctx.gpr[16] = (aot_mem.equiv_spill_load32(ctx.gpr[29] + static_cast<std::uint32_t>(16)));" in e.code


def test_a_callee_saved_float_spill_slot_is_a_spill_slot():
    # swc1 $f20 at sp+16 and lwc1 back after a call: the caller's private slot, as the s-register ones (a call must not
    # replace it: the original would reload garbage and $f20 would differ from the decompiled run's C++ local)
    e = extract_function(UNIT, 0x0B012000, 0x0B012030)
    assert e.unsupported == []
    assert e.spill_offsets == [12, 16] and e.frame_size == 32
    assert "aot_mem.equiv_spill_store32(ctx.gpr[29] + static_cast<std::uint32_t>(16), std::bit_cast<std::uint32_t>(ctx.fpr[20]));" in e.code
    assert "std::bit_cast<float>(aot_mem.equiv_spill_load32(ctx.gpr[29] + static_cast<std::uint32_t>(16)))" in e.code


def _prologue_unit(prologue: str) -> str:
    """The unit with the prologue of 0B012000 (up to its first call) replaced."""
    start = UNIT.index("L_0B012000:\n") + len("L_0B012000:\n")
    end = UNIT.index("    ctx.gpr[31] = (0x0B012014u);", start)
    return UNIT[:start] + prologue + UNIT[end:]


OPEN = "    ctx.gpr[29] = (ctx.gpr[29] + static_cast<std::uint32_t>(-32));\n"
SAVE = "    aot_mem.aot_store32(ctx.gpr[29] + static_cast<std::uint32_t>({}), ctx.gpr[{}]);\n"
SAVE_FLOAT = "    aot_mem.aot_store32(ctx.gpr[29] + static_cast<std::uint32_t>({}), std::bit_cast<std::uint32_t>(ctx.fpr[{}]));\n"
MULT = ("    {{ const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(ctx.gpr[4])) * "
        "static_cast<std::int64_t>(static_cast<std::int32_t>(ctx.gpr[5])); ctx.lo = static_cast<std::uint32_t>(product); "
        "ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32u); }}\n").format()
MUL_S = "    {{ const float fs = ctx.fpr[13]; const float ft = ctx.fpr[14]; ctx.fpr[{0}] = fs * ft; }}\n"


def test_a_one_line_computation_does_not_end_the_prologue():
    # 08B35DDC starts with `mult`, 08AD78C8 has a `mul.s` between two saves: both are one-line blocks
    unit = _prologue_unit(MULT + OPEN + SAVE.format(0, 16) + MUL_S.format(12) + SAVE.format(8, 31))
    e = extract_function(unit, 0x0B012000, 0x0B012030)
    assert e.spill_offsets == [0, 8] and e.frame_size == 32


def test_a_float_a_one_line_computation_wrote_is_data():
    # after `mul.s $f20, ...` the store of $f20 is the function's own value, not the caller's
    unit = _prologue_unit(OPEN + SAVE_FLOAT.format(16, 21) + MUL_S.format(20) + SAVE_FLOAT.format(20, 20) + SAVE.format(12, 31))
    assert extract_function(unit, 0x0B012000, 0x0B012030).spill_offsets == [12, 16]


def test_a_step_into_the_next_block_does_not_end_the_prologue():
    # 088A3FF0 crosses the boundary of two recompiled units: a transfer to the label on the next line, which nothing else reaches
    for step in ("    goto L_0B012008;\n", "    ctx.pc = 0x0B012008u; return;\n"):
        unit = _prologue_unit(OPEN + SAVE.format(4, 17) + step + "L_0B012008:\n" + SAVE.format(8, 31))
        assert extract_function(unit, 0x0B012000, 0x0B012030).spill_offsets == [4, 8]


def test_a_block_with_another_way_in_ends_the_prologue():
    # the head of a loop: what is stored there on the second round is no caller's value
    unit = _prologue_unit(OPEN + SAVE.format(4, 17) + "    goto L_0B012008;\nL_0B012008:\n" + SAVE.format(8, 16)
                          + "    if (ctx.gpr[4] != 0u) { goto L_0B012008; }\n")
    assert extract_function(unit, 0x0B012000, 0x0B012030).spill_offsets == [4]


def test_a_caller_saved_float_store_is_data():
    # $f12 is no callee-saved register: storing it is a data write, not a spill
    unit = UNIT.replace("std::bit_cast<std::uint32_t>(ctx.fpr[20]));\n    aot_mem.aot_store32(ctx.gpr[29] + static_cast<std::uint32_t>(12)",
                        "std::bit_cast<std::uint32_t>(ctx.fpr[12]));\n    aot_mem.aot_store32(ctx.gpr[29] + static_cast<std::uint32_t>(12)")
    assert extract_function(unit, 0x0B012000, 0x0B012030).spill_offsets == [12]


def test_spill_slot_accesses_use_the_spill_accessors():
    e = extract_function(UNIT, 0x0B00D000, 0x0B00D040)
    assert e.frame_size == 16 and e.spill_offsets == [8, 12]
    assert "aot_mem.equiv_spill_store32(ctx.gpr[29] + static_cast<std::uint32_t>(8), ctx.gpr[16]);" in e.code
    assert "ctx.gpr[31] = (aot_mem.equiv_spill_load32(ctx.gpr[29] + static_cast<std::uint32_t>(12)));" in e.code
    assert "aot_mem.aot_store32(ctx.gpr[4] + static_cast<std::uint32_t>(0), ctx.gpr[5]);" in e.code  # data: unchanged


def test_indirect_chained_and_same_unit_calls():
    e = extract_function(UNIT, 0x0B003000, 0x0B003048)
    assert e.unsupported == []
    assert e.calls == [None, 0x0B000100, 0x0B001000, 0x00000000]
    assert e.continuations == [0x0B003018, 0x0B003020, 0x0B003028, 0x0B003030]
    assert "equiv_orig_call(rt, ctx, jump_target); goto L_0B003018;" in e.code
    assert "equiv_orig_call(rt, ctx, 0x0B000100u); goto L_0B003020;" in e.code
    assert "equiv_orig_call(rt, ctx, 0x0B001000u); goto L_0B003028;" in e.code
    assert "invoke_chained" not in e.code and "recomp_unit_" not in e.code


def test_tail_jump_out_is_call_then_exit():
    e = extract_function(UNIT, 0x0B004000, 0x0B004014)
    assert e.unsupported == []
    assert e.calls == [0x0B000200, 0x0B000300]
    assert e.continuations == []
    assert "equiv_orig_call(rt, ctx, 0x0B000200u); return;" in e.code
    assert "equiv_orig_call(rt, ctx, 0x0B000300u); return;" in e.code


def test_loop_inside_the_function_keeps_its_gotos():
    e = extract_function(UNIT, 0x0B008000, 0x0B008020)
    assert e.unsupported == [] and e.calls == []
    assert e.code.count("goto L_0B008008;") == 2


def test_register_jump_out_is_unsupported():
    e = extract_function(UNIT, 0x0B005000, 0x0B005010)
    assert any(u.startswith("0B005000:") and "register jump" in u for u in e.unsupported), e.unsupported


def test_register_tail_jump_is_a_dynamic_tail_call_when_the_asm_clears_it():
    # `jr $t9` after the epilogue, its target loaded from an object (register_jumps_are_tail_calls said so)
    e = extract_function(UNIT, 0x0B005000, 0x0B005010, register_tail_calls=True)
    assert e.unsupported == []
    assert e.calls == [None] and e.continuations == []
    # a code address is word-aligned (jr to anything else faults); the harness's "no tail call" mark (pc 1) is not one
    assert "__VERIFIER_assume((jump_target & 3u) == 0u); equiv_orig_call(rt, ctx, jump_target); return;" in e.code
    assert "local_pc" not in e.code


def _lw(rt, offset, base):
    return (0x23 << 26) | (base << 21) | (rt << 16) | (offset & 0xFFFF)


def _jr(rs):
    return (rs << 21) | 0x08


def _addu(rd, rs, rt):
    return (rs << 21) | (rt << 16) | (rd << 11) | 0x21


T9, V0, V1, A0, AT, SP, RA = 25, 2, 3, 4, 1, 29, 31
EPILOGUE = (0x09 << 26) | (SP << 21) | (SP << 16) | 0x10  # addiu $sp, $sp, 0x10


def test_virtual_tail_jump_is_a_tail_call():
    words = [_lw(V0, 0, A0), _lw(T9, 0x20, V0), _jr(T9), EPILOGUE]
    assert register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_moved_target_is_followed_to_its_load():
    words = [_lw(V0, 0, A0), _lw(V1, 0x20, V0), _addu(T9, V1, 0), _jr(T9), EPILOGUE]  # the vtable read from a0
    assert register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_target_loaded_from_a_relocated_table_is_not_a_tail_call():
    words = [_lw(T9, 0x1234, AT), _jr(T9), 0]
    assert not register_jumps_are_tail_calls(words, {0: R_MIPS_LO16}, 0x08900000)


def test_a_table_whose_address_is_relocated_before_the_load_is_not_a_tail_call():
    # 08820DF8: sll v0, v1, 2; lui v1, %hi(table); addiu v1, v1, %lo(table); addu v0, v0, v1; lw a0, 0(v0); jr a0
    sll = (V1 << 16) | (V0 << 11) | (2 << 6)
    lui = (0x0F << 26) | (V1 << 16) | 0x48
    addiu = (0x09 << 26) | (V1 << 21) | (V1 << 16) | 0x3E78
    words = [sll, lui, addiu, _addu(V0, V0, V1), _lw(A0, 0, V0), _jr(A0), 0]
    assert not register_jumps_are_tail_calls(words, {1: R_MIPS_HI16, 2: R_MIPS_LO16}, 0x08900000)


def test_an_indexed_slot_of_a_table_passed_in_is_a_tail_call_target():
    # sll v0, a0, 2; addu v0, v0, a1; lw t9, 0(v0); jr t9: a caller's array of function pointers, no relocation
    words = [(A0 << 16) | (V0 << 11) | (2 << 6), _addu(V0, V0, 5), _lw(T9, 0, V0), _jr(T9), 0]
    assert register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_slot_of_an_object_passed_in_is_a_tail_call_target():
    assert register_jumps_are_tail_calls([_lw(T9, 0x10, A0), _jr(T9), 0], {}, 0x08900000)


def test_a_target_that_is_not_loaded_is_not_a_tail_call():
    words = [(0x09 << 26) | (T9 << 16) | 0x100, _jr(T9), 0]  # addiu $t9, $zero, 0x100
    assert not register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_target_set_before_the_function_is_not_a_tail_call():
    assert not register_jumps_are_tail_calls([_jr(T9), 0], {}, 0x08900000)


def test_a_branch_into_the_path_from_the_load_is_not_a_tail_call():
    # the load at +0 does not dominate the jr at +8: the branch at +16 enters at +4
    words = [_lw(T9, 0x20, V0), 0, _jr(T9), 0, (0x04 << 26) | 0xFFFC, 0]  # b . + 4 + (-4 << 2) -> +4
    assert not register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_branch_to_the_jr_itself_is_not_a_tail_call():
    words = [_lw(T9, 0x20, V0), _jr(T9), 0, (0x04 << 26) | 0xFFFD, 0]  # b at +12 -> +4, the jr
    assert not register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_jump_into_the_path_from_the_load_is_not_a_tail_call():
    j_to_plus4 = (0x02 << 26) | (((0x08900004 & 0x0FFFFFFF) >> 2) & 0x3FFFFFF)  # j 0x08900004
    assert not register_jumps_are_tail_calls([_lw(T9, 0x20, V0), 0, _jr(T9), 0, j_to_plus4, 0], {}, 0x08900000)


def test_a_call_between_the_load_and_the_jr_is_not_a_tail_call():
    jal = (0x03 << 26) | 0x0240000  # the callee may change $t9
    assert not register_jumps_are_tail_calls([_lw(T9, 0x20, V0), jal, 0, _jr(T9), 0], {}, 0x08900000)


def test_a_function_pointer_argument_kept_in_a_saved_register_is_a_tail_call():
    S1, JAL = 17, (0x03 << 26) | 0x0240000
    words = [_addu(S1, A0, 0), JAL, 0, _addu(T9, S1, 0), _jr(T9), EPILOGUE]  # a0 -> s1 across a call -> t9
    assert register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_an_incoming_argument_is_a_tail_call_target():
    assert register_jumps_are_tail_calls([_jr(A0), 0], {}, 0x08900000)


def test_only_jr_ra_needs_nothing():
    assert register_jumps_are_tail_calls([_jr(RA), 0], {}, 0x08900000)


def test_label_outside_range_is_unsupported():
    e = extract_function(UNIT, 0x0B006000, 0x0B006008)
    assert any("0B001000" in u and "outside" in u for u in e.unsupported), e.unsupported


def test_jump_to_another_function_start_is_a_tail_call():
    e = extract_function(UNIT, 0x0B006000, 0x0B006008, function_starts=frozenset({0x0B001000}))
    assert e.unsupported == []
    assert e.calls == [0x0B001000]
    assert "equiv_orig_call(rt, ctx, 0x0B001000u); return;" in e.code


def test_continuation_outside_range_is_unsupported():
    e = extract_function(UNIT, 0x0B002000, 0x0B002018)
    assert any("0B002018" in u for u in e.unsupported), e.unsupported


def test_unknown_runtime_helper_is_unsupported():
    e = extract_function(UNIT, 0x0B007000, 0x0B007020)
    assert any("rt.unsupported" in u for u in e.unsupported), e.unsupported
    assert any("aot_copy_lz_match" in u for u in e.unsupported), e.unsupported


def test_falling_through_the_end_is_unsupported():
    e = extract_function(UNIT, 0x0B009000, 0x0B009008)
    assert any("falls through" in u for u in e.unsupported), e.unsupported


def test_missing_start_label_is_unsupported():
    e = extract_function(UNIT, 0x0B00A000, 0x0B00A010)
    assert e.unsupported and "0B00A000" in e.unsupported[0]


def test_find_unit(tmp_path):
    (tmp_path / "generated_unit_0001.cpp").write_text("L_0B000000:\n    return;\n")
    (tmp_path / "generated_unit_0002.cpp").write_text(UNIT)
    assert find_unit(tmp_path, 0x0B003000) == tmp_path / "generated_unit_0002.cpp"
    assert find_unit(tmp_path, 0x0B00A000) is None


@pytest.mark.skipif(not (equiv.ESBMC.exists() and equiv.RECOMP_INCLUDE_DIR.is_dir()), reason="ESBMC or lcs-recomp missing")
@pytest.mark.parametrize("start,end", [(0x0B002000, 0x0B002040), (0x0B003000, 0x0B003048), (0x0B004000, 0x0B004014)])
def test_extracted_code_compiles_against_the_verification_headers(tmp_path, start, end):
    source = tmp_path / "orig.cpp"
    source.write_text('#include "equiv_oracle.hpp"\n' + extract_function(UNIT, start, end).code)
    result = subprocess.run(
        [str(equiv.ESBMC), str(source), "--std", "c++20", "-I", str(equiv.INCLUDE_DIR), "-I", str(REPO / "include"),
         "-I", str(equiv.RECOMP_INCLUDE_DIR), "--parse-tree-only"], capture_output=True, text=True, timeout=300)
    output = result.stdout + result.stderr
    assert result.returncode == 0 and not re.search(r":\d+:\d+: error:", output), output[-3000:]


# --- code the recompiled unit does not hand over as one range of labels ------------------------------------------------

def _unit(*blocks: str, brace: bool = True) -> str:
    return "\n".join(blocks) + ("\n}\n" if brace else "\n")


def _ret() -> str:
    return ("    jump_target = ctx.gpr[31];\n    local_pc = jump_target;\n"
            "    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }\n    ctx.pc = jump_target;\n    return;")


CALL_THEN_NEXT = ("L_0C000000:\n    ctx.gpr[31] = (0x0C000008u);\n    ctx.pc = 0x0C100000u;\n    return;\n"
                  "L_0C000008:\n    ctx.gpr[2] = (ctx.gpr[2] + 1u);\n" + _ret())


def test_function_spanning_two_units_continues_in_the_next_one():
    first = _unit("L_0C000000:\n    ctx.gpr[31] = (0x0C000008u);\n    ctx.pc = 0x0C100000u;\n    return;")
    second = "switch (x) {\n    default: return;\n}\nL_0C000008:\n    ctx.gpr[2] = (ctx.gpr[2] + 1u);\n" + _ret() + "\n}\n"
    split = extract_function(first, 0x0C000000, 0x0C000010, later_units=[second])
    assert split.unsupported == []
    assert split.calls == [0x0C100000] and split.continuations == [0x0C000008]
    assert "ctx.gpr[2] = (ctx.gpr[2] + 1u);" in split.code
    assert "switch (x)" not in split.code  # the dispatcher between the units is not part of the function
    # without the next unit the continuation is missing, as before
    assert extract_function(first, 0x0C000000, 0x0C000010).unsupported


def test_a_later_unit_label_outside_the_range_ends_the_function():
    first = _unit("L_0C000000:\n" + _ret())
    second = "L_0C000100:\n    ctx.gpr[2] = 7u;\n" + _ret() + "\n}\n"
    e = extract_function(first, 0x0C000000, 0x0C000010, later_units=[second])
    assert e.unsupported == [] and "7u" not in e.code


def test_a_branch_into_the_functions_own_blocks_in_the_next_unit_is_a_jump_not_a_tail_call():
    # 08833FCC: the unit ends at 0x08834000 inside the function, and its branch on both paths goes on in the next
    # unit through `invoke_chained_direct<...>; return;` (or `ctx.pc = X; return;`). The target is a block of this
    # function, so the original goes on there: no call to it, which would stand for six calls the model then skips.
    branch = ("L_0C000000:\n    { const bool branch_taken = ctx.gpr[16] != 0u;\n      if (branch_taken) {\n"
              "          (void)rt.invoke_chained_direct<&recomp_unit_0006_entry, 6u, 2u, 0x0C000008u>(ctx, &aot_mem);"
              " return;\n      }\n      ctx.pc = 0x0C000004u; return;\n    }")
    second = ("L_0C000004:\n    ctx.gpr[2] = 7u;\nL_0C000008:\n    ctx.gpr[31] = (0x0C00000Cu);\n    ctx.pc = 0x0C100000u;\n"
              "    return;\nL_0C00000C:\n" + _ret() + "\n}\n")
    e = extract_function(_unit(branch), 0x0C000000, 0x0C000010, frozenset({0x0C000000, 0x0C100000}),
                         outside_is_tail=True, later_units=[second])
    assert e.unsupported == []
    assert "goto L_0C000008;" in e.code and "goto L_0C000004;" in e.code
    assert e.calls == [0x0C100000]  # only the real call, not the two jumps into the next unit


def test_call_that_returns_into_another_function_is_a_call_then_a_tail_call():
    # The call's return address is where the next function starts (a callee that never returns, or a fall-through):
    # after the callee returns the original runs that function with the current registers.
    unit = _unit("L_0C000000:\n    ctx.gpr[31] = (0x0C000008u);\n    ctx.pc = 0x0C100000u;\n    return;")
    assert extract_function(unit, 0x0C000000, 0x0C000008).unsupported  # default: unsupported
    e = extract_function(unit, 0x0C000000, 0x0C000008, outside_is_tail=True)
    assert e.unsupported == []
    assert e.calls == [0x0C100000, 0x0C000008]
    assert "equiv_orig_call(rt, ctx, 0x0C100000u); equiv_orig_call(rt, ctx, 0x0C000008u); return;" in e.code


def test_a_continuation_inside_the_range_without_a_label_stays_unsupported():
    unit = _unit("L_0C000000:\n    ctx.gpr[31] = (0x0C000008u);\n    ctx.pc = 0x0C100000u;\n    return;")
    e = extract_function(unit, 0x0C000000, 0x0C000010, outside_is_tail=True)
    assert any("0C000008" in u for u in e.unsupported), e.unsupported


def test_goto_outside_the_function_is_a_tail_call_when_asked():
    unit = _unit("L_0C000000:\n    ctx.gpr[4] = (ctx.gpr[4] + 1u);\n    goto L_0C000F00;")
    assert extract_function(unit, 0x0C000000, 0x0C000008).unsupported
    e = extract_function(unit, 0x0C000000, 0x0C000008, outside_is_tail=True)
    assert e.unsupported == [] and e.calls == [0x0C000F00]
    assert "equiv_orig_call(rt, ctx, 0x0C000F00u); return;" in e.code
    # a goto into the range at a block that does not exist is no tail call
    inner = _unit("L_0C000000:\n    goto L_0C000004;")
    assert extract_function(inner, 0x0C000000, 0x0C000008, outside_is_tail=True).unsupported


TABLE_UNIT = _unit(
    "L_0C000000:\n"
    "    ctx.gpr[2] = (ctx.gpr[4] << 2u);\n"
    "    ctx.gpr[3] = (ctx.gpr[2] + ctx.gpr[5]);\n"
    "    ctx.gpr[6] = (aot_mem.aot_load32(ctx.gpr[3] + static_cast<std::uint32_t>(0)));\n"
    "    jump_target = ctx.gpr[6];\n"
    "    // nop\n"
    "    local_pc = jump_target;\n"
    "    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }\n"
    "    ctx.pc = jump_target;\n"
    "    return;\n"
    "L_0C000010:\n    ctx.gpr[2] = 1u;\n" + _ret() + "\n"
    "L_0C000020:\n    ctx.gpr[2] = 2u;\n" + _ret())
TABLE = {0x0C100000: 0x0C000010, 0x0C100004: 0x0C000020, 0x0C100008: 0x0C000010, 0x0C10000C: 0x0C200000}


def test_jump_table_is_a_dispatch_over_its_targets_with_the_words_as_constants():
    assert extract_function(TABLE_UNIT, 0x0C000000, 0x0C000030).unsupported  # no table known: unsupported
    e = extract_function(TABLE_UNIT, 0x0C000000, 0x0C000030, tables=TABLE, outside_is_tail=True)
    assert e.unsupported == []
    assert "aot_mem.aot_load32(ctx.gpr[3]" in e.code                            # the original's own load, kept
    assert e.code.count("goto L_0C000010;") == 1 and "goto L_0C000020;" in e.code  # one branch per distinct target
    assert "equiv_orig_call(rt, ctx, 0x0C200000u); return;" in e.code             # a target outside is a tail call
    assert "equiv: jump table" in e.code                                           # an index outside the table fails
    # both runs read the table's words as the ELF holds them, keyed by RAM byte index
    assert "#define EQUIV_RODATA 1" in e.prelude and "#include <cassert>" in e.prelude
    for address, word in TABLE.items():
        assert f"case 0x{address - 0x08000000:08X}u: word = 0x{word:08X}u; return true;" in e.prelude


def test_a_function_without_a_jump_table_has_no_prelude():
    assert extract_function(UNIT, 0x0B001000, 0x0B001010, tables=TABLE).prelude == ""


def test_jump_table_target_inside_the_range_without_a_label_is_unsupported():
    e = extract_function(TABLE_UNIT, 0x0C000000, 0x0C000030, tables={0x0C100000: 0x0C000018})
    assert any("0C000018" in u for u in e.unsupported), e.unsupported


def test_register_jump_not_loaded_from_a_table_stays_unsupported_with_tables_known():
    unit = _unit("L_0C000000:\n    ctx.gpr[6] = (ctx.gpr[4] + 8u);\n    jump_target = ctx.gpr[6];\n    // nop\n"
                 "    local_pc = jump_target;\n    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }\n"
                 "    ctx.pc = jump_target;\n    return;")
    e = extract_function(unit, 0x0C000000, 0x0C000010, tables=TABLE)
    assert any("register jump" in u for u in e.unsupported), e.unsupported


def test_a_join_between_the_load_and_the_jr_is_fine_when_every_write_is_a_load_from_memory():
    # 08B85948: lw s3, 0x88(v0) before `bnez s0, +skip; jal; nop` and the jump through $t9 = $s3 after both paths join;
    # the epilogue restores s3 from the stack (a load too)
    S3, JAL, BNEZ = 19, (0x03 << 26) | 0x0240000, (0x05 << 26) | (16 << 21) | 3
    words = [_lw(V0, 0, A0), _lw(S3, 0x88, V0), BNEZ, 0, JAL, 0, _addu(T9, S3, 0), _lw(S3, 0xC, SP), _jr(T9), EPILOGUE]
    assert register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_target_chosen_on_two_paths_is_a_tail_call_when_both_are_loads():
    # 08C25A3C: `lw $t9, 0x1C($s1)` on one path, `lw $t9, 0($v0)` on the other, then the jump
    S1, BEQZ = 17, (0x04 << 26) | (V1 << 21) | 2
    words = [BEQZ, 0, _lw(T9, 0x1C, S1), _lw(T9, 0, A0), _jr(T9), EPILOGUE]
    assert register_jumps_are_tail_calls(words, {}, 0x08900000)


def test_a_target_chosen_on_two_paths_is_no_tail_call_when_one_is_a_table_word():
    BEQZ = (0x04 << 26) | (V1 << 21) | 2
    words = [BEQZ, 0, _lw(T9, 0x1C, A0), _lw(T9, 0x1234, AT), _jr(T9), EPILOGUE]
    assert not register_jumps_are_tail_calls(words, {3: R_MIPS_LO16}, 0x08900000)


def test_a_target_chosen_on_two_paths_is_no_tail_call_when_one_is_computed():
    BEQZ = (0x04 << 26) | (V1 << 21) | 2
    addiu = (0x09 << 26) | (T9 << 16) | 0x100
    assert not register_jumps_are_tail_calls([BEQZ, 0, _lw(T9, 0x1C, A0), addiu, _jr(T9), EPILOGUE], {}, 0x08900000)


def test_a_write_cut_by_a_call_on_one_path_is_no_tail_call():
    JAL, BEQZ = (0x03 << 26) | 0x0240000, (0x04 << 26) | (V1 << 21) | 2
    words = [_lw(T9, 0x1C, A0), BEQZ, 0, JAL, 0, _lw(T9, 4, A0), _jr(T9), EPILOGUE]
    # the first load can reach the jump over the call on the path through it ($t9 is not kept)
    assert not register_jumps_are_tail_calls(words[:5] + [_jr(T9), EPILOGUE], {}, 0x08900000)


def test_register_call_whose_return_label_is_in_the_next_unit():
    # the recompiler writes `(void)rt.invoke_chained_call(...)` when the return address is not a label of its unit
    first = _unit("L_0C000000:\n    ctx.gpr[3] = (aot_mem.aot_load32(ctx.gpr[16] + static_cast<std::uint32_t>(0)));\n"
                  "    jump_target = ctx.gpr[3];\n    ctx.gpr[31] = (0x0C000008u);\n    ctx.pc = jump_target;\n"
                  "    (void)rt.invoke_chained_call(ctx, &aot_mem);\n    return;")
    second = "L_0C000008:\n" + _ret() + "\n}\n"
    e = extract_function(first, 0x0C000000, 0x0C000010, later_units=[second])
    assert e.unsupported == [] and e.calls == [None] and e.continuations == [0x0C000008]
    assert "equiv_orig_call(rt, ctx, jump_target); goto L_0C000008;" in e.code
    assert extract_function(first, 0x0C000000, 0x0C000008).unsupported  # the return label is not in the function


LOOP_UNIT = (FIXTURES / "unit_loop.cpp").read_text()


def test_registers_become_locals_written_back_around_every_call_and_exit():
    code = registers_as_locals(extract_function(UNIT, 0x0B002000, 0x0B002040).code)
    body = code.split("\n", 2)[2]
    declaration = code.split("\n")[1]
    assert declaration.strip().startswith("std::uint32_t gpr_2 = ctx.gpr[2], ")
    to_ctx = "ctx.gpr[2] = gpr_2; ctx.gpr[4] = gpr_4; ctx.gpr[5] = gpr_5; ctx.gpr[16] = gpr_16; " \
             "ctx.gpr[29] = gpr_29; ctx.gpr[31] = gpr_31;"
    from_ctx = "gpr_2 = ctx.gpr[2]; gpr_4 = ctx.gpr[4]; gpr_5 = ctx.gpr[5]; gpr_16 = ctx.gpr[16]; " \
               "gpr_29 = ctx.gpr[29]; gpr_31 = ctx.gpr[31];"
    assert f"{to_ctx} equiv_orig_call(rt, ctx, 0x0B000000u); {from_ctx} goto L_0B002018;" in body
    assert f"{{ {to_ctx} return; }}" in body
    # outside the copies, the body reads and writes only the locals
    assert "ctx.gpr[" not in body.replace(to_ctx, "").replace(from_ctx, "")
    assert "gpr_2 = (gpr_2 + gpr_16);" in body


def test_a_branch_condition_moves_past_a_delay_slot_that_leaves_its_registers():
    code = registers_as_locals(extract_function(LOOP_UNIT, 0x0B030000, 0x0B030028).code)
    assert "branch_taken" not in code
    assert ("    {\n    aot_mem.aot_store32(gpr_5 + static_cast<std::uint32_t>(-4), gpr_2);\n"
            "      if (gpr_4 != gpr_8) {") in code


def test_a_branch_condition_stays_when_the_delay_slot_writes_its_register():
    unit = LOOP_UNIT.replace("    aot_mem.aot_store32(ctx.gpr[5] + static_cast<std::uint32_t>(-4), ctx.gpr[2]);",
                             "    ctx.gpr[8] = (ctx.gpr[8] + static_cast<std::uint32_t>(4));")
    code = registers_as_locals(extract_function(unit, 0x0B030000, 0x0B030028).code)
    assert "{ const bool branch_taken = gpr_4 != gpr_8;" in code and "if (branch_taken) {" in code
    # a compound assignment is a write too, a comparison is not
    for delay, kept in (("gpr_8 += 4u;", True), ("gpr_80 = 1u;", False), ("gpr_9 = gpr_8 == 1u;", False)):
        text = code.replace("    gpr_8 = (gpr_8 + static_cast<std::uint32_t>(4));", "    " + delay)
        assert ("if (branch_taken) {" in inline_branch_conditions(text)) == kept, delay


def test_a_body_using_another_context_member_keeps_its_registers_in_ctx():
    code = extract_function(UNIT, 0x0B002000, 0x0B002040).code
    unknown = code.replace("    ctx.gpr[16] = (ctx.gpr[4] + 0u);", "    ctx.gpr[16] = ctx.add_trap(4u, 5u);")
    assert registers_as_locals(unknown) == unknown
    computed = code.replace("    ctx.gpr[16] = (ctx.gpr[4] + 0u);", "    ctx.gpr[16] = ctx.gpr[jump_target & 31u];")
    assert registers_as_locals(computed) == computed


# --- a function with a jump table and a virtual tail call (08B114CC): each `jr` is told apart ---------------------------

def test_register_jump_kinds_tell_a_table_jump_from_a_tail_call():
    # lw a0, %lo(table)(at); jr a0 (a table); lw t9, 0x24(v0); jr t9 (a virtual tail call)
    words = [_lw(A0, 0x1234, AT), _jr(A0), 0, _lw(V0, 0, A0), _lw(T9, 0x24, V0), _jr(T9), EPILOGUE]
    assert register_jump_kinds(words, {0: R_MIPS_LO16}, 0x08900000) == [False, True]
    assert not register_jumps_are_tail_calls(words, {0: R_MIPS_LO16}, 0x08900000)  # as before: not every jr is one


MIXED_UNIT = _unit(TABLE_UNIT.rsplit("}\n", 1)[0].replace(
    "L_0C000020:\n    ctx.gpr[2] = 2u;\n" + _ret(),
    "L_0C000020:\n    ctx.gpr[25] = (aot_mem.aot_load32(ctx.gpr[2] + static_cast<std::uint32_t>(36)));\n"
    "    jump_target = ctx.gpr[25];\n    // nop\n    local_pc = jump_target;\n"
    "    if (++local_transfers < 2048u) { entry_id = 0u; goto LOCAL_DISPATCH; }\n    ctx.pc = jump_target;\n    return;"))


def test_a_virtual_tail_call_beside_a_jump_table_is_a_tail_call_not_a_table_jump():
    e = extract_function(MIXED_UNIT, 0x0C000000, 0x0C000030, tables=TABLE, outside_is_tail=True,
                         tail_jumps=[False, True])
    assert e.unsupported == [], e.unsupported
    assert e.code.count("equiv: jump table") == 1          # only the real table's dispatch has the assertion
    assert "equiv_orig_call(rt, ctx, jump_target); return;" in e.code
    assert e.calls.count(None) == 1


def test_without_the_kinds_the_tail_call_beside_a_table_is_read_as_a_table_jump():
    e = extract_function(MIXED_UNIT, 0x0C000000, 0x0C000030, tables=TABLE, outside_is_tail=True)
    assert e.code.count("equiv: jump table") == 2           # the old reading: the fault this fixes


def test_a_jr_count_that_does_not_match_the_asm_is_unsupported():
    e = extract_function(MIXED_UNIT, 0x0C000000, 0x0C000030, tables=TABLE, outside_is_tail=True, tail_jumps=[False])
    assert any("register jump" in u for u in e.unsupported), e.unsupported
    e = extract_function(MIXED_UNIT, 0x0C000000, 0x0C000030, tables=TABLE, outside_is_tail=True,
                         tail_jumps=[False, True, True])
    assert any("register jump" in u for u in e.unsupported), e.unsupported
