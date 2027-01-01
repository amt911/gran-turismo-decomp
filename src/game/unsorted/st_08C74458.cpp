// Structured rewrites of functions from 08C74458 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies a string (a0: length at +0, bytes at +0xC) into a fresh block from 0x08C74398 (a1 = passed on as its third argument,
// a2 = extra length): writes the length, the zero word at block+8 and the terminator. Returns the byte area (block + 0xC).
GT_FUNCTION(0x08C74458u, clone_string_data, Word, (Game &game, Ptr<Object_08C74458> string, u32 allocator, u32 extra)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const Ptr<Object_08C74458_block> block = func_08C74398(game, string->f0 + extra, string->length);
    u32 length = string->f0;
    const Ptr<Object_0880D054_2> area = address_of(block->area);
    u32 terminator;
    if (length == 1u) {
        const u32 only_byte = string->inline_buffer.buffer[0u];
        terminator = g_text_terminator;
        area->buffer[0u] = only_byte;
        length = string->f0;
    } else {
        if (length != 0u) {
            gt_libc_memcpy(game, area, address_of(string->inline_buffer.buffer[0u]), length);
            length = string->f0;
        }
        terminator = g_text_terminator;
    }
    block->length = length;
    block->f8 = 0u;
    area->buffer[length] = terminator;
    return area;
}

// Grows the string's buffer (a0 = string, a1 = requested length) when it does not fit or is shared: 0x08C74458 copies into a
// new block, then unless the data is the shared empty 0x08D77498, 0x08B60804 drops a reference and, if that was the last,
// 0x08C74884 disposes it. Stores the new block at *a0.
GT_FUNCTION(0x08C75840u, reserve_string_capacity_2, Void, (Game &game, Ptr<Object_08C75840> string, u32 requested)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const Ptr<Object_0880D054_2> data = string->f0;
    if (word(game, data - 8u) == requested) {
        const u32 flag = word(game, data - 4u);
        if (signed_of(flag) <= 0) return;
    }
    const u32 length = word(game, data - 0xCu);
    const u32 wanted = requested < length ? length : requested;
    const Ptr<Object_0880D054_2> block = clone_string_data(game, data - 0xCu, frame.at(0u), wanted - length);
    const Ptr<Object_08C75840_header> header = string->f0 - 0xCu;
    if (header != &g_empty_string_rep) {
        if (signed_of(exchange_and_add(game, address_of(header->reference_count), 0xFFFFFFFFu)) <= 0) {
            func_08C74884(game, header);
        }
    }
    string->f0 = block;
}

// Appends one character (raw_character, sign-extended from a byte) to the string a0: grows the buffer with 0x08C75840 when the length
// plus one exceeds the capacity or it is shared; writes the byte, clears the flag, sets the length and the terminator.
GT_FUNCTION(0x08C758FCu, append_character_2, Word, (Game &game, Ptr<Object_08C758FC> string, u32 raw_character)) {
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(raw_character)));
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    Ptr<u8> data = string->f0;
    u32 length = word(game, data - 0xCu);
    const u32 new_length = length + 1u;
    if (word(game, data - 8u) < new_length || signed_of(word(game, data - 4u)) > 0) {
        reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(string), new_length);
        data = string->f0;
        length = word(game, data - 0xCu);
    }
    data[length] = character;
    const Ptr<u8> block = string->f0;
    put(game, block - 4u, 0u);
    put(game, block - 0xCu, new_length);
    block[new_length] = g_text_terminator;
    return 0x08CE0000u;
}

} // namespace gt::game
