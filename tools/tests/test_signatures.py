"""tools.signatures: arguments and results of a function, by liveness over the call graph."""
import struct
from pathlib import Path

import pytest

from tools.progress import LOAD_BASE
from tools.signatures import (handed_on, with_passes, ARGUMENTS, F0, FLOAT, FLOAT_ARGUMENTS, INT_ARGUMENTS, Signature, V0, V1, built_in, count, effects, flow,
                              left_unset, converted_functions, main, mask, not_passed, pointed_at, read_hand_lines, read_imports, read_table, saved_from, set_on_purpose, without_result, _declared, _with_last_callees, registered_kinds, result_kind,
                              returning, signatures, solve, with_hand_lines)
from tools.family_members import SHT_PRX_RELOC, TextImage

REPO = Path(__file__).resolve().parents[2]
ZERO, V, A0, A1, A2, T0, S0, T9, SP, RA = 0, 2, 4, 5, 6, 8, 16, 25, 29, 31
A, B, C = 0x08900000, 0x08900100, 0x08900200
NOP = 0
JR_RA = RA << 21 | 8


def addu(rd, rs, rt):
    return rs << 21 | rt << 16 | rd << 11 | 0x21


def imm(op, rt, rs, value=0):
    return op << 26 | rs << 21 | rt << 16 | value & 0xFFFF


def lw(rt, rs, offset=0):
    return imm(0x23, rt, rs, offset)


def sw(rt, rs, offset=0):
    return imm(0x2B, rt, rs, offset)


def jal(target):
    return 3 << 26 | (target - LOAD_BASE) >> 2


def j(target):
    return 2 << 26 | (target - LOAD_BASE) >> 2


def jalr(rs):
    return rs << 21 | RA << 11 | 9


def jr(rs):
    return rs << 21 | 8


def beq(rs, rt, offset):
    return imm(4, rt, rs, offset)


def beql(rs, rt, offset):
    return imm(0x14, rt, rs, offset)


def fpu(function, fd, fs, ft=0, kind=16):
    return 0x11 << 26 | kind << 21 | ft << 16 | fs << 11 | fd << 6 | function


def solved(bodies, unknown=0):
    arguments, results = solve({a: flow(words, a) for a, words in bodies.items()}, unknown)
    return {a: (count(arguments.get(a, 0), INT_ARGUMENTS), count(arguments.get(a, 0), FLOAT_ARGUMENTS), results.get(a, 0))
            for a in bodies}


def test_an_argument_read_directly_and_the_gap_below_it():
    assert solved({A: [addu(V, A1, ZERO), JR_RA, NOP]})[A] == (2, 0, 0)  # only $a1: two arguments


def test_a_register_written_before_it_is_read_is_no_argument():
    assert solved({A: [lw(A0, A1), JR_RA, addu(V, A0, ZERO)]})[A][0] == 2
    assert solved({A: [imm(15, A0, 0, 1), JR_RA, addu(V, A0, ZERO)]})[A][0] == 0


def test_the_delay_slot_of_a_branch_runs_on_both_ways_and_that_of_a_likely_one_on_one():
    # beq $a0, $zero, +2; <slot> $a1 = 0; use of $a1 on the way the branch does not take
    body = [beq(A0, ZERO, 3), addu(A1, ZERO, ZERO), addu(V, A1, ZERO), NOP, JR_RA, NOP]
    assert solved({A: body})[A][0] == 1
    assert solved({A: [beql(A0, ZERO, 3), *body[1:]]})[A][0] == 2


def test_an_argument_handed_on_to_a_callee_is_an_argument_of_both():
    caller = [jal(B), NOP, JR_RA, NOP]
    assert solved({A: caller, B: [JR_RA, lw(V, A2)]})[A][0] == 3
    # set in the delay slot of the call: not the caller's argument
    assert solved({A: [jal(B), addu(A2, ZERO, ZERO), JR_RA, NOP], B: [JR_RA, lw(V, A2)]})[A][0] == 0


def test_a_tail_call_and_functions_that_call_each_other():
    bodies = {A: [j(B), NOP], B: [beq(A1, ZERO, 3), NOP, jal(A), NOP, JR_RA, NOP]}
    assert solved(bodies)[A][0] == solved(bodies)[B][0] == 2


def test_what_a_call_clobbers_does_not_reach_back_over_it_and_what_it_saves_does():
    # $a1 read after the call is what the callee left there; $s0 is the caller's own
    assert solved({A: [jal(B), NOP, addu(V, A1, ZERO), JR_RA, NOP], B: [JR_RA, NOP]})[A][0] == 0


def test_a_callee_behind_a_register_reads_nothing_or_all_it_could():
    body = [jalr(T9), addu(A0, ZERO, ZERO), JR_RA, NOP]
    assert solved({A: body})[A] == (0, 0, 0)
    assert solved({A: body}, ARGUMENTS)[A] == (8, 8, 0)


def test_the_cases_of_a_jump_table_are_read_and_a_jump_without_cases_is_a_tail_call():
    # sltiu / beq over the jump; the case blocks follow, reached by nothing the words show
    table = [beq(A0, ZERO, 6), NOP, jr(V), NOP, JR_RA, addu(V, A1, ZERO), JR_RA, addu(V, A2, ZERO)]
    assert solved({A: table})[A][0] == 3
    assert solved({A: [lw(T9, A0), jr(T9), NOP]}, ARGUMENTS)[A] == (8, 8, 0)


def test_float_arguments_are_numbered_apart():
    assert solved({A: [fpu(2, 0, 12, 13), JR_RA, sw(A0, A0)]})[A] == (1, 2, 0)
    assert solved({A: [0x39 << 26 | A0 << 21 | 14 << 16, JR_RA, NOP]})[A] == (1, 3, 0)  # swc1 $f14


def test_results_are_those_a_caller_reads():
    leaf = [JR_RA, NOP]
    assert solved({A: [jal(B), NOP, beq(V, ZERO, 1), NOP, JR_RA, NOP], B: leaf})[B][2] == V0
    assert solved({A: [jal(B), NOP, JR_RA, fpu(6, 20, 0)], B: leaf})[B][2] == F0
    # A returns what B left in $v0: read only when a caller of A reads it
    wrapper = [jal(C), NOP, JR_RA, NOP]
    assert solved({A: wrapper, C: leaf})[C][2] == 0
    assert solved({A: wrapper, B: [jal(A), NOP, JR_RA, sw(V, SP)], C: leaf})[C][2] == V0
    assert solved({A: [j(C), NOP], B: [jal(A), NOP, JR_RA, sw(3, SP)], C: leaf})[C][2] == V1


@pytest.mark.parametrize("word, reads, writes", [
    (sw(A0, SP), [A0, SP], []), (imm(0x22, A0, A1), [A1], [A0]), (imm(0x26, A0, A1), [A0, A1], [A0]), (imm(0x38, A0, A1), [A0, A1], [A0]),
    (0x11 << 26 | 4 << 21 | A0 << 16 | 12 << 11, [A0], [FLOAT + 12]), (0x11 << 26 | A0 << 16 | 12 << 11, [FLOAT + 12], [A0]),
    (fpu(0x3C, 0, 12, 13), [FLOAT + 12, FLOAT + 13], []), (fpu(0x20, 1, 2, kind=20), [FLOAT + 2], [FLOAT + 1]),
    (fpu(4, 1, 2), [FLOAT + 2], [FLOAT + 1]), (0x1F << 26 | A0 << 21 | V << 16, [A0], [V]),
    (0x1F << 26 | A0 << 21 | V << 16 | 4, [A0, V], [V]), (0x1F << 26 | A0 << 16 | V << 11 | 0x20, [A0], [V]),
    (A0 << 21 | A1 << 16 | 0x18, [A0, A1], []), (V << 11 | 0x12, [], [V]), (A0 << 21 | 0x13, [A0], []),
    (A0 << 21 | V << 11 | 0x16, [A0], [V]), (A0 << 21 | A1 << 16 | V << 11 | 0x0A, [A0, A1, V], [V]),
    (0x12 << 26 | 7 << 21 | A0 << 16, [A0], []), (0x12 << 26 | 3 << 21 | A0 << 16, [], [A0]),
    (0x11 << 26 | 2 << 21 | A0 << 16, [], [A0]), (0x11 << 26 | 6 << 21 | A0 << 16, [A0], []), (0x36 << 26 | A0 << 21, [A0], []),
    (0x1C << 26 | A0 << 16 | 0x24, [], [A0]), (0x1C << 26 | A0 << 16 | 0x26, [A0], []), (0x31 << 26 | A0 << 21 | 3 << 16, [A0], [FLOAT + 3]),
    (A1 << 16 | V << 11 | 4 << 6, [A1], [V]), (A0 << 21 | A1 << 16 | V << 11 | 4, [A0, A1], [V]), (0x0C, [], []),
])
def test_effects_of_one_instruction(word, reads, writes):
    assert effects(word) == (mask(reads), mask(writes))


def test_the_kind_of_result():
    assert [result_kind(r) for r in (0, V0, V0 | V1, F0, V0 | V1 | F0)] == ["void", "u32", "pair", "float", "float"]


def test_a_function_with_open_callers_returns_what_it_declares_and_so_does_the_callee_it_ends_with():
    words = [jal(LOAD_BASE + 16), NOP, JR_RA, NOP, addu(V, ZERO, ZERO), fpu(6, 0, 12), JR_RA, addu(3, ZERO, ZERO)]
    image = TextImage(0, struct.pack("<8I", *words), {}, [0])
    def results(kind):
        table = signatures(image, {0: 16, 16: 16}, {LOAD_BASE: kind, LOAD_BASE + 16: "Word"}, set())
        return table[LOAD_BASE].result, table[LOAD_BASE + 16].result
    assert results("Word") == ("u32", "u32") and results("Void") == ("void", "void")
    assert results("DoubleWord") == ("pair", "pair") and results("Float") == ("float", "float")


def test_the_kind_of_a_registration_behind_macros():
    source = """#define FIELD(entry, offset) ACCESSOR_(field, gt::ReturnKind::Word, entry, offset)
#define CHAIN_(name, entry) \\
    GT_DECOMP(entry, name, gt::ReturnKind::Void)
#define CHAIN(entry, first) CHAIN_(chain, entry)
#define BARE(entry) SHORT(entry, get_empty, Word)
#define TWO(entry, k) PICK(ReturnKind::Word, ReturnKind::Void)
FIELD(0x08900000u, 20);
CHAIN(0x08900010u, 0x08900020u);
BARE(0x08900050u);
TWO(0x08900030u, 1);
GT_DECOMP(0x08900040u, gt::game::f, gt::ReturnKind::Float);
"""
    assert registered_kinds(source) == {0x08900000: "Word", 0x08900010: "Void", 0x08900040: "Float", 0x08900050: "Word"}


def test_a_result_that_some_path_does_not_set_is_none():
    sets, jumps = addu(V, A0, ZERO), beq(A0, ZERO, 2)
    def unset(*words):
        flows = {A: flow(words, A), B: flow([JR_RA, sets], B), C: flow([JR_RA, NOP], C)}
        return left_unset(flows, returning(flows)).get(A, 0) & (V0 | V1)
    assert unset(JR_RA, NOP) == V0 | V1
    assert unset(JR_RA, sets) == V1
    assert unset(jumps, NOP, sets, JR_RA, NOP) == V0 | V1  # the jump goes past the only instruction that sets it
    assert unset(jumps, sets, NOP, JR_RA, NOP) == V1  # its delay slot runs both ways
    assert unset(jal(B), NOP, JR_RA, NOP) == V1 and unset(j(B), NOP) == V1  # what the callee sets, also at the end
    assert unset(sets, jal(C), NOP, JR_RA, NOP) == V0 | V1  # a callee may use the register for itself
    assert unset(jalr(T9), NOP, JR_RA, NOP) == 0 and unset(j(0x08C00000), NOP) == 0  # nobody knows: it sets them
    assert unset(jal(A), NOP, JR_RA, NOP) == 0  # never returns: nothing is unset


def test_a_function_without_a_path_to_a_return_never_returns():
    flows = {A: flow([jal(B), NOP, JR_RA, NOP], A), B: flow([jal(B), NOP], B), C: flow([beq(A0, ZERO, 3), NOP, j(B), NOP, j(0x08C00000), NOP], C)}
    assert returning(flows) == {C}  # a jump out to somebody nobody knows may return


def test_an_argument_that_a_caller_does_not_set_is_no_parameter():
    def extra(*words, callee=(JR_RA, addu(V, A0, A1))):  # the callee reads a0 and a1
        flows = {A: flow(words, A), B: flow(callee, B), C: flow([jal(C), NOP], C)}
        return not_passed(flows, solve(flows)[0], returning(flows)).get(B, 0)
    sets = addu(A1, ZERO, ZERO)
    assert extra(jal(B), sets, JR_RA, NOP) == 0  # a0 is a parameter of the caller
    assert extra(sets, jal(B), addu(A0, S0, ZERO), jal(B), addu(A0, S0, ZERO), JR_RA, NOP) == 1 << A1  # gone after the first call
    assert extra(jalr(T9), NOP, jal(B), sets, JR_RA, NOP) == 1 << A0
    assert extra(beq(A0, ZERO, 3), sets, jal(C), NOP, jal(B), NOP, JR_RA, NOP) == 0  # what follows a call that never returns
    # The caller reads a1 only to hand it on: when its own caller does not set it, it is no parameter of either.
    flows = {A: flow([jalr(T9), NOP, jal(C), addu(A0, S0, ZERO), JR_RA, NOP], A), B: flow([JR_RA, addu(V, A0, A1)], B), C: flow([j(B), NOP], C)}
    assert not_passed(flows, solve(flows)[0], returning(flows)) == {B: 1 << A1, C: 1 << A1}


def test_an_open_function_returns_nothing_when_a_path_does_not_set_the_result():
    words = [beq(A0, ZERO, 2), NOP, addu(V, A0, ZERO), JR_RA, NOP]
    table = signatures(TextImage(0, struct.pack("<5I", *words), {}, [0]), {0: 20}, {LOAD_BASE: "Word"}, set())
    assert table[LOAD_BASE] == Signature(LOAD_BASE, "void", 1, 0, 1, 0, "-", False)


def test_the_registered_functions_outside_the_code_section_take_and_give_nothing():
    image = TextImage(0x28, struct.pack("<2I", JR_RA, NOP), {}, [0])
    table = signatures(image, {0: 0x28, 0x28: 8, 0x9000: 8}, {LOAD_BASE: "Void"}, set())
    assert table[LOAD_BASE] == Signature(LOAD_BASE, "void", 0, 0, 0, 0, "-", True)  # .init
    assert LOAD_BASE + 0x9000 not in table  # an import stub


def test_an_address_in_data_or_built_in_code_leaves_the_callers_open():
    def table(stored, extra=()):
        words = [jal(LOAD_BASE + 16), NOP, JR_RA, NOP, JR_RA, addu(V, ZERO, ZERO), *extra]
        relocs = {4 * 6: 5, 4 * 7: 6} if extra else {}
        image = TextImage(0, struct.pack(f"<{len(words)}I", *words), relocs, [0])
        sizes = {0: 16, 16: 8, **({24: 8} if extra else {}), 0x9000: 8}  # the last one is outside .text
        return signatures(image, sizes, {LOAD_BASE + 16: "Word"}, set(stored))
    assert table([])[LOAD_BASE + 16] == Signature(LOAD_BASE + 16, "void", 0, 0, 0, 0, "-", True)
    assert not table([])[LOAD_BASE].known and len(table([])) == 2  # nothing calls the first one
    assert table([LOAD_BASE + 16])[LOAD_BASE + 16].result == "u32"
    assert not table([], [imm(15, V, 0, 0), imm(9, V, V, 16)])[LOAD_BASE + 16].known


def test_built_in_pairs_every_high_half_with_every_low_one():
    words = [imm(15, V, 0, 1), imm(9, V, V, 0x8000)]
    assert built_in(words, {0: 5, 1: 6 | 1 << 16}, [0x100, 0]) == {LOAD_BASE + 0x10000 + 0x100 - 0x8000}


def elf_with_a_pointer(target: int) -> bytes:
    """An ELF with a .data word at 0x1000 that a relocation says is an address, and a word that is none."""
    names = b"\0.data\0.rel.data\0.shstrtab\0"
    data, rel = struct.pack("<II", target, target + 4), struct.pack("<IIII", 0, 2 | 1 << 8, 4, 5 | 1 << 8)
    place = 52 + len(data)
    body = data + rel + names
    sections = [(0,) * 10, (1, 1, 3, 0x1000, 52, 8, 0, 0, 4, 0), (7, SHT_PRX_RELOC, 0, 0, place, 16, 0, 1, 4, 8),
                (17, 3, 0, 0, place + 16, len(names), 0, 0, 1, 0)]
    header = bytearray(52)
    struct.pack_into("<I", header, 32, 52 + len(body))
    struct.pack_into("<HHH", header, 46, 40, len(sections), 3)
    return bytes(header) + body + b"".join(struct.pack("<10I", *s) for s in sections)


def test_pointed_at_reads_only_the_words_a_relocation_names():
    assert pointed_at(elf_with_a_pointer(0x20), [0, 0x1000]) == {LOAD_BASE + 0x20}


def test_the_table_and_the_lines_by_hand(tmp_path):
    line = Signature(A, "u32", 2, 1, 8, 8, "v0", True)
    path = tmp_path / "t.tsv"
    path.write_text("# header\n" + line.line() + "\n")
    table = read_table(path)
    assert table == {A: line}
    fixed = with_hand_lines(table, read_hand_lines(f"# why\n{A:08X}\tvoid\t3\t0\tthe third is passed through\n", table))[A]
    assert (fixed.result, fixed.ints, fixed.floats, fixed.source, fixed.known) == ("void", 3, 0, "hand", True)
    for wrong in (f"{A:08X}\tu32\t2\t1\tsame as computed", f"{A:08X}\tvoid\t3\t0\t ", f"{B:08X}\tvoid\t0\t0\tx", f"{A:08X}\tint\t0\t0\tx"):
        with pytest.raises(ValueError, match="signatures_by_hand.tsv:1"):
            read_hand_lines(wrong, table)
    assert main([f"{A:08X}", "1", "--table", str(path)]) == 0


def test_a_line_by_hand_stays_when_its_function_already_has_the_result_it_gives():
    # GT_FUNCTION takes its kind from the table, so once a function is converted the asm and its registration say what the line says
    table = {A: Signature(A, "void", 1, 0, 1, 0, "-", True)}
    line = f"{A:08X}\tvoid\t1\t0\tv0 is what the last callee left\n"
    assert read_hand_lines(line, table, converted={A}) == {A: ("void", 1, 0)}
    with pytest.raises(ValueError, match="already has"):
        read_hand_lines(line, table)


def test_converted_functions_are_those_that_gt_function_registers():
    assert converted_functions("GT_FUNCTION(0x08804010u, f, Void, (Game &game)) {\n}\nGT_DECOMP(0x08804020u, gt::game::g, gt::ReturnKind::Void);\n") == {0x08804010}


def test_a_registration_whose_kind_cannot_be_read_stops_the_tool(tmp_path, capsys):
    (tmp_path / "a.cpp").write_text("GT_DECOMP_ODD(0x08804100u, 3);\n")
    elf = REPO / "extracted" / "EBOOT.elf"
    if not elf.is_file():
        pytest.skip("the game's ELF is not here")
    assert main(["--src", str(tmp_path), "--elf", str(elf), "--table", str(tmp_path / "t")]) == 1
    assert "08804100" in capsys.readouterr().err and not (tmp_path / "t").exists()


ELF, FUNCTIONS = REPO / "extracted" / "EBOOT.elf", REPO / "recomp" / "analysis" / "functions.tsv"


@pytest.mark.skipif(not (ELF.is_file() and FUNCTIONS.is_file()), reason="the game's ELF or its function list is not here")
def test_the_committed_table_is_what_the_asm_gives(capsys, monkeypatch):
    monkeypatch.chdir(REPO)
    assert main(["--check"]) == 0, capsys.readouterr().out


def test_a_function_that_jumps_to_an_import_hands_on_what_the_import_reads():
    lock = {A: flow([0x24050001, j(B), addu(A2, ZERO, ZERO)], A)}  # li a1, 1; j the stub; a2 = 0
    imports = read_imports(f"# a comment\n{B:08X}\tKernel_Library\tBEA46419\tsceKernelLockLwMutex\tsha1\tthreads\ts32\tu32 mutex, s32 count, u32 timeout\tlock_lw_mutex\n")
    assert imports == {B: 1 << 4 | 1 << 5 | 1 << 6}
    assert solve(lock, imports=imports)[0][A] == 1 << 4
    assert solve(lock)[0].get(A, 0) == 0


def test_a_result_by_hand_counts_for_the_functions_that_hand_it_on():
    flows = {A: flow([jal(B), NOP, JR_RA, NOP], A), B: flow([JR_RA, addu(V, ZERO, ZERO)], B)}
    assert solve(flows, returned={A: V0})[1][B] == V0
    assert solve(flows, returned={A: V0}, gives={B: 0})[1].get(B, 0) == 0
    assert left_unset(flows, {A, B}).get(A, 0) & V0 == 0
    assert left_unset(flows, {A, B}, {B: 0})[A] == V0 | V1 | F0 and left_unset(flows, {A, B}, {B: F0})[A] == V0 | V1


def test_a_function_that_saves_the_rest_of_its_arguments_side_by_side():
    save = [sw(r, 29, 0x20 + 4 * r) for r in range(6, 12)]
    assert saved_from([*save, JR_RA, NOP]) == 2
    assert saved_from([sw(6, 29, 0x10), *save[1:], JR_RA, NOP]) == 3 and saved_from([sw(A1, 29, 4), JR_RA, NOP]) is None
    line = Signature(A, "void", 2, 0, 8, 0, "-", True, variadic=True)
    assert line.line().split("\t")[2] == "2+"


def test_the_ellipsis_survives_the_file(tmp_path):
    line = Signature(A, "void", 2, 0, 8, 0, "-", True, variadic=True)
    (tmp_path / "t.tsv").write_text(line.line() + "\n")
    assert read_table(tmp_path / "t.tsv") == {A: line}


def test_a_value_that_the_function_does_not_read_is_its_result():
    both = {A: flow([lw(V, A0), lw(3, A0, 4), JR_RA, NOP], A)}  # v0 and v1, nobody reads either
    assert set_on_purpose(both, {}) == {A: V0 | V1}
    scratch = {A: flow([lw(3, A0, 4), lw(V, 3), JR_RA, NOP], A)}  # v1 only leads to v0
    assert set_on_purpose(scratch, {}) == {A: V0}
    ends = {A: flow([j(B), NOP], A), B: both[A]}
    assert _with_last_callees(ends, {A: 0, B: V0 | V1}) == {A: V0 | V1, B: V0 | V1}


def test_a_registration_that_forgot_the_second_word_or_the_float():
    assert _declared(V0, V0 | V1) == V0 | V1 and _declared(V0, V0) == V0 and _declared(0, V1) == 0
    assert _declared(V0, F0) == F0 and _declared(V0, F0 | V0) == V0 and _declared(F0, V0) == F0


def test_a_caller_that_leaves_an_argument_of_an_import_unset_is_no_error():
    """`sceIoLseek` reads five registers; a wrapper that sets fewer passes what was left there. An import has no asm to go on with."""
    flows = {A: flow([jalr(T9), NOP, jal(B), NOP, JR_RA, NOP], A)}
    assert not_passed(flows, {B: 1 << A0}, set()) == {B: 1 << A0}


def test_an_import_that_returns_nothing_leaves_the_caller_without_a_result():
    assert without_result(f"{B:08X}\tKernel_Library\t5F10D406\tsceKernelCpuResumeIntr\tsha1\tthreads\tvoid\tu32 state\tcpu_resume_intr\n"
                          f"{C:08X}\tIoFileMgrForUser\t810C4BC3\tsceIoClose\tsha1\tfiles\ts32\ts32 file\tclose\n") == {B}
    ends = {A: flow([j(B), NOP], A)}
    assert left_unset(ends, {A}, {B: 0})[A] == V0 | V1 | F0 and left_unset(ends, {A}).get(A, 0) == 0


def test_an_argument_that_a_function_only_hands_on_to_a_pointer():
    # A: v0 = the method of a0's table; `jr v0` with a1 as it came in. B sets a1 for that call and for nothing else.
    hands_on = flow([lw(2, 4), lw(2, 2, 8), jr(2), NOP], A)
    sets = flow([jal(A), addu(5, 16, 0), jr(31), NOP], B)
    leaves = flow([jal(C), NOP, jal(A), addu(4, 2, 0), jr(31), NOP], B)
    empty = flow([jr(31), NOP], C)
    a1 = 1 << 5
    assert handed_on({A: hands_on, B: sets, C: empty}, {A, B, C}) == {A: a1}
    assert handed_on({A: hands_on, B: leaves, C: empty}, {A, B, C}) == {}


def test_what_the_caller_reads_itself_is_no_argument_on_purpose():
    hands_on = flow([lw(2, 4), lw(2, 2, 8), jr(2), NOP], A)
    reads = flow([lw(5, 4), sw(5, 4, 4), jal(A), NOP, jr(31), NOP], B)
    assert handed_on({A: hands_on, B: reads}, {A, B}) == {}


def test_the_arguments_before_one_that_the_function_sets():
    # a2 = 1 for the method: a1, which nothing sets, is an argument as well
    body = {A: flow([lw(3, 4), imm(9, 6, 0, 1), lw(2, 3, 0x88), jr(2), NOP], A)}
    assert solve(body)[0][A] == 1 << 4
    with_passes(body)
    assert solve(body)[0][A] == 1 << 4 | 1 << 5
