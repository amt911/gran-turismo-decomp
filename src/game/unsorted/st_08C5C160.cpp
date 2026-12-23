// Structured rewrites of functions from 08C5C160 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5C160 {

using namespace gt::game::structured;

namespace {

// The next character of a stream buffer without consuming it: from its get area, else from virtual underflow (+0x24).
static u32 peek_449(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 next = word(rt, buffer + 8u);
    if (next < word(rt, buffer + 0xCu)) return u8_at(rt, next);
    return call_virtual(rt, ctx, buffer, 0x24u, {buffer});
}

// The character of a stream iterator {buffer, cached}, or -1 at the end; an ended stream drops its buffer.
static u32 look_449(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u) return 0xFFFFFFFFu;
    if (cached == 0xFFFFFFFFu) {
        cached = peek_449(rt, ctx, buffer);
        if (cached == 0xFFFFFFFFu) buffer = 0u;
    }
    return cached;
}

// Consumes one character: moves the get pointer, else calls virtual uflow (+0x28).
static void advance_449(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 next = word(rt, buffer + 8u);
    if (next < word(rt, buffer + 0xCu)) {
        put(rt, buffer + 8u, next + 1u);
    } else {
        call_virtual(rt, ctx, buffer, 0x28u, {buffer});
    }
}

} // namespace

// Reads a decimal field of `digits` characters between the iterators at a1 (begin) and a2 (end) into *a3 (t0 / t1: limits,
// t3: stream, first stack word: error flags). Returns the begin iterator {buffer, cached character}.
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
    u32 buffer = word(rt, begin);
    u32 end_buffer = word(rt, end);
    u32 cached = word(rt, begin + 4u);
    u32 end_cached = word(rt, end + 4u);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {stream + 0x6Cu});
    s32 scale = digits == 2u ? 10 : digits == 4u ? 1000 : 1;
    const s32 lowest = signed_of(minimum + 1u);
    u32 value = 0u;
    u32 count = 0u;
    u32 current = 0u;
    for (;;) {
        const u32 head = look_449(rt, ctx, buffer, cached);
        current = cached;
        const u32 tail = look_449(rt, ctx, end_buffer, end_cached);
        if ((head == kEnd) == (tail == kEnd)) break;
        if (!(count < digits)) break;
        const u32 narrow = static_cast<u32>(static_cast<s8>(look_449(rt, ctx, buffer, current)));
        const u32 entry = facet + (narrow & 0xFFu);
        u32 character = static_cast<u32>(s8_at(rt, entry + 0x11Du));
        if (character == 0u) {
            character = call_virtual(rt, ctx, facet, 0x20u, {facet, narrow, 0x2Au});
            if (character != 0x2Au) put8(rt, entry + 0x11Du, character);
        }
        const u32 digit = static_cast<u32>(static_cast<s8>(character));
        if (!(((digit - 0x30u) & 0xFFu) < 10u)) break;
        value = value * 10u + digit - 0x30u;
        const u32 weighted = static_cast<u32>(scale) * value;
        if (maximum < signed_of(weighted)) break;
        if (signed_of(static_cast<u32>(scale) + weighted) < lowest) break;
        scale /= 10;
        if (buffer != 0u) {
            advance_449(rt, ctx, buffer);
            current = kEnd;
        }
        ++count;
        cached = current;
    }
    if (digits == count) {
        put(rt, result, value);
    } else {
        const u32 errors = word(rt, frame.at(0x60u));
        put(rt, errors, word(rt, errors) | 4u);
    }
    give_pair(ctx, buffer, current);
}

// Matches the input between the iterators at a1 (begin) and a2 (end) against the t1 names at t0, stores the index of the
// one that fits in *a3, else sets bit 2 of *t3 (t2: stream). Returns the begin iterator {buffer, cached character}.
void func_08C5C4B4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEnd = 0xFFFFFFFFu;
    const u32 begin = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 result = argument(ctx, 3);
    const u32 names = argument(ctx, 4);
    const u32 name_count = argument(ctx, 5);
    const u32 stream = argument(ctx, 6);
    const u32 errors = argument(ctx, 7);
    GuestFrame frame(ctx, 0x80u);
    u32 buffer = word(rt, begin);
    u32 end_buffer = word(rt, end);
    u32 cached = word(rt, begin + 4u);
    u32 end_cached = word(rt, end + 4u);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {stream + 0x6Cu});
    // The indices of the names still possible, in a block of run-time size below the frame.
    GuestFrame candidate_frame(ctx, ((name_count << 2) + 0x1Eu) & ~0xFu);
    const u32 candidates = candidate_frame.at(0u);
    const auto fail = [&] {
        put(rt, errors, word(rt, errors) | 4u);
        give_pair(ctx, buffer, cached);
    };

    const u32 head = look_449(rt, ctx, buffer, cached);
    const u32 tail = look_449(rt, ctx, end_buffer, end_cached);
    if ((head == kEnd) == (tail == kEnd)) {
        fail();
        return;
    }

    // Keep the names whose first character fits, directly or after the facet converts it (+8).
    const s32 initial = static_cast<s8>(look_449(rt, ctx, buffer, cached));
    u32 matched = 0u;
    for (u32 i = 0u; i < name_count; ++i) {
        const s32 first = s8_at(rt, word(rt, names + i * 4u));
        if (initial != first) {
            const u32 converted = call_virtual(rt, ctx, facet, 8u, {facet, static_cast<u32>(first)});
            if (initial != static_cast<s8>(converted)) continue;
        }
        put(rt, candidates + matched * 4u, i);
        ++matched;
    }

    // Narrow the candidates down, one character per round.
    u32 position = 0u;
    while (matched >= 2u) {
        u32 shortest = call(rt, ctx, guest::strlen, {word(rt, names + word(rt, candidates) * 4u)});
        for (u32 i = 1u; i < matched; ++i) {
            const u32 length = call(rt, ctx, guest::strlen, {word(rt, names + word(rt, candidates + i * 4u) * 4u)});
            if (length < shortest) shortest = length;
        }
        if (buffer != 0u) {
            advance_449(rt, ctx, buffer);
            cached = kEnd;
        }
        ++position;
        if (!(position < shortest)) {
            fail();
            return;
        }
        const u32 next = look_449(rt, ctx, buffer, cached);
        const u32 limit = look_449(rt, ctx, end_buffer, end_cached);
        if ((next == kEnd) == (limit == kEnd)) {
            fail();
            return;
        }
        u32 i = 0u;
        while (i < matched) {
            const u32 name = word(rt, names + word(rt, candidates + i * 4u) * 4u);
            const s32 expected = s8_at(rt, name + position);
            const s32 actual = static_cast<s8>(look_449(rt, ctx, buffer, cached));
            if (expected == actual) {
                ++i;
            } else {
                // The last candidate takes the place of the rejected one.
                const u32 last = word(rt, candidates + (matched - 1u) * 4u);
                --matched;
                put(rt, candidates + i * 4u, last);
            }
        }
    }

    if (matched != 1u) {
        fail();
        return;
    }
    if (buffer != 0u) {
        advance_449(rt, ctx, buffer);
        cached = kEnd;
    }
    // The rest of the only name left has to follow in the input.
    const u32 name = word(rt, names + word(rt, candidates) * 4u);
    u32 compared = position + 1u;
    const u32 length = call(rt, ctx, guest::strlen, {name});
    for (; compared < length; ++compared) {
        const u32 next = look_449(rt, ctx, buffer, cached);
        const u32 limit = look_449(rt, ctx, end_buffer, end_cached);
        if ((next == kEnd) == (limit == kEnd)) break;
        const s32 expected = s8_at(rt, name + compared);
        const s32 actual = static_cast<s8>(look_449(rt, ctx, buffer, cached));
        if (expected != actual) break;
        if (buffer != 0u) {
            advance_449(rt, ctx, buffer);
            cached = kEnd;
        }
    }
    if (compared != length) {
        fail();
        return;
    }
    put(rt, result, word(rt, candidates));
    give_pair(ctx, buffer, cached);
}

} // namespace st_08C5C160
} // namespace gt::game

GT_DECOMP(0x08C5C160u, gt::game::st_08C5C160::func_08C5C160, gt::ReturnKind::Word);
GT_DECOMP(0x08C5C4B4u, gt::game::st_08C5C160::func_08C5C4B4, gt::ReturnKind::DoubleWord);
