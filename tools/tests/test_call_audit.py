"""Tests for tools/call_audit.py (spec docs/superpowers/specs/2026-11-26-call-arity-audit-design.md)."""

from pathlib import Path

import pytest

from tools import call_audit as ca
from tools.platform_table import read_table

BASE = 0x08804000  # runtime = ELF vaddr + BASE


def addiu(rt, rs, imm):
    return (0x09 << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)


def addu(rd, rs, rt):
    return (rs << 21) | (rt << 16) | (rd << 11) | 0x21


def lw(rt, off, base):
    return (0x23 << 26) | (base << 21) | (rt << 16) | (off & 0xFFFF)


def jal(runtime):
    return (0x03 << 26) | (((runtime - BASE) >> 2) & 0x03FFFFFF)


def j(runtime):
    return (0x02 << 26) | (((runtime - BASE) >> 2) & 0x03FFFFFF)


JR_RA = (31 << 21) | 0x08
NOP = 0
A0, A1, A2, A3, T0, S0, S1, V0 = 4, 5, 6, 7, 8, 16, 17, 2


def words_of_map(functions):
    return lambda address: functions.get(address)


# --- register use ---------------------------------------------------------------------------------------------------------

def test_reads_writes_of_common_instructions():
    assert ca.reads_writes(addu(V0, A0, A1)) == ({A0, A1}, {V0})
    assert ca.reads_writes(addiu(A1, S0, 8)) == ({S0}, {A1})
    assert ca.reads_writes(lw(A0, 4, S1)) == ({S1}, {A0})
    store = (0x2B << 26) | (S0 << 21) | (A2 << 16)
    assert ca.reads_writes(store) == ({S0, A2}, set())
    assert ca.reads_writes(JR_RA) == ({31}, set())
    assert ca.reads_writes(jal(0x08900000)) == (set(), {31})
    lui = (0x0F << 26) | (A0 << 16) | 0x1234
    assert ca.reads_writes(lui) == (set(), {A0})


def test_reads_writes_of_less_common_encodings():
    sll = (A1 << 16) | (A0 << 11)                       # sll a0, a1, 0
    assert ca.reads_writes(sll) == ({A1}, {A0})
    assert ca.reads_writes((A0 << 21) | (A1 << 16) | 0x18) == ({A0, A1}, set())          # mult a0, a1
    assert ca.reads_writes((V0 << 11) | 0x10) == (set(), {V0})                          # mfhi v0
    assert ca.reads_writes((0x01 << 26) | (A2 << 21)) == ({A2}, set())                  # bltz a2
    assert ca.reads_writes((0x06 << 26) | (A3 << 21)) == ({A3}, set())                  # blez a3
    assert ca.reads_writes((0x04 << 26) | (A0 << 21) | (A1 << 16)) == ({A0, A1}, set())  # beq a0, a1
    assert ca.reads_writes((0x22 << 26) | (S0 << 21) | (A0 << 16)) == ({S0, A0}, {A0})   # lwl a0, 0(s0)
    assert ca.reads_writes((0x11 << 26) | (0 << 21) | (A0 << 16)) == (set(), {A0})      # mfc1 a0
    assert ca.reads_writes((0x11 << 26) | (4 << 21) | (A0 << 16)) == ({A0}, set())      # mtc1 a0
    assert ca.reads_writes((0x31 << 26) | (S0 << 21)) == ({S0}, set())                  # lwc1 f0, 0(s0)
    assert ca.reads_writes((0x1F << 26) | (A0 << 21) | (A1 << 16)) == ({A0}, {A1})      # ext a1, a0
    assert ca.reads_writes((0x1F << 26) | (A0 << 21) | (A1 << 16) | 4) == ({A0, A1}, {A1})  # ins a1, a0
    assert ca.reads_writes((0x1F << 26) | (A1 << 16) | (V0 << 11) | 0x20) == ({A1}, {V0})  # seb v0, a1
    assert ca.reads_writes((0x12 << 26) | (3 << 21) | (A0 << 16)) == (set(), {A0})      # mfv a0
    assert ca.reads_writes((0x12 << 26) | (7 << 21) | (A0 << 16)) == ({A0}, set())      # mtv a0
    assert ca.reads_writes((0x34 << 26) | (A0 << 21)) == (set(), set())                 # a VFPU op: no GPR
    assert ca.reads_writes((0x36 << 26) | (S0 << 21)) == ({S0}, set())                  # lv.q: base register
    assert ca.reads_writes((0x30 << 26) | (V0 << 21) | (A1 << 16)) == ({V0}, {A1})      # ll a1, 0(v0)
    assert ca.reads_writes((0x38 << 26) | (V0 << 21) | (A1 << 16)) == ({V0, A1}, {A1})  # sc a1, 0(v0)


# --- callee parameters ----------------------------------------------------------------------------------------------------

def test_callee_parameters_are_registers_read_before_written():
    callee = 0x08900000
    funcs = {callee: [addu(V0, A0, A1), JR_RA, NOP]}
    assert ca.callee_params(callee, words_of_map(funcs)) == frozenset({A0, A1})


def test_a_written_register_is_not_a_parameter():
    callee = 0x08900000
    funcs = {callee: [addiu(A1, 0, 5), addu(V0, A0, A1), JR_RA, NOP]}
    assert ca.callee_params(callee, words_of_map(funcs)) == frozenset({A0})


def test_parameters_pass_through_to_a_nested_call_and_a_tail_call():
    inner, middle, tail = 0x08900000, 0x08900100, 0x08900200
    funcs = {inner: [addu(V0, A2, 0), JR_RA, NOP],
             middle: [jal(inner), NOP, JR_RA, NOP],
             tail: [j(inner), NOP]}
    assert ca.callee_params(middle, words_of_map(funcs)) == frozenset({A2})
    assert ca.callee_params(tail, words_of_map(funcs)) == frozenset({A2})


def test_a_register_read_after_a_call_is_not_a_parameter():
    callee, other = 0x08900000, 0x08900100
    funcs = {callee: [jal(other), NOP, addu(V0, A0, 0), JR_RA, NOP], other: [JR_RA, NOP]}
    assert ca.callee_params(callee, words_of_map(funcs)) == frozenset()   # a0 is clobbered by the call


def test_unknown_or_recursive_callees_do_not_loop():
    a, b = 0x08900000, 0x08900100
    funcs = {a: [addu(V0, A0, 0), jal(b), NOP, JR_RA, NOP], b: [jal(a), NOP, JR_RA, NOP]}
    assert ca.callee_params(a, words_of_map(funcs)) == frozenset({A0})
    assert ca.callee_params(0x08A00000, words_of_map(funcs)) == frozenset(ca.ARGS[:2])   # unknown: reads a0-a1


def test_a_tail_call_to_an_import_stub_reads_what_the_wrapper_did_not_write():
    wrapper = 0x08900000
    funcs = {wrapper: [addiu(A1, 0, 0), j(0x08C7A988), NOP]}                      # the stub has no asm here
    assert ca.callee_params(wrapper, words_of_map(funcs)) == frozenset({A0})


# --- caller windows -------------------------------------------------------------------------------------------------------

def test_call_sites_record_argument_registers_written_since_the_previous_call():
    t1, t2 = 0x08900000, 0x08900100
    words = [addiu(A1, S0, 8), jal(t1), addiu(A0, S1, 0),   # a1 before, a0 in the delay slot
             addiu(A2, 0, 1), jal(t2), NOP]                 # only a2 counts for t2
    assert ca.call_sites(words) == [(t1, frozenset({A0, A1})), (t2, frozenset({A2}))]


# --- C side ---------------------------------------------------------------------------------------------------------------

def test_c_calls_count_the_first_argument_list():
    body = ("call(rt, ctx, 0x08B2E2B8u);\n"
            "x = call(rt, ctx, 0x08B855E0u, {0x08CF6244u, frame.at(0x8u)});\n"
            "callf(rt, ctx, 0x08B71CE0u, {a}, {1.0f, 2.0f});\n"
            "call_virtual(rt, ctx, target, target, {object});\n")
    assert ca.c_calls(body) == [("call", 0x08B2E2B8, 0), ("call", 0x08B855E0, 2), ("callf", 0x08B71CE0, 1)]


def test_assigned_registers():
    assert ca.assigned_regs("G[5] = 1u; ctx.gpr[6] = G[2]; if (G[7] == 0u) {}") == {5, 6}


def test_function_bodies_one_line_and_multi_line():
    source = ("void func_08800010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; }\n"
              "void func_08800020(Runtime &rt, AllegrexContext &ctx) {\n    call(rt, ctx, 0x08900000u);\n}\n")
    bodies = ca.function_bodies(source)
    assert set(bodies) == {0x08800010, 0x08800020}
    assert "call(rt, ctx, 0x08900000u)" in bodies[0x08800020]


def test_v0_only_helpers_are_found_from_their_definitions():
    source = ("u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {\n"
              "    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);\n    return ctx.gpr[2];\n}\n"
              "GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {\n"
              "    const GuestResult result = call_guest(rt, ctx, target, arguments, {});\n"
              "    ctx.gpr[3] = result.v1;\n    return result;\n}\n")
    assert ca.v0_only_helpers(source) == {"call"}


# --- the two rules --------------------------------------------------------------------------------------------------------

CALLER = 0x08800100
TARGET = 0x08900000


def _funcs(caller_words):
    return words_of_map({CALLER: caller_words, TARGET: [addu(V0, A0, A1), JR_RA, NOP]})


def test_missing_argument_is_reported():
    words = [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP]
    body = "call(rt, ctx, 0x08900000u, {0x44u});"
    assert ca.missing_arguments(CALLER, body, _funcs(words)) == [(TARGET, "a1", 1)]


def test_all_arguments_passed_is_clean():
    words = [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP]
    assert ca.missing_arguments(CALLER, "call(rt, ctx, 0x08900000u, {0x44u, s + 8u});", _funcs(words)) == []


def test_a_register_the_body_sets_itself_is_not_missing():
    words = [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP]
    assert ca.missing_arguments(CALLER, "G[5] = s + 8u; call(rt, ctx, 0x08900000u, {0x44u});", _funcs(words)) == []


def test_a_register_the_callee_does_not_read_is_not_missing():
    words = [addiu(A2, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP]
    assert ca.missing_arguments(CALLER, "call(rt, ctx, 0x08900000u, {0x44u});", _funcs(words)) == []


def test_lost_v1_after_a_v0_only_helper():
    body = "const u32 low = call(rt, ctx, 0x088D9C24u, {a});\nconst u32 high = ctx.gpr[3];\n"
    assert ca.lost_v1(body, {"call"}) == ["const u32 high = ctx.gpr[3];"]
    assert ca.lost_v1(body.replace("call(", "call_keep("), {"call"}) == []
    assert ca.lost_v1("call(rt, ctx, 0x1u);\nctx.gpr[3] = 4u;\nx = ctx.gpr[3];\n", {"call"}) == []


# --- command line ---------------------------------------------------------------------------------------------------------

def test_main_reports_and_exits_1(tmp_path, monkeypatch, capsys):
    src = tmp_path / "b.cpp"
    src.write_text("u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {\n"
                   "    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);\n    return ctx.gpr[2];\n}\n"
                   "void func_08800100(Runtime &rt, AllegrexContext &ctx) {\n"
                   "    call(rt, ctx, 0x08900000u, {0x44u});\n    u32 h = ctx.gpr[3];\n}\n")
    funcs = {CALLER: [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP],
             TARGET: [addu(V0, A0, A1), JR_RA, NOP]}
    monkeypatch.setattr(ca, "_load_words_of", lambda elf, tsv: words_of_map(funcs))
    assert ca.main([str(src)]) == 1
    out = capsys.readouterr().out
    assert "func_08800100 -> 0x08900000: asm sets a1 (the callee reads it), C passes 1" in out
    assert "func_08800100: reads v1 after a v0-only call: u32 h = ctx.gpr[3];" in out
    assert "call audit: 1 files, 2 findings" in out


def test_main_clean_exits_0(tmp_path, monkeypatch, capsys):
    src = tmp_path / "b.cpp"
    src.write_text("void func_08800100(Runtime &rt, AllegrexContext &ctx) {\n    call(rt, ctx, 0x08900000u, {1u, 2u});\n}\n")
    funcs = {CALLER: [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP],
             TARGET: [addu(V0, A0, A1), JR_RA, NOP]}
    monkeypatch.setattr(ca, "_load_words_of", lambda elf, tsv: words_of_map(funcs))
    assert ca.main([str(src)]) == 0
    assert "call audit: 1 files, 0 findings" in capsys.readouterr().out


@pytest.mark.needs_dump
def test_the_two_bugs_of_2026_11_26_are_found():
    elf, tsv = Path("extracted/EBOOT.elf"), Path("recomp/analysis/functions.tsv")
    if not elf.exists() or not tsv.exists():
        pytest.skip("needs the user's dump")
    words_of = ca._load_words_of(elf, tsv)
    hang = "const u32 low = call(rt, ctx, 0x088D9C24u, {s, h, n, m});\nwhile (1) { call(rt, ctx, 0x08B2E2B8u); }\n"
    assert (0x08B2E2B8, "a0", 0) in ca.missing_arguments(0x088D8918, hang, words_of)
    logo = "call(rt, ctx, 0x08B855E0u, {0x08CF6244u});\n"
    assert (0x08B855E0, "a1", 1) in ca.missing_arguments(0x08A17818, logo, words_of)


# --- precision (2026-11-26: the first run over src flagged 2,448 calls) ---------------------------------------------------

def test_family_helpers_are_not_calls_without_arguments():
    body = "fetch_singleton_string(rt, ctx, 0x0885D010u);\ncall(rt, ctx, 0x08900000u, {1u});"
    assert ca.c_calls(body) == [("call", 0x08900000, 1)]
    source = "u32 call_x(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {}\n"
    assert "call_x" in ca.call_helpers(source)
    assert ca.c_calls("call_x(rt, ctx, 0x08900000u, {1u});", ca.call_helpers(source)) == [("call_x", 0x08900000, 1)]


def test_a_register_set_before_a_branch_reaches_the_call_on_every_path():
    t1 = 0x08900000
    b = (0x04 << 26) | 1                                    # beq zero, zero, +1: the only way to index 3
    words = [addiu(A1, S0, 8), b, NOP, addiu(A2, 0, 1), jal(t1), NOP]
    assert ca.call_sites(words) == [(t1, frozenset({A1, A2}))]
    bne = (0x05 << 26) | (A0 << 21) | 1                     # bne a0, zero, +1: both ways set a1
    words = [addiu(A1, S0, 8), bne, NOP, addiu(A2, 0, 1), jal(t1), NOP]
    assert ca.call_sites(words) == [(t1, frozenset({A1, A2}))]


def test_the_shape_of_0x089AB6D8_a0_before_the_branch_and_a1_in_its_delay_slot():
    t1, t2 = 0x08900000, 0x08900100
    bnez_v0 = (0x05 << 26) | (V0 << 21) | 5                 # bnez v0, +5 -> index 7
    words = [addu(A0, S1, 0), bnez_v0, addu(A1, 29, 0),     # a0 = self; a1 = sp in the delay slot (both paths)
             jal(t1), addu(A0, S1, 0), JR_RA, NOP,          # not taken: t1(self, sp)
             jal(t2), NOP, JR_RA, NOP]                      # taken: t2(self, sp)
    assert ca.call_sites(words) == [(t1, frozenset({A0, A1})), (t2, frozenset({A0, A1}))]


def test_a_register_set_on_one_path_only_is_not_counted_at_the_join():
    t1 = 0x08900000
    bne = (0x05 << 26) | (A0 << 21) | 2                     # bne a0, zero, +2 -> index 3 (skips the a1 write)
    words = [bne, NOP, addiu(A1, S0, 8), addiu(A2, 0, 1), jal(t1), NOP]
    assert ca.call_sites(words) == [(t1, frozenset({A2}))]


def test_a_likely_branch_delay_slot_runs_only_when_taken():
    t1 = 0x08900000
    beql = (0x14 << 26) | (V0 << 21) | 1                    # beql v0, zero, +1 -> index 2; not taken skips index 1
    words = [beql, addiu(A1, S0, 8), jal(t1), NOP]
    assert ca.call_sites(words) == [(t1, frozenset())]


def test_a_jump_inside_the_function_carries_its_registers_to_the_target():
    t1 = 0x08900000
    here = 0x08900200                                                  # above the load base, as every function
    words = [addiu(A1, S0, 8), j(here + 16), NOP, NOP, jal(t1), NOP]   # j to its own 5th word
    assert ca.call_sites(words, here) == [(t1, frozenset({A1}))]
    assert ca.call_sites(words) == [(t1, frozenset())]                     # no address: the jump is a tail call


def test_an_argument_set_before_a_branch_and_omitted_by_the_c_is_reported():
    bnez_v0 = (0x05 << 26) | (V0 << 21) | 3                 # bnez v0, +3 -> index 5
    words = [addu(A0, S1, 0), bnez_v0, addu(A1, 29, 0), JR_RA, NOP, jal(TARGET), NOP, JR_RA, NOP]
    assert ca.missing_arguments(CALLER, "call(rt, ctx, 0x08900000u, {});", _funcs(words)) == [
        (TARGET, "a0", 0), (TARGET, "a1", 0)]


def test_a_spill_of_an_argument_to_the_stack_is_not_a_use():
    callee = 0x08900000
    spill = (0x2B << 26) | (29 << 21) | (A3 << 16) | 0x1C   # sw a3, 0x1C(sp)
    funcs = {callee: [spill, addu(V0, A0, 0), JR_RA, NOP]}
    assert ca.callee_params(callee, words_of_map(funcs)) == frozenset({A0})


def test_an_argument_list_with_a_nested_call_and_line_breaks():
    body = ("call(rt, ctx, 0x0887EE40u,\n     {self, call(rt, ctx, 0x08AC2900u, {frame.at(0x14u)}), load8(h + 0x50u),\n"
            "      load8(h + 0x51u)});\n")
    assert ca.c_calls(body) == [("call", 0x0887EE40, 4), ("call", 0x08AC2900, 1)]
    assert ca.c_calls("call(rt, ctx, 0x08900000u, {1u") == [("call", 0x08900000, 0)]   # unterminated: no list


def test_a_nested_call_to_an_unknown_function_reads_nothing_of_its_caller():
    callee = 0x08900000
    funcs = {callee: [addiu(A0, 0, 1), jal(0x08C7A988), NOP, JR_RA, NOP]}
    assert ca.callee_params(callee, words_of_map(funcs)) == frozenset()


def test_a_jump_inside_the_function_is_not_a_tail_call():
    callee = 0x08900000
    funcs = {callee: [j(callee + 12), NOP, NOP, addu(V0, A0, 0), JR_RA, NOP]}   # j to its own 4th word
    assert ca.callee_params(callee, words_of_map(funcs)) == frozenset({A0})


def test_calls_to_one_target_pair_in_order_when_the_counts_match():
    words = [jal(TARGET), addiu(A0, S0, 0),                       # first call: a0 only (a1 passed through)
             addiu(A1, S0, 0), jal(TARGET), addiu(A0, S1, 0x50), JR_RA, NOP]
    body = "call(rt, ctx, 0x08900000u, {first});\ncall(rt, ctx, 0x08900000u, {self + 0x50u, first});"
    assert ca.missing_arguments(CALLER, body, _funcs(words)) == []
    one_call = "call(rt, ctx, 0x08900000u, {first});"                # counts differ: the fewest is compared
    assert ca.missing_arguments(CALLER, one_call, _funcs(words)) == [(TARGET, "a1", 1)]


def test_registers_set_for_a_virtual_call_are_not_the_next_calls():
    jalr = (V0 << 21) | (31 << 11) | 0x09                        # jalr v0
    words = [lw(A0, 0x54, A0), jalr, addiu(A1, 0, 0), jal(TARGET), NOP, JR_RA, NOP]
    assert ca.call_sites(words) == [(TARGET, frozenset())]


def test_a_call_with_a_computed_target_ends_the_pending_v1():
    body = ("x = call(rt, ctx, 0x08900000u, {a});\n"
            "answer = call_virtual(rt, ctx, target, target, {holder});\n"
            "put(rt, frame.at(0x34u), ctx.gpr[3]);\n")
    assert ca.lost_v1(body, {"call"}) == []


# --- local helpers (2026-12-05: 0x0893769C called 0x089372C8 without a1 from inside a helper) ---------------------------

HELPER_SOURCE = ("void build(Runtime &rt, AllegrexContext &ctx, u32 size,\n           u32 install) {\n"
                 "    call(rt, ctx, 0x08900000u, {size});\n    call(rt, ctx, install, {size});\n}\n")


def test_local_helpers_are_found_with_their_parameters():
    helpers = ca.local_helpers(HELPER_SOURCE + "void func_08800100(Runtime &rt, AllegrexContext &ctx) { build(rt, ctx, 1u, 2u); }\n",
                               ca.CALL_HELPERS)
    assert list(helpers) == ["build"]
    assert helpers["build"][0] == ["size", "install"]


def test_a_helper_body_joins_its_caller_with_literal_arguments_in_place_of_parameters():
    helpers = ca.local_helpers(HELPER_SOURCE, ca.CALL_HELPERS)
    text = ca.expand_helpers("build(rt, ctx, n + 1u, 0x08A00000u);", helpers)
    assert "call(rt, ctx, 0x08900000u, {size});" in text
    assert "call(rt, ctx, 0x08A00000u, {size});" in text


def test_a_recursive_helper_is_expanded_once():
    source = "void walk(Runtime &rt, AllegrexContext &ctx, u32 n) {\n    walk(rt, ctx, n);\n    call(rt, ctx, 0x08900000u, {n});\n}\n"
    text = ca.expand_helpers("walk(rt, ctx, 3u);", ca.local_helpers(source, ca.CALL_HELPERS))
    assert text.count("call(rt, ctx, 0x08900000u") == 1


def test_main_audits_the_calls_a_helper_makes_for_its_caller(tmp_path, monkeypatch, capsys):
    src = tmp_path / "b.cpp"
    src.write_text(HELPER_SOURCE.replace("0x08900000u", "0x08900040u")
                   + "void func_08800100(Runtime &rt, AllegrexContext &ctx) { build(rt, ctx, 0x44u, 0x08900000u); }\n")
    funcs = {CALLER: [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP],
             TARGET: [addu(V0, A0, A1), JR_RA, NOP]}
    monkeypatch.setattr(ca, "_load_words_of", lambda elf, tsv: words_of_map(funcs))
    assert ca.main([str(src)]) == 1
    assert "func_08800100 -> 0x08900000: asm sets a1 (the callee reads it), C passes 1" in capsys.readouterr().out


def test_dead_switch_cases_of_an_expanded_helper_do_not_report(tmp_path, monkeypatch, capsys):
    # report_value (proven2/4) switches on an enum parameter: every case calls `report`, one with fewer arguments.
    src = tmp_path / "b.cpp"
    src.write_text("void report(Runtime &rt, AllegrexContext &ctx, u32 target, Kind kind) {\n"
                   "    switch (kind) {\n    case Kind::Two: call(rt, ctx, target, {1u, 2u}); break;\n"
                   "    case Kind::One: call(rt, ctx, target, {1u}); break;\n    }\n}\n"
                   "void func_08800100(Runtime &rt, AllegrexContext &ctx) { report(rt, ctx, 0x08900000u, Kind::Two); }\n")
    funcs = {CALLER: [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 0x44), JR_RA, NOP],
             TARGET: [addu(V0, A0, A1), JR_RA, NOP]}
    monkeypatch.setattr(ca, "_load_words_of", lambda elf, tsv: words_of_map(funcs))
    assert ca.main([str(src)]) == 0
    assert "0 findings" in capsys.readouterr().out


@pytest.mark.parametrize("signature", [
    "u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {",
    "inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,\n"
    "                              std::initializer_list<std::uint32_t> arguments) {",
    "static u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {",
])
def test_call_helpers_are_found_in_every_spelling_the_sources_use(signature):
    # 0x08938B0C lost t0 in a file whose helper names its types `psprecomp::Runtime`: the audit saw none of its calls (#1606).
    source = f"{signature}\n    return call_guest(rt, ctx, target, arguments);\n}}\n"
    assert "call_set" in ca.call_helpers(source)
    assert ca.v0_only_helpers(source) == {"call_set"}


def test_local_helpers_with_qualified_types_are_found():
    source = "static u32 pick(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 self) {\n    return call(rt, ctx, 0x08900000u, {self});\n}\n"
    assert ca.local_helpers(source, ca.CALL_HELPERS)["pick"][0] == ["self"]


def test_main_reports_an_argument_dropped_through_a_qualified_helper(tmp_path, monkeypatch, capsys):
    words = {CALLER: [addiu(T0, 0, 1), jal(TARGET), NOP, JR_RA, NOP], TARGET: [addu(V0, A0, T0), JR_RA, NOP]}
    monkeypatch.setattr(ca, "_load_words_of", lambda elf, tsv: words_of_map(words))
    path = tmp_path / "a.cpp"
    path.write_text("u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> a) {\n"
                    "    return call_guest(rt, ctx, target, a);\n}\n"
                    f"void func_{CALLER:08X}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {{\n"
                    f"    call_set(rt, ctx, 0x{TARGET:08X}u, {{ctx.gpr[4]}});\n}}\n")
    assert ca.main([str(path)]) == 1
    assert "asm sets t0" in capsys.readouterr().out


def test_a_compound_assignment_sets_the_register():
    # `ctx.gpr[4] += 0x10u; call_here(rt, ctx, X);` passes a0: 38 of the first 109 findings were this form.
    assert ca.assigned_regs("ctx.gpr[4] += 0x10u; G[5] <<= 2u; if (G[6] <= 3u) return; if (G[7] == 1u) return;") == {4, 5}


def test_a_helper_that_hands_the_whole_result_on_keeps_v1():
    source = ("inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,\n"
              "                             std::initializer_list<std::uint32_t> arguments) {\n"
              "    const GuestResult result = call_guest(rt, ctx, address, arguments);\n    take(ctx, result);\n    return result;\n}\n")
    assert ca.v0_only_helpers(source) == set()


def test_an_import_given_fewer_arguments_than_it_reads_is_a_finding():
    """`sceAudioSetChannelDataLen(channel, samples)` got the channel alone: the original never writes a1 because it arrives in it (08B82E54)."""
    reads = {0x08C7ABD8: 2, 0x08C7A840: 1}
    assert ca.short_imports("call_address(game, 0x08C7ABD8u, {word(game, 4u)});", reads) == [(0x08C7ABD8, 1, 2)]
    assert ca.short_imports("call_address(game, 0x08C7ABD8u, {channel, samples}); call_address(game, 0x08C7A840u, {file, 0u});", reads) == []
    assert ca.short_imports("call_address(game, 0x08C7AAAAu, {});", reads) == []  # nobody knows what it reads


def test_main_reports_an_import_given_too_little(tmp_path, monkeypatch, capsys):
    source = tmp_path / "a.cpp"
    source.write_text("GT_FUNCTION(0x08900000u, func_08900000, Void, (Game &game, u32 channel, u32 samples)) {\n"
                      "    call_address(game, 0x08C7ABD8u, {channel});\n}\n")
    imports = tmp_path / "imports.tsv"
    imports.write_text("# a comment\n08C7ABD8\tsceAudio\tCB2E439E\tsceAudioSetChannelDataLen\tsha1\tsound\tu32\ts32 channel, s32 samples\taudio_set_channel_data_len\n")
    monkeypatch.setattr(ca, "_load_words_of", lambda elf, tsv: lambda address: None)
    assert ca.main([str(source), "--imports", str(imports)]) == 1
    assert "sceAudioSetChannelDataLen reads 2 arguments, C passes 1" in capsys.readouterr().out


def test_a_system_function_called_by_its_name_is_a_call():
    """Where the table has the arguments the compiler counts them; the rest are read as before, and so is a stub that is handed on."""
    table = read_table("08C7B228\tscesupPreAcc\t0A3B4C5D\t?\tnobody\tmodules\tu32\t?\tpreacc_0a3b4c5d\n"
                       "08C7A840\tIoFileMgrForUser\t810C4BC3\tsceIoClose\tsha1\tfiles\ts32\ts32 file\tclose\n")
    source = "platform::preacc_0a3b4c5d(game, {a}); platform::close(game, file); call_address(game, platform::stub::close, {file});"
    assert ca.by_number(source, table) == "call_address(game, 0x08C7B228u, {a}); platform::close(game, file); call_address(game, 0x08C7A840u, {file});"


def test_a_function_registered_with_its_parameters_has_a_body():
    """Since the direct calls the functions start with GT_FUNCTION; the audit went on looking for `void func_` and read nothing."""
    source = "GT_FUNCTION(0x08900000u, func_08900000, Word, (Game &game, Ptr<A> self, u32)) {\n    return self->f0;\n}\n"
    assert ca.function_bodies(source) == {0x08900000: "\n    return self->f0;"}


def test_an_argument_dropped_in_the_new_form_of_a_call_is_found(tmp_path, monkeypatch, capsys):
    source = tmp_path / "c.cpp"
    source.write_text("GT_FUNCTION(0x08800100u, func_08800100, Void, (Game &game)) {\n    call_address(game, 0x08900000u, {1u});\n}\n")
    funcs = {CALLER: [addiu(A1, S0, 8), jal(TARGET), addiu(A0, 0, 1), JR_RA, NOP], TARGET: [addu(V0, A0, A1), JR_RA, NOP]}
    monkeypatch.setattr(ca, "_load_words_of", lambda elf, tsv: words_of_map(funcs))
    assert ca.main([str(source)]) == 1
    assert "asm sets a1 (the callee reads it), C passes 1" in capsys.readouterr().out


def test_the_body_of_a_helper_on_one_line_ends_on_it():
    """It went on to the next line with a `}` alone, so four such helpers in a row called each other hundreds of times over (08B6975C)."""
    source = ("Dbl add(Game &game, Dbl a) { return split(call_address(game, 0x08900000u, {a.lo})); }\n"
              "Dbl mul(Game &game, Dbl a) { return add(game, a); }\n"
              "void later(Game &game) {\n    add(game, x);\n}\n")
    assert ca.local_helpers(source, ca.CALL_HELPERS) == {
        "add": (["a"], " return split(call_address(game, 0x08900000u, {a.lo})); }"), "mul": (["a"], " return add(game, a); }"),
        "later": ([], "\n    add(game, x);")}
