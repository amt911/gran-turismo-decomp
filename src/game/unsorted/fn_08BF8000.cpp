// Functions from 08BF8000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BF8258u, func_08BF8258, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE910;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF8268u, Class_08CCE8C8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE910;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF82A4u, func_08BF82A4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF82B4u, Class_08CCE958_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BF82F0u, func_08BF82F0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEA30;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF8300u, Class_08CCE9E8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEA30;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// Reads a value through two member-function pointers, formats it into a string for a1.
GT_FUNCTION(0x08BF8490u, Class_08CCE958_get_chained_holder_value, Word, (Game &game, Ptr<Object_08BF8490> self, u32 out, Ptr<Object_08BF8490_2> holder)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    const u32 delta = self->delta;
    const u32 base = holder->base;
    const u32 pointer = self->f14;
    const Ptr<Object_08BF8490_object> object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(game, object->method_table + pointer);
    const u32 first = call_pointer(game, method, {object, pointer, base, delta}).v0;
    const u32 second_delta = self->second_delta;
    const Ptr<Object_08BF8490_second> second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(game, second->f0 + self->f1C);
    else
        target = self->f1C;
    const Ptr<u32> value = call_pointer(game, target, {second, first}).v0;
    Holder_copy_3(game, sp, value);
    copy_holder_via_temporary(game, sp + 4u, sp);
    if (out != sp + 4u) gt_core_holder_reset(game, out, word(game, sp + 4u));
    gt_core_holder_destroy(game, sp + 4u);
    return gt_core_holder_destroy(game, sp);
}

// The same pair of member-pointer calls as dispatch_pair, written out: the original sets a1 to the
// word at +0x14 before the first jalr and to the first result before the second, so the callee sees
// those in a1 (dispatch_pair passes only a0 and leaves a1 stale).
GT_FUNCTION(0x08BF863Cu, Class_08CCE958_call_chain_into_holder, Word, (Game &game, u32 result_holder, Ptr<Object_08BF863C_1> pairs, u32 base)) {
    GT_FRAME(0x10u);
    const u32 first_offset = pairs->f18;
    const Ptr<Object_08BF863C_first_object> first_object = base + static_cast<u32>(signed_of(first_offset) >> 1);
    const u32 first_function = pairs->first_function;
    const u32 first_target = (first_offset & 1u) != 0u ? word(game, first_object->method_table + first_function) : first_function;
    const u32 first_result = call_pointer(game, first_target, {first_object, first_function}).v0;
    const u32 second_offset = pairs->second_offset;
    const Ptr<Object_08BF863C_second_object> second_object = first_result + static_cast<u32>(signed_of(second_offset) >> 1);
    const u32 second_function = pairs->second_function;
    const u32 second_target = (second_offset & 1u) != 0u ? word(game, second_object->method_table + second_function) : second_function;
    const Ptr<u32> second_result = call_pointer(game, second_target, {second_object, first_result}).v0;
    Holder_copy_3(game, result_holder, second_result);
    return result_holder;
}

GT_FUNCTION(0x08BF89C0u, mRenderContext_get_pause, Word, (Game &game, Ptr<mRenderContext> self)) {
    return self->pause;
}

GT_FUNCTION(0x08BF89C8u, mRenderContext_set_pause, Void, (Game &game, Ptr<mRenderContext> self, u32 value)) {
    self->pause = value;
}

GT_FUNCTION(0x08BF89D0u, mRenderContext_get_enable, Word, (Game &game, Ptr<mRenderContext> self)) {
    return self->enable;
}

GT_FUNCTION(0x08BF89D8u, mRenderContext_set_enable, Void, (Game &game, Ptr<mRenderContext> self, u32 value)) {
    self->enable = value;
}

GT_FUNCTION(0x08BF89E0u, mRenderContext_get_event_mask, Word, (Game &game, Ptr<mRenderContext> self)) {
    return self->event_mask;
}

GT_FUNCTION(0x08BF89E8u, mRenderContext_set_event_mask, Void, (Game &game, Ptr<mRenderContext> self, u32 value)) {
    self->event_mask = value;
}

GT_FUNCTION(0x08BF89F0u, mRenderContext_get_follow_cursor_x, Word, (Game &game, Ptr<mRenderContext> self)) {
    return self->follow_cursor_x;
}

GT_FUNCTION(0x08BF89F8u, mRenderContext_set_follow_cursor_x, Void, (Game &game, Ptr<mRenderContext> self, u32 value)) {
    self->follow_cursor_x = value;
}

GT_FUNCTION(0x08BF8A00u, mRenderContext_get_follow_cursor_y, Word, (Game &game, Ptr<mRenderContext> self)) {
    return self->follow_cursor_y;
}

GT_FUNCTION(0x08BF8A08u, mRenderContext_set_follow_cursor_y, Void, (Game &game, Ptr<mRenderContext> self, u32 value)) {
    self->follow_cursor_y = value;
}

GT_FUNCTION(0x08BF8A10u, Class_08CCEAA0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEAA0;
    return methods_08CCEAA0;
}

GT_FUNCTION(0x08BF8A20u, Class_08CCEAA0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEAA0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BF8A30u, func_08BF8A30, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BF8A38u, Class_08CCEA78_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEA78;
    destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
}

GT_FUNCTION(0x08BF8A48u, Class_08CCEA78_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEA78;
    {
        GT_FRAME(0x10u);
        destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BF8B04u, Class_08CCEAB8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEAB8;
    destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
}

GT_FUNCTION(0x08BF8B14u, Class_08CCEAB8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEAB8;
    {
        GT_FRAME(0x10u);
        destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BF8B48u, func_08BF8B48, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// func_XXXXXXXX: a1 = a constant, then the jump.
GT_FUNCTION(0x08BF8B58u, func_08BF8B58, Void, (Game &game, u32 ptr)) {
    func_08B64604(game, ptr);
}

GT_FUNCTION(0x08BF8BC4u, func_08BF8BC4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// Class_08CCEA88_call_member_pointer / Class_08CCEAC8_call_member_pointer / Class_08CCF8F8_call_member_pointer(ptmf, this, argument): calls the pointer to member function (see call_member_pointer).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the virtual side of the flag (bit 0 of ptmf[2]) in all three: the function is
// then *(vtable of this + adjustment + ptmf[1]), the load sitting in the delay slot of the j that joins the two sides; the delay slot of the jalr moves a2 into a1 on both,
// and the delay slot of the beqz computes this + adjustment on both.
GT_FUNCTION(0x08BF8BFCu, Class_08CCEA88_call_member_pointer, Word, (Game &game, Ptr<Object_08BF8BFC> ptmf, u32 self, u32 argument)) {
    const u32 tagged = ptmf->tagged;
    const Ptr<Object_08BF8BFC_target_this> target_this = self + static_cast<u32>(static_cast<s32>(tagged) >> 1);
    u32 function;
    if ((tagged & 1u) != 0u) {
        const u32 offset = ptmf->offset;
        function = word(game, target_this->method_table + offset);
    } else {
        function = ptmf->offset;
    }
    GT_FRAME(0x10u);
    return call_pointer(game, function, {target_this, argument}).v0;
}

GT_FUNCTION(0x08BF8C48u, Class_08CCEAC8_call_member_pointer, Word, (Game &game, Ptr<Object_08BF8C48> ptmf, u32 self, u32 argument)) {
    const u32 tagged = ptmf->tagged;
    const Ptr<Object_08BF8C48_target_this> target_this = self + static_cast<u32>(static_cast<s32>(tagged) >> 1);
    u32 function;
    if ((tagged & 1u) != 0u) {
        const u32 offset = ptmf->offset;
        function = word(game, target_this->method_table + offset);
    } else {
        function = ptmf->offset;
    }
    GT_FRAME(0x10u);
    return call_pointer(game, function, {target_this, argument}).v0;
}

GT_FUNCTION(0x08BF8C94u, func_08BF8C94, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8CA0u, func_08BF8CA0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8CA8u, func_08BF8CA8, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8CB4u, func_08BF8CB4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8CBCu, func_08BF8CBC, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8CC8u, func_08BF8CC8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8CD0u, func_08BF8CD0, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8CDCu, func_08BF8CDC, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8CE4u, func_08BF8CE4, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8CF0u, func_08BF8CF0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8CF8u, func_08BF8CF8, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8D04u, func_08BF8D04, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF8D0Cu, func_08BF8D0C, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8D18u, func_08BF8D18, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8D20u, func_08BF8D20, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8D2Cu, func_08BF8D2C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF8D34u, func_08BF8D34, Word, (Game &)) {
    return table_render_context_text;
}

GT_FUNCTION(0x08BF8D40u, func_08BF8D40, Word, (Game &)) {
    return 36u;
}

// Merge the pair (word(object), word(object+4)) into the pairs below object, writing downwards from top_slot. A pair moves up one slot while its
// +0x134 key is below the one being placed (equal keys: the second word decides); the pair goes in the slot it stops at.
GT_FUNCTION(0x08BF8E6Cu, insert_pair_sorted_backward, Void, (Game &game, Ptr<Object_08BF8E6C> top_slot, Ptr<Object_08BF8E6C_1> object)) {
    const Ptr<Object_08BF8E6C_element> first = object->f0;
    const u32 first_tail = object->first_tail;
    Ptr<Object_08BF8E6C> out = top_slot;
    u32 source = top_slot - 8u;
    for (;;) {
        const Ptr<Object_08BF8E6C_element> element = Ptr<Object_08BF8E6C>(source)->element;
        const s32 key_first = static_cast<s32>(first->key);
        const s32 key_element = static_cast<s32>(element->key);
        if (key_first < key_element) {
            // moves
        } else if (key_element < key_first) {
            break;
        } else {
            const u32 source_tail = Ptr<Object_08BF8E6C>(source)->extra;
            if (!(static_cast<s32>(first_tail) < static_cast<s32>(source_tail))) {
                break;
            }
        }
        out->extra = Ptr<Object_08BF8E6C>(source)->extra;
        out->element = element;
        out = source;
        source -= 8u;
    }
    out->element = first;
    out->extra = first_tail;
}

GT_FUNCTION(0x08BF8ECCu, insertion_sort_by_key, Void, (Game &game, Ptr<Object_08BF8ECC> begin, u32 end)) {
    constexpr u32 kKeyOffset = 0x134u;
    GT_FRAME(0x30u);
    if (begin == end) return;
    Ptr<Object_08BF8E6C> current = address_of(begin->f8);
    if (current == end) return;
    u32 distance = current - begin;
    while (current != end) {
        const Ptr<Object_08BF8ECC_object> object = pointer_cast<Object_08BF8ECC_object>(current->element);
        const u32 extra = current->extra;
        const s32 first_key = static_cast<s32>(begin->f0->key);
        const s32 key = static_cast<s32>(object->key);
        bool before_first;
        if (key < first_key) before_first = true;
        else if (first_key < key) before_first = false;
        else before_first = static_cast<s32>(extra) < static_cast<s32>(begin->key);
        if (before_first) {
            const s32 count = static_cast<s32>(distance) >> 3;
            for (s32 i = 0; i < count; ++i) {
                const Ptr<Object_08BF8ECC_from> from = current - 8u * static_cast<u32>(i + 1);
                const Ptr<Object_08BF8ECC_to> to = current - 8u * static_cast<u32>(i);
                to->f0 = from->f0;
                to->f4 = from->f4;
            }
            begin->key = extra;
            begin->f0 = object;
        } else {
            put(game, frame.at(4u), extra);
            put(game, frame.at(0u), object);
            insert_pair_sorted_backward(game, current, frame.at(0u));
        }
        ++current;
        distance += 8u;
    }
}

GT_FUNCTION(0x08BF9044u, func_08BF9044, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BF9054u, erase_slot_vector_word_range, Void, (Game &game, Ptr<Object_08BF9054> vec, Ptr<u8> first, Ptr<u8> last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = vec->end - last;
    GT_FRAME(0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08BF9044(game, tail + first, vec->end);
    vec->end = vec->end - bytes;
}

GT_FUNCTION(0x08BF919Cu, func_08BF919C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BF91D8u, func_08BF91D8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// fill_n_pairs_3(dest, count, src): count times, the two words at src are copied to dest (a null dest skipped), dest advancing 8 each time; v0 = the
// first of those words when a copy happened.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count == 0 (returns with v0 untouched), and a null dest (skipped, v0 untouched).
GT_FUNCTION(0x08BF9240u, fill_n_pairs_3, Void, (Game &game, Ptr<Object_08BF9240> destination, u32 count, Ptr<Object_08BF9240_2> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (destination != 0u) {
            const u32 first = source->f0;
            const u32 second = source->f4;
            destination->f0 = first;
            destination->f4 = second;
        }
        ++destination;
    } while (count != done);
}

// 0x08BF930C: copies a1 pairs of words from a2 to a0, skipping the write when a0 is 0; v0 = the last word
// copied, unchanged when every destination was skipped (a1 <= 0 returns at once).
GT_FUNCTION(0x08BF930Cu, copy_n_pairs, Void, (Game &game, Ptr<Object_08BF930C> destination, u32 count, Ptr<Object_08BF8FC0_1> source)) {
    if (static_cast<s32>(count) <= 0) return;
    u32 copied = 0u;
    do {
        ++copied;
        if (destination != 0u) {
            const Ptr<Object_08BF930C_first> first = source->f0;
            destination->f0 = first;
            destination->f4 = source->f4;
        }
        ++destination;
    } while (count != copied);
}

// Merge step over 8-byte elements in [a0, a1) with half-size a3 (two runs of a3 * 2 elements are merged by 0x08BF93C8 in blocks of
// 16 * a3 bytes); the last piece is merged with the shorter of the leftover and a3. a2 is passed through 0x08BF93C8 as the
// previous result, as the asm does (t0). Returns the last call's v0.
GT_FUNCTION(0x08BF94D8u, merge_sorted_run_pass, Void, (Game &game, Ptr<Object_08BF8FC0> base, Ptr<Object_08BF8FC0_1> end, Ptr<Object_08BF93C8_4> carry, u32 half)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = half;
    const s32 pair_value = static_cast<s32>(half << 1);
    s32 count = static_cast<s32>(end - base) >> 3;
    u32 pos = base;
    while (count >= pair_value) {
        const Ptr<Object_08BF93C8_1> middle = pos + (half << 3);
        carry = merge_sorted_runs(game, pos, middle, middle, pos + (half << 4), carry);
        pos += half << 4;
        count = static_cast<s32>(end - pos) >> 3;
    }
    const bool half_is_shorter = static_cast<s32>(half) < count;
    local_0 = static_cast<u32>(count);
    const u32 span = half_is_shorter ? half : static_cast<u32>(count);
    local_10 = span;
    merge_sorted_runs(game, pos, pos + (span << 3), pos + (span << 3), end, carry);
}

// Swaps the 8-byte elements of [a0, a1) with those at a2; answers the end of the second range.
GT_FUNCTION(0x08BF95B0u, swap_pair_ranges, Void, (Game &game, Ptr<Object_08BF95B0> first, Ptr<Object_08BF95B0_1> last, Ptr<Object_08BF95B0_1> other)) {
    if (last != first) {
        do {
            const u32 other_low = other->low;
            const u32 other_high = other->high;
            const u32 high = first->high;
            const u32 low = first->low;
            first->high = other_high;
            first->low = other_low;
            ++first;
            other->high = high;
            other->low = low;
            ++other;
        } while (first != last);
    }
}

// ---- the member-only destructors ----
GT_FUNCTION(0x08BF97A4u, Class_08CCED68_destroy, Void, (Game &game, Ptr<Object_08BF97A4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CCED68;
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
}

// ---- 0x08BF97DC ----
// vtable 0x08CCED68 at +0; the member at +0x1C is destroyed, then 0x089FD82C(this) and 0x08B64654(this).
GT_FUNCTION(0x08BF97DCu, Class_08CCED68_destroy_and_free, Void, (Game &game, Ptr<Object_08BF97A4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CCED68;
        gt_core_holder_destroy(game, address_of(self->holder));
        destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BF9B6Cu, erase_render_page_word_range, Void, (Game &game, Ptr<Object_08BF9B6C> vec, Ptr<u8> first, Ptr<u8> last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = vec->end - last;
    GT_FRAME(0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08BF91D8(game, tail + first, vec->end);
    vec->end -= bytes;
}

GT_FUNCTION(0x08BF9BECu, func_08BF9BEC, DoubleWord, (Game &game, Ptr<Object_08BF9BEC> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF9ECCu, func_08BF9ECC, Word, (Game &game, Ptr<Object_08BF93C8_4> first, Ptr<Object_08BF9C34_1> first_end, Ptr<Object_08BF9ECC_2> second, u32 second_end, Ptr<Object_08BF9ECC_4> out)) {
    return merge_sorted_runs_2(game, first, first_end, second, second_end, out);
}

// Lower-bound search over the 8-byte entries {object, second key} from `first` up to `end`. An entry is before the key when word(object+0x134)
// is below the key object's, or equal and its +4 word is not above the key's +4 word. Returns the first entry that is not before
// (`first` when there is no entry).
GT_FUNCTION(0x08BFA300u, find_upper_bound_2, Word, (Game &game, Ptr<Object_08BFA300> first, u32 end, Ptr<Object_08BF8FC0_1> sought)) {
    Ptr<Object_08BFA300> entry = first;
    s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((end - entry)) >> 3));
    if (count > 0) {
        const s32 sought_key = static_cast<s32>(sought->f0->f134);
        const s32 sought_second = static_cast<s32>(sought->f4);
        while (count > 0) {
            const s32 half = count >> 1;
            const u32 middle = entry + (static_cast<u32>(half) << 3);
            const s32 middle_key = static_cast<s32>(word(game, word(game, middle) + 0x134u));
            bool before = middle_key < sought_key;
            if (!before && middle_key == sought_key) before = !(sought_second < static_cast<s32>(word(game, middle + 4u)));
            if (before) {
                entry = middle + 8u;
                count = count - half - 1;
            } else {
                count = half;
            }
        }
    }
    return entry;
}

// Lower-bound search over the 8-byte entries {object, second key} from `first` up to `end`. An entry is before the key when word(object+0x134)
// is below the key object's, or equal and its +4 word is below the key's +4 word. Returns the first entry that is not before
// (`first` when there is no entry).
GT_FUNCTION(0x08BFA370u, lower_bound_object_key_order, Word, (Game &game, Ptr<Object_08BFA370> first, u32 end, Ptr<Object_08BF8FC0_1> sought)) {
    Ptr<Object_08BFA370> entry = first;
    s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((end - entry)) >> 3));
    if (count > 0) {
        const s32 sought_key = static_cast<s32>(sought->f0->f134);
        const s32 sought_second = static_cast<s32>(sought->f4);
        while (count > 0) {
            const s32 half = count >> 1;
            const u32 middle = entry + (static_cast<u32>(half) << 3);
            const s32 middle_key = static_cast<s32>(word(game, word(game, middle) + 0x134u));
            bool before = middle_key < sought_key;
            if (!before && middle_key == sought_key) before = static_cast<s32>(word(game, middle + 4u)) < sought_second;
            if (before) {
                entry = middle + 8u;
                count = count - half - 1;
            } else {
                count = half;
            }
        }
    }
    return entry;
}

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer (size elements): a half
// that fits is parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated, the left side merged by
// recursion and the right side by going round again.
GT_FUNCTION(0x08BFA3E0u, merge_adjacent_runs_adaptive, Void, (Game &game, Ptr<Object_08BF8FC0_1> first, Ptr<Object_08BF8FC0_1> middle, u32 last, u32 len1, u32 len2, Ptr<Object_08BF93C8_4> buffer, u32 size)) {
    s32 left_length = signed_of(len1);
    s32 right_length = signed_of(len2);
    for (;;) {
        GT_FRAME(0x40u);
        GT_LOCAL(u32, local_0, 0u);
        GT_LOCAL(u32, local_4, 4u);
        local_4 = last;
        if (right_length < left_length) {
            if (signed_of(size) >= right_length) {
                Ptr<Object_08BF93C8_4> parked_end = buffer;
                const s32 count = signed_of(last - middle) >> 3;
                for (s32 i = 0; i < count; ++i, ++parked_end) {
                    const u32 low = word(game, middle + i * 8u);
                    const u32 high = word(game, middle + i * 8u + 4u);
                    parked_end->elements[0u].f0 = low;
                    parked_end->elements[0u].f4 = high;
                }
                const Ptr<Object_08BF9C34_4> end = local_4;
                frame.close();
                merge_ranges_backward(game, first, pointer_cast<Object_08BF9C34_1>(middle), buffer, address_of(parked_end->elements[0u]), end);
                return;
            }
        } else if (signed_of(size) >= left_length) {
            Ptr<Object_08BF93C8_4> parked_end = buffer;
            const s32 count = signed_of(middle - first) >> 3;
            for (s32 i = 0; i < count; ++i, ++parked_end) {
                const u32 low = word(game, first + i * 8u);
                const u32 high = word(game, first + i * 8u + 4u);
                parked_end->elements[0u].f0 = low;
                parked_end->elements[0u].f4 = high;
            }
            const u32 end = local_4;
            frame.close();
            merge_sorted_ranges(game, buffer, address_of(parked_end->elements[0u]), middle, end, first);
            return;
        }
        u32 first_cut;
        s32 first_half;
        s32 second_half;
        if (right_length < left_length) {
            first_half = left_length / 2;
            first_cut = first + first_half * 8u;
            const u32 found = lower_bound_object_key_order(game, pointer_cast<Object_08BFA370>(middle), local_4, first_cut);
            local_0 = found;
            second_half = signed_of(found - middle) >> 3;
        } else {
            second_half = right_length / 2;
            const Ptr<Object_08BF8FC0_1> cut = middle + second_half * 8u;
            local_0 = cut;
            first_cut = find_upper_bound_2(game, pointer_cast<Object_08BFA300>(first), middle, cut);
            first_half = signed_of(first_cut - first) >> 3;
        }
        const Ptr<Object_08BF8FC0_1> new_middle = rotate_with_buffer(game, first_cut, middle, local_0, left_length - first_half, second_half, buffer, size);
        merge_adjacent_runs_adaptive(game, first, first_cut, new_middle, first_half, second_half, buffer, size);
        // The right side: the original jumps back to its own entry.
        first = new_middle;
        middle = local_0;
        last = local_4;
        left_length -= first_half;
        right_length -= second_half;
    }
}

// Inserts the word at `source` before `position` in the vector of words `self` (first +0, end +4, capacity end +8).
// With room left the tail moves up one place; without, the words go to a new block of twice the size.
GT_FUNCTION(0x08BFAA94u, insert_word_into_vector, Word, (Game &game, Ptr<Object_08BFAA94> self, Ptr<Object_08BFAA94_1> position, Ptr<Object_08BFAA94_2> source)) {
    GT_FRAME(0x30u);
    Ptr<Object_08BFAA94_end> end = self->end;
    if (end != self->f8) {
        if (end != 0u) {
            end->f0 = word(game, end - 4u);
            end = self->end;
        }
        self->end = end + 4u;
        const u32 bytes = (end - 4u - position) & ~3u;
        const u32 value = source->f0;
        const u32 left = gt_libc_memmove(game, end - bytes, pointer_cast<u8>(position), bytes);
        position->f0 = value;
        return left;
    }
    u32 count = static_cast<u32>(signed_of(end - self->f0) >> 2);
    if (count == 0x3FFFFFFFu) count = static_cast<u32>(throw_length_error(game, text_08CA5140));
    u32 size = 4u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        size = doubled < count ? 0xFFFFFFFCu : doubled << 2;
    }
    const u32 block = allocate_memory(game, size, 4u);
    const Ptr<Object_08BFAA94_slot> slot = copy_words_for_vector_growth(game, self->f0, position, block);
    if (slot != 0u) slot->f0 = source->f0;
    const Ptr<Object_08BFAA94_end> new_end = copy_words_for_vector_growth(game, position, self->end, slot + 4u);
    func_08BF9044(game, self->f0, self->end);
    const u32 first = self->f0;
    if (first != 0u) free_memory(game, first);
    const u32 capacity_end = block + size;
    self->f8 = capacity_end;
    self->end = new_end;
    self->f0 = block;
    return capacity_end;
}

GT_FUNCTION(0x08BFABF4u, func_08BFABF4, Word, (Game &game, Ptr<Object_08BF8D48> self)) {
    self->method_table = methods_08CCEAA0;
    return methods_08CCEAA0;
}

GT_FUNCTION(0x08BFAC04u, func_08BFAC04, Void, (Game &game, Ptr<Object_08BF8D48> self)) {
    self->method_table = methods_08CCEAA0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BFAC14u, func_08BFAC14, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEAA0;
    return methods_08CCEAA0;
}

GT_FUNCTION(0x08BFAC24u, func_08BFAC24, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEAA0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BFAC34u, func_08BFAC34, Word, (Game &game, Ptr<Object_08BF8BFC> self)) {
    self->method_table = methods_08CCEAA0;
    return methods_08CCEAA0;
}

GT_FUNCTION(0x08BFAC44u, func_08BFAC44, Void, (Game &game, Ptr<Object_08BF8BFC> self)) {
    self->method_table = methods_08CCEAA0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BFAC54u, func_08BFAC54, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFAC64u, Class_08CCEC90_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFACA0u, func_08BFACA0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFACB0u, Class_08CCEC00_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFACECu, func_08BFACEC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFACFCu, Class_08CCEBB8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BFAD38u, func_08BFAD38, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFAD48u, Class_08CCEB70_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// Puts a holder of `object` in the argument holder, has the object at +0x1C fill a result holder through its virtual call, then returns
// what the virtual call on the held result returns.
GT_FUNCTION(0x08BFAD84u, call_method_with_held_object, Word, (Game &game, Ptr<Object_08BFAD84> self, u32 object)) {
    GT_FRAME(0x30u);
    const u32 object_slot = frame.at(0u);
    const Ptr<u32> temporary_holder = object_slot + 4u;
    const Ptr<u32> argument_holder = object_slot + 8u;
    const Ptr<u32> result_holder = object_slot + 0xCu;
    Holder_make_empty(game, argument_holder);
    put(game, object_slot, object);
    Holder_copy_2(game, temporary_holder, object_slot);
    if (argument_holder != temporary_holder) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(argument_holder), word(game, object_slot + 4u));
    }
    gt_core_holder_destroy(game, temporary_holder);
    Holder_make_empty(game, result_holder);
    const u32 target = self->target;
    if (target == 0u) gt_core_null_object_check(game);
    call_slot(game, target, 0xCCu, {target, result_holder, 1u, argument_holder});
    const Ptr<Object_08BFAD84_owner> owner = word(game, object_slot + 0xCu);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 returned = call_pointer(game, owner->f0->f30, {owner}).v0;
    gt_core_holder_destroy(game, result_holder);
    gt_core_holder_destroy(game, argument_holder);
    return returned;
}

GT_FUNCTION(0x08BFB644u, func_08BFB644, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08BFB644_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8C7BC;
    const u32 static_lo = method_08C8C7B8[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BFB53C(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

} // namespace gt::game
