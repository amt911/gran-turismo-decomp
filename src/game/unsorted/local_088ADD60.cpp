// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU's NaN propagation as the recompiled original has it: the left operand wins, and a signaling NaN is quieted.
inline bool fpu_is_nan(u32 bits) { return (bits & 0x7FFFFFFFu) > 0x7F800000u; }
inline float fpu_add(float left, float right) {
    const u32 a = bits_of(left);
    const u32 b = bits_of(right);
    if (fpu_is_nan(a)) return float_of(a | 0x00400000u);
    if (fpu_is_nan(b)) return float_of(b | 0x00400000u);
    return left + right;
}
inline float fpu_sub(float left, float right) {
    const u32 a = bits_of(left);
    const u32 b = bits_of(right);
    if (fpu_is_nan(a)) return float_of(a | 0x00400000u);
    if (fpu_is_nan(b)) return float_of(b | 0x00400000u);
    return left - right;
}
inline float fpu_mul(float left, float right) {
    const u32 a = bits_of(left);
    const u32 b = bits_of(right);
    if (fpu_is_nan(a)) return float_of(a | 0x00400000u);
    if (fpu_is_nan(b)) return float_of(b | 0x00400000u);
    if ((std::isinf(left) && right == 0.0f) || (std::isinf(right) && left == 0.0f)) return float_of(0x7FC00000u);
    return left * right;
}
inline float fpu_mul_right(float left, float right) {
    const u32 a = bits_of(left);
    const u32 b = bits_of(right);
    if (fpu_is_nan(b)) return float_of(b | 0x00400000u);
    if (fpu_is_nan(a)) return float_of(a | 0x00400000u);
    if ((std::isinf(left) && right == 0.0f) || (std::isinf(right) && left == 0.0f)) return float_of(0x7FC00000u);
    return left * right;
}

} // namespace

// (receiver, other): contact test. Rejects on the +0x10 axis (|difference| > 4.0), on the two box gaps at
// +0x4C/+0x50 against other's +0x54/+0x58 and their +0x5C/+0x60 half sizes, and on the distance between the
// +0x2C/+0x30 points against the +0x3C4 radii. The +0x14/+0x28 angles of both objects then rotate the +8/+0xC and
// +0x1C/+0x20 directions; each of other's eight 0x44-byte records holding a zero at +0x84 is swept against the
// receiver's eight 0x28-byte records at +0x280, and the nearest accepted sweep point is kept in the receiver:
// +0x3C8 the parameter, +0x3CC the inner index, +0x3D0 the outer one, +0x3F0/+0x3F4 the point, +0x439 the "found"
// byte, +0x43D / other's +0x43C or +0x43D the "reported" bytes from the stored index. Answers 1 when a hit was kept,
// 0 otherwise (including when the receiver already holds a closer one).
GT_FUNCTION(0x088ADD60u, test_body_contact, Word, (Game &game, Ptr<Object_088AB42C> receiver, Ptr<Object_088AB42C> other)) {
    GT_FRAME(0x110u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    GT_LOCAL(float, local_20, 0x20u);
    GT_LOCAL(float, local_28, 0x28u);
    GT_LOCAL(float, local_30, 0x30u);
    GT_LOCAL(float, local_38, 0x38u);
    GT_LOCAL(float, local_40, 0x40u);
    GT_LOCAL(float, local_48, 0x48u);
    GT_LOCAL(float, local_50, 0x50u);
    GT_LOCAL(float, local_58, 0x58u);
    GT_LOCAL(float, local_60, 0x60u);
    GT_LOCAL(float, local_68, 0x68u);
    GT_LOCAL(float, local_70, 0x70u);
    GT_LOCAL(float, local_78, 0x78u);
    GT_LOCAL(float, local_80, 0x80u);
    GT_LOCAL(float, local_88, 0x88u);
    GT_LOCAL(Object_088AB868_2, local_A0, 0xA0u);
    const auto f = [&](u32 offset) { return float_at(game, frame.at(offset)); };
    const auto fs = [&](u32 offset, float value) { put_float(game, frame.at(offset), value); };
    if (4.0f < std::fabs(fpu_sub(receiver->pose.fC, other->pose.fC))) {
        return 0u;
    }
    const float gap_x = fpu_sub(other->motion.f18, receiver->motion.f10);
    if (gap_x < 0.0f) {
        return 0u;
    }
    const float gap_y = fpu_sub(other->motion.f1C, receiver->motion.f14);
    if (gap_y < 0.0f) {
        return 0u;
    }
    if (fpu_add(other->motion.offer, receiver->motion.offer) < gap_x) {
        return 0u;
    }
    if (fpu_add(float_at(game, other + 0x60u), float_at(game, receiver + 0x60u)) < gap_y) {
        return 0u;
    }
    // The +0x2C/+0x30 gap vector and its squared length, then the +8/+0xC direction stepped towards it.
    fs(0x50u, other->f2C.x);
    fs(0x54u, other->f2C.y);
    subtract_vector2(game, &local_50, &local_50, address_of(receiver->f2C.x));
    const float span = func_08B4A708(game, pointer_cast<Object_088AB868_2>(&local_50));
    fs(0x58u, other->pose.x);
    fs(0x5Cu, other->pose.y);
    subtract_vector2(game, &local_58, &local_58, address_of(receiver->pose.x));
    const float direction_x = f(0x58u);
    const float direction_y = f(0x5Cu);
    fs(0x60u, direction_x);
    fs(0x64u, direction_y);
    // -(direction . gap): only a positive magnitude is stepped.
    const float reach_x = fpu_mul(-direction_x, f(0x50u));
    const float reach_y = fpu_mul(direction_y, f(0x54u));
    const float reach = fpu_sub(reach_x, reach_y);
    if (0.0f < reach) {
        if (!(span <= reach)) {
            const float step = reach / span;
            fs(0x48u, f(0x50u));
            fs(0x4Cu, f(0x54u));
            scale_vector2(game, &local_48, step);
            add_vector2(game, &local_60, &local_60, &local_48);
        } else {
            add_vector2(game, &local_60, &local_60, &local_50);
        }
    }
    const float distance = std::sqrt(func_08B4A708(game, pointer_cast<Object_088AB868_2>(&local_60)));
    if (fpu_add(receiver->radius, other->radius) < distance) {
        return 0u;
    }
    // The +0x1C/+0x20 gap rotated by the two angle pairs of both objects.
    fs(0x68u, other->wheel_pose.x);
    fs(0x6Cu, other->wheel_pose.y);
    subtract_vector2(game, &local_68, &local_68, address_of(receiver->wheel_pose.x));
    const float turn_x = fpu_sub(other->pose.angle, receiver->pose.angle);
    const float turn_y = fpu_sub(other->wheel_pose.angle, receiver->wheel_pose.angle);
    compute_sine_and_cosine(game, frame.at(0x00u), &local_4, -receiver->pose.angle);
    bits(local_A0.f10) = 0xFFFFFFFFu;
    compute_sine_and_cosine(game, &local_8, &local_C, -receiver->wheel_pose.angle);
    {
        const float dir_x = f(0x58u), dir_y = f(0x5Cu);
        const float d_x = f(0x68u), d_y = f(0x6Cu);
        const float sin1 = f(0x00u), cos1 = f(0x04u), sin2 = f(0x08u), cos2 = f(0x0Cu);
        const float dir_x_sin1 = fpu_mul(dir_x, sin1);
        const float cos1_dir_y = fpu_mul(cos1, dir_y);
        const float d_x_sin2 = fpu_mul(d_x, sin2);
        const float cos2_d_y = fpu_mul(cos2, d_y);
        const float dir_x_cos1 = fpu_mul(dir_x, cos1);
        const float dir_y_sin1 = fpu_mul(dir_y, sin1);
        const float d_x_cos2 = fpu_mul(d_x, cos2);
        const float d_y_sin2 = fpu_mul(d_y, sin2);
        const float rot_74 = fpu_add(dir_x_sin1, cos1_dir_y);
        const float rot_70 = fpu_sub(dir_x_cos1, dir_y_sin1);
        const float rot_7c = fpu_add(d_x_sin2, cos2_d_y);
        const float rot_78 = fpu_sub(d_x_cos2, d_y_sin2);
        fs(0x70u, rot_70);
        fs(0x74u, rot_74);
        fs(0x78u, rot_78);
        fs(0x7Cu, rot_7c);
    }
    compute_sine_and_cosine(game, &local_10, &local_14, turn_x);
    compute_sine_and_cosine(game, &local_18, &local_1C, turn_y);
    float best = 2.0f;             // the parameter of the kept hit
    s32 best_outer = -1;
    float best_x = 0.0f, best_y = 0.0f;
    for (u32 i = 0u; i != 8u; ++i) {
        if (word(game, other + 0x84u + i * 0x44u) != 0u) continue;
        const Ptr<Object_088ADD60_element> record = other + 0x280u + i * 0x28u;
        {
            const float x = record->f4.x;
            const float y = record->f4.y;
            const float sin1 = f(0x14u), cos1 = f(0x10u), sin2 = f(0x1Cu), cos2 = f(0x18u);
            const float y_sin1 = fpu_mul(y, sin1);
            const float x_cos1 = fpu_mul_right(x, cos1);
            const float y_sin2 = fpu_mul(y, sin2);
            const float x_cos2 = fpu_mul_right(x, cos2);
            const float y_cos1 = fpu_mul(y, cos1);
            const float x_sin1 = fpu_mul_right(x, sin1);
            const float y_cos2 = fpu_mul(y, cos2);
            const float x_sin2 = fpu_mul(x, sin2);
            const float rec_84 = fpu_add(x_cos1, y_sin1);
            const float rec_80 = fpu_sub(x_sin1, y_cos1);
            const float rec_8c = fpu_add(x_cos2, y_sin2);
            const float rec_88 = fpu_sub(x_sin2, y_cos2);
            fs(0x80u, rec_80);
            fs(0x84u, rec_84);
            fs(0x88u, rec_88);
            fs(0x8Cu, rec_8c);
        }
        add_vector2(game, &local_80, &local_80, &local_70);
        add_vector2(game, &local_88, &local_88, &local_78);
        for (u32 j = 0u; j != 8u; ++j) {
            const Ptr<Object_088ADD60_element> element = receiver + 0x280u + j * 0x28u;
            const float at_14 = element->f4.f10;
            const float at_18 = element->f4.f14;
            const float at_1c = element->f4.f18;
            const float upper_a = fpu_mul(f(0x88u), at_14);
            const float upper_b = fpu_mul(f(0x8Cu), at_18);
            const float upper_inner = fpu_add(upper_a, upper_b);
            const float lower_a = fpu_mul(f(0x80u), at_14);
            const float lower_b = fpu_mul(f(0x84u), at_18);
            const float upper = fpu_add(at_1c, upper_inner);
            const float lower_inner = fpu_add(lower_a, lower_b);
            const float lower = fpu_add(lower_inner, at_1c);
            if (0.0f < upper) continue;
            if (lower < 0.0f) continue;
            // The element's +4/+8 and +0xC/+0x10 corners and the sweep point, all relative to sp+0x80.
            fs(0x40u, element->f4.x);
            fs(0x44u, element->f4.y);
            subtract_vector2(game, &local_40, &local_40, &local_80);
            fs(0x90u, f(0x40u));
            fs(0x94u, f(0x44u));
            fs(0x38u, element->f4.f8);
            fs(0x3Cu, element->f4.fC);
            subtract_vector2(game, &local_38, &local_38, &local_80);
            fs(0x98u, f(0x38u));
            fs(0x9Cu, f(0x3Cu));
            fs(0x30u, f(0x88u));
            fs(0x34u, f(0x8Cu));
            subtract_vector2(game, &local_30, &local_30, &local_80);
            fs(0xA0u, f(0x30u));
            fs(0xA4u, f(0x34u));
            const float side_a = cross_vector2(game, frame.at(0x90u), &local_A0);
            const float side_b = cross_vector2(game, frame.at(0x98u), &local_A0);
            if (side_a < 0.0f && side_b < 0.0f) continue;
            if (0.0f < side_a && 0.0f < side_b) continue;
            const float width = fpu_sub(lower, upper);
            float step = 1.0f;
            if (width != 0.0f) step = lower / width;
            const float base = receiver->pose.f0;
            const float top = receiver->wheel_pose.f0;
            const float top_gap = fpu_sub(top, base);
            const float scaled = fpu_mul_right(step, top_gap);
            const float parameter = fpu_add(base, scaled);
            if (parameter < 0.0f) continue;
            if (1.0f < parameter) continue;
            if (!(parameter < best)) continue;
            fs(0x20u, f(0xA0u));
            fs(0x24u, f(0xA4u));
            scale_vector2(game, &local_20, step);
            fs(0x28u, f(0x80u));
            fs(0x2Cu, f(0x84u));
            bits(local_A0.f10) = j;
            add_vector2(game, &local_28, &local_28, &local_20);
            best = parameter;
            best_outer = static_cast<s32>(i);
            best_x = f(0x28u);
            best_y = f(0x2Cu);
        }
    }
    if (best_outer < 0) {
        return 0u;
    }
    const u32 best_inner = bits(local_A0.f10);
    if (receiver->f439 != 0u && receiver->hit_distance < best) {
        return 0u;
    }
    receiver->hit_distance = best;
    receiver->inner_index = best_inner;
    receiver->outer_index = static_cast<u32>(best_outer);
    receiver->contact_result.f10 = best_x;
    receiver->contact_result.f14 = best_y;
    receiver->f439 = 1u;
    receiver->other_body = other;
    if (static_cast<s32>(best_inner) < 3) receiver->f43C = 1u;
    else if (best_inner - 4u < 3u) receiver->f43D = 1u;
    if (receiver->outer_index < 4u) other->f43C = 1u;
    else other->f43D = 1u;
    return 1u;
}

} // namespace gt::game
