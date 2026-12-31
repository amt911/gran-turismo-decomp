// Structured rewrites of functions from 08A5CEB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When 0x08A5BBD4 accepts the arguments, 0x08A5CD48 builds a temporary string from them, 0x08B097A4 consumes its text and
// the string's reference is released. self is a0; a1-a3 and t0 are passed on.
GT_FUNCTION(0x08A5CEB8u, emit_formatted_message, Void, (Game &game, u32 self, u32 second, u32 third, u32 fourth, Ptr<u32> fifth)) {
    GT_FRAME(0x30u);
    if (func_08A5BBD4(game) == 0u) return;
    format_message_with_trace(game, frame.at(4u), self, second, third, fourth, fifth);
    func_08B097A4(game, word(game, frame.at(4u)), 1u);
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
      // the header of the shared empty string, which is never released
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
}

// Destructor: installs the vtable 0x08CD2578, drops the weak reference at +0x10, clears the queue at +0x0C and the base,
// then tail-calls 0x08A5BC54(self, 0x14, 4).
GT_FUNCTION(0x08A5D544u, Class_08CD2578_destroy_and_free, Void, (Game &game, Ptr<Object_08A5D544> self)) {
    {
        GT_FRAME(0x10u);
        const u32 block = self->block;
        self->method_table = methods_08CD2578;
        if (block != 0u) gt_core_object_release_weak(game, block);
        Symbol_release(game, address_of(self->symbol));
        func_08A5BB5C(game, address_of(self->method_table));
    }
    free_memory(game, self);
}

// Assignment of other to self: 0x08A781D4 assigns the base part, then the two words at +0x18 and +0x1C are copied.
// Returns self.
GT_FUNCTION(0x08A5D888u, assign_tree_and_extra_words, Word, (Game &game, Ptr<Object_08A5B8B0> self, Ptr<Object_08A5D888_1> other)) {
    GT_FRAME(0x10u);
    if (self != other) {
        assign_tree(game, self, other);
        const u32 low = other->string_vector.source_end;
        const u32 high = word(game, other + 0x1Cu);
        self->string_vector.end = low;
        self->string_vector.capacity = high;
    }
    return self;
}

// Calls 0x08A76AB4(out, 0x08CF6ED8), then tail-calls 0x08A5DC48(out, source).
GT_FUNCTION(0x08A5DCF8u, convert_value_to_ulong, Void, (Game &game, Ptr<u32> out, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, out, &g_empty_holder);
    }
    convert_to_ulong(game, out, source);
}

// Asks the object held at *holder (a2) for a 64-bit value (virtual +0x50), boxes it in a temporary and copies that into
// out (a0) with 0x08A76ABC. Returns out.
GT_FUNCTION(0x08A5DF58u, hULong_converted, Word, (Game &game, Ptr<hULong> out, u32, Ptr<Object_08A5DF58_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 low = both.v0;
    const u32 high = both.v1;
    adhoc_new_long_object(game, &local_0, 0u, low, high);
    Holder_copy_3(game, out, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return out;
}

// Stores into the holder (a1) a new boolean object that says whether the 64-bit value at +0x18 of object (a0) is zero.
GT_FUNCTION(0x08A5EA7Cu, is_value_zero, Word, (Game &game, Ptr<Object_08A5EA7C> object, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 high = object->high_word;
    const u32 low = object->low_word;
    adhoc_new_bool_object(game, address_of(local_0), (low | high) == 0u ? 1u : 0u);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Pre-decrement of the 64-bit counter at +0x18 of object (a0): the holder (a1) gets a new long object with the new value.
GT_FUNCTION(0x08A5EBCCu, pre_decrement_value, Word, (Game &game, Ptr<Object_08A5EBCC> object, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = object->low_word;
    const u32 high = object->high_word;
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;  // of low + 0xFFFFFFFF
    const u32 next_high = carry + (high - 1u);
    object->low_word = next_low;
    object->high_word = next_high;
    adhoc_new_long_object(game, &local_0, carry, next_low, next_high);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Post-decrement of the 64-bit counter at +0x18 of object (a0): the holder (a1) gets a new long object with the old value.
GT_FUNCTION(0x08A5EC90u, post_decrement_value, Word, (Game &game, Ptr<Object_08A5EC90> object, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = object->low_word;
    const u32 high = object->high_word;
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;  // of low + 0xFFFFFFFF
    object->low_word = next_low;
    object->high_word = carry + (high - 1u);
    adhoc_new_long_object(game, &local_0, carry, low, high);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// The holder (a1) gets a new long object with the bitwise NOT of the 64-bit value at +0x18 of object (a0).
GT_FUNCTION(0x08A5F054u, bitwise_not_value, Word, (Game &game, Ptr<Object_08A5F054> object, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = object->low_word;
    const u32 high = object->high_word;
    adhoc_new_long_object(game, &local_0, holder, ~low, ~high);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Reset of self: 0x08A77FF8 on the base, the holder at +0x14 gets what 0x08A61BC0 makes from 0x08CF6ED8, and the list at
// +0x18 is cleared and linked back to itself.
GT_FUNCTION(0x08A60E5Cu, hThreadGroup_reset, Void, (Game &game, Ptr<hThreadGroup> self)) {
    const Ptr<u32> holder = address_of(self->holder);
    const Ptr<Object_08C1F510> list = self + 0x18u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    hObject_release_block576_tree(game, pointer_cast<hObject>(self));
    func_08A61BC0(game, &local_0, &g_empty_holder);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(holder), local_0);
    gt_core_holder_destroy(game, &local_0);
    clear_thread_group_holder_list(game, list);
    self->list_head = list;
    list->next = list;
}

// 0x08A60D90 fills a temporary holder from a1; 0x08A60BF4 looks up a holder through its object, and self (a0) takes that
// holder's object unless it is self already.
GT_FUNCTION(0x08A60FB0u, adhoc_init_25D310_getCurrent, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    hThreadGroup_holder_from(game, &local_0, source);
    const Ptr<Object_08A60BF4> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A60BF4_result> found = func_08A60BF4(game, object);
    if (found != self) gt_core_holder_reset(game, self, found->f0);
    return gt_core_holder_destroy(game, &local_0);
}

// Destructor: installs the vtable 0x08CD2468, clears the list at +0x18, destroys the holder at +0x14 and tail-calls
// 0x08A780B0(self).
GT_FUNCTION(0x08A61280u, hThreadGroup_destroy, Word, (Game &game, Ptr<hThreadGroup> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_hThreadGroup;
        clear_thread_group_holder_list(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

} // namespace gt::game
