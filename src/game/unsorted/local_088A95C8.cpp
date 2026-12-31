// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 object_flags_byte(Game &game, u32 self, u32 &object) {
    GT_FRAME(0x10u);
    object = get_cached_object(game, self);
    return object != 0u ? u8_at(game, object + 47u) : 0u;
}

float span_of_object(Game &game, u32 self, bool &present) {
    const u32 object = word(game, self + 8u);
    present = object != 0u;
    if (!present) return 0.0f;
    GT_FRAME(0x20u);
    const float from = blend_fourth_indexed_value(game, word(game, object + 12u), word(game, self + 4u), 0.0f);
    const float to = blend_fourth_indexed_value(game, word(game, word(game, self + 8u) + 12u), word(game, self + 4u), 1.0f);
    return hot::psp_mul(to - from, std::bit_cast<float>(0x42700000u));
}

} // namespace

// Class_08CC2DF8_get_span_vector(this, out): out = (span, 0, 0) for the same span; nothing is written without the object this[2].
// Branches the routes do not take (checked against the asm by hand): no object at +8 (nothing written).
GT_FUNCTION(0x088A95C8u, Class_08CC2DF8_get_span_vector, Void, (Game &game, Ptr<Object_088A95A4> self, Ptr<Object_088A95C8_1> out)) {
    bool present;
    const float span = span_of_object(game, self, present);
    if (!present) return;
    out->f8 = 0u;
    out->f4 = 0u;
    out->span = span;
}

// Branches the routes do not take (checked against the asm by hand): no object at +8 (0.0).
GT_FUNCTION(0x088A988Cu, Class_08CC2E48_get_span, Float, (Game &game, Ptr<Object_088A9858> self)) {
    bool present;
    const float span = span_of_object(game, self, present);
    return span;
}

// Class_08CC2E78_is_second_flag_set(this) -> 1 with an object whose flags have bit 1 set, else 0.
// Branches the routes do not take (checked against the asm by hand): no object (0), bit 1 set (1).
GT_FUNCTION(0x088A9AB4u, Class_08CC2E78_is_second_flag_set, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    u32 object;
    const u32 flags = object_flags_byte(game, self, object);
    const bool answer = object != 0u && (flags & 2u) != 0u;
    return answer ? 1u : 0u;
}

// Branches the routes do not take (checked against the asm by hand): no object (0), flags bits equal the expected value (1).
GT_FUNCTION(0x088A9AF0u, Class_08CC2E78_is_flag_field_three, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    u32 object;
    const u32 flags = object_flags_byte(game, self, object);
    const bool answer = object != 0u && (flags & 24u) == 24u;
    return answer ? 1u : 0u;
}

// Class_08CC2E78_get_flags_byte(this) -> the flags byte of the object, 0 without one.
// Branches the routes do not take (checked against the asm by hand): no object (answers 0).
GT_FUNCTION(0x088A9C90u, Class_08CC2E78_get_flags_byte, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    u32 object;
    const u32 flags = object_flags_byte(game, self, object);
    return flags;
}

// Branches the routes do not take (checked against the asm by hand): no object (0), flags bits equal the expected value (1).
GT_FUNCTION(0x088A9CBCu, Class_08CC2E78_is_flag_field_one, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    u32 object;
    const u32 flags = object_flags_byte(game, self, object);
    const bool answer = object != 0u && (flags & 24u) == 8u;
    return answer ? 1u : 0u;
}

// Branches the routes do not take (checked against the asm by hand): no object (0), flags bits equal the expected value (1).
GT_FUNCTION(0x088A9CFCu, Class_08CC2E78_is_flag_field_two, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    u32 object;
    const u32 flags = object_flags_byte(game, self, object);
    const bool answer = object != 0u && (flags & 24u) == 16u;
    return answer ? 1u : 0u;
}

} // namespace gt::game
