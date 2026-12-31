// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

u32 copy_record(Runtime &rt, u32 source, u32 destination) {
    u32 last = 0u;
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 w0 = word(rt, source + offset);
        const u32 w1 = word(rt, source + offset + 4u);
        const u32 w2 = word(rt, source + offset + 8u);
        const u32 w3 = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, w0);
        put(rt, destination + offset + 4u, w1);
        put(rt, destination + offset + 8u, w2);
        put(rt, destination + offset + 0xCu, w3);
        last = w0;
    }
    last = word(rt, source + 0x30u);
    put(rt, destination + 0x30u, last);
    return last;
}

void release_tail(Game &game, u32 slot, u32 frame_slot) {
    const u32 value = word(game, slot);
    const u32 header = value - 0xCu;
    if (header == data_shared_empty_cell) {
        return;
    }
    const s32 released = static_cast<s32>(exchange_and_add(game, value - 4u, 0xFFFFFFFFu));
    if (released <= 0) free_memory_3(game, header);
}

// Walks the children of a node (child pointers at +4, a list of extra words at +8, ended by a zero) and calls itself on
// each with the same wanted node and its extra word added; on the wanted node it calls the object's vtable slot +0xC
// instead and adds the extra to v0. Four instances of one template: they differ only in the function they call back.
u32 find_in_tree(Game &game, u32 self, u32 node, u32 wanted, u32 extra, u32 itself) {
    u32 returned = 0u;
    u32 answer_5 = 0u;
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x20u);
    if (node == wanted) {
        const u32 vtable = word(game, self);
        {
            u32 target = word(game, vtable + 0xCu);
            const u32 result = call_pointer(game, target, {self, node, wanted, extra}).v0;
            answer = result;
        }
        return answer + (extra);
    }
    returned = 0u;
    u32 cursor = word(game, node + 4u);
    if (cursor != 0u) {
        low_word_before(game, word(game, cursor)); answer_2 = word(game, cursor); answer_3 = answer_2; returned = answer_3;
        u32 extra_slot = word(game, node + 8u);
        if (answer_2 != 0u) {
            for (;;) {
                const u32 child = answer_3;
                const u32 answer_4 = call_address(game, itself, {self, child, wanted, word(game, extra_slot) + extra}).v0; returned = answer_4;
                cursor += 4u;
                extra_slot += 4u;
                if (answer_4 != 0u) break;
                answer_3 = word(game, cursor); answer_5 = answer_3; returned = answer_5;
                if (answer_5 == 0u) break;
            }
        }
    }
    return returned;
}

} // namespace

// Fills the pair at frame+0x10 through 0x088755E4 (with the owner, frame+4 and the pair; its count at frame+0x18), and when the count is
// at least 3 releases the owner's first member (0x0886AFA8, then 0x0887CB18 on its +4); then the pair is released (release_tail).
GT_FUNCTION(0x08878248u, set_target_vector, Void, (Game &game, Ptr<Object_08878248> owner, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088755E4_2, pair_value, 0x10u);
    GT_LOCAL(Vector3, slot, 4u);
    Tokenizer_start(game, pointer_cast<Object_08AB85F0>(&pair_value), text);
    parse_float_list(game, owner, &slot.x, &pair_value, 3u);
    const u32 count = pair_value.count;
    if (static_cast<s32>(count) >= 3) {
        const Ptr<Object_08878248_head> head = func_0886AFA8(game, owner->head_id);
        set_block_vector_2(game, address_of(head->vector), &slot);
    }
    release_tail(game, address_of(pair_value), frame.at(0u));
}

// Two pairs of 0x08AB856C / 0x08B77BFC results; when the count at frame+0xC is positive, 0x0886CB54 gets the owner's first word, the
// second pair value and the first one. Then the frame+4 pair is released (release_tail).
GT_FUNCTION(0x088787F4u, set_key_value_from_command, Void, (Game &game, Ptr<Object_088787F4> owner, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088755E4_2, slot, 4u);
    Tokenizer_start(game, pointer_cast<Object_08AB85F0>(&slot), text);
    const Ptr<s8> first = Tokenizer_next_word(game, &slot);
    const u32 second = func_08B77BFC(game, first);
    const Ptr<s8> third = Tokenizer_next_word(game, &slot);
    const u32 fourth = func_08B77BFC(game, third);
    if (static_cast<s32>(slot.count) > 0) {
        set_value_for_key(game, owner->key_value_store, fourth, second);
    }
    release_tail(game, address_of(slot), frame.at(0u));
}

// Fills the pair at frame+4 through 0x08AB85F0 / 0x08AB856C and 0x088756F0; a handle from 0x0886A9A0 (with text = 4) that is nonzero goes to
// 0x0887051C with three zero floats. The pair is then released (release_tail).
GT_FUNCTION(0x08879670u, reset_named_item_rotation, Void, (Game &game, Ptr<Object_088756F0> owner, u32 text)) {
    {
        GT_FRAME(0x30u);
        GT_LOCAL(Object_088755E4_2, slot, 4u);
        Tokenizer_start(game, pointer_cast<Object_08AB85F0>(&slot), text);
        const Ptr<u8> found = Tokenizer_next_word(game, &slot);
        const u32 handle = find_by_name_and_qualifier(game, owner, 0u, found);
        if (handle != 0u) {
            const u32 result = get_child(game, handle, 4u);
            if (result != 0u) set_rotation_from_angles(game, result, 0.0f, 0.0f, 0.0f);
        }
        release_tail(game, address_of(slot), frame.at(0u));
    }
}

// Moves the pending record: a nonzero word at +0xC becomes +8 (and +0xC clears). The record at +8 is copied to +0x10 (copy_record), and when
// the byte at +0x78 is set, the record at +0x44 is copied to the one at +8 and the byte clears. v0 = the last word read.
GT_FUNCTION(0x088A1004u, apply_pending_record, Void, (Game &game, Ptr<Object_088A1004> record)) {
    u32 last = record->fC;
    if (last != 0u) {
        record->f8 = last;
        record->fC = 0u;
    }
    const u32 source = record->f8;
    last = source;
    if (source != 0u) {
        last = copy_record(game, source, record + 0x10u);
        if (record->f78 != 0u) {
            const u32 target = record->f8;
            record->f78 = 0u;
            last = copy_record(game, record + 0x44u, target);
        }
    }
}

// 0x08A6FC50 (a0 = the destination, a1 = a table whose word +0x14 is a base, a2 = an index): the table's signed byte at base + index goes to
// 0x08C24838 with a frame text (frame + 4) and a scratch byte (frame + 1); the text is copied into frame + 8 (0x08A6D2D4), assigned to the
// destination (0x08A76ABC), and both temporaries are released (0x08A5B9EC, then release_string_data). v0 is the destination.
GT_FUNCTION(0x08A6FC50u, hString_get_element, Word, (Game &game, Ptr<hString> destination, Ptr<Object_08A6FC50_1> table, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C24838, text, 4u);
    GT_LOCAL(u32, temp, 8u);
    const Ptr<u8> byte_address = table->f14 + index;
    construct_string_from_signed_byte(game, &text, 1u, sext(*byte_address, 8u), frame.at(1u));
    StringObject_make(game, &temp, &text.string_object);
    Holder_copy_3(game, destination, &temp);
    gt_core_holder_destroy(game, &temp);
    const u32 data = text.string_object;
    {
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
    return destination;
}

// 0x08B272D4 (a0 = an object, value_word = a byte value): takes the next free slot (the 15-bit counter at +0x1C, plus one) for the value. Its
// index entry (a half pair at table + 4 * slot, table = word +0x18) and the value-to-slot half (at values + 2 * value, values = word +0x14)
// are rewired: a counted free list (+0x1E) is used first; else an old slot that the value's table points to is cleared. The slot's byte
// (at word +0x10 + slot) takes the value. Always returns -1.
GT_FUNCTION(0x08B272D4u, insert_window_byte, Void, (Game &game, Ptr<Object_08B272A0> object, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    const Ptr<Object_08B28090_1> table = object->node_table;
    const Ptr<Object_08B27F4C_1> values = object->match_table;
    const u32 slot = (object->window_position + 1u) & 0x7FFFu;
    const Ptr<u8> bytes = address_of(object->window_ring[slot]);
    const Ptr<Object_08B28090_1> entry = table + (slot << 2);
    const Ptr<u16> value_half = address_of(values->head_table[value]);
    const u32 free_count = object->free_count;
    object->window_position = slot;
    if (free_count != 0u) {
        object->free_count = free_count - 1u;
    } else {
        const u32 linked = sext(entry->link, 16);
        if (static_cast<s32>(linked) >= 0) {
            table[linked].index = 0xFFFFu;
        } else {
            values->head_table[*bytes] = 0xFFFFu;
        }
    }
    const u32 moved = sext(*value_half, 16);
    const u32 slot_short = sext(slot & 0xFFFFu, 16);
    if (static_cast<s32>(moved) >= 0) {
        table[moved].link = slot_short;
    }
    entry->link = 0xFFFFu;
    entry->index = moved;
    *bytes = value;
    *value_half = slot_short;
}

GT_FUNCTION(0x08B8E6C0u, find_tree_node_with_extra, Word, (Game &game, Ptr<Object_08B8E6C0> self, u32 node, u32 wanted, u32 extra)) {
    return find_in_tree(game, self, node, wanted, extra, 0x08B8E6C0u);
}

GT_FUNCTION(0x08B9A4C4u, find_in_tree_2, Word, (Game &game, u32 self, u32 node, u32 wanted, u32 extra)) {
    return find_in_tree(game, self, node, wanted, extra, 0x08B9A4C4u);
}

GT_FUNCTION(0x08BA3AD4u, find_in_tree_3, Word, (Game &game, u32 self, u32 node, u32 wanted, u32 extra)) {
    return find_in_tree(game, self, node, wanted, extra, 0x08BA3AD4u);
}

} // namespace gt::game
