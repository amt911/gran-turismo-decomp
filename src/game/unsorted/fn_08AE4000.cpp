// Functions from 08AE4000 on, in address order.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08AE4778: builds a three-word record on the frame (0xF, a1, a2) and either hands it to 0x08AE4568(a0, record)
// when a3 is set, or to 0x08AE85E8(sign-extended half at a0+0x1A, record) when it is not.
GT_FUNCTION(0x08AE4778u, func_08AE4778, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x0u), 0xFu);
    put(game, frame.at(0x4u), a1);
    put(game, frame.at(0x8u), a2);
    if (a3 != 0u) {
        func_08AE4568(game, a0, frame.at(0x0u));
        return;
    }
    func_08AE85E8(game, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (a0 + 0x1Au))))), frame.at(0x0u));
}

GT_FUNCTION(0x08AE4A7Cu, func_08AE4A7C, Word, (Game &game, u32, u32 a1, u32 a2)) {
    u32 kept_v1 = 0u;
    kept_v1 = (u8_at(game, a1 + 0xBu) + 1u) << 24;
    return a2 | kept_v1;
}

// Runs a task's step callback while it asks to continue (at most 0x4000 steps).
GT_FUNCTION(0x08AE55D0u, func_08AE55D0, Word, (Game &game, u32 owner, u32 task, u32 ticks, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    s32 steps = 0;
    for (;;) {
        if (u8_at(game, task + 0x55u) != 0u) break;
        if (static_cast<s32>(word(game, task + 0x4Cu)) > 0) break;
        if (static_cast<s32>(call_pointer(game, word(game, task + 0x38u), {task, task, ticks, a3, a4, a5, a6, a7}).v0) <= 0) break;
        if (!(steps < 0x4000)) break;
        ++steps;
        if ((result = func_08AE4BB0(game, owner, task, 1u)) == 0u) return result;
    }
    if (steps < 0x4000) {
        if (static_cast<s32>(call_pointer(game, word(game, task + 0x38u), {task}).v0) > 0) {
            const u32 remaining = word(game, task + 0x4Cu) - ticks;
            put(game, task + 0x4Cu, remaining);
            return remaining;
        }
    } else if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9145Cu, 0x818u, 0x08C916D8u);
    }
    put8(game, task + 0x55u, 1u);
    return 1u;
}

GT_FUNCTION(0x08AE56D8u, func_08AE56D8, Void, (Game &game, u32 owner, u32 object, u32 elapsed, u32, u32, u32, u32, u32)) {
    // Steps the object in a1 until its done flag or delay stops the loop.
    Frame frame(game, 0x10u);
    for (;;) {
        if (s8_at(game, object + 0x55u) != 0 || static_cast<s32>(word(game, object + 0x4Cu)) > 0) break;
        const u32 available = func_08ADAB0C(game, static_cast<u32>(s16_at(game, object + 0x1Cu)));
        if (static_cast<s32>(available) <= 0) break;
        if (func_08AE4BB0(game, owner, object, 0u) == 0u) return;
    }
    const u32 remaining = func_08ADAEEC(game, static_cast<u32>(s16_at(game, object + 0x1Cu)));
    if (remaining != 0u) {
        put8(game, object + 0x55u, 1u);
    } else {
        const u32 delay = word(game, object + 0x4Cu);
        if (static_cast<s32>(delay) > 0) put(game, object + 0x4Cu, delay - elapsed);
    }
}

GT_FUNCTION(0x08AE5BDCu, func_08AE5BDC, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, word(game, a0 + 0x34u)); answer = word(game, a0 + 0x34u);
    {
                                                                   u32 target = answer;
                                                                   call_address(game, target, {a0, a1});
                                                               }
}

// func_08AE56D8 with other constants:
GT_FUNCTION(0x08AE61C4u, func_08AE61C4, Void, (Game &game, u32 owner, u32 object, u32 elapsed, u32, u32, u32, u32, u32)) {
    // Steps the object in a1 until its done flag or delay stops the loop.
    Frame frame(game, 0x10u);
    for (;;) {
        if (s8_at(game, object + 0x55u) != 0 || static_cast<s32>(word(game, object + 0x4Cu)) > 0) break;
        const u32 available = func_08ADAB0C(game, static_cast<u32>(s16_at(game, object + 0x1Cu)));
        if (static_cast<s32>(available) <= 0) break;
        if (func_08AE5D60(game, owner, object, 0u) == 0u) return;
    }
    const u32 remaining = func_08ADAEEC(game, static_cast<u32>(s16_at(game, object + 0x1Cu)));
    if (remaining != 0u) {
        put8(game, object + 0x55u, 1u);
    } else {
        const u32 delay = word(game, object + 0x4Cu);
        if (static_cast<s32>(delay) > 0) put(game, object + 0x4Cu, delay - elapsed);
    }
}

// 0x08AE6268 (a0 = this, a1 = an argument): the node at this + 0x18 (when its word +8 is not negative) walks its chain through
// word +4: for each node, this + 0x10's float +0xFC scaled by 0x08CB6130 is truncated and taken off the node's word +0x4C,
// the node's bytes +0x84..+0x89 take the state's bytes +0xE4..+0xE7 split into their high and low nibbles, 0x08D40974 is
// set to 1 while the node's function at +0x28 (this, node, argument) runs, then 0x08AE8658(node's halfword +0x1A)'s bit 6 sets
// this's word +0xC bit 6, and when the node's byte +0x55 is set with bit 1 clear 0x08AE34A8(node) runs. v0 = the byte / that
// call's answer, or 1 when the first node's word +8 is negative.
GT_FUNCTION(0x08AE6268u, func_08AE6268, Void, (Game &game, u32 self, u32 argument_value)) {
    const u32 first = word(game, self + 0x18u);
    const u32 state = word(game, self + 0x10u);  // s2: loaded once, the first pass reads it, later passes reload this + 0x10
    const bool negative = static_cast<s32>(word(game, first + 8u)) < 0;
    // movz: the node is kept only when its +8 word is not negative.
    u32 node = negative ? 0u : first;
    if (node == 0u) {
        return;
    }
    u32 live = state;  // a2: the state the next float is loaded from
    while (node != 0u) {
        const float scaled = hot::psp_mul(float_at(game, live + 0xFCu), float_at(game, 0x08CB6130u));
        const u32 old_count = word(game, node + 0x4Cu);
        const u32 candidate = word(game, node + 4u);
        const u32 next = static_cast<s32>(word(game, candidate + 8u)) < 0 ? 0u : candidate;  // s4
        put(game, node + 0x4Cu, old_count - truncated_word(scaled));
        put8(game, node + 0x84u, u8_at(game, state + 0xE4u) & 0xF0u);
        put8(game, node + 0x85u, u8_at(game, state + 0xE5u) & 0xF0u);
        put8(game, node + 0x86u, u8_at(game, state + 0xE4u) & 0x0Fu);
        put8(game, node + 0x87u, u8_at(game, state + 0xE5u) & 0x0Fu);
        put8(game, node + 0x88u, u8_at(game, state + 0xE6u));
        put8(game, node + 0x89u, u8_at(game, state + 0xE7u));
        put(game, 0x08D40974u, 1u);
        call_pointer(game, word(game, node + 0x28u), {self, node, argument_value});
        put(game, 0x08D40974u, 0u);
        const u32 flags = func_08AE8658(game, static_cast<u32>(s16_at(game, node + 0x1Au)));
        if ((flags & 0x40u) != 0u) put(game, self + 0xCu, word(game, self + 0xCu) | 0x40u);
        const s32 busy = static_cast<s32>(static_cast<s8>(u8_at(game, node + 0x55u)));  // lb
        if (busy != 0 && (flags & 2u) == 0u) func_08AE34A8(game, node);
        node = next;
        if (node == 0u) break;
        live = word(game, self + 0x10u);  // the delay slot of the jump back
    }
}

GT_FUNCTION(0x08AE64CCu, func_08AE64CC, Word, (Game &game)) {
    return word(game, 0x08D40958u);
}

GT_FUNCTION(0x08AE64D8u, func_08AE64D8, Word, (Game &game)) {
    return word(game, 0x08D40970u);
}

GT_FUNCTION(0x08AE64E4u, func_08AE64E4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    const u32 result = func_08AD8C5C(game, 0x08D40944u, 0u);
    func_08AEB82C(game);
    return result;
}

GT_FUNCTION(0x08AE6520u, func_08AE6520, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    const u32 result = func_08AD8C5C(game, 0x08D4095Cu, 0u);
    func_08AEB82C(game);
    return result;
}

GT_FUNCTION(0x08AE65FCu, func_08AE65FC, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 5u, 0x40u);
    put8(game, a0 + 3u, 0x80u);
    put8(game, a0, 0u);
    put8(game, a0 + 1u, 0u);
    put8(game, a0 + 2u, 0x80u);
    put8(game, a0 + 4u, 0x40u);
    return 0xFFFFFF80u;
}

// Initialises the pool table at 0x08D40978 from `config`: reads four named entries, registers sixteen 6-byte records, then allocates
// three pools and links each to its list head. Answers 1; when an allocation fails, frees the pools and answers 0.
GT_FUNCTION(0x08AE6620u, func_08AE6620, Word, (Game &game, u32 config)) {
    Frame frame(game, 0x10u);
    const u32 table = 0x08D40978u;
    gt_libc_memset(game, table, 0u, 0xC0u);
    func_08AD8960(game, config, 0x08C91930u, table + 0x28u, 0x20u);
    func_08AD8960(game, config, 0x08C91940u, table + 0x40u, 0x40u);
    func_08AD8960(game, config, 0x08C91950u, table + 0x58u, 0x40u);
    func_08AD8960(game, config, 0x08C91960u, table + 0xBCu, 0u);
    if (word(game, table + 0xBCu) != 0u && (word(game, 0x08CDFB3Cu) & 4u) != 0u) func_08AD8464(game, 0x08C91970u);
    u32 record = 0x08D409D4u;
    for (s32 left = 0xF; left >= 0; --left, record += 6u) func_08AE65FC(game, record);

    const auto fail = [&]() -> u32 {
        for (const u32 slot : {0x54u, 0x3Cu, 0x24u}) {
            const u32 pool = word(game, table + slot);
            if (pool != 0u) func_08AD85C8(game, pool);
        }
        return 0u;
    };
    const u32 minus_one = 0xFFFFFFFFu;

    u32 count = word(game, table + 0x28u);
    u32 pool = func_08AD84B4(game, ((count << 2) + count) << 5, 1u);
    put(game, table + 0x24u, pool);
    if (pool == 0u) return fail();
    const u32 first_head = table + 4u;
    const u32 second_head = table + 0x14u;
    put(game, table + 4u, first_head);
    put(game, first_head + 0xCu, 0u);
    put(game, first_head + 4u, first_head);
    put(game, first_head + 8u, minus_one);
    put(game, table + 0x14u, second_head);
    put(game, second_head + 4u, second_head);
    put(game, second_head + 8u, minus_one);
    put(game, second_head + 0xCu, 0u);
    func_08AD8C18(game, second_head, pool, word(game, table + 0x28u), 0xA0u);

    count = word(game, table + 0x40u);
    pool = func_08AD84B4(game, count * 0xB8u, 1u);
    put(game, table + 0x3Cu, pool);
    if (pool == 0u) return fail();
    const u32 third_head = table + 0x2Cu;
    put(game, table + 0x2Cu, third_head);
    put(game, third_head + 4u, third_head);
    put(game, third_head + 8u, minus_one);
    put(game, third_head + 0xCu, 0u);
    func_08AD8C18(game, third_head, pool, word(game, table + 0x40u), 0xB8u);

    count = word(game, table + 0x58u);
    pool = func_08AD84B4(game, ((count << 2) + count) << 3, 1u);
    put(game, table + 0x54u, pool);
    if (pool == 0u) return fail();
    const u32 fourth_head = table + 0x44u;
    put(game, table + 0x44u, fourth_head);
    put(game, fourth_head + 8u, minus_one);
    put(game, fourth_head + 4u, fourth_head);
    put(game, fourth_head + 0xCu, 0u);
    func_08AD8C18(game, fourth_head, pool, word(game, table + 0x58u), 0x28u);
    put(game, table, 1u);
    return 1u;
}

// Clears the header at self (two halfwords) and the 24 halfwords from +0x1A, then fills four 0xC-byte entries from
// self with (0x1000, 0x3E8) at +0x22/+0x24.
GT_FUNCTION(0x08AE68D8u, func_08AE68D8, Void, (Game &game, u32 self)) {
    put16(game, self, 0u);
    put16(game, self + 2u, 0u);
    u32 slot = self + 0x1Au;
    for (s32 left = 0x17; left >= 0; --left) {
        put16(game, slot, 0u);
        slot += 2u;
    }
    u32 entry = self;
    for (s32 left = 3; left >= 0; --left) {
        put16(game, entry + 0x22u, 0x1000u);
        put16(game, entry + 0x24u, 0x3E8u);
        entry += 0xCu;
    }
}

// func_08AE69F4(flag = a0, value = a1): takes the next free 0x98-byte slot of the pool at 0x08D4098C (the slot is pool[4] when its word +8 is not negative; none: v0 = -1, reported through func_08AD83B8([0x08CDFB44], 0x08C91908, 0x260, 0x08C91980) when bit 1 of [0x08CDFB3C] is set), initialises two embedded list heads at slot + 0x18 / 0x28
// (next/prev self, word +8 = -1, +0xC = 0), slot[0x10] = value, slot[0xC] = 1, slot[0x14] = flag; flag == 1 copies the 0x60 bytes at 0x08D409D4 to slot + 0x38. The slot is unlinked from its current list when it is linked (slot[0] != slot) and put at the head of the list whose sentinel is at 0x08D4097C; v0 = slot[8].
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `const u32 slot = signed_of(word(rt, candidate + 8u)) < 0 ? 0u : candidate;`; `if (slot == 0u) {`; `if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {`; `if (flag == 1u) {`; `} while (from != kPool + 0xA8u);`; `if (previous != slot) {`.
GT_FUNCTION(0x08AE69F4u, func_08AE69F4, Word, (Game &game, u32 flag, u32 value)) {
    const Frame original_frame(game, 0x10u);
    constexpr u32 kPool = 0x08D4098Cu;
    constexpr u32 kSentinel = 0x08D4097Cu;
    const u32 candidate = word(game, kPool + 4u);
    const u32 slot = signed_of(word(game, candidate + 8u)) < 0 ? 0u : candidate;
    if (slot == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 2u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C91908u, 0x260u, 0x08C91980u);
        }
        return 0xFFFFFFFFu;
    }
    const u32 head_a = slot + 0x18u;
    const u32 head_b = slot + 0x28u;
    put(game, head_a + 0xCu, 0u);
    put(game, head_a + 4u, head_a);
    put(game, head_b + 0xCu, 0u);
    put(game, head_a + 8u, 0xFFFFFFFFu);
    put(game, head_b + 4u, head_b);
    put(game, head_b + 8u, 0xFFFFFFFFu);
    put(game, slot + 0x18u, head_a);
    put(game, slot + 0x10u, value);
    put(game, slot + 0x28u, head_b);
    put(game, slot + 0xCu, 1u);
    put(game, slot + 0x14u, flag);
    if (flag == 1u) {
        u32 from = kPool + 0x48u;
        u32 to = slot + 0x38u;
        do {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            from += 0x10u;
            to += 0x10u;
            put(game, to - 0xCu, w1);
            put(game, to - 8u, w2);
            put(game, to - 4u, w3);
        } while (from != kPool + 0xA8u);
    }
    const u32 previous = word(game, slot);
    if (previous != slot) {
        const u32 next = word(game, slot + 4u);
        put(game, previous + 4u, next);
        const u32 again = word(game, slot + 4u);
        put(game, slot + 4u, slot);
        put(game, again, previous);
        put(game, slot, slot);
    }
    const u32 first = word(game, kSentinel);
    put(game, slot + 4u, kSentinel);
    put(game, first + 4u, slot);
    const u32 second = word(game, slot + 4u);
    put(game, slot, first);
    put(game, second, slot);
    return word(game, slot + 8u);
}

// 0x08AE6E94: walks the list from node = word(a0 + 4) along word(node + 4) while word(node + 8) is non-negative. The first node whose
// signed half at +0x14 equals a1 is handed to 0x08AE6DCC(node, a1), whose result is returned; otherwise v0 is the last link test.
GT_FUNCTION(0x08AE6E94u, func_08AE6E94, Void, (Game &game, u32 a0, u32 key)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, a0 + 4u);
    u32 linkTest = word(game, node + 8u);
    if (static_cast<s32>(linkTest) < 0) node = 0u;
    while (node != 0u) {
        if (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (node + 0x14u))))) == key) {
            func_08AE6DCC(game, node);
            return;
        }
        node = word(game, node + 4u);
        linkTest = static_cast<s32>(word(game, node + 8u)) < 0 ? 1u : 0u;
        if (linkTest != 0u) node = 0u;
    }
}

// Finds the id among two slots; stops it, releases it and marks the slot free.
GT_FUNCTION(0x08AE6EF4u, func_08AE6EF4, Word, (Game &game, u32 id, u32 slot, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    for (s32 i = 0; i < 2; ++i, slot += 0x2u) {
        const u32 stored = static_cast<u32>(s16_at(game, slot));
        if (stored != id) continue;
        func_08AEF874(game, stored, 3u, 0u, 0u);
        func_08AEF1A8(game, static_cast<u32>(s16_at(game, slot)));
        put16(game, slot, 0xFFFFu);
        return 0xFFFFFFFFu;
    }
    return 0u;
}

// Frees the sound handles of this node (all but the kept one when not forced) and of its matching siblings and children.
GT_FUNCTION(0x08AE6F58u, func_08AE6F58, Word, (Game &game, u32 kept, u32 node, u32 force, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    u32 size = u8_at(game, node + 0x36u);
    if (static_cast<s8>(size) > 0) {
        u32 slot = node + 0x30u;
        s32 i = 0;
        do {
            const s32 handle = s16_at(game, slot + 0x8u);
            ++i;
            if (handle >= 0) {
                const u32 id = static_cast<u32>(handle);
                if (force != 0u || id != kept) func_08AEF874(game, id, 3u, 0u, 0u);
                func_08AEF1A8(game, static_cast<u32>(s16_at(game, slot + 0x8u)));
                put16(game, slot + 0x8u, 0xFFFFu);
                size = u8_at(game, node + 0x36u);
            }
            slot += 0x2u;
        } while (i < static_cast<s8>(size));
    }
    const u32 table = word(game, node + 0x10u);
    const u32 root = word(game, table + 0x1Cu);
    u32 other = static_cast<s32>(word(game, root + 0x8u)) < 0 ? 0u : root;
    if (other == 0u) return table;
    do {
        if (other != node && word(game, other + 0x8u) == word(game, node + 0x8u)) {
            u32 other_size = u8_at(game, other + 0x36u);
            if (static_cast<s8>(other_size) > 0) {
                u32 slot = other + 0x30u;
                s32 i = 0;
                do {
                    const s32 handle = s16_at(game, slot + 0x8u);
                    ++i;
                    if (handle >= 0) {
                        func_08AEF874(game, static_cast<u32>(handle), 3u, 0u, 0u);
                        func_08AEF1A8(game, static_cast<u32>(s16_at(game, slot + 0x8u)));
                        put16(game, slot + 0x8u, 0xFFFFu);
                        other_size = u8_at(game, other + 0x36u);
                    }
                    slot += 0x2u;
                } while (i < static_cast<s8>(other_size));
            }
        }
        u32 next = word(game, other + 0x4u);
        const bool negative = static_cast<s32>(word(game, next + 0x8u)) < 0;
        result = negative ? 1u : 0u;
        if (negative) next = 0u;
        other = next;
    } while (other != 0u);
    return result;
}

GT_FUNCTION(0x08AE75C0u, func_08AE75C0, Void, (Game &game, u32, u32 argument_value)) {
    Frame frame(game, 0x10u);
    if (argument_value != 0u) {
        const u32 group = word(game, argument_value + 4u);
        const bool negative = static_cast<s32>(word(game, group + 8u)) < 0;
        u32 node = negative ? 0u : group;
        while (node != 0u) {
            u32 next = word(game, node + 4u);
            const bool next_negative = static_cast<s32>(word(game, next + 8u)) < 0;
            if (next_negative) next = 0u;
            func_08AE740C(game, node);
            node = next;
        }
    }
}

// Creates an object for the request and records two values in it.
GT_FUNCTION(0x08AE7BD8u, func_08AE7BD8, Word, (Game &game, u32 self, u32 request)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 first = word(game, request + 4u);
    const u32 key = word(game, request + 8u);
    const u32 v20 = word(game, request + 0x20u);
    const u32 v0C = word(game, request + 0xCu);
    const u32 v14 = word(game, request + 0x14u);
    const u32 v18 = word(game, request + 0x18u);
    const u32 v1C = word(game, request + 0x1Cu);
    const u32 v10 = word(game, request + 0x10u);
    func_08AE753C(game, self, first, 0u);
    if ((result = func_08ADC1CC(game, key)) == 0u) return result;
    const u32 object = func_08AE7618(game, self, first, key, v0C, v14, v18, v1C, v20);
    if (object != 0u) {
        put16(game, object + 0x40u, static_cast<u16>(v10));
        if (word(game, 0x08D40A34u) != 0u) put8(game, object + 0x50u, 1u);
    }
    return func_08ADC230(game, key);
}

GT_FUNCTION(0x08AE7CD0u, func_08AE7CD0, Void, (Game &)) {
}

// Unpacks a descriptor into a stack request and submits it.
GT_FUNCTION(0x08AE7DBCu, func_08AE7DBC, Word, (Game &game, u32 self, u32 descriptor)) {
    Frame frame(game, 0x50u);
    const u32 packed = word(game, descriptor + 0x4u);
    const u32 bank = word(game, self + 0x10u);
    const u32 extra = word(game, descriptor + 0xCu);
    const u32 kind = static_cast<u32>(static_cast<s32>(packed) >> 24);
    const u32 entry = (((kind << 1) + kind) << 1) + self;
    const u32 program = u8_at(game, entry + 0x38u);
    const u32 channel = u8_at(game, entry + 0x39u);
    const u32 value = word(game, descriptor + 0x8u);
    const u32 volume = static_cast<u32>(static_cast<s16>(u16_at(game, (program << 1) + bank + 0xA8u)));
    put(game, frame.at(0x4u), packed);
    put(game, frame.at(0x8u), volume);
    put(game, frame.at(0xCu), channel);
    put(game, frame.at(0x10u), value);
    put(game, frame.at(0x14u), extra);
    put(game, frame.at(0x0u), 0u);
    return func_08AE78E8(game, self, frame.at(0x0u));
}

// Walks a list of nodes and releases (or only visits) every valid id each node holds.
GT_FUNCTION(0x08AE7F3Cu, func_08AE7F3C, Word, (Game &game, u32 owner, u32 options, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    const u32 head = word(game, owner + 0x1Cu);
    u32 flag = static_cast<s32>(word(game, head + 8u)) < 0 ? 1u : 0u;
    u32 node = flag == 0u ? head : 0u;
    const u32 release = word(game, options + 4u);
    while (node != 0u) {
        u32 count = u8_at(game, node + 0x36u);
        if (static_cast<s8>(count) > 0) {
            s32 index = 0;
            u32 slot = node + 0x30u;
            do {
                const s32 id = s16_at(game, slot + 8u);
                if (id >= 0) {
                    func_08AEF874(game, static_cast<u32>(id), 2u, 0u, 0u);
                    if (release != 0u) {
                        func_08AEF1A8(game, static_cast<u32>(s16_at(game, slot + 8u)));
                        count = u8_at(game, node + 0x36u);
                        put16(game, slot + 8u, 0xFFFFu);
                    } else {
                        count = u8_at(game, node + 0x36u);
                    }
                }
                ++index;
                slot += 2u;
            } while (index < static_cast<s8>(count));
        }
        const u32 next = word(game, node + 4u);
        flag = static_cast<s32>(word(game, next + 8u)) < 0 ? 1u : 0u;
        node = flag != 0u ? 0u : next;
    }
    return flag;
}

} // namespace gt::game
