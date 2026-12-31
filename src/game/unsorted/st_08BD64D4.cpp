// Structured rewrites of functions from 08BD64D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BD64D4 {

using namespace gt::game::structured;

namespace {

// Calls the member function bound in an object: +0x28 holds the target object, +0x34 twice the `this` adjustment (bit 0 set for a
// virtual one) and +0x30 the function, or its offset in the virtual table.
static void call_bound_method_146(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 adjust = word(rt, object + 0x34u);
    const bool is_virtual = (adjust & 1u) != 0u;
    const u32 target = word(rt, object + 0x28u);
    const u32 self = target + static_cast<u32>(signed_of(adjust) >> 1);
    u32 method;
    if (is_virtual) {
        const u32 table = word(rt, self);
        method = word(rt, table + word(rt, object + 0x30u));
    } else {
        method = word(rt, object + 0x30u);
    }
    call(rt, ctx, method, {self, adjust, target});
}

// Drops one use of a shared block. True when the last weak use went too and the block still has to be destroyed.
static bool drop_block_146(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u || !count_down(rt, ctx, block + 4u)) return false;
    call_virtual(rt, ctx, block, 8u, {block});
    return count_down(rt, ctx, block + 8u);
}

// The destroy slot of a shared block, reached by a tail jump with the table left in v0.
static void destroy_block_146(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 table = word(rt, block);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {block});
}

// Runs the bound method of an object while holding its shared block (+0x2C); unless the byte at +0xE got set, the object is
// then handed to 0x08AC05F4 and its field +8 is cleared.
static void run_once_146(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 block;
    bool destroy;
    {
        GuestFrame frame(ctx, 0x10u);
        block = word(rt, object + 0x2Cu);
        retain_block(rt, ctx, block);
        call_bound_method_146(rt, ctx, object);
        const u32 keep = u8_at(rt, object + 0xEu);
        give(ctx, keep);
        if (keep == 0u) {
            call(rt, ctx, 0x08AC05F4u, {object});
            put(rt, object + 8u, 0u);
        }
        destroy = drop_block_146(rt, ctx, block);
    }
    if (destroy) destroy_block_146(rt, ctx, block);
}

// One step of an object for a request: marks it started (+0xC), runs its bound method and, unless it is to stay (+0xE, or
// +0xD when the request's +0xA8 is zero), finishes the object at +8 and lets go of it.
static void step_object_146(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    u32 block;
    bool destroy;
    {
        GuestFrame frame(ctx, 0x10u);
        block = word(rt, object + 0x2Cu);
        retain_block(rt, ctx, block);
        put8(rt, object + 0xCu, 1u);
        put8(rt, object + 0xEu, 0u);
        call_bound_method_146(rt, ctx, object);
        u32 keep = word(rt, request + 0xA8u);
        if (keep != 0u) {
            keep = u8_at(rt, object + 0xEu);
        } else {
            keep = u8_at(rt, object + 0xDu);
            if (keep == 0u) keep = u8_at(rt, object + 0xEu);
        }
        give(ctx, keep);
        if (keep == 0u) {
            const u32 child = word(rt, object + 8u);
            call_virtual(rt, ctx, child, 0xCu, {child, 0u});
            call(rt, ctx, 0x08AC05F4u, {object});
            put(rt, object + 8u, 0u);
        }
        destroy = drop_block_146(rt, ctx, block);
    }
    if (destroy) destroy_block_146(rt, ctx, block);
}

} // namespace

} // namespace st_08BD64D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BD64D4;

// Destructor of the object in a0: drops one use of the shared state at +0x10 (or, with no count at +0x2C, tears the state
// down), then continues in the base destructor 0x08BAEF88.
GT_FUNCTION(0x08BD64D4u, Class_08CC5648_destroy, Word, (Game &game, Ptr<Object_08BD5ED8> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_0890A188_user> state = self->state;
        self->method_table = methods_08CC5648;
        RecursiveLock_acquire(game, address_of(state->lock));
        const u32 uses = state->lock.node.f0;
        if (uses == 0u) {
            RecursiveLock_release(game, address_of(state->lock));
            const u32 held = state->lock.node.f8.interrupt_state;
            if (held != 0u) {
                call_virtual(game, held, 0u, {held, state->lock.node.f8.count});
                state->lock.node.f8.interrupt_state = 0u;
                state->lock.node.f8.count = 0u;
            }
            func_08B28BE0(game);
            operator_delete(game, state);
        } else {
            Ptr<Object_08BD64D4_object> object = 0u;
            u32 owner = 0u;
            const u32 left = state->lock.node.f0 - 1u;
            state->lock.node.f0 = left;
            if (state->lock.node.f0 == 0u) {
                const Ptr<Object_08BD64D4_object> pointer = state->lock.node.f8.count;
                if (pointer != 0u) {
                    owner = state->lock.node.f8.interrupt_state;
                    object = pointer;
                    state->lock.node.f8.count = 0u;
                    state->lock.node.f8.interrupt_state = 0u;
                }
                const u32 flag = u8_at(game, state + 0x30u);
                if (flag != 0u) pulse_first_waiter(game, address_of(state->lock));
            }
            RecursiveLock_release(game, address_of(state->lock));
            if (object != 0u) call_virtual(game, object, 8u, {object});
            if (owner != 0u) call_virtual(game, owner, 0u, {owner, object});
        }
    }
    return func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
}

// Builds in a0 a pair {created object, shared wrapper} from the source pair a1 {object, shared block}; a2 and a3 go to the
// creator 0x089625E0. An empty source gives an empty pair. Returns a0.
GT_FUNCTION(0x08BD75B4u, make_shared_from_source, Void, (Game &game, Ptr<Object_08BD75B4> destination, Ptr<Object_08BD75B4_1> source, u32 extra, u32 option)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089625E0> object = source->f0;
    if (object == 0u) {
        destination->f0 = 0u;
        destination->f4.f0 = 0u;
        return;
    }
    const u32 created = get_block_word(game, object, extra, option);
    const u32 shared = source->shared;
    const Ptr<Object_089625E0> held = source->f0;
    retain_block(game, shared);
    destination->f0 = created;
    const Ptr<Object_08BD75B4_slot> slot = address_of(destination->f4);
    if (shared != 0u) {
        count_up(game, shared + 4u);
        count_up(game, shared + 4u);
    }
    const Ptr<Object_08BAED0C> wrapper = static_cast<u32>(operator_new(game, 0x18u));
    wrapper->f4 = 1u;
    wrapper->method_table = methods_08CC2FA8;
    wrapper->f8 = 1u;
    wrapper->text = created;
    wrapper->base_object = held;
    wrapper->f14 = shared;
    retain_block(game, shared);
    slot->f0 = wrapper;
    release_block(game, shared);
    const Ptr<Object_08BAED0C> stored = slot->f0;
    if (stored == 0u) free_block_4(game, held, created);
    release_block(game, shared);
    ignore_variadic_arguments(game, slot, created, created);
    release_block(game, shared);
}

// Insertion sort of the 8-byte pairs in [a0, a1), ordered by the string their first word points to. comparator is a comparator byte.
GT_FUNCTION(0x08BDA574u, insertion_sort_pairs_by_string, Void, (Game &game, Ptr<Object_08BDA574> first, Ptr<Object_08BDA4F0> last, Ptr<Object_08BDA574> comparator)) {
    GT_FRAME(0x40u);
    put8(game, frame.at(0x10u), comparator);
    if (first == last) return;
    for (u32 element = first + 8u; element != last; element += 8u) {
        const Ptr<u8> key = word(game, element);
        const Ptr<u8> head = first->head;
        const u32 value = word(game, element + 4u);
        if (signed_of(gt_libc_strcmp(game, key, head)) >= 0) {
            put(game, frame.at(4u), value);
            put(game, frame.at(0u), key);
            insert_pair_in_order(game, element, frame.at(0u), element);
        } else {
            // Smaller than the first pair: shift the whole sorted run up and put it in front.
            const u32 distance = element - first;
            const s32 count = signed_of(distance) >> 3;
            u32 from = element;
            u32 to = element + 8u;
            for (s32 i = 0; i < count; ++i) {
                from -= 8u;
                const u32 low = word(game, from);
                const u32 high = word(game, from + 4u);
                to -= 8u;
                Ptr<Object_08BDA574_to>(to)->f0 = low;
                Ptr<Object_08BDA574_to>(to)->f4 = high;
            }
            first->f4 = value;
            first->head = key;
        }
    }
}

// Insertion sort of the 8-byte pairs in [a0, a1): the first 16 by 0x08BDA574, each later one inserted by 0x08BDA4F0.
GT_FUNCTION(0x08BDA64Cu, insertion_sort_pairs, Void, (Game &game, Ptr<Object_08BDA574> first, Ptr<Object_08BDA4F0> last, Ptr<Object_08BDA574> comparator)) {
    if (signed_of(last - first) < 0x88) {
        {
            GT_FRAME(0x20u);
        }
        insertion_sort_pairs_by_string(game, first, last, comparator);
        return;
    }
    GT_FRAME(0x20u);
    u32 next = first + 0x80u;
    insertion_sort_pairs_by_string(game, first, next, comparator);
    while (next != last) {
        const Ptr<Object_08BDA4F0> element = next;
        const Ptr<u8> low = element->low;
        const u32 high = element->high;
        next += 8u;
        put(game, frame.at(0u), low);
        put(game, frame.at(4u), high);
        insert_pair_in_order(game, element, frame.at(0u), next);
    }
}

// Heap push: moves the hole at index a1 of the pair heap a0 up while its parent's string sorts before the new one (not above
// index a2), then stores the pair at a3 there. t0 is a comparator byte.
GT_FUNCTION(0x08BDA784u, push_heap_by_string, Void, (Game &game, Ptr<Object_08BDA784> base, s32 hole, s32 top, Ptr<Object_08BDA784_3> pair, Ptr<Object_08BDA784> node)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u8, local_0, 0u);
    const u32 before = static_cast<u32>(hole) - 1u;
    s32 parent = signed_of(before) / 2;
    local_0 = node;
    const Ptr<u8> key = pair->key;
    const u32 value = pair->f4;
    Ptr<Object_08BDA784> slot = base + static_cast<u32>(hole) * 8u;
    if (top < hole) {
        for (;;) {
            slot = base + static_cast<u32>(parent) * 8u;
            const Ptr<u8> parent_key = slot->key;
            const s32 order = signed_of(gt_libc_strcmp(game, parent_key, key));
            const Ptr<Object_08BDA784> target = base + static_cast<u32>(hole) * 8u;
            if (order >= 0) {
                slot = target;
                break;
            }
            const s32 above = signed_of(static_cast<u32>(parent) - 1u) / 2;
            const u32 parent_value = slot->f4;
            const bool climb = top < parent;
            hole = parent;
            target->f4 = parent_value;
            parent = above;
            target->key = parent_key;
            if (!climb) break;
        }
    }
    slot->key = key;
    slot->f4 = value;
}

} // namespace gt::game

