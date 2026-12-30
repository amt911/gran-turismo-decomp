// Functions that share the helpers of this file.
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/08BC.hpp"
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

} // namespace

GT_FUNCTION(0x08BCD250u, Class_08CC51A8_destroy_and_delete, Void, (Game &game, Ptr<Object_08BCCDE4> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08BBD564_answer>(methods_08CC4310);
    Ptr<Object_08BCCDE4_owner> inner = self->owner;
    RecursiveLock_acquire(game, address_of(inner->f0));
    if (inner->f0.node.f0 != 0u && u8_at(game, inner + 0x30u) == 0u) {
        put8(game, inner + 0x30u, 1u);
        wait_releasing_lock(game, address_of(inner->f0));
        put8(game, inner + 0x30u, 0u);
    }
    RecursiveLock_release(game, address_of(inner->f0));
    free_ring_nodes(game, address_of(self->ring_nodes));
    release_refcounted(game, self->f53C);
    const u32 owned = self->owned_object;
    if (owned != 0u) {
        call_virtual(game, owned, 0u, {owned, self->f528});
        self->owned_object = 0u;
        self->f528 = 0u;
    }
    self->f74 = methods_08CC4320;
    self->f70 = methods_08CD7118;
    self->f6C = methods_08CC4338;
    self->f3C = methods_08CC4358;
    release_refcounted(game, self->f38);
    release_refcounted(game, self->f2C);
    release_refcounted(game, self->f1C);
    release_refcounted(game, self->f14);
    release_refcounted(game, self->fC);
    // (the object at +4 is only loaded again below, not released)
    inner = self->owner;
    RecursiveLock_acquire(game, address_of(inner->f0));
    if (inner->f0.node.f0 == 0u) {
        RecursiveLock_release(game, address_of(inner->f0));
        const Ptr<Object_08BCCDE4_block> owner = inner->f0.node.f8.f4;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, inner->f0.node.f8.f0});
            inner->f0.node.f8.f4 = 0u;
            inner->f0.node.f8.f0 = 0u;
        }
        func_08B28BE0(game);
        operator_delete(game, inner);
    } else {
        inner->f0.node.f0 -= 1u;
        u32 first = 0u;
        Ptr<Object_08BCCDE4_block> second = 0u;
        if (inner->f0.node.f0 == 0u) {
            const u32 pair_value = inner->f0.node.f8.f0;
            if (pair_value != 0u) {
                second = inner->f0.node.f8.f4;
                first = pair_value;
                inner->f0.node.f8.f0 = 0u;
                inner->f0.node.f8.f4 = 0u;
            }
            if (u8_at(game, inner + 0x30u) != 0u) pulse_first_waiter(game, address_of(inner->f0));
        }
        RecursiveLock_release(game, address_of(inner->f0));
        if (first != 0u) call_virtual(game, first, 8u, {first});
        if (second != 0u) call_virtual(game, second, 0u, {second, first});
    }
    frame.close();
    operator_delete(game, self);
}

} // namespace gt::game
