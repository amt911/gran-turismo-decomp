// Structured rewrites of functions from 08BF6720 on, in address order (each was a register-style body before; same address, same behaviour).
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
    Frame frame(game, 0x10u);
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
GT_FUNCTION(0x08BF6720u, func_08BF6720, Word, (Game &game, u32 binding, u32 base)) {
    return call_bound_chain_151(game, binding, base);
}

// Inserts `value` (a3) into the container (a0) next to `iterator` (a2); a1 forces the flag given to the linker, otherwise the string
// comparison with the iterator's key decides it. Returns the new node.
GT_FUNCTION(0x08BF6E48u, func_08BF6E48, Word, (Game &game, u32 container, u32 flag, u32 iterator, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 header = container + 4u;
    u32 before = 1u;
    if (flag == 0u && iterator != header) {
        before = 0u;
        const u32 text = word(game, value);
        const u32 key = word(game, iterator + 0x10u);
        const u32 length = word(game, text - 0xCu);
        const u32 key_length = word(game, key - 0xCu);
        const u32 shortest = key_length < length ? key_length : length;
        s32 order = signed_of(gt_libc_memcmp(game, text, key, shortest));
        if (order == 0) order = signed_of(length - key_length);
        if (order < 0) before = 1u;
    }
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        func_08B88F44(game, entry, value);
        const u32 counted = word(game, value + 4u);
        put(game, entry + 4u, counted);
        if (counted != 0u) gt_core_object_retain_weak(game, counted);
    }
    func_08B5F2B8(game, before, node, iterator, header);
    put(game, container + 0x14u, word(game, container + 0x14u) + 1u);
    return node;
}

// Two bound member calls: the getter at binding (a1) + 0x14 on the object at a2, then the method at binding + 0x1C on its result,
// which fills `out` (a0). Returns out.
GT_FUNCTION(0x08BF8920u, func_08BF8920, Word, (Game &game, u32 out, u32 binding, u32 base)) {
    Frame frame(game, 0x10u);
    const s32 first_adjust = s32_at(game, binding + 0x18u);
    const u32 first_self = base + static_cast<u32>(first_adjust >> 1);
    const u32 first_function = word(game, binding + 0x14u);
    u32 first_target = first_function;
    if ((first_adjust & 1) != 0) first_target = word(game, word(game, first_self) + first_function);
    const u32 result = call_pointer(game, first_target, {first_self, first_function, base}).v0;

    const s32 second_adjust = s32_at(game, binding + 0x20u);
    const u32 second_self = result + static_cast<u32>(second_adjust >> 1);
    u32 second_target;
    if ((second_adjust & 1) != 0) {
        const u32 offset = word(game, binding + 0x1Cu);
        second_target = word(game, word(game, second_self) + offset);
    } else {
        second_target = word(game, binding + 0x1Cu);
    }
    call_pointer(game, second_target, {out, second_self});
    return out;
}

// Calls the member pointer at a0 + 4 (function) / a0 + 8 (adjustment and virtual flag) on the object at a1, passing a2.
GT_FUNCTION(0x08BF8D48u, func_08BF8D48, Word, (Game &game, u32 binding, u32 base, u32 value)) {
    Frame frame(game, 0x10u);
    const s32 adjust = s32_at(game, binding + 8u);
    const u32 self = base + static_cast<u32>(adjust >> 1);
    u32 target;
    if ((adjust & 1) != 0) {
        const u32 offset = word(game, binding + 4u);
        target = word(game, word(game, self) + offset);
    } else {
        target = word(game, binding + 4u);
    }
    return call_pointer(game, target, {self, value, value, binding}).v0;
}

// Runs 0x08BF8ECC over consecutive runs of a2 8-byte records in [a0, a1); the last, shorter run is a tail call.
GT_FUNCTION(0x08BF8FC0u, func_08BF8FC0, Void, (Game &game, u32 run, u32 last, s32 step)) {
    {
        Frame frame(game, 0x20u);
        while ((signed_of(last - run) >> 3) >= step) {
            const u32 next = run + static_cast<u32>(step) * 8u;
            func_08BF8ECC(game, run, next);
            run = next;
        }
    }
    func_08BF8ECC(game, run, last);
}

// Merges the sorted runs [a0, a1) and [a2, a3) of 8-byte entries {element, order} into t0, by the element's key at +0x134 and then
// by order. Returns the end of the output.
GT_FUNCTION(0x08BF93C8u, func_08BF93C8, Word, (Game &game, u32 first, u32 first_end, u32 second, u32 second_end, u32 out)) {
    if (first != first_end && second != second_end) {
        do {
            const u32 second_element = word(game, second);
            const u32 first_element = word(game, first);
            const s32 second_key = s32_at(game, second_element + 0x134u);
            const s32 first_key = s32_at(game, first_element + 0x134u);
            bool take_second = second_key < first_key;
            if (!take_second && !(first_key < second_key)) take_second = s32_at(game, second + 4u) < s32_at(game, first + 4u);
            if (take_second) {
                const u32 order = word(game, second + 4u);
                second += 8u;
                put(game, out, second_element);
                put(game, out + 4u, order);
            } else {
                const u32 order = word(game, first + 4u);
                put(game, out, first_element);
                first += 8u;
                put(game, out + 4u, order);
            }
            out += 8u;
        } while (first != first_end && second != second_end);
    }
    const s32 first_left = signed_of(first_end - first) >> 3;
    for (s32 index = 0; index < first_left; ++index) {
        const u32 element = word(game, first), order = word(game, first + 4u);
        put(game, out, element);
        first += 8u;
        put(game, out + 4u, order);
        out += 8u;
    }
    const s32 second_left = signed_of(second_end - second) >> 3;
    for (s32 index = 0; index < second_left; ++index) {
        const u32 element = word(game, second), order = word(game, second + 4u);
        put(game, out, element);
        second += 8u;
        put(game, out + 4u, order);
        out += 8u;
    }
    return out;
}

// Merge sort of the 8-byte entries in [a0, a1) with the buffer a2: runs of 7 are sorted first, then merged back and forth.
GT_FUNCTION(0x08BFA07Cu, func_08BFA07C, Void, (Game &game, u32 first, u32 last, u32 buffer)) {
    Frame frame(game, 0x20u);
    const s32 count = signed_of(last - first) >> 3;
    const u32 buffer_end = buffer + static_cast<u32>(count) * 8u;
    func_08BF8FC0(game, first, last, 7u);
    if (count < 8) {
        return;
    }
    u32 step = 7u;
    do {
        func_08BF94D8(game, first, last, buffer, step);
        const u32 doubled = step << 1;
        step <<= 2;
        func_08BF9FAC(game, buffer, buffer_end, first, doubled);
    } while (signed_of(step) < count);
}

// Stable sort of the 8-byte entries in [a0, a1) with the buffer a2 of a3 entries: each half is sorted (recursively while it does not
// fit the buffer) and the two are merged by 0x08BFA3E0.
GT_FUNCTION(0x08BFA640u, func_08BFA640, Void, (Game &game, u32 first, u32 last, u32 buffer, u32 limit)) {
    const s32 half = ((signed_of(last - first) >> 3) + 1) / 2;
    const u32 middle = first + static_cast<u32>(half) * 8u;
    {
        Frame frame(game, 0x20u);
        if (signed_of(limit) < half) {
            func_08BFA640(game, first, middle, buffer, limit);
            func_08BFA640(game, middle, last, buffer, limit);
        } else {
            func_08BFA07C(game, first, middle, buffer);
            func_08BFA07C(game, middle, last, buffer);
        }
    }
    const u32 left = static_cast<u32>(signed_of(middle - first) >> 3);
    const u32 right = static_cast<u32>(signed_of(last - middle) >> 3);
    func_08BFA3E0(game, first, middle, last, left, right, buffer, limit);
}

// In-place stable sort of the 8-byte entries in [a0, a1): short ranges go to 0x08BF8ECC, longer ones are halved, sorted and merged.
GT_FUNCTION(0x08BFA8F8u, func_08BFA8F8, Void, (Game &game, u32 first, u32 last)) {
    const s32 bytes = signed_of(last - first);
    const u32 half_bytes = static_cast<u32>(bytes >> 4) * 8u;
    const u32 middle = first + half_bytes;
    if ((bytes >> 3) < 15) {
        func_08BF8ECC(game, first, last);
        return;
    }
    {
        Frame frame(game, 0x10u);
        func_08BFA8F8(game, first, middle);
        func_08BFA8F8(game, middle, last);
    }
    const u32 left = static_cast<u32>(signed_of(middle - first) >> 3);
    const u32 right = static_cast<u32>(signed_of(last - middle) >> 3);
    func_08BFA724(game, first, middle, last, left, right);
}

// Chains two bound member calls: binding (a0) holds two member pointers, the first applied to the object at a1, the second to its result.
GT_FUNCTION(0x08BFBFA0u, func_08BFBFA0, Word, (Game &game, u32 binding, u32 base)) {
    return call_bound_chain_151(game, binding, base);
}

} // namespace gt::game
