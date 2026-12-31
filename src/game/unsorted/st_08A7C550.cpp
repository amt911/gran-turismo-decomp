// Structured rewrites of functions from 08A7C550 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When the object pointer at *holder is set: 0x08A76AA0 builds a temporary smart pointer, the object's virtual +0x20 gets it
// with `extra` (a2), and the temporary is destroyed. a1 = holder, a2 = extra.
GT_FUNCTION(0x08A7C550u, hModule_call_held_object_with_extra, Word, (Game &game, u32, Ptr<Object_08A7C550_1> holder, u32 extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    if (holder->f0 == 0u) {
        return 0u;
    }
    Holder_make_empty(game, address_of(slot));
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x20u, {object, address_of(slot), extra});
    return gt_core_holder_destroy(game, &slot);
}

// Builds a temporary smart pointer with 0x08A91A38 (name, value), passes it to 0x08A7C5C8 of `self` (a0) and destroys it.
GT_FUNCTION(0x08A7CB20u, define_named_value, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 0u);
    build_named_value_wrapper_2(game, &slot.value_holder, name, value);
    call_method_with_resolved_value(game, self, &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

// Gets a value from the object at *holder (a1) with 0x08A7BCC0, wraps it in a temporary smart pointer (0x08A91A38), passes
// that to 0x08A7C5C8 of `self` (a0) and destroys it.
GT_FUNCTION(0x08A7CCB8u, define_held_by_name, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A7CCB8_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 0u);
    const Ptr<Object_08808D54> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A7BCC0(game, object);
    build_named_value_wrapper_2(game, &slot.value_holder, value, holder);
    call_method_with_resolved_value(game, self, &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

// Allocates a 0x38-byte element, initialises it from 0x08CF6FDC, wraps it in a temporary smart pointer and stores that
// into the smart pointer `self` (a0).
GT_FUNCTION(0x08A7FCD0u, create_module, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, element_slot, 0u);
    GT_LOCAL(u32, temporary, 4u);
    const Ptr<hModule> element = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, element, &g_empty_symbol);
    element_slot = element;
    Holder_copy(game, &temporary, address_of(element_slot));
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Constructor: base 0x08A76ACC(self, a1), vtable 0x08CCFA70, member +0x14 from a1, then member +0x18 from a2 (tail call).
GT_FUNCTION(0x08A80550u, hMethodObject_construct, Void, (Game &game, Ptr<hMethodObject> self, Ptr<u32> first, u32 second)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_hMethodObject;
        Holder_copy_3(game, self + 0x14u, first);
    }
    func_08A802CC(game, self + 0x18u, second);
}

// Constructor like 0x08A80550, but the member at +0x18 is built by 0x08A802BC from a stack slot holding a2.
GT_FUNCTION(0x08A80608u, hMethodObject_construct_2, Void, (Game &game, Ptr<hMethodObject> self, Ptr<u32> first, u32 second)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hMethodObject;
    Holder_copy_3(game, self + 0x14u, first);
    put(game, slot, second);
    func_08A802BC(game, self + 0x18u, slot);
}

// Destructor of `self` (a0): sets vtable 0x08CB8798, destroys the members at +0x30 and +0x2C, releases the one at +0x14
// (0x08C28648) and tail-calls 0x08A780B0.
GT_FUNCTION(0x08A8123Cu, hMap_destroy_2, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A80F84_0>(methods_of_hMap);
        gt_core_holder_destroy(game, self + 0x30u);
        gt_core_holder_destroy(game, self + 0x2Cu);
        destroy_map_tree_nodes(game, address_of(self->root), self->root.header.f4);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Makes a boolean object that is true when the words at +0x18 and +0x1C of `object` (a0) are both zero, and stores it into
// the smart pointer `result` (a1).
GT_FUNCTION(0x08A83C20u, is_zero_2, Word, (Game &game, Ptr<Object_08A83C20> object, u32 result)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 high = object->high_word;
    const u32 bits = object->low_word | high;
    adhoc_new_bool_object(game, address_of(slot), bits == 0u ? 1u : 0u);
    if (result != address_of(slot)) gt_core_holder_reset(game, result, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Decrements the 64-bit count at +0x18 of `object` (a0), has 0x08A83160 build a value for the new count and stores it into
// the smart pointer `result` (a1).
GT_FUNCTION(0x08A83D70u, pre_decrement_long, Word, (Game &game, Ptr<Object_08A83D70> object, u32 result)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 low = object->low_word;
    const u32 high = object->high_word;
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;
    const u32 next_high = carry + (high - 1u);
    object->low_word = next_low;
    object->high_word = next_high;
    new_long_holder_from_words(game, &slot, carry, next_low, next_high);
    if (result != address_of(slot)) gt_core_holder_reset(game, result, slot);
    return gt_core_holder_destroy(game, &slot);
}

// As 0x08A83D70, but 0x08A83160 gets the count from before the decrement.
GT_FUNCTION(0x08A83E34u, post_decrement_long, Word, (Game &game, Ptr<Object_08A83E34> object, u32 result)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 low = object->low_word;
    const u32 high = object->high_word;
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;
    object->low_word = next_low;
    object->high_word = carry + (high - 1u);
    new_long_holder_from_words(game, &slot, carry, low, high);
    if (result != address_of(slot)) gt_core_holder_reset(game, result, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Constructor: base 0x08A5CFB8(self, a1), vtable 0x08CD2648, member +0x18 from a2, then member +0x1C from a3 (tail call).
GT_FUNCTION(0x08A845C8u, hLocalVariable_construct, Void, (Game &game, Ptr<hLocalVariable> self, u32 base_argument, Ptr<u32> first, Ptr<u32> second)) {
    {
        GT_FRAME(0x10u);
        hVariable_construct(game, pointer_cast<hVariable>(self), base_argument);
        self->method_table = methods_of_hLocalVariable;
        Holder_copy_3(game, self + 0x18u, first);
    }
    Holder_copy_3(game, self + 0x1Cu, second);
}

// Asks the object at self+0x14 (virtual +8); if it answers non-zero, calls its virtual +0xC and then tail-calls the
// virtual +0xC0 of `self` (a0) with a1.
GT_FUNCTION(0x08A853D0u, hIterator_read_next_value, Word, (Game &game, Ptr<hIterator> self, u32 value)) {
    u32 result = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A84CD0_1> member = self->held_object;
        if ((result = call_virtual(game, member, 8u, {member, value}).v0) == 0u) return result;
        const Ptr<Object_08A84CD0_1> reloaded = self->held_object;
        call_virtual(game, reloaded, 0xCu, {reloaded});
        target = self->method_table->fC0;
    }
    return call_address(game, target, {self, value}).v0;
}

} // namespace gt::game
