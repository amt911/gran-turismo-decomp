// Structured rewrites of functions from 08956B20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08956B20 {

using namespace gt::game::structured;

namespace {

// The turn that brings an angle at or beyond pi (or -pi) back: -2 pi, +2 pi, or zero when it needs none.
static float wrap_shift_760(float angle) {
    const float pi = float_of(0x40490FDBu), turn = float_of(0x40C90FDBu);
    if (pi <= angle) return -turn;
    if (angle <= -pi) return turn;
    return 0.0f;
}

// Wraps the angle stored at `address` by one turn when needed, adding the same turn to the float at `accumulator`.
static void wrap_stored_760(Runtime &rt, u32 address, u32 accumulator) {
    const float angle = float_at(rt, address);
    const float shift = wrap_shift_760(angle);
    if (shift == 0.0f) return;
    put_float(rt, address, angle + shift);
    put_float(rt, accumulator, float_at(rt, accumulator) + shift);
}

// value, plus value * gain * -0.0167 when (target - current) * value is positive (both fields of the block at object + 8).
static float eased_760(Runtime &rt, u32 object, u32 target_offset, u32 current_offset, u32 gain_address, float value) {
    const u32 state = word(rt, object + 8u);
    const float current = float_at(rt, state + current_offset);
    if (0.0f < psp_mul(float_at(rt, state + target_offset) - current, value)) {
        const float change = psp_mul(psp_mul(value, float_at(rt, gain_address)), float_of(0xBC88AB7Cu));
        value = value + change;
    }
    return value;
}

} // namespace

} // namespace st_08956B20
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08956B20;

// Per-step angle update of a car object (a0): wraps its angles and those of its four entries into [-pi, pi], carrying each turn into
// the record from 0x089551B0, then copies seven words of that record and runs 0x08956540 and 0x089503E0.
GT_FUNCTION(0x08956B20u, func_08956B20, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x30u);
        const u32 state = word(game, self + 8u);
        const u32 table = word(game, self + 0xCu);
        const u32 record = func_089551B0(game, self);
        const float factor = func_0895549C(game, self);
        wrap_stored_760(game, state + 0x704u, record + 0x3Cu);
        if (func_0894CCB8(game) != 0u) {
            for (u32 i = 0u; i < 2u; ++i) wrap_stored_760(game, state + 0x6FCu + i * 4u, record + 0x34u + i * 4u);
        }
        u32 rounds_left = 2u;
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 entry = func_08955300(game, self, i);
            const float weight = float_at(game, table + 0x320u + (i >> 1) * 4u);
            float angle = psp_mul(factor, psp_mul(float_at(game, entry + 0x34u), weight));
            if (u8_at(game, state + 0xFu) != 0u) angle = 0.0f;
            angle = angle + float_at(game, entry + 0x20u);
            for (rounds_left = 2u; rounds_left != 0u; --rounds_left) {
                const float shift = wrap_shift_760(angle);
                if (shift == 0.0f) break;
                angle = angle + shift;
                const u32 accumulator = record + 0x88u + i * 4u;
                put_float(game, accumulator, float_at(game, accumulator) + shift);
            }
            put_float(game, entry + 0x20u, angle);
        }
        u32 values[7];
        for (u32 i = 0u; i < 7u; ++i) values[i] = word(game, record + i * 4u);
        put(game, record + 0x1Cu, values[0]);
        put(game, record + 0x108u, values[6]);
        for (u32 i = 1u; i < 6u; ++i) put(game, record + 0x1Cu + i * 4u, values[i]);
        func_08956540(game, self);
    }
    func_089503E0(game, self);
}

// The float at +0x318 + 4 * (index / 2) of the table at object + 0xC; a0 = object, a1 = index.
GT_FUNCTION(0x08956E6Cu, func_08956E6C, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0 + 0xCu);
    const s32 pair = signed_of(a1) >> 1;
    return float_at(game, table + static_cast<u32>(pair) * 4u + 0x318u);
}

// The float at +0x328 + 4 * (index / 2) of the table at object + 0xC; a0 = object, a1 = index.
GT_FUNCTION(0x08956E84u, func_08956E84, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0 + 0xCu);
    const s32 pair = signed_of(a1) >> 1;
    return float_at(game, table + static_cast<u32>(pair) * 4u + 0x328u);
}

// A control value (f0) of a car object (a0) for input number a1, according to the device kind in its table.
GT_FUNCTION(0x08957930u, func_08957930, Float, (Game &game, u32 self, u32 input)) {
    const u32 table = word(game, self + 0xCu);
    if (u8_at(game, table + 0x52u) == 8u) {
        if (input == 0u) {
            return func_08954E80(game, self);
        }
        if (input == 1u) return func_08954E5C(game, self);
        return -1.0f;
    }
    const u32 type = u8_at(game, table + 0x140Fu);
    s32 available = 0;
    if (type < 9u) {
        const u32 bit = 1u << type;
        if ((bit & 0x166u) != 0u) {
            available = 1;
        } else if ((bit & 0x8u) != 0u) {
            available = 2;
        } else if ((bit & 0x10u) != 0u) {
            available = 4;
        }
    }
    float result = -1.0f;
    if (signed_of(input) < available) {
        const u32 state = word(game, self + 8u);
        if (type != 4u) {
            result = float_at(game, state + input * 4u + 0x610u);
        } else if (input == 1u) {
            const float pedal = float_at(game, state + 0x614u);
            result = 0.0f < pedal ? pedal : 0.0f;
        } else if (input == 2u) {
            const float pedal = float_at(game, state + 0x614u);
            float total = float_at(game, state + 0x610u);
            if (pedal < 0.0f) total = total - pedal;
            result = 1.0f < total ? 1.0f : total;
        } else if (input == 3u) {
            const float pedal = float_at(game, state + 0x614u);
            float total = float_at(game, state + 0x610u);
            if (0.0f < pedal) total = total + pedal;
            result = 1.0f < total ? 1.0f : total;
        } else if (input == 0u) {
            const float pedal = float_at(game, state + 0x614u);
            result = pedal < 0.0f ? -pedal : 0.0f;
        } else {
            result = 0.0f;
        }
    }
    return result;
}

// Where f12 falls between the two limits at +0x1410 and +0x1414 of the table at object (a0) + 0xC, as 0..1.
GT_FUNCTION(0x08957AD4u, func_08957AD4, Float, (Game &game, u32 a0, float value)) {
    const u32 table = word(game, a0 + 0xCu);
    const float low = float_at(game, table + 0x1410u);
    const float high = float_at(game, table + 0x1414u);
    if (value <= low) {
        return 0.0f;
    } else if (high <= value) {
        return 1.0f;
    } else {
        return (value - low) / (high - low);
    }
}

// For device types 1, 2, 5, 6 and 8: adds f12 * table[+0x141C] * state[+0x610] to state[+0x68C] (a0 = car object).
GT_FUNCTION(0x089582ACu, func_089582AC, Void, (Game &game, u32 self, float amount)) {
    const u32 table = word(game, self + 0xCu);
    const u32 state = word(game, self + 8u);
    const u32 type = u8_at(game, table + 0x140Fu);
    const u32 matched = (1u << (type & 31u)) & 0x166u;
    if (type >= 9u || matched == 0u) return;
    const float change = psp_mul(psp_mul(float_at(game, table + 0x141Cu), amount), float_at(game, state + 0x610u));
    put_float(game, state + 0x68Cu, float_at(game, state + 0x68Cu) + change);
}

// Converts the bytes of the settings block at 0x08CDE1D8 into the floats at 0x08CF34D0 and builds a curve from its points with
// 0x08946734. No arguments; returns the float block.
GT_FUNCTION(0x0895871Cu, func_0895871C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 source = 0x08CDE1D8u, output = 0x08CF34D0u;
    const float ninth = float_of(0x3E8E38E4u), small = float_of(0x3AE4C388u);
    const float first = static_cast<float>(u8_at(game, source));
    const u32 count = u8_at(game, source + 3u);
    const float divisor = static_cast<float>(u8_at(game, source + 1u));
    put_float(game, output, first * float_of(0x3DCCCCCDu));
    for (u32 i = 0u; i < count; ++i) {
        const float position = static_cast<float>(u8_at(game, source + 0xCu + i));
        const float value = static_cast<float>(u8_at(game, source + 4u + i));
        const float fraction = position / divisor;
        put_float(game, output + 4u + i * 4u, value * ninth);
        put_float(game, output + 0x24u + i * 4u, fraction);
    }
    func_08946734(game, 0x08CF3514u, count, output + 4u, output + 0x24u);
    const float signed_low = static_cast<float>(s8_at(game, source + 0x15u));
    const float signed_high = static_cast<float>(s8_at(game, source + 0x19u));
    const float byte_1b = static_cast<float>(u8_at(game, source + 0x1Bu));
    const float byte_14 = static_cast<float>(u8_at(game, source + 0x14u));
    const float byte_18 = static_cast<float>(u8_at(game, source + 0x18u));
    const float byte_16 = static_cast<float>(u8_at(game, source + 0x16u));
    const float byte_1a = static_cast<float>(u8_at(game, source + 0x1Au));
    const float byte_17 = static_cast<float>(u8_at(game, source + 0x17u));
    put_float(game, output + 0x6Cu, byte_1b * small);
    put_float(game, output + 0x50u, byte_14 * ninth);
    put_float(game, output + 0x54u, byte_18 * ninth);
    put_float(game, output + 0x58u, signed_low / 100.0f);
    put_float(game, output + 0x5Cu, signed_high / 100.0f);
    put_float(game, output + 0x60u, byte_16 * small);
    put_float(game, output + 0x64u, byte_1a * small);
    put_float(game, output + 0x68u, byte_17 * small);
}

// When the device kind of a car object (a0) is 6, sets the pair at +0x778 of its state to (1.0, 0).
GT_FUNCTION(0x089588BCu, func_089588BC, Void, (Game &game, u32 self)) {
    if (u8_at(game, word(game, self + 0xCu) + 0x52u) != 6u) return;
    const u32 state = word(game, self + 8u);
    put_float(game, state + 0x778u, 1.0f);
    put(game, state + 0x77Cu, 0u);
}

// a0 = owner, a1 = argument: when the owner has a handle at +0x1C, prepares a 0x40-byte scratch block and passes it to the handle's
// virtual +8 together with the argument.
GT_FUNCTION(0x08958DF8u, func_08958DF8, Void, (Game &game, u32 owner, u32 passed)) {
    Frame frame(game, 0x60u);
    const u32 first = func_08959180(game, owner, passed);
    const u32 unit = func_0894CFF8(game, owner, passed);
    const u32 handle = word(game, owner + 0x1Cu);
    if (handle == 0u) return;
    func_089593B8(game, first);
    func_08959B58(game, unit);
    const u32 found = func_08958D40(game, owner);
    func_0895A0D8(game, unit, frame.at(0u), found);
    const u32 target = word(game, owner + 0x1Cu);
    call_virtual(game, target, 8u, {target, passed, frame.at(0u)});
}

// f12 eased by the gain at 0x08CF3548 while it pushes state[+0x708] towards state[+0x6FC] (a0 = car object).
GT_FUNCTION(0x08959AC0u, func_08959AC0, Float, (Game &game, u32 a0, float f0)) {
    return eased_760(game, a0, 0x6FCu, 0x708u, 0x08CF3548u, f0);
}

// f12 eased by the gain at 0x08CF3544 while it pushes state[+0x70C] towards state[+0x700] (a0 = car object).
GT_FUNCTION(0x08959B0Cu, func_08959B0C, Float, (Game &game, u32 a0, float f0)) {
    return eased_760(game, a0, 0x700u, 0x70Cu, 0x08CF3544u, f0);
}

} // namespace gt::game
