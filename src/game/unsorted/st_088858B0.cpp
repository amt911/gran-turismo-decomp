// Structured rewrites of functions from 088858B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = this, f12 = scale: 0x08885994(this->+0xC, this->+8), then finishes with the tail call 0x08884C80(this->+0xC, scale).
GT_FUNCTION(0x08885B50u, swap_buffer_and_advance_time, Void, (Game &game, Ptr<Object_0886AAA4_1> self, float scale)) {
    GT_FRAME(0x20u);
    swap_in_ready_back_buffer(game, pointer_cast<Object_088737EC>(self->target), self->source);
    {
        const Ptr<Object_088737EC> held = pointer_cast<Object_088737EC>(self->target);
        frame.close();
        advance_looping_time(game, held, scale);
        (void)scale;  // the scale (f12) is passed on by the tail call's caller convention
    }
}

// a0 = this: destroys the members at +0x190 and +0x194 through their virtual +0x2C, runs the base teardown 0x08884B98,
// frees the blocks behind +0x188 and +0x184, releases the reference at +0x6C and finally destroys the sub-object at +0x50.
GT_FUNCTION(0x08885CECu, destroy_owned_blocks_and_reference, Void, (Game &game, Ptr<Object_088737EC> self)) {
    GT_FRAME(0x20u);
    u32 member = word(game, self + 0x190u);
    if (member != 0u) {
        call_virtual(game, member, 0x2Cu, {member});
        put(game, self + 0x190u, 0u);
    }
    member = word(game, self + 0x194u);
    if (member != 0u) {
        call_virtual(game, member, 0x2Cu, {member});
        put(game, self + 0x194u, 0u);
    }
    release_held_object_via_virtual(game, self);
    const u32 empty = data_shared_empty_cell;
    u32 block = self->string.string_data;
    if (block - 0xCu != empty) {
        if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            free_memory_3(game, block - 0xCu);
        }
    }
    block = word(game, self + 0x184u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            free_memory_3(game, block - 0xCu);
        }
    }
    release_block(game, bits(self->second_node.fC));
    self->f48.f8[0u] = methods_08CC1798;
    func_08AF86DC(game, address_of(self->f48.f8[0u]));
}

// a0 = this: stores vtable 0x08CC16E8, runs 0x0888598C(this), releases the object at +0xC (0x08885CEC, 0x08B64654), clears
// +0xC, stores vtable 0x08CBF428 and finishes with the tail call 0x08B64654(this).
GT_FUNCTION(0x08885E48u, Class_08CC16E8_destroy_and_free, Void, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0886AAA4_table>(methods_08CC16E8);
    func_0888598C(game, pointer_cast<Object_0888598C>(self));
    const Ptr<Object_088737EC> held = pointer_cast<Object_088737EC>(self->target);
    if (held != 0u) {
        destroy_owned_blocks_and_reference(game, held);
        operator_delete(game, held);
    }
    self->target = 0u;
    self->method_table = pointer_cast<Object_0886AAA4_table>(methods_08CBF428);
    frame.close();
    operator_delete(game, self);
}

// a0 = this: stores vtable 0x08CC16E8, runs 0x0888598C(this), releases the object at +0xC (0x08885CEC, 0x08B64654), clears
// +0xC, stores vtable 0x08CBF428 (also left in v0).
GT_FUNCTION(0x08885F14u, destroy_held_subobject, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC16E8;
    func_0888598C(game, pointer_cast<Object_0888598C>(self));
    const Ptr<Object_088737EC> held = self->record_holder;
    if (held != 0u) {
        destroy_owned_blocks_and_reference(game, held);
        operator_delete(game, held);
    }
    self->record_holder = 0u;
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// Tail-calls the virtual method at vtable slot +0x18 of the member object at self+4.
GT_FUNCTION(0x08886EDCu, func_08886EDC, Word, (Game &game, Ptr<Object_08886E88> self)) {
    const Ptr<Object_08887054_1> object = self->member;
    const Ptr<Object_08886EDC_table> table = object->method_table;
    const u32 target = table->f18;
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x1C of the member object at self+4.
GT_FUNCTION(0x08886EF4u, func_08886EF4, Word, (Game &game, Ptr<Object_08886E88> self)) {
    const Ptr<Object_08887054_1> object = self->member;
    const Ptr<Object_08886EDC_table> table = object->method_table;
    const u32 target = table->f1C;
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x20 of the member object at self+4.
GT_FUNCTION(0x08886F0Cu, func_08886F0C, Word, (Game &game, Ptr<Object_08886E88> self)) {
    const Ptr<Object_08887054_1> object = self->member;
    const Ptr<Object_08886EDC_table> table = object->method_table;
    const u32 target = table->f20;
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x24 of the member object at self+4.
GT_FUNCTION(0x08886F24u, func_08886F24, Word, (Game &game, Ptr<Object_08886E88> self)) {
    const Ptr<Object_08887054_1> object = self->member;
    const Ptr<Object_08886EDC_table> table = object->method_table;
    const u32 target = table->f24;
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x28 of the member object at self+4.
GT_FUNCTION(0x08886F3Cu, func_08886F3C, Word, (Game &game, Ptr<Object_08886E88> self)) {
    const Ptr<Object_08887054_1> object = self->member;
    const Ptr<Object_08886EDC_table> table = object->method_table;
    const u32 target = table->f28;
    return call_pointer(game, target, {object}).v0;
}

// Tail-calls the virtual method at vtable slot +0x10 of the member object at self+4.
GT_FUNCTION(0x08886F5Cu, func_08886F5C, Word, (Game &game, Ptr<Object_08886E88> self)) {
    const Ptr<Object_08887054_1> object = self->member;
    const Ptr<Object_08886EDC_table> table = object->method_table;
    const u32 target = table->f10;
    return call_pointer(game, target, {object}).v0;
}

// Copies the pair 0x08887094(collection, index) returns into *a0 (word and shared pointer), retaining the shared pointer; returns a0.
GT_FUNCTION(0x08887180u, Class_08CC18E0_get_item_ref, Word, (Game &game, Ptr<Object_088870B8> out, u32 collection, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08887180_answer> source = func_08887094(game, collection, index);
    out->method_table = source->method_table;
    const u32 shared = source->shared;
    out->f4 = shared;
    retain_block(game, shared);
    return out;
}

} // namespace gt::game
