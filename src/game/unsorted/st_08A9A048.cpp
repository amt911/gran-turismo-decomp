// Structured rewrites of functions from 08A9A048 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Prepares the object at source + 0x14 (0x08C2F2E4) and stores argument in self through 0x08A76ABC; answers self.
GT_FUNCTION(0x08A9A948u, insert_and_return_value, Void, (Game &game, u32 self, Ptr<Object_08A9A948_1> source, Ptr<u32> argument_value)) {
    GT_FRAME(0x10u);
    insert_holder(game, address_of(source->items), pointer_cast<Object_08B859C4_1>(source->items.begin), argument_value);
    Holder_copy_3(game, self, argument_value);
}

// When selector (selector) is 1, builds a handle (0x08A98674) and wraps it through 0x08A9A948 into the output; replaces *self with the
// output when it differs and releases both temporaries. Answers 1.
GT_FUNCTION(0x08A9A994u, Array_unshift, Word, (Game &game, u32 self, Ptr<Object_0881E0AC_3> source, u32 selector, Ptr<u32> extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, handle_slot, 4u);
    GT_LOCAL(u32, out_slot, 0u);
    if (selector == 1u) {
        hArray_holder_from(game, &handle_slot, source);
        const Ptr<Object_08A9A948_1> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        insert_and_return_value(game, address_of(out_slot), handle, extra);
        if (self != address_of(out_slot)) gt_core_holder_reset(game, self, out_slot);
        gt_core_holder_destroy(game, &out_slot);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    return 1u;
}

// When selector (selector) is 1, builds a handle (0x08A98674) and appends value to the container at owner + 0x14 (0x08B8A03C when
// full, otherwise a slot at the end), then releases the handle. Answers 1.
GT_FUNCTION(0x08A9AA30u, Array_push, Word, (Game &game, u32, Ptr<Object_0881E0AC_3> source, u32 selector, Ptr<u32> value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (selector == 1u) {
        hArray_holder_from(game, &local_0, source);
        const Ptr<Object_08A9AA30_owner> owner = local_0;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08B8A03C> begin = address_of(owner->f14);
        const Ptr<Object_08B859C4_1> current = begin->end;
        const u32 end = begin->capacity;
        if (current == end) {
            insert_into_holder_vector(game, begin, current, value);
        } else {
            Ptr<Object_08B859C4_1> slot = current;
            if (current != 0u) {
                Holder_copy_3(game, current, value);
                slot = begin->end;
            }
            begin->end = slot + 4u;
        }
        return gt_core_holder_destroy(game, &local_0);
    }
    return 1u;
}

// Under the lock at self + 0x4C, calls 0x08A7CBA8 on the object at self + 0x38 with two values and unlocks; answers the unlock.
GT_FUNCTION(0x08A9BED4u, set_named_value_under_lock, Void, (Game &game, Ptr<Object_08A9BED4> self, u32 first, Ptr<Object_08A9BED4_2> second)) {
    GT_FRAME(0x20u);
    const u32 lock = self + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08808D54> object = self->named_values;
    if (object == 0u) gt_core_null_object_check(game);
    set_named_value(game, object, first, second);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Locks the ring at self + 0x4C, builds a temporary from value (0x08A6D2D4) and appends it to the list at self + 0x74 (+0x14),
// releases the temporary and unlocks; answers the unlock.
GT_FUNCTION(0x08A9C650u, append_string_locked_2, Void, (Game &game, Ptr<Object_08A9C650> self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 ring = self + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, ring);
    const Ptr<Object_08A9C650_list> list = self->list;
    const Ptr<Object_08B8A03C> node = address_of(list->f14);
    if (list == 0u) gt_core_null_object_check(game);
    StringObject_make(game, &local_0, value);
    const Ptr<Object_08B859C4_1> end = node->end;
    const u32 capacity = node->capacity;
    if (end == capacity) {
        insert_into_holder_vector(game, node, end, &local_0);
    } else {
        Ptr<Object_08B859C4_1> next = end;
        if (end != 0u) {
            Holder_copy_3(game, end, &local_0);
            next = node->end;
        }
        node->end = next + 4u;
    }
    gt_core_holder_destroy(game, &local_0);
    gt_libc_page_heap_heap_unlock(game, ring);
}

// Under the lock at self + 0x4C, looks up key in the map at self + 0xC (0x08C2FA50) and answers the word at +0x14 of the entry
// (0 when it is the sentinel at self + 0x10), then unlocks.
GT_FUNCTION(0x08A9C70Cu, lookup_locked_map_value, Word, (Game &game, Ptr<Object_08A9BED4> self, Ptr<u32> key)) {
    GT_FRAME(0x10u);
    const u32 member = self + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, member);
    const Ptr<Object_08C00B08_result> found = find_tree_entry(game, self + 0xCu, key);
    u32 answer = 0u;
    if (self + 0x10u != found) answer = found->f14;
    gt_libc_page_heap_heap_unlock(game, member);
    return answer;
}

// Looks up a method for key (a1) in the map at self (a0) through 0x08A9C70C and calls it with context (a2) when present;
// answers 1 if it was called, 0 otherwise.
GT_FUNCTION(0x08A9C778u, call_method_by_key, Word, (Game &game, Ptr<Object_08A9BED4> self, Ptr<u32> key, Ptr<Object_08A9C1C0_3> context)) {
    GT_FRAME(0x10u);
    const u32 method = lookup_locked_map_value(game, self, key);
    u32 called = 0u;
    if (method != 0u) {
        call_pointer(game, method, {context});
        called = 1u;
    }
    return called;
}

// Calls 0x08BEED1C on the object at self + 0x20 and answers a2 (the third argument).
GT_FUNCTION(0x08A9E32Cu, Class_08CD48E0_append_text_returning_count, Word, (Game &game, Ptr<Object_08A9E0F4> self, Ptr<u8> text, u32 result)) {
    GT_FRAME(0x10u);
    String_append_text(game, pointer_cast<Object_08BEED1C>(self->text_buffer), text, result);
    return result;
}

} // namespace gt::game
