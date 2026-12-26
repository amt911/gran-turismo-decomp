// Structured rewrites of functions from 089401AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0895.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Whether the object (a0) allows the action kind (a1, 1-6) given the flags of its record at +8: 0 or 1, 6 for a kind of 0 or
// less and -1 for a kind of 7 or more. The answer is returned in both v0 and v1.
GT_FUNCTION(0x089445D8u, func_089445D8, Word, (Game &game, u32 self, u32 kind)) {
    Frame frame(game, 0x10u);
    if (signed_of(kind) <= 0) return 6u;
    if (signed_of(kind) >= 7) return 0xFFFFFFFFu;
    const u32 record = word(game, self + 8u);
    if (s8_at(game, record + 3u) == 2 || u8_at(game, record + 0xEu) != 0u) return 0u;
    u32 mask = 0u;
    switch (kind) {
    case 1u: mask = 1u; break;
    case 2u: mask = 2u; break;
    case 3u: mask = 4u; break;
    case 4u: mask = 8u; break;
    default: mask = 0x10u; break;
    }
    if ((u8_at(game, record + 0xBu) & mask) != 0u) return 0u;
    if (kind == 3u) return func_08944588(game, self) != 0u ? 1u : 0u;
    if (kind == 2u) return s8_at(game, record + 0x541u) != 0 ? 1u : 0u;
    return 1u;
}

// Returns the value (f12), replaced by an entry of the table at 0x08CF2AB0 when the object (a0) has a record kind other than
// 2, flag +0xE clear and action 2 allowed: the entry is picked by the level from 0x089444F8, in steps of 5.
GT_FUNCTION(0x089448D4u, func_089448D4, Float, (Game &game, u32 self, float otherwise)) {
    Frame frame(game, 0x20u);
    const u32 record = word(game, self + 8u);
    if (s8_at(game, record + 3u) == 2 || u8_at(game, record + 0xEu) != 0u) return otherwise;
    if (signed_of(func_089445D8(game, self, 2u)) <= 0) return otherwise;
    const s32 level = signed_of(func_089444F8(game, self, 2u, 0u, 0u));
    s32 above = 0;
    if (level >= 5) above = level < 51 ? level - 5 : 45;
    return float_at(game, 0x08CF2AB0u + static_cast<u32>(above / 5) * 4u);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Blends a value (f12) towards 1: the weight is 0.3 of how far f13 is below 4.1666665 (as a fraction of it), never negative.
// Returns (1 - weight) * value + weight.
GT_FUNCTION(0x089401ACu, func_089401AC, Float, (Game &, float value, float level)) {
    const float full = float_of(0x40855556u);
    const float shortfall = (full - level) / full;
    float weight = 0.0f;
    if (!(shortfall < 0.0f)) weight = shortfall * float_of(0x3E99999Au);
    return weight + psp_mul(1.0f - weight, value);
}

// Sets byte +4 of the record at self+8 from byte +1 of the request (a1): 0 when the record's kind (+3) is 2, the request's byte
// when it is 0 or 4. Then runs 0x08958B94 with "request byte +0xB is set" and continues into 0x0895BB58(self, a2 & 0xFF).
GT_FUNCTION(0x08940218u, func_08940218, Void, (Game &game, u32 self, u32 request, u32 a2)) {
    const u32 value = a2 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        const u32 record = word(game, self + 8u);
        const s32 kind = s8_at(game, record + 3u);
        const u32 setting = static_cast<u32>(s8_at(game, request + 1u));
        if (kind == 2) {
            put8(game, record + 4u, 0u);
        } else if (kind == 4 || kind == 0) {
            put8(game, record + 4u, setting);
        }
        const u32 enabled = s8_at(game, request + 0xBu) != 0 ? 1u : 0u;
        func_08958B94(game, self, enabled);
    }
    func_0895BB58(game, self, value);
}

// Converts two byte arrays (t0, t1; a3 entries) into floats at a1 (byte * 0x3E8E38E4) and a2 (byte * 0.2 * pi / 180), then
// continues into 0x08946734(a0, count, first output, second output, 0, 0).
GT_FUNCTION(0x0894161Cu, func_0894161C, Void,
            (Game &game, u32 a0, u32 first_output, u32 second_output, u32 a3, u32 first_source, u32 second_source)) {
    const u32 count = a3 & 0xFFu;
    for (u32 index = 0u; index < count; ++index) {
        const u32 first = u8_at(game, first_source + index);
        put_float(game, first_output + index * 4u, static_cast<float>(signed_of(first)) * float_of(0x3E8E38E4u));
        const u32 second = u8_at(game, second_source + index);
        put_float(game, second_output + index * 4u,
                  static_cast<float>(signed_of(second)) * float_of(0x3E4CCCCDu) * float_of(0x3C8EFA35u));
    }
    func_08946734(game, a0, count, first_output, second_output);
}

// Adds an amount (f12) to the object's (a0) current value, capped at the float at 0x08CF2EC4, and stores the sum. Returns the
// part of the amount that fitted.
GT_FUNCTION(0x08947C74u, func_08947C74, Void, (Game &game, u32 self, float amount)) {
    Frame frame(game, 0x20u);
    const float current = func_08947B98(game, self);
    func_08947B50(game, self, amount);
    float sum = current + amount;
    const float limit = float_at(game, 0x08CF2EC4u);
    if (limit < sum) {
        amount = amount - (sum - limit);
        sum = limit;
    }
    func_08947B44(game, self, sum);
}

// Runs 0x089494D4(object, a1) into a stack record and then 0x08949730(byte +0x155, record, a3, t0), with the object's
// halfword at +0x150 replaced by a2 for the duration.
GT_FUNCTION(0x089498F4u, func_089498F4, Word, (Game &game, u32 object, u32 source, u32 replacement, u32 third, u32 fourth)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 previous = u16_at(game, object + 0x150u);
    put16(game, object + 0x150u, replacement);
    func_089494D4(game, object, source, frame.at(0u), 0u);
    result = func_08949730(game, u8_at(game, object + 0x155u), frame.at(0u), third, fourth);
    put16(game, object + 0x150u, previous);
    return result;
}

// Updates the state (+8) of the object (a0). With the flag (a1) set it only clears byte +0xF. Otherwise that byte says whether
// the object is at rest: then nine accumulators are cleared, else the pair at +0x6CC advances by the frame time.
GT_FUNCTION(0x0894AA7Cu, func_0894AA7C, Void, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 state = word(game, object + 8u);
    const float step_time = func_0895549C(game, object);
    if (flag != 0u) {
        put8(game, state + 0xFu, 0u);
        return;
    }
    bool resting = false;
    if (u8_at(game, state + 0xDu) != 0u) {
        resting = true;
    } else if (u8_at(game, state + 0xEu) == 0u && s8_at(game, state + 3u) != 2) {
        const float speed = float_at(game, state + 0x6C4u);
        if (float_of(0xBE8E38E4u) < speed && speed < float_of(0x3E8E38E4u)) {
            bool stopped = true;
            for (u32 index = 0u; index < 4u; ++index) {
                const u32 wheel = func_08955300(game, object, index);
                if (!(float_at(game, wheel + 0x70u) == 0.0f)) {
                    stopped = false;
                    break;
                }
            }
            const bool held = 0.0f < float_at(game, state + 0x538u) || 0.0f < float_at(game, state + 0x53Cu);
            resting = stopped && held;
        }
    }
    put8(game, state + 0xFu, resting ? 1u : 0u);
    if (resting) {
        for (const u32 offset : {0x6C8u, 0x6F8u, 0x6CCu, 0x6D0u, 0x6A4u, 0x6B4u, 0x6B8u, 0x6C0u, 0x6C4u}) {
            put(game, state + offset, 0u);
        }
        return;
    }
    const float first_rate = float_at(game, state + 0x6B4u);
    const float second_rate = float_at(game, state + 0x6B8u);
    const float first_step = psp_mul(step_time, first_rate);
    const float second_step = psp_mul(step_time, second_rate);
    u32 element = state;
    for (u32 index = 0u; index < 2u; ++index, element += 4u) {
        const float first = float_at(game, element + 0x1Cu);
        const float second = float_at(game, element + 0x28u);
        const float total = float_at(game, element + 0x6CCu);
        put_float(game, element + 0x6CCu, total + (psp_mul(first_step, first) + psp_mul(second_step, second)));
    }
}

// For each of two entries whose float at self+0xE4 is not zero, calls 0x0894C07C(self, a1 or a2 as a signed halfword, index)
// and stores the result in the float pair at a3 (zero otherwise). Returns 1 plus the sum of the results.
GT_FUNCTION(0x0894C178u, func_0894C178, Float, (Game &game, u32 self, u32 a1, u32 a2, u32 output)) {
    Frame frame(game, 0x40u);
    put16(game, frame.at(0u), a1);
    put16(game, frame.at(2u), a2);
    put_float(game, output, 0.0f);
    put_float(game, output + 4u, 0.0f);
    float sum = 0.0f;
    for (u32 index = 0u; index < 2u; ++index) {
        if (float_at(game, self + 0xE4u + index * 4u) == 0.0f) continue;
        const u32 input = static_cast<u32>(s16_at(game, frame.at(index * 2u)));
        const float share = func_0894C07C(game, self, input, index);
        sum = sum + share;
        put_float(game, output + index * 4u, share);
    }
    return sum + 1.0f;
}

} // namespace gt::game
