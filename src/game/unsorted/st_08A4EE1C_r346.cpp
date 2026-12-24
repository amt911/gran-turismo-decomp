// Structured rewrites of functions from 08A4EE1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4EE1C_r346 {

using namespace gt::game::structured;

// Per-frame update of a row object (a0) for the two-word kind descriptor a1, with flag byte a2: advances the row at +0x90 and,
// for ordinary kinds, appends a 16-byte entry to the list at +0x98. Returns 1 only when that entry did not fit and the mode is not 0x200.
void func_08A4EE1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 info = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const float extra_width = float_at(rt, self + 0x64u);
    const u32 kind = u16_at(rt, info);

    if (kind == 10u) {
        if (float_at(rt, self + 0x28u) != 0.0f) {
            call(rt, ctx, 0x08A4EE08u, {self, flag});
        } else {
            const float step = psp_mul(psp_mul(float_at(rt, self + 0x68u) + 14.0f, float_at(rt, self + 0x24u)), 0.5f);
            call(rt, ctx, 0x08A4CF24u, {self, 10u}, {step});
        }
        give(ctx, 0u);
        return;
    }

    if (kind == 0x20u || kind == 0x3000u) {
        const u32 mode = word(rt, self + 0x58u);
        if ((mode & 0x300u) == 0x200u) {
            const u32 row_kind = u16_at(rt, self + 0x90u);
            if (row_kind != 0u && row_kind != 10u && float_at(rt, self + 0x28u) == 0.0f) {
                give(ctx, 0u);
                return;
            }
        }
        const float advance = kind == 0x20u && (mode & 0x400u) != 0u ? 5.6f : 14.0f;
        const float step = psp_mul(advance + extra_width, float_at(rt, self + 0x20u));
        if (call(rt, ctx, 0x08A4CEDCu, {self, 10u}, {step}) != 0u) {
            call(rt, ctx, 0x08A4E6F4u, {self, 0u, flag});
        } else {
            call(rt, ctx, 0x08A4EE08u, {self, flag});
        }
        give(ctx, 0u);
        return;
    }

    if (kind == 0xB6u || kind == 0xA0u) {
        const float advance = (word(rt, self + 0x58u) & 0x400u) != 0u ? 5.6f : 14.0f;
        const float step = psp_mul(advance + extra_width, float_at(rt, self + 0x20u));
        if (call(rt, ctx, 0x08A4CEDCu, {self, 10u}, {step}) == 0u) call(rt, ctx, 0x08A4E6F4u, {self, 1u, flag});
        give(ctx, 0u);
        return;
    }

    // Every other kind: look the row and the descriptor up in the character tables to decide whether to reset the row.
    const u32 row = self + 0x90u;
    if ((word(rt, self + 0x58u) & 0x300u) == 0x200u && u16_at(rt, row) != 0u) {
        bool reset = false;
        if (call(rt, ctx, 0x08C1CCD0u, {0x08CDF4A8u, 0x08CDF4F0u, row}) == 0u && u16_at(rt, row + 4u) != 0u) {
            reset = call(rt, ctx, 0x08C1CCD0u, {0x08CDF4A8u, 0x08CDF4F0u, info}) != 0u || u16_at(rt, info + 4u) == 0u;
        } else {
            const u32 found = call(rt, ctx, 0x08C1CCD0u, {0x08CDF4A8u, 0x08CDF4F0u, info});
            if (found == 0u && u16_at(rt, info + 4u) != 0u) {
                put(rt, self + 0xA0u, 0u);
            } else {
                reset = call(rt, ctx, 0x08C1CCD0u, {0x08CDF4F0u, 0x08CDF56Cu, row}) != 0u;
            }
        }
        if (reset) call(rt, ctx, 0x08A4E6F4u, {self, 0u, flag});
    }

    // The glyph metrics: offset along the row, offset across it, and the two widths.
    float along = 0.0f;
    float across = 0.0f;
    float width = 0.0f;
    float advance = 0.0f;
    if (u16_at(rt, info + 4u) == 2u && word(rt, self + 0xA4u) != 0u) {
        across = 13.6f;
        along = 0.7f;
        const u32 record = call(rt, ctx, 0x08A4DC8Cu, {word(rt, self + 0xA4u), u16_at(rt, info)});
        advance = static_cast<float>(s16_at(rt, record + 6u)) * 0.7f;
        width = advance;
    } else {
        const u32 font = word(rt, self + 0x78u);
        call(rt, ctx, 0x08A50634u, {font, info, frame.at(0u), frame.at(4u)});
        const u32 record = call(rt, ctx, 0x08A50288u, {font, info});
        const float scale = 14.0f / static_cast<float>(s32_at(rt, frame.at(4u)));
        const float record_advance = psp_mul(static_cast<float>(s16_at(rt, record + 4u)), 0.015625f);
        along = psp_mul(scale, static_cast<float>(s8_at(rt, record)));
        advance = psp_mul(scale, record_advance);
        across = psp_mul(scale, static_cast<float>(s8_at(rt, record + 1u)));
        width = psp_mul(scale, static_cast<float>(s8_at(rt, record + 2u)));
    }

    // With mode 0x400 an ASCII digit without mode 0x800 is centred in a full cell; without 0x400 everything is,
    // except a digit with mode 0x800.
    const u32 mode = word(rt, self + 0x58u);
    const bool high = (mode & 0x400u) != 0u;
    const bool top = (mode & 0x800u) != 0u;
    const bool digit = u16_at(rt, info) - 0x30u < 10u;
    float cell;
    if (digit ? !top : !high) {
        along = psp_mul(14.0f - width, 0.5f);
        cell = 14.0f + extra_width;
    } else {
        cell = advance + extra_width;
    }
    const float scale_x = float_at(rt, self + 0x20u);
    const float limit = (float_at(rt, self + 0x50u) - float_at(rt, self + 0x48u)) - psp_mul(scale_x, 14.0f);
    const float step = psp_mul(cell, scale_x);
    const float next_x = step + float_at(rt, self + 0x28u);
    if (limit <= next_x && (mode & 0x300u) == 0x200u) {
        if (call(rt, ctx, 0x08C1CCD0u, {0x08CDF4A8u, 0x08CDF4F0u, info}) != 0u) {
            call(rt, ctx, 0x08A4EE08u, {self, flag});
        } else {
            put(rt, frame.at(4u), word(rt, self + 0x70u));
            if (call(rt, ctx, 0x08C1CD74u, {0x08CDF4F0u, 0x08CDF56Cu, frame.at(4u)}) != 0u) {
                call(rt, ctx, 0x08A4E6F4u, {self, 1u, flag});
            }
        }
    }

    s32 count = s32_at(rt, self + 0x9Cu);
    if (count >= 0x100) {
        call(rt, ctx, 0x08A4E6F4u, {self, 0u, flag});
        count = s32_at(rt, self + 0x9Cu);
    }
    const float x = float_at(rt, self + 0x28u) + psp_mul(along, float_at(rt, self + 0x20u));
    const u32 entry = word(rt, self + 0x98u) + static_cast<u32>(count) * 16u;
    put(rt, self + 0x9Cu, static_cast<u32>(count) + 1u);
    put_float(rt, entry, x);
    const float scale_y = float_at(rt, self + 0x24u);
    put_float(rt, entry + 4u, float_at(rt, self + 0x2Cu) - psp_mul(across, scale_y));
    put(rt, entry + 8u, unaligned_word(rt, info));
    put16(rt, entry + 0xCu, u16_at(rt, info + 4u));
    if (call(rt, ctx, 0x08A4CEDCu, {self, entry}, {step}) != 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08A4E6F4u, {self, 1u, flag});
    give(ctx, (word(rt, self + 0x58u) & 0x300u) != 0x200u ? 1u : 0u);
}

// When the 4-byte range `range` (begin +0, end +4, capacity +8) holds exactly one element, appends a second one:
// tail-calls 0x08C25730(range, end, begin) at capacity, else calls 0x08A6972C on the old element if end is set and
// advances end. v0 is the count when it is not one.
void func_08A75ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 range = argument(ctx, 0);
    const u32 begin = word(rt, range);
    u32 tail_end = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        u32 end = word(rt, range + 4u);
        const u32 count = static_cast<u32>(signed_of(end - begin) >> 2);
        if (count != 1u) {
            give(ctx, count);
            return;
        }
        const u32 capacity = word(rt, range + 8u);
        give(ctx, capacity);
        if (end != capacity) {
            if (end != 0u) {
                call(rt, ctx, 0x08A6972Cu, {end, begin, begin, end});
                end = word(rt, range + 4u);
            }
            end += 4u;
            put(rt, range + 4u, end);
            return;
        }
        tail_end = end;
    }
    tail_call(ctx, 0x08C25730u, {range, tail_end, begin, tail_end});
}

} // namespace st_08A4EE1C_r346
} // namespace gt::game

GT_DECOMP(0x08A4EE1Cu, gt::game::st_08A4EE1C_r346::func_08A4EE1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A75ED8u, gt::game::st_08A4EE1C_r346::func_08A75ED8, gt::ReturnKind::Word);
