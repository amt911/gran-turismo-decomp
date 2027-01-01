// Structured rewrites of functions from 08C2A304 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls a pointer-to-member function (odd word = vtable slot) on a0->+0x14 receiver through the scratch block 0x08A87380
// fills at sp+4, then a second pointer-to-member on its result, stores the result through 0x08B8C564 and resets out.
// Arguments: a0 = object, a1 = output shared pointer, a2 = pointer to the receiver, t0 = argument for 0x08A87380.
GT_FUNCTION(0x08C2A304u, Class_08CD4300_call_bool_chain_with_function_object, Word, (Game &game, Ptr<Object_08C2A2F0> self, u32 out, Ptr<Object_08C2A304_2> receiver_ptr, u32, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, scratch, 4u);
    hFunctionObject_holder_from_2(game, &scratch, extra);
    const u32 member1 = self->first_member;
    const u32 receiver = receiver_ptr->receiver;
    const u32 offset1 = self->first_offset;
    const Ptr<Object_08C2A304_this1> this1 = receiver + static_cast<u32>(signed_of(member1) >> 1);
    u32 target1 = offset1;
    if ((member1 & 1u) != 0u) {
        const Ptr<Object_08C2A304_entry> entry = this1->f0 + offset1;
        target1 = entry->target1;
        low_word_before(game, entry);
    }
    const u32 result1 = call_address(game, target1, {this1, member1, offset1, target1}).v0;
    const u32 member2 = self->second_member;
    const Ptr<Object_08C2A304_this2> this2 = result1 + static_cast<u32>(signed_of(member2) >> 1);
    u32 target2;
    if ((member2 & 1u) != 0u) {
        const u32 offset2 = self->second_offset;
        target2 = word(game, this2->base + offset2);
    } else {
        target2 = self->second_offset;
    }
    const u32 result2 = call_pointer(game, target2, {this2, address_of(scratch)}).v0;
    assign_bool_value(game, address_of(local_0), result2);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &scratch);
}

// Searches the tree at root+4 (nodes at +8 / +0xC, key word at +0x10) for the key held by the holder at key_holder: walks left
// while key < node key, right otherwise, and returns the node (or the slot where it would go).
GT_FUNCTION(0x08C2B09Cu, find_upper_bound_3, Word, (Game &game, Ptr<Object_08C2B064> root, Ptr<u32> key_holder)) {
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(root->tree_header.parent.root);
    Ptr<Object_08B5F174> slot = address_of(root->tree_header);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = *key_holder;
        while (node != 0u) {
            if (key < node->entry.f0) {
                slot = node;
                node = node->leftmost.leftmost;
            } else {
                node = node->rightmost.f0;
            }
        }
    }
    return slot;
}

// Vector insert: puts a copy of the 0xC-byte element at `value` {word, holder at +4, byte at +8} before `position` in the
// vector {begin, end, capacity end}, growing the buffer when it is full.
GT_FUNCTION(0x08C356C8u, insert_record_at, Void, (Game &game, Ptr<Object_08C356C8> vector, Ptr<Object_08C356C8_1> position, Ptr<Object_08C356C8_2> value)) {
    GT_FRAME(0x40u);
    Ptr<Object_08C35198_1> end = vector->end;
    if (end == vector->capacity) {
        // Exact division by 12: a quarter of the bytes times the inverse of 3.
        u32 length = static_cast<u32>(signed_of(end - vector->begin) >> 2) * 0xAAAAAAABu;
        if (length == 0x15555555u) length = static_cast<u32>(throw_length_error(game, text_08CB398C));
        const u32 capacity = length == 0u ? 1u : length * 2u;
        const u32 bytes = length != 0u && capacity < length ? 0xFFFFFFFCu : capacity * 12u;
        const Ptr<Object_08C35198> buffer = allocate_memory(game, bytes, 4u);
        const Ptr<Object_08C356C8_placed> placed = copy_construct_word_string_byte_records(game, vector->begin, position, buffer);
        if (placed != 0u) {
            placed->f0 = value->f0;
            func_08AAE214(game, address_of(placed->f4), address_of(value->f4));
            put8(game, placed + 8u, u8_at(game, value + 8u));
        }
        const u32 new_end =
            copy_construct_word_string_byte_records(game, pointer_cast<Object_08C35198>(position), vector->end, placed + 0xCu);
        destroy_element_holders_2(game, vector->begin, vector->end, frame.at(0u));
        const Ptr<Object_08C35198> old_begin = vector->begin;
        if (old_begin != 0u) free_memory(game, old_begin);
        vector->capacity = buffer + bytes;
        vector->end = new_end;
        vector->begin = buffer;
        return;
    }
    if (end != 0u) {
        const Ptr<Object_08C356C8_last> last = end - 0xCu;
        end->f0 = last->f0;
        func_08AAE214(game, address_of(end->f4), address_of(last->f4));
        put8(game, end + 8u, u8_at(game, last + 8u));
        end = vector->end;
    }
    vector->end = end + 0xCu;
    GT_LOCAL(u32, copy, 4u);
    GT_LOCAL(u8, copy_flag, 0xCu);
    const u32 copy_holder = frame.at(8u);
    copy = value->f0;
    func_08AAE214(game, copy_holder, address_of(value->f4));
    const Ptr<Object_08C35198_1> new_end = vector->end;
    const u32 flag = u8_at(game, value + 8u);
    Ptr<Object_08C356C8_destination> destination = new_end - 0x18u;
    const s32 count = signed_of(static_cast<u32>(signed_of(destination - position) >> 2) * 0xAAAAAAABu);
    copy_flag = flag;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08C356C8_destination> source = destination - 0xCu;
        destination->f0 = source->f0;
        if (destination + 4u != source + 4u)
            gt_core_holder_reset(game, destination + 4u, source->f4);
        destination->f8 = source->f8;
        destination = source;
    }
    position->records[0u].f0 = copy;
    if (position + 4u != copy_holder) gt_core_holder_reset(game, position + 4u, word(game, copy_holder));
    position->records[0u].f8 = copy_flag;
    gt_core_holder_destroy(game, copy_holder);
}

// Copies count 4-byte elements (two halfwords each) from source to destination; skips stores when destination is null.
// v0 is the first halfword of the last element copied (untouched when nothing is copied).
GT_FUNCTION(0x08C4ADF0u, fill_halfword_pairs, Void, (Game &game, Ptr<Object_08C4ADF0> destination, u32 count, Ptr<Object_08C4ADF0_2> source)) {
    for (u32 index = 0u; index != count; ++index) {
        if (destination != 0u) {
            const u32 low = source->low;
            const u32 high = source->high;
            destination->low = low;
            destination->high = high;
        }
        ++destination;
    }
}

} // namespace gt::game
