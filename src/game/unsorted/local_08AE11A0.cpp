// Functions that share the helpers of this file.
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
    func_08AEB808(game);
    const u32 count = word(game, 0x08D4069Cu);
    Frame scratch(game, (count * 4u + 0xFu) & ~0xFu);
    const u32 collected = call_address(game, collect, {scratch.at(0u), key_is_object ? self : 0u, 0u}).v0;
    func_08AEB82C(game);
    const float high = float_at(game, high_at);
    float value = high;
    if (value_in < high) {
        const float low = float_at(game, low_at);
        value = value_in < low ? low : value_in;
    }
    low_word_before(game, high_half(scale_at));
    const u32 integer = static_cast<u32>(truncated_word(psp_mul(value, float_at(game, scale_at))));
    func_08AE0F64(game, scratch.at(0u), static_cast<s32>(collected), integer, second);
    scratch.close();
    context.fpr[21] = float_at(game, frame.at(0x24u));
    context.fpr[20] = float_at(game, frame.at(0x20u));
}

} // namespace

// Builds the keyed scratch list for this object and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE11A0u, func_08AE11A0, Void, (Game &game, u32 self, float value_in, float second)) {
    scaled_parameter(game, self, value_in, second, 0x08ADE328u, true, true, 0x08CB60C4u, 0x08CB60C8u, 0x08CB60CCu);
}

// Builds the keyed scratch list for this object and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE1338u, func_08AE1338, Void, (Game &game, u32 self, float value_in, float second)) {
    scaled_parameter(game, self, value_in, second, 0x08ADE3A8u, true, true, 0x08CB60D0u, 0x08CB60D4u, 0x08CB60D8u);
}

// Builds the keyed scratch list for this object and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE160Cu, func_08AE160C, Void, (Game &game, u32 self, float value_in, float second)) {
    scaled_parameter(game, self, value_in, second, 0x08ADE4ACu, true, true, 0x08CB60E8u, 0x08CB60ECu, 0x08CB60F0u);
}

// Builds the unkeyed scratch list and passes the clamped, scaled value to the entries call.
GT_FUNCTION(0x08AE1794u, func_08AE1794, Void, (Game &game, float value_in, float second)) {
    scaled_parameter(game, 0u, value_in, second, 0x08ADE2B4u, false, false, 0x08CB60F4u, 0x08CB60F8u, 0x08CB60FCu);
}

} // namespace gt::game
