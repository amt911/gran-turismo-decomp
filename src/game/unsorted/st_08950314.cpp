// Structured rewrites of functions from 08950314 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08950314 {

using namespace gt::game::structured;

namespace {

// `a + b` and `a * b` as the FPU does them when both are NaN: the first operand's NaN wins, whatever order the compiler picks.
static float ordered_add_r524(float a, float b) {
    return std::isnan(a) ? a + a : a + b;
}
static float ordered_mul_r524(float a, float b) {
    return std::isnan(a) ? a + a : psp_mul(a, b);
}
// Copies `words` words as the compiler's block copy does: four loads then four stores, the remainder one by one.
static void copy_words_r524(Runtime &rt, u32 to, u32 from, u32 words) {
    u32 i = 0u;
    for (; i + 4u <= words; i += 4u) {
        const u32 first = word(rt, from + i * 4u), second = word(rt, from + i * 4u + 4u);
        const u32 third = word(rt, from + i * 4u + 8u), fourth = word(rt, from + i * 4u + 12u);
        put(rt, to + i * 4u, first);
        put(rt, to + i * 4u + 4u, second);
        put(rt, to + i * 4u + 8u, third);
        put(rt, to + i * 4u + 12u, fourth);
    }
    for (; i < words; ++i) put(rt, to + i * 4u, word(rt, from + i * 4u));
}
// Tail call with float arguments (tail_call passes only the integer argument registers; a tail callee reads its floats from f12+).
static void tail_call_float_r524(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                 std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

// Gives the object's sub-object (+8) a damped step: its blend is scale (+0x520) times the +0x80 float of the object's
// +0xC part when the +0x50C byte is 3, else 11.25 times scale, divided by 0x08958AA0(a0) when 0x08958904(a0) is
// non-zero. Moves +0x758 / +0x75C toward the blend, stores the velocity at +0x760; f0 = velocity.
void func_08950314(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 sub = word(rt, owner + 8u);
    const u32 mode = u8_at(rt, sub + 0x50Cu);
    const float scale = float_at(rt, sub + 0x520u);
    float blend = 0.0f;
    if (mode == 3u) {
        const u32 part = word(rt, owner + 0xCu);
        blend = ordered_mul_r524(float_at(rt, part + 0x80u), scale);
    } else {
        blend = ordered_mul_r524(scale, 11.25f);
    }
    if (call(rt, ctx, 0x08958904u, {owner}) != 0u) {
        blend = blend / call_float(rt, ctx, 0x08958AA0u, {owner});
    }
    const float step = float_of(0x3C88AB7Cu);  // the frame time, about 1 / 59.94
    const float old_x = float_at(rt, sub + 0x758u);
    const float old_y = float_at(rt, sub + 0x75Cu);
    const float error = blend - old_x;
    const float velocity = ordered_add_r524(ordered_mul_r524(error, 200.0f), ordered_mul_r524(old_y, -20.0f));
    const float y = ordered_add_r524(old_y, ordered_mul_r524(velocity, step));
    const float x = ordered_add_r524(old_x, ordered_mul_r524(y, step));
    put_float(rt, sub + 0x760u, velocity);
    put_float(rt, sub + 0x75Cu, y);
    put_float(rt, sub + 0x758u, x);
    give_float(ctx, velocity);
}

// For the four wheels of `object`, writes a float pair into the block from 0x08955300: the size pair (+0x28/+0x2C of the data at
// +8) scaled by the axle's factor, mirrored for even wheels, then moved by the offset pair (+0x1C/+0x20), added in front.
void func_0895469C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const u32 point = call(rt, ctx, 0x08955300u, {object, wheel});
        const u32 axle = table + (wheel >> 1) * 4u;
        const float width = float_at(rt, axle + 0x28u);
        float x = ordered_mul_r524(float_at(rt, data + 0x28u), width);
        float y = ordered_mul_r524(width, float_at(rt, data + 0x2Cu));
        if ((wheel & 1u) == 0u) {
            x = -x;
            y = -y;
        }
        put_float(rt, point, x);
        put_float(rt, point + 4u, y);
        const float reach = float_at(rt, axle + 0x10u);
        const float shift_x = ordered_mul_r524(float_at(rt, data + 0x1Cu), reach);
        const float shift_y = ordered_mul_r524(reach, float_at(rt, data + 0x20u));
        const float old_x = float_at(rt, point);
        const float old_y = float_at(rt, point + 4u);
        if (wheel < 2u) {
            put_float(rt, point, ordered_add_r524(shift_x, old_x));
            put_float(rt, point + 4u, ordered_add_r524(shift_y, old_y));
        } else {
            put_float(rt, point, old_x - shift_x);
            put_float(rt, point + 4u, old_y - shift_y);
        }
    }
    give(ctx, table + 4u);  // the rear axle's address, left from the last wheel
}

// Computes the float at state + 0x684 and the pair at state + 0x688 of a car object (a0) from its state (+8) and tables (+0xC),
// then tail-calls 0x089582AC with the common factor of the pair.
void func_089572C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    float scale;
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 state = word(rt, object + 8u);
        const u32 base = word(rt, object);
        const u32 table = word(rt, object + 0xCu);
        const u32 params = base + 0x37Cu;
        call(rt, ctx, 0x0895549Cu, {object});
        const float x_part = ordered_mul_r524(float_at(rt, state + 0x6CCu), float_at(rt, state + 0x34u));
        const float y_part = ordered_mul_r524(float_at(rt, state + 0x6D0u), float_at(rt, state + 0x38u));
        const float z_factor = float_at(rt, state + 0x6D4u);
        const float z_value = float_at(rt, state + 0x3Cu);
        const float speed = float_at(rt, state + 0x6C4u);
        const float ratio = float_at(rt, state + 0x67Cu);
        const float dot = ordered_add_r524(ordered_add_r524(x_part, y_part), ordered_mul_r524(z_factor, z_value));
        put_float(rt, state + 0x680u, ratio);
        const float speed_squared = ordered_mul_r524(speed, speed);
        const float rest = 1.0f - ratio;
        float slip = call_float(rt, ctx, 0x08B4A430u, {}, {dot, speed});
        const float low_gain = float_at(rt, params + 4u);
        const float table_gain = float_at(rt, table + 0x1400u);
        const u32 kind = u8_at(rt, table + 0x52u);
        const float gain = ordered_add_r524(low_gain, ordered_mul_r524(1.0f - low_gain, rest));
        float force = ordered_mul_r524(ordered_mul_r524(speed_squared, gain), table_gain);
        if (kind == 8u) force = ordered_mul_r524(force, call_float(rt, ctx, 0x08954AB8u, {object}));
        if (0.0f <= float_at(rt, state + 0x6C4u)) force = -force;
        put_float(rt, state + 0x684u, force);
        const bool negative = slip < 0.0f;
        const float base_grip = float_at(rt, params + 8u);
        float grip = ordered_add_r524(base_grip, ordered_mul_r524(rest, 1.0f - base_grip));
        if (negative) slip = -slip;
        const float limit = float_of(0x3E32B8C2u);
        if (limit < slip) {
            grip = 0.0f;
        } else {
            const float width = float_of(0x3DB2B8C2u);
            if (width < slip) grip = ordered_mul_r524(grip, (limit - slip) / width);
        }
        scale = ordered_mul_r524(grip, speed_squared);
        for (u32 i = 0u; i < 2u; ++i) {
            put_float(rt, state + 0x688u + i * 4u, ordered_mul_r524(scale, float_at(rt, table + 0x1404u + i * 4u)));
        }
    }
    tail_call_float_r524(ctx, 0x089582ACu, {object}, {scale});
}

// Adds `sample` to the ring of 12 words at +0x2C of `object` (position +0x5C, negative while still filling) and stores at +0x24
// three times the sum divided by the number of samples, plus 25 per sample, minus 25.
void func_08958C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sample = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 position = s32_at(rt, object + 0x5Cu);
    u32 sum = 0u;
    s32 samples;
    u32 base;
    if (position < 0) {
        samples = position + 12;
        put(rt, object + static_cast<u32>(samples) * 4u + 0x2Cu, sample);
        for (s32 i = 0; i < samples; ++i) sum += word(rt, object + static_cast<u32>(i) * 4u + 0x30u);
        base = static_cast<u32>(samples) * 25u;
        put(rt, object + 0x5Cu, static_cast<u32>(position) + 1u);
    } else {
        put(rt, object + static_cast<u32>(position) * 4u + 0x2Cu, sample);
        for (u32 i = 0u; i != 12u; ++i) sum += word(rt, object + i * 4u + 0x2Cu);
        const u32 next = static_cast<u32>(position) + 1u;  // wraps, as `addiu` does
        put(rt, object + 0x5Cu, next);
        if (signed_of(next) >= 12) put(rt, object + 0x5Cu, 0u);
        samples = 12;
        base = 300u;
    }
    const u64 tripled = static_cast<u64>(sum) * 3u;
    const u32 average = call(rt, ctx, 0x08B702B4u,
                             {static_cast<u32>(tripled), static_cast<u32>(tripled >> 32), static_cast<u32>(samples),
                              static_cast<u32>(samples >> 31)});
    const u32 result = base + average - 25u;
    put(rt, object + 0x24u, result);
    give(ctx, result);
}

// Updates the record 0x08959180 returns for owner a0 with packet a1 (its first word an id) and new id a2: moves the
// record's 0x34 bytes at +4 to +0x3C, sets the new id at +0x38, copies the packet's 0x34 bytes to +4, then advances the
// state at +0xA0 and its counters; returns 1 for an id of 0 or -1, the packet's id when unchanged, -1/1/2 by state,
// else the new +0xA4 count.
void func_08959C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 packet = argument(ctx, 1);
    const u32 id = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, packet) + 1u < 2u) {
        give(ctx, 1u);
        return;
    }
    const u32 record = call(rt, ctx, 0x08959180u, {word(rt, owner), u8_at(rt, word(rt, owner + 8u))});
    const u32 previous_id = word(rt, record + 4u);
    const u32 packet_id = word(rt, packet);
    if (previous_id == packet_id) {
        give(ctx, packet_id);
        return;
    }
    put(rt, record + 0x70u, word(rt, record + 0x38u));
    copy_words_r524(rt, record + 0x3Cu, record + 4u, 13u);
    put(rt, record + 0x38u, id);
    copy_words_r524(rt, record + 4u, packet, 13u);
    if (word(rt, record) == 0xFFFFFFFFu) put(rt, record, id);
    const u32 state = word(rt, record + 0xA0u);
    if (state == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (state == 3u) {
        give(ctx, 1u);
        return;
    }
    if (state == 1u) {
        put(rt, record + 0xA0u, 2u);
        give(ctx, 2u);
        return;
    }
    const s32 first = s32_at(rt, record + 4u);
    const s32 limit = s32_at(rt, record + 0x3Cu);
    const s32 available = s32_at(rt, record + 0x38u);
    const s32 previous = s32_at(rt, record + 0x70u);
    if (first < limit && available > 0 && previous > 0 && first > 0 && limit > 0)
        put(rt, record + 0xA8u, word(rt, record + 0xA8u) + 1u);
    s32 left = signed_of(static_cast<u32>(available) - static_cast<u32>(previous));
    if (left < 0) left = 0;
    put(rt, record + 0xACu, word(rt, record + 0xACu) + static_cast<u32>(left));
    if (s32_at(rt, record + 0xB0u) < left) put(rt, record + 0xB0u, static_cast<u32>(left));
    if (left >= 0x258) put(rt, record + 0xB4u, word(rt, record + 0xB4u) + 1u);
    s32 moved = signed_of(id - static_cast<u32>(first));
    if (moved < 0) moved = 0;
    put(rt, record + 0xB8u, word(rt, record + 0xB8u) + static_cast<u32>(moved));
    if (s32_at(rt, record + 0xBCu) < moved) put(rt, record + 0xBCu, static_cast<u32>(moved));
    if (moved >= 0x5DC) put(rt, record + 0xC0u, word(rt, record + 0xC0u) + 1u);
    const u32 count = word(rt, record + 0xA4u);
    const u32 next = count + 1u;
    if (count != 0u) {
        const s32 earlier = s32_at(rt, record + 0xCCu);
        put(rt, record + 0xC4u, word(rt, record + 0xC4u) + static_cast<u32>(earlier));
        if (s32_at(rt, record + 0xC8u) < earlier) put(rt, record + 0xC8u, static_cast<u32>(earlier));
        if (earlier >= 0x708) put(rt, record + 0xD0u, word(rt, record + 0xD0u) + 1u);
    }
    put(rt, record + 0xA4u, next);
    put(rt, record + 0xCCu, static_cast<u32>(moved));
    give(ctx, next);
}

} // namespace st_08950314
} // namespace gt::game

GT_DECOMP(0x08950314u, gt::game::st_08950314::func_08950314, gt::ReturnKind::Word);
GT_DECOMP(0x0895469Cu, gt::game::st_08950314::func_0895469C, gt::ReturnKind::Word);
GT_DECOMP(0x089572C4u, gt::game::st_08950314::func_089572C4, gt::ReturnKind::Word);
GT_DECOMP(0x08958C18u, gt::game::st_08950314::func_08958C18, gt::ReturnKind::Word);
GT_DECOMP(0x08959C9Cu, gt::game::st_08950314::func_08959C9C, gt::ReturnKind::Word);
