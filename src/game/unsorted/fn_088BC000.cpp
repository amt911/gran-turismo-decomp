// Functions from 088BC000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x088BC0BCu, func_088BC0BC, Word, (Game &game, Ptr<Object_088BBA00_1> a0, float f0)) {
    return func_088BC000(game, a0, f0);
}

// Samples the curve of `self` for (mode, lane) from t in steps of 0.5 (at most 10 more samples) until the point has moved away from the first one,
// writes the first point to `output` (if not null) and returns func_08B4A430 of the direction.
GT_FUNCTION(0x088BC0C4u, func_088BC0C4, Float, (Game &game, Ptr<Object_088BBED4> self, u32 mode, u32 lane, Ptr<Vector3> output, float start)) {
    GT_FRAME(0xA0u);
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
        output->z = first_z;
        output->x = first_x;
        output->y = first_y;
    }
    return func_08B4A430(game, -dx, dy);
}

// A float from the state record at word(self+0x24): state 3/9 gives 5.0; state 4 with +0x14 set compares word(self+8)+0x6C4
// with 5.6666; modes +0x0F/+0x6D tail-call 0x088BB704/0x088BB780 with that float and object=self+0x18; otherwise the +0x08
// countdown and +0x0E kind add a bonus, and a nonzero +0x52 byte accepted by 0x088B1A18 adds byte * 0.33333f.
GT_FUNCTION(0x088BC31Cu, func_088BC31C, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BC9A8> relative = address_of(self->f4);
    const Ptr<Object_088BB664_1> object = self->f18;
    const Ptr<Object_088BB57C> record = self->f24;
    const u32 state = record->fA5;
    if (state == 3u || state == 9u) {
        return float_of(0x40A00000u);
    }
    if (state == 4u && record->f14 != 0u) {
        const Ptr<Object_088BC31C_scale_object> scale_object = relative->f4;
        const float limit = scale_object->f6C4;
        return limit < float_of(0x41055556u) ? float_of(0x40A00000u) : float_of(0x41200000u);
    }
    const u32 mode = record->fF;
    if (mode != 0u) {
        if (mode == 1u) {
            return float_of(0x41200000u);
        }
        const s32 flag = object->f95;
        const Ptr<Object_088BC31C_scale_object> scale_object = relative->f4;
        frame.close();
        return flag != 0 ? func_088BB780(game, object, scale_object->f6C4)
                         : func_088BB704(game, object, scale_object->f6C4);
    }
    if (record->f6D != 0u) {
        const s32 flag = object->f95;
        const Ptr<Object_088BC31C_scale_object> scale_object = relative->f4;
        frame.close();
        return flag != 0 ? func_088BB780(game, object, scale_object->f6C4)
                         : func_088BB704(game, object, scale_object->f6C4);
    }
    const s32 flag = object->f95;
    const Ptr<Object_088BC31C_scale_object> scale_object = relative->f4;
    float result = flag != 0 ? func_088BB780(game, object, scale_object->f6C4)
                             : func_088BB704(game, object, scale_object->f6C4);
    const s32 gate = signed_of(record->f8);
    const s32 remaining = gate < 0x7531 ? (gate > 0 ? gate : 0) : 0x7530;
    if (record->fE == 0u) {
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
    const u32 amount = record->f52;
    if (amount == 0u) {
        return result;
    }
    const u32 accepted = func_088B1A18(game, self->f0);
    if (accepted != 0u) {
        return result;
    }
    const u32 bonus = record->f52;  // read again after the call
    return result + static_cast<float>(bonus) * float_of(0x3EAAD65Cu);
}

GT_FUNCTION(0x088BC56Cu, func_088BC56C, Float, (Game &game, Ptr<Object_088BBA00_1> a0)) {
    return func_088BC31C(game, a0);
}

// 0x088BC9A8 (a0 = an object; v0 = 1 when both distances are under their thresholds, f0 = the last threshold):
// squares the three floats at +0x6F4.. and the three at +0x6CC.. of the object at a0 + 4, takes the first sum's square
// root (0x08B49D7C) and answers 1 only when the second sum is below 0x3B9E0653 and that root below 0x3D567750.
GT_FUNCTION(0x088BC9A8u, func_088BC9A8, Word, (Game &game, Ptr<Object_088BC9A8> a0)) {
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    const Ptr<Object_088BC31C_scale_object> object = a0->f4;
    GT_FRAME(0x20u);
    const float x = object->f6F4, y = object->f6F8;
    const float z = object->f6F0;
    const float a = object->f6CC, b = object->f6D0;
    const float c = object->f6D4;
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
GT_FUNCTION(0x088BCB80u, func_088BCB80, Float, (Game &game, Ptr<Object_088BC9A8> object, Ptr<float> output, float f0)) {
    float kept_f1 = 0.0f;
    const Ptr<Object_088BC31C_scale_object> block = object->f4;
    const float one = std::bit_cast<float>(0x3F800000u);
    const float zero = 0.0f;
    const float reference = std::bit_cast<float>(0x3FB1C71Du);
    const float next_f0 = f0 + std::bit_cast<float>(0x3E0E38E4u);
    float value = next_f0;
    const u32 flags = block->f5F8;
    float limit = block->f6C4;
    if (flags == 0u) limit = -limit;
    const float scale = block->f580;
    const float bias = block->f57C + scale;
    kept_f1 = one;
    if (!(bias <= zero)) {
        const float base = block->f6AC;
        const float factor = object->f0->f270.f80[flags];
        value = limit - value;
        kept_f1 = (base + hot::psp_mul(scale, factor)) / hot::psp_mul(bias, factor) - value / reference;
        if (one < kept_f1) kept_f1 = one;
        else if (kept_f1 < zero) kept_f1 = zero;
        if (output != 0u) {
            value = value - reference;
            if (value < zero) {
                *output = zero;
            } else {
                value = value / std::bit_cast<float>(0x4031C71Du);
                *output = value;
                if (one < value) *output = one;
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
GT_FUNCTION(0x088BCC9Cu, func_088BCC9C, Void, (Game &game, Ptr<Object_088BBA00_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BB57C> state = object->f24;
    const u32 inside = state->f8;  // loaded in the jal's delay slot, so before the call
    const u32 count = func_088DA1C8(game, object->f4.f8, object->f4.fC) + 1u;
    const float step = static_cast<float>(static_cast<s32>(count));
    if (static_cast<s32>(0u - inside) < 0x259) {
        const Ptr<CarRecord> first = object->f4.f0;
        const Ptr<Object_088BC000_result> other = pointer_cast<Object_088BC000_result>(object->f4.f4);
        const float span = static_cast<float>(other->f58E - static_cast<s32>(first->f270.f36[0u]));
        const float total = static_cast<float>(first->f170.fCC);
        const float value = (hot::psp_mul(step, -0.002f) + 0.625f) + hot::psp_mul(span / total, -2.0f);
        state->f28 = value;
        if (1.0f < value) {
            state->f28 = 1.0f;
        } else if (value < 0.0f) {
            state->f28 = 0.0f;
        }
        return;
    }
    const Ptr<CarRecord> first = object->f4.f0;
    const float weight = float_at(game, object->f4.f4 + 0x4F4u);
    const s32 level = s16_at(game, object->f4.f4 + 0x58Eu);
    const u32 units = first->f270.f36[0u];
    bool raise;
    if (state->f3B == 0u) {
        raise = level < (static_cast<s32>(units * 3u) >> 2);
        if (raise) state->f3B = 1u;
    } else {
        const s32 product = static_cast<s32>(units * 15u);
        const s32 rounded = (product < 0 ? product + 0xF : product) >> 4;
        raise = level < rounded;
        if (!raise) state->f3B = 0u;
    }
    const float value_at = state->f28;
    if (raise) {
        const float value = value_at + hot::psp_mul(weight, hot::psp_mul(step, -0.2f) + 5.0f);
        state->f28 = value;
        if (1.0f < value) state->f28 = 1.0f;
    } else {
        const float value = value_at - hot::psp_mul(weight, hot::psp_mul(step, -0.4f) + 10.0f);
        state->f28 = value;
        if (value < 0.0f) state->f28 = 0.0f;
    }
}

GT_FUNCTION(0x088BCE94u, func_088BCE94, Float, (Game &game, Ptr<Object_088BBA00_1> follower, float speed)) {
    GT_FRAME(0x40u);
    const Ptr<Object_088BB57C> info = follower->f24;
    GT_LOCAL(Object_088C50B8, iterator, 0u);
    func_088C50B8(game, &iterator, follower->f1C, info->f10);
    const u32 start = info->f11;
    const u32 from = (iterator.f0 ^ start) == 0u ? 0u : start;
    const u32 next = func_088C5324(game, &iterator.f0, from);
    const Ptr<Object_088BCE94_point> point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), next);
    const Ptr<Object_088BC000_result> target = pointer_cast<Object_088BC000_result>(follower->f4.f4);
    const float dy = float_of(point->f8) - float(target->f14);
    const float dx = float_of(point->f4) - float(target->f10);
    float distance = func_08B49D7C(game, dx * dx + dy * dy);
    const s32 level = static_cast<s8>(point->f1);
    float scale = static_cast<float>(level) * 0.01f;
    scale = scale + 1.0f;
    const float scale_squared = scale * scale;
    if (1.0f < scale) distance = distance / scale_squared;
    const float two = func_088C4A30(game);
    const float reserve = static_cast<float>(info->f50);
    const float room = distance - two * reserve;
    float answer = 1.0f;
    if (!(room <= 0.0f)) {
        const float doubled = room + room;
        const float speed_squared = speed * speed;
        // The original loads the target again after the two float calls.
        const Ptr<Object_088BC000_result> current = pointer_cast<Object_088BC000_result>(follower->f4.f4);
        const float limit = float(current->f6C4);
        const Ptr<CarRecord> vehicle = follower->f4.f0;
        float gain = float(vehicle->f13AC);
        float decel = (speed_squared - limit * limit) / doubled;
        gain = gain + gain;
        float first = gain * -decel;
        if (1.0f < first) first = 1.0f;
        else if (first < 0.0f) first = 0.0f;
        float shifted = float_of(current->f6B4) - decel;
        const float base = float_of(current->f538);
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
GT_FUNCTION(0x088BDC24u, func_088BDC24, Word, (Game &game, Ptr<Object_088BBED4> self, u32 a1, float f0, float px, float py, float limit)) {
    GT_FRAME(0xA0u);
    put(game, frame.at(4u), 1u);
    put(game, frame.at(0xCu), a1);
    put_float(game, frame.at(0x10u), f0);
    put(game, frame.at(0u), 1u);
    put_float(game, frame.at(0x14u), 0.0f);
    float best = std::bit_cast<float>(0x7F7FFFFFu);
    float best_x = 0.0f;
    float best_y = 0.0f;
    s32 pick = -1;
    Ptr<u32> table = table_08C89DE0;
    do {
        const u32 id = *table;
        ++table;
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
    } while (table != data_08C89DF4);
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

GT_FUNCTION(0x088BE834u, func_088BE834, Float, (Game &game, Ptr<Object_088BBA00_1> a0, Ptr<Vector4> a1, Ptr<float> a2)) {
    return func_088BE248(game, a0, a1, a2);
}

GT_FUNCTION(0x088BEC3Cu, func_088BEC3C, Float, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x50u);
    const Ptr<Object_088BC9A8> pair_value = address_of(self->f4);  // s3: +0 the vehicle, +4 the world, +8 / +0xC the world table and index
    const Ptr<Object_088BB57C> state = self->f24;
    const Ptr<Object_088BB664_1> record = self->f18;
    GT_LOCAL(Object_088C50B8, iterator, 0u);
    const u32 mode = state->f10;
    state->f96 = 0u;
    if (mode == 4u) {
        return 1.0f;
    }
    const Ptr<Object_088BBED4> provider = self->f1C;
    func_088C50B8(game, &iterator, provider, mode);
    const u32 count = iterator.f0;
    const float length = call_pointer(game, provider->f0->f14, {provider}).f0;
    const Ptr<u32> entry = func_088DF13C(game, pair_value->f8, pair_value->fC);
    float along = float_of(*entry);
    const u32 index = state->f11;
    u32 current = index;
    bool step = false;
    bool settled = false;  // reached BEDB0 with the index in the state byte
    if (index == 0u) {
        if (!(along <= length * 0.5f)) {
            state->f11 = count;
            step = true;
        }
    }
    if (!step) {
        bool in_range = static_cast<s32>(current) < static_cast<s32>(count);
        if (!in_range) {
            current = index;
        } else {
            const Ptr<Object_088BEC3C_point> point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), current);
            const float key = float_of(point->f14);
            if (!(along < key)) {
                state->f11 += 1u;
                step = true;
            } else {
                current = state->f11;
            }
        }
        if (!step) {
            bool go_78 = count != current;
            if (!go_78) {
                if (!(length * 0.5f <= along)) {
                    state->f11 = 0u;
                    settled = true;
                    current = 0u;
                }
            }
            if (!settled) {
                if (current != 0u) {
                    const Ptr<Object_088BEC3C_point_v2> point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), current - 1u);
                    const float key = float_of(point->f14);
                    if (key <= along) {
                        current = state->f11;
                    } else {
                        state->f11 -= 1u;
                        step = true;
                    }
                }
            }
        }
    }
    if (step) {
        func_088BE160(game, self);
        current = state->f11;
    }
    u32 slot = current & 0xFFu;
    if (count == slot) slot = 0u;
    const u32 flag = state->f13;
    const float reach = float(state->f1C);
    const u32 s5 = func_088C5324(game, &iterator.f0, slot);
    float f2 = 1.0f;  // the blend
    Ptr<Object_088BC31C_scale_object> world = pair_value->f4;
    if (((state->f12 - 3u) & 0xFFu) < 2u) {
        state->f96 = 2u;
    } else if (flag != 0u && reach < float(world->f6C4)) {
        const s32 kind = world->f3;
        const float f21_record = float_of(record->f0);
        float f0 = float_of(record->f4);
        if (kind == 0) f0 = 1.0f;
        const Ptr<Object_088BB4B8_1> follower = self->f14;
        if (follower->fF != 0u && kind == 2 && state->fA5 == 0u) {
            f0 = func_088BEB4C(game, self, f0);
            world = pair_value->f4;
        }
        const float f23 = f0 * f21_record;
        float f21 = float(world->f6C4);
        const Ptr<Object_088BD288> s4 = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), s5);
        const Ptr<Object_088BB4B8_1> ahead = self->f14;
        const u32 phase = func_088B1A0C(game, self->f0);
        u32 phase_mode = 1u;
        if (phase != 2u) phase_mode = (phase ^ 3u) != 0u ? 0u : 2u;
        float f20 = func_088BD288(game, s4, pair_value, record, ahead, phase_mode, f21, reach);
        world = pair_value->f4;
        if (world->f3 != 2 && world->fE == 0u) f20 = f20 + float(world->f6C4);
        const u32 target = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), s5);
        const float f24 = func_088BD23C(game, target, f20);
        if (1.0f < f23) {
            f21 = f24 / f23;
        } else {
            f21 = f24;
            if (float_of(record->f4) < 1.0f && self->f14->f1 != 0u) {
                float inverse = 1.0f / (f23 + f23);
                inverse = inverse + 0.5f;
                f21 = f24 * inverse;
            }
        }
        world = pair_value->f4;
        if (world->f3 == 2) {
            const float two = func_088C4A30(game);
            const float boost = static_cast<float>(static_cast<s32>(state->f50));
            f21 = f21 + two * boost;
            const bool to_percent = s16(state->fC) != 0 ||
                                    float(state->f44) <= 0.0f;
            if (!to_percent) {
                const s32 holder_index = state->f51;
                f21 = f21 + 10.0f;
                if (holder_index != -1) {
                    const Ptr<Object_088BEC3C_holder> holder = func_088B29FC(game, self->f0, static_cast<u32>(holder_index));
                    if (holder != 0u) {
                        const Ptr<Object_088BEC3C_inner> inner = holder->f28;
                        if (!(float_of(inner->f44) <= 0.0f)) f21 = f21 + 8.0f;
                    }
                }
            } else {
                const u32 flags = state->f48;
                if ((flags & 3u) == 0u && (flags & 0x3Eu) != 0u) {
                    const u32 percent = func_088C4A08(game, self);
                    if (percent != 0u) f21 = f21 * func_088C4B30(game, self, percent);
                }
            }
        }
        const Ptr<Object_088BEC3C_p1> p1 = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), s5);
        float lateral = float_of(p1->f4);
        world = pair_value->f4;
        lateral = lateral - float(world->f10);
        const Ptr<Object_088BEC3C_p2> p2 = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), s5);
        world = pair_value->f4;
        float forward = float_of(p2->f8);
        lateral = lateral * lateral;
        const float budget_squared = f21 * f21;
        forward = forward - float(world->f14);
        forward = forward * forward;
        const float distance_squared = lateral + forward;
        if (!(budget_squared < distance_squared)) {
            state->f12 = state->f12 != 0u ? 4u : 3u;
            state->f96 = 2u;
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
            if (f2 < f22) state->f96 = 1u;
            if (0.0f < margin && f2 < margin) f2 = f2 / margin;
            else f2 = 1.0f;
        }
    }
    float result = f2;
    if (state->f10 != 3u) {
        const float f1 = float_of(record->f40);
        if (!(f1 < 1.0f)) {
            result = f2 * f1;
        } else {
            world = pair_value->f4;
            const float f5 = float(world->f580);
            const float f3 = float(world->f57C);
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

GT_FUNCTION(0x088BF3BCu, func_088BF3BC, Void, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Vector3> key, Ptr<Object_088BC574_2> position)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Object_088BF1FC_4, local_8, 8u);
    GT_LOCAL(Object_088BF1FC_4, local_10, 0x10u);
    auto byte_at = [&](Ptr<u8> address) { return u32(*address); };
    float sum = 0.0f;
    Ptr<Object_088BB4B8_1> params = self->f14;
    const Ptr<Object_088BB57C> state = self->f24;
    if ((byte_at(address_of(params->f9)) & 1u) != 0u) {
        func_088BF1FC(game, self, byte_at(address_of(state->f10)), byte_at(address_of(state->f11)), key, &local_8, sum);
        const float blend = state->f20;
        if (!(blend == sum)) {
            func_088BF1FC(game, self, byte_at(address_of(state->f15)), byte_at(address_of(state->f11)), key, &local_10, sum);
            const float x0 = local_8.f0;
            const float y0 = local_8.f4;
            const float x1 = local_10.f0;
            const float y1 = local_10.f4;
            const float weight = state->f20;
            local_8.f0 = x0 + hot::psp_mul(x1 - x0, weight);
            local_8.f4 = hot::psp_mul(y1 - y0, weight) + y0;
        }
        func_08B498AC(game, address_of(local_0), &local_4, self->f4.f4->f704);
        const float projected = hot::psp_mul(local_8.f0, local_4) +
                                hot::psp_mul(local_8.f4, local_0);
        params = self->f14;
        float gain = params->f7C;
        if (((byte_at(address_of(state->f10)) - 3u) & 0xFFu) < 2u) gain = params->f84;
        sum = hot::psp_mul(gain, projected) + sum;
    }
    if ((byte_at(address_of(params->f9)) & 2u) != 0u && byte_at(address_of(state->f10)) != 4u) {
        const float margin_a = state->f58;
        float extra = 0.0f;
        if (margin_a < 2.0f) extra = (2.0f - margin_a) + extra;
        const float margin_b = state->f5C;
        if (margin_b < 2.0f) extra = extra - (2.0f - margin_b);
        sum = sum + extra;
    }
    const u32 kind = func_088B1A0C(game, self->f0);
    params = self->f14;
    const Ptr<Object_088BC000_result> world = pointer_cast<Object_088BC000_result>(self->f4.f4);
    if ((kind - 2u) >= 2u && (byte_at(address_of(params->f9)) & 4u) != 0u && self->f20 != 0u &&
        (byte_at(address_of(state->f12)) == 0u || static_cast<s8>(byte_at(state + 0x96u)) == 0)) {
        // The wheels on the even / odd sides that touch (flag byte +0x15D): each side counts once.
        u32 even_side = 0u;
        u32 odd_side = 0u;
        for (u32 i = 0u; i < 4u; ++i) {
            if (byte_at(address_of(world->f70[i].fED)) != 0u) {
                if ((i & 1u) == 0u) even_side = 1u;
                else odd_side = 1u;
            }
        }
        const s32 balance = static_cast<s32>(even_side - odd_side);
        if (balance != 0) sum = sum + hot::psp_mul(static_cast<float>(balance), 0.5f);
    }
    bool scale = false;
    if (0.0f <= sum) {
        if (!(sum <= 0.0f)) scale = byte_at(address_of(state->f12)) == 1u;
    } else {
        scale = byte_at(address_of(state->f12)) == 2u;
    }
    if (scale) sum = hot::psp_mul(sum, 0.75f);
    const Ptr<Object_088B8F38_1> band = self->f2C;
    const u32 mode = byte_at(address_of(state->f10));
    float limit_high = band->f24;
    float limit_low = band->f20;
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
    float current = state->f54;
    const float step = hot::psp_mul(params->f88, world->f4F4);
    if (current < target) {
        current = current + step;
        if (target < current) current = target;
    } else if (target < current) {
        current = current - step;
        if (current < target) current = target;
    }
    state->f54 = current;
    const Ptr<Object_088BC000_result> world_x = pointer_cast<Object_088BC000_result>(self->f4.f4);
    const float px = position->f0 + hot::psp_mul(current, world_x->f28);
    const float py_base = position->f4;
    position->f0 = px;
    const Ptr<Object_088BC000_result> world_y = pointer_cast<Object_088BC000_result>(self->f4.f4);
    position->f4 = py_base + hot::psp_mul(current, world_y->f2C);
}

// 0x088BF94C (a0 = a byte, a1 = object): the object at word(a1 + 0x24) gets the byte at +0x15 and +0x10, and zero words at
// +0x84, +0x20, +0x54, +0x7C and +0x80; then func_088BF82C runs with the object (tail call).
GT_FUNCTION(0x088BF94Cu, func_088BF94C, Void, (Game &game, u32 a0, Ptr<Object_088BBA00_1> self)) {
    const u32 byte = a0 & 0xFFu;
    const Ptr<Object_088BB57C> inner = self->f24;
    inner->f15 = byte;
    inner->f84 = 0.0f;
    inner->f10 = byte;
    inner->f20 = 0.0f;
    inner->f54 = 0.0f;
    inner->f7C = 0.0f;
    inner->f80 = 0.0f;  // the jump's delay slot runs before the tail call
    func_088BF82C(game, self);
}

// Per-frame tick for the object self with a byte flag: counts down the sub-object's halfword at +0xC, dispatches on
// its +0x10 mode, drives the float thresholds from +0x44/+0x60, clamps +0x28 into [0, 1], and may tail-call func_088BF978.
GT_FUNCTION(0x088BFA4Cu, func_088BFA4C, Void, (Game &game, Ptr<Object_088BBA00_1> self, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    const Ptr<Object_088BC9A8> object = address_of(self->f4);
    GT_FRAME(0x30u);
    const Ptr<Object_088BB57C> unit = self->f24;
    s32 count = s16(unit->fC);
    if (count > 0) {
        count -= 1;
        unit->fC = static_cast<u32>(count);
    }
    const u32 mode = unit->f10 & 0xFFu;
    u32 state = 0xFFFFFFFFu;
    if (flag_byte == 0u) state = 1u;
    if (((mode - 8u) & 0xFFu) < 2u) return;
    if (mode == 4u) return;
    u32 countdown = unit->fC;
    if (mode == 3u) {
        const u32 flags = unit->f48;
        bool run;
        if ((flags & 0x18u) != 0u && (flags & 0x6u) != 0u) {
            run = true;
        } else {
            run = (flags & 0x30u) != 0u && (flags & 0xCu) != 0u;
        }
        if (run) {
            const float limit = float_of(0x41055556u);
            if (object->f4->f6C4 < limit) {
                countdown = unit->fC;
                state = 0u;
                const u32 next = countdown + 1u;
                countdown = next;
                unit->fC = next;
            } else {
                countdown = unit->fC;
                const float scaled = unit->f28 * 0.5f;
                state = 0u;
                unit->f28 = scaled;
            }
        } else {
            state = 0u;
        }
    }
    const u32 fast = unit->f6E < 0x3Cu ? 1u : 0u;
    const u32 sub = u8(unit->f96);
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
    float f20 = unit->f44;
    bool to_fc8c = false;
    if (value > 0 || flag_byte != 0u) {
        if (float_of(0x3F666666u) < f20) {
            const float f21 = unit->f60;
            const s32 signed_flag = unit->f51;
            const Ptr<Object_088BFA4C_found> found = func_088B29FC(game, self->f0, static_cast<u32>(signed_flag));
            float f2 = 0.0f;
            bool close = true;
            if (found != 0u) {
                const Ptr<Object_088BFA4C_inner> inner = found->fC;
                f2 = inner->f6B4 - object->f4->f6B4;
                close = !(f2 < float_of(0xC09CCCCDu));
            }
            if (close) {
                if (float_of(0x3E99999Au) < f21) {
                    countdown = unit->fC;
                    value = static_cast<s32>(static_cast<s16>(countdown));
                    to_fc8c = true;
                }
            } else {
                const Ptr<CarRecord> base = object->f0;
                const float factor = base->f13AC * -2.0f;
                float raised = f2 * factor;
                if (1.0f < raised) raised = 1.0f;
                if (unit->f2C < raised) unit->f2C = raised;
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
    const float target = unit->f20;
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
            const u32 mode_byte = unit->f10;
            const u32 reached = func_088BBA00(game, mode_byte, self);
            if (static_cast<s32>(reached) >= 0) {
                func_088BF978(game, reached, 0u, self);
                unit->fC = 0xB4u;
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
    float scaled = unit->f28 * scale;
    unit->f28 = scaled;
    if (scaled < 0.0f) {
        scaled = 0.0f;
        unit->f28 = 0.0f;
    }
    if (1.0f < scaled) unit->f28 = 1.0f;
    if (state == 0u) return;
    if ((unit->f48 & 0x3Fu) != 0u) return;
    if (unit->f10 == 6u) return;
    if (unit->f52 != 0u) return;
    frame.close();
    return func_088BF978(game, 6u, 0u, self);
}

// 0x088BFE70 (a0 = the object, a1 = the two-float position that is read and steered): the steering/obstacle pass.
// The record at *(a0 + 0x24) holds the axis state (byte +0x10, +0x15, +0x51, +0x94, +0x96), the motion weight
// (float +0x20), the distance band (floats +0x58 / +0x5C), the turn-back rate (float +0x7C) and the last steering
// offsets (floats +0x80 / +0x84). *(a0 + 8) is the motion holder (+0x10..+0x18 source point, +0x4F4 rate), *(a0 + 0x14)
// the object whose byte +8 / +9 gate the band and the reaction. The first 0x088BF1FC call fills sp + 0xC (the source
// point handed to both calls); the second fills sp + 4 (its x) and sp + 8 (its y).
GT_FUNCTION(0x088BFE70u, func_088BFE70, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088BC574_2> position)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(Vector3, point, 0xCu);   // three floats, filled by the first 0x088BF1FC call
    GT_LOCAL(Object_088B5E68, target, 4u);    // two floats, filled by the second
    const Ptr<Object_088BB57C> inner = self->f24;
    const Ptr<Object_088BC000_result> motion = pointer_cast<Object_088BC000_result>(self->f4.f4);

    point.x = motion->f10;
    point.y = motion->f14;
    point.z = motion->f18;

    const float angle = func_088BC31C(game, self);
    GuestResult call = call_address(game, 0x088BF1FCu, {self, inner->f10, inner->f11, address_of(point), position}, {angle});
    const float reach = call.f0;
    float weight = inner->f20;
    float f3 = weight;

    if (0.0f < weight) {
        func_088BF1FC(game, self, inner->f15, inner->f11, &point, pointer_cast<Object_088BF1FC_4>(&target), reach);
        const Ptr<Object_088BB4B8_1> followed = self->f14;
        if (followed->f8 == 1u) {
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
            const u32 axis = inner->f10;
            const float high = inner->f58;
            const float low = inner->f5C;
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
                    const u32 code = inner->f15;
                    if (((code - 8u) & 0xFFu) >= 2u && remaining < 0x4Bu)
                        func_088BF978(game, code, 0u, self);
                }
                f3 = inner->f20;
            } else {
                // 0x088BFFEC: the distance to the target decides how much weight is left.
                const float py = position->f4;
                const float px = position->f0;
                const float by = float_of(target.f4);  // sp + 8: the second call's y (the draft read the point's slots)
                const float bx = float_of(target.f0);       // sp + 4: its x
                const float dy = py - by;
                const float dx = px - bx;
                const float distance2 = hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy);
                const float distance = func_08B49D7C(game, distance2);
                const Ptr<Object_088BB4B8_1> stop = self->f14;
                const Ptr<Object_088BC000_result> holder = pointer_cast<Object_088BC000_result>(self->f4.f4);
                const float range = hot::psp_mul(stop->f78, holder->f4F4);
                if (distance < range) {
                    f3 = 0.0f;
                } else {
                    const float stepped = inner->f20 - range / distance;
                    f3 = stepped < 0.0f ? 0.0f : stepped;
                }
                inner->f20 = f3;
            }
        } else {
            f3 = inner->f20;
        }
        // 0x088C00F4: steer the position toward the second call's target by the remaining weight.
        const float px = position->f0;
        const float py = position->f4;
        position->f0 = hot::psp_mul(float_of(target.f0) - px, f3) + px;
        position->f4 = hot::psp_mul(float_of(target.f4) - py, f3) + py;
    }

    // 0x088C0130: f20 / f21 keep the position this frame, as the original keeps them in $f20 / $f21.
    float f20 = position->f0;
    float f21 = position->f4;
    const Ptr<Object_088BC000_result> holder = pointer_cast<Object_088BC000_result>(self->f4.f4);
    const u32 axis_half = inner->f2;
    u32 moved = 0u;
    u32 result = 0u;
    bool obstacle = false;

    if (holder->f3 == 2 || holder->fE != 0u) {
        if (inner->f94 != 0u) {
            // skip the obstacle block
        } else if ((axis_half & 2u) != 0u) {
            // skip
        } else if (inner->fF != 0u) {
            // skip
        } else if (inner->f6D != 0u) {
            // skip
        } else {
            const u32 state = inner->f10;
            if (state != 3u && state != 4u) obstacle = true;
        }
    }

    if (obstacle) {
        // 0x088C018C: the obstacle the object tracks at +0x28, with +0x2C as its context.
        const Ptr<Object_088B5DA4> tracked = self->f28;
        const Ptr<Object_088B8F38_1> owning = self->f2C;
        func_088B8F38(game, tracked, owning);
        if (func_088B5DA4(game, tracked) != 0u) {
            if (tracked->f198 != 0u) {
                func_088B5E68(game, &target, tracked);
                const float near_y = float_of(target.f4);
                const float near_x = float_of(target.f0);
                const float base_x = point.x;
                const float base_y = point.y;
                const float rel_x = near_x - base_x;
                const float rel_y = -near_y - base_y;
                const float distance2 = hot::psp_mul(rel_x, rel_x) + hot::psp_mul(rel_y, rel_y);
                const float turn = func_08B4A430(game, -rel_x, rel_y);
                local_0 = turn;
                const Ptr<Object_088B8F38_1> context = self->f2C;  // 0x088C01F4: reloaded after 0x08B4A430
                const float bearing = func_0893C60C(game, &local_0, address_of(context->f10));
                const u32 blocker = tracked->f198;  // 0x088C024C / 0x088C0264: reloaded after the calls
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
        const s32 kind = inner->f96;
        if ((((static_cast<u32>(kind) - 1u) & 0xFFu) < 2u) || kind == 5) {
            moved = 0u;
            result = 0u;
        } else {
            result = moved;
        }
    }

    // 0x088C0348: the steering angle from the level byte at +0xA3 (0 below 120, else (level - 120) / 60).
    const u32 level = inner->fA3;
    float steer = 0.0f;
    if (level >= 0x78u) steer = static_cast<float>(static_cast<s32>(level - 0x78u)) / 60.0f;
    const u32 steer_half = inner->f2;  // 0x088C0314 / 0x088C0334 / 0x088C033C: reloaded after the obstacle calls
    if ((steer_half & 1u) != 0u && !(0.4f <= steer)) steer = 0.4f;

    // 0x088C03B8: the path-lock at +0x90 is cleared first (the store sits in the delay slot of the moved test,
    // so it happens on the not-moving path too); only a moving object with steer > 0 and +0x51 == -1 skips it.
    // The clear sits in the delay slots of branch-likely instructions (0x088C03BC, 0x088C03C4, 0x088C05D4, 0x088C03E4), so it only
    // runs when the call at 0x088C03F0 is skipped.
    const Ptr<Object_088BC000_result> gate_holder = pointer_cast<Object_088BC000_result>(self->f4.f4);  // 0x088C0314 / 0x088C0324 / 0x088C0338: reloaded after the obstacle calls
    if (gate_holder->f3 != 0 && moved == 0u && !(steer <= 0.0f) &&
        inner->f51 == -1) {
        func_088BC574(game, self, pointer_cast<Object_088BC574_1>(&point), position, steer);  // f12 = steer (the callee keeps it in f24)
    } else {
        inner->f90 = 0.0f;
    }

    // 0x088C03F8: the followed object's flags pick the reaction; the turn-back rate at +0x7C drives it. The
    // reaction call only happens on the "not reacting" gate (followed +9 set, +0xF and +0x6D clear) with no move.
    const Ptr<Object_088BB4B8_1> followed = self->f14;
    const bool steady = followed->f9 != 0u && inner->fF == 0u &&
                        inner->f6D == 0u;
    if (moved != 0u) {
        // 0x088C0444: wind the turn-back rate down and pull the position back toward the last offsets.
        float rate = inner->f7C;
        if (rate < 0.0f) {
            inner->f7C = rate + 1.0f;
        } else if (0.0f < rate) {
            const float stepped = rate - float_at(game, self->f4.f4 + 0x4F4u);  // 0x088C047C: holder reloaded
            inner->f7C = stepped <= 0.0f ? 0.01f : stepped;
        } else {
            inner->f7C = 1.0f;
        }
        inner->f80 = f20;
        inner->f84 = f21;
        const float blend = inner->f7C;
        const float px = position->f0;
        const float py = position->f4;
        position->f0 = hot::psp_mul(px - f20, blend) + f20;
        position->f4 = hot::psp_mul(py - f21, blend) + f21;
    } else {
        if (steady) func_088BF3BC(game, self, &point, position);
        // 0x088C04F0: the turn-back rate climbs back; a positive rate re-asks the object at +0x1C.
        const float rate = inner->f7C;
        if (0.0f < rate) {
            inner->f7C = -(1.0f - rate);  // 0x088C050C: sub.s then neg.s (a rate of 1.0 stores -0.0)
            const Ptr<Object_088BBED4> object = self->f1C;  // 0x088C0524: loaded in the jal delay slot, before 0x088DF13C
            const Ptr<float> answer_at = func_088DF13C(game, self->f4.f8, self->f4.fC);
            const Ptr<Object_088BC000_result> source = pointer_cast<Object_088BC000_result>(self->f4.f4);
            const float f12 = *answer_at;
            const float f13 = source->f10;
            const float f14 = source->f14;
            const u32 answer = func_088BBED4(game, object, 0u, f12, f13, f14);
            if (answer != inner->f10) func_088BF978(game, answer, 0u, self);
        } else if (rate < 0.0f) {
            // 0x088C0564: a negative rate rises toward zero and pushes the position away from the offsets.
            const float stepped = rate + float_at(game, self->f4.f4 + 0x4F4u);  // 0x088C0574: holder reloaded
            // 0x088C0594: the stepped value is stored first, and 0x088C0598 overwrites it with 0 only when it went above 0.
            inner->f7C = 0.0f < stepped ? 0.0f : stepped;
            const float saved_x = inner->f80;
            const float saved_y = inner->f84;
            const float back = -inner->f7C;
            const float px = position->f0;
            const float py = position->f4;
            position->f4 = hot::psp_mul(back, saved_y - py) + py;
            position->f0 = hot::psp_mul(back, saved_x - px) + px;
        }
    }

    // 0x088C0608: the kept position plus the source point is what the next frame reads back.
    inner->f3C = point.x + position->f0;
    inner->f40 = point.y + position->f4;
    return result;
}

} // namespace gt::game
