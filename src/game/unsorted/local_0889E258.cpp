// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_method(Game &game, u32 vtable, u32 target, std::initializer_list<u32> arguments) {
    return call_pointer(game, target, arguments).v0;
}

void increment(Runtime &rt, u32 address) {
    put(rt, address, word(rt, address) + 1u);
}

u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

} // namespace

GT_FUNCTION(0x0889E258u, prepare_or_defer_held_objects, Void, (Game &game, Ptr<Object_0889DD64> self, Ptr<Object_0889E258_1> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0889E258_control> control = source->control;
    const u32 raw = source->raw;
    if (control != 0u) increment(game, control + 4u);
    const Ptr<Object_0889E258_owner> owner = self->owner;  // read after the first raise: the count word may alias it
    if (control != 0u) increment(game, control + 4u);
    RecursiveLock_acquire(game, address_of(owner->recursive_lock));
    if (owner->recursive_lock.node.f0 == 0u) {
        prepare_held_objects(game, self);
    } else {
        const Ptr<Object_0889E258_slot> slot = owner + 0x34u;
        if (control != 0u) increment(game, control + 4u);
        const Ptr<Object_08BAD540> node = static_cast<u32>(operator_new(game, 0x10u));
        node->method_table = methods_08CC2530;
        node->held_object = self;
        node->f8 = raw;
        node->owner = control;
        if (control != 0u) increment(game, control + 4u);
        if (slot->node != node) {
            const Ptr<Object_0889E258_held> held = slot->held;
            if (held != 0u) {
                const Ptr<Object_0889E258_vtable> vtable = held->method_table;
                call_method(game, vtable, vtable->f0, {held});
                slot->held = 0u;
                slot->node = 0u;
            }
            slot->node = node;
            const Ptr<s8> guard = table_held_objects_is_ready;
            if (*guard == 0) {
                if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
                    g_held_objects = methods_08CC2560;
                    cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
                }
            }
            slot->held = pointer_cast<Object_0889E258_held>(&g_held_objects);
        }
        if (control != 0u && decrement(game, control + 4u) == 1u) {
            const Ptr<Object_0889E258_second> vtable = control->vtable;
            call_method(game, vtable, vtable->f8, {control});
            if (decrement(game, control + 8u) == 1u) {
                const Ptr<Object_0889E258_second> second = control->vtable;
                call_method(game, second, second->method, {control});
            }
        }
    }
    RecursiveLock_release(game, address_of(owner->recursive_lock));
    if (control == 0u) return;
    if (decrement(game, control + 4u) == 1u) {
        const Ptr<Object_0889E258_second> vtable = control->vtable;
        call_method(game, vtable, vtable->f8, {control});
        if (decrement(game, control + 8u) == 1u) {
            const Ptr<Object_0889E258_second> second = control->vtable;
            call_method(game, second, second->method, {control});
        }
    }
    if (decrement(game, control + 4u) != 1u) {
        return;
    }
    {
        const Ptr<Object_0889E258_second> vtable = control->vtable;
        call_method(game, vtable, vtable->f8, {control});
    }
    if (decrement(game, control + 8u) != 1u) {
        return;
    }
    const Ptr<Object_0889E258_second> vtable = control->vtable;
    call_address(game, vtable->method, {control});
}

} // namespace gt::game
