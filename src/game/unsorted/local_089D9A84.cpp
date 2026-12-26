// Functions that share the helpers of this file.
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float add_single(float a, float b) {
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    return a + b;
}

float add_single_first(float a, float b) {
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return a + b;
}

} // namespace

// 0x089D9A84 (a0 = this): 0x089D83F4 answers the float stored at +0x98 (and the word +0x94 is cleared), the virtual
// +0x1C8 answers a count, the count is walked from the index at +0xA4: the virtual +0x1D4 answers an object whose
// three floats at +0xC..+0x14 are summed onto the float at +0x98 and stored there; the walk stops when the float
// at +0x90 is below the sum. v0 ends as the last virtual's object pointer, or count - 1 when the walk reached the
// count, or the count itself when it was not above zero.
GT_FUNCTION(0x089D9A84u, func_089D9A84, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    Frame frame(game, 0x30u);
    put(game, self + 0x94u, 0u);
    const float start = func_089D83F4(game, self);
    put_float(game, self + 0x98u, start);
    const u32 count = call_pointer(game, word(game, word(game, self) + 0x1C8u), {self}).v0;
    put(game, self + 0xA4u, 0u);
    u32 index = 0u;
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const float previous = float_at(game, self + 0x98u);
            const u32 vtable = word(game, self);
            const u32 flag = u8_at(game, self + 0x8Cu);
            put_float(game, self + 0x94u, previous);
            const u32 object_slot = word(game, vtable + 0x1D4u);
            u32 argument_value = index;
            if (flag != 0u) {
                const u32 answer = call_pointer(game, word(game, vtable + 0x1C8u), {self, index}).v0;
                argument_value = answer - index - 1u;
            }
            const u32 object = call_pointer(game, object_slot, {self, argument_value}).v0;
            const float sum = add_single_first(add_single_first(float_at(game, object + 0xCu), float_at(game, object + 0x10u)),
                                               float_at(game, object + 0x14u));
            const float value = add_single(previous, sum);
            put_float(game, self + 0x98u, value);
            if (float_at(game, self + 0x90u) < value) {
                index = word(game, self + 0xA4u);
                result = object;  // v0 stays the last virtual's answer
                break;
            }
            index = word(game, self + 0xA4u) + 1u;
            put(game, self + 0xA4u, index);
            if (static_cast<s32>(index) >= static_cast<s32>(count)) {
                result = 0u;  // slt v0, s1, s3 left a zero
                break;
            }
        }
    } else {
        index = word(game, self + 0xA4u);
        result = count;
    }
    if (count == index) {
        answer_2 = index - 1u; result = answer_2;
        put(game, self + 0xA4u, answer_2);
    }
    return result;
}

} // namespace gt::game
