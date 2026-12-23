// Structured rewrites of functions from 08AE4814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE4814 {

using namespace gt::game::structured;

// Packs its arguments (a0 object, a1 value, a2 flag, a3 level, t0/t1 amounts, t2 mode, t3 offset and the three words on the
// caller's stack) into a 0x10 record in the frame and sends it to 0x08AE4568 or 0x08AE85E8.
void func_08AE4814(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const s32 level = static_cast<s32>(argument(ctx, 3));
    const s32 amount_a = static_cast<s32>(argument(ctx, 4));
    const s32 amount_b = static_cast<s32>(argument(ctx, 5));
    const u32 mode = argument(ctx, 6);
    const s32 offset = static_cast<s32>(argument(ctx, 7));
    GuestFrame frame(ctx, 0x50u);
    const u32 record = frame.at(0u);
    // The caller's stack words, just above the frame.
    const u32 stacked = word(rt, frame.at(0x50u));
    const s32 stacked_amount = s32_at(rt, frame.at(0x54u));
    const u32 flag_a = argument(ctx, 2) == 1u ? 1u : 0u;
    const u32 level_bits = level < 0 ? 0u : static_cast<u32>(std::min<s32>(level, 0x7F));
    const u32 amount_a_bits = amount_a < 0 ? 0u : static_cast<u32>(std::min<s32>(amount_a, 0xF));
    const u32 amount_b_bits = amount_b < 0 ? 0u : static_cast<u32>(std::min<s32>(amount_b, 0xF));
    u32 mode_bits;
    u32 offset_bits;
    if (offset < 0) {
        mode_bits = mode == 1u ? 6u : 2u;
        offset_bits = static_cast<u32>(offset + 0x7F);
    } else {
        mode_bits = mode == 1u ? 4u : 0u;
        offset_bits = static_cast<u32>(0x7F - offset);
    }
    const u32 flag_b = stacked == 1u ? 1u : 0u;
    const u32 tail_bits = stacked_amount < 0 ? 0u : static_cast<u32>(std::min<s32>(stacked_amount, 0x1F));
    const u32 first_word = (flag_a << 15) | (level_bits << 8) | (amount_a_bits << 4) | amount_b_bits;
    const u32 second_word = (mode_bits << 13) | (offset_bits << 6) | (flag_b << 5) | tail_bits;
    put(rt, record, 0x10u);
    put(rt, record + 0x4u, value);
    const u32 stacked_extra = word(rt, frame.at(0x58u));
    put(rt, record + 0x8u, first_word);
    put(rt, record + 0xCu, second_word);
    give(ctx, stacked_extra);  // a callee that leaves v0 alone gives this back
    if (stacked_extra != 0u) {
        call(rt, ctx, 0x08AE4568u, {object, record});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), record});
    }
}

// Allocates a free node from the global list at 0x08D409A4 for the owner a0 (words a1/a2 kept on the frame, a3 count,
// t0 value source), fills its halfwords at +0x38 from 0x08AEF0FC(source, i), announces them with 0x08AE9E94, initialises
// the node (0x08AE68D8, 0x08ADC1CC) and splices it into the owner's list at +0x18. Answers the node, or 0 on failure.
void func_08AE70C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const s32 count = static_cast<s32>(argument(ctx, 3));
    const u32 source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(0x4u), second);
    const u32 free = word(rt, 0x08D409A4u + 0x4u);
    const u32 node = static_cast<s32>(word(rt, free + 0x8u)) >= 0 ? free : 0u;
    if (node == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 0x2u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C91908u, 0x37Eu, 0x08C919F0u});
        give(ctx, 0u);
        return;
    }
    const u32 table = node + 0x38u;
    const u32 minus_one = 0xFFFFFFFFu;
    put16(rt, table, minus_one);
    put16(rt, table + 0x2u, minus_one);
    const bool listed = count > 0;
    bool aborting = false;
    if (listed) {
        u32 at = table;
        s32 index = 0;
        for (;;) {
            const u32 value = call(rt, ctx, 0x08AEF0FCu, {source, static_cast<u32>(index)});
            const s32 stored = static_cast<s16>(value);
            put16(rt, at, value);
            ++index;
            at += 0x2u;
            if (stored < 0) {
                aborting = true;
                break;
            }
            call(rt, ctx, 0x08AE9E94u, {static_cast<u32>(stored), 0x08AE6EF4u, table});
            if (index >= count) break;
        }
        if (!aborting) {
            s32 scanned = 0;
            u32 scan = table;
            s32 value = s16_at(rt, scan);
            for (;;) {
                ++scanned;
                scan += 0x2u;
                if (value < 0) break;
                if (!(scanned < count)) {
                    value = 0;
                    break;
                }
                value = s16_at(rt, scan);
            }
            if (value < 0) {
                if ((word(rt, 0x08CDFB3Cu) & 0x2u) != 0u)
                    call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C91908u, 0x39Eu, 0x08C919DCu});
                aborting = true;
            } else {
                for (s32 i = 0; i < count; ++i)
                    call(rt, ctx, 0x08AE9E94u, {static_cast<u32>(s16_at(rt, table + 2u * static_cast<u32>(i))), 0x08AE6F58u, node});
            }
        }
    }
    if (aborting) {
        for (s32 i = 0; i < count; ++i) {
            const s32 entry = s16_at(rt, table + 2u * static_cast<u32>(i));
            if (entry >= 0) {
                call(rt, ctx, 0x08AEF874u, {static_cast<u32>(entry), 3u, 0u, 0u});
                const s32 reloaded = s16_at(rt, table + 2u * static_cast<u32>(i));
                call(rt, ctx, 0x08AEF1A8u, {static_cast<u32>(reloaded)});
            }
        }
        const u32 previous = word(rt, node);
        if (previous != node) {
            put(rt, previous + 0x4u, word(rt, node + 0x4u));
            const u32 next = word(rt, node + 0x4u);
            put(rt, node + 0x4u, node);
            put(rt, next, previous);
            put(rt, node, node);
        }
        const u32 head = word(rt, 0x08D409A4u);
        put(rt, node + 0x4u, 0x08D409A4u);
        put(rt, head + 0x4u, node);
        const u32 back = word(rt, node + 0x4u);
        put(rt, node, head);
        put(rt, back, node);
        give(ctx, 0u);
        return;
    }
    put(rt, node + 0x10u, owner);
    put(rt, node + 0x8u, first);
    const u32 link = node + 0x14u;
    put(rt, link + 0xCu, 0u);
    put(rt, link + 0x4u, link);
    put(rt, link + 0x8u, minus_one);
    put(rt, node + 0x14u, link);
    put8(rt, node + 0x53u, 0xCu);
    put16(rt, node + 0x4Cu, 0x1000u);
    put8(rt, node + 0x36u, static_cast<u32>(count));
    put(rt, node + 0x24u, 0u);
    put(rt, node + 0x28u, 0u);
    put(rt, node + 0x2Cu, 0u);
    put(rt, node + 0x30u, 0u);
    put8(rt, node + 0x52u, 0xCu);
    put16(rt, node + 0x34u, second);
    put16(rt, node + 0x40u, 0x1000u);
    put16(rt, node + 0x48u, 0x1000u);
    put16(rt, node + 0x4Au, 0x1000u);
    put16(rt, node + 0x44u, 0x1000u);
    put16(rt, node + 0x46u, 0x1000u);
    put(rt, node + 0x3Cu, 0u);
    put16(rt, node + 0x42u, 0u);
    put8(rt, node + 0x50u, 0u);
    put8(rt, node + 0x51u, 0u);
    call(rt, ctx, 0x08AE68D8u, {node + 0x5Cu});
    put16(rt, node + 0x5Cu, minus_one);
    put(rt, node + 0xA8u, 0u);
    put(rt, node + 0xACu, 0u);
    put(rt, node + 0xB0u, 0u);
    put(rt, node + 0xB4u, 0u);
    call(rt, ctx, 0x08ADC1CCu, {second});
    const u32 current = word(rt, node);
    if (current != node) {
        put(rt, current + 0x4u, word(rt, node + 0x4u));
        const u32 next = word(rt, node + 0x4u);
        put(rt, node + 0x4u, node);
        put(rt, next, current);
        put(rt, node, node);
    }
    const u32 head = word(rt, owner + 0x18u);
    put(rt, node + 0x4u, owner + 0x18u);
    put(rt, head + 0x4u, node);
    const u32 flags = word(rt, owner + 0xCu);
    const u32 back = word(rt, node + 0x4u);
    put(rt, node, head);
    put(rt, owner + 0xCu, flags | 0x2u);
    put(rt, back, node);
    give(ctx, node);
}

// (a0 < 0x20, a1 < 3, a2, a3 >= a2): checks the bounds, adds the row's words +0xC/+0x10 to a2 and a3 and stores the sums at the
// ((a1*32 + a0)*16 + 0x08D40A38) record's +0x8C..+0x98, answering that base; reports through 0x08AD83B8 on failure.
void func_08AE9630(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 row_index = argument(ctx, 1);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    bool failed = index >= 0x20u || row_index >= 3u;
    if (!failed && signed_of(high) < signed_of(low)) failed = true;
    if (!failed) {
        const u32 row = 0x08D40A38u + row_index * 16u;
        const u32 low_word = word(rt, row + 0xCu);
        const u32 high_word = word(rt, row + 0x10u);
        const u32 sum_a2 = low_word + low;
        const u32 sum_a3 = low_word + high;
        const bool bad = signed_of(sum_a2) < signed_of(low_word) || signed_of(high_word) < signed_of(sum_a2) ||
                         signed_of(sum_a3) < signed_of(low_word) || signed_of(high_word) < signed_of(sum_a3);
        if (bad) {
            failed = true;
        } else {
            const u32 base = ((row_index * 32u + index) * 16u) + 0x08D40A38u;
            put(rt, base + 0x98u, sum_a2);
            put(rt, base + 0x90u, sum_a3);
            put(rt, base + 0x94u, sum_a3 - sum_a2 + 1u);
            put(rt, base + 0x8Cu, sum_a2);
            give(ctx, base);
        }
    }
    if (failed) {
        const u32 reporting = word(rt, 0x08CDFB3Cu) & 1u;
        give(ctx, reporting);
        if (reporting != 0u) {
            give(ctx, 0x08CE0000u);  // a callee that leaves v0 alone gives this back
            call(rt, ctx, 0x08AD83B8u,
                 {word(rt, 0x08CDFB40u), 0x08C91AB4u, 0xB2u, 0x08C91ABCu, index, row_index, low, high});
        }
    }
}

} // namespace st_08AE4814
} // namespace gt::game

GT_DECOMP(0x08AE4814u, gt::game::st_08AE4814::func_08AE4814, gt::ReturnKind::Word);
GT_DECOMP(0x08AE70C0u, gt::game::st_08AE4814::func_08AE70C0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9630u, gt::game::st_08AE4814::func_08AE9630, gt::ReturnKind::Word);
