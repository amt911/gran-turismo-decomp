// Functions that share the helpers of this file.
#include "gt/globals/08CE3.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}

float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}

} // namespace

// a0 = object, a1 = index. Returns a value in f0, limited to the range [global 0x08CE30AC, data + 0x1360].
GT_FUNCTION(0x088BDEE0u, compute_target_speed_at_index, Float, (Game &game, Ptr<Object_088BBA00_1> self, u32 index)) {
    constexpr u32 kLimitState = &g_08CE3090;
    constexpr u32 kLowerLimit = &g_08CE30AC;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_088C50B8, holder, 0u);
    const Ptr<Object_088BC9A8> link = address_of(self->f4);
    const Ptr<Object_088BB57C> car = self->f24;
    const Ptr<Object_088BBED4> source = self->f1C;
    const u32 kind_byte = car->f10;
    const Ptr<Object_088BB664_1> point = self->f18;
    func_088C50B8(game, &holder, source, kind_byte);
    const Ptr<Object_088BB664> record = func_088C50C4(game, pointer_cast<Object_088C50C4>(&holder), index);
    const Ptr<Object_088984E4> first = self->f0;
    const Ptr<Object_088BB4B8_1> settings = self->f14;
    const u32 state = func_088B1A0C(game, first);
    u32 selector = 1u;
    if (state != 2u) selector = (state ^ 3u) != 0u ? 0u : 2u;
    const float base = blend_directional_curve_value(game, record, point, link, settings, selector);
    const float scale = iterate_square_root_estimate(game, record, point, base);

    const Ptr<Object_088BC31C_scale_object> data = link->f4;
    float grip = point->fC;
    const s32 category = data->f3;
    const float factor = point->f8;
    const float offset = point->f10;
    if (category == 0) grip = 1.0f;

    Ptr<Object_088BB4B8_1> tune = self->f14;
    if (tune->fE != 0u && category == 2 && car->fA5 == 0u) {
        const float low = evaluate_curve_by_bisection(game, address_of(tune->fB4), grip);
        const float high = evaluate_curve_by_bisection(game, address_of(self->f14->fC0), grip);
        grip = psp_add(grip, lerp_by_random_value(game, car, low, high));
        tune = self->f14;
    }
    const u32 enabled = tune->fD;
    float result = hot::psp_mul(grip, factor);
    if (enabled != 0u && (car->f48 & 0x3Eu) != 0u) {
        const Ptr<Object_088BC31C_scale_object> current = link->f4;
        float amount = car->f78;
        const s32 current_category = current->f3;
        const float weight = tune->f98;
        if (current_category == 0) amount = 1.0f;
        amount = hot::psp_mul(amount, weight);
        result = hot::psp_mul(result, psp_sub(1.0f, amount));
    }

    const s32 angle = s8(record->f2);
    float bias = 0.0f;
    if (angle >= -0x7E) bias = hot::psp_mul(static_cast<float>(angle), std::bit_cast<float>(0x3E8E38E4u));
    const u32 slot = static_cast<u32>(record->f12);
    const Ptr<CarRecord> shared = link->f0;
    const u32 locked = shared->f1318[slot];
    const float shift = psp_add(offset, bias);
    if (locked == 0u) {
        result = hot::psp_mul(result, evaluate_curve_by_bisection(game, address_of(tune->f160), shared->f4A8[0u].f8[0u]));
    }

    const float scaled = hot::psp_mul(result, scale);
    const s32 ready = s8_at(game, kLimitState);
    result = psp_add(scaled, shift);
    if (ready != 0) {
    } else if (static_cast<u32>(cxa_guard_acquire(game, kLimitState)) != 0u) {
        put(game, kLowerLimit, 0x40B1C71Du);
        cxa_guard_release(game, kLimitState);
    }

    const float upper = link->f0->f1360;
    if (upper < result) {
        result = upper;
    } else {
        const float lower = float_at(game, kLowerLimit);
        if (result < lower) result = lower;
    }
    return result;
}

} // namespace gt::game
