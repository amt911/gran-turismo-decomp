// Structured rewrites of functions from 08A7A0D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Dictionary (self+0x10 -> tree): insert or update `key` (a1) with the Ref at `value` (a2), or erase the node when *value is
// null; a tree whose node count reaches 0 after an update or erase is destroyed and the dictionary's tree cleared.
GT_FUNCTION(0x08A7A0D8u, func_08A7A0D8, Void, (Game &game, u32 self, u32 key, u32 value)) {
    Frame frame(game, 0x50u);
    const u32 empty_ref = frame.at(0x00u);
    const u32 empty_ref2 = frame.at(0x04u);
    const u32 symbol = frame.at(0x08u);
    const u32 symbol2 = frame.at(0x0Cu);
    const u32 symbol3 = frame.at(0x10u);
    const u32 symbol4 = frame.at(0x14u);
    const auto insert_node = [&](u32 tree, u32 hint, u32 empty, u32 name, u32 copy) {
        func_08A76AA0(game, empty);
        func_08A6972C(game, name, key);
        func_08A76ABC(game, copy, empty);
        const u32 node = func_08C25E64(game, tree, hint, name);
        gt_core_holder_destroy(game, copy);
        func_08A69D68(game, name);
        gt_core_holder_destroy(game, empty);
        return node;
    };
    const auto assign_value = [&](u32 node) {
        const u32 holder = node + 0x14u;
        if (value != holder) gt_core_holder_reset(game, holder, word(game, value));
    };
    if (word(game, self + 0x10u) == 0u) {
        if (word(game, value) == 0u) {
            return;
        }
        const u32 header = func_08A5BC20(game, 0x240u, 4u);
        const u32 end = header + 4u;
        put(game, header + 0x14u, 0u);
        put(game, header + 0x04u, 0u);
        put(game, header + 0x08u, 0u);
        put(game, header + 0x0Cu, end);
        put(game, header + 0x10u, end);
        put(game, self + 0x10u, header);
        const u32 hint = func_08C25AF4(game, header, key);
        u32 node = hint;
        if (hint == end || word(game, key) < word(game, hint + 0x10u))
            node = insert_node(header, hint, empty_ref, symbol, symbol2);
        else
            {}
        assign_value(node);
        return;
    }
    const u32 found = func_08C25C78(game, word(game, self + 0x10u), key);
    const u32 tree = word(game, self + 0x10u);
    const u32 end = tree + 4u;
    if (found == end) {
        if (word(game, value) == 0u) {
            return;
        }
        const u32 hint = func_08C25AF4(game, tree, key);
        u32 node = hint;
        if (hint == end || word(game, key) < word(game, hint + 0x10u))
            node = insert_node(tree, hint, empty_ref2, symbol3, symbol4);
        else
            {}
        assign_value(node);
        return;
    }
    const u32 holder = found + 0x14u;
    if (word(game, value) != 0u) {
        bool dispatched = false;
        if (word(game, holder) != 0u) {
            const u32 object = word(game, holder);
            if (call_virtual(game, object, 0x28u, {object}).v0 != 0u) {
                const u32 target = word(game, holder);
                if (target == 0u) gt_core_null_object_check(game);
                call_virtual(game, target, 0x64u, {target, value});
                dispatched = true;
            }
        }
        if (!dispatched && value != holder) {
            gt_core_holder_reset(game, holder, word(game, value));
        }
    } else {
        const u32 removed = func_08B5F444(game, found, end);
        gt_core_holder_destroy(game, removed + 0x14u);
        func_08A69D68(game, removed + 0x10u);
        func_08A5BC54(game, removed);
        put(game, tree + 0x14u, word(game, tree + 0x14u) - 1u);
    }
    const u32 current = word(game, self + 0x10u);
    const u32 count = word(game, current + 0x14u);
    if (count != 0u) return;
    put(game, self + 0x10u, 0u);
    if (current == 0u) return;
    func_08C25BFC(game, current, word(game, current + 0x08u));
    func_08A5BC54(game, current);
}

// Smart-pointer assignment: when destination (a1) is not the holder at self+0x14, tail-jumps to 0x08A5BAD8 (retain new, release old).
GT_FUNCTION(0x08A7B42Cu, func_08A7B42C, Word, (Game &game, u32 self, u32 destination)) {
    const u32 holder = self + 0x14u;
    if (holder == destination) return holder;
    return gt_core_holder_reset(game, destination, word(game, holder));
}

// For a1 == 0xFFFF: a0 == 1 calls 0x08B28DCC(0x08CFF450) then tail-calls 0x08A92114 with six constants; a0 == 0
// tail-calls 0x08B28DC4(0x08CFF450, 0xFFFF). v0 is 0xFFFF for a0 == 0 or 1, else 1.
GT_FUNCTION(0x08A7BD0Cu, func_08A7BD0C, Word, (Game &game, u32 selector, u32 priority)) {
    u32 result = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
        result = 1u;
        if (selector == 1u) {
            result = 0xFFFFu;
            if (priority == 0xFFFFu) {
                result = func_08B28DCC(game, 0x08CFF450u);
                target = 0x08A92114u;
            }
        } else if (selector == 0u) {
            result = 0xFFFFu;
            if (priority == 0xFFFFu) target = 0x08B28DC4u;
        }
    }
    if (target == 0x08A92114u)
        return func_08A92114(game, 0x08CFF434u, 0x08CB131Cu, 0x38u, 0x08A7BC90u, 0x08A7F134u, 0x08A7BCB4u);
    else if (target == 0x08B28DC4u)
        return func_08B28DC4(game, 0x08CFF450u);
    return result;
}

// Sets the holder `out` (a1) to a bool object: self's 64-bit value (+0x1C:+0x18) is below the one returned by *ptr's (a3)
// virtual +0x40, signed on the high word. Built in a frame temporary that is dropped afterwards.
GT_FUNCTION(0x08A83AC0u, func_08A83AC0, Word, (Game &game, u32 self, u32 out, u32, u32 ptr)) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, ptr);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x40u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    u32 flag = 0u;
    if (signed_of(high) < signed_of(result_hi)) flag = 1u;
    else if (high == result_hi && low < result_lo) flag = 1u;
    adhoc_new_bool_object(game, frame.at(0u), flag);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Resets the shared pointer at self+0x18 to `destination` (a1) through holder_reset unless it already is that pointer.
GT_FUNCTION(0x08A84990u, func_08A84990, Word, (Game &game, u32 self, u32 destination)) {
    const u32 holder = self + 0x18u;
    if (holder == destination) return holder;
    return gt_core_holder_reset(game, destination, word(game, holder));
}

// Adds 1.0 to the float at self+0x14, has 0x08A87EEC build an object from the OLD value in a frame slot, assigns it to the
// holder `out` (a1) unless that is the slot, then destroys the slot.
GT_FUNCTION(0x08A888F0u, func_08A888F0, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const float previous = float_at(game, self + 0x14u);
    put_float(game, self + 0x14u, previous + 1.0f);
    adhoc_new_float_object(game, frame.at(0u), previous);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
