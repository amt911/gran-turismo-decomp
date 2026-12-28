"""tools.native_locals: names and types for the places of a stack frame."""

from __future__ import annotations

from tools.native_locals import Known, convert, plain_addresses, read_known

TYPES = """
GT_STRUCT(Object_Pair, 0x8) {
    GT_STRUCT_BEGIN(Object_Pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_Big, 0x10) {
    GT_STRUCT_BEGIN(Object_Big, 0x10)
    GT_MEMBER(Object_Pair, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_Half, 0x2) {
    GT_STRUCT_BEGIN(Object_Half, 0x2)
    GT_MEMBER(u8, f0, 0x0);
};
"""
CALLS = """
GT_DECLARE(0x08900000u, takes_pair, Word, (Game &game, Ptr<Object_Pair> pair, u32 more), (game, pair, more))
GT_DECLARE(0x08900004u, takes_word, Word, (Game &game, Ptr<u32> out), (game, out))
GT_DECLARE(0x08900008u, takes_any, Word, (Game &game, u32 out), (game, out))
GT_DECLARE_VARIADIC(0x08900014u, prints, Word, (Game &game, Ptr<Object_Pair> pair, u32 text, auto... more), (game, pair, text, more...), (Game &game, Ptr<Object_Pair> pair, u32 text), (game, pair, text))
GT_DECLARE(0x08900010u, takes_half, Void, (Game &game, Ptr<Object_Half> half), (game, half))
GT_DECLARE(0x0890000Cu, takes_big, Void, (Game &game, Ptr<Object_Big> big), (game, big))
"""
KNOWN: Known = read_known([TYPES], [CALLS])


def function(*lines: str, size: str = "0x20u") -> str:
    return "GT_FUNCTION(0x08900100u, func_08900100, Word, (Game &game, u32 self)) {\n" + "".join(f"    {line}\n" for line in (f"GT_FRAME({size});", *lines)) + "}\n"


def body(*lines: str, size: str = "0x20u") -> list[str]:
    text = convert(function(*lines, size=size), KNOWN).text
    return [line.strip() for line in text.splitlines()[1:-1]]


def test_a_word_that_only_this_function_uses():
    assert body("put(game, frame.at(4u), self + 1u);", "return word(game, frame.at(4u));") == [
        "GT_FRAME(0x20u);", "GT_LOCAL(u32, local_4, 4u);", "local_4 = self + 1u;", "return local_4;"]


def test_each_width_and_sign():
    assert body("put8(game, frame.at(4u), self);", "put_float(game, frame.at(8u), 1.0f);", "return u8_at(game, frame.at(4u)) + s16_at(game, frame.at(0xCu));")[1:] == [
        "GT_LOCAL(u8, local_4, 4u);", "GT_LOCAL(float, local_8, 8u);", "GT_LOCAL(s16, local_C, 0xCu);", "local_4 = self;", "local_8 = 1.0f;", "return local_4 + local_C;"]


def test_two_widths_at_one_place_stay():
    lines = ["put(game, frame.at(4u), self);", "return u8_at(game, frame.at(4u));"]
    assert body(*lines) == ["GT_FRAME(0x20u);", *lines]
    overlapped = ["put(game, frame.at(4u), self);", "return u8_at(game, frame.at(6u));"]
    assert body(*overlapped) == ["GT_FRAME(0x20u);", *overlapped]


def test_a_float_whose_bits_are_read():
    assert body("put_float(game, frame.at(4u), 1.0f);", "put(game, frame.at(4u), 0u);", "return word(game, frame.at(4u));")[1:] == [
        "GT_LOCAL(float, local_4, 4u);", "local_4 = 1.0f;", "bits(local_4) = 0u;", "return bits(local_4);"]


def test_a_place_that_has_a_name_keeps_it_and_its_comment():
    assert body("const u32 found = frame.at(8u);  // what it finds", "takes_word(game, found);", "return word(game, found);") == [
        "GT_FRAME(0x20u);", "GT_LOCAL(u32, found, 8u);  // what it finds", "takes_word(game, &found);", "return found;"]


def test_what_has_a_name_already_is_left_as_it_is():
    lines = ["GT_LOCAL(Object_Pair, pair, 8u);", "takes_pair(game, &pair, 1u);", "put(game, frame.at(0xCu), self);", "return word(game, frame.at(0x10u));"]
    assert body(*lines) == ["GT_FRAME(0x20u);", "GT_LOCAL(u32, local_10, 0x10u);", *lines[:3], "return local_10;"]
    # an object that starts before it ends there
    grown = ["GT_LOCAL(u32, local_C, 0xCu);", "takes_pair(game, frame.at(8u), 1u);", "return local_C;"]
    assert body(*grown) == ["GT_FRAME(0x20u);", *grown]


def test_a_name_of_another_block_does_not_matter():
    lines = ["if (self != 0u) {", "GT_LOCAL(float, local_4, 4u);", "local_4 = 1.0f;", "}"]
    assert body(*lines, "if (self == 0u) {", "const u32 other = frame.at(4u);", "put(game, other, 1u);", "}")[1:] == [
        *lines, "if (self == 0u) {", "GT_LOCAL(u32, other, 4u);", "other = 1u;", "}"]


def test_an_address_given_as_a_plain_number():
    # up to the next object there is room for this word only
    assert body("takes_any(game, frame.at(4u));", "takes_word(game, frame.at(8u));", "return word(game, frame.at(4u));")[1:] == [
        "GT_LOCAL(u32, local_4, 4u);", "GT_LOCAL(u32, local_8, 8u);", "takes_any(game, address_of(local_4));", "takes_word(game, &local_8);", "return local_4;"]


def test_an_address_whose_length_nobody_knows_stays():
    lines = ["takes_any(game, frame.at(4u));", "return word(game, frame.at(4u));"]
    assert body(*lines) == ["GT_FRAME(0x20u);", *lines]


def test_a_place_after_an_address_of_unknown_length_may_be_part_of_it():
    lines = ["put(game, frame.at(4u), 0u);", "put(game, frame.at(8u), 0u);", "takes_any(game, frame.at(4u));", "return 0u;"]
    assert body(*lines) == ["GT_FRAME(0x20u);", *lines]
    whole = body(*lines[:2], "takes_any(game, frame.at(4u));", "takes_word(game, frame.at(0xCu));", "return 0u;")
    assert whole[1:] == ["GT_LOCAL(u32[2], local_4, 4u);", "GT_LOCAL(u32, local_C, 0xCu);", "local_4[0] = 0u;", "local_4[1] = 0u;", "takes_any(game, address_of(local_4[0]));",
                         "takes_word(game, &local_C);", "return 0u;"]


def test_what_a_function_does_with_a_plain_address_says_what_is_there():
    source = """GT_FUNCTION(0x08900200u, fills, Void, (Game &game, u32 value, u32 out)) {
    if (out != 0u) put(game, out, value);
}
GT_FUNCTION(0x08900204u, passes, Void, (Game &game, u32 out)) {
    fills(game, 3u, out);
}
GT_FUNCTION(0x08900208u, two, Void, (Game &game, u32 out)) {
    fills(game, 3u, out);
    put(game, out + 4u, 1u);
}
GT_FUNCTION(0x0890020Cu, hands_on, Void, (Game &game, u32 out)) {
    put(game, out, 1u);
    call_virtual(game, 1u, 0x10u, {out});
}
"""
    kinds = plain_addresses([source], KNOWN)
    assert kinds == {("fills", 1): "u32", ("passes", 0): "u32"}
    known = Known(KNOWN.size, KNOWN.members, KNOWN.takes, kinds)
    text = convert(function("passes(game, frame.at(4u));", "return word(game, frame.at(4u));"), known).text
    assert "GT_LOCAL(u32, local_4, 4u);" in text and "passes(game, address_of(local_4));" in text


def test_the_type_that_has_every_member_when_two_functions_name_it_differently():
    assert body("takes_word(game, frame.at(8u));", "put_float(game, frame.at(0xCu), 1.0f);", "return takes_pair(game, frame.at(8u), 1u);")[1:] == [
        "GT_LOCAL(Object_Pair, local_8, 8u);", "takes_word(game, &local_8.f0);", "local_8.f4 = 1.0f;", "return takes_pair(game, &local_8, 1u);"]


def test_a_function_that_calls_it_something_else_gets_it_as_that():
    assert body("takes_pair(game, frame.at(8u), 1u);", "takes_big(game, frame.at(8u));", "return 0u;")[1:] == [
        "GT_LOCAL(Object_Big, local_8, 8u);", "takes_pair(game, pointer_cast<Object_Pair>(&local_8), 1u);", "takes_big(game, &local_8);", "return 0u;"]


def test_the_header_of_the_struct_is_included():
    known = Known(KNOWN.size, KNOWN.members, KNOWN.takes, {}, {"Object_Pair": "0890.hpp"})
    text = convert('#include "gt/functions/0890.hpp"\n' + function("return takes_pair(game, frame.at(8u), 1u);"), known).text
    assert text.startswith('#include "gt/types/0890.hpp"\n#include "gt/functions/0890.hpp"\n')


def test_two_blocks_that_use_the_same_place_for_two_variables():
    lines = ["if (self != 0u) {", "const u32 found = frame.at(8u);", "takes_word(game, found);", "return word(game, found);", "}",
             "const u32 other = frame.at(8u);", "takes_pair(game, other, 0u);", "return 0u;"]
    assert body(*lines)[1:] == ["if (self != 0u) {", "GT_LOCAL(u32, found, 8u);", "takes_word(game, &found);", "return found;", "}",
                                "GT_LOCAL(Object_Pair, other, 8u);", "takes_pair(game, &other, 0u);", "return 0u;"]


def test_a_struct_by_the_function_that_takes_it():
    assert body("put(game, frame.at(8u), self);", "put_float(game, frame.at(0xCu), 1.0f);", "return takes_pair(game, frame.at(8u), 1u);")[1:] == [
        "GT_LOCAL(Object_Pair, local_8, 8u);", "local_8.f0 = self;", "local_8.f4 = 1.0f;", "return takes_pair(game, &local_8, 1u);"]


def test_a_member_of_a_struct_inside_the_struct():
    assert body("put(game, frame.at(4u), self);", "put8(game, frame.at(0xCu), 1u);", "takes_big(game, frame.at(0u));", "return 0u;")[1:] == [
        "GT_LOCAL(Object_Big, local_0, 0u);", "local_0.f4.f0 = self;", "local_0.fC = 1u;", "takes_big(game, &local_0);", "return 0u;"]


def test_a_struct_without_that_member_stays():
    lines = ["put8(game, frame.at(9u), 1u);", "return takes_pair(game, frame.at(8u), 1u);"]
    assert body(*lines) == ["GT_FRAME(0x20u);", *lines]
    past_its_end = ["put(game, frame.at(0x10u), 1u);", "return takes_pair(game, frame.at(8u), 1u);"]
    assert body(*past_its_end) == ["GT_FRAME(0x20u);", *past_its_end]


def test_a_place_worked_out_at_run_time_leaves_the_object_it_is_in():
    lines = ["put(game, frame.at(4u + self * 4u), 1u);", "put(game, frame.at(0u), 1u);", "return word(game, frame.at(8u));"]
    assert body(*lines)[1:] == ["GT_LOCAL(u32, local_0, 0u);", lines[0], "local_0 = 1u;", lines[2]]
    after = [*lines[:2], "takes_word(game, frame.at(8u));", "return 0u;"]
    assert body(*after)[1:] == ["GT_LOCAL(u32, local_0, 0u);", "GT_LOCAL(u32, local_8, 8u);", lines[0], "local_0 = 1u;", "takes_word(game, &local_8);", "return 0u;"]


def test_a_copy_of_the_variable_is_made_now():
    assert "const u32 kept = local_4;" in body("put(game, frame.at(4u), self);", "const auto kept = word(game, frame.at(4u));", "return kept;")
    assert "const float kept = local_4;" in body("put_float(game, frame.at(4u), 1.0f);", "const auto kept = float_at(game, frame.at(4u));", "return 0u;")


def test_a_name_that_is_taken_and_a_place_with_two_names_stay():
    taken = ["const u32 local_4 = self;", "put(game, frame.at(4u), local_4);", "return 0u;"]
    assert body(*taken) == ["GT_FRAME(0x20u);", *taken]
    two = ["const u32 a = frame.at(4u);", "const u32 b = frame.at(4u);", "put(game, a, 1u);", "return word(game, b);"]
    assert body(*two) == ["GT_FRAME(0x20u);", *two]


def test_a_name_given_inside_a_block_or_used_in_another_way_stays():
    lines = ["for (u32 i = 0u; i < 4u; ++i) put8(game, found + i, 0u);", "return word(game, found);"]
    lines = ["const u32 found = frame.at(8u);", *lines]
    assert body(*lines) == ["GT_FRAME(0x20u);", *lines]


def test_saved_registers_are_the_end_of_what_is_before_them():
    assert body("const Saved saved(game, frame, {{16u, 0x8u}, {31u, 0xCu}});", "takes_any(game, frame.at(4u));", "return word(game, frame.at(4u));")[1:] == [
        "GT_LOCAL(u32, local_4, 4u);", "const Saved saved(game, frame, {{16u, 0x8u}, {31u, 0xCu}});", "takes_any(game, address_of(local_4));", "return local_4;"]


def test_functions_named_to_be_left():
    source = function("put(game, frame.at(4u), self);", "return 0u;")
    assert convert(source, KNOWN, keep={0x08900100}).text == source


def test_a_short_function_inside_the_function_has_parameters_too():
    assert body("const auto fill = [&](u32 value, Ptr<Object_Pair> pair) { pair->f0 = value; };", "fill(3u, frame.at(8u));", "return word(game, frame.at(8u));")[1:] == [
        "GT_LOCAL(Object_Pair, local_8, 8u);", "const auto fill = [&](u32 value, Ptr<Object_Pair> pair) { pair->f0 = value; };", "fill(3u, &local_8);", "return local_8.f0;"]


def test_a_lambda_without_parameters_returns_a_value_too():
    assert body("put(game, frame.at(4u), self);", "const auto kept = [&] { return word(game, frame.at(4u)); };", "return kept();")[3] == "const auto kept = [&] { return static_cast<u32>(local_4); };"


def test_a_word_that_is_read_and_written_as_a_float():
    assert body("takes_word(game, frame.at(4u));", "put_float(game, frame.at(4u), 1.0f + 2.0f);", "const u32 same = std::bit_cast<u32>(float_at(game, frame.at(4u)));",
                "return takes_word(game, float_at(game, frame.at(4u)));")[1:] == [
        "GT_LOCAL(u32, local_4, 4u);", "takes_word(game, &local_4);", "local_4 = bits_of(1.0f + 2.0f);", "const u32 same = local_4;",
        "return takes_word(game, float_of(local_4));"]


def test_a_float_that_was_moved_as_a_word():
    assert body("put_float(game, frame.at(4u), 1.0f);", "const float f = std::bit_cast<float>(word(game, frame.at(4u)));", "return std::bit_cast<u32>(float_at(game, frame.at(4u)));")[1:] == [
        "GT_LOCAL(float, local_4, 4u);", "local_4 = 1.0f;", "const float f = local_4;", "return bits(local_4);"]


def test_a_place_used_before_it_gets_its_name_stays():
    lines = ["put(game, frame.at(4u), 1u);", "const u32 a = frame.at(4u);", "return word(game, a);"]
    assert body(*lines) == ["GT_FRAME(0x20u);", *lines]


def test_one_place_that_two_blocks_use_as_two_types_has_one_name_only():
    lines = ["put(game, frame.at(8u), 1u);", "{", "const u32 found = frame.at(4u);", "takes_word(game, found);", "takes_pair(game, frame.at(8u), 1u);", "}", "return word(game, frame.at(8u));"]
    text = "\n".join(body(*lines))
    assert text.count("GT_LOCAL(") == text.count("local_8, 8u);") + 1 and text.count("local_8, 8u);") == 1


def test_a_struct_where_it_would_not_be_aligned_stays():
    assert body("takes_half(game, frame.at(1u));", "return 0u;") == ["GT_FRAME(0x20u);", "takes_half(game, frame.at(1u));", "return 0u;"]
    assert body("takes_half(game, frame.at(2u));", "return 0u;")[1] == "GT_LOCAL(Object_Half, local_2, 2u);"


def test_a_function_that_takes_any_number_of_things_gets_values():
    assert body("put(game, frame.at(4u), 1u);", "prints(game, frame.at(8u), 5u, word(game, frame.at(4u)), frame.at(8u));", "return 0u;")[1:] == [
        "GT_LOCAL(u32, local_4, 4u);", "GT_LOCAL(Object_Pair, local_8, 8u);", "local_4 = 1u;", "prints(game, &local_8, 5u, static_cast<u32>(local_4), address_of(local_8));", "return 0u;"]


def test_a_list_of_addresses_is_one_of_numbers():
    assert body("takes_pair(game, frame.at(8u), 1u);", "for (const u32 one : {self, frame.at(8u)}) release(game, one);", "return 0u;")[2:4] == [
        "takes_pair(game, &local_8, 1u);", "for (const u32 one : {self, address_of(local_8).address}) release(game, one);"]


def test_a_short_function_that_returns_a_place_returns_its_value():
    assert body("put(game, frame.at(4u), 1u);", "const auto now = [&]() { return word(game, frame.at(4u)); };", "return now();")[1:] == [
        "GT_LOCAL(u32, local_4, 4u);", "local_4 = 1u;", "const auto now = [&]() { return static_cast<u32>(local_4); };", "return now();"]


def test_a_name_that_becomes_a_variable_is_no_longer_an_address_for_what_stays():
    lines = ["const u32 copy = frame.at(4u);", "const u32 holder = frame.at(8u);", "put(game, copy, self);", "unknown(game, holder);", "put8(game, copy + 8u, self);", "return word(game, copy) + u8_at(game, copy + 8u);"]
    assert body(*lines)[1:] == ["GT_LOCAL(u32, copy, 4u);", lines[1], "copy = self;", lines[3], "put8(game, frame.at(0xCu), self);", "return copy + u8_at(game, frame.at(0xCu));"]
