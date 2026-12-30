// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

void scaled_parameter(Game &game, u32 self, float value_in, float second, u32 collect, bool key_is_object,
                      bool leave_is_object, u32 high_at, u32 low_at, u32 scale_at) {
    Frame frame(game, 0x30u);
    auto &context = (&game)->ctx;
    const SavedAndReloaded saved(game.rt, context, frame, {{30u, 0x14u}, {31u, 0x18u}, {16u, 0x10u}});
    put_float(game, frame.at(0x24u), float_argument(context, 9));
    put_float(game, frame.at(0x20u), float_argument(context, 8));
    call_enter_hook(game);
    const u32 count = g_entry_capacity;
    Frame scratch(game, (count * 4u + 0xFu) & ~0xFu);
    const u32 collected = call_address(game, collect, {scratch.at(0u), key_is_object ? self : 0u, 0u}).v0;
    call_leave_hook(game);
    const float high = float_at(game, high_at);
    float value = high;
    if (value_in < high) {
        const float low = float_at(game, low_at);
        value = value_in < low ? low : value_in;
    }
    low_word_before(game, high_half(scale_at));
    const u32 integer = static_cast<u32>(truncated_word(psp_mul(value, float_at(game, scale_at))));
    set_levels_over_time(game, scratch.at(0u), static_cast<s32>(collected), integer, second);
    scratch.close();
    context.fpr[21] = float_at(game, frame.at(0x24u));
    context.fpr[20] = float_at(game, frame.at(0x20u));
}

} // namespace

// Builds the keyed scratch list for this object and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE11A0u, set_keyed_scaled_parameter, Void, (Game &game, u32 self, float value_in, float second)) {
    scaled_parameter(game, self, value_in, second, 0x08ADE328u, true, true, table_08CB60C4, table_08CB60C8, data_keyed_scaled_parameter_1);
}

// Builds the keyed scratch list for this object and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE1338u, set_keyed_scaled_parameter_2, Void, (Game &game, u32 self, float value_in, float second)) {
    scaled_parameter(game, self, value_in, second, 0x08ADE3A8u, true, true, table_08CB60D0, table_08CB60D4, data_keyed_scaled_parameter_2);
}

// Builds the keyed scratch list for this object and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE160Cu, set_keyed_scaled_parameter_3, Void, (Game &game, u32 self, float value_in, float second)) {
    scaled_parameter(game, self, value_in, second, 0x08ADE4ACu, true, true, table_08CB60E8, table_08CB60EC, data_keyed_scaled_parameter_3);
}

// Builds the unkeyed scratch list and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE1794u, set_unkeyed_scaled_parameter, Void, (Game &game, float value_in, float second)) {
    scaled_parameter(game, 0u, value_in, second, 0x08ADE2B4u, false, false, table_08CB60F4, table_08CB60F8, data_unkeyed_scaled_parameter);
}

} // namespace gt::game
