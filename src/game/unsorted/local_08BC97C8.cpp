// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release_holder(Game &game, u32 self, u32 vtable) {
    const u32 holder = word(game, self + 0x10u);
    put(game, self, vtable);
    RecursiveLock_acquire(game, holder);
    if (word(game, holder + 0x2Cu) == 0u) {
        RecursiveLock_release(game, holder);
        const u32 held = word(game, holder + 0x38u);
        if (held != 0u) {
            call_pointer(game, word(game, word(game, held)), {held, word(game, holder + 0x34u)});
            put(game, holder + 0x38u, 0u);
            put(game, holder + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, holder);
    } else {
        u32 first = 0u;
        u32 second = 0u;
        put(game, holder + 0x2Cu, word(game, holder + 0x2Cu) - 1u);
        if (word(game, holder + 0x2Cu) == 0u) {
            const u32 held = word(game, holder + 0x34u);
            if (held != 0u) {
                second = word(game, holder + 0x38u);
                first = held;
                put(game, holder + 0x34u, 0u);
                put(game, holder + 0x38u, 0u);
            }
            if (u8_at(game, holder + 0x30u) != 0u) pulse_first_waiter(game, holder);
        }
        RecursiveLock_release(game, holder);
        if (first != 0u) call_pointer(game, word(game, word(game, first) + 8u), {first});
        if (second != 0u) call_pointer(game, word(game, word(game, second)), {second, first});
    }
    put(game, self, methods_08CBF488);
    return methods_08CBF488;
}

} // namespace

GT_FUNCTION(0x08BC97C8u, Class_08CC5240_destroy, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    GT_FRAME(0x20u);
    return release_holder(game, self, methods_08CC5240);
}

} // namespace gt::game
