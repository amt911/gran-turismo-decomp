"""tools.literal_check: a literal typed wrongly is found, the lui / ori pair and the call targets are known."""

from tools import literal_check

SOURCE = """\
// comment 0xDEAD0000 is ignored
void func_08000010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call(0x08C49F24u, 0x01111111u, 0x38u);  // 0x99999999 in a comment
}

[[maybe_unused]] void func_08000040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call(0x11111111u);
}
"""

LINES = {
    0x08000010: [
        "  08000010: 3C020111  lui         $v0, 0x111",
        "  08000014: 34421111  ori         $v0, $v0, 0x1111",
        "  08000018: 0C000000  jal         func_000000  -> func_08C49F24",
        "  0800001C: 24050038  addiu       $a1, $zero, 0x38",
    ],
    0x08000040: [
        "  08000040: 3C020111  lui         $v0, 0x111",
        "  08000044: 34421111  ori         $v0, $v0, 0x1111",
    ],
}


def test_function_literals_strip_comments_and_small_values():
    found = literal_check.function_literals(SOURCE)
    assert found[0x08000010] == {0x08C49F24, 0x01111111, 0x38}
    assert found[0x08000040] == {0x11111111}


def test_the_typed_digit_batch_90_got_wrong_is_reported():
    missing = literal_check.check(SOURCE, lambda address: LINES[address])
    assert missing == [(0x08000040, 0x11111111)]


def test_negative_immediates_and_allow_list():
    assert literal_check.disassembly_values(["  0: 0  addiu       $a1, $a1, -0x4"]) >= {4, 0xFFFFFFFC}
    assert literal_check.disassembly_values(["  0: 0  addiu       $a1, $zero, -4"]) >= {0xFFFFFFFC}
    allowed = literal_check.check(SOURCE, lambda address: LINES[address], {0x08000040: {0x11111111}})
    assert allowed == []


def test_a_one_line_wrapper_does_not_swallow_the_next_function():
    source = "void func_08000010(a &rt, b &ctx) { wrapper<1u>(rt, ctx, 0x08C49F24u); }\nvoid func_08000040(a &rt, b &ctx) { wrapper<1u>(rt, ctx, 0x08C49F74u); }\n"
    assert literal_check.function_literals(source) == {0x08000010: {0x08C49F24}, 0x08000040: {0x08C49F74}}


def test_a_function_with_real_parameters():
    source = "GT_FUNCTION(0x088BD23Cu, func_088BD23C, Float, (Game &game, u32 self)) {\n    return float_at(game, self + 0x6C4u);\n}\n"
    assert literal_check.function_literals(source) == {0x088BD23C: {0x6C4}}


def test_a_bare_lui_is_a_float_constant():
    assert 0x3F800000 in literal_check.pair_values(["  08000010: 3C013F80  lui         $at, 0x3F80"])


THROWING = """\
constexpr u32 kThrow = 0x08B62498u;
void func_08B5A960(Runtime &rt, AllegrexContext &ctx) {
    throw_call(frame, ctx, kThrow, 0x08B5A994u, {exception, 0x08CDBE98u});
}
"""
THROW_ASM = [
    "  08B5A960: 27BDFFF0  addiu       $sp, $sp, -0x10",
    "  08B5A984: 3C05004D  lui         $a1, 0x4D  [HI]",
    "  08B5A988: 24A57E98  addiu       $a1, $a1, 0x7E98  [LO] = 0x08CDBE98",
    "  08B5A98C: 0C0D7926  jal         func_35E498  -> func_08B62498",
]


def test_a_throw_calls_return_address_is_the_one_after_its_jal():
    assert literal_check.check(THROWING, lambda address: THROW_ASM) == []


def test_a_wrong_return_address_or_target_is_reported():
    wrong = THROWING.replace("0x08B5A994u", "0x08B5A990u")
    assert literal_check.check(wrong, lambda address: THROW_ASM) == [(0x08B5A960, 0x08B5A990)]
    other = [*THROW_ASM[:-1], "  08B5A98C: 0C0D7926  jal         func_35DE98  -> func_08B61E98", "  x 0x08B62498"]
    assert literal_check.check(THROWING, lambda address: other) == [(0x08B5A960, 0x08B5A994)]


def test_a_throw_call_target_may_be_a_literal():
    assert literal_check.check(THROWING.replace("kThrow, ", "0x08B62498u, "), lambda address: THROW_ASM) == []


JUMPING = """\
GT_FUNCTION(0x08B181E0u, inflate_file, Void, (Game &game, u32 self)) {
    const u32 ended = until_jump(game, self + kDeviceJumpPlace, 0x08B18218u, [&] { inflate(game, self); });
}
GT_FUNCTION(0x08B17104u, end_at_input_end, Void, (Game &game, u32 self)) {
    jump_out(game, frame, self + kMemoryJumpPlace, kInputIsOver, 0x08B17118u);
}
"""
JUMP_ASM = {
    0x08B181E0: ["  08B18210: 0C0DDCB9  jal         func_3772E4  -> func_08B7B2E4"],
    0x08B17104: ["  08B17110: 0C0DDCD3  jal         func_37734C  -> func_08B7B34C"],
}


def test_the_return_addresses_of_setjmp_and_longjmp_follow_their_jal():
    assert literal_check.check(JUMPING, JUMP_ASM.__getitem__) == []
    wrong = JUMPING.replace("0x08B18218u", "0x08B18214u").replace("0x08B17118u", "0x08B17114u")
    assert literal_check.check(wrong, JUMP_ASM.__getitem__) == [(0x08B17104, 0x08B17114), (0x08B181E0, 0x08B18214)]


def test_the_unwinder_has_a_name_in_a_header():
    source = """
GT_FUNCTION(0x08B62498u, throw_exception, Void, (Game &game, u32 object)) {
    if (!exceptions_in_cpp) return throw_call(frame, game.ctx, kUnwinderRaise, 0x08B624FCu, {object});
}
"""
    lines = ["  08B624F4: 0C0DC629  jal         func_3718A4  -> func_08B758A4"]
    assert literal_check.check(source, lambda _: lines) == []
    assert literal_check.check(source.replace("24FC", "2500"), lambda _: lines) == [(0x08B62498, 0x08B62500)]
