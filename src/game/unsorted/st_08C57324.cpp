// Structured rewrites of functions from 08C57324 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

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
GT_FUNCTION(0x08C57324u, read_character_2, Word, (Game &game, Ptr<Object_08C57324> stream, Ptr<u8> destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    stream->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(stream), 1u);
    u32 state = 0u;
    catching(game, [&] {
        if (local_0 != 0u) {
            const Ptr<Object_08C57324_buffer> buffer = word(game, stream + word(game, stream->method_table - 0xCu) + 0x78u);
            const Ptr<Object_08C57324_position> position = buffer->position;
            u32 character;
            if (position < buffer->end) {
                character = position->character;
                buffer->position = position + 1u;
            } else {
                character = call_virtual(game, buffer, 0x28u, {buffer}).v0;
            }
            if (character == 0xFFFFFFFFu) {
                state = 2u;
            } else {
                stream->f4 = 1u;
                *destination = character;
            }
        }
    }, [&](u32 exception) {
        mark_stream(game, stream, exception);
        state = 0u;
    });
    if (stream->f4 == 0u) state |= 4u;
    if (state != 0u) {
        const Ptr<Object_08C57324_base> base = stream + word(game, stream->method_table - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->flags | state);
    }
    return stream;
}

// Skips the white space (class bit 3 of the locale table) at the front of a stream; reaching the end sets state bit 1.
// Returns the stream.
GT_FUNCTION(0x08C58700u, skip_whitespace, Word, (Game &game, Ptr<u32> stream)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B5C450, local_0, 0u);
    copy_shared_reference(game, &local_0, stream + word(game, *stream - 0xCu) + 0x6Cu);
    const Ptr<Object_08C58700_classes> classes = get_entry_for_locale_id(game, pointer_cast<Object_08B64C80>(&local_0));
    release_reference_3(game, &local_0);
    const Ptr<Object_08C58700_reader> reader = word(game, stream + word(game, *stream - 0xCu) + 0x78u);
    u32 character = peek_byte_673(game.rt, game.ctx, reader);
    if (character != 0xFFFFFFFFu) {
        if ((s8_at(game, classes->f18 + (character & 0xFFu)) & 8) == 0) {
            return stream;
        }
        for (;;) {
            const Ptr<Object_08C58700_position> position = reader->position;
            if (position < reader->end_position) {
                character = position->f0;
                reader->position = position + 1u;
            } else {
                character = call_virtual(game, reader, 0x28u, {reader}).v0;
            }
            if (character == 0xFFFFFFFFu) break;
            character = peek_byte_673(game.rt, game.ctx, reader);
            if (character == 0xFFFFFFFFu) break;
            if ((s8_at(game, classes->f18 + (character & 0xFFu)) & 8) == 0) {
                return stream;
            }
        }
    }
    const Ptr<Object_08C58700_base> base = stream + word(game, *stream - 0xCu);
    Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->f14 | 2u);
    return stream;
}

// Calls virtual +8 of the object with copies of the two 8-byte values a1 and a2 point at, and the low byte of flag_word.
GT_FUNCTION(0x08C5921Cu, call_virtual_with_pairs_and_flag, Word, (Game &game, Ptr<Object_08C5921C> object, Ptr<Object_08C5921C_1> left, Ptr<Object_08C5921C_2> right, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_8, 8u);
    const Ptr<Object_08C5921C_table> table = object->method_table;
    const u32 right_low = right->low_part;
    const u32 left_high = left->high_part;
    const u32 left_low = left->low_part;
    const u32 right_high = right->f4;
    const u32 method = table->method;
    put(game, frame.at(0x14u), left_high);
    put(game, frame.at(0x10u), left_low);
    local_8[1] = right_high;
    local_8[0] = right_low;
    return call_pointer(game, method, {object, frame.at(0x10u), address_of(local_8[0]), flag}).v0;
}

// Destructor: sets the vtable 0x08CDBAD8, frees the three buffers at +8, +0x14 and +0x1C when the flag at +0x64 says
// they are owned, then runs the base destructors.
GT_FUNCTION(0x08C596A4u, NumpunctCache_destroy_and_free, Void, (Game &game, Ptr<Object_08C595BC> object)) {
    {
        GT_FRAME(0x10u);
        const u32 owns_buffers = object->owns_buffers;
        object->method_table = methods_08CDBAD8;
        if (owns_buffers != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu}) {
                const u32 buffer = word(game, object + offset);
                if (buffer != 0u) operator_delete_array(game, buffer);
            }
        }
        func_08B5C280(game, address_of(object->method_table));
    }
    operator_delete(game, object);
}

// Calls virtual +0xC of the object with a copy of the (word, byte) record, `argument` and the signed byte `byte_argument`;
// returns the call's first result word and, second, the stack word whose low byte is the call's second result word.
GT_FUNCTION(0x08C59BE8u, func_08C59BE8, DoubleWord, (Game &game, Ptr<Object_08C59BE8> object, Ptr<Object_08C59BE8_1> record, u32 argument, u32 byte_argument)) {
    const u32 signed_byte = static_cast<u32>(static_cast<s8>(byte_argument));
    GT_FRAME(0x30u);
    const Ptr<Object_08C59BE8_table> table = object->f0;
    const u32 record_byte = record->f4;
    const u32 record_word = record->f0;
    const u32 method = table->method;
    put8(game, frame.at(0xCu), record_byte);
    put(game, frame.at(0x8u), record_word);
    high_word_before(game, record_byte);
    const GuestResult returned = call_pointer(game, method, {object, frame.at(0x8u), argument, signed_byte});
    const u32 first_result = returned.v0;
    put8(game, frame.at(4u), returned.v1);
    return pair(first_result, word(game, frame.at(4u)));
}

// Forwards to virtual +0x10 of the object with the arguments unchanged.
GT_FUNCTION(0x08C5A5E4u, func_08C5A5E4, Word, (Game &game, Ptr<Object_08C5A5E4> self)) {
    const Ptr<Object_08C5A5E4_table> table = self->table;
    low_word_before(game, table);
    return call_address(game, table->f10, {self}).v0;
}

// Writes the digits of the 64-bit number (a2 low, a3 high) backwards from `end` (a0), at least one; t0 is the digit
// table and t1 the format flags (octal, hexadecimal with 0x4000 choosing the second alphabet, else decimal). Returns the length.
GT_FUNCTION(0x08C5B850u, write_uint64_digits_backwards, Word, (Game &game, u32 end, u32, u32 low, u32 high, Ptr<u8> table, u32 flags)) {
    GT_FRAME(0x20u);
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
            const u32 last_digit = static_cast<u32>(modulo_unsigned_int64(game, low, high, 10u, 0u));
            put8(game, --cursor, table[last_digit + 4u]);
            const u64 rest = divide_unsigned_int64(game, low, high, 10u, 0u);
            low = static_cast<u32>(rest);
            high = static_cast<u32>(rest >> 32);
        } while ((low | high) != 0u);
    }
    return end - cursor;
}

} // namespace gt::game
