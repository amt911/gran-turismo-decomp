// Structured rewrites of functions from 08947AD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08947AD8 {

using namespace gt::game::structured;

namespace {

// Tail call with float arguments (tail_call passes only the integer argument registers; a tail callee reads its floats from f12+).
static void tail_call_float_r388(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                 std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

// min(1, throttle(+0x534) / (s / (c + (s + c)))) of the car's constants block (argument 0 is the car), where
// s = (+0x57C + +0x580) * (s16 at +0x58E) * 0x38DBC304 and c is the float at 0x08CF2EA4.
void func_08947AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 constants = word(rt, argument(ctx, 0) + 8u);
    const float revs = static_cast<float>(s16_at(rt, constants + 0x58Eu));
    const float sum = float_at(rt, constants + 0x57Cu) + float_at(rt, constants + 0x580u);
    const float c = float_at(rt, 0x08CF2EA4u);
    const float scaled = psp_mul(psp_mul(sum, revs), float_of(0x38DBC304u));
    const float denominator = c + (scaled + c);
    float ratio = float_at(rt, constants + 0x534u) / (scaled / denominator);
    if (1.0f < ratio) ratio = 1.0f;
    give_float(ctx, ratio);
    give(ctx, 0x08CF0000u);  // the high half left by `lui $v0, 0x1` (relocated 0x08CF0000)
}

// A ratio in [0, 1] for the record at object+8, from its loads (+0x57C, +0x580, +0x6AC), its signed value at +0x6C4, the table
// entry of object+0xC picked by the flag byte +0x5F8, and the float argument. 1.0 when the loads do not add up to more than zero.
void func_0894F514(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const u32 side = u8_at(rt, record + 0x5F8u);
    const float threshold = float_argument(ctx, 0) + float_of(0x3E0E38E4u);
    const u32 entry_address = side * 4u + table;  // the addu in the bnez delay slot leaves v0 as this
    float signed_value = float_at(rt, record + 0x6C4u);
    if (side == 0u) signed_value = -signed_value;
    const float rear = float_at(rt, record + 0x580u);
    const float front = float_at(rt, record + 0x57Cu);
    const float total = front + rear;
    const float excess = signed_value - threshold;
    if (total <= 0.0f) {
        give_float(ctx, 1.0f);
        give(ctx, entry_address);
        return;
    }
    const float entry = float_at(rt, entry_address + 0x2F0u);
    const float base = float_at(rt, record + 0x6ACu);
    float ratio = (base + psp_mul(rear, entry)) / psp_mul(total, entry) + excess / float_of(0xBFB1C71Du);
    if (1.0f < ratio) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    give_float(ctx, ratio);
    give(ctx, entry_address);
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
        const float x_part = psp_mul(float_at(rt, state + 0x6CCu), float_at(rt, state + 0x34u));
        const float y_part = psp_mul(float_at(rt, state + 0x6D0u), float_at(rt, state + 0x38u));
        const float z_factor = float_at(rt, state + 0x6D4u);
        const float z_value = float_at(rt, state + 0x3Cu);
        const float speed = float_at(rt, state + 0x6C4u);
        const float ratio = float_at(rt, state + 0x67Cu);
        const float dot = x_part + y_part + psp_mul(z_factor, z_value);
        put_float(rt, state + 0x680u, ratio);
        const float speed_squared = psp_mul(speed, speed);
        const float rest = 1.0f - ratio;
        float slip = call_float(rt, ctx, 0x08B4A430u, {}, {dot, speed});
        const float low_gain = float_at(rt, params + 4u);
        const float table_gain = float_at(rt, table + 0x1400u);
        const u32 kind = u8_at(rt, table + 0x52u);
        const float gain = low_gain + psp_mul(1.0f - low_gain, rest);
        float force = psp_mul(psp_mul(speed_squared, gain), table_gain);
        if (kind == 8u) force = psp_mul(force, call_float(rt, ctx, 0x08954AB8u, {object}));
        if (0.0f <= float_at(rt, state + 0x6C4u)) force = -force;
        put_float(rt, state + 0x684u, force);
        const bool negative = slip < 0.0f;
        const float base_grip = float_at(rt, params + 8u);
        float grip = base_grip + psp_mul(rest, 1.0f - base_grip);
        if (negative) slip = -slip;
        const float limit = float_of(0x3E32B8C2u);
        if (limit < slip) {
            grip = 0.0f;
        } else {
            const float width = float_of(0x3DB2B8C2u);
            if (width < slip) grip = psp_mul(grip, (limit - slip) / width);
        }
        scale = psp_mul(grip, speed_squared);
        for (u32 i = 0u; i < 2u; ++i) {
            put_float(rt, state + 0x688u + i * 4u, psp_mul(scale, float_at(rt, table + 0x1404u + i * 4u)));
        }
    }
    tail_call_float_r388(ctx, 0x089582ACu, {object}, {scale});
}

// Adds `sample` to the ring of 12 words at +0x2C of `object` (position +0x5C, negative while still filling) and stores at +0x24
// three times the sum divided by the number of samples, plus 25 per sample, minus 25.
void func_08958C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sample = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 position = s32_at(rt, object + 0x5Cu);
    u32 sum = 0u;
    s32 samples;
    u32 base;
    if (position < 0) {
        samples = position + 12;
        put(rt, object + static_cast<u32>(samples) * 4u + 0x2Cu, sample);
        for (s32 i = 0; i < samples; ++i) sum += word(rt, object + static_cast<u32>(i) * 4u + 0x30u);
        base = static_cast<u32>(samples) * 25u;
        ++position;
        put(rt, object + 0x5Cu, static_cast<u32>(position));
    } else {
        put(rt, object + static_cast<u32>(position) * 4u + 0x2Cu, sample);
        for (u32 i = 0u; i != 12u; ++i) sum += word(rt, object + i * 4u + 0x2Cu);
        ++position;
        put(rt, object + 0x5Cu, static_cast<u32>(position));
        if (position >= 12) put(rt, object + 0x5Cu, 0u);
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

} // namespace st_08947AD8
} // namespace gt::game

GT_DECOMP(0x08947AD8u, gt::game::st_08947AD8::func_08947AD8, gt::ReturnKind::Float);
GT_DECOMP(0x0894F514u, gt::game::st_08947AD8::func_0894F514, gt::ReturnKind::Float);
GT_DECOMP(0x089572C4u, gt::game::st_08947AD8::func_089572C4, gt::ReturnKind::Word);
GT_DECOMP(0x08958C18u, gt::game::st_08947AD8::func_08958C18, gt::ReturnKind::Word);
