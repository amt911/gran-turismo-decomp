// Functions that share the helpers of this file.
#include "gt/types/08C5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_virtual(Game &game, u32 object, u32 slot) {
    u32 answer = 0u;
    u32 vtable = 0u;
    vtable = word(game, object);
    answer = word(game, vtable + slot);
    return call_pointer(game, answer, {object}).v0;
}

bool is_space(Game &game, u32 table, u32 character) {
    const u32 flags = u8_at(game, word(game, table + 0x18u) + (character & 0xFFu));
    return ((static_cast<u32>(static_cast<s32>(static_cast<s8>(flags)))) & 8u) != 0u;
}

} // namespace

GT_FUNCTION(0x08C55DF0u, prepare_stream_for_input, Word, (Game &game, Ptr<u8> out, Ptr<Object_08C55DF0_1> text, u32 noskipws_word)) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    const u32 noskipws = noskipws_word & 0xFFu;
    // The original's frame: 0x20 bytes (s0-s3 / ra spilled at sp + 0 .. 0x10, restored before every exit).
    GT_FRAME(0x20u);

    u32 vtable = text->method_table;  // a3, read before the store to `out`
    *out = 0u;
    u32 bits = 0u;                // a1: eofbit (2) when the white-space run ended at end of file
    bool skip = false;
    if (word(game, text + word(game, vtable - 0xCu) + 0x14u) == 0u) {
        const u32 tie = word(game, text + word(game, vtable - 0xCu) + 0x70u);
        if (tie != 0u) {
            flush_stream(game, tie);
            vtable = text->method_table;
        }
        if (noskipws == 0u) skip = (word(game, text + word(game, vtable - 0xCu) + 0xCu) & 0x1000u) != 0u;
    }
    if (skip) {
        const Ptr<Object_08C55DF0_buffer> buffer = word(game, text + word(game, vtable - 0xCu) + 0x78u);
        u32 character;
        if (buffer->cursor < buffer->end) {
            character = buffer->cursor->f0;
        } else {
            character = own_call_virtual(game, buffer, 0x24u);
            vtable = text->method_table;
        }
        const u32 table = word(game, text + word(game, vtable - 0xCu) + 0x7Cu);
        if (table == 0u) {
            // No facet: std::__throw_bad_cast (never returns).
            throw_bad_cast(game);
            return 0u;
        }
        if (character == kEof) {
            bits = 2u;
        } else if (is_space(game, table, character)) {
            for (;;) {
                u32 next;
                const Ptr<Object_08C55DF0_cursor> cursor = buffer->cursor;
                if (cursor < buffer->end) {
                    next = cursor->f0;
                    buffer->cursor = cursor + 1u;
                } else {
                    next = own_call_virtual(game, buffer, 0x28u);
                }
                u32 following = kEof;
                if (next != kEof) {
                    const Ptr<Object_08C55DF0_cursor> peek = buffer->cursor;
                    if (peek < buffer->end) {
                        following = peek->f0;
                    } else {
                        following = own_call_virtual(game, buffer, 0x24u);
                    }
                }
                vtable = text->method_table;
                if (following == kEof) {
                    bits = 2u;
                    break;
                }
                if (!is_space(game, table, following)) break;
            }
        }
    }
    const Ptr<Object_08C55DF0_record> record = text + word(game, vtable - 0xCu);
    const u32 held = record->f14;
    if (held != 0u || bits != 0u) {
        frame.close();
        return Ios_clear(game, pointer_cast<Object_08C54CFC>(record), held | bits | 4u);
    }
    *out = 1u;
    return 1u;
}

} // namespace gt::game
