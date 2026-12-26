// Structured rewrites of functions from 08A4EE1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame update of a row object (a0) for the two-word kind descriptor a1, with flag byte a2: advances the row at +0x90 and,
// for ordinary kinds, appends a 16-byte entry to the list at +0x98. Returns 1 only when that entry did not fit and the mode is not 0x200.
GT_FUNCTION(0x08A4EE1Cu, func_08A4EE1C, Word, (Game &game, u32 self, u32 info, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x40u);
    const float extra_width = float_at(game, self + 0x64u);
    const u32 kind = u16_at(game, info);

    if (kind == 10u) {
        if (float_at(game, self + 0x28u) != 0.0f) {
            func_08A4EE08(game, self, flag);
        } else {
            const float step = psp_mul(psp_mul(float_at(game, self + 0x68u) + 14.0f, float_at(game, self + 0x24u)), 0.5f);
            func_08A4CF24(game, self, step);
        }
        return 0u;
    }

    if (kind == 0x20u || kind == 0x3000u) {
        const u32 mode = word(game, self + 0x58u);
        if ((mode & 0x300u) == 0x200u) {
            const u32 row_kind = u16_at(game, self + 0x90u);
            if (row_kind != 0u && row_kind != 10u && float_at(game, self + 0x28u) == 0.0f) {
                return 0u;
            }
        }
        const float advance = kind == 0x20u && (mode & 0x400u) != 0u ? 5.6f : 14.0f;
        const float step = psp_mul(advance + extra_width, float_at(game, self + 0x20u));
        if (func_08A4CEDC(game, self, step) != 0u) {
            func_08A4E6F4(game, self, 0u, flag);
        } else {
            func_08A4EE08(game, self, flag);
        }
        return 0u;
    }

    if (kind == 0xB6u || kind == 0xA0u) {
        const float advance = (word(game, self + 0x58u) & 0x400u) != 0u ? 5.6f : 14.0f;
        const float step = psp_mul(advance + extra_width, float_at(game, self + 0x20u));
        if (func_08A4CEDC(game, self, step) == 0u) func_08A4E6F4(game, self, 1u, flag);
        return 0u;
    }

    // Every other kind: look the row and the descriptor up in the character tables to decide whether to reset the row.
    const u32 row = self + 0x90u;
    if ((word(game, self + 0x58u) & 0x300u) == 0x200u && u16_at(game, row) != 0u) {
        bool reset = false;
        if (func_08C1CCD0(game, 0x08CDF4A8u, 0x08CDF4F0u, row) == 0u && u16_at(game, row + 4u) != 0u) {
            reset = func_08C1CCD0(game, 0x08CDF4A8u, 0x08CDF4F0u, info) != 0u || u16_at(game, info + 4u) == 0u;
        } else {
            const u32 found = func_08C1CCD0(game, 0x08CDF4A8u, 0x08CDF4F0u, info);
            if (found == 0u && u16_at(game, info + 4u) != 0u) {
                put(game, self + 0xA0u, 0u);
            } else {
                reset = func_08C1CCD0(game, 0x08CDF4F0u, 0x08CDF56Cu, row) != 0u;
            }
        }
        if (reset) func_08A4E6F4(game, self, 0u, flag);
    }

    // The glyph metrics: offset along the row, offset across it, and the two widths.
    float along = 0.0f;
    float across = 0.0f;
    float width = 0.0f;
    float advance = 0.0f;
    if (u16_at(game, info + 4u) == 2u && word(game, self + 0xA4u) != 0u) {
        across = 13.6f;
        along = 0.7f;
        const u32 record = func_08A4DC8C(game, word(game, self + 0xA4u), u16_at(game, info));
        advance = static_cast<float>(s16_at(game, record + 6u)) * 0.7f;
        width = advance;
    } else {
        const u32 font = word(game, self + 0x78u);
        func_08A50634(game, font, info, frame.at(0u), frame.at(4u));
        const u32 record = func_08A50288(game, font, info);
        const float scale = 14.0f / static_cast<float>(s32_at(game, frame.at(4u)));
        const float record_advance = psp_mul(static_cast<float>(s16_at(game, record + 4u)), 0.015625f);
        along = psp_mul(scale, static_cast<float>(s8_at(game, record)));
        advance = psp_mul(scale, record_advance);
        across = psp_mul(scale, static_cast<float>(s8_at(game, record + 1u)));
        width = psp_mul(scale, static_cast<float>(s8_at(game, record + 2u)));
    }

    // With mode 0x400 an ASCII digit without mode 0x800 is centred in a full cell; without 0x400 everything is,
    // except a digit with mode 0x800.
    const u32 mode = word(game, self + 0x58u);
    const bool high = (mode & 0x400u) != 0u;
    const bool top = (mode & 0x800u) != 0u;
    const bool digit = u16_at(game, info) - 0x30u < 10u;
    float cell;
    if (digit ? !top : !high) {
        along = psp_mul(14.0f - width, 0.5f);
        cell = 14.0f + extra_width;
    } else {
        cell = advance + extra_width;
    }
    const float scale_x = float_at(game, self + 0x20u);
    const float limit = (float_at(game, self + 0x50u) - float_at(game, self + 0x48u)) - psp_mul(scale_x, 14.0f);
    const float step = psp_mul(cell, scale_x);
    const float next_x = step + float_at(game, self + 0x28u);
    if (limit <= next_x && (mode & 0x300u) == 0x200u) {
        if (func_08C1CCD0(game, 0x08CDF4A8u, 0x08CDF4F0u, info) != 0u) {
            func_08A4EE08(game, self, flag);
        } else {
            put(game, frame.at(4u), word(game, self + 0x70u));
            if (func_08C1CD74(game, 0x08CDF4F0u, 0x08CDF56Cu, frame.at(4u)) != 0u) {
                func_08A4E6F4(game, self, 1u, flag);
            }
        }
    }

    s32 count = s32_at(game, self + 0x9Cu);
    if (count >= 0x100) {
        func_08A4E6F4(game, self, 0u, flag);
        count = s32_at(game, self + 0x9Cu);
    }
    const float x = float_at(game, self + 0x28u) + psp_mul(along, float_at(game, self + 0x20u));
    const u32 entry = word(game, self + 0x98u) + static_cast<u32>(count) * 16u;
    put(game, self + 0x9Cu, static_cast<u32>(count) + 1u);
    put_float(game, entry, x);
    const float scale_y = float_at(game, self + 0x24u);
    put_float(game, entry + 4u, float_at(game, self + 0x2Cu) - psp_mul(across, scale_y));
    put(game, entry + 8u, unaligned_word(game, info));
    put16(game, entry + 0xCu, u16_at(game, info + 4u));
    if (func_08A4CEDC(game, self, step) != 0u) {
        return 0u;
    }
    func_08A4E6F4(game, self, 1u, flag);
    return (word(game, self + 0x58u) & 0x300u) != 0x200u ? 1u : 0u;
}

// When the 4-byte range `range` (begin +0, end +4, capacity +8) holds exactly one element, appends a second one:
// tail-calls 0x08C25730(range, end, begin) at capacity, else calls 0x08A6972C on the old element if end is set and
// advances end. v0 is the count when it is not one.
GT_FUNCTION(0x08A75ED8u, func_08A75ED8, Void, (Game &game, u32 range)) {
    const u32 begin = word(game, range);
    u32 tail_end = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        u32 end = word(game, range + 4u);
        const u32 count = static_cast<u32>(signed_of(end - begin) >> 2);
        if (count != 1u) {
            return;
        }
        const u32 capacity = word(game, range + 8u);
        if (end != capacity) {
            if (end != 0u) {
                func_08A6972C(game, end, begin);
                end = word(game, range + 4u);
            }
            end += 4u;
            put(game, range + 4u, end);
            return;
        }
        tail_end = end;
    }
    func_08C25730(game, range, tail_end, begin);
}

} // namespace gt::game
