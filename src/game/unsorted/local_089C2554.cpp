// Functions that share the helpers of this file.
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
inline float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}

} // namespace

// Steps the direction countdown at self+0xCC while positive, updating the four floats at self+0xB0 from the
// direction selected by bytes self+0xC8 and self+0xCA, and handles the flags at self+0xC9/0xCB.
// With bit 18 of self+0x60 set, copies or scales self+0xB0 into self+0xD0 and reports changes to set_bounds_2.
GT_FUNCTION(0x089C2554u, mMoveActor_advance, Word, (Game &game, Ptr<mMoveActor> self, Ptr<Object_08809BB0_1> argument)) {
    const float kSixtieth = std::bit_cast<float>(0x3C888889u);
    GT_FRAME(0x80u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(Object_089C2024_2, local_20, 0x20u);
    GT_LOCAL(Object_089C2024_2, local_30, 0x30u);
    const Ptr<Object_089C1A1C_1> forward = address_of(self->base_box);
    const Ptr<Object_089C1A1C_1> backward = address_of(self->scaled_box);
    const Ptr<Vector4> state = address_of(self->rectangle);
    u32 changed = 0u;
    if ((self->flags & 0x80000u) == 0u) {
        const float before = self->fCC;
        const float added = psp_add(before, func_089A8E8C(game, argument));
        self->fCC = added;
        const auto differences = [&](Ptr<Vector4> at, Ptr<Vector4> from, Ptr<Vector4> to) {
            at->x = psp_sub(from->x, to->x);
            at->y = psp_sub(from->y, to->y);
            at->z = psp_sub(from->z, to->z);
            at->w = psp_sub(from->w, to->w);
        };
        for (;;) {
            const float remaining = self->fCC;
            if (!(0.0f < remaining)) break;
            self->fCC = psp_sub(remaining, kSixtieth);
            if (self->use_offset != 0u) {
                if (self->linear != 0u) {
                    differences(pointer_cast<Vector4>(&local_30), pointer_cast<Vector4>(backward), pointer_cast<Vector4>(forward));
                    step_vector_toward_target(game, state, pointer_cast<Vector4>(backward), &local_30, self->ratio);
                    step_value_toward_target(game, address_of(self->current_amount), address_of(self->factor), psp_sub(self->factor, 1.0f), self->ratio);
                } else {
                    approach_vector_by_fraction(game, state, pointer_cast<Vector4>(backward), self->ratio);
                    approach_value_by_fraction(game, address_of(self->current_amount), address_of(self->factor), self->ratio);
                }
                if (state->x == backward->x &&
                    state->y == backward->y &&
                    state->z == backward->z &&
                    state->w == backward->w &&
                    self->current_amount == self->factor)
                    changed = 1u;
            } else {
                if (self->linear != 0u) {
                    differences(pointer_cast<Vector4>(&local_20), pointer_cast<Vector4>(forward), pointer_cast<Vector4>(backward));
                    step_vector_toward_target(game, state, pointer_cast<Vector4>(forward), &local_20, self->ratio);
                    local_4 = 1.0f;
                    step_value_toward_target(game, address_of(self->current_amount), &local_4, psp_sub(1.0f, self->factor), self->ratio);
                } else {
                    approach_vector_by_fraction(game, state, pointer_cast<Vector4>(forward), self->ratio);
                    local_0 = 1.0f;
                    approach_value_by_fraction(game, address_of(self->current_amount), &local_0, self->ratio);
                }
                if (state->x == forward->x &&
                    state->y == forward->y &&
                    state->z == forward->z &&
                    state->w == forward->w &&
                    self->current_amount == 1.0f)
                    changed = 1u;
            }
        }
        self->fCC = 0.0f;
        if (changed != 0u) {
            if (self->repeat == 0u) {
                changed = 1u;
            } else if (self->flip == 0u) {
                call_virtual(game, self, 0x19Cu, {self});
                changed = 0u;
            } else {
                mActor_flip(game, pointer_cast<Object_089D83F4>(self));
                changed = 0u;
            }
        }
    }
    if ((self->flags & 0x40000u) == 0u) return 1u;
    GT_LOCAL(Vector4, vector, 0x40u);
    const Ptr<Vector4> stored = address_of(self->fD0);
    if (self->current_amount == 1.0f) {
        vector.x = state->x;
        vector.y = state->y;
        vector.z = state->z;
        vector.w = state->w;
    } else {
        scale_box_about_center(game, &vector, state, self->current_amount);
    }
    if (!(stored->x == vector.x &&
          stored->y == vector.y &&
          stored->z == vector.z &&
          stored->w == vector.w)) {
        if (stored != address_of(vector)) {
            stored->w = vector.w;
            stored->x = vector.x;
            stored->y = vector.y;
            stored->z = vector.z;
        }
        local_14 = vector.x;
        local_10 = vector.y;
        local_C = vector.z;
        local_8 = vector.w;
        set_bounds_2(game, self->target_object, &local_14, &local_10, &local_C, &local_8);
    }
    return changed;
}

} // namespace gt::game
