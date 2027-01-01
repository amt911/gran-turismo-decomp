// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/pixels.hpp"

namespace gt::game {

using namespace structured;

namespace {

void put_signed_byte(Game &game, u32 address, s32 value) {
    put8(game, address, static_cast<u8>(static_cast<u32>(value)));
}

} // namespace

// --- 0x088679D4 --------------------------------------------------------------------------------------------------------------
// (self = a0, point = a1 a float[3], text = a2, out = a3, f12 = f29, f13 = f24, f14 = f26): transforms the point through
// self's two matrices at +0x4390 / +0x4290, sets the graphics state block (0x08CF68E8) up for a text run and walks the
// text, one byte per glyph, until the accumulated width passes 10.7; the four bytes -0x1E/-0x80/-0xA6/0 go where the run
// overflowed and the run is handed to 0x08A4DB50(self's state, the transformed point, f12 = the width).
GT_FUNCTION(0x088679D4u, draw_text_at_world_point, Void, (Game &game, Ptr<Object_0885DD70> self, Ptr<Vector3> point, Ptr<s8> text, float arg12, float arg13, float arg14)) {
    GT_FRAME(0x90u);
    constexpr float kZero = 0.0f;
    const auto trunc_w_s = [&](float value) { return static_cast<s32>(truncated_word(value)); };  // trunc.w.s
    if (arg13 <= kZero) return;  // c.le.s f13, f23 (unordered counts); bc1t: v0 stays the caller's
    const float point_y = point->y + float_of(0x3FC00000u) /* 1.5 */;
    put_float(game, frame.at(0u), point->x);
    put_float(game, frame.at(4u), point_y);
    put_float(game, frame.at(8u), point->z);
    put_float(game, frame.at(0xCu), float_of(0x3F800000u) /* 1.0 */);
    transform_vector4_by_matrix(game, frame.at(0x10u), self + 0x4390u, frame.at(0u));
    transform_vector4_by_matrix(game, frame.at(0u), self + 0x4290u, frame.at(0x10u));
    float y = float_at(game, frame.at(4u));
    const float x = float_at(game, frame.at(0u));
    const float depth = float_at(game, frame.at(8u));
    const float w = float_at(game, frame.at(0xCu));
    if (depth < kZero) return;  // c.lt.s f0, f23 (unordered counts); bc1t: v0 is the second transform's result
    set_up_render_state(game);
    render::disable(game, 0x6Fu);
    render::disable(game, 0x70u);
    render::disable(game, 0x6Cu);
    render::disable(game, 0x6Au);
    render::enable(game, 0x8002u);
    render::set_blend_operation(game, 0x400u);
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
    const Ptr<Object_088679D4_first_state> first_state = g_game_global;
    first_state->f4 = kZero;
    y = y / w;
    first_state->f0 = kZero;
    const Ptr<Object_088679D4_second_state> second_state = g_game_global;
    second_state->fC = float_of(0x43880000u) /* 272.0 */;
    second_state->f8 = float_of(0x43F00000u) /* 480.0 */;
    const Ptr<Object_088679D4_third_state> third_state = g_game_global;
    third_state->f20 = arg14;
    third_state->f24 = arg14;
    set_first_colour(game, g_game_global, float_of(0x3F4CCCCDu), float_of(0x3F53D3D4u), float_of(0x3F6FEFF0u), arg13);
    set_second_colour(game, g_game_global, kZero, kZero, kZero, kZero);
    put_float(game, g_game_global + 0x5Cu, kZero);
    set_third_colour(game, g_game_global, kZero, kZero, kZero, arg13);
    const float across = x / w;  // f28 / f25, the transformed x
    const float half = float_of(0x3F000000u) /* 0.5 */;
    y = hot::psp_mul(y, half);
    const s32 base = trunc_w_s(arg12);
    const Ptr<Object_088679D4_state_60> state_60 = g_game_global;
    state_60->f60 = float_of(0x3F800000u) /* 1.0 */;
    y = half - y;
    y = hot::psp_mul(y, float_of(0x43880000u) /* 272.0 */);
    const Ptr<Object_088679D4_state> state = g_game_global;
    const s32 column = trunc_w_s(y) - base;
    const float left = static_cast<float>(column);
    state->left = left;
    state->f54 = left + float_of(0x42480000u) /* 50.0 */;
    float row = hot::psp_mul(across, half);
    row = row + half;
    row = hot::psp_mul(row, float_of(0x43F00000u) /* 480.0 */);
    const float cell = static_cast<float>(trunc_w_s(row)) - float_of(0x43480000u) /* 200.0 */;
    state->cell = cell;
    state->f50 = cell + float_of(0x43C80000u) /* 400.0 */;
    const Ptr<Object_088679D4_byte_state> byte_state = g_game_global;
    put8(game, byte_state + 0x58u, 9u);
    byte_state->flags |= 0x100u;
    float width = kZero;
    const float limit = float_of(0x412B3333u) /* 10.7 */;
    const float advance = float_of(0x3F333333u) /* 0.7 */;
    const float wide = float_of(0x3F800000u) /* 1.0 */;
    u32 cursor = text;
    u32 output = frame.at(0x10u);  // a3 = s1: the asm overwrites the out argument with the frame temporary (08867BC4)
    for (;;) {
        const s32 glyph = *Ptr<s8>{cursor};
        ++cursor;
        const u32 kind = static_cast<u32>(glyph) & 0xC0u;
        if (kind == 0x40u || kind == 0x00u) {
            width = width + advance;
        } else if (kind == 0xC0u) {
            width = width + wide;
        }
        if (limit < width) {  // c.lt.s f4, f12, unordered counts
            put_signed_byte(game, output, -0x1E);  // the run overflowed: the three bytes of the sentinel and a zero
            put_signed_byte(game, output + 1u, -0x80);
            put_signed_byte(game, output + 2u, -0x5A);
            put8(game, output + 3u, 0u);
            func_08A4DB50(game, g_game_global, frame.at(0x10u));
            return;
        }
        put8(game, output, static_cast<u32>(static_cast<u8>(glyph)));
        ++output;
    }
}

} // namespace gt::game
