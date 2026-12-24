// Structured rewrites of functions from 08C219C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C219C4_r2281 {

using namespace gt::game::structured;

// Reads up to `digits` (t2) decimal characters between the stream iterators at a1 (begin) and a2 (end) into *a3, keeping
// the value within [t0 + 1, t1]; t3 is the stream whose locale facet at +0x6C maps characters, the caller's stack word
// holds the error flags. Returns the begin iterator {buffer, cached character} in v0 / v1; sets bit 4 of the flags on a
// short field.
void func_08C5C160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEnd = 0xFFFFFFFFu;
    const u32 begin = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 result = argument(ctx, 3);
    const u32 minimum = argument(ctx, 4);
    const s32 maximum = signed_of(argument(ctx, 5));
    const u32 digits = argument(ctx, 6);
    const u32 stream = argument(ctx, 7);
    GuestFrame frame(ctx, 0x60u);
    Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {21u, 0x44u},
                                 {22u, 0x48u}, {23u, 0x4Cu}, {30u, 0x50u}, {31u, 0x54u}});
    put(rt, frame.at(0x24u), result);
    put(rt, frame.at(0x28u), static_cast<u32>(maximum));
    u32 buffer = word(rt, begin);
    u32 end_buffer = word(rt, end);
    u32 cached = word(rt, begin + 4u);
    u32 end_cached = word(rt, end + 4u);
    put(rt, frame.at(0x20u), call(rt, ctx, 0x08B64C80u, {stream + 0x6Cu}));
    s32 scale = 10;
    if (digits != 2u) scale = digits != 4u ? 1 : 1000;
    const u32 lowest = minimum + 1u;
    put(rt, frame.at(0x10u), lowest);
    put(rt, frame.at(0x14u), end_buffer);
    put(rt, frame.at(0x1Cu), 0u);  // characters read
    put(rt, frame.at(0x18u), 0u);  // value
    u32 current = end_buffer;  // the character to consume
    for (;;) {
        // Read the next character of the begin iterator (the buffer's get area, else its virtual underflow).
        if (buffer == 0u) {
            current = cached;
            cached = kEnd;
        } else {
            if (cached == kEnd) {
                const u32 next = word(rt, buffer + 8u);
                if (next < word(rt, buffer + 0xCu)) {
                    cached = u8_at(rt, next);
                } else {
                    cached = call_virtual(rt, ctx, buffer, 0x24u, {buffer});
                    if (cached == kEnd) buffer = 0u;
                }
            }
            current = cached;
        }
        // Peek at the end iterator's next character.
        end_buffer = word(rt, frame.at(0x14u));
        u32 tail = kEnd;
        if (end_buffer != 0u) {
            if (end_cached == kEnd) {
                const u32 next = word(rt, end_buffer + 8u);
                if (next < word(rt, end_buffer + 0xCu)) {
                    end_cached = u8_at(rt, next);
                } else {
                    end_cached = call_virtual(rt, ctx, end_buffer, 0x24u, {end_buffer});
                    if (end_cached == kEnd) {
                        put(rt, frame.at(0x14u), 0u);
                    }
                }
            }
            tail = end_cached;
        }
        if ((cached == kEnd) == (tail == kEnd)) break;
        if (word(rt, frame.at(0x1Cu)) >= digits) break;
        // Consume it.
        u32 character = kEnd;
        if (buffer != 0u) {
            if (current == kEnd) {
                const u32 next = word(rt, buffer + 8u);
                if (next < word(rt, buffer + 0xCu)) {
                    current = u8_at(rt, next);
                } else {
                    current = call_virtual(rt, ctx, buffer, 0x24u, {buffer});
                    if (current == kEnd) buffer = 0u;
                }
            }
            if (buffer != 0u) character = static_cast<u32>(static_cast<s8>(current));
        }
        const u32 entry = word(rt, frame.at(0x20u)) + (character & 0xFFu);
        u32 wide = static_cast<u32>(s8_at(rt, entry + 0x11Du));
        if (wide == 0u) {
            const u32 facet = word(rt, frame.at(0x20u));
            wide = call_virtual(rt, ctx, facet, 0x20u, {facet, character, 0x2Au});
            if (wide != 0x2Au) put8(rt, entry + 0x11Du, wide);
        }
        const u32 digit = static_cast<u32>(static_cast<s8>(wide));
        if (((digit - 0x30u) & 0xFFu) >= 10u) break;
        const u32 value = word(rt, frame.at(0x18u)) * 10u + digit - 0x30u;
        const s32 weighted = signed_of(static_cast<u32>(scale) * value);
        put(rt, frame.at(0x18u), value);
        if (s32_at(rt, frame.at(0x28u)) < weighted) break;
        if (signed_of(static_cast<u32>(scale) + static_cast<u32>(weighted)) < s32_at(rt, frame.at(0x10u))) break;
        scale /= 10;
        if (buffer != 0u) {
            const u32 next = word(rt, buffer + 8u);
            if (next < word(rt, buffer + 0xCu)) {
                put(rt, buffer + 8u, next + 1u);
            } else {
                call_virtual(rt, ctx, buffer, 0x28u, {buffer});
            }
            current = kEnd;
        }
        cached = current;
        put(rt, frame.at(0x1Cu), word(rt, frame.at(0x1Cu)) + 1u);
    }
    if (digits == word(rt, frame.at(0x1Cu))) {
        const u32 value = word(rt, frame.at(0x18u));
        put(rt, word(rt, frame.at(0x24u)), value);
    } else {
        const u32 errors = word(rt, frame.at(0x60u));
        put(rt, errors, word(rt, errors) | 4u);
    }
    give_pair(ctx, buffer, current);
}

} // namespace st_08C219C4_r2281
} // namespace gt::game

GT_DECOMP(0x08C5C160u, gt::game::st_08C219C4_r2281::func_08C5C160, gt::ReturnKind::Word);
