// Structured rewrites of functions from 088676F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088676F0 {

using namespace gt::game::structured;

} // namespace st_088676F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088676F0;

// (self): calls the virtual at +0x30 (with 0), +0x10 and +0 of the members at +0x1BC and +0x1C0, then tail-calls the
// +0x1C0 member's virtual at +0.
GT_FUNCTION(0x08869148u, func_08869148, Void, (Game &game, Ptr<Object_08869148> self)) {
    {
        GT_FRAME(0x10u);
        const u32 first = self->f1BC;
        call_virtual(game, first, 0x30u, {first, 0u});
        const Ptr<Object_08869148_last> second = self->f1C0;
        call_virtual(game, second, 0x30u, {second, 0u});
        call_virtual(game, self->f1BC, 0x10u, {self->f1BC});
        call_virtual(game, self->f1C0, 0x10u, {self->f1C0});
        call_virtual(game, self->f1BC, 0u, {self->f1BC});
        const Ptr<Object_08869148_last> last = self->f1C0;
        const u32 target = last->f0->f0;
        frame.close();
        call_address(game, target, {last});
    }
}

// (self): 0x08869CCC(self, 0), 0x08869CE8(self, 0), then the block at word(self + 4) + 0x4238 is initialised
// (0x0886BFC0, 0x0886BF44) and stepped four times (0x0886B600).
GT_FUNCTION(0x08869D70u, reset_children_and_flush_queues, Void, (Game &game, Ptr<Object_08869C6C> self)) {
    GT_FRAME(0x10u);
    set_first_child_and_notify(game, pointer_cast<Object_08869CCC>(self), 0u);
    set_second_child_and_notify(game, pointer_cast<Object_08869CCC>(self), 0u);
    remove_named_objects_and_set_state(game, self->f4 + 0x4238u);
    remove_objects_by_name(game, self->f4 + 0x4238u, 0u);
    for (u32 remaining = 4u; remaining != 0u; --remaining) (void)flush_next_deferred_queue(game);
}

// (self): stores the vtable word 0x08CBF680; a non-null helper at +8 gets its vtable's first method called with
// (helper, word(self + 4)), then +4 and +8 are cleared. v0 = the vtable when no helper is present.
GT_FUNCTION(0x0886A2ECu, Class_08CBF680_destroy, Word, (Game &game, Ptr<Object_08869C6C> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF680;
    const Ptr<u32> helper = self->f8;
    if (helper == 0u) return methods_08CBF680;
    const u32 result = call_virtual(game, helper, 0u, {helper, self->f4}).v0;
    self->f8 = 0u;
    self->f4 = 0u;
    return result;
}

// (self): stores the vtable word 0x08CBF680; a non-null helper at +8 gets its vtable's first method called with
// (helper, word(self + 4)), then +4 and +8 are cleared. v0 = the vtable when no helper is present.
GT_FUNCTION(0x0886A348u, release_helper_object, Word, (Game &game, Ptr<Object_08869C6C> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF680;
    const Ptr<u32> helper = self->f8;
    if (helper == 0u) return methods_08CBF680;
    const u32 result = call_virtual(game, helper, 0u, {helper, self->f4}).v0;
    self->f8 = 0u;
    self->f4 = 0u;
    return result;
}

// (self, object): tail-calls the object's virtual at +0x20 with (object, self + 0x64); v0 is the vtable when object is null.
GT_FUNCTION(0x0886A9E0u, pass_member_to_object, Void, (Game &game, u32 self, Ptr<Object_0886A9E0_1> object)) {
    if (object == 0u) return;
    const Ptr<Object_0886A9E0_table> table = object->table;
    const u32 target = table->target;
    call_address(game, target, {object, self + 0x64u});
}

// Tail-calls the virtual at +0x74 of the object at word(self + 4), if any, with the word at +0x78 as its first argument.
GT_FUNCTION(0x0886B1ACu, invoke_callback_with_bound_argument, Void, (Game &game, Ptr<Object_0886AF24> self, u32 first, u32 second, u32 third)) {
    const Ptr<Object_0886AF24_inner> table = self->inner;
    const u32 target = table->callback;
    if (target == 0u) return;
    call_address(game, target, {table->callback_arg, first, second, third});
}

// (self): under guest::heap_lock(0x08CE2E30) calls 0x08B1FBEC(0x08CE2E58 + 12 * word(0x08CE2E88), self), then unlocks.
GT_FUNCTION(0x0886B5A4u, queue_for_deferred_release, Void, (Game &game, Ptr<Object_0886B5A4> self)) {
    constexpr u32 kRecord = &g_deferred_release_mutex;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kRecord);
        const u32 index = g_deferred_release_queue_end->f0;
        append_node_to_doubly_linked_list(game, &g_deferred_release_queues + index * 12u, self);
        frame.close();
        gt_libc_page_heap_heap_unlock(game, kRecord);
    }
}

} // namespace gt::game

