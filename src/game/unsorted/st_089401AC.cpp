// Structured rewrites of functions from 089401AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089401AC {

using namespace gt::game::structured;

// Blends a value (f12) towards 1: the weight is 0.3 of how far f13 is below 4.1666665 (as a fraction of it), never negative.
// Returns (1 - weight) * value + weight.
void func_089401AC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const float value = float_argument(ctx, 0);
    const float level = float_argument(ctx, 1);
    const float full = float_of(0x40855556u);
    const float shortfall = (full - level) / full;
    float weight = 0.0f;
    if (!(shortfall < 0.0f)) weight = shortfall * float_of(0x3E99999Au);
    give_float(ctx, weight + psp_mul(1.0f - weight, value));
}

// Sets byte +4 of the record at self+8 from byte +1 of the request (a1): 0 when the record's kind (+3) is 2, the request's byte
// when it is 0 or 4. Then runs 0x08958B94 with "request byte +0xB is set" and continues into 0x0895BB58(self, a2 & 0xFF).
void func_08940218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    const u32 value = argument(ctx, 2) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = word(rt, self + 8u);
        const s32 kind = s8_at(rt, record + 3u);
        const u32 setting = static_cast<u32>(s8_at(rt, request + 1u));
        if (kind == 2) {
            put8(rt, record + 4u, 0u);
        } else if (kind == 4 || kind == 0) {
            put8(rt, record + 4u, setting);
        }
        const u32 enabled = s8_at(rt, request + 0xBu) != 0 ? 1u : 0u;
        give(ctx, kind == 2 ? 2u : 4u);
        call(rt, ctx, 0x08958B94u, {self, enabled, setting});
    }
    tail_call(ctx, 0x0895BB58u, {self, value});
}

// Sets up the state (self+8) from the parameter table (self+0xC) at a scale (f12) capped by the table's float +0x1360:
// scaled vectors, a clamped rate and its angle, the four records of 0x08955300 and two more scaled floats.
void func_08940610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float requested = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 table = word(rt, self + 0xCu);
    float scale = float_at(rt, table + 0x1360u);
    const u32 state = word(rt, self + 8u);
    if (!(scale < requested)) scale = requested;
    put(rt, state + 0x6F8u, 0u);
    put(rt, state + 0x6F0u, 0u);
    put(rt, state + 0x6F4u, 0u);
    put(rt, state + 0x6E4u, 0u);
    put(rt, state + 0x6E8u, 0u);
    put(rt, state + 0x6ECu, 0u);
    for (u32 axis = 0u; axis < 3u; ++axis) {
        put_float(rt, state + 0x6CCu + axis * 4u, psp_mul(scale, float_at(rt, state + 0x1Cu + axis * 4u)));
    }
    put(rt, state + 0x6D8u, word(rt, state + 0x704u));
    const u32 group = table + 0x270u;
    put_float(rt, state + 0x6DCu, scale);
    call(rt, ctx, 0x0894020Cu, {self}, {scale});
    const u32 handle = call(rt, ctx, 0x0895DD80u, {self, 0u}, {scale});
    call(rt, ctx, 0x0895DCACu, {self, handle});

    const u32 kind = u8_at(rt, state + 0x5F8u);
    const float ratio = float_at(rt, table + 0x2F0u + kind * 4u);
    put_float(rt, state + 0x5F0u, 1.0f);
    put_float(rt, state + 0x590u, psp_mul(scale, ratio));
    call(rt, ctx, 0x0895BBD8u, {group, state + 0x590u, state + 0x5F0u});

    // Keep the rate between the table's two limits (rpm, turned into radians per second).
    const float per_rpm = float_of(0x3DD67750u);
    const u32 lower_rpm = u16_at(rt, table + 0x23Eu);
    float rate = float_at(rt, state + 0x590u);
    const float lower = static_cast<float>(signed_of(lower_rpm)) * per_rpm;
    if (rate < lower) {
        rate = lower;
        put_float(rt, state + 0x590u, lower);
    } else {
        const float upper = static_cast<float>(signed_of(u16_at(rt, table + 0x23Cu))) * per_rpm;
        if (upper < rate) {
            rate = upper;
            put_float(rt, state + 0x590u, upper);
        }
    }
    put8(rt, state + 0x57Au, 0u);
    const u32 rpm = static_cast<u32>(gt::trunc_word(psp_mul(rate, 60.0f) / float_of(0x40C90FDBu)));
    put16(rt, state + 0x58Eu, rpm);
    if (!(float_at(rt, table + 0x26Cu) == 0.0f)) {
        put16(rt, state + 0x588u, rpm);
        if (0.0f < float_at(rt, table + 0x258u)) put16(rt, state + 0x58Au, rpm);
        const u32 current = static_cast<u32>(s16_at(rt, state + 0x58Eu));
        const float curve = call_float(rt, ctx, 0x0894C240u, {table + 0x170u, current, current, frame.at(0u)});
        const u32 current_half = u16_at(rt, state + 0x58Eu);
        put_float(rt, state + 0x5A4u, curve);
        put_float(rt, state + 0x584u, 1.0f);
        put16(rt, state + 0x58Cu, current_half);
        put_float(rt, state + 0x5A0u, 0.0f);
        put_float(rt, state + 0x59Cu, 1.0f);
        put8(rt, state + 0x57Bu, 0u);
    }
    put8(rt, state + 0x5F9u, 1u);
    put_float(rt, state + 0x5ECu, 1.0f);
    put8(rt, state + 0x732u, 0xFFFFFFFFu);
    put_float(rt, state + 0x6C4u, scale);
    put(rt, state + 0x6C8u, 0u);
    put8(rt, state + 0x733u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, index});
        put_float(rt, record + 0x30u, scale);
        put_float(rt, record + 0x34u, scale);
    }
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 overridden = u8_at(rt, group + 4u);
        float value = float_at(rt, group + 0xB0u + index * 4u);
        if (overridden != 0u) value = float_at(rt, group + u8_at(rt, group + 2u) * 4u + 0xB0u);
        put_float(rt, state + 0x5FCu + index * 4u, psp_mul(scale, value));
    }
    const u32 layout = u8_at(rt, table + 0x52u);
    give(ctx, 8u);
    if (layout == 8u) call(rt, ctx, 0x08954AECu, {self});
    call(rt, ctx, 0x08957B30u, {self});
    call(rt, ctx, 0x0895F41Cu, {self});
}

// Converts two byte arrays (t0, t1; a3 entries) into floats at a1 (byte * 0x3E8E38E4) and a2 (byte * 0.2 * pi / 180), then
// continues into 0x08946734(a0, count, first output, second output, 0, 0).
void func_0894161C(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 3) & 0xFFu;
    const u32 first_output = argument(ctx, 1);
    const u32 second_output = argument(ctx, 2);
    const u32 first_source = argument(ctx, 4);
    const u32 second_source = argument(ctx, 5);
    for (u32 index = 0u; index < count; ++index) {
        const u32 first = u8_at(rt, first_source + index);
        put_float(rt, first_output + index * 4u, static_cast<float>(signed_of(first)) * float_of(0x3E8E38E4u));
        const u32 second = u8_at(rt, second_source + index);
        put_float(rt, second_output + index * 4u,
                  static_cast<float>(signed_of(second)) * float_of(0x3E4CCCCDu) * float_of(0x3C8EFA35u));
        give(ctx, first);
    }
    tail_call(ctx, 0x08946734u, {argument(ctx, 0), count, first_output, second_output, 0u, 0u});
}

// Scales the float at +0x4A8 of the 0x268-byte slots of the object (a0): slots 0-2 for mode (a1) 0, 3-5 for mode 1, else all
// six; zero floats are left alone. Byte +0x13E2 then says whether the floats at +0x4B0 and +0xBE8 differ.
void func_08942548(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    s32 first = 0;
    s32 end = 3;
    if (mode == 1u) {
        first = 3;
        end = 6;
    } else if (mode != 0u) {
        end = 6;
    }
    u32 slot = object + static_cast<u32>(first) * 0x268u + 0x4A0u;
    for (s32 index = first; index != end; ++index, slot += 0x268u) {
        const float stored = float_at(rt, slot + 8u);
        give(ctx, static_cast<u32>(index >> 31));
        if (stored == 0.0f) continue;
        const u32 pair = static_cast<u32>(index / 3);
        const float half = float_at(rt, object + 0x13D0u + pair * 4u) * 0.5f;
        const float input = half + float_at(rt, object + 0x3A4u + pair * 116u);
        give(ctx, object + pair * 116u);
        const float mixed = call_float(rt, ctx, 0x08946C58u, {object, pair * 2u}, {input});
        const float before = float_at(rt, slot + 8u);
        const float factor = call_float(rt, ctx, 0x089467ACu, {slot + 0x22Cu}, {mixed});
        put_float(rt, slot + 8u, psp_mul(before, factor));
    }
    const bool equal = float_at(rt, object + 0x4B0u) == float_at(rt, object + 0xBE8u);
    put8(rt, object + 0x13E2u, 0u);
    if (!equal) {
        put8(rt, object + 0x13E2u, 1u);
        give(ctx, 1u);
    }
}

// Whether the object (a0) allows the action kind (a1, 1-6) given the flags of its record at +8: 0 or 1, 6 for a kind of 0 or
// less and -1 for a kind of 7 or more. The answer is returned in both v0 and v1.
void func_089445D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(kind) <= 0) {
        give_pair(ctx, 6u, 6u);
        return;
    }
    if (signed_of(kind) >= 7) {
        give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
        return;
    }
    const u32 record = word(rt, self + 8u);
    u32 answer = 0u;
    if (s8_at(rt, record + 3u) != 2 && u8_at(rt, record + 0xEu) == 0u) {
        u32 mask = 0u;
        switch (kind) {
        case 1u: mask = 1u; break;
        case 2u: mask = 2u; break;
        case 3u: mask = 4u; break;
        case 4u: mask = 8u; break;
        default: mask = 0x10u; break;
        }
        if ((u8_at(rt, record + 0xBu) & mask) == 0u) {
            if (kind == 3u) {
                give(ctx, 2u);
                answer = call(rt, ctx, 0x08944588u, {self, kind, self, record}) != 0u ? 1u : 0u;
            } else if (kind == 2u) {
                answer = s8_at(rt, record + 0x541u) != 0 ? 1u : 0u;
            } else {
                answer = 1u;
            }
        }
    }
    give_pair(ctx, answer, answer);
}

// Returns the value (f12), replaced by an entry of the table at 0x08CF2AB0 when the object (a0) has a record kind other than
// 2, flag +0xE clear and action 2 allowed: the entry is picked by the level from 0x089444F8, in steps of 5.
void func_089448D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float result = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = word(rt, self + 8u);
    if (s8_at(rt, record + 3u) != 2 && u8_at(rt, record + 0xEu) == 0u) {
        if (signed_of(call(rt, ctx, 0x089445D8u, {self, 2u})) > 0) {
            const s32 level = signed_of(call(rt, ctx, 0x089444F8u, {self, 2u, 0u, 0u}));
            s32 above = 0;
            if (level >= 5) above = level < 51 ? level - 5 : 45;
            result = float_at(rt, 0x08CF2AB0u + static_cast<u32>(above / 5) * 4u);
        }
    }
    give_float(ctx, result);
}

// Adds an amount (f12) to the object's (a0) current value, capped at the float at 0x08CF2EC4, and stores the sum. Returns the
// part of the amount that fitted.
void func_08947C74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float current = call_float(rt, ctx, 0x08947B98u, {self}, {amount});
    call(rt, ctx, 0x08947B50u, {self}, {amount});
    float sum = current + amount;
    const float limit = float_at(rt, 0x08CF2EC4u);
    if (limit < sum) {
        amount = amount - (sum - limit);
        sum = limit;
    }
    call(rt, ctx, 0x08947B44u, {self}, {sum});
    give_float(ctx, amount);
}

// A signed limit for the object (a0): a magnitude from the state's (+8) speed, capped by twice a curve value of the record
// that 0x0894268C picks, with the sign of the state's float +0x520.
void func_089481FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 state = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const float input = float_at(rt, state + 0x520u);
    const float speed = float_at(rt, state + 0x6C4u);
    const float response = call_float(rt, ctx, 0x08B49F68u, {object}, {input});
    float magnitude = speed * response;
    magnitude = magnitude / float_at(rt, table + 0x18u);
    magnitude = magnitude * float_at(rt, state + 0x6C4u);
    if (magnitude < 0.0f) magnitude = -magnitude;

    const u32 side = 0.0f < float_at(rt, state + 0x520u) ? 1u : 0u;
    const u32 wheel = call(rt, ctx, 0x08955300u, {object, side});
    const u32 target = call(rt, ctx, 0x0894268Cu, {table, side, u8_at(rt, wheel + 0xE9u)});
    float slip = float_at(rt, state + 0x520u) * 1.5f;
    if (slip < 0.0f) slip = -slip;
    const float curve = call_float(rt, ctx, 0x089467ACu, {target + 0x6Cu}, {slip});
    float bound = curve * float_at(rt, target);
    bound = bound + bound;
    if (bound < 0.0f) bound = -bound;
    if (bound < magnitude) magnitude = bound;
    if (float_at(rt, state + 0x520u) < 0.0f) magnitude = -magnitude;
    give_float(ctx, magnitude);
}

// Runs 0x089494D4(object, a1) into a stack record and then 0x08949730(byte +0x155, record, a3, t0), with the object's
// halfword at +0x150 replaced by a2 for the duration.
void func_089498F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 replacement = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 previous = u16_at(rt, object + 0x150u);
    put16(rt, object + 0x150u, replacement);
    call(rt, ctx, 0x089494D4u, {object, source, frame.at(0u), 0u});
    call(rt, ctx, 0x08949730u, {u8_at(rt, object + 0x155u), frame.at(0u), third, fourth});
    put16(rt, object + 0x150u, previous);
}

// Updates the state (+8) of the object (a0). With the flag (a1) set it only clears byte +0xF. Otherwise that byte says whether
// the object is at rest: then nine accumulators are cleared, else the pair at +0x6CC advances by the frame time.
void func_0894AA7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 state = word(rt, object + 8u);
    const float step_time = call_float(rt, ctx, 0x0895549Cu, {object, argument(ctx, 1)});
    if (flag != 0u) {
        put8(rt, state + 0xFu, 0u);
        return;
    }
    bool resting = false;
    if (u8_at(rt, state + 0xDu) != 0u) {
        resting = true;
    } else if (u8_at(rt, state + 0xEu) == 0u && s8_at(rt, state + 3u) != 2) {
        const float speed = float_at(rt, state + 0x6C4u);
        if (float_of(0xBE8E38E4u) < speed && speed < float_of(0x3E8E38E4u)) {
            bool stopped = true;
            for (u32 index = 0u; index < 4u; ++index) {
                const u32 wheel = call(rt, ctx, 0x08955300u, {object, index});
                if (!(float_at(rt, wheel + 0x70u) == 0.0f)) {
                    stopped = false;
                    break;
                }
            }
            const bool held = 0.0f < float_at(rt, state + 0x538u) || 0.0f < float_at(rt, state + 0x53Cu);
            resting = stopped && held;
        }
    }
    put8(rt, state + 0xFu, resting ? 1u : 0u);
    if (resting) {
        for (const u32 offset : {0x6C8u, 0x6F8u, 0x6CCu, 0x6D0u, 0x6A4u, 0x6B4u, 0x6B8u, 0x6C0u, 0x6C4u}) {
            put(rt, state + offset, 0u);
        }
        give(ctx, 1u);
        return;
    }
    const float first_rate = float_at(rt, state + 0x6B4u);
    const float second_rate = float_at(rt, state + 0x6B8u);
    const float first_step = psp_mul(step_time, first_rate);
    const float second_step = psp_mul(step_time, second_rate);
    u32 element = state;
    for (u32 index = 0u; index < 2u; ++index, element += 4u) {
        const float first = float_at(rt, element + 0x1Cu);
        const float second = float_at(rt, element + 0x28u);
        const float total = float_at(rt, element + 0x6CCu);
        put_float(rt, element + 0x6CCu, total + (psp_mul(first_step, first) + psp_mul(second_step, second)));
    }
    give(ctx, element);
}

// For each of two entries whose float at self+0xE4 is not zero, calls 0x0894C07C(self, a1 or a2 as a signed halfword, index)
// and stores the result in the float pair at a3 (zero otherwise). Returns 1 plus the sum of the results.
void func_0894C178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put16(rt, frame.at(0u), argument(ctx, 1));
    put16(rt, frame.at(2u), argument(ctx, 2));
    put_float(rt, output, 0.0f);
    put_float(rt, output + 4u, 0.0f);
    float sum = 0.0f;
    for (u32 index = 0u; index < 2u; ++index) {
        if (float_at(rt, self + 0xE4u + index * 4u) == 0.0f) continue;
        const u32 input = static_cast<u32>(s16_at(rt, frame.at(index * 2u)));
        const float share = call_float(rt, ctx, 0x0894C07Cu, {self, input, index});
        sum = sum + share;
        put_float(rt, output + index * 4u, share);
    }
    give_float(ctx, sum + 1.0f);
}

} // namespace st_089401AC
} // namespace gt::game

GT_DECOMP(0x089401ACu, gt::game::st_089401AC::func_089401AC, gt::ReturnKind::Float);
GT_DECOMP(0x08940218u, gt::game::st_089401AC::func_08940218, gt::ReturnKind::Word);
GT_DECOMP(0x08940610u, gt::game::st_089401AC::func_08940610, gt::ReturnKind::Word);
GT_DECOMP(0x0894161Cu, gt::game::st_089401AC::func_0894161C, gt::ReturnKind::Word);
GT_DECOMP(0x08942548u, gt::game::st_089401AC::func_08942548, gt::ReturnKind::Word);
GT_DECOMP(0x089445D8u, gt::game::st_089401AC::func_089445D8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x089448D4u, gt::game::st_089401AC::func_089448D4, gt::ReturnKind::Float);
GT_DECOMP(0x08947C74u, gt::game::st_089401AC::func_08947C74, gt::ReturnKind::Float);
GT_DECOMP(0x089481FCu, gt::game::st_089401AC::func_089481FC, gt::ReturnKind::Float);
GT_DECOMP(0x089498F4u, gt::game::st_089401AC::func_089498F4, gt::ReturnKind::Word);
GT_DECOMP(0x0894AA7Cu, gt::game::st_089401AC::func_0894AA7C, gt::ReturnKind::Word);
GT_DECOMP(0x0894C178u, gt::game::st_089401AC::func_0894C178, gt::ReturnKind::Float);
