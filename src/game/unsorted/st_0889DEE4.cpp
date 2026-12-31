// Structured rewrites of functions from 0889DEE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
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
    constexpr u32 vtable = methods_08CC27C0;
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
GT_FUNCTION(0x0889DEE4u, is_point_inside_box, Word, (Game &game, u32 self, Ptr<float> point, Ptr<float> centre)) {
    GT_FRAME(0x60u);
    // The prologue's register saves: a pointer read below may land on these slots.
    const Saved saved(game.rt, game.ctx, frame,
                      {{31u, 0x58u}, {21u, 0x54u}, {20u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    GT_LOCAL(float, rotation, 0u);
    const u32 box_centre = frame.at(0x0Cu);
    const u32 box_extent = frame.at(0x18u);
    GT_LOCAL(Vector4, position, 0x24u);

    call_virtual(game, self, 0x14u, {self, address_of(position)});
    call_virtual(game, self, 0x10u, {self, address_of(rotation)});

    // Negation flips the sign bit only.
    const u32 x = bits(position.x);
    const u32 y = bits(position.y);
    const u32 z = bits(position.z);
    bits(position.x) = x ^ 0x80000000u;
    bits(position.y) = y ^ 0x80000000u;
    bits(position.z) = z ^ 0x80000000u;
    subtract_vector3(game, point, point, &rotation);
    func_08B4BAA8(game, &position, pointer_cast<Object_08B4BA68_1>(point));
    call_virtual(game, self, 0x2Cu, {self, box_centre, box_extent});

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const float middle = centre[axis];
        const float low = float_at(game, box_centre + axis * 4u) - middle;
        const float value = point[axis];
        if (value < low || middle + float_at(game, box_extent + axis * 4u) < value) {
            return 0u;
        }
    }
    return 1u;
}

// Resets the four records, the flag word, the byte and the name of the object in a0.
GT_FUNCTION(0x0889FBA0u, reset_records, Void, (Game &game, Ptr<Object_0889FBA0> self)) {
    reset_records_724(game, self);
}

// Same reset as 0x0889FBA0, for the object in a0.
GT_FUNCTION(0x0889FC10u, reset_records_returning_word, Word, (Game &game, Ptr<Object_0889FBA0> self)) {
    return reset_records_724(game, self);
}

// Address of the 48-byte element `index` (a1) in the array at +0x8F8 of the member at +0xC.
GT_FUNCTION(0x0889FDC4u, Class_08CC2590_get_element_address, Word, (Game &game, Ptr<Object_0889FC80> self, u32 index)) {
    const Ptr<Object_088A09DC_1> member = self->right_object;
    return member + index * 0x30u + 0x8F8u;
}

// The pair of words at +0x50 of the member at +0xC.
GT_FUNCTION(0x0889FE20u, func_0889FE20, DoubleWord, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> member = self->right_object;
    const u32 low = member->low_word;
    return pair(low, member->high_word);
}

// Four-bit field (bits 21-24) of the member's flag word, or -1 when it is 15.
GT_FUNCTION(0x088A0258u, Class_08CC2590_get_flag_field_or_none, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> member = self->right_object;
    const u32 field = bit_field(member->packed_flags, 21u, 4u);
    return field < 0xFu ? field : 0xFFFFFFFFu;
}

// Constructor of the object in a0: vtable 0x08CC27C0, both parts and the flag at +0x78 cleared.
GT_FUNCTION(0x088A0EB4u, construct_cleared_parts_flag, Word, (Game &game, Ptr<Object_088A0EB4> self)) {
    return clear_parts_724(game, self);
}

// Same as 0x088A0EB4: vtable 0x08CC27C0, both parts and the flag at +0x78 of the object in a0 cleared.
GT_FUNCTION(0x088A0F44u, construct_without_result, Void, (Game &game, Ptr<Object_088A0EB4> self)) {
    clear_parts_724(game, self);
}

// Constructor (object, count, array): builds the base, stores array and count, and points each 0x7C-byte entry back at the object.
GT_FUNCTION(0x088A10B4u, Class_08CC27D0_construct, Void, (Game &game, Ptr<Object_088A10B4> self, s32 count, Ptr<Object_088A0EB4> array)) {
    GT_FRAME(0x10u);
    Class_08CD79E0_construct(game, self);
    constexpr Ptr<Object_088A0EB4> vtable = pointer_cast<Object_088A0EB4>(methods_08CC27D0);
    self->method_table = vtable;
    self->mutex.channel.first_node = pointer_cast<Object_08B34748_answer>(array);
    self->mutex.channel.tail = static_cast<u32>(count);
    Ptr<Object_088A0EB4> last = vtable;
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            last = self->mutex.channel.first_node + i * 0x7Cu;
            last->heap = self;
        }
    }
}

// Jumps to one of two routines by the byte flag in flag_word.
GT_FUNCTION(0x088A1308u, Class_08CC2800_dispatch_by_flag, Word, (Game &game, Ptr<Object_08891080_2> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    return call_address(game, flag != 0u ? 0x088AB3D0u : 0x088AB3BCu, {object, flag}).v0;
}

// Stores `value` at `index` of the word array at +0x20. Arguments: object, index, value.
GT_FUNCTION(0x088A13F4u, func_088A13F4, Void, (Game &game, Ptr<Object_088A13F4> object, u32 index, u32 value)) {
    const Ptr<u32> array = object->f20;
    array[index] = value;
}

} // namespace gt::game
