// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void set_unit_axes_r18(Game &game, u32 matrix) {
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put_float(game, matrix + offset, offset % 0x14u == 0u ? 1.0f : 0.0f);
    put_float(game, matrix + 0x3Cu, 1.0f);
}

} // namespace

// Builds the destination matrix (argument 1) from the camera-like state (argument 0): when the byte at +0x35 is set, resets it,
// advances the angle at +0x10 and fixes the other parameters, else runs 0x08921584; then applies two transforms of the state.
GT_FUNCTION(0x08924690u, func_08924690, Void, (Game &game, u32 state, u32 out)) {
    Frame frame(game, 0x70u);
    const u32 matrix = frame.at(0u);
    const u32 animated = u8_at(game, state + 0x35u);
    if (animated == 0u) {
        func_08921584(game, state);
    } else {
        put_float(game, out + 0x28u, 1.0f);
        put_float(game, out, 1.0f);
        put_float(game, out + 0x14u, 1.0f);
        for (const u32 offset : {0x10u, 0x20u, 0x4u, 0x24u, 0x8u, 0x18u}) put(game, out + offset, 0u);
        const float pi = float_of(0x40490FDBu);
        const float two_pi = float_of(0x40C90FDBu);
        const float angle = float_at(game, state + 0x10u) + float_of(0x3BA3D70Au);
        put_float(game, state + 0x10u, angle);
        if (pi < angle) {
            put_float(game, state + 0x10u, angle - two_pi);
        } else if (angle < -pi) {
            put_float(game, state + 0x10u, angle + two_pi);
        }
        put_float(game, state + 0xCu, float_of(0xBECAD962u));
        put_float(game, state + 0x20u, 0.5f);
        put_float(game, state + 0x2Cu, float_of(0x40733333u));
        put_float(game, state + 0x30u, 58.0f);
    }
    put_float(game, matrix + 0x34u, float_of(0x3F19999Au));
    set_unit_axes_r18(game, matrix);
    put(game, matrix + 0x30u, 0u);
    put(game, matrix + 0x38u, 0u);
    func_08B4E9D4(game, out, matrix);
    func_08B4F3B0(game, out, float_at(game, state + 0x10u));
    func_08B4F2E4(game, out, float_at(game, state + 0xCu));
    func_08B4F47C(game, out, float_at(game, state + 0x14u));
    put(game, matrix + 0x30u, word(game, state + 0x1Cu));
    put(game, matrix + 0x34u, word(game, state + 0x20u));
    put(game, matrix + 0x38u, word(game, state + 0x2Cu));
    set_unit_axes_r18(game, matrix);
    func_08B4E9D4(game, out, matrix);
    put(game, out + 0x70u, word(game, state + 0x30u));
}

} // namespace gt::game
