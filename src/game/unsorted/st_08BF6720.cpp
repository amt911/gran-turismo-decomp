// Structured rewrites of functions from 08BF6720 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF6720 {

using namespace gt::game::structured;

namespace {

// Calls the member pointer at binding + 0x14 on `base`, then the one at binding + 0x1C on what the first call returned. A member
// pointer is {function or vtable offset, this adjustment << 1 | virtual flag}.
static void call_bound_chain_151(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 first_adjust = s32_at(rt, binding + 0x18u);
    const u32 first_function = word(rt, binding + 0x14u);
    const u32 first_self = base + static_cast<u32>(first_adjust >> 1);
    u32 first_target = first_function;
    u32 slot = 0u;
    if ((first_adjust & 1) != 0) {
        slot = word(rt, first_self) + first_function;
        first_target = word(rt, slot);
    }
    give(ctx, slot);
    const u32 result = call(rt, ctx, first_target, {first_self, base, first_function, first_target});

    const s32 second_adjust = s32_at(rt, binding + 0x20u);
    const u32 second_self = result + static_cast<u32>(second_adjust >> 1);
    u32 second_target;
    if ((second_adjust & 1) != 0) {
        const u32 offset = word(rt, binding + 0x1Cu);
        second_target = word(rt, word(rt, second_self) + offset);
    } else {
        second_target = word(rt, binding + 0x1Cu);
    }
    call_pointer(rt, ctx, second_target, {second_self, result});
}

} // namespace

// Chains two bound member calls: binding (a0) holds two member pointers, the first applied to the object at a1, the second to its result.
void func_08BF6720(Runtime &rt, AllegrexContext &ctx) {
    call_bound_chain_151(rt, ctx);
}

// Inserts `value` (a3) into the container (a0) next to `iterator` (a2); a1 forces the flag given to the linker, otherwise the string
// comparison with the iterator's key decides it. Returns the new node.
void func_08BF6E48(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 iterator = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = container + 4u;
    u32 before = 1u;
    if (flag == 0u && iterator != header) {
        before = 0u;
        const u32 text = word(rt, value);
        const u32 key = word(rt, iterator + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 key_length = word(rt, key - 0xCu);
        const u32 shortest = key_length < length ? key_length : length;
        s32 order = signed_of(call(rt, ctx, guest::memcmp, {text, key, shortest}));
        if (order == 0) order = signed_of(length - key_length);
        if (order < 0) before = 1u;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        call(rt, ctx, 0x08B88F44u, {entry, value});
        const u32 counted = word(rt, value + 4u);
        put(rt, entry + 4u, counted);
        if (counted != 0u) call(rt, ctx, guest::object_retain_weak, {counted});
    }
    call(rt, ctx, 0x08B5F2B8u, {before, node, iterator, header});
    put(rt, container + 0x14u, word(rt, container + 0x14u) + 1u);
    give(ctx, node);
}

// Two bound member calls: the getter at binding (a1) + 0x14 on the object at a2, then the method at binding + 0x1C on its result,
// which fills `out` (a0). Returns out.
void func_08BF8920(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 binding = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const s32 first_adjust = s32_at(rt, binding + 0x18u);
    const u32 first_self = base + static_cast<u32>(first_adjust >> 1);
    const u32 first_function = word(rt, binding + 0x14u);
    u32 first_target = first_function;
    if ((first_adjust & 1) != 0) first_target = word(rt, word(rt, first_self) + first_function);
    const u32 result = call_pointer(rt, ctx, first_target, {first_self, first_function, base});

    const s32 second_adjust = s32_at(rt, binding + 0x20u);
    const u32 second_self = result + static_cast<u32>(second_adjust >> 1);
    u32 second_target;
    if ((second_adjust & 1) != 0) {
        const u32 offset = word(rt, binding + 0x1Cu);
        second_target = word(rt, word(rt, second_self) + offset);
    } else {
        second_target = word(rt, binding + 0x1Cu);
    }
    call_pointer(rt, ctx, second_target, {out, second_self});
    give(ctx, out);
}

// Calls the member pointer at a0 + 4 (function) / a0 + 8 (adjustment and virtual flag) on the object at a1, passing a2.
void func_08BF8D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const s32 adjust = s32_at(rt, binding + 8u);
    const u32 self = base + static_cast<u32>(adjust >> 1);
    u32 target;
    if ((adjust & 1) != 0) {
        const u32 offset = word(rt, binding + 4u);
        target = word(rt, word(rt, self) + offset);
    } else {
        target = word(rt, binding + 4u);
    }
    call_pointer(rt, ctx, target, {self, value, value, binding});
}

// Runs 0x08BF8ECC over consecutive runs of a2 8-byte records in [a0, a1); the last, shorter run is a tail call.
void func_08BF8FC0(Runtime &rt, AllegrexContext &ctx) {
    u32 run = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const s32 step = signed_of(argument(ctx, 2));
    {
        GuestFrame frame(ctx, 0x20u);
        while ((signed_of(last - run) >> 3) >= step) {
            const u32 next = run + static_cast<u32>(step) * 8u;
            give(ctx, 0u);
            call(rt, ctx, 0x08BF8ECCu, {run, next, next});
            run = next;
        }
    }
    give(ctx, 1u);
    tail_call(ctx, 0x08BF8ECCu, {run, last, run});
}

// Merges the sorted runs [a0, a1) and [a2, a3) of 8-byte entries {element, order} into t0, by the element's key at +0x134 and then
// by order. Returns the end of the output.
void func_08BF93C8(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    const u32 first_end = argument(ctx, 1);
    u32 second = argument(ctx, 2);
    const u32 second_end = argument(ctx, 3);
    u32 out = argument(ctx, 4);
    if (first != first_end && second != second_end) {
        do {
            const u32 second_element = word(rt, second);
            const u32 first_element = word(rt, first);
            const s32 second_key = s32_at(rt, second_element + 0x134u);
            const s32 first_key = s32_at(rt, first_element + 0x134u);
            bool take_second = second_key < first_key;
            if (!take_second && !(first_key < second_key)) take_second = s32_at(rt, second + 4u) < s32_at(rt, first + 4u);
            if (take_second) {
                const u32 order = word(rt, second + 4u);
                second += 8u;
                put(rt, out, second_element);
                put(rt, out + 4u, order);
            } else {
                const u32 order = word(rt, first + 4u);
                put(rt, out, first_element);
                first += 8u;
                put(rt, out + 4u, order);
            }
            out += 8u;
        } while (first != first_end && second != second_end);
    }
    const s32 first_left = signed_of(first_end - first) >> 3;
    for (s32 index = 0; index < first_left; ++index) {
        const u32 element = word(rt, first), order = word(rt, first + 4u);
        put(rt, out, element);
        first += 8u;
        put(rt, out + 4u, order);
        out += 8u;
    }
    const s32 second_left = signed_of(second_end - second) >> 3;
    for (s32 index = 0; index < second_left; ++index) {
        const u32 element = word(rt, second), order = word(rt, second + 4u);
        put(rt, out, element);
        second += 8u;
        put(rt, out + 4u, order);
        out += 8u;
    }
    give(ctx, out);
}

// One merge-sort pass: merges pairs of runs of a3 8-byte entries from [a0, a1) into a2 with 0x08BF9ECC, the last pair being shorter.
void func_08BF9FAC(Runtime &rt, AllegrexContext &ctx) {
    u32 position = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 out = argument(ctx, 2);
    const u32 step = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const s32 pair = signed_of(step << 1);
    s32 count = signed_of(last - position) >> 3;
    while (count >= pair) {
        const u32 middle = position + step * 8u;
        const u32 next = position + step * 16u;
        out = call(rt, ctx, 0x08BF9ECCu, {position, middle, middle, next, out, next});
        position = next;
        count = signed_of(last - position) >> 3;
    }
    const s32 run = signed_of(step) < count ? signed_of(step) : count;
    const u32 middle = position + static_cast<u32>(run) * 8u;
    call(rt, ctx, 0x08BF9ECCu, {position, middle, middle, last, out, position});
}

// Merge sort of the 8-byte entries in [a0, a1) with the buffer a2: runs of 7 are sorted first, then merged back and forth.
void func_08BFA07C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 buffer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(last - first) >> 3;
    const u32 buffer_end = buffer + static_cast<u32>(count) * 8u;
    call(rt, ctx, 0x08BF8FC0u, {first, last, 7u});
    if (count < 8) {
        give(ctx, 1u);
        return;
    }
    u32 step = 7u;
    do {
        call(rt, ctx, 0x08BF94D8u, {first, last, buffer, step, step});
        const u32 doubled = step << 1;
        step <<= 2;
        call(rt, ctx, 0x08BF9FACu, {buffer, buffer_end, first, doubled, step});
    } while (signed_of(step) < count);
    give(ctx, 0u);
}

// Stable sort of the 8-byte entries in [a0, a1) with the buffer a2 of a3 entries: each half is sorted (recursively while it does not
// fit the buffer) and the two are merged by 0x08BFA3E0.
void func_08BFA640(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 buffer = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    const s32 half = ((signed_of(last - first) >> 3) + 1) / 2;
    const u32 middle = first + static_cast<u32>(half) * 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        if (signed_of(limit) < half) {
            call(rt, ctx, 0x08BFA640u, {first, middle, buffer, limit});
            call(rt, ctx, 0x08BFA640u, {middle, last, buffer, limit, middle});
        } else {
            call(rt, ctx, 0x08BFA07Cu, {first, middle, buffer});
            call(rt, ctx, 0x08BFA07Cu, {middle, last, buffer, middle});
        }
    }
    const u32 left = static_cast<u32>(signed_of(middle - first) >> 3);
    const u32 right = static_cast<u32>(signed_of(last - middle) >> 3);
    tail_call(ctx, 0x08BFA3E0u, {first, middle, last, left, right, buffer, limit, middle});
}

// In-place merge of the sorted runs [a0, a1) (a3 entries) and [a1, a2) (t0 entries) of 8-byte entries {element, order}, by the
// element's key at +0x134 and then by order: cut the longer run in half, rotate, merge the left part and loop on the right.
void func_08BFA724(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    u32 length1 = argument(ctx, 3);
    u32 length2 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    for (;;) {
        if (length1 == 0u || length2 == 0u) return;
        if (length1 + length2 == 2u) {
            const u32 second_element = word(rt, middle);
            const u32 first_element = word(rt, first);
            const s32 second_key = s32_at(rt, second_element + 0x134u);
            const s32 first_key = s32_at(rt, first_element + 0x134u);
            if (!(second_key < first_key)) {
                if (first_key < second_key) {
                    give(ctx, 1u);
                    return;
                }
                if (!(s32_at(rt, middle + 4u) < s32_at(rt, first + 4u))) {
                    give(ctx, 0u);
                    return;
                }
            }
            const u32 second_order = word(rt, middle + 4u);
            const u32 first_order = word(rt, first + 4u);
            put(rt, first + 4u, second_order);
            put(rt, first, second_element);
            put(rt, middle, first_element);
            put(rt, middle + 4u, first_order);
            give(ctx, 1u);
            return;
        }
        u32 cut1, cut2;
        s32 left1, left2, moved;
        if (signed_of(length2) < signed_of(length1)) {
            left1 = signed_of(length1) / 2;
            cut1 = first + static_cast<u32>(left1) * 8u;
            cut2 = call(rt, ctx, 0x08BFA370u, {middle, last, cut1});
            left2 = signed_of(cut2 - middle) >> 3;
            moved = left2;
            give(ctx, cut2 - middle);
        } else {
            left2 = signed_of(length2) / 2;
            cut2 = middle + static_cast<u32>(left2) * 8u;
            cut1 = call(rt, ctx, 0x08BFA300u, {first, middle, cut2});
            left1 = signed_of(cut1 - first) >> 3;
            moved = signed_of(cut2 - middle) >> 3;
            give(ctx, cut1 - first);
        }
        const u32 new_middle = cut1 + static_cast<u32>(moved) * 8u;
        call(rt, ctx, 0x08BF95F0u, {cut1, middle, cut2, middle});
        call(rt, ctx, 0x08BFA724u,
             {first, cut1, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), new_middle});
        first = new_middle;
        middle = cut2;
        length1 -= static_cast<u32>(left1);
        length2 -= static_cast<u32>(left2);
    }
}

// In-place stable sort of the 8-byte entries in [a0, a1): short ranges go to 0x08BF8ECC, longer ones are halved, sorted and merged.
void func_08BFA8F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const s32 bytes = signed_of(last - first);
    const u32 half_bytes = static_cast<u32>(bytes >> 4) * 8u;
    const u32 middle = first + half_bytes;
    if ((bytes >> 3) < 15) {
        give(ctx, half_bytes);
        tail_call(ctx, 0x08BF8ECCu, {first, last});
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, half_bytes);
        call(rt, ctx, 0x08BFA8F8u, {first, middle});
        call(rt, ctx, 0x08BFA8F8u, {middle, last, middle});
    }
    const u32 left = static_cast<u32>(signed_of(middle - first) >> 3);
    const u32 right = static_cast<u32>(signed_of(last - middle) >> 3);
    tail_call(ctx, 0x08BFA724u, {first, middle, last, left, right, middle});
}

// Chains two bound member calls: binding (a0) holds two member pointers, the first applied to the object at a1, the second to its result.
void func_08BFBFA0(Runtime &rt, AllegrexContext &ctx) {
    call_bound_chain_151(rt, ctx);
}

} // namespace st_08BF6720
} // namespace gt::game

GT_DECOMP(0x08BF6720u, gt::game::st_08BF6720::func_08BF6720, gt::ReturnKind::Word);
GT_DECOMP(0x08BF6E48u, gt::game::st_08BF6720::func_08BF6E48, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8920u, gt::game::st_08BF6720::func_08BF8920, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8D48u, gt::game::st_08BF6720::func_08BF8D48, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8FC0u, gt::game::st_08BF6720::func_08BF8FC0, gt::ReturnKind::Word);
GT_DECOMP(0x08BF93C8u, gt::game::st_08BF6720::func_08BF93C8, gt::ReturnKind::Word);
GT_DECOMP(0x08BF9FACu, gt::game::st_08BF6720::func_08BF9FAC, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA07Cu, gt::game::st_08BF6720::func_08BFA07C, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA640u, gt::game::st_08BF6720::func_08BFA640, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA724u, gt::game::st_08BF6720::func_08BFA724, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA8F8u, gt::game::st_08BF6720::func_08BFA8F8, gt::ReturnKind::Word);
GT_DECOMP(0x08BFBFA0u, gt::game::st_08BF6720::func_08BFBFA0, gt::ReturnKind::Word);
