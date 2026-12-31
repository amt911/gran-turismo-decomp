// Structured rewrites of functions from 08A61444 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a 12-byte entry for the object at owner+0x18 (0x08A5BC20(0xC, 4)): 0x08A61BD0 initialises the smart pointer at
// entry+8 from owner, then tail-calls 0x08B5C078(entry, target). owner = a1, target = self + 0x18.
GT_FUNCTION(0x08A61444u, append_entry, Void, (Game &game, Ptr<Object_08A61444> self, u32 owner)) {
    const Ptr<Object_089613A8> target = address_of(self->entry_node);
    GT_FRAME(0x10u);
    const u32 entry = allocate_memory(game, 0xCu, 4u);
    const u32 slot = entry + 8u;
    if (slot != 0u) func_08A61BD0(game, slot, owner);
    frame.close();
    ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08A61444_entry>(entry)), target);
}

// Registration by (selector a0, mode a1): only (1, 0xFFFF) acts, calling 0x08A92114 with the class record and
// tail-calling 0x08B1A8E4(0x08CFF1FC, 0x08A61614, 0). Otherwise returns v0 = 1 and v1 = a1.
GT_FUNCTION(0x08A619FCu, hThread_enlist_class, Word, (Game &game, u32 selector, u32 mode)) {
    {
        GT_FRAME(0x10u);
        if (selector != 1u) return 1u;
        if (mode != 0xFFFFu) return 0xFFFFu;
        ClassRecord_enlist(game, &g_h_thread_class_record, text_08CB0214, 0x5Cu, 0x08A615E4u, 0x08A62170u, 0x08A61608u);
    }
    return push_node_with_values(game, &g_h_thread_node, 0x08A61614u, 0u);
}

// Appends a 12-byte node {vtable 0x08CD3660, value a1, this[0x3C][0x1C]} to the vector at this+0x24 (0x08C22ED8
// grows it when full), calls 0x08A615D4(this, 3) and returns the number of entries before the append. a0 = this.
GT_FUNCTION(0x08A62D08u, append_shared_node, Word, (Game &game, Ptr<Object_08A61584> self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C22ED8_2, local_0, 0u);
    const Ptr<Object_08A726B0> owner = self->value_stack;
    const u32 shared = owner->count;
    const Ptr<Object_08C1F670> node = allocate_memory(game, 0xCu, 4u);
    node->index = value;
    node->method_table = methods_08CD3660;
    node->f8 = shared;
    const Ptr<Object_08C22ED8> vector = address_of(self->stack);
    const u32 begin = self->stack.begin;
    Ptr<Object_08C1FC00_1> end = vector->end;
    const u32 capacity = vector->capacity;
    const s32 count = signed_of(end - begin) >> 2;
    local_0.f0 = node;
    if (end == capacity) {
        insert_word_vector_element(game, vector, pointer_cast<Object_08C22ED8_1>(end), &local_0);
    } else {
        if (end != 0u) {
            end->f0 = pointer_cast<Object_08C1F654>(node);
            end = vector->end;
        }
        vector->end = end + 4u;
    }
    func_08A615D4(game, self, 3u);
    return static_cast<u32>(count);
}

// Destructor: stores vtable 0x08CCB980, releases the objects of the pointer vector at +0x24 from the back (virtual
// +0xC and +4), frees the vector, releases member +0x1C weakly and calls 0x08A780B0(this).
GT_FUNCTION(0x08A6397Cu, hThread_destroy_2, Word, (Game &game, Ptr<hThread> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C22DDC> vector = address_of(self->f24);
    self->method_table = methods_of_hThread;
    while ((signed_of(vector->end - self->f24.begin) >> 2) != 0) {
        const u32 object = word(game, vector->end - 4u);
        call_virtual(game, object, 0xCu, {object, self});
        call_virtual(game, object, 4u, {object});
        const u32 end = vector->end - 4u;
        vector->end = end;
    }
    reset_and_free_entries(game, self->group);
    gt_core_holder_destroy(game, self + 0x54u);
    gt_core_holder_destroy(game, address_of(self->f4C));
    func_08C1FBC4(game, self->f24.begin, vector->end);
    const u32 begin = self->f24.begin;
    if (begin != 0u) free_memory(game, begin);
    const u32 member = self->f1C;
    if (member != 0u) gt_core_object_release_weak(game, member);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Runs the script machine set up by 0x08A62DC8 and stepped by 0x08A63F1C (state 2 pushes a new value 0x08A61E3C;
// 1 returns 0x08A6158C's result, 0 returns 0x08A615C4's) and stores the result in the holder `out`, which it
// returns. The arguments after the machine are passed to 0x08A62DC8.
GT_FUNCTION(0x08A64008u, run_function_to_completion, Void, (Game &game, u32 out, Ptr<Object_08A61584> machine, Ptr<u32> holder, u32 self_value, u32 argc, u32 argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61E3C_1, local_0, 0u);
    call_script_function(game, machine, holder, self_value, argc, argv);
    Holder_make_empty(game, out);
    u32 state;
    while (true) {
        state = run_as_current_until_depth(game, machine, 0u);
        if (state == 2u) {
            Holder_make_empty(game, address_of(local_0));
            assign_member_holder_from_argument(game, machine, &local_0);
            gt_core_holder_destroy(game, &local_0.f0);
            continue;
        }
        if (state == 1u || state == 0u) break;
    }
    const Ptr<Object_08A64008_result> result = call_address(game, state == 1u ? 0x08A6158Cu : 0x08A615C4u, {machine}).v0;
    if (out != result) gt_core_holder_reset(game, out, result->f0);
}

// Constructor: runs 0x08A644FC(self, 0x1C, second) and stores vtable 0x08CD2CF0 at self+0 (a0 = self, a1 = second).
GT_FUNCTION(0x08A64668u, Class_08CD2CF0_construct_2, Word, (Game &game, Ptr<Object_08A64594> self, u32 second)) {
    GT_FRAME(0x10u);
    Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x1Cu, second);
    self->method_table = methods_08CD2CF0;
    return methods_08CD2CF0;
}

// One-time setup of the static object at 0x08CFF288 guarded by the byte at 0x08CFF270 (0x08B6441C checks the guard,
// 0x08A64D64 builds, 0x08B64494 takes the guard, 0x08B77B1C registers destructor 0x08A64E14); returns 0x08CFF288.
GT_FUNCTION(0x08A64D88u, get_once_initialized_static_object, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<s8> once_flag = table_once_static_object_is_ready;
    const Ptr<Object_08A63714> object = pointer_cast<Object_08A63714>(&g_08CFF288);
    if (*once_flag == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, once_flag)) == 0u) {
            return object;
        }
        Class_08CD28B8_construct_2(game, object);
        cxa_guard_release(game, pointer_cast<Object_08B64494>(once_flag));
        libc_atexit(game, 0x08A64E14u);
    }
    return object;
}

} // namespace gt::game
