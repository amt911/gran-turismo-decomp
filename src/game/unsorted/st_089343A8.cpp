// Structured rewrites of functions from 089343A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089343A8 {

using namespace gt::game::structured;

namespace {

// One FPU instruction each, kept out of line so the operand order and the sign of a NaN stay as the original's.
[[gnu::noinline]] static float mul_r387(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r387(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r387(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r387(float fs, float ft) { return fs / ft; }

} // namespace

} // namespace st_089343A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089343A8;

// Picks a scale (*a2) and a value (*a3) from the curve at 0x08CF2990, using the input number key/2 (a1) of this and the distance at
// +0x34 of the entry 0x08955300(this) gives. An entry with mode byte 0 gets scale 0 and the flat value.
GT_FUNCTION(0x0893B160u, get_wheel_curve_outputs, Void, (Game &game, Ptr<Car> self, s32 key, Ptr<float> out_scale, Ptr<float> out_value)) {
    constexpr Ptr<Object_0893B160_curve> curve = pointer_cast<Object_0893B160_curve>(&g_wheel_curve_table);
    GT_FRAME(0x20u);
    const Ptr<CarRecord> inputs = self->record;
    const Ptr<Object_0893B160_entry> entry = get_indexed_state_member(game, self, static_cast<u32>(key));
    if (entry->f10C == 0u) {
        bits(*out_value) = g_wheel_curve_output_bits;
        *out_scale = 0.0f;
        return;
    }
    const float input = inputs->vehicle_state.fB8[key >> 1];
    const float low_edge = float_of(0x3E0A3D71u);
    float axis;
    if (input < low_edge) {
        axis = curve->f34;
    } else if (float_of(0x3EB5C290u) < input) {
        axis = curve->f38;
    } else {
        const float low = curve->f34;
        const float high = curve->f38;
        axis = add_r387(low, div_r387(mul_r387(sub_r387(input, low_edge), sub_r387(high, low)), float_of(0x3E6147AFu)));
    }
    float distance = entry->distance;
    if (distance < 0.0f) distance = -distance;
    const float normalized = distance / 100.0f;
    const float gain = curve->gain;
    const float near = curve->near_distance;
    float scale = mul_r387(axis, mul_r387(mul_r387(normalized, normalized), gain));
    float value;
    if (distance < near) {
        value = curve->f48;
    } else {
        const float far = curve->f44;
        if (far < distance) {
            value = curve->f4C;
        } else {
            const float start = curve->f48;
            const float end = curve->f4C;
            value = add_r387(start, div_r387(mul_r387(sub_r387(distance, near), sub_r387(end, start)), sub_r387(far, near)));
        }
    }
    const float cap = curve->cap;
    if (cap < scale) scale = cap;
    *out_value = value;
    *out_scale = scale;
}

} // namespace gt::game
