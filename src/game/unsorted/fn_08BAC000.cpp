// Functions from 08BAC000 on, in address order.
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BAC008u, func_08BAC008, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2158u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC018u, func_08BAC018, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2128u);
    return 0x08CC2128u;
}

GT_FUNCTION(0x08BAC028u, func_08BAC028, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2128u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC048u, func_08BAC048, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2140u);
    return 0x08CC2140u;
}

GT_FUNCTION(0x08BAC058u, func_08BAC058, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2140u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC068u, func_08BAC068, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2170u);
    return 0x08CC2170u;
}

GT_FUNCTION(0x08BAC078u, func_08BAC078, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2170u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC088u, func_08BAC088, Word, (Game &game, u32 self)) {
    return word(game, self + 60u);
}

GT_FUNCTION(0x08BAC090u, func_08BAC090, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC20E8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC0A0u, func_08BAC0A0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC20E8u);
    return 0x08CC20E8u;
}

GT_FUNCTION(0x08BAC0B0u, func_08BAC0B0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC23E0u);
    return 0x08CC23E0u;
}

GT_FUNCTION(0x08BAC0C0u, func_08BAC0C0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC23E0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC0F4u, func_08BAC0F4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAC104u, func_08BAC104, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC2288u);
    return func_08AF86DC(game, self);
}

GT_FUNCTION(0x08BAC114u, func_08BAC114, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2288u);
    {
        Frame frame(game, 0x10u);
        func_08AF86DC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC148u, func_08BAC148, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC22B0u);
    return func_08AF86DC(game, self);
}

GT_FUNCTION(0x08BAC158u, func_08BAC158, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC22B0u);
    {
        Frame frame(game, 0x10u);
        func_08AF86DC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC18Cu, func_08BAC18C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC2260u);
    return func_08AF86DC(game, self);
}

GT_FUNCTION(0x08BAC19Cu, func_08BAC19C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2260u);
    {
        Frame frame(game, 0x10u);
        func_08AF86DC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAC1D0u, func_08BAC1D0, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08BAC1D8u, func_08BAC1D8, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BAC1E0u, func_08BAC1E0, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BAC228u, func_08BAC228, Word, (Game &game, u32 a0)) {
    return func_0889D610(game, a0);
}

// return_first rows
GT_FUNCTION(0x08BAC230u, func_08BAC230, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x08BAC238u, func_08BAC238, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08BAC248u, func_08BAC248, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08BAC25Cu, func_08BAC25C, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08BAC270u, func_08BAC270, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

// func_08BAC284(out, quaternion, vector): the vector (a2[0..2]) rotated by the quaternion {x, y, z, w} (a1[0..3]) as 2 * (R * v) with R built from half-sized products, written to out[0], out[2], out[1] in that
// order (note the swap: the first result goes to +0, the second to +8, the third to +4). The temporaries keep the asm's register names; every multiply is the PSP's.
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
GT_FUNCTION(0x08BAC284u, func_08BAC284, Void, (Game &game, u32 out, u32 q, u32 v)) {
    float f0 = float_at(game, q + 8u), f7 = float_at(game, q + 4u), f4 = float_at(game, q);
    const float f12 = hot::psp_mul(f0, f0);
    const float f14 = hot::psp_mul(f7, f7);
    float f1 = float_at(game, q + 0xCu);
    float f6 = float_of(0x3F000000u);
    float f5 = hot::psp_mul(f4, f4);
    const float f11 = hot::psp_mul(f0, f1);
    const float f15 = hot::psp_mul(f4, f1);
    float f8 = hot::psp_mul(f4, f7);
    f1 = hot::psp_mul(f7, f1);
    f4 = hot::psp_mul(f4, f0);
    f7 = hot::psp_mul(f7, f0);
    float f10 = f6 - f12;
    float f2 = f6 - f14;
    float f3 = f4 - f1;
    const float f13 = f8 + f11;
    float f9 = f15 + f7;
    f6 = f6 - f5;
    f10 = f10 - f5;
    f2 = f2 - f12;
    f8 = f8 - f11;
    f0 = float_at(game, v);
    f5 = float_at(game, v + 4u);
    f4 = f4 + f1;
    f3 = hot::psp_mul(f0, f3);
    f9 = hot::psp_mul(f5, f9);
    f2 = hot::psp_mul(f0, f2);
    f8 = hot::psp_mul(f5, f8);
    f6 = f6 - f14;
    f0 = hot::psp_mul(f0, f13);
    f5 = hot::psp_mul(f5, f10);
    f7 = f7 - f15;
    f1 = float_at(game, v + 8u);
    f2 = f2 + f8;
    f0 = f0 + f5;
    f6 = hot::psp_mul(f1, f6);
    f4 = hot::psp_mul(f1, f4);
    f3 = f3 + f9;
    f1 = hot::psp_mul(f1, f7);
    f2 = f2 + f4;
    f3 = f3 + f6;
    f0 = f0 + f1;
    f2 = f2 + f2;
    f3 = f3 + f3;
    f0 = f0 + f0;
    put_float(game, out, f2);
    put_float(game, out + 8u, f3);
    put_float(game, out + 4u, f0);
}

// --- 0x08BAC354: the same copy, 0x20 bytes per step ---------------------------------------------------------------------------
GT_FUNCTION(0x08BAC354u, func_08BAC354, Void, (Game &game, u32 source, u32 limit, u32 destination)) {
    if (source != limit) {
        u32 source_cursor = source;
        for (;;) {
            u32 fields[7];
            if (destination != 0u) {
                for (u32 offset = 0u; offset < 0x1Cu; offset += 4u) fields[offset / 4u] = word(game, source_cursor + offset);
                for (u32 offset = 0u; offset < 0x1Cu; offset += 4u) put(game, destination + offset, fields[offset / 4u]);
                put8(game, destination + 0x1Cu, u8_at(game, source_cursor + 0x1Cu));
            }
            source_cursor += 0x20u;
            destination += 0x20u;
            if (source_cursor == limit) break;
        }
    }
}

// 0x08BAC3C0 (a0 = first 0x20-byte slot, a1 = one past the last slot, a2 = a 0x20-byte source): copies the source into every slot from a0
// up to (not including) a1: seven words, then the byte at +0x1C. v0 = that byte and v1 = the source's word at +4 afterwards.
GT_FUNCTION(0x08BAC3C0u, func_08BAC3C0, Void, (Game &game, u32 first, u32 end, u32 source)) {
    if (end == first) return;
    u32 slot = first;
    do {
        u32 block[7];
        for (u32 i = 0; i < 7u; ++i) block[i] = word(game, source + 4u * i);
        const u32 last = u8_at(game, source + 0x1Cu);
        for (u32 i = 0; i < 7u; ++i) put(game, slot + 4u * i, block[i]);
        put8(game, slot + 0x1Cu, last);
        slot += 0x20u;
    } while (end != slot);
}

GT_FUNCTION(0x08BAC428u, func_08BAC428, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 3u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) - float_at(game, a2 + 4u * i));
}

GT_FUNCTION(0x08BAC45Cu, func_08BAC45C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

// 0x08BAC46C (a0 = a vector of 0x20-byte elements, a1 = the destination, a2 = the first element to move): moves the elements from a2
// to the end down to a1 (0x1C bytes and a byte each), 0x08BAC45C(destination end, the old end, frame) closes the gap, the vector's end
// (+4) drops by the moved size rounded down to 0x20, and a1 is returned.
GT_FUNCTION(0x08BAC46Cu, func_08BAC46C, Void, (Game &game, u32 vector, u32 destination, u32 first)) {
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(word(game, vector + 4u) - first) >> 5;
    u32 to = destination;
    u32 from = first;
    for (s32 index = 0; index < count; ++index) {
        u32 values[7];
        for (u32 slot = 0u; slot < 7u; ++slot) values[slot] = word(game, from + 4u * slot);
        for (u32 slot = 0u; slot < 7u; ++slot) put(game, to + 4u * slot, values[slot]);
        put8(game, to + 0x1Cu, u8_at(game, from + 0x1Cu));
        from += 0x20u;
        to += 0x20u;
    }
    func_08BAC45C(game, to, word(game, vector + 4u));
    const u32 moved = (first - destination) & ~((1u << 5) - 1u);
    put(game, vector + 4u, word(game, vector + 4u) - moved);
}

GT_FUNCTION(0x08BAC53Cu, func_08BAC53C, Word, (Game &game, u32 begin, u32 end, u32 dest)) {
    // Copies the records of [begin, end) to `dest` — seven words and the byte at +0x1C, 0x20 bytes apart — skipping
    // the stores while `dest` is null; returns the destination after the last record.
    for (u32 source = begin; source != end; source += 0x20u, dest += 0x20u) {
        if (dest == 0u) continue;
        const u32 w0 = word(game, source);
        const u32 w1 = word(game, source + 4u);
        const u32 w2 = word(game, source + 8u);
        const u32 w3 = word(game, source + 0xCu);
        const u32 w4 = word(game, source + 0x10u);
        const u32 w5 = word(game, source + 0x14u);
        const u32 w6 = word(game, source + 0x18u);
        put(game, dest, w0);
        put(game, dest + 4u, w1);
        put(game, dest + 8u, w2);
        put(game, dest + 0xCu, w3);
        put(game, dest + 0x10u, w4);
        put(game, dest + 0x14u, w5);
        put(game, dest + 0x18u, w6);
        put8(game, dest + 0x1Cu, u8_at(game, source + 0x1Cu));
    }
    return dest;
}

// Copies the 0x20-byte entry at a2 (7 words and a byte) into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
GT_FUNCTION(0x08BAC5ACu, func_08BAC5AC, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    u32 answer = 0u;
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[7];
            for (u32 i = 0u; i < 7u; ++i) block[i] = word(game, source + 4u * i);
            for (u32 i = 0u; i < 7u; ++i) put(game, dest + 4u * i, block[i]);
            answer = u8_at(game, source + 0x1Cu);
            put8(game, dest + 0x1Cu, answer);
        }
        dest += 0x20u;
    } while (count != done);
}

GT_FUNCTION(0x08BAC618u, func_08BAC618, Void, (Game &game, u32 begin, u32 end, u32 dest)) {
    // Copies the records of [begin, end) to `dest` — seven words and the byte at +0x1C, 0x20 bytes apart — skipping
    // the stores while `dest` is null; returns the destination after the last record.
    for (u32 source = begin; source != end; source += 0x20u, dest += 0x20u) {
        if (dest == 0u) continue;
        const u32 w0 = word(game, source);
        const u32 w1 = word(game, source + 4u);
        const u32 w2 = word(game, source + 8u);
        const u32 w3 = word(game, source + 0xCu);
        const u32 w4 = word(game, source + 0x10u);
        const u32 w5 = word(game, source + 0x14u);
        const u32 w6 = word(game, source + 0x18u);
        put(game, dest, w0);
        put(game, dest + 4u, w1);
        put(game, dest + 8u, w2);
        put(game, dest + 0xCu, w3);
        put(game, dest + 0x10u, w4);
        put(game, dest + 0x14u, w5);
        put(game, dest + 0x18u, w6);
        put8(game, dest + 0x1Cu, u8_at(game, source + 0x1Cu));
    }
}

// Copies the 0x20-byte entry at a2 (7 words and a byte) into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
GT_FUNCTION(0x08BAC688u, func_08BAC688, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    u32 answer = 0u;
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[7];
            for (u32 i = 0u; i < 7u; ++i) block[i] = word(game, source + 4u * i);
            for (u32 i = 0u; i < 7u; ++i) put(game, dest + 4u * i, block[i]);
            answer = u8_at(game, source + 0x1Cu);
            put8(game, dest + 0x1Cu, answer);
        }
        dest += 0x20u;
    } while (count != done);
}

GT_FUNCTION(0x08BAC6F4u, func_08BAC6F4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC23E0u);
    return 0x08CC23E0u;
}

GT_FUNCTION(0x08BAC704u, func_08BAC704, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC23E0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BACAD4u, func_08BACAD4, Void, (Game &game, u32 a0)) {
    put(game, a0 + 12u, 0u);
    put(game, a0 + 0x0u, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0x8u, 0u);
}

GT_FUNCTION(0x08BACAE8u, func_08BACAE8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF488u);
    return 0x08CBF488u;
}

GT_FUNCTION(0x08BACAF8u, func_08BACAF8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF488u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BACB08u, func_08BACB08, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, 0x08CC22D8u);
    put(game, a0 + 4u, a1);
    put8(game, a0 + 8u, 0u);
}

GT_FUNCTION(0x08BACB20u, func_08BACB20, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BACB30u, func_08BACB30, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BACF28u, func_08BACF28, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BACF38u, func_08BACF38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BACF6Cu, func_08BACF6C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD1F4u, func_08BAD1F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD228u, func_08BAD228, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD238u, func_08BAD238, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD26Cu, func_08BAD26C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD27Cu, func_08BAD27C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD2B0u, func_08BAD2B0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD2C0u, func_08BAD2C0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD2F4u, func_08BAD2F4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD304u, func_08BAD304, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD338u, func_08BAD338, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2408u);
    return 0x08CC2408u;
}

GT_FUNCTION(0x08BAD348u, func_08BAD348, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2408u);
    func_08B64654(game, self);
}

// Deletes a1: its member at +0x28, its base, then the memory.
GT_FUNCTION(0x08BAD358u, func_08BAD358, Void, (Game &game, u32, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (self == 0u) return;
        const u32 member = word(game, self + 0x28u);
        if (member != 0u) func_08B61FC0(game, member);
        put(game, self + 0x28u, 0u);
        func_08B28DC4(game, self);
    }
    func_08B64654(game, self);
}

// 0x08BAD3B0
GT_FUNCTION(0x08BAD3B0u, func_08BAD3B0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75EF8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75EF8u)) != 0u) {
        put(game, 0x08D75F00u, 0x08CC23F0u);
        func_08B64494(game, 0x08D75EF8u);
    }
    return 0x08D75F00u;
}

GT_FUNCTION(0x08BAD428u, func_08BAD428, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2408u);
    return 0x08CC2408u;
}

GT_FUNCTION(0x08BAD438u, func_08BAD438, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2408u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD448u, func_08BAD448, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC24F0u);
    return 0x08CC24F0u;
}

GT_FUNCTION(0x08BAD458u, func_08BAD458, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC24F0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD468u, func_08BAD468, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2548u);
    return 0x08CC2548u;
}

GT_FUNCTION(0x08BAD478u, func_08BAD478, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2548u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD488u, func_08BAD488, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2578u);
    return 0x08CC2578u;
}

GT_FUNCTION(0x08BAD498u, func_08BAD498, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2578u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD4A8u, func_08BAD4A8, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BAD540u, func_08BAD540, Word, (Game &game, u32 self)) {
    return func_0889DE18(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x08BAD548u, func_08BAD548, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2578u);
    return 0x08CC2578u;
}

GT_FUNCTION(0x08BAD558u, func_08BAD558, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2578u);
    func_08B64654(game, self);
}

// Destructor: drops the shared owner (strong count, then weak count) and runs the base destructor.
GT_FUNCTION(0x08BAD568u, func_08BAD568, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 owner = word(game, self + 0xCu);
        put(game, self + 0x0u, 0x08CC2530u);
        if (owner != 0) {
            const u32 uses = word(game, owner + 0x4u);
            put(game, owner + 0x4u, uses - 1u);
            if (uses == 1u) {
                call_pointer(game, word(game, word(game, owner) + 0x8u), {owner});
                const u32 weak = word(game, owner + 0x8u);
                put(game, owner + 0x8u, weak - 1u);
                if (weak == 1u) call_pointer(game, word(game, word(game, owner) + 0xCu), {owner});
            }
        }
        put(game, self + 0x0u, 0x08CC2548u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD6BCu, func_08BAD6BC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC24F0u);
    return 0x08CC24F0u;
}

GT_FUNCTION(0x08BAD6CCu, func_08BAD6CC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC24F0u);
    func_08B64654(game, self);
}

// Deleting destructor: destroys two arrays of four members and a base member.
GT_FUNCTION(0x08BAD6DCu, func_08BAD6DC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        const u32 base = self + 0x3698u;
        const u32 first = self + 0x3720u;
        put(game, self, 0x08CC2460u);
        put(game, self + 0x3698u, 0x08CC2590u);
        put(game, base + 4u, 0x08CC26B4u);
        if (first != 0u) {
            u32 element = self + 0x3770u;
            if (first != element) {
                u32 slot = self + 0x375Cu;
                for (u32 left = 4u; left != 0u; --left) {
                    const u32 table = word(game, slot);
                    element -= 0x14u;
                    const u32 method = word(game, table);
                    call_address(game, method, {element});
                    slot -= 0x14u;
                }
            }
        }
        const u32 second = base + 0x18u;
        if (second != 0u && second != base + 0x88u) {
            u32 element = base + 0x88u;
            u32 slot = base + 0x6Cu;
            for (u32 left = 4u; left != 0u; --left) {
                const u32 table = word(game, slot);
                element -= 0x1Cu;
                const u32 method = word(game, table);
                call_address(game, method, {element});
                slot -= 0x1Cu;
            }
        }
        put(game, base, 0x08CBF428u);
        put(game, base + 4u, 0x08CC16A0u);
        func_0889E9F4(game, self + 4u);
        put(game, self, 0x08CC24F0u);
    }
    func_08B64654(game, self);
}

// 0x08BAD7F0 (a0 = this): the two vtable words 0x08CC2460 (at +0) and 0x08CC2590 / 0x08CC26B4 (at +0x3698), then the 4
// objects at this + 0x375C (stride -0x14) and the 4 at this + 0x3698 + 0x6C (stride -0x1C) are destroyed through their
// first virtual. The block's own words become 0x08CBF428 / 0x08CC16A0, 0x0889E9F4(this + 4) finishes and the vtable at
// +0 becomes 0x08CC24F0, which is v0.
GT_FUNCTION(0x08BAD7F0u, func_08BAD7F0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = self + 0x3698u;  // s4
    put(game, self, 0x08CC2460u);
    put(game, block, 0x08CC2590u);
    put(game, block + 4u, 0x08CC26B4u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = self + 0x375Cu - index * 0x14u;
        call_pointer(game, word(game, word(game, entry)), {entry});
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = block + 0x6Cu - index * 0x1Cu;
        call_pointer(game, word(game, word(game, entry)), {entry});
    }
    put(game, block, 0x08CBF428u);
    put(game, block + 4u, 0x08CC16A0u);
    func_0889E9F4(game, self + 4u);
    put(game, self, 0x08CC24F0u);
    return 0x08CC24F0u;
}

GT_FUNCTION(0x08BAD900u, func_08BAD900, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2760u);
    return 0x08CC2760u;
}

GT_FUNCTION(0x08BAD910u, func_08BAD910, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2760u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD920u, func_08BAD920, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2790u);
    return 0x08CC2790u;
}

GT_FUNCTION(0x08BAD930u, func_08BAD930, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2790u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAD940u, func_08BAD940, Word, (Game &game, u32 a0)) {
    return func_0889FDB4(game, a0 + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BAD948u, func_08BAD948, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0889FDC4(game, a0 + 0xFFFFFFFCu, a1);
}

// 0x08BAD950: writes the three floats at source into the object word(self) reads, re-reading that word per element
// (v0 = v1 = the last re-read, f0 = the last float).
GT_FUNCTION(0x08BAD950u, func_08BAD950, Void, (Game &game, u32 self, u32 source)) {
    const float x = float_at(game, source);
    put(game, word(game, self), bits_of(x));
    const float y = float_at(game, source + 4u);
    const u32 dest2 = word(game, self);
    put(game, dest2 + 4u, bits_of(y));
    const float z = float_at(game, source + 8u);
    const u32 dest3 = word(game, self);
    put(game, dest3 + 8u, bits_of(z));
}

// Copies four floats from a1 into the object pointed to by *a0 (re-reading *a0 for each element); v0 = *a0.
GT_FUNCTION(0x08BAD978u, func_08BAD978, Void, (Game &game, u32 a0, u32 src)) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        put(game, word(game, a0) + offset, bits_of(float_at(game, src + offset)));
    }
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAD9ACu, func_08BAD9AC, Void, (Game &game, u32 a0)) {
    func_08BAD9B4(game, a0 - 4u);
}

// Deleting destructor (this is 4 bytes into the object): destroys two arrays of four members.
GT_FUNCTION(0x08BAD9B4u, func_08BAD9B4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        const u32 first = self + 0x88u;
        put(game, self, 0x08CC2590u);
        put(game, self + 4u, 0x08CC26B4u);
        if (first != 0u) {
            u32 element = self + 0xD8u;
            if (first != element) {
                u32 slot = self + 0xC4u;
                for (u32 left = 4u; left != 0u; --left) {
                    const u32 table = word(game, slot);
                    element -= 0x14u;
                    const u32 method = word(game, table);
                    call_address(game, method, {element});
                    slot -= 0x14u;
                }
            }
        }
        const u32 second = self + 0x18u;
        if (second != 0u && second != first) {
            u32 element = first;
            u32 slot = self + 0x6Cu;
            for (u32 left = 4u; left != 0u; --left) {
                const u32 table = word(game, slot);
                element -= 0x1Cu;
                const u32 method = word(game, table);
                call_address(game, method, {element});
                slot -= 0x1Cu;
            }
        }
        put(game, self + 4u, 0x08CC16A0u);
        put(game, self, 0x08CBF428u);
    }
    func_08B64654(game, self);
}

// func_08BADAA8(p*, v4): **p = v4, one float at a time, reading *p again for each store.
GT_FUNCTION(0x08BADAA8u, func_08BADAA8, Void, (Game &game, u32 a0, u32 a1)) {
    for (u32 i = 0; i < 4u; ++i) {
        const u32 value = word(game, a1 + 4u * i);
        put(game, word(game, a0) + 4u * i, value);
    }
}

// func_08BADADC(p*, v3): **p = v3, one float at a time, reading *p again for each store.
GT_FUNCTION(0x08BADADCu, func_08BADADC, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 target = word(game, a0);
    put(game, target, word(game, a1));
    target = word(game, a0);
    put(game, target + 4u, word(game, a1 + 4u));
    target = word(game, a0);
    result = target;
    put(game, target + 8u, word(game, a1 + 8u));
    return result;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BADB04u, func_08BADB04, Word, (Game &game, u32 a0)) {
    return func_08BADB0C(game, a0 - 4u);
}

// Destructor (this is 4 bytes into the object): destroys two arrays of four members.
GT_FUNCTION(0x08BADB0Cu, func_08BADB0C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 first = self + 0x88u;
    put(game, self, 0x08CC2590u);
    put(game, self + 4u, 0x08CC26B4u);
    if (first != 0u) {
        u32 element = self + 0xD8u;
        if (first != element) {
            u32 slot = self + 0xC4u;
            for (u32 left = 4u; left != 0u; --left) {
                const u32 table = word(game, slot);
                element -= 0x14u;
                const u32 method = word(game, table);
                low_word_before(game, table); call_address(game, method, {element});
                slot -= 0x14u;
            }
        }
    }
    const u32 second = self + 0x18u;
    if (second != 0u && second != first) {
        u32 element = first;
        u32 slot = self + 0x6Cu;
        for (u32 left = 4u; left != 0u; --left) {
            const u32 table = word(game, slot);
            element -= 0x1Cu;
            const u32 method = word(game, table);
            low_word_before(game, table); call_address(game, method, {element});
            slot -= 0x1Cu;
        }
    }
    put(game, self, 0x08CBF428u);
    put(game, self + 4u, 0x08CC16A0u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x08BADBFCu, func_08BADBFC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADC0Cu, func_08BADC0C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x08BADC1Cu, func_08BADC1C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x08BADC2Cu, func_08BADC2C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADC3Cu, func_08BADC3C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC28F8u);
    return 0x08CC28F8u;
}

GT_FUNCTION(0x08BADC4Cu, func_08BADC4C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC28F8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADC5Cu, func_08BADC5C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC64u, func_08BADC64, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC6Cu, func_08BADC6C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADC74u, func_08BADC74, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC7Cu, func_08BADC7C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC84u, func_08BADC84, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC8Cu, func_08BADC8C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC94u, func_08BADC94, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC9Cu, func_08BADC9C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCA4u, func_08BADCA4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCACu, func_08BADCAC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCB4u, func_08BADCB4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCBCu, func_08BADCBC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCC4u, func_08BADCC4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCCCu, func_08BADCCC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCD4u, func_08BADCD4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCDCu, func_08BADCDC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCE4u, func_08BADCE4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCECu, func_08BADCEC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCF4u, func_08BADCF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCFCu, func_08BADCFC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD04u, func_08BADD04, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADD0Cu, func_08BADD0C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADD14u, func_08BADD14, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD1Cu, func_08BADD1C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD24u, func_08BADD24, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD2Cu, func_08BADD2C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC28E0u);
    return 0x08CC28E0u;
}

GT_FUNCTION(0x08BADD3Cu, func_08BADD3C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC28E0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADD4Cu, func_08BADD4C, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 24u, value);
}

GT_FUNCTION(0x08BADD54u, func_08BADD54, Word, (Game &game, u32 self)) {
    return word(game, self + 28u);
}

GT_FUNCTION(0x08BADD5Cu, func_08BADD5C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2990u);
    return 0x08CC2990u;
}

GT_FUNCTION(0x08BADD6Cu, func_08BADD6C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2990u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADD7Cu, func_08BADD7C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD84u, func_08BADD84, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADD8Cu, func_08BADD8C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_088A1538(game, a0 + 0xFFFFFFFCu, a1, a2);
}

GT_FUNCTION(0x08BADD94u, func_08BADD94, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC28C8u);
    return 0x08CC28C8u;
}

GT_FUNCTION(0x08BADDA4u, func_08BADDA4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC28C8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADDB4u, func_08BADDB4, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BADE4Cu, func_08BADE4C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC28C8u);
    return 0x08CC28C8u;
}

GT_FUNCTION(0x08BADE5Cu, func_08BADE5C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC28C8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADE6Cu, func_08BADE6C, Void, (Game &game, u32 a0)) {
    func_088A34BC(game, a0 + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BADE74u, func_08BADE74, Word, (Game &game, u32 a0)) {
    return func_088A3544(game, a0 + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BADE7Cu, func_08BADE7C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2AD8u);
    return 0x08CC2AD8u;
}

GT_FUNCTION(0x08BADE8Cu, func_08BADE8C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2AD8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADE9Cu, func_08BADE9C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2AE8u);
    return 0x08CC2AE8u;
}

GT_FUNCTION(0x08BADEACu, func_08BADEAC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2AE8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADEBCu, func_08BADEBC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADEC4u, func_08BADEC4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADECCu, func_08BADECC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADED4u, func_08BADED4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADEDCu, func_08BADEDC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADEE4u, func_08BADEE4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADEECu, func_08BADEEC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADEF4u, func_08BADEF4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADEFCu, func_08BADEFC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF24u, func_08BADF24, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF2Cu, func_08BADF2C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADF34u, func_08BADF34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF3Cu, func_08BADF3C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF44u, func_08BADF44, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF4Cu, func_08BADF4C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF54u, func_08BADF54, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF5Cu, func_08BADF5C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF64u, func_08BADF64, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF6Cu, func_08BADF6C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BADF74u, func_08BADF74, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADF7Cu, func_08BADF7C, Float, (Game &)) {
    return 0.0f;
}

// Clears the words the second and third arguments point at.
GT_FUNCTION(0x08BADF84u, func_08BADF84, Void, (Game &game, u32, u32 a1, u32 a2)) {
    put(game, a1, 0x0u);
    put(game, a2, 0x0u);
}

GT_FUNCTION(0x08BADF90u, func_08BADF90, Void, (Game &)) {
}

GT_FUNCTION(0x08BADF98u, func_08BADF98, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADFA0u, func_08BADFA0, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADFA8u, func_08BADFA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADFB0u, func_08BADFB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADFB8u, func_08BADFB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADFC0u, func_08BADFC0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BADFC8u, func_08BADFC8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BADFD0u, func_08BADFD0, Void, (Game &)) {
}

GT_FUNCTION(0x08BADFD8u, func_08BADFD8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2AB0u);
    return 0x08CC2AB0u;
}

GT_FUNCTION(0x08BADFE8u, func_08BADFE8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2AB0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BADFF8u, func_08BADFF8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2A98u);
    return 0x08CC2A98u;
}

GT_FUNCTION(0x08BAE008u, func_08BAE008, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2A98u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAE018u, func_08BAE018, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2AD8u);
    return 0x08CC2AD8u;
}

GT_FUNCTION(0x08BAE028u, func_08BAE028, Word, (Game &, u32 self)) {
    return self + 32u;
}

GT_FUNCTION(0x08BAE030u, func_08BAE030, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BAE038u, func_08BAE038, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 24u, value);
}

GT_FUNCTION(0x08BAE040u, func_08BAE040, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 616u, value);
}

GT_FUNCTION(0x08BAE048u, func_08BAE048, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x18u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08BAE054u, func_08BAE054, Word, (Game &, u32 self)) {
    return self + 632u;
}

GT_FUNCTION(0x08BAE05Cu, func_08BAE05C, Word, (Game &game, u32 a0)) {
    const u32 next_a0 = a0 + (8u);
    {
                  Frame frame(game, 0x10u);
                  {
                      const u32 result = func_088A6C54(game, next_a0);
                      return result;
                  }
              }
}

GT_FUNCTION(0x08BAE078u, func_08BAE078, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x1Cu;
}

// Constructor: clears the fields and sets 50.0 at +0x18.
GT_FUNCTION(0x08BAE088u, func_08BAE088, Word, (Game &game, u32 self)) {
    put(game, self, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x10u, 0u);
    put_float(game, self + 0x18u, 50.0f);
    put(game, self + 0x1Cu, 0u);
    return self;
}

GT_FUNCTION(0x08BAE0BCu, func_08BAE0BC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2AD8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAE0CCu, func_08BAE0CC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC2BE8u);
    {
        Frame frame(game, 0x10u);
        func_088A532C(game, self);
    }
    return func_08B2B188(game, self);
}

GT_FUNCTION(0x08BAE100u, func_08BAE100, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2C18u);
    return 0x08CC2C18u;
}

GT_FUNCTION(0x08BAE110u, func_08BAE110, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2C18u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAE120u, func_08BAE120, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BAE1B8u, func_08BAE1B8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2BE8u);
    func_088A532C(game, self);
}

GT_FUNCTION(0x08BAE1C8u, func_08BAE1C8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2C18u);
    return 0x08CC2C18u;
}

GT_FUNCTION(0x08BAE1D8u, func_08BAE1D8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2C18u);
    func_08B64654(game, self);
}

// Allocates and constructs a 0x4D8-byte object from a0.
GT_FUNCTION(0x08BAE1E8u, func_08BAE1E8, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08B2B3EC(game, 0x4D8u);
    func_088A73E4(game, object);
    put(game, object, 0x08CC2BE8u);
    func_088A5450(game, object, source);
    return object;
}

GT_FUNCTION(0x08BAE240u, func_08BAE240, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08BAE248u, func_08BAE248, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08BAE250u, func_08BAE250, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08BAE264u, func_08BAE264, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08BAE278u, func_08BAE278, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08BAE28Cu, func_08BAE28C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BAE294u, func_08BAE294, Void, (Game &game, u32 a0, u32 a1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a1);
    put(game, a0, bits_of(kept_f1));
    kept_f0 = float_at(game, a1 + 4u);
    put(game, a0 + 4u, bits_of(kept_f0));
    kept_f1 = float_at(game, a1 + 8u);
    put(game, a0 + 8u, bits_of(kept_f1));
}

// func_08BAE2B0(out, a, b): out = a x b (cross product), stored z, x, y; every load comes before the stores.
GT_FUNCTION(0x08BAE2B0u, func_08BAE2B0, Void, (Game &game, u32 out, u32 a, u32 b)) {
    float kept_f0 = 0.0f;
    float kept_f7 = 0.0f;
    float kept_f4 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const float bx = float_at(game, b), ax = float_at(game, a), ay = float_at(game, a + 4u), bz = float_at(game, b + 8u);
    const float az = float_at(game, a + 8u), by = float_at(game, b + 4u);
    kept_f7 = hot::psp_mul(ay, bx);
    kept_f4 = hot::psp_mul(az, bx);
    kept_f0 = hot::psp_mul(by, ax);
    kept_f1 = hot::psp_mul(ay, bz);
    kept_f3 = hot::psp_mul(bz, ax);
    kept_f2 = hot::psp_mul(az, by);
    kept_f0 = kept_f0 - kept_f7;
    kept_f4 = kept_f4 - kept_f3;
    kept_f1 = kept_f1 - kept_f2;
    put_float(game, out + 8u, kept_f0);
    put_float(game, out, kept_f1);
    put_float(game, out + 4u, kept_f4);
}

// func_08BAE2FC(d3, a3, b3): d = a + b.
GT_FUNCTION(0x08BAE2FCu, func_08BAE2FC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 3u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) + float_at(game, a2 + 4u * i));
}

// Subtracts the three floats at a1 from those at a0 in place: a0[i] -= a1[i].
GT_FUNCTION(0x08BAE330u, func_08BAE330, Void, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        put(game, dst + offset, bits_of(float_at(game, dst + offset) - float_at(game, src + offset)));
    }
}

GT_FUNCTION(0x08BAE38Cu, func_08BAE38C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, float f0, float f1, float f2)) {
    return func_088A7CE8(game, a0 + 0xFFFFFFFCu, a1, a2, a3, f0, f1, f2);
}

GT_FUNCTION(0x08BAE394u, func_08BAE394, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, float f0, float f1, float f2)) {
    return func_088A7F1C(game, a0 + 0xFFFFFFFCu, a1, a2, a3, a4, a5, f0, f1, f2);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAE39Cu, func_08BAE39C, Void, (Game &game, u32 a0)) {
    func_08BAE3A4(game, a0 - 4u);
}

GT_FUNCTION(0x08BAE3A4u, func_08BAE3A4, Void, (Game &game, u32 self)) {
    // Destructor entered through the second base (a0 - 4): releases the two ranges and their buffers.
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC2C30u);
    put(game, self + 4u, 0x08CC2C4Cu);
    func_088A8420(game, self);
    func_08BAE078(game, word(game, self + 0x20u), word(game, self + 0x24u));
    const u32 second = word(game, self + 0x20u);
    if (second != 0u) gt_libc_free(game, second);
    func_08BAC238(game, word(game, self + 0x14u), word(game, self + 0x18u));
    const u32 first = word(game, self + 0x14u);
    if (first != 0u) gt_libc_free(game, first);
    put(game, self + 4u, 0x08CC2A98u);
    put(game, self, 0x08CC2AB0u);
    func_08B64654(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAE448u, func_08BAE448, Void, (Game &game, u32 a0)) {
    func_08BAE450(game, a0 - 4u);
}

GT_FUNCTION(0x08BAE450u, func_08BAE450, Void, (Game &game, u32 self)) {
    // Destructor entered through the second base (a0 - 4): releases the two ranges and their buffers.
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC2C30u);
    put(game, self + 4u, 0x08CC2C4Cu);
    func_088A8420(game, self);
    func_08BAE078(game, word(game, self + 0x20u), word(game, self + 0x24u));
    const u32 second = word(game, self + 0x20u);
    if (second != 0u) gt_libc_free(game, second);
    func_08BAC238(game, word(game, self + 0x14u), word(game, self + 0x18u));
    const u32 first = word(game, self + 0x14u);
    if (first != 0u) gt_libc_free(game, first);
    put(game, self, 0x08CC2AB0u);
    put(game, self + 4u, 0x08CC2A98u);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08BAE4ECu, func_08BAE4EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    put(game, self + 0x14u, 0x08CC2760u);
    func_08B64654(game, self);
}

// Installs both vtables.
GT_FUNCTION(0x08BAE508u, func_08BAE508, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    put(game, self + 0x14u, 0x08CC2760u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x08BAE524u, func_08BAE524, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2760u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAE534u, func_08BAE534, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2790u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAE544u, func_08BAE544, Word, (Game &game, u32 a0)) {
    return func_088A9B30(game, a0 + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BAE54Cu, func_08BAE54C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088A9B3C(game, a0 + 0xFFFFFFFCu, a1);
}

GT_FUNCTION(0x08BAE554u, func_08BAE554, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2760u);
    return 0x08CC2760u;
}

GT_FUNCTION(0x08BAE564u, func_08BAE564, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2790u);
    return 0x08CC2790u;
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08BAE574u, func_08BAE574, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    put(game, self + 0xCu, 0x08CC2760u);
    func_08B64654(game, self);
}

// Thunk that tail-calls 0x08BAE598 with a0 - 4.
GT_FUNCTION(0x08BAE590u, func_08BAE590, Void, (Game &game, u32 a0)) {
    static_cast<void>(game.rt);
    func_08BAE598(game, a0 - 0x4u);
}

// Installs both vtables.
GT_FUNCTION(0x08BAE688u, func_08BAE688, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    put(game, self + 0xCu, 0x08CC2760u);
    return 0x08CBF428u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAE6A4u, func_08BAE6A4, Void, (Game &game, u32 a0)) {
    func_08BAE6AC(game, a0 - 4u);
}

// Destructor of a game object at a0: sets its two vtable pointers, tears down the 4 entries of the
// array at +0x114 (object pointers whose first word is a virtual function) and the 4 entries at
// +0x84 (pointers to objects at +0x114), resets the vtable pointers, then tail-calls func_08B64654.
GT_FUNCTION(0x08BAE6ACu, func_08BAE6AC, Void, (Game &game, u32 self)) {
    {
        const Frame frame(game, 0x20);
        put(game, self + 0x0, 0x08CC2CB8u);
        put(game, self + 0x4, 0x08CC2DDCu);
        // The destructor of each element, from the last one back: the first virtual of its table.
        const auto destroy_elements = [&](u32 first, u32 end, u32 size) {
            if (first == 0u) return;
            for (u32 element = end; element != first;) {
                element -= size;
                call_address(game, word(game, word(game, element)), {element});
            }
        };
        destroy_elements(self + 0x114, self + 0x144, 0xC);
        destroy_elements(self + 0xA4, self + 0x114, 0x1C);
        put(game, self + 0x4, 0x08CC16A0u);
        put(game, self + 0x0, 0x08CBF428u);
    }
    func_08B64654(game, self);
}

// func_08BAE7A0(out, x, y, z): out[0] = (float) of the 32-bit integer stored at x, out[1] = (float) of the one at y, out[2] = (float) of the one at z.
// Branches: none (a straight line).
GT_FUNCTION(0x08BAE7A0u, func_08BAE7A0, Void, (Game &game, u32 out, u32 x, u32 y, u32 z)) {
    float kept_f0 = 0.0f;
    put_float(game, out, static_cast<float>(signed_of(word(game, x))));
    put_float(game, out + 4u, static_cast<float>(signed_of(word(game, y))));
    const u32 last = word(game, z);
    kept_f0 = static_cast<float>(signed_of(last));
    put_float(game, out + 8u, kept_f0);
}

// func_08BAE7C8(a3, b3*) -> the same, with b behind a pointer.
GT_FUNCTION(0x08BAE7C8u, func_08BAE7C8, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 b = word(game, a1);
    float sum = hot::psp_mul(float_at(game, a0), float_at(game, b)) + 0.0f;
    sum = sum + hot::psp_mul(float_at(game, a0 + 4u), float_at(game, b + 4u));
    return sum + hot::psp_mul(float_at(game, a0 + 8u), float_at(game, b + 8u));
}

GT_FUNCTION(0x08BAE804u, func_08BAE804, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2EC0u);
    return 0x08CC2EC0u;
}

GT_FUNCTION(0x08BAE814u, func_08BAE814, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2EC0u);
    func_08B64654(game, self);
}

// func_08BAE824(d4, s4): d = s.
GT_FUNCTION(0x08BAE824u, func_08BAE824, Void, (Game &game, u32 a0, u32 a1)) {
    for (u32 i = 0; i < 4u; ++i) put(game, a0 + 4u * i, word(game, a1 + 4u * i));
}

GT_FUNCTION(0x08BAE8C0u, func_08BAE8C0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2EC0u);
    return 0x08CC2EC0u;
}

GT_FUNCTION(0x08BAE8D0u, func_08BAE8D0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2EC0u);
    func_08B64654(game, self);
}

// Deleting destructor: drops the six shared references and the member at +0x20, then frees the object (the second argument).
GT_FUNCTION(0x08BAE8E0u, func_08BAE8E0, Void, (Game &game, u32, u32 object)) {
    {
        Frame frame(game, 0x10);
        if (object == 0u) return;
        release_block(game, word(game, object + 0x58u));
        release_block(game, word(game, object + 0x50u));
        func_08B28DC4(game, object + 0x20u);
        release_block(game, word(game, object + 0x1Cu));
        release_block(game, word(game, object + 0x14u));
        release_block(game, word(game, object + 0xCu));
        release_block(game, word(game, object + 4u));
    }
    func_08B64654(game, object);
}

GT_FUNCTION(0x08BAEBACu, func_08BAEBAC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2F48u);
    return 0x08CC2F48u;
}

GT_FUNCTION(0x08BAEBBCu, func_08BAEBBC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2F48u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAEBCCu, func_08BAEBCC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBD4u, func_08BAEBD4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBDCu, func_08BAEBDC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBE4u, func_08BAEBE4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBECu, func_08BAEBEC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BAEBF4u, func_08BAEBF4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBFCu, func_08BAEBFC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEC04u, func_08BAEC04, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2158u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BAEC14u, func_08BAEC14, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2158u);
    return 0x08CC2158u;
}

GT_FUNCTION(0x08BAEC24u, func_08BAEC24, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC3000u);
    return 0x08CC3000u;
}

GT_FUNCTION(0x08BAEC34u, func_08BAEC34, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3000u);
    func_08B64654(game, self);
}

// Installs the two callbacks of the object and of the target at +8.
GT_FUNCTION(0x08BAEC44u, func_08BAEC44, Word, (Game &game, u32 self)) {
    const u32 target = word(game, self + 0x8u);
    put(game, self + 0x10u, 0x08BAF170u);
    put(game, self + 0x14u, self);
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BAF064u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BAF064u;
}

GT_FUNCTION(0x08BAEC74u, func_08BAEC74, Word, (Game &)) {
    return 0x08BAF588u;
}

// Release a shared pointer (35 instructions): s = this[0]; a null s leaves v0 alone. The counter at s + 4 is decremented (ll / sc, one thread: a plain load and
// store), v0 = 1; when it was 1 the virtual slot +8 of s runs on s, then the counter at s + 8 is decremented the same way (v0 = 1) and, when it was 1, the
// virtual slot +0xC runs on s as a tail call (v0 = the vtable, v1 = s + 8).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null s (the `beqz` lands on the epilogue with v0 untouched; its delay slot only sets
// v1 = 4) and a weak counter of 1 (the final tail call: v0 = the vtable word loaded, v1 = s + 8, t9 = slot 0xC, a0 = s, then the jump with the stack released in its delay slot).
GT_FUNCTION(0x08BAEC80u, func_08BAEC80, Void, (Game &game, u32 self)) {
    const u32 shared = word(game, self);
    if (shared == 0u) {
        return;
    }
    {
        Frame frame(game, 0x10u);
        const u32 strong = word(game, shared + 4u);
        put(game, shared + 4u, strong - 1u);
        if (strong != 1u) return;
        call_address(game, word(game, word(game, shared) + 8u), {shared});
        const u32 weak = word(game, shared + 8u);
        put(game, shared + 8u, weak - 1u);
        if (weak != 1u) return;
    }
    const u32 vtable = word(game, shared);
    call_address(game, word(game, vtable + 0xCu), {shared});
}

// func_XXXXXXXX (fields_tail): see fields_tail (offset of a1, target, offset of a0).
GT_FUNCTION(0x08BAED0Cu, func_08BAED0C, Word, (Game &game, u32 self)) {
    const u32 first = word(game, self + 0x0000000Cu);
    const u32 second = word(game, self + 0x00000010u);
    return func_0896264C(game, second, first);
}

// Installs (a1 set) or removes the two callbacks of the object at +8.
GT_FUNCTION(0x08BAEF34u, func_08BAEF34, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    const u32 target = word(game, self + 8u);
    if (enable != 0u) {
        put(game, target + 0x6Cu, 0x08BAF270u);
        put(game, target + 0x74u, 0x08BAF064u);
        put(game, target + 0x70u, self);
        put(game, target + 0x78u, self);
        return target;
    }
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BAF064u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BAF064u;
}

// Constructors that only set a vtable: func_08BAEF88 (0x08CBF488), func_08AF20E8 (0x08CBFE70), func_0887E1E0 (0x08CBF908, then
// +8 and +4 cleared).
GT_FUNCTION(0x08BAEF88u, func_08BAEF88, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF488u);
    return 0x08CBF488u;
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BAF680u, func_08BAF680, Void, (Game &game, u32 out, u32 source)) {
    const u32 control = word(game, source + 0x24u);
    put(game, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(game, control + 4u);
            if (uses == 0u) break;
            if (word(game, control + 4u) == uses) {
                put(game, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(game, source + 0x20u);
    put(game, out, object);
}

// Assigns a shared pair to self: when pair is null it clears the pair and releases the old control block;
// otherwise it retains the new block, releases the old one and stores the new block at self+0x2C.
GT_FUNCTION(0x08BAF6D4u, func_08BAF6D4, Void, (Game &game, u32 self, u32 pair)) {
    Frame frame(game, 0x10u);
    if (pair == 0u) {
        const u32 holder = word(game, self + 0x2Cu);
        put(game, self + 0x28u, 0u);
        put(game, self + 0x2Cu, 0u);
        if (holder == 0u) return;
        if (!count_down(game, holder + 4u)) return;
        call_virtual(game, holder, 8u, {holder});
        if (!count_down(game, holder + 8u)) return;
        frame.close();
        call_virtual(game, holder, 0xCu, {holder});
        return;
    }
    const u32 value = word(game, pair);
    const u32 old_holder = word(game, self + 0x2Cu);
    put(game, self + 0x28u, value);
    const u32 new_holder = word(game, pair + 4u);
    if (new_holder == old_holder) return;
    if (new_holder != 0u) count_up(game, new_holder + 4u);
    const u32 current = word(game, self + 0x2Cu);
    if (current != 0u) {
        if (!count_down(game, current + 4u)) {
            put(game, self + 0x2Cu, new_holder);
            return;
        }
        call_virtual(game, current, 8u, {current});
        if (!count_down(game, current + 8u)) {
            put(game, self + 0x2Cu, new_holder);
            return;
        }
        call_virtual(game, current, 0xCu, {current});
    }
    put(game, self + 0x2Cu, new_holder);
}

// func_08BAFF30(this): p = *this; unless p - 12 is the shared empty buffer 0x08D75298 (then v0 = that address): when the count p[-1] is
// positive, func_08B943A0(this, 0, 0, 0, t0 = p) runs and p is read again; then p[-1] = -1 (v0 = -1).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): p - 12 == 0x08D75298 (beq to the epilogue: v0 is the address left in v0 by the addiu before the branch, the delay slot only saves ra) and a positive count (the call; blez skips it, its delay slot a3 = 0 runs on both paths, and p is read again after the call).
GT_FUNCTION(0x08BAFF30u, func_08BAFF30, Void, (Game &game, u32 self)) {
    constexpr u32 kEmpty = 0x08D75298u;
    u32 p = word(game, self);
    if (p - 12u == kEmpty) {
        return;
    }
    if (static_cast<s32>(word(game, p - 4u)) > 0) {
        Frame frame(game, 0x10u);
        (void)func_08B943A0(game, self, 0u, 0u, 0u);
        p = word(game, self);
    }
    put(game, p - 4u, 0xFFFFFFFFu);
}

} // namespace gt::game
