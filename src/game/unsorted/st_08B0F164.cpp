// Structured rewrites of functions from 08B0F164 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets vtable 0x08CD7CA8, runs 0x08B10F7C(self) and 0x08B28BE0(self + 0x64), installs vtable 0x08CD7C98 at the
// sub-objects +0x58, +0x4C, +0x40 (each through 0x08B1FD74), then 0x08B28BE0(self + 0x14) and tails 0x08B64654(self).
static void reset_object_406(Game &game, u32 self) {
    constexpr u32 kMarker = methods_08CD7C98;
    GT_FRAME(0x10u);
    put(game, self, methods_08CD7CA8);
    remove_from_global_list(game, self);
    func_08B28BE0(game);
    for (const u32 offset : {0x58u, 0x4Cu, 0x40u}) {
        put(game, self + offset, kMarker);
        func_08B1FD74(game, self + offset);
    }
    func_08B28BE0(game);
    frame.close();
    operator_delete(game, self);
}

// Looks up the object named by `name` in the registry at `registry`; when found, sets its state to 5, stores the two
// values at +0xB8 and +0xBC, notifies it (0x08B0DE3C, 0x08B0EA58) and returns its field +0xA8, else 0x15.
GT_FUNCTION(0x08B0F164u, run_request_with_two_values, Word, (Game &game, u32 name, u32, u32 first, u32 second)) {
    GT_FRAME(0x120u);
    Class_08CD7C38_construct_2(game, frame.at(0u));
    const Ptr<Object_08AC0248_1> object = func_08B0EA48(game, frame.at(0u), name);
    u32 answer = 0x15u;
    if (object != 0u) {
        put(game, object + 0x7Cu, 5u);
        put(game, object + 0xB8u, first);
        put(game, object + 0xBCu, second);
        call_slots_8_and_10(game, object);
        answer = word(game, object + 0xA8u);
        func_08B0EA58(game, object);
    }
    Class_08CD7C38_destroy(game, frame.at(0u));
    return answer;
}

// Runs 0x08B1039C on `self`, clears the flag byte at +0x9C and tail-calls 0x08B2E214 with the pointer at +0x90.
GT_FUNCTION(0x08B10448u, create_object_thread_and_clear_flag, Word, (Game &game, Ptr<Object_08B1039C> self)) {
    {
        GT_FRAME(0x10u);
        create_object_thread(game, self);
        const Ptr<Object_08B1BA0C> object = self->f90;
        self->f9C = 0u;
        frame.close();
        return func_08B2E214(game, address_of(object->thread));
    }
}

// Calls virtual slot 6 (+0x18) of `self`, then tail-calls virtual slot 3 (+0xC) of the same object.
GT_FUNCTION(0x08B105D0u, call_slots_18_and_c, Void, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 0x18u, {self});
        frame.close();
        call_slot(game, self, 0xCu, {self});
    }
}

// (self, other): locks self + 0x14 and other + 4, moves the pair (self + 0x4C, other + 0x3C) with 0x08B1FCD4, clears
// other + 0xA4, releases the second lock, runs 0x08B10A7C(self, other) and tails the release of the first lock.
GT_FUNCTION(0x08B10B38u, move_node_to_keyed_queue, Void, (Game &game, Ptr<Object_08B10A7C> self, Ptr<Object_08AC0248_1> other)) {
    const Ptr<Object_08ACD404_1> first_lock = address_of(self->f14);
    const Ptr<Object_08ACD404_1> second_lock = address_of(other->lock);
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, first_lock);
        RecursiveLock_acquire(game, second_lock);
        remove_node_if_present(game, self + 0x4Cu, other + 0x3Cu);
        put(game, other + 0xA4u, 0u);
        RecursiveLock_release(game, second_lock);
        insert_by_key_and_signal(game, self, other);
        frame.close();
        RecursiveLock_release(game, first_lock);
    }
}

// Walks the list at 0x08D47460 (next at +8) under the lock 0x08D47468, calling virtual +0x30 on each node's object (+0);
// returns 1 when any call returned nonzero, else 0.
GT_FUNCTION(0x08B113B4u, poll_all_entries_for_any, Void, (Game &game)) {
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, &g_list_lock);
    u32 any = 0u;
    for (Ptr<Object_08B113B4_node> node = g_second_global_list; node != 0u; node = node->next) {
        const u32 object = node->f0;
        if (call_virtual(game, object, 0x30u, {object}).v0 != 0u) any = 1u;
    }
    RecursiveLock_release(game, &g_list_lock);
}

// Constructor of the object at `self`: resets it like 08B11918 (0x08CD7CA8, sub-objects, 0x08B64654 tail).
GT_FUNCTION(0x08B119F8u, Class_08CD7CA8_destroy_and_free, Void, (Game &game, Ptr<Object_08B11830> self)) {
    reset_object_406(game, self);
}

} // namespace gt::game
