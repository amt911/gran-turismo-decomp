// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Reinitialises the global list at 0x08D75F5C: walks and releases its nodes, resets its fields and frees the head node.
void reset_global_list(Game &game) {
    Frame frame(game, 0x20u);
    const u32 head = 0x08D75F5Cu;
    u32 cursor = word(game, head + 4u);
    while (cursor != word(game, head)) {
        const u32 previous = cursor - 4u;
        func_08BB1534(game);
        cursor = previous;
    }
    func_08BB1324(game, head, word(game, head), word(game, head + 4u));
    put(game, head + 0xCu, 0x08D75F68u);
    put(game, head + 0x10u, 0u);
    put(game, head + 0x1Cu, 0u);
    put(game, head + 0x20u, 0u);
    put(game, head + 0x24u, 0u);
    put(game, head + 0x14u, 0u);
    func_08BB1304(game, word(game, head), word(game, head + 4u));
    const u32 node = word(game, head);
    if (node != 0u) gt_libc_free(game, node);
}

// Floating-point operations of the look-at matrix, with the NaN payload the original propagates (the chosen operand).
bool float_nan(float value) {
    return (std::bit_cast<u32>(value) & 0x7FFFFFFFu) > 0x7F800000u;
}
float float_quiet(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) | 0x00400000u);
}
float float_neg(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u);
}
float mul_pick(float first, float second, bool keep_first) {
    if ((std::isinf(first) && second == 0.0f) || (std::isinf(second) && first == 0.0f)) {
        return std::bit_cast<float>(0x7FC00000u);
    }
    if (float_nan(first) && float_nan(second)) return float_quiet(keep_first ? first : second);
    return first * second;
}
float add_pick(float first, float second, bool keep_first) {
    if (float_nan(first) && float_nan(second)) return float_quiet(keep_first ? first : second);
    return first + second;
}
float sub_pick(float first, float second, bool keep_first) {
    if (float_nan(first) && float_nan(second)) return float_quiet(keep_first ? first : second);
    return first - second;
}
float div_pick(float first, float second, bool keep_first) {
    if (float_nan(first) && float_nan(second)) return float_quiet(keep_first ? first : second);
    return first / second;
}

} // namespace

// Resets the global list at 0x08D75F5C.
GT_FUNCTION(0x088B276Cu, func_088B276C, Void, (Game &game)) {
    reset_global_list(game);
}

// func_088B276C with other constants: resets the same global list.
GT_FUNCTION(0x088B8234u, func_088B8234, Void, (Game &game)) {
    reset_global_list(game);
}

// Builds a look-at matrix at m from eye, target and up (the third up component is the caller's stack argument).
// Normalises target-eye and the side vector, writes the axes and zeros/ones, then calls func_08B4E9D4(m, tmp) with a
// translation-only temporary matrix at sp. Void; arguments are m and the eight float registers f12..f19.
GT_FUNCTION(0x08B509ECu, func_08B509EC, Void, (Game &game, u32 m, float eye_x, float eye_y, float eye_z,
                                                float target_x, float target_y, float target_z, float up_x, float up_y)) {
    Frame frame(game, 0x50u);
    const u32 t = frame.at(0u);
    const float up_z = float_at(game, frame.at(0x50u));
    const float one = 1.0f;
    float dx = sub_pick(target_x, eye_x, true);
    float dy = sub_pick(target_y, eye_y, true);
    float dz = sub_pick(target_z, eye_z, true);
    float len_sq = mul_pick(dx, dx, true);
    const float dy_sq = mul_pick(dy, dy, true);
    const float dz_sq = mul_pick(dz, dz, true);
    len_sq = add_pick(len_sq, dy_sq, true);
    const float neg_x = float_neg(eye_x);
    const float neg_y = float_neg(eye_y);
    len_sq = add_pick(len_sq, dz_sq, true);
    put_float(game, m + 0x3Cu, one);
    const float neg_z = float_neg(eye_z);
    len_sq = std::sqrt(len_sq);
    put(game, m + 0x30u, 0u);
    put(game, m + 0x34u, 0u);
    put(game, m + 0x38u, 0u);
    put(game, m + 0xCu, 0u);
    put(game, m + 0x1Cu, 0u);
    put(game, m + 0x2Cu, 0u);
    put_float(game, t + 0x3Cu, one);
    put_float(game, t, one);
    put_float(game, t + 0x14u, one);
    const float inv_len = div_pick(one, len_sq, true);
    put_float(game, t + 0x28u, one);
    put_float(game, t + 0x30u, neg_x);
    put_float(game, t + 0x34u, neg_y);
    put_float(game, t + 0x38u, neg_z);
    put(game, t + 0x10u, 0u);
    put(game, t + 0x20u, 0u);
    put(game, t + 4u, 0u);
    put(game, t + 0x24u, 0u);
    put(game, t + 8u, 0u);
    dx = mul_pick(dx, inv_len, true);
    dy = mul_pick(dy, inv_len, true);
    dz = mul_pick(dz, inv_len, false);
    put(game, t + 0x18u, 0u);
    const float a = mul_pick(up_z, dx, true);
    float b = mul_pick(up_z, dy, true);
    const float c = mul_pick(up_y, dz, true);
    float d = mul_pick(up_x, dz, false);
    up_y = mul_pick(up_y, dx, false);
    up_x = mul_pick(up_x, dy, false);
    b = sub_pick(b, c, true);
    d = sub_pick(d, a, true);
    const float neg_dx = float_neg(dx);
    up_y = sub_pick(up_y, up_x, true);
    float side_sq = mul_pick(b, b, true);
    const float side_sq_y = mul_pick(d, d, true);
    const float side_sq_z = mul_pick(up_y, up_y, true);
    const float neg_dy = float_neg(dy);
    const float neg_dz = float_neg(dz);
    side_sq = add_pick(side_sq, side_sq_y, false);
    put_float(game, m + 8u, neg_dx);
    side_sq = add_pick(side_sq, side_sq_z, true);
    put_float(game, m + 0x18u, neg_dy);
    side_sq = std::sqrt(side_sq);
    put_float(game, m + 0x28u, neg_dz);
    put(game, t + 0xCu, 0u);
    put(game, t + 0x1Cu, 0u);
    put(game, t + 0x2Cu, 0u);
    const float inv_side = div_pick(one, side_sq, true);
    up_y = mul_pick(up_y, inv_side, true);
    d = mul_pick(d, inv_side, true);
    b = mul_pick(b, inv_side, false);
    float e = mul_pick(dx, up_y, false);
    float g = mul_pick(dz, d, false);
    float h = mul_pick(dy, b, false);
    dx = mul_pick(dx, d, true);
    dy = mul_pick(dy, up_y, true);
    dz = mul_pick(dz, b, true);
    put_float(game, m, b);
    h = sub_pick(h, dx, true);
    g = sub_pick(g, dy, true);
    e = sub_pick(e, dz, true);
    put_float(game, m + 0x10u, d);
    put_float(game, m + 0x24u, h);
    put_float(game, m + 4u, g);
    put_float(game, m + 0x14u, e);
    put_float(game, m + 0x20u, up_y);
    func_08B4E9D4(game, m, t);
}

} // namespace gt::game
