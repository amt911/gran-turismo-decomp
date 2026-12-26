// Structured rewrites of functions from 088EED18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies 0x40 bytes between self + 8 and self + 0x48 (byte +0x88 non-zero: +8 -> +0x48, else +0x48 -> +8).
// v0 = word(self) early (with v1 = self + 8) when word(self) is zero; otherwise v0 is the first word of the last 16-byte group.
GT_FUNCTION(0x088EED18u, func_088EED18, Void, (Game &game, u32 self)) {
    const u32 flag = word(game, self);
    if (flag == 0u) {
        return;
    }
    const bool flagged = u8_at(game, self + 0x88u) != 0u;
    const u32 source = flagged ? self + 8u : self + 0x48u;
    const u32 dest = flagged ? self + 0x48u : self + 8u;
    const u32 end = source + 0x40u;
    if (((source | dest) & 3u) != 0u) {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = unaligned_word(game, from);
            const u32 w1 = unaligned_word(game, from + 4u);
            const u32 w2 = unaligned_word(game, from + 8u);
            const u32 w3 = unaligned_word(game, from + 0xCu);
            put_unaligned(game, to, w0);
            put_unaligned(game, to + 4u, w1);
            put_unaligned(game, to + 8u, w2);
            put_unaligned(game, to + 0xCu, w3);
        }
    } else {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            put(game, to + 4u, w1);
            put(game, to + 8u, w2);
            put(game, to + 0xCu, w3);
        }
    }
}

// Copies 0x40 bytes between the block at word(self) and self + 8 (byte +0x88 non-zero: pointer -> +8, else +8 -> pointer).
// When word(self) is zero, returns early leaving v0 untouched (v1 = 0); otherwise v0 is the first word of the last 16-byte group.
GT_FUNCTION(0x088EEDD8u, func_088EEDD8, Void, (Game &game, u32 self)) {
    const u32 pointer = word(game, self);
    if (pointer == 0u) return;
    const bool flagged = u8_at(game, self + 0x88u) != 0u;
    const u32 source = flagged ? pointer : self + 8u;
    const u32 dest = flagged ? self + 8u : pointer;
    const u32 end = source + 0x40u;
    if (((source | dest) & 3u) != 0u) {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = unaligned_word(game, from);
            const u32 w1 = unaligned_word(game, from + 4u);
            const u32 w2 = unaligned_word(game, from + 8u);
            const u32 w3 = unaligned_word(game, from + 0xCu);
            put_unaligned(game, to, w0);
            put_unaligned(game, to + 4u, w1);
            put_unaligned(game, to + 8u, w2);
            put_unaligned(game, to + 0xCu, w3);
        }
    } else {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            put(game, to + 4u, w1);
            put(game, to + 8u, w2);
            put(game, to + 0xCu, w3);
        }
    }
}

// Returns 1 when the record's halfword at +0 and byte at +2 are zero and byte +3 has bit 3 set; 0 otherwise.
GT_FUNCTION(0x088F0F68u, func_088F0F68, Word, (Game &game, u32 record)) {
    u32 marked = 0u;
    if (u16_at(game, record) == 0u && u8_at(game, record + 2u) == 0u && (u8_at(game, record + 3u) & 8u) != 0u) marked = 1u;
    return marked;
}

// Sets bit index in the bitmap word at this + 0x2C + (index >> 5) * 4, only for 0 <= index < 4.
// v0 is left as the word offset when the index is 4 or more, and as the new word after the store.
GT_FUNCTION(0x088F8A20u, func_088F8A20, Void, (Game &game, u32 this_object, s32 index)) {
    if (index < 0) return;
    const u32 slot = this_object + 0x2Cu + static_cast<u32>(index >> 5) * 4u;
    if (index >= 4) {
        return;
    }
    const u32 updated = word(game, slot) | (1u << (static_cast<u32>(index) & 31u));
    put(game, slot, updated);
}

// Wraps f12 into the range of the block at word(self + 0x1F8): value = index * block[+0x14] + f12, the index being a1
// (at least 0, wrapped by the count from 0x08907AA0 when past it). Above block[+0x18] it drops by that many steps; then
// below table[+4] (or if it was below it and not above the bound) it grows one step. Result in f0, table in v0.
GT_FUNCTION(0x08918FB0u, func_08918FB0, Float, (Game &game, u32 self, u32 limit, float input)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
    u32 index = static_cast<s32>(limit) > 0 ? limit : 0u;
    const u32 count = func_08907AA0(game, word(game, self + 0x1F8u));
    if (signed_of(count + 1u) < signed_of(index)) {
        index = count + static_cast<u32>(remainder(static_cast<s32>(index - count + 1u), static_cast<s32>(count))) - 1u;
    }
    u32 block = word(game, self + 0x1F8u);
    float value = psp_mul(static_cast<float>(static_cast<s32>(index)), float_at(game, block + 0x14u)) + input;
    const float low = float_at(game, block + 0x18u);
    u32 table = word(game, block + 0x24u);
    if (low < value) {
        // above the low bound: shift it down one row
        const u32 steps = func_08907AA0(game, block);
        block = word(game, self + 0x1F8u);
        value -= psp_mul(static_cast<float>(static_cast<s32>(steps)), float_at(game, block + 0x14u));
        table = word(game, block + 0x24u);
        if (value < float_at(game, table + 4u)) value += float_at(game, block + 0x14u);
    } else if (value < float_at(game, table + 4u)) {
        value += float_at(game, block + 0x14u);
    }
    return value;
}

} // namespace gt::game
