// Structured rewrites of functions from 08AF802C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF802C {

using namespace gt::game::structured;

// Width of a record: when the signed halfword at +0x2E is not positive, rebuilds it as 0x30 + 4 * (halfwords +0x1E and +0x20)
// + 4 * the largest (width + height) of the entries at +0x58 (8 bytes each, +0x1E of them). Returns the halfword, sign extended.
void func_08AF802C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const s32 stored = s16_at(rt, record + 0x2Eu);
    if (stored > 0) {
        give(ctx, static_cast<u32>(stored));
        return;
    }
    const u32 count = u16_at(rt, record + 0x1Eu);
    const u32 base = (u16_at(rt, record + 0x20u) + count) * 4u + 0x30u;
    s32 largest = 0;
    if (count != 0u) {
        const u32 entries = word(rt, record + 0x58u);
        for (u32 index = 0u; index < count; ++index) {
            const u32 entry = entries + index * 8u;
            const s32 sum = signed_of(u16_at(rt, entry + 6u) + u16_at(rt, entry + 4u));
            if (sum > largest) largest = sum;
        }
    }
    const u32 width = static_cast<u32>(largest) * 4u + base;
    put16(rt, record + 0x2Eu, width);
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s16>(width))));
}

// For an index within the bounds at 0x08D4725C/0x08D47260, takes the object's 48-byte entry (+0x38) and tail calls
// 0x08AF84B0(entry, 0, object +0x94), except that mode 1 with bit 9 of the entry set returns 1 and mode 2 without it returns 2.
void func_08AF8500(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 mode = argument(ctx, 4);
    const u32 bounds = 0x08D4725Cu;
    if (index < s32_at(rt, bounds)) {
        give(ctx, 0x08D40000u);
        return;
    }
    if (s32_at(rt, bounds + 4u) < index) {
        give(ctx, 1u);
        return;
    }
    const u32 entry = word(rt, object + 0x38u) + static_cast<u32>(index) * 48u;
    if (mode == 0u) {
        give(ctx, entry);
    } else {
        const u32 flag = bit_field(word(rt, entry), 9u, 1u);
        if (mode == 1u) {
            give(ctx, 1u);
            if (flag != 0u) return;
        } else {
            give(ctx, 2u);
            if (mode == 2u && flag == 0u) return;
        }
    }
    tail_call(ctx, 0x08AF84B0u, {entry, 0u, word(rt, object + 0x94u), 0u});
}

// When the byte at object +7 is not 0, tail calls 0x08AFCC0C(second, object +0x28, that byte, object byte +6 if bit 7 of the
// first word is set (else -1), bit 8 of the first word). Otherwise returns 0.
void func_08AF8624(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 count = u8_at(rt, object + 7u);
    if (count == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 flags = word(rt, object) & 0xFFFu;
    const u32 field_28 = word(rt, object + 0x28u);
    u32 extra = 0xFFFFFFFFu;
    if ((flags & 0x80u) != 0u) extra = u8_at(rt, object + 6u);
    give_pair(ctx, flags & 0x80u, object);
    tail_call(ctx, 0x08AFCC0Cu, {second, field_28, count, extra, bit_field(flags, 8u, 1u)});
}

// Visibility-like test of an object: 0 if byte +7 is set and 0x08B543B4 refuses it, or if the sub-object at +0x2C has a range
// scale (+0x18) and distance * scale to the point of 0x08B5A6F0 is below the projection on its direction (+0xC). Else 1.
void func_08AF8750(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = u8_at(rt, object + 7u);
    if (flag != 0u && call(rt, ctx, 0x08B543B4u, {flag, word(rt, object + 0x28u)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 sub = word(rt, object + 0x2Cu);
    if (sub == 0u || float_at(rt, sub + 0x18u) == 0.0f) {
        give(ctx, 1u);
        return;
    }
    const u32 offset = frame.at(0u);
    call(rt, ctx, 0x08B5A6F0u, {offset, 0x08C92A5Cu});
    const float dx = float_at(rt, offset) - float_at(rt, sub);
    put_float(rt, offset, dx);
    const float dy = float_at(rt, offset + 4u) - float_at(rt, sub + 4u);
    put_float(rt, offset + 4u, dy);
    const float dz = float_at(rt, offset + 8u) - float_at(rt, sub + 8u);
    put_float(rt, offset + 8u, dz);
    const float length_squared = psp_mul(dx, dx) + psp_mul(dy, dy) + psp_mul(dz, dz);
    const float along = psp_mul(dx, float_at(rt, sub + 0xCu)) + psp_mul(dy, float_at(rt, sub + 0x10u)) +
                        psp_mul(dz, float_at(rt, sub + 0x14u));
    const float reach = psp_mul(std::sqrt(length_squared), float_at(rt, sub + 0x18u));
    give(ctx, reach < along ? 0u : 1u);
}

// Releases what a record holds: the object at +0x2C -> +0x30, and with flag 0x20 the ones at +0x10 and +0x1C; then clears
// flag 0x20 in the flags word of the record, which it returns.
void func_08AF8A50(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B537BCu, {word(rt, word(rt, record + 0x2Cu) + 0x30u)});
    u32 flags = word(rt, record);
    if ((flags & 0x20u) != 0u) {
        call(rt, ctx, 0x08B5281Cu, {word(rt, record + 0x10u)});
        call(rt, ctx, 0x08B5281Cu, {word(rt, record + 0x1Cu)});
        flags = word(rt, record);
    }
    const u32 cleared = with_bit_field(flags, flags & 0xFDFu, 0u, 12u);
    put(rt, record, cleared);
    give(ctx, cleared);
}

// Unloads an object if 0x08AF7FEC agrees: releases the members at +0x48 and +0x4C, the records at +0x38 (0x30 bytes) and the
// table at +0xA8 (0x20 bytes), both counted by the halfword +0x14, then clears the top bit of the halfword +0xE.
void func_08AF8AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08AF7FECu, {object}) == 0u) return;
    const u32 first = word(rt, object + 0x48u);
    if (first != 0u) call(rt, ctx, 0x08AF75A0u, {first});
    const u32 second = word(rt, object + 0x4Cu);
    if (second != 0u) call(rt, ctx, 0x08AFCA04u, {second});
    if (word(rt, object + 0x38u) != 0u) {
        for (s32 index = 0; index < signed_of(u16_at(rt, object + 0x14u)); ++index) {
            call(rt, ctx, 0x08AF8A50u, {word(rt, object + 0x38u) + static_cast<u32>(index) * 0x30u});
        }
    }
    if (word(rt, object + 0xA8u) != 0u) {
        for (s32 index = 0; index < signed_of(u16_at(rt, object + 0x14u)); ++index) {
            call(rt, ctx, 0x08B537BCu, {word(rt, object + 0xA8u) + static_cast<u32>(index) * 0x20u});
        }
    }
    const u32 state = u16_at(rt, object + 0xEu) & 0x7FFFu;
    put16(rt, object + 0xEu, state);
    give(ctx, state);
}

// When +0x34 of the object is set, gets a [begin, end) range of 8-byte entries from 0x08AF9DF0(object, a3, a2, a3) and calls
// 0x08AFA208(object, a1, low byte of a2, entry +4, t0) on each.
void func_08AFA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 selector = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, object + 0x34u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u64 range = call_wide(rt, ctx, 0x08AF9DF0u, {object, key, selector, key});
    const u32 end = static_cast<u32>(range >> 32);
    for (u32 entry = static_cast<u32>(range); entry != end; entry += 8u) {
        call(rt, ctx, 0x08AFA208u, {object, target, selector & 0xFFu, word(rt, entry + 4u), extra});
    }
}

// Stores four values in the object: t0 at +0x1C and a1..a3 at +0x10..+0x18.
void func_08AFA3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x1Cu, argument(ctx, 4));
    put(rt, object + 0x10u, argument(ctx, 1));
    put(rt, object + 0x14u, argument(ctx, 2));
    put(rt, object + 0x18u, argument(ctx, 3));
}

// Stores the four values with 0x08AFA3F0, then passes them on to 0x08B5293C for the member at +0x2C.
void func_08AFA410(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AFA3F0u, {object, first, second, third, fourth});
    }
    tail_call(ctx, 0x08B5293Cu, {object + 0x2Cu, first, second, third, fourth});
}

// Stores the four values with 0x08AFA3F0, then passes them on to 0x08B52CE4 for the member at +0x2C.
void func_08AFA60C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AFA3F0u, {object, first, second, third, fourth});
    }
    tail_call(ctx, 0x08B52CE4u, {object + 0x2Cu, first, second, third, fourth});
}

// Clears the words +4 and +8 of the object and tail calls its virtual function +0x34 with four zeros.
void func_08AFAC58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    tail_call(ctx, word(rt, table + 0x34u), {object, 0u, 0u, 0u, 0u});
}

// Opens an object: virtual +0x14 with all six arguments, +0xC = a3, then 0x08B52870 on the member at +0x2C. On success stores
// a1 and a2 at +4 and +8 and calls virtual +0x34 with (object, 0, 0, a1, a2). Returns 1 on success, else 0.
void func_08AFACCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 fifth = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    call_virtual(rt, ctx, object, 0x14u, {object, first, second, third, fourth, fifth});
    put(rt, object + 0xCu, third);
    const bool opened = call(rt, ctx, 0x08B52870u, {object + 0x2Cu, first, second, third, fourth, fifth}) != 0u;
    if (opened) {
        put(rt, object + 4u, first);
        put(rt, object + 8u, second);
        call_virtual(rt, ctx, object, 0x34u, {object, 0u, 0u, first, second});
    }
    give(ctx, opened ? 1u : 0u);
}

} // namespace st_08AF802C
} // namespace gt::game

GT_DECOMP(0x08AF802Cu, gt::game::st_08AF802C::func_08AF802C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF8500u, gt::game::st_08AF802C::func_08AF8500, gt::ReturnKind::Word);
GT_DECOMP(0x08AF8624u, gt::game::st_08AF802C::func_08AF8624, gt::ReturnKind::Word);
GT_DECOMP(0x08AF8750u, gt::game::st_08AF802C::func_08AF8750, gt::ReturnKind::Word);
GT_DECOMP(0x08AF8A50u, gt::game::st_08AF802C::func_08AF8A50, gt::ReturnKind::Word);
GT_DECOMP(0x08AF8AB0u, gt::game::st_08AF802C::func_08AF8AB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA2BCu, gt::game::st_08AF802C::func_08AFA2BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA3F0u, gt::game::st_08AF802C::func_08AFA3F0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA410u, gt::game::st_08AF802C::func_08AFA410, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA60Cu, gt::game::st_08AF802C::func_08AFA60C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFAC58u, gt::game::st_08AF802C::func_08AFAC58, gt::ReturnKind::Word);
GT_DECOMP(0x08AFACCCu, gt::game::st_08AF802C::func_08AFACCC, gt::ReturnKind::Word);
