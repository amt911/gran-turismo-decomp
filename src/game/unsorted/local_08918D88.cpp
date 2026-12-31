// Functions that share the helpers of this file.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0895.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// 0x08918D88 (a1 = the destination, a2 = the source): the flags word at the destination's +0x9C is rebuilt — 0x4000 when the source's
// +0x10 float is positive, 0x2000 for +0xC, 0x1000 for +0x24, and 0x100 / 0x200 / 0x400 for the source word's 0x2000 / 0x4000 / 0x8000 —
// then +0x80 takes trunc(+0x1C * [0x08C8A884]) (eight times that when +0x1C is below one), and +0xB4 / +0xB8 / +0x94 take the source's
// +0x18 / +0x14 / +0x20 floats.
GT_FUNCTION(0x08918D88u, apply_shot_settings, Void, (Game &game, Ptr<Object_08918B40>, Ptr<Object_08918D88_1> destination, Ptr<Object_08918D88_2> source)) {
    const auto truncated = [](float value) { return std::bit_cast<float>(static_cast<u32>(trunc_w_s(value))); };
    const auto set = [&](u32 bit) { destination->flags |= bit; };
    destination->flags = 0u;
    const float zero = 0.0f;
    float working_value = source->f10;
    if (zero < working_value) destination->flags = 0x4000u;
    working_value = source->fC;
    if (zero < working_value) set(0x2000u);
    working_value = source->f24;
    if (zero < working_value) set(0x1000u);
    static constexpr u32 tests[3][2] = {{0x2000u, 0x100u}, {0x4000u, 0x200u}, {0x8000u, 0x400u}};
    for (const auto &test : tests) {
        if ((source->flags & test[0]) != 0u) set(test[1]);
    }
    const float global_scale = g_global_scale;
    working_value = hot::psp_mul(source->f1C, global_scale);
    destination->f80 = truncated(working_value);
    working_value = std::bit_cast<float>(0x3F800000u);
    const float source_factor = source->f1C;
    if (source_factor < working_value) {
        working_value = hot::psp_mul(global_scale, std::bit_cast<float>(0x41000000u));
        destination->f80 = truncated(working_value);
    }
    destination->fB4 = source->f18;
    destination->fB8 = source->f14;
    destination->f94 = source->f20;
}

// 0x0895FE5C (a0 = the destination): the table at 0x08CDE508 fills the floats — its signed byte +0x1E0 (/100 -> +0x3A8), the difference of
// byte +0x1E1 and it (/100 -> +0x3AC), byte +0x1E2 (/100 -> +0x3B0), 1 / (0.2778 * (byte +0x167 or 50)) -> +0x3B4, bytes +0x161 / +0x162
// (/100 -> +0x3B8 / +0x3BC), and bytes +0x131 (pi/180 -> +0x3C8), +0x132 / +0x133 (0.01 -> +0x3C0 / +0x3C4).
GT_FUNCTION(0x0895FE5Cu, load_scaled_table_values, Void, (Game &game, Ptr<World> self)) {
    const Ptr<Object_0895FE5C_table> table = &g_settings_table;
    const auto as_float = [](u32 bits) { return static_cast<float>(static_cast<s32>(bits)); };
    float conversion_factor = std::bit_cast<float>(0x42C80000u); // 100
    float speed_kmh = std::bit_cast<float>(0x42480000u); // 50
    const float percent_scale = std::bit_cast<float>(0x3C23D70Au); // 0.01
    float field_value = as_float(sext(table->f1E0, 8)) / conversion_factor;
    self->f3A8 = field_value;
    const u32 first = sext(table->f1E0, 8);
    field_value = as_float(u32(table->f1E1) - first) / conversion_factor;
    self->quadratic = field_value;
    field_value = as_float(table->f1E2) / conversion_factor;
    self->linear = field_value;
    const float percent_divisor = conversion_factor;
    if (table->speed_kmh != 0u) speed_kmh = as_float(table->speed_kmh);
    const float speed_per_second = hot::psp_mul(speed_kmh, std::bit_cast<float>(0x3E8E38E4u));
    field_value = std::bit_cast<float>(0x3F800000u) / speed_per_second;
    self->multiplier = field_value;
    conversion_factor = std::bit_cast<float>(0x3C8EFA35u); // pi / 180
    field_value = as_float(table->f161) / percent_divisor;
    self->axle_blend[0u] = field_value;
    field_value = as_float(table->f162) / percent_divisor;
    self->axle_blend[1u] = field_value;
    const u32 answer = table->f131;
    field_value = hot::psp_mul(as_float(answer), conversion_factor);
    self->full_value = field_value;
    field_value = hot::psp_mul(as_float(table->f132), percent_scale);
    self->steer_factor[0u] = field_value;
    field_value = hot::psp_mul(as_float(table->f133), percent_scale);
    self->steer_factor[1u] = field_value;
}

} // namespace gt::game
