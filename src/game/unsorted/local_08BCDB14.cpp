// Functions that share the helpers of this file.
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_refcounted(Game &game, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(game, object + 4u);
    put(game, object + 4u, strong - 1u);
    if (strong != 1u) return;
    call_virtual(game, object, 8u, {object});
    const u32 weak = word(game, object + 8u);
    put(game, object + 8u, weak - 1u);
    if (weak == 1u) call_virtual(game, object, 0xCu, {object});
}

void destroy_then_delete_db14(Game &game, u32 self) {
    u32 kept_s1 = 0u;
    u32 kept_s3 = 0u;
    u32 kept_s2 = 0u;
    u32 kept_s0 = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    // The prologue's stores of s1 / ra / s3 / s2 / s0 (the callee-saved registers are not changed here, so nothing to give back).
    local_4 = kept_s1;
    local_C = kept_s3;
    local_8 = kept_s2;
    local_0 = kept_s0;
    put(game, self, methods_08CC4310);
    u32 inner = word(game, self + 4u);
    RecursiveLock_acquire(game, inner);
    if (word(game, inner + 0x2Cu) != 0u && u8_at(game, inner + 0x30u) == 0u) {
        put8(game, inner + 0x30u, 1u);
        wait_releasing_lock(game, inner);
        put8(game, inner + 0x30u, 0u);
    }
    RecursiveLock_release(game, inner);
    free_ring_nodes(game, self + 0x540u);
    release_refcounted(game, word(game, self + 0x53Cu));
    const u32 owned = word(game, self + 0x52Cu);
    if (owned != 0u) {
        call_virtual(game, owned, 0u, {owned, word(game, self + 0x528u)});
        put(game, self + 0x52Cu, 0u);
        put(game, self + 0x528u, 0u);
    }
    put(game, self + 0x74u, methods_08CC4320);
    put(game, self + 0x70u, methods_08CD7118);
    put(game, self + 0x6Cu, methods_08CC4338);
    put(game, self + 0x3Cu, methods_08CC4358);
    release_refcounted(game, word(game, self + 0x38u));
    release_refcounted(game, word(game, self + 0x2Cu));
    release_refcounted(game, word(game, self + 0x1Cu));
    release_refcounted(game, word(game, self + 0x14u));
    release_refcounted(game, word(game, self + 0x0Cu));
    // (the object at +4 is only loaded again below, not released)
    inner = word(game, self + 4u);
    RecursiveLock_acquire(game, inner);
    if (word(game, inner + 0x2Cu) == 0u) {
        RecursiveLock_release(game, inner);
        const u32 owner = word(game, inner + 0x38u);
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, word(game, inner + 0x34u)});
            put(game, inner + 0x38u, 0u);
            put(game, inner + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, inner);
    } else {
        put(game, inner + 0x2Cu, word(game, inner + 0x2Cu) - 1u);
        u32 first = 0u;
        u32 second = 0u;
        if (word(game, inner + 0x2Cu) == 0u) {
            const u32 pair_value = word(game, inner + 0x34u);
            if (pair_value != 0u) {
                second = word(game, inner + 0x38u);
                first = pair_value;
                put(game, inner + 0x34u, 0u);
                put(game, inner + 0x38u, 0u);
            }
            if (u8_at(game, inner + 0x30u) != 0u) pulse_first_waiter(game, inner);
        }
        RecursiveLock_release(game, inner);
        if (first != 0u) call_virtual(game, first, 8u, {first});
        if (second != 0u) call_virtual(game, second, 0u, {second, first});
    }
    frame.close();
    operator_delete(game, self);
}

} // namespace

GT_FUNCTION(0x08BCDB14u, Class_08CC4300_destroy_and_delete, Void, (Game &game, Ptr<Object_08BCD6A8> self)) {
    destroy_then_delete_db14(game, self);
}

} // namespace gt::game
