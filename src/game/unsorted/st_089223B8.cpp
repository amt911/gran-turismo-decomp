// Structured rewrites of functions from 089223B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089223B8 {

using namespace gt::game::structured;

namespace {

// A virtual call whose answer is the float in f0.
static float virtual_float_r223(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                                std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

// The record lookup writes past its buffer in a 0x20-byte frame, over the slots holding the saved registers s0-s2: the
// original then gives its caller whatever those slots hold.
static void reload_saved_slots_r223(Runtime &rt, AllegrexContext &ctx, u32 slots) {
    for (u32 i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = word(rt, slots + 4u * i);
}

// s0, which the callees inherit and may hand back changed.
static void set_s0_r223(AllegrexContext &ctx, u32 value) { ctx.gpr[16] = value; }
static u32 get_s0_r223(const AllegrexContext &ctx) { return ctx.gpr[16]; }

// The float argument of a tail call.
static void set_f12_r223(AllegrexContext &ctx, float value) { ctx.fpr[12] = value; }

} // namespace

// One step of the camera shake (a0 = the shake state, a1 = the target turned by 0x08B4F3B0 / 0x08B4F2E4). The car at
// (state+8)+0x244 gives wheel roughness and speed; state+0xC is the mode: 1 adds slip kicks, 1 and 2 engine shake, 2 body sway.
void func_089223B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x110u);
    const auto car = [&] { return word(rt, word(rt, state + 8u) + 0x244u); };
    const auto random = [&] {
        const u32 generator = call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
        return call_float(rt, ctx, 0x08B1EFF8u, {generator});
    };
    const float half_pi = float_of(0x3FC90FDBu);

    // 0.7 with mode 1, 0.3 otherwise.
    const float bump_weight = word(rt, state + 0xCu) == 1u ? 0.7f : 0.3f;
    float roughness = 0.0f;
    u32 wheel = 0u;
    for (;;) {
        const u32 counted = car();
        const s32 count = signed_of(call_virtual(rt, ctx, counted, 0x8Cu, {counted, wheel}));
        if (!(signed_of(wheel) < count)) break;
        const u32 touching = car();
        if (call_virtual(rt, ctx, touching, 0x9Cu, {touching, wheel}) == 0u) {
            wheel += 1u;
            continue;
        }
        const u32 sloped = car();
        const float turned = virtual_float_r223(rt, ctx, sloped, 0xA4u, {sloped, wheel}) / half_pi;
        give_float(ctx, turned);  // a slot that leaves f0 alone answers with what it holds here
        float slope = std::fabs(turned);
        if (1.0f < slope) slope = 2.0f - slope;
        slope = slope + roughness;
        const u32 bumped = car();
        const float bump = virtual_float_r223(rt, ctx, bumped, 0xA8u, {bumped, wheel});
        const float weighted = std::fabs(bump_weight * bump);
        give_float(ctx, weighted);
        roughness = slope + weighted;
        wheel += 1u;
    }

    float kick_x = 0.0f;
    float kick_y = 0.0f;
    if (random() < 0.5f) {
        const float first = random();
        kick_x = (roughness * (first - 0.5f)) * 250.0f;
        const float second = random();
        kick_y = (roughness * (second - 0.5f)) * 250.0f;
    }
    const float ground_x = call_float(rt, ctx, 0x08926A14u, {state + 0x10u}, {kick_x});
    const float ground_y = call_float(rt, ctx, 0x08926A14u, {state + 0x3Cu}, {kick_y});

    const u32 moving = car();
    const float speed = virtual_float_r223(rt, ctx, moving, 0x14u, {moving});
    float speed_scale = 1.0f / 12.0f;
    if (!(speed < 10.0f)) speed_scale = 120.0f < speed ? 1.0f : speed / 120.0f;
    const float yaw_ground = (ground_y * 8.0f) * speed_scale;
    const float pitch_ground = (ground_x + ground_x) * speed_scale;
    give_float(ctx, ground_y * 8.0f);

    float pitch_slip = 0.0f;
    float yaw_slip = 0.0f;
    if (word(rt, state + 0xCu) == 1u) {
        const u32 pair = car();
        call_virtual(rt, ctx, pair, 0xACu, {pair, frame.at(0u), frame.at(4u)});
        float ratio = 0.0f;
        const float divisor = float_at(rt, frame.at(4u));
        if (!(divisor == 0.0f)) {
            const float dividend = float_at(rt, frame.at(0u));
            give_float(ctx, dividend);
            ratio = dividend / divisor;
        }
        const u32 sliding = car();
        call_virtual(rt, ctx, sliding, 0xB0u,
                     {sliding, frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u), frame.at(0x18u)});
        float slip = 0.0f;
        const float along = float_at(rt, frame.at(0xCu));
        const float across = float_at(rt, frame.at(0x18u));
        const u32 limited = car();
        const float product = along * across;
        give_float(ctx, across);
        if (1.0f < virtual_float_r223(rt, ctx, limited, 0xB4u, {limited})) {
            const u32 again = car();
            const float limit = virtual_float_r223(rt, ctx, again, 0xB4u, {again});
            slip = ratio * std::fabs(product / limit);
        }
        const float first = random();
        const float second = random();
        const float slip_x = slip * (first - 0.5f);
        const float slip_y = slip * (second - 0.5f);
        pitch_slip = call_float(rt, ctx, 0x08926A14u, {state + 0xC0u}, {slip_x * 250.0f}) * float_of(0x3CF5C28Fu);
        yaw_slip = call_float(rt, ctx, 0x08926A14u, {state + 0xECu}, {slip_y * 250.0f}) * float_of(0x3DCCCCCDu);
    }

    float pitch_engine = 0.0f;
    float yaw_engine = 0.0f;
    if (word(rt, state + 0xCu) != 0u) {
        float pitch_weight = 0.9f;
        float yaw_weight = 0.9f;
        const u32 revving = car();
        const float engine = virtual_float_r223(rt, ctx, revving, 0xB8u, {revving});
        if (word(rt, state + 0xCu) != 2u) {
            pitch_weight = 0.1f;
            yaw_weight = 0.1f;
        }
        const float first = random();
        const float second = random();
        const float shake_x = engine * (first - 0.5f);
        const float shake_y = engine * (second - 0.5f);
        pitch_engine = call_float(rt, ctx, 0x08926EA0u, {state + 0x118u}, {pitch_weight * shake_x, 1.0f});
        yaw_engine = call_float(rt, ctx, 0x08926EA0u, {state + 0x174u}, {yaw_weight * shake_y, 1.0f});
    }

    float pitch_sway = 0.0f;
    float yaw_sway = 0.0f;
    if (word(rt, state + 0xCu) == 2u) {
        const u32 body = car();
        const u32 rest = state + 0x1D0u;
        const u32 forces = frame.at(0x58u);
        const u32 relative = frame.at(0x38u);
        const u32 stepped = frame.at(0x48u);
        const u32 turns = frame.at(0x78u);
        call_virtual(rt, ctx, body, 0x24u, {forces, body});
        for (u32 offset = 0u; offset < 16u; offset += 4u) put(rt, relative + offset, word(rt, forces + offset));
        call(rt, ctx, 0x08B4A8D4u, {relative, relative, rest});
        for (u32 offset = 0u; offset < 16u; offset += 4u) put(rt, stepped + offset, word(rt, relative + offset));
        call(rt, ctx, 0x08B4A6D4u, {stepped}, {float_at(rt, 0x08CDDD68u)});
        for (u32 offset = 0u; offset < 16u; offset += 4u) put(rt, turns + offset, word(rt, stepped + offset));
        for (u32 axis = 0u; axis < 3u; ++axis) {
            const u32 force = forces + axis * 4u;
            const u32 turn = turns + axis * 4u;
            const u32 lean = frame.at(0x68u) + axis * 4u;
            const u32 twist = frame.at(0x88u) + axis * 4u;
            const float g_force = float_at(rt, force) / float_of(0x411CF5C3u);
            const float lean_size = call_float(rt, ctx, 0x08B67418u, {}, {std::fabs(g_force) + 1.0f});
            put_float(rt, lean, lean_size);
            if (float_at(rt, force) < 0.0f) put_float(rt, lean, -lean_size);
            const float twist_size =
                call_float(rt, ctx, 0x08B67418u, {}, {std::fabs(float_at(rt, turn)) * 0.5f + 1.0f});
            put_float(rt, twist, twist_size);
            if (float_at(rt, turn) < 0.0f) put_float(rt, twist, -twist_size);
            const u32 lean_filter = state + 0x1E0u + axis * 0x2Cu;
            give_float(ctx, float_at(rt, lean));
            const float sway = virtual_float_r223(rt, ctx, lean_filter, 0x14u, {lean_filter},
                                                 {float_at(rt, lean) * float_of(0x3E32B8C2u)});
            const u32 twist_filter = state + 0x264u + axis * 0x2Cu;
            give_float(ctx, float_at(rt, twist));
            const float roll = virtual_float_r223(rt, ctx, twist_filter, 0x14u, {twist_filter},
                                                 {float_at(rt, twist) * float_of(0x3CD67750u)});
            put_float(rt, frame.at(0x1Cu) + axis * 4u, sway + roll);
        }
        pitch_sway = float_at(rt, frame.at(0x1Cu));
        yaw_sway = float_at(rt, frame.at(0x20u));
        const u32 orientation = frame.at(0x28u);
        call_virtual(rt, ctx, body, 0x24u, {orientation, body});
        const u32 first = word(rt, orientation);
        const u32 second = word(rt, orientation + 4u);
        const u32 third = word(rt, orientation + 8u);
        const u32 fourth = word(rt, orientation + 0xCu);
        put_float(rt, rest, float_of(first));
        put_float(rt, rest + 0xCu, float_of(fourth));
        put_float(rt, rest + 4u, float_of(second));
        put_float(rt, rest + 8u, float_of(third));
    }

    const float degree = float_of(0x3C8EFA35u);
    call(rt, ctx, 0x08B4F3B0u, {target}, {(pitch_sway + (pitch_engine + (pitch_slip + pitch_ground))) * degree});
    call(rt, ctx, 0x08B4F2E4u, {target}, {(yaw_sway + (yaw_engine + (yaw_slip + yaw_ground))) * degree});
}

// (a0 = this, a1 = value): 0x08927120(this) answers an object whose slot 0x24 is called on it; the result goes with value to
// 0x08B4E734. When the byte at this + 0x2107 is set, 0x08B4F47C(value, f12 = pi / 2) is a tail call; otherwise returns the byte.
void func_08927A0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 flag = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        const u32 object = call(rt, ctx, 0x08927120u, {self});
        const u32 result = call_virtual(rt, ctx, object, 0x24u, {object});
        call(rt, ctx, 0x08B4E734u, {value, result});
        flag = u8_at(rt, self + 0x2107u);
        give(ctx, flag);
    }
    if (flag != 0u) {
        set_f12_r223(ctx, float_of(0x3FC90FDBu));
        tail_call(ctx, 0x08B4F47Cu, {value});
    }
}

// Looks up the record of the 64-bit id at self+0xE0/+0xE4, passes its bytes +7 and +8 to 0x089324EC and stores the answer
// at self+0x14E. Answers 1 when the lookup of the id succeeds, else 0.
void func_08934090(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 key_low = word(rt, self + 0xE0u);
    const u32 key_high = word(rt, self + 0xE4u);
    const u32 holder = call(rt, ctx, 0x089363FCu, {self});
    u32 answer = 0u;
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, key_low, key_high}) != 0u) {
        const u32 again = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u, {again, 0u, key_low, key_high, frame.at(0u)});
        const u32 first = u8_at(rt, frame.at(7u));
        const u32 second = u8_at(rt, frame.at(8u));
        put8(rt, self + 0x14Eu, call(rt, ctx, 0x089324ECu, {self, 1u, first, second}));
        answer = 1u;
    }
    reload_saved_slots_r223(rt, ctx, frame.at(0x10u));
    give(ctx, answer);
}

// Looks up the record of the 64-bit id at self+0x68/+0x6C and copies its byte +0x25 to self+0x155. Answers 1 when the
// lookup of the id succeeds, else 0.
void func_08934120(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {31u, 0x3Cu}});
    const u32 key_low = word(rt, self + 0x68u);
    const u32 key_high = word(rt, self + 0x6Cu);
    const u32 holder = call(rt, ctx, 0x089363FCu, {self});
    u32 answer = 0u;
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, key_low, key_high}) != 0u) {
        const u32 again = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u, {again, 0u, key_low, key_high, frame.at(0u)});
        put8(rt, self + 0x155u, u8_at(rt, frame.at(0x25u)));
        answer = 1u;
    }
    reload_saved_slots_r223(rt, ctx, frame.at(0x30u));
    give(ctx, answer);
}

// Runs the twelve setup checks on the object (a0) in order, stopping at the first that answers 0; answers 1 when all pass.
void func_08934238(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    static constexpr u32 checks[] = {0x089338C4u, 0x089339D4u, 0x08933A64u, 0x08933B0Cu, 0x08933BB4u, 0x08933C5Cu,
                                     0x08933EB0u, 0x08933FB8u, 0x08934090u, 0x089324DCu, 0x08934120u, 0x089341A0u};
    set_s0_r223(ctx, object);
    u32 answer = 1u;
    for (const u32 check : checks) {
        const u32 passed = call(rt, ctx, check, {get_s0_r223(ctx)});
        // These three have a 0x20-byte frame: the registers they hand back are what its slots, just below ours, hold.
        if (check == 0x08933A64u || check == 0x08934090u || check == 0x089341A0u) {
            reload_saved_slots_r223(rt, ctx, frame.at(0u) - 0x10u);
        }
        if (passed == 0u) {
            answer = 0u;
            break;
        }
    }
    set_s0_r223(ctx, word(rt, frame.at(0u)));
    give_pair(ctx, answer, answer);
}

} // namespace st_089223B8
} // namespace gt::game

GT_DECOMP(0x089223B8u, gt::game::st_089223B8::func_089223B8, gt::ReturnKind::Word);
GT_DECOMP(0x08927A0Cu, gt::game::st_089223B8::func_08927A0C, gt::ReturnKind::Word);
GT_DECOMP(0x08934090u, gt::game::st_089223B8::func_08934090, gt::ReturnKind::Word);
GT_DECOMP(0x08934120u, gt::game::st_089223B8::func_08934120, gt::ReturnKind::Word);
GT_DECOMP(0x08934238u, gt::game::st_089223B8::func_08934238, gt::ReturnKind::Word);
