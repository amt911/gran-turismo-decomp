// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x089106A4u, build_decibel_gain_tables, Void, (Game &game)) {
    GT_FRAME(0x40u);
    const float byte_scale = std::bit_cast<float>(0x3D4CCCCDu);
    const float natural_log_ten = std::bit_cast<float>(0x40135D8Eu);
    for (u32 row = 0; row < 5; ++row) {
        u32 source = data_decibel_gain_table + row * 0x18u;
        Ptr<float> entry = data_decibel_gain_tables + row * 0x60u;
        for (u32 column = 0; column < 0x18u; ++column) {
            const s32 value = static_cast<s32>(sext(*Ptr<u8>{source}, 8));
            ++source;
            float answer = 0.0f;
            if (value >= -99) {
                const float byte_float = static_cast<float>(value);
                const float scaled_byte = byte_float * byte_scale;
                const float exponent = scaled_byte * natural_log_ten;
                answer = compute_exponential(game, exponent);
            }
            *entry = answer;
            ++entry;
        }
    }
}

// 0x0894C07C (a0 = the table, raw_level = a 16-bit level, a2 = a row; f0 = the float): a piecewise curve. The row's signed halfword at +0xD4 is a step (limit) and
// its byte at +0xD8 a mode. Below the step a mode 1 row answers level * (level * [row + 0xF4]); mode 0 answers [row + 0xE4] - ((level - limit) * ((level -
// limit) * [row + 0xF4])); mode 2 answers ([row + 0xE4] * level) / limit; any other mode 0.0. From the step to three steps the answer is [row + 0xE4] +
// (((level - limit) * ((level - limit) * [row + 0xF4])) * -0.25); beyond that it is 0.0.
GT_FUNCTION(0x0894C07Cu, evaluate_piecewise_curve, Float, (Game &game, Ptr<Object_0894BFA0> self, u32 raw_level, u32 index)) {
    const u32 level = sext(raw_level, 16);
    const u32 limit = sext(self->limits[index], 16);
    const float scaled = static_cast<float>(static_cast<s32>(level));
    if (static_cast<s32>(level) < static_cast<s32>(limit)) {
        const u32 mode = self->modes[index];
        if (mode == 1u) {
            return hot::psp_mul(scaled, hot::psp_mul(scaled, self->quadratic_coeffs[index]));
        }
        if (mode == 0u) {
            const float shifted = static_cast<float>(static_cast<s32>(level - limit));
            return self->base_values[index] - hot::psp_mul(shifted, hot::psp_mul(shifted, self->quadratic_coeffs[index]));
        }
        if (mode != 2u) {
            return 0.0f;
        }
        return hot::psp_mul(self->base_values[index], scaled) / static_cast<float>(static_cast<s32>(limit));
    }
    if (static_cast<s32>(level) < static_cast<s32>(limit + (limit << 1u))) {
        const float shifted = static_cast<float>(static_cast<s32>(level - limit));
        return self->base_values[index] + hot::psp_mul(hot::psp_mul(shifted, hot::psp_mul(shifted, self->quadratic_coeffs[index])), -0.25f);
    }
    return 0.0f;
}

} // namespace gt::game
