// Structured rewrites of functions from 08C5C4B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5C4B4 {

using namespace gt::game::structured;

namespace {

// Reads the next character of the stream buffer when its cache holds none: the byte at the get pointer (+8) while it is
// below the end pointer (+0xC), else virtual slot 0x24 of the buffer. An end-of-file answer (-1) drops the buffer and
// leaves the cache at -1. Returns the cache.
static u32 look_r2208(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u) return 0xFFFFFFFFu;
    if (cached == 0xFFFFFFFFu) {
        const u32 next = word(rt, buffer + 8u);
        cached = next < word(rt, buffer + 0xCu) ? u8_at(rt, next) : call_virtual(rt, ctx, buffer, 0x24u, {buffer});
        if (cached == 0xFFFFFFFFu) buffer = 0u;
    }
    return cached;
}

// Consumes one character of the stream buffer: moves the get pointer, or calls virtual slot 0x28 when it is at the end.
static void advance_r2208(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 next = word(rt, buffer + 8u);
    if (next < word(rt, buffer + 0xCu)) {
        put(rt, buffer + 8u, next + 1u);
    } else {
        call_virtual(rt, ctx, buffer, 0x28u, {buffer});
    }
}

} // namespace

// Matches the stream iterators at a1 (begin) and a2 (end) against the name strings at t0 (t1 of them), writes the index of
// the one that fits to *a3 (else raises bit 2 of *t3), and returns the updated begin iterator {buffer, cached char} in v0/v1.
void func_08C5C4B4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEnd = 0xFFFFFFFFu;
    const u32 names = argument(ctx, 4);
    const u32 name_count = argument(ctx, 5);
    const u32 result = argument(ctx, 3);
    const u32 errors = argument(ctx, 7);
    const u32 locale_holder = argument(ctx, 6);
    GuestVarFrame frame(ctx, 0x80u);
    const u32 begin = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    u32 buffer = word(rt, begin);
    u32 cached = word(rt, begin + 4u);
    u32 end_buffer = word(rt, end);
    u32 end_cached = word(rt, end + 4u);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {locale_holder + 0x6Cu});
    // Indices of the candidates still possible, in a block of run-time size below the frame.
    const u32 candidates = frame.alloca_bytes(name_count * 4u, 0x1Eu, 4u);

    const u32 head = look_r2208(rt, ctx, buffer, cached);
    const u32 tail = look_r2208(rt, ctx, end_buffer, end_cached);
    if ((head == kEnd) == (tail == kEnd)) {
        put(rt, errors, word(rt, errors) | 4u);
        give_pair(ctx, buffer, cached);
        return;
    }

    // Names whose first character fits, directly or after the facet converts it (virtual +8).
    const s32 initial = static_cast<s8>(head);
    u32 matched = 0u;
    for (u32 i = 0u; i < name_count; ++i) {
        const u32 name = word(rt, names + i * 4u);
        const s32 first = s8_at(rt, name);
        if (initial == first ||
            initial == static_cast<s8>(call_virtual(rt, ctx, facet, 8u, {facet, static_cast<u32>(first)}))) {
            put(rt, candidates + matched * 4u, i);
            ++matched;
        }
    }

    // Narrow the candidates down, one character per round.
    u32 position = 0u;
    while (matched >= 2u) {
        u32 shortest = call(rt, ctx, 0x08B35F60u, {word(rt, names + word(rt, candidates) * 4u)});
        for (u32 i = 1u; i < matched; ++i) {
            const u32 length = call(rt, ctx, 0x08B35F60u, {word(rt, names + word(rt, candidates + i * 4u) * 4u)});
            if (length < shortest) shortest = length;
        }
        if (buffer != 0u) {
            advance_r2208(rt, ctx, buffer);
            cached = kEnd;
        }
        ++position;
        if (position >= shortest) {
            put(rt, errors, word(rt, errors) | 4u);
            give_pair(ctx, buffer, cached);
            return;
        }
        const u32 next = look_r2208(rt, ctx, buffer, cached);
        const u32 limit = look_r2208(rt, ctx, end_buffer, end_cached);
        if ((next == kEnd) == (limit == kEnd)) {
            put(rt, errors, word(rt, errors) | 4u);
            give_pair(ctx, buffer, cached);
            return;
        }
        // Drop the candidates whose next character differs; the last candidate takes the rejected one's place.
        u32 i = 0u;
        while (i < matched) {
            const u32 name = word(rt, names + word(rt, candidates + i * 4u) * 4u);
            const s32 expected = s8_at(rt, name + position);
            const s32 actual = static_cast<s8>(look_r2208(rt, ctx, buffer, cached));
            if (expected == actual) {
                ++i;
            } else {
                const u32 last = word(rt, candidates + (matched - 1u) * 4u);
                --matched;
                put(rt, candidates + i * 4u, last);
            }
        }
    }

    if (matched != 1u) {
        put(rt, errors, word(rt, errors) | 4u);
        give_pair(ctx, buffer, cached);
        return;
    }
    if (buffer != 0u) {
        advance_r2208(rt, ctx, buffer);
        cached = kEnd;
    }
    // The rest of the only name left has to follow in the input.
    const u32 name = word(rt, names + word(rt, candidates) * 4u);
    const u32 length = call(rt, ctx, 0x08B35F60u, {name});
    u32 compared = position + 1u;
    while (compared < length) {
        const u32 next = look_r2208(rt, ctx, buffer, cached);
        const u32 limit = look_r2208(rt, ctx, end_buffer, end_cached);
        if ((next == kEnd) == (limit == kEnd)) break;
        const s32 expected = s8_at(rt, name + compared);
        const s32 actual = static_cast<s8>(look_r2208(rt, ctx, buffer, cached));
        if (expected != actual) break;
        if (buffer != 0u) {
            advance_r2208(rt, ctx, buffer);
            cached = kEnd;
        }
        ++compared;
    }
    if (compared != length) {
        put(rt, errors, word(rt, errors) | 4u);
        give_pair(ctx, buffer, cached);
        return;
    }
    put(rt, result, word(rt, candidates));
    put(rt, frame.at(0x38u), buffer);
    put(rt, frame.at(0x3Cu), cached);
    give_pair(ctx, word(rt, frame.at(0x38u)), word(rt, frame.at(0x3Cu)));
}

} // namespace st_08C5C4B4
} // namespace gt::game

GT_DECOMP(0x08C5C4B4u, gt::game::st_08C5C4B4::func_08C5C4B4, gt::ReturnKind::DoubleWord);
