// Structured rewrites of functions from 08B5C3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5C3F0 {

using namespace gt::game::structured;

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
void func_08B5C3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, source);
    put(rt, destination, value);
    give(ctx, value);
    call(rt, ctx, 0x08B6085Cu, {value, 1u});
}

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
void func_08B5C450(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, source);
    put(rt, destination, value);
    give(ctx, value);
    call(rt, ctx, 0x08B6085Cu, {value, 1u});
}

// Copy constructor of a table (self, source, field_0): two arrays of `count` shared pointers (source +4 and +0xC), each
// non-null entry retained, then a block of up to six strings (source +0x10) duplicated until the first null one.
void func_08B5CE18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 field_0 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 count = word(rt, source + 8u);
    put(rt, self, field_0);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, count);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    for (const u32 array_offset : {4u, 0xCu}) {
        const u32 array = call(rt, ctx, 0x08B6461Cu, {count * 4u, count});
        count = word(rt, self + 8u);
        put(rt, self + array_offset, array);
        if (count == 0u) continue;
        u32 index = 0u;
        do {
            const u32 entry = word(rt, word(rt, source + array_offset) + index * 4u);
            put(rt, word(rt, self + array_offset) + index * 4u, entry);
            if (entry != 0u) {
                give(ctx, entry);
                call(rt, ctx, 0x08B6085Cu, {entry + 4u, 1u});
                count = word(rt, self + 8u);
            }
            ++index;
        } while (index < count);
    }
    const u32 block = call(rt, ctx, 0x08B6461Cu, {0x18u, count});
    put(rt, self + 0x10u, block);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(rt, block + offset, 0u);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) {
        const u32 slot = word(rt, source + 0x10u) + offset;
        const u32 text = word(rt, slot);
        give(ctx, slot);
        if (text == 0u) return;
        // a1 still holds the zeroing loop's bound on the first round.
        const u32 length = offset == 0u ? call(rt, ctx, guest::strlen, {text, 0x18u}) : call(rt, ctx, guest::strlen, {text});
        const u32 size = length + 1u;
        const u32 destination = word(rt, self + 0x10u) + offset;
        put(rt, destination, call(rt, ctx, 0x08B6461Cu, {size}));
        const u32 to_slot = word(rt, self + 0x10u) + offset;
        const u32 from = word(rt, word(rt, source + 0x10u) + offset);
        call(rt, ctx, guest::memcpy, {word(rt, to_slot), from, size});
    }
}

// Releases the reference in `handle`: when 0x08B60804(*handle, -1) answers 1 and the target is not null, it is destroyed
// (0x08B5CC1C) and freed (tail call to 0x08B64654).
void func_08B5D34C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        target = word(rt, handle);
        if (call(rt, ctx, 0x08B60804u, {target, 0xFFFFFFFFu}) != 1u || target == 0u) return;
        call(rt, ctx, 0x08B5CC1Cu, {target});
    }
    tail_call(ctx, 0x08B64654u, {target});
}

// istream::ignore(stream, count, delimiter): skips up to `count` characters of the stream buffer, consuming the delimiter.
// A count of 0x7FFFFFFF means no limit; a delimiter of -1 goes to the overload at 0x08B649D4. Returns the stream.
void func_08B5FE68(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    const u32 stream = argument(ctx, 0);
    const u32 count_argument = argument(ctx, 1);
    const s32 limit = signed_of(count_argument);
    const u32 delimiter = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (delimiter == kEof) {
        call(rt, ctx, 0x08B649D4u, {stream, count_argument, delimiter, argument(ctx, 3)});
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
    if (unlimited) put(rt, stream + 4u, 0x7FFFFFFFu);
    if (current == kEof) {
        const u32 base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 2u});
    } else if (current == delimiter) {
        const u32 counted = word(rt, stream + 4u);
        if (counted != 0x7FFFFFFFu) put(rt, stream + 4u, counted + 1u);
        const u32 next = word(rt, buffer + 8u);
        if (next < word(rt, buffer + 0xCu)) {
            put(rt, buffer + 8u, next + 1u);
        } else {
            call_virtual(rt, ctx, buffer, 0x28u, {buffer});
        }
    }
    give(ctx, stream);
}

// Tail call of 0x08B601D0(1, 0xFFFF).
void func_08B6055C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B601D0u, {1u, 0xFFFFu});
}

// Copies the input stream buffer to the output stream buffer until end of input, a short write or a refused character.
// Returns the number of characters copied.
void func_08B6065C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    const u32 input = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 copied = 0u;
    u32 current;
    if (word(rt, input + 8u) < word(rt, input + 0xCu)) {
        current = u8_at(rt, word(rt, input + 8u));
    } else {
        current = call_virtual(rt, ctx, input, 0x24u, {input});
    }
    while (current != kEof) {
        const u32 end = word(rt, input + 0xCu);
        const u32 next = word(rt, input + 8u);
        const u32 available = end - next;
        if (available >= 2u) {
            const u32 written = call_virtual(rt, ctx, output, 0x30u, {output, next, available});
            put(rt, input + 8u, word(rt, input + 8u) + written);
            copied += written;
            if (written < available) break;
            current = call_virtual(rt, ctx, input, 0x24u, {input});
            continue;
        }
        u32 stored;
        const u32 position = word(rt, output + 0x14u);
        if (position < word(rt, output + 0x18u)) {
            put8(rt, position, current);
            stored = current & 0xFFu;
            put(rt, output + 0x14u, word(rt, output + 0x14u) + 1u);
        } else {
            stored = call_virtual(rt, ctx, output, 0x34u, {output, current & 0xFFu});
        }
        if (stored == kEof) break;
        const u32 taken_from = word(rt, input + 8u);
        const bool buffered = taken_from < word(rt, input + 0xCu);
        ++copied;
        u32 consumed;
        if (buffered) {
            consumed = u8_at(rt, taken_from);
            put(rt, input + 8u, taken_from + 1u);
        } else {
            consumed = call_virtual(rt, ctx, input, 0x28u, {input, stored});
        }
        if (consumed == kEof) break;
        const u32 following = word(rt, input + 8u);
        if (following < word(rt, input + 0xCu)) {
            current = u8_at(rt, following);
        } else {
            current = call_virtual(rt, ctx, input, 0x24u, {input, 0xFFFFFFFFu});
        }
    }
    give(ctx, copied);
}

// Calls 0x08B7BB64(a1, a2) and reduces its signed result to (result >> 30) | (result != 0).
void func_08B60864(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B7BB64u, {argument(ctx, 1), argument(ctx, 2)});
    give(ctx, static_cast<u32>(signed_of(result) >> 30) | (result != 0u ? 1u : 0u));
}

// Creates the object at self +8 when missing (0x68 bytes, vtable 0x08CDBAD8), then fills it with its default separators,
// names and the two character tables. Returns 0x08CB5988.
void func_08B60DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 object = word(rt, self + 8u);
    if (object == 0u) {
        object = call(rt, ctx, 0x08B62344u, {0x68u});
        put8(rt, object + 0x24u, 0u);
        put8(rt, object + 0x25u, 0u);
        put(rt, object, 0x08CDBAD8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put8(rt, object + 0x64u, 0u);
        put(rt, self + 8u, object);
    }
    put8(rt, object + 0x24u, 0x2Eu);
    const u32 stored = word(rt, self + 8u);
    put(rt, object + 8u, 0x08C95DFCu);
    put8(rt, stored + 0x25u, 0x2Cu);
    put(rt, object + 0xCu, 0u);
    put8(rt, object + 0x10u, 0u);
    for (u32 i = 0u; i != 0x24u; ++i) {
        const u32 from = word(rt, 0x08CE0E10u) + i;
        const u32 target = word(rt, self + 8u);
        put8(rt, target + 0x26u + i, u8_at(rt, from));
    }
    for (u32 i = 0u; i != 0x1Au; ++i) {
        const u32 from = word(rt, 0x08CE0E14u) + i;
        const u32 target = word(rt, self + 8u);
        put8(rt, target + 0x4Au + i, u8_at(rt, from));
    }
    const u32 filled = word(rt, self + 8u);
    put(rt, filled + 0x14u, 0x08CB5980u);
    put(rt, filled + 0x20u, 5u);
    put(rt, filled + 0x18u, 4u);
    put(rt, filled + 0x1Cu, 0x08CB5988u);
    give(ctx, 0x08CB5988u);
}

// (state, value): when 0x08B61534(state) is idle and value is set, waits on 0x08B61974(state) (retrying while the error word
// of 0x08B77D40 reads 4) and publishes value at state +0 with a zero byte at +4. Returns state on success, else 0.
void func_08B6197C(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08B61534u, {state, value}) != 0u || value == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 error = call(rt, ctx, 0x08B77D40u);
    put(rt, error, 0u);
    while (call(rt, ctx, 0x08B61974u, {state}) != 0u) {
        give(ctx, state);
        if (word(rt, call(rt, ctx, 0x08B77D40u)) != 4u) {
            give(ctx, 0u);
            return;
        }
        give(ctx, 0u);
    }
    put(rt, state, value);
    put8(rt, state + 4u, 0u);
    give(ctx, state);
}

// Fatal report: 0x08B7E89C(2, 0x08CB5B50, 0x1B), then 0x08B6459C. No epilogue: runs on into 0x08B61FC0 with the frame live.
void func_08B61F9C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B7E89Cu, {2u, 0x08CB5B50u, 0x1Bu});
    throw_call(frame, ctx, 0x08B6459Cu, 0x08B61FC0u, {});
}

} // namespace st_08B5C3F0
} // namespace gt::game

GT_DECOMP(0x08B5C3F0u, gt::game::st_08B5C3F0::func_08B5C3F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B5C450u, gt::game::st_08B5C3F0::func_08B5C450, gt::ReturnKind::Word);
GT_DECOMP(0x08B5CE18u, gt::game::st_08B5C3F0::func_08B5CE18, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D34Cu, gt::game::st_08B5C3F0::func_08B5D34C, gt::ReturnKind::Word);
GT_DECOMP(0x08B5FE68u, gt::game::st_08B5C3F0::func_08B5FE68, gt::ReturnKind::Word);
GT_DECOMP(0x08B6055Cu, gt::game::st_08B5C3F0::func_08B6055C, gt::ReturnKind::Word);
GT_DECOMP(0x08B6065Cu, gt::game::st_08B5C3F0::func_08B6065C, gt::ReturnKind::Word);
GT_DECOMP(0x08B60864u, gt::game::st_08B5C3F0::func_08B60864, gt::ReturnKind::Word);
GT_DECOMP(0x08B60DB8u, gt::game::st_08B5C3F0::func_08B60DB8, gt::ReturnKind::Word);
GT_DECOMP(0x08B6197Cu, gt::game::st_08B5C3F0::func_08B6197C, gt::ReturnKind::Word);
GT_DECOMP(0x08B61F9Cu, gt::game::st_08B5C3F0::func_08B61F9C, gt::ReturnKind::Word);
