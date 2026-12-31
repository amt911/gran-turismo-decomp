// Functions from 08950000 on, in address order.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// The pair at +0x750 of the car state moves towards +0x534 / +0x538: a linear interpolation by the factors at 0x08CDE09C / 0x08CDE098.
GT_FUNCTION(0x089503E0u, smooth_pedal_inputs, Void, (Game &game, Ptr<Car> car)) {
    const Ptr<CarState> state = car->state;
    const float first_weight = g_pedal_first_weight;
    const float second_weight = g_pedal_second_weight;
    const float first = hot::psp_mul(state->throttle_input, first_weight) + hot::psp_mul(state->smoothed_first_pedal, 1.0f - first_weight);
    state->smoothed_first_pedal = first;
    const float second = hot::psp_mul(state->brake, second_weight) + hot::psp_mul(state->smoothed_brake, 1.0f - second_weight);
    state->smoothed_brake = second;
}

// Remaps the two bytes at +0x168 through an 8-entry table.
GT_FUNCTION(0x089506D8u, remap_two_bytes, Void, (Game &game, Ptr<Object_089506D8> self)) {
    for (u32 i = 0; i != 0x2u; ++i) {
        u32 value = self->f168[i];
        if (value < 0x8u) value = table_byte_remap[value];
        self->f168[i] = static_cast<u8>(value);
    }
}

GT_FUNCTION(0x08950770u, func_08950770, Word, (Game &game, Ptr<Object_0893EB08> self)) {
    return self->f13 != 0u ? 1u : 0u;
}

// 0x08951280 (in = dst, out = src): three helpers on two 0x110-byte stack blocks, then 0x089511BC on the second with a2 = out.
GT_FUNCTION(0x08951280u, build_gear_table_from_parameters, Void, (Game &game, Ptr<Object_0893C2C0> in, Ptr<Object_089511BC_2> out)) {
    GT_FRAME(0x230u);
    GT_LOCAL(Object_0894BFA0, first, 0x110u);
    GT_LOCAL(Object_0893EB08, second, 0x20u);
    func_08958324(game, frame.at(0));
    build_engine_curve(game, &first, in, 0u, 0u);
    build_drivetrain_parameters(game, in, &second, pointer_cast<Object_0895077C_2>(&first));
    build_gear_table(game, pointer_cast<Object_089511BC>(&second), pointer_cast<Object_089511BC_1>(&first), out);
}

// build_power_and_gear_info(a0, a1, a2 = out, a3): a frame of 0x240 bytes holds two scratch objects (sp + 0 initialised by
// func_08958324, sp + 0x20 and sp + 0x110): func_08958324(sp); build_engine_curve(sp + 0x110, a0, 0, 0);
// build_drivetrain_parameters(a0, sp + 0x20, sp + 0x110, 0); build_power_torque_summary(sp + 0x110, a2, a3 or sp when a3 is zero);
// build_gear_table(sp + 0x20, sp + 0x110, a1); then the float at *a2 gets get_value_by_type(sp + 0x20) added (f0) and the
// sum is stored back; v0 = the sum truncated toward zero.
// Branches the routes do not take (checked against the asm by hand): a3 != 0 (the caller's own pointer instead of
// the frame).
GT_FUNCTION(0x08951304u, build_power_and_gear_info, Void, (Game &game, Ptr<Object_0893C2C0> in, Ptr<Object_089511BC_2> out, Ptr<Object_08948D04_1> result, u32 extra)) {
    GT_FRAME(0x240);
    const u32 extra_or_frame = extra != 0u ? extra : frame.at(0u);
    GT_LOCAL(Object_0893EB08, second_scratch, 0x20u);
    GT_LOCAL(Object_0894BFA0, first_scratch, 0x110u);
    func_08958324(game, frame.at(0u));
    build_engine_curve(game, &first_scratch, in, 0u, 0u);
    build_drivetrain_parameters(game, in, &second_scratch, pointer_cast<Object_0895077C_2>(&first_scratch));
    build_power_torque_summary(game, &first_scratch, result, extra_or_frame);
    build_gear_table(game, pointer_cast<Object_089511BC>(&second_scratch), pointer_cast<Object_089511BC_1>(&first_scratch), out);
    const float before = result->base_time;
    const float added = get_value_by_type(game, &second_scratch);
    result->base_time = before + added;
}

// 0x089513D8: two steps over four byte tables (0x08CDE0DC, 0x08CDE0D8, 0x08CDE0D4 and 0x08CDE0D0, one byte each): each byte divided
// by 100 as a float goes to one of four float arrays (0x08CDE0C0, 0x08CDE0B8, 0x08CDE0B0 and 0x08CDE0A8, 4-byte steps). Ends with v0 = the
// end sentinel 0x08CDE0DE, v1 = the last array pointer and f0 = the last value written.
GT_FUNCTION(0x089513D8u, load_percentage_tables, Void, (Game &game)) {
    const float hundred = std::bit_cast<float>(0x42C80000u);
    const u32 end = data_percentage_tables_end;
    Ptr<u8> source_a = table_percentage_source_a;
    Ptr<u8> source_b = table_percentage_source_b;
    Ptr<u8> source_c = text_08CDE0D4;
    Ptr<u8> source_d = text_08CDE0D0;
    Ptr<float> out_a = table_drivetrain_threshold;
    Ptr<float> out_b = table_drivetrain_floor;
    Ptr<float> out_c = table_drivetrain_wheel_weight;
    Ptr<float> out_d = table_drivetrain_sense_weight;
    do {
        const float a = static_cast<float>(static_cast<s32>(*source_a)) / hundred;
        const float b = static_cast<float>(static_cast<s32>(*source_b)) / hundred;
        const float c = static_cast<float>(static_cast<s32>(*source_c)) / hundred;
        const float d = static_cast<float>(static_cast<s32>(*source_d)) / hundred;
        *out_a = a;
        *out_b = b;
        *out_c = c;
        *out_d = d;
        ++out_a;
        ++out_b;
        ++out_c;
        ++out_d;
        ++source_a;
        ++source_b;
        ++source_c;
        ++source_d;
    } while (source_a != end);
}

// Three parameters of entry entry_index of the byte tables at table_base + 0x1C8..0x1E4 (a car's settings): *a3 = 5 * byte +0x1C8
// thousandths (10 when 0), times the percentage byte +0x1E4 when it is neither 0 nor 100; *t0 = that * byte +0x1CC * 0.05,
// less half the signed byte +0x1E2 in units of 0.0254 when it is not 0 (bounded so the sum keeps 0.0254, and the result
// at least 0.0127); *a2, returned, = byte +0x1CA * 0.0254 * 0.05 plus *t0 before that adjustment.
GT_FUNCTION(0x089514A4u, compute_entry_dimensions, Void, (Game &game, Ptr<Object_0893C2C0> table_base, u32 entry_index, Ptr<float> total_out, Ptr<float> base_out, Ptr<float> part_out)) {
    const Ptr<Object_089514A4_entry> entry = entry_index + table_base;
    const float inch = std::bit_cast<float>(0x3CD013A9u), twentieth = std::bit_cast<float>(0x3D4CCCCDu);
    const u32 steps = entry->step_count * 5u;
    const float units = steps == 0u ? 10.0f : static_cast<float>(static_cast<s32>(steps));
    const float base = hot::psp_mul(units, std::bit_cast<float>(0x3A83126Fu));
    *base_out = base;
    const float width = static_cast<float>(entry->f1CC);
    const float extra = hot::psp_mul(hot::psp_mul(static_cast<float>(entry->extra_length), inch), twentieth);
    const float part = hot::psp_mul(hot::psp_mul(base, width), twentieth);
    *part_out = part;
    *total_out = extra + part;
    const auto shift = s32(entry->shift);
    if (shift != 0) {
        float half = hot::psp_mul(hot::psp_mul(static_cast<float>(shift), inch), 0.5f);
        if (extra + half < inch) half = inch - extra;
        const float floor = std::bit_cast<float>(0x3C5013A9u);
        const float adjusted = *part_out - half;
        *part_out = adjusted < floor ? floor : adjusted;
    }
    const u32 percent = entry->f1E4;
    if (percent != 0u && percent != 100u)
        *base_out = hot::psp_mul(*base_out, static_cast<float>(static_cast<s32>(percent)) / 100.0f);
}

// Templates of their families (the members are the batch 150 rows below).
GT_FUNCTION(0x089518F4u, func_089518F4, Void, (Game &game, Ptr<u16> destination, u32 value)) {
    *destination = static_cast<u16>(value);
}

// Batch 150 rows (tools.family_rows).
GT_FUNCTION(0x08951904u, func_08951904, Void, (Game &game, Ptr<Object_08951904> self, u32 value)) {
    self->f2 = static_cast<u16>(value);
}

// 0x08951914 (self = object): the halfword at +0 gets 1 through 0x089518F4, then a tail call of 0x08951904 sets the one at +2.
GT_FUNCTION(0x08951914u, set_both_halfwords, Void, (Game &game, Ptr<u16> self)) {
    GT_FRAME(0x10u);
    func_089518F4(game, self, 1u);
    frame.close();
    func_08951904(game, pointer_cast<Object_08951904>(self), 1u);
}

// 0x08951944 (a0 = output record, a1 = parameter bytes): decodes the parameter block into the record.
//   +0 / +4 / +8       flag byte and two durations: 0 / 1.0f / 1.0f when byte 3 or 4 is zero or byte 4 is 100,
//                      else 1 and byte 4 / byte 5 over 100.0f (byte 5 zero repeats the byte 4 value).
//   +0xC..+0x14        flag byte = 1 when byte 2 and the halfword at byte 0 are non-zero; byte 0 / 1000.0f and
//                      byte 1 * 0.027777778f in that case, else 0 / 0.
//   +0x18, +0x1C..     boolean "any of bytes 6, 7, 8" and three of them * 0.01f.
//   +0x28..+0x3C       byte 9 as a word, byte 0xC as a word, bytes 0xA/0xB/0xD/0xE * 0.01f.
//   +0x40..+0x4C       byte 0x2E != 0 and bytes 0x2F/0x30/0x31 as floats.
//   +0x50..+0x60       byte 0x33 != 0 && byte 0x32 < byte 0x33; 0x32 and 0x33 * 10 * 0.2777778f; 0x34 and 0x35
//                      * 10 * 0.1f.
//   +0x64..+0x6C       byte 0x3A < byte 0x3B and both * 10 * 0.2777778f.
//   +0x70..+0x9C       two passes of two 12-byte angle blocks: the signed halfwords at 0x3C/0x40/0x44 and
//                      0x48/0x4C/0x50 of a1 + 2 * i, * pi/180, at a0 + 4 * i (stride 4, each pass fills 0x14 bytes).
//   +0xA0..+0xAC       byte 0xD of the table at 0x08CDE230, 15 * its byte 0x1CF * pi/180, and bytes 0x10/0x11
//                      (each != 0) as two booleans.
//   +0xAC..+0x10C      two passes of a fixed 10-field block (bytes 0x14..0x26 * 0.01f, stride 8 and 4); bytes
//                      0x28 and 0x2A of a1 + i: 0 writes 0 / 0 / 0 at +0xFC (byte, stride 1) / +0x100 / +0x108, else 1 at
//                      +0xFC and (below 100: * 0.01f, else 1.0f) at +0x100, and at +0x108 the same for byte 0x2A, the
//                      +0x28 value when byte 0x2A is zero and 1.0f when it is 100 or more.
// v0 is the byte 0x2A of the last pass (0 when that pass's byte 0x28 or 0x2A was zero), v1 the last "below 100" test
// (1 unless that byte 0x2A was 100 or more). No frame and no callee.
GT_FUNCTION(0x08951944u, decode_parameter_block, Void, (Game &game, Ptr<Object_08951944> out, Ptr<Object_08951944_1> in)) {
    const float kOne = std::bit_cast<float>(0x3F800000u);              // 1.0f
    const float kHundredth = std::bit_cast<float>(0x3C23D70Au);        // 0.01f, the asm's own rounding
    const float kTenth = std::bit_cast<float>(0x3DCCCCCDu);            // 0.1f
    const float kThirtySixth = std::bit_cast<float>(0x3CE38E3Au);      // 0.027777778f (one ulp over 1/36)
    const float kTenThirtySixths = std::bit_cast<float>(0x3E8E38E4u);  // 0.2777778f
    const float kRadians = std::bit_cast<float>(0x3C8EFA35u);          // 0.017453292f

    bool scaled = false;
    if (in->f3 != 0u) {
        const u32 fourth = in->f4;
        if (fourth != 0u && fourth != 100u) {
            const float per_hundred = static_cast<float>(fourth) / 100.0f;
            out->f0 = 1u;
            out->per_hundred = per_hundred;
            const u32 fifth = in->f5;
            // Byte 5 zero leaves the byte 4 value in $f1: the same number is stored at +8.
            out->fifth_ratio = fifth != 0u ? static_cast<float>(fifth) / 100.0f : per_hundred;
            scaled = true;
        }
    }
    if (!scaled) {
        out->f0 = 0u;
        out->per_hundred = kOne;
        out->fifth_ratio = kOne;
    }

    if (in->f2 != 0u && in->f0 != 0u) {
        out->fC = 1u;
        out->f10 = static_cast<float>(u8_at(game, in)) / 1000.0f;
        out->f14 = static_cast<float>(u8_at(game, in + 1u)) * kThirtySixth;
    } else {
        out->fC = 0u;
        out->f10 = 0.0f;
        out->f14 = 0.0f;
    }

    out->f18 = 0u;
    out->f1C[0u] = 0.0f;
    out->f20 = 0u;
    out->f24 = 0u;
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 factor = in->factors[index];
        if (factor == 0u) continue;
        out->f18 = 1u;
        out->f1C[index] = static_cast<float>(factor) * kHundredth;
    }

    out->f28 = in->f9;
    out->f2C = static_cast<float>(in->fA) * kHundredth;
    out->f30 = static_cast<float>(in->fB) * kHundredth;
    out->f34 = in->fC;
    out->f38 = static_cast<float>(in->fD) * kHundredth;
    out->f3C = static_cast<float>(in->fE) * kHundredth;
    out->f40 = in->f2E != 0u ? 1u : 0u;
    out->f44 = static_cast<float>(in->f2F);
    out->f48 = static_cast<float>(in->f30);
    out->f4C = static_cast<float>(in->f31);
    out->f5C = static_cast<float>(in->f34 * 10u) * kTenth;
    out->f60 = static_cast<float>(in->f35 * 10u) * kTenth;

    const u32 high = in->high;
    const u32 low = in->low;
    out->is_valid_range = high != 0u && low < high ? 1u : 0u;
    out->low_value = static_cast<float>(low * 10u) * kTenThirtySixths;
    out->high_value = static_cast<float>(high * 10u) * kTenThirtySixths;

    // First angle pass: a3 starts at a1 and moves 2 bytes per pass, a2 at a0 and 4 bytes per pass.
    for (u32 index = 0u; index < 2u; ++index) {
        out->f70[index] = static_cast<float>(in->f3C[index]) * kRadians;
        out->f78[index] = static_cast<float>(in->f40[index]) * kRadians;
        out->f80[index] = static_cast<float>(in->f44[index]) * kRadians;
    }

    out->f64 = 1u;
    const u32 before = in->f3A;
    const u32 after = in->after;
    if (!(before < after)) out->f64 = 0u;
    out->before_value = static_cast<float>(before * 10u) * kTenThirtySixths;
    out->f6C = static_cast<float>(after * 10u) * kTenThirtySixths;

    // Second angle pass: the same shape with the halfwords at 0x48 / 0x4C / 0x50 into 0x88 / 0x90 / 0x98.
    for (u32 index = 0u; index < 2u; ++index) {
        out->f88[index] = static_cast<float>(in->f48[index]) * kRadians;
        out->f90[index] = static_cast<float>(in->f4C[index]) * kRadians;
        out->f98[index] = static_cast<float>(in->f50[index]) * kRadians;
    }

    constexpr u32 kTable = data_tuning_config_table;
    out->fA0 = u8_at(game, kTable + 0xDu);
    out->fA4 = static_cast<float>(u8_at(game, kTable + 0x1CFu) * 15u) * kRadians;
    out->fA8 = in->f10 != 0u ? 1u : 0u;
    out->fA9 = in->f11 != 0u ? 1u : 0u;

    // The two final passes: t0 (the +0xFC byte) moves 1 byte per pass, a2 (the fields) 4 bytes, so each pass writes the
    // 0xAC..0xF4 block 8 bytes apart and its own flag byte.
    for (u32 index = 0u; index < 2u; ++index) {
        const Ptr<Object_08951944_source> source = in + index;
        const u32 target = out + 4u * index;
        float scale = kOne;
        constexpr u32 kSourceOffsets[10] = {0x14u, 0x16u, 0x18u, 0x1Au, 0x1Cu, 0x1Eu, 0x20u, 0x22u, 0x24u, 0x26u};
        for (u32 field = 0u; field < 10u; ++field) {
            put_float(game, target + 0xACu + 8u * field, static_cast<float>(u8_at(game, source + kSourceOffsets[field])) * kHundredth);
        }
        const u32 first = source->f28;
        if (first == 0u) {
            out->fFC[index] = 0u;
            out->f100[index] = 0.0f;
            out->f108[index] = 0.0f;
            continue;
        }
        if (first < 100u) scale = static_cast<float>(first) * kHundredth;
        out->fFC[index] = 1u;
        out->f100[index] = scale;
        const u32 second = source->f2A;
        if (second == 0u) {
            out->f108[index] = scale;
        } else if (second < 100u) {
            out->f108[index] = static_cast<float>(second) * kHundredth;
        } else {
            out->f108[index] = kOne;
        }
    }
}

// 0x08951F24: rebuilds a block of tunable globals from the byte configuration at 0x08CDE230; no argument register is read.
// Six factors (100 / (byte * 120), each capped at 1.0) go to the six-float table at 0x08CDE10C, then a set of
// percentage/degree conversions from the same block, two tables filled through 0x08951944 and four tacho/pedal helpers.
GT_FUNCTION(0x08951F24u, rebuild_tuning_globals, Void, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kConfig = data_tuning_config_table;
    constexpr u32 kFactors = data_tuning_factor_table;
    const float seconds = float_of(0x42700000u);    // 120.0
    const float hundred = float_of(0x42C80000u);    // 100.0
    const float one = float_of(0x3F800000u);        // 1.0
    const float percent = float_of(0x3C23D70Au);    // 0.01
    const float per_tenth = float_of(0x3E8E38E4u);  // 1 / 3.6
    const float degrees = float_of(0x3C8EFA35u);    // pi / 180
    const float tenth = float_of(0x3DCCCCCDu);      // 0.1

    put_float(game, kFactors + 0x00u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x14u)) * seconds));
    put_float(game, kFactors + 0x14u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x19u)) * seconds));
    put_float(game, kFactors + 0x04u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x15u)) * seconds));
    put_float(game, kFactors + 0x08u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x16u)) * seconds));
    put_float(game, kFactors + 0x0Cu, hundred / (static_cast<float>(u8_at(game, kConfig + 0x17u)) * seconds));
    put_float(game, kFactors + 0x10u, hundred / (static_cast<float>(u8_at(game, kConfig + 0x18u)) * seconds));
    for (const u32 slot : {0x00u, 0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u}) {
        if (one < float_at(game, kFactors + slot)) put_float(game, kFactors + slot, one);
    }

    // The speed limits: ten times the byte count, in km/h, with a floor of 2.7777 (10 / 3.6).
    const float floor_speed = float_of(0x4031C71Du);
    const float speed_a = static_cast<float>(u8_at(game, kConfig + 0x1C2u) * 10u) * per_tenth;
    const float speed_b = static_cast<float>(u8_at(game, kConfig + 0x1C3u) * 10u) * per_tenth;
    g_config_00_percent = static_cast<float>(u8_at(game, kConfig + 0x00u)) * percent;
    g_08CF3014 = static_cast<float>(u8_at(game, kConfig + 0x1C1u)) * percent;
    g_08CF2FEC = float_of(0x3DE3C879u);  // 0.1111
    g_08CF2FF0 = float_of(0x3E2AD65Bu);  // 0.1666
    g_08CF2FF4 = word(game, kFactors + 0x08u);
    g_08CF2FF8 = word(game, kFactors + 0x0Cu);
    g_08CF2FFC = word(game, kFactors + 0x10u);
    g_08CF3000 = word(game, kFactors + 0x14u);
    g_speed_a_clamped = speed_a < floor_speed ? floor_speed : speed_a;
    g_speed_b_clamped = speed_b < floor_speed ? floor_speed : speed_b;

    // A heading in radians (0 leaves a quarter turn there) and three more angles, the first at +0x1C7.
    const float heading = static_cast<float>(u8_at(game, kConfig + 0x1C6u)) * degrees;
    g_08CF3008 = static_cast<float>(u8_at(game, kConfig + 0x1C4u)) * percent;
    g_heading_angle = heading == 0.0f ? float_of(0x3F490FDBu) : heading;
    g_08CF300C = static_cast<float>(u8_at(game, kConfig + 0x1C7u)) * degrees;
    g_brake_slip_factor = static_cast<float>(g_tuning_tenths) * tenth;
    g_08CF2F88 = static_cast<float>(g_08CDE689) * tenth;
    g_08CF2F8C = static_cast<float>(g_08CDE688) * tenth;
    decode_parameter_block(game, &g_parameter_block_3, &g_decoded_parameter_block_1);
    decode_parameter_block(game, &g_parameter_block_2, &g_decoded_parameter_block_2);
    decode_parameter_block(game, &g_parameter_block_1, &g_decoded_parameter_block_3);

    g_config_1d0_degrees = static_cast<float>(u8_at(game, kConfig + 0x1D0u)) * degrees;
    g_config_1d1_degrees = static_cast<float>(u8_at(game, kConfig + 0x1D1u)) * degrees;
    g_config_1d2_degrees = static_cast<float>(u8_at(game, kConfig + 0x1D2u)) * degrees;
    // Two gears' ratio: 900 / (60 * byte * 8192), or the tiny constant when the byte is 0.
    const u32 teeth_5 = u8_at(game, kConfig + 0x1D5u);
    g_teeth_5_is_zero = teeth_5 == 0u
                                   ? float_of(0x39000000u)
                                   : float_of(0x44610000u) / (static_cast<float>(teeth_5 * 60u) * float_of(0x46000000u));
    const u32 teeth_6 = u8_at(game, kConfig + 0x1D6u);
    g_teeth_6_is_zero = teeth_6 == 0u
                                   ? float_of(0x39000000u)
                                   : float_of(0x44610000u) / (static_cast<float>(teeth_6 * 60u) * float_of(0x46000000u));

    g_08CF2F94 = static_cast<float>(u8_at(game, kConfig + 0x1DDu)) * float_of(0x393702D3u);
    g_08CF2F98 = static_cast<u8>(u8_at(game, kConfig + 0x1DCu));
    set_one_pole_filter(game, &g_one_pole_filter_0e, u8_at(game, kConfig + 0x0Eu), u8_at(game, kConfig + 0x0Fu));
    set_one_pole_filter(game, &g_one_pole_filter_10, u8_at(game, kConfig + 0x10u), u8_at(game, kConfig + 0x11u));
    set_one_pole_filter(game, &g_one_pole_filter_12, u8_at(game, kConfig + 0x12u), u8_at(game, kConfig + 0x13u));
    set_one_pole_filter(game, &g_one_pole_filter_2, u8_at(game, kConfig + 0x1E0u), u8_at(game, kConfig + 0x1E1u));
    set_one_pole_filter(game, &g_one_pole_filter_1, u8_at(game, kConfig + 0x1E4u), u8_at(game, kConfig + 0x1E5u));
}

// func_089588F0 with other constants:
GT_FUNCTION(0x089525C0u, func_089525C0, Word, (Game &game, Ptr<Object_089525C0> self)) {
    const u32 value = self->f8;
    return (u8_at(game, value + 0x4u) ^ 6u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x089525D4u, func_089525D4, Void, (Game &game, Ptr<Car> self, u32 mode)) {
    const Ptr<CarState> answer = self->state;
    answer->f5 = static_cast<u8>(mode);
}

// Field 0x5u of the object at +0x8.
GT_FUNCTION(0x089525E0u, func_089525E0, Word, (Game &game, Ptr<Object_089525E0> self)) {
    const Ptr<Object_089525E0_object> object = self->f8;
    return static_cast<u32>(object->f5);
}

} // namespace gt::game
