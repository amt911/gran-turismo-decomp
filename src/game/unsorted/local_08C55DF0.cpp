// Functions that share the helpers of this file.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_virtual(Game &game, u32 object, u32 slot) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, object);
    answer = word(game, kept_v1 + slot);
    return call_pointer(game, answer, {object}).v0;
}

bool is_space(Runtime &rt, u32 table, u32 character) {
    const u32 flags = u8_at(rt, word(rt, table + 0x18u) + (character & 0xFFu));
    return ((static_cast<u32>(static_cast<s32>(static_cast<s8>(flags)))) & 8u) != 0u;
}

} // namespace

GT_FUNCTION(0x08C55DF0u, func_08C55DF0, Word, (Game &game, u32 out, u32 text, u32 a2)) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    const u32 noskipws = a2 & 0xFFu;
    // The original's frame: 0x20 bytes (s0-s3 / ra spilled at sp + 0 .. 0x10, restored before every exit).
    Frame frame(game, 0x20u);

    u32 vtable = word(game, text);  // a3, read before the store to `out`
    put8(game, out, 0u);
    u32 bits = 0u;                // a1: eofbit (2) when the white-space run ended at end of file
    bool skip = false;
    if (word(game, text + word(game, vtable - 0xCu) + 0x14u) == 0u) {
        const u32 tie = word(game, text + word(game, vtable - 0xCu) + 0x70u);
        if (tie != 0u) {
            func_08C70238(game, tie);
            vtable = word(game, text);
        }
        if (noskipws == 0u) skip = (word(game, text + word(game, vtable - 0xCu) + 0xCu) & 0x1000u) != 0u;
    }
    if (skip) {
        const u32 buffer = word(game, text + word(game, vtable - 0xCu) + 0x78u);
        u32 character;
        if (word(game, buffer + 8u) < word(game, buffer + 0xCu)) {
            character = u8_at(game, word(game, buffer + 8u));
        } else {
            character = own_call_virtual(game, buffer, 0x24u);
            vtable = word(game, text);
        }
        const u32 table = word(game, text + word(game, vtable - 0xCu) + 0x7Cu);
        if (table == 0u) {
            // No facet: std::__throw_bad_cast (never returns).
            return static_cast<u32>(func_08B5A9FC(game));
        }
        if (character == kEof) {
            bits = 2u;
        } else if (is_space(game, table, character)) {
            for (;;) {
                u32 next;
                const u32 cursor = word(game, buffer + 8u);
                if (cursor < word(game, buffer + 0xCu)) {
                    next = u8_at(game, cursor);
                    put(game, buffer + 8u, cursor + 1u);
                } else {
                    next = own_call_virtual(game, buffer, 0x28u);
                }
                u32 following = kEof;
                if (next != kEof) {
                    const u32 peek = word(game, buffer + 8u);
                    if (peek < word(game, buffer + 0xCu)) {
                        following = u8_at(game, peek);
                    } else {
                        following = own_call_virtual(game, buffer, 0x24u);
                    }
                }
                vtable = word(game, text);
                if (following == kEof) {
                    bits = 2u;
                    break;
                }
                if (!is_space(game, table, following)) break;
            }
        }
    }
    const u32 record = text + word(game, vtable - 0xCu);
    const u32 held = word(game, record + 0x14u);
    if (held != 0u || bits != 0u) {
        frame.close();
        return func_08C54CFC(game, record, held | bits | 4u);
    }
    put8(game, out, 1u);
    return 1u;
}

} // namespace gt::game
