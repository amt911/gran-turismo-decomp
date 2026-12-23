// Structured rewrites of functions from 088EF554 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EF554 {

using namespace gt::game::structured;

namespace {

// Stores `value` at `address` as a byte-swapped (big-endian) halfword and returns the swapped register, as `wsbh` + `sh`.
static void put_swapped_327(Runtime &rt, AllegrexContext &ctx, u32 address, u32 value) {
    const u32 swapped = ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
    put16(rt, address, swapped);
    give(ctx, swapped);
}

// The teardown two destructors share: frees the buffers at +0xDC and +0xD4, hands +0xCC back to the owner at +0xD0
// (its virtual slot 0), finishes the member at +0xBC and leaves the base vtable.
static void release_members_327(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 first = word(rt, object + 0xDCu);
    put(rt, object, 0x08CC3A50u);
    if (first != 0u) call(rt, ctx, 0x08B61FC0u, {first});
    put(rt, object + 0xE0u, 0u);
    const u32 second = word(rt, object + 0xD4u);
    put(rt, object + 0xDCu, 0u);
    if (second != 0u) call(rt, ctx, 0x08B61FC0u, {second});
    put(rt, object + 0xD8u, 0u);
    put(rt, object + 0xD4u, 0u);
    const u32 owner = word(rt, object + 0xD0u);
    if (owner != 0u) {
        call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0xCCu)});
        put(rt, object + 0xD0u, 0u);
        put(rt, object + 0xCCu, 0u);
    }
    call(rt, ctx, 0x088AFB14u, {object + 0xBCu});
    put(rt, object, 0x08CC3AA8u);
}

} // namespace

// Sets the byte at object+0x92, then for field `index` (below 0x33) and a non-negative `value`: clamps the value to the
// limits at 0x08C89F6C[index] and stores it in that field, as a byte or a big-endian halfword (jump table 0x08C8A120).
void func_088EF554(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const s32 value = signed_of(argument(ctx, 2));
    put8(rt, object + 0x92u, 1u);
    if (index >= 0x33u) {
        give(ctx, 1u);
        return;
    }
    if (value < 0) {
        give(ctx, 0x08C90000u);  // the upper half of the limits' address, loaded in the delay slot
        return;
    }
    const u32 limits = 0x08C89F6Cu + index * 8u;
    const s32 low = s32_at(rt, limits);
    const s32 high = s32_at(rt, limits + 4u);
    const s32 raised = value > low ? value : low;
    const u32 clamped = static_cast<u32>(high < raised ? high : raised);
    const u32 handler = word(rt, 0x08C8A120u + index * 4u);
    give(ctx, handler);
    switch (handler) {
    case 0x088EF5A8u: put8(rt, object + 0xAu, clamped); break;
    case 0x088EF5B0u: put8(rt, object + 0xBu, clamped); break;
    case 0x088EF5B8u: put_swapped_327(rt, ctx, object + 0xCu, clamped); break;
    case 0x088EF5C8u: put_swapped_327(rt, ctx, object + 0xEu, clamped); break;
    case 0x088EF5D8u: put8(rt, object + 0x10u, clamped); break;
    case 0x088EF5E0u: put8(rt, object + 0x11u, clamped); break;
    case 0x088EF5E8u: put_swapped_327(rt, ctx, object + 0x12u, clamped); break;
    case 0x088EF5F8u: put_swapped_327(rt, ctx, object + 0x14u, clamped); break;
    case 0x088EF608u: put8(rt, object + 0x16u, clamped); break;
    case 0x088EF610u: put8(rt, object + 0x17u, clamped); break;
    case 0x088EF618u: put_swapped_327(rt, ctx, object + 0x18u, clamped); break;
    case 0x088EF628u: put_swapped_327(rt, ctx, object + 0x1Au, clamped); break;
    case 0x088EF638u: put8(rt, object + 0x6Cu, clamped); break;
    case 0x088EF640u: put8(rt, object + 0x6Du, clamped); break;
    case 0x088EF648u: put_swapped_327(rt, ctx, object + 0x6Eu, clamped); break;
    case 0x088EF658u: put_swapped_327(rt, ctx, object + 0x70u, clamped); break;
    case 0x088EF668u: put8(rt, object + 0x1Cu, clamped); break;
    case 0x088EF670u: put8(rt, object + 0x1Du, clamped); break;
    case 0x088EF678u: put8(rt, object + 0x9u, clamped); break;
    case 0x088EF680u: put8(rt, object + 0x8u, clamped); break;
    case 0x088EF688u: put8(rt, object + 0x4u, clamped); break;
    case 0x088EF690u: put8(rt, object + 0x5u, clamped); break;
    case 0x088EF698u: put_swapped_327(rt, ctx, object + 0x6u, clamped); break;
    case 0x088EF6A8u: put8(rt, object + 0x1u, clamped); break;
    case 0x088EF6B0u: put_swapped_327(rt, ctx, object + 0x2u, clamped); break;
    case 0x088EF6C0u: put8(rt, object + 0x7Au, clamped); break;
    case 0x088EF6C8u: put8(rt, object + 0x7Bu, clamped); break;
    case 0x088EF6D0u: put8(rt, object + 0x1Eu, clamped); break;
    case 0x088EF6D8u: put8(rt, object + 0x1Fu, clamped); break;
    case 0x088EF6E0u: put8(rt, object + 0x20u, clamped); break;
    case 0x088EF6E8u: put_swapped_327(rt, ctx, object + 0x66u, clamped); break;
    case 0x088EF6F8u: put8(rt, object + 0x68u, clamped); break;
    case 0x088EF700u: put8(rt, object + 0x6Bu, clamped); break;
    case 0x088EF708u: put8(rt, object + 0x69u, clamped); break;
    case 0x088EF710u: put8(rt, object + 0x6Au, clamped); break;
    case 0x088EF718u: put8(rt, object + 0x73u, clamped); break;
    case 0x088EF720u: put8(rt, object + 0x72u, clamped); break;
    case 0x088EF728u: put_swapped_327(rt, ctx, object + 0x74u, clamped); break;
    case 0x088EF738u: put_swapped_327(rt, ctx, object + 0x76u, clamped); break;
    case 0x088EF748u: put_swapped_327(rt, ctx, object + 0x7Cu, clamped); break;
    case 0x088EF758u: put8(rt, object + 0x78u, clamped); break;
    case 0x088EF760u: put8(rt, object + 0x21u, clamped); break;
    case 0x088EF768u: put8(rt, object + 0x64u, clamped); break;
    case 0x088EF770u: put8(rt, object + 0x65u, clamped); break;
    case 0x088EF778u: put8(rt, object + 0x22u, clamped); break;
    case 0x088EF780u: put8(rt, object + 0x23u, clamped); break;
    case 0x088EF788u: put8(rt, object + 0x79u, clamped); break;
    case 0x088EF790u: put8(rt, object + 0x7Eu, clamped); break;
    case 0x088EF798u: put8(rt, object + 0x7Fu, clamped); break;
    case 0x088EF7A0u: put8(rt, object + 0x80u, clamped); break;
    case 0x088EF7A8u: put8(rt, object + 0x81u, clamped); break;
    default: break;  // the shared exit: nothing stored
    }
}

// Size of a block: the two sizes from 0x088F0FF8 and 0x088F0ED8 plus 0x18, rounded down to 16.
void func_088EF8C4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call(rt, ctx, 0x088F0FF8u);
    const u32 second = call(rt, ctx, 0x088F0ED8u);
    give(ctx, (first + second + 0x18u) & ~0xFu);
}

// Destructor of `object`: releases its members and continues in 0x08B64654.
void func_088EF93C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        release_members_327(rt, ctx, object);
        give(ctx, 0x08CC3AA8u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Removes entry `index` of the list at object+0xDC: 0x08BB8A64 erases it, the freed last slot gets -1, the flag byte
// of the index is cleared and 0x088EFC00 is told. An index outside the list does nothing.
void func_088EFC74(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 index_slot = frame.at(0u);
    put(rt, index_slot, index);
    if (signed_of(index) < 0) return;
    if (signed_of(index) >= s32_at(rt, object + 0xE0u)) {
        give(ctx, 0u);
        return;
    }
    const u32 last = call(rt, ctx, 0x08BB8A64u, {word(rt, object + 0xDCu), word(rt, object + 0xE4u), index_slot});
    put(rt, object + 0xE4u, last);
    const u32 length = word(rt, object + 0xE0u);
    const u32 end = word(rt, object + 0xDCu) + length * 2u;
    if (last != end) put16(rt, last, 0xFFFFFFFFu);
    const u32 flag = word(rt, object + 0xD4u) + word(rt, index_slot);
    put8(rt, flag, 0u);
    give(ctx, flag);
    call(rt, ctx, 0x088EFC00u, {object, word(rt, index_slot)});
}

// Destructor of `object` without the base step: releases its members.
void func_088F0AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    release_members_327(rt, ctx, object);
    give(ctx, 0x08CC3AA8u);
}

// Asks the holder at source+8 (virtual +0x20, argument a2) for a child and returns the child's virtual +0x20 with a3;
// no child gives 0.
void func_088F1110(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    u32 child = 0u;
    u32 method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 holder = word(rt, source + 8u);
        child = call_virtual(rt, ctx, holder, 0x20u, {holder, key});
        if (child != 0u) {
            const u32 table = word(rt, child);
            give(ctx, table);
            method = word(rt, table + 0x20u);
        }
    }
    if (child != 0u) {
        tail_call(ctx, method, {child, extra});
        return;
    }
    give_float(ctx, 0.0f);
}

// Constructor of `object`: vtables, two 0x408-byte slots from +0x30, the marker at +0x840, the part at +0x844 and the
// cleared state at +0x9B8. Returns -1.
void func_088F1BB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CC3B30u);
    give(ctx, 0x08CC3B30u);
    call(rt, ctx, 0x08B28DCCu, {object + 4u});
    put(rt, object + 0x2Cu, 0u);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 slot = object + 0x30u + i * 0x408u;
        put(rt, slot, 0x08CC3BA8u);
        put(rt, slot + 0x404u, 0u);
    }
    put(rt, object + 0x840u, 0x12345678u);
    give(ctx, 0x12345678u);
    call(rt, ctx, 0x088F5AFCu, {object + 0x844u});
    put(rt, object + 0x9C8u, 0xFFFFFFFFu);
    put8(rt, object + 0x9CCu, 0u);
    put(rt, object + 0x9B8u, 0u);
    put(rt, object + 0x9BCu, 0u);
    put8(rt, object + 0x9C4u, 0u);
    give(ctx, 0xFFFFFFFFu);
}

// Destructor of `object`: frees the buffer at +4, runs 0x08AF20E8 and continues in 0x08B64654.
void func_088F2BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 buffer = word(rt, object + 4u);
        put(rt, object, 0x08CC3C58u);
        give(ctx, 0x08CC3C58u);
        call(rt, ctx, guest::free, {buffer});
        call(rt, ctx, 0x08AF20E8u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Initialises `object`: vtable, flags, cleared 0x164 bytes at +0x2C, a 0x40-byte block aligned to 0x4000 (as the
// arguments of 0x08B2B4D8 suggest) at +4, two floats; continues in 0x088F2BE8.
void func_088F2C60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC3C58u);
        put8(rt, object + 0x196u, 1u);
        put(rt, object + 0x198u, 0x12345678u);
        put8(rt, object + 0x194u, 0u);
        put8(rt, object + 0x195u, 0u);
        put8(rt, object + 0x197u, 0u);
        give(ctx, 0x12345678u);
        call(rt, ctx, guest::memset, {object + 0x2Cu, 0u, 0x164u});
        const u32 block = call(rt, ctx, 0x08B2B4D8u, {0x40u, 0x4000u});
        put(rt, object + 4u, block);
        put_float(rt, object + 0x19Cu, 4.0f);
        put_float(rt, object + 0x1A0u, 1.0f);
        put(rt, object + 0x24u, 0u);
    }
    tail_call(ctx, 0x088F2BE8u, {object});
}

// Builds `count` (t1) vertices of 24 bytes in a new block from the pairs at a2 and the vectors at a1, coloured a3 for
// the first two and t0 for the rest, submits the block and ends in 0x08B55588(4, count).
void func_088F2F90(Runtime &rt, AllegrexContext &ctx) {
    u32 vector = argument(ctx, 1);
    u32 pair = argument(ctx, 2);
    const u32 early_colour = argument(ctx, 3);
    const u32 late_colour = argument(ctx, 4);
    const s32 count = signed_of(argument(ctx, 5));
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 block = call(rt, ctx, 0x08B550E0u, {static_cast<u32>(count) * 24u});
        if (count > 0) {
            u32 vertex = block;
            for (s32 index = 0; index != count; ++index) {
                put(rt, vertex, word(rt, pair));
                const u32 second = word(rt, pair + 4u);
                put(rt, vertex + 8u, index < 2 ? early_colour : late_colour);
                put(rt, vertex + 4u, second);
                put(rt, vertex + 0xCu, word(rt, vector));
                put(rt, vertex + 0x10u, word(rt, vector + 4u));
                put(rt, vertex + 0x14u, word(rt, vector + 8u));
                pair += 8u;
                vector += 12u;
                vertex += 24u;
            }
        }
        call(rt, ctx, 0x08B555F8u, {block});
        call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0x103u});
    }
    tail_call(ctx, 0x08B55588u, {4u, static_cast<u32>(count)});
}

// Colour of the particle described by a1 in the system a0: the record's RGB word with an alpha computed from its size,
// its type's factor, the depth at a1+8 and the system's fade settings, saturated to 0xFF.
void func_088F3084(Runtime &rt, AllegrexContext &ctx) {
    const u32 system = argument(ctx, 0);
    const u32 particle = argument(ctx, 1);
    const u32 record = word(rt, system + 4u) + (word(rt, particle + 0xCu) << 6);
    const float depth = float_at(rt, particle + 8u);
    const u32 kind = u8_at(rt, record + 3u);
    const float height = float_at(rt, record + 0x10u);
    const float width = float_at(rt, record + 0xCu);
    const u32 entry = system + kind * 56u;
    const float area = psp_mul(width, height);
    const float factor = float_at(rt, entry + 0x4Cu);
    const float range = float_at(rt, system + 0x1BCu);
    const bool fading = u8_at(rt, system + 0x38u) != 0u;
    float ratio = range / -depth;
    const float strength = psp_mul(area, factor);
    float alpha;
    if (fading) {
        if (!(ratio < 1.0f)) ratio = 1.0f;
        const float scale = float_at(rt, system + 0x1B8u);
        const float bias = float_at(rt, system + 0x1B4u);
        alpha = psp_mul(strength, psp_mul(ratio, scale) + bias);
    } else {
        alpha = psp_mul(strength, 255.0f);
    }
    const float global = float_at(rt, system + 0x19Cu);
    const u32 colour = word(rt, record + 4u);
    const s32 level = gt::trunc_word(psp_mul(alpha, global));
    const u32 top = level < 0x100 ? static_cast<u32>(level) << 24 : 0xFF000000u;
    give(ctx, colour | top);
}

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
void func_088F3140(Runtime &rt, AllegrexContext &ctx) {
    const u32 system = argument(ctx, 0);
    const u32 particle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = word(rt, system + 4u) + (word(rt, particle + 0xCu) << 6);
    const u32 colour = call(rt, ctx, 0x088F3084u, {system, particle});
    const float angle = float_at(rt, record + 0x14u);
    const u32 frame_index = u8_at(rt, record + 2u) >> 6;
    const u32 low_slot = frame.at(0u);
    const u32 high_slot = frame.at(4u);
    call(rt, ctx, 0x08B580F0u, {low_slot, high_slot}, {angle});
    const float low = float_at(rt, low_slot);
    const float high = float_at(rt, high_slot);
    const float size = float_at(rt, record + 8u);
    const float x = float_at(rt, particle);
    const float y = float_at(rt, particle + 4u);
    const float z = float_at(rt, particle + 8u);
    const float sum = psp_mul(size, high + low);
    const float difference = psp_mul(high - low, size);
    const u32 corners = frame.at(8u);
    put_float(rt, corners, difference + x);
    put_float(rt, corners + 0x4u, sum + y);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x18u, sum + x);
    put_float(rt, corners + 0x1Cu, y - difference);
    put_float(rt, corners + 0x24u, x - difference);
    put_float(rt, corners + 0x28u, y - sum);
    put_float(rt, corners + 0x2Cu, z);
    put_float(rt, corners + 0x8u, z);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x20u, z);
    call(rt, ctx, 0x088F2F90u, {system, corners, 0x08C8A2A0u + frame_index * 32u, colour, colour, 4u});
}

} // namespace st_088EF554
} // namespace gt::game

GT_DECOMP(0x088EF554u, gt::game::st_088EF554::func_088EF554, gt::ReturnKind::Word);
GT_DECOMP(0x088EF8C4u, gt::game::st_088EF554::func_088EF8C4, gt::ReturnKind::Word);
GT_DECOMP(0x088EF93Cu, gt::game::st_088EF554::func_088EF93C, gt::ReturnKind::Word);
GT_DECOMP(0x088EFC74u, gt::game::st_088EF554::func_088EFC74, gt::ReturnKind::Word);
GT_DECOMP(0x088F0AD8u, gt::game::st_088EF554::func_088F0AD8, gt::ReturnKind::Word);
GT_DECOMP(0x088F1110u, gt::game::st_088EF554::func_088F1110, gt::ReturnKind::Float);
GT_DECOMP(0x088F1BB8u, gt::game::st_088EF554::func_088F1BB8, gt::ReturnKind::Word);
GT_DECOMP(0x088F2BA8u, gt::game::st_088EF554::func_088F2BA8, gt::ReturnKind::Word);
GT_DECOMP(0x088F2C60u, gt::game::st_088EF554::func_088F2C60, gt::ReturnKind::Word);
GT_DECOMP(0x088F2F90u, gt::game::st_088EF554::func_088F2F90, gt::ReturnKind::Word);
GT_DECOMP(0x088F3084u, gt::game::st_088EF554::func_088F3084, gt::ReturnKind::Word);
GT_DECOMP(0x088F3140u, gt::game::st_088EF554::func_088F3140, gt::ReturnKind::Word);
