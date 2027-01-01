// Structured rewrites of functions from 089DD648 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DD648_r232 {

using namespace gt::game::structured;

namespace {

static u32 take_flag_r232(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    if (old == 1u) put(rt, address, 0u);
    return old;
}

} // namespace

} // namespace st_089DD648_r232
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089DD648_r232;

// Applies the one-shot events of `self` (flags +0x1B8/+0x1BC, bit fields of +0x140) to `target` and runs the draw
// passes (virtual calls 0x108/0x10C/0x110/0x114); ends with 0x089A8C0C(target, f12 = scale) unless the item list is tiny.
GT_FUNCTION(0x089DD648u, mImageShape_draw, Word, (Game &game, Ptr<mImageShape> self, Ptr<Object_08809BB0_1> target)) {
    float scale = 0.0f;
    {
        GT_FRAME(0x30u);
        if (take_flag_r232(game, self + 0x1B8u) == 1u) {
            gt_libc_page_heap_heap_lock(game, &g_m_image_shape_image_mutex);
            replace_holder_deferring_release(game, target, address_of(self->image_holder), self + 0x13Cu);
            gt_libc_page_heap_heap_unlock(game, &g_m_image_shape_image_mutex);
        }
        const u32 second = take_flag_r232(game, self + 0x1BCu);
        if (second == 1u) {
            gt_libc_page_heap_heap_lock(game, &g_m_image_shape_mutex);
            u32 flags = word(game, self + 0x140u);
            if ((flags & 0x400u) != 0u) {
                flags = with_bit_field(flags, 0u, 10u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 7u, 1u), 7u, 1u);
                put(game, self + 0x140u, flags);
            }
            if ((flags & 0x800u) != 0u) {
                flags = with_bit_field(flags, 0u, 11u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 8u, 1u), 8u, 1u);
                put(game, self + 0x140u, flags);
            }
            if ((flags & 0x1000u) != 0u) {
                flags = with_bit_field(flags, 0u, 12u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 9u, 1u), 9u, 1u);
                put(game, self + 0x140u, flags);
            }
            gt_libc_page_heap_heap_unlock(game, &g_m_image_shape_mutex);
        }
        u32 flags = word(game, self + 0x140u);
        const u32 buffer = self + bit_field(flags, 7u, 1u) * 12u + 0xE0u;
        const u32 begin = word(game, buffer + 0xCu);
        const s32 count = signed_of(word(game, buffer + 0x10u) - begin) >> 3;
        const u32 item_a = self->digit_count;
        if (static_cast<u32>(count) < 2u) {
            return 1u;
        }
        u32 exact = 0u;
        if (self->image_holder != 0u) {
            const Ptr<Object_089DD648_range> range = self + bit_field(flags, 8u, 1u) * 12u + 0x100u;
            const u32 first = range->begin_index;
            const s32 size = signed_of(range->f8 - first) >> 3;
            if (count == size) exact = first;
        }
        scale = mRenderContext_get_opacity(game, target);
        flags = word(game, self + 0x140u);
        if ((flags & 0x10u) != 0u) {
            mRenderContext_set_opacity(game, target, scale * scale);
            call_virtual(game, target, 0x108u, {target, self + 0x170u});
            if (exact != 0u) {
                target->drawn = 1u;
                target->delegate = self->image_holder;
            }
            const float offset_x = self->shadow_dx;
            const float offset_y = self->shadow_dy;
            call_virtual(game, target, 0x110u, {target, 0u});
            const u32 holder = func_089A8B20(game, target);
            translate_matrix(game, holder, offset_x, offset_y);
            call_virtual(game, target, 0x10Cu, {target, item_a, static_cast<u32>(count), begin, exact, 0u});
            const u32 holder2 = func_089A8B20(game, target);
            translate_matrix(game, holder2, -offset_x, -offset_y);
            call_virtual(game, target, 0x114u, {target});
            if (exact != 0u) clear_state_fields(game, target);
            flags = word(game, self + 0x140u);
        }
        const u32 range = self + bit_field(flags, 9u, 1u) * 12u + 0x110u;
        const u32 range_end = self->vertex_buffers[bit_field(flags, 9u, 1u) + 4u].f0[1u];
        const u32 range_begin = self->vertex_buffers[bit_field(flags, 9u, 1u) + 4u].f0[0u];
        u32 item_b = 0u;
        if (range_begin == range_end) {
            call_virtual(game, target, 0x108u, {target, self + 0x150u});
        } else {
            const s32 items = signed_of(range_end - range_begin) >> 4;
            if (items == 1) {
                call_virtual(game, target, 0x108u, {target, range_begin});
            } else if ((static_cast<u32>(count) ^ static_cast<u32>(items)) == 0u) {
                item_b = range_begin;
            }
        }
        if (exact != 0u) {
            target->drawn = 1u;
            target->f150 = bit_field(word(game, self + 0x140u), 5u, 1u);
            target->f151 = bit_field(word(game, self + 0x140u), 6u, 1u);
            target->delegate = self->image_holder;
        }
        call_virtual(game, target, 0x110u, {target, word(game, self + 0x144u)});
        call_virtual(game, target, 0x10Cu, {target, item_a, static_cast<u32>(count), begin, exact, item_b});
        if ((word(game, self + 0x140u) & 8u) != 0u) {
            call_virtual(game, target, 0x108u, {target, self + 0x190u});
            call_virtual(game, target, 0x10Cu, {target, g_08C8CC1C, static_cast<u32>(count), begin, 0u, 0u});
        }
        call_virtual(game, target, 0x114u, {target});
        if (exact != 0u) clear_state_fields(game, target);
    }
    // The original's closing jump, made as a call because the scale goes in f12.
    return mRenderContext_set_opacity(game, target, scale);
}

// Stores the float pair (f12, f13) at offset 8 and 12 of entry `index` (a1) in the array at a0 + 0x1E0, then tail-jumps
// to 0x089E00E4 with v0 pointing at the entry.
GT_FUNCTION(0x089E0428u, func_089E0428, Void, (Game &game, Ptr<mImageFace> base, u32 index, float low, float high)) {
    base->texture_rect[index].f4 = high;
    base->texture_rect[index].f0 = low;
    update_boxes_match_flag(game, base);
}

// Returns the object that 0x08C0919C gives for a0; when its field at +0x14 is zero, goes on into 0x08A08EF8(a0), v0 still the object.
GT_FUNCTION(0x089E2EE4u, mImageFace_property_map, Word, (Game &game, Ptr<Object_089E1F4C> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089E2EE4_object> object = func_08C0919C(game);
        if (object->f14 != 0u) return object;
    }
    return mColorFace_property_map(game, self);
}

// Takes over up to `count` entries of `self`, walking its indices upwards from the current one (wrapping when flag 2 of +0x150
// is set), then hands the entry reached to 0x089E7C4C. Returns 1 when it did, 0 when the walk ran out.
GT_FUNCTION(0x089E7F74u, move_selection_right, Word, (Game &game, Ptr<mIconBox> self, s32 remaining)) {
    GT_FRAME(0x20u);
    s32 index = signed_of(compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self)));
    const u32 span = compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self));
    while (remaining > 0 && index >= 0) {
        index += 1;
        if (index == signed_of(self->column_count)) index = (self->flags & 2u) != 0u ? 0 : -1;
        if (index < 0) continue;
        const u32 entry = get_cell_index(game, self, static_cast<u32>(index), span);
        if (has_item_flag_bit20(game, pointer_cast<Object_089699D8>(self), entry) == 0u && has_item_flag_bit17(game, pointer_cast<Object_089699D8>(self), entry) != 0u) {
            remaining -= 1;
            if (compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self)) == static_cast<u32>(index)) index = -1;
        }
    }
    if (index < 0) {
        return 0u;
    }
    const u32 entry = get_cell_index(game, self, static_cast<u32>(index), span);
    mIconBox_set_focus_index(game, pointer_cast<Object_089699D8>(self), entry);
    return 1u;
}

// Returns the object that 0x08C0C010 gives for a0; when its field at +0x14 is zero, goes on into 0x08A10154(a0), v0 still the object.
GT_FUNCTION(0x089F6EF0u, mFadeActor_property_map, Word, (Game &game, Ptr<mFadeActor> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089F6EF0_object> object = get_fade_actor_property_map(game);
        if (object->f14 != 0u) return object;
    }
    return mActor_property_map(game, pointer_cast<mNode>(self));
}

// Returns the object that 0x08C0C7A0 gives for a0; when its field at +0x14 is zero, goes on into 0x089D7D14(a0), v0 still the object.
GT_FUNCTION(0x089F89E4u, func_089F89E4, Word, (Game &game, Ptr<Object_089F7908> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089F89E4_object> object = get_static_map_names_tree(game);
        if (object->f14 != 0u) return object;
    }
    return func_089D7D14(game, address_of(self->method_table));
}

} // namespace gt::game
