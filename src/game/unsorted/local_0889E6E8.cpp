// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 destroy_with_shared_members(Game &game, u32 self) {
    GT_FRAME(0x20u);
    put(game, self, methods_08CC2420);
    const u32 handler = word(game, self + 0x34u);
    if (handler != 0u) {
        call_virtual(game, handler, 0u, {handler, word(game, self + 0x30u)});
        put(game, self + 0x34u, 0u);
        put(game, self + 0x30u, 0u);
    }
    release_shared_pointer(game, self + 0x28u);
    const u32 object = word(game, self + 0x24u);
    RecursiveLock_acquire(game, object);
    if (word(game, object + 0x2Cu) == 0u) {
        RecursiveLock_release(game, object);
        const u32 callback = word(game, object + 0x38u);
        if (callback != 0u) {
            call_virtual(game, callback, 0u, {callback, word(game, object + 0x34u)});
            put(game, object + 0x38u, 0u);
            put(game, object + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, object);
    } else {
        put(game, object + 0x2Cu, word(game, object + 0x2Cu) - 1u);
        u32 first = 0u;
        u32 second = 0u;
        if (word(game, object + 0x2Cu) == 0u) {
            const u32 pending = word(game, object + 0x34u);
            if (pending != 0u) {
                second = word(game, object + 0x38u);
                first = pending;
                put(game, object + 0x34u, 0u);
                put(game, object + 0x38u, 0u);
            }
            if (u8_at(game, object + 0x30u) != 0u) pulse_first_waiter(game, object);
        }
        RecursiveLock_release(game, object);
        if (first != 0u) call_virtual(game, first, 8u, {first});
        if (second != 0u) call_virtual(game, second, 0u, {second, first});
    }
    for (const u32 offset : {0x20u, 0x18u, 0x10u, 8u}) release_block(game, word(game, self + offset));
    put(game, self, methods_08CC24F0);
    return methods_08CC24F0;
}

} // namespace

// Destructor of `self`: clears the handler at +0x30/+0x34, destroys the member at +0x28, frees or un-counts the object at +0x24,
// releases the shared blocks at +0x20, +0x18, +0x10 and +8. Returns the final vtable address.
GT_FUNCTION(0x0889E6E8u, destroy_shared_member_object, Word, (Game &game, Ptr<Object_0889E6E8> self)) {
    return destroy_with_shared_members(game, self);
}

// Same code as destroy_shared_member_object.
GT_FUNCTION(0x0889E9F4u, Class_08CC2420_destroy, Word, (Game &game, Ptr<Object_0889DB2C> self)) {
    return destroy_with_shared_members(game, self);
}

} // namespace gt::game
