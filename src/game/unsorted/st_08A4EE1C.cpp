// Structured rewrites of functions from 08A4EE1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/fonts.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Address of an element in the table at a0+8: index is the halfword at a1+2, element size the halfword at a0+0x12.
GT_FUNCTION(0x08A4F750u, get_indexed_table_element_address, Word, (Game &game, Ptr<Object_08A4F73C> table, Ptr<Object_08A4F750_1> key)) {
    const u32 base = table->base;
    const u32 index = key->index;
    const u32 size = table->size;
    return base + index * size;
}

// Passes a1, when it is not null, to platform::font_close.
GT_FUNCTION(0x08A4F76Cu, func_08A4F76C, Void, (Game &game, Ptr<Object_08A4F76C>, u32 object)) {
    if (object != 0u) platform::font_close(game, object);
}

// Sets up the object a0 from a1 (0x08B93CD8), clears its bytes +4..+7 and words +8, +0xC, and stores 0x08A4F580's result at +0x10.
GT_FUNCTION(0x08A4FD08u, construct_font_entry, Word, (Game &game, Ptr<Object_08A4F76C> self, Ptr<u8> source)) {
    GT_FRAME(0x20u);
    String_construct_characters(game, pointer_cast<Object_08B93CD8>(self), source, frame.at(0u));
    self->flags = 0u;
    self->kind = 0u;
    self->f6 = 0u;
    self->f7 = 0u;
    self->entries = 0u;
    self->slots = 0u;
    const u32 value = sum_range_lengths(game);
    self->f10 = value;
    self->entry_size = 0u;
    return value;
}

// Destroys the holder a1: frees the block it points to, then passes the holder to 0x08B64654. Error 0x80460006 when a1 is null.
GT_FUNCTION(0x08A4FFF8u, destroy_holder_2, Word, (Game &game, u32, Ptr<Object_08A4FFF8_1> holder)) {
    GT_FRAME(0x10u);
    if (holder == 0u) return 0x80460006u;
    gt_libc_free(game, holder->f0);
    operator_delete(game, holder);
    return 0u;
}

// Destroys the object a1: 0x08B0C778, then its virtual function at +4. Error 0x80460006 when a1 is null.
GT_FUNCTION(0x08A50198u, close_and_destroy_file, Word, (Game &game, u32, u32 object)) {
    GT_FRAME(0x10u);
    if (object == 0u) return 0x80460006u;
    close_and_release_file(game, object);
    call_virtual(game, object, 4u, {object});
    return 0u;
}

// Forwards to 0x08A50FCC with the member at self+0xC, if there is one.
GT_FUNCTION(0x08A503C8u, flush_fonts, Word, (Game &game, Ptr<Object_08A503C8> self)) {
    const Ptr<Object_08A50FCC> member = self->member;
    if (member != 0u) return flush_held_fonts(game, member);
    return member;
}

// Forwards to 0x08A50F50 with the member at self+0xC, if there is one.
GT_FUNCTION(0x08A503E4u, signal_member_waiter_if_pending, Word, (Game &game, Ptr<Object_08A503E4> self)) {
    const Ptr<Object_08A50F50> member = self->member;
    if (member != 0u) return signal_waiter_if_pending(game, member);
    return member;
}

// Writes the two size bytes of the font a0 to the words a2 and a3: from the link at +0xC (bytes +8, +9) when the halfword at a1+4
// is set, else from the link at +0x10 (bytes +4, +5); a missing link falls back to bytes +4, +5 of the one at +8.
GT_FUNCTION(0x08A50634u, get_size_bytes, Void, (Game &game, Ptr<Object_08A50288> font, Ptr<Object_08A50634_1> key, Ptr<u32> first_out, Ptr<Object_08A50634_3> second_out)) {
    const bool wide = key->is_wide != 0u;
    const Ptr<Object_08A50634_slot> slot = font + (wide ? 0xCu : 0x10u);
    const u32 offset = wide ? 8u : 4u;
    const Ptr<u8> link = slot->f0;
    if (link != 0u) {
        *first_out = link[offset];
        const u32 second = slot->f0[offset + 1u];
        second_out->f0 = second;
        return;
    }
    *first_out = font->default_font->f4;
    const Ptr<Object_08A4F73C> fallback = font->default_font;
    second_out->f0 = fallback->f5;
}

// Draws the sprite over the quad from (left, top) to (right, bottom) with the whole texture: coordinates (0, 0) to (1, 1).
GT_FUNCTION(0x08A50EA8u, func_08A50EA8, Void, (Game &game, Ptr<Object_08A4CDD8> sprite, float left, float top, float right, float bottom)) {
    draw_sprite_quad_3(game, sprite, left, top, right, bottom, 0.0f, 0.0f, 1.0f, 1.0f);
}

// Consumes the pending flag at a0+0x5D: when set, clears it and forwards to 0x08B28C74 with the member at +0x30.
GT_FUNCTION(0x08A50F50u, signal_waiter_if_pending, Word, (Game &game, Ptr<Object_08A50F50> self)) {
    const u32 pending = u8_at(game, self + 0x5Du);
    if (pending == 0u) return pending;
    put8(game, self + 0x5Du, 0u);
    return signal_waiter_locked(game, address_of(self->lock));
}

// Calls 0x08A50F70 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A50FB4u, func_08A50FB4, Word, (Game &game)) {
    return create_or_delete_mutex(game, 1u, 0xFFFFu);
}

} // namespace gt::game
