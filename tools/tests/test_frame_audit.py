"""tools.frame_audit: a body's GuestFrame size against the `addiu $sp, $sp, -N` of the original."""

from pathlib import Path

from tools import frame_audit
from tools.tests.test_family_members import build_elf, pack

ADDIU_SP = 0x27BD0000
JR_RA, NOP = 0x03E00008, 0


def addiu_sp(delta: int) -> int:
    return ADDIU_SP | (delta & 0xFFFF)


def body(address: int, frame: int | None) -> str:
    inner = f"{{ GuestFrame frame(ctx, 0x{frame:X}u); G[2] = 0u; }}" if frame is not None else "G[2] = 0u;"
    return f"void func_{address:08X}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {{ {inner} }}\n"


def test_declared_frames_takes_the_first_frame_of_each_body():
    source = body(0x08804028, 0x20) + body(0x08804100, None) + (
        "void func_08804200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) "
        "{ { GuestFrame frame(ctx, 0x30u); } { GuestFrame frame(ctx, 0x10u); } }\n")
    assert frame_audit.declared_frames(source) == {0x08804028: 0x20, 0x08804200: 0x30}


def test_declared_frames_of_functions_with_real_parameters():
    source = ("GT_FUNCTION(0x08804028u, func_08804028, Void,\n            (Game &game, u32 self)) {\n    Frame frame(game, 0x20u);\n}\n"
              "GT_FUNCTION(0x08804100u, without, Word, (Game &)) {\n    return 0u;\n}\n" + body(0x08804200, 0x30))
    assert frame_audit.declared_frames(source) == {0x08804028: 0x20, 0x08804200: 0x30}


def test_asm_frame_finds_the_first_stack_allocation_near_the_entry():
    assert frame_audit.asm_frame([0x3C02004C, addiu_sp(-0x30), JR_RA, addiu_sp(0x30)]) == 0x30
    assert frame_audit.asm_frame([JR_RA, NOP]) is None
    # a release (positive delta) is not an allocation
    assert frame_audit.asm_frame([addiu_sp(0x10), JR_RA]) is None
    # allocations beyond the prologue window belong to another function
    assert frame_audit.asm_frame([NOP] * frame_audit.PROLOGUE_WORDS + [addiu_sp(-0x10)]) is None


def test_mismatches_reports_only_bodies_whose_frame_differs():
    words = {0x08804028: [addiu_sp(-0x10), JR_RA, addiu_sp(0x10)],
             0x08804040: [addiu_sp(-0x20), JR_RA, addiu_sp(0x20)],
             0x08804060: [JR_RA, NOP]}
    declared = {0x08804028: 0x10, 0x08804040: 0x8, 0x08804060: 0x10, 0x08804080: 0x10}
    assert frame_audit.mismatches(declared, words.get) == [(0x08804040, 0x20, 0x8)]


def test_main_reads_the_elf_and_fails_on_a_wrong_frame(tmp_path: Path, capsys):
    text = pack(addiu_sp(-0x10), JR_RA, addiu_sp(0x10), NOP,
                addiu_sp(-0x20), JR_RA, addiu_sp(0x20), NOP)
    elf = tmp_path / "EBOOT.elf"
    elf.write_bytes(build_elf(text, b"", text_addr=0x28))
    tsv = tmp_path / "functions.tsv"
    tsv.write_text("28\t16\n38\t16\n")
    good = tmp_path / "good.cpp"
    good.write_text(body(0x08804028, 0x10) + body(0x08804038, 0x20))
    args = ["--elf", str(elf), "--functions-tsv", str(tsv)]
    assert frame_audit.main([*args, str(good)]) == 0
    assert "0 wrong" in capsys.readouterr().out
    bad = tmp_path / "bad.cpp"
    bad.write_text(body(0x08804038, 0x8))
    assert frame_audit.main([*args, str(bad)]) == 1
    out = capsys.readouterr().out
    assert "func_08804038" in out and "asm 0x20" in out and "body 0x8" in out


# ---- multi-line bodies and run-time (alloca) frames (spec 2026-12-21-synth-small-gate-features-design.md B1)

def addiu(rt: int, rs: int, imm: int) -> int:
    return (0x09 << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)


def ins_clear_low(rt: int, bits: int) -> int:  # ins rt, zero, 0, bits
    return (0x1F << 26) | (rt << 16) | ((bits - 1) << 11) | 4


def subu_sp(rt: int) -> int:  # subu sp, sp, rt
    return (29 << 21) | (rt << 16) | (29 << 11) | 0x23


V0, S1 = 2, 17
ALLOCA_ORIGINAL = [addiu_sp(-0x30), addiu(V0, S1, 0x1E), ins_clear_low(V0, 4), subu_sp(V0), JR_RA, NOP]
MULTILINE = (
    "void func_{a:08X}(Runtime &rt, AllegrexContext &ctx) {{\n"
    "    {frame}\n"
    "    if (ctx.gpr[4] != 0u) {{\n        {allocas}\n    }}\n"
    "}}\n"
    "void func_08804999(Runtime &rt, AllegrexContext &ctx) {{\n    GuestFrame frame(ctx, 0x70u);\n}}\n")


def multiline(frame: str, allocas: str = "") -> str:
    return MULTILINE.format(a=0x08804028, frame=frame, allocas=allocas)


def test_declared_frames_reads_multi_line_bodies_without_leaking_into_the_next_one():
    source = multiline("GuestFrame frame(ctx, 0x30u);")
    assert frame_audit.declared_frames(source) == {0x08804028: 0x30, 0x08804999: 0x70}
    no_frame = "void func_08804028(Runtime &rt, AllegrexContext &ctx) {\n    ctx.gpr[2] = 0u;\n}\n" + body(0x08804040, 0x10)
    assert frame_audit.declared_frames(no_frame) == {0x08804040: 0x10}


def test_a_wrong_frame_size_in_a_multi_line_body_is_reported():
    words = {0x08804028: [addiu_sp(-0x20), JR_RA, NOP]}
    assert frame_audit.mismatches(frame_audit.declared_frames(multiline("GuestFrame frame(ctx, 0x30u);")),
                                  words.get) == [(0x08804028, 0x20, 0x30)]


def test_alloca_sites_reads_the_add_and_the_alignment_bits_before_each_subu_sp():
    assert frame_audit.alloca_sites(ALLOCA_ORIGINAL) == [(0x1E, 4)]
    assert frame_audit.alloca_sites([addiu_sp(-0x10), JR_RA, NOP]) == []
    # a subu of the stack pointer whose subtrahend is built another way: a site with unknown ADD/BITS
    assert frame_audit.alloca_sites([addiu_sp(-0x10), subu_sp(V0), JR_RA]) == [(None, None)]


def test_a_fixed_frame_body_for_an_alloca_original_is_an_error():
    words = {0x08804028: ALLOCA_ORIGINAL}
    problems = frame_audit.alloca_problems(frame_audit.declared_bodies(multiline("GuestFrame frame(ctx, 0x30u);")), words.get)
    assert [address for address, _ in problems] == [0x08804028]
    assert "GuestVarFrame" in problems[0][1]


def test_a_second_frame_of_run_time_size_is_the_alloca_and_one_of_fixed_size_is_not():
    # 14 of the 17 bodies the audit used to report were right: they open a second GuestFrame for the block. The noise hid a wrong one,
    # func_08C5C4B4, which kept its array under a stack pointer it had not moved (2026-12-22).
    words = {0x08804028: ALLOCA_ORIGINAL}

    def reported(block: str) -> list[int]:
        source = multiline("GuestFrame frame(ctx, 0x30u);", block)
        return [a for a, _ in frame_audit.alloca_problems(frame_audit.declared_bodies(source), words.get)]

    assert reported("GuestFrame list(ctx, ((count << 2) + 0x1Eu) & ~0xFu);") == []
    assert reported("GuestFrame list(ctx, scratch_bytes(word(rt, 0x08D4069Cu)));") == []
    assert reported("std::optional<GuestFrame> padding; padding.emplace(ctx, (size + 0x1Eu) & ~15u);") == []
    assert reported("GuestFrame text(ctx, 0x290u);") == [0x08804028]
    assert reported("const u32 array = frame.at(0u) - (((count << 2) + 0x1Eu) & ~0xFu);") == [0x08804028]


def test_a_matching_var_frame_is_clean_and_a_wrong_add_or_bits_or_count_is_reported():
    words = {0x08804028: ALLOCA_ORIGINAL}

    def problems(allocas: str):
        source = multiline("GuestVarFrame frame(ctx, 0x30u);", allocas)
        return frame_audit.alloca_problems(frame_audit.declared_bodies(source), words.get)

    assert problems("frame.alloca_bytes(size, 0x1Eu, 4u);") == []
    assert problems("frame.alloca_bytes(size, 30u, 4);") == []
    assert [a for a, _ in problems("frame.alloca_bytes(size, 0x1Fu, 4u);")] == [0x08804028]  # ADD off by one
    assert [a for a, _ in problems("frame.alloca_bytes(size, 0x1Eu, 3u);")] == [0x08804028]  # alignment bits
    assert [a for a, _ in problems("")] == [0x08804028]                                 # the alloca is missing
    assert [a for a, _ in problems("frame.alloca_bytes(a, 0x1Eu, 4u); frame.alloca_bytes(b, 0x1Eu, 4u);")] == [0x08804028]  # one too many


def test_a_var_frame_for_an_original_without_alloca_is_reported():
    words = {0x08804028: [addiu_sp(-0x30), JR_RA, NOP]}
    problems = frame_audit.alloca_problems(frame_audit.declared_bodies(multiline("GuestVarFrame frame(ctx, 0x30u);")), words.get)
    assert [address for address, _ in problems] == [0x08804028]


def test_var_frame_size_is_checked_like_a_fixed_frame():
    source = multiline("GuestVarFrame frame(ctx, 0x40u);", "frame.alloca_bytes(size, 0x1Eu, 4u);")
    assert frame_audit.declared_frames(source)[0x08804028] == 0x40
    words = {0x08804028: ALLOCA_ORIGINAL}
    assert frame_audit.mismatches(frame_audit.declared_frames(source), words.get) == [(0x08804028, 0x30, 0x40)]


def test_the_frames_of_functions_with_real_parameters_are_read_whatever_their_names():
    words = {0x08804028: ALLOCA_ORIGINAL}

    def problems(*lines: str):
        source = "GT_FUNCTION(0x08804028u, func_08804028, Word, (Game &game, u32 size)) {\n" + "\n".join(lines) + "\n}\n"
        bodies = frame_audit.declared_bodies(source)
        return [bodies[0x08804028].size, *(what for _, what in frame_audit.alloca_problems(bodies, words.get))]

    fixed = "    const Frame fixed(game, 0x30u);"
    assert problems(fixed, "    VariableFrame stack(game, 0u);", "    stack.alloca_bytes(size, 0x1Eu, 4u);") == [0x30]
    assert problems("    VariableFrame frame(game, 0x30u);", "    frame.alloca_bytes(size, 0x1Eu, 4u);") == [0x30]
    assert "ADD 0x20" in problems(fixed, "    VariableFrame stack(game, 0u);", "    stack.alloca_bytes(size, 0x20u, 4u);")[1]
    assert "0 frame.alloca_bytes" in problems(fixed, "    VariableFrame stack(game, 0u);")[1]


def test_main_reports_alloca_problems(tmp_path: Path, capsys):
    text = pack(*ALLOCA_ORIGINAL)
    elf = tmp_path / "EBOOT.elf"
    elf.write_bytes(build_elf(text, b"", text_addr=0x28))
    tsv = tmp_path / "functions.tsv"
    tsv.write_text(f"28\t{len(ALLOCA_ORIGINAL) * 4}\n")
    args = ["--elf", str(elf), "--functions-tsv", str(tsv)]
    bad = tmp_path / "bad.cpp"
    bad.write_text(multiline("GuestFrame frame(ctx, 0x30u);"))
    assert frame_audit.main([*args, str(bad)]) == 1
    assert "GuestVarFrame" in capsys.readouterr().out
    good = tmp_path / "good.cpp"
    good.write_text(multiline("GuestVarFrame frame(ctx, 0x30u);", "frame.alloca_bytes(size, 0x1Eu, 4u);").replace(
        "void func_08804999", "static void unrelated"))
    assert frame_audit.main([*args, str(good)]) == 0


def test_a_body_that_moves_the_stack_pointer_itself_is_not_audited_for_allocas():
    words = {0x08804028: ALLOCA_ORIGINAL}
    own = multiline("GuestFrame frame(ctx, 0x30u); ctx.gpr[29] -= 0x20u;")
    assert frame_audit.alloca_problems(frame_audit.declared_bodies(own), words.get) == []
    assert frame_audit.alloca_problems(frame_audit.declared_bodies(multiline("GuestFrame frame(ctx, 0x30u);")), words.get) != []


def test_a_frame_of_the_program_is_measured_too():
    source = "GT_FUNCTION(0x08900000u, func_08900000, Void, (Game &game)) {\n    GT_FRAME(0x20u);\n    put(game, frame.at(4u), 1u);\n}\n"
    assert frame_audit.declared_frames(source) == {0x08900000: 0x20}
