// Structured rewrites of functions from 088EED18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EED18 {

using namespace gt::game::structured;

// Copies 0x40 bytes between self + 8 and self + 0x48 (byte +0x88 non-zero: +8 -> +0x48, else +0x48 -> +8).
// v0 = word(self) early (with v1 = self + 8) when word(self) is zero; otherwise v0 is the first word of the last 16-byte group.
void func_088EED18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = word(rt, self);
    if (flag == 0u) {
        give_pair(ctx, flag, self + 8u);
        return;
    }
    const bool flagged = u8_at(rt, self + 0x88u) != 0u;
    const u32 source = flagged ? self + 8u : self + 0x48u;
    const u32 dest = flagged ? self + 0x48u : self + 8u;
    const u32 end = source + 0x40u;
    u32 last = 0u;
    if (((source | dest) & 3u) != 0u) {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = unaligned_word(rt, from);
            const u32 w1 = unaligned_word(rt, from + 4u);
            const u32 w2 = unaligned_word(rt, from + 8u);
            const u32 w3 = unaligned_word(rt, from + 0xCu);
            put_unaligned(rt, to, w0);
            put_unaligned(rt, to + 4u, w1);
            put_unaligned(rt, to + 8u, w2);
            put_unaligned(rt, to + 0xCu, w3);
            last = w0;
        }
    } else {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = word(rt, from);
            const u32 w1 = word(rt, from + 4u);
            const u32 w2 = word(rt, from + 8u);
            const u32 w3 = word(rt, from + 0xCu);
            put(rt, to, w0);
            put(rt, to + 4u, w1);
            put(rt, to + 8u, w2);
            put(rt, to + 0xCu, w3);
            last = w0;
        }
    }
    give(ctx, last);
}

// Copies 0x40 bytes between the block at word(self) and self + 8 (byte +0x88 non-zero: pointer -> +8, else +8 -> pointer).
// When word(self) is zero, returns early leaving v0 untouched (v1 = 0); otherwise v0 is the first word of the last 16-byte group.
void func_088EEDD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pointer = word(rt, self);
    if (pointer == 0u) return;
    const bool flagged = u8_at(rt, self + 0x88u) != 0u;
    const u32 source = flagged ? pointer : self + 8u;
    const u32 dest = flagged ? self + 8u : pointer;
    const u32 end = source + 0x40u;
    u32 last = 0u;
    if (((source | dest) & 3u) != 0u) {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = unaligned_word(rt, from);
            const u32 w1 = unaligned_word(rt, from + 4u);
            const u32 w2 = unaligned_word(rt, from + 8u);
            const u32 w3 = unaligned_word(rt, from + 0xCu);
            put_unaligned(rt, to, w0);
            put_unaligned(rt, to + 4u, w1);
            put_unaligned(rt, to + 8u, w2);
            put_unaligned(rt, to + 0xCu, w3);
            last = w0;
        }
    } else {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = word(rt, from);
            const u32 w1 = word(rt, from + 4u);
            const u32 w2 = word(rt, from + 8u);
            const u32 w3 = word(rt, from + 0xCu);
            put(rt, to, w0);
            put(rt, to + 4u, w1);
            put(rt, to + 8u, w2);
            put(rt, to + 0xCu, w3);
            last = w0;
        }
    }
    give(ctx, last);
}

// Returns 1 when the record's halfword at +0 and byte at +2 are zero and byte +3 has bit 3 set; 0 otherwise.
void func_088F0F68(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    u32 marked = 0u;
    if (u16_at(rt, record) == 0u && u8_at(rt, record + 2u) == 0u && (u8_at(rt, record + 3u) & 8u) != 0u) marked = 1u;
    give(ctx, marked);
}

// Sets bit index in the bitmap word at this + 0x2C + (index >> 5) * 4, only for 0 <= index < 4.
// v0 is left as the word offset when the index is 4 or more, and as the new word after the store.
void func_088F8A20(Runtime &rt, AllegrexContext &ctx) {
    const u32 this_object = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    if (index < 0) return;
    const u32 slot = this_object + 0x2Cu + static_cast<u32>(index >> 5) * 4u;
    if (index >= 4) {
        give(ctx, static_cast<u32>(index >> 5) * 4u);
        return;
    }
    const u32 updated = word(rt, slot) | (1u << (static_cast<u32>(index) & 31u));
    put(rt, slot, updated);
    give(ctx, updated);
}

// For each of the four entries whose bit in the mask at self + 0x2C is clear, calls virtual +0x44(i, k, a, b) on both
// objects of the entry (two words at self + 8*i + 4), skipping null ones. a and b are t0 and t1.
// v0 on return is the mask word address when the last entry was skipped, otherwise the last call's result or the last null object.
void func_088F9190(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 4);
    const u32 b = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 mask_address = self + 0x2Cu + (i >> 5) * 4u;
        const u32 mask = word(rt, mask_address);
        if (((mask >> (i & 31u)) & 1u) != 0u) {
            give(ctx, mask_address);
            continue;
        }
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 object = word(rt, self + 8u * i + 4u + 4u * k);
            if (object != 0u) {
                const u32 table = word(rt, object);
                const u32 method = word(rt, table + 0x44u);
                give_pair(ctx, table, method);
                call(rt, ctx, method, {object, i, k, a, b});
            } else {
                give(ctx, object);
            }
        }
    }
}

// Wraps f12 into the range of the block at word(self + 0x1F8): value = index * block[+0x14] + f12, the index being a1
// (at least 0, wrapped by the count from 0x08907AA0 when past it). Above block[+0x18] it drops by that many steps; then
// below table[+4] (or if it was below it and not above the bound) it grows one step. Result in f0, table in v0.
void func_08918FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
    u32 index = static_cast<s32>(limit) > 0 ? limit : 0u;
    const u32 count = call(rt, ctx, 0x08907AA0u, {word(rt, self + 0x1F8u)});
    if (signed_of(count + 1u) < signed_of(index)) {
        index = count + static_cast<u32>(remainder(static_cast<s32>(index - count + 1u), static_cast<s32>(count))) - 1u;
    }
    u32 block = word(rt, self + 0x1F8u);
    float value = psp_mul(static_cast<float>(static_cast<s32>(index)), float_at(rt, block + 0x14u)) + input;
    const float low = float_at(rt, block + 0x18u);
    u32 table = word(rt, block + 0x24u);
    if (low < value) {
        // above the low bound: shift it down one row
        const u32 steps = call(rt, ctx, 0x08907AA0u, {block});
        block = word(rt, self + 0x1F8u);
        value -= psp_mul(static_cast<float>(static_cast<s32>(steps)), float_at(rt, block + 0x14u));
        table = word(rt, block + 0x24u);
        if (value < float_at(rt, table + 4u)) value += float_at(rt, block + 0x14u);
    } else if (value < float_at(rt, table + 4u)) {
        value += float_at(rt, block + 0x14u);
    }
    give(ctx, table);
    give_float(ctx, value);
}

} // namespace st_088EED18
} // namespace gt::game

GT_DECOMP(0x088EED18u, gt::game::st_088EED18::func_088EED18, gt::ReturnKind::Word);
GT_DECOMP(0x088EEDD8u, gt::game::st_088EED18::func_088EEDD8, gt::ReturnKind::Word);
GT_DECOMP(0x088F0F68u, gt::game::st_088EED18::func_088F0F68, gt::ReturnKind::Word);
GT_DECOMP(0x088F8A20u, gt::game::st_088EED18::func_088F8A20, gt::ReturnKind::Word);
GT_DECOMP(0x088F9190u, gt::game::st_088EED18::func_088F9190, gt::ReturnKind::Word);
GT_DECOMP(0x08918FB0u, gt::game::st_088EED18::func_08918FB0, gt::ReturnKind::Float);
