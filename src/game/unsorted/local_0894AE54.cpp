// Functions that share the helpers of this file.
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

bool nan_operand(float a, float b, float &out) {
    if (a != a) { out = std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u); return true; }
    if (b != b) { out = std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u); return true; }
    return false;
}

float fadd(float a, float b) {
    float r;
    return nan_operand(a, b, r) ? r : a + b;
}

float fsub(float a, float b) {
    float r;
    return nan_operand(a, b, r) ? r : a - b;
}

float fdiv(float a, float b) {
    float r;
    return nan_operand(a, b, r) ? r : a / b;
}

float fmul(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r;
    return nan_operand(a, b, r) ? r : a * b;
}

} // namespace

GT_FUNCTION(0x0894AE54u, func_0894AE54, Void, (Game &game, u32 self, u32 a1)) {
    const bool reset = (a1 & 0xFFu) != 0u;
    Frame frame(game, 0x50u);
    const u32 state = word(game, self + 8u);
    const u32 shared = word(game, self + 0xCu);
    const float step_time = func_0895549C(game, self);
    if (reset) {
        put(game, state + 0x6B8u, 0u);
        for (u32 wheel = 0u; wheel != 4u; ++wheel) put(game, func_08955300(game, self, wheel) + 0x80u, 0u);
        return;
    }
    float sum_x = 0.0f;
    float sum_y = 0.0f;
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const u32 record = func_08955300(game, self, wheel);
        const u32 contact = func_089554A8(game, self, wheel);
        const float dir_y = float_at(game, contact + 0x10u);
        const float dir_x = float_at(game, contact + 0xCu);
        const float neg_y = -dir_y;
        const float neg_x = -dir_x;
        const float speed = float_at(game, record + 0x74u);
        const float factor = float_at(game, record + 0x7Cu);
        const float lead_x = fsub(fmul(speed, neg_y), float_at(game, record + 0x44u));
        const float lead_y = fsub(fmul(speed, neg_x), float_at(game, record + 0x48u));
        const float base_x = fadd(lead_x, fmul(neg_y, factor));
        const float base_y = fadd(lead_y, fmul(neg_x, factor));
        const float lateral = fadd(float_at(game, record + 0x88u), float_at(game, record + 0x8Cu));
        float slip = 0.0f;
        float use_dir_y = dir_y;
        float use_dir_x = dir_x;
        if (float_at(game, record + 0x58u) != 0.0f) {
            const float angle = float_at(game, record + 0x34u);
            const float centre = float_at(game, record + 0x30u);
            if (!(angle < float_of(0xBFB1C71Du)) && !(float_of(0x3FB1C71Du) < angle)) {
                const float delta = fsub(centre, angle);
                const float low = float_of(0xBF0E38E4u);
                const float high = float_of(0x3F0E38E4u);
                if (!(delta < low) && !(high < delta)) {
                    float curve = fadd(fmul(dir_y, float_at(game, record + 0x2Cu)), fmul(dir_x, centre));
                    if (!(float_of(0x4031C71Du) < curve) && !(curve < float_of(0xC031C71Du))) {
                        if (high < curve) {
                            curve = fmul(fadd(fdiv(fsub(curve, high), float_of(0x400E38E4u)), 1.0f), float_of(0x3FC90FDBu));
                        } else if (curve < low) {
                            curve = fmul(fsub(fdiv(fadd(curve, high), float_of(0x400E38E4u)), 1.0f), float_of(0x3FC90FDBu));
                        } else {
                            curve = fmul(curve, float_of(0x4034F4ABu));
                        }
                        const float first = func_08B49CC8(game, curve);
                        const float second = func_08B499B8(game, fmul(angle, float_of(0x3F90C3BCu)));
                        slip = fmul(fmul(first, second), float_at(game, record + 0x58u));
                        use_dir_y = float_at(game, contact + 0x10u);
                        use_dir_x = float_at(game, contact + 0xCu);
                    }
                }
            }
        }
        float force_x = fsub(base_x, fmul(slip, use_dir_y));
        force_x = fsub(force_x, fmul(lateral, use_dir_x));
        float force_y = fsub(base_y, fmul(slip, use_dir_x));
        force_y = fadd(force_y, fmul(lateral, use_dir_y));
        put_float(game, record + 0x80u, force_x);
        sum_x = fadd(sum_x, force_x);
        const float torque = fsub(fmul(force_y, float_at(game, contact + 0x14u)), fmul(force_x, float_at(game, contact + 0x18u)));
        sum_y = fadd(sum_y, torque);
    }
    const u32 flags = u8_at(game, state + 1u);
    if (flags >= 0x7Du) {
        const float load = float_at(game, state + 0x698u);
        if (0.0f < load) {
            float lateral_gain = fmul(float_at(game, state + 0x6C8u), float_of(0x3E3851EBu));
            if (1.0f < lateral_gain) lateral_gain = 1.0f;
            else if (lateral_gain < -1.0f) lateral_gain = -1.0f;
            float steer_gain = fmul(float_at(game, state + 0x6F8u), float_of(0x3E22F983u));
            sum_x = fadd(sum_x, fmul(fmul(lateral_gain, load), float_of(0xC6992000u)));
            if (1.0f < steer_gain) steer_gain = 1.0f;
            else if (steer_gain < -1.0f) steer_gain = -1.0f;
            sum_y = fadd(sum_y, fmul(fmul(steer_gain, load), float_of(0xC765B000u)));
        }
    }
    const float scale = float_at(game, shared + 0x14Cu);
    float steer = float_at(game, state + 0x6F8u);
    const float previous = float_at(game, state + 0x568u);
    float second_state = float_at(game, state + 0x56Cu);
    const float torque_now = fmul(sum_y, scale);
    const float damping = fmul(second_state, float_of(0xC1A00000u));
    const float advance = fmul(step_time, torque_now);
    float rate = fmul(fsub(torque_now, previous), float_of(0x43FA0000u));
    put_float(game, state + 0x6E0u, torque_now);
    steer = fadd(steer, advance);
    rate = fadd(rate, damping);
    put_float(game, state + 0x6F8u, steer);
    rate = fmul(rate, float_of(0x3C88AB7Cu));
    second_state = fadd(second_state, rate);
    const float second_step = fmul(second_state, float_of(0x3C88AB7Cu));
    put_float(game, state + 0x56Cu, second_state);
    put_float(game, state + 0x568u, fadd(previous, second_step));
    if (float_of(0x40C90FDBu) < steer) {
        put_float(game, state + 0x6F8u, float_of(0x40C90FDBu));
    } else if (steer < float_of(0xC0C90FDBu)) {
        put_float(game, state + 0x6F8u, float_of(0xC0C90FDBu));
    }
    const float result = fdiv(sum_x, float_at(game, state + 0x5D8u));
    put_float(game, state + 0x6B8u, result);
    float_before(game, result);
}

} // namespace gt::game
