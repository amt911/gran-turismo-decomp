// Structured rewrites of functions from 08947C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08947C04 {

using namespace gt::game::structured;

// Records two bytes (a1 at +0x16, a2 at +0x17) on the object (a0) and sets its byte at +3 to 2 when the signed byte
// there is below 2; v0 is that test (1 when it is set, 0 otherwise).
void func_08948B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2);
    const s32 level = s8_at(rt, self + 3u);
    put8(rt, self + 0x16u, first);
    const u32 below = level < 2 ? 1u : 0u;
    put8(rt, self + 0x17u, second);
    if (below == 0u) {
        give(ctx, 0u);
        return;
    }
    put8(rt, self + 3u, 2u);
    give(ctx, 2u);
}

// Scales the float pair of the object at a0+8 by f12: the flag byte at +0x579 selects whether the sum is the pair
// (flag clear, while the signed half at +0x58E is below the limit at cfg+0xCC) or the pair minus the limit and 0x1F4
// (flag set); the scaled sum minus the float at +0x590 (f13) goes to 0x0894BFF4 with a0 = cfg and a1 = self.
void func_08949128(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = word(rt, argument(ctx, 0) + 8u);
    const u32 cfg = word(rt, argument(ctx, 0) + 0xCu) + 0x170u;
    const float factor = float_argument(ctx, 0);
    const s32 half = s16_at(rt, self + 0x58Eu);
    bool sum = false;
    if (u8_at(rt, self + 0x579u) == 0u) {
        if (half < static_cast<s32>(u16_at(rt, cfg + 0xCCu))) {
            sum = true;
        } else {
            put8(rt, self + 0x579u, 1u);
        }
    } else {
        const u32 threshold = u16_at(rt, cfg + 0xCCu) - 0x1F4u;
        if (half < static_cast<s32>(threshold)) {
            put8(rt, self + 0x579u, 0u);
            sum = true;
        }
    }
    float scaled = 0.0f;
    const float second = float_at(rt, self + 0x580u);
    if (sum) {
        scaled = (float_at(rt, self + 0x57Cu) + second) * factor;
    }
    scaled = scaled - second;
    const float extra = float_at(rt, self + 0x590u);
    give(ctx, 0u);
    tail_call(ctx, 0x0894BFF4u, {cfg, self});
    give_float(ctx, scaled);
    give_float(ctx, extra);
}

// Returns the float of the table at [a0+0xC]+0x270 entry n * +0x58 times the scale 0x08949D40(a0), where n is the byte
// at [a0+8]+0x5F8 (clamped to 1 when 0x0895BBB4(table) is nonzero); a value that is not positive becomes 0.
void func_0894A0DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
    const u32 table = word(rt, self + 0xCu) + 0x270u;
    const float scale = call_float(rt, ctx, 0x08949D40u, {self});
    const u32 record = word(rt, self + 8u);
    u32 index = u8_at(rt, record + 0x5F8u);
    if (call(rt, ctx, 0x0895BBB4u, {table}) != 0u && index > 1u) index = 1u;
    const u32 entry = table + index * 4u;
    const float scaled = scale * float_at(rt, entry + 0x58u);
    const float result = scaled <= 0.0f ? 0.0f : scaled;
    give(ctx, entry);
    give_float(ctx, result);
}

// Fills the 16-byte settings record at a0 with its defaults (0x7F, 0, 1, 0, 1, 2, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0, 0).
void func_0894BEFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    static constexpr u8 kDefaults[16]{0x7F, 0, 1, 0, 1, 2, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0, 0};
    for (u32 i = 0u; i < 16u; ++i) put8(rt, self + i, kDefaults[i]);
    give(ctx, 0xFFFFFFFFu);
}

// Clears a0+8; with an array at a0+4 (its count at array-4, elements of 0x2100 bytes whose first word is a vtable),
// calls the virtual destructor (slot 0) of each element from the last to the first until a0+4 equals the element just
// destroyed, then frees the block with 0x08B61FC0(last - 8) and clears a0+4.
void func_0894CE2C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = argument(ctx, 0);
    const u32 array = word(rt, self + 4u);
    put(rt, self + 8u, 0u);
    if (array == 0u) return;
    const u32 count = word(rt, array - 4u);
    const u32 end = array + count * 0x2100u;
    u32 element = end - 0x2100u;
    u32 last = end;
    if (array != end) {
        for (;;) {
            const u32 vtable = word(rt, element);
            last = element;
            call_pointer(rt, ctx, word(rt, vtable), {element});
            if (word(rt, self + 4u) == last) break;
            element = last - 0x2100u;
        }
    }
    call(rt, ctx, 0x08B61FC0u, {last - 8u});
    put(rt, self + 4u, 0u);
}

// Sets the vtable at a0 to 0x08CC6818 and, with a member at a0+4, tail-calls 0x0894CE2C(a0, member).
void func_0894CEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = word(rt, self + 4u);
    put(rt, self, 0x08CC6818u);
    if (member != 0u) tail_call(ctx, 0x0894CE2Cu, {self, member});
}

// Sets the vtable at a0 to 0x08CC6818 and, with a member at a0+4, tail-calls 0x0894CE2C(a0, member).
void func_0894CF1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = word(rt, self + 4u);
    put(rt, self, 0x08CC6818u);
    if (member != 0u) tail_call(ctx, 0x0894CE2Cu, {self, member});
}

// Classifies the state byte at +0x270 of the object 0x0894CF58 returns: 0..11 through the table at 0x08C8B3E8
// (0, 1, 3, 2, 4, 4, 4, 4, 2, 3, 2, 3), 2 for any other state.
void func_0894D934(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 object = call(rt, ctx, 0x0894CF58u, {});
    const u32 state = u8_at(rt, object + 0x270u);
    static constexpr u32 kClass[12] = {0u, 1u, 3u, 2u, 4u, 4u, 4u, 4u, 2u, 3u, 2u, 3u};
    if (state < 12u) {
        give(ctx, kClass[state]);
        return;
    }
    give(ctx, 2u);
}

// Mixes the value for the index a1 of the object a0 with x (f12), y (f13) and the low byte of a2: index < 2 gives
// x * [+0x1390] scaled by the side float +0x138 (the other side when x < 0); otherwise kind +0x146C = 1 gives
// -x * [+0x1468] scaled, 5 with a2 set gives y scaled, anything else 0; the offset float at +0x1398 + (index >> 1) * 4
// is subtracted for an even index and added for an odd one (f0, f1).
void func_0894E87C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const float x = float_argument(ctx, 0), y = float_argument(ctx, 1);
    const u32 side = static_cast<u32>(index) & 1u;
    float value = 0.0f;
    if (index < 2) {
        value = x * float_at(rt, object + 0x1390u);
        value = value * float_at(rt, object + 0x138u + 4u * ((x >= 0.0f) ? side : 1u - side));
    } else {
        const u32 kind = u8_at(rt, object + 0x146Cu);
        if (kind == 1u) {
            value = -x * float_at(rt, object + 0x1468u);
            value = value * float_at(rt, object + 0x138u + 4u * ((x >= 0.0f) ? side : 1u - side));
        } else if (kind == 5u) {
            if (flag != 0u) {
                value = y;
                value = value * float_at(rt, object + 0x138u + 4u * ((x >= 0.0f) ? side : 1u - side));
            }
        }
    }
    const u32 entry = object + static_cast<u32>(index >> 1) * 4u;
    const float offset = float_at(rt, entry + 0x1398u);
    value = side == 0u ? value - offset : value + offset;
    give(ctx, side == 0u ? entry : 1u);
    give_float(ctx, value);
}

// Calls 0x0894E87C with the same a0 and a1, a2 = 0 and y (f13) = 0.
void func_0894E9B4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0894E87Cu, {argument(ctx, 0), argument(ctx, 1), 0u});
}

} // namespace st_08947C04
} // namespace gt::game

GT_DECOMP(0x08948B54u, gt::game::st_08947C04::func_08948B54, gt::ReturnKind::Word);
GT_DECOMP(0x08949128u, gt::game::st_08947C04::func_08949128, gt::ReturnKind::Word);
GT_DECOMP(0x0894A0DCu, gt::game::st_08947C04::func_0894A0DC, gt::ReturnKind::Float);
GT_DECOMP(0x0894BEFCu, gt::game::st_08947C04::func_0894BEFC, gt::ReturnKind::Word);
GT_DECOMP(0x0894CE2Cu, gt::game::st_08947C04::func_0894CE2C, gt::ReturnKind::Word);
GT_DECOMP(0x0894CEF8u, gt::game::st_08947C04::func_0894CEF8, gt::ReturnKind::Void);
GT_DECOMP(0x0894CF1Cu, gt::game::st_08947C04::func_0894CF1C, gt::ReturnKind::Void);
GT_DECOMP(0x0894D934u, gt::game::st_08947C04::func_0894D934, gt::ReturnKind::Word);
GT_DECOMP(0x0894E87Cu, gt::game::st_08947C04::func_0894E87C, gt::ReturnKind::Word);
GT_DECOMP(0x0894E9B4u, gt::game::st_08947C04::func_0894E9B4, gt::ReturnKind::Word);
