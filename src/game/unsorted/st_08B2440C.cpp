// Structured rewrites of functions from 08B2440C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Drains `length` bytes from the object into `buffer`: each round locks the mutex at +0x1C, takes up to `length` bytes with
// 0x08B24C1C (advancing the buffer by the taken count times the stride at +0x14), and unlocks; stops when the length is
// drained, the stop flag at +0x9C is set, or a round takes nothing. Returns the total bytes taken.
GT_FUNCTION(0x08B2440Cu, func_08B2440C, Void, (Game &game, u32 self, u32 buffer, u32 remaining)) {
    u32 total = 0u;
    Frame frame(game, 0x20u);
    if (u8_at(game, self + 0x9Cu) != 0u) {
        return;
    }
    const u32 lock = self + 0x1Cu;
    for (;;) {
        gt_libc_page_heap_heap_lock(game, lock);
        bool signal = false;
        if (u8_at(game, self + 0x9Cu) == 0u) {
            const u32 taken = func_08B24C1C(game, self, buffer, remaining);
            remaining -= taken;
            total += taken;
            if (remaining != 0u) {
                buffer += taken * word(game, self + 0x14u);
                gt_libc_page_heap_heap_unlock(game, lock);
                func_08B28C74(game, self + 0x44u);
                func_08B28C44(game, self + 0x70u);
                if (u8_at(game, self + 0x9Cu) == 0u) continue;
                return;
            }
            signal = taken != 0u;
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        if (signal) func_08B28C74(game, self + 0x44u);
        return;
    }
}

// From the triple at object+8 (start, length) and the position at +0x18, returns how much of the range is left: if the
// position is inside the range, length minus the part already passed.
GT_FUNCTION(0x08B24AE8u, func_08B24AE8, Word, (Game &game, u32 self)) {
    u32 length = word(game, self + 0xCu);
    const u32 end = word(game, self + 8u) + length;
    const u32 position = word(game, self + 0x18u);
    if (position < end) length -= end - position;
    return length;
}

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
// v0 = the last rank seen (-1 when nothing was built).
GT_FUNCTION(0x08B26EB8u, func_08B26EB8, Word, (Game &game, u32 self, s32 order, u32 size)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x0u), size);
    s32 block = static_cast<s32>(func_08B26D94(game, self, static_cast<u32>(order)));
    if (block < 0) {
        put16(game, self + 0xEu, 1u);
        put16(game, self + 0xCu, 0u);
        return 0xFFFFFFFFu;
    }
    for (;;) {
        u32 list = self + (static_cast<u32>(block) << 4);
        s32 next = s16_at(game, list + 6u);
        if (next >= 0) {
            u32 node = self + (static_cast<u32>(order) << 4);
            s32 level = order;
            s32 following;
            do {
                func_08B26C84(game, node, 0xFFFFFFFFu);
                const u32 taken = self + (static_cast<u32>(next) << 4);
                const u32 offset = word(game, list);
                const u32 length = word(game, taken);
                const s32 link = s16_at(game, taken + 6u);
                put16(game, node + 8u, static_cast<u32>(next));
                const u32 old_level = static_cast<u32>(level);
                put16(game, list + 6u, 0xFFFFu);
                following = level + 1;
                put16(game, node + 0xAu, static_cast<u32>(block));
                level = following;
                put(game, node, offset + length);
                node += 0x10u;
                put16(game, taken + 6u, 0xFFFFu);
                block = static_cast<s32>(func_08B26D0C(game, self, static_cast<u32>(link), old_level));
                list = self + (static_cast<u32>(block) << 4);
                next = s16_at(game, list + 6u);
            } while (next >= 0);
            if (order != following) {
                const u32 needed = func_08B26E14(game, self, static_cast<u32>(block), 0u);
                if (word(game, frame.at(0x0u)) < needed) {
                    block = static_cast<s32>(func_08B26D94(game, self, static_cast<u32>(order)));
                    if (block < 0) {
                        put16(game, (self + (static_cast<u32>(order) << 4)) + 0xEu, 1u);
                        break;
                    }
                    u32 sum = word(game, self + (static_cast<u32>(block) << 4));
                    s32 walk = block;
                    do {
                        const u32 entry = self + (static_cast<u32>(walk) << 4);
                        const u32 value = word(game, entry);
                        walk = s16_at(game, entry + 6u);
                        put(game, entry, (sum + value) >> 1);
                        sum = value;
                    } while (walk >= 0);
                    continue;
                }
                break;
            }
        }
        put16(game, list + 0xEu, 1u);
        break;
    }
    if (order <= 0) {
        return 0xFFFFFFFFu;
    }
    u32 leaf = self;
    s32 head = -1;
    s32 item = 0;
    do {
        const u32 weight = u16_at(game, leaf + 0xEu);
        if (weight != 0u) {
            s32 previous = -1;
            s32 current = head;
            if (head >= 0) {
                const s32 rank = s16_at(game, leaf + 4u);
                while (current >= 0) {
                    const u32 entry = self + (static_cast<u32>(current) << 4);
                    const u32 other = u16_at(game, entry + 0xEu);
                    if (weight < other) break;
                    if (weight == other && rank < s16_at(game, entry + 4u)) break;
                    previous = current;
                    current = s16_at(game, entry + 6u);
                }
            }
            if (previous >= 0) {
                put16(game, self + (static_cast<u32>(previous) << 4) + 6u, static_cast<u32>(item));
            } else {
                head = item;
            }
            put16(game, leaf + 6u, static_cast<u32>(current));
        }
        ++item;
        leaf += 0x10u;
    } while (order != item);
    if (head < 0) {
        return 0xFFFFFFFFu;
    }
    const u32 root = self + (static_cast<u32>(head) << 4);
    const u32 root_length = u16_at(game, root + 0xEu);
    s32 best = s16_at(game, root + 4u);
    s32 next = s16_at(game, root + 6u);
    u32 bit = 1u << ((root_length - 1u) & 31u);
    if (best < -1) best = -1;
    put16(game, root + 0xCu, 0u);
    u32 code = 0u;
    while (next >= 0) {
        while ((code & bit) != 0u) {
            code ^= bit;
            bit >>= 1;
        }
        code ^= bit;
        const u32 entry = self + (static_cast<u32>(next) << 4);
        const u32 length = u16_at(game, entry + 0xEu);
        const s32 rank = s16_at(game, entry + 4u);
        next = s16_at(game, entry + 6u);
        bit = 1u << ((length - 1u) & 31u);
        if (best < rank) best = rank;
        put16(game, entry + 0xCu, code);
    }
    return static_cast<u32>(best);
}

// Recomputes the fields at object+0x24 and +0x2C from the words at +0x20 and +0x28: +0x24 = +0x20 + 2 * +0x28.
GT_FUNCTION(0x08B27384u, func_08B27384, Void, (Game &game, u32 self)) {
    const u32 base = word(game, self + 0x20u);
    const u32 value = base + (word(game, self + 0x28u) << 1);
    put(game, self + 0x24u, value);
    put(game, self + 0x2Cu, base);
}

// Reads the byte at self+0x84 and, when it is not zero, calls 0x08B278A0(self, 0, 8 - byte) and returns its result;
// otherwise returns 1.
GT_FUNCTION(0x08B2797Cu, func_08B2797C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 value = u8_at(game, self + 0x84u);
    const u32 missing = static_cast<u32>(static_cast<s32>(static_cast<s8>(8u - value)));
    u32 result = 1u;
    if (value != 0u) result = func_08B278A0(game, self, 0u, missing);
    return result;
}

// a0 = self, a1 = a source, a2 = a count. n = 0x08B28068(self, count, count) gives v0 and n = (v0 * 4 + 2) / 3.
// base = source + 4 * min(count, 0x8000). The records at self: +0x10 = base + 2n, +0x18 = source, +0x20 = base,
// +0x28 = n. v0 = n.
GT_FUNCTION(0x08B28090u, func_08B28090, Void, (Game &game, u32 self, u32 source, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08B28068(game, self, count);
    const u32 capped = count > 0x8000u ? 0x8000u : count;
    const u32 base = source + (capped << 2);
    const u32 n = static_cast<u32>((static_cast<u64>((result << 2) + 2u) * 0xAAAAAAABu) >> 33) + 1u;
    const u32 end = base + (n << 1);
    put(game, self + 0x10u, end);
    put(game, self + 0x18u, source);
    put(game, self + 0x20u, base);
    put(game, self + 0x28u, n);
}

} // namespace gt::game
