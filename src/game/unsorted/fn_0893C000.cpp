// Functions from 0893C000 on, in address order.
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_0893C54C(const float *angle) -> the angle wrapped into [-pi, pi] (one turn added or taken; beyond
// three half-turns func_0893C4F0 does it).
GT_FUNCTION(0x0893C54Cu, func_0893C54C, Float, (Game &game, u32 a0)) {
    const float angle = float_at(game, a0);
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0u), angle);
    const float pi = std::bit_cast<float>(0x40490FDBu), two_pi = std::bit_cast<float>(0x40C90FDBu), three_pi = std::bit_cast<float>(0x4116CBE4u);
    bool far = false;
    if (angle < -pi) {
        if (angle < -three_pi) far = true;
        else put_float(game, frame.at(0u), angle + two_pi);
    } else if (pi <= angle) {
        if (three_pi < angle) far = true;
        else put_float(game, frame.at(0u), angle - two_pi);
    }
    if (far) {
        return func_0893C4F0(game, frame.at(0u));
    }
    return float_at(game, frame.at(0u));
}

// func_0893C60C(a, b) -> angle(a) - angle(b), wrapped into [-pi, pi) by one turn.
GT_FUNCTION(0x0893C60Cu, func_0893C60C, Float, (Game &game, u32 a0, u32 b)) {
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    constexpr float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
    Frame frame(game, 0x20u);
    const float angle_a = func_0893C54C(game, a0);
    float difference = angle_a - func_0893C54C(game, b);
    if (kPi <= difference) {
        difference = difference - kTwoPi;
    } else if (difference < -kPi) {
        difference = difference + kTwoPi;
    }
    return difference;
}

// func_0893C780(this, i) -> &this->array10[i] (stride 0x38).
GT_FUNCTION(0x0893C780u, func_0893C780, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0x10u) + a1 * 0x38u;
}

// Fade level and phase for a frame of a timed display.
GT_FUNCTION(0x0893C798u, func_0893C798, Float, (Game &game, s32 frames, u32 phase, float value)) {
    if (frames >= 0x2D0) {
        value = 0.0f;
        put(game, phase, 0u);
    } else {
        const float left = static_cast<float>(0x2D0 - frames);
        if (frames >= 0x294) {
            value = hot::psp_mul(value, left) / 60.0f;
            put(game, phase, 1u);
        } else if (frames < 0x3C) {
            value = 0.0f;
            put(game, phase, 0u);
        } else {
            put(game, phase, 2u);
        }
    }
    return value;
}

GT_FUNCTION(0x0893C804u, func_0893C804, Void, (Game &)) {
}

// func_0893C968(this): for the four wheels, entry i (kEntryAt) = {v0, v2, -v1} of the three components
// func_0893C80C(this, i, j, func_0893C91C(this, i)) gives.
GT_FUNCTION(0x0893C968u, func_0893C968, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    for (u32 i = 0; i < 4u; ++i) {
        const u32 entry = func_0893C780(game, self, i);
        const float t = func_0893C91C(game, self, i);
        for (u32 j = 0; j < 3u; ++j)
            put(game, frame.at(4u * j), std::bit_cast<u32>(func_0893C80C(game, self, i, j, t)));
        put(game, entry + 0x0u, word(game, frame.at(0u)));
        put(game, entry + 0x4u, word(game, frame.at(8u)));
        put(game, entry + 0x8u, std::bit_cast<u32>(-float_at(game, frame.at(4u))));
    }
}

// 0x0893CBCC (a0 = self): one grip/slip update step. state = self[8], q = self[0xC]. Nothing happens when state[0x69C] is
// zero or func_089557BC(self) answers non-zero. Otherwise func_089547A0(self), func_0893CA3C(self; f12 = state[0x6A8]) and
// state[0x69C] = func_0893C870(self, state[0x69C] << 4) & 0xFF run; with a non-zero low nibble of that byte: for i = 0..3
// d_i = q[0x364 + 116 * (i >> 1)] - func_08955300(self, i)[0xC8] (0 when negative) fill sp[0..0xC]; with a = d0, b = d1,
// c = d2, e = d3, rate = q[0x20]: x = a + (c - a) * rate, y = b + (e - b) * rate, u = (a + b) / 2, w = (c + e) / 2. The
// smaller of x / y (when they differ) goes through func_08B4A430(x - y; f13 = q[0x1C]) whose answer is added to
// state[0x700], and half of it accumulates; the same with u / w (f13 = q[0x18]) into state[0x6FC]. The sum goes into
// state[0x18] (the whole block is skipped when x and y are both zero, and the u / w half when u and w are both zero).
// Then func_0893C3E4(state + 0x1C, + 0x28, + 0x34, + 0x6FC, + 0x700, + 0x704), and v = state[0x54] * sum_j
// state[0x6CC + 4j] * state[0x4C + 4j] + state[0x60] * sum_j state[0x6CC + 4j] * state[0x58 + 4j] (j = 0..2) is clamped to
// at most 0 and kept in state[0x6D4] when it is above the old value. v0 = state + 0xC (the loop's leftover pointer) on
// every path that reaches the tail; the two early exits leave 0 and the first call's answer.
GT_FUNCTION(0x0893CBCCu, func_0893CBCC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    const u32 state = word(game, self + 8u);  // s1
    if (u8_at(game, state + 0x69Cu) == 0u) {
          // the lbu of the byte
        return;
    }
    const u32 q = word(game, self + 0xCu);  // s4
    if (func_089557BC(game, self) != 0u) return;
    func_089547A0(game, self);
    func_0893CA3C(game, self);
    const u32 nibbles = func_0893C870(game, self, u8_at(game, state + 0x69Cu) << 4u) & 0xFFu;
    put8(game, state + 0x69Cu, nibbles);
    const float half = std::bit_cast<float>(0x3F000000u);
    if ((nibbles & 0xFu) != 0u) {
        for (u32 i = 0u; i != 4u; ++i) {
            const u32 row = q + 116u * (i >> 1u);
            const float base = float_at(game, row + 0x364u);  // the delay slot of the call
            const u32 entry = func_08955300(game, self, i);
            const float gap = base - float_at(game, entry + 0xC8u);
            if (gap < 0.0f) put(game, frame.at(4u * i), 0u);
            else put_float(game, frame.at(4u * i), gap);
        }
        const float a = float_at(game, frame.at(0u));
        const float b = float_at(game, frame.at(4u));
        const float c = float_at(game, frame.at(8u));
        const float e = float_at(game, frame.at(0xCu));
        const float rate = float_at(game, q + 0x20u);
        const float x = a + hot::psp_mul(c - a, rate);
        const float y = b + hot::psp_mul(rate, e - b);
        const float u = hot::psp_mul(a + b, half);
        const float w = hot::psp_mul(c + e, half);
        float total = 0.0f;
        if (!(x == 0.0f && y == 0.0f)) {
            if (y < x) {
                const float answer = func_08B4A430(game, x - y, float_at(game, q + 0x1Cu));
                put_float(game, state + 0x700u, answer + float_at(game, state + 0x700u));
                total = hot::psp_mul(y, half);
            } else if (x < y) {
                const float answer = func_08B4A430(game, x - y, float_at(game, q + 0x1Cu));
                put_float(game, state + 0x700u, answer + float_at(game, state + 0x700u));
                total = hot::psp_mul(x, half);
            } else {
                total = hot::psp_mul(x, half);
            }
        }
        if (u != 0.0f || w != 0.0f) {
            float smaller;
            if (w < u) {
                const float answer = func_08B4A430(game, u - w, float_at(game, q + 0x18u));
                put_float(game, state + 0x6FCu, answer + float_at(game, state + 0x6FCu));
                smaller = hot::psp_mul(w, half);
            } else if (u < w) {
                const float answer = func_08B4A430(game, u - w, float_at(game, q + 0x18u));
                put_float(game, state + 0x6FCu, answer + float_at(game, state + 0x6FCu));
                smaller = hot::psp_mul(u, half);
            } else {
                smaller = hot::psp_mul(u, half);
            }
            total = total + smaller;
        }
        put_float(game, state + 0x18u, total + float_at(game, state + 0x18u));
    }
    func_0893C3E4(game, state + 0x1Cu, state + 0x28u, state + 0x34u, state + 0x6FCu, state + 0x700u, state + 0x704u);
    float sum_a = 0.0f;  // f3
    float sum_b = 0.0f;  // f4
    for (u32 j = 0u; j != 3u; ++j) {
        const float weight = float_at(game, state + 0x6CCu + 4u * j);
        sum_a = sum_a + hot::psp_mul(weight, float_at(game, state + 0x4Cu + 4u * j));
        sum_b = sum_b + hot::psp_mul(weight, float_at(game, state + 0x58u + 4u * j));
    }
    float value = hot::psp_mul(float_at(game, state + 0x54u), sum_a) + hot::psp_mul(sum_b, float_at(game, state + 0x60u));
    if (0.0f < value) value = 0.0f;
    if (float_at(game, state + 0x6D4u) < value) put_float(game, state + 0x6D4u, value);
}

// func_0893CF04(this): the car's (+0x8) downforce share +0x6A8 — 1 on the ground (func_089557BC), else the
// dot of +0x64.. and +0x34.. (at least 0.5) — and each wheel's (func_08955300) +0xD0 — 1, or its contact
// normal (func_0893C780) dotted with the car's up (+0x34, -+0x38, +0x3C), at least 0.5; then
// func_0893CA3C(share) and +0x69C = func_0893C870(this, 0).
GT_FUNCTION(0x0893CF04u, func_0893CF04, Void, (Game &game, u32 self)) {
    const u32 car = word(game, self + 8u);
    Frame frame(game, 0x30u);
    const u32 grounded = func_089557BC(game, self);
    if (grounded != 0u) {
        put_float(game, car + 1704u, 1.0f);
    } else {
        float share = 0.0f;
        put_float(game, car + 1704u, share);
        for (u32 i = 0u; i < 3u; ++i) share = share + hot::psp_mul(float_at(game, car + 100u + i * 4u), float_at(game, car + 52u + i * 4u));
        put_float(game, car + 1704u, share);
        if (share < 0.5f) put_float(game, car + 1704u, 0.5f);
    }
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 wheel = func_08955300(game, self, i);
        if (grounded != 0u) {
            put_float(game, wheel + 208u, 1.0f);
            continue;
        }
        const u32 normal = func_0893C780(game, self, i);
        const float dot = (hot::psp_mul(float_at(game, normal + 24u), float_at(game, car + 52u)) - hot::psp_mul(float_at(game, normal + 32u), float_at(game, car + 56u))) +
                          hot::psp_mul(float_at(game, normal + 28u), float_at(game, car + 60u));
        put_float(game, wheel + 208u, dot);
        if (dot < 0.5f) put_float(game, wheel + 208u, 0.5f);
    }
    (void)func_0893CA3C(game, self);
    put8(game, car + 1692u, static_cast<u8>(static_cast<u8>(func_0893C870(game, self, 0u))));
}

// Float table lookup: the entry for a1 >> 1 at a0 holds floats at +0x1384 (first) and +0x28 (second). When first is nonzero,
// second -= first * (1 - 0x08B499B8(0x08B4A430(a1-float, first))). Returns second, negated when a1 is even.
GT_FUNCTION(0x0893D064u, func_0893D064, Float, (Game &game, u32 a0, u32 selector, float, float next_f0)) {
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f21 = 0.0f;
    float kept_f20 = 0.0f;
    const u32 entry = a0 + (static_cast<u32>(static_cast<s32>(selector) >> 1) << 2);
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0x14u), kept_f21);
    put_float(game, frame.at(0x10u), kept_f20);
    const float first = float_at(game, entry + 0x1384u);
    float second = float_at(game, entry + 0x28u);
    if (!(first == 0.0f)) {
        {
            const float result = func_08B4A430(game, next_f0, first);
            answer = result;
        }
        const float next_f0_2 = answer;
        {
            const float result = func_08B499B8(game, next_f0_2);
            answer_2 = result;
        }
        second = second - first * (1.0f - answer_2);
    }
    if ((selector & 1u) == 0u) second = -second;
    return second;
}

// Interpolates between the two floats at self + (a1 >> 1) * 4 + 0x136C / + 0x1374 by f13 (an extra term from the scale at
// self + 0x1394 scaled by f12, signed by a1, when a1 < 2), and answers it in f0; v0 keeps the address that was indexed.
GT_FUNCTION(0x0893D0F4u, func_0893D0F4, Float, (Game &game, u32 self, u32 index, float f0, float f1)) {
    const u32 base = self + (static_cast<u32>(static_cast<s32>(index) >> 1) << 2);
    const float origin = float_at(game, base + 0x136Cu);
    const float step = float_at(game, base + 0x1374u) * f1;
    float value = origin + step;
    if (static_cast<s32>(index) < 2) {
        const float scale = float_at(game, self + 0x1394u);
        const float zero = 0.0f;
        const float next_f0 = scale * f0;
        if (scale != zero) {
            const bool above = zero <= next_f0;
            const u32 offset = (above == (index != 0u)) ? 0x13Cu : 0x138u;
            const float term = next_f0 * float_at(game, self + offset);
            value += index != 0u ? -term : term;
        }
    }
    return value;
}

// func_0893D188(self): the four wheels' drive shares of a car (self+8 = car state). With func_089557BC(self) set it
// only copies wheel 0's position (+0x30 / +0x34) to state+0x690 unless that wheel is off (+0x2C). Otherwise it counts
// the wheels on the ground (func_08954670) and those with surface flag +0x2F bit 0, then per wheel: the surface type
// (func_08954618, steady when func_08954688 confirms it, +0xEC), the surface table self->+0xE4 by type (+0x1A8 grip,
// +0x208 frequency, +0x280 squared bumps, +0x268 scaled by the wheel's +0x4C) gives the bump force +0xC4 = grip x
// (cos(x f) + sin(z f) [- 2] ...). From state byte +1 >= 0x7D the slip +0xC0 also follows the wheel's speed and the
// sideways slip for types 3-4, the axle weights self+0xC +0x60 are summed, and the slip share goes to state+0x698.
// Ends storing the counts and wheel 0's position in the state; returns the grounded count.
GT_FUNCTION(0x0893D188u, func_0893D188, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x70u);
    const u32 grounded_slot = frame.at(0u);
    const u32 state = word(game, self + 8u);
    const bool driven = !(u8_at(game, state + 1u) < 0x7Du);
    put(game, state + 0x698u, 0u);
    if (func_089557BC(game, self) != 0u) {
        const u32 wheel = func_0893C780(game, self, 0u);
        const u32 off = u8_at(game, wheel + 0x2Cu);
        if (off != 0u) {
            return;
        }
        put(game, state + 0x690u, word(game, wheel + 0x30u));
        put(game, state + 0x694u, word(game, wheel + 0x34u));
        return;
    }
    put(game, grounded_slot, 0u);
    u32 flagged = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 tyre = func_08955300(game, self, i);
        const u32 wheel = func_0893C780(game, self, i);
        put8(game, tyre + 0xEDu, 0u);
        if (u8_at(game, wheel + 0x2Cu) != 0u) continue;
        flagged += u8_at(game, wheel + 0x2Fu) & 1u;
        if (func_08954670(game, wheel) != 0u) {
            put(game, grounded_slot, word(game, grounded_slot) + 1u);
            put8(game, tyre + 0xEDu, 1u);
        }
    }
    float weight_sum = 0.0f;
    float slip_sum = 0.0f;
    const u32 surfaces = word(game, self) + 0xE4u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 tyre = func_08955300(game, self, i);
        const u32 wheel = func_0893C780(game, self, i);
        const float previous_slip = float_at(game, tyre + 0xC4u);
        if (u8_at(game, wheel + 0x2Cu) != 0u) {
            put(game, tyre + 0xC4u, 0u);
            put8(game, tyre + 0xECu, 0u);
        } else {
            const u32 old_type = u8_at(game, tyre + 0xE9u);
            const float height = float_at(game, wheel + 0xCu);
            const u32 type = func_08954618(game, wheel);
            put8(game, tyre + 0xE9u, type);
            const bool steady = old_type == type && func_08954688(game, wheel, old_type) != 0u;
            put8(game, tyre + 0xECu, steady ? 1u : 0u);
            put_float(game, tyre + 0xBCu, height);
            put8(game, tyre + 0xEAu, u8_at(game, wheel + 0x2Eu));
            const u32 current = u8_at(game, tyre + 0xE9u);
            const u32 row = surfaces + current * 4u;
            put8(game, tyre + 0xEBu, u8_at(game, wheel + 0x2Fu));
            const float grip = float_at(game, row + 0x1A8u);
            if (grip == 0.0f) {
                put_float(game, tyre + 0xC4u, 0.0f);
            } else {
                const float frequency = float_at(game, row + 0x208u);
                const float z = float_at(game, wheel + 8u);
                const u32 squared = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, surfaces + current + 0x280u))));
                const float a = func_08B49CC8(game, hot::psp_mul(float_at(game, wheel), frequency));
                float bump = a + func_08B499B8(game, hot::psp_mul(z, frequency));
                if (squared == 1u) {
                    const bool negative = bump < 0.0f;
                    bump = hot::psp_mul(bump, bump);
                    if (negative) bump = -bump;
                }
                bump = bump - 2.0f;
                if (u8_at(game, tyre + 0xEDu) != 0u && word(game, grounded_slot) != 4u) bump = hot::psp_mul(bump, 0.5f);
                if (static_cast<u32>(static_cast<s32>(static_cast<s8>((u8_at(game, surfaces + u8_at(game, tyre + 0xE9u) + 0x268u))))) != 0u)
                    bump = hot::psp_mul(bump, float_at(game, tyre + 0x4Cu));
                put_float(game, tyre + 0xC4u, hot::psp_mul(bump, grip));
            }
        }
        if (!driven) continue;
        const float axle = float_at(game, word(game, self + 0xCu) + ((i >> 1) << 2) + 0x60u);
        weight_sum = weight_sum + axle;
        float limit = 0.0f;
        float slip = 0.0f;
        const u32 type = (u8_at(game, tyre + 0xE9u) - 3u) & 0xFFu;
        if (!(float_at(game, tyre + 0x54u) <= 0.0f) && type < 2u) {
            const float speed = float_at(game, tyre + 0x40u);
            const float threshold = std::bit_cast<float>(0x4031C71Du);
            if (threshold < speed) {
                limit = hot::psp_mul(speed - threshold, 0.5f) / std::bit_cast<float>(0x40B1C71Du);
                if (0.5f < limit) limit = 0.5f;
                const float current_slip = float_at(game, tyre + 0xC0u);
                const float answer = func_0895549C(game, self);
                const float rate = answer;
                slip = current_slip - hot::psp_mul(limit, rate);
                put_float(game, tyre + 0xC0u, slip);
                if (slip < -axle) put_float(game, tyre + 0xC0u, -axle);
            } else {
                float sideways = float_at(game, tyre + 0x34u);
                if (sideways < 0.0f) sideways = -sideways;
                float gain = hot::psp_mul(sideways, std::bit_cast<float>(0x3DDD2F1Bu));
                if (std::bit_cast<float>(0x3E99999Au) < gain) gain = std::bit_cast<float>(0x3E99999Au);
                const float current_slip = float_at(game, tyre + 0xC0u);
                const float answer_2 = func_0895549C(game, self);
                const float rate = answer_2;
                slip = current_slip + hot::psp_mul(gain, rate);
                put_float(game, tyre + 0xC0u, slip);
                if (0.0f < slip) put_float(game, tyre + 0xC0u, 0.0f);
            }
            const float bump = float_at(game, tyre + 0xC4u);
            slip = float_at(game, tyre + 0xC0u);
            if (slip < bump) slip_sum = slip_sum + (bump - slip);
        } else {
            if (previous_slip < 0.0f) put_float(game, tyre + 0xC0u, previous_slip);
            slip = float_at(game, tyre + 0xC0u);
            if (!(slip < 0.0f)) continue;
            const float answer_3 = func_0895549C(game, self);
                const float rate = answer_3;
            slip = slip + hot::psp_mul(rate, 0.5f);
            put_float(game, tyre + 0xC0u, slip);
            if (0.0f < slip) {
                slip = 0.0f;
                put_float(game, tyre + 0xC0u, 0.0f);
            }
        }
        if (slip < 0.0f && slip < float_at(game, tyre + 0xC4u)) put_float(game, tyre + 0xC4u, slip);
    }
    if (driven && 0.0f < slip_sum) {
        const float share = slip_sum / weight_sum;
        float stored;
        if (1.0f < share) stored = 1.0f;
        else if (share < 0.0f) stored = 0.0f;
        else stored = hot::psp_mul(share, share);
        put_float(game, state + 0x698u, stored);
    }
    const u32 wheel = func_0893C780(game, self, 0u);
    const u32 flags = u8_at(game, state + 0xCu) & ~0x10u;
    const u32 x = word(game, wheel + 0x30u);
    const u32 y = word(game, wheel + 0x34u);
    const u32 grounded = word(game, grounded_slot);
    put8(game, state + 0xCu, flags);
    put8(game, state + 0x69Du, grounded);
    put(game, state + 0x690u, x);
    put(game, state + 0x694u, y);
    put8(game, state + 0x69Eu, flagged);
}

// 0x0893D6A4 (a0 = a curve block with the breakpoints at +0x18..+0x34, a1 = a table index, f12 = x): maps x through
// the block. The byte at 0x08CDE655 selects the plain piecewise form; otherwise the shape is eased through the curve
// at 0x08B49D7C and blended with the weights at 0x08CF2A28..0x08CF2A40 when the byte at 0x08CF2A48 is set.
// v0 = f0 = the mapped value.
GT_FUNCTION(0x0893D6A4u, func_0893D6A4, Float, (Game &game, u32 block, u32 index, float input)) {
    Frame frame(game, 0x30u);
    const float a18 = float_at(game, block + 0x18u);
    const float a1c = float_at(game, block + 0x1Cu);
    const float a20 = float_at(game, block + 0x20u);
    const float a24 = float_at(game, block + 0x24u);
    const float a28 = float_at(game, block + 0x28u);
    const float a2c = float_at(game, block + 0x2Cu);
    const float a30 = float_at(game, block + 0x30u);
    const float a34 = float_at(game, block + 0x34u);
    const auto curve = [&](float x) { return func_08B49D7C(game, x); };
    float result;
    if (static_cast<u8>(u8_at(game, 0x08CDE655u)) != 0u) {
        if (input < 0.0f) {
            if (input <= -a20) {
                result = a24;
            } else if (-a18 <= input) {
                result = hot::psp_mul(-input, a1c) / a18;
            } else {
                result = a1c + hot::psp_mul(-input - a18, a24 - a1c) / (a20 - a18);
            }
        } else if (!(0.0f < input)) {
            result = 0.0f;
        } else if (a30 <= input) {
            result = -a34;
        } else if (input <= a28) {
            result = hot::psp_mul(-input, a2c) / a28;
        } else {
            result = -(a2c + hot::psp_mul(input - a28, a34 - a2c) / (a30 - a28));
        }
    } else if (input < 0.0f) {
        float shaped = input;
        float base = -input;
        if (input < -1.0f) {
            shaped = -1.0f;
            base = 1.0f;
        }
        const float plain = a1c + hot::psp_mul(a20, curve(base - a18));
        if (static_cast<u8>(u8_at(game, 0x08CF2A48u)) == 0u) {
            result = plain;
        } else {
            const u32 offset = index * 4u;
            const float entry = float_at(game, 0x08CF2A40u + offset);
            const float edge = -entry;
            if (!(edge < shaped)) {
                result = plain;
            } else {
                const float weight = float_at(game, 0x08CF2A38u + offset);
                const float scaled = hot::psp_mul(hot::psp_mul(a1c + hot::psp_mul(a20, curve(entry - a18)), hot::psp_mul(shaped, shaped)) /
                                                 hot::psp_mul(edge, edge),
                                             weight);
                result = hot::psp_mul(plain, 1.0f - weight) + scaled;
            }
        }
    } else {
        const float shaped = 1.0f < input ? 1.0f : input;
        const float plain = -a2c - hot::psp_mul(a30, curve(shaped - a28));
        if (static_cast<u8>(u8_at(game, 0x08CF2A48u)) == 0u) {
            result = plain;
        } else {
            const u32 offset = index * 4u;
            const float edge = float_at(game, 0x08CF2A30u + offset);
            if (!(shaped < edge)) {
                result = plain;
            } else {
                const float weight = float_at(game, 0x08CF2A28u + offset);
                const float scaled = hot::psp_mul(hot::psp_mul(-a2c - hot::psp_mul(a30, curve(edge - a28)), hot::psp_mul(shaped, shaped)) /
                                                 hot::psp_mul(edge, edge),
                                             weight);
                result = hot::psp_mul(plain, 1.0f - weight) + scaled;
            }
        }
    }
    return result;
}

// func_0893D9AC(car): one suspension step for the four wheels (func_08955300(car, i); axle i/2 has its parameters at
// state+0x360 + 0x74 * axle, state = car+0xC, constants = car+8).
// 1. Each wheel's +0xE4 gets a load-transfer term built from the axle's state+0x10 / +0x28 values, the wheel geometry
//    of func_0893C780 and the constants +0x34.. / +0x6CC...
// 2. The wheel travel +0xCC integrates with the time step func_0895549C over the spring force +0xDC, damper force +0xE0
//    (per the axle's mass +0x40) and gravity (constants +0x3C * 9.8), clamped to the axle's range [+4, +8]. Above the
//    ground height +0xC8 the wheel is airborne: rate +0xD4 kept within [-1, 1], damper func_0893D6A4, no load. On it
//    the travel is held at the ground, the rate follows the ground (constants +0x4F8), the spring and bump stop
//    (+0x14, +0x3C below +0) and the damper (with the bump term +0x48, plus func_089584F4 when state+0x140E is set)
//    give the load +0x54 (zero below 0.0098). Byte +0xE8 records the contact change (0 none, 1 kept, 2 landed, 3 left).
//    func_0893D064 and func_0893D0F4 then fill +0xC and +0x1C from the travel past the axle's +0x10.
// 3. Each axle's anti-roll term (by +0x5C: clamped constants +0x720 x +0x50 or a squared spring +0x38) and the
//    roll / pitch terms (constants +0x6B8, +0x6A4, +0x688 / +0x68C, mode byte 0x08CDE508+0x185) give each wheel's +0xD8.
GT_FUNCTION(0x0893D9ACu, func_0893D9AC, Void, (Game &game, u32 car)) {
    Frame frame(game, 0x60u);
    const u32 constants = word(game, car + 8u);
    const u32 state = word(game, car + 0xCu);
    const auto f = [&](u32 address) { return float_at(game, address); };
    const auto wheel_of = [&](u32 index) { return func_08955300(game, car, index); };
    const auto axle_of = [&](u32 index) { return state + 0x360u + (index >> 1) * 0x74u; };
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 wheel = wheel_of(i);
        const u32 pair = state + (i >> 1) * 4u;
        float lateral = hot::psp_mul(f(pair + 0x28u), f(constants + 0x6F4u));
        const float longitudinal = hot::psp_mul(f(pair + 0x10u), f(constants + 0x6F0u));
        lateral = (i & 1u) != 0u ? 0.0f - lateral : lateral + 0.0f;
        const float shift = i < 2u ? lateral + longitudinal : lateral - longitudinal;
        const u32 geometry = func_0893C780(game, car, i);
        const float x = f(constants + 0x6CCu) + hot::psp_mul(shift, f(constants + 0x34u));
        const float y = f(constants + 0x6D0u) + hot::psp_mul(shift, f(constants + 0x38u));
        const float z = f(constants + 0x6D4u) + hot::psp_mul(shift, f(constants + 0x3Cu));
        put_float(game, wheel + 0xE4u,
                  (hot::psp_mul(x, f(geometry + 0x18u)) - hot::psp_mul(f(geometry + 0x20u), y)) + hot::psp_mul(z, f(geometry + 0x1Cu)));
    }
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 wheel = wheel_of(i);
        const u32 axle_index = i >> 1;
        const u32 axle = axle_of(i);
        const u32 params = word(game, car + 8u);
        const float high = f(axle + 8u);
        const float ground = f(wheel + 0xC8u);
        const float old_load = f(wheel + 0x54u);
        float spring = f(axle + 0x14u);
        const float step = func_0895549C(game, car);
        const float accel = (f(wheel + 0xDCu) + f(wheel + 0xE0u)) / f(axle + 0x40u) + hot::psp_mul(f(params + 0x3Cu), 9.8f);
        float rate = f(wheel + 0xD4u);
        const float travel = f(wheel + 0xCCu);
        float position = travel + hot::psp_mul(step, rate + hot::psp_mul(step, hot::psp_mul(accel, 0.5f)));
        if (high < position) {
            position = high;
        } else if (position < f(axle + 4u)) {
            position = f(axle + 4u);
        }
        float load;
        if (position < ground) {
            put_float(game, wheel + 0xDCu, hot::psp_mul(spring, -position));
            if (position == high) {
                rate = 0.0f;
                put_float(game, wheel + 0xD4u, rate);
            } else {
                // the asm adds the step and the acceleration here
                rate = rate + (step + accel);
                put_float(game, wheel + 0xD4u, rate);
                if (1.0f < rate) {
                    rate = 1.0f;
                    put_float(game, wheel + 0xD4u, rate);
                } else if (rate < -1.0f) {
                    rate = -1.0f;
                    put_float(game, wheel + 0xD4u, rate);
                }
            }
            put_float(game, wheel + 0xE0u, func_0893D6A4(game, axle, axle_index, rate));
            put_float(game, wheel + 0xCCu, position);
            put_float(game, wheel + 0x54u, 0.0f);
            load = 0.0f;
        } else {
            float held = f(axle + 4u);
            if (!(ground < held)) held = ground;
            const float compression = held - f(axle);
            spring = hot::psp_mul(spring, -held);
            if (compression < 0.0f) spring = spring + hot::psp_mul(hot::psp_mul(compression, compression), f(axle + 0x3Cu));
            float follow = hot::psp_mul(f(params + 0x4F8u), ground - travel);
            put_float(game, wheel + 0xD4u, follow);
            float damper = func_0893D6A4(game, axle, axle_index, follow);
            if (follow < 0.0f && compression < 0.0f) {
                if (follow < -1.0f) follow = -1.0f;
                damper = damper - hot::psp_mul(follow, f(axle + 0x48u));
            }
            if (u8_at(game, word(game, car + 0xCu) + 0x140Eu) != 0u) {
                damper = damper + func_089584F4(game, car, i, held);
            }
            put_float(game, wheel + 0xCCu, held);
            put_float(game, wheel + 0xDCu, spring);
            put_float(game, wheel + 0xE0u, damper);
            load = (damper + spring) + f(axle + 0x44u);
            put_float(game, wheel + 0x54u, load);
            if (load < 0.0f) put_float(game, wheel + 0x54u, 0.0f);
            load = f(wheel + 0x54u);
            if (load < std::bit_cast<float>(0x3C20902Fu)) {
                load = 0.0f;
                put_float(game, wheel + 0x54u, 0.0f);
            }
        }
        u32 contact;
        if (0.0f < old_load) {
            contact = load == 0.0f ? 3u : 1u;
        } else {
            contact = load <= 0.0f ? 0u : 2u;
        }
        put8(game, wheel + 0xE8u, contact);
        const float past = f(wheel + 0xCCu) - f(axle + 0x10u);
        put_float(game, wheel + 0xCu, func_0893D064(game, state, i, f(constants + 0x520u), past));
        put_float(game, wheel + 0x1Cu, func_0893D0F4(game, state, i, f(constants + 0x520u), past));
    }
    float roll[2];
    for (u32 axle_index = 0u; axle_index < 2u; ++axle_index) {
        const u32 axle = state + 0x360u + axle_index * 0x74u;
        const u32 left = wheel_of(axle_index * 2u);
        const u32 right = wheel_of(axle_index * 2u + 1u);
        float difference = f(left + 0xCCu) - f(right + 0xCCu);
        float limit = f(constants + 0x720u);
        if (u8_at(game, axle + 0x5Cu) == 1u) {
            const float gain = f(axle + 0x50u);
            difference = hot::psp_mul(difference, f(axle + 0x38u));
            if (0.0f < gain) {
                if (4.9f < limit) {
                    limit = 4.9f;
                } else if (limit < -4.9f) {
                    limit = -4.9f;
                }
                difference = difference - hot::psp_mul(limit, gain);
            }
        } else if (0.0f <= difference) {
            difference = hot::psp_mul(difference, hot::psp_mul(difference, f(axle + 0x38u)));
        } else {
            difference = hot::psp_mul(difference, hot::psp_mul(difference, -f(axle + 0x38u)));
        }
        roll[axle_index] = difference;
    }
    const u32 mode_address = 0x08CDE508u + 0x185u;
    float pitch = 0.0f;
    if (u8_at(game, mode_address) == 0u) pitch = hot::psp_mul(f(state + 0x54u), -f(constants + 0x6B8u));
    const float yaw = hot::psp_mul(f(constants + 0x6A4u), f(state + 0x58u));
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 wheel = wheel_of(i);
        const u32 axle_index = i >> 1;
        const bool odd = (i & 1u) != 0u;
        float value = f(wheel + 0xDCu);
        if (f(wheel + 0x54u) == 0.0f) value = -f(state + 0x360u + axle_index * 0x74u + 0x44u);
        value = odd ? value + roll[axle_index] : value - roll[axle_index];
        value = i < 2u ? yaw + (value - hot::psp_mul(f(constants + 0x688u), 0.5f))
                       : (value - hot::psp_mul(f(constants + 0x68Cu), 0.5f)) - yaw;
        const u32 mode = u8_at(game, mode_address);
        if (mode == 1u) {
            const u32 axle = state + axle_index * 0x74u;
            const u32 side = state + axle_index * 4u;
            const float term = hot::psp_mul((((f(wheel + 0xC8u) - f(axle + 0x36Cu)) + f(side + 0x318u)) + f(state + 0x13F8u)) /
                                           f(side + 0x28u),
                                       f(wheel + 0x80u));
            value = odd ? value + term : value - term;
        } else if (mode != 2u) {
            value = odd ? value - pitch : value + pitch;
        }
        put_float(game, wheel + 0xD8u, value);
    }
}

GT_FUNCTION(0x0893E0F4u, func_0893E0F4, Word, (Game &)) {
    return 0u;
}

// func_0893EB08(this): the byte at +0x12 = 1, 2 or 3 for the u16 at +0x36 below 4500, below 5000, or more.
GT_FUNCTION(0x0893EB08u, func_0893EB08, Void, (Game &game, u32 a0)) {
    const u32 value = u16_at(game, a0 + 0x36u);
    const u32 band = value < 4500u ? 1u : (value < 5000u ? 2u : 3u);
    put8(game, a0 + 0x12u, static_cast<u8>(band));
}

// func_0893EB40(this) -> whether the byte at +0x11 is 3.
GT_FUNCTION(0x0893EB40u, func_0893EB40, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x11u) == 3u ? 1u : 0u;
}

GT_FUNCTION(0x0893EB50u, func_0893EB50, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0893EB58u, func_0893EB58, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x0893EB60u, func_0893EB60, Word, (Game &)) {
    return 0u;
}

// 0x0893EB68 (a0 = the object, a1 = the float out; result in f0, v0 as left): with state = word(object + 8): when the floats at state + 0x538 or state + 0x5EC are 0
// *out = 1.0 and the result is 0 (v0 = state). Otherwise the side s = byte(word(object + 0xC) + 0x272) * 2 and its pair s ^ 1 index two 0x08955300(object, n)
// records: r = (value +0x34 of both added) / 2 (made positive) goes to *out as r * the constant 0x3C449BA5 + the constant 0x3E99999A, and the result is the
// sum of the two +0x84 values times the constant 0x3E4CCCCD.
GT_FUNCTION(0x0893EB68u, func_0893EB68, Float, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x30u);
    const u32 state = word(game, object + 8u);
    if (float_at(game, state + 0x538u) == 0.0f || float_at(game, state + 0x5ECu) == 0.0f) {
        put_float(game, out, 1.0f);
        return 0.0f;
    }
    const u32 side = static_cast<u32>(u8_at(game, word(game, object + 0xCu) + 0x272u)) << 1;
    const u32 pair_value = side ^ 1u;
    const u32 first = func_08955300(game, object, side);
    const float first_speed = float_at(game, first + 0x34u);
    const u32 second = func_08955300(game, object, pair_value);
    float half = hot::psp_mul(first_speed + float_at(game, second + 0x34u), 0.5f);
    if (half < 0.0f) half = -half;
    const u32 first_again = func_08955300(game, object, side);
    const float first_load = float_at(game, first_again + 0x84u);
    const u32 second_again = func_08955300(game, object, pair_value);
    const float total = first_load + float_at(game, second_again + 0x84u);
    const float blend = hot::psp_mul(half, std::bit_cast<float>(0x3C449BA5u)) + std::bit_cast<float>(0x3E99999Au);
    const float result = hot::psp_mul(total, std::bit_cast<float>(0x3E4CCCCDu));
    put_float(game, out, blend);
    return result;
}

// func_0893ECA4(this) -> func_0893EB40(&the object at +0xC's +0x270).
GT_FUNCTION(0x0893ECA4u, func_0893ECA4, Word, (Game &game, u32 a0)) {
    const u32 target = word(game, a0 + 0xCu) + 0x270u;
    Frame frame(game, 0x10u);
    return func_0893EB40(game, target);
}

GT_FUNCTION(0x0893ECC4u, func_0893ECC4, Float, (Game &game, u32 a0, float f0)) {
    constexpr float kTwoPi = 6.283185482025146484375f;  // 0x40C90FDB
    float rpm = f0 * 60.0f;
    rpm = rpm / kTwoPi;
    if (rpm < 0.0f) rpm = -rpm;
    const u32 profile = word(game, a0 + 0xCu) + 0x270u;
    const u32 kind = u8_at(game, profile + 0x12u);
    if (kind == 3u) {
        if (rpm < 1200.0f) return 399.839996337890625f;                    // 0x43C7EB85
        else if (rpm < 1500.0f) return 477275.71875f / rpm;                // 0x48E90B77
        else if (rpm < 5900.0f)
            return ((rpm - 1500.0f) * -0.0015454543754458426818847656f + 68.0f)
                         * 716.20001220703125f * 9.80000019073486328125f / rpm;         // 0x44330CCD, 0x411CCCCD
        else if (rpm < 6500.0f) return (6500.0f - rpm) / 600.0f * 72.8047637939453125f;  // 0x42919C0A
        else return 0.0f;
    } else {
        if (rpm < 400.0f) return 349.860015869140625f;  // 0x43AEEE15
        else if (rpm < 1040.0f)
            return (rpm - 400.0f) * -0.0721218958497047424316406250f + 349.860015869140625f;  // 0xBD93B4A5
        else if (rpm < 5600.0f) return 315844.21875f / rpm;                                       // 0x489A3887
        else if (rpm < 6000.0f) return (6000.0f - rpm) / 400.0f * 56.400753021240234375f;          // 0x42619A5F
        else return 0.0f;
    }
}

GT_FUNCTION(0x0893F010u, func_0893F010, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x10u);
    u32 ret = 0u;
    if (func_0893ECA4(game, self) != 0u) {
        const u32 base = word(game, self + 8u) + 0x778u;
        const u32 flags = u8_at(game, base + 8u);
        put8(game, out, flags & 1u);
        put8(game, out + 1u, (flags >> 1) & 3u);
        put8(game, out + 2u, (flags >> 3) & 1u);
        put8(game, out + 3u, (flags >> 4) & 3u);
        ret = 1u;
    }
    return ret;
}

} // namespace gt::game
