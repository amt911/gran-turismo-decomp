// Structured rewrites of functions from 08C741BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C741BC {

using namespace gt::game::structured;

namespace {

// A string representation keeps its length at data-0xC, its capacity at data-8, a shared flag at data-4, and the
// terminator byte at 0x08CDBE28.
static u32 string_length_212(Runtime &rt, u32 data) { return word(rt, data - 0xCu); }

} // namespace

// Compare member (a0 = string, a1 = position, a2 = count, a3 = other characters, t0 = their number): a position past the length
// throws 0x08B5AEDC; 0x08B36170 compares the smaller of the count and the other number, and a zero answer yields cut - number.
void func_08C741BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 number = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 data = word(rt, string);
    const u32 length = string_length_212(rt, data);
    put(rt, frame.at(0u), count);
    put(rt, frame.at(4u), number);
    if (length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});
        return;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0u), cut);
    const u32 compared = number < cut ? number : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, other, compared});
    const u32 difference = cut - number;
    give(ctx, answer == 0u ? difference : answer);
}

// Copy member (a0 = string, a1 = destination, a2 = count, a3 = position): a position past the length throws 0x08B5AEDC; the
// count is cut to what is left past the position; 0 copies nothing, 1 copies a byte, others go to guest::memcpy. Returns the count.
void func_08C742D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 position = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 data = word(rt, string);
    const u32 length = string_length_212(rt, data);
    if (length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5848u});
        return;
    }
    const u32 rest = length - position;
    const u32 copied = count < rest ? count : rest;
    if (copied == 0u) {
        give(ctx, 0u);
        return;
    }
    if (copied == 1u) {
        put8(rt, destination, u8_at(rt, data + position));
        give(ctx, copied);
        return;
    }
    call(rt, ctx, guest::memcpy, {destination, data + position, copied});
    give(ctx, copied);
}

// Fills `length` (a3) bytes of `value` (t0, sign-extended from a byte) at the string's buffer a0 plus position a1. The room
// left (0x3FFFFFFC minus the length minus a2) must cover the length, else 0x08B5ADDC; a non-zero length goes through
// 0x08C74B68 and then stores one byte or calls guest::memset. Returns the string.
void func_08C74FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 data = word(rt, string);
    const u32 room = 0x3FFFFFFCu - (string_length_212(rt, data) - offset);
    if (length > room) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB58B8u});
        return;
    }
    call(rt, ctx, 0x08C74B68u);
    if (length != 0u) {
        const u32 target = word(rt, string) + position;
        if (length == 1u) {
            put8(rt, target, value);
        } else {
            call(rt, ctx, guest::memset, {target, value, length});
        }
    }
    give(ctx, string);
}

// Calls guest::strlen(a2) and tail-calls 0x08C752BC with the caller's arguments (a0, a1, a2) and the length as a3.
void func_08C7546C(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 length = call(rt, ctx, guest::strlen, {count});
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        tail_call(ctx, 0x08C752BCu, {string, position, count, length});
    }
}

// Appends the character a2 (sign-extended from a byte) a1 times to the string a0: a result longer than 0x3FFFFFFC throws
// 0x08B5ADDC; a shared or too-small buffer grows through 0x08C75840; then a byte or guest::memset writes, the length and
// flag are stored and the terminator written. Returns the string.
void func_08C7598C(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    if (count != 0u) {
        u32 data = word(rt, string);
        const u32 length = string_length_212(rt, data);
        const u32 new_length = count + length;
        if (0x3FFFFFFCu - length < count) {
            give(ctx, 1u);
            call(rt, ctx, 0x08B5ADDCu, {0x08CB591Cu});
            return;
        }
        bool grow = word(rt, data - 8u) < new_length;
        if (!grow) grow = signed_of(word(rt, data - 4u)) > 0;
        u32 end_offset = length;
        if (grow) {
            call(rt, ctx, 0x08C75840u, {string, new_length});
            data = word(rt, string);
            end_offset = string_length_212(rt, data);
        }
        if (count == 1u) {
            put8(rt, data + end_offset, character);
        } else {
            call(rt, ctx, guest::memset, {data + end_offset, character, count});
        }
        data = word(rt, string);
        put(rt, data - 4u, 0u);
        put(rt, data - 0xCu, new_length);
        put8(rt, data + new_length, u8_at(rt, 0x08CDBE28u));
    }
    give(ctx, string);
}

// Appends a2 characters from a1 to the string a0, where the source may lie inside the string: a result longer than
// 0x3FFFFFFC throws 0x08B5ADDC; a shared or too-small buffer grows through 0x08C75840 and a source inside the old data is
// rebased onto the new data; the copy is a byte or guest::memcpy, then the length, flag and terminator. Returns the string.
void func_08C75AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    if (count != 0u) {
        u32 data = word(rt, string);
        const u32 length = string_length_212(rt, data);
        const u32 new_length = count + length;
        if (0x3FFFFFFCu - length < count) {
            give(ctx, 1u);
            call(rt, ctx, 0x08B5ADDCu, {0x08CB591Cu});
            return;
        }
        bool grow = word(rt, data - 8u) < new_length;
        if (!grow) grow = signed_of(word(rt, data - 4u)) > 0;
        if (grow) {
            if (source < data) {
                call(rt, ctx, 0x08C75840u, {string, new_length});
            } else if (data + length < source) {
                call(rt, ctx, 0x08C75840u, {string, new_length});
            } else {
                const u32 offset = source - data;
                call(rt, ctx, 0x08C75840u, {string, new_length});
                source = word(rt, string) + offset;
            }
            data = word(rt, string);
        }
        const u32 end_offset = string_length_212(rt, data);
        if (count == 1u) {
            put8(rt, data + end_offset, u8_at(rt, source));
        } else {
            call(rt, ctx, guest::memcpy, {data + end_offset, source, count});
        }
        data = word(rt, string);
        put(rt, data - 4u, 0u);
        put(rt, data - 0xCu, new_length);
        put8(rt, data + new_length, u8_at(rt, 0x08CDBE28u));
    }
    give(ctx, string);
}

// Appends a3 characters from position a2 of the string a1 onto the string a0: a position past the other length throws
// 0x08B5AEDC; the count is cut to what is left; zero returns the string; a shared or too-small buffer grows through
// 0x08C75840 (the other's data is read again after it); then a byte or guest::memcpy, the length, flag and terminator.
void func_08C75C94(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    u32 source = word(rt, other);
    const u32 other_length = string_length_212(rt, source);
    if (other_length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB591Cu});
        return;
    }
    const u32 rest = other_length - position;
    const u32 copied = count < rest ? count : rest;
    if (copied == 0u) {
        give(ctx, string);
        return;
    }
    u32 data = word(rt, string);
    u32 length = string_length_212(rt, data);
    const u32 new_length = copied + length;
    bool grow = word(rt, data - 8u) < new_length;
    if (!grow) grow = signed_of(word(rt, data - 4u)) > 0;
    if (grow) {
        call(rt, ctx, 0x08C75840u, {string, new_length});
        source = word(rt, other);
        data = word(rt, string);
        length = string_length_212(rt, data);
    }
    if (copied == 1u) {
        put8(rt, data + length, u8_at(rt, source + position));
    } else {
        call(rt, ctx, guest::memcpy, {data + length, source + position, copied});
    }
    data = word(rt, string);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, new_length);
    put8(rt, data + new_length, u8_at(rt, 0x08CDBE28u));
    give(ctx, string);
}

// Appends the text of the string a1 onto the string a0: the text length sits at data-0xC, the buffer's used length at
// block-0xC, its capacity at block-8 and the shared flag at block-4 (above zero means grow); 0x08C75840 grows, then a byte
// or guest::memcpy copies, the length and flag are stored and the terminator written. Returns a0.
void func_08C75D90(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    u32 text = word(rt, other);
    const u32 length = string_length_212(rt, text);
    if (length != 0u) {
        u32 block = word(rt, string);
        const u32 used = string_length_212(rt, block);
        const u32 needed = length + used;
        bool grow = word(rt, block - 8u) < needed;
        if (!grow) grow = signed_of(word(rt, block - 4u)) > 0;
        u32 base = used;
        if (grow) {
            call(rt, ctx, 0x08C75840u, {string, needed});
            text = word(rt, other);
            block = word(rt, string);
            base = string_length_212(rt, block);
        }
        const u32 target = block + base;
        if (length == 1u) {
            put8(rt, target, u8_at(rt, text));
        } else {
            call(rt, ctx, guest::memcpy, {target, text, length});
        }
        const u32 placed = word(rt, string);
        put(rt, placed - 4u, 0u);
        put(rt, placed - 0xCu, needed);
        put8(rt, placed + needed, u8_at(rt, 0x08CDBE28u));
    }
    give(ctx, string);
}

} // namespace st_08C741BC
} // namespace gt::game

GT_DECOMP(0x08C741BCu, gt::game::st_08C741BC::func_08C741BC, gt::ReturnKind::Word);
GT_DECOMP(0x08C742D8u, gt::game::st_08C741BC::func_08C742D8, gt::ReturnKind::Word);
GT_DECOMP(0x08C74FACu, gt::game::st_08C741BC::func_08C74FAC, gt::ReturnKind::Word);
GT_DECOMP(0x08C7546Cu, gt::game::st_08C741BC::func_08C7546C, gt::ReturnKind::Word);
GT_DECOMP(0x08C7598Cu, gt::game::st_08C741BC::func_08C7598C, gt::ReturnKind::Word);
GT_DECOMP(0x08C75AF8u, gt::game::st_08C741BC::func_08C75AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C75C94u, gt::game::st_08C741BC::func_08C75C94, gt::ReturnKind::Word);
GT_DECOMP(0x08C75D90u, gt::game::st_08C741BC::func_08C75D90, gt::ReturnKind::Word);
