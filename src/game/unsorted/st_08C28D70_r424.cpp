// Structured rewrites of functions from 08C28D70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C28D70_r424 {

using namespace gt::game::structured;

// Inserts value (a2) into the red-black tree (a0) at the position hint (a1), libstdc++'s insert_unique with a hint: compares
// through (tree->0)->0x2C, appends after the rightmost, checks the hint on either side, else falls back to 0x08C28AC0.
// Returns the node the value ended up at (or the hint when an equal key is already there).
void func_08C28D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0), hint = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    const u32 result = frame.at(0u), arguments = frame.at(0x1Cu);
    const auto less = [&](u32 left, u32 right) {
        call(rt, ctx, 0x08A76AA0u, {result});
        call(rt, ctx, 0x08A76AA0u, {arguments});
        call(rt, ctx, 0x08A76AA0u, {arguments + 4u});
        if (arguments != left) call(rt, ctx, 0x08A5BAD8u, {arguments, word(rt, left)});
        if (arguments + 4u != right) call(rt, ctx, 0x08A5BAD8u, {arguments + 4u, word(rt, right)});
        const u32 comparator = word(rt, word(rt, tree) + 0x2Cu);
        if (comparator == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15A0u});
        call_virtual(rt, ctx, comparator, 0xCCu, {comparator, result, 2u, arguments});
        const u32 answer_object = word(rt, result);
        if (answer_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15A0u});
        const u32 answer = call_virtual(rt, ctx, answer_object, 0x30u, {answer_object});
        call(rt, ctx, guest::holder_destroy, {arguments + 4u});
        call(rt, ctx, guest::holder_destroy, {arguments});
        call(rt, ctx, guest::holder_destroy, {result});
        return answer != 0u;
    };
    const auto link = [&](u32 at, u32 parent) {
        give(ctx, call(rt, ctx, 0x08C28918u, {tree, at, parent, value}));
    };
    const auto insert_plain = [&] { give(ctx, call(rt, ctx, 0x08C28AC0u, {tree, value})); };
    if (hint == tree + 4u) {
        if (word(rt, tree + 0x14u) != 0u && less(word(rt, tree + 0x10u) + 0x10u, value)) {
            link(0u, word(rt, tree + 0x10u));
            return;
        }
        insert_plain();
        return;
    }
    if (less(value, hint + 0x10u)) {
        if (word(rt, tree + 0xCu) == hint) {
            link(hint, hint);
            return;
        }
        const u32 before = call(rt, ctx, 0x08B5F174u, {hint, hint});
        if (!less(before + 0x10u, value)) {
            insert_plain();
            return;
        }
        if (word(rt, before + 0xCu) != 0u) {
            link(hint, hint);
            return;
        }
        link(0u, before);
        return;
    }
    if (!less(hint + 0x10u, value)) {
        give(ctx, hint);
        return;
    }
    if (word(rt, tree + 0x10u) == hint) {
        link(0u, hint);
        return;
    }
    const u32 after = call(rt, ctx, 0x08B5F100u, {hint});
    if (!less(value, after + 0x10u)) {
        insert_plain();
        return;
    }
    if (word(rt, hint + 0xCu) != 0u) {
        link(after, after);
        return;
    }
    link(0u, hint);
}

// Calls two members of the class of a0 through computed-offset descriptors: the offset at a0+0x18 (low bit = virtual
// slot at a0+0x14) selects the first member on *a2, the offset at a0+0x20 (slot at a0+0x1C) selects the second on the
// first result, into frame temporaries; copies the temporary at frame+4 into a1 when different, then destroys both
// (0x08A5B9EC).
void func_08C29CA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), destination = argument(ctx, 1), holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 target = word(rt, holder) + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 function = (adjust & 1u) != 0u ? word(rt, word(rt, target) + pointer) : pointer;
    const u32 result = call(rt, ctx, function, {target, adjust, pointer, function});
    const u32 adjust2 = word(rt, self + 0x20u);
    const u32 target2 = result + static_cast<u32>(signed_of(adjust2) >> 1);
    const u32 pointer2 = word(rt, self + 0x1Cu);
    const u32 function2 = (adjust2 & 1u) != 0u ? word(rt, word(rt, target2) + pointer2) : pointer2;
    call(rt, ctx, function2, {frame.at(0u), target2});
    call(rt, ctx, 0x08BF7C60u, {frame.at(0x4u), frame.at(0u)});
    if (destination != frame.at(0x4u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Gcd-cycle rotate of the 4-byte reference-counted elements in [first, last) about middle; first == middle returns with v0
// untouched, last == middle returns last - first. The cycle count comes from 0x08BF8BD4, swaps go through 0x08A5BAD8 and
// the temporary is copied by 0x08A76ABC and destroyed by 0x08A5B9EC.
void func_08C2E514(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), middle = argument(ctx, 1), last = argument(ctx, 2);
    if (first == middle) return;
    if (last == middle) {
        give(ctx, last - first);
        return;
    }
    GuestFrame frame(ctx, 0x60u);
    const s32 total = static_cast<s32>(last - first) >> 2;
    const s32 k = static_cast<s32>(middle - first) >> 2;
    const s32 l = total - k;
    put(rt, frame.at(0x1Cu), static_cast<u32>(k));
    put(rt, frame.at(0x18u), static_cast<u32>(l));
    if (k == l) {
        call(rt, ctx, 0x08C2E14Cu, {first, middle, middle});
        return;
    }
    const s32 divisor = static_cast<s32>(call(rt, ctx, 0x08BF8BD4u, {static_cast<u32>(total), static_cast<u32>(k)}));
    if (divisor <= 0) return;
    const u32 step = static_cast<u32>(k) * 4u, other_step = static_cast<u32>(l) * 4u;
    const bool forwards = k < l;
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x10u), last - step);
    put(rt, frame.at(0x20u), forwards ? 1u : 0u);
    u32 cursor = first, forward_limit = first + other_step;
    do {
        call(rt, ctx, 0x08A76ABCu, {frame.at(0u), cursor});
        u32 resting = cursor;
        if (forwards) {
            const s32 cycles = l / divisor;
            if (cycles > 0) {
                u32 p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    if (p > forward_limit) {
                        const u32 back = p - other_step;
                        if (back != p) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, back)});
                        p = back;
                    }
                    const u32 next = p + step;
                    if (next != p) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, next)});
                    p = next;
                }
                resting = p;
            }
        } else {
            const s32 cycles = k / divisor - 1;
            if (cycles > 0) {
                u32 p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    const u32 limit = word(rt, frame.at(0x10u));
                    if (p < limit) {
                        const u32 next = p + step;
                        if (p != next) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, next)});
                        p = next;
                    }
                    const u32 back = p - other_step;
                    if (p != back) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, back)});
                    p = back;
                }
                resting = p;
            }
        }
        if (resting != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {resting, word(rt, frame.at(0u))});
        const u32 cycle = word(rt, frame.at(0x14u)) + 1u;
        cursor += 4u;
        put(rt, frame.at(0x14u), cycle);
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        forward_limit += 4u;
    } while (static_cast<u32>(divisor) != word(rt, frame.at(0x14u)));
}

// Vector append of the value at a2: if position (a1) is the end and there is room, 0x08A76ABC copies the element in place;
// otherwise 0x08B8A03C grows. Returns the address of the element at index (position - begin) / 4.
void func_08C2F2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), position = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 begin = word(rt, self);
    u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    const s32 index = static_cast<s32>(position - begin) >> 2;
    if (end != capacity && end == position) {
        if (end != 0u) {
            call(rt, ctx, 0x08A76ABCu, {end, value, 0u, end, capacity, begin});
            end = word(rt, self + 4u);
        }
        put(rt, self + 4u, end + 4u);
    } else {
        call(rt, ctx, 0x08B8A03Cu, {self, position, value, end, capacity, begin});
    }
    give(ctx, word(rt, self) + static_cast<u32>(index) * 4u);
}

} // namespace st_08C28D70_r424
} // namespace gt::game

GT_DECOMP(0x08C28D70u, gt::game::st_08C28D70_r424::func_08C28D70, gt::ReturnKind::Word);
GT_DECOMP(0x08C29CA4u, gt::game::st_08C28D70_r424::func_08C29CA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2E514u, gt::game::st_08C28D70_r424::func_08C2E514, gt::ReturnKind::Word);
GT_DECOMP(0x08C2F2E4u, gt::game::st_08C28D70_r424::func_08C2F2E4, gt::ReturnKind::Word);
