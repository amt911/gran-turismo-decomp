// Structured rewrites of functions from 08C34FE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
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

namespace gt::game {

using namespace structured;
using namespace st_08C34FE8;

// Searches the binary tree rooted at self[8] (sentinel self + 4) for the key: the node with the same word +0x14 and the same
// text as the key, or the sentinel when there is none.
GT_FUNCTION(0x08C34FE8u, func_08C34FE8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 self = a0, key = a1;
    Frame frame(game, 0x30u);
    const u32 end = self + 4u;
    u32 node = word(game, self + 8u);
    u32 candidate = end;
    if (node != 0u) {
        const u32 wanted = word(game, key + 4u);
        for (;;) {
            const u32 current = word(game, node + 0x14u);
            u32 next;
            if (current < wanted) {
                next = word(game, node + 0xCu);
            } else if (wanted < current) {
                next = word(game, node + 8u);
                candidate = node;
            } else {
                const u32 node_text = word(game, node + 0x10u);
                const u32 key_text = word(game, key);
                const u32 node_length = word(game, node_text - 0xCu);
                put(game, frame.at(4u), node_length);
                const u32 key_length = word(game, key_text - 0xCu);
                put(game, frame.at(0u), key_length);
                const u32 shorter = key_length < node_length ? key_length : node_length;
                const u32 order = gt_libc_memcmp(game, node_text, key_text, shorter);
                if (signed_of(order != 0u ? order : node_length - key_length) < 0) {
                    next = word(game, node + 0xCu);
                } else {
                    next = word(game, node + 8u);
                    candidate = node;
                }
            }
            node = next;
            if (next == 0u) break;
        }
    }
    if (candidate == end) {
        return end;
    }
    const u32 wanted = word(game, key + 4u);
    const u32 found = word(game, candidate + 0x14u);
    if (wanted < found) {
        return end;
    }
    if (found < wanted) {
        return candidate;
    }
    const u32 key_text = word(game, key);
    const u32 key_length = word(game, key_text - 0xCu);
    put(game, frame.at(0u), key_length);
    const u32 candidate_text = word(game, candidate + 0x10u);
    const u32 candidate_length = word(game, candidate_text - 0xCu);
    put(game, frame.at(4u), candidate_length);
    const u32 shorter = candidate_length < key_length ? candidate_length : key_length;
    const u32 order = gt_libc_memcmp(game, key_text, candidate_text, shorter);
    return signed_of(order != 0u ? order : key_length - candidate_length) < 0 ? end : candidate;
}

// Insertion-sort step: shifts the 0xC-byte records before the slot a0 up by one while the record a1 sorts before them (by the
// signed key at holder +0x14, then by strcmp of the word at +0), then stores the record a1 at the hole; returns its byte +8.
GT_FUNCTION(0x08C35920u, func_08C35920, Void, (Game &game, u32 slot, u32 value, u32)) {
    Frame frame(game, 0x20u);
    u32 previous = slot - 0xCu;
    u32 value_word = 0u;
    bool value_word_read = false;
    for (;;) {
        s32 value_key, previous_key;
        read_keys_r192(game.rt, game.ctx, value, previous, value_key, previous_key);
        u32 previous_word;
        if (value_key < previous_key) {
            previous_word = word(game, previous);
        } else {
            read_keys_r192(game.rt, game.ctx, value, previous, value_key, previous_key);
            const u32 compared = word(game, value);
            if (previous_key < value_key) {
                value_word = compared;
                value_word_read = true;
                break;
            }
            previous_word = word(game, previous);
            if (signed_of(gt_libc_strcmp(game, compared, previous_word)) >= 0) {
                value_word = compared;
                value_word_read = true;
                break;
            }
        }
        put(game, slot, previous_word);
        if (slot + 4u != previous + 4u) gt_core_holder_reset(game, slot + 4u, word(game, previous + 4u));
        put8(game, slot + 8u, u8_at(game, previous + 8u));
        slot = previous;
        previous -= 0xCu;
    }
    if (!value_word_read) value_word = word(game, value);
    put(game, slot, value_word);
    if (slot + 4u != value + 4u) gt_core_holder_reset(game, slot + 4u, word(game, value + 4u));
    const u32 last_byte = u8_at(game, value + 8u);
    put8(game, slot + 8u, last_byte);
}

// Insertion sort of the array [begin, end) of 0xC-byte records: fewer than 17 records go straight to 0x08C35A60, otherwise the
// first 0xC0 bytes do, then each later record is copied to a temporary record, inserted with 0x08C35920 and its string released.
GT_FUNCTION(0x08C35C80u, func_08C35C80, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 begin = a0, end = a1;
    Frame frame(game, 0x30u);
    // The caller's s0-s3 and ra, where the prologue stores them: the test sees them in the live stack.
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu);
    if (count < 17) {
        func_08C35A60(game, begin, end);
        return;
    }
    u32 cursor = begin + 0xC0u;
    func_08C35A60(game, begin, cursor);
    while (cursor != end) {
        const u32 record_word = word(game, cursor);
        put(game, frame.at(0u), record_word);
        func_08AAE214(game, frame.at(4u), cursor + 4u);
        const u32 record_byte = u8_at(game, cursor + 8u);
        put8(game, frame.at(8u), record_byte);
        func_08C35920(game, cursor, frame.at(0u), cursor);
        gt_core_holder_destroy(game, frame.at(4u));
        cursor += 0xCu;
    }
}

// Sift-up in the binary heap of 0xC-byte records at base a0: while the hole a1 is above the top a2, moves a smaller parent
// (by the key at holder +0x14, ties by strcmp of the word at +0) down, then stores the record a3 at the hole.
GT_FUNCTION(0x08C35F34u, func_08C35F34, Void, (Game &game, u32 base, s32 hole, s32 top, u32 value, u32)) {
    Frame frame(game, 0x30u);
    u32 value_word = 0u;
    bool value_word_read = false;
    while (top < hole) {
        const s32 parent = (hole - 1) / 2;
        const u32 parent_record = base + static_cast<u32>(parent) * 0xCu;
        s32 parent_key, value_key;
        read_keys_r192(game.rt, game.ctx, parent_record, value, parent_key, value_key);
        u32 parent_word;
        if (parent_key < value_key) {
            parent_word = word(game, parent_record);
        } else {
            read_keys_r192(game.rt, game.ctx, parent_record, value, parent_key, value_key);
            if (value_key < parent_key) break;
            parent_word = word(game, parent_record);
            const u32 compared = word(game, value);
            if (signed_of(gt_libc_strcmp(game, parent_word, compared)) >= 0) {
                value_word = compared;
                value_word_read = true;
                break;
            }
        }
        const u32 hole_record = base + static_cast<u32>(hole) * 0xCu;
        put(game, hole_record, parent_word);
        if (hole_record + 4u != parent_record + 4u) gt_core_holder_reset(game, hole_record + 4u, word(game, parent_record + 4u));
        put8(game, hole_record + 8u, u8_at(game, parent_record + 8u));
        hole = parent;
    }
    const u32 hole_record = base + static_cast<u32>(hole) * 0xCu;
    if (!value_word_read) value_word = word(game, value);
    put(game, hole_record, value_word);
    if (hole_record + 4u != value + 4u) gt_core_holder_reset(game, hole_record + 4u, word(game, value + 4u));
    const u32 last_byte = u8_at(game, value + 8u);
    put8(game, hole_record + 8u, last_byte);
}

// Partial sort of the 12-byte records (word, counted string, byte): arguments are first, middle, last. Makes a heap of
// [first, middle), sifts in every later record that orders before the top, then sorts the heap (0x08C36358).
GT_FUNCTION(0x08C36494u, func_08C36494, Void, (Game &game, u32 first, u32 middle, u32 last)) {
    Frame frame(game, 0x60u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}});
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(middle - first) >> 2) * 0xAAAAAAABu);
    // The third argument of the final call: whatever the loops looked at last, or else the caller's saved register.
    u32 leftover = word(game, frame.at(0x30u));
    if (count >= 2) {
        const u32 value = frame.at(0xCu), value_text = frame.at(0x10u), value_byte = frame.at(0x14u);
        const s32 parent = (count - 2) / 2;
        u32 record = first + static_cast<u32>(parent) * 12u;
        for (s32 hole = parent; hole >= 0; --hole) {
            put(game, value, word(game, record));
            func_08AAE214(game, value_text, record + 4u);
            put8(game, value_byte, u8_at(game, record + 8u));
            func_08C36114(game, first, static_cast<u32>(hole), static_cast<u32>(count), value, record);
            gt_core_holder_destroy(game, value_text);
            record -= 12u;
        }
        leftover = record;
    }
    for (u32 element = middle; element < last; element += 12u) {
        s32 element_key, top_key;
        leftover = read_keys_r192(game.rt, game.ctx, element, first, element_key, top_key);
        if (element_key >= top_key) {
            leftover = read_keys_r192(game.rt, game.ctx, element, first, element_key, top_key);
            if (top_key < element_key) continue;
            if (signed_of(gt_libc_strcmp(game, word(game, element), word(game, first))) >= 0) continue;
        }
        const u32 value = frame.at(0u), value_text = frame.at(4u), value_byte = frame.at(8u);
        const u32 displaced = frame.at(0x18u), displaced_text = frame.at(0x1Cu), displaced_byte = frame.at(0x20u);
        const u32 text_field = element + 4u;
        leftover = text_field;
        const u32 element_word = word(game, element);
        put(game, displaced, element_word);
        func_08AAE214(game, displaced_text, text_field);
        const u32 element_byte = u8_at(game, element + 8u);
        const u32 top_word = word(game, first);
        put8(game, displaced_byte, element_byte);
        put(game, element, top_word);
        if (text_field != first + 4u) gt_core_holder_reset(game, text_field, word(game, first + 4u));
        put8(game, element + 8u, u8_at(game, first + 8u));
        put(game, value, word(game, displaced));
        func_08AAE214(game, value_text, displaced_text);
        put8(game, value_byte, u8_at(game, displaced_byte));
        func_08C36114(game, first, 0u, static_cast<u32>(count), value, text_field);
        gt_core_holder_destroy(game, value_text);
        gt_core_holder_destroy(game, displaced_text);
    }
      // the failed `element < last` test
    func_08C36358(game, first, middle);
}

} // namespace gt::game

GT_DECOMP(0x08C3E450u, gt::game::st_08C34FE8::func_08C3E450, gt::ReturnKind::Word);
