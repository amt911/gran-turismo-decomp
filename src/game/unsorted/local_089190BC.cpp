// Functions that share the helpers of this file.
#include "gt/types/0891.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

// Looks up (first, second), turns the pair found into a float through `object`, stores it at `out` and passes it on with object->0x1F8.
GT_FUNCTION(0x089190BCu, find_entry_at_wrapped_position, Word, (Game &game, Ptr<Object_08918B40> object, Ptr<Object_08865F04_2> first, u32 second, Ptr<float> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089190BC_found> found = get_entry_data(game, first, second);
    const float value = get_wrapped_step_position(game, object, found->step, found->position);
    *out = value;
    const Ptr<Object_08907AA0> member = object->first_table;
    frame.close();
    return find_entry_containing_position(game, object, member, value);
}

// Suspension terms of `object` from the setup bytes +0x20..+0x22, stored at +0x78, +0x7C and +0x80; v0 is the byte +0x21.
GT_FUNCTION(0x0893A9CCu, compute_suspension_terms, Word, (Game &game, Ptr<Object_0893A854> object, Ptr<Object_0893A854_1> setup)) {
    const float hundredth = float_of(0x3C23D70Au);
    const float fifty = float_of(0x42480001u);
    object->suspension_term_a = psp_mul(static_cast<float>(setup->suspension_a), hundredth);
    const u32 second = setup->suspension_b;
    const float b = psp_mul(static_cast<float>(second), float_of(0x3E8E38E4u));
    object->suspension_term_b = b / fifty;
    const float rest = float_of(0x41DE38E4u) - b;
    object->suspension_term_c = psp_mul(psp_mul(static_cast<float>(setup->suspension_c), hundredth), fifty) / rest;
    return second;
}

// Reshapes `input` by the curve of the object (flag byte +0xDB, limit +0xDC, ratio +0xE0) and the scale `range`; never raises it.
GT_FUNCTION(0x0894BFF4u, apply_soft_limit_curve, Float, (Game &game, Ptr<Object_0894BFA0> object, float input, float range)) {
    if (object->soft_limit_enabled == 0u) return input;
    const float scaled = psp_mul(input, range);
    const float ratio = object->soft_limit_ratio;
    const float limit = object->soft_limit;
    const float knee = psp_mul(limit, 1.0f - ratio);
    if (scaled <= knee) return input;
    float shaped = psp_mul(limit, psp_mul(ratio, -0.5f) + 1.0f);
    if (scaled < limit) {
        const float distance = limit - scaled;
        const float divisor = psp_mul(limit, psp_mul(ratio, -2.0f));
        shaped = shaped + psp_mul(distance, distance) / divisor;
    }
    const float result = shaped / range;
    return result < input ? result : input;
}

} // namespace gt::game
