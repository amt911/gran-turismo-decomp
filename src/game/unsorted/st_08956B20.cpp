// Structured rewrites of functions from 08956B20 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Per-step angle update of a car object (a0): wraps its angles and those of its four entries into [-pi, pi], carrying each turn into
// the record from 0x089551B0, then copies seven words of that record and runs 0x08956540 and 0x089503E0.
void func_08956B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 state = word(rt, self + 8u);
        const u32 table = word(rt, self + 0xCu);
        const u32 record = call(rt, ctx, 0x089551B0u, {self});
        const float factor = call_float(rt, ctx, 0x0895549Cu, {self});
        wrap_stored_760(rt, state + 0x704u, record + 0x3Cu);
        if (call(rt, ctx, 0x0894CCB8u) != 0u) {
            for (u32 i = 0u; i < 2u; ++i) wrap_stored_760(rt, state + 0x6FCu + i * 4u, record + 0x34u + i * 4u);
        }
        u32 rounds_left = 2u;
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 entry = call(rt, ctx, 0x08955300u, {self, i});
            const float weight = float_at(rt, table + 0x320u + (i >> 1) * 4u);
            float angle = psp_mul(factor, psp_mul(float_at(rt, entry + 0x34u), weight));
            if (u8_at(rt, state + 0xFu) != 0u) angle = 0.0f;
            angle = angle + float_at(rt, entry + 0x20u);
            for (rounds_left = 2u; rounds_left != 0u; --rounds_left) {
                const float shift = wrap_shift_760(angle);
                if (shift == 0.0f) break;
                angle = angle + shift;
                const u32 accumulator = record + 0x88u + i * 4u;
                put_float(rt, accumulator, float_at(rt, accumulator) + shift);
            }
            put_float(rt, entry + 0x20u, angle);
        }
        u32 values[7];
        for (u32 i = 0u; i < 7u; ++i) values[i] = word(rt, record + i * 4u);
        put(rt, record + 0x1Cu, values[0]);
        put(rt, record + 0x108u, values[6]);
        for (u32 i = 1u; i < 6u; ++i) put(rt, record + 0x1Cu + i * 4u, values[i]);
        give(ctx, rounds_left);
        call(rt, ctx, 0x08956540u, {self});
    }
    tail_call(ctx, 0x089503E0u, {self});
}

// The float at +0x318 + 4 * (index / 2) of the table at object + 0xC; a0 = object, a1 = index.
void func_08956E6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0xCu);
    const s32 pair = signed_of(argument(ctx, 1)) >> 1;
    give_float(ctx, float_at(rt, table + static_cast<u32>(pair) * 4u + 0x318u));
}

// The float at +0x328 + 4 * (index / 2) of the table at object + 0xC; a0 = object, a1 = index.
void func_08956E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0xCu);
    const s32 pair = signed_of(argument(ctx, 1)) >> 1;
    give_float(ctx, float_at(rt, table + static_cast<u32>(pair) * 4u + 0x328u));
}

// Computes the float at state + 0x684 and the pair at state + 0x688 of a car object (a0) from its state (+8) and tables (+0xC),
// then runs 0x089582AC with the common factor of the pair.
void func_089572C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    float scale;
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 state = word(rt, object + 8u);
        const u32 base = word(rt, object);
        const u32 table = word(rt, object + 0xCu);
        const u32 params = base + 0x37Cu;
        call(rt, ctx, 0x0895549Cu, {object});
        const float x_part = psp_mul(float_at(rt, state + 0x6CCu), float_at(rt, state + 0x34u));
        const float y_part = psp_mul(float_at(rt, state + 0x6D0u), float_at(rt, state + 0x38u));
        const float z_factor = float_at(rt, state + 0x6D4u);
        const float z_value = float_at(rt, state + 0x3Cu);
        const float speed = float_at(rt, state + 0x6C4u);
        const float ratio = float_at(rt, state + 0x67Cu);
        const float dot = x_part + y_part + psp_mul(z_factor, z_value);
        put_float(rt, state + 0x680u, ratio);
        const float speed_squared = psp_mul(speed, speed);
        const float rest = 1.0f - ratio;
        float slip = call_float(rt, ctx, 0x08B4A430u, {}, {dot, speed});
        const float low_gain = float_at(rt, params + 4u);
        const float table_gain = float_at(rt, table + 0x1400u);
        const u32 kind = u8_at(rt, table + 0x52u);
        const float gain = low_gain + psp_mul(1.0f - low_gain, rest);
        float force = psp_mul(psp_mul(speed_squared, gain), table_gain);
        if (kind == 8u) force = psp_mul(force, call_float(rt, ctx, 0x08954AB8u, {object}));
        if (0.0f <= float_at(rt, state + 0x6C4u)) force = -force;
        put_float(rt, state + 0x684u, force);
        const bool negative = slip < 0.0f;
        const float base_grip = float_at(rt, params + 8u);
        float grip = base_grip + psp_mul(rest, 1.0f - base_grip);
        if (negative) slip = -slip;
        const float limit = float_of(0x3E32B8C2u);
        if (limit < slip) {
            grip = 0.0f;
        } else {
            const float width = float_of(0x3DB2B8C2u);
            if (width < slip) grip = psp_mul(grip, (limit - slip) / width);
        }
        scale = psp_mul(grip, speed_squared);
        for (u32 i = 0u; i < 2u; ++i) {
            put_float(rt, state + 0x688u + i * 4u, psp_mul(scale, float_at(rt, table + 0x1404u + i * 4u)));
        }
    }
    call(rt, ctx, 0x089582ACu, {object}, {scale});
}

// A control value (f0) of a car object (a0) for input number a1, according to the device kind in its table.
void func_08957930(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const u32 table = word(rt, self + 0xCu);
    if (u8_at(rt, table + 0x52u) == 8u) {
        give(ctx, 1u);
        if (input == 0u) {
            tail_call(ctx, 0x08954E80u, {self, input});
            return;
        }
        give_float(ctx, -1.0f);
        if (input == 1u) tail_call(ctx, 0x08954E5Cu, {self, input});
        return;
    }
    const u32 type = u8_at(rt, table + 0x140Fu);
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
        const u32 state = word(rt, self + 8u);
        if (type != 4u) {
            result = float_at(rt, state + input * 4u + 0x610u);
        } else if (input == 1u) {
            const float pedal = float_at(rt, state + 0x614u);
            result = 0.0f < pedal ? pedal : 0.0f;
        } else if (input == 2u) {
            const float pedal = float_at(rt, state + 0x614u);
            float total = float_at(rt, state + 0x610u);
            if (pedal < 0.0f) total = total - pedal;
            result = 1.0f < total ? 1.0f : total;
        } else if (input == 3u) {
            const float pedal = float_at(rt, state + 0x614u);
            float total = float_at(rt, state + 0x610u);
            if (0.0f < pedal) total = total + pedal;
            result = 1.0f < total ? 1.0f : total;
        } else if (input == 0u) {
            const float pedal = float_at(rt, state + 0x614u);
            result = pedal < 0.0f ? -pedal : 0.0f;
        } else {
            result = 0.0f;
        }
    }
    give_float(ctx, result);
}

// Where f12 falls between the two limits at +0x1410 and +0x1414 of the table at object (a0) + 0xC, as 0..1.
void func_08957AD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0xCu);
    const float value = float_argument(ctx, 0);
    const float low = float_at(rt, table + 0x1410u);
    const float high = float_at(rt, table + 0x1414u);
    if (value <= low) {
        give_float(ctx, 0.0f);
    } else if (high <= value) {
        give_float(ctx, 1.0f);
    } else {
        give_float(ctx, (value - low) / (high - low));
    }
}

// For device types 1, 2, 5, 6 and 8: adds f12 * table[+0x141C] * state[+0x610] to state[+0x68C] (a0 = car object).
void func_089582AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    const u32 table = word(rt, self + 0xCu);
    const u32 state = word(rt, self + 8u);
    const u32 type = u8_at(rt, table + 0x140Fu);
    const u32 matched = (1u << (type & 31u)) & 0x166u;
    give(ctx, matched);
    if (type >= 9u || matched == 0u) return;
    const float change = psp_mul(psp_mul(float_at(rt, table + 0x141Cu), amount), float_at(rt, state + 0x610u));
    put_float(rt, state + 0x68Cu, float_at(rt, state + 0x68Cu) + change);
}

// Converts the bytes of the settings block at 0x08CDE1D8 into the floats at 0x08CF34D0 and builds a curve from its points with
// 0x08946734. No arguments; returns the float block.
void func_0895871C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 source = 0x08CDE1D8u, output = 0x08CF34D0u;
    const float ninth = float_of(0x3E8E38E4u), small = float_of(0x3AE4C388u);
    const float first = static_cast<float>(u8_at(rt, source));
    const u32 count = u8_at(rt, source + 3u);
    const float divisor = static_cast<float>(u8_at(rt, source + 1u));
    put_float(rt, output, first * float_of(0x3DCCCCCDu));
    for (u32 i = 0u; i < count; ++i) {
        const float position = static_cast<float>(u8_at(rt, source + 0xCu + i));
        const float value = static_cast<float>(u8_at(rt, source + 4u + i));
        const float fraction = position / divisor;
        put_float(rt, output + 4u + i * 4u, value * ninth);
        put_float(rt, output + 0x24u + i * 4u, fraction);
    }
    call(rt, ctx, 0x08946734u, {0x08CF3514u, count, output + 4u, output + 0x24u, 0u, 0u});
    const float signed_low = static_cast<float>(s8_at(rt, source + 0x15u));
    const float signed_high = static_cast<float>(s8_at(rt, source + 0x19u));
    const float byte_1b = static_cast<float>(u8_at(rt, source + 0x1Bu));
    const float byte_14 = static_cast<float>(u8_at(rt, source + 0x14u));
    const float byte_18 = static_cast<float>(u8_at(rt, source + 0x18u));
    const float byte_16 = static_cast<float>(u8_at(rt, source + 0x16u));
    const float byte_1a = static_cast<float>(u8_at(rt, source + 0x1Au));
    const float byte_17 = static_cast<float>(u8_at(rt, source + 0x17u));
    put_float(rt, output + 0x6Cu, byte_1b * small);
    put_float(rt, output + 0x50u, byte_14 * ninth);
    put_float(rt, output + 0x54u, byte_18 * ninth);
    put_float(rt, output + 0x58u, signed_low / 100.0f);
    put_float(rt, output + 0x5Cu, signed_high / 100.0f);
    put_float(rt, output + 0x60u, byte_16 * small);
    put_float(rt, output + 0x64u, byte_1a * small);
    put_float(rt, output + 0x68u, byte_17 * small);
    give(ctx, output);
}

// When the device kind of a car object (a0) is 6, sets the pair at +0x778 of its state to (1.0, 0).
void func_089588BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (u8_at(rt, word(rt, self + 0xCu) + 0x52u) != 6u) return;
    const u32 state = word(rt, self + 8u);
    put_float(rt, state + 0x778u, 1.0f);
    put(rt, state + 0x77Cu, 0u);
}

// a0 = owner, a1 = argument: when the owner has a handle at +0x1C, prepares a 0x40-byte scratch block and passes it to the handle's
// virtual +8 together with the argument.
void func_08958DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 passed = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 first = call(rt, ctx, 0x08959180u, {owner, passed});
    const u32 unit = call(rt, ctx, 0x0894CFF8u, {owner, passed});
    const u32 handle = word(rt, owner + 0x1Cu);
    give(ctx, handle);
    if (handle == 0u) return;
    call(rt, ctx, 0x089593B8u, {first});
    call(rt, ctx, 0x08959B58u, {unit});
    const u32 found = call(rt, ctx, 0x08958D40u, {owner});
    call(rt, ctx, 0x0895A0D8u, {unit, frame.at(0u), found});
    const u32 target = word(rt, owner + 0x1Cu);
    call_virtual(rt, ctx, target, 8u, {target, passed, frame.at(0u)});
}

// f12 eased by the gain at 0x08CF3548 while it pushes state[+0x708] towards state[+0x6FC] (a0 = car object).
void func_08959AC0(Runtime &rt, AllegrexContext &ctx) {
    give_float(ctx, eased_760(rt, argument(ctx, 0), 0x6FCu, 0x708u, 0x08CF3548u, float_argument(ctx, 0)));
}

// f12 eased by the gain at 0x08CF3544 while it pushes state[+0x70C] towards state[+0x700] (a0 = car object).
void func_08959B0C(Runtime &rt, AllegrexContext &ctx) {
    give_float(ctx, eased_760(rt, argument(ctx, 0), 0x700u, 0x70Cu, 0x08CF3544u, float_argument(ctx, 0)));
}

} // namespace st_08956B20
} // namespace gt::game

GT_DECOMP(0x08956B20u, gt::game::st_08956B20::func_08956B20, gt::ReturnKind::Word);
GT_DECOMP(0x08956E6Cu, gt::game::st_08956B20::func_08956E6C, gt::ReturnKind::Float);
GT_DECOMP(0x08956E84u, gt::game::st_08956B20::func_08956E84, gt::ReturnKind::Float);
GT_DECOMP(0x089572C4u, gt::game::st_08956B20::func_089572C4, gt::ReturnKind::Word);
GT_DECOMP(0x08957930u, gt::game::st_08956B20::func_08957930, gt::ReturnKind::Float);
GT_DECOMP(0x08957AD4u, gt::game::st_08956B20::func_08957AD4, gt::ReturnKind::Float);
GT_DECOMP(0x089582ACu, gt::game::st_08956B20::func_089582AC, gt::ReturnKind::Word);
GT_DECOMP(0x0895871Cu, gt::game::st_08956B20::func_0895871C, gt::ReturnKind::Word);
GT_DECOMP(0x089588BCu, gt::game::st_08956B20::func_089588BC, gt::ReturnKind::Void);
GT_DECOMP(0x08958DF8u, gt::game::st_08956B20::func_08958DF8, gt::ReturnKind::Word);
GT_DECOMP(0x08959AC0u, gt::game::st_08956B20::func_08959AC0, gt::ReturnKind::Float);
GT_DECOMP(0x08959B0Cu, gt::game::st_08956B20::func_08959B0C, gt::ReturnKind::Float);
