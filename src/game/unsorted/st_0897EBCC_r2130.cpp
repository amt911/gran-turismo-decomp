// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0897EBCC_r2130 {

using namespace gt::game::structured;

} // namespace st_0897EBCC_r2130
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0897EBCC_r2130;

// Reads up to 0x100 bytes from the reader's stream (reader+0x12C) into a stack buffer, splits them into lines at '\n'
// and stores each line's string in the slot array at reader+0x228, advancing the counters at +0x224/+0x220;
// returns the number of lines stored (0 when the stream is missing or the read fails).
GT_FUNCTION(0x08990A1Cu, read_stream_lines, Word, (Game &game, Ptr<mTextBoxFace> reader)) {
    GT_FRAME(0x150u);
    const u32 buffer = frame.at(0x1Cu);
    GT_LOCAL(Object_0898D9E8_1, slot_index, 0x18u);
    const u32 string_holder = frame.at(0x10u);
    GT_LOCAL(u32, line_holder, 0xCu);
    const u32 final_holder = frame.at(8u);
    GT_LOCAL(u32, first_holder, 0x14u);
    // Drops the string a holder holds: the static empty string 0x08D74FD0 needs no release.
    const auto release_holder = [&](u32 holder, u32 flag) {
        if (holder - 0xCu != &g_empty_string_sentinel &&
            static_cast<s32>(exchange_and_add(game, holder - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, holder - 0xCu);
    };
    const Ptr<Object_08A39BE0> stream = reader->stream_holder;
    if (stream == 0u) {
        return 0u;
    }
    const u32 stream_length = stream->ring_buffer.held;
    const u32 length = read_buffer_locked(game, stream, buffer, 0x101u);
    if (static_cast<s32>(length) <= 0) {
        return 0u;
    }
    u32 lines = 0u;
    const u32 index = reader->end_index.ring_index;
    const u32 limit = reader->begin_index.ring_index;
    put8(game, buffer + length, 0u);
    slot_index.ring_index = 0xFFFFFFFFu;
    if (index != limit) {
        slot_index.ring_index = index;
        advance_ring_index(game, reader, &slot_index, 0x80u, 0xFFFFFFFFu);
    } else {
        first_holder = &g_empty_string_table;
        String_assign(game, reader + 0x228u + index * 4u, &first_holder);
        release_holder(first_holder, frame.at(3u));
        const u32 current = reader->end_index.ring_index;
        reader->line_counts[current] = 1u;
        slot_index.ring_index = current;
        advance_ring_index(game, reader, address_of(reader->end_index), 0x80u, 1u);
        if (reader->end_index.ring_index == reader->begin_index.ring_index)
            advance_ring_index(game, reader, address_of(reader->begin_index), 0x80u, 1u);
        lines = 1u;
    }
    if (static_cast<s32>(stream_length) > 0) {
        u32 start = 0u;
        u32 position = 0u;
        do {
            // The byte at stream_length is looked at too: a '\n' there still ends a line.
            u32 end = position;
            s32 letter = s8_at(game, buffer + end);
            while (letter != '\n' && signed_of(end) < signed_of(stream_length)) letter = s8_at(game, buffer + ++end);
            const Ptr<u32> slot = reader + 0x228u + slot_index.ring_index * 4u;
            if (letter == '\n') {
                put8(game, buffer + end, 0u);
                String_from_text(game, string_holder, buffer + start, frame.at(5u));
                append_byte_string_in_place(game, pointer_cast<Object_08B89054>(slot), string_holder);
                release_holder(word(game, string_holder), frame.at(2u));
                line_holder = &g_empty_string_table;
                String_assign(game, reader + 0x228u + reader->end_index.ring_index * 4u, &line_holder);
                release_holder(line_holder, frame.at(1u));
                const u32 current = reader->end_index.ring_index;
                reader->line_counts[current] = 1u;
                slot_index.ring_index = current;
                advance_ring_index(game, reader, address_of(reader->end_index), 0x80u, 1u);
                if (reader->end_index.ring_index == reader->begin_index.ring_index)
                    advance_ring_index(game, reader, address_of(reader->begin_index), 0x80u, 1u);
                lines += 1u;
            } else {
                String_from_text(game, final_holder, buffer + start, frame.at(4u));
                append_byte_string_in_place(game, pointer_cast<Object_08B89054>(slot), final_holder);
                release_holder(word(game, final_holder), frame.at(0u));
            }
            position = end + 1u;
            if (!(static_cast<s32>(position) < static_cast<s32>(stream_length))) break;
            start = position;
        } while (true);
    }
    return lines;
}

} // namespace gt::game

