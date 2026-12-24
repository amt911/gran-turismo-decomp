// Structured rewrites of functions from 08A7A0D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7A0D8_r347 {

using namespace gt::game::structured;

// Dictionary (self+0x10 -> tree): insert or update `key` (a1) with the Ref at `value` (a2), or erase the node when *value is
// null; a tree whose node count reaches 0 after an update or erase is destroyed and the dictionary's tree cleared.
void func_08A7A0D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 empty_ref = frame.at(0x00u);
    const u32 empty_ref2 = frame.at(0x04u);
    const u32 symbol = frame.at(0x08u);
    const u32 symbol2 = frame.at(0x0Cu);
    const u32 symbol3 = frame.at(0x10u);
    const u32 symbol4 = frame.at(0x14u);
    const auto insert_node = [&](u32 tree, u32 hint, u32 empty, u32 name, u32 copy) {
        call(rt, ctx, 0x08A76AA0u, {empty});
        call(rt, ctx, 0x08A6972Cu, {name, key});
        call(rt, ctx, 0x08A76ABCu, {copy, empty});
        const u32 node = call(rt, ctx, 0x08C25E64u, {tree, hint, name});
        call(rt, ctx, 0x08A5B9ECu, {copy});
        call(rt, ctx, 0x08A69D68u, {name});
        call(rt, ctx, 0x08A5B9ECu, {empty});
        return node;
    };
    const auto assign_value = [&](u32 node) {
        const u32 holder = node + 0x14u;
        if (value != holder) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, value)});
    };
    if (word(rt, self + 0x10u) == 0u) {
        if (word(rt, value) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 header = call(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
        const u32 end = header + 4u;
        put(rt, header + 0x14u, 0u);
        put(rt, header + 0x04u, 0u);
        put(rt, header + 0x08u, 0u);
        put(rt, header + 0x0Cu, end);
        put(rt, header + 0x10u, end);
        put(rt, self + 0x10u, header);
        const u32 hint = call(rt, ctx, 0x08C25AF4u, {header, key});
        u32 node = hint;
        if (hint == end || word(rt, key) < word(rt, hint + 0x10u))
            node = insert_node(header, hint, empty_ref, symbol, symbol2);
        else
            give(ctx, 0u);
        assign_value(node);
        return;
    }
    const u32 found = call(rt, ctx, 0x08C25C78u, {word(rt, self + 0x10u), key});
    const u32 tree = word(rt, self + 0x10u);
    const u32 end = tree + 4u;
    if (found == end) {
        if (word(rt, value) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 hint = call(rt, ctx, 0x08C25AF4u, {tree, key});
        u32 node = hint;
        if (hint == end || word(rt, key) < word(rt, hint + 0x10u))
            node = insert_node(tree, hint, empty_ref2, symbol3, symbol4);
        else
            give(ctx, 0u);
        assign_value(node);
        return;
    }
    const u32 holder = found + 0x14u;
    if (word(rt, value) != 0u) {
        bool dispatched = false;
        if (word(rt, holder) != 0u) {
            const u32 object = word(rt, holder);
            if (call_virtual(rt, ctx, object, 0x28u, {object}) != 0u) {
                const u32 target = word(rt, holder);
                if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
                call_virtual(rt, ctx, target, 0x64u, {target, value});
                dispatched = true;
            }
        }
        if (!dispatched && value != holder) {
            give(ctx, 0u);
            call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, value)});
        }
    } else {
        const u32 removed = call(rt, ctx, 0x08B5F444u, {found, end});
        call(rt, ctx, 0x08A5B9ECu, {removed + 0x14u});
        call(rt, ctx, 0x08A69D68u, {removed + 0x10u});
        call(rt, ctx, 0x08A5BC54u, {removed, 0x18u, 4u});
        put(rt, tree + 0x14u, word(rt, tree + 0x14u) - 1u);
    }
    const u32 current = word(rt, self + 0x10u);
    const u32 count = word(rt, current + 0x14u);
    give(ctx, count);
    if (count != 0u) return;
    put(rt, self + 0x10u, 0u);
    if (current == 0u) return;
    call(rt, ctx, 0x08C25BFCu, {current, word(rt, current + 0x08u)});
    call(rt, ctx, 0x08A5BC54u, {current, 0x240u, 4u});
}

// Smart-pointer assignment: when destination (a1) is not the holder at self+0x14, tail-jumps to 0x08A5BAD8 (retain new, release old).
void func_08A7B42C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 holder = self + 0x14u;
    give(ctx, holder);
    if (holder == destination) return;
    tail_call(ctx, 0x08A5BAD8u, {destination, word(rt, holder)});
}

// For a1 == 0xFFFF: a0 == 1 calls 0x08B28DCC(0x08CFF450) then tail-calls 0x08A92114 with six constants; a0 == 0
// tail-calls 0x08B28DC4(0x08CFF450, 0xFFFF). v0 is 0xFFFF for a0 == 0 or 1, else 1.
void func_08A7BD0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
        give(ctx, 1u);
        if (selector == 1u) {
            give(ctx, 0xFFFFu);
            if (priority == 0xFFFFu) {
                call(rt, ctx, 0x08B28DCCu, {0x08CFF450u, priority});
                target = 0x08A92114u;
            }
        } else if (selector == 0u) {
            give(ctx, 0xFFFFu);
            if (priority == 0xFFFFu) target = 0x08B28DC4u;
        }
    }
    if (target == 0x08A92114u)
        tail_call(ctx, 0x08A92114u, {0x08CFF434u, 0x08CB131Cu, 0x38u, 0x08A7BC90u, 0x08A7F134u, 0x08A7BCB4u});
    else if (target == 0x08B28DC4u)
        tail_call(ctx, 0x08B28DC4u, {0x08CFF450u, 0xFFFFu});
}

// Sets the holder `out` (a1) to a bool object: self's 64-bit value (+0x1C:+0x18) is below the one returned by *ptr's (a3)
// virtual +0x40, signed on the high word. Built in a frame temporary that is dropped afterwards.
void func_08A83AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 ptr = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, ptr);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
    const u32 result_lo = call_virtual(rt, ctx, object, 0x40u, {object});
    const u32 result_hi = given_high(ctx);
    u32 flag = 0u;
    if (signed_of(high) < signed_of(result_hi)) flag = 1u;
    else if (high == result_hi && low < result_lo) flag = 1u;
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), flag, result_lo});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Resets the shared pointer at self+0x18 to `destination` (a1) through holder_reset unless it already is that pointer.
void func_08A84990(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 holder = self + 0x18u;
    give(ctx, holder);
    if (holder == destination) return;
    tail_call(ctx, guest::holder_reset, {destination, word(rt, holder)});
}

// Adds 1.0 to the float at self+0x14, has 0x08A87EEC build an object from the OLD value in a frame slot, assigns it to the
// holder `out` (a1) unless that is the slot, then destroys the slot.
void func_08A888F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, self);
    const float previous = float_at(rt, self + 0x14u);
    put_float(rt, self + 0x14u, previous + 1.0f);
    call(rt, ctx, 0x08A87EECu, {frame.at(0u), out}, {previous});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace st_08A7A0D8_r347
} // namespace gt::game

GT_DECOMP(0x08A7A0D8u, gt::game::st_08A7A0D8_r347::func_08A7A0D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A7B42Cu, gt::game::st_08A7A0D8_r347::func_08A7B42C, gt::ReturnKind::Word);
GT_DECOMP(0x08A7BD0Cu, gt::game::st_08A7A0D8_r347::func_08A7BD0C, gt::ReturnKind::Word);
GT_DECOMP(0x08A83AC0u, gt::game::st_08A7A0D8_r347::func_08A83AC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A84990u, gt::game::st_08A7A0D8_r347::func_08A84990, gt::ReturnKind::Word);
GT_DECOMP(0x08A888F0u, gt::game::st_08A7A0D8_r347::func_08A888F0, gt::ReturnKind::Word);
