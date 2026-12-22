"""tools.family_clone: a pending function whose code is a decompiled one's with other constants gets that one's source, with its own."""

import pytest

from tools import family_clone as fc
from tools.family_clone import Refused, body_of, clone_text, insert_members, same_code, unexplained
from tools.family_members import member_values

LW_V0_A0 = 0x8C820000  # lw v0, N(a0)
JR, NOP = 0x03E00008, 0


def test_code_is_the_same_when_only_constants_and_addresses_differ():
    a = [LW_V0_A0 | 4, JR, NOP]
    assert same_code(a, 0x100, a, 0x900)
    assert same_code(a, 0x100, [LW_V0_A0 | 8, JR, NOP], 0x900)
    assert not same_code(a, 0x100, [0x8CA20004, JR, NOP], 0x900)  # another register
    assert not same_code(a, 0x100, [LW_V0_A0 | 4, JR], 0x900)
    call = [3 << 26 | 0x400, NOP, JR, NOP]
    assert same_code(call, 0x100, [3 << 26 | 0x800, NOP, JR, NOP], 0x900)


def test_a_branch_or_a_jump_inside_the_function_has_to_go_to_the_same_place():
    for op in (4, 20):  # beq, beql
        a = [op << 26 | 4 << 21 | 2, NOP, JR, NOP, NOP]
        assert not same_code(a, 0x100, [op << 26 | 4 << 21 | 3, NOP, JR, NOP, NOP], 0x900)
    inside = [2 << 26 | 0x108 >> 2, NOP, JR, NOP]
    assert same_code(inside, 0x100, [2 << 26 | 0x908 >> 2, NOP, JR, NOP], 0x900)
    assert not same_code(inside, 0x100, [2 << 26 | 0x904 >> 2, NOP, JR, NOP], 0x900)
    assert not same_code(inside, 0x100, [2 << 26 | 0x5000 >> 2, NOP, JR, NOP], 0x900)


def test_each_literal_becomes_the_members_own_value():
    text = "{ put(rt, G[4] + 8u, 0x08CBCDC0u); ctx.gpr[2] = G[4]; }"
    assert clone_text(text, [8, 0x08CBCDC0], [12, 0x08CC0000]) == "{ put(rt, G[4] + 12u, 0x08CC0000u); ctx.gpr[2] = G[4]; }"


def test_a_register_number_is_never_a_value():
    text = "{ ctx.gpr[2] = word(rt, ctx.gpr[4] + 4u); put(rt, G[4], ctx.fpr[4]); }"
    assert clone_text(text, [4], [16]) == "{ ctx.gpr[2] = word(rt, ctx.gpr[4] + 16u); put(rt, G[4], ctx.fpr[4]); }"


def test_a_value_the_text_does_not_carry_is_refused():
    with pytest.raises(Refused, match="0x00000014"):
        clone_text("{ f(rt, kReleaseLocal, 8u); }", [0x14, 8], [0x18, 8])
    assert clone_text("{ f(rt, kReleaseLocal, 8u); }", [0x14, 8], [0x14, 12]) == "{ f(rt, kReleaseLocal, 12u); }"


def test_a_literal_that_stands_for_two_values_is_refused_when_they_part():
    with pytest.raises(Refused, match="8u"):
        clone_text("{ put(rt, a + 8u, word(rt, b + 8u)); }", [8, 8], [8, 12])
    assert clone_text("{ put(rt, a + 8u, word(rt, b + 8u)); }", [8, 8], [12, 12]) == "{ put(rt, a + 12u, word(rt, b + 12u)); }"


def test_a_zero_of_the_words_is_not_the_zero_of_the_text():
    """`load16(p)` does not write its displacement 0, so a `0u` in the text is another zero (08AC15F8, 08B12108, 08C4F094)."""
    text = "{ const u32 p = word(rt, G[4] + 48u); ctx.gpr[2] = p != 0u ? rt.memory().load16(p) : 0u; }"
    assert "+ 52u" in clone_text(text, [48, 0], [52, 0])
    with pytest.raises(Refused, match="zero"):
        clone_text(text, [48, 0], [48, 16])
    assert clone_text(", 0u);", [0], [16], row=True) == ", 16u);"  # a row of numbers has only the family's values


def test_floats_comments_and_names_are_left_alone():
    text = "{ x = 8.0f * k8 + 0x8p0; /* 8 */ y = 8; } // 8"
    assert clone_text(text, [8], [9]) == "{ x = 8.0f * k8 + 0x8p0; /* 8 */ y = 9; } // 8"
    with pytest.raises(Refused):
        clone_text("{ x = 8.0f; } // 8", [8], [9])


SOURCE = """\
namespace gt {
// what the first one does
void func_08800010(Runtime &rt, Context &ctx) {
    if (ctx.gpr[4] != 0u) { put(rt, ctx.gpr[4], 0x08C00000u); }
}
void func_08800020(Runtime &rt, Context &ctx) { ctx.gpr[2] = 3u; }
}
MAIN(0x08800010u, func_08800010, Word);
// MAIN(0x08800020u, func_08800020, Word);
GT_CONST(0x08800030u, 14808);
GT_CONST(0x08800040u, 14812);
"""


def test_the_body_of_a_registered_function():
    row, body = body_of(SOURCE, 0x08800010)
    assert row == "MAIN(0x08800010u, func_08800010, Word);"
    assert body.startswith("void func_08800010(") and body.endswith("}\n}") and "0x08C00000u" in body
    assert body_of(SOURCE, 0x08800030) == ("GT_CONST(0x08800030u, 14808);", None)
    with pytest.raises(Refused):
        body_of(SOURCE, 0x08800020)  # its registration is commented out


def test_members_go_after_their_template():
    out = insert_members(SOURCE, 0x08800010, {0x08800050: [0x08C10000], 0x08800060: [0x08C20000]}, [0x08C00000])
    lines = out.splitlines()
    at = lines.index("// func_08800010 with other constants:")
    assert lines[at - 1] == "}" and lines[at + 1] == "void func_08800050(Runtime &rt, Context &ctx) {"
    assert "0x08C10000u" in lines[at + 2]
    first = lines.index("MAIN(0x08800010u, func_08800010, Word);")
    assert lines[first + 1:first + 3] == ["MAIN(0x08800050u, func_08800050, Word);", "MAIN(0x08800060u, func_08800060, Word);"]
    rows = insert_members(SOURCE, 0x08800030, {0x08800070: [7]}, [14808]).splitlines()
    assert rows[rows.index("GT_CONST(0x08800030u, 14808);") + 1] == "GT_CONST(0x08800070u, 7);"


def test_a_shorthand_that_names_its_function_gets_a_func_name():
    source = "void window_max(Runtime &rt, Context &ctx) { f(rt, 4u); }\nRACE(0x08800010u, window_max, Word);\n"
    out = insert_members(source, 0x08800010, {0x08800050: [8]}, [4])
    assert "void func_08800050(Runtime &rt, Context &ctx) { f(rt, 8u); }" in out
    assert "RACE(0x08800050u, func_08800050, Word);" in out


def test_a_qualified_name_keeps_its_namespace():
    source = "void func_08800010(Runtime &rt, Context &ctx) { f(rt, 4u); }\nGT_DECOMP(0x08800010u, gt::game::func_08800010, gt::ReturnKind::Word);\n"
    out = insert_members(source, 0x08800010, {0x08800050: [8]}, [4])
    assert "GT_DECOMP(0x08800050u, gt::game::func_08800050, gt::ReturnKind::Word);" in out


def test_a_template_defined_elsewhere_is_refused():
    with pytest.raises(Refused, match="no body"):
        body_of("MAIN(0x08800010u, func_08800010, Word);\n", 0x08800010)


def test_the_module_says_how_to_use_it():
    assert "tools.family_clone" in (fc.__doc__ or "")


def test_a_subtracted_literal_is_the_negative_value_too():
    # 089C0EA8: the frame slot 12 moves, the string header at data - 12 does not
    with pytest.raises(Refused, match="values that part"):
        clone_text("call(frame.at(0xCu)); head = data - 0xCu;", [0xC, -0xC], [4, -0xC])
    assert clone_text("GuestFrame frame(ctx, 0x30u);", [-0x30, 0x30], [-0x40, 0x40]) == "GuestFrame frame(ctx, 0x40u);"


def test_a_shift_amount_never_changes():
    assert clone_text("load(self + (index << 2u) + 2u)", [2], [6]) == "load(self + (index << 2u) + 6u)"


def test_a_factor_that_would_change_is_refused():
    with pytest.raises(Refused, match="factor"):
        clone_text("load(self + index * 12u + 12u)", [12], [16])
    assert clone_text("load(self + index * 12u + 16u)", [12, 16], [12, 20]) == "load(self + index * 12u + 20u)"


def test_the_lui_half_of_an_address_moves_with_it():
    text = "ctx.gpr[2] = 0x08CE0000u; ctx.gpr[4] = word(rt, 0x08CE6DE0u);"
    assert clone_text(text, [0x08CE6DE0], [0x08CF6648]) == "ctx.gpr[2] = 0x08CF0000u; ctx.gpr[4] = word(rt, 0x08CF6648u);"
    assert clone_text(text, [0x08CE6DE0], [0x08CE6DE4]).startswith("ctx.gpr[2] = 0x08CE0000u;")


def test_a_float_load_of_a_static_address_is_a_value():
    # lui $v0, hi; jr $ra; lwc1 $f0, lo($v0): 088AB3A4 kept the address of its template
    words, relocs = [0x3C020000, 0x03E00008, 0xC4400C10], {0: 0x10005, 2: 0x10006}
    values = member_values(words, 0x1000, relocs, [0, 0x4D8500], every=True)
    assert [(v.kind, v.value, v.sources) for v in values] == [("access", 0x08CDD110, (0, 2))]
    assert member_values(words, 0x1000, relocs, [0, 0x4D8500]) == []  # the row tools keep what they had


def test_a_displacement_from_a_static_address_is_a_value():
    # lui; addiu; lw $v0, 0x20($v1): 08AD9DE8
    words, relocs = [0x3C030006, 0x246340D0, 0x8C620020, 0x03E00008, 0xAC640020], {0: 0x10005, 1: 0x10006}
    assert [v.value for v in member_values(words, 0x1000, relocs, [0, 0x4D8500], every=True)] == [0x08D405D0, 0x20, 0x20]


def test_a_difference_no_value_was_built_from_is_unexplained():
    assert unexplained([0xC4400C10], {0: 6}, [0xC44013A0], {0: 6}, set()) == [0]
    assert unexplained([0xC4400C10], {0: 6}, [0xC44013A0], {0: 6}, {0}) == []
    assert unexplained([0x24420000], {0: 0x10006}, [0x24420000], {0: 0x00006}, set()) == [0]  # another segment
    assert unexplained([0x08000400, 0], {}, [0x08000500, 0], {}, set()) == []  # a jump inside the function: same code


def test_the_register_bits_of_a_vfpu_access_are_code():
    assert not same_code([0xD8602A50], 0, [0xD8602A51], 0)
    assert same_code([0xD8602A50], 0, [0xD8602A60], 0)
