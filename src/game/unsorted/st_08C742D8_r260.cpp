// Structured rewrites of functions from 08C742D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// The length word of a string block, 12 bytes before its characters.
static u32 string_length_r260(Game &game, u32 data) { return word(game, data - 0xCu); }

} // namespace

// Copy member (a0 = string, a1 = destination, a2 = count, a3 = position): a position past the length throws 0x08B5AEDC; the
// count is cut to what is left past the position; 0 copies nothing, 1 copies a byte, others go to guest::memcpy. Returns the count.
GT_FUNCTION(0x08C742D8u, func_08C742D8, Word, (Game &game, u32 string, u32 destination, u32 count, u32 position)) {
    Frame frame(game, 0x10u);
    const Saved callers(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    VisibleRegisters registers(game);
    registers.set(0u, count);
    const u32 data = word(game, string);
    const u32 length = string_length_r260(game, data);
    if (length < position) {
        registers.leave_to_throw();
        leave_through(game, frame, throw_out_of_range_address, 0x08C74360u, {text_08CB5848});
        return 1u;
    }
    const u32 rest = length - position;
    const u32 copied = count < rest ? count : rest;
    registers.set(0u, copied);
    if (copied == 1u) {
        put8(game, destination, u8_at(game, data + position));
    } else if (copied != 0u) {
        call_address(game, guest::memcpy, {destination, data + position, copied});
    }
    return copied;
}

// Fills a3 bytes of the byte t0 at position a1 of the string a0: the room left (0x3FFFFFFC minus the length minus a2) must
// cover a3, else 0x08B5ADDC; 0x08C74B68 runs, then a non-zero a3 stores one byte or calls guest::memset. Returns the string.
GT_FUNCTION(0x08C74FACu, func_08C74FAC, Word, (Game &game, u32 string, u32 position, u32 offset, u32 length, u32 a4)) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a4)));
    Frame frame(game, 0x20u);
    const Saved callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters registers(game);
    registers.set(1u, string);
    registers.set(2u, position);
    registers.set(3u, value);
    const u32 data = word(game, string);
    const u32 room = 0x3FFFFFFCu - (string_length_r260(game, data) - offset);
    registers.set(0u, length);
    if (room < length) {
        registers.leave_to_throw();
        leave_through(game, frame, throw_length_error_address, 0x08C7506Cu, {text_08CB58B8});
        return 1u;
    }
    replace_with_gap(game, string, position, offset, length);
    if (length != 0u) {
        const u32 target = word(game, string) + position;
        if (length == 1u) {
            put8(game, target, value);
        } else {
            call_address(game, guest::memset, {target, value, length});
        }
    }
    return string;
}

// Appends the character a2 (sign-extended from a byte) a1 times to the string a0: a result longer than 0x3FFFFFFC throws
// 0x08B5ADDC; a shared or too-small buffer grows through 0x08C75840; then a byte or guest::memset writes, the length and
// flag are stored and the terminator written. Returns the string.
GT_FUNCTION(0x08C7598Cu, func_08C7598C, Word, (Game &game, u32 string, u32 count, u32 a2)) {
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(a2)));
    Frame frame(game, 0x20u);
    const Saved callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters registers(game);
    registers.set(0u, count);
    registers.set(2u, string);
    registers.set(3u, character);
    if (count != 0u) {
        u32 data = word(game, string);
        const u32 length = string_length_r260(game, data);
        const u32 new_length = count + length;
        registers.set(1u, new_length);
        if (0x3FFFFFFCu - length < count) {
            registers.leave_to_throw();
            leave_through(game, frame, throw_length_error_address, 0x08C75A68u, {text_08CB591C, length, a2, data});
            return 1u;
        }
        bool grow = word(game, data - 8u) < new_length;
        if (!grow) grow = signed_of(word(game, data - 4u)) > 0;
        u32 end_offset = length;
        if (grow) {
            reserve_string_capacity_2(game, string, new_length);
            data = word(game, string);
            end_offset = string_length_r260(game, data);
        }
        if (count == 1u) {
            put8(game, data + end_offset, character);
        } else {
            call_address(game, guest::memset, {data + end_offset, character, count});
        }
        data = word(game, string);
        put(game, data - 4u, 0u);
        put(game, data - 0xCu, new_length);
        put8(game, data + new_length, u8_at(game, &g_text_terminator));
    }
    return string;
}

// Appends a2 characters from a1 to the string a0, where the source may lie inside the string: a result longer than
// 0x3FFFFFFC throws 0x08B5ADDC; a shared or too-small buffer grows through 0x08C75840 and a source inside the old data is
// rebased onto the new data; the copy is a byte or guest::memcpy, then the length, flag and terminator. Returns the string.
GT_FUNCTION(0x08C75AF8u, func_08C75AF8, Word, (Game &game, u32 string, u32 source, u32 count)) {
    Frame frame(game, 0x20u);
    const Saved callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters registers(game);
    registers.set(0u, source);
    registers.set(1u, count);
    registers.set(3u, string);
    if (count != 0u) {
        u32 data = word(game, string);
        const u32 length = string_length_r260(game, data);
        const u32 new_length = count + length;
        registers.set(2u, new_length);
        if (0x3FFFFFFCu - length < count) {
            registers.leave_to_throw();
            leave_through(game, frame, throw_length_error_address, 0x08C75C14u, {text_08CB591C, length});
            return 1u;
        }
        bool grow = word(game, data - 8u) < new_length;
        if (!grow) grow = signed_of(word(game, data - 4u)) > 0;
        if (grow) {
            if (source < data) {
                reserve_string_capacity_2(game, string, new_length);
            } else if (data + length < source) {
                reserve_string_capacity_2(game, string, new_length);
            } else {
                const u32 offset = source - data;
                registers.set(0u, offset);
                reserve_string_capacity_2(game, string, new_length);
                source = word(game, string) + offset;
                registers.set(0u, source);
            }
            data = word(game, string);
        }
        const u32 end_offset = string_length_r260(game, data);
        if (count == 1u) {
            put8(game, data + end_offset, u8_at(game, source));
        } else {
            call_address(game, guest::memcpy, {data + end_offset, source, count});
        }
        data = word(game, string);
        put(game, data - 4u, 0u);
        put(game, data - 0xCu, new_length);
        put8(game, data + new_length, u8_at(game, &g_text_terminator));
    }
    return string;
}

// Advances the object self: -1 unless bit 3 of +0x2C is set and 0x08B61534(self + 0x24) is non-zero. The delta is
// word(self + 0xC) - word(self + 8). The object at +0x90 runs virtual +0x14: null throws through 0x08B5A9FC, a negative
// answer returns the delta; else 0x08B61A08(self + 0x24) / virtual +0x20 is added to the delta.
GT_FUNCTION(0x08C78868u, Filebuf_showmanyc, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    VisibleRegisters registers(game);
    registers.set(1u, self);
    if ((word(game, self + 0x2Cu) & 8u) == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 monitor = self + 0x24u;
    registers.set(0u, monitor);
    registers.set(2u, 0xFFFFFFFFu);
    if (func_08B61534(game, monitor) == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 delta = word(game, self + 0xCu) - word(game, self + 8u);
    const u32 object = word(game, self + 0x90u);
    registers.set(2u, delta);
    if (object == 0u) {
        registers.leave_to_throw();
        leave_through(game, frame, throw_bad_cast_address, 0x08C78944u, {0u});
        return 0u;
    }
    if (signed_of(call_virtual(game, object, 0x14u, {object}).v0) < 0) {
        return delta;
    }
    const u32 amount = get_remaining_file_size(game, monitor);
    const u32 target = word(game, self + 0x90u);
    registers.set(0u, amount);
    const u32 divisor = call_virtual(game, target, 0x20u, {target}).v0;
    return delta + static_cast<u32>(quotient(signed_of(amount), signed_of(divisor)));
}

} // namespace gt::game
