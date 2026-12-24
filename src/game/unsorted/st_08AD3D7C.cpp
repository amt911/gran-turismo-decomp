// Structured rewrites of functions from 08AD3D7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD3D7C {

using namespace gt::game::structured;

// a0 = object: stores object at object+4 and returns the old word +4 when the delta (object - old) is 0. Otherwise moves
// the words +0x14 and +0x1C by delta when nonzero, calls 0x08AD3CFC(word +0x14 + 0x30*i, delta) for the count at +0x10,
// and for each pointer in the array at +0x1C (count at +0x18) moves it by delta when nonzero and calls 0x08AD3CDC.
void func_08AD3D7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 old = word(rt, object + 0x4u);
    const u32 delta = object - old;
    if (delta == 0u) {
        give(ctx, old);
        return;
    }
    put(rt, object + 0x4u, object);
    const u32 list = word(rt, object + 0x14u);
    if (list != 0u) put(rt, object + 0x14u, list + delta);
    const u32 count = word(rt, object + 0x10u);
    if (count != 0u) {
        for (u32 index = 0u; index < count; ++index) {
            call(rt, ctx, 0x08AD3CFCu, {word(rt, object + 0x14u) + index * 0x30u, delta});
        }
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    const u32 entries = word(rt, object + 0x18u);
    if (entries == 0u) {
        give(ctx, entries);
        return;
    }
    u32 index = 0u;
    u32 remaining = entries;
    do {
        const u32 slot = word(rt, object + 0x1Cu) + index * 4u;
        const u32 pointer = word(rt, slot);
        if (pointer != 0u) put(rt, slot, pointer + delta);
        call(rt, ctx, 0x08AD3CDCu, {word(rt, slot), delta});
        ++index;
        remaining = word(rt, object + 0x18u);
    } while (index < remaining);
    give(ctx, remaining - index);
}

// Writes a float at +8 of entry a1 (self a0 + 4 + 16 * a1): the unsigned +8 word of its record (picked by the entry's s8
// at +5) times 1/4096, and, when the byte at self+0x44 is zero, also times a2 (integer) divided by the record's s16 at +0.
void func_08AD7E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entry = self + 0x4u + argument(ctx, 1) * 16u;
    const u32 record = word(rt, self + 0x24u) + static_cast<u32>(s8_at(rt, entry + 5u)) * 16u;
    const u32 raw = word(rt, record + 8u);
    const float numerator = static_cast<float>(signed_of(argument(ctx, 2)));
    float value;
    if (signed_of(raw) < 0) {
        const float halved = static_cast<float>(signed_of((raw >> 1) | (raw & 1u)));
        value = halved + halved;
    } else {
        value = static_cast<float>(signed_of(raw));
    }
    const s32 skip_ratio = s8_at(rt, self + 0x44u);
    give(ctx, static_cast<u32>(skip_ratio));
    const float unit = float_of(0x39800000u);
    const float scaled = value * unit;
    if (skip_ratio != 0) {
        give_float(ctx, scaled);
        put_float(rt, entry + 8u, scaled);
        return;
    }
    const float divisor = static_cast<float>(s16_at(rt, record));
    const float result = scaled * (numerator / divisor);
    give_float(ctx, result);
    put_float(rt, entry + 8u, result);
}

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
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 0x2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u,
             {word(rt, 0x08CDFB44u), 0x08C90B68u, 0x6Cu, 0x08C90B74u, index, complain, argument(ctx, 6), argument(ctx, 7)});
        give(ctx, 0u);
        return;
    }
    give(ctx, 0u);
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

// Looks up slot `index` in the pool table at 0x08D40674 (count at +0x28, base at +0x24, 0x100 bytes per slot): a valid
// index whose slot has bit 0 of +0xC set and bit 1 of +0x8B clear is returned. Otherwise reports through 0x08AD83B8 when
// `report` (a1) is set and the flag word at 0x08CDFB3C has bit 1, then returns 0.
void func_08ADDD88(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 index = argument(ctx, 0);
    const u32 report = argument(ctx, 1);
    if (signed_of(index) >= 0 && signed_of(word(rt, kPool + 0x28u) - 1u) >= signed_of(index)) {
        const u32 slot = word(rt, kPool + 0x24u) + index * 0x100u;
        if ((word(rt, slot + 0xCu) & 1u) != 0u && (u8_at(rt, slot + 0x8Bu) & 2u) == 0u) {
            give(ctx, slot);
            return;
        }
    }
    if (report != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x6Au, 0x08C90FF0u, index});
    }
    give(ctx, 0u);
}

// Reads the word table at 0x08D40674 + 0x234 + 4*`index` (a0) when the index is below 0x20; otherwise asserts through
// 0x08AD83B8 when the flag word at 0x08CDFB3C is odd and answers 0.
void func_08ADEACC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    if (index < 0x20u) {
        give(ctx, word(rt, 0x08D40674u + index * 4u + 0x234u));
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x2D4u, 0x08C9101Cu, index});
    }
    give(ctx, 0u);
}

} // namespace st_08AD3D7C
} // namespace gt::game

GT_DECOMP(0x08AD3D7Cu, gt::game::st_08AD3D7C::func_08AD3D7C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD7E28u, gt::game::st_08AD3D7C::func_08AD7E28, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9E74u, gt::game::st_08AD3D7C::func_08AD9E74, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD1ECu, gt::game::st_08AD3D7C::func_08ADD1EC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08ADDD88u, gt::game::st_08AD3D7C::func_08ADDD88, gt::ReturnKind::Word);
GT_DECOMP(0x08ADEACCu, gt::game::st_08AD3D7C::func_08ADEACC, gt::ReturnKind::Word);
