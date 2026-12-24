// Structured rewrites of functions from 08C316C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C316C8 {

using namespace gt::game::structured;

// Map lookup by string: `map` has its head node at +4 and the root at +8, nodes hold the key text at +0x10. Walks the
// tree comparing *key_ref with each node key and returns the lower bound of the key, or the head if the key orders before it.
void func_08C316C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 key_ref = argument(ctx, 1);
    const u32 head = map + 4u;
    GuestFrame frame(ctx, 0x30u);
    u32 found = head;
    u32 node = word(rt, map + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, text - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(0u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            const u32 compared = call(rt, ctx, guest::memcmp, {text, key, shorter});
            const s32 order = signed_of(compared != 0u ? compared : node_length - key_length);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    if (found == head) {
        give(ctx, head);
        return;
    }
    const u32 key = word(rt, key_ref);
    const u32 key_length = word(rt, key - 0xCu);
    put(rt, frame.at(0u), key_length);
    const u32 text = word(rt, found + 0x10u);
    const u32 node_length = word(rt, text - 0xCu);
    put(rt, frame.at(4u), node_length);
    const u32 shorter = node_length < key_length ? node_length : key_length;
    const u32 compared = call(rt, ctx, guest::memcmp, {key, text, shorter});
    const s32 order = signed_of(compared != 0u ? compared : key_length - node_length);
    give(ctx, order < 0 ? head : found);
}

// Finds the node for the key held by holder (a1) in the tree (a0), inserting one with 0x08C339E8 when the key is new;
// returns the node in v0 and whether it was inserted (0 or 1) in v1.
void func_08C33AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;
    bool below = true;
    while (node != 0u) {
        const u32 key = word(rt, holder);
        const u32 key_size = word(rt, key - 0xCu);
        const u32 node_key = word(rt, node + 0x10u);
        const u32 node_size = word(rt, node_key - 0xCu);
        put(rt, frame.at(4u), key_size);
        put(rt, frame.at(0u), node_size);
        const u32 shorter = node_size < key_size ? node_size : key_size;
        const u32 answer = call(rt, ctx, guest::memcmp, {key, node_key, shorter});
        const s32 order = signed_of(answer != 0u ? answer : key_size - node_size);
        below = order < 0;
        const u32 next = below ? word(rt, node + 8u) : word(rt, node + 0xCu);
        if (next == 0u) {
            parent = node;
            break;
        }
        node = next;
    }
    u32 result = node;
    u32 inserted = 0u;
    if (below && parent == word(rt, tree + 0xCu)) {
        result = call(rt, ctx, 0x08C339E8u, {tree, 0u, parent, holder});
        inserted = 1u;
    } else {
        if (below) result = call(rt, ctx, 0x08B5F174u, {parent});
        const u32 key = word(rt, holder);
        const u32 node_key = word(rt, result + 0x10u);
        const u32 node_size = word(rt, node_key - 0xCu);
        const u32 key_size = word(rt, key - 0xCu);
        put(rt, frame.at(0u), node_size);
        put(rt, frame.at(4u), key_size);
        const u32 shorter = key_size < node_size ? key_size : node_size;
        const u32 answer = call(rt, ctx, guest::memcmp, {node_key, key, shorter});
        const s32 order = signed_of(answer != 0u ? answer : node_size - key_size);
        if (order < 0) {
            result = call(rt, ctx, 0x08C339E8u, {tree, 0u, parent, holder});
            inserted = 1u;
        }
    }
    put8(rt, frame.at(0xCu), inserted);
    give_pair(ctx, result, inserted);
}

// Insertion parent in the tree at `tree` (head at +4, root at +8) for `key` (text at +0, number at +4). Nodes order by the
// number at +0x14, then by the text at +0x10; returns the last node from which the walk went to +8, or the head.
void func_08C3483C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 parent = tree + 4u;
    u32 node = word(rt, tree + 8u);
    if (node != 0u) {
        const u32 number = word(rt, key + 4u);
        do {
            const u32 node_number = word(rt, node + 0x14u);
            bool before = number < node_number;
            if (!before && !(node_number < number)) {
                const u32 key_text = word(rt, key);
                const u32 key_length = word(rt, key_text - 0xCu);
                const u32 node_text = word(rt, node + 0x10u);
                const u32 node_length = word(rt, node_text - 0xCu);
                put(rt, frame.at(0u), key_length);
                put(rt, frame.at(4u), node_length);
                const u32 shorter = node_length < key_length ? node_length : key_length;
                const u32 compared = call(rt, ctx, guest::memcmp, {key_text, node_text, shorter});
                before = signed_of(compared != 0u ? compared : key_length - node_length) < 0;
            }
            if (before) {
                parent = node;
                node = word(rt, node + 8u);
            } else {
                node = word(rt, node + 0xCu);
            }
        } while (node != 0u);
    }
    give(ctx, parent);
}

// Heap sift-down over 12-byte elements { value, string holder, flag byte }, then 0x08C35F34 sifts a copy of *a3 up.
// a0 = heap array, a1 = hole index, a2 = element count, a3 = the element being placed.
void func_08C36114(Runtime &rt, AllegrexContext &ctx) {
    const u32 heap = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 input = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), start);
    put(rt, frame.at(0x14u), input);
    u32 hole = start;
    u32 child = start * 2u + 2u;
    while (signed_of(child) < signed_of(count)) {
        const u32 right = heap + child * 12u;
        const u32 left_index = child - 1u;
        const u32 left = heap + left_index * 12u;
        u32 right_string = word(rt, right + 4u);
        if (right_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        const u32 left_string = word(rt, left + 4u);
        if (left_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        const s32 right_length = s32_at(rt, right_string + 0x14u);
        const s32 left_length = s32_at(rt, left_string + 0x14u);
        u32 chosen_index = left_index;
        u32 chosen = left;
        u32 value;
        if (right_length < left_length) {
            value = word(rt, left);
        } else {
            const u32 right_again = word(rt, right + 4u);
            if (right_again == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            const u32 left_again = word(rt, left + 4u);
            if (left_again == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            const s32 right_again_length = s32_at(rt, right_again + 0x14u);
            const s32 left_again_length = s32_at(rt, left_again + 0x14u);
            if (left_again_length < right_again_length) {
                value = word(rt, right);
                chosen_index = child;
                chosen = right;
            } else {
                const u32 right_value = word(rt, right);
                const u32 left_value = word(rt, left);
                if (signed_of(call(rt, ctx, guest::strcmp, {right_value, left_value})) < 0) {
                    value = left_value;
                } else {
                    value = right_value;
                    chosen_index = child;
                    chosen = right;
                }
            }
        }
        const u32 target = heap + hole * 12u;
        put(rt, target, value);
        if (target + 4u != chosen + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, chosen + 4u)});
        put8(rt, target + 8u, u8_at(rt, chosen + 8u));
        hole = chosen_index;
        child = chosen_index * 2u + 2u;
    }
    if (count == child) {
        const u32 last_index = child - 1u;
        const u32 last = heap + last_index * 12u;
        const u32 target = heap + hole * 12u;
        put(rt, target, word(rt, last));
        if (target + 4u != last + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, last + 4u)});
        put8(rt, target + 8u, u8_at(rt, last + 8u));
        hole = last_index;
    }
    const u32 copy = frame.at(0u);
    const u32 copy_string = frame.at(4u);
    put(rt, frame.at(0u), word(rt, input));
    call(rt, ctx, 0x08AAE214u, {copy_string, input + 4u});
    put8(rt, frame.at(8u), u8_at(rt, input + 8u));
    call(rt, ctx, 0x08C35F34u, {heap, hole, start, copy, copy_string});
    call(rt, ctx, guest::holder_destroy, {copy_string});
}

// Partial sort of the 8-byte pairs: heaps [first a0, middle a1), swaps into it every later pair up to last (a2) that orders
// before the top, then sorts the heap with 0x08C3E450. 0x08C3E380 sifts one pair down.
void func_08C3E4E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    u32 cursor = 0u;  // the original leaves the caller's s0 here when both loops are skipped
    {
        GuestFrame frame(ctx, 0x30u);
        const s32 bytes = signed_of(middle - first);
        const u32 count = static_cast<u32>(bytes >> 3);
        if (bytes >= 16) {
            const s32 last_parent = static_cast<s32>(count - 2u) / 2;
            cursor = first + static_cast<u32>(last_parent) * 8u;
            for (s32 index = last_parent; index >= 0; --index) {
                const u32 low = word(rt, cursor), high = word(rt, cursor + 4u);
                call(rt, ctx, 0x08C3E380u, {first, static_cast<u32>(index), count, 0u, low, high, cursor});
                cursor -= 8u;
            }
        }
        if (middle < last) {
            cursor = middle;
            while (cursor < last) {
                const s32 high = s32_at(rt, cursor + 4u);
                const s32 top_high = s32_at(rt, first + 4u);
                if (top_high < high || (high == top_high && word(rt, first) < word(rt, cursor))) {
                    const u32 top_low = word(rt, first);
                    const u32 top_word = word(rt, first + 4u);
                    const u32 low = word(rt, cursor);
                    const u32 value_high = word(rt, cursor + 4u);
                    put(rt, cursor, top_low);
                    put(rt, cursor + 4u, top_word);
                    call(rt, ctx, 0x08C3E380u, {first, 0u, count, static_cast<u32>(high), low, value_high, cursor});
                }
                cursor += 8u;
            }
        }
    }
    tail_call(ctx, 0x08C3E450u, {first, middle, cursor});
}

// out (a0) = in (a2) * matrix (a1), 3x3 floats. When out and in alias it computes all three components first, stores
// them and returns the bits of out.x; otherwise it writes the three components in order.
void func_08C468E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 in = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (out == in) {
        const float x = float_at(rt, out);
        const float y = float_at(rt, out + 4u);
        const float z = float_at(rt, out + 8u);
        const float new_x = x * float_at(rt, matrix) + 0.0f
            + y * float_at(rt, matrix + 0xCu) + z * float_at(rt, matrix + 0x18u);
        const float new_y = x * float_at(rt, matrix + 4u) + 0.0f
            + y * float_at(rt, matrix + 0x10u) + z * float_at(rt, matrix + 0x1Cu);
        const float new_z = x * float_at(rt, matrix + 8u) + 0.0f
            + y * float_at(rt, matrix + 0x14u) + z * float_at(rt, matrix + 0x20u);
        put(rt, frame.at(0x18u), bits_of(new_x));
        put(rt, frame.at(0x1Cu), bits_of(new_y));
        put(rt, frame.at(0x20u), bits_of(new_z));
        put_float(rt, out, new_x);
        put_float(rt, out + 8u, new_z);
        put_float(rt, out + 4u, new_y);
        give(ctx, bits_of(new_x));
        return;
    }
    const float x = float_at(rt, in);
    const float y = float_at(rt, in + 4u);
    const float z = float_at(rt, in + 8u);
    put_float(rt, out, x * float_at(rt, matrix) + 0.0f + y * float_at(rt, matrix + 0xCu) + z * float_at(rt, matrix + 0x18u));
    put_float(rt, out + 4u, x * float_at(rt, matrix + 4u) + 0.0f + y * float_at(rt, matrix + 0x10u) + z * float_at(rt, matrix + 0x1Cu));
    put_float(rt, out + 8u, x * float_at(rt, matrix + 8u) + 0.0f + y * float_at(rt, matrix + 0x14u) + z * float_at(rt, matrix + 0x20u));
}

} // namespace st_08C316C8
} // namespace gt::game

GT_DECOMP(0x08C316C8u, gt::game::st_08C316C8::func_08C316C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C33AE8u, gt::game::st_08C316C8::func_08C33AE8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3483Cu, gt::game::st_08C316C8::func_08C3483C, gt::ReturnKind::Word);
GT_DECOMP(0x08C36114u, gt::game::st_08C316C8::func_08C36114, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E4E8u, gt::game::st_08C316C8::func_08C3E4E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C468E4u, gt::game::st_08C316C8::func_08C468E4, gt::ReturnKind::Word);
