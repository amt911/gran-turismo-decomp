// Functions that share the helpers of this file.
#include "gt/types/0892.hpp"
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
GT_FUNCTION(0x08924690u, Class_08CC6000_build_camera_matrix, Void, (Game &game, Ptr<Object_08920468> state, Ptr<Object_08924690_1> out)) {
    GT_FRAME(0x70u);
    const u32 matrix = frame.at(0u);
    const u32 animated = state->animated;
    if (animated == 0u) {
        update_from_input(game, state);
    } else {
        out->f28 = 1.0f;
        out->f0 = 1.0f;
        out->f14 = 1.0f;
        for (const u32 offset : {0x10u, 0x20u, 0x4u, 0x24u, 0x8u, 0x18u}) put(game, out + offset, 0u);
        const float pi = float_of(0x40490FDBu);
        const float two_pi = float_of(0x40C90FDBu);
        const float angle = state->pitch + float_of(0x3BA3D70Au);
        state->pitch = angle;
        if (pi < angle) {
            state->pitch = angle - two_pi;
        } else if (angle < -pi) {
            state->pitch = angle + two_pi;
        }
        state->yaw = float_of(0xBECAD962u);
        state->translation_y = 0.5f;
        state->speed = float_of(0x40733333u);
        state->f30 = 58.0f;
    }
    put_float(game, matrix + 0x34u, float_of(0x3F19999Au));
    set_unit_axes_r18(game, matrix);
    put(game, matrix + 0x30u, 0u);
    put(game, matrix + 0x38u, 0u);
    func_08B4E9D4(game, out, matrix);
    rotate_about_y(game, out, state->pitch);
    rotate_about_x(game, out, state->yaw);
    rotate_about_z(game, out, state->drift);
    put(game, matrix + 0x30u, bits(state->translation_x));
    put(game, matrix + 0x34u, bits(state->translation_y));
    put(game, matrix + 0x38u, bits(state->speed));
    set_unit_axes_r18(game, matrix);
    func_08B4E9D4(game, out, matrix);
    out->f70 = bits(state->f30);
}

} // namespace gt::game
