// Structured rewrites of functions from 0898DC1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/0898.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Eases the float at +0x4B8 towards the integer at +0x4BC, lays out (0x0898D9C0) and walks the entries from +0x220 to
// +0x224 (0x0898D9E8), accumulating the value of each entry whose span is in range, up to the limit f12.
// v0: the entry count if there are none, the last span byte when past the limit, else self + the end index.
GT_FUNCTION(0x0898DC1Cu, draw_scrolling_lines, Void, (Game &game, Ptr<mTextBoxFace> self, float limit)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0898D9E8_1, local_0, 0u);
    const float current = self->scroll_position;
    if (0.0f < current) {
        const float target = static_cast<float>(signed_of(self->cursor_offset));
        self->scroll_position = current + (target - current) * 0.2f;
    }
    update_fade_window(game, pointer_cast<Object_0898D9C0>(self));
    const Ptr<Object_0898DC1C_global> global = g_game_global;
    const float base = global->base;
    const float scale = global->scale;
    const float unit = psp_mul(base + 14.0f, scale);
    const float offset = psp_mul(base, scale);
    float cursor = (limit - psp_mul(unit, static_cast<float>(signed_of(self->total_count)))) +
                   psp_mul(unit, self->scroll_position + 1.0f) + offset;
    const u32 first = self->begin_index.ring_index;
    const u32 count = self->end_index.ring_index;
    local_0.ring_index = first;
    if (first == count) {
        return;
    }
    do {
        const u32 index = local_0.ring_index;
        const s32 span = s8_at(game, self + index + 0x428u);
        const float width = psp_mul(unit, static_cast<float>(span));
        if (cursor <= -width) {
            cursor += width;
            advance_ring_index(game, self, &local_0, 0x80u, 1u);
        } else {
            if (limit <= cursor) {  // NaN goes on, as the unordered `c.le` does
                return;
            }
            set_position_2(game, g_game_global, 0.0f, cursor);
            const u32 value = update_entry_line_count(game, self, local_0.ring_index);
            const u32 accumulate = self->advance_flag;
            const float total = self->scroll_position + static_cast<float>(static_cast<s32>(value));
            const u32 entry = local_0.ring_index;
            self->scroll_position = total;
            if (accumulate != 0u) self->cursor_offset = value + self->cursor_offset;
            cursor += psp_mul(unit, static_cast<float>(s8_at(game, self + entry + 0x428u)));
            advance_ring_index(game, self, &local_0, 0x80u, 1u);
        }
    } while (local_0.ring_index != self->end_index.ring_index);
}

} // namespace gt::game
