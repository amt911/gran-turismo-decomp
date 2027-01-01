// Functions from 08BE0000 on, in address order.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BE0548u, install_callbacks, Word, (Game &game, Ptr<Object_08BE0548> self)) {
    const Ptr<Object_08BE0548_target> target = self->target;
    self->f10 = 0x08BE09C0u;
    self->callback_context = self;
    target->f78 = self;
    target->f74 = 0x08BE08B4u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BE08B4u;
}

GT_FUNCTION(0x08BE0578u, func_08BE0578, Word, (Game &)) {
    return 0x08BE16D0u;
}

GT_FUNCTION(0x08BE0584u, func_08BE0584, Word, (Game &)) {
    return 0x08BE1430u;
}

GT_FUNCTION(0x08BE0590u, set_callbacks_enabled, Word, (Game &game, Ptr<Object_08BE0590> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    const Ptr<Object_08BE0590_result> target = self->target;
    if (enable != 0u) {
        target->f6C = 0x08BE10C4u;
        target->f74 = 0x08BE0EB8u;
        target->callback_context = self;
        target->second_callback_context = self;
        return target;
    }
    target->second_callback_context = self;
    target->f74 = 0x08BE0EB8u;
    target->f6C = 0u;
    target->callback_context = 0u;
    return 0x08BE0EB8u;
}

GT_FUNCTION(0x08BE05E4u, install_callbacks_2, Word, (Game &game, Ptr<Object_08BE05E4> self)) {
    const Ptr<Object_08BE05E4_target> target = self->target;
    self->f10 = 0x08BE0FC4u;
    self->f14 = self;
    target->callback_context = self;
    target->callback = 0x08BE0EB8u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BE0EB8u;
}

GT_FUNCTION(0x08BE0614u, set_callbacks_enabled_2, Word, (Game &game, Ptr<Object_08BE0614> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    const Ptr<Object_08BE0614_result> target = self->target;
    if (enable != 0u) {
        target->callback = 0x08BE0AC0u;
        target->second_callback = 0x08BE08B4u;
        target->callback_context = self;
        target->second_callback_context = self;
        return target;
    }
    target->second_callback_context = self;
    target->second_callback = 0x08BE08B4u;
    target->callback = 0u;
    target->callback_context = 0u;
    return 0x08BE08B4u;
}

GT_FUNCTION(0x08BE0668u, Class_08CC6910_call_child_method, Word, (Game &game, Ptr<Object_08BE0668> self)) {
    const Ptr<Object_08BE0828_2> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BE0668_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BE068Cu, Class_08CC68A8_call_child_method, Word, (Game &game, Ptr<Object_08BE068C> self)) {
    const Ptr<Object_08BE079C_2> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BE068C_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BE13DCu, lock_weak_pointer, Void, (Game &game, Ptr<Object_08BE13DC> out, Ptr<Object_08AC032C> source)) {
    const Ptr<Object_08BC0DA8_block> control = source->control;
    out->control_block = control;
    if (control != 0u) {
        for (;;) {
            const u32 uses = control->reference_count;
            if (uses == 0u) break;
            if (control->reference_count == uses) {
                control->reference_count = uses + 1u;
                break;
            }
        }
    }
    const u32 object = source->weak_object;
    out->f0 = object;
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BE1528u, lock_weak_pointer_2, Void, (Game &game, Ptr<Object_08BE1528> out, Ptr<Object_08AC032C> source)) {
    const Ptr<Object_08BC0DA8_block> control = source->control;
    out->control_block = control;
    if (control != 0u) {
        for (;;) {
            const u32 uses = control->reference_count;
            if (uses == 0u) break;
            if (control->reference_count == uses) {
                control->reference_count = uses + 1u;
                break;
            }
        }
    }
    const u32 object = source->weak_object;
    out->f0 = object;
}

// Destroys the members of the object: releases its shared and weak blocks, frees its text, then resets its vtable.
GT_FUNCTION(0x08BE1AD4u, Class_08CC68D0_destroy, Word, (Game &game, Ptr<Object_08BE0828_2> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_08BE0668_table>(methods_08CC68D0);
    const u32 first = object->f68;
    if (first != 0u) release_block(game, first);
    const u32 text = object->text.string_data;
    if (text - 0xCu != data_shared_empty_cell) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, text - 0xCu);
    }
    const u32 offsets[4] = {0x4Cu, 0x44u, 0x3Cu, 0x2Cu};
    for (const u32 offset : offsets) {
        if (offset == 0x2Cu) object->method_table = pointer_cast<Object_08BE0668_table>(methods_08CC68F0);
        const u32 block = word(game, object + offset);
        if (block != 0u) release_block(game, block);
    }
    const u32 weak = object->weak_count;
    if (weak != 0u && count_down(game, weak + 8u)) call_virtual(game, weak, 0xCu, {weak});
    object->method_table = pointer_cast<Object_08BE0668_table>(methods_08CC3000);
    return methods_08CC3000;
}

// Destructor of `self`: releases its shared blocks, its text (at +0x50, unless it is the empty one) and its weak block (+0x24),
// then calls 0x08B64654 on it.
GT_FUNCTION(0x08BE1DA4u, Class_08CC68D0_destroy_and_free, Void, (Game &game, Ptr<Object_08BE0828_2> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08BE0668_table>(methods_08CC68D0);
    release_block(game, self->f68);
    const u32 text = self->text.string_data;
    if (text - 0xCu != data_shared_empty_cell) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, text - 0xCu);
    }
    release_block(game, self->f4C);
    release_block(game, self->f44);
    release_block(game, self->body);
    const u32 base_block = self->base_block;
    self->method_table = pointer_cast<Object_08BE0668_table>(methods_08CC68F0);
    release_block(game, base_block);
    const u32 weak = self->weak_count;
    if (weak != 0u && count_down(game, weak + 8u)) call_virtual(game, weak, 0xCu, {weak});
    self->method_table = pointer_cast<Object_08BE0668_table>(methods_08CC3000);
    operator_delete(game, self);
}

// Calls the function pointer at +0x10 with the word at +0xC.
GT_FUNCTION(0x08BE3BC0u, func_08BE3BC0, Word, (Game &game, Ptr<Object_08BE3BC0> self)) {
    const u32 method = self->method;
    const u32 argument_value = self->fC;
    low_word_before(game, self);
    return call_address(game, method, {argument_value}).v0;
}

// 0x08BE3BD0 (a1 = a list node, a2 = an amount): allocates a 0x1C-byte record (0x08B62344), copies the node's +0xC and +0x14 links into it
// with the amount at +0x18, moves the amount from the node's +0x18 to its +0x14, and links the record in as the node's new first entry
// (the node's list head at +0, and the record's owner at +0x10). v0 is the record, or 0 when the allocation failed.
GT_FUNCTION(0x08BE3BD0u, split_off_block, Word, (Game &game, Ptr<Object_08BE3BD0>, Ptr<Object_08BE3BD0_1> node, u32 amount)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BE3BD0_1> record = static_cast<u32>(operator_new(game, 0x1Cu));
    if (record != 0u) {
        record->capacity = amount;
        record->start = node->start;
        record->after_block = node->after_block;
        const Ptr<Object_08BE3BD0_1> owner_link = node->after_block;
        node->start += amount;
        node->capacity -= amount;
        record->before_block = node;
        if (owner_link != 0u) owner_link->before_block = record;
        const Ptr<Object_08BE3BD0_head> head = node->head;
        node->after_block = record;
        if (head == 0u) {
            record->head = 0u;
        } else {
            record->previous = 0u;
            record->head = head;
            record->next = head->next;
            const Ptr<Object_08BE3BD0_1> head_next = head->next;
            if (head_next != 0u) head_next->previous = record;
            head->next = record;
        }
    }
    return record;
}

} // namespace gt::game
