"""tools.equiv.extract: one game function out of a recompiled unit, with calls routed to the equivalence oracle."""
import re
import subprocess
from pathlib import Path

import pytest

from tools import equiv
from tools.equiv.extract import extract_function, find_unit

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
