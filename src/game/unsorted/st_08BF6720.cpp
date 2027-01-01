// Structured rewrites of functions from 08BF6720 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the member pointer at binding + 0x14 on `base`, then the one at binding + 0x1C on what the first call returned. A member
// pointer is {function or vtable offset, this adjustment << 1 | virtual flag}.
static u32 call_bound_chain_151(Game &game, u32 binding, u32 base) {
    GT_FRAME(0x10u);
    const s32 first_adjust = s32_at(game, binding + 0x18u);
    const u32 first_function = word(game, binding + 0x14u);
    const u32 first_self = base + static_cast<u32>(first_adjust >> 1);
    u32 first_target = first_function;
    u32 slot = 0u;
    if ((first_adjust & 1) != 0) {
        slot = word(game, first_self) + first_function;
        first_target = word(game, slot);
    }
    low_word_before(game, slot);
    const u32 result = call_address(game, first_target, {first_self, base, first_function, first_target}).v0;

    const s32 second_adjust = s32_at(game, binding + 0x20u);
    const u32 second_self = result + static_cast<u32>(second_adjust >> 1);
    u32 second_target;
    if ((second_adjust & 1) != 0) {
        const u32 offset = word(game, binding + 0x1Cu);
        second_target = word(game, word(game, second_self) + offset);
    } else {
        second_target = word(game, binding + 0x1Cu);
    }
    return call_pointer(game, second_target, {second_self, result}).v0;
}

// Chains two bound member calls: binding (a0) holds two member pointers, the first applied to the object at a1, the second to its result.
GT_FUNCTION(0x08BF6720u, Class_08CCE880_call_bound_member_chain, Word, (Game &game, Ptr<Object_08BF6720> binding, u32 base)) {
    return call_bound_chain_151(game, binding, base);
}

// Inserts `value` (a3) into the container (a0) next to `iterator` (a2); a1 forces the flag given to the linker, otherwise the string
// comparison with the iterator's key decides it. Returns the new node.
GT_FUNCTION(0x08BF6E48u, insert_tree_node_by_string, Word, (Game &game, Ptr<Object_08BF6E48> container, u32 flag, Ptr<Object_08BF6E48_2> iterator, Ptr<Object_08BF6E48_3> value)) {
    GT_FRAME(0x30u);
    const u32 header = container + 4u;
    u32 before = 1u;
    if (flag == 0u && iterator != header) {
        before = 0u;
        const Ptr<Object_08838DA8_1> text = value->f0;
        const Ptr<Object_08838DA8_1> key = iterator->f10;
        const u32 length = word(game, text - 0xCu);
        const u32 key_length = word(game, key - 0xCu);
        const u32 shortest = key_length < length ? key_length : length;
        s32 order = signed_of(gt_libc_memcmp(game, text, key, shortest));
        if (order == 0) order = signed_of(length - key_length);
        if (order < 0) before = 1u;
    }
    const Ptr<Object_08BF6E48_result> node = allocate_memory(game, 0x18u, 4u);
    const Ptr<Object_08BF6E48_entry> entry = address_of(node->f10);
    if (entry != 0u) {
        String_copy(game, pointer_cast<Object_08B88F44>(entry), address_of(value->f0));
        const u32 counted = value->count;
        entry->count = counted;
        if (counted != 0u) gt_core_object_retain_weak(game, counted);
    }
    tree_insert_and_rebalance(game, before, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(iterator), header);
    container->node_count += 1u;
    return node;
}

// Two bound member calls: the getter at binding (a1) + 0x14 on the object at a2, then the method at binding + 0x1C on its result,
// which fills `out` (a0). Returns out.
GT_FUNCTION(0x08BF8920u, Class_08CCE8C8_call_chain_into_output, Word, (Game &game, u32 out, Ptr<Object_08BF8920_1> binding, u32 base)) {
    GT_FRAME(0x10u);
    const s32 first_adjust = binding->first_adjust;
    const Ptr<Object_08BF8920_first_self> first_self = base + static_cast<u32>(first_adjust >> 1);
    const u32 first_function = binding->f14;
    u32 first_target = first_function;
    if ((first_adjust & 1) != 0) first_target = word(game, first_self->method_table + first_function);
    const u32 result = call_pointer(game, first_target, {first_self, first_function, base}).v0;

    const s32 second_adjust = binding->second_adjust;
    const Ptr<Object_08BF8920_second_self> second_self = result + static_cast<u32>(second_adjust >> 1);
    u32 second_target;
    if ((second_adjust & 1) != 0) {
        const u32 offset = binding->offset;
        second_target = word(game, second_self->method_table + offset);
    } else {
        second_target = binding->offset;
    }
    call_pointer(game, second_target, {out, second_self});
    return out;
}

// Calls the member pointer at a0 + 4 (function) / a0 + 8 (adjustment and virtual flag) on the object at a1, passing a2.
GT_FUNCTION(0x08BF8D48u, Class_08CCED78_call_bound_member, Word, (Game &game, Ptr<Object_08BF8D48> binding, u32 base, u32 value)) {
    GT_FRAME(0x10u);
    const s32 adjust = signed_of(binding->adjust);
    const Ptr<Object_08BF8D48_self> self = base + static_cast<u32>(adjust >> 1);
    u32 target;
    if ((adjust & 1) != 0) {
        const u32 offset = binding->offset;
        target = word(game, self->method_table + offset);
    } else {
        target = binding->offset;
    }
    return call_pointer(game, target, {self, value, value, binding}).v0;
}

// Runs 0x08BF8ECC over consecutive runs of a2 8-byte records in [a0, a1); the last, shorter run is a tail call.
GT_FUNCTION(0x08BF8FC0u, insertion_sort_runs, Void, (Game &game, Ptr<Object_08BF8FC0> run, Ptr<Object_08BF8FC0_1> last, s32 step)) {
    {
        GT_FRAME(0x20u);
        while ((signed_of(last - run) >> 3) >= step) {
            const Ptr<Object_08BF8FC0> next = run + static_cast<u32>(step) * 8u;
            insertion_sort_by_key(game, pointer_cast<Object_08BF8ECC>(run), next);
            run = next;
        }
    }
    insertion_sort_by_key(game, pointer_cast<Object_08BF8ECC>(run), last);
}

// Merges the sorted runs [a0, a1) and [a2, a3) of 8-byte entries {element, order} into t0, by the element's key at +0x134 and then
// by order. Returns the end of the output.
GT_FUNCTION(0x08BF93C8u, merge_sorted_runs, Word, (Game &game, Ptr<Object_08BF93C8> first, Ptr<Object_08BF93C8_1> first_end, Ptr<Object_08BF93C8_1> second, Ptr<Object_08BF8FC0_1> second_end, Ptr<Object_08BF93C8_4> out)) {
    if (first != first_end && second != second_end) {
        do {
            const Ptr<Object_08BF93C8_second_element> second_element = second->element;
            const Ptr<Object_08BF93C8_first_element> first_element = first->element;
            const s32 second_key = second_element->key;
            const s32 first_key = first_element->key;
            bool take_second = second_key < first_key;
            if (!take_second && !(first_key < second_key)) take_second = signed_of(second->tie_key) < signed_of(first->f4);
            if (take_second) {
                const u32 order = second->tie_key;
                ++second;
                out->elements[0u].f0 = second_element;
                out->elements[0u].f4 = order;
            } else {
                const u32 order = first->f4;
                out->elements[0u].f0 = first_element;
                ++first;
                out->elements[0u].f4 = order;
            }
            ++out;
        } while (first != first_end && second != second_end);
    }
    const s32 first_left = signed_of(first_end - first) >> 3;
    for (s32 index = 0; index < first_left; ++index) {
        const u32 element = first->element;
        const u32 order = first->f4;
        out->elements[0u].f0 = element;
        ++first;
        out->elements[0u].f4 = order;
        ++out;
    }
    const s32 second_left = signed_of(second_end - second) >> 3;
    for (s32 index = 0; index < second_left; ++index) {
        const u32 element = second->element;
        const u32 order = second->tie_key;
        out->elements[0u].f0 = element;
        ++second;
        out->elements[0u].f4 = order;
        ++out;
    }
    return out;
}

// Merge sort of the 8-byte entries in [a0, a1) with the buffer a2: runs of 7 are sorted first, then merged back and forth.
GT_FUNCTION(0x08BFA07Cu, merge_sort_with_buffer, Void, (Game &game, Ptr<Object_08BF8FC0> first, Ptr<Object_08BF8FC0_1> last, Ptr<Object_08BF93C8_4> buffer)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(last - first) >> 3;
    const Ptr<Object_08BF9C34_1> buffer_end = address_of(buffer->elements[count]);
    insertion_sort_runs(game, first, last, 7u);
    if (count < 8) {
        return;
    }
    u32 step = 7u;
    do {
        merge_sorted_run_pass(game, first, last, buffer, step);
        const u32 doubled = step << 1;
        step <<= 2;
        run_merge_sort_pass(game, buffer, buffer_end, pointer_cast<Object_08BF9ECC_4>(first), doubled);
    } while (signed_of(step) < count);
}

// Stable sort of the 8-byte entries in [a0, a1) with the buffer a2 of a3 entries: each half is sorted (recursively while it does not
// fit the buffer) and the two are merged by 0x08BFA3E0.
GT_FUNCTION(0x08BFA640u, stable_sort_with_buffer, Void, (Game &game, Ptr<Object_08BF8FC0_1> first, Ptr<Object_08BF8FC0_1> last, Ptr<Object_08BF93C8_4> buffer, u32 limit)) {
    const s32 half = ((signed_of(last - first) >> 3) + 1) / 2;
    const Ptr<Object_08BF8FC0_1> middle = first + static_cast<u32>(half) * 8u;
    {
        GT_FRAME(0x20u);
        if (signed_of(limit) < half) {
            stable_sort_with_buffer(game, first, middle, buffer, limit);
            stable_sort_with_buffer(game, middle, last, buffer, limit);
        } else {
            merge_sort_with_buffer(game, pointer_cast<Object_08BF8FC0>(first), middle, buffer);
            merge_sort_with_buffer(game, pointer_cast<Object_08BF8FC0>(middle), last, buffer);
        }
    }
    const u32 left = static_cast<u32>(signed_of(middle - first) >> 3);
    const u32 right = static_cast<u32>(signed_of(last - middle) >> 3);
    merge_adjacent_runs_adaptive(game, first, middle, last, left, right, buffer, limit);
}

// In-place stable sort of the 8-byte entries in [a0, a1): short ranges go to 0x08BF8ECC, longer ones are halved, sorted and merged.
GT_FUNCTION(0x08BFA8F8u, stable_sort_in_place, Void, (Game &game, Ptr<Object_08BF8FC0_1> first, Ptr<Object_08BF8FC0_1> last)) {
    const s32 bytes = signed_of(last - first);
    const u32 half_bytes = static_cast<u32>(bytes >> 4) * 8u;
    const Ptr<Object_08BF8FC0_1> middle = first + half_bytes;
    if ((bytes >> 3) < 15) {
        insertion_sort_by_key(game, pointer_cast<Object_08BF8ECC>(first), last);
        return;
    }
    {
        GT_FRAME(0x10u);
        stable_sort_in_place(game, first, middle);
        stable_sort_in_place(game, middle, last);
    }
    const u32 left = static_cast<u32>(signed_of(middle - first) >> 3);
    const u32 right = static_cast<u32>(signed_of(last - middle) >> 3);
    merge_without_buffer(game, first, middle, last, left, right);
}

// Chains two bound member calls: binding (a0) holds two member pointers, the first applied to the object at a1, the second to its result.
GT_FUNCTION(0x08BFBFA0u, Class_08CCEC90_call_member_chain, Word, (Game &game, Ptr<Object_08BF6720> binding, u32 base)) {
    return call_bound_chain_151(game, binding, base);
}

} // namespace gt::game
