// Structured rewrites of functions from 08AD8334 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8334 {

using namespace gt::game::structured;

// self = a0, table = a1, index = a2 (8-byte entries), argument_value = a3: copies entry words +0xC and +0x10 to self+0x28
// and self+0x24, runs 0x08AD7CA0(self + 4, entry) and 0x08AD7CA0(self + 0x14, entry), then tail-calls 0x08AD8308(self, a3).
void func_08AD8334(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 entry = table + argument(ctx, 2) * 8u;
    const u32 argument_value = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self + 0x28u, word(rt, entry + 0xCu));
        put(rt, self + 0x24u, word(rt, entry + 0x10u));
        u32 target = self + 4u;
        for (s32 i = 0; i < 2; ++i) {
            call(rt, ctx, 0x08AD7CA0u, {target, entry});
            target += 0x10u;
        }
    }
    tail_call(ctx, 0x08AD8308u, {self, argument_value});
}

// Looks up the entry 0x08AD9E74 gives for (a0, 0x08C90D1C, a2, a3, t0). With one, under the lock (0x08AEB808 / 0x08AEB82C),
// stores a1, a2, t0 and a3 clamped to [0, the entry's word +0x2C] at +0x48, +0x50, +0x4C, +0x54, then runs 0x08ADB03C on it.
void func_08ADAFAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 key = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90D1Cu, second, third, fourth});
    if (entry == 0u) return;
    const s32 limit = s32_at(rt, entry + 0x2Cu);
    const s32 clamped = limit < static_cast<s32>(third) ? limit : static_cast<s32>(third);
    const u32 count = clamped > 0 ? static_cast<u32>(clamped) : 0u;
    call(rt, ctx, 0x08AEB808u);
    put(rt, entry + 0x48u, key);
    put(rt, entry + 0x50u, second);
    put(rt, entry + 0x4Cu, fourth);
    call(rt, ctx, 0x08AEB82Cu);
    put(rt, entry + 0x54u, count);
    call(rt, ctx, 0x08ADB03Cu, {entry});
}

// Two-level table lookup in the object 0x08ADB278(a0, 0x08C90E78) gives back: `row` indexes the table at object+0x34 (count
// at +0x38), whose offset leads into the data at object[0x14]; `column` indexes that one (count at +4). v0 = the entry or 0.
void func_08ADBFE0(Runtime &rt, AllegrexContext &ctx) {
    const s32 row = signed_of(argument(ctx, 1));
    const s32 column = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADB278u, {argument(ctx, 0), 0x08C90E78u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object + 0x34u);
    if (table == 0u || row < 0) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(word(rt, object + 0x38u) - 1u) < row) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = table + static_cast<u32>(row) * 4u;
    const u32 offset = word(rt, slot + 8u);
    if (offset == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 base = word(rt, object + 0x14u);
    const u32 second = base + offset;
    if (column < 0) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(word(rt, second + 4u) - 1u) < column) {
        give(ctx, 0u);
        return;
    }
    const u32 inner = word(rt, second + 8u + static_cast<u32>(column) * 4u);
    if (inner == 0u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, base + inner);
}

// Looks up the object 0x08ADB278(a0, 0x08C90E80); answers the word at index a1 of its table (+0x50, count +0x54, slot +8),
// or 0 when there is no object, the table is null, the index is negative or past the count.
void func_08ADC094(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 object = call(rt, ctx, 0x08ADB278u, {argument(ctx, 0), 0x08C90E80u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object + 0x50u);
    if (table == 0u || index < 0 || signed_of(word(rt, object + 0x54u) - 1u) < index) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, table + static_cast<u32>(index) * 4u + 8u));
}

// owner = a0, key = a1, out1 = a2, out2 = a3, out3 = t0: looks a name up in a sorted table. An empty key (null or zero
// first byte) returns 0 at once. 0x08ADC1CC(owner, key) must answer non-zero and 0x08ADB278(owner, 0x08C90EEC) must give
// a block whose table +0x3C is not null; then out1 = -1 and out2 / out3 = 0 (when not null) and a binary search over
// block[+0x40] entries of 8 bytes (name = block[+0x14] + entry[+4], compared with strcmp) finds the key; the entry's
// type nibble picks the answer: types 3-6 store 0 / 0x10 / 0x11 / 0x12 in out1 and the halfword +0 in out2; types 1-2
// store the type in out1, the low 12 bits of the signed halfword +2 in out2 and the halfword +0 in out3; flag = 1.
// 0x08ADC230(owner) always runs; v0 = the flag.
void func_08ADC4E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 out1 = argument(ctx, 2);
    const u32 out2 = argument(ctx, 3);
    const u32 out3 = argument(ctx, 4);
    if (key == 0u || u8_at(rt, key) == 0u) {
        give(ctx, 0u);
        return;
    }
    const auto finish = [&](u32 flag) {
        call(rt, ctx, 0x08ADC230u, {owner});
        give(ctx, flag);
    };
    if (call(rt, ctx, 0x08ADC1CCu, {owner, key}) == 0u) return finish(0u);
    const u32 block = call(rt, ctx, 0x08ADB278u, {owner, 0x08C90EECu});
    if (block == 0u || word(rt, block + 0x3Cu) == 0u) return finish(0u);
    if (out1 != 0u) put(rt, out1, 0xFFFFFFFFu);
    if (out2 != 0u) put(rt, out2, 0u);
    if (out3 != 0u) put(rt, out3, 0u);
    s32 high = signed_of(word(rt, block + 0x40u)) - 1;
    if (high < 0) return finish(0u);
    s32 low = 0;
    u32 middle = 0u;
    u32 entry = 0u;
    u32 entry_field = 0u;
    for (;;) {
        middle = static_cast<u32>(low) + static_cast<u32>((high - low) >> 1);
        entry = word(rt, block + 0x3Cu) + middle * 8u;
        entry_field = entry + 8u;
        const s32 order = signed_of(call(rt, ctx, guest::strcmp, {word(rt, block + 0x14u) + word(rt, entry_field + 4u), key}));
        if (order > 0) {
            high = static_cast<s32>(middle) - 1;
        } else {
            low = static_cast<s32>(middle) + 1;
            if (order == 0) break;
        }
        if (high < low) return finish(0u);
    }
    u32 field = entry_field;
    u32 kind = word(rt, field) >> 28;
    if (kind == 0u) {
        bool found = false;
        if (static_cast<s32>(middle) > 0) {
            const u32 previous = word(rt, block + 0x3Cu) + middle * 8u;
            if (signed_of(call(rt, ctx, guest::strcmp, {word(rt, block + 0x14u) + word(rt, previous + 4u), key})) == 0) {
                field = previous;
                kind = word(rt, field) >> 28;
                found = true;
            }
        }
        if (!found) {
            if (!(static_cast<s32>(middle) < signed_of(word(rt, block + 0x40u)) - 1)) return finish(0u);
            field = word(rt, block + 0x3Cu) + middle * 8u + 0x10u;
            if (signed_of(call(rt, ctx, guest::strcmp, {word(rt, block + 0x14u) + word(rt, field + 4u), key})) != 0) return finish(0u);
            kind = word(rt, field) >> 28;
        }
    }
    if (kind >= 7u) return finish(0u);
    u32 flag = 0u;
    if (kind == 1u || kind == 2u) {
        if (out1 != 0u) put(rt, out1, kind == 1u ? 1u : 2u);
        if (out2 != 0u) put(rt, out2, static_cast<u32>(s16_at(rt, field + 2u)) & 0xFFFu);
        if (out3 != 0u) put(rt, out3, u16_at(rt, field));
        flag = 1u;
    } else if (kind >= 3u && kind <= 6u) {
        if (out1 != 0u) put(rt, out1, kind == 3u ? 0u : 0xCu + kind);
        if (out2 != 0u) put(rt, out2, u16_at(rt, field));
        flag = 1u;
    }
    finish(flag);
}

// key = a0, out = a1, extra a2/a3/t0: under 0x08AEB808 / 0x08AEB82C, 0x08ADB39C fills a stack table of record pointers
// (one per word at 0x08D40630, size rounded up to 16). 0x08ADC4E0(record[+8], key, a2, a3, t0) runs on each in order;
// the first nonzero answer stores record[+8] through out (when not null) and returns 1; else 0.
void func_08ADC764(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 extra_a = argument(ctx, 2);
    const u32 extra_b = argument(ctx, 3);
    const u32 extra_c = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08AEB808u);
    // One pointer per entry of 0x08D40630, placed on the stack just below the frame.
    const u32 size = (word(rt, 0x08D40630u) * 4u + 0xFu) & ~0xFu;
    const u32 table = frame.at(0u) - size;
    const s32 count = static_cast<s32>(call(rt, ctx, 0x08ADB39Cu, {table}));
    call(rt, ctx, 0x08AEB82Cu);
    for (s32 index = 0; index < count; ++index) {
        const u32 record = word(rt, table + static_cast<u32>(index) * 4u);
        if (call(rt, ctx, 0x08ADC4E0u, {word(rt, record + 8u), key, extra_a, extra_b, extra_c}) == 0u)
            continue;
        if (out != 0u) put(rt, out, word(rt, record + 8u));
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
}

} // namespace st_08AD8334
} // namespace gt::game

GT_DECOMP(0x08AD8334u, gt::game::st_08AD8334::func_08AD8334, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAFACu, gt::game::st_08AD8334::func_08ADAFAC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBFE0u, gt::game::st_08AD8334::func_08ADBFE0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC094u, gt::game::st_08AD8334::func_08ADC094, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC4E0u, gt::game::st_08AD8334::func_08ADC4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC764u, gt::game::st_08AD8334::func_08ADC764, gt::ReturnKind::Word);
