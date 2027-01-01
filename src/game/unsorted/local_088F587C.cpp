// Functions that share the helpers of this file.
#include "gt/globals/08CE9.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0894.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// a + b where a NaN in `a` wins over one in `b`, as in the original's add.s.
static float add_in_order(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : a + b; }

} // namespace

// Fills the 0x3C-byte record `out` from the car object `source` (`id` is stored at +2), unless the holder's byte +2 is
// set. The weight at +0x2C comes from two curves of the gear's group.
GT_FUNCTION(0x088F587Cu, fill_record_from_car, Void, (Game &game, Ptr<Object_088F587C> out, Ptr<Car> source, u32 id)) {
    GT_FRAME(0x40u);
    const Ptr<CarState> holder = source->state;
    if (holder->f2 != 0u) return;
    const u32 reduced = func_08949A08(game, source->record);
    const Ptr<Object_088F587C_state> state = get_indexed_state_member(game, source, id);
    const Ptr<Object_088F587C_pose> pose = func_0893C780(game, source, id);
    float weight = 0.0f;
    if (state->f10C != 0u) {
        const u32 gear = state->gear;
        u32 group = 0u;
        if (gear < 0x17u) {
            const u32 gear_bit = 1u << gear;
            if ((gear_bit & 0x703Cu) != 0u) {
                group = 1u;
            } else if ((gear_bit & 0x00700040u) != 0u) {
                group = 2u;
            }
        }
        float scale = state->scale;
        if (reduced != 0u) scale = scale * 0.8f;
        const u32 offset = group * 132u;
        constexpr u32 curves = &g_suspension_record;
        const float across = evaluate_curve_at(game, curves + offset + 0x20u, scale);
        const float along = evaluate_curve_at(game, curves + offset + 0x6Cu, state->f100);
        const Ptr<Object_088F587C_settings> settings = curves + offset;
        weight = sqrt_or_zero(game, add_in_order(across * across, along * along));
        const float over = state->f4C - settings->f7C;
        if (0.0f < over) weight = add_in_order(psp_mul(over, settings->weight_factor), weight);
        if (state->gear == 8u) {
            weight = 0.0f;
        } else {
            if (!(weight == 0.0f)) weight = add_in_order(settings->weight_bias, weight);
            if (1.0f < weight) weight = 1.0f;
        }
    }
    const u32 tag = func_089552F4(game, source);
    out->tag = tag;
    out->id = id;
    out->gear = state->gear;
    const u32 pose_value = pose->f10;
    out->f2C = weight;
    out->f18 = pose_value;
    out->f14 = add_in_order(holder->euler[2u], state->angle_offset);
    out->position_x = add_in_order(holder->position[0u], state->x_offset);
    out->fC = state->fBC;
    out->position_y = bits_of(add_in_order(state->y_offset, holder->position[1u])) ^ 0x80000000u;
    for (u32 i = 0u; i < 4u; ++i) out->f1C[i] = pose->f18[i];
    const float shift = psp_mul(out->f20, -0.05f);
    out->f28 = add_in_order(shift, out->f28);
    out->f30 = state->f3C;
    out->f34 = state->f30;
    out->f38 = state->f34;
}

} // namespace gt::game
