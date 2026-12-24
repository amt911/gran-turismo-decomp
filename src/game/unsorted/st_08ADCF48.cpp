// Structured rewrites of functions from 08ADCF48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADCF48 {

using namespace gt::game::structured;

// Maps the 64-bit value (a2:a3) into the range of the record (a0) built from its words +0x20/+0x24/+0x28 (flags t0: 0x10 is
// 0..ceiling, 0x20 the full range): clamps to the ceiling, or wraps by the signed byte at +0xA via 0x08B6FBA4 or by steps.
void func_08ADCF48(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 record = argument(ctx, 0);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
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
    const s32 ceiling_high = signed_of(ceiling) >> 31;
    const s32 value_high = signed_of(value_hi);
    const auto capped = [&]() -> u32 {
        if (value_high > ceiling_high) return ceiling;
        if (value_high < ceiling_high) return value_lo;
        return ceiling < value_lo ? ceiling : value_lo;
    };
    if (signed_of(~(limit | base)) >= 0 || !(signed_of(base) < signed_of(limit))) {
        give(ctx, capped());
        return;
    }
    const s32 limit_high = signed_of(limit) >> 31;
    const u32 length = limit - base;
    if (value_high < limit_high || (value_high == limit_high && value_lo < limit)) {
        give(ctx, value_lo);
        return;
    }
    const s32 steps = s8_at(rt, record + 0xAu);
    const auto rebased = [&]() -> u32 {
        const u32 difference_lo = value_lo - base;
        const u32 borrow = value_lo < base ? 1u : 0u;
        const u32 difference_hi = value_hi - static_cast<u32>(signed_of(base) >> 31) - borrow;
        // t0-t3 still hold the step count, the limit and the value here.
        const u32 rem = call(rt, ctx, 0x08B6FBA4u,
                             {difference_lo, difference_hi, length, static_cast<u32>(signed_of(length) >> 31),
                              static_cast<u32>(steps), limit, value_lo, value_hi});
        return base + rem;
    };
    const auto unrolled = [&](s32 count) -> u32 {
        const s64 product = static_cast<s64>(signed_of(length)) * count;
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
    const s64 product = static_cast<s64>(signed_of(length)) * steps;
    const u32 sum_lo = limit + static_cast<u32>(product);
    const u32 carry = sum_lo < static_cast<u32>(product) ? 1u : 0u;
    const u32 sum_hi = static_cast<u32>(limit_high) + static_cast<u32>(static_cast<u64>(product) >> 32u) + carry;
    if (value_high < signed_of(sum_hi) || (value_high == signed_of(sum_hi) && value_lo < sum_lo)) {
        give(ctx, rebased());
        return;
    }
    give(ctx, unrolled(steps + 1));
}

// Steps the listed active entries by dt (f12): runs their table's +0xC callback, counts ticks and time, and advances the
// state byte +0xE9 or releases the entry through 0x08ADE0E4.
void func_08ADE8C4(Runtime &rt, AllegrexContext &ctx) {
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    // The prologue's saves stay visible to the calls once the list below lowers sp.
    const Saved saved(rt, ctx, frame, {{30u, 0x20u}, {31u, 0x24u}, {17u, 0x14u}, {16u, 0x10u}, {19u, 0x1Cu}, {18u, 0x18u}});
    put_float(rt, frame.at(0x30u), float_argument(ctx, 8));  // the caller's f20
    call(rt, ctx, 0x08AEB808u);
    constexpr u32 table = 0x08D40674u;
    GuestFrame list(ctx, (word(rt, table + 0x28u) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {entries}));
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        if ((s8_at(rt, entry + 0x8Fu) & 1) == 0) {
            give(ctx, 0u);
            continue;
        }
        const u32 callback = word(rt, word(rt, entry + 0x90u) + 0xCu);
        if (callback != 0u) call_pointer(rt, ctx, callback, {entry}, {dt});
        const u32 flags = word(rt, entry + 0xCu);
        if ((flags & 0x100u) != 0u) {
            const u32 ticks = word(rt, entry + 0xECu);
            put(rt, entry + 0xF0u, 0u);
            put(rt, entry + 0xECu, ticks + 1u);
        }
        const s32 kind = s16_at(rt, entry + 0xEAu);
        if (kind >= 0) {
            const u32 kinds = word(rt, table + 0x24u);
            const s32 ticks = s32_at(rt, entry + 0xECu);
            const s32 limit = s32_at(rt, kinds + static_cast<u32>(kind) * 0x100u + 0xECu);
            if (ticks < limit) put_float(rt, entry + 0xF0u, float_at(rt, entry + 0xF0u) + dt);
        }
        if ((flags & 0x10u) != 0u && (u8_at(rt, entry + 0x11u) & 1u) == 0u) {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u});
            continue;
        }
        const u32 stage = u8_at(rt, entry + 0xE9u);
        const s32 signed_stage = static_cast<s8>(stage);
        if (signed_stage <= 0 || !(float_at(rt, entry + 0x34u) <= float_at(rt, entry + 0x30u))) {
            give(ctx, static_cast<u32>(signed_stage));
            put(rt, entry + 0xFCu, 0u);
        } else if (signed_stage < 2) {
            give(ctx, stage + 1u);
            put8(rt, entry + 0xE9u, stage + 1u);
            put(rt, entry + 0xFCu, 0u);
        } else {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u});
            continue;
        }
        put16(rt, entry + 0x70u, 0u);
        put8(rt, entry + 0x8Eu, 0u);
    }
}

// Lists the entries matching a0 through 0x08ADE3A8 into a stack array and passes it to 0x08ADFD8C with a1.
void func_08ADFEA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    // The prologue's saves stay visible to the calls once the list below lowers sp.
    const Saved saved(rt, ctx, frame, {{30u, 0x18u}, {31u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE3A8u, {entries, key, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADFD8Cu, {entries, count, value});
}

// Handles input action a1 on the object a0: queries the object's +0x34 handler twice and dispatches the first answer,
// writing one of the object's bit fields or calling 0x08AE85E8 / 0x08AE3678 / 0x08AE3708.
// Returns 1, or 0 when 0x08AE3708 reports no change.
void func_08AE5878(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 handler = word(rt, object + 0x34u);
    const u32 first = call_pointer(rt, ctx, handler, {object});
    const u32 second = call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
    if (signed_of(first) >= s8_at(rt, object + 0x88u) && !(s8_at(rt, object + 0x89u) < signed_of(first))) {
        const u32 holder = word(rt, object + 0x10u);
        const u32 node = word(rt, holder + 0x10u);
        const u32 packed = ((index | 0xB0u) << 16) | (first << 8) | second;
        call(rt, ctx, 0x08AE0CD8u, {word(rt, node + 0x8u), packed, node});
    }
    if (!(first < 0x80u)) {
        give(ctx, 1u);
        return;
    }
    const u32 id = static_cast<u32>(s16_at(rt, object + 0x1Au));
    const u32 input = object + index + 0x5Cu;
    const u32 bit = 1u << (index & 31u);
    bool changed = true;
    switch (first) {
    case 0:
    case 7:
    case 10:
    case 11: {
        const u32 extra = first == 0 ? 0u : first == 7 ? 2u : first == 10 ? 4u : 3u;
        put(rt, frame.at(0u), 0xDu);
        put(rt, frame.at(0x4u), index);
        put(rt, frame.at(0x8u), extra);
        put(rt, frame.at(0xCu), second);
        call(rt, ctx, 0x08AE85E8u, {id, frame.at(0u)});
        break;
    }
    case 6:
        put8(rt, input, second);
        break;
    case 64: {
        const u32 flags = u16_at(rt, object + 0x58u);
        if (signed_of(second) < 0x40) {
            if (bit_field(flags, index & 31u, 1u) != 0u) {
                put(rt, frame.at(0u), 7u);
                put(rt, frame.at(0x4u), index);
                put(rt, frame.at(0x8u), 0u);
                call(rt, ctx, 0x08AE85E8u, {id, frame.at(0u)});
            }
            put16(rt, object + 0x58u, u16_at(rt, object + 0x58u) & ~bit);
        } else {
            put16(rt, object + 0x58u, flags | bit);
        }
        break;
    }
    case 96:
        put8(rt, input, u8_at(rt, input) + 1u);
        break;
    case 97:
        put8(rt, input, u8_at(rt, input) - 1u);
        break;
    case 99:
        if (second == 0x16u) {
            const u32 holder = word(rt, object + 0x10u);
            const u32 node = word(rt, holder + 0x10u);
            call(rt, ctx, 0x08AE0CD8u, {word(rt, node + 0x8u), u8_at(rt, input)});
        } else if (signed_of(second) < 0x17) {
            if (second == 0x14u) call(rt, ctx, 0x08AE3678u, {object, u8_at(rt, input)});
        } else if (second == 0x1Eu) {
            changed = call(rt, ctx, 0x08AE3708u, {object}) != 0u;
        }
        break;
    case 120:
    case 121:
    case 123: {
        const u32 code = first == 120 ? 0xAu : first == 121 ? 0xEu : 7u;
        put(rt, frame.at(0u), code);
        put(rt, frame.at(0x4u), index);
        if (first == 123) put(rt, frame.at(0x8u), 0u);  // the other two leave the word as it is
        call(rt, ctx, 0x08AE85E8u, {id, frame.at(0u)});
        break;
    }
    case 126:
        put16(rt, object + 0x56u, u16_at(rt, object + 0x56u) | bit);
        break;
    case 127:
        put16(rt, object + 0x56u, u16_at(rt, object + 0x56u) & ~bit);
        break;
    default:
        break;
    }
    give(ctx, changed ? 1u : 0u);
}

} // namespace st_08ADCF48
} // namespace gt::game

GT_DECOMP(0x08ADCF48u, gt::game::st_08ADCF48::func_08ADCF48, gt::ReturnKind::Word);
GT_DECOMP(0x08ADE8C4u, gt::game::st_08ADCF48::func_08ADE8C4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFEA0u, gt::game::st_08ADCF48::func_08ADFEA0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5878u, gt::game::st_08ADCF48::func_08AE5878, gt::ReturnKind::Word);
