// Functions that share the helpers of this file.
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
GT_FUNCTION(0x0889B0B0u, func_0889B0B0, Void, (Game &game, u32 self, u32 origin, u32 first_point, u32 second_point)) {
    Frame frame(game, 0x30u);
    const Saved saved(game, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    save_floats(game, frame, 0x20u, 1u);
    const float one = 1.0f;
    const float ox = float_at(game, origin), oy = float_at(game, origin + 4u), oz = float_at(game, origin + 8u);
    const float ax = float_at(game, first_point) - ox;
    const float ay = float_at(game, first_point + 4u) - oy;
    const float az = float_at(game, first_point + 8u) - oz;
    const float bx = float_at(game, second_point) - ox;
    const float by = float_at(game, second_point + 4u) - oy;
    const float bz = float_at(game, second_point + 8u) - oz;
    put_float(game, frame.at(8u), bz);
    put_float(game, frame.at(0u), bx);
    put_float(game, frame.at(4u), by);
    const float length = add_ordered_r2007(add_ordered_r2007(psp_mul(ax, ax), psp_mul(ay, ay)), psp_mul(az, az));
    const float scale = one / std::sqrt(length);
    put_float(game, self + 8u, mul_ordered_r2007(az, scale));
    put_float(game, self, mul_ordered_r2007(ax, scale));
    put_float(game, self + 4u, mul_ordered_r2007(ay, scale));
    const u32 third = self + 0x20u;
    func_088996D8(game, third, self, frame.at(0u));
    const float tx = float_at(game, third), ty = float_at(game, third + 4u), tz = float_at(game, third + 8u);
    const float third_length = add_ordered_r2007(add_ordered_r2007(psp_mul(tx, tx), psp_mul(ty, ty)), psp_mul(tz, tz));
    const float third_scale = one / std::sqrt(third_length);
    put_float(game, third + 8u, mul_ordered_r2007(third_scale, tz));
    put_float(game, third + 4u, mul_ordered_r2007(third_scale, ty));
    put_float(game, third, mul_ordered_r2007(third_scale, tx));
    func_088996D8(game, self + 0x10u, third, self);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x2Cu, 0u);
    put_float(game, self + 0x30u, float_at(game, origin));
    put_float(game, self + 0x34u, float_at(game, origin + 4u));
    const float origin_z = float_at(game, origin + 8u);
    put_float(game, self + 0x3Cu, one);
    put_float(game, self + 0x38u, origin_z);
}

// Runs a pass over the state block in its frame: calls 08B7470C once, then loops 08B7394C; a status other than 0/5 or a non-zero
// callback(state, argument) returns 3, status 5 returns 5, otherwise 08B75204 and again. f20-f31 are stored in the block;
// the original also reloads them from there on return, which is not written here (seen only if a callee overwrites those slots).
GT_FUNCTION(0x08B7527Cu, func_08B7527C, Word, (Game &game, u32 callback, u32 callback_argument)) {
    Frame frame(game, 0xF20u);
    const u32 state = frame.at(0u);
    put(game, state + 0xEB4u, callback);
    put(game, state + 0xEB8u, callback_argument);
    const Saved saved(game, frame, {{31u, 0xEE4u}, {30u, 0xEE0u}, {23u, 0xEDCu}, {22u, 0xED8u}, {21u, 0xED4u}, {20u, 0xED0u},
                                    {19u, 0xECCu}, {18u, 0xEC8u}, {17u, 0xEC4u}, {16u, 0xEC0u}});
    save_floats(game, frame, 0xEF0u, 12u);
    func_08B7470C(game, state, state + 0xF20u, word(game, state + 0xEE4u));
    for (;;) {
        const u32 status = func_08B7394C(game, state, state + 0x4E8u);
        put(game, state + 0xEB0u, status);
        if (status != 0u && status != 5u) break;
        const u32 argument_now = word(game, state + 0xEB8u);
        const u32 target = word(game, state + 0xEB4u);
        if (call_address(game, target, {state, argument_now}).v0 != 0u) break;
        const u32 answer = word(game, state + 0xEB0u);
        if (answer == 5u) return answer;
        func_08B75204(game, state, state + 0x4E8u);
    }
    put(game, state + 0xEB0u, 3u);
    return word(game, state + 0xEB0u);
}

} // namespace gt::game
