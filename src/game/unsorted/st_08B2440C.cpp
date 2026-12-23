// Structured rewrites of functions from 08B2440C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2440C {

using namespace gt::game::structured;

// Drains `length` bytes from the object into `buffer`: each round locks the mutex at +0x1C, takes up to `length` bytes with
// 0x08B24C1C (advancing the buffer by the taken count times the stride at +0x14), and unlocks; stops when the length is
// drained, the stop flag at +0x9C is set, or a round takes nothing. Returns the total bytes taken.
void func_08B2440C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 buffer = argument(ctx, 1);
    u32 remaining = argument(ctx, 2);
    u32 total = 0u;
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, self + 0x9Cu) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 lock = self + 0x1Cu;
    for (;;) {
        call(rt, ctx, 0x08B344E0u, {lock});
        bool signal = false;
        if (u8_at(rt, self + 0x9Cu) == 0u) {
            const u32 taken = call(rt, ctx, 0x08B24C1Cu, {self, buffer, remaining});
            remaining -= taken;
            total += taken;
            if (remaining != 0u) {
                buffer += taken * word(rt, self + 0x14u);
                call(rt, ctx, 0x08B3457Cu, {lock});
                call(rt, ctx, 0x08B28C74u, {self + 0x44u});
                call(rt, ctx, 0x08B28C44u, {self + 0x70u});
                if (u8_at(rt, self + 0x9Cu) == 0u) continue;
                give(ctx, total);
                return;
            }
            signal = taken != 0u;
        }
        call(rt, ctx, 0x08B3457Cu, {lock});
        if (signal) call(rt, ctx, 0x08B28C74u, {self + 0x44u});
        give(ctx, total);
        return;
    }
}

// From the triple at object+8 (start, length) and the position at +0x18, returns how much of the range is left: if the
// position is inside the range, length minus the part already passed.
void func_08B24AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 length = word(rt, self + 0xCu);
    const u32 end = word(rt, self + 8u) + length;
    const u32 position = word(rt, self + 0x18u);
    if (position < end) length -= end - position;
    give(ctx, length);
}

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
// v0 = the last rank seen (-1 when nothing was built).
void func_08B26EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 order = static_cast<s32>(argument(ctx, 1));
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x0u), size);
    s32 block = static_cast<s32>(call(rt, ctx, 0x08B26D94u, {self, static_cast<u32>(order)}));
    if (block < 0) {
        put16(rt, self + 0xEu, 1u);
        put16(rt, self + 0xCu, 0u);
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    for (;;) {
        u32 list = self + (static_cast<u32>(block) << 4);
        s32 next = s16_at(rt, list + 6u);
        if (next >= 0) {
            u32 node = self + (static_cast<u32>(order) << 4);
            s32 level = order;
            s32 following;
            do {
                call(rt, ctx, 0x08B26C84u, {node, 0xFFFFFFFFu});
                const u32 taken = self + (static_cast<u32>(next) << 4);
                const u32 offset = word(rt, list);
                const u32 length = word(rt, taken);
                const s32 link = s16_at(rt, taken + 6u);
                put16(rt, node + 8u, static_cast<u32>(next));
                const u32 old_level = static_cast<u32>(level);
                put16(rt, list + 6u, 0xFFFFu);
                following = level + 1;
                put16(rt, node + 0xAu, static_cast<u32>(block));
                level = following;
                put(rt, node, offset + length);
                node += 0x10u;
                put16(rt, taken + 6u, 0xFFFFu);
                block = static_cast<s32>(call(rt, ctx, 0x08B26D0Cu, {self, static_cast<u32>(link), old_level}));
                list = self + (static_cast<u32>(block) << 4);
                next = s16_at(rt, list + 6u);
            } while (next >= 0);
            if (order != following) {
                const u32 needed = call(rt, ctx, 0x08B26E14u, {self, static_cast<u32>(block), 0u});
                if (word(rt, frame.at(0x0u)) < needed) {
                    block = static_cast<s32>(call(rt, ctx, 0x08B26D94u, {self, static_cast<u32>(order)}));
                    if (block < 0) {
                        put16(rt, (self + (static_cast<u32>(order) << 4)) + 0xEu, 1u);
                        break;
                    }
                    u32 sum = word(rt, self + (static_cast<u32>(block) << 4));
                    s32 walk = block;
                    do {
                        const u32 entry = self + (static_cast<u32>(walk) << 4);
                        const u32 value = word(rt, entry);
                        walk = s16_at(rt, entry + 6u);
                        put(rt, entry, (sum + value) >> 1);
                        sum = value;
                    } while (walk >= 0);
                    continue;
                }
                break;
            }
        }
        put16(rt, list + 0xEu, 1u);
        break;
    }
    if (order <= 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    u32 leaf = self;
    s32 head = -1;
    s32 item = 0;
    do {
        const u32 weight = u16_at(rt, leaf + 0xEu);
        if (weight != 0u) {
            s32 previous = -1;
            s32 current = head;
            if (head >= 0) {
                const s32 rank = s16_at(rt, leaf + 4u);
                while (current >= 0) {
                    const u32 entry = self + (static_cast<u32>(current) << 4);
                    const u32 other = u16_at(rt, entry + 0xEu);
                    if (weight < other) break;
                    if (weight == other && rank < s16_at(rt, entry + 4u)) break;
                    previous = current;
                    current = s16_at(rt, entry + 6u);
                }
            }
            if (previous >= 0) {
                put16(rt, self + (static_cast<u32>(previous) << 4) + 6u, static_cast<u32>(item));
            } else {
                head = item;
            }
            put16(rt, leaf + 6u, static_cast<u32>(current));
        }
        ++item;
        leaf += 0x10u;
    } while (order != item);
    if (head < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 root = self + (static_cast<u32>(head) << 4);
    const u32 root_length = u16_at(rt, root + 0xEu);
    s32 best = s16_at(rt, root + 4u);
    s32 next = s16_at(rt, root + 6u);
    u32 bit = 1u << ((root_length - 1u) & 31u);
    if (best < -1) best = -1;
    put16(rt, root + 0xCu, 0u);
    u32 code = 0u;
    while (next >= 0) {
        while ((code & bit) != 0u) {
            code ^= bit;
            bit >>= 1;
        }
        code ^= bit;
        const u32 entry = self + (static_cast<u32>(next) << 4);
        const u32 length = u16_at(rt, entry + 0xEu);
        const s32 rank = s16_at(rt, entry + 4u);
        next = s16_at(rt, entry + 6u);
        bit = 1u << ((length - 1u) & 31u);
        if (best < rank) best = rank;
        put16(rt, entry + 0xCu, code);
    }
    give(ctx, static_cast<u32>(best));
}

// Recomputes the fields at object+0x24 and +0x2C from the words at +0x20 and +0x28: +0x24 = +0x20 + 2 * +0x28.
void func_08B27384(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = word(rt, self + 0x20u);
    const u32 value = base + (word(rt, self + 0x28u) << 1);
    put(rt, self + 0x24u, value);
    put(rt, self + 0x2Cu, base);
    give(ctx, value);
}

// Reads the byte at self+0x84 and, when it is not zero, calls 0x08B278A0(self, 0, 8 - byte) and returns its result;
// otherwise returns 1.
void func_08B2797C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = u8_at(rt, self + 0x84u);
    const u32 missing = static_cast<u32>(static_cast<s32>(static_cast<s8>(8u - value)));
    u32 result = 1u;
    if (value != 0u) result = call(rt, ctx, 0x08B278A0u, {self, 0u, missing});
    give(ctx, result);
}

// a0 = self, a1 = a source, a2 = a count. n = 0x08B28068(self, count, count) gives v0 and n = (v0 * 4 + 2) / 3.
// base = source + 4 * min(count, 0x8000). The records at self: +0x10 = base + 2n, +0x18 = source, +0x20 = base,
// +0x28 = n. v0 = n.
void func_08B28090(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B28068u, {self, count, count});
    const u32 capped = count > 0x8000u ? 0x8000u : count;
    const u32 base = source + (capped << 2);
    const u32 n = static_cast<u32>((static_cast<u64>((result << 2) + 2u) * 0xAAAAAAABu) >> 33) + 1u;
    const u32 end = base + (n << 1);
    put(rt, self + 0x10u, end);
    put(rt, self + 0x18u, source);
    put(rt, self + 0x20u, base);
    put(rt, self + 0x28u, n);
    give(ctx, n);
}

} // namespace st_08B2440C
} // namespace gt::game

GT_DECOMP(0x08B2440Cu, gt::game::st_08B2440C::func_08B2440C, gt::ReturnKind::Word);
GT_DECOMP(0x08B24AE8u, gt::game::st_08B2440C::func_08B24AE8, gt::ReturnKind::Word);
GT_DECOMP(0x08B26EB8u, gt::game::st_08B2440C::func_08B26EB8, gt::ReturnKind::Word);
GT_DECOMP(0x08B27384u, gt::game::st_08B2440C::func_08B27384, gt::ReturnKind::Word);
GT_DECOMP(0x08B2797Cu, gt::game::st_08B2440C::func_08B2797C, gt::ReturnKind::Word);
GT_DECOMP(0x08B28090u, gt::game::st_08B2440C::func_08B28090, gt::ReturnKind::Word);
