// Structured rewrites of functions from 088CED68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clears the listed words of the object at a0 (+0xA8..+0xE4) and the ten words at a0 + 0xEC + 4i; v0 ends at a0 + 0x28.
GT_FUNCTION(0x088CED68u, clear_words_and_float_table, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    for (const u32 offset : {0xA8u, 0xACu, 0xB0u, 0xB4u, 0xB8u, 0xBCu, 0xC0u, 0xC4u, 0xCCu, 0xD0u, 0xD4u, 0xDCu, 0xE0u, 0xE4u}) {
        put(game, self + offset, 0u);
    }
    for (u32 i = 0u; i < 10u; ++i) self->value_history[i] = 0.0f;
    return self + 4u * 10u;
}

// Looks up the record of the object at a0 (pointer at +0, index at +0x10) with 0x088DA788; returns 1 when the
// record's words +0x14 and +0x18 are equal and its float at +0xC minus the one at +0 does not exceed 20.0f.
GT_FUNCTION(0x088CF108u, is_record_span_short, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0888C228_1> record = get_slot_subobject(game, self->context_object, self->slot_key);
    if (record->current_lap != record->f18) {
        return 0u;
    }
    const float start = record->current_position;
    const float end = record->limit_position;
    const float limit = float_of(0x41A00000u);
    const bool too_far = limit < end - start;
    return too_far ? 0u : 1u;
}

// Returns min(base_amount + added_amount, 999999).
GT_FUNCTION(0x088CF2CCu, func_088CF2CC, Word, (Game &, Ptr<Object_088CEA34>, u32 base_amount, u32 added_amount)) {
    const u32 sum = base_amount + added_amount;
    const u32 limit = 0xF423Fu;
    return signed_of(sum) < signed_of(limit) ? sum : limit;
}

// Normalises the float argument by the float at a0+0x150 into [0, 1.2], returning 0.0f below zero and 1.0f above 1.2.
GT_FUNCTION(0x088CF4F8u, normalize_by_scale_clamped, Float, (Game &game, Ptr<Object_088CEA34> self, float answer)) {
    const float scale = self->scale;
    const float limit = float_of(0x3F99999Au);
    if (!(0.0f < scale)) {
        return 0.0f;
    }
    const float value = answer / scale;
    if (limit < value) {
        return 1.0f;
    }
    if (value < 0.0f) {
        return 0.0f;
    }
    return value / limit;
}

// Interpolates the float at a0+0x58 over the signed index at +0xC0 between the bounds at +0x4C/+0x4E (values +0x54/+0x58)
// and below the lower bound from +0x50 with a step of 1.0 per index down to the minimum at +0x4A.
GT_FUNCTION(0x088CF8B0u, interpolate_value_by_index, Float, (Game &game, Ptr<Object_088CEA34> self)) {
    const s32 index = signed_of(self->current_index);
    const s32 high = self->high_value;
    if (index >= high) {
        return self->interpolated_result;
    }
    const s32 low = self->low_value;
    if (index >= low) {
        const float base = self->second_base_value;
        const float end = self->interpolated_result;
        const float fraction = static_cast<float>(index - low);
        const float span = static_cast<float>(high - low);
        return base + (end - base) * fraction / span;
    }
    const s32 minimum = self->minimum_value;
    if (minimum < index) {
        const float base = self->first_base_value;
        const float end = self->second_base_value;
        const float fraction = static_cast<float>(index - minimum);
        const float span = static_cast<float>(low - minimum);
        return base + (end - base) * fraction / span;
    }
    const float base = self->first_base_value;
    const float fraction = static_cast<float>(index);
    const float span = static_cast<float>(minimum);
    return 1.0f + (base - 1.0f) * fraction / span;
}

// Returns the word at a0+0xB0 unless +0x9C is set and the mode at +0x12C is neither 2 nor 3; then tail-calls 0x088CFA28.
GT_FUNCTION(0x088CFA54u, get_total_or_stored_value, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    if (self->phase != 0u) {
        const u32 mode = self->ratio_mode;
        if (mode != 3u && mode != 2u) {
            return get_total_with_excess(game, self);
        }
    }
    return self->stored_total;
}

// Copies the 16 floats at a0 to a0+0x40, then tail-calls 0x088D04FC(a0 + 0x90, a0 + 0x88).
GT_FUNCTION(0x088D0590u, copy_floats_and_transfer_record, Void, (Game &game, Ptr<Object_088D0590> self)) {
    for (u32 i = 0u; i < 0x10u; ++i) {
        self->f40[i] = self->f0[i];
    }
    func_088D04FC(game, address_of(self->copy_record), address_of(self->source_record));
}

// Fills the word at a0+0x7C and the two 16-word tables at a0+0x80 and a0+0x144 with 0x481907FF.
GT_FUNCTION(0x088D07C0u, fill_values_with_sentinel, Void, (Game &game, Ptr<Object_0888C228_1> self)) {
    const u32 value = 0x481907FFu;
    self->lowest_value = value;
    for (u32 i = 0u; i < 16u; ++i) {
        self->previous_samples[i] = value;
        self->best_deltas[i] = value;
    }
}

} // namespace gt::game
