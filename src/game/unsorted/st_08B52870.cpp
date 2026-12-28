// Structured rewrites of functions from 08B52870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// istream::ignore(stream, count, delimiter): skips up to `count` characters of the stream buffer, consuming the delimiter.
// A count of 0x7FFFFFFF means no limit; a delimiter of -1 goes to the overload at 0x08B649D4. Returns the stream.
GT_FUNCTION(0x08B5FE68u, func_08B5FE68, Word, (Game &game, Ptr<Object_08B5FE68> stream, u32 count_argument, u32 delimiter)) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    constexpr u32 kNoLimit = 0x7FFFFFFFu;
    const s32 limit = signed_of(count_argument);
    Frame frame(game, 0x30u);
    if (delimiter == kEof) {
        const u32 answer = func_08B649D4(game, stream, count_argument);
        return answer;
    }
    stream->f4 = 0u;
    func_08C55FDC(game, frame.at(0u), pointer_cast<Object_08C55FDC_1>(stream), 1u);
    if (u8_at(game, frame.at(0u)) == 0u || limit <= 0) {
        return stream;
    }
    const Ptr<Object_08B5FE68_buffer> buffer = word(game, stream + word(game, stream->f0 - 0xCu) + 0x78u);
    const u32 delimiter_byte = static_cast<u32>(static_cast<s8>(delimiter));
    // The character under the get pointer, refilling through slot 0x24 when the window is empty.
    const auto peek = [&]() {
        const u32 next = buffer->f8;
        if (next < buffer->fC) return u32(Ptr<Object_08B5FE68_next>(next)->f0);
        return call_virtual(game, buffer, 0x24u, {buffer}).v0;
    };
    u32 current = peek();
    u32 gcount = stream->f4;
    bool unlimited = false;
    for (;;) {
        if (signed_of(gcount) < limit && current != kEof && current != delimiter) {
            const u32 end = buffer->fC;
            const Ptr<Object_08B5FE68_next> start = buffer->f8;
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
                    buffer->f8 = start + 1u;
                } else {
                    next = call_virtual(game, buffer, 0x28u, {buffer}).v0;
                }
                current = next == kEof ? kEof : peek();
                gcount = stream->f4;
                continue;
            }
            const u32 found = func_08B79998(game, address_of(start->f0), delimiter_byte, chunk);
            const Ptr<Object_08B5FE68_next> window = buffer->f8;
            if (found != 0u) chunk = found - window;
            gcount = stream->f4 + chunk;
            const Ptr<Object_08B5FE68_next> position = window + chunk;
            const bool inside = position < buffer->fC;
            buffer->f8 = position;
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
        const Ptr<Object_08B5FE68_base> base = stream + word(game, stream->f0 - 0xCu);
        func_08C54CFC(game, pointer_cast<Object_08C54CFC>(base), base->f14 | 2u);
    } else if (current == delimiter) {
        const u32 counted = stream->f4;
        if (counted != kNoLimit) stream->f4 = counted + 1u;
        const u32 next = buffer->f8;
        if (next < buffer->fC) {
            buffer->f8 = next + 1u;
        } else {
            call_virtual(game, buffer, 0x28u, {buffer});
        }
    }
    return stream;
}

// 0x08B61664(a0, a1, a2), then tail-calls 0x08B61484(result, a1, a2) after closing its frame.
GT_FUNCTION(0x08B617A8u, func_08B617A8, Word, (Game &game, Ptr<Object_08B61674> a0, u32 a1, u32 a2)) {
    const Ptr<Object_08B61674> first = a0;
    const u32 second = a1;
    const u32 third = a2;
    u32 found;
    {
        Frame frame(game, 0x10u);
        found = func_08B61664(game, pointer_cast<Object_08B61664>(first));
    }
    return func_08B61484(game, found, second, third);
}

} // namespace gt::game
