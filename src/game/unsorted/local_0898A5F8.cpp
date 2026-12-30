// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

u32 atomic_decrement(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// assign_counted: assign_shared_reference, assign_counted_reference, assign_counted_reference_3, func_08BD80D4, func_08BD8228, func_08BE157C, func_08BE17C8 (85 instructions, one function seven times; every member has the same words, the shape has no row).
//
// func_X(this, other), with this[0x2C] a pointer to a reference-counted object (strong counter at +4, weak counter at +8, the vtable words at offsets 8 and 0xC run when the counters reach zero):
//   - other == 0: this[0x28] = 0 and this[0x2C] = 0; the old object (a null one returns) has its strong counter decremented: when it was 1 the vtable word at offset 8 is called with it, then its weak counter is decremented and when that was 1 the function
//     ends with a tail call to the vtable word at offset 0xC of the object (a0 = the object); a counter that was not 1 returns with v0 = 1;
//   - other != 0: this[0x28] = other[0]; n = other[4]; n == this[0x2C] returns (v0 = other[0]); otherwise a non-null n has its strong counter incremented, the old object is let go the same way (a null one just gets the store;
//     the calls through the vtable offsets 8 and 0xC are plain calls here, the last one followed by the store), and this[0x2C] = n is stored at every exit after the increment.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS; coverage of the seven members together, addresses of assign_shared_reference): with other == 0 the old object's strong counter was never 1 (0x08BC0E3C always branched to 0x08BC0F3C), so the virtual call (0x08BC0E40-0x08BC0E4C), the weak step (0x08BC0E54-0x08BC0E6C) and the tail call (0x08BC0E70-0x08BC0E90) never ran; with other != 0 the case n == this[0x2C] (0x08BC0EA4) never held, n was never null (0x08BC0EAC) and the old object was always null (0x08BC0ED0 always branched to 0x08BC0F34), so the release of an old object (0x08BC0ED8-0x08BC0F30) is read from the asm only.
void assign_counted_void(Game &game, u32 self, u32 other) {
    u32 tail_target = 0u;
    u32 tail_object = 0u;
    {
        GT_FRAME(0x10u);
        if (other == 0u) {
            const u32 old = word(game, self + 0x2Cu);
            put(game, self + 0x28u, 0u);
            put(game, self + 0x2Cu, 0u);
            if (old == 0u) return;
            if (atomic_decrement(game, old + 4u) != 1u) return;
            const u32 vtable = word(game, old);
            const u32 function = word(game, vtable + 8u);
            call_address(game, function, {old});
            if (atomic_decrement(game, old + 8u) != 1u) return;
            const u32 weak_vtable = word(game, old);
            tail_target = word(game, weak_vtable + 0xCu);
            tail_object = old;
        } else {
            const u32 first = word(game, other);
            const u32 current = word(game, self + 0x2Cu);
            put(game, self + 0x28u, first);
            const u32 incoming = word(game, other + 4u);
            if (incoming == current) return;
            if (incoming != 0u) {
                                    u32 address = incoming + 4u;
                                    put(game, address, word(game, address) + 1u);
                                }
            const u32 old = word(game, self + 0x2Cu);
            ;  // the delay slot of the test: it runs on both paths
            if (old != 0u) {
                if (atomic_decrement(game, old + 4u) != 1u) {
                    put(game, self + 0x2Cu, incoming);  // the delay slot of the `bnel`: it runs when the branch is taken
                    return;
                }
                const u32 vtable = word(game, old);
                const u32 function = word(game, vtable + 8u);
                call_address(game, function, {old});
                if (atomic_decrement(game, old + 8u) != 1u) {
                    put(game, self + 0x2Cu, incoming);
                    return;
                }
                const u32 weak_vtable = word(game, old);
                const u32 weak_function = word(game, weak_vtable + 0xCu);
                call_address(game, weak_function, {old});
            }
            put(game, self + 0x2Cu, incoming);
            return;
        }
    }
    call_address(game, tail_target, {tail_object});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// string_tree_insert(insert): insert_string_key, insert_string_key_2 (87 instructions, one function twice; the members differ in the insert callee, the row holds it).
//
// func_X(this, key) with `key` a pointer to a string-data pointer t (t[-0xC] its length), a linked structure with the first node at this[8], the header node this + 4 and a node pointer this[0xC] (compared with the last node of the descent)
// and nodes that hold their string-data pointer at +0x10 and two links at +8 and +0xC. With compare(a, b, n) = gt_libc_memcmp (called with the first n = min(lengths) characters; its non-zero answer wins over the length difference):
//   descent: from the first node while the node is non-null, d = compare(t, node text) or, when it is 0, length(t) - length(node text); d < 0 follows the link at +8, otherwise the one at +0xC; the last node visited is `last` (this + 4 for an empty tree);
//   a descent that ended on the link at +8 (and an empty tree) continues at the check with `last` = get_previous_tree_node(last) unless last == this[0xC], in which case insert(this, 0, last, key) is called at once;
//   the check: d = compare(last text, t) or the length difference (last's minus t's); d >= 0 means the key is already there (v0 = last, the flag 0), otherwise insert(this, 0, last, key) gives v0 and the flag is 1.
// The flag is stored as a byte at sp + 0xC and v1 is the whole word read back from there (the three upper bytes are whatever the stack held; the callers that read v1 after the call, at 0x089C7BB4, 0x089FB0F8 and 0x089FB508, store it and read back one byte with lbu); v0 is the node.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS; coverage of both members together, addresses of insert_string_key): the key already present (0x08C01298 branching to 0x08C012BC with the flag 0) never occurred: every compared call inserted.
u64 string_tree_insert(Game &game, u32 self, u32 key, u32 insert) {
    u32 answer = 0u;
    GT_FRAME(0x40u);
    u32 node = word(game, self + 8u);
    u32 last = self + 4u;
    bool check = false;
    if (node != 0u) {
        const u32 text = word(game, key);
        for (;;) {
            const u32 length = word(game, text - 0xCu);
            const u32 node_text = word(game, node + 0x10u);
            const u32 node_length = word(game, node_text - 0xCu);
            const u32 shortest = std::min(length, node_length);
            u32 difference = length - node_length;
            const u32 compared = gt_libc_memcmp(game, text, node_text, shortest);
            if (compared != 0u) difference = compared;
            const bool lower = (difference >> 31) != 0u;
            const u32 next = word(game, node + (lower ? 8u : 0xCu));
            if (next == 0u) {
                last = node;
                check = !lower;
                break;
            }
            node = next;
        }
    }
    u32 result = 0u;
    bool inserted = false;
    if (!check) {
        const u32 marked_node = word(game, self + 0xCu);
        low_word_before(game, marked_node);
        if (last == marked_node) {
            result = call_address(game, insert, {self, 0u, last, key}).v0;
            inserted = true;
        } else {
            node = get_previous_tree_node(game, last);
        }
    } else {
        node = last;
    }
    if (!inserted) {
        const u32 node_text = word(game, node + 0x10u);
        const u32 text = word(game, key);
        const u32 node_length = word(game, node_text - 0xCu);
        const u32 length = word(game, text - 0xCu);
        const u32 shortest = std::min(length, node_length);
        u32 difference = node_length - length;
        const u32 compared = gt_libc_memcmp(game, node_text, text, shortest);
        if (compared != 0u) difference = compared;
        low_word_before(game, 0u);   // the delay slot of the test: it runs on both paths
        if (signed_of(difference) >= 0) {
            result = node;
        } else {
            result = call_address(game, insert, {self, 0u, last, key}).v0;
            inserted = true;
        }
    }
    answer = inserted ? 1u : 0u;
    put8(game, frame.at(0xCu), static_cast<u8>(answer));
    return pair(result, word(game, frame.at(0xCu)));
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// refresh_then(final): func_0898A5F8 and func_0898A7A8 (108 instructions, one function twice; they differ only in the call they end with, the row holds it: func_089660A0 / mWidget_draw_item).
//
// func_X(this, a1), with r = this + 0xF0 and h = the word at D_08CF68E8: when the byte r[0xC4] (this[0x1B4]) is non-zero: r[0xBC] = r[0x40], r[0xC0] = r[0x44] (floats), r[0xC4] = 0, fill_text_draw_record(r, h, this) runs, s = this[0x1E0] (null: gt_core_null_object_check(D_08CA39B4) first)
// is turned into a holder at sp + 4 by copy_string_locked, String_assign(this + 0x1F4, holder) takes it over and the holder's text t (the header at t - 0xC; the shared empty header D_08D74FD0 excepted) is released: exchange_and_add(t - 4, -1) and, when that does not answer a positive value,
// String_free_block(t - 0xC, sp); lay_out_text(h, this[0x1F4], 0, 0, 1) runs, this[0x1EC] = h[0x34] and this[0x1F0] = h[0x38] (floats, h read again each time); when the byte this[0x1E9] is non-zero get_rectangle_by_mode(this, 0, 0, sp + 8, sp + 0xC) fills two floats (x, y) and
// r[0xBC] = (x / this[0x1EC]) * r[0x40] when x < this[0x1EC], r[0xC0] = (y / this[0x1F0]) * r[0x44] when y < this[0x1F0]. Then func_08988F24(this, 1). In every case the function ends with final(this, a1).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS; coverage of both members together, addresses of func_0898A5F8): this[0x1E0] was never null (the assertion call at 0x0898A668), exchange_and_add never answered a non-positive value (String_free_block at 0x0898A6BC never ran) and the byte this[0x1E9] was always 0, so the float part (get_rectangle_by_mode, the two comparisons, divisions and products, 0x0898A700-0x0898A764) is read from the asm only.
u32 refresh_then(Game &game, u32 self, u32 argument, u32 final_call) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    constexpr u32 handle_slot = &g_game_global;
    constexpr u32 empty_body = &g_empty_string_sentinel;
    const u32 region = self + 0xF0u;
    const u32 pending = u8_at(game, region + 0xC4u);
    if (pending != 0u) {
        const float first = float_at(game, region + 0x40u), second = float_at(game, region + 0x44u);
        put8(game, region + 0xC4u, 0u);
        put_float(game, region + 0xBCu, first);
        put_float(game, region + 0xC0u, second);
          // the delay slot of the jal: it runs before the call
        fill_text_draw_record(game, region, word(game, handle_slot), self);
        const u32 source = word(game, self + 0x1E0u);
        GT_LOCAL(u32, holder, 4u);
        if (source == 0u) {
            gt_core_null_object_check(game);
        }
        copy_string_locked(game, address_of(holder), source);
        String_assign(game, self + 0x1F4u, &holder);
        const u32 text = holder;
        const u32 body = text - 0xCu;
        if (body != empty_body) {
            const u32 count = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
            if (!(signed_of(count) > 0)) {
                String_free_block(game, body);
            }
        }
        lay_out_text(game, word(game, handle_slot), word(game, self + 0x1F4u), 0u, 0u, 1u);
        const u32 flag = u8_at(game, self + 0x1E9u);
        float limit = float_at(game, word(game, handle_slot) + 0x34u);
        put_float(game, self + 0x1ECu, limit);
        limit = float_at(game, word(game, handle_slot) + 0x38u);
        put_float(game, self + 0x1F0u, limit);  // the delay slot of the test: it runs on both paths
        if (flag != 0u) {
            get_rectangle_by_mode(game, self, 0u, 0u, &local_8, &local_C);
            float divisor = float_at(game, self + 0x1ECu), value = local_8;
            if (value < divisor) {
                value = value / divisor;
                divisor = float_at(game, region + 0x40u);
                value = hot::psp_mul(value, divisor);
                put_float(game, region + 0xBCu, value);
            }
            divisor = float_at(game, self + 0x1F0u);
            value = local_C;
            if (value < divisor) {
                value = value / divisor;
                divisor = float_at(game, region + 0x44u);
                value = hot::psp_mul(value, divisor);
                put_float(game, region + 0xC0u, value);
            }
        }
        func_08988F24(game, self, 1u);
    }
    return call_address(game, final_call, {self, argument}).v0;
}

} // namespace

GT_FUNCTION(0x0898A5F8u, func_0898A5F8, Word, (Game &game, Ptr<Object_08969B48> self, u32 argument)) {
    return refresh_then(game, self, argument, 0x089660A0u);
}

GT_FUNCTION(0x0898A7A8u, func_0898A7A8, Word, (Game &game, Ptr<Object_08969B48> self, u32 argument)) {
    return refresh_then(game, self, argument, 0x089699D8u);
}

GT_FUNCTION(0x08BD0B30u, assign_counted_reference, Void, (Game &game, Ptr<Object_08BD0B30> self, u32 other)) {
    assign_counted_void(game, self, other);
}

GT_FUNCTION(0x08BD3C90u, assign_counted_reference_3, Void, (Game &game, Ptr<Object_08BD0B30> self, u32 other)) {
    assign_counted_void(game, self, other);
}

GT_FUNCTION(0x08BD80D4u, func_08BD80D4, Void, (Game &game, Ptr<Object_08BD0B30> self, u32 other)) {
    assign_counted_void(game, self, other);
}

GT_FUNCTION(0x08BD8228u, func_08BD8228, Void, (Game &game, Ptr<Object_08BD0B30> self, u32 other)) {
    assign_counted_void(game, self, other);
}

GT_FUNCTION(0x08BE157Cu, func_08BE157C, Void, (Game &game, Ptr<Object_08BD0B30> self, u32 other)) {
    assign_counted_void(game, self, other);
}

GT_FUNCTION(0x08BE17C8u, func_08BE17C8, Void, (Game &game, Ptr<Object_08BD0B30> self, u32 other)) {
    assign_counted_void(game, self, other);
}

GT_FUNCTION(0x08C011A0u, insert_string_key, DoubleWord, (Game &game, Ptr<Object_0896BF44> self, u32 key)) {
    return string_tree_insert(game, self, key, 0x08C01094u);
}

GT_FUNCTION(0x08C0DEF8u, insert_string_key_2, DoubleWord, (Game &game, Ptr<Object_0896BF44> self, u32 key)) {
    return string_tree_insert(game, self, key, 0x08C0DDF8u);
}

} // namespace gt::game
