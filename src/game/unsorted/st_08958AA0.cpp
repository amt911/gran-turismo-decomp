// Structured rewrites of functions from 08958AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/car_physics.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns 1.0, or the float at +0x778 of the object held at +8 of the argument when 0x08958904 answers non-zero for it.
GT_FUNCTION(0x08958AA0u, func_08958AA0, Float, (Game &game, Ptr<Car> object)) {
    Frame frame(game, 0x10u);
    float value = 1.0f;
    if (func_08958904(game, object) != 0u) value = object->state->f778.f0;
    return value;
}

// For each of the object's (+8) elements with data whose kind byte is 4: asks the handler at +0x1C (virtual +0xC) to fill a
// buffer, passes it to 0x08959C9C when it does, and runs 0x0895A2F8 on the entry.
GT_FUNCTION(0x08958F20u, func_08958F20, Void, (Game &game, Ptr<World> object)) {
    Frame frame(game, 0x60u);
    const s32 count = s32_at(game, object + 8u);
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_0894CF40_result> element = func_0894CF40(game, object, static_cast<u32>(index));
        if (element->f8 == 0u) continue;
        const Ptr<Car> entry = func_0894CFF8(game, object, static_cast<u32>(index));
        const Ptr<CarState> data = entry->state;
        if (data->f3 != 4) continue;
        const Ptr<Object_08958D50_object> handler = object->f1C;
        if (handler != 0u &&
            call_virtual(game, handler, 0xCu, {handler, static_cast<u32>(index), frame.at(0u)}).v0 != 0u) {
            const u32 value = func_08958D40(game, object);
            func_08959C9C(game, entry, frame.at(0u), value);
        }
        const u32 value = func_08958D40(game, object);
        func_0895A2F8(game, entry, value);
    }
}

// For each of the object's (+8) elements with data whose kind byte is not 4: builds a buffer from the entry with 0x0895A0D8
// and hands it to the handler at +0x1C (virtual +8) with the element's index.
GT_FUNCTION(0x089590A4u, func_089590A4, Void, (Game &game, Ptr<World> object)) {
    Frame frame(game, 0x60u);
    const s32 count = s32_at(game, object + 8u);
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_0894CF40_result> element = func_0894CF40(game, object, static_cast<u32>(index));
        if (element->f8 == 0u) continue;
        const Ptr<Car> entry = func_0894CFF8(game, object, static_cast<u32>(index));
        const s32 kind = entry->state->f3;
        if (kind == 4) continue;
        func_08959B58(game, entry);
        const u32 value = func_08958D40(game, object);
        func_0895A0D8(game, entry, frame.at(0u), value);
        const Ptr<Object_08958D50_object> handler = object->f1C;
        if (handler != 0u) {
            const Ptr<Object_089590A4_table> table = handler->f0;
            low_word_before(game, table);
            call_address(game, table->f8, {handler, static_cast<u32>(index), frame.at(0u)});
        }
    }
}

// Averages of the totals at +0xAC..+0xC8 of the block from 0x08959180, over three times its count (+0xA4), into the six
// pointers a2, a3, t0-t3; the last pair covers one sample less and is zero below 2. Returns whether the count is non-zero.
GT_FUNCTION(0x089591A0u, func_089591A0, Word,
            (Game &game, Ptr<World> a0, u32 a1, Ptr<u32> first_out, Ptr<u32> second_out, Ptr<u32> third_out, Ptr<u32> fourth_out, Ptr<u32> fifth_out, Ptr<u32> sixth_out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089593B8> block = func_08959180(game, a0, a1);
    const u32 count = block->fA4;
    const u32 samples = count * 3u;
    u32 found = 0u;
    if (count != 0u) {
        found = 1u;
        *first_out = block->fAC / samples;
        *second_out = static_cast<u32>(signed_of(block->fB0) / 3);
        *third_out = block->fB8 / samples;
        *fourth_out = static_cast<u32>(signed_of(block->fBC) / 3);
        if (signed_of(count) < 2) {
            *fifth_out = 0u;
            *sixth_out = 0u;
        } else {
            *fifth_out = block->fC4 / (samples - 3u);
            *sixth_out = static_cast<u32>(signed_of(block->fC8) / 3);
        }
    }
    return found;
}

// When the word at +0x9C of the block from 0x08959180 is still -1, sets it to what 0x08958D40 returns for the object.
GT_FUNCTION(0x0895936Cu, func_0895936C, Void, (Game &game, Ptr<World> object, u32 a1)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_089593B8> block = func_08959180(game, object, a1);
    const u32 current = block->f9C;
    if (current == 0xFFFFFFFFu) block->f9C = func_08958D40(game, object);
}

// Adjusts the value in f12 for the car data at +8 of the object: when the gap (+0x18 - +0x48) exceeds the limit and the
// weighted sum is positive, subtracts a share of it (five times as much if the settings byte +0x77 is set).
GT_FUNCTION(0x089599F0u, func_089599F0, Float, (Game &game, Ptr<Car> object, float total)) {
    Frame frame(game, 0x20u);
    const Ptr<CarState> state = object->state;
    const Ptr<CarRecord> limits = object->record;
    const float gap = state->position[2u] - state->f48;
    if (limits->f5C < gap) {
        const float weight = state->f64.f0[2u];
        const float sum = psp_mul(state->velocity[0u], state->f64.f0[0u]) +
                          psp_mul(state->velocity[1u], state->f64.f0[1u]) +
                          psp_mul(state->velocity[2u], weight);
        if (0.0f < sum) {
            float scaled = psp_mul(weight, sum);
            const Ptr<Object_089593B8> settings = func_08959180(game, object->world, state->f0[0u]);
            const u32 boosted = settings->f77;
            const float rate = float_at(game, 0x08CF3540u);
            if (boosted != 0u) scaled = psp_mul(scaled, 5.0f);
            total = total + psp_mul(psp_mul(scaled, rate), float_of(0xBC88AB7Cu));
        }
    }
    return total;
}

// Sets the coefficient at +0xA8 of each of the object's four elements (from 0x08955300): 1 - load * factor, or a table
// entry below 1 when the element's flag +0xED is set. Returns 1 if any coefficient was reduced that way.
GT_FUNCTION(0x0895EB5Cu, func_0895EB5C, Word, (Game &game, Ptr<Car> object)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_0893D188_surfaces> table = object->world + 0xE4u;
    u32 found = 0u;
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const Ptr<Wheel> element = func_08955300(game, object, slot);
        float coefficient = 1.0f;
        if (element->fED != 0u) {
            const float entry = table->f74[element->fE9];
            if (entry < 1.0f) {
                coefficient = entry;
                found = 1u;
            }
        } else {
            const float product = psp_mul(element->fA4, table->f138);
            if (0.0f < product) {
                coefficient = 1.0f - product;
                found = 1u;
            }
        }
        element->fA8 = coefficient;
    }
    return found;
}

// Fills the parameter block a0 with floats and bytes converted from the raw tables at 0x08CDE508; a1 is a selector (-1
// acts as 0), and with selector 3 row 5 of the 24-row tables is replaced by row 15.
GT_FUNCTION(0x0895FA54u, func_0895FA54, Void, (Game &game, u32 params, u32 a1)) {
    const u32 selector = a1 == 0xFFFFFFFFu ? 0u : a1;
    Frame frame(game, 0x10u);
    const u32 table = 0x08CDE508u;
    const float five_thousandths = float_of(0x3BA3D70Au);

    const u32 gears = u8_at(game, table + 0x23u);
    for (u32 i = 0u; i < gears; ++i) {
        const u32 source = table + 0x2Cu + i;
        put_float(game, params + 0xCu + i * 4u, static_cast<float>(u8_at(game, source - 8u) * 2u) * float_of(0x3E8E38E4u));
        put_float(game, params + 0x2Cu + i * 4u, static_cast<float>(u8_at(game, source)) * float_of(0x3A83126Fu));
    }
    func_08946734(game, params, gears, params + 0xCu, params + 0x2Cu);

    float factor = 1.0f;
    const u32 bonus = u8_at(game, table + 0x34u);
    if (bonus != 0u) factor = static_cast<float>(bonus) / 100.0f + 1.0f;
    put_float(game, params + 0x4Cu, factor);

    for (u32 i = 0u; i < 2u; ++i) {
        const u32 source = table + 0xCu + i;
        put_float(game, params + 0x50u + i * 4u, static_cast<float>(u8_at(game, source)) * five_thousandths);
        put_float(game, params + 0x58u + i * 4u, static_cast<float>(u8_at(game, source + 6u)) * five_thousandths);
        put_float(game, params + 0x60u + i * 4u, static_cast<float>(u8_at(game, source + 0xCu)) * five_thousandths);
    }
    put_float(game, params + 0x68u, static_cast<float>(u8_at(game, table + 0x11u)) * five_thousandths);
    put_float(game, params + 0x6Cu, static_cast<float>(u8_at(game, table + 0x17u)) * five_thousandths);
    put_float(game, params + 0x70u, static_cast<float>(u8_at(game, table + 0x1Du)) * five_thousandths);

    const u32 tenths = u8_at(game, table + 0x1Eu);
    put_float(game, params + 0x134u, tenths != 0u ? static_cast<float>(tenths) / 10.0f : 1.0f);
    const u32 percent = u8_at(game, table + 0x1Fu);
    put_float(game, params + 0x138u,
              percent != 0u ? static_cast<float>(100 - signed_of(percent)) / 100.0f : 0.0f);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 divisor = u8_at(game, table + 0x20u + i);
        put_float(game, params + 0x13Cu + i * 4u, divisor != 0u ? 1.0f / static_cast<float>(divisor * 10u) : 0.0f);
    }
    const u32 hundredths = u8_at(game, table + 0x22u);
    put_float(game, params + 0x144u, hundredths != 0u ? static_cast<float>(hundredths) / 100.0f : 1.0f);

    u32 last = 0u;
    for (u32 i = 0u; i < 24u; ++i) {
        const u32 row = selector == 3u && i == 5u ? 15u : i;
        const u32 pair = table + 0x50u + i;
        const u32 scale = u8_at(game, pair - 0x18u);
        put_float(game, params + 0x74u + i * 4u, scale != 0u ? static_cast<float>(scale) / 100.0f : 1.0f);
        const u32 divisor = u8_at(game, pair);
        put_float(game, params + 0xD4u + i * 4u, divisor != 0u ? 1.0f / static_cast<float>(divisor * 10u) : 0.0f);
        put_float(game, params + 0x148u + i * 4u,
                  static_cast<float>(s16_at(game, table + row * 2u + 0x80u)) * float_of(0x3C23D70Au));
        put_float(game, params + 0x1A8u + i * 4u,
                  static_cast<float>(u8_at(game, table + row + 0x68u)) * float_of(0x3A83126Fu));
        put_float(game, params + 0x208u + i * 4u,
                  float_of(0x40C90FDBu) /
                      (static_cast<float>(u8_at(game, table + row + 0xB0u)) * float_of(0x3DCCCCCDu)));
        last = u8_at(game, table + row + 0xC8u);
        put8(game, params + 0x268u + i, last);
        put8(game, params + 0x280u + i, u8_at(game, table + row + 0xE0u));
    }
}

// True when 0x08961474 answers non-zero for the object or its byte at +0x48 is set.
GT_FUNCTION(0x089614A8u, func_089614A8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_08961474(game, object);
    const u32 flag = u8_at(game, object + 0x48u);
    return (answer | flag) != 0u ? 1u : 0u;
}

} // namespace gt::game
