// Structured rewrites of functions from 08A8A034 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = cursor, a1 = name, a2 = selector, a3 = pointer. The stack slot at frame+8 starts as the empty-string marker.
// With selector 1: the pointer's virtual +0xC(frame+4, pointer) runs, 0x08B855E0(frame+8, frame+4), and the node at
// frame+4 is released unless it is the empty marker. Then 0x08A89AA0(frame+0xC, name) fills a holder (null is
// reported to 0x08A5BB7C), 0x08A89F54(holder, frame+8) runs, the holder is destroyed, and the node at frame+8 is
// released the same way.
GT_FUNCTION(0x08A8A034u, set_exception_optional_message, Void, (Game &game, u32, u32 name, u32 selector, Ptr<Object_08A8A034_3> pointer_address)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, string_slot, 8u);
    GT_LOCAL(u32, scratch, 4u);
    string_slot = &g_empty_string_table;
    if (selector == 1u) {
        const u32 pointer = pointer_address->f0;
        if (pointer == 0u) gt_core_null_object_check(game);
        call_virtual(game, pointer, 0xCu, {address_of(scratch), pointer});
        String_assign(game, &string_slot, &scratch);
        const u32 head = scratch;
        if (head - 0xCu != &g_empty_string_sentinel) {
            if (static_cast<s32>(exchange_and_add(game, head - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, head - 0xCu);
        }
    }
    hException_holder_from(game, &local_C, name);
    const Ptr<Object_08A89F54> holder = local_C;
    if (holder == 0u) gt_core_null_object_check(game);
    func_08A89F54(game, holder, &string_slot);
    gt_core_holder_destroy(game, &local_C);
    const u32 head = string_slot;
    if (head - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, head - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, head - 0xCu);
    }
}

// self = a0, arg = a1. Calls virtual +8 of the object at arg with (arg, word(self+0x78)), then takes word(self+0x30)
// (reports 0x08CB1CC0 when null) and tail-calls 0x08A907CC(object, arg).
GT_FUNCTION(0x08A8C628u, register_and_append_entry, Word, (Game &game, Ptr<Object_08A8C628> self, u32 arg)) {
    u32 next;
    {
        GT_FRAME(0x10u);
        call_virtual(game, arg, 8u, {arg, self->f78});
        next = self->next;
        if (next == 0u) gt_core_null_object_check(game);
    }
    return append_entry_get_index(game, next, arg);
}

// self = a0, value = a1. Appends value to the vector at object+0x1C (object = word(self+0x30), reporting 0x08CB1E08
// when null) and returns the old element count (end - begin) / 4.
GT_FUNCTION(0x08A907CCu, append_entry_get_index, Word, (Game &game, Ptr<hCode> self, u32 value)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0u);
    put(game, slot, value);
    const Ptr<Object_08A907CC_object> probe = self->holder;
    if (probe == 0u) gt_core_null_object_check(game);
    const u32 begin = probe->f1C.f0;
    const u32 range_end = probe->f1C.end;
    const u32 count = static_cast<u32>(static_cast<s32>(range_end - begin) >> 2);
    const Ptr<Object_08A907CC_object> object = self->holder;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08C2ABE4> vec = address_of(object->f1C);
    const Ptr<Object_08C2C09C_1> storage_end = vec->end;
    const u32 capacity = vec->capacity;
    if (storage_end == capacity) {
        insert_word_with_word_copy_helpers(game, vec, storage_end, slot);
    } else {
        Ptr<Object_08C2C09C_1> next_end = storage_end;
        if (next_end != 0u) {
            next_end->record = word(game, slot);
            next_end = vec->end;
        }
        vec->end = next_end + 4u;
    }
    return count;
}

// Appends the entry for range (the range's count is (end - first) / 4) to the object keyed by the third argument's word, then creates an integer
// object (0x08A85B1C) for the owner; answers the owner.
GT_FUNCTION(0x08A9A048u, find_index_by_name_value, Void, (Game &game, u32 owner, Ptr<Object_08A98CDC> range, Ptr<Object_08A9A048_2> key_address)) {
    GT_FRAME(0x10u);
    const Ptr<u32> first = range->f14;
    const u32 last = range->last;
    const u32 answer = find_index_by_name(game, range, key_address->key_value, 0u, static_cast<u32>(signed_of(last - first) >> 2));
    adhoc_new_integer_object(game, owner, answer);
}

// Copies the current singleton (0x08A9DCB0(0)) into self (0x08A5BAB8), then answers the singleton when its byte +0x7C is
// nonzero, otherwise answers 0x08A9C340(singleton).
GT_FUNCTION(0x08A9DD70u, acquire_instance_and_return, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    const u32 first = get_or_forget_instance(game, 0u);
    local_0.f0 = first;
    gt_core_holder_copy_2(game, self, &local_0);
    const Ptr<Object_08A9DD70_probe> probe = get_or_forget_instance(game, 0u);
    if (probe->is_initialized != 0u) {
        return probe;
    }
    const Ptr<Object_08A9C340> made = get_or_forget_instance(game, 0u);
    return initialize_once(game, made);
}

} // namespace gt::game
