// Functions that share the helpers of this file.
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

u32 first_accepting(Game &game, u32 argument_value) {
    u32 result = 0u;
    u32 node = g_08D74F44;
    if (node == 0u) {
        return table_destroy_methods;
    }
    for (;;) {
        const u32 entry = word(game, node + 4u);
        if ((result = call_pointer(game, word(game, entry), {argument_value}).v0) != 0u) break;
        node = word(game, node);
        if (node == 0u) break;
    }
    return result;
}

} // namespace

// 0x0895DCB8: reads the halfword at +0x2B4 of entry index (index * 2 past the word at a0 + 0xC). When the float at +8 of the word at
// a0 + 0x14 is 1.0 that halfword is the result. Otherwise the result is trunc(that float * the halfword as a float, a negative
// halfword folded as (h >> 1 | h & 1) doubled, as the asm does).
GT_FUNCTION(0x0895DCB8u, get_scaled_entry_halfword, Word, (Game &game, Ptr<Car> self, u32 index)) {
    const float scale = self->telemetry->f8;
    const u32 entry = (index << 1) + self->record;
    const u32 half = u16_at(game, entry + 0x2B4u);
    u32 result = half;
    if (scale != 1.0f) {
        float value = static_cast<float>(static_cast<s32>(half));
        if (static_cast<s32>(half) < 0) {
            const u32 halved = (half >> 1) | (half & 1u);
            value = static_cast<float>(static_cast<s32>(halved));
            value = value + value;
        }
        result = static_cast<u32>(trunc_w_s(hot::psp_mul(scale, value)));
    }
    return result;
}

// 0x0895DD1C: reads the halfword at +0x2A6 of entry index (index * 2 past the word at a0 + 0xC). When the float at +8 of the word at
// a0 + 0x14 is 1.0 that halfword is the result. Otherwise the result is trunc(that float * the halfword as a float, a negative
// halfword folded as (h >> 1 | h & 1) doubled, as the asm does).
GT_FUNCTION(0x0895DD1Cu, get_scaled_gear_value_a, Word, (Game &game, Ptr<Car> self, u32 index)) {
    const float scale = self->telemetry->f8;
    const u32 entry = (index << 1) + self->record;
    const u32 half = u16_at(game, entry + 0x2A6u);
    u32 result = half;
    if (scale != 1.0f) {
        float value = static_cast<float>(static_cast<s32>(half));
        if (static_cast<s32>(half) < 0) {
            const u32 halved = (half >> 1) | (half & 1u);
            value = static_cast<float>(static_cast<s32>(halved));
            value = value + value;
        }
        result = static_cast<u32>(trunc_w_s(hot::psp_mul(scale, value)));
    }
    return result;
}

GT_FUNCTION(0x08B20C48u, find_first_accepting, Word, (Game &game, u32 a0)) {
    GT_FRAME(0x10u);
    return first_accepting(game, a0);
}

} // namespace gt::game
