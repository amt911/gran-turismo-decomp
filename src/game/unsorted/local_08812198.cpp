// Functions that share the helpers of this file.
#include "gt/functions/0881.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU multiply and add with a fixed choice of which not-a-number survives: that of the first factor.
float product(float first, float second) {
    if (std::isnan(first)) return first + first;
    return psp_mul(first, second);
}
float sum(float first, float second) {
    if (std::isnan(first)) return first + first;
    return first + second;
}

} // namespace

// Lays out a number of up to seven digits in the text object `text` (nothing without one) with the font at self+0x224, building
// the 14-slot layout first if needed. A negative value shows dashes and ends with self+0x23C; otherwise the unused leading
// digits are drawn flat and it ends with `tail`.
GT_FUNCTION(0x08812198u, func_08812198, Void, (Game &game, u32 self, u32 text, u32 number, u32 tail)) {
    if (text == 0u) return;
    const s32 value = signed_of(number);
    Frame frame(game, 0x70u);
    const u32 font = self + 0x224u;
    const auto first_code = [&](u32 data) { return truncated_word(float_at(game, data + 8u)); };
    if (func_089DDC94(game, text) != 0xEu) {
        const u32 table = word(game, font);
        const float height_scale = float_at(game, table + 4u);
        const float scale = float_at(game, table);
        const u32 zero = table - (first_code(table) - 1u) * 16u;
        const float glyph_height = product(float_at(game, zero + 0x30Cu), height_scale);
        put(game, text + 0xE8u, 6u);
        func_089DE054(game, text, 0xEu);
        func_089DE1BC(game, text, 0xEu);
        float x = 0.0f;
        float before_last = 0.0f;
        for (u32 slot = 0xEu; slot != 0u;) {
            slot -= 2u;
            const u32 data = word(game, font);
            const u32 record = data - (first_code(data) - 1u) * 16u + 0x300u;
            func_089DB078(game, text, slot, float_at(game, record), float_at(game, record + 4u), 0.0f, 0.0f);
            const float width = product(scale, float_at(game, record + 8u));
            if (slot == 0xCu) {
                func_089DAEA0(game, text, slot, 0.0f, 0.0f, width, glyph_height);
                x = width + 0.0f;
            } else if (slot == 2u) {
                before_last = width;
                func_089DAEA0(game, text, slot, x, 0.0f, width, glyph_height);
            } else if (slot == 0u) {
                func_089DAEA0(game, text, slot, sum(x, before_last), 0.0f, width, glyph_height);
            } else {
                func_089DAEA0(game, text, slot, x, 0.0f, width, glyph_height);
                x = sum(x, width);
            }
        }
        put(game, text + 0xE0u, word(game, text + 0xE0u) | 0x4000u);
    }
    if (value < 0) {
        for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
            const u32 data = word(game, font);
            const u32 record = data + (0x2Du - (first_code(data) - 1u)) * 16u;
            const float u = float_at(game, record);
            const float v = float_at(game, record + 4u);
            if (slot < 6u) {
                func_089DB078(game, text, slot, u, v, float_at(game, record + 8u), float_at(game, record + 0xCu));
            } else {
                func_089DB078(game, text, slot, u, v, 0.0f, 0.0f);
            }
        }
        const u32 dash_end = word(game, self + 0x23Cu);
        frame.close();
        func_089DB5CC(game, text, dash_end);
        return;
    }
    u32 rest = static_cast<u32>(std::min(value, 0x98967F));
    bool leading = false;
    for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
        const u64 division = func_08B77CD8(game, rest, 10u);
        const u32 quotient_left = static_cast<u32>(division);
        const u32 digit = static_cast<u32>(division >> 32);
        rest = quotient_left;
        const u32 data = word(game, font);
        const u32 record = data + (digit - (first_code(data) - 1u)) * 16u + 0x300u;
        const float u = float_at(game, record);
        const float v = float_at(game, record + 4u);
        if (leading) {
            func_089DB078(game, text, slot, u, v, 0.0f, 0.0f);
        } else {
            func_089DB078(game, text, slot, u, v, float_at(game, record + 8u), float_at(game, record + 0xCu));
        }
        if (!(0 < signed_of(quotient_left))) leading = true;
    }
    frame.close();
    func_089DB5CC(game, text, tail);
}

} // namespace gt::game
