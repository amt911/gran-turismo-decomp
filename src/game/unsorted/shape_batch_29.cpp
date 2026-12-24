// shape_batch_29: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_29 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// ll/sc loop: returns the value before the add.
u32 fetch_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

// A guest call with float arguments: v0, v1 and f0 are left as the callee did.
float call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
             std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
} // namespace

// Per-frame control of the object at a0 from the pad: moves its position (+0x1E4) and angles (+0x60..+0x68),
// speed factor (+0xA4) and distance (+0x80), then rebuilds its matrix at +0x10.
void func_0891B028(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xB0u);
    const u32 pad = call(rt, ctx, 0x089260ECu, {self});
    const auto axis = [&](u32 index) {
        call_indirect(rt, ctx, word(rt, word(rt, pad) + 0x30u), {pad, index});
        return ctx.fpr[0];
    };
    const auto button = [&](u32 index) { return call_indirect(rt, ctx, word(rt, word(rt, pad) + 0x1Cu), {pad, index}); };

    float stick_x = axis(0u);
    float stick_y = axis(4u);
    float side = -1.0f;
    if (button(1u) == 0u) side = 0.0f;
    float side_squared;
    if (button(2u) != 0u) {
        side_squared = 1.0f;
        side = 1.0f;
    } else {
        side_squared = psp_mul(side, side);
    }
    float vertical = -1.0f;
    if (button(3u) == 0u) vertical = 0.0f;
    float vertical_squared;
    if (button(4u) != 0u) {
        vertical_squared = 1.0f;
        vertical = 1.0f;
    } else {
        vertical_squared = psp_mul(vertical, vertical);
    }
    const u32 orbit = button(0x13u);
    const u32 modifier = button(0x12u);
    float x_curve;
    float y_curve;
    if (button(0x1Au) != 0u) {
        stick_y = 0.0f;
        stick_x = stick_y;
        x_curve = stick_y;
        y_curve = stick_y;
    } else {
        x_curve = psp_mul(stick_x, stick_x);
        y_curve = psp_mul(stick_y, stick_y);
    }
    if (vertical < 0.0f) vertical_squared = -vertical_squared;
    if (side < 0.0f) side_squared = -side_squared;
    if (stick_x < 0.0f) x_curve = -x_curve;
    if (stick_y < 0.0f) y_curve = -y_curve;
    float move_x = 0.0f;
    float move_y = 0.0f;
    if (modifier == 0u) {
        move_y = psp_mul(y_curve, 3.0f);
        move_x = psp_mul(x_curve, 3.0f);
    }
    const float side_speed = psp_mul(side_squared, 3.0f);
    const float vertical_speed = psp_mul(vertical_squared, 3.0f);
    const u32 reset = button(0x1Cu);
    const u32 angles = self + 0x60u;
    if (reset != 0u && orbit != 0u) {
        put_float(rt, self + 0x80u, std::bit_cast<float>(0x42180000u));
        put(rt, angles + 0x8u, 0u);
    }

    const u32 right = frame.at(0x10u);
    const u32 matrix = self + 0x10u;
    put(rt, frame.at(0x10u), 0u);
    put_float(rt, frame.at(0x14u), 1.0f);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    call(rt, ctx, 0x08B4A774u, {right, matrix, right});
    float length = call_f(rt, ctx, 0x08B4A744u, {right});
    call_f(rt, ctx, 0x08B4A6A0u, {right}, {1.0f / std::sqrt(length)});
    const u32 forward = frame.at(0x20u);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    put_float(rt, frame.at(0x28u), 1.0f);
    put(rt, frame.at(0x2Cu), 0u);
    call(rt, ctx, 0x08B4A774u, {forward, matrix, forward});
    length = call_f(rt, ctx, 0x08B4A744u, {forward});
    call_f(rt, ctx, 0x08B4A6A0u, {forward}, {1.0f / std::sqrt(length)});

    float delta_x;
    float delta_y;
    float delta_z;
    if (orbit != 0u) {
        const float yaw = float_at(rt, angles + 0x4u);
        const float negated = -vertical_speed;
        const float wave = call_f(rt, ctx, 0x08B662C4u, {}, {yaw});
        const float along_x = psp_mul(vertical_speed, wave);
        const float other = call_f(rt, ctx, 0x08B66524u, {}, {yaw});
        const float along_z = psp_mul(negated, other);
        const float shifted_x = along_x + 0.0f;
        call_f(rt, ctx, 0x08B4A6A0u, {right}, {-side_speed});
        const float zoom_step = move_y / 3.0f;
        const float distance = float_at(rt, self + 0x80u);
        const float right_x = float_at(rt, frame.at(0x10u));
        const float minimum = std::bit_cast<float>(0x358637BDu);
        const float base_z = along_z + 0.0f;
        delta_x = shifted_x + right_x;
        const float right_y = float_at(rt, frame.at(0x14u));
        const float right_z = float_at(rt, frame.at(0x18u));
        delta_y = right_y + 0.0f;
        float zoomed = distance + zoom_step;
        delta_z = base_z + right_z;
        if (zoomed < minimum) {
            zoomed = minimum;
        } else if (180.0f < zoomed) {
            zoomed = 180.0f;
        }
        put_float(rt, self + 0x80u, zoomed);
    } else {
        const float pitch = float_at(rt, self + 0x60u);
        const float back = -move_y;
        const float wave_pitch = call_f(rt, ctx, 0x08B662C4u, {}, {pitch});
        const float yaw = float_at(rt, angles + 0x4u);
        const float scaled = psp_mul(move_y, wave_pitch);
        const float other_yaw = call_f(rt, ctx, 0x08B66524u, {}, {yaw});
        const float forward_x = psp_mul(scaled, other_yaw);
        const float other_pitch = call_f(rt, ctx, 0x08B66524u, {}, {pitch});
        const float height = psp_mul(back, other_pitch);
        const float forward_x_base = forward_x + 0.0f;
        const float strafe_z = psp_mul(move_x, other_yaw);
        const float wave_yaw = call_f(rt, ctx, 0x08B662C4u, {}, {yaw});
        const float forward_z = psp_mul(scaled, wave_yaw);
        const float strafe_x = psp_mul(move_x, wave_yaw);
        delta_y = height + 0.0f;
        const float forward_z_base = forward_z + 0.0f;
        delta_x = forward_x_base + strafe_x;
        delta_z = forward_z_base - strafe_z;
    }

    const u32 position = self + 0x1E4u;
    put_float(rt, frame.at(0x0u), delta_x);
    put_float(rt, frame.at(0x4u), delta_y);
    put_float(rt, frame.at(0x8u), delta_z);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08B4A890u, {position, position, frame.at(0x0u)});

    float wrapped;
    if (orbit == 0u) {
        const float rate = std::bit_cast<float>(0xBC23D70Au);
        const float turn_pitch = psp_mul(side_speed, rate);
        const float turn_yaw = psp_mul(vertical_speed, rate);
        wrapped = float_at(rt, self + 0x64u);
        const float old_pitch = float_at(rt, self + 0x60u);
        wrapped = wrapped + turn_yaw;
        put_float(rt, self + 0x64u, wrapped);
        put_float(rt, self + 0x60u, old_pitch + turn_pitch);
    } else {
        const float roll = float_at(rt, self + 0x68u);
        const float turn_roll = psp_mul(move_x, std::bit_cast<float>(0xBC23D70Au));
        wrapped = float_at(rt, self + 0x64u);
        put_float(rt, self + 0x68u, roll + turn_roll);
    }
    const u32 yaw_address = self + 0x64u;
    if (std::bit_cast<float>(0x40490FDBu) < wrapped) {
        wrapped = wrapped - std::bit_cast<float>(0x40C90FDBu);
        put_float(rt, self + 0x64u, wrapped);
    } else if (wrapped < std::bit_cast<float>(0xC0490FDBu)) {
        put_float(rt, self + 0x64u, wrapped + std::bit_cast<float>(0x40C90FDBu));
    }
    float pitch_now = float_at(rt, angles);
    if (pitch_now < std::bit_cast<float>(0xC0490FDBu)) {
        pitch_now = std::bit_cast<float>(0xC0490FDBu);
        put_float(rt, angles, pitch_now);
    }
    if (std::bit_cast<float>(0x40490FDBu) < pitch_now) put_float(rt, angles, std::bit_cast<float>(0x40490FDBu));

    if (modifier != 0u) {
        float factor = float_at(rt, self + 0xA4u);
        const float push = -stick_y;
        if (factor == 0.0f) {
            factor = 1.0f;
            put_float(rt, self + 0xA4u, factor);
        }
        float sign = 1.0f;
        if (!(0.0f <= push)) sign = -1.0f;
        const float squared = psp_mul(push, push);
        const float scale = call_f(rt, ctx, 0x08B67720u, {},
                                   {std::bit_cast<float>(0x3F828F5Cu), psp_mul(sign, squared)});
        put_float(rt, self + 0xA4u, psp_mul(factor, scale));
    }

    call(rt, ctx, 0x08B4E648u, {matrix});
    const float position_z = float_at(rt, position + 0x8u);
    const float position_x = float_at(rt, position);
    const float position_y = float_at(rt, position + 0x4u);
    put_float(rt, frame.at(0x50u), position_x);
    put_float(rt, frame.at(0x54u), position_y);
    put_float(rt, frame.at(0x58u), position_z);
    put_float(rt, frame.at(0x5Cu), 1.0f);
    put_float(rt, frame.at(0x20u), 1.0f);
    put_float(rt, frame.at(0x34u), 1.0f);
    put_float(rt, frame.at(0x48u), 1.0f);
    put(rt, frame.at(0x30u), 0u);
    put(rt, frame.at(0x40u), 0u);
    put(rt, frame.at(0x24u), 0u);
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x38u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x3Cu), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    call(rt, ctx, 0x08B4E9D4u, {matrix, forward});
    call_f(rt, ctx, 0x08B4F3B0u, {matrix}, {float_at(rt, yaw_address)});
    call_f(rt, ctx, 0x08B4F2E4u, {matrix}, {float_at(rt, angles)});
    call_f(rt, ctx, 0x08B4F47Cu, {matrix}, {float_at(rt, angles + 0x8u)});
}

} // namespace shape_batch_29
} // namespace gt::game

#define SHAPE29(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_29::name, gt::ReturnKind::kind)

SHAPE29(0x0891B028u, func_0891B028, Word);
