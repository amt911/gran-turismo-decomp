// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Inserts (key = key_word & 0xFFFF, tag = t0) into the table at a1 (4-byte entries: key halfword, tag byte, up to 100, a zero key
// ends it): the last entry with that key and tag is replaced, or the entry is appended at the first zero key (or slot 100),
// shifting the entries after the replaced one down. Returns 1. With no match before a non-zero key at slot 99, slot 0 is dropped.
GT_FUNCTION(0x0881AA94u, insert_keyed_entry, Void, (Game &game, u32, Ptr<Object_0881AA94_1> table, u32 key_word, u32, u32 tag_word)) {
    const u32 key = key_word & 0xFFFFu;
    const u32 tag = tag_word & 0xFFu;
    Ptr<Object_0881AA94_1> destination = 0u;
    s32 best = -1;
    u32 index = 0u;
    u32 cursor = table;
    Ptr<Object_0881AA94_1> previous = table;
    u32 last = 0u;
    for (;;) {
        const u32 entry_key = u16_at(game, cursor);
        previous = cursor;
        cursor += 4u;
        if (entry_key == key) {
            if (previous->f2 == tag) best = static_cast<s32>(index);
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
            const u32 lo = u16_at(game, in + 4u);
            const u32 hi = u16_at(game, in + 6u);
            put16(game, out, lo);
            put16(game, out + 2u, hi);
            in += 4u;
            out += 4u;
        }
    }
    if (best >= 0) destination = table + (last * 4u);
    destination->f2 = tag_word;
    destination->f0 = key;
}

// Sets destination (a0) up with 0x0881A774 and 0x0881A7AC(destination, word(source)) (a1), copies the first 0x30 bytes of
// source into it, then 0x08B79A88 copies word(destination) * 0x22 bytes from source + 0x30 to word(destination + 0x30).
// Returns source + 0x30 + word(destination) * 0x22.
GT_FUNCTION(0x0881B660u, deserialize_for_transfer, Void, (Game &game, Ptr<Object_0881A774> destination, Ptr<Object_0881B660_1> source)) {
    GT_FRAME(0x10u);
    free_member_buffer(game, destination);
    initialize_entry_table(game, destination, source->f0[0u].f0);
    const Ptr<u8> source_end = address_of(source->f30);
    u32 from = source;
    u32 to = destination;
    if (((from | to) & 0x3u) == 0u) {
        do {
            const u32 word0 = word(game, from);
            const u32 word1 = word(game, from + 4u);
            const u32 word2 = word(game, from + 8u);
            const u32 word3 = word(game, from + 0xCu);
            put(game, to, word0);
            put(game, to + 4u, word1);
            put(game, to + 8u, word2);
            put(game, to + 0xCu, word3);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    } else {
        do {
            const u32 word0 = unaligned_word(game, from);
            const u32 word1 = unaligned_word(game, from + 4u);
            const u32 word2 = unaligned_word(game, from + 8u);
            const u32 word3 = unaligned_word(game, from + 0xCu);
            put(game, to, word0);
            put(game, to + 4u, word1);
            put(game, to + 8u, word2);
            put(game, to + 0xCu, word3);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    }
    const u32 count = destination->entry_header[0u].f0;
    gt_libc_memcpy(game, destination->entries, source_end, count * 0x22u);
}

} // namespace gt::game
