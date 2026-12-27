// Functions from 08954000 on, in address order.
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// func_089545BC with other constants:
GT_FUNCTION(0x08954560u, func_08954560, Word, (Game &game, u32 self)) {
    put(game, self + 0x30u, 0xFFFFFFFFu);
    put(game, self + 0x34u, 0xFFFFFFFFu);
    put(game, self + 0x20u, std::bit_cast<u32>(1.0f));
    put8(game, self + 0x2Fu, 0u);
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 0x24u, 0u);
    put16(game, self + 0x28u, 0u);
    put16(game, self + 0x2Au, 0u);
    for (u32 offset = 0x2Cu; offset < 0x2Fu; ++offset) put8(game, self + offset, 0u);
    return 0xFFFFFFFFu;
}

// func_089545BC(this): resets the record (handles -1, scale 1.0, everything else cleared).
GT_FUNCTION(0x089545BCu, func_089545BC, Void, (Game &game, u32 self)) {
    put(game, self + 0x30u, 0xFFFFFFFFu);
    put(game, self + 0x34u, 0xFFFFFFFFu);
    put(game, self + 0x20u, std::bit_cast<u32>(1.0f));
    put8(game, self + 0x2Fu, 0u);
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 0x24u, 0u);
    put16(game, self + 0x28u, 0u);
    put16(game, self + 0x2Au, 0u);
    for (u32 offset = 0x2Cu; offset < 0x2Fu; ++offset) put8(game, self + offset, 0u);
}

// func_08954618(this) -> the byte at +0x2D; with bit 1 of +0x2F set, values 0 and 7 become 0x14,
// 1, 10, 11 and 12 become 0x15 and 9 becomes 0x16.
GT_FUNCTION(0x08954618u, func_08954618, Word, (Game &game, u32 a0)) {
    const u32 kind = u8_at(game, a0 + 0x2Du);
    u32 result = kind;
    if ((u8_at(game, a0 + 0x2Fu) & 2u) != 0u && kind < 13u) {
        const u32 bit = 1u << kind;
        if ((bit & 0x81u) != 0u) result = 0x14u;
        else if ((bit & 0x1C02u) != 0u) result = 0x15u;
        else if ((bit & 0x200u) != 0u) result = 0x16u;
    }
    return result;
}

// func_08954670(this) -> kind_table[this->byte_2D].
GT_FUNCTION(0x08954670u, func_08954670, Word, (Game &game, u32 a0)) {
    constexpr u32 kKindTable = 0x08CDE148u;
    return u8_at(game, kKindTable + u8_at(game, a0 + 0x2Du));
}

// func_08954688(-, i) -> kind_table2[i].
GT_FUNCTION(0x08954688u, func_08954688, Word, (Game &game, u32, u32 a1)) {
    constexpr u32 kKindTable2 = 0x08CDE130u;
    return u8_at(game, kKindTable2 + a1);
}

// func_089547A0(self): for i = 0..3, e = func_08955300(self, i) gets e->+8 = +-(p->+0x30 x q->+(0x28 + 4(i/2))) (negated for
// even i), then +(p->+0x24 x q->+(0x10 + 4(i/2))) for i < 2 or minus it for i >= 2, with p = self->+8 and q = self->+0xC.
GT_FUNCTION(0x089547A0u, func_089547A0, Void, (Game &game, u32 self)) {
    const u32 first = word(game, self + 8u);
    const u32 second = word(game, self + 0xCu);
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = func_08955300(game, self, index);
        const u32 pair = (index >> 1) << 2;
        float value = hot::psp_mul(float_at(game, first + 0x30u), float_at(game, second + pair + 0x28u));
        if ((index & 1u) == 0u) value = -value;
        put_float(game, entry + 8u, value);
        const float term = hot::psp_mul(float_at(game, first + 0x24u), float_at(game, second + pair + 0x10u));
        if (index < 2u) put_float(game, entry + 8u, term + float_at(game, entry + 8u));
        else put_float(game, entry + 8u, float_at(game, entry + 8u) - term);
          // the asm leaves v0 = q + 4(i / 2), the address of the second product
    }
}

GT_FUNCTION(0x08954870u, func_08954870, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_089547A0(game, self);
    }
    func_0895469C(game, self);
}

// func_08954898(): a leaf that converts the six 8-byte records at D_08CDE160 (0x08CDE160, bytes b0..b7) into the six 0x1C-byte float records at D_08CF334C (0x08CF334C): +0 = 10 * b0 * 0x3E8E38E4, +4 = 10 * b1 * 0x3E8E38E4, +8 = 5 * b2 * 0x3A83126F, +0xC = (signed b3) * 0x3C8EFA35, +0x10 = b5 / 100.0f, +0x14 = b6 * 0x3A83126F, +0x18 = b7 * 0x3A83126F; then from the bytes at D_08CDE160 + 0x30..0x32 the floats +0xA8 = b30 * 0x3A83126F, +0xAC = b31 * 0x3C8EFA35, +0xB0 = b32 * 0x3A83126F, +0xB8 = record0[8], and
// +0xB4 = 0 (the float 0.0 bits) when d = record2[8] - record0[8] is 0.0f, else 1.0f / d; +0xBC = the word at +0xC, +0xC0 = the word at +0x7C, +0xC4 = the word at +0x44, +0xC8 = the word at +0x60 (copies of words the loop stored); then for i = 0..2 (p = 0x08CF340C + 4 * i): d = p[0] - p[-4]; p[0x18] = 0 (the integer 0) when d == 0.0f else 1.0f / (d * 3.0f); p[0xC] = (float)i / 3.0f; the last store is +0xD8 = 1.0f (it overwrites i = 0's p[0x18]). v0 = 0x08CF334C.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (d0 == 0.0f) put_float(rt, out + 0xB4u, 0.0f);`; `if (d == 0.0f) put(rt, p + 0x18u, 0u);`
GT_FUNCTION(0x08954898u, func_08954898, Void, (Game &game)) {
    const u32 table = 0x08CDE160u, out = 0x08CF334Cu;
    const float k_ten = std::bit_cast<float>(0x3E8E38E4u), k_milli = std::bit_cast<float>(0x3A83126Fu), k_angle = std::bit_cast<float>(0x3C8EFA35u);
    for (u32 i = 0u; i != 6u; ++i) {
        const u32 in = table + 8u * i, o = out + 0x1Cu * i;
        const auto byte_at = [&](u32 k) { return static_cast<float>(static_cast<s32>(u8_at(game, in + k))); };
        const float f6 = byte_at(5u) / 100.0f;
        const float f1 = static_cast<float>(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, in + 3u))))));
        put_float(game, o + 0u, hot::psp_mul(static_cast<float>(static_cast<s32>(10u * u8_at(game, in + 0u))), k_ten));
        put_float(game, o + 4u, hot::psp_mul(static_cast<float>(static_cast<s32>(10u * u8_at(game, in + 1u))), k_ten));
        put_float(game, o + 8u, hot::psp_mul(static_cast<float>(static_cast<s32>(5u * u8_at(game, in + 2u))), k_milli));
        put_float(game, o + 0xCu, hot::psp_mul(f1, k_angle));
        put_float(game, o + 0x10u, f6);
        put_float(game, o + 0x14u, hot::psp_mul(byte_at(6u), k_milli));
        put_float(game, o + 0x18u, hot::psp_mul(byte_at(7u), k_milli));
    }
    const auto byte_float = [&](u32 k) { return static_cast<float>(static_cast<s32>(u8_at(game, table + k))); };
    const float f6 = float_at(game, out + 8u);
    const float d0 = float_at(game, out + 0x40u) - f6;
    put_float(game, out + 0xACu, hot::psp_mul(byte_float(0x31u), k_angle));
    put_float(game, out + 0xA8u, hot::psp_mul(byte_float(0x30u), k_milli));
    put_float(game, out + 0xB0u, hot::psp_mul(byte_float(0x32u), k_milli));
    put_float(game, out + 0xB8u, f6);
    if (d0 == 0.0f) put_float(game, out + 0xB4u, 0.0f);
    else put_float(game, out + 0xB4u, 1.0f / d0);
    const u32 w_0c = word(game, out + 0xCu), w_7c = word(game, out + 0x7Cu), w_44 = word(game, out + 0x44u), w_60 = word(game, out + 0x60u);
    put(game, out + 0xC8u, w_60);
    put(game, out + 0xBCu, w_0c);
    put(game, out + 0xC0u, w_7c);
    put(game, out + 0xC4u, w_44);
    u32 p = 0x08CF340Cu;
    for (u32 i = 0u; i != 3u; ++i, p += 4u) {
        const float d = float_at(game, p) - float_at(game, p - 4u);
        const float scaled = hot::psp_mul(d, 3.0f);
        if (d == 0.0f) put(game, p + 0x18u, 0u);
        else put_float(game, p + 0x18u, 1.0f / scaled);
        put_float(game, p + 0xCu, static_cast<float>(static_cast<s32>(i)) / 3.0f);
    }
    put_float(game, out + 0xD8u, 1.0f);
}

// A float constant from .rodata (0x08CF33CC); v0 keeps the address's high half, as the lui leaves it.
GT_FUNCTION(0x08954AE0u, func_08954AE0, Float, (Game &game)) {
    return float_at(game, 0x08CF33CCu);
}

// The state byte +0x778 of the object *(a0 + 8) (rows of 28 bytes at 0x08CF334C, set up by func_08954AEC) steps by its
// float +0x6C4 against the thresholds 0x08CF3384 / row +0x70 / +0x3C / 0x08CF33A4 / 0x08CF33C0 / 0x08CF33DC, some steps
// only while its +0x538 is above 0.25 or exactly 0. A change marks the four channels in +0x779; each marked channel
// (+0x77C, +0x780, +0x784, +0x788, rows +8 / +0xC / +0x14 / +0x18, rates 0x08CF33F4 / +0x3F8 / +0x3FC twice) moves
// toward the new row by rate * func_0895549C(a0) per call and drops its mark on arrival.
GT_FUNCTION(0x08954B78u, func_08954B78, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x10u);
    const u32 object = word(game, self + 8u);
    const u32 state_at = object + 0x778u, mask_at = object + 0x779u;
    constexpr u32 kRows = 0x08CF334Cu;
    const float pedal = float_at(game, object + 0x538u);
    const float value = float_at(game, object + 0x6C4u);
    const bool pressed = 0.25f < pedal;
    const bool released = pedal == 0.0f;
    const u32 old = u8_at(game, state_at);
    const auto set_state = [&](u32 v) { put8(game, state_at, static_cast<u8>(v)); };
    switch (old) {
    case 0u: if (float_at(game, 0x08CF3384u) <= value) set_state(2u); break;
    case 2u:
        if (float_at(game, kRows + 0x70u) <= value) set_state(4u);
        else if (value < float_at(game, kRows + 0x3Cu)) set_state(0u);
        else if (pressed) set_state(3u);
        break;
    case 3u: if (value < float_at(game, 0x08CF33A4u) || released) set_state(2u); break;
    case 4u:
        if (value < float_at(game, 0x08CF33C0u)) set_state(2u);
        else if (pressed) set_state(5u);
        break;
    case 5u: if (value < float_at(game, 0x08CF33DCu) || released) set_state(4u); break;
    default: break;
    }
    const u32 state = u8_at(game, state_at);
    if (state != old) put8(game, mask_at, 0x0Fu);
    if (u8_at(game, mask_at) == 0u) return;
    const u32 row = (state << 5u) - (state << 2u) + kRows;
    const float dt = func_0895549C(game, self);
    static constexpr u32 kTarget[4] = {8u, 0xCu, 0x14u, 0x18u};
    static constexpr u32 kRate[4] = {0xA8u, 0xACu, 0xB0u, 0xB0u};
    for (u32 channel = 0u; channel < 4u; ++channel) {
        const u32 mask = u8_at(game, mask_at);
        const u32 bit = (1u << channel) & 0xFFu;
        if ((mask & bit) == 0u) continue;
        const float target = float_at(game, row + kTarget[channel]);
        const float step = hot::psp_mul(float_at(game, kRows + kRate[channel]), dt);
        const u32 slot = object + 0x77Cu + channel * 4u;
        const float current = float_at(game, slot);
        bool arrived = false;
        if (current < target) {
            const float next = current + step;
            put_float(game, slot, next);
            arrived = target <= next;
        } else if (target < current) {
            const float next = current - step;
            put_float(game, slot, next);
            arrived = next <= target;
        } else {
            put8(game, mask_at, static_cast<u8>(bit ^ mask));
            continue;
        }
        if (arrived) {
            put_float(game, slot, target);
            put8(game, mask_at, static_cast<u8>(bit ^ u8_at(game, mask_at)));
        }
    }
}

// A value of the object at +8, offset and scaled by two globals.
GT_FUNCTION(0x08954E5Cu, func_08954E5C, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const float value = float_at(game, object + 0x77Cu);
    const float origin = float_at(game, 0x08CF334Cu + 0xB8u);
    const float scale = float_at(game, 0x08CF334Cu + 0xB4u);
    return hot::psp_mul(value - origin, scale);
}

GT_FUNCTION(0x08954E80u, func_08954E80, Float, (Game &game, u32 a0)) {
    // Piecewise-linear lookup of the car's value at +0x780 in a three-segment table.
    const u32 car = word(game, a0 + 8u);
    const float input = float_at(game, car + 0x780u);
    if (float_at(game, 0x08CF3414u) <= input) {
        return 1.0f;
    }
    if (input <= float_at(game, 0x08CF3408u)) {
        return 0.0f;
    }
    u32 key = 0x08CF3410u;
    u32 segment = 2u;
    while (!(float_at(game, key) <= input)) {
        key -= 4u;
        if (--segment == 0u) break;
    }
    const u32 row = (segment << 2) + 0x08CF334Cu;
    const float start = float_at(game, row + 0xBCu);
    const float slope = float_at(game, row + 0xD8u);
    const float value = float_at(game, row + 0xCCu);
    return value + hot::psp_mul(input - start, slope);
}

// func_08954F2C(): derived values from the settings table (0x08CDE508) into 0x08CF3430: +0 = 1.0f / ((byte 0xF8 or 1.0f) * 9800.0f); +4 = 1.0f / (((byte 0xF9 or 1.0f) * 0.1f) * 100.0f); +8 = byte 0xFA *
// 0.2777778f; +0xC = byte 0xFB * 0.01f. v0 = byte 0xFB.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): byte 0xF8 equal to 0 and byte 0xF9 equal to 0 (the factor stays 1.0f: the `beqz` to 08954F60 / 08954F88); the compared tables have both non-zero.
GT_FUNCTION(0x08954F2Cu, func_08954F2C, Void, (Game &game)) {
    constexpr u32 table = 0x08CDE508u, target = 0x08CF3430u;
    const float one = float_of(0x3F800000u);
    float first = one, second = one;
    const u32 b_f8 = u8_at(game, table + 0xF8u);
    if (b_f8 != 0u) first = static_cast<float>(static_cast<s32>(b_f8));
    put_float(game, target, one / hot::psp_mul(first, float_of(0x46192000u)));
    const u32 b_f9 = u8_at(game, table + 0xF9u);
    if (b_f9 != 0u) second = static_cast<float>(static_cast<s32>(b_f9));
    const float scaled = hot::psp_mul(hot::psp_mul(second, float_of(0x3DCCCCCDu)), float_of(0x42C80000u));
    const u32 b_fb = u8_at(game, table + 0xFBu);
    const u32 b_fa = u8_at(game, table + 0xFAu);
    put_float(game, target + 8u, hot::psp_mul(static_cast<float>(static_cast<s32>(b_fa)), float_of(0x3E8E38E4u)));
    put_float(game, target + 4u, one / scaled);
    put_float(game, target + 0xCu, hot::psp_mul(static_cast<float>(static_cast<s32>(b_fb)), float_of(0x3C23D70Au)));
}

// func_08954FF8(this): each wheel's (func_08955300) temperature +0xAC moves by dt x (heating - cooling):
// heating = |slip| x the axle's grip (+0x13A0 x +0x318 of +0xC by wheel / 2) x +0x84 x 0x08CF3430 (none
// when +0x538 of +0x8 is 0), cooling = (|slip| + +0x8) x +0x4 x (temperature + +0xC) of that block; kept
// in [0, 1].
GT_FUNCTION(0x08954FF8u, func_08954FF8, Void, (Game &game, u32 self)) {
    constexpr u32 kHeat = 0x08CF3430u;
    Frame frame(game, 0x30u);
    const float dt = func_0895549C(game, self);
    const u32 car = word(game, self + 8u);
    const u32 setup = word(game, self + 12u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 wheel = func_08955300(game, self, i);
        float slip = float_at(game, wheel + 52u);
        const u32 axle = setup + ((i >> 1) << 2);
        const float grip = hot::psp_mul(float_at(game, axle + 5024u), float_at(game, axle + 792u));
        const float factor = float_at(game, kHeat);
        if (slip < 0.0f) slip = -slip;
        const float temperature = float_at(game, wheel + 172u);
        float heating = hot::psp_mul(hot::psp_mul(slip, hot::psp_mul(grip, float_at(game, wheel + 132u))), factor);
        if (float_at(game, car + 1336u) == 0.0f) heating = 0.0f;
        const float cooling = hot::psp_mul(hot::psp_mul(slip + float_at(game, kHeat + 8u), float_at(game, kHeat + 4u)), temperature + float_at(game, kHeat + 12u));
        float next = temperature + hot::psp_mul(dt, heating - cooling);
        if (1.0f < next) next = 1.0f;
        else if (next < 0.0f) next = 0.0f;
        put_float(game, wheel + 172u, next);
    }
}

// func_08955140(this, index, t): a = (the float at (func_089551B0(this) + index * 4 + 0x98)), b = (the float at (func_08955300(this, index) + 0xAC)); the result
// is (b + (a - b) * t)^2, in f0.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08955140u, func_08955140, Float, (Game &game, u32 self, u32 index, float t)) {
    Frame frame(game, 0x20u);
    const u32 table = func_089551B0(game, self);
    const float a = float_at(game, table + (index << 2) + 0x98u);
    const u32 entry = func_08955300(game, self, index);
    const float b = float_at(game, entry + 0xACu);
    const float blend = b + hot::psp_mul(a - b, t);
    return hot::psp_mul(blend, blend);
}

GT_FUNCTION(0x089551B0u, func_089551B0, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + static_cast<std::uint32_t>(2176);
}

// 0x089551BC: the callee answers an object; v1 = its word at +0x34, v0 = its word at +0x30.
GT_FUNCTION(0x089551BCu, func_089551BC, DoubleWord, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 found = func_0893C780(game, a0, a1);
    return pair(word(game, found + 0x30u), word(game, found + 0x34u));
}

// func_089551E0(this, vec3 *out): *out = {v.x, v.z, -v.y} of this->ptr14's vector at +0x14.
GT_FUNCTION(0x089551E0u, func_089551E0, Void, (Game &game, u32 a0, u32 out)) {
    const u32 v = word(game, a0 + 0x14u) + 0x14u;
    put(game, out, word(game, v));
    put(game, out + 0x4u, word(game, v + 0x8u));
    put(game, out + 0x8u, std::bit_cast<u32>(-float_at(game, v + 0x4u)));
}

// func_08955208(this) -> 0 when the float at +0x26C of the object at +0xC is 0.0, else 1 (NaN: 1).
GT_FUNCTION(0x08955208u, func_08955208, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const float value = float_at(game, object + 0x26Cu);
    return value == 0.0f ? 0u : 1u;
}

GT_FUNCTION(0x08955230u, func_08955230, Word, (Game &)) {
    return 0x08CDE714u;
}

GT_FUNCTION(0x0895523Cu, func_0895523C, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0x0u);
}

GT_FUNCTION(0x08955248u, func_08955248, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0x4u);
}

// Floats of the object at +0xC: func_08955254 (+0x8), func_08955248 (+0x4), func_0895523C (+0x0).
GT_FUNCTION(0x08955254u, func_08955254, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0x8u);
}

GT_FUNCTION(0x08955260u, func_08955260, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0x68u);
}

GT_FUNCTION(0x0895526Cu, func_0895526C, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0x140u);
}

GT_FUNCTION(0x08955278u, func_08955278, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 12u) + static_cast<std::uint32_t>(324));
}

// Floats of the object at +0xC: func_08955284 (+0x148), func_0895526C (+0x140), func_08955260 (+0x68).
GT_FUNCTION(0x08955284u, func_08955284, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0x148u);
}

// func_08955290(this, float out[3]): (0, -y, -x) from the floats x at +0x70 and y at +0x74 of the object
// at +0xC.
GT_FUNCTION(0x08955290u, func_08955290, Void, (Game &game, u32 a0, u32 out)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    const u32 object = word(game, a0 + 0xCu);
    put(game, out, 0u);
    kept_f0 = std::bit_cast<float>(word(game, object + 0x74u) ^ 0x80000000u);
    put(game, out + 0x4u, std::bit_cast<u32>(kept_f0));
    kept_f1 = std::bit_cast<float>(word(game, object + 0x70u) ^ 0x80000000u);
    put(game, out + 0x8u, std::bit_cast<u32>(kept_f1));
}

GT_FUNCTION(0x089552B4u, func_089552B4, Float, (Game &game, u32 a0)) {
    const u32 q = word(game, a0 + 0xCu);
    return float_at(game, q) + float_at(game, q + 0x70u);
}

// func_089552C8 / func_089552B4(this) -> this->ptrC's float +4 minus / float +0 plus its float +0x70.
GT_FUNCTION(0x089552C8u, func_089552C8, Float, (Game &game, u32 a0)) {
    const u32 q = word(game, a0 + 0xCu);
    return float_at(game, q + 0x4u) - float_at(game, q + 0x70u);
}

GT_FUNCTION(0x089552DCu, func_089552DC, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0x8u);
}

// func_089552E8 / func_089552DC(this) -> the float at +0xC / +0x8 of the object at +0xC.
GT_FUNCTION(0x089552E8u, func_089552E8, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    return float_at(game, object + 0xCu);
}

// func_089552F4(this) -> the first byte of the object at +0x8; func_08945ECC(this) -> its +0x4D0.
GT_FUNCTION(0x089552F4u, func_089552F4, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0x8u));
}

// func_08955300(this, i) -> &this->array8[i].member70 (stride 0x118).
GT_FUNCTION(0x08955300u, func_08955300, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0x8u) + a1 * 0x118u + 0x70u;
}

GT_FUNCTION(0x08955334u, func_08955334, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x714u);
}

GT_FUNCTION(0x08955340u, func_08955340, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 8u) + static_cast<std::uint32_t>(1816));
}

// func_08955358(this, vec3 *out): *out = {v.x, v.z, -v.y} of this->ptr8's vector at +0x6CC.
GT_FUNCTION(0x08955358u, func_08955358, Word, (Game &game, u32 a0, u32 out)) {
    const u32 v = word(game, a0 + 0x8u) + 0x6CCu;
    put(game, out, word(game, v));
    put(game, out + 0x4u, word(game, v + 0x8u));
    put(game, out + 0x8u, std::bit_cast<u32>(-float_at(game, v + 0x4u)));
    return v;
}

// func_08955380(this) -> whether this->ptr8's byte at +0xF is non-zero.
GT_FUNCTION(0x08955380u, func_08955380, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0x8u) + 0xFu) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08955390u, func_08955390, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 8u);
    return u8_at(game, inner + 1693u);
}

GT_FUNCTION(0x0895539Cu, func_0895539C, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 8u);
    return u8_at(game, inner + 1694u);
}

GT_FUNCTION(0x089553A8u, func_089553A8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, self + 8u);
    const s32 count = static_cast<s8>(u8_at(game, inner + 0x732u));
    u32 v = 0x20u;
    if (count > 0) {
        const u32 s0 = word(game, self + 0xCu) + 0x270u;
        if (u8_at(game, s0 + 0x10u) == 1u) {
            v = 0x44u;
        } else if (func_0895BBA4(game, s0) != 0u) {
            v = 0x44u;
        } else {
            const u32 fallback = static_cast<u32>(count) + 0x30u;
            v = func_0893EB40(game, s0) == 0u ? fallback : 0x44u;
        }
    }
    return v;
}

// func_0895541C(this) -> the byte at +0x733 of the object at +0x8.
GT_FUNCTION(0x0895541Cu, func_0895541C, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0x8u) + 0x733u);
}

// func_08955428(this) -> 1 when the halfword +0x2A6 of the object at +12 is below the signed halfword +0x58E of the object at +8, or
// when that object's byte +0x579 is set; else 0.
// Branches the routes do not take (checked against the asm by hand): the halfword comparison "below" (1), byte +0x579 set (1).
GT_FUNCTION(0x08955428u, func_08955428, Word, (Game &game, u32 a0)) {
    const u32 other = word(game, a0 + 12u);
    const u32 owner = word(game, a0 + 8u);
    const auto left = static_cast<s32>(u16_at(game, other + 678u));
    const auto right = s16_at(game, owner + 1422u);
    return (left < right || u8_at(game, owner + 1401u) != 0u) ? 1u : 0u;
}

// func_0895545C(this): from the rate g at +0x4F0 of the object at +0x8, stores g * (1 / 59.94) at +0x4F4
// and 59.94 / g at +0x4F8; func_08955490(this, g) stores g first.
GT_FUNCTION(0x0895545Cu, func_0895545C, Void, (Game &game, u32 a0)) {
    constexpr float kRefreshPeriod = std::bit_cast<float>(0x3C88AB7Cu);
    constexpr float kRefreshRate = std::bit_cast<float>(0x426FC29Fu);
    const u32 object = word(game, a0 + 0x8u);
    const float rate = float_at(game, object + 0x4F0u);
    const float per_frame = hot::psp_mul(rate, kRefreshPeriod);
    const float frames = kRefreshRate / rate;
    put(game, object + 0x4F4u, std::bit_cast<u32>(per_frame));
    put(game, object + 0x4F8u, std::bit_cast<u32>(frames));
}

GT_FUNCTION(0x08955490u, func_08955490, Void, (Game &game, u32 a0, float f0)) {
    const u32 object = word(game, a0 + 0x8u);
    put(game, object + 0x4F0u, std::bit_cast<u32>(f0));
    func_0895545C(game, a0);
}

// func_0895549C(this) -> the float at +0x4F4 of the object at +0x8.
GT_FUNCTION(0x0895549Cu, func_0895549C, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x4F4u);
}

// func_089554A8(this, i) -> &this->array14[i].member20 (stride 0x24).
GT_FUNCTION(0x089554A8u, func_089554A8, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0x14u) + a1 * 0x24u + 0x20u;
}

// func_089554C8(this) -> 82 ('R') without the byte +0x5F8 of +0x8, 68 ('D') when the record at +0x270 of
// +0xC is busy, else '0' + that byte.
GT_FUNCTION(0x089554C8u, func_089554C8, Word, (Game &game, u32 self)) {
    const u32 gear = u8_at(game, word(game, self + 0x8u) + 0x5F8u);
    if (gear == 0u) return 82u;
    const u32 record = word(game, self + 0xCu) + 0x270u;
    Frame frame(game, 0x10u);
    if (u8_at(game, record + 0x10u) != 1u && func_0895BBA4(game, record) == 0u &&
        func_0893EB40(game, record) == 0u) {
        return static_cast<u32>(static_cast<s32>(static_cast<s8>(gear + 48u)));
    }
    return 68u;
}

// func_08955540(this) -> the signed state byte +0x732 of +0x8, or -1 when it is 1 but the record at +0x270
// of +0xC is busy (its byte +0x10 is 1, or func_0895BBA4 / func_0893EB40 say so).
GT_FUNCTION(0x08955540u, func_08955540, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    const auto state = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, word(game, self + 0x8u) + 0x732u))));
    result = state;
    if (state != 1u) return result;
    const u32 record = word(game, self + 0xCu) + 0x270u;
    Frame frame(game, 0x10u);
    if (u8_at(game, record + 0x10u) != state && func_0895BBA4(game, record) == 0u &&
        func_0893EB40(game, record) == 0u) {
        return state;
    }
    return 0xFFFFFFFFu;
}

// func_089555B4(this, world, i): binds car i of the world — its setup (func_0894CF58, 5280 bytes cleared),
// state (func_0894CF98, 2448 bytes cleared, also +0x8), body (func_0894CF40 + 0x1E70) and telemetry
// (func_0894CFD8, reset: two words, identity-ish blocks of 36 bytes for the four wheels).
GT_FUNCTION(0x089555B4u, func_089555B4, Void, (Game &game, u32 self, u32 world, u32 i)) {
    Frame frame(game, 0x10u);
    const u32 setup = func_0894CF58(game, world, i);
    put(game, self + 12u, setup);
    (void)gt_libc_memset(game, setup, 0u, 5280u);
    const u32 state = func_0894CF98(game, world, i);
    put(game, self + 4u, state);
    (void)gt_libc_memset(game, state, 0u, 2448u);
    put(game, self + 8u, word(game, self + 4u));
    put(game, self + 16u, func_0894CF40(game, world, i) + 7792u);
    const u32 telemetry = func_0894CFD8(game, world, i);
    put(game, self + 20u, telemetry);
    for (const u32 at : {0u, 4u, 20u, 24u, 28u}) put(game, telemetry + at, 0u);
    put_float(game, telemetry + 8u, 1.0f);
    put(game, telemetry + 12u, 0u);
    put(game, telemetry + 16u, 0u);
    for (u32 w = 0u; w < 4u; ++w) {
        const u32 block = telemetry + 32u + w * 36u;
        for (const u32 at : {0u, 8u, 12u, 20u, 24u, 28u}) put(game, block + at, 0u);
        put_float(game, block + 4u, 1.0f);
        put_float(game, block + 16u, 1.0f);
        put8(game, block + 32u, 0u);
        put8(game, block + 33u, 0u);
    }
    put(game, self, world);
}

GT_FUNCTION(0x089556ECu, func_089556EC, Word, (Game &)) {
    return 0u;
}

// True when the member's state byte is 0 and its kind is 0 or 4.
GT_FUNCTION(0x08955730u, func_08955730, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x8u);
    u32 result = 0u;
    if (u8_at(game, member + 0x2u) == 0u) {
        const s32 kind = s8_at(game, member + 0x3u);
        if (kind == 0 || kind == 4) result = 1u;
    }
    return result;
}

// func_08955774(this) -> 1 when this->ptr8's byte at +2 is set or its signed half at +0x74C is negative.
GT_FUNCTION(0x08955774u, func_08955774, Word, (Game &game, u32 a0)) {
    const u32 q = word(game, a0 + 0x8u);
    u32 result = 1u;
    if (u8_at(game, q + 0x2u) == 0u &&
        s16_at(game, q + 0x74Cu) >= 0) {
        result = 0u;
    }
    return result;
}

// Low bit of the byte at +0x74B of the owner.
GT_FUNCTION(0x0895579Cu, func_0895579C, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return u8_at(game, owner + 0x74Bu) & 0x1u;
}

GT_FUNCTION(0x089557ACu, func_089557AC, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 8u);
    return (u8_at(game, kept_v1 + 0x74Bu) >> 1) & 1u;
}

// func_089557BC(this) -> bit 2 of this->ptr8's byte at +0x74B.
GT_FUNCTION(0x089557BCu, func_089557BC, Word, (Game &game, u32 a0)) {
    return (u8_at(game, word(game, a0 + 0x8u) + 0x74Bu) >> 2) & 1u;
}

// Reads a halfword, and optionally a byte into a1.
GT_FUNCTION(0x089557E4u, func_089557E4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 record = word(game, a0 + 0x8u);
    if (a1 != 0u) put(game, a1, u8_at(game, record + 0x74Bu));
    return static_cast<u32>(s16_at(game, record + 0x74Cu));
}

// 1.4235551 - |a - b| of two floats of the owned object, clamped at zero.
GT_FUNCTION(0x08955830u, func_08955830, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    const float other = float_at(game, object + 0x70Cu);
    float difference = float_at(game, object + 0x700u) - other;
    if (difference < 0.0f) difference = -difference;
    float result = std::bit_cast<float>(0x3FB5C9FEu) - difference;
    if (result < 0.0f) result = 0.0f;
    return result;
}

GT_FUNCTION(0x08955894u, func_08955894, Word, (Game &)) {
    return 0u;
}

// func_0895589C(this) -> whether the float at +0x53C of the object at +0x8 is above 0.25 (NaN: no).
GT_FUNCTION(0x0895589Cu, func_0895589C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const float value = float_at(game, object + 0x53Cu);
    return 0.25f < value ? 1u : 0u;
}

GT_FUNCTION(0x08955960u, func_08955960, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x530u);
}

GT_FUNCTION(0x0895596Cu, func_0895596C, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x538u);
}

GT_FUNCTION(0x08955978u, func_08955978, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x534u);
}

GT_FUNCTION(0x08955984u, func_08955984, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x5A4u);
}

// func_08955990(this) -> whether this->ptr8's float at +0x538 is positive.
GT_FUNCTION(0x08955990u, func_08955990, Word, (Game &game, u32 a0)) {
    return 0.0f < float_at(game, word(game, a0 + 0x8u) + 0x538u) ? 1u : 0u;
}

GT_FUNCTION(0x089559B8u, func_089559B8, Void, (Game &game, u32 a0, float f0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x8u);
    put(game, answer + 0x4FCu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x089559C4u, func_089559C4, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 8u) + static_cast<std::uint32_t>(1276));
}

// func_08955A3C(this, index, t): u = func_089559C4(this) + t; a = the float at (func_089551B0(this) + index * 4 + 0xF8); e = func_08955300(this, index);
// b = the float at (e + 0xF8); the result is ((u * a + b * (1 - u)) * 0.5) + 0.5, in f0.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08955A3Cu, func_08955A3C, Float, (Game &game, u32 self, u32 index, float t)) {
    Frame frame(game, 0x20u);
    const float u = func_089559C4(game, self) + t;
    const u32 table = func_089551B0(game, self);
    const float a = float_at(game, table + (index << 2) + 0xF8u);
    const u32 entry = func_08955300(game, self, index);
    const float rest = 1.0f - u;
    const float b = float_at(game, entry + 0xF8u);
    const float blend = hot::psp_mul(u, a) + hot::psp_mul(b, rest);
    return hot::psp_mul(blend, 0.5f) + 0.5f;
}

// func_08956104(this, x) -> max(0, func_08956098(t) - func_08955F44(t)) for t = func_089559C4(this) + x.
GT_FUNCTION(0x08956104u, func_08956104, Float, (Game &game, u32 self, float x)) {
    Frame frame(game, 0x20u);
    const float t = func_089559C4(game, self) + x;
    const float a = func_08956098(game, self, t);
    const float b = func_08955F44(game, self, t);
    const float d = a - b;
    return d < 0.0f ? 0.0f : d;
}

// Tail-calls 0x08956098 with f12 = 1.0.
GT_FUNCTION(0x08956174u, func_08956174, Float, (Game &game, u32 a0)) {
    const float next_f0 = std::bit_cast<float>(0x3F800000u);
    return func_08956098(game, a0, next_f0);
}

// Tail-calls 0x08956184 with f12 = 1.0.
GT_FUNCTION(0x089561F0u, func_089561F0, Float, (Game &game, u32 a0)) {
    const float next_f0 = std::bit_cast<float>(0x3F800000u);
    return func_08956184(game, a0, next_f0);
}

// 0x08956470 (a0 = this, f12 = an amount): f20 = 0x09559C4's value + the amount, then 0x09551B0(this) answers the object
// whose float at +0x10C scales f20; the word at this + 8 has a float at +0x758 scaled by 1 - f20. f0 = the sum.
GT_FUNCTION(0x08956470u, func_08956470, Float, (Game &game, u32 self, float amount)) {
    Frame frame(game, 0x20u);
    const float first = func_089559C4(game, self);
    const float fraction = first + amount;
    const u32 second = func_089551B0(game, self);
    const u32 inner = word(game, self + 8u);
    const float rest = 1.0f - fraction;
    const float scale = float_at(game, second + 0x10Cu);
    const float base = float_at(game, inner + 0x758u);
    return hot::psp_mul(fraction, scale) + hot::psp_mul(base, rest);
}

GT_FUNCTION(0x089564D8u, func_089564D8, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x6B8u);
}

GT_FUNCTION(0x089564E4u, func_089564E4, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x6B4u);
}

// func_089564F0 / func_089564E4 / func_089564D8 / func_08955334(this) -> the float at +0x6BC / +0x6B4 /
// +0x6B8 / +0x714 of the object at +0x8.
GT_FUNCTION(0x089564F0u, func_089564F0, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x6BCu);
}

// Floats of the object at +0x8: func_089564FC (+0x720), func_08955984 (+0x5A4), func_08955978 (+0x534),
// func_0895596C (+0x538), func_08955960 (+0x530).
GT_FUNCTION(0x089564FCu, func_089564FC, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return float_at(game, object + 0x720u);
}

// Whether both bytes of the record are clear.
GT_FUNCTION(0x08956508u, func_08956508, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x8u);
    u32 result = 0u;
    if (u8_at(game, record + 0x3u) == 0u && u8_at(game, record + 0xEu) == 0u) result = 1u;
    return result;
}

// func_08956530(this) -> whether this->ptr8's byte at +2 is set.
GT_FUNCTION(0x08956530u, func_08956530, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0 + 0x8u) + 0x2u) != 0u ? 1u : 0u;
}

// func_08956540(this): the telemetry record (func_089551B0) gets the car's (+0x8) two axes corrected by the
// setup's (+0xC) +0x70 times the third (+0x10.. - k x +0x1C.., the last component negated) and the clamped
// balance 0.5 - 0.5 x +0x520 / the setup's +0x78.
GT_FUNCTION(0x08956540u, func_08956540, Void, (Game &game, u32 self)) {
    const u32 car = word(game, self + 8u);
    const u32 setup = word(game, self + 12u);
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_089551B0(game, self);
    }
    const float k = float_at(game, setup + 112u);
    const auto corrected = [&](u32 at, u32 by) { return float_at(game, car + at) - hot::psp_mul(k, float_at(game, car + by)); };
    put_float(game, record, corrected(16u, 28u));
    put_float(game, record + 4u, corrected(24u, 36u));
    put_float(game, record + 8u, -corrected(20u, 32u));
    put_float(game, record + 12u, corrected(64u, 76u));
    put_float(game, record + 16u, corrected(72u, 84u));
    put_float(game, record + 20u, -corrected(68u, 80u));
    float balance = hot::psp_mul(float_at(game, car + 1312u) / float_at(game, setup + 120u), -0.5f) + 0.5f;
    if (balance < 0.0f) balance = 0.0f;
    else if (1.0f < balance) balance = 1.0f;
    put_float(game, record + 24u, balance);
}

// func_089566F0(this, i) -> func_08960FA4(this->target (+0xC), i, the float at +0x520 of the object
// at +0x8, slot i's +0xCC): a float.
GT_FUNCTION(0x089566F0u, func_089566F0, Float, (Game &game, u32 self, u32 index)) {
    const u32 target = word(game, self + 0xCu);
    {
        Frame frame(game, 0x20u);
        func_08955300(game, self, index);
    }
      // func_08960FA4 leaves v0 alone: the original returns the slot with its f0
    return func_08960FA4(game, target, index);
}

// func_089567B4(this, x): stores x at +0x538 of the object at +0x8, then func_08956758(this).
GT_FUNCTION(0x089567B4u, func_089567B4, Void, (Game &game, u32 a0, float f0)) {
    const u32 object = word(game, a0 + 0x8u);
    put(game, object + 0x538u, std::bit_cast<u32>(f0));
    func_08956758(game, a0, f0);
}

// func_089567C0(this): snapshots the car (+0x8) into the telemetry record func_089551B0 gives: three and
// two state words, then per wheel (func_08955300 / func_0893C780) twelve of their values.
GT_FUNCTION(0x089567C0u, func_089567C0, Void, (Game &game, u32 self)) {
    const u32 car = word(game, self + 8u);
    Frame frame(game, 0x30u);
    const u32 record = func_089551B0(game, self);
    const u32 extra = word(game, self + 20u);
    for (u32 i = 0u; i < 3u; ++i) {
        put(game, record + 52u + i * 4u, word(game, car + 1788u + i * 4u));
        put(game, extra + 20u + i * 4u, word(game, car + 1740u + i * 4u));
    }
    for (u32 i = 0u; i < 2u; ++i) put(game, record + 64u + i * 4u, word(game, car + 1800u + i * 4u));
    for (u32 w = 0u; w < 4u; ++w) {
        const u32 wheel = func_08955300(game, self, w);
        const u32 contact = func_0893C780(game, self, w);
        const u32 lane = record + w * 4u, triple = record + w * 12u;
        put(game, lane + 72u, word(game, wheel + 204u));
        put(game, lane + 88u, word(game, wheel + 16u));
        put(game, lane + 104u, word(game, wheel + 28u));
        put(game, lane + 120u, word(game, wheel + 12u));
        put(game, lane + 136u, word(game, wheel + 32u));
        put(game, lane + 152u, word(game, wheel + 172u));
        put(game, lane + 168u, word(game, contact + 16u));
        put(game, lane + 184u, word(game, contact + 20u));
        put(game, triple + 200u, word(game, contact));
        put(game, triple + 204u, word(game, wheel + 188u));
        put(game, triple + 208u, word(game, contact + 8u));
        put(game, lane + 248u, word(game, wheel + 248u));
    }
    put(game, record + 268u, word(game, car + 1880u));
    put(game, car + 1504u, word(game, car + 1332u));
}

// func_08956DC8(this): one update step — func_0893CF04, func_0893D9AC, func_0893E0FC, func_0893CBCC,
// func_0893C804, func_0893BE1C(this, &t), func_0893BB3C, func_0893B494, func_08954870, func_0893C3E4 on
// six fields of the +0x8 object, func_08945F6C(this, 0), func_08946130 and func_08956B20.
GT_FUNCTION(0x08956DC8u, func_08956DC8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    for (const u32 step : {0x0893CF04u, 0x0893D9ACu, 0x0893E0FCu, 0x0893CBCCu, 0x0893C804u})
        (void)call_address(game, step, {self});
    (void)func_0893BE1C(game, self, frame.at(0u));
    for (const u32 step : {0x0893BB3Cu, 0x0893B494u, 0x08954870u}) (void)call_address(game, step, {self});
    const u32 object = word(game, self + 0x8u);
    (void)func_0893C3E4(game, object + 28u, object + 40u, object + 52u, object + 1788u, object + 1792u, object + 1796u);
    (void)func_08945F6C(game, self);
    (void)func_08946130(game, self);
    func_08956B20(game, self);
}

// Ticks the signed counter at +0x74C: down while positive (0x7FFF holds), up while negative.
GT_FUNCTION(0x08956E9Cu, func_08956E9C, Word, (Game &game, u32 self)) {
    const u32 state = word(game, self + 8u);
    const s32 counter = s16_at(game, state + 0x74Cu);
    u32 result;
    if (counter > 0) {
        result = 0x7FFFu;
        if (counter != 0x7FFF) {
            const s32 next = static_cast<s16>(counter - 1);
            put16(game, state + 0x74Cu, static_cast<u16>(next));
            if (next == 0) {
                put8(game, state + 0x74Bu, 0u);
                const u32 mode = word(game, word(game, self) + 8u);
                result = 0xFFFFFF4Cu;
                if (static_cast<s32>(mode) >= 2) put16(game, state + 0x74Cu, static_cast<u16>(result));
            }
        }
    } else {
        result = static_cast<u32>(counter + 1);
        if (counter < 0) put16(game, state + 0x74Cu, static_cast<u16>(result));
    }
    return result;
}

// func_08956EF4(this): passes the wheels' contacts (func_0893C780) to the car's (+0x0) listener (+0x14,
// virtual +0x8) — only wheel 0 while func_0894CCB8 and func_089557BC hold — and resets those whose normal
// y (+0x1C) is under 0.5 to straight up.
GT_FUNCTION(0x08956EF4u, func_08956EF4, Void, (Game &game, u32 self)) {
    const u32 car = word(game, self);
    Frame frame(game, 0x30u);
    const auto notify = [&](u32 contact) {
        if (const u32 listener = word(game, car + 20u); listener != 0u)
            call_pointer(game, word(game, word(game, listener) + 8u), {listener, contact});
    };
    if (func_0894CCB8(game) != 0u && func_089557BC(game, self) != 0u) {
        const u32 contact = func_0893C780(game, self, 0u);
        notify(contact);
        if (float_at(game, contact + 28u) < 0.5f) {
            put_float(game, contact + 28u, 1.0f);
            put(game, contact + 32u, 0u);
            put(game, contact + 24u, 0u);
        }
        return;
    }
    for (u32 i = 0u; i < 4u; ++i) notify(func_0893C780(game, self, i));
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 contact = func_0893C780(game, self, i);
        if (float_at(game, contact + 28u) < 0.5f) {
            put(game, contact + 32u, 0u);
            put(game, contact + 24u, 0u);
            put_float(game, contact + 28u, 1.0f);
        }
    }
}

// func_08957044(car, gear, rpm): the shift light +0x1478 — 0 below the gear's band (gear 0..3, upshift
// side when +0x26C > 0; byte pairs x 10 at 0x08CDE194), 0.75 past it, 0.25 + 0.5 x the position inside it.
GT_FUNCTION(0x08957044u, func_08957044, Void, (Game &game, u32 car, u32 a1, float rpm)) {
    const auto gear = static_cast<s32>(a1);
    const u32 out = car + 5240u;
    const u32 band = static_cast<u32>(gear < 0 ? 0 : std::min(gear, 3));
    const u32 side = 0.0f < float_at(game, car + 620u) ? 1u : 0u;
    const u32 entry = 0x08CDE194u + (band * 2u + side) * 2u;
    const float low = static_cast<float>(static_cast<s32>(u8_at(game, entry) * 10u));
    const float high = static_cast<float>(static_cast<s32>(u8_at(game, entry + 1u) * 10u));
    if (rpm < low) put_float(game, out, 0.0f);
    else if (high <= rpm) put_float(game, out, 0.75f);
    else put_float(game, out, hot::psp_mul(rpm - low, 0.5f) / (high - low) + 0.25f);
}

// func_0895711C(this, int *out) -> with that flag set (signed byte 1), the float at +0x1478 of
// this->ptrC, else 0.0; *out = 0.
GT_FUNCTION(0x0895711Cu, func_0895711C, Float, (Game &game, u32 self, u32 a1)) {
    const u32 q = word(game, self + 0x8u);
    put(game, a1, 0u);
    float result = 0.0f;
    if (s8_at(game, q + 0x737u) == 1)
        result = float_at(game, word(game, self + 0xCu) + 0x1478u);
    return result;
}

GT_FUNCTION(0x08957148u, func_08957148, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x8u);
    put8(game, answer + 0x737u, 0u);
}

// func_08957154(this): this->ptr8's flag at +0x737 = without flag +0x5F9: +0x5E0 > 0.9 and
// +0x534 <= 0.9; with it: +0x534 > 0.9 and the byte at +0x512 is 11.
GT_FUNCTION(0x08957154u, func_08957154, Void, (Game &game, u32 a0)) {
    const u32 q = word(game, a0 + 0x8u);
    const float threshold = std::bit_cast<float>(0x3F666666u);  // 0.9f
    u32 flag;
    if (u8_at(game, q + 0x5F9u) == 0u) {
        flag = (float_at(game, q + 0x5E0u) <= threshold || threshold < float_at(game, q + 0x534u)) ? 0u : 1u;
    } else {
        flag = (float_at(game, q + 0x534u) <= threshold || u8_at(game, q + 0x512u) != 11u) ? 0u : 1u;
    }
    put8(game, q + 0x737u, static_cast<u8>(flag));
}

// func_089571E0(out): reads the settings table at 0x08CDE508 (bytes): out[0] = byte0 * 0.1f; out[4] = byte1 / byte0 and out[8] = byte2 / byte0 when byte0 != 0 (else both 0); out[0xC] = 10.0f / byte5 (1.0f
// when byte5 is 0); out[0x10] = 10.0f / byte6 (0.25f when byte6 is 0). v0 = the table address.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): byte 0 of the table equal to 0 (out[4] = out[8] = 0: `beqz` to 08957250), byte 5 equal to 0 (out[0xC] = 1.0f) and byte 6 equal to 0 (out[0x10] = 0.25f); the compared tables have all three non-zero.
GT_FUNCTION(0x089571E0u, func_089571E0, Void, (Game &game, u32 out)) {
    constexpr u32 table = 0x08CDE508u;
    put_float(game, out, hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, table))), float_of(0x3DCCCCCDu)));
    const u32 count = u8_at(game, table);
    if (count != 0u) {
        put_float(game, out + 4u, static_cast<float>(static_cast<s32>(u8_at(game, table + 1u))) / static_cast<float>(static_cast<s32>(count)));
        put_float(game, out + 8u, static_cast<float>(static_cast<s32>(u8_at(game, table + 2u))) / static_cast<float>(static_cast<s32>(u8_at(game, table))));
    } else {
        put(game, out + 4u, 0u);
        put(game, out + 8u, 0u);
    }
    const u32 five = u8_at(game, table + 5u);
    put_float(game, out + 0xCu, five != 0u ? float_of(0x41200000u) / static_cast<float>(static_cast<s32>(five)) : float_of(0x3F800000u));
    const u32 six = u8_at(game, table + 6u);
    put_float(game, out + 0x10u, six != 0u ? float_of(0x41200000u) / static_cast<float>(static_cast<s32>(six)) : float_of(0x3E800000u));
}

// Clears the halfword at +0x11E and the byte at +0x11D.
GT_FUNCTION(0x08957924u, func_08957924, Void, (Game &game, u32 self)) {
    put16(game, self + 0x11Eu, 0u);
    put8(game, self + 0x11Du, 0u);
}

// Setters of the object at +0x8: func_08957B18 (clears +0x60E..+0x617), func_08957148 (clears the byte
// at +0x737), func_089559B8(this, x) (+0x4FC = x), func_089525D4(this, value) (the byte at +0x5),
// func_08945EE8 (clears +0x724 and +0x728).
GT_FUNCTION(0x08957B18u, func_08957B18, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    put8(game, object + 0x60Fu, 0u);
    put(game, object + 0x610u, 0u);
    put(game, object + 0x614u, 0u);
    put8(game, object + 0x60Eu, 0u);
}

// func_08957B30(self): with c = self->+0xC and s = self->+8, by the mode byte c->+0x140F: 2 -> s->+0x610 =
// func_08957AD4(self; f12 = s->+0x6C4); 1 -> when c->+0x1414 <= s->+0x6C4, s->+0x60E (byte) = 1 and s->+0x610 = 1.0;
// 6 -> the same with 0x3E1D89D9 (about 0.154); 8 -> s->+0x60E = 2 when c->+0x1414 <= s->+0x6C4, else 1 with s->+0x610 = 1.0
// when c->+0x1410 <= s->+0x6C4. Other modes: nothing.
GT_FUNCTION(0x08957B30u, func_08957B30, Void, (Game &game, u32 a0)) {
    float answer = 0.0f;
    const u32 config = word(game, a0 + 0xCu);
    const u32 state = word(game, a0 + 8u);
    const u32 mode = u8_at(game, config + 0x140Fu);
    // read in the modes that use it, as the original (synthetic cases: a bad state faulted here only)
    const auto level = [&] { return float_at(game, state + 0x6C4u); };
    Frame frame(game, 0x10u);
    // v0 is left by the mode tests: 1 for modes 0, 1 and 6, 8 for the others (mode 8 then sets 1 unless it stores 2).
    switch (mode) {
    case 2u:
        answer = func_08957AD4(game, a0, level());
        put_float(game, state + 0x610u, answer);
        break;
    case 1u:
    case 6u:
        if (float_at(game, config + 0x1414u) <= level()) {
            put8(game, state + 0x60Eu, 1u);
            put(game, state + 0x610u, mode == 1u ? 0x3F800000u : 0x3E1D89D9u);
        }
        break;
    case 8u:
        if (float_at(game, config + 0x1414u) <= level()) {
            put8(game, state + 0x60Eu, 2u);
            break;
        }
        {}
        if (float_at(game, config + 0x1410u) <= level()) {
            put8(game, state + 0x60Eu, 1u);
            put_float(game, state + 0x610u, 1.0f);
        }
        break;
    default: break;
    }
}

// func_08957C3C(car): steps the aid selected by state+0x140F (state = car+0xC; nothing when 0). Its on/off memory is
// constants+0x60E (constants = car+8; +0x60F for the second channel of mode 4); the thresholds are the speed
// constants+0x6C4 against state+0x1410 (low) / +0x1414 (high), the pedal constants+0x538, and for mode 4 the
// acceleration constants+0x6B8 / 9.8. The targets (two words from 0x08C8B49C unless a mode sets them) are approached
// by constants+0x610 (and +0x614 for mode 4's second channel) at the rate state+0x1418 (doubled for the second) per
// time step func_0895549C, without overshooting. Mode 2 takes its target from func_08957AD4(car, speed).
GT_FUNCTION(0x08957C3Cu, func_08957C3C, Void, (Game &game, u32 car)) {
    Frame frame(game, 0x40u);
    u32 state = word(game, car + 0xCu);
    const u32 mode = u8_at(game, state + 0x140Fu);
    if (mode == 0u) return;
    const auto f = [&](u32 address) { return float_at(game, address); };
    float target[2] = {f(0x08C8B49Cu), f(0x08C8B4A0u)};
    const u32 constants = word(game, car + 8u);
    const u32 latch = constants + 0x60Eu;
    const auto speed = [&] { return f(constants + 0x6C4u); };
    const auto pedal = [&] { return f(constants + 0x538u); };
    const auto set_latch = [&](u32 value) {
        put8(game, latch, value);
        state = word(game, car + 0xCu);
        return value;
    };
    constexpr float kTenKmh = std::bit_cast<float>(0x4031C71Du);
    u32 channels = 1u;
    switch (mode) {
    case 1u: {
        u32 on = u8_at(game, latch);
        const float high = f(state + 0x1414u);
        const float low = f(state + 0x1410u);
        if (on == 0u) {
            if (high <= speed()) on = set_latch(1u);
        } else if (speed() < low) {
            on = set_latch(0u);
        }
        target[0] = on == 1u ? 1.0f : 0.0f;
        break;
    }
    case 2u:
        target[0] = func_08957AD4(game, car, speed());
        break;
    case 4u: {
        u32 on = u8_at(game, latch);
        const float low = f(state + 0x1410u);
        const float high = f(state + 0x1414u);
        if (on == 0u) {
            if (high <= speed() && 0.5f <= pedal()) {
                put8(game, latch, 1u);
                on = 1u;
            }
        } else if (speed() < low || pedal() < 0.1f) {
            put8(game, latch, 0u);
            on = 0u;
        }
        if (on == 1u) target[0] = 1.0f;
        u32 side = u8_at(game, constants + 0x60Fu);
        const float lateral = f(constants + 0x6B8u) / 9.8f;
        if (side == 0u) {
            if (0.5f <= lateral) {
                side = 1u;
                put8(game, constants + 0x60Fu, side);
            } else if (lateral <= -0.5f) {
                side = 2u;
                put8(game, constants + 0x60Fu, side);
            }
        } else if (side == 1u) {
            if (lateral < 0.2f) {
                side = 0u;
                put8(game, constants + 0x60Fu, side);
            }
        } else if (-0.2f < lateral) {
            side = 0u;
            put8(game, constants + 0x60Fu, side);
        }
        state = word(game, car + 0xCu);
        if (side == 1u) {
            target[1] = 1.0f;
        } else if (side == 2u) {
            target[1] = -1.0f;
        }
        channels = 2u;
        break;
    }
    case 5u: {
        u32 on = u8_at(game, latch);
        const float high = f(state + 0x1414u);
        const float low = f(state + 0x1410u);
        if (on == 0u) {
            if (high <= speed() && 0.5f <= pedal()) on = set_latch(1u);
        } else if (speed() < low) {
            on = set_latch(0u);
        } else if (pedal() < 0.1f) {
            on = set_latch(0u);
        }
        if (on == 1u) target[0] = 1.0f;
        break;
    }
    case 6u: {
        u32 phase = u8_at(game, latch);
        const float high = f(state + 0x1414u);
        const float low = f(state + 0x1410u);
        if (phase == 0u) {
            if (!(speed() < kTenKmh) && !(pedal() < 0.5f)) {
                phase = set_latch(2u);
            } else if (high <= speed()) {
                phase = set_latch(1u);
            }
        } else if (phase == 1u) {
            if (!(speed() < kTenKmh) && !(pedal() < 0.5f)) {
                phase = set_latch(2u);
            } else if (speed() < low) {
                phase = set_latch(0u);
            }
        } else if (phase == 2u) {
            if (pedal() < 0.1f) {
                phase = low <= speed() ? set_latch(1u) : set_latch(0u);
            } else if (speed() < std::bit_cast<float>(0x3F0E38E4u)) {
                phase = set_latch(0u);
            }
        }
        target[0] = phase == 2u ? 1.0f : phase == 1u ? std::bit_cast<float>(0x3E1D89D9u) : 0.0f;
        break;
    }
    case 8u: {
        u32 phase = u8_at(game, latch);
        const float low = f(state + 0x1410u);
        const float high = f(state + 0x1414u);
        const float now = speed();
        if (phase == 0u) {
            if (low <= now) phase = set_latch(1u);
        } else if (phase == 1u) {
            if (now < low - kTenKmh) {
                phase = set_latch(0u);
            } else if (high < now) {
                phase = set_latch(2u);
            }
        } else if (now < high - kTenKmh) {
            phase = set_latch(1u);
        }
        target[0] = phase == 1u ? 1.0f : 0.0f;
        break;
    }
    default:
        break;
    }
    u32 output = constants + 0x610u;
    for (u32 channel = 0u; channel < channels; ++channel, output += 4u) {
        if (channel != 0u) state = word(game, car + 0xCu);
        float rate = f(state + 0x1418u);
        if (channel == 1u) rate = rate + rate;
        const float current = f(output);
        const float goal = target[channel];
        if (current < goal) {
            const float next = current + hot::psp_mul(rate, func_0895549C(game, car));
            put_float(game, output, next);
            if (goal < next) put_float(game, output, goal);
        } else if (goal < current) {
            const float next = current - hot::psp_mul(rate, func_0895549C(game, car));
            put_float(game, output, next);
            if (next < goal) put_float(game, output, goal);
        }
    }
}

} // namespace gt::game
