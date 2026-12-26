// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x089106A4: fills five rows of 24 floats, 0x60 bytes apart from 0x08CE9FA8 (row r reads the signed bytes from 0x08CDD81C + 0x18 r). An entry is 0
// when its byte is below -99 (v0 then 1), else 0x08B84954(byte * 0.05 * 2.302585) and that call's f0 (v0 is the callee's).
GT_FUNCTION(0x089106A4u, func_089106A4, Void, (Game &game)) {
    float answer = 0.0f;
    float kept_f21 = 0.0f;
    float kept_f20 = 0.0f;
    Frame frame(game, 0x40u);
    kept_f21 = std::bit_cast<float>(0x3D4CCCCDu);
    kept_f20 = std::bit_cast<float>(0x40135D8Eu);
    for (u32 row = 0; row < 5; ++row) {
        u32 source = 0x08CDD81Cu + row * 0x18u;
        u32 entry = 0x08CE9FA8u + row * 0x60u;
        for (u32 column = 0; column < 0x18u; ++column) {
            const s32 value = static_cast<s32>(sext(u8_at(game, source), 8));
            ++source;
            answer = 0.0f;
            if (value >= -99) {
                const float next_f0 = static_cast<float>(value);
                const float next_f0_2 = next_f0 * kept_f21;
                const float next_f0_3 = next_f0_2 * kept_f20;
                {
                    const float result = func_08B84954(game, next_f0_3);
                    answer = result;
                }
            }
            put_float(game, entry, answer);
            entry += 4u;
        }
    }
}

// 0x0894C07C (a0 = the table, a1 = a 16-bit level, a2 = a row; f0 = the float): a piecewise curve. The row's signed halfword at +0xD4 is a step (limit) and
// its byte at +0xD8 a mode. Below the step a mode 1 row answers level * (level * [row + 0xF4]); mode 0 answers [row + 0xE4] - ((level - limit) * ((level -
// limit) * [row + 0xF4])); mode 2 answers ([row + 0xE4] * level) / limit; any other mode 0.0. From the step to three steps the answer is [row + 0xE4] +
// (((level - limit) * ((level - limit) * [row + 0xF4])) * -0.25); beyond that it is 0.0.
GT_FUNCTION(0x0894C07Cu, func_0894C07C, Float, (Game &game, u32 self, u32 a1, u32 index)) {
    const u32 level = sext(a1, 16);
    const u32 limit = sext(u16_at(game, self + (index << 1u) + 0xD4u), 16);
    const float scaled = static_cast<float>(static_cast<s32>(level));
    const u32 row = self + (index << 2u);
    if (static_cast<s32>(level) < static_cast<s32>(limit)) {
        const u32 mode = u8_at(game, self + index + 0xD8u);
        if (mode == 1u) {
            return hot::psp_mul(scaled, hot::psp_mul(scaled, float_at(game, row + 0xF4u)));
        }
        if (mode == 0u) {
            const float shifted = static_cast<float>(static_cast<s32>(level - limit));
            return float_at(game, row + 0xE4u) - hot::psp_mul(shifted, hot::psp_mul(shifted, float_at(game, row + 0xF4u)));
        }
        if (mode != 2u) {
            return 0.0f;
        }
        return hot::psp_mul(float_at(game, row + 0xE4u), scaled) / static_cast<float>(static_cast<s32>(limit));
    }
    if (static_cast<s32>(level) < static_cast<s32>(limit + (limit << 1u))) {
        const float shifted = static_cast<float>(static_cast<s32>(level - limit));
        return float_at(game, row + 0xE4u) + hot::psp_mul(hot::psp_mul(shifted, hot::psp_mul(shifted, float_at(game, row + 0xF4u))), -0.25f);
    }
    return 0.0f;
}

} // namespace gt::game
