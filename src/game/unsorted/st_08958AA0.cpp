// Structured rewrites of functions from 08958AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns 1.0, or the float at +0x778 of the object held at +8 of the argument when 0x08958904 answers non-zero for it.
GT_FUNCTION(0x08958AA0u, get_feedback_scale, Float, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x10u);
    float value = 1.0f;
    if (is_feedback_flag_set(game, object) != 0u) value = object->state->f778.f0;
    return value;
}

// For each of the object's (+8) elements with data whose kind byte is 4: asks the handler at +0x1C (virtual +0xC) to fill a
// buffer, passes it to 0x08959C9C when it does, and runs 0x0895A2F8 on the entry.
GT_FUNCTION(0x08958F20u, update_recorded_pose_entries, Void, (Game &game, Ptr<World> object)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08959C9C_1, local_0, 0u);
    const s32 count = signed_of(object->car_slot_count);
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_08BDFFB0> element = func_0894CF40(game, object, static_cast<u32>(index));
        if (element->present == 0u) continue;
        const Ptr<Car> entry = get_entry_member_2010(game, object, static_cast<u32>(index));
        const Ptr<CarState> data = entry->state;
        if (data->balance_mode != 4) continue;
        const Ptr<Object_088A11F8> handler = object->handler;
        if (handler != 0u &&
            call_virtual(game, handler, 0xCu, {handler, static_cast<u32>(index), address_of(local_0)}).v0 != 0u) {
            const u32 value = func_08958D40(game, object);
            record_entry_event(game, entry, &local_0, value);
        }
        const u32 value = func_08958D40(game, object);
        follow_recorded_pose_samples(game, entry, value);
    }
}

// For each of the object's (+8) elements with data whose kind byte is not 4: builds a buffer from the entry with 0x0895A0D8
// and hands it to the handler at +0x1C (virtual +8) with the element's index.
GT_FUNCTION(0x089590A4u, send_all_state_records, Void, (Game &game, Ptr<World> object)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_0895A0D8_1, local_0, 0u);
    const s32 count = signed_of(object->car_slot_count);
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_08BDFFB0> element = func_0894CF40(game, object, static_cast<u32>(index));
        if (element->present == 0u) continue;
        const Ptr<Car> entry = get_entry_member_2010(game, object, static_cast<u32>(index));
        const s32 kind = entry->state->balance_mode;
        if (kind == 4) continue;
        step_entry_damped_values(game, entry);
        const u32 value = func_08958D40(game, object);
        pack_car_state_record(game, entry, &local_0, value);
        const Ptr<Object_088A11F8> handler = object->handler;
        if (handler != 0u) {
            const Ptr<Object_089590A4_table> table = handler->method_table;
            low_word_before(game, table);
            call_address(game, table->callback, {handler, static_cast<u32>(index), address_of(local_0)});
        }
    }
}

// Averages of the totals at +0xAC..+0xC8 of the block from 0x08959180, over three times its count (+0xA4), into the six
// pointers a2, a3, t0-t3; the last pair covers one sample less and is zero below 2. Returns whether the count is non-zero.
GT_FUNCTION(0x089591A0u, get_entry_averages, Word,
            (Game &game, Ptr<World> self, u32 index, Ptr<u32> first_out, Ptr<u32> second_out, Ptr<u32> third_out, Ptr<u32> fourth_out, Ptr<u32> fifth_out, Ptr<u32> sixth_out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089593B8> block = get_indexed_entry_block(game, self, index);
    const u32 count = block->count;
    const u32 samples = count * 3u;
    u32 found = 0u;
    if (count != 0u) {
        found = 1u;
        *first_out = block->total_left / samples;
        *second_out = static_cast<u32>(signed_of(block->max_left) / 3);
        *third_out = block->total_moved / samples;
        *fourth_out = static_cast<u32>(signed_of(block->max_moved) / 3);
        if (signed_of(count) < 2) {
            *fifth_out = 0u;
            *sixth_out = 0u;
        } else {
            *fifth_out = block->total_earlier / (samples - 3u);
            *sixth_out = static_cast<u32>(signed_of(block->max_earlier) / 3);
        }
    }
    return found;
}

// When the word at +0x9C of the block from 0x08959180 is still -1, sets it to what 0x08958D40 returns for the object.
GT_FUNCTION(0x0895936Cu, set_entry_value_if_unset, Void, (Game &game, Ptr<World> object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0895936C_block> block = get_indexed_entry_block(game, object, index);
    const u32 current = block->entry_value;
    if (current == 0xFFFFFFFFu) block->entry_value = func_08958D40(game, object);
}

// Adjusts the value in f12 for the car data at +8 of the object: when the gap (+0x18 - +0x48) exceeds the limit and the
// weighted sum is positive, subtracts a share of it (five times as much if the settings byte +0x77 is set).
GT_FUNCTION(0x089599F0u, reduce_by_velocity_projection, Float, (Game &game, Ptr<Car> object, float total)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> state = object->state;
    const Ptr<CarRecord> limits = object->record;
    const float gap = state->position[2u] - state->ground_height;
    if (limits->roll_height < gap) {
        const float weight = state->ground_normal.f0[2u];
        const float sum = psp_mul(state->velocity.velocity[0u], state->ground_normal.f0[0u]) +
                          psp_mul(state->velocity.velocity[1u], state->ground_normal.f0[1u]) +
                          psp_mul(state->velocity.velocity[2u], weight);
        if (0.0f < sum) {
            float scaled = psp_mul(weight, sum);
            const Ptr<Object_089599F0_settings> settings = get_indexed_entry_block(game, object->world, state->slot_state[0u]);
            const u32 boosted = settings->boost_value;
            const float rate = g_velocity_projection_rate;
            if (boosted != 0u) scaled = psp_mul(scaled, 5.0f);
            total = total + psp_mul(psp_mul(scaled, rate), float_of(0xBC88AB7Cu));
        }
    }
    return total;
}

// Sets the coefficient at +0xA8 of each of the object's four elements (from 0x08955300): 1 - load * factor, or a table
// entry below 1 when the element's flag +0xED is set. Returns 1 if any coefficient was reduced that way.
GT_FUNCTION(0x0895EB5Cu, update_surface_coefficients, Word, (Game &game, Ptr<Car> object)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0893D188_surfaces> table = object->world + 0xE4u;
    u32 found = 0u;
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const Ptr<Object_0895EB5C_element> element = get_indexed_state_member(game, object, slot);
        float coefficient = 1.0f;
        if (element->fED != 0u) {
            const float entry = table->surface_coefficients[element->surface_index];
            if (entry < 1.0f) {
                coefficient = entry;
                found = 1u;
            }
        } else {
            const float product = psp_mul(element->fA4, table->surface_multiplier);
            if (0.0f < product) {
                coefficient = 1.0f - product;
                found = 1u;
            }
        }
        element->coefficient = coefficient;
    }
    return found;
}

// Fills the parameter block a0 with floats and bytes converted from the raw tables at 0x08CDE508; selector_argument is a selector (-1
// acts as 0), and with selector 3 row 5 of the 24-row tables is replaced by row 15.
GT_FUNCTION(0x0895FA54u, convert_raw_parameter_tables, Void, (Game &game, Ptr<Object_0895FA54> params, u32 selector_argument)) {
    const u32 selector = selector_argument == 0xFFFFFFFFu ? 0u : selector_argument;
    GT_FRAME(0x10u);
    const Ptr<Object_0895FA54_table> table = pointer_cast<Object_0895FA54_table>(&g_settings_table);
    const float five_thousandths = float_of(0x3BA3D70Au);

    const u32 gears = table->gear_count;
    for (u32 i = 0u; i < gears; ++i) {
        const Ptr<u8> source = table + 0x2Cu + i;
        params->fC[i] = static_cast<float>(u8_at(game, source - 8u) * 2u) * float_of(0x3E8E38E4u);
        params->f2C[i] = static_cast<float>(*source) * float_of(0x3A83126Fu);
    }
    check_three_conditions_and_clear(game, address_of(params->f0), gears, address_of(params->fC[0u]), address_of(params->f2C[0u]));

    float factor = 1.0f;
    const u32 bonus = table->bonus;
    if (bonus != 0u) factor = static_cast<float>(bonus) / 100.0f + 1.0f;
    params->factor = factor;

    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<Object_0895FA54_source_v2> source = table + 0xCu + i;
        params->f50[i] = static_cast<float>(source->f0) * five_thousandths;
        params->f58[i] = static_cast<float>(source->f6) * five_thousandths;
        params->f60[i] = static_cast<float>(source->fC) * five_thousandths;
    }
    params->f68 = static_cast<float>(table->f11) * five_thousandths;
    params->f6C = static_cast<float>(table->f17) * five_thousandths;
    params->f70 = static_cast<float>(table->f1D) * five_thousandths;

    const u32 tenths = table->f1E;
    params->tenths_factor = tenths != 0u ? static_cast<float>(tenths) / 10.0f : 1.0f;
    const u32 percent = table->percent;
    params->percent_factor = percent != 0u ? static_cast<float>(100 - signed_of(percent)) / 100.0f : 0.0f;
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 divisor = table->divisors[i];
        params->f13C[i] = divisor != 0u ? 1.0f / static_cast<float>(divisor * 10u) : 0.0f;
    }
    const u32 hundredths = table->hundredths;
    params->f144 = hundredths != 0u ? static_cast<float>(hundredths) / 100.0f : 1.0f;

    for (u32 i = 0u; i < 24u; ++i) {
        const u32 row = selector == 3u && i == 5u ? 15u : i;
        const Ptr<u8> pair = table + 0x50u + i;
        const u32 scale = u8_at(game, pair - 0x18u);
        params->scale_factors[i] = scale != 0u ? static_cast<float>(scale) / 100.0f : 1.0f;
        const u32 divisor = *pair;
        params->inverse_divisors[i] = divisor != 0u ? 1.0f / static_cast<float>(divisor * 10u) : 0.0f;
        params->f148[i] = static_cast<float>(table->f80[row]) * float_of(0x3C23D70Au);
        params->f1A8[i] = static_cast<float>(table->f68[row]) * float_of(0x3A83126Fu);
        params->f208[i] = float_of(0x40C90FDBu) /
                      (static_cast<float>(table->fB0[row]) * float_of(0x3DCCCCCDu));
        const u32 last = table->fC8[row];
        params->f268[i] = last;
        params->f280[i] = table->fE0[row];
    }
}

// True when 0x08961474 answers non-zero for the object or its byte at +0x48 is set.
GT_FUNCTION(0x089614A8u, Class_08CC6850_is_answer_or_flag_set, Word, (Game &game, Ptr<Object_0896147C> object)) {
    GT_FRAME(0x10u);
    const u32 answer = func_08961474(game, pointer_cast<Object_08961468>(object));
    const u32 flag = object->f48;
    return (answer | flag) != 0u ? 1u : 0u;
}

} // namespace gt::game
