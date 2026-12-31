// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

static float add_ordered_r2007(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : a + b; }
static float mul_ordered_r2007(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : psp_mul(a, b); }

} // namespace

// Builds a frame at `self` from an origin and two points: first axis = normalize(first - origin), third = normalize(cross of it with
// second - origin) through 088996D8, middle = cross(third, first); translation = origin, w = 1.
// Differs from the original only in the bits of a NaN, as the old C does (same arithmetic).
GT_FUNCTION(0x0889B0B0u, build_frame_from_points, Void, (Game &game, Ptr<Object_0889B0B0> self, Ptr<Vector3> origin, Ptr<Vector3> first_point, Ptr<Vector3> second_point)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector3, local_0, 0u);
    const Saved saved(game, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    save_floats(game, frame, 0x20u, 1u);
    const float one = 1.0f;
    const float ox = origin->x, oy = origin->y, oz = origin->z;
    const float ax = first_point->x - ox;
    const float ay = first_point->y - oy;
    const float az = first_point->z - oz;
    const float bx = second_point->x - ox;
    const float by = second_point->y - oy;
    const float bz = second_point->z - oz;
    local_0.z = bz;
    local_0.x = bx;
    local_0.y = by;
    const float length = add_ordered_r2007(add_ordered_r2007(psp_mul(ax, ax), psp_mul(ay, ay)), psp_mul(az, az));
    const float scale = one / std::sqrt(length);
    self->f0.z = mul_ordered_r2007(az, scale);
    self->f0.x = mul_ordered_r2007(ax, scale);
    self->f0.y = mul_ordered_r2007(ay, scale);
    const Ptr<Vector3> third = address_of(self->third_vector);
    cross_product(game, third, address_of(self->f0), &local_0);
    const float tx = third->x, ty = third->y, tz = third->z;
    const float third_length = add_ordered_r2007(add_ordered_r2007(psp_mul(tx, tx), psp_mul(ty, ty)), psp_mul(tz, tz));
    const float third_scale = one / std::sqrt(third_length);
    third->z = mul_ordered_r2007(third_scale, tz);
    third->y = mul_ordered_r2007(third_scale, ty);
    third->x = mul_ordered_r2007(third_scale, tx);
    cross_product(game, address_of(self->f10), third, address_of(self->f0));
    self->fC = 0u;
    self->f1C = 0u;
    self->f2C = 0u;
    self->origin_x = origin->x;
    self->origin_y = origin->y;
    const float origin_z = origin->z;
    self->f3C = one;
    self->origin_z = origin_z;
}

// Runs a pass over the state block in its frame: calls 08B7470C once, then loops 08B7394C; a status other than 0/5 or a non-zero
// callback(state, argument) returns 3, status 5 returns 5, otherwise 08B75204 and again. f20-f31 are stored in the block;
// the original also reloads them from there on return, which is not written here (seen only if a callee overwrites those slots).
GT_FUNCTION(0x08B7527Cu, walk_stack_frames, Word, (Game &game, u32 callback, u32 callback_argument)) {
    Frame frame(game, 0xF20u);
    const u32 state = frame.at(0u);
    put(game, state + 0xEB4u, callback);
    put(game, state + 0xEB8u, callback_argument);
    const Saved saved(game, frame, {{31u, 0xEE4u}, {30u, 0xEE0u}, {23u, 0xEDCu}, {22u, 0xED8u}, {21u, 0xED4u}, {20u, 0xED0u},
                                    {19u, 0xECCu}, {18u, 0xEC8u}, {17u, 0xEC4u}, {16u, 0xEC0u}});
    save_floats(game, frame, 0xEF0u, 12u);
    func_08B7470C(game, state, state + 0xF20u, word(game, state + 0xEE4u));
    for (;;) {
        const u32 status = build_frame_state(game, state, state + 0x4E8u);
        put(game, state + 0xEB0u, status);
        if (status != 0u && status != 5u) break;
        const u32 argument_now = word(game, state + 0xEB8u);
        const u32 target = word(game, state + 0xEB4u);
        if (call_address(game, target, {state, argument_now}).v0 != 0u) break;
        const u32 answer = word(game, state + 0xEB0u);
        if (answer == 5u) return answer;
        update_unwind_return_address(game, state, state + 0x4E8u);
    }
    put(game, state + 0xEB0u, 3u);
    return word(game, state + 0xEB0u);
}

} // namespace gt::game
