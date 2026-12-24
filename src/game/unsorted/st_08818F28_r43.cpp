// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08818F28_r43 {

using namespace gt::game::structured;

// Inserts (key = a2 & 0xFFFF, tag = t0) into the table at a1 (4-byte entries: key halfword, tag byte, up to 100, a zero key
// ends it): the last entry with that key and tag is replaced, or the entry is appended at the first zero key (or slot 100),
// shifting the entries after the replaced one down. Returns 1. With no match before a non-zero key at slot 99, slot 0 is dropped.
void func_0881AA94(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 1);
    const u32 key = argument(ctx, 2) & 0xFFFFu;
    const u32 tag = argument(ctx, 4) & 0xFFu;
    u32 destination = 0u;
    s32 best = -1;
    u32 index = 0u;
    u32 cursor = table;
    u32 previous = table;
    u32 last = 0u;
    for (;;) {
        const u32 entry_key = u16_at(rt, cursor);
        previous = cursor;
        cursor += 4u;
        if (entry_key == key) {
            if (u8_at(rt, previous + 2u) == tag) best = static_cast<s32>(index);
        }
        if (entry_key == 0u) {
            last = index - 1u;
            if (best < 0) destination = previous;
            break;
        }
        if (index == 99u && best == -1) best = 0;
        index += 1u;
        if (index == 100u) {
            last = 0x63u;
            if (best < 0) destination = table + 0x18Cu;
            break;
        }
    }
    if (best >= 0 && static_cast<u32>(best) < index) {
        u32 out = table + (static_cast<u32>(best) * 4u);
        u32 in = out;
        const u32 count = index - static_cast<u32>(best);
        for (u32 k = 0u; k < count; ++k) {
            const u32 lo = u16_at(rt, in + 4u);
            const u32 hi = u16_at(rt, in + 6u);
            put16(rt, out, lo);
            put16(rt, out + 2u, hi);
            in += 4u;
            out += 4u;
        }
    }
    if (best >= 0) destination = table + (last * 4u);
    give(ctx, 1u);
    put8(rt, destination + 2u, argument(ctx, 4));
    put16(rt, destination, key);
}

// Sets destination (a0) up with 0x0881A774 and 0x0881A7AC(destination, word(source)) (a1), copies the first 0x30 bytes of
// source into it, then 0x08B79A88 copies word(destination) * 0x22 bytes from source + 0x30 to word(destination + 0x30).
// Returns source + 0x30 + word(destination) * 0x22.
void func_0881B660(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0881A774u, {destination});
    call(rt, ctx, 0x0881A7ACu, {destination, word(rt, source)});
    const u32 source_end = source + 0x30u;
    u32 from = source;
    u32 to = destination;
    if (((from | to) & 0x3u) == 0u) {
        do {
            const u32 word0 = word(rt, from), word1 = word(rt, from + 4u);
            const u32 word2 = word(rt, from + 8u), word3 = word(rt, from + 0xCu);
            put(rt, to, word0);
            put(rt, to + 4u, word1);
            put(rt, to + 8u, word2);
            put(rt, to + 0xCu, word3);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    } else {
        do {
            const u32 word0 = unaligned_word(rt, from), word1 = unaligned_word(rt, from + 4u);
            const u32 word2 = unaligned_word(rt, from + 8u), word3 = unaligned_word(rt, from + 0xCu);
            put(rt, to, word0);
            put(rt, to + 4u, word1);
            put(rt, to + 8u, word2);
            put(rt, to + 0xCu, word3);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    }
    const u32 count = word(rt, destination);
    call(rt, ctx, 0x08B79A88u, {word(rt, destination + 0x30u), source_end, count * 0x22u});
    const u32 final_count = word(rt, destination);
    give(ctx, source_end + final_count * 0x22u);
}

} // namespace st_08818F28_r43
} // namespace gt::game

GT_DECOMP(0x0881AA94u, gt::game::st_08818F28_r43::func_0881AA94, gt::ReturnKind::Word);
GT_DECOMP(0x0881B660u, gt::game::st_08818F28_r43::func_0881B660, gt::ReturnKind::Word);
