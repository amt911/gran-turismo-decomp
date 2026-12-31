// Functions from 08968000 on, in address order.
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// mWidget_set_rotate with other constants:
GT_FUNCTION(0x08968544u, mWidget_set_center_x, Word, (Game &game, Ptr<Object_08968544> self, float value)) {
    const u32 flags = self->flags | 0x100000u;
    self->center_x = std::bit_cast<u32>(value);
    self->flags = flags;
    return flags;
}

// mWidget_set_center_y / mWidget_set_rotate(this, x): stores x at +0xA8 / +0xC4 and sets bit 20 of +0xE0.
GT_FUNCTION(0x0896855Cu, mWidget_set_center_y, Word, (Game &game, Ptr<Object_0896855C> self, float value)) {
    const u32 flags = self->fE0 | 0x100000u;
    self->center_y = std::bit_cast<u32>(value);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x08968574u, mWidget_set_skew_x, Word, (Game &game, Ptr<mWidget> self, float value)) {
    const u32 flags = self->fE0 | 0x100000u;
    self->skew_x = std::bit_cast<u32>(value);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x0896858Cu, mWidget_set_skew_y, Word, (Game &game, Ptr<mWidget> self, float value)) {
    const u32 flags = self->fE0 | 0x100000u;
    self->skew_y = std::bit_cast<u32>(value);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x089685A4u, mWidget_set_scale_x, Word, (Game &game, Ptr<Object_089685A4> self, float value)) {
    const u32 flags = self->flags | 0x100000u;
    self->scale_x = std::bit_cast<u32>(value);
    self->flags = flags;
    return flags;
}

// mWidget_set_scale_y(this, x): stores x at +0xB8 and sets bit 20 of +0xE0.
GT_FUNCTION(0x089685BCu, mWidget_set_scale_y, Word, (Game &game, Ptr<Object_08808D54> self, float step)) {
    const u32 flags = self->state_flags | 0x100000u;
    self->scale_y = step;
    self->state_flags = flags;
    return flags;
}

GT_FUNCTION(0x089685D4u, mWidget_set_translate_x, Word, (Game &game, Ptr<mWidget> self, float value)) {
    const u32 flags = self->fE0 | 0x100000u;
    self->translate_x = std::bit_cast<u32>(value);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x089685ECu, mWidget_set_translate_y, Word, (Game &game, Ptr<mWidget> self, float value)) {
    const u32 flags = self->fE0 | 0x100000u;
    self->translate_y = std::bit_cast<u32>(value);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x08968604u, mWidget_get_center_x, Float, (Game &game, Ptr<mWidget> self)) {
    return self->center_x;
}

GT_FUNCTION(0x0896860Cu, mWidget_get_center_y, Float, (Game &game, Ptr<mWidget> self)) {
    return self->center_y;
}

GT_FUNCTION(0x08968614u, mWidget_get_skew_x, Float, (Game &game, Ptr<Object_08968614> self)) {
    return self->skew_x;
}

GT_FUNCTION(0x0896861Cu, mWidget_get_skew_y, Float, (Game &game, Ptr<Object_0896861C> self)) {
    return self->skew_y;
}

GT_FUNCTION(0x08968624u, mWidget_get_scale_x, Float, (Game &game, Ptr<mWidget> self)) {
    return self->scale_x;
}

GT_FUNCTION(0x0896862Cu, mWidget_get_scale_y, Float, (Game &game, Ptr<Object_08808D54> self)) {
    return self->scale_y;
}

// mWidget_set_scale with other constants:
GT_FUNCTION(0x08968634u, mWidget_set_translate, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08968634_1> v)) {
    self->translate_x = v->f0;
    const u32 flags = self->fE0 | 0x100000u;
    self->fE0 = flags;
    self->translate_y = v->f4;
}

GT_FUNCTION(0x08968658u, mWidget_get_translate_x, Float, (Game &game, Ptr<Object_08968658> self)) {
    return self->translate_x;
}

GT_FUNCTION(0x08968660u, mWidget_get_translate_y, Float, (Game &game, Ptr<Object_08968660> self)) {
    return self->fC0;
}

// func_08968668(a, b, c) -> call_with_joined_path(r, a, c) when b's string is empty, else func_089B3688(r, b, c), for
// r = resolve_translation_lookup_target(a, b, c); 0 without a or r.
GT_FUNCTION(0x08968668u, func_08968668, Word, (Game &game, Ptr<Object_08968668> a, Ptr<u32> b, Ptr<u32> c)) {
    if (a == 0u) return 0u;
    u32 r;
    {
        GT_FRAME(0x10u);
        r = resolve_translation_lookup_target(game, a);
    }
    if (r == 0u) return 0u;
    if (word(game, *b - 12u) == 0u) return call_with_joined_path(game, r, a, c);
    else return func_089B3688(game, r, b, pointer_cast<Object_089B3688_2>(c));
}

// 0x08968708 (self): r = 0x08965D98(self); when r is zero the answer is 0. Otherwise, while the word at +0xE0 of the current object has
// bit 0x1000, the current object becomes 0x08965D98(current) (0 ends the walk with 0). The answer is the object where it stops.
GT_FUNCTION(0x08968708u, find_unflagged_linked_object, Word, (Game &game, Ptr<Object_08965D98> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08965D98> current = func_08965D98(game, self);
    if (current != 0u && (current->flags & 0x1000u) != 0u) {
        for (;;) {
            current = func_08965D98(game, current);
            if (current == 0u || (current->flags & 0x1000u) == 0u) break;
        }
    }
    return current;
}

// 0x08968770: walks the chain 0x08965BCC() returns while the word at +0xE0 of a node has bit 0x1000 set, and returns
// the first node without it (0 when the chain ends).
GT_FUNCTION(0x08968770u, find_previous_window, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> node = func_08965BCC(game, self);
    // every later call takes the previous answer as its argument (`addu $self, $v0, $zero` before the loop), so the list is walked
    while (node != 0u && (node->state_flags & 0x1000u) != 0u) node = func_08965BCC(game, node);
    return node;
}

// Copies the second vector of object's +0xD0 record, or writes (0, 0, 0, 1).
GT_FUNCTION(0x089688BCu, get_second_vector, Word, (Game &game, Ptr<Object_089688BC> out, Ptr<Object_089688BC_1> object)) {
    const Ptr<Object_089688BC_source> source = object->fD0;
    if (source != 0u) {
        const u32 x = source->x;
        const u32 w = source->w;
        const u32 y = source->y;
        const u32 z = source->z;
        out->x = x;
        out->y = y;
        bits(out->z) = z;
        bits(out->w) = w;
    } else {
        out->w = 1.0f;
        out->x = 0u;
        out->y = 0u;
        out->z = 1.0f;
    }
    return out;
}

// sync_transform_block(this): the 52-byte transform block +0x80 follows mWidget_get_packing — created (scales 0.5,
// the low flag bits set) when it is wanted and missing, released (free_if_not_null) when it is not.
GT_FUNCTION(0x0896890Cu, sync_transform_block, Void, (Game &game, Ptr<Object_08808D54> self)) {
    bool wanted;
    u32 current;
    {
        GT_FRAME(0x10u);
        wanted = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) != 0u;
        current = self->pack_options;
        if (wanted && current == 0u) {
            const Ptr<Object_0896B0E4_result> block = allocate_memory(game, 52u, 4u);
            if (block != 0u) {
                const u32 half = std::bit_cast<u32>(0.5f);
                const u32 flags = (block->flags | 15u) & ~0x1FF0u;
                block->f24 = half;
                block->flags = flags;
                for (u32 at = 0; at < 32u; at += 4u) put(game, block + at, 0u);
                block->f20 = half;
                for (u32 at = 40u; at < 48u; at += 2u) put16(game, block + at, 0u);
            }
            self->pack_options = block;
        }
    }
    if (!wanted && current != 0u) {
        self->pack_options = 0u;
        free_if_not_null(game, current);
    }
}

// mWidget_set_pack_children(this, on): when virtual +0x194 holds and bit 1 of +0xE4 changes to `on`, it is stored with the
// dirty bit 3, then sync_transform_block(this).
GT_FUNCTION(0x089689C8u, mWidget_set_pack_children, Void, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    const u32 on = on_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        const u32 answer = call_pointer(game, self->method_table->f194, {self}).v0;
        if (answer == 0u) return;
    }
    const Ptr<Object_0896B0E4_result> flags = self->layout_flags;
    if (on == ((flags >> 1) & 1u)) return;
    self->layout_flags = (flags & ~2u) | ((on & 1u) << 1) | 8u;
    sync_transform_block(game, self);
}

GT_FUNCTION(0x08968A38u, func_08968A38, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return self->next_sibling;
}

// walk_descendants(this): when the virtual +0x19C(this) is non-zero: walk_descendants(child) and child = func_08968A38(child) down the chain from +0xF4.
GT_FUNCTION(0x08968A40u, walk_descendants, Void, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    if (call_pointer(game, self->method_table->f19C, {self}).v0 == 0u) return;
    Ptr<Object_08808D54> child = self->child_list.fC;
    while (child != 0u) {
        (void)walk_descendants(game, child);
        child = func_08968A38(game, child);
    }
}

GT_FUNCTION(0x08968A98u, find_next_window, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> object = func_08968A38(game, self);
    while (object != 0u && (object->state_flags & 0x1000u) != 0u) object = func_08968A38(game, object);
    return object;
}

// visit_tree_attachments_second(x, node): every attachment of node (+0x90 chain by +0x54) gets its virtual +0x1C0(x); when
// node's virtual +0x19C allows, the same for each child (+0xF4, next func_08968A38), recursively.
GT_FUNCTION(0x08968B00u, visit_tree_attachments_second, Void, (Game &game, Ptr<Object_08809BB0_1> x, Ptr<Object_08808D54> node)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_089D83F4> item = pointer_cast<Object_089D83F4>(node->children.first_child); item != 0u; item = item->next)
        (void)call_slot(game, item, 448u, {item, x});
    if (call_pointer(game, node->method_table->f19C, {node}).v0 == 0u) return;
    for (Ptr<Object_08808D54> child = node->child_list.fC; child != 0u; child = func_08968A38(game, child))
        (void)visit_tree_attachments_second(game, x, child);
}

// visit_tree_attachments_first(x, node): virtual +0x1BC(x) of each of node's attachments (+0x90, next +0x54); when node's
// virtual +0x19C holds, the same for each child (+0xF4, next func_08968A38), recursively.
GT_FUNCTION(0x08968B9Cu, visit_tree_attachments_first, Void, (Game &game, Ptr<Object_08809BB0_1> x, Ptr<Object_08808D54> node)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_089D83F4> item = pointer_cast<Object_089D83F4>(node->children.first_child); item != 0u; item = item->next)
        (void)call_slot(game, item, 0x1BCu, {item, x});
    const u32 answer = call_pointer(game, node->method_table->f19C, {node}).v0;
    if (answer == 0u) return;
    for (Ptr<Object_08808D54> child = node->child_list.fC; child != 0u; child = func_08968A38(game, child))
        (void)visit_tree_attachments_first(game, x, child);
}

// mWidget_get_visible(this) -> a test of the nibbles of the flags at +0xE0: 0 unless bit 14 is set; then,
// with the 0xF00 nibble clear, 1 unless the 0xF0 nibble shares no bit with the low one; otherwise
// whether the 0xF00 nibble shares no bit with (the 0xF0 nibble ^ the low byte).
GT_FUNCTION(0x08968C38u, mWidget_get_visible, Word, (Game &game, Ptr<mWidget> self)) {
    const u32 x = self->fE0;
    u32 result = 0u;
    if ((x & 0x4000u) != 0u) {
        const u32 mid = (x >> 4) & 0xFu;
        const u32 high = (x >> 8) & 0xFu;
        result = (((mid ^ x) & high) == 0u) ? 1u : 0u;
        if ((x & 0xF00u) == 0u) {
            result = 1u;
            if ((x & 0xF0u) != 0u) result = ((x & mid) != 0u) ? 1u : 0u;
        }
    }
    return result;
}

// mWidget_get_can_focus(this) -> mWidget_get_visible(this) and bit 17 of the flags at +0xE0.
GT_FUNCTION(0x08968C84u, mWidget_get_can_focus, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 ok;
    {
        GT_FRAME(0x10u);
        ok = mWidget_get_visible(game, pointer_cast<mWidget>(self));
    }
    return ok != 0u && (self->state_flags & 0x20000u) != 0u ? 1u : 0u;
}

// relink_child_to_owner(this, x): when mWidget_get_visible allows, for x in mode 2 (func_089A91CC) — or mode 1 with bit 15
// of +0xE0 or bit 6 of +0xE4 set — push_car_history_entry(x, this), virtual +0x228(x), then step_index_back(x, this).
GT_FUNCTION(0x08968CCCu, relink_child_to_owner, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08809BB0_1> x)) {
    {
        GT_FRAME(0x10u);
        if (mWidget_get_visible(game, pointer_cast<mWidget>(self)) == 0u) {
            return;
        }
        const u32 mode = func_089A91CC(game, x);
        const bool go = mode == 1u ? (self->state_flags & 0x8000u) != 0u || (self->layout_flags & 64u) != 0u : mode == 2u;
        if (!go) {
            return;
        }
        (void)push_car_history_entry(game, x, self);
        call_pointer(game, self->method_table->f228, {self, x});
    }
    step_index_back(game, x, self);
}

// is_checked_and_flagged(this) -> 1 when mWidget_get_packable(this) holds and flag 0x4000 or 0x80000 (+0xE0) is set.
GT_FUNCTION(0x08968D94u, is_checked_and_flagged, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (mWidget_get_packable(game, self) != 0u) {
        const u32 flags = self->state_flags;
        if ((flags & 0x4000u) != 0u || (flags & 0x80000u) != 0u) result = 1u;
    }
    return result;
}

// move_flag_bit_up(this): moves bit 3 of the flags at +0xE4 into bit 4 (bit 3 cleared).
GT_FUNCTION(0x08968DE4u, move_flag_bit_up, Word, (Game &game, Ptr<Object_08968DE4> self)) {
    const u32 flags = self->flags;
    const u32 bit3 = (flags >> 3) & 1u;
    self->flags = (flags & ~0x18u) | (bit3 << 4);
    return bit3;
}

GT_FUNCTION(0x08968E00u, set_flag_bit_two_on_chain, Void, (Game &game, Ptr<Object_08808D54> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, &g_widget_enlist_mutex);
        for (; object != 0u; object = func_08965CE0(game, object)) (void)set_flag_bit_two(game, object, flag);
    }
    gt_libc_page_heap_heap_unlock(game, &g_widget_enlist_mutex);
}

GT_FUNCTION(0x08968E68u, func_08968E68, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return self->next_sibling;
}

// Ancestor walkers (first_ancestor): find_unflagged_ancestor (func_08968E68), find_next_window (func_08968A38).
GT_FUNCTION(0x08968E70u, find_unflagged_ancestor, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> object = func_08968E68(game, self);
    while (object != 0u && (object->state_flags & 0x1000u) != 0u) object = func_08968E68(game, object);
    return object;
}

// mWidget_set_center(this, const float v[2]): +0xA4 = v[0], +0xA8 = v[1], setting bit 20 of +0xE0.
GT_FUNCTION(0x08968ED8u, mWidget_set_center, Word, (Game &game, Ptr<Object_08968ED8> self, Ptr<Object_08968ED8_1> object)) {
    self->center_x = object->center_x;
    const u32 flags = self->flags | 0x100000u;
    const u32 second = object->center_y;
    self->flags = flags;
    self->center_y = second;
    return 0x100000u;
}

GT_FUNCTION(0x08968EFCu, mWidget_set_skew, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08968EFC_1> v)) {
    self->skew_x = v->f0;
    const u32 flags = self->fE0 | 0x100000u;
    self->fE0 = flags;
    self->skew_y = v->f4;
}

// mWidget_set_scale(this, const float v[2]): +0xB4/+0xB8 = v and flag 0x100000 set (+0xE0).
GT_FUNCTION(0x08968F20u, mWidget_set_scale, Void, (Game &game, Ptr<Object_08968ED8> self, Ptr<Object_08968F20_1> v)) {
    self->scale_x = v->scale_x;
    const u32 flags = self->flags | 0x100000u;
    self->flags = flags;
    self->scale_y = v->f4;
}

// Copies the vector object points at through +0xD0, or writes (0, 0, 0, 1).
GT_FUNCTION(0x08968F44u, get_first_vector, Word, (Game &game, Ptr<Object_08968F44> out, Ptr<Object_08968F44_1> object)) {
    const Ptr<Object_08968F44_source> source = object->source;
    if (source != 0u) {
        const u32 w = source->w;
        const u32 x = source->f0;
        const u32 y = source->y;
        const u32 z = source->f8;
        out->x = x;
        out->y = y;
        bits(out->z) = z;
        bits(out->w) = w;
    } else {
        out->w = 1.0f;
        out->x = 0u;
        out->y = 0u;
        out->z = 1.0f;
    }
    return out;
}

GT_FUNCTION(0x08968F90u, mWidget_set_tooltip_key, Word, (Game &game, Ptr<Object_08808D54> child, Ptr<u32> a1)) {
    return String_assign(game, address_of(child->tooltip_key), a1);
}

// create_transform() -> a new 44-byte transform (identity scale, cleared rest, an empty value at +0x24).
GT_FUNCTION(0x08968FE4u, create_transform, Word, (Game &game)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x10u);
    const Ptr<Object_08965B24> object = allocate_memory(game, 44u, 4u);
    if (object != 0u) {
        const u32 one = std::bit_cast<u32>(1.0f);
        object->f4 = 0u;
        object->f8 = one;
        object->f14 = 0u;
        object->f18 = one;
        object->fC = one;
        object->f0 = 0u;
        object->f1C = one;
        object->f10 = 0u;
        object->timer = 0.0f;
        (void)Holder_copy_2(game, object + 0x24u, kLookupTable);
        object->flags &= ~3u;
    }
    return object;
}

GT_FUNCTION(0x08969160u, func_08969160, Void, (Game &game, Ptr<u32> target)) {
    constexpr u32 kLookupTable = &g_empty_holder; func_089BAC44(game, target, kLookupTable); }

GT_FUNCTION(0x0896916Cu, func_0896916C, Word, (Game &game, u32 target)) {
    return func_089BAC44(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08969178u, func_08969178, Void, (Game &game, u32 target, Ptr<u32> source)) {
    func_089BAC34(game, target, source);
}

GT_FUNCTION(0x08969180u, func_08969180, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC34(game, target, source);
}

GT_FUNCTION(0x08969188u, func_08969188, Void, (Game &game, Ptr<u32> target, u32 source)) {
    func_089BAC44(game, target, source);
}

GT_FUNCTION(0x08969190u, Holder_copy_7, Word, (Game &game, u32 target, u32 source)) {
    return func_089BAC44(game, target, source);
}

GT_FUNCTION(0x08969198u, mWidget_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08969198_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mWidget_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08969244u, mWidget_holder_from, Void, (Game &game, u32 out, Ptr<Object_0880B184_2> source)) {
    func_089BAC44(game, out, &g_empty_holder);  // a holder that holds nothing
    mWidget_take_or_empty(game, out, pointer_cast<Object_08969198_1>(source));
}

// 0x08969284: the same shape, its own selection helper.
GT_FUNCTION(0x08969284u, mWidget_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089BAC44(game, self, &g_empty_holder);
    }
    return mWidget_take_or_empty(game, self, handle);
}

// mWidget_get_focus(this) -> bit 1 of the flags at +0xE0, read under the lock at 0x08CF3F18.
GT_FUNCTION(0x08969330u, mWidget_get_focus, Word, (Game &game, Ptr<mWidget> self)) {
    constexpr u32 kFlagsLock = &g_widget_focus_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kFlagsLock);
    const u32 flags = self->fE0;
    (void)gt_libc_page_heap_heap_unlock(game, kFlagsLock);
    return (flags >> 1) & 1u;
}

// Chain appliers (apply_to_chain): mWidget_set_focus (set_flag_bit_one, lock 0x08CF3F18), set_flag_bit_two_on_chain
// (set_flag_bit_two, lock 0x08CF3EF0).
GT_FUNCTION(0x08969380u, mWidget_set_focus, Void, (Game &game, Ptr<Object_08808D54> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, &g_widget_focus_lock);
        for (; object != 0u; object = func_08965CE0(game, object)) (void)set_flag_bit_one(game, object, flag);
    }
    gt_libc_page_heap_heap_unlock(game, &g_widget_focus_lock);
}

// 0x089693E8 (a0 = object): bit 2 of the word at +0xE0, read between the two calls on the lock word.
GT_FUNCTION(0x089693E8u, get_flag_bit_two_locked, Word, (Game &game, Ptr<Object_089693E8> object)) {
    constexpr u32 kLockWord = &g_widget_enlist_mutex;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, kLockWord);
    const u32 flags = object->flags;
    gt_libc_page_heap_heap_unlock(game, kLockWord);
    return (flags >> 2u) & 1u;
}

GT_FUNCTION(0x08969B48u, mWidget_destroy_tree_and_reset_value, Void, (Game &game, Ptr<Object_08969B48> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mNode_destroy_tree_if_mode_two(game, self);
    (void)func_0897D9C0(game, &local_0, kLookupTable);
    if (self + 0xA0u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0xA0u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// apply_layout_mode(node = a0, recurse = recurse_word & 0xFF): when node[0xE0] & 0x1000 is set and mWidget_get_packing(node) answers 0, refresh_tree_kind_one(node, 0) runs, otherwise refresh_tree_kind_two(node, 0). A non-zero `recurse` then asks node->vtable[0x19C](node) and, when it answers non-zero, walks the chain node[0xF4], next = func_08968A38(child):
// each child gets apply_layout_mode(child, 1). v0 is the last call's.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (recurse == 0u) return;`; `if (call_virtual(rt, ctx, node, 0x19Cu, {node}) == 0u) return;`; `if (child == 0u) return;`; `} while (child != 0u);`.
GT_FUNCTION(0x0896A254u, apply_layout_mode, Void, (Game &game, Ptr<Object_08808D54> node, u32 recurse_word)) {
    GT_FRAME(0x10u);
    const u32 recurse = recurse_word & 0xFFu;
    bool use_09c = false;
    if ((node->state_flags & 0x1000u) != 0u && mWidget_get_packing(game, pointer_cast<Object_08965BE0>(node)) == 0u) use_09c = true;
    if (use_09c) {
        refresh_tree_kind_one(game, node, 0u);
    } else {
        refresh_tree_kind_two(game, node, 0u);
    }
    if (recurse == 0u) return;
    if (call_virtual(game, node, 0x19Cu, {node}).v0 == 0u) return;
    Ptr<Object_08808D54> child = node->child_list.fC;
    if (child == 0u) return;
    do {
        apply_layout_mode(game, child, 1u);
        child = func_08968A38(game, child);
    } while (child != 0u);
}

// mWidget_update_layout_and_children(self): a per-frame step of a node. mNode_mark_and_lookup_in_scene(self); when func_08965BD4(self) is 0, func_08966040(self, 1) when bit 12 of self[0xE0] is set, else func_08966040(self, 2). When mWidget_get_can_focus(self) is not 0 and self[0xD0] is 0, self[0xD0] = create_transform(). apply_layout_mode(self, 0). With mode = func_08965BD4(self): mode 2, or mode 1 with func_08965CE0(self) not 0, runs get_rectangle_by_mode(self, 0, 0, sp, sp + 4) (the pair (sx, sy)) and, for o = self[0xD0] not null: if bit 0 of o[0x28] is set it is cleared and o[0] / o[8] are divided by sx (when 0 < sx) and o[4] / o[0xC] by sy (when 0 < sy); then the same with bit 1 and o[0x10] / o[0x18] by sx, o[0x14] / o[0x1C] by sy. Then, with f = self[0xE4], when bit 5 is set: it is cleared, and with g = self[0xE0]: g & 0xFF0 == 0 clears bit 14 of g; else when ((g >> 4) & 0xF) & ~((g >> 8) & 0xF) is not 0, self[0xE0] = (g | 0x4000) with bits 4-7 and 8-11 cleared. reapply_current_size(self); and for c = self[0x90], then c[0x54], ...: the virtual slot 0x12C of c (c).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (word(rt, self + 0xD0u) == 0u) put(rt, self + 0xD0u, call_set(rt, ctx, 0x08968FE4u, {}));`; `if (!scale && mode == 1u) scale = call_set(rt, ctx, 0x08965CE0u, {self}) != 0u;`; `if (scale) {`; `const auto divide = [&](u32 offset, u32 by) {`; `if ((flags & 1u) != 0u) {`; `if (0.0f < float_at(rt, frame.at(0u))) {`; `if (0.0f < float_at(rt, frame.at(4u))) {`; `if ((flags & 2u) != 0u) {`; `if ((f & 0x20u) != 0u) {`; `if ((g & 0xFF0u) == 0u) {`; `else if ((((g >> 4u) & 0xFu) & ~((g >> 8u) & 0xFu)) != 0u) {`.
GT_FUNCTION(0x0896A540u, mWidget_update_layout_and_children, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_4, 4u);
    mNode_mark_and_lookup_in_scene(game, self);
    if (func_08965BD4(game, self) == 0u) {
        const u32 mode_arg = (self->state_flags & 0x1000u) != 0u ? 1u : 2u;
        func_08966040(game, pointer_cast<Object_08966040>(self), mode_arg);
    }
    if (mWidget_get_can_focus(game, self) != 0u) {
        if (self->transform == 0u) self->transform = create_transform(game);
    }
    apply_layout_mode(game, self, 0u);
    const u32 mode = func_08965BD4(game, self);
    bool scale = mode == 2u;
    if (!scale && mode == 1u) scale = func_08965CE0(game, self) != 0u;
    if (scale) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, frame.at(0u), &local_4);
        if (self->transform != 0u) {
            const auto divide = [&](u32 offset, u32 by) {
                const Ptr<Object_08965B24> o = self->transform;
                put_float(game, o + offset, float_at(game, o + offset) / float_at(game, frame.at(by)));
            };
            u32 flags = word(game, self->transform + 0x28u);
            if ((flags & 1u) != 0u) {
                put(game, self->transform + 0x28u, flags & ~1u);
                if (0.0f < float_at(game, frame.at(0u))) {
                    divide(0u, 0u);
                    divide(8u, 0u);
                }
                if (0.0f < local_4) {
                    divide(4u, 4u);
                    divide(0xCu, 4u);
                }
                flags = word(game, self->transform + 0x28u);
            }
            if ((flags & 2u) != 0u) {
                put(game, self->transform + 0x28u, flags & ~2u);
                if (0.0f < float_at(game, frame.at(0u))) {
                    divide(0x10u, 0u);
                    divide(0x18u, 0u);
                }
                if (0.0f < local_4) {
                    divide(0x14u, 4u);
                    divide(0x1Cu, 4u);
                }
            }
        }
    }
    u32 f = self->layout_flags;
    if ((f & 0x20u) != 0u) {
        f &= ~0x20u;
        u32 g = self->state_flags;
        self->layout_flags = f;
        if ((g & 0xFF0u) == 0u) {
            self->state_flags = g & ~0x4000u;
        } else if ((((g >> 4u) & 0xFu) & ~((g >> 8u) & 0xFu)) != 0u) {
            g = (g | 0x4000u) & ~0xF0u & ~0xF00u;
            self->state_flags = g;
        }
    }
    u32 result = reapply_current_size(game, self);
    Ptr<Object_089D83F4> child = pointer_cast<Object_089D83F4>(self->children.first_child);
    while (child != 0u) {
        result = call_pointer(game, child->method_table->f12C, {child}).v0;
        child = child->next;
    }
    return result;
}

// mWidget_set_packable(this, flag): bit 0 of +0xE4 takes the byte flag (and bit 2 is set); when it changed, +0xE4 is stored and sync_transform_block(this, flag) runs;
// unless bit 8 of +0x60 is set: reapply_current_size(this), then apply_layout_mode(this, 0) (tail call).
GT_FUNCTION(0x0896A7B0u, mWidget_set_packable, Void, (Game &game, Ptr<Object_08808D54> self, u32 enabled)) {
    const u32 flag = enabled & 255u;
    const Ptr<Object_0896B0E4_result> old = self->layout_flags;
    const Ptr<Object_0896B0E4_result> updated = ((old & ~1u) | (flag & 1u)) | 4u;
    {
        GT_FRAME(0x10u);
        if (flag != (old & 1u)) {
            self->layout_flags = updated;
            (void)sync_transform_block(game, self);
        }
        if ((self->flags & 256u) != 0u) return;
        (void)reapply_current_size(game, self);
    }
    apply_layout_mode(game, self, 0u);
}

GT_FUNCTION(0x0896A824u, mWidget_set_packing, Void, (Game &game, Ptr<Object_08808D54> self, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        (void)mWidget_set_packable(game, self, value);
    }
    mWidget_set_pack_children(game, self, value);
}

// update_block_size(this): when mWidget_get_packing allows, the transform block (+0x80) takes the size get_rectangle_by_mode
// reports (+0x18 / +0x1C, marking +0xE4 bit 3) and mirrors bit 14 of +0xE0 into its +0x30 bit 12 (bit 2).
GT_FUNCTION(0x0896A8F8u, update_block_size, Void, (Game &game, Ptr<Object_08965BE0> self)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(float, local_0, 0u);
        GT_LOCAL(float, local_4, 4u);
        const u32 answer = mWidget_get_packing(game, self);
        if (answer == 0u) return;
        (void)get_rectangle_by_mode(game, self, 0u, 0u, &local_0, &local_4);
        Ptr<Object_08966CF0_block> block = self->packing;
        const float w = local_0;
        if (!(block->block_width == w)) {
            block->block_width = w;
            self->pack_flags |= 8u;
            block = self->packing;
        }
        const float h = local_4;
        if (!(block->block_height == h)) {
            block->block_height = h;
            self->pack_flags |= 8u;
            block = self->packing;
        }
        const u32 flags = block->flags;
        const u32 want = (self->state_flags >> 14) & 1u;
        // v0 ends as the wanted bit, or as the flag word stored when it changes
        if (want != ((flags >> 12) & 1u)) {
            block->flags = (flags & ~0x1000u) | (want << 12);
            const u32 answer_2 = self->pack_flags | 4u;
            self->pack_flags = answer_2;
        }
    }
}

// get_rectangle_by_mode asked for the width and the height only: zeros in place of x and y.
GT_FUNCTION(0x0896AD44u, func_0896AD44, Word, (Game &game, u32 node, Ptr<float> width, Ptr<float> height)) {
    static_cast<void>(game.rt);
    return get_rectangle_by_mode(game, node, 0u, 0u, width, height);
}

// get_value_after_matrix_rebuild(this) -> the word at +0xA0, after rebuild_transform_matrix(this) when bit 20 of +0xE0 is set.
GT_FUNCTION(0x0896B0A8u, get_value_after_matrix_rebuild, Word, (Game &game, Ptr<Object_08808D54> self)) {
    if ((self->state_flags & 0x100000u) != 0u) {
        GT_FRAME(0x10u);
        (void)rebuild_transform_matrix(game, self);
    }
    return self->matrix.current;
}

// mWidget_set_owner_value_and_mark_dirty(this, x): mNode_set_low_flags_to_three(this, x); with the owner resolve_cached_live_target gives: its +0x14C = x,
// rebuild_transform_matrix(this) and get_named_value(+0xD0, x, this) when set; then marks +0xE0 (bit 20) / +0xE4 (bit 2).
GT_FUNCTION(0x0896B0E4u, mWidget_set_owner_value_and_mark_dirty, Word, (Game &game, Ptr<Object_08808D54> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)mNode_set_low_flags_to_three(game, self);
        const Ptr<Object_0896B0E4_owner> owner = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
        if (owner != 0u) {
            owner->owner_value = x;
            (void)rebuild_transform_matrix(game, self);
            if (const Ptr<Object_08965B24> object = self->transform; object != 0u) (void)get_named_value(game, object, x, self);
        }
    }
    const Ptr<Object_0896B0E4_result> result = self->layout_flags | 4u;
    const u32 value = self->state_flags | 0x100000u;
    self->state_flags = value;
    self->layout_flags = result;
    return result;
}

// Calls 0x0896A35C on the object with a zero a1/a2 and two frame buffers (a3, t0) that receive floats a and c; then the object's
// +0xBC = b * a (b the float at the vector argument), +0xC0 = d * c (d the vector's second float), and bit 0x100000 is set in +0xE0.
GT_FUNCTION(0x0896B1F0u, mWidget_set_offset, Word, (Game &game, Ptr<Object_0896B1F0> self, Ptr<Object_0896B1F0_1> vector)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_0, &local_4);
    const float a = local_0;
    const float b = vector->x;
    const float c = local_4;
    const float ba = b * a;
    self->translate_x = ba;
    const float d = vector->y;
    const u32 value = self->flags | 0x100000u;
    self->flags = value;
    const float dc = d * c;
    self->offset_y = dc;
    return 0x100000u;
}

// get_size_2(this, float *w, float *h): the widget's size — without mWidget_get_packing, get_rectangle_by_mode(this,
// 0, 0, w, h); else per axis, the fixed size (constraints +0x80: +0x0 / +0x4, flags +0x30 bits 2 / 3) or the
// measured one (get_rectangle_by_mode), 0 when mWidget_get_pack_fill_x / mWidget_get_pack_fill_y and the parent (func_08965BE0) is
// collapsed (mWidget_get_pack_children); a fixed size is raised to the minimum (+0x8 / +0xC), or set to it with flag
// 0x400 / 0x800.
GT_FUNCTION(0x0896B7ACu, get_size_2, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<float> w, Ptr<float> h)) {
    GT_FRAME(0x20u);
    if (mWidget_get_packing(game, self) == 0u) {
        (void)get_rectangle_by_mode(game, self, 0u, 0u, w, h);
        return;
    }
    const auto constraints = [&] { return u32(self->packing); };
    const auto measure = [&](Ptr<u32> out, bool width) {
        (void)get_rectangle_by_mode(game, self, 0u, 0u, width ? frame.at(0u) : 0u, width ? 0u : frame.at(0u));
        *out = word(game, frame.at(0u));
    };
    const auto axis = [&](Ptr<float> out, bool width) {
        const unsigned fixed_bit = width ? 4u : 8u;
        if ((word(game, constraints() + 48u) & fixed_bit) == 0u) {
            measure(pointer_cast<u32>(out), width);
            return;
        }
        bits(*out) = word(game, constraints() + (width ? 0u : 4u));
        if (call_address(game, width ? 0x08966434u : 0x08966370u, {self}).v0 != 0u) {
            const Ptr<Object_08965BE0> parent = func_08965BE0(game, self);
            if (parent != 0u && mWidget_get_pack_children(game, parent) != 0u) *out = 0.0f;
            else measure(pointer_cast<u32>(out), width);
        }
        const Ptr<Object_0896B7AC_c> c = constraints();
        const float minimum = float_at(game, c + (width ? 8u : 12u));
        if (*out < minimum || (c->flags & (width ? 1024u : 2048u)) != 0u) *out = minimum;
    };
    axis(w, true);
    axis(h, false);
}

// mWidget_set_offset_x(this, x): +0x1BC = x * the first value get_rectangle_by_mode(this, 0, 0, &out, 0) writes, and
// bit 20 of +0xE0.
GT_FUNCTION(0x0896B9CCu, mWidget_set_offset_x, Void, (Game &game, Ptr<mWidget> self, float x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    (void)get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_0, 0u);
    const float scaled_value = hot::psp_mul(local_0, x);
    const u32 value = self->fE0 | 0x100000u;
    self->fE0 = value;
    self->translate_x = std::bit_cast<u32>(scaled_value);
}

// Calls 08BE9B60 on the global object at 08D76A34 with the word at a0+8.
GT_FUNCTION(0x0896BA28u, func_0896BA28, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76A3C;
    StringTree_erase_subtree(game, &g_mwidget_property_map, argument_value);
}

GT_FUNCTION(0x0896BA78u, func_0896BA78, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_mwidget_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// 0x0896BABC (a0 = object): the destructor. Store the vtable 0x08CB92F8 and 0x08CB9530 at +0x38, free_if_not_null on
// the word at +0x80, destroy_widget_member_and_free on the word at +0xD0, then the object at +0xCC - 0xC is released when it is not the
// table 0x08D74FD0 (exchange_and_add answers > 0, else String_free_block); release +0xA0, Class_08CCEF10_destroy(+0x84),
// mNode_destroy_2(a0), and free_memory(a0, 0xF0, 4). v0 = the last answer.
GT_FUNCTION(0x0896BABCu, mWidget_destroy_and_free, Void, (Game &game, Ptr<mWidget> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mWidget;
    self->secondary_method_table = methods_08CB9530;
    free_if_not_null(game, self->allocated_buffer);
    destroy_widget_member_and_free(game, self->fD0);
    const u32 holder = self->tooltip_key;
    const u32 tail = holder - 0xCu;
    if (tail != &g_empty_string_sentinel) {
        const u32 code = exchange_and_add(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(code) <= 0) String_free_block(game, tail);
    }
    gt_core_holder_destroy(game, address_of(self->core_holder));
    Class_08CCEF10_destroy(game, address_of(self->child));
    mNode_destroy_2(game, pointer_cast<mNode>(self));
    free_memory(game, self);
}

// Initialises the object at a0: its vtable 0x08CB92F8 at +0 and 0x08CB9530 at +0x38 (the sub-object link), then the calls 0x08965B78 on
// its +0x80 member and 0x08968F98 on its +0xD0 member. When the table at +0xCC is not the static one (0x08D74FD0), 0x08B60804 measures it,
// and a non-positive answer reports through 0x08B8542C. Finally 0x08A5B9EC on +0xA0 and 0x089B8884 on +0x84 run, and 0x089BBAC8 on the object.
GT_FUNCTION(0x0896BB6Cu, mWidget_destroy, Word, (Game &game, Ptr<mWidget> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mWidget;
    self->secondary_method_table = methods_08CB9530;
    free_if_not_null(game, self->allocated_buffer);
    destroy_widget_member_and_free(game, self->fD0);
    const u32 table = self->tooltip_key;
    const u32 first = table - 0xCu;
    if (first != &g_empty_string_sentinel) {
        const u32 status = exchange_and_add(game, table - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) String_free_block(game, first);
    }
    gt_core_holder_destroy(game, address_of(self->core_holder));
    Class_08CCEF10_destroy(game, address_of(self->child));
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

// mWidget_construct_2(this): constructor — base mNode_construct, vtables 0x08CB92F8 / 0x08CB9530, the size 128 x 128
// at +0x70, the children +0x84 (Class_08CCEF10_construct_2), the null value +0xA0 (func_0897D9C0), the default flags
// (+0xE0 / +0xE4), scales and anchors.
GT_FUNCTION(0x0896BDF8u, mWidget_construct_2, Void, (Game &game, Ptr<mWidget> self)) {
    constexpr u32 kNullValue = &g_empty_holder;
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x10u);
    (void)mNode_construct(game, pointer_cast<mNode>(self));
    self->method_table = methods_of_mWidget;
    self->secondary_method_table = methods_08CB9530;
    self->height = 128.0f;
    self->width = 128.0f;
    self->y = 0u;
    self->x = 0u;
    self->allocated_buffer = 0u;
    (void)Class_08CCEF10_construct_2(game, address_of(self->child), pointer_cast<Object_08808D54>(self));
    (void)func_0897D9C0(game, address_of(self->core_holder), kNullValue);
    u32 flags = self->fE0;
    flags = ((flags & ~0x3FFFu) | 0x4000u) & ~0x8000u;
    flags = ((flags | 0x10000u) & ~0x1E0000u & ~0x600000u) | (2u << 21);
    flags = ((flags & ~0x800000u) | 0x1000000u) & ~0x2000000u;
    flags |= 0x04000000u | 0x08000000u | 0x10000000u | 0x20000000u | 0x40000000u | 0x80000000u;
    self->control_flags &= ~0x1FFu;
    self->opacity = 1.0f;
    self->tooltip_key = kEmptyString;
    self->cursor_align_y = 0.5f;
    self->cursor_angle = -22.5f;
    self->fE0 = flags;
    self->center_x = 0.5f;
    self->center_y = 0.5f;
    put(game, self + 172u, 0u);
    self->skew_y = 0u;
    self->scale_x = 1.0f;
    self->scale_y = 1.0f;
    for (const u32 at : {188u, 192u, 196u, 208u}) put(game, self + at, 0u);
    self->cursor_align_x = 0.5f;
}

} // namespace gt::game
