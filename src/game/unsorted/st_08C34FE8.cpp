// Structured rewrites of functions from 08C34FE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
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
    if (left_text == 0u) call(rt, ctx, guest::null_object_check, {text_08CB39CC});
    const u32 right_text = word(rt, right + 4u);
    left_key = s32_at(rt, left_text + 0x14u);
    if (right_text == 0u) call(rt, ctx, guest::null_object_check, {text_08CB39CC});
    right_key = s32_at(rt, right_text + 0x14u);
    return right_text;
}

} // namespace

} // namespace st_08C34FE8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C34FE8;

// Searches the binary tree rooted at self[8] (sentinel self + 4) for the key: the node with the same word +0x14 and the same
// text as the key, or the sentinel when there is none.
GT_FUNCTION(0x08C34FE8u, find_by_number_and_text, Word, (Game &game, Ptr<Object_08C345A8> value, Ptr<Object_08C34FE8_1> key_record)) {
    const Ptr<Object_08C345A8> self = value;
    const Ptr<Object_08C34FE8_1> key = key_record;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B5F174> end = address_of(self->header);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->header.parent.root);
    Ptr<Object_08B5F174> candidate = end;
    if (node != 0u) {
        const u32 wanted = key->wanted_number;
        for (;;) {
            const Ptr<Object_08A5D460> current = node->entry.key;
            u32 next;
            if (current < wanted) {
                next = node->rightmost.f0;
            } else if (wanted < current) {
                next = node->leftmost.leftmost;
                candidate = node;
            } else {
                const Ptr<Object_08838DA8_1> node_text = node->entry.f0;
                const Ptr<Object_08838DA8_1> key_text = key->f0;
                const u32 node_length = word(game, node_text - 0xCu);
                local_4 = node_length;
                const u32 key_length = word(game, key_text - 0xCu);
                local_0 = key_length;
                const u32 shorter = key_length < node_length ? key_length : node_length;
                const u32 order = gt_libc_memcmp(game, node_text, key_text, shorter);
                if (signed_of(order != 0u ? order : node_length - key_length) < 0) {
                    next = node->rightmost.f0;
                } else {
                    next = node->leftmost.leftmost;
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
    const u32 wanted = key->wanted_number;
    const Ptr<Object_08A5D460> found = candidate->entry.key;
    if (wanted < found) {
        return end;
    }
    if (found < wanted) {
        return candidate;
    }
    const Ptr<Object_08838DA8_1> key_text = key->f0;
    const u32 key_length = word(game, key_text - 0xCu);
    local_0 = key_length;
    const Ptr<Object_08838DA8_1> candidate_text = candidate->entry.f0;
    const u32 candidate_length = word(game, candidate_text - 0xCu);
    local_4 = candidate_length;
    const u32 shorter = candidate_length < key_length ? candidate_length : key_length;
    const u32 order = gt_libc_memcmp(game, key_text, candidate_text, shorter);
    return signed_of(order != 0u ? order : key_length - candidate_length) < 0 ? end : candidate;
}

// Insertion-sort step: shifts the 0xC-byte records before the slot a0 up by one while the record a1 sorts before them (by the
// signed key at holder +0x14, then by strcmp of the word at +0), then stores the record a1 at the hole; returns its byte +8.
GT_FUNCTION(0x08C35920u, insert_record_into_sorted, Void, (Game &game, Ptr<Object_08C356C8_1> slot, Ptr<Object_08C35920_1> value, Ptr<Object_08C356C8_1>)) {
    GT_FRAME(0x20u);
    u32 previous = slot - 0xCu;
    Ptr<u8> value_word = 0u;
    bool value_word_read = false;
    for (;;) {
        s32 value_key, previous_key;
        read_keys_r192(game.rt, game.ctx, value, previous, value_key, previous_key);
        u32 previous_word;
        if (value_key < previous_key) {
            previous_word = word(game, previous);
        } else {
            read_keys_r192(game.rt, game.ctx, value, previous, value_key, previous_key);
            const Ptr<u8> compared = value->compared;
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
        slot->records[0u].f0 = previous_word;
        if (slot + 4u != previous + 4u) gt_core_holder_reset(game, slot + 4u, word(game, previous + 4u));
        slot->records[0u].f8 = u8_at(game, previous + 8u);
        slot = previous;
        previous -= 0xCu;
    }
    if (!value_word_read) value_word = value->compared;
    slot->records[0u].f0 = value_word;
    if (slot + 4u != value + 4u) gt_core_holder_reset(game, slot + 4u, value->f4);
    const u32 last_byte = value->last_byte;
    slot->records[0u].f8 = last_byte;
}

// Insertion sort of the array [begin, end) of 0xC-byte records: fewer than 17 records go straight to 0x08C35A60, otherwise the
// first 0xC0 bytes do, then each later record is copied to a temporary record, inserted with 0x08C35920 and its string released.
GT_FUNCTION(0x08C35C80u, insertion_sort_records, Void, (Game &game, Ptr<Object_08C35A60> value, Ptr<Object_08C356C8_1> array_end)) {
    const Ptr<Object_08C35A60> begin = value;
    const Ptr<Object_08C356C8_1> end = array_end;
    GT_FRAME(0x30u);
    // The caller's s0-s3 and ra, where the prologue stores them: the test sees them in the live stack.
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu);
    if (count < 17) {
        insertion_sort_by_rank_and_text(game, begin, end);
        return;
    }
    u32 cursor = begin + 0xC0u;
    insertion_sort_by_rank_and_text(game, begin, cursor);
    while (cursor != end) {
        const u32 record_word = word(game, cursor);
        put(game, frame.at(0u), record_word);
        func_08AAE214(game, frame.at(4u), cursor + 4u);
        const u32 record_byte = u8_at(game, cursor + 8u);
        put8(game, frame.at(8u), record_byte);
        insert_record_into_sorted(game, cursor, frame.at(0u), cursor);
        gt_core_holder_destroy(game, frame.at(4u));
        cursor += 0xCu;
    }
}

// Sift-up in the binary heap of 0xC-byte records at base a0: while the hole a1 is above the top a2, moves a smaller parent
// (by the key at holder +0x14, ties by strcmp of the word at +0) down, then stores the record a3 at the hole.
GT_FUNCTION(0x08C35F34u, sift_up_heap_record, Void, (Game &game, Ptr<Object_08C35F34> base, s32 hole, s32 top, Ptr<Object_08C35F34_3> value, u32)) {
    GT_FRAME(0x30u);
    Ptr<u8> value_word = 0u;
    bool value_word_read = false;
    while (top < hole) {
        const s32 parent = (hole - 1) / 2;
        const Ptr<Object_08C35F34> parent_record = base + static_cast<u32>(parent) * 0xCu;
        s32 parent_key, value_key;
        read_keys_r192(game.rt, game.ctx, parent_record, value, parent_key, value_key);
        u32 parent_word;
        if (parent_key < value_key) {
            parent_word = parent_record->f0;
        } else {
            read_keys_r192(game.rt, game.ctx, parent_record, value, parent_key, value_key);
            if (value_key < parent_key) break;
            parent_word = parent_record->f0;
            const Ptr<u8> compared = value->f0;
            if (signed_of(gt_libc_strcmp(game, parent_word, compared)) >= 0) {
                value_word = compared;
                value_word_read = true;
                break;
            }
        }
        const Ptr<Object_08C35F34> hole_record = base + static_cast<u32>(hole) * 0xCu;
        hole_record->f0 = parent_word;
        if (hole_record + 4u != parent_record + 4u) gt_core_holder_reset(game, hole_record + 4u, parent_record->string_holder);
        put8(game, hole_record + 8u, u8_at(game, parent_record + 8u));
        hole = parent;
    }
    const Ptr<Object_08C35F34> hole_record = base + static_cast<u32>(hole) * 0xCu;
    if (!value_word_read) value_word = value->f0;
    hole_record->f0 = value_word;
    if (hole_record + 4u != value + 4u) gt_core_holder_reset(game, hole_record + 4u, value->f4);
    const u32 last_byte = value->last_byte;
    put8(game, hole_record + 8u, last_byte);
}

// Partial sort of the 12-byte records (word, counted string, byte): arguments are first, middle, last. Makes a heap of
// [first, middle), sifts in every later record that orders before the top, then sorts the heap (0x08C36358).
GT_FUNCTION(0x08C36494u, partial_sort_records, Void, (Game &game, Ptr<Object_08C35F34> first, Ptr<Object_08C356C8_1> middle, Ptr<Object_08C356C8_1> last)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_30, 0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}});
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(middle - first) >> 2) * 0xAAAAAAABu);
    // The third argument of the final call: whatever the loops looked at last, or else the caller's saved register.
    Ptr<u32> leftover = local_30;
    if (count >= 2) {
        GT_LOCAL(u32, value, 0xCu);
        const u32 value_text = frame.at(0x10u);
        const u32 value_byte = frame.at(0x14u);
        const s32 parent = (count - 2) / 2;
        u32 record = first + static_cast<u32>(parent) * 12u;
        for (s32 hole = parent; hole >= 0; --hole) {
            value = word(game, record);
            func_08AAE214(game, value_text, record + 4u);
            put8(game, value_byte, u8_at(game, record + 8u));
            sift_down_heap_record(game, first, static_cast<u32>(hole), static_cast<u32>(count), address_of(value), record);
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
            if (signed_of(gt_libc_strcmp(game, word(game, element), first->f0)) >= 0) continue;
        }
        GT_LOCAL(u32, value, 0u);
        const u32 value_text = frame.at(4u);
        const u32 value_byte = frame.at(8u);
        const u32 displaced = frame.at(0x18u);
        const u32 displaced_text = frame.at(0x1Cu);
        const u32 displaced_byte = frame.at(0x20u);
        const Ptr<u32> text_field = element + 4u;
        leftover = text_field;
        const u32 element_word = word(game, element);
        put(game, displaced, element_word);
        func_08AAE214(game, displaced_text, text_field);
        const u32 element_byte = u8_at(game, element + 8u);
        const Ptr<u8> top_word = first->f0;
        put8(game, displaced_byte, element_byte);
        put(game, element, top_word);
        if (text_field != first + 4u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(text_field), first->string_holder);
        put8(game, element + 8u, u8_at(game, first + 8u));
        value = word(game, displaced);
        func_08AAE214(game, value_text, displaced_text);
        put8(game, value_byte, u8_at(game, displaced_byte));
        sift_down_heap_record(game, first, 0u, static_cast<u32>(count), address_of(value), text_field);
        gt_core_holder_destroy(game, value_text);
        gt_core_holder_destroy(game, displaced_text);
    }
      // the failed `element < last` test
    sort_record_heap(game, first, middle);
}

} // namespace gt::game

