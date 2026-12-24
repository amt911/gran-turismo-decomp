// Structured rewrites of functions from 08B52870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B52870 {

using namespace gt::game::structured;

// Allocates (0x08B59AC8) unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes it in the
// object (a0 = object, a1 = width, a2 = height, a3 = kind). Returns 1 when the block was allocated, else 0.
void func_08B52870(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 width = argument(ctx, 1);
    const u32 height = argument(ctx, 2);
    const u32 kind = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 block = call(rt, ctx, 0x08B59AC8u, {unit * stride * height, stride, height, kind ^ 3u});
    put(rt, object, block);
    u32 allocated = 0u;
    if (block != 0u) {
        put(rt, object + 0x1Cu, height);
        allocated = 1u;
        put(rt, object + 4u, kind);
        put(rt, object + 0x18u, width);
        put(rt, object + 8u, width);
        put(rt, object + 0xCu, height);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
    }
    give(ctx, allocated);
}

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

// Creates the object at self+8 when absent (0x44 bytes, vtable 0x08CDBAB8, fields zeroed); then sets bytes 0x2E / 0x2C at
// +0x11 / +0x12, the word at 0x08C95FF4 at +0x30 / +0x34, the pointer 0x08C95DF8 at +8 / +0x14 / +0x1C / +0x24, zeroes the
// rest and copies the 11 bytes of the table at 0x08CE0E18 to +0x38. v0 = table + 10.
void func_08B60910(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    u32 object = word(rt, self + 8u);
    if (object == 0u) {
        object = call(rt, ctx, 0x08B62344u, {0x44u});
        put8(rt, object + 0x11u, 0u);
        put8(rt, object + 0x12u, 0u);
        put(rt, object + 0x30u, 0u);
        put(rt, object + 0x34u, 0u);
        put(rt, object, 0x08CDBAB8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0x28u, 0u);
        put(rt, object + 0x2Cu, 0u);
        put8(rt, object + 0x43u, 0u);
        put(rt, self + 8u, object);
    }
    put8(rt, object + 0x11u, 0x2Eu);
    const u32 text = unaligned_word(rt, 0x08C95FF4u);
    put8(rt, object + 0x12u, 0x2Cu);
    put(rt, object + 0x30u, text);
    put(rt, object + 0x24u, 0x08C95DF8u);
    put(rt, object + 0x34u, text);
    put(rt, object + 8u, 0x08C95DF8u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x14u, 0x08C95DF8u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x1Cu, 0x08C95DF8u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    const u32 table = word(rt, 0x08CE0E18u);
    u32 index = 0u;
    u32 entry;
    do {
        entry = table + index;
        const u32 byte = u8_at(rt, entry);
        put8(rt, object + 0x38u + index, byte);
        index += 1u;
    } while (index != 0xBu);
    give(ctx, entry);
}

// Same as 08B60910 with the vtable 0x08CDBAC8 for the new object (0x44 bytes, fields zeroed); copies 11 table bytes to +0x38.
void func_08B60C98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    u32 object = word(rt, self + 8u);
    if (object == 0u) {
        object = call(rt, ctx, 0x08B62344u, {0x44u});
        put8(rt, object + 0x11u, 0u);
        put8(rt, object + 0x12u, 0u);
        put(rt, object + 0x30u, 0u);
        put(rt, object + 0x34u, 0u);
        put(rt, object, 0x08CDBAC8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0x28u, 0u);
        put(rt, object + 0x2Cu, 0u);
        put8(rt, object + 0x43u, 0u);
        put(rt, self + 8u, object);
    }
    put8(rt, object + 0x11u, 0x2Eu);
    const u32 text = unaligned_word(rt, 0x08C95FF4u);
    put8(rt, object + 0x12u, 0x2Cu);
    put(rt, object + 0x30u, text);
    put(rt, object + 0x24u, 0x08C95DF8u);
    put(rt, object + 0x34u, text);
    put(rt, object + 8u, 0x08C95DF8u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x14u, 0x08C95DF8u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x1Cu, 0x08C95DF8u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    const u32 table = word(rt, 0x08CE0E18u);
    u32 index = 0u;
    u32 entry;
    do {
        entry = table + index;
        const u32 byte = u8_at(rt, entry);
        put8(rt, object + 0x38u + index, byte);
        index += 1u;
    } while (index != 0xBu);
    give(ctx, entry);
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

GT_DECOMP(0x08B52870u, gt::game::st_08B52870::func_08B52870, gt::ReturnKind::Word);
GT_DECOMP(0x08B5FE68u, gt::game::st_08B52870::func_08B5FE68, gt::ReturnKind::Word);
GT_DECOMP(0x08B60910u, gt::game::st_08B52870::func_08B60910, gt::ReturnKind::Word);
GT_DECOMP(0x08B60C98u, gt::game::st_08B52870::func_08B60C98, gt::ReturnKind::Word);
GT_DECOMP(0x08B617A8u, gt::game::st_08B52870::func_08B617A8, gt::ReturnKind::Word);
