// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Calls the virtual method at `slot` on the object of every node of the list whose first node is at `head`; `link` is the offset of the
// next pointer in a node. Returns what the last method left, or `empty_result` for an empty list.
u32 for_each_by_link(Game &game, u32 head, u32 empty_result, u32 link, u32 slot) {
    Frame frame(game, 0x10u);
    u32 result = empty_result;
    for (u32 node = word(game, head); node != 0u; node = word(game, node + link)) {
        const u32 object = word(game, node);
        result = call_virtual(game, object, slot, {object}).v0;
    }
    return result;
}
// Stores a float as an unsigned integer, the compiler's float-to-unsigned: values from 2^31 up are shifted down and get the top bit back.
u32 float_to_unsigned(float value) {
    const float two_31 = float_of(0x4F000000u);
    if (two_31 <= value) return truncated_word(value - two_31) | 0x80000000u;
    return truncated_word(value);
}
// Addition that keeps the NaN of the first operand, as `add.s fd, fs, ft` does with fs: the compiler may swap the operands of a plain `+`.
float ordered_add(float first, float second) {
    if (std::isnan(first)) return first;
    return first + second;
}
// `mul.s` with the NaN of the first operand when that is one, whatever order the compiler gives the host's operands.
float ordered_mul(float first, float second) {
    if (std::isnan(first)) return float_of(bits_of(first) | 0x00400000u);
    return psp_mul(first, second);
}

} // namespace

// Four floats of the section (+4, +8, +0xC, +0x10) to the halfwords out+0x16, +0x18, +0x12, +0x14 as unsigned integers, the float
// +0x14 times 10000 truncated to out+0x40, the halfwords +0x30 / +0x32 copied to out+0x34 / +0x36.
GT_FUNCTION(0x0892E424u, func_0892E424, Void, (Game &game, u32, u32 out, u32 buffer)) {
    put16(game, out + 0x16u, float_to_unsigned(float_at(game, buffer + 4u)));
    put16(game, out + 0x18u, float_to_unsigned(float_at(game, buffer + 8u)));
    put16(game, out + 0x12u, float_to_unsigned(float_at(game, buffer + 0xCu)));
    put16(game, out + 0x14u, float_to_unsigned(float_at(game, buffer + 0x10u)));
    put16(game, out + 0x40u, truncated_word(psp_mul(float_at(game, buffer + 0x14u), float_of(0x461C4000u))));
    put16(game, out + 0x34u, u16_at(game, buffer + 0x30u));
    put16(game, out + 0x36u, u16_at(game, buffer + 0x32u));
}

// Calls method 0x14 of every object of the list at 0x08CFFA28 (next pointer at +4).
GT_FUNCTION(0x08AB9FC0u, func_08AB9FC0, Word, (Game &game)) {
    return for_each_by_link(game, 0x08CFFA28u, 0x08D00000u, 4u, 0x14u);
}

// Calls method 0x10 of every object of the list at 0x08CFFA24 (next pointer at +8).
GT_FUNCTION(0x08ABA1B4u, func_08ABA1B4, Word, (Game &game)) {
    return for_each_by_link(game, 0x08CFFA24u, 0x08D00000u, 8u, 0x10u);
}

// Determinant of a 4x4 matrix by 2x2 minors: eight elements in the float registers, the other eight on the caller's stack.
GT_FUNCTION(0x08B51400u, func_08B51400, Float, (Game &game, float a, float b, float c, float d, float e, float f, float g, float h)) {
    Frame frame(game, 0x10u);
    const float i = float_at(game, frame.at(0x10u));
    const float k = float_at(game, frame.at(0x18u));
    const float l = float_at(game, frame.at(0x1Cu));
    const float o = float_at(game, frame.at(0x28u));
    const float p = float_at(game, frame.at(0x2Cu));
    const float j = float_at(game, frame.at(0x14u));
    const float n = float_at(game, frame.at(0x24u));
    const float m = float_at(game, frame.at(0x20u));

    const float first = ordered_mul(a, f) - ordered_mul(e, b);
    const float first_other = ordered_mul(k, p) - ordered_mul(o, l);
    const float second = ordered_mul(a, j) - ordered_mul(b, i);
    const float second_other = ordered_mul(p, g) - ordered_mul(o, h);
    const float third = ordered_mul(a, n) - ordered_mul(b, m);
    const float third_other = ordered_mul(l, g) - ordered_mul(k, h);
    const float fourth = ordered_mul(e, j) - ordered_mul(f, i);
    const float fourth_other = ordered_mul(p, c) - ordered_mul(o, d);
    const float fifth = ordered_mul(e, n) - ordered_mul(f, m);
    const float fifth_other = ordered_mul(l, c) - ordered_mul(k, d);
    const float sixth = ordered_mul(i, n) - ordered_mul(j, m);
    const float sixth_other = ordered_mul(h, c) - ordered_mul(g, d);

    float result = ordered_mul(first, first_other) - ordered_mul(second, second_other);
    result = ordered_add(result, ordered_mul(third, third_other));
    result = ordered_add(result, ordered_mul(fourth, fourth_other));
    result = result - ordered_mul(fifth, fifth_other);
    result = ordered_add(result, ordered_mul(sixth, sixth_other));
    return result;
}

} // namespace gt::game
