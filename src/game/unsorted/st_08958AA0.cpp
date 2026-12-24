// Structured rewrites of functions from 08958AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08958AA0 {

using namespace gt::game::structured;

// Returns 1.0, or the float at +0x778 of the object held at +8 of the argument when 0x08958904 answers non-zero for it.
void func_08958AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    float value = 1.0f;
    if (call(rt, ctx, 0x08958904u, {object}) != 0u) value = float_at(rt, word(rt, object + 8u) + 0x778u);
    give_float(ctx, value);
}

// For each of the object's (+8) elements with data whose kind byte is 4: asks the handler at +0x1C (virtual +0xC) to fill a
// buffer, passes it to 0x08959C9C when it does, and runs 0x0895A2F8 on the entry.
void func_08958F20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const s32 count = s32_at(rt, object + 8u);
    for (s32 index = 0; index < count; ++index) {
        const u32 element = call(rt, ctx, 0x0894CF40u, {object, static_cast<u32>(index)});
        if (word(rt, element + 8u) == 0u) continue;
        const u32 entry = call(rt, ctx, 0x0894CFF8u, {object, static_cast<u32>(index)});
        const u32 data = word(rt, entry + 8u);
        give(ctx, data);
        if (s8_at(rt, data + 3u) != 4) continue;
        const u32 handler = word(rt, object + 0x1Cu);
        if (handler != 0u &&
            call_virtual(rt, ctx, handler, 0xCu, {handler, static_cast<u32>(index), frame.at(0u)}) != 0u) {
            const u32 value = call(rt, ctx, 0x08958D40u, {object});
            call(rt, ctx, 0x08959C9Cu, {entry, frame.at(0u), value});
        }
        const u32 value = call(rt, ctx, 0x08958D40u, {object});
        call(rt, ctx, 0x0895A2F8u, {entry, value});
    }
}

// For each of the object's (+8) elements with data whose kind byte is not 4: builds a buffer from the entry with 0x0895A0D8
// and hands it to the handler at +0x1C (virtual +8) with the element's index.
void func_089590A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const s32 count = s32_at(rt, object + 8u);
    for (s32 index = 0; index < count; ++index) {
        const u32 element = call(rt, ctx, 0x0894CF40u, {object, static_cast<u32>(index)});
        if (word(rt, element + 8u) == 0u) continue;
        const u32 entry = call(rt, ctx, 0x0894CFF8u, {object, static_cast<u32>(index)});
        const s32 kind = s8_at(rt, word(rt, entry + 8u) + 3u);
        give(ctx, static_cast<u32>(kind));
        if (kind == 4) continue;
        call(rt, ctx, 0x08959B58u, {entry});
        const u32 value = call(rt, ctx, 0x08958D40u, {object});
        call(rt, ctx, 0x0895A0D8u, {entry, frame.at(0u), value});
        const u32 handler = word(rt, object + 0x1Cu);
        give(ctx, handler);
        if (handler != 0u) {
            const u32 table = word(rt, handler);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 8u), {handler, static_cast<u32>(index), frame.at(0u)});
        }
    }
}

// Averages of the totals at +0xAC..+0xC8 of the block from 0x08959180, over three times its count (+0xA4), into the six
// pointers a2, a3, t0-t3; the last pair covers one sample less and is zero below 2. Returns whether the count is non-zero.
void func_089591A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_out = argument(ctx, 2);
    const u32 second_out = argument(ctx, 3);
    const u32 third_out = argument(ctx, 4);
    const u32 fourth_out = argument(ctx, 5);
    const u32 fifth_out = argument(ctx, 6);
    const u32 sixth_out = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08959180u, {argument(ctx, 0)});
    const u32 count = word(rt, block + 0xA4u);
    const u32 samples = count * 3u;
    u32 found = 0u;
    if (count != 0u) {
        found = 1u;
        put(rt, first_out, word(rt, block + 0xACu) / samples);
        put(rt, second_out, static_cast<u32>(s32_at(rt, block + 0xB0u) / 3));
        put(rt, third_out, word(rt, block + 0xB8u) / samples);
        put(rt, fourth_out, static_cast<u32>(s32_at(rt, block + 0xBCu) / 3));
        if (signed_of(count) < 2) {
            put(rt, fifth_out, 0u);
            put(rt, sixth_out, 0u);
        } else {
            put(rt, fifth_out, word(rt, block + 0xC4u) / (samples - 3u));
            put(rt, sixth_out, static_cast<u32>(s32_at(rt, block + 0xC8u) / 3));
        }
    }
    give(ctx, found);
}

// When the word at +0x9C of the block from 0x08959180 is still -1, sets it to what 0x08958D40 returns for the object.
void func_0895936C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08959180u, {object});
    const u32 current = word(rt, block + 0x9Cu);
    give(ctx, 0xFFFFFFFFu);
    if (current == 0xFFFFFFFFu) put(rt, block + 0x9Cu, call(rt, ctx, 0x08958D40u, {object}));
}

// Adjusts the value in f12 for the car data at +8 of the object: when the gap (+0x18 - +0x48) exceeds the limit and the
// weighted sum is positive, subtracts a share of it (five times as much if the settings byte +0x77 is set).
void func_089599F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    float total = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 state = word(rt, object + 8u);
    const u32 limits = word(rt, object + 0xCu);
    const float gap = float_at(rt, state + 0x18u) - float_at(rt, state + 0x48u);
    if (float_at(rt, limits + 0x5Cu) < gap) {
        const float weight = float_at(rt, state + 0x6Cu);
        const float sum = psp_mul(float_at(rt, state + 0x6CCu), float_at(rt, state + 0x64u)) +
                          psp_mul(float_at(rt, state + 0x6D0u), float_at(rt, state + 0x68u)) +
                          psp_mul(float_at(rt, state + 0x6D4u), weight);
        if (0.0f < sum) {
            float scaled = psp_mul(weight, sum);
            const u32 settings = call(rt, ctx, 0x08959180u, {word(rt, object), u8_at(rt, state)});
            const u32 boosted = u8_at(rt, settings + 0x77u);
            const float rate = float_at(rt, 0x08CF3540u);
            if (boosted != 0u) scaled = psp_mul(scaled, 5.0f);
            total = total + psp_mul(psp_mul(scaled, rate), float_of(0xBC88AB7Cu));
        }
    }
    give_float(ctx, total);
}

// Sets the coefficient at +0xA8 of each of the object's four elements (from 0x08955300): 1 - load * factor, or a table
// entry below 1 when the element's flag +0xED is set. Returns 1 if any coefficient was reduced that way.
void func_0895EB5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object) + 0xE4u;
    u32 found = 0u;
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const u32 element = call(rt, ctx, 0x08955300u, {object, slot});
        float coefficient = 1.0f;
        if (u8_at(rt, element + 0xEDu) != 0u) {
            const float entry = float_at(rt, table + u8_at(rt, element + 0xE9u) * 4u + 0x74u);
            if (entry < 1.0f) {
                coefficient = entry;
                found = 1u;
            }
        } else {
            const float product = psp_mul(float_at(rt, element + 0xA4u), float_at(rt, table + 0x138u));
            if (0.0f < product) {
                coefficient = 1.0f - product;
                found = 1u;
            }
        }
        put_float(rt, element + 0xA8u, coefficient);
    }
    give(ctx, found);
}

// Fills the parameter block a0 with floats and bytes converted from the raw tables at 0x08CDE508; a1 is a selector (-1
// acts as 0), and with selector 3 row 5 of the 24-row tables is replaced by row 15.
void func_0895FA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 params = argument(ctx, 0);
    const u32 selector = argument(ctx, 1) == 0xFFFFFFFFu ? 0u : argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08CDE508u;
    const float five_thousandths = float_of(0x3BA3D70Au);

    const u32 gears = u8_at(rt, table + 0x23u);
    for (u32 i = 0u; i < gears; ++i) {
        const u32 source = table + 0x2Cu + i;
        put_float(rt, params + 0xCu + i * 4u, static_cast<float>(u8_at(rt, source - 8u) * 2u) * float_of(0x3E8E38E4u));
        put_float(rt, params + 0x2Cu + i * 4u, static_cast<float>(u8_at(rt, source)) * float_of(0x3A83126Fu));
    }
    call(rt, ctx, 0x08946734u, {params, gears, params + 0xCu, params + 0x2Cu, 0u, 0u});

    float factor = 1.0f;
    const u32 bonus = u8_at(rt, table + 0x34u);
    if (bonus != 0u) factor = static_cast<float>(bonus) / 100.0f + 1.0f;
    put_float(rt, params + 0x4Cu, factor);

    for (u32 i = 0u; i < 2u; ++i) {
        const u32 source = table + 0xCu + i;
        put_float(rt, params + 0x50u + i * 4u, static_cast<float>(u8_at(rt, source)) * five_thousandths);
        put_float(rt, params + 0x58u + i * 4u, static_cast<float>(u8_at(rt, source + 6u)) * five_thousandths);
        put_float(rt, params + 0x60u + i * 4u, static_cast<float>(u8_at(rt, source + 0xCu)) * five_thousandths);
    }
    put_float(rt, params + 0x68u, static_cast<float>(u8_at(rt, table + 0x11u)) * five_thousandths);
    put_float(rt, params + 0x6Cu, static_cast<float>(u8_at(rt, table + 0x17u)) * five_thousandths);
    put_float(rt, params + 0x70u, static_cast<float>(u8_at(rt, table + 0x1Du)) * five_thousandths);

    const u32 tenths = u8_at(rt, table + 0x1Eu);
    put_float(rt, params + 0x134u, tenths != 0u ? static_cast<float>(tenths) / 10.0f : 1.0f);
    const u32 percent = u8_at(rt, table + 0x1Fu);
    put_float(rt, params + 0x138u,
              percent != 0u ? static_cast<float>(100 - signed_of(percent)) / 100.0f : 0.0f);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 divisor = u8_at(rt, table + 0x20u + i);
        put_float(rt, params + 0x13Cu + i * 4u, divisor != 0u ? 1.0f / static_cast<float>(divisor * 10u) : 0.0f);
    }
    const u32 hundredths = u8_at(rt, table + 0x22u);
    put_float(rt, params + 0x144u, hundredths != 0u ? static_cast<float>(hundredths) / 100.0f : 1.0f);

    u32 last = 0u;
    for (u32 i = 0u; i < 24u; ++i) {
        const u32 row = selector == 3u && i == 5u ? 15u : i;
        const u32 pair = table + 0x50u + i;
        const u32 scale = u8_at(rt, pair - 0x18u);
        put_float(rt, params + 0x74u + i * 4u, scale != 0u ? static_cast<float>(scale) / 100.0f : 1.0f);
        const u32 divisor = u8_at(rt, pair);
        put_float(rt, params + 0xD4u + i * 4u, divisor != 0u ? 1.0f / static_cast<float>(divisor * 10u) : 0.0f);
        put_float(rt, params + 0x148u + i * 4u,
                  static_cast<float>(s16_at(rt, table + row * 2u + 0x80u)) * float_of(0x3C23D70Au));
        put_float(rt, params + 0x1A8u + i * 4u,
                  static_cast<float>(u8_at(rt, table + row + 0x68u)) * float_of(0x3A83126Fu));
        put_float(rt, params + 0x208u + i * 4u,
                  float_of(0x40C90FDBu) /
                      (static_cast<float>(u8_at(rt, table + row + 0xB0u)) * float_of(0x3DCCCCCDu)));
        last = u8_at(rt, table + row + 0xC8u);
        put8(rt, params + 0x268u + i, last);
        put8(rt, params + 0x280u + i, u8_at(rt, table + row + 0xE0u));
    }
    give(ctx, last);
}

// True when 0x08961474 answers non-zero for the object or its byte at +0x48 is set.
void func_089614A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x08961474u, {object});
    const u32 flag = u8_at(rt, object + 0x48u);
    give(ctx, (answer | flag) != 0u ? 1u : 0u);
}

} // namespace st_08958AA0
} // namespace gt::game

GT_DECOMP(0x08958AA0u, gt::game::st_08958AA0::func_08958AA0, gt::ReturnKind::Float);
GT_DECOMP(0x08958F20u, gt::game::st_08958AA0::func_08958F20, gt::ReturnKind::Word);
GT_DECOMP(0x089590A4u, gt::game::st_08958AA0::func_089590A4, gt::ReturnKind::Word);
GT_DECOMP(0x089591A0u, gt::game::st_08958AA0::func_089591A0, gt::ReturnKind::Word);
GT_DECOMP(0x0895936Cu, gt::game::st_08958AA0::func_0895936C, gt::ReturnKind::Word);
GT_DECOMP(0x089599F0u, gt::game::st_08958AA0::func_089599F0, gt::ReturnKind::Float);
GT_DECOMP(0x0895EB5Cu, gt::game::st_08958AA0::func_0895EB5C, gt::ReturnKind::Word);
GT_DECOMP(0x0895FA54u, gt::game::st_08958AA0::func_0895FA54, gt::ReturnKind::Word);
GT_DECOMP(0x089614A8u, gt::game::st_08958AA0::func_089614A8, gt::ReturnKind::Word);
