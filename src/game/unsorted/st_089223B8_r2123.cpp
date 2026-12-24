// Structured rewrites of functions from 089223B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089223B8_r2123 {

using namespace gt::game::structured;

namespace {

static float virtual_float_r2123(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                                 std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

} // namespace

// One step of the camera shake (a0 = the shake state, a1 = the target turned by 0x08B4F3B0 / 0x08B4F2E4). The car at
// (state+8)+0x244 gives wheel roughness and speed; state+0xC is the mode: 1 adds slip kicks, 1 and 2 engine shake, 2 body sway.
void func_089223B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x110u);
    put(rt, frame.at(0xA8u), target);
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
    // The second argument of the wheel count call: the target at first, then the index of a skipped wheel. After a
    // wheel that touches, it is what the last callee left.
    u32 passed_on = target;
    bool passes_on = true;
    for (;;) {
        const u32 counted = car();
        const s32 count = signed_of(passes_on ? call_virtual(rt, ctx, counted, 0x8Cu, {counted, passed_on})
                                              : call_virtual(rt, ctx, counted, 0x8Cu, {counted}));
        if (!(signed_of(wheel) < count)) break;
        const u32 touching = car();
        if (call_virtual(rt, ctx, touching, 0x9Cu, {touching, wheel}) == 0u) {
            passed_on = wheel;
            passes_on = true;
            wheel += 1u;
            continue;
        }
        const u32 sloped = car();
        const float turned = virtual_float_r2123(rt, ctx, sloped, 0xA4u, {sloped, wheel}) / half_pi;
        give_float(ctx, turned);  // a slot that leaves f0 alone answers with what it holds here
        float slope = std::fabs(turned);
        if (1.0f < slope) slope = 2.0f - slope;
        slope = slope + roughness;
        const u32 bumped = car();
        const float bump = virtual_float_r2123(rt, ctx, bumped, 0xA8u, {bumped, wheel});
        const float weighted = std::fabs(bump_weight * bump);
        give_float(ctx, weighted);
        roughness = slope + weighted;
        passes_on = false;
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
    const float speed = virtual_float_r2123(rt, ctx, moving, 0x14u, {moving});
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
        if (1.0f < virtual_float_r2123(rt, ctx, limited, 0xB4u, {limited})) {
            const u32 again = car();
            const float limit = virtual_float_r2123(rt, ctx, again, 0xB4u, {again});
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
        const float engine = virtual_float_r2123(rt, ctx, revving, 0xB8u, {revving});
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
    give(ctx, 2u);  // the mode compared with, left in v0 for the calls at the end
    if (word(rt, state + 0xCu) == 2u) {
        const u32 body = car();
        const u32 rest = state + 0x1D0u;
        put(rt, frame.at(0xA0u), body);
        put(rt, frame.at(0xA4u), rest);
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
            put_float(rt, lean, g_force);
            const float lean_size = call_float(rt, ctx, 0x08B67418u, {}, {std::fabs(g_force) + 1.0f});
            put_float(rt, lean, lean_size);
            if (float_at(rt, force) < 0.0f) put_float(rt, lean, -lean_size);
            const float twist_size =
                call_float(rt, ctx, 0x08B67418u, {}, {std::fabs(float_at(rt, turn)) * 0.5f + 1.0f});
            put_float(rt, twist, twist_size);
            if (float_at(rt, turn) < 0.0f) put_float(rt, twist, -twist_size);
            const u32 lean_filter = state + 0x1E0u + axis * 0x2Cu;
            give_float(ctx, float_at(rt, lean));
            const float sway = virtual_float_r2123(rt, ctx, lean_filter, 0x14u, {lean_filter},
                                                   {float_at(rt, lean) * float_of(0x3E32B8C2u)});
            const u32 twist_filter = state + 0x264u + axis * 0x2Cu;
            give_float(ctx, float_at(rt, twist));
            const float roll = virtual_float_r2123(rt, ctx, twist_filter, 0x14u, {twist_filter},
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
        give(ctx, rest);
    }

    const float degree = float_of(0x3C8EFA35u);
    call(rt, ctx, 0x08B4F3B0u, {target}, {(pitch_sway + (pitch_engine + (pitch_slip + pitch_ground))) * degree});
    call(rt, ctx, 0x08B4F2E4u, {target}, {(yaw_sway + (yaw_engine + (yaw_slip + yaw_ground))) * degree});
}

// Fills the table entries of owner (a0) for keys 0x19 and 0x1A of source (a1) at index (a2) with option (a3), unless the key answers (-1,-1).
void func_0892C4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    GuestFrame frame(ctx, 0x190u);
    const Saved saved(rt, ctx, frame,
                      {{23u, 0x17Cu}, {19u, 0x16Cu}, {30u, 0x180u}, {17u, 0x164u}, {16u, 0x160u}, {31u, 0x184u},
                       {22u, 0x178u}, {21u, 0x174u}, {20u, 0x170u}, {18u, 0x168u}});
    put(rt, frame.at(0x150u), owner);
    const u32 first_buffer = frame.at(0xC8u);
    const u32 second_buffer = frame.at(0u);

    const u64 first = call_wide(rt, ctx, 0x0892F95Cu, {source, 0x19u, option});
    if (first != ~u64{0}) {
        const u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, static_cast<u32>(first), static_cast<u32>(first >> 32), frame.at(0x48u)});
        const u32 entries = word(rt, word(rt, frame.at(0x150u)) + 4u) + index * 0x240u;
        for (u32 offset = 0u; offset != 24u; offset += 4u) {
            put(rt, frame.at(0x30u) + offset, word(rt, frame.at(0x50u) + offset));
            put(rt, frame.at(0x18u) + offset, word(rt, frame.at(0x68u) + offset));
        }
        for (u32 offset = 0u; offset != 24u; offset += 8u) {
            const u32 context = call(rt, ctx, 0x089363FCu);
            call(rt, ctx, 0x08936584u,
                 {context, 0u, word(rt, frame.at(0x30u) + offset), word(rt, frame.at(0x30u) + offset + 4u), first_buffer});
            const u32 context2 = call(rt, ctx, 0x089363FCu);
            call(rt, ctx, 0x08936584u,
                 {context2, 0u, word(rt, frame.at(0x18u) + offset), word(rt, frame.at(0x18u) + offset + 4u),
                  second_buffer});
            call(rt, ctx, 0x0892C0C8u, {entries + offset * 0x18u, first_buffer, second_buffer});
        }
    }

    const u64 second = call_wide(rt, ctx, 0x0892F95Cu, {source, 0x1Au, option});
    if (second == ~u64{0}) {
        give(ctx, 0xFFFFFFFFu);  // the addiu $v0, -1 before the pair test
        return;
    }
    const u32 context = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u,
         {context, 0u, static_cast<u32>(second), static_cast<u32>(second >> 32), frame.at(0x88u)});
    const u32 entries = word(rt, word(rt, frame.at(0x150u)) + 8u) + index * 0x240u;
    for (u32 offset = 0u; offset != 24u; offset += 4u) {
        put(rt, frame.at(0x18u) + offset, word(rt, frame.at(0x90u) + offset));
        put(rt, frame.at(0x30u) + offset, word(rt, frame.at(0xA8u) + offset));
    }
    for (u32 offset = 0u; offset != 24u; offset += 8u) {
        const u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, word(rt, frame.at(0x18u) + offset), word(rt, frame.at(0x18u) + offset + 4u), first_buffer});
        const u32 context2 = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context2, 0u, word(rt, frame.at(0x30u) + offset), word(rt, frame.at(0x30u) + offset + 4u), second_buffer});
        call(rt, ctx, 0x0892C0C8u, {entries + offset * 0x18u, first_buffer, second_buffer});
    }
}

} // namespace st_089223B8_r2123
} // namespace gt::game

GT_DECOMP(0x089223B8u, gt::game::st_089223B8_r2123::func_089223B8, gt::ReturnKind::Word);
GT_DECOMP(0x0892C4B8u, gt::game::st_089223B8_r2123::func_0892C4B8, gt::ReturnKind::Word);
