// Functions that share the helpers of this file.
#include "gt/functions/0895.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU's operations where both sides are not a number: the first one, made quiet, is the result, whatever order the host takes them in.
float add_first(float first, float second) { return std::isnan(first) ? first + first : first + second; }
float mul_first(float first, float second) { return std::isnan(first) ? first + first : psp_mul(first, second); }

} // namespace

// Picks a float by the kind byte of the record for self's index: 2 ramps by a value of the object at self+8, 3 is the record's
// +0xC unless a flag is set, 4 hands over to 0x08954F18 with half of `amount`; any other kind gives 0.
GT_FUNCTION(0x08958410u, func_08958410, Float, (Game &game, u32 self, u32 amount)) {
    Frame frame(game, 0x10u);
    const u32 index = u8_at(game, word(game, self + 0xCu) + 0x140Eu);
    const u32 record = index * 24u + 0x08CF3440u;
    const u32 kind = u8_at(game, record);
    if (kind == 2u) {
        const u32 object = word(game, self + 8u);
        const float high = float_at(game, record + 0x14u);
        const float current = float_at(game, object + 0x6C4u);
        if (high <= current) return float_at(game, record + 0xCu);
        const float low = float_at(game, record + 0x10u);
        if (!(low < current)) return 0.0f;
        return psp_mul(float_at(game, record + 0xCu), current - low) / (high - low);
    }
    if (kind == 4u) {
        frame.close();
        return func_08954F18(game, self, static_cast<u32>(static_cast<s32>(amount) >> 1));
    }
    if (kind != 3u) return 0.0f;
    const u32 result = func_08955300(game, self, amount);
    const u32 flag = u8_at(game, u8_at(game, result + 0xE9u) + 0x08CDE0E8u);
    return flag != 0u ? 0.0f : float_at(game, record + 0xCu);
}

// Has 0x08B2A0EC turn (hue, saturation, value) into three floats and packs them, x 255 and truncated, as bytes with 0xFF on top.
GT_FUNCTION(0x08B2A230u, func_08B2A230, Word, (Game &game, float hue, float saturation, float value)) {
    Frame frame(game, 0x20u);
    func_08B2A0EC(game, frame.at(0u), frame.at(4u), frame.at(8u), hue, saturation, value);
    const u32 first = truncated_word(psp_mul(float_at(game, frame.at(0u)), 255.0f));
    const u32 second = truncated_word(psp_mul(float_at(game, frame.at(4u)), 255.0f));
    const u32 third = truncated_word(psp_mul(float_at(game, frame.at(8u)), 255.0f));
    return (first & 0xFFu) | ((second & 0xFFu) << 8) | ((third & 0xFFu) << 16) | 0xFF000000u;
}

// 0x08B4E734(out, matrix) first; then adds the transposed 3x4 matrix times the vector at vector+0x30 to the four floats at out+0x30.
GT_FUNCTION(0x08B4E780u, func_08B4E780, Void, (Game &game, u32 out, u32 matrix, u32 vector)) {
    Frame frame(game, 0x10u);
    func_08B4E734(game, out, matrix);
    const float m0 = float_at(game, matrix), m1 = float_at(game, matrix + 4u), m2 = float_at(game, matrix + 8u);
    const float m3 = float_at(game, matrix + 0xCu), m4 = float_at(game, matrix + 0x10u), m5 = float_at(game, matrix + 0x14u);
    const float m6 = float_at(game, matrix + 0x18u), m7 = float_at(game, matrix + 0x1Cu), m8 = float_at(game, matrix + 0x20u);
    const float m9 = float_at(game, matrix + 0x24u), m10 = float_at(game, matrix + 0x28u), m11 = float_at(game, matrix + 0x2Cu);
    const float c0 = float_at(game, vector + 0x30u), c1 = float_at(game, vector + 0x34u), c2 = float_at(game, vector + 0x38u);
    const float o0 = float_at(game, out + 0x30u), o1 = float_at(game, out + 0x34u);
    const float o2 = float_at(game, out + 0x38u), o3 = float_at(game, out + 0x3Cu);
    const float x = add_first(add_first(add_first(mul_first(m0, c0), mul_first(m4, c1)), mul_first(m8, c2)), o0);
    const float y = add_first(add_first(add_first(mul_first(m1, c0), mul_first(c1, m5)), mul_first(c2, m9)), o1);
    const float z = add_first(add_first(add_first(mul_first(m2, c0), mul_first(c1, m6)), mul_first(c2, m10)), o2);
    const float w = add_first(o3, add_first(add_first(mul_first(c0, m3), mul_first(c1, m7)), mul_first(c2, m11)));
    put_float(game, out + 0x30u, x);
    put_float(game, out + 0x3Cu, w);
    put_float(game, out + 0x34u, y);
    put_float(game, out + 0x38u, z);
}

} // namespace gt::game
