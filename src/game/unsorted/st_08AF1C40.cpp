// Structured rewrites of functions from 08AF1C40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Adds `object` to each of the self+0x298 buckets (0x14 bytes each from self+0x10, mask at +0x10, list at +8) whose mask
// shares a bit with `mask`. Each entry takes a slot from a chain of 0x88-byte blocks (current block at self+0xC, cursor at +0x10).
GT_FUNCTION(0x08AF1C40u, add_to_matching_buckets, Void, (Game &game, Ptr<Object_08AF1C40> self, u32 object, u32 mask)) {
    GT_FRAME(0x30u);
    if (mask == 0u) return;
    const s32 buckets = self->bucket_count;
    if (buckets <= 0) return;
    for (s32 bucket = 0; bucket != buckets; ++bucket) {
        const Ptr<Object_08AF1C40_entry> entry = address_of(self->entries[bucket]);
        const u32 hit = entry->hash & mask;
        if (hit == 0u) {
            continue;
        }
        const Ptr<Object_08AF1C40_advanced> block = self->block;
        const Ptr<Object_08AF1C40_list> list = entry->list;
        if (block == 0u) {
            const Ptr<Object_08AF1C40_advanced> first_block = static_cast<u32>(gt_libc_malloc(game, 0x88u));
            self->entries[0u].f0 = first_block;
            self->block = first_block;
            const Ptr<Object_08AF1C40_advanced> cursor = self->entries[0u].f0;
            self->first_block = first_block;
            self->cursor = cursor;
            first_block->f80 = 0u;
            first_block->f84 = 0u;
        } else if (self->entries[0u].f0 == block + 0x80u) {
            const Ptr<Object_08AF1C40_advanced> fresh = static_cast<u32>(gt_libc_malloc(game, 0x88u));
            fresh->f84 = 0u;
            block->f84 = fresh;
            self->block = fresh;
            fresh->f80 = block;
            self->entries[0u].f0 = fresh;
        }
        const Ptr<Object_08AF1C40_advanced> slot = self->entries[0u].f0;
        if (slot != 0u) slot->f4 = object;

        // Step the cursor, moving on to the next block when this one is used up.
        const Ptr<Object_08AF1C40_advanced> advanced = self->entries[0u].f0 + 8u;
        const Ptr<Object_08AF1C40_advanced> current = self->block;
        self->entries[0u].f0 = advanced;
        if (advanced == current + 0x80u) {
            const Ptr<Object_08AF1C40_advanced> next = current->f84;
            if (next != 0u) {
                self->entries[0u].f0 = next;
                self->block = next;
            }
        }
        self->entries[0u].f4 += 1u;

        // Append the entry just filled to the bucket's list.
        const Ptr<Object_08AF1C40_advanced> cursor = self->entries[0u].f0;
        Ptr<Object_08AF1C40_added> added = cursor - 8u;
        if (self->block == cursor) added = address_of(cursor->f80->f78);
        const Ptr<Object_08AF1C40_header> header = address_of(list->header);
        const Ptr<Object_08AF1C40_added> tail = header->tail;
        header->tail = added;
        if (tail != 0u) {
            tail->next = added;
        } else {
            put(game, list + 4u, added);
        }
        added->next = 0u;
        const u32 count = header->f8 + 1u;
        header->f8 = count;
    }
}

// Runs four update steps (the third with this object and the second argument), then, if the byte at self+0x20 is set,
// ends in 0x08B58218(4).
GT_FUNCTION(0x08AF2238u, Class_08CD7080_draw_without_translation, Word, (Game &game, Ptr<Object_08AF2238> self, Ptr<Object_08AF1068_1> second)) {
    u32 result = 0u;
    u32 flag = 0u;
    {
        GT_FRAME(0x10u);
        render::push_matrix(game);
        render::clear_translation(game);
        Class_08CD7098_draw_with_depth_range(game, pointer_cast<Object_08AF22A4>(self), second);
        render::pop_matrix(game);
        flag = self->f20;
        result = flag;
    }
    if (flag != 0u) return render::clear(game, 4u);
    return result;
}

// Passes the object from 0x08AF26E4() on to 0x08AF1460; returns 0 when there is none.
GT_FUNCTION(0x08AF2724u, forward_to_active_object, Word, (Game &game, u32 self)) {
    Ptr<Object_08AF1460> object = 0u;
    {
        GT_FRAME(0x10u);
        object = func_08AF26E4(game, self);
    }
    if (object == 0u) {
        return 0u;
    }
    return func_08AF1460(game, object);
}

// Takes over the three words of the record from 0x08AF296C() (leaving zeros), runs 0x08C3F8BC on the first two,
// then frees the first if it is not null.
GT_FUNCTION(0x08AF2D20u, free_record_vector, Void, (Game &game, Ptr<Object_08AF1068_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AF2D20_record> record = func_08AF296C(game, self);
    const u32 taken = frame.at(4u);  // three words, swapped with the record's
    put(game, taken + 4u, 0u);
    put(game, taken, 0u);
    put(game, taken + 8u, 0u);
    const u32 first = record->f0;
    put(game, taken, first);
    record->f0 = 0u;
    for (u32 offset = 4u; offset <= 8u; offset += 4u) {
        const u32 value = word(game, record + offset);
        const u32 previous = word(game, taken + offset);
        put(game, taken + offset, value);
        put(game, record + offset, previous);
    }
    func_08C3F8BC(game, word(game, taken), word(game, taken + 4u));
    const u32 pending = word(game, taken);
    if (pending != 0u) gt_libc_free(game, pending);
}

// Fills the four floats at out+4..+0x10 from f12..f15: 2a-1, 1-2b, 2c-1, 1-2d.
GT_FUNCTION(0x08AF322Cu, set_signed_unit_bounds, Void, (Game &game, Ptr<Object_08AF322C> out, float a, float b, float c, float d)) {
    out->f10 = d * -2.0f + 1.0f;
    out->f4 = (a + a) - 1.0f;
    out->f8 = b * -2.0f + 1.0f;
    out->fC = (c + c) - 1.0f;
}

// With x = (window_low + window_high) * scale / 2 and y = (lower + upper) / 2, returns (x - y) / (x * y + 1).
GT_FUNCTION(0x08AF3270u, compute_tangent_of_difference, Float, (Game &, float scale, float window_low, float window_high, float lower, float upper)) {
    const float x = psp_mul(window_low + window_high, scale) * 0.5f;
    const float y = (lower + upper) * 0.5f;
    return (x - y) / (psp_mul(x, y) + 1.0f);
}

// The constant 8.0.
GT_FUNCTION(0x08AF48BCu, func_08AF48BC, Float, (Game &)) {
    return 8.0f;
}

// The object's float at +0x38 divided by (float at +0x28 minus 1).
GT_FUNCTION(0x08AF49B4u, divide_by_value_minus_one, Float, (Game &game, Ptr<Object_08AF4504_1> object)) {
    return object->depth_term / (object->depth_ratio - 1.0f);
}

// The object's float at +0x38 divided by (float at +0x28 plus 1).
GT_FUNCTION(0x08AF49D0u, divide_by_value_plus_one, Float, (Game &game, Ptr<Object_08AF4504_1> object)) {
    return object->depth_term / (object->depth_ratio + 1.0f);
}

// The object's virtual function +8 fills a 0x40-byte stack record, from which 0x08AF4B0C computes the result.
GT_FUNCTION(0x08AF4B1Cu, compute_from_filled_record, Void, (Game &game, u32 object)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08AF4B0C, local_0, 0u);
    call_virtual(game, object, 8u, {address_of(local_0), object});
    func_08AF4B0C(game, &local_0);
}

// 0x08AF4BF8(1, 0xFFFF).
GT_FUNCTION(0x08AF4C60u, func_08AF4C60, Word, (Game &game)) {
    return init_identity_matrix(game, 1u, 0xFFFFu);
}

// 0x08AF4F34(1, 0xFFFF).
GT_FUNCTION(0x08AF4F78u, func_08AF4F78, Word, (Game &game)) {
    return manage_static_mutex(game, 1u, 0xFFFFu);
}

} // namespace gt::game
