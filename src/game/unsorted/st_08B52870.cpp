// Structured rewrites of functions from 08B52870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B52870 {

using namespace gt::game::structured;

// istream::ignore(stream, count, delimiter): skips up to `count` characters of the stream buffer, consuming the delimiter.
// A count of 0x7FFFFFFF means no limit; a delimiter of -1 goes to the overload at 0x08B649D4. Returns the stream.
void func_08B5FE68(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    constexpr u32 kNoLimit = 0x7FFFFFFFu;
    const u32 stream = argument(ctx, 0);
    const u32 count_argument = argument(ctx, 1);
    const s32 limit = signed_of(count_argument);
    const u32 delimiter = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (delimiter == kEof) {
        call(rt, ctx, 0x08B649D4u, {stream, count_argument, delimiter, argument(ctx, 3)});
        give(ctx, given(ctx));
        return;
    }
    put(rt, stream + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 1u});
    if (u8_at(rt, frame.at(0u)) == 0u || limit <= 0) {
        give(ctx, stream);
        return;
    }
    const u32 buffer = word(rt, stream + word(rt, word(rt, stream) - 0xCu) + 0x78u);
    const u32 delimiter_byte = static_cast<u32>(static_cast<s8>(delimiter));
    // The character under the get pointer, refilling through slot 0x24 when the window is empty.
    const auto peek = [&]() {
        const u32 next = word(rt, buffer + 8u);
        if (next < word(rt, buffer + 0xCu)) return u8_at(rt, next);
        return call_virtual(rt, ctx, buffer, 0x24u, {buffer});
    };
    u32 current = peek();
    u32 gcount = word(rt, stream + 4u);
    bool unlimited = false;
    for (;;) {
        if (signed_of(gcount) < limit && current != kEof && current != delimiter) {
            const u32 end = word(rt, buffer + 0xCu);
            const u32 start = word(rt, buffer + 8u);
            const s32 wanted = signed_of(static_cast<u32>(limit) - gcount);
            const s32 available = signed_of(end - start);
            put(rt, frame.at(4u), static_cast<u32>(wanted));
            put(rt, frame.at(8u), static_cast<u32>(available));
            u32 chunk = static_cast<u32>(wanted < available ? wanted : available);
            if (signed_of(chunk) < 2) {
                // Count the current character, step past it and read the next one.
                put(rt, stream + 4u, word(rt, stream + 4u) + 1u);
                u32 next;
                if (start < end) {
                    next = u8_at(rt, start);
                    put(rt, buffer + 8u, start + 1u);
                } else {
                    next = call_virtual(rt, ctx, buffer, 0x28u, {buffer});
                }
                current = next == kEof ? kEof : peek();
                gcount = word(rt, stream + 4u);
                continue;
            }
            const u32 found = call(rt, ctx, 0x08B79998u, {start, delimiter_byte, chunk});
            const u32 window = word(rt, buffer + 8u);
            if (found != 0u) chunk = found - window;
            gcount = word(rt, stream + 4u) + chunk;
            const u32 position = window + chunk;
            const bool inside = position < word(rt, buffer + 0xCu);
            put(rt, buffer + 8u, position);
            put(rt, stream + 4u, gcount);
            if (!inside) {
                current = call_virtual(rt, ctx, buffer, 0x24u, {buffer});
                gcount = word(rt, stream + 4u);
                continue;
            }
            current = u8_at(rt, position);
            if (signed_of(gcount) < limit) continue;
        }
        if (limit == 0x7FFFFFFF && current != kEof && current != delimiter) {
            // No limit: the count restarts at the most negative value.
            unlimited = true;
            gcount = 0x80000000u;
            put(rt, stream + 4u, gcount);
            continue;
        }
        break;
    }
    if (unlimited) put(rt, stream + 4u, kNoLimit);
    if (current == kEof) {
        const u32 base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 2u});
    } else if (current == delimiter) {
        const u32 counted = word(rt, stream + 4u);
        if (counted != kNoLimit) put(rt, stream + 4u, counted + 1u);
        const u32 next = word(rt, buffer + 8u);
        if (next < word(rt, buffer + 0xCu)) {
            put(rt, buffer + 8u, next + 1u);
        } else {
            call_virtual(rt, ctx, buffer, 0x28u, {buffer});
        }
    }
    give(ctx, stream);
}

// 0x08B61664(a0, a1, a2), then tail-calls 0x08B61484(result, a1, a2) after closing its frame.
void func_08B617A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), second = argument(ctx, 1), third = argument(ctx, 2);
    u32 found;
    {
        GuestFrame frame(ctx, 0x10u);
        found = call(rt, ctx, 0x08B61664u, {first, second, third});
    }
    tail_call(ctx, 0x08B61484u, {found, second, third});
}

} // namespace st_08B52870
} // namespace gt::game

GT_DECOMP(0x08B5FE68u, gt::game::st_08B52870::func_08B5FE68, gt::ReturnKind::Word);
GT_DECOMP(0x08B617A8u, gt::game::st_08B52870::func_08B617A8, gt::ReturnKind::Word);
