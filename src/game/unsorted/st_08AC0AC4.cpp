// Structured rewrites of functions from 08AC0AC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor dispatch by phase (0 or 1) and priority: for priority 0xFFFF phase 1 tail-calls 0x08AC0E64 and phase 0
// tail-calls 0x08AC0EA4, both with the table 0x08CFFB80; otherwise gives 0xFFFF.
GT_FUNCTION(0x08AC0AC4u, func_08AC0AC4, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08AC0E64(game, 0x08CFFB80u);
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) {
        func_08AC0EA4(game, 0x08CFFB80u);
    }
}

// Looks up a name in the record table a1 (+0 header word, +2 count): each record is read into a stack slot, a record
// whose key word is "NAME" goes through 0x08AC2730/0x08AC2864 into a second slot, and when that answers non-negative
// 0x08AC2900's node is the result. Nothing found answers 0.
GT_FUNCTION(0x08AC1788u, func_08AC1788, Word, (Game &game, u32, u32 table)) {
    Frame frame(game, 0x30u);
    u32 cursor = table + u16_at(game, table);
    u32 result = 0u;
    if (signed_of(u16_at(game, table + 2u)) > 0) {
        s32 index = 0;
        for (;;) {
            func_08AC26A4(game, frame.at(0u), cursor);
            const u32 answer = func_08AC2690(game, frame.at(0u));
            ++index;
            bool found = false;
            if (answer == 0x4E414D45u) {  // "NAME"
                func_08AC2730(game, frame.at(4u), frame.at(0u), 0u);
                const u32 answer_2 = func_08AC2864(game, frame.at(4u));
                if (signed_of(answer_2) < 0) {
                    func_08AC26DC(game);
                } else {
                    const u32 answer_3 = func_08AC2900(game, frame.at(4u));
                    result = answer_3;
                    func_08AC26DC(game);
                    func_08AC26B4(game);
                    found = true;
                }
            }
            if (found) break;
            const u32 step = u8_at(game, cursor + 6u);
            cursor += step;
            func_08AC26B4(game);
            if (!(index < signed_of(u16_at(game, table + 2u)))) break;
        }
    }
    return result;
}

// Searches the entries of the table at self->+0x30 for the one whose slot (from the +0x34 offset array) gives a non-zero
// 0x08AC1788 result that 0x08B7B8C4 accepts for `wanted`; answers its index, or -1.
GT_FUNCTION(0x08AC187Cu, func_08AC187C, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x10u);
    u32 table = word(game, self + 0x30u);
    u32 index = 0xFFFFFFFFu;
    if (table != 0u && wanted != 0u && signed_of(u16_at(game, table + 0x10u)) > 0) {
        index = 0u;
        for (;;) {
            const u32 slots = word(game, self + 0x34u);
            const u32 slot = word(game, slots + index * 4u);
            const u32 answer = func_08AC1788(game, self, table + slot);
            if (answer != 0u) {
                const u32 answer_2 = static_cast<u32>(func_08B7B8C4(game, answer, wanted));
                if (answer_2 == 0u) break;
            }
            const u32 next_table = word(game, self + 0x30u);
            index += 1u;
            if (!(index < u16_at(game, next_table + 0x10u))) {
                index = 0xFFFFFFFFu;
                break;
            }
            table = next_table;
        }
    }
    return index;
}

// Stores a1 at a0 + 0xC, calls 0x08AC221C(a0, 0) and tail-calls 0x08AC223C(a0).
GT_FUNCTION(0x08AC22F4u, func_08AC22F4, Word, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0xCu, value);
        func_08AC221C(game, self, 0u);
    }
    return func_08AC223C(game, self);
}

// Advances the stream a0 by count (a1) bytes: 0x08AC2230 first, then the +0x24 offset grows and the chunks (marker
// 0x454F434D at the head) are walked until one does not fit under the size at +0x28, handing the overflow to the +8
// listener between 0x08AC26A4 and 0x08AC26B4; finally stores the offset at +0x28.
GT_FUNCTION(0x08AC2324u, func_08AC2324, Void, (Game &game, u32 stream, u32 count)) {
    Frame frame(game, 0x30u);
    if (func_08AC2230(game, stream) == 0u) return;

    const auto first_chunk = [&]() {
        const u32 head = word(game, stream + 0xCu);
        return head + u16_at(game, head + 4u);
    };
    u32 chunk = word(game, stream + 0x10u);
    u32 offset = word(game, stream + 0x24u);
    if (chunk == 0u) chunk = first_chunk();
    offset += count;
    put(game, stream + 0x24u, offset);

    u32 magic;
    for (;;) {
        magic = word(game, chunk);
        if (magic == 0x454F434Du) break;
        const u32 previous = offset;
        const u32 size = u16_at(game, chunk + 4u) << 16;
        if (signed_of(word(game, stream + 0x28u)) < signed_of(size)) {
            if (signed_of(offset) < signed_of(size)) {
                put(game, stream + 0x28u, offset);
                return;
            }
            if (word(game, stream + 8u) != 0u) {
                func_08AC26A4(game, frame.at(0u), chunk);
                const u32 listener = word(game, stream + 8u);
                put(game, stream + 0x14u, frame.at(0u));
                const u32 table = word(game, listener);
                call_pointer(game, word(game, table + 0x1Cu), {listener, stream, frame.at(0u)});
                put(game, stream + 0x14u, 0u);
                func_08AC26B4(game);
                offset = word(game, stream + 0x24u);
            }
        }
        if (previous == offset) {
            put(game, stream + 0x10u, chunk);
            chunk += u8_at(game, chunk + 6u);
        } else {
            chunk = first_chunk();
        }
    }
    put(game, stream + 0x28u, offset);
}

// Stores a2 at a1, asks 0x08AC287C what kind of value it is: kind 1 takes 0x08AC28B8(self) and kind 2 takes
// 0x08AC28D0(self, 0) into a1; answers whether one of the two was stored.
GT_FUNCTION(0x08AC2964u, func_08AC2964, Void, (Game &game, u32 self, u32 out, u32 value)) {
    Frame frame(game, 0x10u);
    put(game, out, value);
    const u32 answer_2 = func_08AC287C(game, self);
    const u32 kind = answer_2;
    if (kind == 1u) {
        const u32 answer_3 = func_08AC28B8(game, self);
        put(game, out, answer_3);
    } else if (kind == 2u) {
        const u32 answer_4 = func_08AC28D0(game, self);
        put(game, out, answer_4);
    }
}

// Pumps the stream *self through 0x08C7A858(self->stream, frame +0): a negative entry stores -1 in self->+4 and gives 0,
// the first empty one stores the cursor (+8) in +4 and +8 and gives 1.
GT_FUNCTION(0x08AC2D6Cu, func_08AC2D6C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x170u);
    u32 stream = word(game, self);
    u32 result = 0u;
    if (signed_of(stream) >= 0) {
        u32 cursor = word(game, self + 8u);
        put(game, frame.at(0x158u), 0u);
        for (;;) {
            const u32 answer = call_address(game, 0x08C7A858u, {stream, frame.at(0u)}).v0;
            const u32 entry = answer;
            if (signed_of(entry) < 0) {
                put(game, self + 4u, 0xFFFFFFFFu);
                result = 0u;
                break;
            }
            if (entry == 0u) {
                put(game, self + 8u, cursor);
                put(game, self + 4u, cursor);
                result = 1u;
                break;
            }
            stream = word(game, self);
            cursor += 1u;
        }
    }
    return result;
}

// Initialises the record at a0 (tag 0x53423031, flag bytes, -1 links, zeroed counters), clears 0x80 bytes at a0 + 0x18 with
// 0x08B36018 and tail-calls it again for 0x80 bytes at a0 + 0x98.
GT_FUNCTION(0x08AC3030u, func_08AC3030, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x53423031u);
        put8(game, self + 0x15u, 0u);
        put8(game, self + 0x14u, 1u);
        put(game, self + 8u, 0xFFFFFFFFu);
        put(game, self + 4u, 0xFFFFFFFFu);
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
        put8(game, self + 0x16u, 0u);
        put8(game, self + 0x17u, 0u);
        gt_libc_memset(game, self + 0x18u, 0u, 0x80u);
    }
    return gt_libc_memset(game, self + 0x98u, 0u, 0x80u);
}

// When the ready byte at self + 4 is clear, registers the callback pair (0x08AC3DD4, self) through 0x08B1B96C, stores the
// handle at self, and on success initialises the record at self + 0xC94 and sets the ready byte; answers whether ready.
GT_FUNCTION(0x08AC31B4u, func_08AC31B4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    u32 ready = 1u;
    if (u8_at(game, self + 4u) == 0u) {
        put8(game, self + 5u, 0u);
        put(game, frame.at(0u), 0x08AC3DD4u);
        put(game, frame.at(4u), self);
        const u32 answer = func_08B1B96C(game, frame.at(0u), 0u, 0u);
        const u32 handle = answer;
        put(game, self, handle);
        ready = 0u;
        if (handle != 0u) {
            func_08AC3030(game, self + 0xC94u);
            put8(game, self + 4u, 1u);
            ready = 1u;
        }
    }
    return ready;
}

// (a0 = the object, a1 = a destination, a2 = a flag byte, f12 / f13 = two floats): when word(a0 + 4) is set, calls the
// virtual of word(a0): with byte +8 set (cleared first) its +0x30 and the function returns 1; otherwise its +0x34, then
// its +0x38 with the +4 word, and +4 is cleared. Then stores 0x08AB9EF0(0x08CB46F8) at a0 and, when set, calls its +0x28
// virtual with (destination, flag, 0) and stores the result at +4. Returns whether that result is set.
GT_FUNCTION(0x08AC338Cu, func_08AC338C, Void, (Game &game, u32 object, u32 destination, u32 a2, float first, float second)) {
    Frame frame(game, 0x20u);
    const u32 flag = a2 & 0xFFu;
    bool tail = true;
    const u32 count = word(game, object + 4u);
    if (count != 0u) {
        if (u8_at(game, object + 8u) != 0u) {
            const u32 owner = word(game, object);
            put8(game, object + 8u, 0u);
            call_virtual(game, owner, 0x30u, {owner, count, 0u}, {0.0f});
            tail = false;
        } else {
            const u32 first_owner = word(game, object);
            call_virtual(game, first_owner, 0x34u, {first_owner, count, 0u}, {0.0f});
            const u32 owner = word(game, object);
            const u32 pending = word(game, object + 4u);
            call_virtual(game, owner, 0x38u, {owner, pending, 0u});
            put(game, object + 4u, 0u);
        }
    }
    if (tail) {
        const u32 made = func_08AB9EF0(game, 0x08CB46F8u);
        put(game, object, made);
        if (made != 0u) {
            const u32 value = call_virtual(game, made, 0x28u, {made, destination, flag, 0u}, {first, second}).v0;
            put(game, object + 4u, value);
        }
    }
}

} // namespace gt::game
