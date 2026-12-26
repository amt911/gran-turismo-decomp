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
// +0x13D, ten func_089324F8(source, b, c, a, d) answers (in pairs sharing `a`, with d = source+0x13E .. +0x147), the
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
        put8(game, out + target, func_089324F8(game, source, b(first), b(second), b(shared), u8_at(game, source + own)));
    };
    rate(0x5Du, 0x55u, 0x56u, 0x54u, 0x13Eu);
    rate(0x5Fu, 0x58u, 0x59u, 0x54u, 0x13Fu);
    rate(0x61u, 0x5Cu, 0x5Du, 0x5Bu, 0x13Eu);
    rate(0x63u, 0x5Fu, 0x60u, 0x5Bu, 0x13Fu);
    rate(0x75u, 0x63u, 0x64u, 0x62u, 0x142u);
    rate(0x77u, 0x66u, 0x67u, 0x62u, 0x143u);
    rate(0x79u, 0x6Au, 0x6Bu, 0x69u, 0x144u);
    rate(0x7Bu, 0x6Du, 0x6Eu, 0x69u, 0x145u);
    rate(0x59u, 0x73u, 0x74u, 0x72u, 0x146u);
    rate(0x71u, 0x77u, 0x78u, 0x76u, 0x147u);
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
    const u32 g = static_cast<u32>(func_0892F95C(game, self, argument_value, 0u));
    return g != 0xFFFFFFFFu ? g : 0u;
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
