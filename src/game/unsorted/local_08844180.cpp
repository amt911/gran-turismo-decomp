// Functions that share the helpers of this file.
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 guarded_init(Game &game, u32 self, u32 argument, u32 vtable, u32 size, void (*construct)(Game &, u32, u32), u32 guard, u32 slot,
                 u32 guard_value) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, vtable);
    const u32 allocated = static_cast<u32>(func_08B62344(game, size));
    construct(game, allocated, argument);
    put(game, self + 0x14u, allocated);
    u32 result = 0x08D70000u;
    if (u8_at(game, guard) == 0u) {
        result = static_cast<u32>(func_08B6441C(game, guard));
        if (result != 0u) {
            put(game, slot, guard_value);
            result = static_cast<u32>(func_08B64494(game, guard));
        }
    }
    put(game, self + 0x18u, slot);
    return result;
}

} // namespace

// Constructor of an object with table 0x08CBD898: a 0x88-byte member built from `argument`, and a shared static at +0x18.
GT_FUNCTION(0x08844180u, func_08844180, Word, (Game &game, u32 self, u32 argument)) {
    return guarded_init(game, self, argument, 0x08CBD898u, 0x88u, func_088D4508, 0x08D75190u, 0x08D75198u, 0x08CBEC08u);
}

// Constructor of an object with table 0x08CBD678: an 8-byte member built from `argument`, and a shared static at +0x18.
GT_FUNCTION(0x0884607Cu, func_0884607C, Word, (Game &game, u32 self, u32 argument)) {
    return guarded_init(game, self, argument, 0x08CBD678u, 0x8u, func_08894574, 0x08D751B0u, 0x08D751B8u, 0x08CBED68u);
}

// Constructor of an object with table 0x08CBE6A0: a 0x28-byte member built from `argument`, and a shared static at +0x18.
GT_FUNCTION(0x08A2D930u, func_08A2D930, Word, (Game &game, u32 self, u32 argument)) {
    return guarded_init(game, self, argument, 0x08CBE6A0u, 0x28u, func_08B0A0CC, 0x08D77148u, 0x08D77150u, 0x08CD1E00u);
}

// basic_string::resize(self, size, fill): appends size - length copies of fill, or cuts the tail down to size.
// A size above 0x3FFFFFFC is the length error (0x08B5ADDC does not return).
GT_FUNCTION(0x08B86674u, func_08B86674, Word, (Game &game, u32 self, u32 size, u32 fill_char)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill_char)));
    u32 length;
    {
        Frame frame(game, 0x10u);
        length = word(game, word(game, self) - 0xCu);
        if (size > 0x3FFFFFFCu) func_08B5ADDC(game, 0x08C97C18u);
    }
    if (length < size) return func_08B86598(game, self, size - length, fill);
    if (size < length) return func_08B8634C(game, self, size, length - size, 0u);
    return 0u;
}

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place.
GT_FUNCTION(0x08B945C4u, func_08B945C4, Void, (Game &game, u32 self, u32 begin, u32 count)) {
    u32 data = word(game, self);
    {
        Frame frame(game, 0x10u);
        u32 length = word(game, data - 0xCu);
        if (count > 0x3FFFFFFCu) length = static_cast<u32>(func_08B5ADDC(game, 0x08C9F6DCu) >> 32);
        const bool outside = begin < data || data + length < begin;
        if (!outside && s32_at(game, data - 4u) <= 0) {
            const u32 offset = begin - data;
            u32 target = data;
            if (offset >= count) {
                if (count == 1u) {
                    put8(game, data, u8_at(game, begin));
                } else {
                    gt_libc_memcpy(game, data, begin, count);
                }
                target = word(game, self);
            } else if (offset != 0u) {
                if (count == 1u) {
                    put8(game, data, u8_at(game, begin));
                } else {
                    gt_libc_memmove(game, data, begin, count);
                }
                target = word(game, self);
            }
            put(game, target - 4u, 0u);
            put(game, target - 0xCu, count);
            put8(game, target + count, u8_at(game, 0x08CBF760u));
            return;
        }
    }
    func_08B94540(game, self, 0u, word(game, data - 0xCu), begin, count);
}

// Replaces count bytes at position in the buffer *self with the bytes at source, after reporting out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC. A source outside the buffer or a shared buffer goes to 0x08B94540; else it grows and moves the bytes.
GT_FUNCTION(0x08BAFD74u, func_08BAFD74, Void, (Game &game, u32 self, u32 position, u32 source, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 data = word(game, self);
    u32 length = word(game, data - 0xCu);
    if (length < position) length = static_cast<u32>(func_08B5AEDC(game, 0x08CA09E0u) >> 32);
    bool before = false;
    if (0x3FFFFFFCu - length < count) {
        const u64 result = func_08B5ADDC(game, 0x08CA09E0u);
        before = static_cast<u32>(result) != 0u;
        length = static_cast<u32>(result >> 32);
    } else {
        before = source < data;
    }
    if (before || data + length < source || static_cast<s32>(word(game, data - 4u)) > 0) {
        frame.close();
        func_08B94540(game, self, position, 0u, source, count);
        return;
    }
    const u32 distance = source - data;
    func_08B943A0(game, self, position, 0u, count);
    const u32 new_data = word(game, self);
    const u32 new_source = new_data + distance;
    const u32 end = new_source + count;
    const u32 destination = new_data + position;
    const auto move = [&](u32 to, u32 from, u32 bytes) {
        if (bytes == 1u) {
            put8(game, to, u8_at(game, from));
        } else {
            gt_libc_memcpy(game, to, from, bytes);
        }
    };
    if (destination >= end) {
        move(destination, new_source, count);
    } else if (new_source >= destination) {
        move(destination, end, count);
    } else {
        const u32 offset = destination - new_source;
        move(destination, new_source, offset);
        move(destination + offset, destination + count, count - offset);
    }
}

} // namespace gt::game
