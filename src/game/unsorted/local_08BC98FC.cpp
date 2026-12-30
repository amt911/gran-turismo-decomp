// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases what an owner holds in the shared object at +0x10, puts the base table 0x08CBF488 back and hands `self` to 08B64654.
// The last reference of the object (count at +0x2C) lets go of the pair at +0x34/+0x38; `vtable` is the table of the owner's class.
void owner_release(Game &game, u32 self, u32 vtable) {
    {
        GT_FRAME(0x20u);
        const u32 object = word(game, self + 0x10u);
        put(game, self, vtable);
        RecursiveLock_acquire(game, object);
        if (word(game, object + 0x2Cu) == 0u) {
            RecursiveLock_release(game, object);
            const u32 target = word(game, object + 0x38u);
            if (target != 0u) {
                const u32 table = word(game, target);
                const u32 function = word(game, table);
                const u32 held = word(game, object + 0x34u);
                high_word_before(game, table);
                call_pointer(game, function, {target, held});
                put(game, object + 0x38u, 0u);
                put(game, object + 0x34u, 0u);
            }
            func_08B28BE0(game);
            operator_delete(game, object);
        } else {
            u32 first = 0u;
            u32 second = 0u;
            put(game, object + 0x2Cu, word(game, object + 0x2Cu) - 1u);
            if (word(game, object + 0x2Cu) == 0u) {
                const u32 taken = word(game, object + 0x34u);
                if (taken != 0u) {
                    second = word(game, object + 0x38u);
                    first = taken;
                    put(game, object + 0x34u, 0u);
                    put(game, object + 0x38u, 0u);
                }
                if (u8_at(game, object + 0x30u) != 0u) pulse_first_waiter(game, object);
            }
            RecursiveLock_release(game, object);
            if (first != 0u) call_virtual(game, first, 8u, {first});
            if (second != 0u) call_virtual(game, second, 0u, {second, first});
        }
        put(game, self, methods_08CBF488);
    }
    operator_delete(game, self);
}

} // namespace

// Destructor of an owner with the table 0x08CC5240: see owner_release.
GT_FUNCTION(0x08BC98FCu, Class_08CC5240_destroy_and_free, Void, (Game &game, Ptr<Object_08B8E338> self)) {
    owner_release(game, self, methods_08CC5240);
}

// Destructor of an owner with the table 0x08CC53E0: see owner_release.
GT_FUNCTION(0x08BD24ACu, Class_08CC53E0_destroy_and_free, Void, (Game &game, Ptr<Object_08BCF828> self)) {
    owner_release(game, self, methods_08CC53E0);
}

// Destructor of an owner with the table 0x08CC5570: see owner_release.
GT_FUNCTION(0x08BD523Cu, Class_08CC5570_destroy_and_free, Void, (Game &game, Ptr<Object_08BD3608> self)) {
    owner_release(game, self, methods_08CC5570);
}

// Destructor of an owner with the table 0x08CC6910: see owner_release.
GT_FUNCTION(0x08BE2E44u, Class_08CC6910_destroy_and_free, Void, (Game &game, Ptr<Object_08BE0668> self)) {
    owner_release(game, self, methods_08CC6910);
}

// Destructor of an owner with the table 0x08CC68A8: see owner_release.
GT_FUNCTION(0x08BE3A00u, Class_08CC68A8_destroy_and_free, Void, (Game &game, Ptr<Object_08BE068C> self)) {
    owner_release(game, self, methods_08CC68A8);
}

} // namespace gt::game
