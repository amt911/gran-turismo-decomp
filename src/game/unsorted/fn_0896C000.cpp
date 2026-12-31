// Functions from 0896C000 on, in address order.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0896C068u, func_0896C068, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_mwidget_property_map(game);
    }
    func_0896BF44(game, object);
}

// As 0896457C for the object at self + 0x24, with 0x08A76AAC(slot, 0x08CF6ED8) first (slot = sp + 0).
GT_FUNCTION(0x0896D65Cu, reset_value_to_empty, Void, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    const u32 self = object + 0x24u;
    GT_LOCAL(u32, slot, 0u);
    Holder_copy_2(game, address_of(slot), &g_empty_holder);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    gt_core_holder_destroy(game, &slot);
}

// mWidget_reset_value_and_destroy_tree(this, x): the member +0xA0 reset (func_0897D9C0 from kLookupTable), reset_value_to_empty(+0xD0,
// x, this) when set, then mNode_destroy_tree_if_mode_three(this, x).
GT_FUNCTION(0x0896D6A4u, mWidget_reset_value_and_destroy_tree, Void, (Game &game, Ptr<Object_08969B48> self, u32 x)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_0897D9C0(game, &local_0, kLookupTable);
    if (self + 0xA0u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0xA0u, local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    if (const u32 object = self->f38.f98; object != 0u) (void)reset_value_to_empty(game, object);
    mNode_destroy_tree_if_mode_three(game, self);
}

// func_08C723C0 with other constants:
GT_FUNCTION(0x0896D98Cu, mWidget_doRequestSize, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return update_node_tree(game, self, 0x0u);
}

// Holders from members (holder_from_member): mWidget_first_actor (+0x90 of mWidget_holder_from's object).
GT_FUNCTION(0x0896DBC4u, mWidget_first_actor, Void, (Game &game, u32 out, Ptr<Object_0880B184_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)mWidget_holder_from(game, address_of(local_0), source);
    const Ptr<Object_0896DBC4_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    local_4 = object->first_actor;
    (void)Holder_copy_2(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
    (void)gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_0);
}

//REG HOT116(0x08892C28u, format_report_times, Word);
// mWidget_copy_from(self, other): the copy-assignment self = other after mNode_copy_from(self). Nothing more when other is 0. Copies
// the 16 bytes at +0x70 (unless same), runs func_089B8BA0(self + 0x84), then for every node of other's chain (+0x90, next at +0x54)
// clone_object(frame, node), mActor_holder_from_2(frame +4, frame) and insert_child_before(self + 0x84, frame word +4, self->+0x90),
// destroying both frame objects; the ten floats at +0xA4..+0xC8; String_assign(self + 0xCC, other + 0xCC); the bit fields of
// the word at +0xE0 one at a time (bits 0-14, 16, 17, 18-20, 21-22, 23, 24, 25) and of +0xE4 (bits 0-1 copied, bit 2 set, bits
// 3-4 cleared); when bit 17 is set and other has a block at +0xD0 it is copied to self's (created by create_transform when
// missing; gt_core_holder_reset for the value object at +0x24); the floats +0xD4..+0xDC; sync_transform_block(self); finally the 0x32 bytes at
// the +0x80 blocks when both exist.
GT_FUNCTION(0x0896E9F4u, mWidget_copy_from, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_0896E9F4_1> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08969500_3, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mNode_copy_from(game, pointer_cast<mNode>(self), other);
    if (other == 0u) return;
    const auto insert = [](u32 destination, u32 source, unsigned position, unsigned size) {
        const u32 mask = ((1u << size) - 1u) << position;
        return (destination & ~mask) | ((source << position) & mask);
    };
    const auto extract = [](u32 source, unsigned position, unsigned size) { return (source >> position) & ((1u << size) - 1u); };
    const Ptr<Object_0896E9F4_inner> inner = address_of(self->rect);
    const Ptr<Object_0896E9F4_other_inner> other_inner = other + 0x70u;
    if (inner != other_inner) {
        const u32 a = other_inner->fC;
        const Ptr<Object_0896E9F4_b> b = word(game, other + 0x70u);
        const u32 c = other_inner->f4;
        const u32 d = other_inner->f8;
        bits(inner->fC) = a;
        put(game, self + 0x70u, b);
        inner->f4 = c;
        bits(inner->f8) = d;
    }
    const Ptr<Object_0896D850_children> list = address_of(self->children);
    func_089B8BA0(game, pointer_cast<Object_089B8804>(list));
    Ptr<Object_0896E9F4_node> node = other->node;
    const Ptr<Object_08808D54> extra = list->first_child;
    while (node != 0u) {
        clone_object(game, pointer_cast<Object_08A77444>(&local_0), pointer_cast<Object_08A77444_1>(node));
        mActor_holder_from_2(game, address_of(local_4), &local_0);
        gt_core_holder_destroy(game, &local_0.holder);
        insert_child_before(game, pointer_cast<Object_089B8804>(list), local_4, extra);
        gt_core_holder_destroy(game, &local_4);
        node = node->f54;
    }
    for (u32 offset = 0xA4u; offset <= 0xC8u; offset += 4u) put(game, self + offset, word(game, other + offset));
    String_assign(game, address_of(self->tooltip_key), address_of(other->fCC));
    u32 flags = insert(self->state_flags, other->flags, 0u, 4u);
    self->state_flags = flags;
    static constexpr unsigned kFields[][2] = {{4u, 4u}, {8u, 4u}, {12u, 1u}, {13u, 1u}, {14u, 1u}};
    for (const auto &field : kFields) {
        flags = insert(flags, extract(other->flags, field[0], field[1]), field[0], field[1]);
        self->state_flags = flags;
    }
    flags = insert(flags, u16_at(game, other + 0xE2u), 16u, 1u);
    self->state_flags = flags;
    flags = insert(flags, extract(other->flags, 17u, 1u), 17u, 1u);
    self->state_flags = flags;
    if ((flags & 0x20000u) != 0u) {
        const Ptr<Object_0896E9F4_current> source = other->fD0;
        if (source != 0u) {
            Ptr<Object_08965B24> target = self->transform;
            if (target == 0u) {
                target = create_transform(game);
                self->transform = target;
            }
            const Ptr<Object_0896E9F4_current> current = other->fD0;
            if (target != current) {
                const u32 a = current->f0;
                const u32 b = current->f4;
                const u32 c = current->f8;
                const u32 d = current->fC;
                target->f0 = a;
                target->f4 = b;
                target->f8 = c;
                target->fC = d;
            }
            if (target + 0x10u != current + 0x10u) {
                const u32 a = current->f1C;
                const u32 b = current->f10;
                const u32 c = current->f14;
                const u32 d = current->f18;
                target->f1C = a;
                target->f10 = b;
                target->f14 = c;
                target->f18 = d;
            }
            bits(target->timer) = current->timer;
            if (target + 0x24u != current + 0x24u) gt_core_holder_reset(game, target + 0x24u, current->holder);
            u32 tail = insert(target->flags, current->flags, 0u, 1u);
            target->flags = tail;
            tail = insert(tail, extract(current->flags, 1u, 1u), 1u, 1u);
            target->flags = tail;
            flags = self->state_flags;
        }
    }
    const u32 d4 = other->fD4;
    const u32 d8 = word(game, other + 0xD8u);
    const u32 dc = other->fDC;
    bits(self->fD4) = d4;
    put(game, self + 0xD8u, d8);
    bits(self->fDC) = dc;
    u32 second = self->layout_flags;
    static constexpr unsigned kMoreFields[][2] = {{18u, 1u}, {19u, 1u}, {20u, 1u}};
    for (const auto &field : kMoreFields) {
        flags = insert(flags, extract(other->flags, field[0], field[1]), field[0], field[1]);
        self->state_flags = flags;
    }
    second = insert(second, other->fE4, 0u, 1u);
    self->layout_flags = second;
    second = insert(second, extract(other->fE4, 1u, 1u), 1u, 1u);
    second |= 4u;
    second = insert(second, 0u, 3u, 2u);
    self->layout_flags = second;
    flags = insert(flags, extract(other->flags, 21u, 2u), 21u, 2u);
    self->state_flags = flags;
    flags = insert(flags, extract(other->flags, 23u, 1u), 23u, 1u);
    self->state_flags = flags;
    flags = insert(flags, u8_at(game, other + 0xE3u), 24u, 1u);
    self->state_flags = flags;
    flags = insert(flags, extract(other->flags, 25u, 1u), 25u, 1u);
    self->state_flags = flags;
    sync_transform_block(game, self);
    const Ptr<Object_0896E9F4_target_block> target_block = pointer_cast<Object_0896E9F4_target_block>(self->pack_options);
    if (target_block == 0u) return;
    const Ptr<Object_0896E9F4_source_block> source_block = other->source_block;
    if (source_block == 0u) return;
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, target_block + offset, word(game, source_block + offset));
    const u32 last = source_block->last;
    target_block->f30 = last;
}

// When `self` has flag 4 at +0x60 and bit 27 at +0xE0, builds an object from a fixed name, hands it `item` and `value` through slot 0xCC
// and returns what slot 0x3C of the child it gives back answers. Returns 1 otherwise; bit 27 is cleared when no object could be built.
GT_FUNCTION(0x0896F7C4u, mWidget_call_named_method_with_two_values, Word, (Game &game, Ptr<mWidget> self, u32 item, u32 value)) {
    GT_FRAME(0x50u);
    if ((self->event_flags & 4u) == 0u || (self->fE0 & 0x08000000u) == 0u) return 1u;
    GT_LOCAL(u32, item_slot, 8u);
    GT_LOCAL(u32, item_holder, 0xCu);
    GT_LOCAL(Object_08A69B3C, name, 0x10u);
    GT_LOCAL(u32, made, 0x14u);
    GT_LOCAL(u32, output, 0x18u);
    const u32 array = frame.at(0x1Cu);
    const u32 array_end = frame.at(0x24u);
    GT_LOCAL(u32, value_slot, 0u);
    GT_LOCAL(u32, value_holder, 4u);
    Holder_make_empty(game, address_of(made));
    Symbol_from_text(game, &name, text_08CA2B28);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(made), address_of(name));
    Symbol_release(game, &name.symbol);
    if (made == 0u) {
        self->fE0 &= ~0x08000000u;
        gt_core_holder_destroy(game, &made);
        return 1u;
    }
    Holder_make_empty(game, address_of(output));
    for (u32 element = array; element != array_end; element += 4u) Holder_make_empty(game, element);
    item_slot = item;
    Holder_copy_2(game, address_of(item_holder), address_of(item_slot));
    gt_core_holder_reset(game, array, item_holder);
    gt_core_holder_destroy(game, &item_holder);
    value_slot = value;
    Holder_copy_2(game, address_of(value_holder), address_of(value_slot));
    gt_core_holder_reset(game, array + 4u, value_holder);
    gt_core_holder_destroy(game, &value_holder);
    const u32 object = made;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCCu, {object, address_of(output), 2u, array});
    const u32 child = output;
    u32 result = 1u;
    if (child != 0u) result = call_virtual(game, child, 0x3Cu, {child}).v0;
    for (u32 element = array_end; element != array;) {
        element -= 4u;
        gt_core_holder_destroy(game, element);
    }
    gt_core_holder_destroy(game, &output);
    gt_core_holder_destroy(game, &made);
    return result;
}

} // namespace gt::game
