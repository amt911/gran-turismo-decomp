// Structured rewrites of functions from 0889DEE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Empties the four 16-byte records at +0x138, sets the upper 24 bits of the word at +0xAC0, the byte at +0xAC4 to 0xFF and clears the first name byte.
static u32 reset_records_724(Game &game, u32 self) {
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 record = self + 0x138u + i * 0x10u;
        put(game, record, 0u);
        put_float(game, record + 4u, 1.0f);
        put(game, record + 8u, 0u);
        put8(game, record + 0xCu, 0u);
    }
    const u32 flags = with_bit_field(word(game, self + 0xAC0u), 0xFFFFFFFFu, 8u, 24u);
    put8(game, self + 0xAC4u, 0xFFu);
    put(game, self + 0xAC0u, flags);
    put8(game, self + 0xAC5u, 0u);
    return flags;
}

// Constructs the object with vtable 0x08CC27C0 and clears its two 13-word parts at +0x10 and +0x44.
static u32 clear_parts_724(Game &game, u32 self) {
    const u32 first_part = self + 0x10u;
    const u32 second_part = self + 0x44u;
    constexpr u32 vtable = 0x08CC27C0u;
    put(game, second_part, 0u);
    put(game, first_part, 0u);
    put(game, self, vtable);
    put(game, second_part + 0x30u, 0u);
    put(game, first_part + 0x30u, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x78u, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(game, first_part + offset, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(game, second_part + offset, 0u);
    return vtable;
}

// Whether `point`, moved into the object's frame (in place), lies on all three axes inside the object's box placed at `centre`.
// Arguments: object, point, centre.
GT_FUNCTION(0x0889DEE4u, func_0889DEE4, Word, (Game &game, u32 self, u32 point, u32 centre)) {
    Frame frame(game, 0x60u);
    // The prologue's register saves: a pointer read below may land on these slots.
    const Saved saved(game.rt, game.ctx, frame,
                      {{31u, 0x58u}, {21u, 0x54u}, {20u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    const u32 rotation = frame.at(0u);
    const u32 box_centre = frame.at(0x0Cu);
    const u32 box_extent = frame.at(0x18u);
    const u32 position = frame.at(0x24u);

    call_virtual(game, self, 0x14u, {self, position});
    call_virtual(game, self, 0x10u, {self, rotation});

    // Negation flips the sign bit only.
    const u32 x = word(game, position), y = word(game, position + 4u), z = word(game, position + 8u);
    put(game, position, x ^ 0x80000000u);
    put(game, position + 4u, y ^ 0x80000000u);
    put(game, position + 8u, z ^ 0x80000000u);
    func_08B4AA68(game, point, point, rotation);
    func_08B4BAA8(game, position, point);
    call_virtual(game, self, 0x2Cu, {self, box_centre, box_extent});

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const float middle = float_at(game, centre + axis * 4u);
        const float low = float_at(game, box_centre + axis * 4u) - middle;
        const float value = float_at(game, point + axis * 4u);
        if (value < low || middle + float_at(game, box_extent + axis * 4u) < value) {
            return 0u;
        }
    }
    return 1u;
}

// Resets the four records, the flag word, the byte and the name of the object in a0.
GT_FUNCTION(0x0889FBA0u, func_0889FBA0, Void, (Game &game, u32 self)) {
    reset_records_724(game, self);
}

// Same reset as 0x0889FBA0, for the object in a0.
GT_FUNCTION(0x0889FC10u, func_0889FC10, Word, (Game &game, u32 self)) {
    return reset_records_724(game, self);
}

// Address of the 48-byte element `index` (a1) in the array at +0x8F8 of the member at +0xC.
GT_FUNCTION(0x0889FDC4u, func_0889FDC4, Word, (Game &game, u32 a0, u32 index)) {
    const u32 member = word(game, a0 + 0xCu);
    return member + index * 0x30u + 0x8F8u;
}

// The pair of words at +0x50 of the member at +0xC.
GT_FUNCTION(0x0889FE20u, func_0889FE20, DoubleWord, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0xCu);
    const u32 low = word(game, member + 0x50u);
    return pair(low, word(game, member + 0x54u));
}

// Four-bit field (bits 21-24) of the member's flag word, or -1 when it is 15.
GT_FUNCTION(0x088A0258u, func_088A0258, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0xCu);
    const u32 field = bit_field(word(game, member + 0xAB8u), 21u, 4u);
    return field < 0xFu ? field : 0xFFFFFFFFu;
}

// Constructor of the object in a0: vtable 0x08CC27C0, both parts and the flag at +0x78 cleared.
GT_FUNCTION(0x088A0EB4u, func_088A0EB4, Word, (Game &game, u32 self)) {
    return clear_parts_724(game, self);
}

// Same as 0x088A0EB4: vtable 0x08CC27C0, both parts and the flag at +0x78 of the object in a0 cleared.
GT_FUNCTION(0x088A0F44u, func_088A0F44, Void, (Game &game, u32 self)) {
    clear_parts_724(game, self);
}

// Constructor (object, count, array): builds the base, stores array and count, and points each 0x7C-byte entry back at the object.
GT_FUNCTION(0x088A10B4u, func_088A10B4, Void, (Game &game, u32 self, s32 count, u32 array)) {
    Frame frame(game, 0x10u);
    func_08B083E4(game, self);
    constexpr u32 vtable = 0x08CC27D0u;
    put(game, self, vtable);
    put(game, self + 0x3Cu, array);
    put(game, self + 0x38u, static_cast<u32>(count));
    u32 last = vtable;
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            last = word(game, self + 0x3Cu) + i * 0x7Cu;
            put(game, last + 4u, self);
        }
    }
}

// Jumps to one of two routines by the byte flag in a1.
GT_FUNCTION(0x088A1308u, func_088A1308, Word, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    return call_address(game, flag != 0u ? 0x088AB3D0u : 0x088AB3BCu, {object, flag}).v0;
}

// Stores `value` at `index` of the word array at +0x20. Arguments: object, index, value.
GT_FUNCTION(0x088A13F4u, func_088A13F4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 array = word(game, a0 + 0x20u);
    put(game, array + a1 * 4u, a2);
}

} // namespace gt::game
