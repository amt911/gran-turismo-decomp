// Structured rewrites of functions from 08AF802C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Width of a record: when the signed halfword at +0x2E is not positive, rebuilds it as 0x30 + 4 * (halfwords +0x1E and +0x20)
// + 4 * the largest (width + height) of the entries at +0x58 (8 bytes each, +0x1E of them). Returns the halfword, sign extended.
GT_FUNCTION(0x08AF802Cu, func_08AF802C, Word, (Game &game, u32 record)) {
    const s32 stored = s16_at(game, record + 0x2Eu);
    if (stored > 0) {
        return static_cast<u32>(stored);
    }
    const u32 count = u16_at(game, record + 0x1Eu);
    const u32 base = (u16_at(game, record + 0x20u) + count) * 4u + 0x30u;
    s32 largest = 0;
    if (count != 0u) {
        const u32 entries = word(game, record + 0x58u);
        for (u32 index = 0u; index < count; ++index) {
            const u32 entry = entries + index * 8u;
            const s32 sum = signed_of(u16_at(game, entry + 6u) + u16_at(game, entry + 4u));
            if (sum > largest) largest = sum;
        }
    }
    const u32 width = static_cast<u32>(largest) * 4u + base;
    put16(game, record + 0x2Eu, width);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(width)));
}

// For an index within the bounds at 0x08D4725C/0x08D47260, takes the object's 48-byte entry (+0x38) and tail calls
// 0x08AF84B0(entry, 0, object +0x94), except that mode 1 with bit 9 of the entry set returns 1 and mode 2 without it returns 2.
GT_FUNCTION(0x08AF8500u, func_08AF8500, Void, (Game &game, u32 object, s32 index, u32, u32, u32 mode, float f0)) {
    const u32 bounds = 0x08D4725Cu;
    if (index < s32_at(game, bounds)) {
        return;
    }
    if (s32_at(game, bounds + 4u) < index) {
        return;
    }
    const u32 entry = word(game, object + 0x38u) + static_cast<u32>(index) * 48u;
    if (mode == 0u) {
    } else {
        const u32 flag = bit_field(word(game, entry), 9u, 1u);
        if (mode == 1u) {
            if (flag != 0u) return;
        } else {
            if (mode == 2u && flag == 0u) return;
        }
    }
    func_08AF84B0(game, entry, 0u, word(game, object + 0x94u), 0u, f0);
}

// When the byte at object +7 is not 0, tail calls 0x08AFCC0C(second, object +0x28, that byte, object byte +6 if bit 7 of the
// first word is set (else -1), bit 8 of the first word). Otherwise returns 0.
GT_FUNCTION(0x08AF8624u, func_08AF8624, Void, (Game &game, u32 object, u32 second)) {
    const u32 count = u8_at(game, object + 7u);
    if (count == 0u) {
        return;
    }
    const u32 flags = word(game, object) & 0xFFFu;
    u32 extra = 0xFFFFFFFFu;
    if ((flags & 0x80u) != 0u) extra = u8_at(game, object + 6u);
    func_08AFCC0C(game);
}

// Visibility-like test of an object: 0 if byte +7 is set and 0x08B543B4 refuses it, or if the sub-object at +0x2C has a range
// scale (+0x18) and distance * scale to the point of 0x08B5A6F0 is below the projection on its direction (+0xC). Else 1.
GT_FUNCTION(0x08AF8750u, func_08AF8750, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 flag = u8_at(game, object + 7u);
    if (flag != 0u && func_08B543B4(game, flag, word(game, object + 0x28u)) == 0u) {
        return 0u;
    }
    const u32 sub = word(game, object + 0x2Cu);
    if (sub == 0u || float_at(game, sub + 0x18u) == 0.0f) {
        return 1u;
    }
    const u32 offset = frame.at(0u);
    func_08B5A6F0(game, offset, 0x08C92A5Cu);
    const float dx = float_at(game, offset) - float_at(game, sub);
    put_float(game, offset, dx);
    const float dy = float_at(game, offset + 4u) - float_at(game, sub + 4u);
    put_float(game, offset + 4u, dy);
    const float dz = float_at(game, offset + 8u) - float_at(game, sub + 8u);
    put_float(game, offset + 8u, dz);
    const float length_squared = psp_mul(dx, dx) + psp_mul(dy, dy) + psp_mul(dz, dz);
    const float along = psp_mul(dx, float_at(game, sub + 0xCu)) + psp_mul(dy, float_at(game, sub + 0x10u)) +
                        psp_mul(dz, float_at(game, sub + 0x14u));
    const float reach = psp_mul(std::sqrt(length_squared), float_at(game, sub + 0x18u));
    return reach < along ? 0u : 1u;
}

// Releases what a record holds: the object at +0x2C -> +0x30, and with flag 0x20 the ones at +0x10 and +0x1C; then clears
// flag 0x20 in the flags word of the record, which it returns.
GT_FUNCTION(0x08AF8A50u, func_08AF8A50, Void, (Game &game, u32 record)) {
    Frame frame(game, 0x10u);
    func_08B537BC(game);
    u32 flags = word(game, record);
    if ((flags & 0x20u) != 0u) {
        func_08B5281C(game, word(game, record + 0x10u));
        func_08B5281C(game, word(game, record + 0x1Cu));
        flags = word(game, record);
    }
    const u32 cleared = with_bit_field(flags, flags & 0xFDFu, 0u, 12u);
    put(game, record, cleared);
}

// Unloads an object if 0x08AF7FEC agrees: releases the members at +0x48 and +0x4C, the records at +0x38 (0x30 bytes) and the
// table at +0xA8 (0x20 bytes), both counted by the halfword +0x14, then clears the top bit of the halfword +0xE.
GT_FUNCTION(0x08AF8AB0u, func_08AF8AB0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (func_08AF7FEC(game, object) == 0u) return;
    const u32 first = word(game, object + 0x48u);
    if (first != 0u) func_08AF75A0(game, first);
    const u32 second = word(game, object + 0x4Cu);
    if (second != 0u) func_08AFCA04(game, second);
    if (word(game, object + 0x38u) != 0u) {
        for (s32 index = 0; index < signed_of(u16_at(game, object + 0x14u)); ++index) {
            func_08AF8A50(game, word(game, object + 0x38u) + static_cast<u32>(index) * 0x30u);
        }
    }
    if (word(game, object + 0xA8u) != 0u) {
        for (s32 index = 0; index < signed_of(u16_at(game, object + 0x14u)); ++index) {
            func_08B537BC(game);
        }
    }
    const u32 state = u16_at(game, object + 0xEu) & 0x7FFFu;
    put16(game, object + 0xEu, state);
}

// Stores four values in the object: t0 at +0x1C and a1..a3 at +0x10..+0x18.
GT_FUNCTION(0x08AFA3F0u, func_08AFA3F0, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    put(game, object + 0x1Cu, a4);
    put(game, object + 0x10u, a1);
    put(game, object + 0x14u, a2);
    put(game, object + 0x18u, a3);
}

// Stores the four values with 0x08AFA3F0, then passes them on to 0x08B5293C for the member at +0x2C.
GT_FUNCTION(0x08AFA410u, func_08AFA410, Void, (Game &game, u32 object, u32 first, u32 second, u32 third, u32 fourth)) {
    {
        Frame frame(game, 0x20u);
        func_08AFA3F0(game, object, first, second, third, fourth);
    }
    func_08B5293C(game, object + 0x2Cu, first, second, third, fourth);
}

// Stores the four values with 0x08AFA3F0, then passes them on to 0x08B52CE4 for the member at +0x2C.
GT_FUNCTION(0x08AFA60Cu, func_08AFA60C, Void, (Game &game, u32 object, u32 first, u32 second, u32 third, u32 fourth)) {
    {
        Frame frame(game, 0x20u);
        func_08AFA3F0(game, object, first, second, third, fourth);
    }
    func_08B52CE4(game, object + 0x2Cu, first, second, third, fourth);
}

// Clears the words +4 and +8 of the object and tail calls its virtual function +0x34 with four zeros.
GT_FUNCTION(0x08AFAC58u, func_08AFAC58, Word, (Game &game, u32 object)) {
    const u32 table = word(game, object);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    return call_address(game, word(game, table + 0x34u), {object, 0u, 0u, 0u, 0u}).v0;
}

// Opens an object: virtual +0x14 with all six arguments, +0xC = a3, then 0x08B52870 on the member at +0x2C. On success stores
// a1 and a2 at +4 and +8 and calls virtual +0x34 with (object, 0, 0, a1, a2). Returns 1 on success, else 0.
GT_FUNCTION(0x08AFACCCu, func_08AFACCC, Word, (Game &game, u32 object, u32 first, u32 second, u32 third, u32 fourth, u32 fifth)) {
    Frame frame(game, 0x20u);
    call_virtual(game, object, 0x14u, {object, first, second, third, fourth, fifth});
    put(game, object + 0xCu, third);
    const bool opened = func_08B52870(game, object + 0x2Cu, first, second, third) != 0u;
    if (opened) {
        put(game, object + 4u, first);
        put(game, object + 8u, second);
        call_virtual(game, object, 0x34u, {object, 0u, 0u, first, second});
    }
    return opened ? 1u : 0u;
}

} // namespace gt::game
