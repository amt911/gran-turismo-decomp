// Structured rewrites of functions from 0894F130 on, in address order (each was a register-style body before; same address, same behaviour).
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

// The reciprocal of the signed integer a0 scaled by the constant 0x3E8E38E4.
void func_0894F130(Runtime &rt, AllegrexContext &ctx) {
    const float scaled = static_cast<float>(signed_of(argument(ctx, 0))) * float_of(0x3E8E38E4u);
    give_float(ctx, 1.0f / scaled);
}

// Entry a0 - 1 of the float table at 0x08CF2F2C; entry 9 when a0 - 1 is not below 10.
void func_0894F1A0(Runtime &rt, AllegrexContext &ctx) {
    u32 index = argument(ctx, 0) - 1u;
    if (!(index < 10u)) index = 9u;
    give_float(ctx, float_at(rt, 0x08CF2F2Cu + index * 4u));
}

// Unpacks the byte record a1 into the float record a0. When 0x08945628 agrees and the low byte of a2 is zero, the floats
// at +0x24 and +0x28 are computed again from source bytes 0 and 1.
void func_0894F1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 keep = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const float hundredth = float_of(0x3C23D70Au);
    const float tenth = float_of(0x3DCCCCCDu);
    const auto number = [&](u32 offset) { return static_cast<float>(signed_of(u8_at(rt, source + offset))); };

    const u32 first_raw = u8_at(rt, source + 8u);
    const u32 bits = u8_at(rt, source + 5u);
    const float first = static_cast<float>(signed_of(first_raw)) * hundredth;
    put_float(rt, record, first);
    put_float(rt, record + 4u, number(9u) * hundredth);
    const float third = number(0xAu) * hundredth;
    for (u32 i = 0u; i < 4u; ++i) put8(rt, record + 0xCu + i, bit_field(bits, i, 1u));
    // The flag word is read before the float at +8 is stored; the two do not overlap.
    put_float(rt, record + 8u, third);
    put_active_pair_759(rt, record, 0xCu, 8u, 0x30u, first);

    const float second = number(0xCu) * hundredth;
    put_float(rt, record + 0x10u, second);
    put_float(rt, record + 0x14u, number(0xDu) * hundredth);
    const float last = number(0xEu) * hundredth;
    for (u32 i = 0u; i < 4u; ++i) put8(rt, record + 0x1Cu + i, bit_field(bits, 4u + i, 1u));
    put_float(rt, record + 0x18u, last);
    put_active_pair_759(rt, record, 0x1Cu, 0x18u, 0x32u, second);

    put_float(rt, record + 0x24u, number(0u) * tenth);
    put_float(rt, record + 0x28u, number(1u) * hundredth);
    put_float(rt, record + 0x20u, number(2u) * tenth);
    put_float(rt, record + 0x2Cu, number(3u) * hundredth);

    if (call(rt, ctx, 0x08945628u) == 0u || keep != 0u) return;
    const u32 divisor = u8_at(rt, source);
    if (divisor != 0u) {
        put_float(rt, record + 0x24u, call_float(rt, ctx, 0x0894F130u, {divisor}));
    } else {
        put(rt, record + 0x24u, 0u);
    }
    put_float(rt, record + 0x28u, number(1u) * float_of(0x3E8E38E4u));
}

// Classifies the floats x, y, z (f12, f13, f14) into 0-4; the low byte of a0 is a flag that enables classes 4 and 2.
void func_08952400(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = argument(ctx, 0) & 0xFFu;
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const bool agrees = flag != 0u && 0.0f < x * z;
    if (y == 0.0f || (!(y * x <= 0.0f) && !(0.0f <= x * (y - x)))) {
        give(ctx, agrees ? 4u : 1u);
        return;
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
        give(ctx, flag == 0u || y * z <= 0.0f ? 3u : 2u);
    } else if (!upper && !(y <= x)) {
        give(ctx, x < z ? 2u : 0u);
    } else {
        give(ctx, !(x <= y) && z < x ? 2u : 0u);
    }
}

// On the object at a0+8: moves the halfword at +0x500 to +0x502, clears it and the bytes +0x50A, +0x50E, +0x50F.
void func_089525A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    const u32 previous = u16_at(rt, object + 0x500u);
    put8(rt, object + 0x50Fu, 0u);
    put16(rt, object + 0x500u, 0u);
    put16(rt, object + 0x502u, previous);
    put8(rt, object + 0x50Eu, 0u);
    put8(rt, object + 0x50Au, 0u);
    give(ctx, object);
}

// The float at +0x10 of the 28-byte row of the table at 0x08CF334C picked by the state byte +0x778 of the object at a0+8.
void func_08954AB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    const u32 state = u8_at(rt, object + 0x778u);
    give_float(ctx, float_at(rt, 0x08CF334Cu + state * 28u + 0x10u));
}

// Sets the state byte +0x778 (4, 2 or 0) of the object at a0+8 from its float +0x6C4 and two thresholds, then copies
// four words of that state's row in the table at 0x08CF334C to +0x77C..+0x788.
void func_08954AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = 0x08CF334Cu;
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    const u32 record = object + 0x778u;
    const float upper_threshold = float_at(rt, table + 0x70u);
    const float value = float_at(rt, object + 0x6C4u);
    if (upper_threshold <= value) {
        put8(rt, record, 4u);
    } else if (float_at(rt, table + 0x38u) <= value) {
        put8(rt, record, 2u);
    } else {
        put8(rt, record, 0u);
    }
    const u32 state = u8_at(rt, record);
    put8(rt, record + 1u, 0u);
    const u32 row = table + state * 28u;
    put(rt, record + 4u, word(rt, row + 8u));
    put(rt, record + 8u, word(rt, row + 0xCu));
    put(rt, record + 0xCu, word(rt, row + 0x14u));
    put(rt, record + 0x10u, word(rt, row + 0x18u));
}

// Float a1 of the array at +0x784 of the object at a0+8.
void func_08954F18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    give_float(ctx, float_at(rt, object + 0x784u + argument(ctx, 1) * 4u));
}

// The two words at +0x690 and +0x694 of the object at a0+8.
void func_08955324(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    give_pair(ctx, word(rt, object + 0x690u), word(rt, object + 0x694u));
}

// Input value of the owner at a0+8: with mode byte +3 equal to 2 or byte +0xE set, the float +0x758 scaled and clamped
// to +-1, else the signed halfword +0x508 / 8192. A non-null a1 receives the owner's byte +0x50C.
void func_089558C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, argument(ctx, 0) + 8u);
    const u32 gear = argument(ctx, 1);
    if (gear != 0u) put8(rt, gear, u8_at(rt, owner + 0x50Cu));
    if (s8_at(rt, owner + 3u) == 2 || u8_at(rt, owner + 0xEu) != 0u) {
        float value = float_at(rt, owner + 0x758u) * float_of(0x3F12AD5Du);
        if (1.0f < value) {
            value = 1.0f;
        } else if (value < -1.0f) {
            value = -1.0f;
        }
        give_float(ctx, value);
        return;
    }
    give_float(ctx, static_cast<float>(s16_at(rt, owner + 0x508u)) * float_of(0x39000000u));
}

// Forwards its integer arguments to 0x0895601C with the float argument 1.0.
void func_08956088(Runtime &rt, AllegrexContext &ctx) {
    // A call, not tail_call: the callee takes a float argument.
    call(rt, ctx, 0x0895601Cu, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)}, {1.0f});
}

// Float a1 / 2 of the array at +0x330 of the table at a0+0xC.
void func_08956740(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0xCu);
    const u32 index = static_cast<u32>(signed_of(argument(ctx, 1)) >> 1);
    give_float(ctx, float_at(rt, table + 0x330u + index * 4u));
}

} // namespace st_0894F130
} // namespace gt::game

GT_DECOMP(0x0894F130u, gt::game::st_0894F130::func_0894F130, gt::ReturnKind::Float);
GT_DECOMP(0x0894F1A0u, gt::game::st_0894F130::func_0894F1A0, gt::ReturnKind::Float);
GT_DECOMP(0x0894F1C8u, gt::game::st_0894F130::func_0894F1C8, gt::ReturnKind::Void);
GT_DECOMP(0x08952400u, gt::game::st_0894F130::func_08952400, gt::ReturnKind::Word);
GT_DECOMP(0x089525A0u, gt::game::st_0894F130::func_089525A0, gt::ReturnKind::Word);
GT_DECOMP(0x08954AB8u, gt::game::st_0894F130::func_08954AB8, gt::ReturnKind::Float);
GT_DECOMP(0x08954AECu, gt::game::st_0894F130::func_08954AEC, gt::ReturnKind::Void);
GT_DECOMP(0x08954F18u, gt::game::st_0894F130::func_08954F18, gt::ReturnKind::Float);
GT_DECOMP(0x08955324u, gt::game::st_0894F130::func_08955324, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x089558C8u, gt::game::st_0894F130::func_089558C8, gt::ReturnKind::Float);
GT_DECOMP(0x08956088u, gt::game::st_0894F130::func_08956088, gt::ReturnKind::Word);
GT_DECOMP(0x08956740u, gt::game::st_0894F130::func_08956740, gt::ReturnKind::Float);
