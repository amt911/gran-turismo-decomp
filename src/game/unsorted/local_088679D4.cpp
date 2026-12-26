// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void put_signed_byte(Runtime &rt, u32 address, s32 value) {
    put8(rt, address, static_cast<u8>(static_cast<u32>(value)));
}

} // namespace

// --- 0x088679D4 --------------------------------------------------------------------------------------------------------------
// (self = a0, point = a1 a float[3], text = a2, out = a3, f12 = f29, f13 = f24, f14 = f26): transforms the point through
// self's two matrices at +0x4390 / +0x4290, sets the graphics state block (0x08CF68E8) up for a text run and walks the
// text, one byte per glyph, until the accumulated width passes 10.7; the four bytes -0x1E/-0x80/-0xA6/0 go where the run
// overflowed and the run is handed to 0x08A4DB50(self's state, the transformed point, f12 = the width).
GT_FUNCTION(0x088679D4u, func_088679D4, Void, (Game &game, u32 self, u32 point, u32 text, float arg12, float arg13, float arg14)) {
    Frame frame(game, 0x90u);
    constexpr float kZero = 0.0f;
    const auto trunc_w_s = [&](float value) { return static_cast<s32>(truncated_word(value)); };  // trunc.w.s
    if (arg13 <= kZero) return;  // c.le.s f13, f23 (unordered counts); bc1t: v0 stays the caller's
    const float point_y = float_at(game, point + 4u) + float_of(0x3FC00000u) /* 1.5 */;
    put_float(game, frame.at(0u), float_at(game, point + 0u));
    put_float(game, frame.at(4u), point_y);
    put_float(game, frame.at(8u), float_at(game, point + 8u));
    put_float(game, frame.at(0xCu), float_of(0x3F800000u) /* 1.0 */);
    func_08B4A774(game, frame.at(0x10u), self + 0x4390u, frame.at(0u));
    func_08B4A774(game, frame.at(0u), self + 0x4290u, frame.at(0x10u));
    float y = float_at(game, frame.at(4u));
    const float x = float_at(game, frame.at(0u));
    const float depth = float_at(game, frame.at(8u));
    const float w = float_at(game, frame.at(0xCu));
    if (depth < kZero) return;  // c.lt.s f0, f23 (unordered counts); bc1t: v0 is the second transform's result
    func_08AFBEF4(game);
    func_08B54FB8(game, 0x6Fu);
    func_08B54FB8(game, 0x70u);
    func_08B54FB8(game, 0x6Cu);
    func_08B54FB8(game, 0x6Au);
    func_08B58874(game, 0x8002u);
    func_08B584B4(game, 0x400u);
    func_08B58AD0(game, 1u, 1u, 1u, 1u);
    const u32 first_state = word(game, 0x08CF68E8u);
    put_float(game, first_state + 4u, kZero);
    y = y / w;
    put_float(game, first_state + 0u, kZero);
    const u32 second_state = word(game, 0x08CF68E8u);
    put_float(game, second_state + 0xCu, float_of(0x43880000u) /* 272.0 */);
    put_float(game, second_state + 8u, float_of(0x43F00000u) /* 480.0 */);
    const u32 third_state = word(game, 0x08CF68E8u);
    put_float(game, third_state + 0x20u, arg14);
    put_float(game, third_state + 0x24u, arg14);
    func_08A4CE38(game, word(game, 0x08CF68E8u), float_of(0x3F4CCCCDu), float_of(0x3F53D3D4u), float_of(0x3F6FEFF0u), arg13);
    func_08A4CE60(game, word(game, 0x08CF68E8u), kZero, kZero, kZero, kZero);
    put_float(game, word(game, 0x08CF68E8u) + 0x5Cu, kZero);
    func_08A4CEB4(game, word(game, 0x08CF68E8u), kZero, kZero, kZero, arg13);
    const float across = x / w;  // f28 / f25, the transformed x
    const float half = float_of(0x3F000000u) /* 0.5 */;
    y = hot::psp_mul(y, half);
    const s32 base = trunc_w_s(arg12);
    const u32 state_60 = word(game, 0x08CF68E8u);
    put_float(game, state_60 + 0x60u, float_of(0x3F800000u) /* 1.0 */);
    y = half - y;
    y = hot::psp_mul(y, float_of(0x43880000u) /* 272.0 */);
    const u32 state = word(game, 0x08CF68E8u);
    const s32 column = trunc_w_s(y) - base;
    const float left = static_cast<float>(column);
    put_float(game, state + 0x4Cu, left);
    put_float(game, state + 0x54u, left + float_of(0x42480000u) /* 50.0 */);
    float row = hot::psp_mul(across, half);
    row = row + half;
    row = hot::psp_mul(row, float_of(0x43F00000u) /* 480.0 */);
    const float cell = static_cast<float>(trunc_w_s(row)) - float_of(0x43480000u) /* 200.0 */;
    put_float(game, state + 0x48u, cell);
    put_float(game, state + 0x50u, cell + float_of(0x43C80000u) /* 400.0 */);
    const u32 byte_state = word(game, 0x08CF68E8u);
    put8(game, byte_state + 0x58u, 9u);
    put(game, byte_state + 0x58u, word(game, byte_state + 0x58u) | 0x100u);
    float width = kZero;
    const float limit = float_of(0x412B3333u) /* 10.7 */;
    const float advance = float_of(0x3F333333u) /* 0.7 */;
    const float wide = float_of(0x3F800000u) /* 1.0 */;
    u32 cursor = text;
    u32 output = frame.at(0x10u);  // a3 = s1: the asm overwrites the out argument with the frame temporary (08867BC4)
    for (;;) {
        const s32 glyph = s8_at(game, cursor);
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
            func_08A4DB50(game, word(game, 0x08CF68E8u), frame.at(0x10u));
            return;
        }
        put8(game, output, static_cast<u32>(static_cast<u8>(glyph)));
        ++output;
    }
}

} // namespace gt::game
