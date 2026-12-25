// Structured rewrites of functions from 08C34FE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C34FE8 {

using namespace gt::game::structured;

namespace {

// The sort keys (+0x14 of the string at +4) of two records, with the original's null checks; returns the right string.
static u32 read_keys_r192(Runtime &rt, AllegrexContext &ctx, u32 left, u32 right, s32 &left_key, s32 &right_key) {
    const u32 left_text = word(rt, left + 4u);
    if (left_text == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
    const u32 right_text = word(rt, right + 4u);
    left_key = s32_at(rt, left_text + 0x14u);
    if (right_text == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
    right_key = s32_at(rt, right_text + 0x14u);
    return right_text;
}

} // namespace

// Searches the binary tree rooted at self[8] (sentinel self + 4) for the key: the node with the same word +0x14 and the same
// text as the key, or the sentinel when there is none.
void func_08C34FE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 end = self + 4u;
    u32 node = word(rt, self + 8u);
    u32 candidate = end;
    if (node != 0u) {
        const u32 wanted = word(rt, key + 4u);
        for (;;) {
            const u32 current = word(rt, node + 0x14u);
            u32 next;
            if (current < wanted) {
                next = word(rt, node + 0xCu);
            } else if (wanted < current) {
                next = word(rt, node + 8u);
                candidate = node;
            } else {
                const u32 node_text = word(rt, node + 0x10u);
                const u32 key_text = word(rt, key);
                const u32 node_length = word(rt, node_text - 0xCu);
                put(rt, frame.at(4u), node_length);
                const u32 key_length = word(rt, key_text - 0xCu);
                put(rt, frame.at(0u), key_length);
                const u32 shorter = key_length < node_length ? key_length : node_length;
                const u32 order = call(rt, ctx, 0x08B36170u, {node_text, key_text, shorter});
                if (signed_of(order != 0u ? order : node_length - key_length) < 0) {
                    next = word(rt, node + 0xCu);
                } else {
                    next = word(rt, node + 8u);
                    candidate = node;
                }
            }
            node = next;
            if (next == 0u) break;
        }
    }
    if (candidate == end) {
        give(ctx, end);
        return;
    }
    const u32 wanted = word(rt, key + 4u);
    const u32 found = word(rt, candidate + 0x14u);
    if (wanted < found) {
        give(ctx, end);
        return;
    }
    if (found < wanted) {
        give(ctx, candidate);
        return;
    }
    const u32 key_text = word(rt, key);
    const u32 key_length = word(rt, key_text - 0xCu);
    put(rt, frame.at(0u), key_length);
    const u32 candidate_text = word(rt, candidate + 0x10u);
    const u32 candidate_length = word(rt, candidate_text - 0xCu);
    put(rt, frame.at(4u), candidate_length);
    const u32 shorter = candidate_length < key_length ? candidate_length : key_length;
    const u32 order = call(rt, ctx, 0x08B36170u, {key_text, candidate_text, shorter});
    give(ctx, signed_of(order != 0u ? order : key_length - candidate_length) < 0 ? end : candidate);
}

// Insertion-sort step: shifts the 0xC-byte records before the slot a0 up by one while the record a1 sorts before them (by the
// signed key at holder +0x14, then by strcmp of the word at +0), then stores the record a1 at the hole; returns its byte +8.
void func_08C35920(Runtime &rt, AllegrexContext &ctx) {
    u32 slot = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 previous = slot - 0xCu;
    u32 value_word = 0u;
    bool value_word_read = false;
    for (;;) {
        s32 value_key, previous_key;
        read_keys_r192(rt, ctx, value, previous, value_key, previous_key);
        u32 previous_word;
        if (value_key < previous_key) {
            previous_word = word(rt, previous);
        } else {
            read_keys_r192(rt, ctx, value, previous, value_key, previous_key);
            const u32 compared = word(rt, value);
            if (previous_key < value_key) {
                value_word = compared;
                value_word_read = true;
                break;
            }
            previous_word = word(rt, previous);
            if (signed_of(call(rt, ctx, guest::strcmp, {compared, previous_word})) >= 0) {
                value_word = compared;
                value_word_read = true;
                break;
            }
        }
        put(rt, slot, previous_word);
        if (slot + 4u != previous + 4u) call(rt, ctx, guest::holder_reset, {slot + 4u, word(rt, previous + 4u)});
        put8(rt, slot + 8u, u8_at(rt, previous + 8u));
        slot = previous;
        previous -= 0xCu;
    }
    if (!value_word_read) value_word = word(rt, value);
    put(rt, slot, value_word);
    if (slot + 4u != value + 4u) call(rt, ctx, guest::holder_reset, {slot + 4u, word(rt, value + 4u)});
    const u32 last_byte = u8_at(rt, value + 8u);
    put8(rt, slot + 8u, last_byte);
    give(ctx, last_byte);
}

// Insertion sort of the array [begin, end) of 0xC-byte records: fewer than 17 records go straight to 0x08C35A60, otherwise the
// first 0xC0 bytes do, then each later record is copied to a temporary record, inserted with 0x08C35920 and its string released.
void func_08C35C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0), end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    // The caller's s0-s3 and ra, where the prologue stores them: the test sees them in the live stack.
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu);
    if (count < 17) {
        give(ctx, 1u);
        call(rt, ctx, 0x08C35A60u, {begin, end});
        return;
    }
    u32 cursor = begin + 0xC0u;
    give(ctx, 0u);
    call(rt, ctx, 0x08C35A60u, {begin, cursor});
    while (cursor != end) {
        const u32 record_word = word(rt, cursor);
        put(rt, frame.at(0u), record_word);
        give(ctx, record_word);
        call(rt, ctx, 0x08AAE214u, {frame.at(4u), cursor + 4u});
        const u32 record_byte = u8_at(rt, cursor + 8u);
        put8(rt, frame.at(8u), record_byte);
        give(ctx, record_byte);
        call(rt, ctx, 0x08C35920u, {cursor, frame.at(0u), cursor});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        cursor += 0xCu;
    }
}

// Sift-up in the binary heap of 0xC-byte records at base a0: while the hole a1 is above the top a2, moves a smaller parent
// (by the key at holder +0x14, ties by strcmp of the word at +0) down, then stores the record a3 at the hole.
void func_08C35F34(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    s32 hole = signed_of(argument(ctx, 1));
    const s32 top = signed_of(argument(ctx, 2));
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 value_word = 0u;
    bool value_word_read = false;
    while (top < hole) {
        const s32 parent = (hole - 1) / 2;
        const u32 parent_record = base + static_cast<u32>(parent) * 0xCu;
        s32 parent_key, value_key;
        read_keys_r192(rt, ctx, parent_record, value, parent_key, value_key);
        u32 parent_word;
        if (parent_key < value_key) {
            parent_word = word(rt, parent_record);
        } else {
            read_keys_r192(rt, ctx, parent_record, value, parent_key, value_key);
            if (value_key < parent_key) break;
            parent_word = word(rt, parent_record);
            const u32 compared = word(rt, value);
            if (signed_of(call(rt, ctx, guest::strcmp, {parent_word, compared})) >= 0) {
                value_word = compared;
                value_word_read = true;
                break;
            }
        }
        const u32 hole_record = base + static_cast<u32>(hole) * 0xCu;
        put(rt, hole_record, parent_word);
        if (hole_record + 4u != parent_record + 4u) call(rt, ctx, guest::holder_reset, {hole_record + 4u, word(rt, parent_record + 4u)});
        put8(rt, hole_record + 8u, u8_at(rt, parent_record + 8u));
        hole = parent;
    }
    const u32 hole_record = base + static_cast<u32>(hole) * 0xCu;
    if (!value_word_read) value_word = word(rt, value);
    put(rt, hole_record, value_word);
    if (hole_record + 4u != value + 4u) call(rt, ctx, guest::holder_reset, {hole_record + 4u, word(rt, value + 4u)});
    const u32 last_byte = u8_at(rt, value + 8u);
    put8(rt, hole_record + 8u, last_byte);
    give(ctx, last_byte);
}

// Partial sort of the 12-byte records (word, counted string, byte): arguments are first, middle, last. Makes a heap of
// [first, middle), sifts in every later record that orders before the top, then sorts the heap (0x08C36358).
void func_08C36494(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}});
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(middle - first) >> 2) * 0xAAAAAAABu);
    // The third argument of the final call: whatever the loops looked at last, or else the caller's saved register.
    u32 leftover = word(rt, frame.at(0x30u));
    if (count >= 2) {
        const u32 value = frame.at(0xCu), value_text = frame.at(0x10u), value_byte = frame.at(0x14u);
        const s32 parent = (count - 2) / 2;
        u32 record = first + static_cast<u32>(parent) * 12u;
        for (s32 hole = parent; hole >= 0; --hole) {
            put(rt, value, word(rt, record));
            call(rt, ctx, 0x08AAE214u, {value_text, record + 4u});
            put8(rt, value_byte, u8_at(rt, record + 8u));
            call(rt, ctx, 0x08C36114u, {first, static_cast<u32>(hole), static_cast<u32>(count), value, record});
            call(rt, ctx, guest::holder_destroy, {value_text});
            record -= 12u;
        }
        leftover = record;
    }
    for (u32 element = middle; element < last; element += 12u) {
        s32 element_key, top_key;
        leftover = read_keys_r192(rt, ctx, element, first, element_key, top_key);
        if (element_key >= top_key) {
            leftover = read_keys_r192(rt, ctx, element, first, element_key, top_key);
            if (top_key < element_key) continue;
            if (signed_of(call(rt, ctx, guest::strcmp, {word(rt, element), word(rt, first)})) >= 0) continue;
        }
        const u32 value = frame.at(0u), value_text = frame.at(4u), value_byte = frame.at(8u);
        const u32 displaced = frame.at(0x18u), displaced_text = frame.at(0x1Cu), displaced_byte = frame.at(0x20u);
        const u32 text_field = element + 4u;
        leftover = text_field;
        const u32 element_word = word(rt, element);
        put(rt, displaced, element_word);
        call(rt, ctx, 0x08AAE214u, {displaced_text, text_field});
        const u32 element_byte = u8_at(rt, element + 8u);
        const u32 top_word = word(rt, first);
        put8(rt, displaced_byte, element_byte);
        put(rt, element, top_word);
        if (text_field != first + 4u) call(rt, ctx, guest::holder_reset, {text_field, word(rt, first + 4u)});
        put8(rt, element + 8u, u8_at(rt, first + 8u));
        put(rt, value, word(rt, displaced));
        call(rt, ctx, 0x08AAE214u, {value_text, displaced_text});
        put8(rt, value_byte, u8_at(rt, displaced_byte));
        call(rt, ctx, 0x08C36114u, {first, 0u, static_cast<u32>(count), value, text_field});
        call(rt, ctx, guest::holder_destroy, {value_text});
        call(rt, ctx, guest::holder_destroy, {displaced_text});
    }
    give(ctx, 0u);  // the failed `element < last` test
    call(rt, ctx, 0x08C36358u, {first, middle, leftover});
}

// Heap sort of the 8-byte pairs in [first, last): the top goes to the end and 0x08C3E380 sifts the pair it displaced into
// the smaller heap.
void func_08C3E450(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    s32 bytes = signed_of(last - first);
    while (bytes >= 16) {
        last -= 8u;
        const u32 top_low = word(rt, first), top_high = word(rt, first + 4u);
        const u32 low = word(rt, last), high = word(rt, last + 4u);
        put(rt, last, top_low);
        bytes -= 8;
        put(rt, last + 4u, top_high);
        // The fourth argument is never set here: it goes on as the previous call left it.
        call(rt, ctx, 0x08C3E380u, {first, 0u, static_cast<u32>(bytes >> 3), argument(ctx, 3), low, high, last});
    }
    give(ctx, 1u);  // the failed `size < 16` test
}

} // namespace st_08C34FE8
} // namespace gt::game

GT_DECOMP(0x08C34FE8u, gt::game::st_08C34FE8::func_08C34FE8, gt::ReturnKind::Word);
GT_DECOMP(0x08C35920u, gt::game::st_08C34FE8::func_08C35920, gt::ReturnKind::Word);
GT_DECOMP(0x08C35C80u, gt::game::st_08C34FE8::func_08C35C80, gt::ReturnKind::Word);
GT_DECOMP(0x08C35F34u, gt::game::st_08C34FE8::func_08C35F34, gt::ReturnKind::Word);
GT_DECOMP(0x08C36494u, gt::game::st_08C34FE8::func_08C36494, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E450u, gt::game::st_08C34FE8::func_08C3E450, gt::ReturnKind::Word);
