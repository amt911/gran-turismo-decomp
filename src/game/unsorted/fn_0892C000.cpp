// Functions from 0892C000 on, in address order.
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Releases the four pointers at +4, +8, +0xC, +0x10 and clears the byte at +0. v0 ends as the last loaded pointer (or the
// release's result when it was non-null), as the original leaves it.
GT_FUNCTION(0x0892C034u, func_0892C034, Void, (Game &game, u32 self)) {
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u}) {
        const u32 pointer = word(game, self + offset);
        if (pointer != 0u) {
            func_08B61FC0(game, pointer);
            put(game, self + offset, 0u);
        }
    }
    put8(game, self, 0u);
}

GT_FUNCTION(0x0892C0B8u, func_0892C0B8, Void, (Game &game, u32 a0)) {
    func_0892C034(game, a0);
}

GT_FUNCTION(0x0892C0C0u, func_0892C0C0, Void, (Game &game, u32 a0)) {
    func_0892C034(game, a0);
}

GT_FUNCTION(0x0892C778u, func_0892C778, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 4u) + a1 * 576u;
}

GT_FUNCTION(0x0892C790u, func_0892C790, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 8u) + a1 * 576u;
}

// Byte a1 of the array at +0xC.
GT_FUNCTION(0x0892C7A8u, func_0892C7A8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 element = word(game, a0 + 0xCu) + a1;
    return static_cast<u32>(s8_at(game, element));
}

// Signed byte at *(self+0x10) + index; returns it in v0 and the address in v1.
GT_FUNCTION(0x0892C7B8u, func_0892C7B8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 base = word(game, a0 + 0x10u);
    const u32 address = base + a1;
    return static_cast<u32>(s8_at(game, address));
}

// func_0892C7C8(first, second) -> the byte at +0x16 of the record func_08936584(func_089363FC(), a1, first, second, record)
// fills in the frame.
GT_FUNCTION(0x0892C7C8u, func_0892C7C8, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x30u);
    const u32 object = func_089363FC(game);
    func_08936584(game, object, second, first, second, frame.at(0u));
    return u8_at(game, frame.at(0x16u));
}

// func_0892C810(this, _, long long key): func_08937A60(this, the byte +0x16 of the record keyed by key in the
// table func_089363FC gives, func_08936584).
GT_FUNCTION(0x0892C810u, func_0892C810, Word, (Game &game, u32 self, u32 a1, u32 low, u32 high)) {
    Frame frame(game, 0x30u);
    const u32 table = func_089363FC(game);
    (void)func_08936584(game, table, a1, low, high, frame.at(0u));
    return func_08937A60(game, self, u8_at(game, frame.at(22u)));
}

// func_0892C8A4 with other constants:
GT_FUNCTION(0x0892C86Cu, func_0892C86C, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08CF2960u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x0892C880u, func_0892C880, Word, (Game &game, u32 a0)) {
    return func_08B20968(game, 0x08CF2960u, a0);
}

GT_FUNCTION(0x0892C890u, SpecDB_get_maker_size, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x60u);
    return 0x08C8AE9Cu;
}

// 0x0892C8A4 (a0): tail call func_08B20A54(0x08CF2958, a0, -1).
GT_FUNCTION(0x0892C8A4u, SpecDB_get_tuner_id, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08CF2958u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x0892C8C8u, SpecDB_get_tuner_size, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x72u);
    return 0x08C8AB0Cu;
}

GT_FUNCTION(0x0892C950u, func_0892C950, Word, (Game &game, u32 a0)) {
    return func_08B20A54(game, 0x08CF2950u, a0, 0xFFFFFFFFu);
}

GT_FUNCTION(0x0892C964u, func_0892C964, Word, (Game &game, u32 a0)) {
    return func_08B20968(game, 0x08CF2950u, a0);
}

// Static constructor: registers three static objects.
GT_FUNCTION(0x0892C974u, func_0892C974, Word, (Game &game, u32 initialize, u32 priority)) {
    {
        Frame frame(game, 0x10u);
        if (initialize != 1u) return 1u;
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08B20920(game, 0x08CF2960u, 0x08C8AE9Cu);
        func_08B20920(game, 0x08CF2958u, 0x08C8AB0Cu);
    }
    return func_08B20920(game, 0x08CF2950u, 0x08C8AAA4u);
}

// func_0892C9F0(source, out, buffer): one of func_0892E51C's section parsers: copies 3 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892C9F0u, func_0892C9F0, Void, (Game &game, u32, u32 out, u32 buffer)) {
    put8(game, out + 0x178u, u8_at(game, buffer + 0x3u));
    put8(game, out + 0x179u, u8_at(game, buffer + 0x4u));
    put8(game, out + 0x17Au, u8_at(game, buffer + 0x5u));
}

// func_0892CA0C(source, out, buffer): one of func_0892E51C's section parsers: copies 40 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892CA0Cu, func_0892CA0C, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    put8(game, out + 0x182u, 0x6u);
    put8(game, out + 0x28u, u8_at(game, source + 0x155u));
    put8(game, out + 0x19Cu, u8_at(game, buffer + 0xDu));
    put8(game, out + 0x19Du, u8_at(game, buffer + 0xEu));
    put8(game, out + 0x19Eu, u8_at(game, buffer + 0xFu));
    put8(game, out + 0x19Fu, u8_at(game, buffer + 0x10u));
    put8(game, out + 0x1A0u, u8_at(game, buffer + 0x11u));
    put8(game, out + 0x1A1u, u8_at(game, buffer + 0x12u));
    put8(game, out + 0x1A2u, u8_at(game, buffer + 0x13u));
    put8(game, out + 0x1A3u, u8_at(game, buffer + 0x14u));
    put8(game, out + 0x1A4u, u8_at(game, buffer + 0x15u));
    put8(game, out + 0x1A5u, u8_at(game, buffer + 0x16u));
    put8(game, out + 0x1A6u, u8_at(game, buffer + 0x17u));
    put8(game, out + 0x180u, 0x6u);
    put8(game, out + 0x1A7u, u8_at(game, buffer + 0x18u));
    put8(game, out + 0x184u, u8_at(game, buffer + 0x1u));
    put8(game, out + 0x185u, u8_at(game, buffer + 0x2u));
    put8(game, out + 0x186u, u8_at(game, buffer + 0x3u));
    put8(game, out + 0x187u, u8_at(game, buffer + 0x4u));
    put8(game, out + 0x188u, u8_at(game, buffer + 0x5u));
    put8(game, out + 0x189u, u8_at(game, buffer + 0x6u));
    put8(game, out + 0x18Au, u8_at(game, buffer + 0x7u));
    put8(game, out + 0x18Bu, u8_at(game, buffer + 0x8u));
    put8(game, out + 0x18Cu, u8_at(game, buffer + 0x9u));
    put8(game, out + 0x18Du, u8_at(game, buffer + 0xAu));
    put8(game, out + 0x18Eu, u8_at(game, buffer + 0xBu));
    put8(game, out + 0x181u, 0x6u);
    put8(game, out + 0x18Fu, u8_at(game, buffer + 0xCu));
    put8(game, out + 0x190u, u8_at(game, buffer + 0x19u));
    put8(game, out + 0x191u, u8_at(game, buffer + 0x1Au));
    put8(game, out + 0x192u, u8_at(game, buffer + 0x1Bu));
    put8(game, out + 0x193u, u8_at(game, buffer + 0x1Cu));
    put8(game, out + 0x194u, u8_at(game, buffer + 0x1Du));
    put8(game, out + 0x195u, u8_at(game, buffer + 0x1Eu));
    put8(game, out + 0x196u, u8_at(game, buffer + 0x1Fu));
    put8(game, out + 0x197u, u8_at(game, buffer + 0x20u));
    put8(game, out + 0x198u, u8_at(game, buffer + 0x21u));
    put8(game, out + 0x199u, u8_at(game, buffer + 0x22u));
    put8(game, out + 0x19Au, u8_at(game, buffer + 0x23u));
    put8(game, out + 0x19Bu, u8_at(game, buffer + 0x24u));
}

// func_0892CB48(source, out, buffer): the section's 24 halfwords +0x24.. to out+0xD8.., its 24 bytes +0x5A.. to the
// levels out+0xC0.., its byte +0x74 times 10 to out+0x108, and single fields to out+0x160, +0x120, +0xBD..+0xBF, +0x110,
// +0x111.
GT_FUNCTION(0x0892CB48u, func_0892CB48, Void, (Game &game, u32, u32 out, u32 buffer)) {
    for (u32 index = 0u; index < 24u; ++index) put16(game, out + 0xD8u + index * 2u, u16_at(game, buffer + 0x24u + index * 2u));
    for (u32 index = 0u; index < 24u; ++index) put8(game, out + 0xC0u + index, u8_at(game, buffer + 0x5Au + index));
    put16(game, out + 0x108u, u8_at(game, buffer + 0x74u) * 10u);
    put8(game, out + 0x160u, u8_at(game, buffer + 0x58u));
    put16(game, out + 0x120u, u16_at(game, buffer + 0x22u));
    put8(game, out + 0xBDu, u8_at(game, buffer + 0x57u));
    put8(game, out + 0xBEu, u8_at(game, buffer + 0x56u));
    put8(game, out + 0xBFu, u8_at(game, buffer + 0x59u));
    put8(game, out + 0x110u, u8_at(game, buffer + 0x72u));
    put8(game, out + 0x111u, u8_at(game, buffer + 0x73u));
}

// func_0892CD18(source, out, buffer): one of func_0892E51C's section parsers: copies 11 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892CD18u, func_0892CD18, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    put8(game, out + 0x12Cu, u8_at(game, buffer + 0x12u));
    put8(game, out + 0x12Du, u8_at(game, buffer + 0x13u));
    put8(game, out + 0x12Au, u8_at(game, source + 0x126u));
    put8(game, out + 0x128u, u8_at(game, buffer + 0x10u));
    put8(game, out + 0x129u, u8_at(game, buffer + 0x11u));
    put16(game, out + 0xBAu, u16_at(game, buffer + 0x2u));
    put16(game, out + 0x174u, u16_at(game, buffer + 0x4u));
    put16(game, out + 0x176u, u16_at(game, buffer + 0x6u));
    put16(game, out + 0x164u, u16_at(game, buffer + 0x8u));
    put16(game, out + 0x166u, u16_at(game, buffer + 0xAu));
    put16(game, out + 0xB8u, u16_at(game, buffer));
}

// func_0892CD74(source, out, buffer): copies the section's halfword +0x1E and byte +0x29, source's 12 halfwords at
// +0x108 to out+0x138.., its +0x120 / +0x122 and the section's bytes +0x24 / +0x23 (out+0x156 cleared).
GT_FUNCTION(0x0892CD74u, func_0892CD74, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    put16(game, out + 0x152u, u16_at(game, buffer + 0x1Eu));
    put8(game, out + 0x154u, u8_at(game, buffer + 0x29u));
    for (u32 index = 0u; index < 12u; ++index) put16(game, out + 0x138u + index * 2u, u16_at(game, source + 0x108u + index * 2u));
    put16(game, out + 0x150u, u16_at(game, source + 0x120u));
    put8(game, out + 0x157u, u8_at(game, source + 0x122u));
    put8(game, out + 0x156u, 0u);
    put8(game, out + 0x155u, u8_at(game, buffer + 0x24u));
    put8(game, out + 0x158u, u8_at(game, buffer + 0x23u));
}

// func_0892CDD4(source, out, buffer): one of func_0892E51C's section parsers: copies 8 fields of the loaded section into `out` (a leaf).
GT_FUNCTION(0x0892CDD4u, func_0892CDD4, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    put8(game, out + 0x168u, u8_at(game, buffer + 0x3u));
    put8(game, out + 0x169u, u8_at(game, buffer + 0xFu));
    put8(game, out + 0x16Au, u8_at(game, source + 0x148u));
    put8(game, out + 0x16Bu, u8_at(game, source + 0x149u));
    put8(game, out + 0x16Cu, u8_at(game, source + 0x14Au));
    put8(game, out + 0x16Du, u8_at(game, source + 0x14Bu));
    put8(game, out + 0x16Eu, u8_at(game, source + 0x14Cu));
    put8(game, out + 0x16Fu, u8_at(game, source + 0x14Du));
}

GT_FUNCTION(0x0892CF9Cu, func_0892CF9C, Void, (Game &game, u32, u32 sums, u32 source)) {
    for (u32 offset = 0xC0u; offset < 0xD0u; ++offset)
        put8(game, sums + offset, static_cast<u8>(u8_at(game, (sums + offset))) + static_cast<u8>(u8_at(game, (source + 0x7u))));
    put8(game, sums + 0xBDu, static_cast<u8>(u8_at(game, (sums + 0xBDu))) + static_cast<u8>(u8_at(game, (source + 0x8u))));
    const u32 first_old = (u16_at(game, (sums + 0x10Au)));
    const u32 second_old = (u16_at(game, (sums + 0x10Cu)));
    const u32 first = static_cast<u32>((static_cast<s32>(first_old * (u16_at(game, (source + 0x0u)))) / 100));
    put16(game, sums + 0x10Au, first);
    const u32 second = static_cast<u32>((static_cast<s32>(second_old * (u16_at(game, (source + 0x2u)))) / 100));
    put16(game, sums + 0x10Cu, second);
}

GT_FUNCTION(0x0892D1C0u, func_0892D1C0, Void, (Game &game, u32, u32 sums, u32 source)) {
    for (u32 offset = 0xC0u; offset < 0xD0u; ++offset)
        put8(game, sums + offset, static_cast<u8>(u8_at(game, (sums + offset))) + static_cast<u8>(u8_at(game, (source + 0x9u))));
    put8(game, sums + 0xBDu, static_cast<u8>(u8_at(game, (sums + 0xBDu))) + static_cast<u8>(u8_at(game, (source + 0xAu))));
    const u32 first_old = (u16_at(game, (sums + 0x10Au)));
    const u32 second_old = (u16_at(game, (sums + 0x10Cu)));
    const u32 first = static_cast<u32>((static_cast<s32>(first_old * (u16_at(game, (source + 0x4u)))) / 100));
    put16(game, sums + 0x10Au, first);
    const u32 second = static_cast<u32>((static_cast<s32>(second_old * (u16_at(game, (source + 0x6u)))) / 100));
    put16(game, sums + 0x10Cu, second);
}

// 0x0892D3E0 (a1 = an object, a2 = four percentages as bytes at +3..+6): scales the halfwords at +0xB8 / +0xBA (unsigned) and
// +0x174 / +0x176 (signed) by the percentages (a division by 100 through the reciprocal multiply); v0 = the last quotient.
GT_FUNCTION(0x0892D3E0u, func_0892D3E0, Void, (Game &game, u32, u32 object, u32 percent)) {
    const s32 scaled_ba = static_cast<s32>(u16_at(game, object + 0xBAu) * u8_at(game, percent + 4u));
    const s32 scaled_b8 = static_cast<s32>(u16_at(game, object + 0xB8u) * u8_at(game, percent + 3u));
    const s32 scaled_174 = static_cast<s32>(static_cast<u32>(static_cast<s16>(u16_at(game, object + 0x174u))) * u8_at(game, percent + 5u));
    const s32 scaled_176 = static_cast<s32>(static_cast<u32>(static_cast<s16>(u16_at(game, object + 0x176u))) * u8_at(game, percent + 6u));
    put16(game, object + 0xBAu, static_cast<u32>(static_cast<s32>((static_cast<s64>(scaled_ba) * 0x51EB851FLL) >> 32)) >> 5);
    put16(game, object + 0xB8u, static_cast<u32>(static_cast<s32>((static_cast<s64>(scaled_b8) * 0x51EB851FLL) >> 32)) >> 5);
    const s32 quotient_174 = (static_cast<s32>((static_cast<s64>(scaled_174) * 0x51EB851FLL) >> 32) >> 5) - (scaled_174 >> 31);
    put16(game, object + 0x174u, static_cast<u32>(quotient_174));
    const s32 quotient_176 = (static_cast<s32>((static_cast<s64>(scaled_176) * 0x51EB851FLL) >> 32) >> 5) - (scaled_176 >> 31);
    put16(game, object + 0x176u, static_cast<u32>(quotient_176));
}

// ---- 0x0892D520 ----
// a0 = unused, a1 = a state whose 16-bit fields are scaled by the bytes at a2 + 3..7, a2 = the byte source. Each field
// is multiplied by its byte and divided by 100 (`0x51EB851F` magic, the 16-bit word at +0xBA unsigned, the signed
// halves at +0x174 / +0x176 / +0x164 / +0x166 signed) and stored back truncated. v0 = the last value written (+0x164).
GT_FUNCTION(0x0892D520u, func_0892D520, Void, (Game &game, u32, u32 state, u32 source)) {
    const u32 first = (u16_at(game, state + 0xBAu) * u8_at(game, source + 3u)) / 100u;
    put16(game, state + 0xBAu, first);
    const s32 second = (s16_at(game, state + 0x174u) * static_cast<s32>(u8_at(game, source + 4u))) / 100;
    put16(game, state + 0x174u, static_cast<u32>(second));
    const s32 third = (s16_at(game, state + 0x176u) * static_cast<s32>(u8_at(game, source + 5u))) / 100;
    put16(game, state + 0x176u, static_cast<u32>(third));
    const s32 fourth = (s16_at(game, state + 0x164u) * static_cast<s32>(u8_at(game, source + 6u))) / 100;
    put16(game, state + 0x164u, static_cast<u32>(fourth));
    put16(game, state + 0x166u,
                        static_cast<u32>((s16_at(game, state + 0x166u) *
                                          static_cast<s32>(u8_at(game, source + 7u))) / 100));
}

// func_0892D700(source, out, buffer): one of func_0892E51C's section parsers: copies 2 fields of `source` into `out` (a leaf).
GT_FUNCTION(0x0892D700u, func_0892D700, Void, (Game &game, u32 source, u32 out)) {
    put8(game, out + 0x5u, u8_at(game, source + 0x153u));
    put8(game, out + 0x6u, u8_at(game, source + 0x154u));
}

GT_FUNCTION(0x0892D714u, func_0892D714, Void, (Game &)) {
}

// 0x0892D71C (a0 = source, a1 = destination, a2 = a halfword): copies the byte at a0 + 0x15D to a1 + 0x11D and the
// halfword at a2 to a1 + 0x11E; v0 = the byte.
GT_FUNCTION(0x0892D71Cu, func_0892D71C, Void, (Game &game, u32 source, u32 out, u32 a2)) {
    const u32 value = u8_at(game, source + 0x15Du);
    put8(game, out + 0x11Du, static_cast<u8>(value));
    const u32 half = u16_at(game, a2);
    put16(game, out + 0x11Eu, static_cast<u16>(half));
}

// func_0892D730(source, out, buffer): the section's byte +5 to out+0x1C2, out+0x1C0 from func_089324F8(source, +9, +0xA,
// +8, source+0x14E or 1 when that is 0), its bytes +4 / +6 to out+0x1C1 / +0x1C3.
GT_FUNCTION(0x0892D730u, func_0892D730, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    Frame frame(game, 0x10u);
    put8(game, out + 0x1C2u, u8_at(game, buffer + 5u));
    const u32 rank = u8_at(game, source + 0x14Eu);
    put8(game, out + 0x1C0u, func_089324F8(game, source, u8_at(game, buffer + 9u), u8_at(game, buffer + 0xAu), u8_at(game, buffer + 8u), rank != 0u ? rank : 1u));
    put8(game, out + 0x1C1u, u8_at(game, buffer + 4u));
    put8(game, out + 0x1C3u, u8_at(game, buffer + 6u));
}

// func_0892D794(source, out, buffer): out+0x1BA..+0x1BF from four func_089324F8(source, b, c, a, d) answers and two
// copied bytes (d = source+0x14F or 1, +0x150, +0x151 or 1, +0x152), and out+0x1B8 packing the low two bits of the
// section's bytes +3, +9, +0xE, +0x14.
GT_FUNCTION(0x0892D794u, func_0892D794, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    Frame frame(game, 0x20u);
    const auto b = [&](u32 offset) { return u8_at(game, buffer + offset); };
    const auto or_one = [](u32 value) { return value != 0u ? value : 1u; };
    put8(game, out + 0x1BAu, func_089324F8(game, source, b(5u), b(6u), b(4u), or_one(u8_at(game, source + 0x14Fu))));
    put8(game, out + 0x1BBu, b(8u));
    put8(game, out + 0x1BCu, func_089324F8(game, source, b(0xBu), b(0xCu), b(0xAu), u8_at(game, source + 0x150u)));
    put8(game, out + 0x1BDu, func_089324F8(game, source, b(0x10u), b(0x11u), b(0xFu), or_one(u8_at(game, source + 0x151u))));
    put8(game, out + 0x1BEu, b(0x13u));
    put8(game, out + 0x1BFu, func_089324F8(game, source, b(0x16u), b(0x17u), b(0x15u), u8_at(game, source + 0x152u)));
    put8(game, out + 0x1B8u, ((b(0x14u) & 3u) << 6) | ((b(0xEu) & 3u) << 4) | ((b(9u) & 3u) << 2) | (b(3u) & 3u));
}

// func_0892D898(source, out, buffer): the per-corner settings: 44 fields copied from the section and from source+0x131..
// +0x13D, ten func_089324F8(source, b, c, a, d) answers (the first eight in pairs sharing `a`,
// read once before the pair; d = source+0x13E .. +0x147), the
// section's byte +0x7A, source's halfwords +0x134 / +0x136 unless the section's byte +0x7D is set and its bytes +0x13A /
// +0x13B (widened) unless its byte +0x7B is set, then the byte +0x90 and source's halfwords +0x164 / +0x166.
GT_FUNCTION(0x0892D898u, func_0892D898, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    Frame frame(game, 0x20u);
    put8(game, out + 0x92u, u8_at(game, buffer + 0x39u));
    put8(game, out + 0x93u, u8_at(game, buffer + 0x3Au));
    put8(game, out + 0x94u, u8_at(game, buffer + 0x3Du));
    put8(game, out + 0x95u, u8_at(game, buffer + 0x3Eu));
    put8(game, out + 0x5Au, u8_at(game, buffer + 0x48u));
    put8(game, out + 0x72u, u8_at(game, buffer + 0x49u));
    put8(game, out + 0x1D0u, u8_at(game, buffer + 0x23u));
    put8(game, out + 0x1D1u, u8_at(game, buffer + 0x24u));
    put8(game, out + 0x1D2u, u8_at(game, buffer + 0x25u));
    put8(game, out + 0x1D3u, u8_at(game, buffer + 0x26u));
    put8(game, out + 0x1D8u, u8_at(game, buffer + 0x27u));
    put8(game, out + 0x1D9u, u8_at(game, buffer + 0x28u));
    put8(game, out + 0x1DAu, u8_at(game, buffer + 0x29u));
    put8(game, out + 0x1DBu, u8_at(game, buffer + 0x2Au));
    put8(game, out + 0x1D4u, u8_at(game, buffer + 0x2Bu));
    put8(game, out + 0x1D5u, u8_at(game, buffer + 0x2Cu));
    put8(game, out + 0x1D6u, u8_at(game, buffer + 0x2Du));
    put8(game, out + 0x1D7u, u8_at(game, buffer + 0x2Eu));
    put8(game, out + 0x1DCu, u8_at(game, buffer + 0x2Fu));
    put8(game, out + 0x1DDu, u8_at(game, buffer + 0x30u));
    put8(game, out + 0x1DEu, u8_at(game, buffer + 0x31u));
    put8(game, out + 0x1DFu, u8_at(game, buffer + 0x32u));
    put8(game, out + 0x90u, u8_at(game, buffer + 0x21u));
    put8(game, out + 0x91u, u8_at(game, buffer + 0x22u));
    put8(game, out + 0x5Bu, u8_at(game, buffer + 0x70u));
    put8(game, out + 0x73u, u8_at(game, buffer + 0x71u));
    put8(game, out + 0x5Cu, u8_at(game, buffer + 0x4Cu));
    put8(game, out + 0x5Eu, u8_at(game, buffer + 0x4Eu));
    put8(game, out + 0x60u, u8_at(game, buffer + 0x50u));
    put8(game, out + 0x62u, u8_at(game, buffer + 0x52u));
    put8(game, out + 0x74u, u8_at(game, buffer + 0x4Du));
    put8(game, out + 0x76u, u8_at(game, buffer + 0x4Fu));
    put8(game, out + 0x78u, u8_at(game, buffer + 0x51u));
    put8(game, out + 0x7Au, u8_at(game, buffer + 0x53u));
    put16(game, out + 0x66u, u8_at(game, buffer + 0x3Bu));
    put16(game, out + 0x7Eu, u8_at(game, buffer + 0x3Cu));
    put8(game, out + 0x65u, u8_at(game, buffer + 0x4Au));
    put8(game, out + 0x7Du, u8_at(game, buffer + 0x4Bu));
    put8(game, out + 0x88u, u8_at(game, source + 0x131u));
    put8(game, out + 0x89u, u8_at(game, source + 0x132u));
    put8(game, out + 0x8Eu, u8_at(game, source + 0x138u));
    put8(game, out + 0x8Fu, u8_at(game, source + 0x139u));
    put8(game, out + 0x8Cu, u8_at(game, source + 0x13Cu));
    put8(game, out + 0x8Du, u8_at(game, source + 0x13Du));
    const auto b = [&](u32 offset) { return u8_at(game, buffer + offset); };
    const auto rate = [&](u32 target, u32 first, u32 second, u32 shared, u32 own) {
        put8(game, out + target, func_089324F8(game, source, b(first), b(second), shared, u8_at(game, source + own)));
    };
    const u32 first_shared = b(0x54u);
    rate(0x5Du, 0x55u, 0x56u, first_shared, 0x13Eu);
    rate(0x5Fu, 0x58u, 0x59u, first_shared, 0x13Fu);
    const u32 second_shared = b(0x5Bu);
    rate(0x61u, 0x5Cu, 0x5Du, second_shared, 0x13Eu);
    rate(0x63u, 0x5Fu, 0x60u, second_shared, 0x13Fu);
    const u32 third_shared = b(0x62u);
    rate(0x75u, 0x63u, 0x64u, third_shared, 0x142u);
    rate(0x77u, 0x66u, 0x67u, third_shared, 0x143u);
    const u32 fourth_shared = b(0x69u);
    rate(0x79u, 0x6Au, 0x6Bu, fourth_shared, 0x144u);
    rate(0x7Bu, 0x6Du, 0x6Eu, fourth_shared, 0x145u);
    rate(0x59u, 0x73u, 0x74u, b(0x72u), 0x146u);
    rate(0x71u, 0x77u, 0x78u, b(0x76u), 0x147u);
    put8(game, out + 0xA8u, b(0x7Au));
    if (b(0x7Du) == 0u) {
        put16(game, out + 0x9Au, u16_at(game, source + 0x134u));
        put16(game, out + 0x9Cu, u16_at(game, source + 0x136u));
    }
    if (b(0x7Bu) == 0u) {
        put16(game, out + 0x68u, u8_at(game, source + 0x13Au));
        put16(game, out + 0x80u, u8_at(game, source + 0x13Bu));
    }
    put8(game, out + 0x29u, b(0x90u));
    put16(game, out + 0x6Au, u16_at(game, source + 0x164u));
    put16(game, out + 0x82u, u16_at(game, source + 0x166u));
}

// func_0892DBB4(source, out, buffer): out+0x1A8 / +0x1A9 from func_089324F8(source, b, c, a, d) with the section's bytes
// +4, +5, +3 and source+0x127, then +8, +9, +7 and source+0x128.
GT_FUNCTION(0x0892DBB4u, func_0892DBB4, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    Frame frame(game, 0x10u);
    put8(game, out + 0x1A8u, func_089324F8(game, source, u8_at(game, buffer + 4u), u8_at(game, buffer + 5u), u8_at(game, buffer + 3u), u8_at(game, source + 0x127u)));
    put8(game, out + 0x1A9u, func_089324F8(game, source, u8_at(game, buffer + 8u), u8_at(game, buffer + 9u), u8_at(game, buffer + 7u), u8_at(game, source + 0x128u)));
}

GT_FUNCTION(0x0892E41Cu, func_0892E41C, Void, (Game &)) {
}

// Fills the 0x690-byte record `out` from the sections of `source`, whose 64-bit offsets sit at source+0x18..+0x104: each section is
// loaded into a frame buffer and parsed by its own function; optional ones are skipped when their offset is -1 (both words).
// Then the header (offset 0) gives out+1 / +4, the unused slots are reset and single fields are copied from `source`.
GT_FUNCTION(0x0892E51Cu, func_0892E51C, Void, (Game &game, u32 source, u32 out)) {
    Frame frame(game, 0xD0u);
    const u32 buffer = frame.at(0x20u);
    gt_libc_memset(game, out, 0u, 0x690u);
    put16(game, out + 0x10Au, 1000u);
    put16(game, out + 0x10Cu, 100u);
    put8(game, out + 0x113u, 0u);
    const auto load = [&](u32 offset, u32 into) {
        const u32 handle = func_089363FC(game);
        func_08936584(game, handle, 0u, word(game, source + offset), word(game, source + offset + 4u), into);
    };
    const auto present = [&](u32 offset) {
        return word(game, source + offset) != 0xFFFFFFFFu || word(game, source + offset + 4u) != 0xFFFFFFFFu;
    };
    load(0x18u, buffer);
    func_0892C9F0(game, source, out, buffer);
    load(0x20u, buffer);
    func_0892DBB4(game, source, out, buffer);
    load(0x68u, buffer);
    func_0892CA0C(game, source, out, buffer);
    load(0x28u, buffer);
    func_0892DC20(game, source, out, buffer);
    load(0x30u, buffer);
    func_0892CB48(game, source, out, buffer);
    load(0x38u, buffer);
    func_0892CD18(game, source, out, buffer);
    load(0x40u, buffer);
    func_0892CD74(game, source, out, buffer);
    load(0x48u, buffer);
    func_0892D898(game, source, out, buffer);
    load(0x50u, buffer);
    func_0892CDD4(game, source, out, buffer);
    load(0x58u, buffer);
    func_0892E2A4(game, source, out, buffer);
    load(0x60u, buffer);
    func_0892E12C(game, source, out, buffer);
    if (present(0x70u)) {
        load(0x70u, buffer);
        func_0892CE18(game, source, out, buffer);
    }
    load(0x78u, buffer);
    func_0892CE74(game, source, out, buffer);
    if (present(0x80u)) {
        load(0x80u, buffer);
        func_0892CF40(game, source, out, buffer);
    }
    if (present(0x88u)) {
        load(0x88u, buffer);
        func_0892CF9C(game, source, out, buffer);
    }
    if (present(0x90u)) {
        load(0x90u, buffer);
        func_0892D108(game, source, out, buffer);
    }
    if (present(0x98u)) {
        load(0x98u, buffer);
        func_0892D164(game, source, out, buffer);
    }
    if (present(0xA0u)) {
        load(0xA0u, buffer);
        func_0892D1C0(game, source, out, buffer);
    }
    load(0xA8u, buffer);
    func_0892D32C(game, source, out, buffer);
    if (present(0xB0u)) {
        load(0xB0u, buffer);
        func_0892D3E0(game, source, out, buffer);
    }
    if (present(0xB8u)) {
        load(0xB8u, buffer);
        func_0892D47C(game, source, out, buffer);
    }
    if (present(0xC0u)) {
        load(0xC0u, buffer);
        func_0892D520(game, source, out, buffer);
    }
    if (present(0xC8u)) {
        load(0xC8u, buffer);
        func_0892D5EC(game, source, out, buffer);
    }
    if (present(0xD0u)) {
        load(0xD0u, buffer);
        func_0892D648(game, source, out, buffer);
    }
    if (present(0x100u)) {
        load(0x100u, buffer);
        func_0892D6A4(game, source, out, buffer);
    }
    load(0xD8u, buffer);
    func_0892D794(game, source, out, buffer);
    load(0xE0u, buffer);
    func_0892D730(game, source, out, buffer);
    func_0892D700(game, source, out);
    if (present(0xF8u)) load(0xF8u, buffer);
    if (present(0xF0u)) {
        load(0xF0u, buffer);
        func_0892D71C(game, source, out, buffer);
    }
    func_089361A8(game, source, buffer);
    func_0892E424(game, source, out, buffer);
    const u32 flags = u8_at(game, out + 0x24u);
    put8(game, out + 0x25u, flags);
    put8(game, out + 0x26u, (flags >> 1) & 0x7Fu);
    put8(game, out + 0x122u, func_08932C5C(game, source));
    load(0u, frame.at(0u));
    put8(game, out + 1u, u8_at(game, frame.at(0x17u)));
    put8(game, out + 4u, u8_at(game, frame.at(0x18u)));
    for (u32 index = u8_at(game, out + 0x155u) + 1u; signed_of(index) < 12; ++index) put16(game, out + 0x138u + index * 2u, 0xFFFFu);
    for (u32 index = u8_at(game, out + 0xBFu); signed_of(index) < 16; ++index) {
        put8(game, out + 0xC0u + index, 0xFFu);
        put16(game, out + 0xD8u + index * 2u, 0u);
    }
    put8(game, out + 0xBu, u16_at(game, source + 0x15Au));
    put8(game, out + 8u, u16_at(game, source + 0x158u));
    put8(game, out + 0xCu, 0u);
    const u32 level = u8_at(game, source + 0x160u);
    put8(game, out + 0xAu, level == 0u ? 100u : level);
    if (func_08935C68(game, source) != 0u) put8(game, out + 0xCu, 1u);
    if (func_08932570(game, source) != 0u) put8(game, out + 0xCu, 2u);
    if (u16_at(game, source + 0x156u) != 0u) put16(game, out + 0x108u, u16_at(game, source + 0x156u));
    put8(game, out + 0x15Au, func_08932CE0(game, source) != 0u ? 1u : 0u);
    const u32 rank = u8_at(game, source + 0x14Eu);
    put8(game, out + 0x1C4u, rank != 0u ? 11u - rank : 0u);
    put8(game, out + 0x1ACu, u8_at(game, source + 0x161u));
    put8(game, out + 0x1ADu, u8_at(game, source + 0x162u));
    put8(game, out + 0x1AEu, u8_at(game, source + 0x163u));
}

GT_FUNCTION(0x0892EE4Cu, func_0892EE4C, Word, (Game &game)) {
    return func_089363BC(game);
}

// 0x0892EEC0: clears a struct (three memset calls, zeros around them); v0 is the last memset's answer.
GT_FUNCTION(0x0892EEC0u, func_0892EEC0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self, 0u);
    for (u32 offset = 0x4u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
    gt_libc_memset(game, self + 0x38u, 0u, 0x1B0u);
    gt_libc_memset(game, self + 0x1E8u, 0u, 0x60u);
    const u32 block258 = self + 0x258u;
    const u32 block248 = self + 0x248u;
    put(game, self + 0x258u, 0u);
    put(game, self + 0x248u, 0u);
    put(game, block258 + 0x34u, 0u);
    for (u32 offset = 0x4u; offset <= 0x30u; offset += 4u) put(game, block258 + offset, 0u);
    put(game, block248 + 0xCu, 0u);
    put(game, block248 + 0x4u, 0u);
    put(game, block248 + 0x8u, 0u);
    result = gt_libc_memset(game, self + 0x290u, 0u, 0x70u);
    const u32 block300 = self + 0x300u;
    put(game, self + 0x300u, 0u);
    put(game, block300 + 0x14u, 0u);
    for (u32 offset = 0x4u; offset <= 0x10u; offset += 4u) put(game, block300 + offset, 0u);
    return result;
}

// func_0892EFB4(object = a0): clears object[0] .. [0x34] (fourteen words), memsets (func_08B36018) [0x38, +0x1B0) and [0x1E8, +0x60) to zero, clears the words [0x248], [0x24C], [0x250], [0x254], [0x258], [0x25C] .. [0x28C], memsets [0x290, +0x70), clears [0x300], [0x304] .. [0x314]. v0 is the last memset's answer.
GT_FUNCTION(0x0892EFB4u, func_0892EFB4, Void, (Game &game, u32 object)) {
    const Frame original_frame(game, 0x10u);
    for (u32 offset = 0u; offset <= 0x34u; offset += 4u) put(game, object + offset, 0u);
    gt_libc_memset(game, object + 0x38u, 0u, 0x1B0u);
    gt_libc_memset(game, object + 0x1E8u, 0u, 0x60u);
    put(game, object + 0x258u, 0u);
    put(game, object + 0x248u, 0u);
    for (u32 offset = 0x25Cu; offset <= 0x28Cu; offset += 4u) put(game, object + offset, 0u);
    put(game, object + 0x254u, 0u);
    put(game, object + 0x24Cu, 0u);
    put(game, object + 0x250u, 0u);
    gt_libc_memset(game, object + 0x290u, 0u, 0x70u);
    put(game, object + 0x300u, 0u);
    put(game, object + 0x314u, 0u);
    put(game, object + 0x304u, 0u);
    put(game, object + 0x308u, 0u);
    put(game, object + 0x30Cu, 0u);
    put(game, object + 0x310u, 0u);
}

// func_0892F0A8(out, source): unpacks seven sections of `source` (64-bit offsets at source+0, +0x48, +0x78, +0x68,
// +0x38, +0x40 and optional +0xF8; loaded into a frame buffer by func_08936584) into `out`, every field widened to a word.
// The +0xF8 section, when present, sets byte out+0x300 to 1; absent (offset -1), out+0x300 and out+0x304..+0x314 are zeroed.
GT_FUNCTION(0x0892F0A8u, func_0892F0A8, Void, (Game &game, u32 out, u32 source)) {
    enum class Width { kWord, kSigned16, kUnsigned16, kSigned8, kUnsigned8 };
    struct Field {
        Width width;
        u32 from;  // in the loaded section
        u32 to;    // in `out`
    };
    static constexpr Field kSection0[] = {
        {Width::kWord, 0x4u, 0x4u}, {Width::kSigned16, 0xCu, 0xCu}, {Width::kUnsigned8, 0x13u, 0x1Cu},
        {Width::kUnsigned8, 0x14u, 0x20u}, {Width::kUnsigned8, 0x15u, 0x24u}, {Width::kUnsigned8, 0x16u, 0x28u},
        {Width::kUnsigned8, 0x17u, 0x2Cu}, {Width::kUnsigned8, 0x18u, 0x30u}, {Width::kWord, 0x8u, 0x8u},
        {Width::kSigned16, 0xEu, 0x10u}, {Width::kSigned16, 0x10u, 0x14u}, {Width::kUnsigned8, 0x12u, 0x18u},
        {Width::kWord, 0x0u, 0x0u},
    };
    static constexpr Field kSection48[] = {
        {Width::kSigned16, 0x0u, 0x38u}, {Width::kSigned16, 0x2u, 0x3Cu}, {Width::kSigned16, 0x4u, 0x40u},
        {Width::kSigned16, 0x6u, 0x44u}, {Width::kSigned16, 0x8u, 0x48u}, {Width::kSigned16, 0xAu, 0x4Cu},
        {Width::kUnsigned16, 0xCu, 0x50u}, {Width::kSigned8, 0x1Au, 0x54u}, {Width::kUnsigned8, 0x1Bu, 0x58u},
        {Width::kUnsigned8, 0x1Cu, 0x5Cu}, {Width::kUnsigned8, 0x1Du, 0x60u}, {Width::kUnsigned8, 0x1Eu, 0x64u},
        {Width::kUnsigned8, 0x1Fu, 0x68u}, {Width::kUnsigned8, 0x20u, 0x6Cu}, {Width::kSigned8, 0x21u, 0x70u},
        {Width::kSigned8, 0x22u, 0x74u}, {Width::kUnsigned8, 0x23u, 0x78u}, {Width::kUnsigned8, 0x24u, 0x7Cu},
        {Width::kUnsigned8, 0x25u, 0x80u}, {Width::kUnsigned8, 0x26u, 0x84u}, {Width::kUnsigned8, 0x27u, 0x88u},
        {Width::kUnsigned8, 0x28u, 0x8Cu}, {Width::kUnsigned8, 0x29u, 0x90u}, {Width::kUnsigned8, 0x2Au, 0x94u},
        {Width::kUnsigned8, 0x2Bu, 0x98u}, {Width::kUnsigned8, 0x2Cu, 0x9Cu}, {Width::kUnsigned8, 0x2Du, 0xA0u},
        {Width::kUnsigned8, 0x2Eu, 0xA4u}, {Width::kUnsigned8, 0x2Fu, 0xA8u}, {Width::kUnsigned8, 0x30u, 0xACu},
        {Width::kUnsigned8, 0x31u, 0xB0u}, {Width::kUnsigned8, 0x32u, 0xB4u}, {Width::kSigned8, 0x33u, 0xB8u},
        {Width::kSigned8, 0x34u, 0xBCu}, {Width::kSigned8, 0x35u, 0xC0u}, {Width::kSigned8, 0x36u, 0xC4u},
        {Width::kSigned8, 0x37u, 0xC8u}, {Width::kSigned8, 0x38u, 0xCCu}, {Width::kUnsigned8, 0x39u, 0xD0u},
        {Width::kUnsigned8, 0x3Au, 0xD4u}, {Width::kUnsigned8, 0x3Bu, 0xD8u}, {Width::kUnsigned8, 0x3Cu, 0xDCu},
        {Width::kUnsigned8, 0x3Du, 0xE0u}, {Width::kUnsigned8, 0x3Eu, 0xE4u}, {Width::kUnsigned8, 0x3Fu, 0xE8u},
        {Width::kUnsigned8, 0x40u, 0xECu}, {Width::kUnsigned8, 0x41u, 0xF0u}, {Width::kUnsigned8, 0x42u, 0xF4u},
        {Width::kUnsigned8, 0x43u, 0xF8u}, {Width::kUnsigned8, 0x44u, 0xFCu}, {Width::kUnsigned8, 0x45u, 0x100u},
        {Width::kUnsigned8, 0x46u, 0x104u}, {Width::kUnsigned8, 0x47u, 0x108u}, {Width::kUnsigned8, 0x48u, 0x10Cu},
        {Width::kUnsigned8, 0x49u, 0x110u}, {Width::kUnsigned8, 0x4Au, 0x114u}, {Width::kUnsigned8, 0x4Bu, 0x118u},
        {Width::kUnsigned8, 0x4Cu, 0x11Cu}, {Width::kUnsigned8, 0x4Du, 0x120u}, {Width::kUnsigned8, 0x4Eu, 0x124u},
        {Width::kUnsigned8, 0x4Fu, 0x128u}, {Width::kUnsigned8, 0x50u, 0x12Cu}, {Width::kUnsigned8, 0x51u, 0x130u},
        {Width::kUnsigned8, 0x52u, 0x134u}, {Width::kUnsigned8, 0x53u, 0x138u}, {Width::kUnsigned8, 0x54u, 0x13Cu},
        {Width::kUnsigned8, 0x55u, 0x140u}, {Width::kUnsigned8, 0x56u, 0x144u}, {Width::kUnsigned8, 0x57u, 0x148u},
        {Width::kUnsigned8, 0x58u, 0x14Cu}, {Width::kUnsigned8, 0x59u, 0x150u}, {Width::kUnsigned8, 0x5Au, 0x154u},
        {Width::kUnsigned8, 0x5Bu, 0x158u}, {Width::kUnsigned8, 0x5Cu, 0x15Cu}, {Width::kUnsigned8, 0x5Du, 0x160u},
        {Width::kUnsigned8, 0x5Eu, 0x164u}, {Width::kUnsigned8, 0x5Fu, 0x168u}, {Width::kUnsigned8, 0x60u, 0x16Cu},
        {Width::kUnsigned8, 0x61u, 0x170u}, {Width::kUnsigned8, 0x62u, 0x174u}, {Width::kUnsigned8, 0x63u, 0x178u},
        {Width::kUnsigned8, 0x64u, 0x17Cu}, {Width::kUnsigned8, 0x65u, 0x180u}, {Width::kUnsigned8, 0x66u, 0x184u},
        {Width::kUnsigned8, 0x67u, 0x188u}, {Width::kUnsigned8, 0x6Fu, 0x1A8u}, {Width::kUnsigned8, 0x70u, 0x1ACu},
        {Width::kUnsigned8, 0x71u, 0x1B0u}, {Width::kUnsigned8, 0x72u, 0x1B4u}, {Width::kUnsigned8, 0x73u, 0x1B8u},
        {Width::kUnsigned8, 0x74u, 0x1BCu}, {Width::kUnsigned8, 0x75u, 0x1C0u}, {Width::kUnsigned8, 0x6Eu, 0x1A4u},
        {Width::kUnsigned8, 0x68u, 0x18Cu}, {Width::kUnsigned8, 0x69u, 0x190u}, {Width::kUnsigned8, 0x6Au, 0x194u},
        {Width::kUnsigned8, 0x6Bu, 0x198u}, {Width::kUnsigned8, 0x6Cu, 0x19Cu}, {Width::kUnsigned8, 0x6Du, 0x1A0u},
        {Width::kUnsigned8, 0x76u, 0x1C4u}, {Width::kUnsigned8, 0x77u, 0x1C8u}, {Width::kUnsigned8, 0x78u, 0x1CCu},
        {Width::kUnsigned8, 0x7Au, 0x1D4u}, {Width::kUnsigned8, 0x7Cu, 0x1DCu}, {Width::kUnsigned8, 0x7Bu, 0x1D8u},
        {Width::kUnsigned8, 0x7Du, 0x1E0u}, {Width::kUnsigned8, 0x7Eu, 0x1E4u}, {Width::kUnsigned8, 0x79u, 0x1D0u},
    };
    static constexpr Field kSection78[] = {
        {Width::kUnsigned8, 0xCu, 0x204u}, {Width::kUnsigned8, 0xDu, 0x208u}, {Width::kUnsigned8, 0xEu, 0x20Cu},
        {Width::kUnsigned8, 0xFu, 0x210u}, {Width::kUnsigned8, 0x10u, 0x214u}, {Width::kUnsigned8, 0x11u, 0x218u},
        {Width::kUnsigned8, 0x12u, 0x21Cu}, {Width::kUnsigned16, 0x0u, 0x1E8u}, {Width::kUnsigned16, 0x2u, 0x1ECu},
        {Width::kUnsigned16, 0x4u, 0x1F0u}, {Width::kUnsigned16, 0x6u, 0x1F4u}, {Width::kUnsigned16, 0x8u, 0x1F8u},
        {Width::kUnsigned8, 0xAu, 0x1FCu}, {Width::kUnsigned8, 0xBu, 0x200u}, {Width::kSigned8, 0x13u, 0x220u},
        {Width::kSigned8, 0x14u, 0x224u}, {Width::kUnsigned8, 0x15u, 0x228u}, {Width::kUnsigned8, 0x17u, 0x230u},
        {Width::kUnsigned8, 0x19u, 0x238u}, {Width::kUnsigned8, 0x18u, 0x234u}, {Width::kUnsigned8, 0x1Au, 0x23Cu},
        {Width::kUnsigned8, 0x1Bu, 0x240u}, {Width::kUnsigned8, 0x1Cu, 0x244u}, {Width::kUnsigned8, 0x16u, 0x22Cu},
    };
    static constexpr Field kSection68[] = {
        {Width::kUnsigned8, 0x0u, 0x248u}, {Width::kUnsigned8, 0x27u, 0x254u}, {Width::kUnsigned8, 0x26u, 0x250u},
        {Width::kUnsigned8, 0x25u, 0x24Cu},
    };
    static constexpr Field kSection38[] = {
        {Width::kUnsigned16, 0x0u, 0x258u}, {Width::kUnsigned16, 0x6u, 0x264u}, {Width::kUnsigned8, 0xEu, 0x274u},
        {Width::kUnsigned8, 0xFu, 0x278u}, {Width::kUnsigned8, 0x10u, 0x27Cu}, {Width::kUnsigned8, 0x11u, 0x280u},
        {Width::kUnsigned8, 0x12u, 0x284u}, {Width::kUnsigned8, 0x13u, 0x288u}, {Width::kUnsigned8, 0x14u, 0x28Cu},
        {Width::kUnsigned16, 0x4u, 0x260u}, {Width::kUnsigned16, 0x8u, 0x268u}, {Width::kUnsigned16, 0xAu, 0x26Cu},
        {Width::kUnsigned16, 0xCu, 0x270u}, {Width::kUnsigned16, 0x2u, 0x25Cu},
    };
    static constexpr Field kSection40[] = {
        {Width::kUnsigned16, 0x0u, 0x290u}, {Width::kUnsigned16, 0x2u, 0x294u}, {Width::kUnsigned16, 0x4u, 0x298u},
        {Width::kUnsigned16, 0x6u, 0x29Cu}, {Width::kUnsigned16, 0x8u, 0x2A0u}, {Width::kUnsigned16, 0xAu, 0x2A4u},
        {Width::kUnsigned16, 0xCu, 0x2A8u}, {Width::kUnsigned16, 0xEu, 0x2ACu}, {Width::kUnsigned16, 0x10u, 0x2B0u},
        {Width::kUnsigned16, 0x12u, 0x2B4u}, {Width::kUnsigned16, 0x14u, 0x2B8u}, {Width::kUnsigned16, 0x16u, 0x2BCu},
        {Width::kUnsigned16, 0x18u, 0x2C0u}, {Width::kUnsigned16, 0x1Au, 0x2C4u}, {Width::kUnsigned16, 0x1Cu, 0x2C8u},
        {Width::kUnsigned16, 0x1Eu, 0x2CCu}, {Width::kUnsigned16, 0x20u, 0x2D0u}, {Width::kUnsigned8, 0x22u, 0x2D4u},
        {Width::kUnsigned8, 0x23u, 0x2D8u}, {Width::kUnsigned8, 0x24u, 0x2DCu}, {Width::kUnsigned8, 0x25u, 0x2E0u},
        {Width::kUnsigned8, 0x26u, 0x2E4u}, {Width::kUnsigned8, 0x27u, 0x2E8u}, {Width::kUnsigned8, 0x28u, 0x2ECu},
        {Width::kUnsigned8, 0x29u, 0x2F0u}, {Width::kSigned8, 0x2Au, 0x2F4u}, {Width::kSigned8, 0x2Bu, 0x2F8u},
        {Width::kUnsigned8, 0x2Cu, 0x2FCu},
    };
    static constexpr Field kSectionF8[] = {
        {Width::kUnsigned8, 0x5u, 0x314u}, {Width::kUnsigned16, 0x0u, 0x304u}, {Width::kUnsigned8, 0x2u, 0x308u},
        {Width::kUnsigned8, 0x3u, 0x30Cu}, {Width::kUnsigned8, 0x4u, 0x310u},
    };
    Frame frame(game, 0xC0u);
    const u32 buffer = frame.at(0u);
    const auto read = [&](const Field &field) -> u32 {
        const u32 at = buffer + field.from;
        switch (field.width) {
        case Width::kWord: return word(game, at);
        case Width::kSigned16: return static_cast<u32>(s16_at(game, at));
        case Width::kUnsigned16: return u16_at(game, at);
        case Width::kSigned8: return static_cast<u32>(s8_at(game, at));
        case Width::kUnsigned8: return u8_at(game, at);
        }
        return 0u;
    };
    const auto unpack = [&](u32 offset, const Field *fields, std::size_t count) {
        const u32 handle = func_089363FC(game);
        (void)func_08936584(game, handle, source, word(game, source + offset), word(game, source + offset + 4u), buffer);
        u32 values[128];
        for (std::size_t index = 0u; index < count; ++index) values[index] = read(fields[index]);
        for (std::size_t index = 0u; index < count; ++index) put(game, out + fields[index].to, values[index]);
    };
    unpack(0x0u, kSection0, std::size(kSection0));
    unpack(0x48u, kSection48, std::size(kSection48));
    unpack(0x78u, kSection78, std::size(kSection78));
    unpack(0x68u, kSection68, std::size(kSection68));
    unpack(0x38u, kSection38, std::size(kSection38));
    unpack(0x40u, kSection40, std::size(kSection40));
    if (word(game, source + 0xF8u) == 0xFFFFFFFFu && word(game, source + 0xFCu) == 0xFFFFFFFFu) {
        put(game, out + 0x300u, 0u);
        for (const u32 at : {0x314u, 0x304u, 0x308u, 0x30Cu, 0x310u}) put(game, out + at, 0u);
        return;
    }
    const u32 handle = func_089363FC(game);
    (void)func_08936584(game, handle, source, word(game, source + 0xF8u), word(game, source + 0xFCu), buffer);
    u32 values[std::size(kSectionF8)];
    for (std::size_t index = 0u; index < std::size(kSectionF8); ++index) values[index] = read(kSectionF8[index]);
    put8(game, out + 0x300u, 1u);
    for (std::size_t index = 0u; index < std::size(kSectionF8); ++index) put(game, out + kSectionF8[index].to, values[index]);
}

// 0x0892FA50 (a0, a1): first = 0x0892F8A4(a0, a1); 0 gives 0; not 1 gives 1; else g = 0x0892F95C(a0, a1, 0); g != -1 gives g, -1 gives 0.
GT_FUNCTION(0x0892FA50u, func_0892FA50, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 first = func_0892F8A4(game, self, argument_value);
    if (first == 0u) {
        return 0u;
    }
    if (first != 1u) {
        return 1u;
    }
    return func_0892F95C(game, self, argument_value, 0u) == ~u64{0} ? 1u : 0u;
}

// 0x0892FABC (a0, a1, a2): 0x0892F95C's v0:v1 pair; v0 = 1 unless both are 0xFFFFFFFF (then 0).
GT_FUNCTION(0x0892FABCu, func_0892FABC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u64 result = func_0892F95C(game, a0, a1, a2);
    return (static_cast<u32>(result) != 0xFFFFFFFFu || static_cast<u32>(result >> 32) != 0xFFFFFFFFu) ? 1u : 0u;
}

// Whether a byte of a 32-entry table indexed from one is set.
GT_FUNCTION(0x0892FAF4u, func_0892FAF4, Word, (Game &game, u32 a0)) {
    const u32 index = a0 - 1u;
    u32 value = 0u;
    if (index < 0x20u) value = u8_at(game, 0x08C8B1BCu + index) != 0u ? 1u : 0u;
    return value;
}

// A byte of a 32-entry table indexed from one.
GT_FUNCTION(0x0892FB20u, func_0892FB20, Word, (Game &game, u32 a0)) {
    const u32 index = a0 - 1u;
    u32 value = 0u;
    if (index < 0x20u) value = u8_at(game, 0x08C8B19Cu + index);
    return value;
}

// Is the argument 8?
GT_FUNCTION(0x0892FB48u, func_0892FB48, Word, (Game &, u32 a0)) {
    return a0 == 0x8u ? 1u : 0u;
}

// True when the id is below 29 and in the set 0x1FFC6C3E.
GT_FUNCTION(0x0892FB54u, func_0892FB54, Word, (Game &, u32 id)) {
    const u32 member = (1u << (id & 31u)) & 0x1FFC6C3Eu;
    return (id < 0x1Du && member != 0u) ? 1u : 0u;
}

// func_0892FB54 with other constants:
GT_FUNCTION(0x0892FB88u, func_0892FB88, Word, (Game &, u32 id)) {
    const u32 member = (1u << (id & 31u)) & 0x18DC2000u;
    return (id < 0x1Du && member != 0u) ? 1u : 0u;
}

// 1 for the values 0x14 and 0x16.
GT_FUNCTION(0x0892FBBCu, func_0892FBBC, DoubleWord, (Game &, u32 value)) {
    const u32 found = (value == 0x14u || value == 0x16u) ? 1u : 0u;
    return pair(found, found);
}

// func_0892FBE0(this): +0x8 / +0xC = -1, func_08937B04(the object at +0x10), then clears +0x10 / +0x14.
GT_FUNCTION(0x0892FBE0u, func_0892FBE0, Void, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x10u);
    put(game, self + 0x8u, 0xFFFFFFFFu);
    put(game, self + 0xCu, 0xFFFFFFFFu);
      // what the original returns when func_08937B04 leaves v0 alone
    {
        Frame frame(game, 0x10u);
        func_08937B04(game, object);
    }
    put(game, self + 0x14u, 0u);
    put(game, self + 0x10u, 0u);
}

// 0x0892FC20 (a0 = dst, a1 = src): 0x0892FBE0(dst, src); dst +8 = src +8 and dst +0xC = src +0xC; when src +0x10 is set,
// dst +0x10 = 0x08937AF4(src +0x14) and 0x08B79A88(that, src +0x10, src +0x14), then dst +0x14 = src +0x14.
GT_FUNCTION(0x0892FC20u, func_0892FC20, Word, (Game &game, u32 dst, u32 src)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    func_0892FBE0(game, dst);
    answer = word(game, src + 0x8u); result = answer;
    const u32 v1 = word(game, src + 0xCu);
    const u32 guard = word(game, src + 0x10u);
    put(game, dst + 0x8u, answer);
    put(game, dst + 0xCu, v1);
    if (guard == 0u) return result;
    const u32 g = func_08937AF4(game, word(game, src + 0x14u));
    put(game, dst + 0x10u, g);
    const u32 middle = word(game, src + 0x10u);
    const u32 last = word(game, src + 0x14u);
    result = gt_libc_memcpy(game, g, middle, last);
    put(game, dst + 0x14u, word(game, src + 0x14u));
    return result;
}

GT_FUNCTION(0x0892FC8Cu, func_0892FC8C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6798u);
    {
        Frame frame(game, 0x10u);
        func_0892FBE0(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x0892FCC0u, func_0892FCC0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6798u);
    func_0892FBE0(game, self);
}

GT_FUNCTION(0x0892FCD0u, func_0892FCD0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6798u);
    func_0892FBE0(game, self);
}

// 0x0892FCE0 (a0 = a map, a2 / a3 = a key pair): the table's answer 0x26 or a map already holding that key answers 0;
// else the map is reset, the slot looked up and stored at +0x10 / +0x14 with the key at +8 / +0xC.
GT_FUNCTION(0x0892FCE0u, func_0892FCE0, Word, (Game &game, u32 map, u32, u32 key_first, u32 key_second)) {
    Frame frame(game, 0x20u);
    const u32 table = func_089363FC(game);
    if (func_0893656C(game, table, 0u, key_first, key_second) == 0x26u) {
        return 0u;
    }
    if (word(game, map + 8u) == key_first && word(game, map + 0xCu) == key_second) {
        return 1u;
    }
    func_0892FBE0(game, map);
    const u32 again = func_089363FC(game);
    const u32 slot = func_08937918(game, again, 1u, key_first, key_second, frame.at(0u));
    if (slot == 0u) {
        return 0u;
    }
    put(game, map + 0x10u, slot);
    put(game, map + 0x14u, word(game, frame.at(0u)));
    put(game, map + 8u, key_first);
    put(game, map + 0xCu, key_second);
    return 1u;
}

// func_0892FF50 (a0 = object, a1 = value): the singleton from func_089363FC (it ignores a0) is asked through
// func_089364AC(singleton, a1, 0), which answers a pair in v0 / v1 (and leaves the same high half in a1, every exit of
// that callee copies a1 into v1), handed on to func_0892FCE0(object, a1, pair_lo, pair_hi).
GT_FUNCTION(0x0892FF50u, func_0892FF50, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 singleton = func_089363FC(game);
    const u64 pair = func_089364AC(game, singleton, value, 0u);
    high_word_before(game, static_cast<u32>(pair >> 32));
    return func_0892FCE0(game, self, static_cast<u32>(pair >> 32), static_cast<u32>(pair), static_cast<u32>(pair >> 32));
}

GT_FUNCTION(0x0892FFA0u, func_0892FFA0, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 object = func_089363FC(game);
    return func_089368DC(game, object, second, first, second);
}

// func_0892FFE0(a, b, out, size) -> 1 and func_08B7C830(out, key, size) when func_089365F8(func_089363FC(), ., a, b) gives a key, else 0; byte *out = 0
// first; (-1, -1) is rejected.
GT_FUNCTION(0x0892FFE0u, func_0892FFE0, Word, (Game &game, u32 a, u32 b, u32 out, u32 size)) {
    Frame frame(game, 0x20u);
    put8(game, out, 0u);
    if (a == 0xFFFFFFFFu && b == 0xFFFFFFFFu) return 0u;
    const u32 registry = func_089363FC(game);
    const u32 key = func_089365F8(game, registry, 0u, a, b);
    if (key == 0u) return 0u;
    (void)func_08B7C830(game, out, key, size);
    return 1u;
}

} // namespace gt::game
