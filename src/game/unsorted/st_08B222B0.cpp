// Structured rewrites of functions from 08B222B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, first, second): constructs self: stores first at +0x2C and second at +0x30, builds the sub-objects at +4, +0x34 and +0x40,
// sets the vtable at +0x5C/+0x60 and clears +0x64..+0x6C; a non-zero second is then handed to 0x08B221B4(second, self).
GT_FUNCTION(0x08B222B0u, func_08B222B0, Void, (Game &game, u32 self, u32 first, u32 second)) {
    u32 child;
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD9538u);
        func_08B28DCC(game, self + 4u);
        put(game, self + 0x2Cu, first);
        put(game, self + 0x30u, second);
        func_08C4FB18(game, self + 0x34u, self);
        func_08C4FB30(game, self + 0x40u);
        child = word(game, self + 0x30u);
        put(game, self + 0x60u, 0x08D68B7Cu);
        put(game, self + 0x5Cu, 0x08D68B7Cu);
        put(game, self + 0x64u, 0u);
        put(game, self + 0x68u, 0u);
        put(game, self + 0x6Cu, 0u);
    }
    if (child != 0u) func_08B221B4(game, child, self);
}

// (self): calls 0x08B219B0(self), then sets the vtable 0x08CD95C0 and clears the words at +4 and +8.
GT_FUNCTION(0x08B22C04u, func_08B22C04, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B219B0(game, self);
    put(game, self, 0x08CD95C0u);
    put(game, self + 8u, 0u);
    put(game, self + 4u, 0u);
}

// (text): text is a string object (data at +0, size at +8). Scans backwards from the last byte for '/', zeroes it and
// tail-calls 0x08B1CB80(text, slash address); without a slash the second argument is size - 1.
GT_FUNCTION(0x08B238C0u, func_08B238C0, Void, (Game &game, u32 text)) {
    const u32 begin = word(game, text);
    const u32 end = begin + word(game, text + 8u);
    if (begin == end) {
        func_08B1CB80(game, text);
        return;
    }
    const u32 last = end - 1u;
    const s32 last_byte = s8_at(game, last);
    if (last_byte == 0x2F) {
        put8(game, last, 0u);
        func_08B1CB80(game, text);
        return;
    }
    const u32 count = last - begin;
    u32 cursor = last;
    for (u32 steps = 0u; steps != count; ++steps) {
        --cursor;
        if (s8_at(game, cursor) == 0x2F) {
            put8(game, cursor, 0u);
            func_08B1CB80(game, text);
            return;
        }
    }
    func_08B1CB80(game, text);
}

// Bit-stream writer (writer, value, count): stores the low `count` bits of value (count = signed byte; 0 writes nothing and
// returns 1) at the bit position byte(writer+0x84) of the pointer word(writer+0x80). Returns 0 when the stream end
// word(writer+0x78) is reached, otherwise saves position and pointer and returns 1.
GT_FUNCTION(0x08B278A0u, func_08B278A0, Word, (Game &game, u32 writer, u32 value, u32 a2)) {
    const s32 count = static_cast<s8>(a2 & 0xFFu);
    if (count == 0) {
        return 1u;
    }
    u32 pointer = word(game, writer + 0x80u);
    s32 position = s8_at(game, writer + 0x84u);
    const u32 current = u8_at(game, pointer);
    const u32 end = word(game, writer + 0x78u);
    const u32 masked = value & ((1u << (static_cast<u32>(count) & 31u)) - 1u);
    const u32 below = current & ((1u << (static_cast<u32>(position) & 31u)) - 1u);
    const u32 shifted = masked << (static_cast<u32>(position) & 31u);
    if (pointer == end) {
        return 0u;
    }
    const s32 room = static_cast<s8>(8u - static_cast<u32>(position));
    put8(game, pointer, below | shifted);
    if (room >= count) {
        const s32 next = static_cast<s8>(count + position);
        pointer += static_cast<u32>(next >> 3);
        position = next & 7;
    } else {
        s32 remaining = static_cast<s8>(count - room);
        position = remaining & 7;
        u32 data = shifted;
        do {
            const u32 next_pointer = pointer + 1u;
            remaining = static_cast<s8>(remaining - 8);
            data >>= 8;
            if (end < next_pointer) {
                return 0u;
            }
            put8(game, next_pointer, data);
            pointer = next_pointer;
        } while (remaining > 0);
        if (remaining == 0) {
            const u32 after = pointer + 1u;
            if (end < after) {
                return 0u;
            }
            pointer = after;
        }
    }
    put8(game, writer + 0x84u, static_cast<u32>(position));
    put(game, writer + 0x80u, pointer);
    return 1u;
}

// (self, limit): the smaller (unsigned) of limit and word(self+0x60), which counts as 0xFFFF unless it is in [1, 0xFFFE].
GT_FUNCTION(0x08B28068u, func_08B28068, Word, (Game &game, u32 self, u32 limit)) {
    u32 value = word(game, self + 0x60u);
    if (0xFFFDu < value - 1u) value = 0xFFFFu;
    return limit < value ? limit : value;
}

// (self): calls 0x08B2B118(self); if it returns a non-null object, tail-calls the object's vtable slot 0x18 with
// (object, self), otherwise returns null.
GT_FUNCTION(0x08B2B188u, func_08B2B188, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = (result = func_08B2B118(game, self));
    }
    if (object == 0u) return result;
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x18u), {object, self}).v0;
}

} // namespace gt::game
