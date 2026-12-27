// Functions from 088BC000 on, in address order.
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088BC0BCu, func_088BC0BC, Word, (Game &game, u32 a0, float f0)) {
    return func_088BC000(game, a0, f0);
}

// Samples the curve of `self` for (mode, lane) from t in steps of 0.5 (at most 10 more samples) until the point has moved away from the first one,
// writes the first point to `output` (if not null) and returns func_08B4A430 of the direction.
GT_FUNCTION(0x088BC0C4u, func_088BC0C4, Float, (Game &game, u32 self, u32 mode, u32 lane, u32 output, float start)) {
    Frame frame(game, 0xA0u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x70u}, {19u, 0x6Cu}, {18u, 0x68u}, {17u, 0x64u}, {16u, 0x60u}});
    const SavedFloats floats(game, frame, 0x80u, 6u);
    put(game, frame.at(0xCu), lane);
    put(game, frame.at(4u), mode == 4u ? 2u : 0u);
    put(game, frame.at(8u), mode);
    put_float(game, frame.at(0x10u), start);
    put(game, frame.at(0u), 1u);
    put(game, frame.at(0x14u), 0u);
    const u32 curve = call_virtual(game, self, 0x1Cu, {self, mode, lane, output}, {start}).v0;
    call_virtual(game, curve, 8u, {curve, self, frame.at(0u), output}, {start});
    const float first_x = float_at(game, frame.at(0x28u));
    const float first_y = float_at(game, frame.at(0x2Cu));
    const float first_z = float_at(game, frame.at(0x30u));
    float t = start + 0.5f;
    float dx = start;
    float dy = 0.0f;
    for (u32 samples = 10u;;) {
        put_float(game, frame.at(0x10u), t);
        if (samples == 10u) {
            call_virtual(game, curve, 8u, {curve, self, frame.at(0u), output}, {dx});
        } else {
            call_virtual(game, curve, 8u, {curve, self, frame.at(0u), output}, {dx, dy});
        }
        samples -= 1u;
        dx = float_at(game, frame.at(0x28u)) - first_x;
        dy = float_at(game, frame.at(0x2Cu)) - first_y;
        if (std::bit_cast<float>(0x3D23D70Bu) <= psp_mul(dx, dx) + psp_mul(dy, dy)) break;
        if (samples == 0u) break;
        t += 0.5f;
    }
    if (output != 0u) {
        put_float(game, output + 8u, first_z);
        put_float(game, output, first_x);
        put_float(game, output + 4u, first_y);
    }
    return func_08B4A430(game, -dx, dy);
}

// A float from the state record at word(self+0x24): state 3/9 gives 5.0; state 4 with +0x14 set compares word(self+8)+0x6C4
// with 5.6666; modes +0x0F/+0x6D tail-call 0x088BB704/0x088BB780 with that float and object=self+0x18; otherwise the +0x08
// countdown and +0x0E kind add a bonus, and a nonzero +0x52 byte accepted by 0x088B1A18 adds byte * 0.33333f.
GT_FUNCTION(0x088BC31Cu, func_088BC31C, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 relative = self + 4u;
    const u32 object = word(game, self + 0x18u);
    const u32 record = word(game, self + 0x24u);
    const u32 state = u8_at(game, record + 0xA5u);
    if (state == 3u || state == 9u) {
        return float_of(0x40A00000u);
    }
    if (state == 4u && u8_at(game, record + 0x14u) != 0u) {
        const u32 scale_object = word(game, relative + 4u);
        const float limit = float_at(game, scale_object + 0x6C4u);
        return limit < float_of(0x41055556u) ? float_of(0x40A00000u) : float_of(0x41200000u);
    }
    const u32 mode = u8_at(game, record + 0x0Fu);
    if (mode != 0u) {
        if (mode == 1u) {
            return float_of(0x41200000u);
        }
        const s32 flag = s8_at(game, object + 0x95u);
        const u32 scale_object = word(game, relative + 4u);
        frame.close();
        return flag != 0 ? func_088BB780(game, object, float_at(game, scale_object + 0x6C4u))
                         : func_088BB704(game, object, float_at(game, scale_object + 0x6C4u));
    }
    if (u8_at(game, record + 0x6Du) != 0u) {
        const s32 flag = s8_at(game, object + 0x95u);
        const u32 scale_object = word(game, relative + 4u);
        frame.close();
        return flag != 0 ? func_088BB780(game, object, float_at(game, scale_object + 0x6C4u))
                         : func_088BB704(game, object, float_at(game, scale_object + 0x6C4u));
    }
    const s32 flag = s8_at(game, object + 0x95u);
    const u32 scale_object = word(game, relative + 4u);
    float result = flag != 0 ? func_088BB780(game, object, float_at(game, scale_object + 0x6C4u))
                             : func_088BB704(game, object, float_at(game, scale_object + 0x6C4u));
    const s32 gate = s32_at(game, record + 8u);
    const s32 remaining = gate < 0x7531 ? (gate > 0 ? gate : 0) : 0x7530;
    if (u8_at(game, record + 0x0Eu) == 0u) {
        if (remaining > 0) {
            const s32 value = 5000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 200.0f) / float_of(0x459C4000u);
        }
    } else {
        if (remaining > 0) {
            const s32 value = 2000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 40.0f) / float_of(0x44FA0000u);
        }
    }
    const u32 amount = u8_at(game, record + 0x52u);
    if (amount == 0u) {
        return result;
    }
    const u32 accepted = func_088B1A18(game, word(game, self));
    if (accepted != 0u) {
        return result;
    }
    const u32 bonus = u8_at(game, record + 0x52u);  // read again after the call
    return result + static_cast<float>(bonus) * float_of(0x3EAAD65Cu);
}

GT_FUNCTION(0x088BC56Cu, func_088BC56C, Float, (Game &game, u32 a0)) {
    return func_088BC31C(game, a0);
}

// 0x088BC9A8 (a0 = an object; v0 = 1 when both distances are under their thresholds, f0 = the last threshold):
// squares the three floats at +0x6F4.. and the three at +0x6CC.. of the object at a0 + 4, takes the first sum's square
// root (0x08B49D7C) and answers 1 only when the second sum is below 0x3B9E0653 and that root below 0x3D567750.
GT_FUNCTION(0x088BC9A8u, func_088BC9A8, Word, (Game &game, u32 a0)) {
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    const u32 object = word(game, a0 + 4u);
    Frame frame(game, 0x20u);
    const float x = float_at(game, object + 0x6F4u), y = float_at(game, object + 0x6F8u);
    const float z = float_at(game, object + 0x6F0u);
    const float a = float_at(game, object + 0x6CCu), b = float_at(game, object + 0x6D0u);
    const float c = float_at(game, object + 0x6D4u);
    const float second = hot::psp_mul(a, a) + hot::psp_mul(b, b) + hot::psp_mul(c, c);
    const float next_f0 = hot::psp_mul(y, y) + hot::psp_mul(x, x) + hot::psp_mul(z, z);
    const float answer_2 = func_08B49D7C(game, next_f0);
    const float first = answer_2;
    u32 answer = 1u;
    answer_3 = std::bit_cast<float>(0x3B9E0653u);
    if (answer_3 <= second) {
        answer = 0u;
    } else {
        answer_4 = std::bit_cast<float>(0x3D567750u);
        if (answer_4 <= first) answer = 0u;
    }
    return answer;
}

// Turns a distance into a 0..1 fade: the incoming float is offset by 0x3E0E38E4 and, when the bias at +0x57C plus
// the scale at +0x580 is positive, divided by a factor read from the table at object + 0 and indexed by the +0x5F8
// byte; the limit at +0x6C4 (negated when that byte is clear) and the base at +0x6AC feed it. The answer is clamped
// to 0..1, and the output pointer (when given) gets the leftover over 0x3FB1C71D, divided by 0x4031C71D and clamped.
GT_FUNCTION(0x088BCB80u, func_088BCB80, Float, (Game &game, u32 object, u32 output, float f0)) {
    float kept_f1 = 0.0f;
    const u32 block = word(game, object + 0x4u);
    const float one = std::bit_cast<float>(0x3F800000u);
    const float zero = 0.0f;
    const float reference = std::bit_cast<float>(0x3FB1C71Du);
    const float next_f0 = f0 + std::bit_cast<float>(0x3E0E38E4u);
    float value = next_f0;
    const u32 flags = u8_at(game, block + 0x5F8u);
    float limit = float_at(game, block + 0x6C4u);
    if (flags == 0u) limit = -limit;
    const float scale = float_at(game, block + 0x580u);
    const float bias = float_at(game, block + 0x57Cu) + scale;
    kept_f1 = one;
    if (!(bias <= zero)) {
        const float base = float_at(game, block + 0x6ACu);
        const float factor = float_at(game, (flags << 2) + word(game, object) + 0x2F0u);
        value = limit - value;
        kept_f1 = (base + hot::psp_mul(scale, factor)) / hot::psp_mul(bias, factor) - value / reference;
        if (one < kept_f1) kept_f1 = one;
        else if (kept_f1 < zero) kept_f1 = zero;
        if (output != 0u) {
            value = value - reference;
            if (value < zero) {
                put_float(game, output, zero);
            } else {
                value = value / std::bit_cast<float>(0x4031C71Du);
                put_float(game, output, value);
                if (one < value) put_float(game, output, one);
            }
        }
    }
    return kept_f1;
}

// 0x088BCC9C (a0 = object): a float in [0, 1] moves toward the object's target by a step that depends on how far a position
// counter *(state + 8) is from 601. `count` = 1 + the value func_088DA1C8(a0[3], a0[4]) returns, and the step is that count.
// state = *(a0 + 0x24): its byte +0x3B is the direction flag, its float +0x28 the value written back.
//  * -(state[2]) < 601 (state[2] positive and large): the value moves by -0.002 * count + 0.625 plus
//    -2 * (a1[0x58E] - a1[0x2A6]) / a1[0x23C], clamped to [0, 1] (a1 = *(a0 + 4)).
//  * otherwise the flag picks the direction: flag 0 and a1[0x58E] below 3 * *(a0[1]) / 4 raise the value by
//    a1[0x4F4] * (-0.2 * count + 5) and set the flag; a set flag with a1[0x58E] below 15 * *(a0[1]) / 16 keeps it and does the
//    same; otherwise the value falls by a1[0x4F4] * (-0.4 * count + 10) and the flag is cleared. Both clamp to [0, 1].
// v0 leaves this function as the original's: 1 on the flag path taken from the unset flag, 0 on the flag path taken from the set
// one, and *(a0 + 8) on the position path.
GT_FUNCTION(0x088BCC9Cu, func_088BCC9C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 state = word(game, object + 0x24u);
    const u32 inside = word(game, state + 8u);  // loaded in the jal's delay slot, so before the call
    const u32 count = func_088DA1C8(game, word(game, object + 0xCu), word(game, object + 0x10u)) + 1u;
    const float step = static_cast<float>(static_cast<s32>(count));
    if (static_cast<s32>(0u - inside) < 0x259) {
        const u32 first = word(game, object + 4u);
        const u32 other = word(game, object + 8u);
        const float span = static_cast<float>(s16_at(game, other + 0x58Eu) - static_cast<s32>(u16_at(game, first + 0x2A6u)));
        const float total = static_cast<float>(u16_at(game, first + 0x23Cu));
        const float value = (hot::psp_mul(step, -0.002f) + 0.625f) + hot::psp_mul(span / total, -2.0f);
        put_float(game, state + 0x28u, value);
        if (1.0f < value) {
            put_float(game, state + 0x28u, 1.0f);
        } else if (value < 0.0f) {
            put_float(game, state + 0x28u, 0.0f);
        }
        return;
    }
    const u32 first = word(game, object + 4u);
    const float weight = float_at(game, word(game, object + 8u) + 0x4F4u);
    const s32 level = s16_at(game, word(game, object + 8u) + 0x58Eu);
    const u32 units = u16_at(game, first + 0x2A6u);
    bool raise;
    if (u8_at(game, state + 0x3Bu) == 0u) {
        raise = level < (static_cast<s32>(units * 3u) >> 2);
        if (raise) put8(game, state + 0x3Bu, 1u);
    } else {
        const s32 product = static_cast<s32>(units * 15u);
        const s32 rounded = (product < 0 ? product + 0xF : product) >> 4;
        raise = level < rounded;
        if (!raise) put8(game, state + 0x3Bu, 0u);
    }
    const float value_at = float_at(game, state + 0x28u);
    if (raise) {
        const float value = value_at + hot::psp_mul(weight, hot::psp_mul(step, -0.2f) + 5.0f);
        put_float(game, state + 0x28u, value);
        if (1.0f < value) put_float(game, state + 0x28u, 1.0f);
    } else {
        const float value = value_at - hot::psp_mul(weight, hot::psp_mul(step, -0.4f) + 10.0f);
        put_float(game, state + 0x28u, value);
        if (value < 0.0f) put_float(game, state + 0x28u, 0.0f);
    }
}

GT_FUNCTION(0x088BCE94u, func_088BCE94, Float, (Game &game, u32 follower, float speed)) {
    Frame frame(game, 0x40u);
    const u32 info = word(game, follower + 0x24u);
    const u32 iterator = frame.at(0u);
    func_088C50B8(game, iterator, word(game, follower + 0x1Cu), u8_at(game, info + 0x10u));
    const u32 start = u8_at(game, info + 0x11u);
    const u32 from = (word(game, frame.at(0u)) ^ start) == 0u ? 0u : start;
    const u32 next = func_088C5324(game, iterator, from);
    const u32 point = func_088C50C4(game, iterator, next);
    const u32 target = word(game, follower + 8u);
    const float dy = std::bit_cast<float>(word(game, (point + 8u))) - std::bit_cast<float>(word(game, (target + 0x14u)));
    const float dx = std::bit_cast<float>(word(game, (point + 4u))) - std::bit_cast<float>(word(game, (target + 0x10u)));
    float distance = func_08B49D7C(game, dx * dx + dy * dy);
    const s32 level = static_cast<s8>(u8_at(game, point + 1u));
    float scale = static_cast<float>(level) * 0.01f;
    scale = scale + 1.0f;
    const float scale_squared = scale * scale;
    if (1.0f < scale) distance = distance / scale_squared;
    const float two = func_088C4A30(game);
    const float reserve = static_cast<float>(u8_at(game, info + 0x50u));
    const float room = distance - two * reserve;
    float answer = 1.0f;
    if (!(room <= 0.0f)) {
        const float doubled = room + room;
        const float speed_squared = speed * speed;
        // The original loads the target again after the two float calls.
        const u32 current = word(game, follower + 8u);
        const float limit = std::bit_cast<float>(word(game, (current + 0x6C4u)));
        const u32 vehicle = word(game, follower + 4u);
        float gain = std::bit_cast<float>(word(game, (vehicle + 0x13ACu)));
        float decel = (speed_squared - limit * limit) / doubled;
        gain = gain + gain;
        float first = gain * -decel;
        if (1.0f < first) first = 1.0f;
        else if (first < 0.0f) first = 0.0f;
        float shifted = std::bit_cast<float>(word(game, (current + 0x6B4u))) - decel;
        const float base = std::bit_cast<float>(word(game, (current + 0x538u)));
        shifted = gain * shifted;
        shifted = shifted + 0.05f;
        shifted = shifted * 0.4f;
        float second = base + shifted;
        if (1.0f < second) second = 1.0f;
        else if (second < 0.0f) second = 0.0f;
        const float gap = first - second;
        if (0.35f < gap) answer = first;
        else if (gap < -0.35f) answer = first;
        else answer = second;
    }
    return answer;
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x088BDC24 (a0 = object, a1 = word, f12 = float stored for the callee, f13/f14 = a point, f15 = a limit): asks the object about
// the five ids of the table 0x08C89DE0, keeps the one whose point is nearest to (f13, f14), then settles the answer from
// the 9 / 8 / -1 fallbacks and a final distance check.
GT_FUNCTION(0x088BDC24u, func_088BDC24, Word, (Game &game, u32 self, u32 a1, float f0, float px, float py, float limit)) {
    Frame frame(game, 0xA0u);
    put(game, frame.at(4u), 1u);
    put(game, frame.at(0xCu), a1);
    put_float(game, frame.at(0x10u), f0);
    put(game, frame.at(0u), 1u);
    put_float(game, frame.at(0x14u), 0.0f);
    float best = std::bit_cast<float>(0x7F7FFFFFu);
    float best_x = 0.0f;
    float best_y = 0.0f;
    s32 pick = -1;
    u32 table = 0x08C89DE0u;
    do {
        const u32 id = word(game, table);
        table += 4u;
        const u32 answer = call_virtual(game, self, 0x24u, {self, id}).v0;
        if (id != answer) continue;
        put(game, frame.at(8u), id);
        const u32 other = call_virtual(game, self, 0x1Cu, {self}).v0;
        if (call_virtual(game, other, 8u, {other, self, frame.at(0u)}).v0 == 0u) continue;
        const float dx = float_at(game, frame.at(0x28u)) - px;
        const float dy = float_at(game, frame.at(0x2Cu)) - py;
        const float distance = func_08B49D7C(game, dx * dx + dy * dy);
        if (distance < best) {
            best = distance;
            best_x = float_at(game, frame.at(0x28u));
            best_y = float_at(game, frame.at(0x2Cu));
            pick = static_cast<s32>(id);
        }
    } while (table != 0x08C89DF4u);
    if (pick == 9) {
        pick = static_cast<s32>(call_virtual(game, self, 0x24u, {self, 2u}).v0);
    } else if (pick == 8) {
        pick = static_cast<s32>(call_virtual(game, self, 0x24u, {self, 1u}).v0);
    }
    if (pick == -1) {
        pick = 6;
    } else if (best <= limit) {
        return static_cast<u32>(pick);
    }
    const u32 mode = call_virtual(game, self, 0x24u, {self, 3u}).v0;
    if (mode != 3u) {
        return static_cast<u32>(pick);
    }
    put(game, frame.at(8u), mode);
    const u32 other = call_virtual(game, self, 0x1Cu, {self}).v0;
    if (call_virtual(game, other, 8u, {other, self, frame.at(0u)}).v0 == 0u) {
        return static_cast<u32>(pick);
    }
    const float ex = float_at(game, frame.at(0x28u)) - px;
    const float ey = float_at(game, frame.at(0x2Cu)) - py;
    const float distance = func_08B49D7C(game, ex * ex + ey * ey);
    if (!(limit < best - distance)) {
        return static_cast<u32>(pick);
    }
    if (distance < limit || 50.0f <= best) {
        return 3u;
    }
    const float along = ex * (best_x - px) + ey * (best_y - py);
    return (0.0f < along) ? 3u : static_cast<u32>(pick);
}

GT_FUNCTION(0x088BE834u, func_088BE834, Float, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_088BE248(game, a0, a1, a2);
}

GT_FUNCTION(0x088BEC3Cu, func_088BEC3C, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 pair_value = self + 4u;  // s3: +0 the vehicle, +4 the world, +8 / +0xC the world table and index
    const u32 state = word(game, self + 0x24u);
    const u32 record = word(game, self + 0x18u);
    const u32 iterator = frame.at(0u);
    const u32 mode = u8_at(game, state + 0x10u);
    put8(game, state + 0x96u, 0u);
    if (mode == 4u) {
        return 1.0f;
    }
    const u32 provider = word(game, self + 0x1Cu);
    func_088C50B8(game, iterator, provider, mode);
    const u32 count = word(game, iterator);
    const float length = call_pointer(game, word(game, word(game, provider) + 0x14u), {provider}).f0;
    const u32 entry = func_088DF13C(game, word(game, pair_value + 8u), word(game, pair_value + 0xCu));
    float along = std::bit_cast<float>(word(game, entry));
    const u32 index = u8_at(game, state + 0x11u);
    u32 current = index;
    bool step = false;
    bool settled = false;  // reached BEDB0 with the index in the state byte
    if (index == 0u) {
        if (!(along <= length * 0.5f)) {
            put8(game, state + 0x11u, count);
            step = true;
        }
    }
    if (!step) {
        bool in_range = static_cast<s32>(current) < static_cast<s32>(count);
        if (!in_range) {
            current = index;
        } else {
            const u32 point = func_088C50C4(game, iterator, current);
            const float key = std::bit_cast<float>(word(game, (point + 0x14u)));
            if (!(along < key)) {
                put8(game, state + 0x11u, u8_at(game, state + 0x11u) + 1u);
                step = true;
            } else {
                current = u8_at(game, state + 0x11u);
            }
        }
        if (!step) {
            bool go_78 = count != current;
            if (!go_78) {
                if (!(length * 0.5f <= along)) {
                    put8(game, state + 0x11u, 0u);
                    settled = true;
                    current = 0u;
                }
            }
            if (!settled) {
                if (current != 0u) {
                    const u32 point = func_088C50C4(game, iterator, current - 1u);
                    const float key = std::bit_cast<float>(word(game, (point + 0x14u)));
                    if (key <= along) {
                        current = u8_at(game, state + 0x11u);
                    } else {
                        put8(game, state + 0x11u, u8_at(game, state + 0x11u) - 1u);
                        step = true;
                    }
                }
            }
        }
    }
    if (step) {
        func_088BE160(game, self);
        current = u8_at(game, state + 0x11u);
    }
    u32 slot = current & 0xFFu;
    if (count == slot) slot = 0u;
    const u32 flag = u8_at(game, state + 0x13u);
    const float reach = std::bit_cast<float>(word(game, (state + 0x1Cu)));
    const u32 s5 = func_088C5324(game, iterator, slot);
    float f2 = 1.0f;  // the blend
    u32 world = word(game, pair_value + 4u);
    if (((u8_at(game, state + 0x12u) - 3u) & 0xFFu) < 2u) {
        put8(game, state + 0x96u, 2u);
    } else if (flag != 0u && reach < std::bit_cast<float>(word(game, (world + 0x6C4u)))) {
        const s32 kind = s8_at(game, world + 3u);
        const float f21_record = std::bit_cast<float>(word(game, record));
        float f0 = std::bit_cast<float>(word(game, (record + 4u)));
        if (kind == 0) f0 = 1.0f;
        const u32 follower = word(game, self + 0x14u);
        if (u8_at(game, follower + 0xFu) != 0u && kind == 2 && u8_at(game, state + 0xA5u) == 0u) {
            f0 = func_088BEB4C(game, self, f0);
            world = word(game, pair_value + 4u);
        }
        const float f23 = f0 * f21_record;
        float f21 = std::bit_cast<float>(word(game, (world + 0x6C4u)));
        const u32 s4 = func_088C50C4(game, iterator, s5);
        const u32 ahead = word(game, self + 0x14u);
        const u32 phase = func_088B1A0C(game, word(game, self));
        u32 phase_mode = 1u;
        if (phase != 2u) phase_mode = (phase ^ 3u) != 0u ? 0u : 2u;
        float f20 = func_088BD288(game, s4, pair_value, record, ahead, phase_mode, f21, reach);
        world = word(game, pair_value + 4u);
        if (s8_at(game, world + 3u) != 2 && u8_at(game, world + 0xEu) == 0u) f20 = f20 + std::bit_cast<float>(word(game, (world + 0x6C4u)));
        const u32 target = func_088C50C4(game, iterator, s5);
        const float f24 = func_088BD23C(game, target, f20);
        if (1.0f < f23) {
            f21 = f24 / f23;
        } else {
            f21 = f24;
            if (std::bit_cast<float>(word(game, (record + 4u))) < 1.0f && u8_at(game, word(game, self + 0x14u) + 1u) != 0u) {
                float inverse = 1.0f / (f23 + f23);
                inverse = inverse + 0.5f;
                f21 = f24 * inverse;
            }
        }
        world = word(game, pair_value + 4u);
        if (s8_at(game, world + 3u) == 2) {
            const float two = func_088C4A30(game);
            const float boost = static_cast<float>(static_cast<s32>(u8_at(game, state + 0x50u)));
            f21 = f21 + two * boost;
            const bool to_percent = s16_at(game, state + 0xCu) != 0 ||
                                    std::bit_cast<float>(word(game, (state + 0x44u))) <= 0.0f;
            if (!to_percent) {
                const s32 holder_index = s8_at(game, state + 0x51u);
                f21 = f21 + 10.0f;
                if (holder_index != -1) {
                    const u32 holder = func_088B29FC(game, word(game, self), static_cast<u32>(holder_index));
                    if (holder != 0u) {
                        const u32 inner = word(game, holder + 0x28u);
                        if (!(std::bit_cast<float>(word(game, (inner + 0x44u))) <= 0.0f)) f21 = f21 + 8.0f;
                    }
                }
            } else {
                const u32 flags = u16_at(game, state + 0x48u);
                if ((flags & 3u) == 0u && (flags & 0x3Eu) != 0u) {
                    const u32 percent = func_088C4A08(game, self);
                    if (percent != 0u) f21 = f21 * func_088C4B30(game, self, percent);
                }
            }
        }
        const u32 p1 = func_088C50C4(game, iterator, s5);
        float lateral = std::bit_cast<float>(word(game, (p1 + 4u)));
        world = word(game, pair_value + 4u);
        lateral = lateral - std::bit_cast<float>(word(game, (world + 0x10u)));
        const u32 p2 = func_088C50C4(game, iterator, s5);
        world = word(game, pair_value + 4u);
        float forward = std::bit_cast<float>(word(game, (p2 + 8u)));
        lateral = lateral * lateral;
        const float budget_squared = f21 * f21;
        forward = forward - std::bit_cast<float>(word(game, (world + 0x14u)));
        forward = forward * forward;
        const float distance_squared = lateral + forward;
        if (!(budget_squared < distance_squared)) {
            put8(game, state + 0x12u, u8_at(game, state + 0x12u) != 0u ? 4u : 3u);
            put8(game, state + 0x96u, 2u);
        } else {
            float f22 = 25.0f;
            float margin = 0.0f;
            if (f23 < 1.0f) {
                margin = f24 / f23 - f21;
                if (margin < 0.0f) margin = 0.0f;
                else f22 = margin + 25.0f;
            }
            const float root = func_08B49D7C(game, distance_squared);
            f2 = root - f21;
            if (f2 < f22) put8(game, state + 0x96u, 1u);
            if (0.0f < margin && f2 < margin) f2 = f2 / margin;
            else f2 = 1.0f;
        }
    }
    float result = f2;
    if (u8_at(game, state + 0x10u) != 3u) {
        const float f1 = std::bit_cast<float>(word(game, (record + 0x40u)));
        if (!(f1 < 1.0f)) {
            result = f2 * f1;
        } else {
            world = word(game, pair_value + 4u);
            const float f5 = std::bit_cast<float>(word(game, (world + 0x580u)));
            const float f3 = std::bit_cast<float>(word(game, (world + 0x57Cu)));
            const float f4 = f3 + f5;
            if (f4 == 0.0f) {
                result = f2 * f1;
            } else {
                float ratio = f1 * f3;
                ratio = f5 + ratio;
                ratio = ratio / f4;
                result = f2 * ratio;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x088BF3BCu, func_088BF3BC, Void, (Game &game, u32 self, u32 key, u32 position)) {
    Frame frame(game, 0x50u);
    auto byte_at = [&](u32 address) { return u8_at(game, address); };
    float sum = 0.0f;
    u32 params = word(game, self + 0x14u);
    const u32 state = word(game, self + 0x24u);
    if ((byte_at(params + 9u) & 1u) != 0u) {
        func_088BF1FC(game, self, byte_at(state + 0x10u), byte_at(state + 0x11u), key, frame.at(8u), sum);
        const float blend = float_at(game, state + 0x20u);
        if (!(blend == sum)) {
            func_088BF1FC(game, self, byte_at(state + 0x15u), byte_at(state + 0x11u), key, frame.at(0x10u), sum);
            const float x0 = float_at(game, frame.at(8u));
            const float y0 = float_at(game, frame.at(0xCu));
            const float x1 = float_at(game, frame.at(0x10u));
            const float y1 = float_at(game, frame.at(0x14u));
            const float weight = float_at(game, state + 0x20u);
            put_float(game, frame.at(8u), x0 + hot::psp_mul(x1 - x0, weight));
            put_float(game, frame.at(0xCu), hot::psp_mul(y1 - y0, weight) + y0);
        }
        func_08B498AC(game, frame.at(0u), frame.at(4u), float_at(game, word(game, self + 8u) + 0x704u));
        const float projected = hot::psp_mul(float_at(game, frame.at(8u)), float_at(game, frame.at(4u))) +
                                hot::psp_mul(float_at(game, frame.at(0xCu)), float_at(game, frame.at(0u)));
        params = word(game, self + 0x14u);
        float gain = float_at(game, params + 0x7Cu);
        if (((byte_at(state + 0x10u) - 3u) & 0xFFu) < 2u) gain = float_at(game, params + 0x84u);
        sum = hot::psp_mul(gain, projected) + sum;
    }
    if ((byte_at(params + 9u) & 2u) != 0u && byte_at(state + 0x10u) != 4u) {
        const float margin_a = float_at(game, state + 0x58u);
        float extra = 0.0f;
        if (margin_a < 2.0f) extra = (2.0f - margin_a) + extra;
        const float margin_b = float_at(game, state + 0x5Cu);
        if (margin_b < 2.0f) extra = extra - (2.0f - margin_b);
        sum = sum + extra;
    }
    const u32 kind = func_088B1A0C(game, word(game, self));
    params = word(game, self + 0x14u);
    const u32 world = word(game, self + 8u);
    if ((kind - 2u) >= 2u && (byte_at(params + 9u) & 4u) != 0u && word(game, self + 0x20u) != 0u &&
        (byte_at(state + 0x12u) == 0u || static_cast<s8>(byte_at(state + 0x96u)) == 0)) {
        // The wheels on the even / odd sides that touch (flag byte +0x15D): each side counts once.
        u32 even_side = 0u;
        u32 odd_side = 0u;
        for (u32 i = 0u; i < 4u; ++i) {
            if (byte_at(world + i * 0x118u + 0x15Du) != 0u) {
                if ((i & 1u) == 0u) even_side = 1u;
                else odd_side = 1u;
            }
        }
        const s32 balance = static_cast<s32>(even_side - odd_side);
        if (balance != 0) sum = sum + hot::psp_mul(static_cast<float>(balance), 0.5f);
    }
    bool scale = false;
    if (0.0f <= sum) {
        if (!(sum <= 0.0f)) scale = byte_at(state + 0x12u) == 1u;
    } else {
        scale = byte_at(state + 0x12u) == 2u;
    }
    if (scale) sum = hot::psp_mul(sum, 0.75f);
    const u32 band = word(game, self + 0x2Cu);
    const u32 mode = byte_at(state + 0x10u);
    float limit_high = float_at(game, band + 0x24u);
    float limit_low = float_at(game, band + 0x20u);
    if (mode == 2u) {
        limit_low = hot::psp_mul(limit_low, 0.5f);
    } else if (mode == 1u) {
        limit_high = hot::psp_mul(limit_high, 0.5f);
    }
    const float negative_low = -limit_low;
    float target;
    if (sum < negative_low) {
        target = negative_low;
    } else {
        target = (limit_high < sum) ? limit_high : sum;
    }
    float current = float_at(game, state + 0x54u);
    const float step = hot::psp_mul(float_at(game, params + 0x88u), float_at(game, world + 0x4F4u));
    if (current < target) {
        current = current + step;
        if (target < current) current = target;
    } else if (target < current) {
        current = current - step;
        if (current < target) current = target;
    }
    put_float(game, state + 0x54u, current);
    const u32 world_x = word(game, self + 8u);
    const float px = float_at(game, position) + hot::psp_mul(current, float_at(game, world_x + 0x28u));
    const float py_base = float_at(game, position + 4u);
    put_float(game, position, px);
    const u32 world_y = word(game, self + 8u);
    put_float(game, position + 4u, py_base + hot::psp_mul(current, float_at(game, world_y + 0x2Cu)));
}

// 0x088BF94C (a0 = a byte, a1 = object): the object at word(a1 + 0x24) gets the byte at +0x15 and +0x10, and zero words at
// +0x84, +0x20, +0x54, +0x7C and +0x80; then func_088BF82C runs with the object (tail call).
GT_FUNCTION(0x088BF94Cu, func_088BF94C, Void, (Game &game, u32 a0, u32 self)) {
    const u32 byte = a0 & 0xFFu;
    const u32 inner = word(game, self + 0x24u);
    put8(game, inner + 0x15u, byte);
    put(game, inner + 0x84u, 0u);
    put8(game, inner + 0x10u, byte);
    put(game, inner + 0x20u, 0u);
    put(game, inner + 0x54u, 0u);
    put(game, inner + 0x7Cu, 0u);
    put(game, inner + 0x80u, 0u);  // the jump's delay slot runs before the tail call
    func_088BF82C(game, self);
}

// Per-frame tick for the object self with a byte flag: counts down the sub-object's halfword at +0xC, dispatches on
// its +0x10 mode, drives the float thresholds from +0x44/+0x60, clamps +0x28 into [0, 1], and may tail-call func_088BF978.
GT_FUNCTION(0x088BFA4Cu, func_088BFA4C, Void, (Game &game, u32 self, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    const u32 object = self + 4u;
    Frame frame(game, 0x30u);
    const u32 unit = word(game, self + 0x24u);
    s32 count = s16_at(game, unit + 0xCu);
    if (count > 0) {
        count -= 1;
        put16(game, unit + 0xCu, static_cast<u32>(count));
    }
    const u32 mode = u8_at(game, unit + 0x10u) & 0xFFu;
    u32 state = 0xFFFFFFFFu;
    if (flag_byte == 0u) state = 1u;
    if (((mode - 8u) & 0xFFu) < 2u) return;
    if (mode == 4u) return;
    u32 countdown = u16_at(game, unit + 0xCu);
    if (mode == 3u) {
        const u32 flags = u16_at(game, unit + 0x48u);
        bool run;
        if ((flags & 0x18u) != 0u && (flags & 0x6u) != 0u) {
            run = true;
        } else {
            run = (flags & 0x30u) != 0u && (flags & 0xCu) != 0u;
        }
        if (run) {
            const float limit = float_of(0x41055556u);
            if (float_at(game, word(game, object + 4u) + 0x6C4u) < limit) {
                countdown = u16_at(game, unit + 0xCu);
                state = 0u;
                const u32 next = countdown + 1u;
                countdown = next;
                put16(game, unit + 0xCu, next);
            } else {
                countdown = u16_at(game, unit + 0xCu);
                const float scaled = float_at(game, unit + 0x28u) * 0.5f;
                state = 0u;
                put_float(game, unit + 0x28u, scaled);
            }
        } else {
            state = 0u;
        }
    }
    const u32 fast = u8_at(game, unit + 0x6Eu) < 0x3Cu ? 1u : 0u;
    const u32 sub = u8_at(game, unit + 0x96u);
    if (fast == 0u) state = 0u;
    if (sub < 6u) {
        const u32 bit = 1u << sub;
        if ((bit & 0x26u) != 0u) {
            state = 0u;
        } else if ((bit & 0x18u) != 0u && ((mode - 1u) & 0xFFu) < 2u) {
            state = 0xFFFFFFFFu;
        }
    }
    s32 value = static_cast<s32>(static_cast<s16>(countdown));
    float f20 = float_at(game, unit + 0x44u);
    bool to_fc8c = false;
    if (value > 0 || flag_byte != 0u) {
        if (float_of(0x3F666666u) < f20) {
            const float f21 = float_at(game, unit + 0x60u);
            const s32 signed_flag = s8_at(game, unit + 0x51u);
            const u32 found = func_088B29FC(game, word(game, self), static_cast<u32>(signed_flag));
            float f2 = 0.0f;
            bool close = true;
            if (found != 0u) {
                const u32 inner = word(game, found + 0xCu);
                f2 = float_at(game, inner + 0x6B4u) - float_at(game, word(game, object + 4u) + 0x6B4u);
                close = !(f2 < float_of(0xC09CCCCDu));
            }
            if (close) {
                if (float_of(0x3E99999Au) < f21) {
                    countdown = u16_at(game, unit + 0xCu);
                    value = static_cast<s32>(static_cast<s16>(countdown));
                    to_fc8c = true;
                }
            } else {
                const u32 base = word(game, object);
                const float factor = float_at(game, base + 0x13ACu) * -2.0f;
                float raised = f2 * factor;
                if (1.0f < raised) raised = 1.0f;
                if (float_at(game, unit + 0x2Cu) < raised) put_float(game, unit + 0x2Cu, raised);
                f20 = 1.0f;
            }
        } else {
            to_fc8c = true;
        }
    }
    if (to_fc8c && value == 0) {
        f20 -= 0.5f;
        if (f20 < 0.0f) f20 = 0.0f;
    }
    const float target = float_at(game, unit + 0x20u);
    float scale;
    if (0.0f < target) {
        scale = 1.0f - f20;
        state = 0u;
    } else if (static_cast<s32>(state) > 0) {
        const u32 step = func_088C4A08(game, self);
        if (step != 0u) {
            scale = static_cast<float>(0x64u - step) * float_of(0x3C23D70Au) * float_of(0x3ECCCCCDu);
        } else {
            scale = float_of(0x3ECCCCCDu);
        }
        if (scale < f20) {
            const u32 mode_byte = u8_at(game, unit + 0x10u);
            const u32 reached = func_088BBA00(game, mode_byte, self);
            if (static_cast<s32>(reached) >= 0) {
                func_088BF978(game, reached, 0u, self);
                put16(game, unit + 0xCu, 0xB4u);
                scale = 1.0f;
            } else {
                scale = 1.0f - f20;
            }
        } else {
            scale = 1.0f - f20;
        }
    } else {
        scale = 1.0f - f20;
    }
    float scaled = float_at(game, unit + 0x28u) * scale;
    put_float(game, unit + 0x28u, scaled);
    if (scaled < 0.0f) {
        scaled = 0.0f;
        put_float(game, unit + 0x28u, 0.0f);
    }
    if (1.0f < scaled) put_float(game, unit + 0x28u, 1.0f);
    if (state == 0u) return;
    if ((u16_at(game, unit + 0x48u) & 0x3Fu) != 0u) return;
    if (u8_at(game, unit + 0x10u) == 6u) return;
    if (u8_at(game, unit + 0x52u) != 0u) return;
    frame.close();
    return func_088BF978(game, 6u, 0u, self);
}

// 0x088BFE70 (a0 = the object, a1 = the two-float position that is read and steered): the steering/obstacle pass.
// The record at *(a0 + 0x24) holds the axis state (byte +0x10, +0x15, +0x51, +0x94, +0x96), the motion weight
// (float +0x20), the distance band (floats +0x58 / +0x5C), the turn-back rate (float +0x7C) and the last steering
// offsets (floats +0x80 / +0x84). *(a0 + 8) is the motion holder (+0x10..+0x18 source point, +0x4F4 rate), *(a0 + 0x14)
// the object whose byte +8 / +9 gate the band and the reaction. The first 0x088BF1FC call fills sp + 0xC (the source
// point handed to both calls); the second fills sp + 4 (its x) and sp + 8 (its y).
GT_FUNCTION(0x088BFE70u, func_088BFE70, Word, (Game &game, u32 self, u32 position)) {
    Frame frame(game, 0x60u);
    const u32 point = frame.at(0xCu);   // three floats, filled by the first 0x088BF1FC call
    const u32 target = frame.at(4u);    // two floats, filled by the second
    const u32 inner = word(game, self + 0x24u);
    const u32 motion = word(game, self + 8u);

    put_float(game, point, float_at(game, motion + 0x10u));
    put_float(game, point + 4u, float_at(game, motion + 0x14u));
    put_float(game, point + 8u, float_at(game, motion + 0x18u));

    const float angle = func_088BC31C(game, self);
    GuestResult call = call_address(game, 0x088BF1FCu, {self, u8_at(game, inner + 0x10u), u8_at(game, inner + 0x11u), point, position}, {angle});
    const float reach = call.f0;
    float weight = float_at(game, inner + 0x20u);
    float f3 = weight;

    if (0.0f < weight) {
        func_088BF1FC(game, self, u8_at(game, inner + 0x15u), u8_at(game, inner + 0x11u), point, target, reach);
        const u32 followed = word(game, self + 0x14u);
        if (u8_at(game, followed + 8u) == 1u) {
            const u32 remaining = func_088C4A08(game, self);
            float limit = 2.0f;
            if (remaining != 0u) {
                const s32 difference = static_cast<s32>(100u - remaining);
                float scaled = static_cast<float>(difference);
                if (difference < 0) {
                    u32 magnitude = static_cast<u32>(difference);
                    magnitude = (magnitude & 1u) | (magnitude >> 1);
                    scaled = static_cast<float>(static_cast<s32>(magnitude)) * 2.0f;
                }
                scaled = hot::psp_mul(scaled, 0.01f);
                limit = scaled + scaled;
            }
            const u32 axis = u8_at(game, inner + 0x10u);
            const float high = float_at(game, inner + 0x58u);
            const float low = float_at(game, inner + 0x5Cu);
            if ((!(limit < high) && axis == 2u) || (!(limit < low) && axis == 1u)) {
                // 0x088C0070: the band rejects the axis state; the 0.4 threshold picks which reaction applies.
                bool react = false;
                if (0.4f <= high) {
                    react = !(0.4f <= low) && axis == 1u;
                } else if (axis == 2u) {
                    react = true;
                } else {
                    react = !(0.4f <= low) && axis == 1u;
                }
                if (react) {
                    const u32 code = u8_at(game, inner + 0x15u);
                    if (((code - 8u) & 0xFFu) >= 2u && remaining < 0x4Bu)
                        func_088BF978(game, code, 0u, self);
                }
                f3 = float_at(game, inner + 0x20u);
            } else {
                // 0x088BFFEC: the distance to the target decides how much weight is left.
                const float py = float_at(game, position + 4u);
                const float px = float_at(game, position);
                const float by = float_at(game, target + 4u);  // sp + 8: the second call's y (the draft read the point's slots)
                const float bx = float_at(game, target);       // sp + 4: its x
                const float dy = py - by;
                const float dx = px - bx;
                const float distance2 = hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy);
                const float distance = func_08B49D7C(game, distance2);
                const u32 stop = word(game, self + 0x14u);
                const u32 holder = word(game, self + 8u);
                const float range = hot::psp_mul(float_at(game, stop + 0x78u), float_at(game, holder + 0x4F4u));
                if (distance < range) {
                    f3 = 0.0f;
                } else {
                    const float stepped = float_at(game, inner + 0x20u) - range / distance;
                    f3 = stepped < 0.0f ? 0.0f : stepped;
                }
                put_float(game, inner + 0x20u, f3);
            }
        } else {
            f3 = float_at(game, inner + 0x20u);
        }
        // 0x088C00F4: steer the position toward the second call's target by the remaining weight.
        const float px = float_at(game, position);
        const float py = float_at(game, position + 4u);
        put_float(game, position, hot::psp_mul(float_at(game, target) - px, f3) + px);
        put_float(game, position + 4u, hot::psp_mul(float_at(game, target + 4u) - py, f3) + py);
    }

    // 0x088C0130: f20 / f21 keep the position this frame, as the original keeps them in $f20 / $f21.
    float f20 = float_at(game, position);
    float f21 = float_at(game, position + 4u);
    const u32 holder = word(game, self + 8u);
    const u32 axis_half = u16_at(game, inner + 2u);
    u32 moved = 0u;
    u32 result = 0u;
    bool obstacle = false;

    if (s8_at(game, holder + 3u) == 2 || u8_at(game, holder + 0xEu) != 0u) {
        if (u8_at(game, inner + 0x94u) != 0u) {
            // skip the obstacle block
        } else if ((axis_half & 2u) != 0u) {
            // skip
        } else if (u8_at(game, inner + 0xFu) != 0u) {
            // skip
        } else if (u8_at(game, inner + 0x6Du) != 0u) {
            // skip
        } else {
            const u32 state = u8_at(game, inner + 0x10u);
            if (state != 3u && state != 4u) obstacle = true;
        }
    }

    if (obstacle) {
        // 0x088C018C: the obstacle the object tracks at +0x28, with +0x2C as its context.
        const u32 tracked = word(game, self + 0x28u);
        const u32 owning = word(game, self + 0x2Cu);
        func_088B8F38(game, tracked, owning);
        if (func_088B5DA4(game, tracked) != 0u) {
            if (word(game, tracked + 0x198u) != 0u) {
                func_088B5E68(game, frame.at(4u), tracked);
                const float near_y = float_at(game, frame.at(8u));
                const float near_x = float_at(game, frame.at(4u));
                const float base_x = float_at(game, frame.at(0xCu));
                const float base_y = float_at(game, frame.at(0x10u));
                const float rel_x = near_x - base_x;
                const float rel_y = -near_y - base_y;
                const float distance2 = hot::psp_mul(rel_x, rel_x) + hot::psp_mul(rel_y, rel_y);
                const float turn = func_08B4A430(game, -rel_x, rel_y);
                put_float(game, frame.at(0u), turn);
                const u32 context = word(game, self + 0x2Cu);  // 0x088C01F4: reloaded after 0x08B4A430
                const float bearing = func_0893C60C(game, frame.at(0u), context + 0x10u);
                const u32 blocker = word(game, tracked + 0x198u);  // 0x088C024C / 0x088C0264: reloaded after the calls
                if (distance2 <= 16.0f || 0.17453292f <= std::fabs(bearing)) {
                    moved = 0u;
                } else if (!(distance2 <= hot::psp_mul(reach, reach)) && !(reach <= 0.0f)) {
                    // 0x088C0264: outside the reach; blocker 1 only reacts inside 40000.
                    if (blocker != 1u || distance2 < 40000.0f) {
                        const float factor = reach / func_08B49D7C(game, distance2);
                        f21 = hot::psp_mul(rel_y, factor);
                        f20 = hot::psp_mul(rel_x, factor);
                        moved = 1u;
                    } else {
                        moved = 0u;
                    }
                } else {
                    // 0x088C02AC: inside the reach, or standing still; the numerator is the reach capped at 10
                    // (bc1fl keeps f26 = 10 only when 10 < reach) and the vector only turns when the squared
                    // distance is above 4.
                    if (blocker == 1u || !(4.0f < distance2)) {
                        moved = 0u;
                    } else {
                        const float numerator = 10.0f < reach ? 10.0f : reach;
                        const float factor = numerator / func_08B49D7C(game, distance2);
                        f21 = hot::psp_mul(rel_y, factor);
                        f20 = hot::psp_mul(rel_x, factor);
                        moved = 1u;
                    }
                }
            } else {
                moved = 0u;
            }
        } else {
            moved = 0u;
        }
        // 0x088C0300: the axis kind decides whether the move survives.
        const s32 kind = s8_at(game, inner + 0x96u);
        if ((((static_cast<u32>(kind) - 1u) & 0xFFu) < 2u) || kind == 5) {
            moved = 0u;
            result = 0u;
        } else {
            result = moved;
        }
    }

    // 0x088C0348: the steering angle from the level byte at +0xA3 (0 below 120, else (level - 120) / 60).
    const u32 level = u8_at(game, inner + 0xA3u);
    float steer = 0.0f;
    if (level >= 0x78u) steer = static_cast<float>(static_cast<s32>(level - 0x78u)) / 60.0f;
    const u32 steer_half = u16_at(game, inner + 2u);  // 0x088C0314 / 0x088C0334 / 0x088C033C: reloaded after the obstacle calls
    if ((steer_half & 1u) != 0u && !(0.4f <= steer)) steer = 0.4f;

    // 0x088C03B8: the path-lock at +0x90 is cleared first (the store sits in the delay slot of the moved test,
    // so it happens on the not-moving path too); only a moving object with steer > 0 and +0x51 == -1 skips it.
    // The clear sits in the delay slots of branch-likely instructions (0x088C03BC, 0x088C03C4, 0x088C05D4, 0x088C03E4), so it only
    // runs when the call at 0x088C03F0 is skipped.
    const u32 gate_holder = word(game, self + 8u);  // 0x088C0314 / 0x088C0324 / 0x088C0338: reloaded after the obstacle calls
    if (s8_at(game, gate_holder + 3u) != 0 && moved == 0u && !(steer <= 0.0f) &&
        s8_at(game, inner + 0x51u) == -1) {
        func_088BC574(game, self, point, position, steer);  // f12 = steer (the callee keeps it in f24)
    } else {
        put(game, inner + 0x90u, 0u);
    }

    // 0x088C03F8: the followed object's flags pick the reaction; the turn-back rate at +0x7C drives it. The
    // reaction call only happens on the "not reacting" gate (followed +9 set, +0xF and +0x6D clear) with no move.
    const u32 followed = word(game, self + 0x14u);
    const bool steady = u8_at(game, followed + 9u) != 0u && u8_at(game, inner + 0xFu) == 0u &&
                        u8_at(game, inner + 0x6Du) == 0u;
    if (moved != 0u) {
        // 0x088C0444: wind the turn-back rate down and pull the position back toward the last offsets.
        float rate = float_at(game, inner + 0x7Cu);
        if (rate < 0.0f) {
            put_float(game, inner + 0x7Cu, rate + 1.0f);
        } else if (0.0f < rate) {
            const float stepped = rate - float_at(game, word(game, self + 8u) + 0x4F4u);  // 0x088C047C: holder reloaded
            put_float(game, inner + 0x7Cu, stepped <= 0.0f ? 0.01f : stepped);
        } else {
            put_float(game, inner + 0x7Cu, 1.0f);
        }
        put_float(game, inner + 0x80u, f20);
        put_float(game, inner + 0x84u, f21);
        const float blend = float_at(game, inner + 0x7Cu);
        const float px = float_at(game, position);
        const float py = float_at(game, position + 4u);
        put_float(game, position, hot::psp_mul(px - f20, blend) + f20);
        put_float(game, position + 4u, hot::psp_mul(py - f21, blend) + f21);
    } else {
        if (steady) func_088BF3BC(game, self, point, position);
        // 0x088C04F0: the turn-back rate climbs back; a positive rate re-asks the object at +0x1C.
        const float rate = float_at(game, inner + 0x7Cu);
        if (0.0f < rate) {
            put_float(game, inner + 0x7Cu, -(1.0f - rate));  // 0x088C050C: sub.s then neg.s (a rate of 1.0 stores -0.0)
            const u32 object = word(game, self + 0x1Cu);  // 0x088C0524: loaded in the jal delay slot, before 0x088DF13C
            const u32 answer_at = func_088DF13C(game, word(game, self + 0xCu), word(game, self + 0x10u));
            const u32 source = word(game, self + 8u);
            const float f12 = float_at(game, answer_at);
            const float f13 = float_at(game, source + 0x10u);
            const float f14 = float_at(game, source + 0x14u);
            const u32 answer = func_088BBED4(game, object, 0u, f12, f13, f14);
            if (answer != u8_at(game, inner + 0x10u)) func_088BF978(game, answer, 0u, self);
        } else if (rate < 0.0f) {
            // 0x088C0564: a negative rate rises toward zero and pushes the position away from the offsets.
            const float stepped = rate + float_at(game, word(game, self + 8u) + 0x4F4u);  // 0x088C0574: holder reloaded
            // 0x088C0594: the stepped value is stored first, and 0x088C0598 overwrites it with 0 only when it went above 0.
            put_float(game, inner + 0x7Cu, 0.0f < stepped ? 0.0f : stepped);
            const float saved_x = float_at(game, inner + 0x80u);
            const float saved_y = float_at(game, inner + 0x84u);
            const float back = -float_at(game, inner + 0x7Cu);
            const float px = float_at(game, position);
            const float py = float_at(game, position + 4u);
            put_float(game, position + 4u, hot::psp_mul(back, saved_y - py) + py);
            put_float(game, position, hot::psp_mul(back, saved_x - px) + px);
        }
    }

    // 0x088C0608: the kept position plus the source point is what the next frame reads back.
    put_float(game, inner + 0x3Cu, float_at(game, point) + float_at(game, position));
    put_float(game, inner + 0x40u, float_at(game, point + 4u) + float_at(game, position + 4u));
    return result;
}

} // namespace gt::game
