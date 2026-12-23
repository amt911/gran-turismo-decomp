// Structured rewrites of functions from 08AD9E74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD9E74 {

using namespace gt::game::structured;

// Looks up the entry at `index` in the 0x08D405FC table (word at +0x28 entries, base at +0x24, 0x58 bytes each);
// answers the entry when in range and bit 0 of its word +0xC is set, otherwise 0 (logging when `complain` is set).
void func_08AD9E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 complain = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D405FCu;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < static_cast<s32>(word(rt, table + 0x28u))) {
        const u32 entry = word(rt, table + 0x24u) + index * 0x58u;
        if ((word(rt, entry + 0xCu) & 0x1u) != 0u) {
            give(ctx, entry);
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 0x2u) != 0u)
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90B68u, 0x6Cu, 0x08C90B74u, index, complain, argument(ctx, 6), argument(ctx, 7)});
    give(ctx, 0u);
}

// Looks up the object 0x08AD9E74 finds for (a0, 0x08C90CA0) and answers its base field +0x28 plus
// (field +0x3C + a1) modulo its size (+0x2C); 0 when there is no object.
void func_08ADAA34(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 offset = argument(ctx, 1);
    const u32 object = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90CA0u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const s32 position = signed_of(word(rt, object + 0x3Cu) + offset);
    const s32 size = signed_of(word(rt, object + 0x2Cu));
    give(ctx, word(rt, object + 0x28u) + static_cast<u32>(remainder(position, size)));
}

// Same lookup (0x08C90CCC) answering the smaller of (size - position modulo size) and (field +0x40 - a1); 0 when absent.
void func_08ADAB7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 offset = argument(ctx, 1);
    const u32 object = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90CCCu});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const s32 position = signed_of(word(rt, object + 0x3Cu) + offset);
    const s32 size = signed_of(word(rt, object + 0x2Cu));
    const u32 until = word(rt, object + 0x40u) - offset;
    const u32 room = static_cast<u32>(size) - static_cast<u32>(remainder(position, size));
    give(ctx, room < until ? room : until);
}

// Looks up the entry 0x08AD9E74 gives for (a0, 0x08C90D1C, a2, a3, t0). With one, under the lock (0x08AEB808 / 0x08AEB82C),
// stores a1, a2, t0 and a3 clamped to [0, the entry's word +0x2C] at +0x48, +0x50, +0x4C, +0x54, then runs 0x08ADB03C on it.
void func_08ADAFAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 key = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90D1Cu});
    if (entry == 0u) return;
    const u32 limit = word(rt, entry + 0x2Cu);
    const u32 bound = limit < third ? limit : third;
    const u32 count = static_cast<s32>(bound) > 0 ? bound : 0u;
    call(rt, ctx, 0x08AEB808u);
    put(rt, entry + 0x48u, key);
    put(rt, entry + 0x50u, second);
    put(rt, entry + 0x4Cu, fourth);
    put(rt, entry + 0x54u, count);
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADB03Cu, {entry});
}

// No arguments: runs 0x08AEB808, gets 0x08AD8C5C(0x08D40610, 0), runs 0x08AEB82C and answers the 0x08AD8C5C result.
void func_08ADB0D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AEB808u);
    const u32 result = call(rt, ctx, 0x08AD8C5Cu, {0x08D40610u, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, result);
}

// Looks up the object 0x08ADB278(a0, 0x08C90E80); answers the word at index a1 of its table (+0x50, count +0x54, slot +8),
// or 0 when there is no object, the index is negative or past the count.
void func_08ADC094(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 index = argument(ctx, 1);
    const u32 object = call(rt, ctx, 0x08ADB278u, {argument(ctx, 0), 0x08C90E80u});
    u32 result = 0u;
    if (object != 0u) {
        const u32 table = word(rt, object + 0x50u);
        if (table != 0u && static_cast<s32>(index) >= 0 && static_cast<s32>(index) < static_cast<s32>(word(rt, object + 0x54u)))
            result = word(rt, table + index * 4u + 8u);
    }
    give(ctx, result);
}

// Looks up 0x08ADB278(a0, 0x08C90EA4); answers 0 when absent, else whether its word +0x198 is positive, calling
// 0x08AD96D8(a0) repeatedly while a1 is set and that word stays positive.
void func_08ADC27C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const bool nonzero = argument(ctx, 1) != 0u;
    const u32 found = call(rt, ctx, 0x08ADB278u, {object, 0x08C90EA4u});
    if (found == 0u) {
        give(ctx, 0u);
        return;
    }
    for (;;) {
        const bool positive = static_cast<s32>(word(rt, found + 0x198u)) > 0;
        give(ctx, positive ? 1u : 0u);
        if (!(nonzero && positive)) return;
        call(rt, ctx, 0x08AD96D8u, {object});
    }
}

// owner = a0, key = a1, out1 = a2, out2 = a3, out3 = t0: looks a name up in a sorted table. An empty key (null or zero
// first byte) returns 0 at once. 0x08ADC1CC(owner, key) must answer non-zero and 0x08ADB278(owner, 0x08C90EEC) must give
// a block whose table +0x3C is not null; then out1 = -1 and out2 / out3 = 0 (when not null) and a binary search over
// block[+0x40] entries of 8 bytes (name = block[+0x14] + entry[+4] + 4, compared with strcmp) finds the key; the entry's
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
    const u32 callee_t0 = argument(ctx, 6);
    const u32 callee_t1 = argument(ctx, 7);
    if (key == 0u || u8_at(rt, key) == 0u) {
        give(ctx, 0u);
        return;
    }
    const auto finish = [&](u32 flag) {
        call(rt, ctx, 0x08ADC230u, {owner});
        give(ctx, flag);
    };
    if (call(rt, ctx, 0x08ADC1CCu, {owner, key, 0u, 0u, 0u, 0u, callee_t0, callee_t1}) == 0u) return finish(0u);
    const u32 block = call(rt, ctx, 0x08ADB278u, {owner, 0x08C90EECu, 0u, 0u, 0u, 0u, callee_t0, callee_t1});
    if (block == 0u || word(rt, block + 0x3Cu) == 0u) return finish(0u);
    if (out1 != 0u) put(rt, out1, 0xFFFFFFFFu);
    if (out2 != 0u) put(rt, out2, 0u);
    if (out3 != 0u) put(rt, out3, 0u);
    s32 high = signed_of(word(rt, block + 0x40u)) - 1;
    if (high < 0) return finish(0u);
    s32 low = 0;
    u32 middle = 0u;
    u32 entry = 0u;
    for (;;) {
        middle = static_cast<u32>(low) + static_cast<u32>((high - low) >> 1);
        entry = word(rt, block + 0x3Cu) + middle * 8u;
        const s32 order = signed_of(call(rt, ctx, guest::strcmp,
                                         {word(rt, block + 0x14u) + word(rt, entry + 12u), key, 0u, 0u, 0u, 0u, callee_t0, callee_t1}));
        if (order > 0) {
            high = static_cast<s32>(middle) - 1;
        } else {
            low = static_cast<s32>(middle) + 1;
            if (order == 0) break;
        }
        if (high < low) return finish(0u);
    }
    const auto compare_at = [&](u32 offset) {
        const u32 field = entry + offset;
        return signed_of(call(rt, ctx, guest::strcmp,
                              {word(rt, block + 0x14u) + word(rt, field + 4u), key, 0u, 0u, 0u, 0u, callee_t0, callee_t1}));
    };
    u32 field = entry + 8u;
    u32 kind = word(rt, field) >> 28;
    if (kind == 0u) {
        bool found = false;
        if (static_cast<s32>(middle) > 0 && compare_at(0u) == 0) {
            field = entry;
            kind = word(rt, field) >> 28;
            found = true;
        }
        if (!found) {
            if (!(static_cast<s32>(middle) < signed_of(word(rt, block + 0x40u)) - 1)) return finish(0u);
            field = entry + 0x10u;
            if (compare_at(0x10u) != 0) return finish(0u);
            kind = word(rt, field) >> 28;
        }
    }
    if (kind >= 7u) return finish(0u);
    u32 flag = 0u;
    if (kind == 1u || kind == 2u) {
        if (out1 != 0u) put(rt, out1, kind);
        if (out2 != 0u) put(rt, out2, u16_at(rt, field + 2u) & 0xFFFu);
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
    const u32 callee_t1 = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08AEB808u);
    // One pointer per entry of 0x08D40630, placed on the stack just below the frame.
    const u32 size = (word(rt, 0x08D40630u) * 4u + 0xFu) & ~0xFu;
    const u32 table = frame.at(0u) - size;
    const s32 count = static_cast<s32>(call(rt, ctx, 0x08ADB39Cu, {table, 0u, 0u, 0u, 0u, callee_t1, callee_t2, callee_t3}));
    call(rt, ctx, 0x08AEB82Cu);
    for (s32 index = 0; index < count; ++index) {
        const u32 record = word(rt, table + static_cast<u32>(index) * 4u);
        if (call(rt, ctx, 0x08ADC4E0u,
                 {word(rt, record + 8u), key, extra_a, extra_b, extra_c, callee_t1, callee_t2, callee_t3}) == 0u)
            continue;
        if (out != 0u) put(rt, out, word(rt, record + 8u));
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
}

// record = a0, (a1 = its found slot, unused), value = a2:a3, flags = t0: maps a 64-bit value into the record's range
// [base, limit) built from words +0x20/+0x24/+0x28 (flag 0x10: 0..ceiling, 0x20: full range), clamping to the ceiling
// and wrapping by length * the signed byte at +0xA via 0x08B6FBA4 (remainder) or by the step count directly.
void func_08ADCF48(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 record = argument(ctx, 0);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 callee_t1 = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    const u32 ceiling = word(rt, record + 0x20u);
    u32 base = word(rt, record + 0x24u);
    u32 limit = word(rt, record + 0x28u);
    if ((flags & 0x10u) != 0u) {
        base = 0u;
        limit = ceiling;
    }
    if ((flags & 0x20u) != 0u) {
        base = 0xFFFFFFFFu;
        limit = 0xFFFFFFFFu;
    }
    const s32 ceiling_high = static_cast<s32>(ceiling) >> 31;
    const s32 value_high = static_cast<s32>(value_hi);
    const auto capped = [&]() -> u32 {
        if (value_high > ceiling_high) return ceiling;
        if (value_high < ceiling_high) return value_lo;
        return ceiling < value_lo ? ceiling : value_lo;
    };
    if (static_cast<s32>(~(limit | base)) >= 0) {
        give(ctx, capped());
        return;
    }
    if (!(static_cast<s32>(base) < static_cast<s32>(limit))) {
        give(ctx, capped());
        return;
    }
    const s32 limit_high = static_cast<s32>(limit) >> 31;
    const u32 length = limit - base;
    if (value_high < limit_high || (value_high == limit_high && value_lo < limit)) {
        give(ctx, value_lo);
        return;
    }
    const s32 steps = s8_at(rt, record + 0xAu);
    const auto rebased = [&]() -> u32 {
        const u32 difference_lo = value_lo - base;
        const u32 borrow = value_lo < base ? 1u : 0u;
        const u32 difference_hi = value_hi - static_cast<u32>(static_cast<s32>(base) >> 31) - borrow;
        const u32 rem = call(rt, ctx, 0x08B6FBA4u,
                             {difference_lo, difference_hi, length, static_cast<u32>(static_cast<s32>(length) >> 31),
                              0u, callee_t1, callee_t2, callee_t3});
        return base + rem;
    };
    const auto unrolled = [&](s32 count) -> u32 {
        const s64 product = static_cast<s64>(static_cast<s32>(length)) * count;
        return limit + (value_lo - static_cast<u32>(product));
    };
    if (steps == 0) {
        give(ctx, rebased());
        return;
    }
    if (steps < 0) {
        give(ctx, unrolled(steps + 1));
        return;
    }
    const s64 product = static_cast<s64>(static_cast<s32>(length)) * steps;
    const u32 sum_lo = limit + static_cast<u32>(product);
    const u32 carry = sum_lo < static_cast<u32>(product) ? 1u : 0u;
    const u32 sum_hi = static_cast<u32>(limit_high) + static_cast<u32>(static_cast<u64>(product) >> 32u) + carry;
    if (value_high < static_cast<s32>(sum_hi) || (value_high == static_cast<s32>(sum_hi) && value_lo < sum_lo)) {
        give(ctx, rebased());
        return;
    }
    give(ctx, unrolled(steps + 1));
}

// Finds the entry 0x08ADBE98(self = a0, name = a1, 0) gives and applies 0x08ADCF48 to it with a2, a3, t0; -1 when absent.
void func_08ADD0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    const u32 callee_t1 = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADBE98u, {self, name, 0u, second, third, callee_t1, callee_t2, callee_t3});
    u32 result = 0xFFFFFFFFu;
    if (found != 0u)
        result = call(rt, ctx, 0x08ADCF48u,
                      {found, given_high(ctx), first, second, third, callee_t1, callee_t2, callee_t3});
    give(ctx, result);
}

// a0..a3 and t0/t1: finds 0x08ADBE98(a0, a1, 0, a3); without one answers the pair at 0x08CB65D0. With one, optionally maps
// a2:a3 through 0x08ADCF48 (when t0), widens it with 0x08B6EE80, converts the object's word +0xC with 0x08B71CE0 and
// combines the pairs with 0x08B71720, answering that pair.
void func_08ADD1EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 transform = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08ADBE98u, {object, name, 0u, value_hi, transform, flags, callee_t2, callee_t3});
    if (found == 0u) {
        give_pair(ctx, word(rt, 0x08CB65D0u), word(rt, 0x08CB65D4u));
        return;
    }
    const u32 field = word(rt, found + 0xCu);
    u32 lo = value_lo;
    u32 hi = value_hi;
    if (transform != 0u) {
        const u32 mapped = call(rt, ctx, 0x08ADCF48u, {found, name, value_lo, value_hi, flags, transform, callee_t2, callee_t3});
        lo = mapped;
        hi = static_cast<u32>(static_cast<s32>(mapped) >> 31);
    }
    const u64 widened = call_wide(rt, ctx, 0x08B6EE80u, {lo, hi, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    const u64 converted = call_wide(rt, ctx, 0x08B71CE0u, {field, 0u, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    call_wide(rt, ctx, 0x08B71720u,
              {static_cast<u32>(widened), static_cast<u32>(widened >> 32), static_cast<u32>(converted), static_cast<u32>(converted >> 32),
               0u, 0u, callee_t2, callee_t3});
}

} // namespace st_08AD9E74
} // namespace gt::game

GT_DECOMP(0x08AD9E74u, gt::game::st_08AD9E74::func_08AD9E74, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAA34u, gt::game::st_08AD9E74::func_08ADAA34, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAB7Cu, gt::game::st_08AD9E74::func_08ADAB7C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAFACu, gt::game::st_08AD9E74::func_08ADAFAC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB0D8u, gt::game::st_08AD9E74::func_08ADB0D8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC094u, gt::game::st_08AD9E74::func_08ADC094, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC27Cu, gt::game::st_08AD9E74::func_08ADC27C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC4E0u, gt::game::st_08AD9E74::func_08ADC4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC764u, gt::game::st_08AD9E74::func_08ADC764, gt::ReturnKind::Word);
GT_DECOMP(0x08ADCF48u, gt::game::st_08AD9E74::func_08ADCF48, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD0ACu, gt::game::st_08AD9E74::func_08ADD0AC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD1ECu, gt::game::st_08AD9E74::func_08ADD1EC, gt::ReturnKind::DoubleWord);
