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

// Class_08CC55C8_destroy only, written from its asm (the template above also serves 0x08BD64D4, left as it is). Every call sets the
// registers the original has at its jal: v0 = the vtable before the first call, v0 = v1 = the count (or count - 1) before
// the next, v0 = the byte at +0x30 in the zero-count path, a0 / a1 as the delay slots set them (a1 = word(inner + 0x34)
// before the held object's call, and that a1 stays for the later calls). Stores and calls keep their order.
u32 release_shared_object_08BD6274(Game &game, u32 self) {
    u32 answer = 0u;
    u32 detached_object = 0u;
    u32 detached_owner = 0u;
    constexpr u32 kVtable = methods_08CC55C8;
    GT_FRAME(0x20u);
    const u32 inner = word(game, self + 0x10u);
    put(game, self, kVtable);
    RecursiveLock_acquire(game, inner);
    const u32 count = word(game, inner + 0x2Cu);
    if (count == 0u) {
        detached_object = inner + 0x34u;
        RecursiveLock_release(game, inner);
        const u32 held = word(game, inner + 0x38u);
        if (held != 0u) {
            const u32 arg1 = word(game, inner + 0x34u);
            call_virtual(game, held, 0u, {held, arg1});
            put(game, inner + 0x38u, 0u);
            put(game, inner + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, inner);
    } else {
        detached_owner = 0u;
        detached_object = 0u;
        const u32 left = count - 1u;
        put(game, inner + 0x2Cu, left);
        if (left == 0u) {
            const u32 object = word(game, inner + 0x34u);
            if (object != 0u) {
                detached_owner = word(game, inner + 0x38u);
                detached_object = object;
                put(game, inner + 0x34u, 0u);
                put(game, inner + 0x38u, 0u);
            }
            answer = u8_at(game, inner + 0x30u);
            if (answer != 0u) pulse_first_waiter(game, inner);
        }
        RecursiveLock_release(game, inner);
        const u32 released_object = detached_object;
        if (released_object != 0u) {
            call_virtual(game, released_object, 8u, {released_object});
        }
        const u32 releasing_owner = detached_owner;
        if (releasing_owner != 0u) {
            call_virtual(game, releasing_owner, 0u, {releasing_owner, released_object});
        }
    }
    frame.close();
    return func_08BAEF88(game, self);
}

} // namespace

GT_FUNCTION(0x08BD6274u, Class_08CC55C8_destroy, Word, (Game &game, Ptr<Object_08BD5EFC> self)) {
    return release_shared_object_08BD6274(game, self);
}

} // namespace gt::game
