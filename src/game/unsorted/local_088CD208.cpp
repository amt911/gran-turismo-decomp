// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Gives the object held in the temporary to target (unless they are the same holder), then destroys the temporary.
u32 hand_over_817(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// If is_entry_flag_set(self, 0) holds and param, self+0xC and self+0x8 are non-zero: for four indexes, param's virtual slot
// 0x18 gives a record and the record's slot 0x5C tests it; the first four that pass go to func_088CB360 and scroll_entry_window.
GT_FUNCTION(0x088CD208u, assign_passing_entries_to_windows, Void, (Game &game, Ptr<Object_088CB414> self, Ptr<Object_088CB668_1> param)) {
    GT_FRAME(0x20u);
    if (is_entry_flag_set(game, self, 0u) == 0u || param == 0u) return;
    if (self->fC == 0u || self->f8 == 0u) return;
    u32 count = 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 record = call_virtual(game, param, 0x18u, {param, i}).v0;
        if (record == 0u || call_virtual(game, record, 0x5Cu, {record}).v0 == 0u) continue;
        const u32 index = count++;
        if (signed_of(index) >= 4) continue;
        const Ptr<Object_088CB668> item = func_088CB360(game, index);
        scroll_entry_window(game, item, param, i, 6u, self->fC, self->f8);
    }
}

// raise_to_power_checked gets holder+0x14 and the result of other's virtual slot 0x3C, both as floats; its answer, truncated,
// becomes a new integer object that goes to target.
GT_FUNCTION(0x08A86078u, raise_integer_to_power, Word, (Game &game, Ptr<Object_08A86078> holder, u32 target, u32, Ptr<Object_08A86078_3> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const float first = static_cast<float>(holder->integer_value);
    const u32 object = other->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const s32 second = signed_of(call_virtual(game, object, 0x3Cu, {object}).v0);
    const float answer = raise_to_power_checked(game, first, static_cast<float>(second));
    adhoc_new_integer_object(game, address_of(local_0), truncated_word(answer));
    return hand_over_817(game, target, address_of(local_0));
}

// Makes a bool object telling whether other's virtual slot 0x54 (a float) is <= the float at self+0x14, and hands it to target.
GT_FUNCTION(0x08A885A8u, compare_float_virtual_greater_equal, Word, (Game &game, Ptr<Object_08A885A8> self, u32 target, u32, Ptr<Object_08A885A8_3> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = other->f0;
    const float limit = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const float value = call_virtual(game, object, 0x54u, {object}).f0;
    adhoc_new_bool_object(game, address_of(local_0), value <= limit ? 1u : 0u);
    return hand_over_817(game, target, address_of(local_0));
}

// Stores five coefficients of a filter at self, from a gain, an angle (sine and cosine from compute_sine_cosine) and a width
// scaled by ln2 / 2 and passed through compute_hyperbolic_sine_checked. v0 is what that last call leaves.
GT_FUNCTION(0x08AD77F0u, compute_bandwidth_bandpass_coefficients, Word, (Game &game, Ptr<Object_08AD77F0> self, float gain, float angle, float width)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float half_ln2 = float_of(0x3EB17218u);
    const float scaled_width = psp_mul(width, half_ln2);
    const float sine = local_0;
    const float scaled_angle = psp_mul(angle, scaled_width);
    const GuestResult shaped = call_address(game, 0x08B67C70u, {}, {scaled_angle / sine});
    const float alpha = psp_mul(sine, shaped.f0);
    const float cosine = local_4;
    const float sum = alpha + 1.0f;
    const float difference = 1.0f - alpha;
    const float doubled = psp_mul(cosine, -2.0f);
    const float negated = -alpha;
    const float inverse = 1.0f / sum;
    const float normalized = psp_mul(gain, inverse);
    const float feedback = psp_mul(difference, inverse);
    const float middle = psp_mul(doubled, inverse);
    const float first = psp_mul(alpha, normalized);
    const float third = psp_mul(negated, normalized);
    const float second = psp_mul(normalized, 0.0f);
    self->feedback_coefficient = feedback;
    self->first_coefficient = first;
    self->second_coefficient = second;
    self->third_coefficient = third;
    self->middle_coefficient = middle;
    return shaped.v0;
}

} // namespace gt::game
