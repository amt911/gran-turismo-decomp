// Structured rewrites of functions from 08BD64D4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Runs the bound method of the object in a0 once (see run_once_146).
void func_08BD6860(Runtime &rt, AllegrexContext &ctx) {
    run_once_146(rt, ctx);
}

// One step of the object in a0 for the request in a1 (see step_object_146).
void func_08BD6A6C(Runtime &rt, AllegrexContext &ctx) {
    step_object_146(rt, ctx);
}

// Runs the bound method of the object in a0 once (see run_once_146).
void func_08BD6E64(Runtime &rt, AllegrexContext &ctx) {
    run_once_146(rt, ctx);
}

// One step of the object in a0 for the request in a1 (see step_object_146).
void func_08BD7070(Runtime &rt, AllegrexContext &ctx) {
    step_object_146(rt, ctx);
}

} // namespace st_08BD64D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BD64D4;

// Destructor of the object in a0: drops one use of the shared state at +0x10 (or, with no count at +0x2C, tears the state
// down), then continues in the base destructor 0x08BAEF88.
GT_FUNCTION(0x08BD64D4u, func_08BD64D4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        const u32 state = word(game, self + 0x10u);
        put(game, self, 0x08CC5648u);
        func_08B34888(game, state);
        const u32 uses = word(game, state + 0x2Cu);
        if (uses == 0u) {
            func_08B34B24(game, state);
            const u32 held = word(game, state + 0x38u);
            if (held != 0u) {
                call_virtual(game, held, 0u, {held, word(game, state + 0x34u)});
                put(game, state + 0x38u, 0u);
                put(game, state + 0x34u, 0u);
            }
            func_08B28BE0(game);
            func_08B64654(game, state);
        } else {
            u32 object = 0u;
            u32 owner = 0u;
            const u32 left = word(game, state + 0x2Cu) - 1u;
            put(game, state + 0x2Cu, left);
            if (word(game, state + 0x2Cu) == 0u) {
                const u32 pointer = word(game, state + 0x34u);
                if (pointer != 0u) {
                    owner = word(game, state + 0x38u);
                    object = pointer;
                    put(game, state + 0x34u, 0u);
                    put(game, state + 0x38u, 0u);
                }
                const u32 flag = u8_at(game, state + 0x30u);
                if (flag != 0u) func_08B34C1C(game, state);
            }
            func_08B34B24(game, state);
            if (object != 0u) call_virtual(game, object, 8u, {object});
            if (owner != 0u) call_virtual(game, owner, 0u, {owner, object});
        }
    }
    return func_08BAEF88(game, self);
}

// Builds in a0 a pair {created object, shared wrapper} from the source pair a1 {object, shared block}; a2 and a3 go to the
// creator 0x089625E0. An empty source gives an empty pair. Returns a0.
GT_FUNCTION(0x08BD75B4u, func_08BD75B4, Void, (Game &game, u32 destination, u32 source, u32 extra, u32 option)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, source);
    if (object == 0u) {
        put(game, destination, 0u);
        put(game, destination + 4u, 0u);
        return;
    }
    const u32 created = func_089625E0(game, object, extra, option);
    const u32 shared = word(game, source + 4u);
    const u32 held = word(game, source);
    retain_block(game, shared);
    put(game, destination, created);
    const u32 slot = destination + 4u;
    if (shared != 0u) {
        count_up(game, shared + 4u);
        count_up(game, shared + 4u);
    }
    const u32 wrapper = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, wrapper + 4u, 1u);
    put(game, wrapper, 0x08CC2FA8u);
    put(game, wrapper + 8u, 1u);
    put(game, wrapper + 0xCu, created);
    put(game, wrapper + 0x10u, held);
    put(game, wrapper + 0x14u, shared);
    retain_block(game, shared);
    put(game, slot, wrapper);
    release_block(game, shared);
    const u32 stored = word(game, slot);
    if (stored == 0u) func_0896264C(game, held, created);
    release_block(game, shared);
    func_08B8E380(game, slot, created, created);
    release_block(game, shared);
}

// Insertion sort of the 8-byte pairs in [a0, a1), ordered by the string their first word points to. a2 is a comparator byte.
GT_FUNCTION(0x08BDA574u, func_08BDA574, Void, (Game &game, u32 first, u32 last, u32 a2)) {
    Frame frame(game, 0x40u);
    put8(game, frame.at(0x10u), a2);
    if (first == last) return;
    for (u32 element = first + 8u; element != last; element += 8u) {
        const u32 key = word(game, element);
        const u32 head = word(game, first);
        const u32 value = word(game, element + 4u);
        if (signed_of(gt_libc_strcmp(game, key, head)) >= 0) {
            put(game, frame.at(4u), value);
            put(game, frame.at(0u), key);
            func_08BDA4F0(game, element, frame.at(0u), element);
        } else {
            // Smaller than the first pair: shift the whole sorted run up and put it in front.
            const u32 distance = element - first;
            const s32 count = signed_of(distance) >> 3;
            u32 from = element;
            u32 to = element + 8u;
            for (s32 i = 0; i < count; ++i) {
                from -= 8u;
                const u32 low = word(game, from), high = word(game, from + 4u);
                to -= 8u;
                put(game, to, low);
                put(game, to + 4u, high);
            }
            put(game, first + 4u, value);
            put(game, first, key);
        }
    }
}

// Insertion sort of the 8-byte pairs in [a0, a1): the first 16 by 0x08BDA574, each later one inserted by 0x08BDA4F0.
GT_FUNCTION(0x08BDA64Cu, func_08BDA64C, Void, (Game &game, u32 first, u32 last, u32 comparator)) {
    if (signed_of(last - first) < 0x88) {
        {
            Frame frame(game, 0x20u);
        }
        func_08BDA574(game, first, last, comparator);
        return;
    }
    Frame frame(game, 0x20u);
    u32 next = first + 0x80u;
    func_08BDA574(game, first, next, comparator);
    while (next != last) {
        const u32 element = next;
        const u32 low = word(game, element), high = word(game, element + 4u);
        next += 8u;
        put(game, frame.at(0u), low);
        put(game, frame.at(4u), high);
        func_08BDA4F0(game, element, frame.at(0u), next);
    }
}

// Heap push: moves the hole at index a1 of the pair heap a0 up while its parent's string sorts before the new one (not above
// index a2), then stores the pair at a3 there. t0 is a comparator byte.
GT_FUNCTION(0x08BDA784u, func_08BDA784, Void, (Game &game, u32 base, s32 hole, s32 top, u32 pair, u32 a4)) {
    Frame frame(game, 0x40u);
    const u32 before = static_cast<u32>(hole) - 1u;
    s32 parent = signed_of(before) / 2;
    put8(game, frame.at(0u), a4);
    const u32 key = word(game, pair);
    const u32 value = word(game, pair + 4u);
    u32 slot = base + static_cast<u32>(hole) * 8u;
    if (top < hole) {
        for (;;) {
            slot = base + static_cast<u32>(parent) * 8u;
            const u32 parent_key = word(game, slot);
            const s32 order = signed_of(gt_libc_strcmp(game, parent_key, key));
            const u32 target = base + static_cast<u32>(hole) * 8u;
            if (order >= 0) {
                slot = target;
                break;
            }
            const s32 above = signed_of(static_cast<u32>(parent) - 1u) / 2;
            const u32 parent_value = word(game, slot + 4u);
            const bool climb = top < parent;
            hole = parent;
            put(game, target + 4u, parent_value);
            parent = above;
            put(game, target, parent_key);
            if (!climb) break;
        }
    }
    put(game, slot, key);
    put(game, slot + 4u, value);
}

} // namespace gt::game

GT_DECOMP(0x08BD6860u, gt::game::st_08BD64D4::func_08BD6860, gt::ReturnKind::Word);
GT_DECOMP(0x08BD6A6Cu, gt::game::st_08BD64D4::func_08BD6A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08BD6E64u, gt::game::st_08BD64D4::func_08BD6E64, gt::ReturnKind::Word);
GT_DECOMP(0x08BD7070u, gt::game::st_08BD64D4::func_08BD7070, gt::ReturnKind::Word);
