"""tools.equiv.harness: the product program comparing the original and the decompiled function."""
import subprocess
from pathlib import Path

import pytest

from tools import equiv
from tools.equiv.extract import extract_function
from tools.equiv.harness import make_harness

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"
REPO = Path(__file__).resolve().parents[2]
UNIT = (FIXTURES / "unit_idioms.cpp").read_text()
START, END = 0x0B002000, 0x0B002040
ORIGINAL = extract_function(UNIT, START, END)


def harness(kind="Word", sabotage=False):
    return make_harness(ORIGINAL, "func_0B002000", "gt::game::fixture_pair", kind, START, END, sabotage=sabotage)


def test_word_kind_compares_v0_not_v1():
    text = harness("Word")
    assert "co.gpr[2] == cd.gpr[2]" in text
    assert "co.gpr[3] == cd.gpr[3]" not in text


def test_doubleword_compares_v0_and_v1():
    text = harness("DoubleWord")
    assert "co.gpr[2] == cd.gpr[2]" in text and "co.gpr[3] == cd.gpr[3]" in text


def test_float_compares_f0_bits():
    text = harness("Float")
    assert "same_float(co.fpr[0], cd.fpr[0])" in text
    assert "return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);" in text
    assert "a != a" not in text  # two NaNs are equal only with the same bits (floats are bit vectors: --fp2bv)
    assert "co.gpr[2] == cd.gpr[2]" not in text


def test_void_compares_no_return_register():
    text = harness("Void")
    assert "co.gpr[2] == cd.gpr[2]" not in text and "co.fpr[0]" not in text


def test_unknown_kind_is_refused():
    with pytest.raises(ValueError):
        harness("Quad")


def test_callee_saved_and_sp_fp_ra_always_compared():
    for kind in ("Void", "Word", "DoubleWord", "Float"):
        text = harness(kind)
        for register in (16, 17, 18, 19, 20, 21, 22, 23, 29, 30, 31):
            assert f"co.gpr[{register}] == cd.gpr[{register}]" in text


def test_ram_check_uses_one_symbolic_address_above_entry_sp():
    text = harness()
    assert "const std::uint32_t exit_probe = __VERIFIER_nondet_uint();" in text
    assert "__VERIFIER_assume(equiv::index_of(exit_probe) - equiv::dead_lo >= equiv::dead_hi - equiv::dead_lo);" in text
    assert "mo.raw_word(exit_probe) == md.raw_word(exit_probe)" in text


def test_entry_ra_assumed_outside_function():
    assert "__VERIFIER_assume(entry_ra - 0x0B002000u >= 64u);" in harness()


def test_oracle_shares_results_and_gives_each_run_its_own_temporaries():
    text = harness()
    original = text[text.index("void equiv_orig_call"):text.index("gt::GuestResult equiv_decomp_call")]
    decompiled = text[text.index("gt::GuestResult equiv_decomp_call"):text.index("int main()")]
    assert "ctx.gpr[2] = (r_keep[k] & 1u) ? ctx.gpr[2] : r_v0[k];" in original and "r_v1[k]" in decompiled
    assert "ctx.vfpu[0] = r_vfpu[k][0] = __VERIFIER_nondet_float();" in original
    assert "callee.vfpu[0] = r_vfpu[k][0];" in decompiled
    assert "ctx.gpr[8] = o_fresh[k][4] = __VERIFIER_nondet_uint();" in original
    assert "ctx.gpr[24] = __VERIFIER_nondet_uint();" in original
    assert "nondet" not in decompiled.replace("__VERIFIER_assume", "")


def test_spill_slots_kept_across_calls_and_out_of_the_call_probe():
    text = harness()
    assert "const std::uint32_t keep0 = raw32(m, sp + 8u);" in text and "put32(m, sp + 12u, keep1);" in text
    assert "__VERIFIER_assume(equiv::index_of(probe[k]) - equiv::index_of(ctx.gpr[29] + 8u) >= 4u);" in text
    assert "__VERIFIER_assume(equiv::index_of(probe[k]) < equiv::kRamSize);" in text


def test_sabotage_flips_s0_at_decompiled_entry():
    assert "#define EQUIV_SABOTAGE" not in harness()
    text = harness(sabotage=True)
    assert "#define EQUIV_SABOTAGE" in text
    assert text.index("cd.gpr[16] ^= 1u;") < text.index("gt::game::fixture_pair::func_0B002000(rd, cd);")


def esbmc(tmp_path, *defines, program=None):
    source = tmp_path / "harness.cpp"
    source.write_text(f'#include "{FIXTURES / "decomp_pair.cpp"}"\n' + (program or ORIGINAL.code + harness()))
    result = subprocess.run(
        [str(equiv.ESBMC), str(source), "--std", "c++20", "-I", str(equiv.INCLUDE_DIR), "-I", str(REPO / "include"),
         "-I", str(equiv.RECOMP_INCLUDE_DIR), "-DEQUIV_RAM_BITS=20", *defines, "--unwind", "16",
         "--no-unwinding-assertions", "--no-bounds-check", "--no-pointer-check", "--no-div-by-zero-check",
         "--no-align-check", "--fp2bv", "--result-only"], capture_output=True, text=True, timeout=600)
    output = result.stdout + result.stderr
    assert "VERIFICATION" in output, output[-3000:]
    return "VERIFICATION SUCCESSFUL" in output


needs_esbmc = pytest.mark.skipif(not (equiv.ESBMC.exists() and equiv.RECOMP_INCLUDE_DIR.is_dir()),
                                 reason="ESBMC or lcs-recomp missing")


@needs_esbmc
def test_equal_pair_is_proven(tmp_path):
    assert esbmc(tmp_path)


@needs_esbmc
def test_sabotaged_pair_is_different(tmp_path):
    assert not esbmc(tmp_path, "-DEQUIV_SABOTAGE")


@needs_esbmc
def test_end_of_both_runs_is_reachable(tmp_path):
    assert not esbmc(tmp_path, "-DEQUIV_REACH")


@needs_esbmc
def test_wrong_argument_is_different(tmp_path):
    assert not esbmc(tmp_path, "-DFIXTURE_WRONG_ARGUMENT")


@needs_esbmc
def test_an_explicit_argument_equal_to_the_registers_old_value_is_compared(tmp_path):
    # Review I1: an argument the decompiled call passes explicitly is compared even when its value equals what the
    # register held at entry or at the previous call (f(a); g(a) where the original does f(a); g(b)).
    assert not esbmc(tmp_path, "-DFIXTURE_ENTRY_ARGUMENT")


@needs_esbmc
def test_a_decompiled_read_of_free_stack_it_never_wrote_is_different(tmp_path):
    # Review I6: the original's precondition (no live data in free stack) is checked on the decompiled run, not assumed:
    # assumed, it pruned every path that read an uninitialised local and hid the bug.
    assert not esbmc(tmp_path, "-DFIXTURE_READS_FREE_STACK")


@needs_esbmc
def test_a_decompiled_read_outside_ram_is_different(tmp_path):
    assert not esbmc(tmp_path, "-DFIXTURE_READS_OUTSIDE_RAM")


@needs_esbmc
def test_store_seen_by_the_callee_is_different(tmp_path):
    assert not esbmc(tmp_path, "-DFIXTURE_STORE_BEFORE_CALL")


def test_call_bound_is_asserted_only_in_the_complete_run():
    text = harness()
    bound = text.index('assert(k < K && "equiv: call bound");')
    assert text.rfind("#ifdef EQUIV_COMPLETE", 0, bound) > text.rfind("#endif", 0, bound)
    assert "__VERIFIER_assume(k < K);" in text


def test_every_equality_is_a_numbered_check_for_bisection():
    import re
    text = harness()
    checks = re.findall(r'EQUIV_CHECK\((\d+), .*"(equiv: [^"]*)"\);', text)
    ids = sorted({int(n) for n, _ in checks})
    assert ids == list(range(len(ids)))  # dense, from 0
    assert all(not re.match(r"\s*assert\(", line) or "call bound" in line or "end reached" in line
               for line in text.splitlines())
    by_message = {message: int(n) for n, message in checks}
    assert by_message["equiv: vfpu 0"] == by_message["equiv: vfpu 127"]  # the VFPU is one check
    assert "#define EQUIV_CHECK(id, condition, message) if ((id) >= EQUIV_ONLY_LO && (id) < EQUIV_ONLY_HI)" in text


def test_an_argument_register_counts_only_when_both_runs_set_it_since_the_last_call():
    text = harness()
    original = text[text.index("void equiv_orig_call"):text.index("gt::GuestResult equiv_decomp_call")]
    decompiled = text[text.index("gt::GuestResult equiv_decomp_call"):text.index("int main()")]
    assert "o_unset[k][1] = k > 0u && ctx.gpr[5] == o_fresh[k - 1u][1];" in original
    assert ("const bool d_unset1 = !(equiv_explicit_args & 2u) && (typed || (k == 0u ? callee.gpr[5] == d_entry[1]"
            " : callee.gpr[5] == d_last[1]));") in decompiled
    assert '(o_unset[k][1] || d_unset1 || callee.gpr[5] == o_args[k][1]), "equiv: a1 at call"' in decompiled
    assert "d_last[1] = callee.gpr[5];" in decompiled
    assert '(o_funset[k][0] || d_funset0 || same_float(callee.fpr[12], o_fargs[k][0])), "equiv: f12 at call"' in decompiled
    assert "argument_count" not in text


@needs_esbmc
def test_scratch_the_original_leaves_in_an_unpassed_register_is_not_a_difference(tmp_path):
    original = extract_function(UNIT, 0x0B00C000, 0x0B00C040)
    assert original.unsupported == []
    text = make_harness(original, "func_0B00C000", "gt::game::fixture_pair", "Word", 0x0B00C000, 0x0B00C040)
    assert esbmc(tmp_path, program=original.code + text)


@needs_esbmc
def test_a_pass_through_register_the_decompiled_side_overwrites_is_different(tmp_path):
    # the original hands its entry $a1 on untouched (it may be an argument); the decompiled side clobbers it
    assert not esbmc(tmp_path, "-DFIXTURE_SCRATCH_A1")


def test_original_spill_slots_are_off_limits_to_data_accesses():
    text = harness()
    assert "mo.protect_lo = equiv::index_of(entry_sp - 16u + 8u);" in text
    assert "mo.protect_hi = equiv::index_of(entry_sp - 16u + 16u);" in text
    assert "md.protect_lo" not in text


@needs_esbmc
def test_a_pointer_into_the_original_spill_slots_is_not_an_input(tmp_path):
    original = extract_function(UNIT, 0x0B00D000, 0x0B00D040)
    text = make_harness(original, "func_0B00D000", "gt::game::fixture_pair", "Word", 0x0B00D000, 0x0B00D040)
    assert esbmc(tmp_path, program=original.code + text)


def test_vfpu_left_out_when_neither_side_touches_it():
    text = make_harness(ORIGINAL, "func_0B002000", "gt::game::fixture_pair", "Word", START, END, model_vfpu=False)
    assert "vfpu" not in text.replace("model_vfpu", "")  # no fresh state, no comparison
    assert "vfpu" in harness()  # the default models it


def test_a_misaligned_access_is_a_precondition_only_in_the_original_run():
    text = harness()
    assert "ro.mem.faults_are_preconditions = true;" in text and "rd.mem.faults_are_preconditions" not in text


def test_the_call_bound_is_a_macro_the_harness_is_ready_for_up_to_max_calls():
    from tools.equiv.harness import MAX_CALLS
    header = (equiv.INCLUDE_DIR / "psprecomp" / "runtime.hpp").read_text()
    assert "#define EQUIV_MAX_CALLS 16" in header and "constexpr unsigned kMaxCalls = EQUIV_MAX_CALLS;" in header
    assert MAX_CALLS >= 64  # func_0881B40C makes 33 calls
    text = harness()
    last = text.index(f"probe[{MAX_CALLS - 1}] = __VERIFIER_nondet_uint();")
    assert text.rfind(f"#if EQUIV_MAX_CALLS > {MAX_CALLS - 1}", 0, last) > text.rfind("#endif", 0, last)
    assert f"equiv::bases[{MAX_CALLS}] = base_all[{MAX_CALLS}];" in text


def test_the_ram_of_every_epoch_is_a_row_of_one_object():
    # With one array per epoch, a read through bases[epoch] could point to any of up to 65 objects for the checker
    # (the elements of the pointer array share their targets), so every read became a choice over all of them; as
    # rows of one object it is an index (0888ACDC at unwind 32 / 64 calls: peak 6.0 GB -> 1.7 GB, same verdict).
    text = harness()
    assert "std::uint32_t base_all[EQUIV_MAX_CALLS + 1][equiv::kRamWords];" in text
    assert "equiv::bases[0] = base_all[0];" in text
    assert "std::uint32_t base0[" not in text


# ---- a callee that leaves a result register alone (a `jr $ra` stub) ----
STUB_START, STUB_END = 0x0B010000, 0x0B010040


def stub_program(kind="DoubleWord", masks=None):
    original = extract_function(UNIT, STUB_START, STUB_END)
    assert original.unsupported == []
    masks = {0x0B000100: 15} if masks is None else masks  # the callee, as tools.equiv.callees reads a `jr $ra` stub
    text = make_harness(original, "func_0B010000", "gt::game::fixture_pair", kind, STUB_START, STUB_END,
                        keep_masks=masks)
    return original.code + text


def test_a_callee_may_leave_each_result_register_as_the_caller_had_it():
    text = harness()
    original = text[text.index("void equiv_orig_call"):text.index("gt::GuestResult equiv_decomp_call")]
    decompiled = text[text.index("gt::GuestResult equiv_decomp_call"):text.index("int main()")]
    assert "r_keep[k] = __VERIFIER_nondet_uint() & keep_allowed(target);" in original
    assert "ctx.gpr[2] = (r_keep[k] & 1u) ? ctx.gpr[2] : r_v0[k];" in original
    assert "ctx.gpr[3] = (r_keep[k] & 2u) ? ctx.gpr[3] : r_v1[k];" in original
    assert "ctx.gpr[5] = o_fresh[k][1] = (r_keep[k] & 4u) ? ctx.gpr[5] : r_a1[k];" in original
    assert "ctx.fpr[0] = (r_keep[k] & 8u) ? ctx.fpr[0] : r_f0[k];" in original
    assert "(r_keep[k] & 1u) ? callee.gpr[2] : r_v0[k]" in decompiled
    assert "(r_keep[k] & 8u) ? callee.fpr[0] : r_f0[k]" in decompiled


@needs_esbmc
def test_the_stub_pair_is_proven(tmp_path):
    assert esbmc(tmp_path, program=stub_program())


@needs_esbmc
def test_a_result_register_the_callee_may_leave_alone_but_the_decompiled_side_never_loaded_is_different(tmp_path):
    # The original loads v0 before the call and returns what the callee leaves; the decompiled side forgets the load.
    # With a callee modelled as always writing v0 the two returned the same fresh value: PROVEN, and the game (where
    # the callee is a stub that leaves v0 alone) mismatched (0x088E6E14, 2026-12-08).
    assert not esbmc(tmp_path, "-DFIXTURE_STALE_V0", program=stub_program())


@needs_esbmc
def test_the_same_for_v1(tmp_path):
    assert not esbmc(tmp_path, "-DFIXTURE_STALE_V1", program=stub_program())


def test_the_callee_saved_floats_are_compared_at_exit_as_one_check():
    import re
    text = harness()
    assert 'same_float(co.fpr[20], cd.fpr[20]), "equiv: fpr 20"' in text
    assert 'same_float(co.fpr[31], cd.fpr[31]), "equiv: fpr 31"' in text
    checks = dict((message, int(n)) for n, message in re.findall(r'EQUIV_CHECK\((\d+), .*"(equiv: [^"]*)"\);', text))
    assert checks["equiv: fpr 20"] == checks["equiv: fpr 31"]


@needs_esbmc
def test_a_callee_saved_float_the_decompiled_side_leaves_changed_is_different(tmp_path):
    assert not esbmc(tmp_path, "-DFIXTURE_CLOBBER_F20")


def test_only_the_registered_callees_may_leave_a_register_alone():
    text = make_harness(ORIGINAL, "func_0B002000", "gt::game::fixture_pair", "Word", START, END,
                        keep_masks={0x0B000000: 5})
    assert "case 0x0B000000u: return 5u;" in text and "default: return 0u;" in text
    assert text.index("unsigned keep_allowed") < text.index("void equiv_orig_call")
    assert "case 0x" not in harness()  # no mask known: every callee writes them


@needs_esbmc
def test_a_callee_that_writes_v0_makes_a_draft_that_never_loaded_it_equal_the_original(tmp_path):
    # Precision: without the callee's asm every callee writes v0, so the stale pre-call v0 does not matter.
    assert esbmc(tmp_path, "-DFIXTURE_STALE_V0", program=stub_program(masks={}))


@needs_esbmc
def test_the_virtual_call_pattern_is_proven_although_the_pre_call_v0_differs(tmp_path):
    # `lw v0, 0x18(v1); jalr v0; ... v0 after`: the original's v0 before the call is the function pointer, the draft's is
    # not. The target is dynamic, so no callee is known to leave v0 alone: PROVEN (the always-keep model said DIFFERENT).
    original = extract_function(UNIT, 0x0B011000, 0x0B011040)
    assert original.unsupported == []
    text = make_harness(original, "func_0B011000", "gt::game::fixture_pair", "Word", 0x0B011000, 0x0B011040)
    assert esbmc(tmp_path, program=original.code + text)
