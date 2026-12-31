// Structured rewrites of functions from 08A4EE1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDF.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A7.hpp"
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

// Per-frame update of a row object (a0) for the two-word kind descriptor a1, with flag byte flag_word: advances the row at +0x90 and,
// for ordinary kinds, appends a 16-byte entry to the list at +0x98. Returns 1 only when that entry did not fit and the mode is not 0x200.
GT_FUNCTION(0x08A4EE1Cu, layout_next_character, Word, (Game &game, Ptr<Object_08A4CDD8> self, Ptr<Object_08A4EE1C_1> info, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A50634_3, local_4, 4u);
    const float extra_width = self->extra_width;
    const u32 kind = info->kind;

    if (kind == 10u) {
        if (self->f28 != 0.0f) {
            func_08A4EE08(game, self, flag);
        } else {
            const float step = psp_mul(psp_mul(self->line_height + 14.0f, self->y_scale), 0.5f);
            advance_y_position(game, self, step);
        }
        return 0u;
    }

    if (kind == 0x20u || kind == 0x3000u) {
        const u32 mode = self->flags;
        if ((mode & 0x300u) == 0x200u) {
            const u32 row_kind = self->row.row_kind;
            if (row_kind != 0u && row_kind != 10u && self->f28 == 0.0f) {
                return 0u;
            }
        }
        const float advance = kind == 0x20u && (mode & 0x400u) != 0u ? 5.6f : 14.0f;
        const float step = psp_mul(advance + extra_width, self->x_scale);
        if (advance_x_and_check_fit(game, pointer_cast<Object_08A4CEDC>(self), step) != 0u) {
            update_and_draw_sprites(game, self, 0u, flag);
        } else {
            func_08A4EE08(game, self, flag);
        }
        return 0u;
    }

    if (kind == 0xB6u || kind == 0xA0u) {
        const float advance = (self->flags & 0x400u) != 0u ? 5.6f : 14.0f;
        const float step = psp_mul(advance + extra_width, self->x_scale);
        if (advance_x_and_check_fit(game, pointer_cast<Object_08A4CEDC>(self), step) == 0u) update_and_draw_sprites(game, self, 1u, flag);
        return 0u;
    }

    // Every other kind: look the row and the descriptor up in the character tables to decide whether to reset the row.
    const Ptr<Object_08A4EE1C_row> row = address_of(self->row);
    if ((self->flags & 0x300u) == 0x200u && row->row_kind != 0u) {
        bool reset = false;
        if (contains_halfword(game, table_halfword_entries, table_word_entries, address_of(row->row_kind)) == 0u && row->f4 != 0u) {
            reset = contains_halfword(game, table_halfword_entries, table_word_entries, address_of(info->kind)) != 0u || info->f4 == 0u;
        } else {
            const u32 found = contains_halfword(game, table_halfword_entries, table_word_entries, address_of(info->kind));
            if (found == 0u && info->f4 != 0u) {
                self->fA0 = 0.0f;
            } else {
                reset = contains_halfword(game, table_word_entries, &g_character_range_count, address_of(row->row_kind)) != 0u;
            }
        }
        if (reset) update_and_draw_sprites(game, self, 0u, flag);
    }

    // The glyph metrics: offset along the row, offset across it, and the two widths.
    float along = 0.0f;
    float across = 0.0f;
    float width = 0.0f;
    float advance = 0.0f;
    if (info->f4 == 2u && self->fA4 != 0u) {
        across = 13.6f;
        along = 0.7f;
        const Ptr<Object_08A4EE1C_record> record = find_record_by_key(game, self->fA4, info->kind);
        advance = static_cast<float>(record->f6) * 0.7f;
        width = advance;
    } else {
        const Ptr<Object_08A50288> font = self->font_table;
        get_size_bytes(game, font, pointer_cast<Object_08A50634_1>(info), &local_0, &local_4);
        const Ptr<Object_08A4EE1C_record_v2> record = lookup_character_table_record(game, font, info);
        const float scale = 14.0f / static_cast<float>(s32_at(game, address_of(local_4)));
        const float record_advance = psp_mul(static_cast<float>(record->f4), 0.015625f);
        along = psp_mul(scale, static_cast<float>(record->f0));
        advance = psp_mul(scale, record_advance);
        across = psp_mul(scale, static_cast<float>(record->f1));
        width = psp_mul(scale, static_cast<float>(record->f2));
    }

    // With mode 0x400 an ASCII digit without mode 0x800 is centred in a full cell; without 0x400 everything is,
    // except a digit with mode 0x800.
    const u32 mode = self->flags;
    const bool high = (mode & 0x400u) != 0u;
    const bool top = (mode & 0x800u) != 0u;
    const bool digit = info->kind - 0x30u < 10u;
    float cell;
    if (digit ? !top : !high) {
        along = psp_mul(14.0f - width, 0.5f);
        cell = 14.0f + extra_width;
    } else {
        cell = advance + extra_width;
    }
    const float scale_x = self->x_scale;
    const float limit = (self->high_y - self->base_y) - psp_mul(scale_x, 14.0f);
    const float step = psp_mul(cell, scale_x);
    const float next_x = step + self->f28;
    if (limit <= next_x && (mode & 0x300u) == 0x200u) {
        if (contains_halfword(game, table_halfword_entries, table_word_entries, address_of(info->kind)) != 0u) {
            func_08A4EE08(game, self, flag);
        } else {
            local_4.f0 = self->next_index;
            if (contains_word(game, table_word_entries, &g_character_range_count, &local_4.f0) != 0u) {
                update_and_draw_sprites(game, self, 1u, flag);
            }
        }
    }

    s32 count = signed_of(self->entry_count);
    if (count >= 0x100) {
        update_and_draw_sprites(game, self, 0u, flag);
        count = signed_of(self->entry_count);
    }
    const float x = self->f28 + psp_mul(along, self->x_scale);
    const Ptr<Object_08A4EE1C_entry> entry = self->entries + static_cast<u32>(count) * 16u;
    self->entry_count = static_cast<u32>(count) + 1u;
    entry->f0 = x;
    const float scale_y = self->y_scale;
    entry->y_position = self->y_position - psp_mul(across, scale_y);
    entry->f8 = unaligned_word(game, info);
    entry->fC = info->f4;
    if (advance_x_and_check_fit(game, pointer_cast<Object_08A4CEDC>(self), step) != 0u) {
        return 0u;
    }
    update_and_draw_sprites(game, self, 1u, flag);
    return (self->flags & 0x300u) != 0x200u ? 1u : 0u;
}

// When the 4-byte range `range` (begin +0, end +4, capacity +8) holds exactly one element, appends a second one:
// tail-calls 0x08C25730(range, end, begin) at capacity, else calls 0x08A6972C on the old element if end is set and
// advances end. v0 is the count when it is not one.
GT_FUNCTION(0x08A75ED8u, duplicate_single_symbol, Void, (Game &game, Ptr<Object_08A75ED8> range)) {
    const Ptr<u32> begin = range->begin;
    Ptr<u32> tail_end = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        u32 end = range->end;
        const u32 count = static_cast<u32>(signed_of(end - begin) >> 2);
        if (count != 1u) {
            return;
        }
        const u32 capacity = range->capacity;
        if (end != capacity) {
            if (end != 0u) {
                Symbol_copy(game, end, begin);
                end = range->end;
            }
            end += 4u;
            range->end = end;
            return;
        }
        tail_end = end;
    }
    insert_symbol_at(game, range, tail_end, begin);
}

} // namespace gt::game
