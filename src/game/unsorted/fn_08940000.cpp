// Functions from 08940000 on, in address order.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089401FCu, func_089401FC, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> answer = self->state;
    const float source_value = answer->f714;
    bits(answer->f718) = bits_of(source_value);
}

GT_FUNCTION(0x0894020Cu, func_0894020C, Void, (Game &game, Ptr<Car> self, float value)) {
    const Ptr<CarState> answer = self->state;
    bits(answer->f714) = bits_of(value);
    func_089401FC(game, self);
}

GT_FUNCTION(0x08940BA8u, reset_wheel_records, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    for (u32 index = 0u; index != 4u; ++index) reset_wheel_record(game, self, index);
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08940BF8 (a0 = self): the initialiser of the agent's race state. Four per-lane records, each fetched with 0x08955300(self, lane),
// get their counters cleared (0x28 / 0x2C / 0x30 / 0x34 / 0x38 = 1.0 / 0x53 / 0x70 / 0x74 / 0x78 / 0x7C / 0x88 / 0x8C, and later their
// 0x84 and 0xA0 words), the two sub-objects at self+8 and self+0xC take a per-index flag derived from a byte of the other
// (bytes 0x60C+ i from bytes 0x284+ i: 1 when (b - 3) < 2; byte 0x5FA from byte 0x270: 1 for x-4 < 3 or x in {9, 0xA, 0xB}; and the
// word 0x5FC+4i cleared), the scales at self+0x528 / 0x52C take -/+ the float at other+0x78, and the object's own fields from
// 0x500 to 0x760 are zeroed with 1.0 at the unit scales. v0 ends at word(self+0x14) + 0xB0 (the last loop's pointer).
GT_FUNCTION(0x08940BF8u, reset_car_race_state_records, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x30u);
    const Ptr<CarState> main = self->state;      // s0
    const Ptr<CarRecord> other = self->record;   // s3
    for (u32 lane = 0; lane < 4u; ++lane) {
        const Ptr<Object_0893BB3C_wheel> record = get_indexed_state_member(game, self, lane);
        record->f7C = 0.0f;
        record->f28 = 0u;
        record->f70 = 0.0f;
        record->f78 = 0u;
        record->f74 = 0.0f;
        record->f88 = 0.0f;
        record->f8C = 0.0f;
        record->f30 = 0.0f;
        record->f2C = 0.0f;
        record->f34 = 0.0f;
        record->f53 = 0u;
        record->f38 = 1.0f;
    }
    for (u32 i = 0; i < 2u; ++i) {
        const u32 flag = static_cast<u8>(other->f270.f14[i] - 3u) < 2u ? 1u : 0u;
        main->f60C[i] = flag;
        main->f5FC[i] = 0.0f;
    }
    main->f5FA = 0u;
    const u32 kind = other->f270.f0;
    const bool special = static_cast<u8>(kind - 4u) < 3u || kind == 9u || kind == 0xAu || kind == 0xBu;
    main->f5FA = special ? 1u : 0u;
    main->f4F0 = 1.0f;
    main->f5F4 = 0.0f;
    main->f6F8 = 0.0f;
    main->f6F0 = 0.0f;
    main->roll_rate = 0.0f;
    main->f6E4 = 0.0f;
    main->f6E8 = 0.0f;
    main->f6EC = 0u;
    main->f51C = 0.0f;
    main->f520 = 0.0f;
    const float turn = other->f78;
    main->f528 = -turn;
    main->f524 = 0.0f;
    main->f52C = turn;
    enable_feedback_for_kind_six(game, self);
    clear_feedback_record(game, self);
    main->f732 = 0xFFu;
    main->f760 = 0.0f;
    main->f75C = 0.0f;
    main->f758 = 0.0f;
    main->f750 = 0.0f;
    main->f754 = 0.0f;
    main->f74F = 0u;
    main->f733 = 0u;
    main->f6B0 = 0.0f;
    main->f67C = 0.0f;
    main->f680 = 0.0f;
    main->velocity.f0[0u] = 0.0f;
    main->velocity.f0[1u] = 0.0f;
    main->velocity.f0[2u] = 0.0f;
    main->f518 = 0.0f;
    main->f508 = 0u;
    main->throttle = 0.0f;
    main->f534 = 0.0f;
    main->f5E0 = 0u;
    main->brake = 0.0f;
    main->f53C = 0.0f;
    for (u32 lane = 0; lane < 4u; ++lane) {
        const Ptr<Object_08940BF8_record> record = get_indexed_state_member(game, self, lane);
        record->f84 = 0u;
    }
    main->f50A = 0u;
    main->f5A4 = 0.0f;
    main->f59C = 0.0f;
    main->f584 = 0.0f;
    main->f5A0 = 0.0f;
    main->f57C = 0.0f;
    main->f580 = 0.0f;
    main->f5A8 = 0.0f;
    main->f5AC = 0.0f;
    main->f5B0 = 0.0f;
    main->f588[1u] = 0u;
    main->f588[0u] = 0u;
    main->f58C = 0u;
    main->f57B = 0u;
    main->f579 = 0u;
    func_0894020C(game, self, 0.0f);
    func_0895DCAC(game, self, 1u);
    main->f58E = 0u;
    main->f730 = 0u;
    main->f731 = 0u;
    main->f744 = 0.0f;
    main->f740 = 0.0f;
    main->f748 = 0u;
    main->f749 = 0u;
    main->f74A = 0u;
    main->f738 = 0.0f;
    main->f73C = 0.0f;
    const Ptr<Object_08949AC4> holder = func_08949AF4(game, self);
    clear_state_bytes(game, holder);
    main->f735 = 0x7Fu;
    main->f500 = 0u;
    main->f502 = 0u;
    main->f504 = 0u;
    main->f506 = 0u;
    main->f734 = 0x7Fu;
    main->f736 = 0u;
    for (u32 lane = 0; lane < 4u; ++lane) {
        const Ptr<Object_0893BB3C_wheel> record = get_indexed_state_member(game, self, lane);
        record->f108 = 0.0f;
        record->f20 = 0u;
        record->f4C = 0.0f;
        record->f24 = 0.0f;
        record->f3C = 0.0f;
        record->f68 = 0.0f;
        record->fC4 = 0.0f;
        record->fD4 = 0.0f;
        record->fDC = 0.0f;
        record->fE0 = 0.0f;
        record->fF8 = 0u;
        record->fFC = 0u;
        record->f6C = 0.0f;
        record->fF0 = 0u;
        record->fF4 = 0u;
        record->f80 = 0.0f;
        record->f44 = 0.0f;
        record->f48 = 0.0f;
        record->f40 = 0.0f;
        record->fC0 = 0.0f;
        record->f100 = 0.0f;
        record->f104 = 0.0f;
    }
    main->f6D8 = main->euler[2u];
    main->f512 = 0x0Cu;
    main->speed = 0.0f;
    main->f6C8 = 0.0f;
    main->f5F9 = 0u;
    main->f5EC = 0.0f;
    main->f590 = 0.0f;
    main->f50E = 0u;
    main->f50F = 0u;
    main->f6DC = 0.0f;
    main->f69C = 0u;
    main->f50B = 0u;
    main->f50C = 0u;
    main->f50D = 0u;
    main->f684 = 0.0f;
    main->f688[0u] = 0.0f;
    main->f688[1u] = 0.0f;
    main->f6B4 = 0.0f;
    main->f6B8 = 0.0f;
    main->f6BC = 0.0f;
    main->f6C0 = 0.0f;
    main->f6E0 = 0.0f;
    main->f6A4 = 0.0f;
    main->f6AC = 0.0f;
    for (u32 lane = 0; lane < 4u; ++lane) {
        const Ptr<Object_08940BF8_record_v2> record = get_indexed_state_member(game, self, lane);
        record->fA0 = 0u;
    }
    main->f564 = 1.0f;
    main->f74C = 0u;
    main->f550 = 0.0f;
    main->f558 = 0.0f;
    main->f554 = 0.0f;
    main->f55C = 0.0f;
    main->f560 = 0.0f;
    main->f74E = 0u;
    main->f74B = 0u;
    main->f698 = 0.0f;
    reset_position_history(game, self);
    const Ptr<Object_0894CFD8_result> block = self->f14;
    for (u32 i = 0; i < 2u; ++i) block->f0[i] = 0u;
    for (u32 i = 0; i < 3u; ++i) block->f14.f0[i] = 0u;
    block->f8 = 1.0f;
    block->fC = 0u;
    block->f10 = 0u;
    Ptr<Object_08940BF8_entry> entry = address_of(block->f20);
    for (u32 i = 0; i < 4u; ++i) {
        entry->f0 = 0u;
        entry->f4 = 1.0f;
        entry->f8 = 0u;
        entry->fC = 0u;
        entry->f10 = 1.0f;
        entry->f14 = 0u;
        entry->f18 = 0u;
        entry->f1C = 0u;
        entry->f20 = 0u;
        entry->f21 = 0u;
        ++entry;
    }
      // the loop's last pointer increment, as the original leaves v0
}

// Scales four floats in place: the a0 and a2 words by f13, the a1 and a3 words by f12, updating f13
// and f12 to the products.
GT_FUNCTION(0x08941750u, scale_two_float_pairs, Void, (Game &game, Ptr<float> a, Ptr<float> b, Ptr<float> c, Ptr<float> d, float factor, float scale)) {
    float operand_value = hot::psp_mul(*a, scale);
    bits(*a) = bits_of(operand_value);
    float product_value = *c;
    const float scaled_scale_product = hot::psp_mul(scale, product_value);
    bits(*c) = bits_of(scaled_scale_product);
    product_value = hot::psp_mul(*b, factor);
    bits(*b) = bits_of(product_value);
    operand_value = *d;
    const float scaled_factor_product = hot::psp_mul(factor, operand_value);
    bits(*d) = bits_of(scaled_factor_product);
}

// 0x089418AC: stores whether the byte at 0x08CDE656 is set (0 or 1) at 0x08CF2A48. When it is, the four bytes of each of the two
// records at 0x08CDE659 are converted to floats into four arrays of 4-byte floats: byte +0 times 0.01 at 0x08CF2A40, byte +4 times
// 0.01 at 0x08CF2A30, byte +2 divided by 100 at 0x08CF2A38 and byte +6 divided by 100 at 0x08CF2A28. Leaves v0 and v1 (and f0 the last
// value written) as the original does.
GT_FUNCTION(0x089418ACu, load_byte_table_as_floats, Void, (Game &game)) {
    const u32 enabled = g_08CDE656 != 0u ? 1u : 0u;
    g_08CF2A48 = enabled;
    if (enabled == 0u) {
        return;
    }
    const float scale = std::bit_cast<float>(0x3C23D70Au);
    const float divisor = std::bit_cast<float>(0x42C80000u);
    const u32 end = data_08CDE65B;
    Ptr<u8> source = table_08CDE659;
    Ptr<float> out_scaled = table_08CF2A40;
    Ptr<float> out_scaled_second = table_08CF2A30;
    Ptr<float> out_divided = table_08CF2A38;
    Ptr<float> out_divided_second = table_08CF2A28;
    do {
        const float byte0 = hot::psp_mul(static_cast<float>(static_cast<s32>(*source)), scale);
        const float byte4 = hot::psp_mul(static_cast<float>(static_cast<s32>(source[4u])), scale);
        const float byte2 = static_cast<float>(static_cast<s32>(source[2u])) / divisor;
        const float byte6 = static_cast<float>(static_cast<s32>(source[6u])) / divisor;
        *out_scaled = byte0;
        ++out_scaled;
        *out_scaled_second = byte4;
        ++out_scaled_second;
        *out_divided = byte2;
        ++out_divided;
        *out_divided_second = byte6;
        ++out_divided_second;
        ++source;
    } while (source != end);
}

// Fills the section output from the packed record, the percentage byte, the mode and the config object; scale_in is a
// scale. Writes the height, two vector pairs and the scalar parameters.
GT_FUNCTION(0x089419D8u, unpack_axle_suspension_params, Void, (Game &game, Ptr<Object_0893D6A4> output, Ptr<Object_08941978_1> record, u32 percentage_arg, u32 mode_arg, u32 config, float scale_in)) {
    const u32 percentage = percentage_arg & 0xFFu;
    const s32 mode = signed_of(mode_arg);
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    GT_LOCAL(float, local_20, 0x20u);
    GT_LOCAL(float, local_24, 0x24u);
    GT_LOCAL(float, local_28, 0x28u);
    GT_LOCAL(float, local_2C, 0x2Cu);
    const float factor = psp_mul(static_cast<float>(static_cast<s32>(percentage)), 0.01f);
    const s32 first_angle = record->f12;
    if ((mode == 1 || mode == 3) && first_angle > 0) {
        compute_angle_and_ratio(game, &local_28, &local_2C, scale_in, factor, static_cast<float>(first_angle) / 100.0f);
        output->f10[1u] = local_2C;
    } else {
        const float other = static_cast<float>(record->f10);
        output->f10[1u] = psp_mul(factor, psp_mul(factor, other * 980.0f));
    }
    const float scale = get_inverse_percentage(game, percentage);
    const bool spline = mode == 1 || mode == 2;
    bool vectors_from_floats = false;
    if (spline) {
        const s32 high = record->f14;
        if (high > 0) {
            const s32 second_angle = record->f16;
            if (second_angle > 0) {
                compute_root_scaled_coefficients(game, &local_10, &local_14, &local_18, &local_1C, &local_20, &local_24, scale_in, output->f10[1u], factor, static_cast<float>(high) / 100.0f, static_cast<float>(second_angle) / 100.0f);
                local_0 = local_20;
                local_4 = local_24;
                local_8 = local_10;
                local_C = local_18;
                vectors_from_floats = true;
            }
        }
    }
    if (!vectors_from_floats) {
        convert_four_bytes_to_floats(game, &local_0, &local_8, &local_4, &local_C, record->f4, record->f5, record->f6, record->f7);
    }
    scale_two_float_pairs(game, &local_0, &local_8, &local_4, &local_C, factor, scale);
    if (g_08CDE655 != 0u) {
        output->f18 = local_0;
        output->f1C = local_8;
        output->f20 = local_4;
        output->f24 = local_C;
    } else {
        solve_curve_coefficients(game, address_of(output->f18), address_of(output->f1C), address_of(output->f20), local_0, local_8, local_4, local_C);
    }
    if (vectors_from_floats) {
        local_0 = local_20;
        local_4 = local_24;
        local_8 = local_14;
        local_C = local_1C;
    } else {
        convert_four_bytes_to_floats(game, &local_0, &local_8, &local_4, &local_C, record->f8, record->f9, record->fA, record->fB);
    }
    scale_two_float_pairs(game, &local_0, &local_8, &local_4, &local_C, factor, scale);
    if (g_08CDE655 != 0u) {
        output->f28 = local_0;
        output->f2C = local_8;
        output->f30 = local_4;
        output->f34 = local_C;
    } else {
        solve_curve_coefficients(game, address_of(output->f28), address_of(output->f2C), address_of(output->f30), local_0, local_8, local_4, local_C);
    }
    output->f38 = 0.0f;
    output->f50 = 0.0f;
    output->f5C = 0u;
    output->f38 = psp_mul(psp_mul(static_cast<float>(record->f1), 10.0f), 9.8f);
    const u32 second_byte = record->f2;
    output->f3C[0u] = psp_mul(psp_mul(static_cast<float>(second_byte), 10000.0f), 9.8f);
    output->f48 = psp_mul(psp_mul(static_cast<float>(record->fD), 10.0f), 9.8f);
}

// get_slot_by_row_and_column(this, row, column) -> &this->slots[table[row / 2][column]] (slots of 0x268 bytes at
// +0x4A8; the byte table, rows of 0x18, at +0x1318).
GT_FUNCTION(0x0894268Cu, get_slot_by_row_and_column, Word, (Game &game, Ptr<CarRecord> self, u32 a1, u32 column)) {
    const auto row = static_cast<u32>(static_cast<s32>(a1) >> 1);
    const u32 slot = u8_at(game, self + row * 0x18u + column + 0x1318u);
    return self + slot * 0x268u + 0x4A8u;
}

} // namespace gt::game
