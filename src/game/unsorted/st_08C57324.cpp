// Structured rewrites of functions from 08C57324 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C57324 {

using namespace gt::game::structured;

namespace {

// The next byte of the stream buffer without consuming it; the virtual reader at +0x24 when the buffer is used up.
static u32 peek_byte_673(Runtime &rt, AllegrexContext &ctx, u32 reader) {
    const u32 position = word(rt, reader + 8u);
    if (position < word(rt, reader + 0xCu)) return u8_at(rt, position);
    return call_virtual(rt, ctx, reader, 0x24u, {reader});
}

// The narrow form of a character, cached in the facet at +0x11D; virtual +0x20 (default 0) fills an empty entry.
static s32 narrow_character_673(Runtime &rt, AllegrexContext &ctx, u32 facet, s32 character) {
    const u32 entry = facet + (static_cast<u32>(character) & 0xFFu) + 0x11Du;
    const s32 cached = s8_at(rt, entry);
    if (cached != 0) return cached;
    const u32 result = call_virtual(rt, ctx, facet, 0x20u, {facet, static_cast<u32>(character), 0u});
    if (result != 0u) put8(rt, entry, result);
    return static_cast<s8>(result);
}

} // namespace

} // namespace st_08C57324
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C57324;

// Stream read of one byte into *destination: +4 of the stream says whether one was read; end of input and a failed read
// are OR-ed into the state word of the base object. Returns the stream.
GT_FUNCTION(0x08C57324u, func_08C57324, Word, (Game &game, u32 stream, u32 destination)) {
    Frame frame(game, 0x20u);
    put(game, stream + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), stream, 1u);
    u32 state = 0u;
    if (u8_at(game, frame.at(0u)) != 0u) {
        const u32 buffer = word(game, stream + word(game, word(game, stream) - 0xCu) + 0x78u);
        const u32 position = word(game, buffer + 8u);
        u32 character;
        if (position < word(game, buffer + 0xCu)) {
            character = u8_at(game, position);
            put(game, buffer + 8u, position + 1u);
        } else {
            character = call_virtual(game, buffer, 0x28u, {buffer}).v0;
        }
        if (character == 0xFFFFFFFFu) {
            state = 2u;
        } else {
            put(game, stream + 4u, 1u);
            put8(game, destination, character);
        }
    }
    if (word(game, stream + 4u) == 0u) state |= 4u;
    if (state != 0u) {
        const u32 base = stream + word(game, word(game, stream) - 0xCu);
        func_08C54CFC(game, base, word(game, base + 0x14u) | state);
    }
    return stream;
}

// Skips the white space (class bit 3 of the locale table) at the front of a stream; reaching the end sets state bit 1.
// Returns the stream.
GT_FUNCTION(0x08C58700u, func_08C58700, Word, (Game &game, u32 stream)) {
    Frame frame(game, 0x20u);
    func_08B5C450(game, frame.at(0u), stream + word(game, word(game, stream) - 0xCu) + 0x6Cu);
    const u32 classes = func_08B64C80(game, frame.at(0u));
    func_08B5D34C(game, frame.at(0u));
    const u32 reader = word(game, stream + word(game, word(game, stream) - 0xCu) + 0x78u);
    u32 character = peek_byte_673(game.rt, game.ctx, reader);
    if (character != 0xFFFFFFFFu) {
        if ((s8_at(game, word(game, classes + 0x18u) + (character & 0xFFu)) & 8) == 0) {
            return stream;
        }
        for (;;) {
            const u32 position = word(game, reader + 8u);
            if (position < word(game, reader + 0xCu)) {
                character = u8_at(game, position);
                put(game, reader + 8u, position + 1u);
            } else {
                character = call_virtual(game, reader, 0x28u, {reader}).v0;
            }
            if (character == 0xFFFFFFFFu) break;
            character = peek_byte_673(game.rt, game.ctx, reader);
            if (character == 0xFFFFFFFFu) break;
            if ((s8_at(game, word(game, classes + 0x18u) + (character & 0xFFu)) & 8) == 0) {
                return stream;
            }
        }
    }
    const u32 base = stream + word(game, word(game, stream) - 0xCu);
    func_08C54CFC(game, base, word(game, base + 0x14u) | 2u);
    return stream;
}

// Calls virtual +8 of the object with copies of the two 8-byte values a1 and a2 point at, and the low byte of a3.
GT_FUNCTION(0x08C5921Cu, func_08C5921C, Word, (Game &game, u32 object, u32 left, u32 right, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 table = word(game, object);
    const u32 right_low = word(game, right);
    const u32 left_high = word(game, left + 4u);
    const u32 left_low = word(game, left);
    const u32 right_high = word(game, right + 4u);
    const u32 method = word(game, table + 8u);
    put(game, frame.at(0x14u), left_high);
    put(game, frame.at(0x10u), left_low);
    put(game, frame.at(0xCu), right_high);
    put(game, frame.at(0x8u), right_low);
    return call_pointer(game, method, {object, frame.at(0x10u), frame.at(0x8u), flag}).v0;
}

// Destructor: sets the vtable 0x08CDBAD8, frees the three buffers at +8, +0x14 and +0x1C when the flag at +0x64 says
// they are owned, then runs the base destructors.
GT_FUNCTION(0x08C596A4u, func_08C596A4, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 owns_buffers = u8_at(game, object + 0x64u);
        put(game, object, 0x08CDBAD8u);
        if (owns_buffers != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu}) {
                const u32 buffer = word(game, object + offset);
                if (buffer != 0u) func_08B61FC0(game, buffer);
            }
        }
        func_08B5C280(game, object);
    }
    func_08B64654(game, object);
}

// Calls virtual +0xC of the object with a copy of the (word, byte) record at a1, a2 and the signed byte a3; returns the
// call's v0 and, in v1, the stack word whose low byte is the call's v1.
GT_FUNCTION(0x08C59BE8u, func_08C59BE8, DoubleWord, (Game &game, u32 object, u32 record, u32 a2, u32 a3)) {
    const u32 flag = static_cast<u32>(static_cast<s8>(a3));
    Frame frame(game, 0x30u);
    const u32 table = word(game, object);
    const u32 tag = u8_at(game, record + 4u);
    const u32 value = word(game, record);
    const u32 method = word(game, table + 0xCu);
    put8(game, frame.at(0xCu), tag);
    put(game, frame.at(0x8u), value);
    high_word_before(game, tag);
    const GuestResult both = call_pointer(game, method, {object, frame.at(0x8u), a2, flag});
    const u32 result = both.v0;
    put8(game, frame.at(4u), both.v1);
    return pair(result, word(game, frame.at(4u)));
}

// Forwards to virtual +0x10 of the object with the arguments unchanged.
GT_FUNCTION(0x08C5A5E4u, func_08C5A5E4, Word, (Game &game, u32 a0)) {
    const u32 table = word(game, a0);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x10u), {a0}).v0;
}

// Writes the digits of the 64-bit number (a2 low, a3 high) backwards from `end` (a0), at least one; t0 is the digit
// table and t1 the format flags (octal, hexadecimal with 0x4000 choosing the second alphabet, else decimal). Returns the length.
GT_FUNCTION(0x08C5B850u, func_08C5B850, Word, (Game &game, u32 end, u32, u32 low, u32 high, u32 table, u32 flags)) {
    Frame frame(game, 0x20u);
    const u32 base_flags = flags & 0x4Au;
    u32 cursor = end;
    if (base_flags == 0x40u) {
        do {
            const u32 digit = u8_at(game, table + (low & 7u) + 4u);
            low = (high << 29u) | (low >> 3u);
            high >>= 3u;
            put8(game, --cursor, digit);
        } while ((low | high) != 0u);
    } else if (base_flags == 8u) {
        const u32 digits = table + ((flags & 0x4000u) != 0u ? 0x14u : 4u);
        do {
            const u32 digit = u8_at(game, digits + (low & 0xFu));
            low = (high << 28u) | (low >> 4u);
            high >>= 4u;
            put8(game, --cursor, digit);
        } while ((low | high) != 0u);
    } else {
        do {
            const u32 last_digit = static_cast<u32>(func_08B708C4(game, low, high, 10u, 0u));
            put8(game, --cursor, u8_at(game, table + last_digit + 4u));
            const u64 rest = func_08B702B4(game, low, high, 10u, 0u);
            low = static_cast<u32>(rest);
            high = static_cast<u32>(rest >> 32);
        } while ((low | high) != 0u);
    }
    return end - cursor;
}

} // namespace gt::game
