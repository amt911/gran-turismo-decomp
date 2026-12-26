// Structured rewrites of functions from 08B52870 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08B5FE68u, func_08B5FE68, Word, (Game &game, u32 stream, u32 count_argument, u32 delimiter)) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    constexpr u32 kNoLimit = 0x7FFFFFFFu;
    const s32 limit = signed_of(count_argument);
    Frame frame(game, 0x30u);
    if (delimiter == kEof) {
        const u32 answer = func_08B649D4(game, stream, count_argument);
        return answer;
    }
    put(game, stream + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), stream, 1u);
    if (u8_at(game, frame.at(0u)) == 0u || limit <= 0) {
        return stream;
    }
    const u32 buffer = word(game, stream + word(game, word(game, stream) - 0xCu) + 0x78u);
    const u32 delimiter_byte = static_cast<u32>(static_cast<s8>(delimiter));
    // The character under the get pointer, refilling through slot 0x24 when the window is empty.
    const auto peek = [&]() {
        const u32 next = word(game, buffer + 8u);
        if (next < word(game, buffer + 0xCu)) return u8_at(game, next);
        return call_virtual(game, buffer, 0x24u, {buffer}).v0;
    };
    u32 current = peek();
    u32 gcount = word(game, stream + 4u);
    bool unlimited = false;
    for (;;) {
        if (signed_of(gcount) < limit && current != kEof && current != delimiter) {
            const u32 end = word(game, buffer + 0xCu);
            const u32 start = word(game, buffer + 8u);
            const s32 wanted = signed_of(static_cast<u32>(limit) - gcount);
            const s32 available = signed_of(end - start);
            put(game, frame.at(4u), static_cast<u32>(wanted));
            put(game, frame.at(8u), static_cast<u32>(available));
            u32 chunk = static_cast<u32>(wanted < available ? wanted : available);
            if (signed_of(chunk) < 2) {
                // Count the current character, step past it and read the next one.
                put(game, stream + 4u, word(game, stream + 4u) + 1u);
                u32 next;
                if (start < end) {
                    next = u8_at(game, start);
                    put(game, buffer + 8u, start + 1u);
                } else {
                    next = call_virtual(game, buffer, 0x28u, {buffer}).v0;
                }
                current = next == kEof ? kEof : peek();
                gcount = word(game, stream + 4u);
                continue;
            }
            const u32 found = func_08B79998(game, start, delimiter_byte, chunk);
            const u32 window = word(game, buffer + 8u);
            if (found != 0u) chunk = found - window;
            gcount = word(game, stream + 4u) + chunk;
            const u32 position = window + chunk;
            const bool inside = position < word(game, buffer + 0xCu);
            put(game, buffer + 8u, position);
            put(game, stream + 4u, gcount);
            if (!inside) {
                current = call_virtual(game, buffer, 0x24u, {buffer}).v0;
                gcount = word(game, stream + 4u);
                continue;
            }
            current = u8_at(game, position);
            if (signed_of(gcount) < limit) continue;
        }
        if (limit == 0x7FFFFFFF && current != kEof && current != delimiter) {
            // No limit: the count restarts at the most negative value.
            unlimited = true;
            gcount = 0x80000000u;
            put(game, stream + 4u, gcount);
            continue;
        }
        break;
    }
    if (unlimited) put(game, stream + 4u, kNoLimit);
    if (current == kEof) {
        const u32 base = stream + word(game, word(game, stream) - 0xCu);
        func_08C54CFC(game, base, word(game, base + 0x14u) | 2u);
    } else if (current == delimiter) {
        const u32 counted = word(game, stream + 4u);
        if (counted != kNoLimit) put(game, stream + 4u, counted + 1u);
        const u32 next = word(game, buffer + 8u);
        if (next < word(game, buffer + 0xCu)) {
            put(game, buffer + 8u, next + 1u);
        } else {
            call_virtual(game, buffer, 0x28u, {buffer});
        }
    }
    return stream;
}

// 0x08B61664(a0, a1, a2), then tail-calls 0x08B61484(result, a1, a2) after closing its frame.
GT_FUNCTION(0x08B617A8u, func_08B617A8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, second = a1, third = a2;
    u32 found;
    {
        Frame frame(game, 0x10u);
        found = func_08B61664(game, first);
    }
    return func_08B61484(game, found, second, third);
}

} // namespace gt::game
