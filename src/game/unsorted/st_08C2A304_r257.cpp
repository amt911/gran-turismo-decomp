// Structured rewrites of functions from 08C2A304 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08C2A304u, func_08C2A304, Word, (Game &game, u32 self, u32 out, u32 receiver_ptr, u32, u32 extra)) {
    Frame frame(game, 0x30u);
    const u32 scratch = frame.at(4u);
    func_08A87380(game, scratch, extra);
    const u32 member1 = word(game, self + 0x18u);
    const u32 receiver = word(game, receiver_ptr);
    const u32 offset1 = word(game, self + 0x14u);
    const u32 this1 = receiver + static_cast<u32>(signed_of(member1) >> 1);
    u32 target1 = offset1;
    if ((member1 & 1u) != 0u) {
        const u32 entry = word(game, this1) + offset1;
        target1 = word(game, entry);
    }
    const u32 result1 = call_address(game, target1, {this1, member1, offset1, target1}).v0;
    const u32 member2 = word(game, self + 0x20u);
    const u32 this2 = result1 + static_cast<u32>(signed_of(member2) >> 1);
    u32 target2;
    if ((member2 & 1u) != 0u) {
        const u32 offset2 = word(game, self + 0x1Cu);
        target2 = word(game, word(game, this2) + offset2);
    } else {
        target2 = word(game, self + 0x1Cu);
    }
    const u32 result2 = call_pointer(game, target2, {this2, scratch}).v0;
    func_08B8C564(game, frame.at(0u), result2);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, scratch);
}

// Searches the tree at root+4 (nodes at +8 / +0xC, key word at +0x10) for the key held by the holder at a1: walks left
// while key < node key, right otherwise, and returns the node (or the slot where it would go).
GT_FUNCTION(0x08C2B09Cu, func_08C2B09C, Word, (Game &game, u32 root, u32 a1)) {
    u32 node = word(game, root + 8u);
    u32 slot = root + 4u;
    if (node != 0u) {
        const u32 key = word(game, a1);
        while (node != 0u) {
            if (key < word(game, node + 0x10u)) {
                slot = node;
                node = word(game, node + 8u);
            } else {
                node = word(game, node + 0xCu);
            }
        }
    }
    return slot;
}

// Vector insert: puts a copy of the 0xC-byte element at `value` {word, holder at +4, byte at +8} before `position` in the
// vector {begin, end, capacity end}, growing the buffer when it is full.
GT_FUNCTION(0x08C356C8u, func_08C356C8, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x40u);
    u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        // Exact division by 12: a quarter of the bytes times the inverse of 3.
        u32 length = static_cast<u32>(signed_of(end - word(game, vector)) >> 2) * 0xAAAAAAABu;
        if (length == 0x15555555u) length = static_cast<u32>(func_08B5ADDC(game, 0x08CB398Cu));
        const u32 capacity = length == 0u ? 1u : length * 2u;
        const u32 bytes = length != 0u && capacity < length ? 0xFFFFFFFCu : capacity * 12u;
        const u32 buffer = func_08A5BC20(game, bytes, 4u);
        const u32 placed = func_08C3564C(game, word(game, vector), position, buffer);
        if (placed != 0u) {
            put(game, placed, word(game, value));
            func_08AAE214(game, placed + 4u, value + 4u);
            put8(game, placed + 8u, u8_at(game, value + 8u));
        }
        const u32 new_end =
            func_08C3564C(game, position, word(game, vector + 4u), placed + 0xCu);
        func_08C35198(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
        const u32 old_begin = word(game, vector);
        if (old_begin != 0u) func_08A5BC54(game, old_begin);
        put(game, vector + 8u, buffer + bytes);
        put(game, vector + 4u, new_end);
        put(game, vector, buffer);
        return;
    }
    if (end != 0u) {
        const u32 last = end - 0xCu;
        put(game, end, word(game, last));
        func_08AAE214(game, end + 4u, last + 4u);
        put8(game, end + 8u, u8_at(game, last + 8u));
        end = word(game, vector + 4u);
    }
    put(game, vector + 4u, end + 0xCu);
    const u32 copy = frame.at(4u);
    const u32 copy_holder = frame.at(8u);
    put(game, copy, word(game, value));
    func_08AAE214(game, copy_holder, value + 4u);
    const u32 new_end = word(game, vector + 4u);
    const u32 flag = u8_at(game, value + 8u);
    u32 destination = new_end - 0x18u;
    const s32 count = signed_of(static_cast<u32>(signed_of(destination - position) >> 2) * 0xAAAAAAABu);
    put8(game, copy + 8u, flag);
    for (s32 i = 0; i < count; ++i) {
        const u32 source = destination - 0xCu;
        put(game, destination, word(game, source));
        if (destination + 4u != source + 4u)
            gt_core_holder_reset(game, destination + 4u, word(game, source + 4u));
        put8(game, destination + 8u, u8_at(game, source + 8u));
        destination = source;
    }
    put(game, position, word(game, copy));
    if (position + 4u != copy_holder) gt_core_holder_reset(game, position + 4u, word(game, copy_holder));
    const u32 copy_flag = u8_at(game, copy + 8u);
    put8(game, position + 8u, copy_flag);
    gt_core_holder_destroy(game, copy_holder);
}

// Copies count 4-byte elements (two halfwords each) from source to destination; skips stores when destination is null.
// v0 is the first halfword of the last element copied (untouched when nothing is copied).
GT_FUNCTION(0x08C4ADF0u, func_08C4ADF0, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    for (u32 index = 0u; index != count; ++index) {
        if (destination != 0u) {
            const u32 low = u16_at(game, source);
            const u32 high = u16_at(game, source + 2u);
            put16(game, destination, low);
            put16(game, destination + 2u, high);
        }
        destination += 4u;
    }
}

} // namespace gt::game
