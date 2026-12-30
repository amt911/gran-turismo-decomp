// Functions that share the helpers of this file.
#include "gt/globals/08CC5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the owner at `self`: installs `vtable`, runs the object's teardown steps (depending on its state counter
// at +0x2C), notifies func_08BAEF88, then tail-calls operator_delete with `self`.
void owner_release_b(Game &game, u32 self, u32 vtable) {
    GT_FRAME(0x20u);
    const u32 object = word(game, self + 0x10u);
    put(game, self, vtable);
    RecursiveLock_acquire(game, object);
    u32 state = word(game, object + 0x2Cu);
    u32 first = 0u;
    u32 second = 0u;
    if (state == 0u) {
        RecursiveLock_release(game, object);
        const u32 target = word(game, object + 0x38u);
        if (target != 0u) {
            const u32 target_vtable = word(game, target);
            const u32 function = word(game, target_vtable);
            const u32 argument = word(game, object + 0x34u);
            high_word_before(game, target_vtable);
            call_pointer(game, function, {target, argument});
            put(game, object + 0x38u, 0u);
            put(game, object + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, object);
    } else {
        state -= 1u;
        put(game, object + 0x2Cu, state);
        const u32 reread = word(game, object + 0x2Cu);
        if (reread == 0u) {
            const u32 taken = word(game, object + 0x34u);
            if (taken != 0u) {
                second = word(game, object + 0x38u);
                first = taken;
                put(game, object + 0x34u, 0u);
                put(game, object + 0x38u, 0u);
            }
            const u32 flag = u8_at(game, object + 0x30u);
            if (flag != 0u) pulse_first_waiter(game, object);
        }
        RecursiveLock_release(game, object);
        if (first != 0u) {
            const u32 first_vtable = word(game, first);
            const u32 function = word(game, first_vtable + 8u);
            high_word_before(game, first_vtable);
            call_pointer(game, function, {first});
        }
        if (second != 0u) {
            const u32 second_vtable = word(game, second);
            const u32 function = word(game, second_vtable);
            high_word_before(game, second_vtable);
            call_pointer(game, function, {second, first});
        }
    }
    func_08BAEF88(game, self);
    frame.close();
    return operator_delete(game, self);
}

} // namespace

// Releases the owner `self` with vtable 0x08CC55C8.
GT_FUNCTION(0x08BD6140u, Class_08CC55C8_destroy_and_free, Void, (Game &game, Ptr<Object_08BD5EFC> self)) {
    owner_release_b(game, self, methods_08CC55C8);
}

// Releases the owner `self` with vtable 0x08CC5648.
GT_FUNCTION(0x08BD63A0u, Class_08CC5648_destroy_and_free, Void, (Game &game, Ptr<Object_08BD5ED8> self)) {
    owner_release_b(game, self, methods_08CC5648);
}

} // namespace gt::game
