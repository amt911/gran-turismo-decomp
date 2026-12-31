// Functions that share the helpers of this file.
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// Entry `index` (a1) of the table at word(self) + 0x218, 144 bytes each. When its signed halfword at +2 is positive: marks it
// (+0x88 = 1, +0x89 = 0, +0x84 = word(table + 0x51C)) and returns that word; otherwise returns 1.
GT_FUNCTION(0x088E4BC8u, mark_table_entry, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 index)) {
    const Ptr<Object_088EB410> table = self->f0;
    const Ptr<Object_088E4BC8_entry> entry = table + ((index << 4) + (index << 7)) + 0x218u;
    if (static_cast<s32>(sext(entry->f2, 16u)) <= 0) return;
    entry->f88 = 1u;
    const u32 answer = table->f51C;
    entry->f89 = 0u;
    entry->f84 = answer;
}

// Float to fixed point: x = f12 * 60. The word at self + 0x1B0 is trunc(x); when x >= 2^31 it is trunc(x - 2^31) | 0x80000000.
GT_FUNCTION(0x08977610u, set_time_after_last_input, Void, (Game &game, Ptr<Object_08977610> self, float input_value)) {
    const float scaled_value = hot::psp_mul(input_value, 60.0f);
    const float high_threshold = 2147483648.0f;
    float excess_value = scaled_value - high_threshold;
    const bool high = high_threshold <= scaled_value;
    u32 value = static_cast<u32>(trunc_w_s(scaled_value));
    if (high) {
        const u32 shifted = static_cast<u32>(trunc_w_s(excess_value));
        excess_value = std::bit_cast<float>(shifted);
        value = shifted | 0x80000000u;
    }
    self->idle_ticks = value;
}

// Calls 0x08C74FAC(self, 0, word(word(self) - 0xC), 1, character sign-extended from a byte), then returns self.
GT_FUNCTION(0x08C75170u, assign_character_2, Word, (Game &game, Ptr<Object_08C75170> self, u32 character)) {
    GT_FRAME(0x10u);
    const u32 vtable = self->f0;
    const u32 tag = sext(character, 8u);
    func_08C74FAC(game, self, 0u, word(game, vtable - 0xCu), 1u, tag);
    return self;
}

} // namespace gt::game
