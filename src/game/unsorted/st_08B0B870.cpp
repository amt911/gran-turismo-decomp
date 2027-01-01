// Structured rewrites of functions from 08B0B870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls guest::strcmp on the byte-reversed word stored at *arg0.
GT_FUNCTION(0x08B0B870u, func_08B0B870, Word, (Game &game, Ptr<u8> string, Ptr<u32> reversed_address)) {
    const Ptr<u8> value = __builtin_bswap32(*reversed_address);
    return gt_libc_strcmp(game, string, value);
}

// Calls 0x08B0B34C with a stack out-parameter, then 0x08B0B104 on the returned object; if that fails returns the
// out-parameter, otherwise returns the negated unaligned word at object+4 (0 when the object is null).
GT_FUNCTION(0x08B0B87Cu, get_entry_size, Word, (Game &game, u32 self, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_0880D054_2> object = lookup_member_entry_by_key(game, self, key, &local_0);
    if (object != 0u) {
        const u32 answer_2 = has_magic_number(game, object);
        if (answer_2 == 0u) return local_0;
        else return 0u - unaligned_word(game, object + 4u);
    }
    return 0u;
}

// Calls 0x08B34D40 and 0x08B34D80 on 0x08D47454; if the flag at self+0x30 was set, takes the pointer at self+0x28
// (clearing the flag and the pointer) and tail-calls 0x08B154C0 on it.
GT_FUNCTION(0x08B0C290u, process_pending_pointer, Void, (Game &game, Ptr<Object_08B0C290> self)) {
    bool tail = false;
    u32 pending = 0u;
    {
        GT_FRAME(0x10u);
        enter_critical_section(game, &g_critical_section);
        if (self->f30 != 0u) {
            pending = self->pending_pointer;
            self->f30 = 0u;
            self->pending_pointer = 0u;
        }
        leave_critical_section(game, &g_critical_section);
        tail = pending != 0u;
    }
    if (tail) func_08B154C0(game, pending);
}

// Detaches the pointer at self+8 (clearing the slot); if it was non-null, tail-calls 0x08B0EA58 on it.
GT_FUNCTION(0x08B0C358u, detach_and_release_object, Void, (Game &game, Ptr<Object_08AC0290_1> self)) {
    const Ptr<Object_08AC0248_1> object = self->stream;
    self->stream = 0u;
    if (object != 0u) func_08B0EA58(game, object);
}

// Tail-calls 0x08B0C380 with (1, 0xFFFF).
GT_FUNCTION(0x08B0C3C4u, func_08B0C3C4, Void, (Game &game)) {
    run_static_object_phase(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08B0C380 with (0, 0xFFFF).
GT_FUNCTION(0x08B0C3D0u, func_08B0C3D0, Void, (Game &game)) {
    run_static_object_phase(game, 0u, 0xFFFFu);
}

// If self+0x38 is non-null calls 0x08B0DF0C on self, then tail-calls 0x08B0DEB0 with self.
GT_FUNCTION(0x08B1029Cu, finish_and_fire_callbacks, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    {
        GT_FRAME(0x10u);
        if (self->lock.node.f8.count != 0u) func_08B0DF0C(game, self);
    }
    return fire_and_clear_callbacks(game, self);
}

// Calls virtual slot +0x10 of self to get a value, creates the block 0x08B1B900 for self+0x94, stores it at self+0x90
// and links it: back pointer at +8, function pointer 0x08B102D0 at +4 (which is also the return value).
GT_FUNCTION(0x08B1039Cu, create_object_thread, Void, (Game &game, Ptr<Object_08B1039C> self)) {
    GT_FRAME(0x10u);
    const u32 value = call_virtual(game, self, 0x10u, {self}).v0;
    const Ptr<Object_08B1BA0C> answer_2 = create_thread_record_without_info(game, self + 0x94u, value);
    self->f90 = answer_2;
    answer_2->f8 = self;
    answer_2->entry_point = 0x08B102D0u;
}

// Clears holder+0xC; if it held an object, calls the object's virtual slot +0x14 and tail-calls 0x08B18088 on it.
GT_FUNCTION(0x08B104F8u, detach_and_release_object_2, Void, (Game &game, u32, Ptr<Object_08B104F8_1> holder)) {
    bool tail = false;
    Ptr<Object_08B18088> object = 0u;
    {
        GT_FRAME(0x10u);
        object = holder->fC;
        holder->fC = 0u;
        if (object != 0u) {
            call_virtual(game, object, 0x14u, {object});
            tail = true;
        }
    }
    if (tail) update_counter_and_wake_waiters(game, object);
}

// Gets the object at self+0x54; if non-null, calls its virtual slot +8 and, when that returns nonzero, tail-calls
// 0x08B0C290 on the result.
GT_FUNCTION(0x08B106ACu, process_child_pending_pointer, Void, (Game &game, Ptr<Object_08AC0248_1> self)) {
    bool tail = false;
    Ptr<Object_08B0C290> result = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C3C65C> object = word(game, self + 0x54u);
        if (object != 0u) {
            const Ptr<Object_08B0C290> answer = call_virtual(game, object, 8u, {object}).v0;
            result = answer;
            tail = result != 0u;
        }
    }
    if (tail) process_pending_pointer(game, result);
}

} // namespace gt::game
