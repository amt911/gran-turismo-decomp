// Structured rewrites of functions from 0894F130 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894F130 {

using namespace gt::game::structured;

namespace {

// One half of a record's on/off pair at +0x30: whether each halfword of the four flag bytes at +flags is set while its float
// (first_value for the low one, the float at +second for the high one) is not zero.
static void put_active_pair_759(Runtime &rt, u32 record, u32 flags, u32 second, u32 result, float first_value) {
    const u32 bytes = word(rt, record + flags);
    put8(rt, record + result, (bytes & 0xFFFFu) != 0u && !(first_value == 0.0f) ? 1u : 0u);
    put8(rt, record + result + 1u, (bytes >> 16u) != 0u && !(float_at(rt, record + second) == 0.0f) ? 1u : 0u);
}

} // namespace

} // namespace st_0894F130
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0894F130;

// The reciprocal of the signed integer a0 scaled by the constant 0x3E8E38E4.
GT_FUNCTION(0x0894F130u, func_0894F130, Float, (Game &, u32 a0)) {
    const float scaled = static_cast<float>(signed_of(a0)) * float_of(0x3E8E38E4u);
    return 1.0f / scaled;
}

// Entry a0 - 1 of the float table at 0x08CF2F2C; entry 9 when a0 - 1 is not below 10.
GT_FUNCTION(0x0894F1A0u, func_0894F1A0, Float, (Game &game, u32 a0)) {
    u32 index = a0 - 1u;
    if (!(index < 10u)) index = 9u;
    return float_at(game, 0x08CF2F2Cu + index * 4u);
}

// Unpacks the byte record a1 into the float record a0. When 0x08945628 agrees and the low byte of a2 is zero, the floats
// at +0x24 and +0x28 are computed again from source bytes 0 and 1.
GT_FUNCTION(0x0894F1C8u, func_0894F1C8, Void, (Game &game, u32 record, u32 source, u32 a2)) {
    const u32 keep = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    const float hundredth = float_of(0x3C23D70Au);
    const float tenth = float_of(0x3DCCCCCDu);
    const auto number = [&](u32 offset) { return static_cast<float>(signed_of(u8_at(game, source + offset))); };

    const u32 first_raw = u8_at(game, source + 8u);
    const u32 bits = u8_at(game, source + 5u);
    const float first = static_cast<float>(signed_of(first_raw)) * hundredth;
    put_float(game, record, first);
    put_float(game, record + 4u, number(9u) * hundredth);
    const float third = number(0xAu) * hundredth;
    for (u32 i = 0u; i < 4u; ++i) put8(game, record + 0xCu + i, bit_field(bits, i, 1u));
    // The flag word is read before the float at +8 is stored; the two do not overlap.
    put_float(game, record + 8u, third);
    put_active_pair_759(game, record, 0xCu, 8u, 0x30u, first);

    const float second = number(0xCu) * hundredth;
    put_float(game, record + 0x10u, second);
    put_float(game, record + 0x14u, number(0xDu) * hundredth);
    const float last = number(0xEu) * hundredth;
    for (u32 i = 0u; i < 4u; ++i) put8(game, record + 0x1Cu + i, bit_field(bits, 4u + i, 1u));
    put_float(game, record + 0x18u, last);
    put_active_pair_759(game, record, 0x1Cu, 0x18u, 0x32u, second);

    put_float(game, record + 0x24u, number(0u) * tenth);
    put_float(game, record + 0x28u, number(1u) * hundredth);
    put_float(game, record + 0x20u, number(2u) * tenth);
    put_float(game, record + 0x2Cu, number(3u) * hundredth);

    if (func_08945628(game) == 0u || keep != 0u) return;
    const u32 divisor = u8_at(game, source);
    if (divisor != 0u) {
        put_float(game, record + 0x24u, func_0894F130(game, divisor));
    } else {
        put(game, record + 0x24u, 0u);
    }
    put_float(game, record + 0x28u, number(1u) * float_of(0x3E8E38E4u));
}

// Classifies the floats x, y, z (f12, f13, f14) into 0-4; the low byte of a0 is a flag that enables classes 4 and 2.
GT_FUNCTION(0x08952400u, func_08952400, Word, (Game &, u32 a0, float x, float y, float z)) {
    const u32 flag = a0 & 0xFFu;
    const bool agrees = flag != 0u && 0.0f < x * z;
    if (y == 0.0f || (!(y * x <= 0.0f) && !(0.0f <= x * (y - x)))) {
        return agrees ? 4u : 1u;
    }
    bool span = false;
    bool upper = false;
    if (!(x <= 0.0f)) {
        span = y < x;
    } else if (!(0.0f <= x)) {
        span = x < y;
        upper = !span;
    }
    if (span) {
        return flag == 0u || y * z <= 0.0f ? 3u : 2u;
    } else if (!upper && !(y <= x)) {
        return x < z ? 2u : 0u;
    } else {
        return !(x <= y) && z < x ? 2u : 0u;
    }
}

// On the object at a0+8: moves the halfword at +0x500 to +0x502, clears it and the bytes +0x50A, +0x50E, +0x50F.
GT_FUNCTION(0x089525A0u, func_089525A0, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    const u32 previous = u16_at(game, object + 0x500u);
    put8(game, object + 0x50Fu, 0u);
    put16(game, object + 0x500u, 0u);
    put16(game, object + 0x502u, previous);
    put8(game, object + 0x50Eu, 0u);
    put8(game, object + 0x50Au, 0u);
}

// The float at +0x10 of the 28-byte row of the table at 0x08CF334C picked by the state byte +0x778 of the object at a0+8.
GT_FUNCTION(0x08954AB8u, func_08954AB8, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    const u32 state = u8_at(game, object + 0x778u);
    return float_at(game, 0x08CF334Cu + state * 28u + 0x10u);
}

// Sets the state byte +0x778 (4, 2 or 0) of the object at a0+8 from its float +0x6C4 and two thresholds, then copies
// four words of that state's row in the table at 0x08CF334C to +0x77C..+0x788.
GT_FUNCTION(0x08954AECu, func_08954AEC, Void, (Game &game, u32 a0)) {
    const u32 table = 0x08CF334Cu;
    const u32 object = word(game, a0 + 8u);
    const u32 record = object + 0x778u;
    const float upper_threshold = float_at(game, table + 0x70u);
    const float value = float_at(game, object + 0x6C4u);
    if (upper_threshold <= value) {
        put8(game, record, 4u);
    } else if (float_at(game, table + 0x38u) <= value) {
        put8(game, record, 2u);
    } else {
        put8(game, record, 0u);
    }
    const u32 state = u8_at(game, record);
    put8(game, record + 1u, 0u);
    const u32 row = table + state * 28u;
    put(game, record + 4u, word(game, row + 8u));
    put(game, record + 8u, word(game, row + 0xCu));
    put(game, record + 0xCu, word(game, row + 0x14u));
    put(game, record + 0x10u, word(game, row + 0x18u));
}

// Float a1 of the array at +0x784 of the object at a0+8.
GT_FUNCTION(0x08954F18u, func_08954F18, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 8u);
    return float_at(game, object + 0x784u + a1 * 4u);
}

// The two words at +0x690 and +0x694 of the object at a0+8.
GT_FUNCTION(0x08955324u, func_08955324, DoubleWord, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    return pair(word(game, object + 0x690u), word(game, object + 0x694u));
}

// Input value of the owner at a0+8: with mode byte +3 equal to 2 or byte +0xE set, the float +0x758 scaled and clamped
// to +-1, else the signed halfword +0x508 / 8192. A non-null a1 receives the owner's byte +0x50C.
GT_FUNCTION(0x089558C8u, func_089558C8, Float, (Game &game, u32 a0, u32 gear)) {
    const u32 owner = word(game, a0 + 8u);
    if (gear != 0u) put8(game, gear, u8_at(game, owner + 0x50Cu));
    if (s8_at(game, owner + 3u) == 2 || u8_at(game, owner + 0xEu) != 0u) {
        float value = float_at(game, owner + 0x758u) * float_of(0x3F12AD5Du);
        if (1.0f < value) {
            value = 1.0f;
        } else if (value < -1.0f) {
            value = -1.0f;
        }
        return value;
    }
    return static_cast<float>(s16_at(game, owner + 0x508u)) * float_of(0x39000000u);
}

// Forwards its integer arguments to 0x0895601C with the float argument 1.0.
GT_FUNCTION(0x08956088u, func_08956088, Float, (Game &game, u32 a0)) {
    // A call, not tail_call: the callee takes a float argument.
    return func_0895601C(game, a0, 1.0f);
}

// Float a1 / 2 of the array at +0x330 of the table at a0+0xC.
GT_FUNCTION(0x08956740u, func_08956740, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0 + 0xCu);
    const u32 index = static_cast<u32>(signed_of(a1) >> 1);
    return float_at(game, table + 0x330u + index * 4u);
}

} // namespace gt::game
