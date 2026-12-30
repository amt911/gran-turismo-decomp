// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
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

// Converts the turn fraction at word(car+8)+0x590 (in 1/60 units) into whole turns, truncating toward
// zero; stores the count at object+0x58E and leaves v0 and f0 holding it.
GT_FUNCTION(0x08940120u, truncate_turn_fraction_to_whole_turns, Void, (Game &game, Ptr<Car> car)) {
    const Ptr<CarState> object = car->state;
    const float scaled = hot::psp_mul(object->engine_speed, 60.0f);
    const float turns = scaled / std::bit_cast<float>(0x40C90FDBu);
    const s32 whole = trunc_w_s(turns);
    object->rpm_limit = static_cast<u32>(whole);
}

// what is left of `dividend` after whole times `divisor`; with `wrap_negative`, a negative dividend gets one more divisor
GT_FUNCTION(0x08B28E04u, compute_float_remainder, Float, (Game &, u32 wrap_negative, float dividend, float divisor)) {
    const float quotient = dividend / divisor;
    const bool negative = dividend < 0.0f;
    const float truncated = std::bit_cast<float>(trunc_w_s(quotient));  // the whole number, still as an integer
    const float whole = static_cast<float>(static_cast<s32>(bits_of(truncated)));
    const float remainder = dividend - hot::psp_mul(divisor, whole);
    if ((wrap_negative & 0xFFu) == 0u) return remainder;
    if (negative) return remainder + divisor;
    return remainder;
}

// Stores a non-negative 16-bit value into a per-index halfword table at base+0x948 when index < 0x20.
GT_FUNCTION(0x08B40B48u, set_table_entry, Void, (Game &game, Ptr<Object_08B08450> self, u32 raw_index, u32 raw_value)) {
    const u32 index = sext(raw_index, 16u);
    const u32 value = sext(raw_value, 16u);
    if (static_cast<s32>(index) < 0x20) {
        if (static_cast<s32>(value) >= 0) {
            self->table_entries[index] = value;
        }
    }
}

} // namespace gt::game
