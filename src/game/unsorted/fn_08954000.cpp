// Functions from 08954000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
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

// reset_surface_query_record with other constants:
GT_FUNCTION(0x08954560u, reset_record_variant, Word, (Game &game, Ptr<Object_08954560> self)) {
    self->f30 = 0xFFFFFFFFu;
    self->f34 = 0xFFFFFFFFu;
    self->f20 = std::bit_cast<u32>(1.0f);
    self->f2F = 0u;
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2A = 0u;
    for (u32 offset = 0x2Cu; offset < 0x2Fu; ++offset) put8(game, self + offset, 0u);
    return 0xFFFFFFFFu;
}

// reset_surface_query_record(this): resets the record (handles -1, scale 1.0, everything else cleared).
GT_FUNCTION(0x089545BCu, reset_surface_query_record, Void, (Game &game, Ptr<WheelContact> self)) {
    self->f30 = 0xFFFFFFFFu;
    self->f34 = 0xFFFFFFFFu;
    self->f20 = std::bit_cast<u32>(1.0f);
    self->f2F = 0u;
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2A = 0u;
    for (u32 offset = 0x2Cu; offset < 0x2Fu; ++offset) put8(game, self + offset, 0u);
}

// get_effective_kind(this) -> the byte at +0x2D; with bit 1 of +0x2F set, values 0 and 7 become 0x14,
// 1, 10, 11 and 12 become 0x15 and 9 becomes 0x16.
GT_FUNCTION(0x08954618u, get_effective_kind, Word, (Game &game, Ptr<Object_08954618> self)) {
    const u32 kind = self->kind;
    u32 result = kind;
    if ((self->flags & 2u) != 0u && kind < 13u) {
        const u32 bit = 1u << kind;
        if ((bit & 0x81u) != 0u) result = 0x14u;
        else if ((bit & 0x1C02u) != 0u) result = 0x15u;
        else if ((bit & 0x200u) != 0u) result = 0x16u;
    }
    return result;
}

// func_08954670(this) -> kind_table[this->byte_2D].
GT_FUNCTION(0x08954670u, func_08954670, Word, (Game &game, Ptr<Object_08954618> self)) {
    constexpr u32 kKindTable = table_kind_table;
    return u8_at(game, kKindTable + self->kind);
}

// func_08954688(-, i) -> kind_table2[i].
GT_FUNCTION(0x08954688u, func_08954688, Word, (Game &game, Ptr<Object_08954618>, u32 kind_index)) {
    constexpr u32 kKindTable2 = table_kind_table_2;
    return u8_at(game, kKindTable2 + kind_index);
}

// compute_wheel_offsets_z(self): for i = 0..3, e = get_indexed_state_member(self, i) gets e->+8 = +-(p->+0x30 x q->+(0x28 + 4(i/2))) (negated for
// even i), then +(p->+0x24 x q->+(0x10 + 4(i/2))) for i < 2 or minus it for i >= 2, with p = self->+8 and q = self->+0xC.
GT_FUNCTION(0x089547A0u, compute_wheel_offsets_z, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> first = self->state;
    const Ptr<CarRecord> second = self->record;
    GT_FRAME(0x20u);
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_089547A0_entry> entry = get_indexed_state_member(game, self, index);
        const u32 pair = (index >> 1) << 2;
        float value = hot::psp_mul(first->right.z, float_at(game, second + pair + 0x28u));
        if ((index & 1u) == 0u) value = -value;
        entry->f8 = value;
        const float term = hot::psp_mul(first->forward.z, float_at(game, second + pair + 0x10u));
        if (index < 2u) entry->f8 = term + entry->f8;
        else entry->f8 -= term;
          // the asm leaves v0 = q + 4(i / 2), the address of the second product
    }
}

GT_FUNCTION(0x08954870u, compute_wheel_offsets, Void, (Game &game, Ptr<Car> self)) {
    {
        GT_FRAME(0x10u);
        compute_wheel_offsets_z(game, self);
    }
    compute_wheel_offsets_xy(game, self);
}

// Converts the six 8-byte records at 0x08CDE160 into the six 0x1C-byte float records at 0x08CF334C, then the three bytes that follow them into
// floats, with the inverse of a difference (0 when it is zero), four copies of words of the records, and a small table at 0x08CF340C.
GT_FUNCTION(0x08954898u, convert_byte_records, Void, (Game &game)) {
    const Ptr<Object_08954898_in> table = &g_byte_records_table;
    const Ptr<Object_08954898_out> out = &g_speed_state_table;
    const float over_3_6 = std::bit_cast<float>(0x3E8E38E4u), milli = std::bit_cast<float>(0x3A83126Fu);
    const float radians_per_degree = std::bit_cast<float>(0x3C8EFA35u);
    for (u32 i = 0u; i != 6u; ++i) {
        const Ptr<Object_08954898_in> in = table + 8u * i;
        const Ptr<Object_08954898_o> record = address_of(out->f0[i]);
        const auto byte_at = [&](u32 k) { return static_cast<float>(static_cast<s32>(in->f0[k])); };
        const float hundredth = byte_at(5u) / 100.0f;
        const float signed_byte = static_cast<float>(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(in->f3)))));
        record->f0 = hot::psp_mul(static_cast<float>(static_cast<s32>(10u * in->f0[0u])), over_3_6);
        record->f4 = hot::psp_mul(static_cast<float>(static_cast<s32>(10u * in->f0[1u])), over_3_6);
        record->f8 = hot::psp_mul(static_cast<float>(static_cast<s32>(5u * in->f2)), milli);
        record->fC = hot::psp_mul(signed_byte, radians_per_degree);
        record->f10 = hundredth;
        record->f14 = hot::psp_mul(byte_at(6u), milli);
        record->f18 = hot::psp_mul(byte_at(7u), milli);
    }
    const auto byte_float = [&](u32 k) { return static_cast<float>(static_cast<s32>(table->f0[k])); };
    const float start = out->f0[0u].f8;
    const float span = out->f0[2u].f8 - start;
    out->angle_radians = hot::psp_mul(byte_float(0x31u), radians_per_degree);
    out->fA8 = hot::psp_mul(byte_float(0x30u), milli);
    out->fB0 = hot::psp_mul(byte_float(0x32u), milli);
    out->start_value = start;
    if (span == 0.0f) out->fB4 = 0.0f;
    else out->fB4 = 1.0f / span;
    const u32 first_word = bits(out->f0[0u].fC);
    const u32 second_word = bits(out->f0[4u].fC);
    const u32 third_word = bits(out->f0[2u].fC);
    const u32 fourth_word = bits(out->f0[3u].fC);
    out->fC8 = fourth_word;
    out->fBC = first_word;
    out->fC0 = second_word;
    out->fC4 = third_word;
    Ptr<float> point = table_converted_points;
    for (u32 i = 0u; i != 3u; ++i, ++point) {
        const float step = *point - float_at(game, point - 4u);
        const float three_steps = hot::psp_mul(step, 3.0f);
        if (step == 0.0f) point[6u] = 0.0f;
        else point[6u] = 1.0f / three_steps;
        point[3u] = static_cast<float>(static_cast<s32>(i)) / 3.0f;
    }
    out->fD8 = 1.0f;
}

// A float constant from .rodata (0x08CF33CC); v0 keeps the address's high half, as the lui leaves it.
GT_FUNCTION(0x08954AE0u, func_08954AE0, Float, (Game &game)) {
    return g_08CF33CC;
}

// The state byte +0x778 of the object *(a0 + 8) (rows of 28 bytes at 0x08CF334C, set up by init_state_from_speed) steps by its
// float +0x6C4 against the thresholds 0x08CF3384 / row +0x70 / +0x3C / 0x08CF33A4 / 0x08CF33C0 / 0x08CF33DC, some steps
// only while its +0x538 is above 0.25 or exactly 0. A change marks the four channels in +0x779; each marked channel
// (+0x77C, +0x780, +0x784, +0x788, rows +8 / +0xC / +0x14 / +0x18, rates 0x08CF33F4 / +0x3F8 / +0x3FC twice) moves
// toward the new row by rate * func_0895549C(a0) per call and drops its mark on arrival.
GT_FUNCTION(0x08954B78u, update_speed_state, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    const Ptr<CarState> object = self->state;
    const Ptr<Object_08954B78_state_at_> state_at = object + 0x778u;
    const Ptr<u8> mask_at = object + 0x779u;
    constexpr u32 kRows = &g_speed_state_table;
    const float pedal = object->brake;
    const float value = object->speed;
    const bool pressed = 0.25f < pedal;
    const bool released = pedal == 0.0f;
    const u32 old = state_at->speed_state;
    const auto set_state = [&](u32 v) { state_at->speed_state = static_cast<u8>(v); };
    switch (old) {
    case 0u: if (g_speed_state_0_threshold <= value) set_state(2u); break;
    case 2u:
        if (float_at(game, kRows + 0x70u) <= value) set_state(4u);
        else if (value < float_at(game, kRows + 0x3Cu)) set_state(0u);
        else if (pressed) set_state(3u);
        break;
    case 3u: if (value < g_speed_state_3_threshold || released) set_state(2u); break;
    case 4u:
        if (value < g_speed_state_threshold) set_state(2u);
        else if (pressed) set_state(5u);
        break;
    case 5u: if (value < g_speed_state_5_threshold || released) set_state(4u); break;
    default: break;
    }
    const u32 state = state_at->speed_state;
    if (state != old) *mask_at = 0x0Fu;
    if (*mask_at == 0u) return;
    const u32 row = (state << 5u) - (state << 2u) + kRows;
    const float dt = func_0895549C(game, self);
    static constexpr u32 kTarget[4] = {8u, 0xCu, 0x14u, 0x18u};
    static constexpr u32 kRate[4] = {0xA8u, 0xACu, 0xB0u, 0xB0u};
    for (u32 channel = 0u; channel < 4u; ++channel) {
        const u32 mask = *mask_at;
        const u32 bit = (1u << channel) & 0xFFu;
        if ((mask & bit) == 0u) continue;
        const float target = float_at(game, row + kTarget[channel]);
        const float step = hot::psp_mul(float_at(game, kRows + kRate[channel]), dt);
        const Ptr<float> slot = object + 0x77Cu + channel * 4u;
        const float current = *slot;
        bool arrived = false;
        if (current < target) {
            const float next = current + step;
            *slot = next;
            arrived = target <= next;
        } else if (target < current) {
            const float next = current - step;
            *slot = next;
            arrived = next <= target;
        } else {
            *mask_at = static_cast<u8>(bit ^ mask);
            continue;
        }
        if (arrived) {
            *slot = target;
            *mask_at = static_cast<u8>(bit ^ *mask_at);
        }
    }
}

// A value of the object at +8, offset and scaled by two globals.
GT_FUNCTION(0x08954E5Cu, get_normalized_first_value, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    const float value = object->f778.f4;
    const float origin = g_first_value_origin;
    const float scale = g_first_value_scale;
    return hot::psp_mul(value - origin, scale);
}

GT_FUNCTION(0x08954E80u, interpolate_second_value, Float, (Game &game, Ptr<Car> self)) {
    // Piecewise-linear lookup of the car's value at +0x780 in a three-segment table.
    const Ptr<CarState> car = self->state;
    const float input = car->f778.f8;
    if (g_second_value_high_bound <= input) {
        return 1.0f;
    }
    if (input <= g_second_value_low_bound) {
        return 0.0f;
    }
    u32 key = data_interpolation_key;
    u32 segment = 2u;
    while (!(float_at(game, key) <= input)) {
        key -= 4u;
        if (--segment == 0u) break;
    }
    const Ptr<Object_08954E80_row> row = (segment << 2) + &g_speed_state_table;
    const float start = row->start_value;
    const float slope = row->fD8;
    const float value = row->fCC;
    return value + hot::psp_mul(input - start, slope);
}

// compute_derived_settings(): derived values from the settings table (0x08CDE508) into 0x08CF3430: +0 = 1.0f / ((byte 0xF8 or 1.0f) * 9800.0f); +4 = 1.0f / (((byte 0xF9 or 1.0f) * 0.1f) * 100.0f); +8 = byte 0xFA *
// 0.2777778f; +0xC = byte 0xFB * 0.01f. v0 = byte 0xFB.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): byte 0xF8 equal to 0 and byte 0xF9 equal to 0 (the factor stays 1.0f: the `beqz` to 08954F60 / 08954F88); the compared tables have both non-zero.
GT_FUNCTION(0x08954F2Cu, compute_derived_settings, Void, (Game &game)) {
    constexpr Ptr<Object_08954F2C_table> table = pointer_cast<Object_08954F2C_table>(&g_settings_table);
    constexpr Ptr<Vector4> target = &g_08CF3430;
    const float one = float_of(0x3F800000u);
    float first = one, second = one;
    const u32 b_f8 = table->fF8;
    if (b_f8 != 0u) first = static_cast<float>(static_cast<s32>(b_f8));
    target->x = one / hot::psp_mul(first, float_of(0x46192000u));
    const u32 b_f9 = table->fF9;
    if (b_f9 != 0u) second = static_cast<float>(static_cast<s32>(b_f9));
    const float scaled = hot::psp_mul(hot::psp_mul(second, float_of(0x3DCCCCCDu)), float_of(0x42C80000u));
    const u32 b_fb = table->fFB;
    const u32 b_fa = table->fFA;
    target->z = hot::psp_mul(static_cast<float>(static_cast<s32>(b_fa)), float_of(0x3E8E38E4u));
    target->y = one / scaled;
    target->w = hot::psp_mul(static_cast<float>(static_cast<s32>(b_fb)), float_of(0x3C23D70Au));
}

// update_wheel_temperatures(this): each wheel's (get_indexed_state_member) temperature +0xAC moves by dt x (heating - cooling):
// heating = |slip| x the axle's grip (+0x13A0 x +0x318 of +0xC by wheel / 2) x +0x84 x 0x08CF3430 (none
// when +0x538 of +0x8 is 0), cooling = (|slip| + +0x8) x +0x4 x (temperature + +0xC) of that block; kept
// in [0, 1].
GT_FUNCTION(0x08954FF8u, update_wheel_temperatures, Void, (Game &game, Ptr<Car> self)) {
    constexpr u32 kHeat = &g_08CF3430;
    GT_FRAME(0x30u);
    const float dt = func_0895549C(game, self);
    const Ptr<CarState> car = self->state;
    const Ptr<CarRecord> setup = self->record;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_08954FF8_wheel> wheel = get_indexed_state_member(game, self, i);
        float slip = wheel->slip;
        const float grip = hot::psp_mul(setup->brake[i >> 1], setup->vehicle_state.axle_torque_factors[i >> 1]);
        const float factor = float_at(game, kHeat);
        if (slip < 0.0f) slip = -slip;
        const float temperature = wheel->temperature;
        float heating = hot::psp_mul(hot::psp_mul(slip, hot::psp_mul(grip, wheel->f84)), factor);
        if (car->brake == 0.0f) heating = 0.0f;
        const float cooling = hot::psp_mul(hot::psp_mul(slip + float_at(game, kHeat + 8u), float_at(game, kHeat + 4u)), temperature + float_at(game, kHeat + 12u));
        float next = temperature + hot::psp_mul(dt, heating - cooling);
        if (1.0f < next) next = 1.0f;
        else if (next < 0.0f) next = 0.0f;
        wheel->temperature = next;
    }
}

// get_squared_blended_temperature(this, index, t): a = (the float at (func_089551B0(this) + index * 4 + 0x98)), b = (the float at (get_indexed_state_member(this, index) + 0xAC)); the result
// is (b + (a - b) * t)^2, in f0.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08955140u, get_squared_blended_temperature, Float, (Game &game, Ptr<Car> self, u32 index, float t)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08955140_table> table = func_089551B0(game, self);
    const float a = table->temperature_values[index];
    const Ptr<Object_08955140_entry> entry = get_indexed_state_member(game, self, index);
    const float b = entry->temperature;
    const float blend = b + hot::psp_mul(a - b, t);
    return hot::psp_mul(blend, blend);
}

GT_FUNCTION(0x089551B0u, func_089551B0, Word, (Game &game, Ptr<Car> self)) {
    return self->body + static_cast<std::uint32_t>(2176);
}

// 0x089551BC: the callee answers an object; v1 = its word at +0x34, v0 = its word at +0x30.
GT_FUNCTION(0x089551BCu, get_found_word_pair, DoubleWord, (Game &game, Ptr<Car> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089551BC_found> found = func_0893C780(game, self, index);
    return pair(found->f30, found->f34);
}

// get_reordered_vector(this, vec3 *out): *out = {v.x, v.z, -v.y} of this->ptr14's vector at +0x14.
GT_FUNCTION(0x089551E0u, get_reordered_vector, Void, (Game &game, Ptr<Car> car, Ptr<Object_089551E0_1> out)) {
    const Ptr<Object_089551E0_v> v = address_of(car->telemetry->velocity);
    out->f0 = v->f0[0u];
    out->f4 = v->f8;
    out->f8 = std::bit_cast<u32>(-v->f4);
}

// has_nonzero_record_value(this) -> 0 when the float at +0x26C of the object at +0xC is 0.0, else 1 (NaN: 1).
GT_FUNCTION(0x08955208u, has_nonzero_record_value, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> object = self->record;
    const float value = object->engine.multiplier_limit;
    return value == 0.0f ? 0u : 1u;
}

GT_FUNCTION(0x08955230u, func_08955230, Word, (Game &)) {
    return data_08CDE714;
}

GT_FUNCTION(0x0895523Cu, func_0895523C, Float, (Game &game, Ptr<Car> cell)) {
    const Ptr<CarRecord> object = cell->record;
    return object->x_position;
}

GT_FUNCTION(0x08955248u, func_08955248, Float, (Game &game, Ptr<Car> cell)) {
    const Ptr<CarRecord> object = cell->record;
    return object->f4;
}

// Floats of the object at +0xC: func_08955254 (+0x8), func_08955248 (+0x4), func_0895523C (+0x0).
GT_FUNCTION(0x08955254u, func_08955254, Float, (Game &game, Ptr<Car> cell)) {
    const Ptr<CarRecord> object = cell->record;
    return object->width;
}

GT_FUNCTION(0x08955260u, func_08955260, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> object = self->record;
    return object->mass;
}

GT_FUNCTION(0x0895526Cu, func_0895526C, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> object = self->record;
    return object->first_inertia;
}

GT_FUNCTION(0x08955278u, func_08955278, Float, (Game &game, Ptr<Object_08955278> self)) {
    return self->fC->f144;
}

// Floats of the object at +0xC: func_08955284 (+0x148), func_0895526C (+0x140), func_08955260 (+0x68).
GT_FUNCTION(0x08955284u, func_08955284, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> object = self->record;
    return object->third_inertia;
}

// get_negated_swizzled_vector(this, float out[3]): (0, -y, -x) from the floats x at +0x70 and y at +0x74 of the object
// at +0xC.
GT_FUNCTION(0x08955290u, get_negated_swizzled_vector, Void, (Game &game, Ptr<Car> self, Ptr<Object_08955290_1> out)) {
    const Ptr<CarRecord> object = self->record;
    out->f0 = 0u;
    const float negated_y = std::bit_cast<float>(object->y_shift ^ 0x80000000u);
    out->negated_y = std::bit_cast<u32>(negated_y);
    const float negated_x = std::bit_cast<float>(bits(object->x_shift) ^ 0x80000000u);
    out->negated_x = std::bit_cast<u32>(negated_x);
}

GT_FUNCTION(0x089552B4u, func_089552B4, Float, (Game &game, Ptr<Object_089552B4> self)) {
    const Ptr<Object_089552B4_q> q = self->fC;
    return q->f0 + q->f70;
}

// func_089552C8 / func_089552B4(this) -> this->ptrC's float +4 minus / float +0 plus its float +0x70.
GT_FUNCTION(0x089552C8u, func_089552C8, Float, (Game &game, Ptr<Object_089552C8> self)) {
    const Ptr<Object_089552C8_q> q = self->fC;
    return q->f4 - q->f70;
}

GT_FUNCTION(0x089552DCu, func_089552DC, Float, (Game &game, Ptr<Object_089552DC> self)) {
    const Ptr<Object_089552DC_object> object = self->fC;
    return object->f8;
}

// func_089552E8 / func_089552DC(this) -> the float at +0xC / +0x8 of the object at +0xC.
GT_FUNCTION(0x089552E8u, func_089552E8, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarRecord> object = self->record;
    return object->height;
}

// func_089552F4(this) -> the first byte of the object at +0x8; func_08945ECC(this) -> its +0x4D0.
GT_FUNCTION(0x089552F4u, func_089552F4, Word, (Game &game, Ptr<Car> self)) {
    return self->state->slot_state[0u];
}

// get_indexed_state_member(this, i) -> &this->array8[i].member70 (stride 0x118).
GT_FUNCTION(0x08955300u, get_indexed_state_member, Word, (Game &game, Ptr<Car> self, u32 index)) {
    return self->state + index * 0x118u + 0x70u;
}

GT_FUNCTION(0x08955334u, func_08955334, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->speed_limit;
}

GT_FUNCTION(0x08955340u, func_08955340, Float, (Game &game, Ptr<Object_08955340> self)) {
    return self->f8->f718;
}

// get_velocity(this, vec3 *out): *out = {v.x, v.z, -v.y} of this->ptr8's vector at +0x6CC.
GT_FUNCTION(0x08955358u, get_velocity, Word, (Game &game, Ptr<Car> self, Ptr<Object_088A444C> out)) {
    const Ptr<Object_08955358_result> v = address_of(self->state->velocity);
    out->x = bits(v->velocity[0u]);
    out->z = bits(v->velocity[2u]);
    out->f8 = std::bit_cast<u32>(-v->velocity[1u]);
    return v;
}

// func_08955380(this) -> whether this->ptr8's byte at +0xF is non-zero.
GT_FUNCTION(0x08955380u, func_08955380, Word, (Game &game, Ptr<Car> self)) {
    return self->state->angle_reset_flag != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08955390u, func_08955390, Word, (Game &game, Ptr<Object_08955390> self)) {
    const Ptr<Object_08955390_inner> inner = self->f8;
    return inner->f69D;
}

GT_FUNCTION(0x0895539Cu, func_0895539C, Word, (Game &game, Ptr<Object_0895539C> self)) {
    const Ptr<Object_0895539C_inner> inner = self->f8;
    return inner->f69E;
}

GT_FUNCTION(0x089553A8u, func_089553A8, Word, (Game &game, Ptr<Object_089553A8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089553A8_inner> inner = self->f8;
    const s32 count = static_cast<s8>(inner->count);
    u32 v = 0x20u;
    if (count > 0) {
        const Ptr<Object_089553A8_s0> settings = address_of(self->fC->f270);
        if (settings->f10 == 1u) {
            v = 0x44u;
        } else if (func_0895BBA4(game, pointer_cast<Object_0893EB08>(settings)) != 0u) {
            v = 0x44u;
        } else {
            const u32 fallback = static_cast<u32>(count) + 0x30u;
            v = func_0893EB40(game, pointer_cast<Object_0893EB08>(settings)) == 0u ? fallback : 0x44u;
        }
    }
    return v;
}

// func_0895541C(this) -> the byte at +0x733 of the object at +0x8.
GT_FUNCTION(0x0895541Cu, func_0895541C, Word, (Game &game, Ptr<Car> self)) {
    return self->state->f733;
}

// is_below_limit_or_flagged(this) -> 1 when the halfword +0x2A6 of the object at +12 is below the signed halfword +0x58E of the object at +8, or
// when that object's byte +0x579 is set; else 0.
// Branches the routes do not take (checked against the asm by hand): the halfword comparison "below" (1), byte +0x579 set (1).
GT_FUNCTION(0x08955428u, is_below_limit_or_flagged, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<Object_088A9B54_answer_2> other = pointer_cast<Object_088A9B54_answer_2>(self->record);
    const Ptr<CarState> owner = self->state;
    const auto left = static_cast<s32>(other->gears.rpm_offsets[0u]);
    const auto right = s32(owner->rpm_limit);
    return (left < right || owner->limiter_flag != 0u) ? 1u : 0u;
}

// update_rate_factors(this): from the rate g at +0x4F0 of the object at +0x8, stores g * (1 / 59.94) at +0x4F4
// and 59.94 / g at +0x4F8; func_08955490(this, g) stores g first.
GT_FUNCTION(0x0895545Cu, update_rate_factors, Void, (Game &game, Ptr<Car> self)) {
    constexpr float kRefreshPeriod = std::bit_cast<float>(0x3C88AB7Cu);
    constexpr float kRefreshRate = std::bit_cast<float>(0x426FC29Fu);
    const Ptr<CarState> object = self->state;
    const float rate = object->rate_factor;
    const float per_frame = hot::psp_mul(rate, kRefreshPeriod);
    const float frames = kRefreshRate / rate;
    object->per_frame_rate = per_frame;
    object->suspension_factor = frames;
}

GT_FUNCTION(0x08955490u, func_08955490, Void, (Game &game, Ptr<Car> self, float rate)) {
    const Ptr<CarState> object = self->state;
    object->rate_factor = rate;
    update_rate_factors(game, self);
}

// func_0895549C(this) -> the float at +0x4F4 of the object at +0x8.
GT_FUNCTION(0x0895549Cu, func_0895549C, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->per_frame_rate;
}

// get_indexed_member(this, i) -> &this->array14[i].member20 (stride 0x24).
GT_FUNCTION(0x089554A8u, get_indexed_member, Word, (Game &game, Ptr<Car> self, u32 index)) {
    return self->telemetry + index * 0x24u + 0x20u;
}

// get_gear_character(this) -> 82 ('R') without the byte +0x5F8 of +0x8, 68 ('D') when the record at +0x270 of
// +0xC is busy, else '0' + that byte.
GT_FUNCTION(0x089554C8u, get_gear_character, Word, (Game &game, Ptr<Car> self)) {
    const u32 gear = self->state->gear;
    if (gear == 0u) return 82u;
    const Ptr<Object_0893EB08> record = address_of(self->record->vehicle_state);
    GT_FRAME(0x10u);
    if (record->gear_count != 1u && func_0895BBA4(game, record) == 0u &&
        func_0893EB40(game, record) == 0u) {
        return static_cast<u32>(static_cast<s32>(static_cast<s8>(gear + 48u)));
    }
    return 68u;
}

// get_state_or_hidden(this) -> the signed state byte +0x732 of +0x8, or -1 when it is 1 but the record at +0x270
// of +0xC is busy (its byte +0x10 is 1, or func_0895BBA4 / func_0893EB40 say so).
GT_FUNCTION(0x08955540u, get_state_or_hidden, Word, (Game &game, Ptr<Car> self)) {
    const auto state = static_cast<u32>(static_cast<s32>(static_cast<s8>(self->state->f732)));
    const u32 result = state;
    if (state != 1u) return result;
    const Ptr<Object_0893EB08> record = address_of(self->record->vehicle_state);
    GT_FRAME(0x10u);
    if (u32(record->gear_count) != state && func_0895BBA4(game, record) == 0u &&
        func_0893EB40(game, record) == 0u) {
        return state;
    }
    return 0xFFFFFFFFu;
}

// bind_car_to_world_slot(this, world, i): binds car i of the world — its setup (get_entry_member_0c, 5280 bytes cleared),
// state (get_entry_member_14e0, 2448 bytes cleared, also +0x8), body (func_0894CF40 + 0x1E70) and telemetry
// (get_entry_member_1f50, reset: two words, identity-ish blocks of 36 bytes for the four wheels).
GT_FUNCTION(0x089555B4u, bind_car_to_world_slot, Void, (Game &game, Ptr<Car> self, Ptr<World> world, u32 i)) {
    GT_FRAME(0x10u);
    const Ptr<u8> setup = get_entry_member_0c(game, world, i);
    self->record = pointer_cast<CarRecord>(setup);
    (void)gt_libc_memset(game, setup, 0u, 5280u);
    const Ptr<CarState> state = get_entry_member_14e0(game, world, i);
    self->body = state;
    (void)gt_libc_memset(game, address_of(state->slot_state[0u]), 0u, 2448u);
    self->state = self->body;
    self->contacts = address_of(Ptr<Object_08BDFFB0>(func_0894CF40(game, world, i))->f1E70[0u]);
    const Ptr<Object_0894CFD8_result> telemetry = get_entry_member_1f50(game, world, i);
    self->telemetry = telemetry;
    for (const u32 at : {0u, 4u, 20u, 24u, 28u}) put(game, telemetry + at, 0u);
    telemetry->f8 = 1.0f;
    telemetry->fC = 0u;
    telemetry->f10 = 0u;
    for (u32 w = 0u; w < 4u; ++w) {
        const Ptr<Object_089554A8_result> block = telemetry + 32u + w * 36u;
        for (const u32 at : {0u, 8u, 12u, 20u, 24u, 28u}) put(game, block + at, 0u);
        block->f4 = 1.0f;
        block->f10 = 1.0f;
        block->f20 = 0u;
        block->f21 = 0u;
    }
    self->world = world;
}

GT_FUNCTION(0x089556ECu, func_089556EC, Word, (Game &)) {
    return 0u;
}

// True when the member's state byte is 0 and its kind is 0 or 4.
GT_FUNCTION(0x08955730u, is_idle_with_kind, Word, (Game &game, Ptr<Object_08955730> self)) {
    const Ptr<Object_08955730_member> member = self->f8;
    u32 result = 0u;
    if (member->f2 == 0u) {
        const s32 kind = member->kind;
        if (kind == 0 || kind == 4) result = 1u;
    }
    return result;
}

// is_flagged_or_negative(this) -> 1 when this->ptr8's byte at +2 is set or its signed half at +0x74C is negative.
GT_FUNCTION(0x08955774u, is_flagged_or_negative, Word, (Game &game, Ptr<Object_08955774> self)) {
    const Ptr<Object_08955774_q> q = self->entity;
    u32 result = 1u;
    if (q->f2 == 0u &&
        q->f74C >= 0) {
        result = 0u;
    }
    return result;
}

// Low bit of the byte at +0x74B of the owner.
GT_FUNCTION(0x0895579Cu, func_0895579C, Word, (Game &game, Ptr<Object_0895579C> self)) {
    const Ptr<Object_0895579C_owner> owner = self->f8;
    return owner->f74B & 0x1u;
}

GT_FUNCTION(0x089557ACu, func_089557AC, Word, (Game &game, Ptr<Object_089557AC> self)) {
    const u32 value = self->f8;
    return (u8_at(game, value + 0x74Bu) >> 1) & 1u;
}

// func_089557BC(this) -> bit 2 of this->ptr8's byte at +0x74B.
GT_FUNCTION(0x089557BCu, func_089557BC, Word, (Game &game, Ptr<Car> self)) {
    return (u32(self->state->flags) >> 2) & 1u;
}

// Reads a halfword, and optionally a byte into byte_out.
GT_FUNCTION(0x089557E4u, func_089557E4, Word, (Game &game, Ptr<Object_089557E4> self, Ptr<u32> byte_out)) {
    const Ptr<Object_089557E4_record> record = self->f8;
    if (byte_out != 0u) *byte_out = record->f74B;
    return static_cast<u32>(record->f74C);
}

// 1.4235551 - |a - b| of two floats of the owned object, clamped at zero.
GT_FUNCTION(0x08955830u, get_clamped_closeness, Float, (Game &game, Ptr<Object_08955830> self)) {
    const Ptr<Object_08955830_object> object = self->f8;
    const float other = object->other_closeness;
    float difference = object->closeness - other;
    if (difference < 0.0f) difference = -difference;
    float result = std::bit_cast<float>(0x3FB5C9FEu) - difference;
    if (result < 0.0f) result = 0.0f;
    return result;
}

GT_FUNCTION(0x08955894u, func_08955894, Word, (Game &)) {
    return 0u;
}

// is_value_above_quarter(this) -> whether the float at +0x53C of the object at +0x8 is above 0.25 (NaN: no).
GT_FUNCTION(0x0895589Cu, is_value_above_quarter, Word, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    const float value = object->brake_input;
    return 0.25f < value ? 1u : 0u;
}

GT_FUNCTION(0x08955960u, func_08955960, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->throttle;
}

GT_FUNCTION(0x0895596Cu, func_0895596C, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->brake;
}

GT_FUNCTION(0x08955978u, func_08955978, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->throttle_input;
}

GT_FUNCTION(0x08955984u, func_08955984, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->curve_average;
}

// is_braking(this) -> whether this->ptr8's float at +0x538 is positive.
GT_FUNCTION(0x08955990u, is_braking, Word, (Game &game, Ptr<Car> self)) {
    return 0.0f < self->state->brake ? 1u : 0u;
}

GT_FUNCTION(0x089559B8u, func_089559B8, Void, (Game &game, Ptr<Car> self, float value)) {
    const Ptr<CarState> answer = self->state;
    answer->f4FC = value;
}

GT_FUNCTION(0x089559C4u, func_089559C4, Float, (Game &game, Ptr<Car> self)) {
    return self->state->f4FC;
}

// get_remapped_wheel_blend(this, index, t): u = func_089559C4(this) + t; a = the float at (func_089551B0(this) + index * 4 + 0xF8); e = get_indexed_state_member(this, index);
// b = the float at (e + 0xF8); the result is ((u * a + b * (1 - u)) * 0.5) + 0.5, in f0.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08955A3Cu, get_remapped_wheel_blend, Float, (Game &game, Ptr<Car> self, u32 index, float t)) {
    GT_FRAME(0x20u);
    const float u = func_089559C4(game, self) + t;
    const Ptr<Object_08955A3C_table> table = func_089551B0(game, self);
    const float a = table->blend_values[index];
    const Ptr<Object_08955A3C_entry> entry = get_indexed_state_member(game, self, index);
    const float rest = 1.0f - u;
    const float b = entry->blend;
    const float blend = hot::psp_mul(u, a) + hot::psp_mul(b, rest);
    return hot::psp_mul(blend, 0.5f) + 0.5f;
}

// get_clamped_progress_difference(this, x) -> max(0, blend_key_vector_y(t) - blend_second_progress_value(t)) for t = func_089559C4(this) + x.
GT_FUNCTION(0x08956104u, get_clamped_progress_difference, Float, (Game &game, Ptr<Car> self, float x)) {
    GT_FRAME(0x20u);
    const float t = func_089559C4(game, self) + x;
    const float a = blend_key_vector_y(game, self, t);
    const float b = blend_second_progress_value(game, self, t);
    const float d = a - b;
    return d < 0.0f ? 0.0f : d;
}

// Tail-calls 0x08956098 with f12 = 1.0.
GT_FUNCTION(0x08956174u, func_08956174, Float, (Game &game, Ptr<Car> self)) {
    const float scale = std::bit_cast<float>(0x3F800000u);
    return blend_key_vector_y(game, self, scale);
}

// Tail-calls 0x08956184 with f12 = 1.0.
GT_FUNCTION(0x089561F0u, func_089561F0, Float, (Game &game, Ptr<Car> self)) {
    const float scale = std::bit_cast<float>(0x3F800000u);
    return blend_key_vector_x(game, self, scale);
}

// 0x08956470 (a0 = this, f12 = an amount): f20 = 0x09559C4's value + the amount, then 0x09551B0(this) answers the object
// whose float at +0x10C scales f20; the word at this + 8 has a float at +0x758 scaled by 1 - f20. f0 = the sum.
GT_FUNCTION(0x08956470u, interpolate_by_offset_fraction, Float, (Game &game, Ptr<Car> self, float amount)) {
    GT_FRAME(0x20u);
    const float first = func_089559C4(game, self);
    const float fraction = first + amount;
    const Ptr<Object_08956470_second> second = func_089551B0(game, self);
    const Ptr<CarState> inner = self->state;
    const float rest = 1.0f - fraction;
    const float scale = second->scale;
    const float base = inner->damped_x;
    return hot::psp_mul(fraction, scale) + hot::psp_mul(base, rest);
}

GT_FUNCTION(0x089564D8u, func_089564D8, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->lateral_acceleration;
}

GT_FUNCTION(0x089564E4u, func_089564E4, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->f6B4;
}

// func_089564F0 / func_089564E4 / func_089564D8 / func_08955334(this) -> the float at +0x6BC / +0x6B4 /
// +0x6B8 / +0x714 of the object at +0x8.
GT_FUNCTION(0x089564F0u, func_089564F0, Float, (Game &game, Ptr<Object_089564F0> self)) {
    const Ptr<Object_089564F0_object> object = self->f8;
    return object->f6BC;
}

// Floats of the object at +0x8: func_089564FC (+0x720), func_08955984 (+0x5A4), func_08955978 (+0x534),
// func_0895596C (+0x538), func_08955960 (+0x530).
GT_FUNCTION(0x089564FCu, func_089564FC, Float, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    return object->velocity_factor;
}

// Whether both bytes of the record are clear.
GT_FUNCTION(0x08956508u, are_both_bytes_clear, Word, (Game &game, Ptr<Object_08956508> self)) {
    const Ptr<Object_08956508_record> record = self->f8;
    u32 result = 0u;
    if (record->f3 == 0u && record->fE == 0u) result = 1u;
    return result;
}

// func_08956530(this) -> whether this->ptr8's byte at +2 is set.
GT_FUNCTION(0x08956530u, func_08956530, Word, (Game &game, Ptr<Car> self)) {
    return self->state->f2 != 0u ? 1u : 0u;
}

// fill_telemetry_record(this): the telemetry record (func_089551B0) gets the car's (+0x8) two axes corrected by the
// setup's (+0xC) +0x70 times the third (+0x10.. - k x +0x1C.., the last component negated) and the clamped
// balance 0.5 - 0.5 x +0x520 / the setup's +0x78.
GT_FUNCTION(0x08956540u, fill_telemetry_record, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> car = self->state;
    const Ptr<CarRecord> setup = self->record;
    u32 record;
    {
        GT_FRAME(0x10u);
        record = func_089551B0(game, self);
    }
    const float k = setup->x_shift;
    const auto corrected = [&](u32 at, u32 by) { return float_at(game, car + at) - hot::psp_mul(k, float_at(game, car + by)); };
    Ptr<Object_08956540_record>(record)->f0 = corrected(16u, 28u);
    Ptr<Object_08956540_record>(record)->f4 = corrected(24u, 36u);
    Ptr<Object_08956540_record>(record)->f8 = -corrected(20u, 32u);
    Ptr<Object_08956540_record>(record)->fC = corrected(64u, 76u);
    Ptr<Object_08956540_record>(record)->f10 = corrected(72u, 84u);
    Ptr<Object_08956540_record>(record)->f14 = -corrected(68u, 80u);
    float balance = hot::psp_mul(car->steering_angle / setup->max_steering_angle, -0.5f) + 0.5f;
    if (balance < 0.0f) balance = 0.0f;
    else if (1.0f < balance) balance = 1.0f;
    Ptr<Object_08956540_record>(record)->f18 = balance;
}

// get_wheel_half_base(this, i) -> get_signed_half_wheel_base(this->target (+0xC), i, the float at +0x520 of the object
// at +0x8, slot i's +0xCC): a float.
GT_FUNCTION(0x089566F0u, get_wheel_half_base, Float, (Game &game, Ptr<Car> self, u32 index)) {
    const Ptr<CarRecord> target = self->record;
    {
        GT_FRAME(0x20u);
        get_indexed_state_member(game, self, index);
    }
      // get_signed_half_wheel_base leaves v0 alone: the original returns the slot with its f0
    return get_signed_half_wheel_base(game, target, index);
}

// func_089567B4(this, x): stores x at +0x538 of the object at +0x8, then set_all_wheels_value(this).
GT_FUNCTION(0x089567B4u, func_089567B4, Void, (Game &game, Ptr<Car> self, float value)) {
    const Ptr<CarState> object = self->state;
    object->brake = value;
    set_all_wheels_value(game, self, value);
}

// save_interpolation_snapshot(this): snapshots the car (+0x8) into the telemetry record func_089551B0 gives: three and
// two state words, then per wheel (get_indexed_state_member / func_0893C780) twelve of their values.
GT_FUNCTION(0x089567C0u, save_interpolation_snapshot, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> car = self->state;
    GT_FRAME(0x30u);
    const Ptr<Object_089567C0_record> record = func_089551B0(game, self);
    const Ptr<Object_0894CFD8_result> extra = self->telemetry;
    for (u32 i = 0u; i < 3u; ++i) {
        record->f34[i] = bits(car->euler[i]);
        extra->velocity.f0[i] = bits(car->velocity.velocity[i]);
    }
    for (u32 i = 0u; i < 2u; ++i) record->ground_pitch[i] = car->ground_pitch[i];
    for (u32 w = 0u; w < 4u; ++w) {
        const Ptr<Object_089567C0_wheel> wheel = get_indexed_state_member(game, self, w);
        const Ptr<Object_089567C0_contact> contact = func_0893C780(game, self, w);
        record->f48[w] = wheel->fCC;
        record->f58[w] = wheel->f10;
        record->f68[w] = wheel->f1C;
        record->f78[w] = wheel->fC;
        record->f88[w] = wheel->f20;
        record->f98[w] = wheel->fAC;
        record->fA8[w] = contact->f10;
        record->fB8[w] = contact->f14;
        record->fC8[w].f0 = contact->f0;
        record->fC8[w].f4 = wheel->fBC;
        record->fC8[w].f8 = contact->f8;
        record->fF8[w] = wheel->fF8;
    }
    record->f10C = bits(car->damped_x);
    car->throttle_snapshot = bits(car->throttle_input);
}

// update_motion_step(this): one update step — update_downforce_shares, update_suspension, update_body_motion, update_tilt_from_wheel_gaps,
// func_0893C804, update_wheel_spring_blend(this, &t), update_wheel_tyre_forces, update_level_bytes, compute_wheel_offsets, compute_rotation_axes on
// six fields of the +0x8 object, update_ground_height_and_tilt(this, 0), update_planar_motion and advance_and_wrap_angles.
GT_FUNCTION(0x08956DC8u, update_motion_step, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    for (const u32 step : {0x0893CF04u, 0x0893D9ACu, 0x0893E0FCu, 0x0893CBCCu, 0x0893C804u})
        (void)call_address(game, step, {self});
    (void)update_wheel_spring_blend(game, self, &local_0);
    for (const u32 step : {0x0893BB3Cu, 0x0893B494u, 0x08954870u}) (void)call_address(game, step, {self});
    const Ptr<CarState> object = self->state;
    (void)compute_rotation_axes(game, address_of(object->forward), address_of(object->right), object + 52u, address_of(object->euler[0u]), address_of(object->euler[1u]), address_of(object->euler[2u]));
    (void)update_ground_height_and_tilt(game, self);
    (void)update_planar_motion(game, self);
    advance_and_wrap_angles(game, self);
}

// Ticks the signed counter at +0x74C: down while positive (0x7FFF holds), up while negative.
GT_FUNCTION(0x08956E9Cu, tick_signed_counter, Word, (Game &game, Ptr<Object_08956E9C> self)) {
    const Ptr<Object_08956E9C_state> state = self->state;
    const s32 counter = state->counter;
    u32 result;
    if (counter > 0) {
        result = 0x7FFFu;
        if (counter != 0x7FFF) {
            const s32 next = static_cast<s16>(counter - 1);
            state->counter = static_cast<u16>(next);
            if (next == 0) {
                state->f74B = 0u;
                const u32 mode = self->f0->f8;
                result = 0xFFFFFF4Cu;
                if (static_cast<s32>(mode) >= 2) state->counter = static_cast<u16>(result);
            }
        }
    } else {
        result = static_cast<u32>(counter + 1);
        if (counter < 0) state->counter = static_cast<u16>(result);
    }
    return result;
}

// report_wheel_contacts(this): passes the wheels' contacts (func_0893C780) to the car's (+0x0) listener (+0x14,
// virtual +0x8) — only wheel 0 while func_0894CCB8 and func_089557BC hold — and resets those whose normal
// y (+0x1C) is under 0.5 to straight up.
GT_FUNCTION(0x08956EF4u, report_wheel_contacts, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<World> car = self->world;
    GT_FRAME(0x30u);
    const auto notify = [&](u32 contact) {
        if (const Ptr<Object_088AF0B0> listener = car->listener; listener != 0u)
            call_pointer(game, listener->method_table->f8, {listener, contact});
    };
    if (func_0894CCB8(game) != 0u && func_089557BC(game, self) != 0u) {
        const Ptr<Object_0893CF04_normal> contact = func_0893C780(game, self, 0u);
        notify(contact);
        if (contact->y < 0.5f) {
            contact->y = 1.0f;
            contact->z = 0.0f;
            contact->x = 0.0f;
        }
        return;
    }
    for (u32 i = 0u; i < 4u; ++i) notify(func_0893C780(game, self, i));
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0893CF04_normal> contact = func_0893C780(game, self, i);
        if (contact->y < 0.5f) {
            contact->z = 0.0f;
            contact->x = 0.0f;
            contact->y = 1.0f;
        }
    }
}

// update_shift_light(car, gear, rpm): the shift light +0x1478 — 0 below the gear's band (gear 0..3, upshift
// side when +0x26C > 0; byte pairs x 10 at 0x08CDE194), 0.75 past it, 0.25 + 0.5 x the position inside it.
GT_FUNCTION(0x08957044u, update_shift_light, Void, (Game &game, Ptr<CarRecord> car, u32 final_setting, float rpm)) {
    const auto gear = static_cast<s32>(final_setting);
    const Ptr<float> out = address_of(car->f1478);
    const u32 band = static_cast<u32>(gear < 0 ? 0 : std::min(gear, 3));
    const u32 side = 0.0f < car->engine.multiplier_limit ? 1u : 0u;
    const Ptr<Object_08957044_entry> entry = data_shift_light_table + (band * 2u + side) * 2u;
    const float low = static_cast<float>(static_cast<s32>(entry->f0 * 10u));
    const float high = static_cast<float>(static_cast<s32>(entry->high_threshold * 10u));
    if (rpm < low) *out = 0.0f;
    else if (high <= rpm) *out = 0.75f;
    else *out = hot::psp_mul(rpm - low, 0.5f) / (high - low) + 0.25f;
}

// get_shift_light_level(this, int *out) -> with that flag set (signed byte 1), the float at +0x1478 of
// this->ptrC, else 0.0; *out = 0.
GT_FUNCTION(0x0895711Cu, get_shift_light_level, Float, (Game &game, Ptr<Car> self, Ptr<u32> status_out)) {
    const Ptr<CarState> q = self->state;
    *status_out = 0u;
    float result = 0.0f;
    if (q->shift_light_level == 1)
        result = self->record->f1478;
    return result;
}

GT_FUNCTION(0x08957148u, func_08957148, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> answer = self->state;
    answer->shift_light_level = 0u;
}

// update_shift_light_flag(this): this->ptr8's flag at +0x737 = without flag +0x5F9: +0x5E0 > 0.9 and
// +0x534 <= 0.9; with it: +0x534 > 0.9 and the byte at +0x512 is 11.
GT_FUNCTION(0x08957154u, update_shift_light_flag, Void, (Game &game, Ptr<Car> car)) {
    const Ptr<Object_08957154_q> q = pointer_cast<Object_08957154_q>(car->state);
    const float threshold = std::bit_cast<float>(0x3F666666u);  // 0.9f
    u32 flag;
    if (q->f5F9 == 0u) {
        flag = (q->f5E0 <= threshold || threshold < q->f534) ? 0u : 1u;
    } else {
        flag = (q->f534 <= threshold || q->f512 != 11u) ? 0u : 1u;
    }
    q->shift_light_flag = static_cast<u8>(flag);
}

// load_settings_ratios(out): reads the settings table at 0x08CDE508 (bytes): out[0] = byte0 * 0.1f; out[4] = byte1 / byte0 and out[8] = byte2 / byte0 when byte0 != 0 (else both 0); out[0xC] = 10.0f / byte5 (1.0f
// when byte5 is 0); out[0x10] = 10.0f / byte6 (0.25f when byte6 is 0). v0 = the table address.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): byte 0 of the table equal to 0 (out[4] = out[8] = 0: `beqz` to 08957250), byte 5 equal to 0 (out[0xC] = 1.0f) and byte 6 equal to 0 (out[0x10] = 0.25f); the compared tables have all three non-zero.
GT_FUNCTION(0x089571E0u, load_settings_ratios, Void, (Game &game, Ptr<Object_089571E0> out)) {
    constexpr Ptr<Object_089571E0_table> table = pointer_cast<Object_089571E0_table>(&g_settings_table);
    out->first_ratio = hot::psp_mul(static_cast<float>(static_cast<s32>(table->f0)), float_of(0x3DCCCCCDu));
    const u32 count = table->f0;
    if (count != 0u) {
        out->second_ratio = static_cast<float>(static_cast<s32>(table->f1)) / static_cast<float>(static_cast<s32>(count));
        out->third_ratio = static_cast<float>(static_cast<s32>(table->f2)) / static_cast<float>(static_cast<s32>(table->f0));
    } else {
        out->second_ratio = 0.0f;
        out->third_ratio = 0.0f;
    }
    const u32 five = table->five_value;
    out->fC = five != 0u ? float_of(0x41200000u) / static_cast<float>(static_cast<s32>(five)) : float_of(0x3F800000u);
    const u32 six = table->six_value;
    out->f10 = six != 0u ? float_of(0x41200000u) / static_cast<float>(static_cast<s32>(six)) : float_of(0x3E800000u);
}

// Clears the halfword at +0x11E and the byte at +0x11D.
GT_FUNCTION(0x08957924u, func_08957924, Void, (Game &game, Ptr<Object_08957924> self)) {
    self->f11E = 0u;
    self->f11D = 0u;
}

// Setters of the object at +0x8: func_08957B18 (clears +0x60E..+0x617), func_08957148 (clears the byte
// at +0x737), func_089559B8(this, x) (+0x4FC = x), func_089525D4(this, value) (the byte at +0x5),
// func_08945EE8 (clears +0x724 and +0x728).
GT_FUNCTION(0x08957B18u, func_08957B18, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    object->aid_side = 0u;
    object->control_values[0u] = 0.0f;
    object->control_values[1u] = 0.0f;
    object->aid_latch = 0u;
}

// set_aid_state_by_speed(self): with c = self->+0xC and s = self->+8, by the mode byte c->+0x140F: 2 -> s->+0x610 =
// get_fraction_between_limits(self; f12 = s->+0x6C4); 1 -> when c->+0x1414 <= s->+0x6C4, s->+0x60E (byte) = 1 and s->+0x610 = 1.0;
// 6 -> the same with 0x3E1D89D9 (about 0.154); 8 -> s->+0x60E = 2 when c->+0x1414 <= s->+0x6C4, else 1 with s->+0x610 = 1.0
// when c->+0x1410 <= s->+0x6C4. Other modes: nothing.
GT_FUNCTION(0x08957B30u, set_aid_state_by_speed, Void, (Game &game, Ptr<Car> self)) {
    float answer = 0.0f;
    const Ptr<CarRecord> config = self->record;
    const Ptr<CarState> state = self->state;
    const u32 mode = config->aid_mode;
    // read in the modes that use it, as the original (synthetic cases: a bad state faulted here only)
    const auto level = [&] { return float(state->speed); };
    GT_FRAME(0x10u);
    // v0 is left by the mode tests: 1 for modes 0, 1 and 6, 8 for the others (mode 8 then sets 1 unless it stores 2).
    switch (mode) {
    case 2u:
        answer = get_fraction_between_limits(game, self, level());
        state->control_values[0u] = answer;
        break;
    case 1u:
    case 6u:
        if (config->high_limit <= level()) {
            state->aid_latch = 1u;
            bits(state->control_values[0u]) = mode == 1u ? 0x3F800000u : 0x3E1D89D9u;
        }
        break;
    case 8u:
        if (config->high_limit <= level()) {
            state->aid_latch = 2u;
            break;
        }
        {}
        if (config->low_limit <= level()) {
            state->aid_latch = 1u;
            state->control_values[0u] = 1.0f;
        }
        break;
    default: break;
    }
}

// update_speed_controlled_aid(car): steps the aid selected by state+0x140F (state = car+0xC; nothing when 0). Its on/off memory is
// constants+0x60E (constants = car+8; +0x60F for the second channel of mode 4); the thresholds are the speed
// constants+0x6C4 against state+0x1410 (low) / +0x1414 (high), the pedal constants+0x538, and for mode 4 the
// acceleration constants+0x6B8 / 9.8. The targets (two words from 0x08C8B49C unless a mode sets them) are approached
// by constants+0x610 (and +0x614 for mode 4's second channel) at the rate state+0x1418 (doubled for the second) per
// time step func_0895549C, without overshooting. Mode 2 takes its target from get_fraction_between_limits(car, speed).
GT_FUNCTION(0x08957C3Cu, update_speed_controlled_aid, Void, (Game &game, Ptr<Car> car)) {
    GT_FRAME(0x40u);
    Ptr<CarRecord> state = car->record;
    const u32 mode = state->aid_mode;
    if (mode == 0u) return;
    float target[2] = {g_speed_aid_target_first, g_speed_aid_target_second};
    const Ptr<CarState> constants = car->state;
    const Ptr<u8> latch = address_of(constants->aid_latch);
    const auto speed = [&] { return float(constants->speed); };
    const auto pedal = [&] { return float(constants->brake); };
    const auto set_latch = [&](u32 value) {
        *latch = value;
        state = car->record;
        return value;
    };
    constexpr float kTenKmh = std::bit_cast<float>(0x4031C71Du);
    u32 channels = 1u;
    switch (mode) {
    case 1u: {
        u32 on = *latch;
        const float high = state->high_limit;
        const float low = state->low_limit;
        if (on == 0u) {
            if (high <= speed()) on = set_latch(1u);
        } else if (speed() < low) {
            on = set_latch(0u);
        }
        target[0] = on == 1u ? 1.0f : 0.0f;
        break;
    }
    case 2u:
        target[0] = get_fraction_between_limits(game, car, speed());
        break;
    case 4u: {
        u32 on = *latch;
        const float low = state->low_limit;
        const float high = state->high_limit;
        if (on == 0u) {
            if (high <= speed() && 0.5f <= pedal()) {
                *latch = 1u;
                on = 1u;
            }
        } else if (speed() < low || pedal() < 0.1f) {
            *latch = 0u;
            on = 0u;
        }
        if (on == 1u) target[0] = 1.0f;
        u32 side = constants->aid_side;
        const float lateral = constants->lateral_acceleration / 9.8f;
        if (side == 0u) {
            if (0.5f <= lateral) {
                side = 1u;
                constants->aid_side = side;
            } else if (lateral <= -0.5f) {
                side = 2u;
                constants->aid_side = side;
            }
        } else if (side == 1u) {
            if (lateral < 0.2f) {
                side = 0u;
                constants->aid_side = side;
            }
        } else if (-0.2f < lateral) {
            side = 0u;
            constants->aid_side = side;
        }
        state = car->record;
        if (side == 1u) {
            target[1] = 1.0f;
        } else if (side == 2u) {
            target[1] = -1.0f;
        }
        channels = 2u;
        break;
    }
    case 5u: {
        u32 on = *latch;
        const float high = state->high_limit;
        const float low = state->low_limit;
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
        u32 phase = *latch;
        const float high = state->high_limit;
        const float low = state->low_limit;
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
        u32 phase = *latch;
        const float low = state->low_limit;
        const float high = state->high_limit;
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
    Ptr<float> output = address_of(constants->control_values[0u]);
    for (u32 channel = 0u; channel < channels; ++channel, ++output) {
        if (channel != 0u) state = car->record;
        float rate = state->aid_rate;
        if (channel == 1u) rate = rate + rate;
        const float current = *output;
        const float goal = target[channel];
        if (current < goal) {
            const float next = current + hot::psp_mul(rate, func_0895549C(game, car));
            *output = next;
            if (goal < next) *output = goal;
        } else if (goal < current) {
            const float next = current - hot::psp_mul(rate, func_0895549C(game, car));
            *output = next;
            if (next < goal) *output = goal;
        }
    }
}

} // namespace gt::game
