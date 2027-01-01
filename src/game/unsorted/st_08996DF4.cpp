// Structured rewrites of functions from 08996DF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996DF4 {

using namespace gt::game::structured;

namespace {

// Registers a method on `self` with one 8-byte value copied from `source` into the frame at `slot`.
static void bind_value_062(Runtime &rt, AllegrexContext &ctx, u32 binder, u32 self, u32 name, u32 slot, u32 source) {
    const u32 high = word(rt, source + 4u);
    const u32 low = word(rt, source);
    put(rt, slot, low);
    put(rt, slot + 4u, high);
    give(ctx, source);
    call(rt, ctx, binder, {self, name, slot, low, high});
}

// Registers a property on `self` with two 8-byte values copied from the sources into the two frame slots.
static void bind_values_062(Runtime &rt, AllegrexContext &ctx, u32 binder, u32 self, u32 name, u32 first_slot,
                            u32 first_source, u32 second_slot, u32 second_source) {
    const u32 first_high = word(rt, first_source + 4u);
    const u32 second_high = word(rt, second_source + 4u);
    const u32 first_low = word(rt, first_source);
    const u32 second_low = word(rt, second_source);
    put(rt, first_slot, first_low);
    put(rt, first_slot + 4u, first_high);
    put(rt, second_slot, second_low);
    put(rt, second_slot + 4u, second_high);
    give(ctx, first_low);
    call(rt, ctx, binder, {self, name, first_slot, second_slot, first_high, second_high});
}

// True when the key of the node (the word 0x08A7BCC0 points at) is the name held at `name`.
static bool key_is_062(Runtime &rt, AllegrexContext &ctx, u32 node, u32 name) {
    const u32 key = word(rt, call(rt, ctx, 0x08A7BCC0u, {node}));
    return key == word(rt, name);
}

} // namespace

} // namespace st_08996DF4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08996DF4;

// Script method (self = holder pointer, source, argument count, block). With exactly one argument it rebuilds the object in
// `self` from it, then calls the object's method +0x88 twice with a new number object (index 0 and 1).
GT_FUNCTION(0x08996DF4u, MScrollClip_getTargetPosition, Word, (Game &game, Ptr<Object_08996DF4> self, u32 source, u32 count, Ptr<Object_0880B184_2> block)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    if (count != 1u) return 1u;

    GT_LOCAL(u32, values, 0x10u);
    GT_LOCAL(u32, holder, 0xCu);
    mWidget_holder_from(game, address_of(values), block);
    mScrollClip_holder_from(game, address_of(holder), source);
    const Ptr<Object_089699D8> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    compute_target_scroll_position(game, object, values, &local_14, &local_18);

    GT_LOCAL(u32, replacement, 8u);
    gt_core_holder_destroy(game, &holder);
    ArrayObject_make(game, &replacement, 2u);
    const u32 replacement_object = replacement;
    if (self != address_of(replacement)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), replacement_object);
    gt_core_holder_destroy(game, &replacement);

    const Ptr<Object_08996DF4_first> first = self->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08996DF4_first_table> first_table = first->method_table;
    const float first_number = local_14;
    GT_LOCAL(u32, first_holder, 4u);
    const u32 first_method = first_table->first_method;
    adhoc_new_float_object(game, address_of(first_holder), first_number);
    call_address(game, first_method, {first, 0u, address_of(first_holder)});
    gt_core_holder_destroy(game, &first_holder);

    const Ptr<Object_08996DF4_first> second = self->f0;
    if (second == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08996DF4_first_table> second_table = second->method_table;
    const float second_number = local_14;
    GT_LOCAL(u32, second_holder, 0u);
    const u32 second_method = second_table->first_method;
    adhoc_new_float_object(game, address_of(second_holder), second_number);
    call_address(game, second_method, {second, 1u, address_of(second_holder)});
    gt_core_holder_destroy(game, &second_holder);
    return gt_core_holder_destroy(game, &values);
}

// Script accessor (self = holder pointer, -, mode, value). Mode 0 copies the object that 0x08995DA8 gives into `self`;
// mode 1 hands `value`, converted by 0x08A76ABC, to 0x08996F50 on the object. Other modes do nothing.
GT_FUNCTION(0x08996F6Cu, mScrollClip_on_follow_path_end, Word, (Game &game, u32 self, u32 source, u32 mode, Ptr<u32> value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    if (mode == 0u) {
        mScrollClip_holder_from(game, address_of(holder), source);
        const Ptr<Object_08995DA8> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08995DA8_result> result = func_08995DA8(game, object);
        if (result != self) gt_core_holder_reset(game, self, result->holder);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(Object_08996F50_1, converted, 4u);
    mScrollClip_holder_from(game, address_of(holder), source);
    Holder_copy_3(game, address_of(converted), value);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    assign_held_reference(game, object, &converted);
    gt_core_holder_destroy(game, &converted.held_reference);
    return gt_core_holder_destroy(game, &holder);
}

// Picks the node held at self+0x154 and runs 0x089966DC(self, node, first, second) on it; returns 1 if it ran, else 0.
// When 0x08969330 says so, the node is first replaced by the first one of the list that 0x08968C84 accepts.
GT_FUNCTION(0x08997C1Cu, compute_focused_scroll_position, Word, (Game &game, Ptr<Object_089699D8> self, Ptr<float> first, Ptr<float> second)) {
    GT_FRAME(0x20u);
    if (mWidget_get_focus(game, pointer_cast<mWidget>(self)) == 0u) {
        const Ptr<Object_08808D54> head = self->source.f4;
        if (head == 0u || head->f4 == 0u) {
            return 0u;
        }
        compute_target_scroll_position(game, self, head, first, second);
        return 1u;
    }
    const Ptr<Object_08968668> list = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    if (list == 0u) {
        return 0u;
    }
    Ptr<Object_08808D54> node = get_focused_widget(game, list);
    while (node != 0u && mWidget_get_can_focus(game, node) == 0u) {
        node = func_08965CE0(game, node);
    }
    if (node == 0u) {
        return 0u;
    }
    gt_core_object_retain_weak(game, node);
    const Ptr<Object_08808D54> old = self->source.f4;
    if (old != 0u) gt_core_object_release_weak(game, old);
    self->source.f4 = node;
    compute_target_scroll_position(game, self, node, first, second);
    return 1u;
}

// Resets the object: releases the node at +0x154, frees the two vectors at +0x158 and +0x164, resets the flags at +0x12C
// and the value at +0x178, and replaces the holders at +0x180 and +0x184 with ones made from 0x08CF6ED8.
GT_FUNCTION(0x08998B70u, mScrollClip_reset_contents, Word, (Game &game, Ptr<Object_089699D8> self, u32 a1)) {
    GT_FRAME(0x40u);
    mScrollable_reset_tree_and_holders(game, self, a1);
    const Ptr<Object_08808D54> node = self->source.f4;
    if (node != 0u) gt_core_object_release_weak(game, node);
    self->source.f4 = 0u;
    self->scrollbar = 0u;

    const u32 taken = frame.at(0xCu);  // the begin, end and capacity of the vector being freed
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 begin = bits(self->source.f8[i].f0);
        const u32 end = self->source.f8[i].f4;
        const u32 capacity = bits(self->source.f8[i].f8);
        put(game, taken, begin);
        put(game, taken + 4u, end);
        self->source.f8[i].f0 = 0.0f;
        self->source.f8[i].f4 = 0u;
        self->source.f8[i].f8 = 0.0f;
        put(game, taken + 8u, capacity);
        func_08BF0F4C(game, begin, end);
        const u32 storage = word(game, taken);
        if (storage != 0u) free_memory(game, storage);
        put(game, self + 0x170u + i * 4u, 0u);
    }

    const u32 flags = with_bit_field(with_bit_field(self->f12C, 0u, 2u, 1u), 2u, 3u, 2u);
    self->follow_path_position = 1.0f;
    self->f12C = flags;
    self->f17C = 0u;

    GT_LOCAL(u32, first_holder, 8u);
    Holder_copy_2(game, address_of(first_holder), &g_empty_holder);
    const u32 first_object = first_holder;
    if (self + 0x180u != address_of(first_holder)) gt_core_holder_reset(game, self + 0x180u, first_object);
    gt_core_holder_destroy(game, &first_holder);

    const Ptr<Object_089D83F4> target = self->animation;
    if (target != 0u) mInterpolator_set_total_time(game, target, self->f188);

    GT_LOCAL(u32, second_holder, 4u);
    func_089D8A68(game, address_of(second_holder), &g_empty_holder);
    const u32 second_object = second_holder;
    if (self + 0x184u != address_of(second_holder)) gt_core_holder_reset(game, self + 0x184u, second_object);
    return gt_core_holder_destroy(game, &second_holder);
}

// Sorts the nodes of the owner's list (from +0xF4, skipping `skip`) into its five slots +0x124..+0x134 by their key
// name, then applies a freshly built value to the node at +0x124 and to the owner.
GT_FUNCTION(0x08999CB4u, bind_scroll_box_children, Void, (Game &game, Ptr<mScrollBox> self, u32 skip)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, name_a, 4u);
    GT_LOCAL(Object_08A69B3C, name_b, 8u);
    GT_LOCAL(Object_08A69B3C, name_c, 0xCu);
    GT_LOCAL(Object_08A69B3C, name_d, 0x10u);
    GT_LOCAL(u32, temporary, 0x14u);
    self->holder = 0u;
    self->second_child = 0u;
    self->f12C = 0u;
    self->second_widget = 0u;
    self->first_widget = 0u;
    Symbol_from_text(game, &name_a, text_08CA45A4);
    Symbol_from_text(game, &name_b, text_08CA45B0);
    Symbol_from_text(game, &name_c, text_08CA45B8);
    Symbol_from_text(game, &name_d, text_08CA45C4);

    for (Ptr<Object_08808D54> node = self->child_list; node != 0u; node = func_08968A38(game, node)) {
        if (node == skip) continue;
        if (self->second_child == 0u && key_is_062(game.rt, game.ctx, node, address_of(name_a))) {
            self->second_child = node;
            self->f12C = 0u;
            func_08969160(game, &temporary);
            const Ptr<Object_08808D54> chosen = self->second_child;
            GT_LOCAL(Object_08A69B3C, field_name, 0u);
            Symbol_from_text(game, &field_name, text_08CA45B0);
            lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(chosen), address_of(temporary), address_of(field_name));
            Symbol_release(game, &field_name.symbol);
            const Ptr<Object_08808D54> text = temporary;
            if (text != 0u) self->f12C = text;
            gt_core_holder_destroy(game, &temporary);
        } else if (self->f12C == 0u && key_is_062(game.rt, game.ctx, node, address_of(name_b))) {
            self->f12C = node;
        } else if (self->second_widget == 0u && key_is_062(game.rt, game.ctx, node, address_of(name_c))) {
            self->second_widget = node;
        } else if (self->first_widget == 0u && key_is_062(game.rt, game.ctx, node, address_of(name_d))) {
            self->first_widget = node;
        } else if (self->holder == 0u) {
            const u32 wanted_class = mScrollRange_the_class(game);
            if (gt_game_isInstanceOf(game, node, wanted_class) != 0u) self->holder = node;
        }
    }

    const Ptr<Object_08808D54> target = self->holder;
    if (target != 0u) {
        mAdjustment_new_object_2(game, &temporary);
        const u32 built = temporary;
        set_oriented_adjustment(game, self->holder, built);
        set_weak_held_object(game, self, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    Symbol_release(game, &name_d.symbol);
    Symbol_release(game, &name_c.symbol);
    Symbol_release(game, &name_b.symbol);
    Symbol_release(game, &name_a.symbol);
}

} // namespace gt::game

