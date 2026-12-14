"""tools.equiv.fuzz_transform: the fuzz copy of a tools.equiv harness and of runtime.hpp (spec 2026-12-14)."""
from pathlib import Path

import pytest

from tools import equiv
from tools.equiv.extract import extract_function
from tools.equiv.fuzz_transform import (FormatChanged, infeasible_branch_lines, spill_offsets, transform_harness,
                                        transform_runtime)
from tools.equiv.harness import make_harness

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"


def calls_harness():
    original = extract_function((FIXTURES / "unit_idioms.cpp").read_text(), 0x0B002000, 0x0B002040)
    return make_harness(original, "func_0B002000", "gt::game::fixture_pair", "Word", 0x0B002000, 0x0B002040)


def leaf_harness():
    original = extract_function((FIXTURES / "unit_loop.cpp").read_text(), 0x0B030000, 0x0B030028)
    return make_harness(original, "func_0B030000", "gt::game::fixture_loop", "Word", 0x0B030000, 0x0B030028)


def test_transform_removes_symbolic_bases():
    text = transform_harness(calls_harness())
    assert "base_all" not in text
    assert "equiv::bases[0] =" not in text  # the extern definition stays: nothing reads it
    assert "exit_probe" not in text
    assert "raw_word(probe" not in text
    assert "__VERIFIER_assume(equiv::index_of(probe[k])" not in text


def test_transform_call_compares():
    text = transform_harness(calls_harness())
    assert text.count("equiv_fuzz_snapshot(k, *rt.mem.ram, ctx.gpr[29]);") == 1
    assert text.count("equiv_fuzz_compare(k, *rt.mem.ram, callee.gpr[29]);") == 1
    assert text.count("equiv_fuzz_compare_exit(mo, md);") == 1


def test_transform_entry_sp_and_phase():
    text = transform_harness(calls_harness())
    assert "c0.gpr[29] = equiv_fuzz_sp();" in text and "c0.gpr[29] = __VERIFIER_nondet_uint();" not in text
    assert text.index("equiv_fuzz_phase(2);") < text.index("psprecomp::AllegrexContext cd = c0;")
    assert text.index("equiv_fuzz_phase(2);") > text.index("original_0B002000(ro, co);")


def test_transform_renames_main():
    text = transform_harness(calls_harness())
    assert "int equiv_harness_main() {" in text and "int main()" not in text


def test_transform_emits_spill_table_and_reset():
    text = transform_harness(calls_harness())
    assert "const std::uint32_t equiv_fuzz_spill[] = {8u, 12u};" in text
    assert "const unsigned equiv_fuzz_nspill = 2u;" in text
    reset = text[text.index("void equiv_fuzz_reset_harness() {"):]
    for name in ("ko = 0u;", "kd = 0u;", "equiv_explicit_args = 0u;", "equiv_explicit_fargs = 0u;",
                 "std::memset(d_last, 0, sizeof d_last);", "std::memset(d_flast, 0, sizeof d_flast);"):
        assert name in reset


def test_transform_leaf_harness():
    text = transform_harness(leaf_harness())
    assert "equiv_fuzz_compare_exit(mo, md);" in text
    assert "const std::uint32_t equiv_fuzz_spill[] = {0u};" in text
    assert "const unsigned equiv_fuzz_nspill = 0u;" in text


def test_spill_offsets():
    assert spill_offsets(calls_harness()) == [8, 12]
    assert spill_offsets(leaf_harness()) == []


def test_format_change_raises():
    text = calls_harness().replace('"equiv: memory at exit"', '"equiv: memory at the end"')
    with pytest.raises(FormatChanged, match="exit memory check"):
        transform_harness(text)


def test_anchor_matching_twice_raises():
    text = calls_harness()
    twice = text.replace("psprecomp::AllegrexContext cd = c0;",
                         "psprecomp::AllegrexContext cd = c0;\n    psprecomp::AllegrexContext cd = c0;")
    with pytest.raises(FormatChanged, match="decompiled run start"):
        transform_harness(twice)


def test_transform_runtime():
    text = transform_runtime((equiv.INCLUDE_DIR / "psprecomp" / "runtime.hpp").read_text())
    assert text.count("equiv_fuzz_base(epoch, w)") == 2
    assert "bases[epoch][w]" not in text
    store = "stamp[w] = static_cast<std::uint16_t>(epoch + 1u);\n        equiv_fuzz_touch(stamp, w);"
    assert text.count(store) == 1
    assert "std::uint32_t equiv_fuzz_base(unsigned epoch, std::uint32_t w);" in text
    # the harness's own raw accesses (spill slots at a call) check the address natively: ESBMC reads past its array
    assert "if (index_of(a) >= kRamSize) equiv_fuzz_outside(a);" in text
    assert "[[noreturn]] void equiv_fuzz_outside(std::uint32_t address);" in text


def test_transform_runtime_format_change_raises():
    with pytest.raises(FormatChanged, match="lazy base read"):
        transform_runtime("namespace equiv {\n}\n")


SC_RETRY = """L_1:
    gpr_2 = (1u);
    { const bool branch_taken = gpr_2 == 0u;
    gpr_2 = (0u + static_cast<std::uint32_t>(1));
      if (branch_taken) {
          goto L_1;
      }
"""


def test_infeasible_sc_pattern():
    assert infeasible_branch_lines(SC_RETRY) == {5}
    assert infeasible_branch_lines(SC_RETRY.replace("gpr_2 = (1u);", "gpr_2 = (gpr_4);")) == set()


def test_infeasible_sc_pattern_with_comment_between():
    text = SC_RETRY.replace("    { const bool", "    // nop\n    { const bool")
    assert infeasible_branch_lines(text) == {6}


SC_RETRY_DIRECT = """L_088B058C:
    gpr_5 = (aot_mem.aot_load32(gpr_3 + static_cast<std::uint32_t>(0)));
    gpr_2 = (1u);
    {
    // nop
      if (gpr_2 == 0u) {
          goto L_088B058C;
      }
"""


def test_infeasible_sc_pattern_direct_test():
    assert infeasible_branch_lines(SC_RETRY_DIRECT) == {6}
    rewritten = SC_RETRY_DIRECT.replace("    // nop\n", "    gpr_2 = (gpr_5);\n")
    assert infeasible_branch_lines(rewritten) == set()
