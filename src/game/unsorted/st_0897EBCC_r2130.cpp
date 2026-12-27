// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08990A1Cu, func_08990A1C, Word, (Game &game, Ptr<Object_0898D854> reader)) {
    Frame frame(game, 0x150u);
    const u32 buffer = frame.at(0x1Cu);
    const u32 slot_index = frame.at(0x18u);
    const u32 string_holder = frame.at(0x10u);
    const u32 line_holder = frame.at(0xCu);
    const u32 final_holder = frame.at(8u);
    const u32 first_holder = frame.at(0x14u);
    // Drops the string a holder holds: the static empty string 0x08D74FD0 needs no release.
    const auto release_holder = [&](u32 holder, u32 flag) {
        if (holder - 0xCu != 0x08D74FD0u &&
            static_cast<s32>(func_08B60804(game, holder - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, holder - 0xCu);
    };
    const Ptr<Object_08A39BE0> stream = reader->f12C.f0[0u];
    if (stream == 0u) {
        return 0u;
    }
    const u32 stream_length = stream->f14.fC;
    const u32 length = func_08A39BE0(game, stream, buffer, 0x101u);
    if (static_cast<s32>(length) <= 0) {
        return 0u;
    }
    u32 lines = 0u;
    const u32 index = reader->f224.f0;
    const Ptr<Object_0898DC1C_first> limit = reader->f220.f0;
    put8(game, buffer + length, 0u);
    put(game, slot_index, 0xFFFFFFFFu);
    if (index != limit) {
        put(game, slot_index, index);
        func_0898D9E8(game, reader, slot_index, 0x80u, 0xFFFFFFFFu);
    } else {
        put(game, first_holder, 0x08D74FDCu);
        func_08B855E0(game, reader + 0x228u + index * 4u, first_holder);
        release_holder(word(game, first_holder), frame.at(3u));
        const u32 current = reader->f224.f0;
        reader->f428[current] = 1u;
        put(game, slot_index, current);
        func_0898D9E8(game, reader, address_of(reader->f224), 0x80u, 1u);
        if (reader->f224.f0 == reader->f220.f0)
            func_0898D9E8(game, reader, address_of(reader->f220), 0x80u, 1u);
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
            const Ptr<Object_08808608> slot = reader + 0x228u + word(game, slot_index) * 4u;
            if (letter == '\n') {
                put8(game, buffer + end, 0u);
                func_08B85EB8(game, string_holder, buffer + start, frame.at(5u));
                func_08B89054(game, pointer_cast<Object_08B89054>(slot), string_holder);
                release_holder(word(game, string_holder), frame.at(2u));
                put(game, line_holder, 0x08D74FDCu);
                func_08B855E0(game, reader + 0x228u + reader->f224.f0 * 4u, line_holder);
                release_holder(word(game, line_holder), frame.at(1u));
                const u32 current = reader->f224.f0;
                reader->f428[current] = 1u;
                put(game, slot_index, current);
                func_0898D9E8(game, reader, address_of(reader->f224), 0x80u, 1u);
                if (reader->f224.f0 == reader->f220.f0)
                    func_0898D9E8(game, reader, address_of(reader->f220), 0x80u, 1u);
                lines += 1u;
            } else {
                func_08B85EB8(game, final_holder, buffer + start, frame.at(4u));
                func_08B89054(game, pointer_cast<Object_08B89054>(slot), final_holder);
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

