// Structured rewrites of functions from 08947C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Records two bytes (a1 at +0x16, a2 at +0x17) on the object (a0) and sets its byte at +3 to 2 when the signed byte
// there is below 2; v0 is that test (1 when it is set, 0 otherwise).
GT_FUNCTION(0x08948B54u, func_08948B54, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, first = a1, second = a2;
    const s32 level = s8_at(game, self + 3u);
    put8(game, self + 0x16u, first);
    const u32 below = level < 2 ? 1u : 0u;
    put8(game, self + 0x17u, second);
    if (below == 0u) {
        return;
    }
    put8(game, self + 3u, 2u);
}

// Scales the float pair of the object at a0+8 by f12: the flag byte at +0x579 selects whether the sum is the pair
// (flag clear, while the signed half at +0x58E is below the limit at cfg+0xCC) or the pair minus the limit and 0x1F4
// (flag set); the scaled sum minus the float at +0x590 (f13) goes to 0x0894BFF4 with a0 = cfg and a1 = self.
GT_FUNCTION(0x08949128u, func_08949128, Float, (Game &game, u32 a0, float factor)) {
    const u32 self = word(game, a0 + 8u);
    const u32 cfg = word(game, a0 + 0xCu) + 0x170u;
    const s32 half = s16_at(game, self + 0x58Eu);
    bool sum = false;
    if (u8_at(game, self + 0x579u) == 0u) {
        if (half < static_cast<s32>(u16_at(game, cfg + 0xCCu))) {
            sum = true;
        } else {
            put8(game, self + 0x579u, 1u);
        }
    } else {
        const u32 threshold = u16_at(game, cfg + 0xCCu) - 0x1F4u;
        if (half < static_cast<s32>(threshold)) {
            put8(game, self + 0x579u, 0u);
            sum = true;
        }
    }
    float scaled = 0.0f;
    const float second = float_at(game, self + 0x580u);
    if (sum) {
        scaled = psp_mul(float_at(game, self + 0x57Cu) + second, factor);
    }
    scaled = scaled - second;
    const float extra = float_at(game, self + 0x590u);
    return func_0894BFF4(game, cfg, scaled, extra);
}

// Returns the float of the table at [a0+0xC]+0x270 entry n * +0x58 times the scale 0x08949D40(a0), where n is the byte
// at [a0+8]+0x5F8 (clamped to 1 when 0x0895BBB4(table) is nonzero); a value that is not positive becomes 0.
GT_FUNCTION(0x0894A0DCu, func_0894A0DC, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
    const u32 table = word(game, self + 0xCu) + 0x270u;
    const float scale = func_08949D40(game, self);
    const u32 record = word(game, self + 8u);
    u32 index = u8_at(game, record + 0x5F8u);
    if (func_0895BBB4(game, table) != 0u && index > 1u) index = 1u;
    const u32 entry = table + index * 4u;
    const float scaled = scale * float_at(game, entry + 0x58u);
    const float result = scaled <= 0.0f ? 0.0f : scaled;
    return result;
}

// Fills the 16-byte settings record at a0 with its defaults (0x7F, 0, 1, 0, 1, 2, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0, 0).
GT_FUNCTION(0x0894BEFCu, func_0894BEFC, Word, (Game &game, u32 self)) {
    static constexpr u8 kDefaults[16]{0x7F, 0, 1, 0, 1, 2, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0, 0};
    for (u32 i = 0u; i < 16u; ++i) put8(game, self + i, kDefaults[i]);
    return 0xFFFFFFFFu;
}

// Clears a0+8; with an array at a0+4 (its count at array-4, elements of 0x2100 bytes whose first word is a vtable),
// calls the virtual destructor (slot 0) of each element from the last to the first until a0+4 equals the element just
// destroyed, then frees the block with 0x08B61FC0(last - 8) and clears a0+4.
GT_FUNCTION(0x0894CE2Cu, func_0894CE2C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 array = word(game, self + 4u);
    put(game, self + 8u, 0u);
    if (array == 0u) return;
    const u32 count = word(game, array - 4u);
    const u32 end = array + count * 0x2100u;
    u32 element = end - 0x2100u;
    u32 last = end;
    if (array != end) {
        for (;;) {
            const u32 vtable = word(game, element);
            last = element;
            call_pointer(game, word(game, vtable), {element});
            if (word(game, self + 4u) == last) break;
            element = last - 0x2100u;
        }
    }
    func_08B61FC0(game, last - 8u);
    put(game, self + 4u, 0u);
}

// Sets the vtable at a0 to 0x08CC6818 and, with a member at a0+4, tail-calls 0x0894CE2C(a0, member).
GT_FUNCTION(0x0894CEF8u, func_0894CEF8, Void, (Game &game, u32 self)) {
    const u32 member = word(game, self + 4u);
    put(game, self, 0x08CC6818u);
    if (member != 0u) func_0894CE2C(game, self);
}

// Sets the vtable at a0 to 0x08CC6818 and, with a member at a0+4, tail-calls 0x0894CE2C(a0, member).
GT_FUNCTION(0x0894CF1Cu, func_0894CF1C, Void, (Game &game, u32 self)) {
    const u32 member = word(game, self + 4u);
    put(game, self, 0x08CC6818u);
    if (member != 0u) func_0894CE2C(game, self);
}

// Classifies the state byte at +0x270 of the object 0x0894CF58 returns: 0..11 through the table at 0x08C8B3E8
// (0, 1, 3, 2, 4, 4, 4, 4, 2, 3, 2, 3), 2 for any other state.
GT_FUNCTION(0x0894D934u, func_0894D934, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    const u32 object = func_0894CF58(game, a0, a1);
    const u32 state = u8_at(game, object + 0x270u);
    static constexpr u32 kClass[12] = {0u, 1u, 3u, 2u, 4u, 4u, 4u, 4u, 2u, 3u, 2u, 3u};
    if (state < 12u) {
        return kClass[state];
    }
    return 2u;
}

// Mixes the value for the index a1 of the object a0 with x (f12), y (f13) and the low byte of a2: index < 2 gives
// x * [+0x1390] scaled by the side float +0x138 (the other side when x < 0); otherwise kind +0x146C = 1 gives
// -x * [+0x1468] scaled, 5 with a2 set gives y scaled, anything else 0; the offset float at +0x1398 + (index >> 1) * 4
// is subtracted for an even index and added for an odd one (f0, f1).
GT_FUNCTION(0x0894E87Cu, func_0894E87C, Float, (Game &game, u32 object, s32 index, u32 a2, float f0, float f1)) {
    const u32 flag = a2 & 0xFFu;
    const float x = f0, y = f1;
    const u32 side = static_cast<u32>(index) & 1u;
    float value = 0.0f;
    if (index < 2) {
        value = x * float_at(game, object + 0x1390u);
        value = value * float_at(game, object + 0x138u + 4u * ((x >= 0.0f) ? side : 1u - side));
    } else {
        const u32 kind = u8_at(game, object + 0x146Cu);
        if (kind == 1u) {
            value = -x * float_at(game, object + 0x1468u);
            value = value * float_at(game, object + 0x138u + 4u * ((x >= 0.0f) ? side : 1u - side));
        } else if (kind == 5u) {
            if (flag != 0u) {
                value = y;
                value = value * float_at(game, object + 0x138u + 4u * ((x >= 0.0f) ? side : 1u - side));
            }
        }
    }
    const u32 entry = object + static_cast<u32>(index >> 1) * 4u;
    const float offset = float_at(game, entry + 0x1398u);
    value = side == 0u ? value - offset : value + offset;
    return value;
}

// Calls 0x0894E87C with the same a0 and a1, a2 = 0 and y (f13) = 0.
GT_FUNCTION(0x0894E9B4u, func_0894E9B4, Float, (Game &game, u32 a0, u32 a1, float f0)) {
    return func_0894E87C(game, a0, a1, 0u, f0, 0.0f);
}

} // namespace gt::game
