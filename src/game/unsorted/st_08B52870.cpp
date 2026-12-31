// Structured rewrites of functions from 08B52870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// istream::ignore(stream, count, delimiter): skips up to `count` characters of the stream buffer, consuming the delimiter.
// A count of 0x7FFFFFFF means no limit; a delimiter of -1 goes to the overload at 0x08B649D4. Returns the stream.
GT_FUNCTION(0x08B5FE68u, ignore_until_delimiter, Word, (Game &game, Ptr<Object_08B5FE68> stream, u32 count_argument, u32 delimiter)) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    constexpr u32 kNoLimit = 0x7FFFFFFFu;
    const s32 limit = signed_of(count_argument);
    GT_FRAME(0x30u);
    if (delimiter == kEof) {
        const u32 answer = ignore_characters(game, stream, count_argument);
        return answer;
    }
    stream->f4 = 0u;
    forward_locale_digit_step(game, frame.at(0u), pointer_cast<Object_08C55FDC_1>(stream), 1u);
    return catching(game, [&]() -> u32 {
        if (u8_at(game, frame.at(0u)) == 0u || limit <= 0) {
            return stream;
        }
        const Ptr<Object_08B5FE68_buffer> buffer = word(game, stream + word(game, stream->base_pointer - 0xCu) + 0x78u);
        const u32 delimiter_byte = static_cast<u32>(static_cast<s8>(delimiter));
        // The character under the get pointer, refilling through slot 0x24 when the window is empty.
        const auto peek = [&]() {
            const u32 next = buffer->current;
            if (next < buffer->end) return u32(Ptr<Object_08B5FE68_next>(next)->f0);
            return call_virtual(game, buffer, 0x24u, {buffer}).v0;
        };
        u32 current = peek();
        u32 gcount = stream->f4;
        bool unlimited = false;
        for (;;) {
            if (signed_of(gcount) < limit && current != kEof && current != delimiter) {
                const u32 end = buffer->end;
                const Ptr<Object_08B5FE68_next> start = buffer->current;
                const s32 wanted = signed_of(static_cast<u32>(limit) - gcount);
                const s32 available = signed_of(end - start);
                put(game, frame.at(4u), static_cast<u32>(wanted));
                put(game, frame.at(8u), static_cast<u32>(available));
                u32 chunk = static_cast<u32>(wanted < available ? wanted : available);
                if (signed_of(chunk) < 2) {
                    // Count the current character, step past it and read the next one.
                    stream->f4 += 1u;
                    u32 next;
                    if (start < end) {
                        next = start->f0;
                        buffer->current = start + 1u;
                    } else {
                        next = call_virtual(game, buffer, 0x28u, {buffer}).v0;
                    }
                    current = next == kEof ? kEof : peek();
                    gcount = stream->f4;
                    continue;
                }
                const u32 found = find_byte_in_memory(game, address_of(start->f0), delimiter_byte, chunk);
                const Ptr<Object_08B5FE68_next> window = buffer->current;
                if (found != 0u) chunk = found - window;
                gcount = stream->f4 + chunk;
                const Ptr<Object_08B5FE68_next> position = window + chunk;
                const bool inside = position < buffer->end;
                buffer->current = position;
                stream->f4 = gcount;
                if (!inside) {
                    current = call_virtual(game, buffer, 0x24u, {buffer}).v0;
                    gcount = stream->f4;
                    continue;
                }
                current = position->f0;
                if (signed_of(gcount) < limit) continue;
            }
            if (limit == 0x7FFFFFFF && current != kEof && current != delimiter) {
                // No limit: the count restarts at the most negative value.
                unlimited = true;
                gcount = 0x80000000u;
                stream->f4 = gcount;
                continue;
            }
            break;
        }
        if (unlimited) stream->f4 = kNoLimit;
        if (current == kEof) {
            const Ptr<Object_08B5FE68_base> base = stream + word(game, stream->base_pointer - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->flags | 2u);
        } else if (current == delimiter) {
            const u32 counted = stream->f4;
            if (counted != kNoLimit) stream->f4 = counted + 1u;
            const u32 next = buffer->current;
            if (next < buffer->end) {
                buffer->current = next + 1u;
            } else {
                call_virtual(game, buffer, 0x28u, {buffer});
            }
        }
        return stream;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, stream, exception);
        return stream;
    });
}

// Calls 0x08B61664 on the object, then, with its own frame closed, 0x08B61484 on the result with the buffer and count.
GT_FUNCTION(0x08B617A8u, write_to_stream_3, Word, (Game &game, Ptr<Object_08B61674> object, u32 buffer, u32 count)) {
    u32 stream;
    {
        GT_FRAME(0x10u);
        stream = func_08B61664(game, pointer_cast<Object_08B61664>(object));
    }
    return write_all_bytes(game, stream, buffer, count);
}

} // namespace gt::game
