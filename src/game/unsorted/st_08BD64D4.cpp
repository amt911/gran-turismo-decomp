// Structured rewrites of functions from 08BD64D4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Destructor of the object in a0: drops one use of the shared state at +0x10 (or, with no count at +0x2C, tears the state
// down), then continues in the base destructor 0x08BAEF88.
void func_08BD64D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 state = word(rt, self + 0x10u);
        put(rt, self, 0x08CC5648u);
        give(ctx, 0x08CC5648u);
        call(rt, ctx, 0x08B34888u, {state});
        const u32 uses = word(rt, state + 0x2Cu);
        if (uses == 0u) {
            give(ctx, uses);
            call(rt, ctx, 0x08B34B24u, {state});
            const u32 held = word(rt, state + 0x38u);
            if (held != 0u) {
                call_virtual(rt, ctx, held, 0u, {held, word(rt, state + 0x34u)});
                put(rt, state + 0x38u, 0u);
                put(rt, state + 0x34u, 0u);
            }
            call(rt, ctx, 0x08B28BE0u, {state});
            call(rt, ctx, 0x08B64654u, {state});
        } else {
            u32 object = 0u;
            u32 owner = 0u;
            const u32 left = word(rt, state + 0x2Cu) - 1u;
            put(rt, state + 0x2Cu, left);
            give(ctx, left);
            if (word(rt, state + 0x2Cu) == 0u) {
                const u32 pointer = word(rt, state + 0x34u);
                if (pointer != 0u) {
                    owner = word(rt, state + 0x38u);
                    object = pointer;
                    put(rt, state + 0x34u, 0u);
                    put(rt, state + 0x38u, 0u);
                }
                const u32 flag = u8_at(rt, state + 0x30u);
                give(ctx, flag);
                if (flag != 0u) call(rt, ctx, 0x08B34C1Cu, {state});
            }
            call(rt, ctx, 0x08B34B24u, {state});
            if (object != 0u) call_virtual(rt, ctx, object, 8u, {object});
            if (owner != 0u) call_virtual(rt, ctx, owner, 0u, {owner, object});
        }
    }
    tail_call(ctx, 0x08BAEF88u, {self});
}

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

// Builds in a0 a pair {created object, shared wrapper} from the source pair a1 {object, shared block}; a2 and a3 go to the
// creator 0x089625E0. An empty source gives an empty pair. Returns a0.
void func_08BD75B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, source);
    if (object == 0u) {
        put(rt, destination, 0u);
        put(rt, destination + 4u, 0u);
        give(ctx, destination);
        return;
    }
    give(ctx, object);
    const u32 created = call(rt, ctx, 0x089625E0u, {object, extra, option});
    const u32 shared = word(rt, source + 4u);
    const u32 held = word(rt, source);
    retain_block(rt, ctx, shared);
    put(rt, destination, created);
    const u32 slot = destination + 4u;
    if (shared != 0u) {
        count_up(rt, ctx, shared + 4u);
        count_up(rt, ctx, shared + 4u);
    }
    const u32 wrapper = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, wrapper + 4u, 1u);
    put(rt, wrapper, 0x08CC2FA8u);
    put(rt, wrapper + 8u, 1u);
    put(rt, wrapper + 0xCu, created);
    put(rt, wrapper + 0x10u, held);
    put(rt, wrapper + 0x14u, shared);
    retain_block(rt, ctx, shared);
    put(rt, slot, wrapper);
    release_block(rt, ctx, shared);
    const u32 stored = word(rt, slot);
    give(ctx, stored);
    if (stored == 0u) call(rt, ctx, 0x0896264Cu, {held, created});
    release_block(rt, ctx, shared);
    call(rt, ctx, 0x08B8E380u, {slot, created, created});
    release_block(rt, ctx, shared);
    give(ctx, destination);
}

// Insertion sort of the 8-byte pairs in [a0, a1), ordered by the string their first word points to. a2 is a comparator byte.
void func_08BDA574(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    put8(rt, frame.at(0x10u), argument(ctx, 2));
    if (first == last) return;
    for (u32 element = first + 8u; element != last; element += 8u) {
        const u32 key = word(rt, element);
        const u32 head = word(rt, first);
        const u32 value = word(rt, element + 4u);
        if (signed_of(call(rt, ctx, guest::strcmp, {key, head})) >= 0) {
            put(rt, frame.at(4u), value);
            put(rt, frame.at(0u), key);
            call(rt, ctx, 0x08BDA4F0u, {element, frame.at(0u), element});
        } else {
            // Smaller than the first pair: shift the whole sorted run up and put it in front.
            const u32 distance = element - first;
            give(ctx, distance);
            const s32 count = signed_of(distance) >> 3;
            u32 from = element;
            u32 to = element + 8u;
            for (s32 i = 0; i < count; ++i) {
                from -= 8u;
                const u32 low = word(rt, from), high = word(rt, from + 4u);
                to -= 8u;
                give(ctx, low);
                put(rt, to, low);
                put(rt, to + 4u, high);
            }
            put(rt, first + 4u, value);
            put(rt, first, key);
        }
    }
}

// Insertion sort of the 8-byte pairs in [a0, a1): the first 16 by 0x08BDA574, each later one inserted by 0x08BDA4F0.
void func_08BDA64C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 comparator = argument(ctx, 2);
    if (signed_of(last - first) < 0x88) {
        {
            GuestFrame frame(ctx, 0x20u);
        }
        give(ctx, 1u);
        tail_call(ctx, 0x08BDA574u, {first, last, comparator});
        return;
    }
    GuestFrame frame(ctx, 0x20u);
    u32 next = first + 0x80u;
    give(ctx, 0u);
    call(rt, ctx, 0x08BDA574u, {first, next, comparator});
    while (next != last) {
        const u32 element = next;
        const u32 low = word(rt, element), high = word(rt, element + 4u);
        next += 8u;
        put(rt, frame.at(0u), low);
        put(rt, frame.at(4u), high);
        give(ctx, low);
        call(rt, ctx, 0x08BDA4F0u, {element, frame.at(0u), next});
    }
}

// Heap push: moves the hole at index a1 of the pair heap a0 up while its parent's string sorts before the new one (not above
// index a2), then stores the pair at a3 there. t0 is a comparator byte.
void func_08BDA784(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    s32 hole = signed_of(argument(ctx, 1));
    const s32 top = signed_of(argument(ctx, 2));
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 before = static_cast<u32>(hole) - 1u;
    s32 parent = signed_of(before) / 2;
    give(ctx, before + (before >> 31));
    put8(rt, frame.at(0u), argument(ctx, 4));
    const u32 key = word(rt, pair);
    const u32 value = word(rt, pair + 4u);
    u32 slot = base + static_cast<u32>(hole) * 8u;
    if (top < hole) {
        for (;;) {
            slot = base + static_cast<u32>(parent) * 8u;
            const u32 parent_key = word(rt, slot);
            const s32 order = signed_of(call(rt, ctx, guest::strcmp, {parent_key, key}));
            const u32 target = base + static_cast<u32>(hole) * 8u;
            if (order >= 0) {
                give(ctx, static_cast<u32>(hole) * 8u);
                slot = target;
                break;
            }
            const s32 above = signed_of(static_cast<u32>(parent) - 1u) / 2;
            const u32 parent_value = word(rt, slot + 4u);
            give(ctx, parent_value);
            const bool climb = top < parent;
            hole = parent;
            put(rt, target + 4u, parent_value);
            parent = above;
            put(rt, target, parent_key);
            if (!climb) break;
        }
    }
    put(rt, slot, key);
    put(rt, slot + 4u, value);
}

// Heap sift: in the heap of a2 pairs at a0, walks the hole at index a1 down along the larger child (by string), then pushes
// the pair at a3 up from there with 0x08BDA784. t0 is a comparator byte.
void func_08BDA87C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 top = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    u32 child = top * 2u + 2u;
    u32 hole = top;
    const u32 value = word(rt, pair + 4u);
    const u32 key = word(rt, pair);
    put8(rt, frame.at(0x10u), argument(ctx, 4));
    put(rt, frame.at(4u), value);
    put(rt, frame.at(0u), key);
    // The node last read. It only travels on as the comparator byte, which nothing reads.
    u32 node = 0u;
    while (signed_of(child) < signed_of(size)) {
        node = base + child * 8u;
        u32 child_key = word(rt, node);
        const u32 left_key = word(rt, node - 8u);
        u32 pick = child;
        const s32 order = signed_of(call(rt, ctx, guest::strcmp, {child_key, left_key}));
        const u32 target = base + hole * 8u;
        if (order < 0) {
            pick = child - 1u;
            node = base + pick * 8u;
            child_key = word(rt, node);
        }
        const u32 child_value = word(rt, node + 4u);
        child = pick * 2u + 2u;
        put(rt, target + 4u, child_value);
        hole = pick;
        put(rt, target, child_key);
    }
    if (size == child) {
        // A last node with a left child only.
        const u32 end = base + size * 8u;
        const u32 last_value = word(rt, end - 4u);
        const u32 last_key = word(rt, end - 8u);
        const u32 target = base + hole * 8u;
        put(rt, target + 4u, last_value);
        hole = size - 1u;
        put(rt, target, last_key);
    }
    call(rt, ctx, 0x08BDA784u, {base, hole, top, frame.at(0u), node});
}

} // namespace st_08BD64D4
} // namespace gt::game

GT_DECOMP(0x08BD64D4u, gt::game::st_08BD64D4::func_08BD64D4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD6860u, gt::game::st_08BD64D4::func_08BD6860, gt::ReturnKind::Word);
GT_DECOMP(0x08BD6A6Cu, gt::game::st_08BD64D4::func_08BD6A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08BD6E64u, gt::game::st_08BD64D4::func_08BD6E64, gt::ReturnKind::Word);
GT_DECOMP(0x08BD7070u, gt::game::st_08BD64D4::func_08BD7070, gt::ReturnKind::Word);
GT_DECOMP(0x08BD75B4u, gt::game::st_08BD64D4::func_08BD75B4, gt::ReturnKind::Word);
GT_DECOMP(0x08BDA574u, gt::game::st_08BD64D4::func_08BDA574, gt::ReturnKind::Word);
GT_DECOMP(0x08BDA64Cu, gt::game::st_08BD64D4::func_08BDA64C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDA784u, gt::game::st_08BD64D4::func_08BDA784, gt::ReturnKind::Word);
GT_DECOMP(0x08BDA87Cu, gt::game::st_08BD64D4::func_08BDA87C, gt::ReturnKind::Word);
