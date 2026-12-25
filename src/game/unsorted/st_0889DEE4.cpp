// Structured rewrites of functions from 0889DEE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889DEE4 {

using namespace gt::game::structured;

namespace {

// Empties the four 16-byte records at +0x138, sets the upper 24 bits of the word at +0xAC0, the byte at +0xAC4 to 0xFF and clears the first name byte.
static void reset_records_724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 record = self + 0x138u + i * 0x10u;
        put(rt, record, 0u);
        put_float(rt, record + 4u, 1.0f);
        put(rt, record + 8u, 0u);
        put8(rt, record + 0xCu, 0u);
    }
    const u32 flags = with_bit_field(word(rt, self + 0xAC0u), 0xFFFFFFFFu, 8u, 24u);
    put8(rt, self + 0xAC4u, 0xFFu);
    put(rt, self + 0xAC0u, flags);
    put8(rt, self + 0xAC5u, 0u);
    give(ctx, flags);
}

// Constructs the object with vtable 0x08CC27C0 and clears its two 13-word parts at +0x10 and +0x44.
static void clear_parts_724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_part = self + 0x10u;
    const u32 second_part = self + 0x44u;
    constexpr u32 vtable = 0x08CC27C0u;
    put(rt, second_part, 0u);
    put(rt, first_part, 0u);
    put(rt, self, vtable);
    put(rt, second_part + 0x30u, 0u);
    put(rt, first_part + 0x30u, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    put8(rt, self + 0x78u, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(rt, first_part + offset, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(rt, second_part + offset, 0u);
    give(ctx, vtable);
}

} // namespace

// Whether `point`, moved into the object's frame (in place), lies on all three axes inside the object's box placed at `centre`.
// Arguments: object, point, centre.
void func_0889DEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    const u32 centre = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    // The prologue's register saves: a pointer read below may land on these slots.
    const Saved saved(rt, ctx, frame,
                      {{31u, 0x58u}, {21u, 0x54u}, {20u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    const u32 rotation = frame.at(0u);
    const u32 box_centre = frame.at(0x0Cu);
    const u32 box_extent = frame.at(0x18u);
    const u32 position = frame.at(0x24u);

    call_virtual(rt, ctx, self, 0x14u, {self, position});
    call_virtual(rt, ctx, self, 0x10u, {self, rotation});

    // Negation flips the sign bit only.
    const u32 x = word(rt, position), y = word(rt, position + 4u), z = word(rt, position + 8u);
    put(rt, position, x ^ 0x80000000u);
    put(rt, position + 4u, y ^ 0x80000000u);
    put(rt, position + 8u, z ^ 0x80000000u);
    call(rt, ctx, 0x08B4AA68u, {point, point, rotation});
    call(rt, ctx, 0x08B4BAA8u, {position, point});
    call_virtual(rt, ctx, self, 0x2Cu, {self, box_centre, box_extent});

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const float middle = float_at(rt, centre + axis * 4u);
        const float low = float_at(rt, box_centre + axis * 4u) - middle;
        const float value = float_at(rt, point + axis * 4u);
        if (value < low || middle + float_at(rt, box_extent + axis * 4u) < value) {
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, 1u);
}

// Resets the four records, the flag word, the byte and the name of the object in a0.
void func_0889FBA0(Runtime &rt, AllegrexContext &ctx) {
    reset_records_724(rt, ctx);
}

// Same reset as 0x0889FBA0, for the object in a0.
void func_0889FC10(Runtime &rt, AllegrexContext &ctx) {
    reset_records_724(rt, ctx);
}

// Address of the 48-byte element `index` (a1) in the array at +0x8F8 of the member at +0xC.
void func_0889FDC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0xCu);
    const u32 index = argument(ctx, 1);
    give(ctx, member + index * 0x30u + 0x8F8u);
}

// The pair of words at +0x50 of the member at +0xC.
void func_0889FE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0xCu);
    const u32 low = word(rt, member + 0x50u);
    give_pair(ctx, low, word(rt, member + 0x54u));
}

// Four-bit field (bits 21-24) of the member's flag word, or -1 when it is 15.
void func_088A0258(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0xCu);
    const u32 field = bit_field(word(rt, member + 0xAB8u), 21u, 4u);
    give(ctx, field < 0xFu ? field : 0xFFFFFFFFu);
}

// Constructor of the object in a0: vtable 0x08CC27C0, both parts and the flag at +0x78 cleared.
void func_088A0EB4(Runtime &rt, AllegrexContext &ctx) {
    clear_parts_724(rt, ctx);
}

// Same as 0x088A0EB4: vtable 0x08CC27C0, both parts and the flag at +0x78 of the object in a0 cleared.
void func_088A0F44(Runtime &rt, AllegrexContext &ctx) {
    clear_parts_724(rt, ctx);
}

// Constructor (object, count, array): builds the base, stores array and count, and points each 0x7C-byte entry back at the object.
void func_088A10B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 array = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B083E4u, {self, argument(ctx, 1), array});
    constexpr u32 vtable = 0x08CC27D0u;
    put(rt, self, vtable);
    put(rt, self + 0x3Cu, array);
    put(rt, self + 0x38u, static_cast<u32>(count));
    u32 last = vtable;
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            last = word(rt, self + 0x3Cu) + i * 0x7Cu;
            put(rt, last + 4u, self);
        }
    }
    give(ctx, last);
}

// Jumps to one of two routines by the byte flag in a1.
void func_088A1308(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    tail_call(ctx, flag != 0u ? 0x088AB3D0u : 0x088AB3BCu, {object, flag});
}

// Stores `value` at `index` of the word array at +0x20. Arguments: object, index, value.
void func_088A13F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = word(rt, argument(ctx, 0) + 0x20u);
    put(rt, array + argument(ctx, 1) * 4u, argument(ctx, 2));
    give(ctx, array);
}

} // namespace st_0889DEE4
} // namespace gt::game

GT_DECOMP(0x0889DEE4u, gt::game::st_0889DEE4::func_0889DEE4, gt::ReturnKind::Word);
GT_DECOMP(0x0889FBA0u, gt::game::st_0889DEE4::func_0889FBA0, gt::ReturnKind::Word);
GT_DECOMP(0x0889FC10u, gt::game::st_0889DEE4::func_0889FC10, gt::ReturnKind::Word);
GT_DECOMP(0x0889FDC4u, gt::game::st_0889DEE4::func_0889FDC4, gt::ReturnKind::Word);
GT_DECOMP(0x0889FE20u, gt::game::st_0889DEE4::func_0889FE20, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088A0258u, gt::game::st_0889DEE4::func_088A0258, gt::ReturnKind::Word);
GT_DECOMP(0x088A0EB4u, gt::game::st_0889DEE4::func_088A0EB4, gt::ReturnKind::Word);
GT_DECOMP(0x088A0F44u, gt::game::st_0889DEE4::func_088A0F44, gt::ReturnKind::Word);
GT_DECOMP(0x088A10B4u, gt::game::st_0889DEE4::func_088A10B4, gt::ReturnKind::Word);
GT_DECOMP(0x088A1308u, gt::game::st_0889DEE4::func_088A1308, gt::ReturnKind::Word);
GT_DECOMP(0x088A13F4u, gt::game::st_0889DEE4::func_088A13F4, gt::ReturnKind::Word);
