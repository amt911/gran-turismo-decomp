// Structured rewrites of functions from 08935640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08935640 {

using namespace gt::game::structured;

namespace {

// One FPU operation each, kept out of line so the original's `fs op ft` order decides which NaN comes out.
[[gnu::noinline]] static float mul_r157(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r157(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r157(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r157(float fs, float ft) { return fs / ft; }

} // namespace

// Fills the object a0 from the records of the 64-bit id (a2, a3) and of the id that first record names. Answers 0 when a
// lookup fails or one of the pairs at +0x18..+0x60 is all ones, else whether 0x0892ED70 accepts the object.
void func_08935640(Runtime &rt, AllegrexContext &ctx) {
    // {offset in the object, offset in the second record}, in the order they are stored.
    static constexpr u32 kFields[][2] = {
        {0x1Cu, 0x04u}, {0x20u, 0x08u}, {0x24u, 0x0Cu}, {0x28u, 0x28u}, {0x2Cu, 0x2Cu}, {0x30u, 0x58u},
        {0x34u, 0x5Cu}, {0x38u, 0x48u}, {0x3Cu, 0x4Cu}, {0x40u, 0x50u}, {0x44u, 0x54u}, {0x48u, 0x10u},
        {0x4Cu, 0x14u}, {0x50u, 0xB8u}, {0x54u, 0xBCu}, {0x58u, 0xC0u}, {0x5Cu, 0xC4u}, {0x60u, 0xC8u},
        {0x64u, 0xCCu}, {0x68u, 0x40u}, {0x6Cu, 0x44u}, {0x70u, 0x38u}, {0x74u, 0x3Cu}, {0x78u, 0x30u},
        {0x7Cu, 0x34u}, {0x80u, 0x70u}, {0x84u, 0x74u}, {0x88u, 0x78u}, {0x8Cu, 0x7Cu}, {0x90u, 0x80u},
        {0x94u, 0x84u}, {0x98u, 0x88u}, {0x9Cu, 0x8Cu}, {0xA0u, 0x60u}, {0xA4u, 0x64u}, {0xA8u, 0x68u},
        {0xACu, 0x6Cu}, {0xB0u, 0xA8u}, {0xB4u, 0xACu}, {0xB8u, 0xA0u}, {0xBCu, 0xA4u}, {0xC0u, 0xB0u},
        {0xC4u, 0xB4u}, {0xC8u, 0x98u}, {0xCCu, 0x9Cu}, {0xD0u, 0x90u}, {0xD4u, 0x94u}, {0xD8u, 0x18u},
        {0xDCu, 0x1Cu}, {0xE0u, 0x20u}, {0xE4u, 0x24u},
    };
    const u32 object = argument(ctx, 0);
    const u32 id_low = argument(ctx, 2);
    const u32 id_high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x150u);
    const u32 first_record = frame.at(0u);
    const u32 second_record = frame.at(0x18u);
    put(rt, frame.at(0xF0u), id_low);
    put(rt, frame.at(0xF4u), id_high);

    const u32 holder = call(rt, ctx, 0x089363FCu, {object, argument(ctx, 1), id_low, id_high});
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 second_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {second_holder, 0u, id_low, id_high, first_record});
    if (word(rt, first_record + 8u) == 0xFFFFFFFFu && word(rt, first_record + 0xCu) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 third_holder = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu,
             {third_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 fourth_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u,
         {fourth_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu), second_record});
    call(rt, ctx, 0x089322CCu, {object});

    // The original stages these pairs of the second record in its frame, where the later calls still see them.
    static constexpr u32 kStaged[] = {0x38u, 0x30u, 0x70u, 0x78u, 0x80u};
    u32 staged = 0xF8u;
    for (const u32 field : kStaged) {
        put(rt, frame.at(staged), word(rt, second_record + field));
        put(rt, frame.at(staged + 4u), word(rt, second_record + field + 4u));
        staged += 8u;
    }
    put(rt, object, word(rt, first_record));
    put(rt, object + 4u, word(rt, first_record + 4u));
    put(rt, object + 0x18u, word(rt, second_record));
    put(rt, object + 8u, id_low);
    put(rt, object + 0xCu, id_high);
    for (const auto &field : kFields) put(rt, object + field[0], word(rt, second_record + field[1]));
    put(rt, object + 0xE8u, 0xFFFFFFFFu);
    put(rt, object + 0xECu, 0xFFFFFFFFu);

    for (u32 offset = 0x18u; offset <= 0x60u; offset += 8u) {
        if (word(rt, object + offset) == 0xFFFFFFFFu && word(rt, object + offset + 4u) == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
    }
    call(rt, ctx, 0x08934238u, {object});
    const u32 extra_low = word(rt, first_record + 0x10u);
    const u32 extra_high = word(rt, first_record + 0x14u);
    put8(rt, object + 0x10u, 0u);
    if (extra_low != 0xFFFFFFFFu || extra_high != 0xFFFFFFFFu) {
        call(rt, ctx, 0x089354CCu, {object, 0u, extra_low, extra_high});
    }
    give(ctx, call(rt, ctx, 0x0892ED70u, {object}) != 0u ? 1u : 0u);
}

// Writes the text a2 into entry a1 of the table at owner (a0): the entry's word +0x10 (or -1 when out of range) is tried
// under the owner's lock (0x08B344E0) with 0x0893A61C; a zero answer copies the text and commits with 0x0893A4AC.
// Returns the table's writer handle at +0xC, or 0 when the index is past the count.
void func_08938984(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, owner + 4u);
    const u32 count = word(rt, table + 8u);
    if (index >= count) {
        give_pair(ctx, 0u, table);
        return;
    }
    const u32 writer = word(rt, table + 0xCu);
    u32 record = 0xFFFFFFFFu;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(count)) record = word(rt, table + index * 8u + 0x10u);
    const u32 lock = owner + 0x3Cu;
    const u32 slot = owner + 0x28u;
    call(rt, ctx, 0x08B344E0u, {lock});
    if (call(rt, ctx, 0x0893A61Cu, {slot, record, index, text}) == 0u) {
        const u32 table_now = word(rt, owner + 4u);
        const u32 entry = table_now + index * 8u;
        const u32 target = word(rt, owner + 0x24u) + word(rt, entry + 0x14u);
        if ((u16_at(rt, table_now + 4u) & 1u) != 0u) {
            call(rt, ctx, 0x08938940u, {owner, target, text});
        } else {
            call(rt, ctx, 0x08B79A88u, {text, target, writer});
        }
        call(rt, ctx, 0x0893A4ACu, {slot, record, index, text});
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    give(ctx, writer);
}

// Picks a scale (*a2) and a value (*a3) from the curve at 0x08CF2990, using the input number key/2 (a1) of this and the distance at
// +0x34 of the entry 0x08955300(this) gives. An entry with mode byte 0 gets scale 0 and the flat value.
void func_0893B160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 curve = 0x08CF2990u;
    const u32 self = argument(ctx, 0);
    const s32 key = signed_of(argument(ctx, 1));
    const u32 out_scale = argument(ctx, 2);
    const u32 out_value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 inputs = word(rt, self + 0xCu);
    const u32 entry = call(rt, ctx, 0x08955300u, {self, argument(ctx, 1)});
    if (u8_at(rt, entry + 0x10Cu) == 0u) {
        put(rt, out_value, word(rt, 0x08CF29D8u));
        put(rt, out_scale, 0u);
        give(ctx, 0x08CF0000u);
        return;
    }
    const float input = float_at(rt, inputs + static_cast<u32>(key >> 1) * 4u + 0x328u);
    const float low_edge = float_of(0x3E0A3D71u);
    float axis;
    if (input < low_edge) {
        axis = float_at(rt, curve + 0x34u);
    } else if (float_of(0x3EB5C290u) < input) {
        axis = float_at(rt, curve + 0x38u);
    } else {
        const float low = float_at(rt, curve + 0x34u);
        const float high = float_at(rt, curve + 0x38u);
        axis = add_r157(low, div_r157(mul_r157(sub_r157(input, low_edge), sub_r157(high, low)), float_of(0x3E6147AFu)));
    }
    float distance = float_at(rt, entry + 0x34u);
    if (distance < 0.0f) distance = -distance;
    const float normalized = distance / 100.0f;
    const float gain = float_at(rt, curve + 0x3Cu);
    const float near = float_at(rt, curve + 0x40u);
    float scale = mul_r157(axis, mul_r157(mul_r157(normalized, normalized), gain));
    float value;
    if (distance < near) {
        value = float_at(rt, curve + 0x48u);
    } else {
        const float far = float_at(rt, curve + 0x44u);
        if (far < distance) {
            value = float_at(rt, curve + 0x4Cu);
        } else {
            const float start = float_at(rt, curve + 0x48u);
            const float end = float_at(rt, curve + 0x4Cu);
            value = add_r157(start, div_r157(mul_r157(sub_r157(distance, near), sub_r157(end, start)), sub_r157(far, near)));
        }
    }
    const float cap = float_at(rt, curve + 0x50u);
    if (cap < scale) scale = cap;
    put_float(rt, out_value, value);
    put_float(rt, out_scale, scale);
    give(ctx, curve);
}

// Sets up the state (self+8) from the parameter table (self+0xC) at a scale (f12) capped by the table's float +0x1360:
// scaled vectors, a clamped rate and its angle, the four records of 0x08955300 and two more scaled floats.
void func_08940610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float requested = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 table = word(rt, self + 0xCu);
    float scale = float_at(rt, table + 0x1360u);
    const u32 state = word(rt, self + 8u);
    if (!(scale < requested)) scale = requested;
    put(rt, state + 0x6F8u, 0u);
    put(rt, state + 0x6F0u, 0u);
    put(rt, state + 0x6F4u, 0u);
    put(rt, state + 0x6E4u, 0u);
    put(rt, state + 0x6E8u, 0u);
    put(rt, state + 0x6ECu, 0u);
    for (u32 axis = 0u; axis < 3u; ++axis) {
        put_float(rt, state + 0x6CCu + axis * 4u, mul_r157(scale, float_at(rt, state + 0x1Cu + axis * 4u)));
    }
    put(rt, state + 0x6D8u, word(rt, state + 0x704u));
    const u32 group = table + 0x270u;
    put_float(rt, state + 0x6DCu, scale);
    call(rt, ctx, 0x0894020Cu, {self}, {scale});
    const u32 handle = call(rt, ctx, 0x0895DD80u, {self, 0u}, {scale});
    call(rt, ctx, 0x0895DCACu, {self, handle});

    const u32 kind = u8_at(rt, state + 0x5F8u);
    const float ratio = float_at(rt, table + 0x2F0u + kind * 4u);
    put_float(rt, state + 0x5F0u, 1.0f);
    put_float(rt, state + 0x590u, mul_r157(scale, ratio));
    call(rt, ctx, 0x0895BBD8u, {group, state + 0x590u, state + 0x5F0u});

    // Keep the rate between the table's two limits (rpm, turned into radians per second).
    const float per_rpm = float_of(0x3DD67750u);
    const u32 lower_rpm = u16_at(rt, table + 0x23Eu);
    float rate = float_at(rt, state + 0x590u);
    const float lower = static_cast<float>(signed_of(lower_rpm)) * per_rpm;
    if (rate < lower) {
        rate = lower;
        put_float(rt, state + 0x590u, lower);
    } else {
        const float upper = static_cast<float>(signed_of(u16_at(rt, table + 0x23Cu))) * per_rpm;
        if (upper < rate) {
            rate = upper;
            put_float(rt, state + 0x590u, upper);
        }
    }
    put8(rt, state + 0x57Au, 0u);
    const u32 rpm = static_cast<u32>(gt::trunc_word(mul_r157(rate, 60.0f) / float_of(0x40C90FDBu)));
    put16(rt, state + 0x58Eu, rpm);
    if (!(float_at(rt, table + 0x26Cu) == 0.0f)) {
        put16(rt, state + 0x588u, rpm);
        if (0.0f < float_at(rt, table + 0x258u)) put16(rt, state + 0x58Au, rpm);
        const u32 current = static_cast<u32>(s16_at(rt, state + 0x58Eu));
        const float curve = call_float(rt, ctx, 0x0894C240u, {table + 0x170u, current, current, frame.at(0u)});
        const u32 current_half = u16_at(rt, state + 0x58Eu);
        put_float(rt, state + 0x5A4u, curve);
        put_float(rt, state + 0x584u, 1.0f);
        put16(rt, state + 0x58Cu, current_half);
        put_float(rt, state + 0x5A0u, 0.0f);
        put_float(rt, state + 0x59Cu, 1.0f);
        put8(rt, state + 0x57Bu, 0u);
    }
    put8(rt, state + 0x5F9u, 1u);
    put_float(rt, state + 0x5ECu, 1.0f);
    put8(rt, state + 0x732u, 0xFFFFFFFFu);
    put_float(rt, state + 0x6C4u, scale);
    put(rt, state + 0x6C8u, 0u);
    put8(rt, state + 0x733u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, index});
        put_float(rt, record + 0x30u, scale);
        put_float(rt, record + 0x34u, scale);
    }
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 overridden = u8_at(rt, group + 4u);
        float value = float_at(rt, group + 0xB0u + index * 4u);
        if (overridden != 0u) value = float_at(rt, group + u8_at(rt, group + 2u) * 4u + 0xB0u);
        put_float(rt, state + 0x5FCu + index * 4u, mul_r157(scale, value));
    }
    const u32 layout = u8_at(rt, table + 0x52u);
    give(ctx, 8u);
    if (layout == 8u) call(rt, ctx, 0x08954AECu, {self});
    call(rt, ctx, 0x08957B30u, {self});
    call(rt, ctx, 0x0895F41Cu, {self});
}

} // namespace st_08935640
} // namespace gt::game

GT_DECOMP(0x08935640u, gt::game::st_08935640::func_08935640, gt::ReturnKind::Word);
GT_DECOMP(0x08938984u, gt::game::st_08935640::func_08938984, gt::ReturnKind::Word);
GT_DECOMP(0x0893B160u, gt::game::st_08935640::func_0893B160, gt::ReturnKind::Word);
GT_DECOMP(0x08940610u, gt::game::st_08935640::func_08940610, gt::ReturnKind::Word);
