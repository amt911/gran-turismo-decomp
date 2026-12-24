// Structured rewrites of functions from 088AE41C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AE41C_r153 {

using namespace gt::game::structured;

// Contact step between the body a0 and the body a1: the impulse from a0's entry number +0x3D0 in a1 moves both velocities (+0x3C) and
// angular velocities (+0x48); with a part at +0x3FC and a strong enough impulse it also records an event at +0x400..+0x43F.
void func_088AE41C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0xD0u);
    Saved saved(rt, ctx, frame, {{16u, 0x90u}, {17u, 0x94u}, {18u, 0x98u}, {19u, 0x9Cu}, {20u, 0xA0u},
                                     {21u, 0xA4u}, {22u, 0xA8u}, {23u, 0xACu}, {30u, 0xB0u}, {31u, 0xB4u}});
    put_float(rt, frame.at(0xC0u), float_argument(ctx, 8));  // the saved f20 and f21
    put_float(rt, frame.at(0xC4u), float_argument(ctx, 9));
    const u32 entry_at = frame.at(0x84u), point_at = frame.at(0x80u);
    const u32 sine_at = frame.at(0x0u), cosine_at = frame.at(0x4u);
    const u32 other_sine_at = frame.at(0x8u), other_cosine_at = frame.at(0xCu);
    const u32 other_change = frame.at(0x10u);
    const u32 change = frame.at(0x18u);
    const u32 impulse = frame.at(0x20u);
    const u32 arm = frame.at(0x28u);
    const u32 other_arm = frame.at(0x30u);
    const u32 position = frame.at(0x38u);
    const u32 rotation = frame.at(0x44u);
    const u32 other_rotation = frame.at(0x54u);
    const u32 matrix = frame.at(0x64u);

    put(rt, entry_at, other + word(rt, object + 0x3D0u) * 0x44u + 0x60u);
    call(rt, ctx, 0x08B67C24u, {sine_at, cosine_at}, {float_at(rt, object + 0x14u)});
    call(rt, ctx, 0x08B67C24u, {other_sine_at, other_cosine_at}, {float_at(rt, other + 0x14u)});
    const float other_sine = float_at(rt, other_sine_at);
    const float sine = float_at(rt, sine_at);
    const float cosine = float_at(rt, cosine_at);
    const float other_cosine = float_at(rt, other_cosine_at);
    const u32 contact = word(rt, entry_at) + 4u;
    const u32 point = object + 0x3F0u;
    put(rt, point_at, point);
    put_float(rt, rotation + 0xCu, cosine);
    put_float(rt, other_rotation + 0x8u, -other_sine);
    put_float(rt, rotation, cosine);
    put_float(rt, other_rotation + 0x4u, other_sine);
    put_float(rt, other_rotation + 0xCu, other_cosine);
    put_float(rt, other_rotation, other_cosine);
    put_float(rt, rotation + 0x4u, sine);
    put_float(rt, rotation + 0x8u, -sine);
    call(rt, ctx, 0x088ACFD8u, {object, impulse, rotation, other_rotation, other});
    call(rt, ctx, 0x088ACBA0u, {object, rotation, other_rotation, other});
    call(rt, ctx, 0x08B4D0C8u, {rotation});
    call(rt, ctx, 0x08B4D0C8u, {other_rotation});

    const u32 flags = word(rt, contact + 0x20u);
    put(rt, contact + 0x3Cu, object);
    put(rt, contact + 0x20u, flags | 0x2u);
    put(rt, contact + 0x40u, word(rt, object + 0x3CCu));
    const float mass = float_at(rt, object + 0x42Cu);
    const float impulse_y = float_at(rt, impulse + 0x4u);
    const float impulse_x = float_at(rt, impulse);
    put_float(rt, change + 0x4u, impulse_y);
    put_float(rt, change, impulse_x);
    call(rt, ctx, 0x08B4A560u, {change}, {1.0f / mass});
    call(rt, ctx, 0x08B4AC0Cu, {object + 0x3Cu, object + 0x3Cu, change});
    call(rt, ctx, 0x08B4AD90u, {arm, rotation, impulse});
    float spin = float_at(rt, object + 0x48u);
    const float torque = call_float(rt, ctx, 0x08B4ABECu, {word(rt, point_at), arm});
    const float inertia = float_at(rt, object + 0x430u);
    const float other_mass = float_at(rt, other + 0x42Cu);
    const float again_x = float_at(rt, impulse);
    const float again_y = float_at(rt, impulse + 0x4u);
    put_float(rt, other_change, again_x);
    put_float(rt, other_change + 0x4u, again_y);
    spin += psp_mul(torque, 1.0f / inertia);
    put_float(rt, object + 0x48u, spin);
    call(rt, ctx, 0x08B4A560u, {other_change}, {1.0f / other_mass});
    call(rt, ctx, 0x08B4AC30u, {other + 0x3Cu, other + 0x3Cu, other_change});
    call(rt, ctx, 0x08B4AD90u, {other_arm, other_rotation, impulse});
    float other_spin = float_at(rt, other + 0x48u);
    const float other_torque = call_float(rt, ctx, 0x08B4ABECu, {contact, other_arm});
    const float other_inertia = float_at(rt, other + 0x430u);
    const u32 part = word(rt, object + 0x3FCu);
    give(ctx, part);  // the callees below may hand v0 back untouched
    other_spin += psp_mul(other_torque, -1.0f / other_inertia);
    put_float(rt, other + 0x48u, other_spin);

    if (part != 0u) {
        const float strength = call_float(rt, ctx, 0x08B4ABCCu, {impulse, impulse});
        put_float(rt, object + 0x418u, strength);
        if (float_of(0x4BE4E1C0u) < strength) {
            const float point_x = float_at(rt, object + 0x3F0u);
            const u32 first_part = word(rt, object + 0x3FCu);
            const float point_y = float_at(rt, word(rt, point_at) + 0x4u);
            put_float(rt, position, point_x);
            put_float(rt, position + 0x4u, 0.0f);
            put_float(rt, position + 0x8u, -point_y);
            const float angle_x = call_float(rt, ctx, 0x08956200u, {first_part}, {0.0f});
            const float angle_y = call_float(rt, ctx, 0x089562D0u, {word(rt, object + 0x3FCu)}, {0.0f});
            const float angle_z = call_float(rt, ctx, 0x08956268u, {word(rt, object + 0x3FCu)}, {0.0f});
            call(rt, ctx, 0x08B4CBDCu, {matrix}, {angle_x, angle_y, -angle_z});
            call(rt, ctx, 0x08B4BAA8u, {matrix, position});

            const float origin_x = float_at(rt, object + 0x1Cu);
            const float local_x = float_at(rt, position);
            const float origin_z = float_at(rt, object + 0x24u);
            float world_y = float_at(rt, position + 0x4u);
            const float world_x = local_x + origin_x;
            const u32 height_part = word(rt, object + 0x3FCu);
            world_y += origin_z;
            put_float(rt, object + 0x400u, world_x);
            const float height = call_float(rt, ctx, 0x089552E8u, {height_part});
            const float lift = psp_mul(height, float_of(0x3E99999Au));
            float world_z = float_at(rt, position + 0x8u);
            world_y += lift;
            put_float(rt, object + 0x404u, world_y);
            world_z -= float_at(rt, object + 0x20u);
            put_float(rt, object + 0x408u, world_z);
            const u32 entry = word(rt, entry_at);
            const float normal_x = float_at(rt, entry + 0xCu);
            const float normal_y = float_at(rt, entry + 0x10u);
            put_float(rt, object + 0x40Cu, -normal_x);
            put_float(rt, object + 0x414u, normal_y);
            put(rt, object + 0x410u, 0u);
            put8(rt, object + 0x43Fu, 1u);
            give(ctx, 1u);
        }
    }
    const float squared = call_float(rt, ctx, 0x08B4A708u, {impulse});
    give_float(ctx, std::sqrt(squared));
}

// Redraws the text object a0: retires every plain ASCII character record, links each character with every later equal one, then
// draws the plain ASCII records again. Returns 0.
void func_088B243C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                     {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const u32 last_at = frame.at(0x0u), records_at = frame.at(0x4u);
    const u32 text = object + 0x310u;
    call(rt, ctx, 0x088B3DE8u, {text, object});
    u32 length = u16_at(rt, text + 0x10u);
    u32 records = word(rt, object + 0x2DCu);

    put(rt, records_at, object + 0x2DCu);

    u32 record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (s8_at(rt, word(rt, text) + i) >= 0) {
            call(rt, ctx, 0x088B4740u, {record, length});
            length = u16_at(rt, text + 0x10u);
        }
    }

    const u32 total = length;
    records = word(rt, word(rt, records_at));
    if (total != 0u && total - 1u != 0u) {
        put(rt, last_at, total - 1u);
        for (u32 i = 0u; i < word(rt, last_at); ++i) {
            if (s8_at(rt, word(rt, text) + i) < 0) continue;
            const u32 start = records + i * 0x400u;
            for (u32 j = i + 1u; j != total; ++j) {
                const u32 characters = word(rt, text);
                const s32 wanted = s8_at(rt, characters + i);
                const s32 found = s8_at(rt, characters + j);
                if (wanted == found) {
                    call(rt, ctx, 0x088B476Cu,
                         {start, records + j * 0x400u, static_cast<u32>(found), static_cast<u32>(wanted)});
                }
            }
        }
        records = word(rt, word(rt, records_at));
        length = u16_at(rt, text + 0x10u);
    }

    record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (s8_at(rt, word(rt, text) + i) >= 0) {
            call(rt, ctx, 0x088B45BCu, {record, length});
            length = u16_at(rt, text + 0x10u);
        }
    }
    give(ctx, 0u);
}

// Fills entry a3 (40 bytes each) of object a0 with a placement for mode a1 / word a2 (f12 = scale, f13 = height); t2,
// when not null, may adjust it. t0 and t1 are stored in the entry and returned.
void func_088CC988(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 descriptor = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    u32 first_tag = argument(ctx, 4);
    u32 second_tag = argument(ctx, 5);
    const u32 adjuster = argument(ctx, 6);
    const float scale = float_argument(ctx, 0);
    const float height = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0xF0u);
    Saved saved(rt, ctx, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {19u, 0xACu}, {20u, 0xB0u},
                                     {21u, 0xB4u}, {22u, 0xB8u}, {23u, 0xBCu}, {30u, 0xC0u}, {31u, 0xC4u}});
    for (u32 i = 0u; i < 6u; ++i) put_float(rt, frame.at(0xD0u + i * 4u), float_argument(ctx, 8u + i));  // the saved f20-f25
    const u32 unit = frame.at(0x0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const float raised = height + 1.0f;
    const u32 state = word(rt, object + 0x63Cu);
    put_float(rt, request + 0x10u, scale);
    put(rt, request + 0xCu, descriptor);
    put(rt, request + 0x8u, mode);
    put(rt, request, 3u);
    put(rt, request + 0x4u, mode == 4u ? 2u : 0u);
    put(rt, request + 0x14u, 0u);
    const u32 inner = call_virtual(rt, ctx, state, 0x1Cu, {state});
    call_virtual(rt, ctx, inner, 0x8u, {inner, word(rt, object + 0x63Cu), request});
    const float mirrored = -float_at(rt, request + 0x2Cu);
    const float across = float_at(rt, request + 0x28u);
    const float upward = float_at(rt, request + 0x30u);
    call(rt, ctx, 0x089545BCu, {matrix});
    const u32 offset = index * 40u;
    const u32 entry = object + offset + 0x30u;
    const u32 record = object + offset;
    const u32 position = entry + 0x8u;
    const u32 direction = entry + 0x14u;
    put8(rt, frame.at(0x3Cu), 1u);
    put_float(rt, matrix + 0x4u, raised);
    put_float(rt, matrix, across);
    put_float(rt, matrix + 0x8u, mirrored);
    put_float(rt, position, across);
    put_float(rt, position + 0x8u, mirrored);
    put_float(rt, record + 0x58u, scale);
    put(rt, frame.at(0x40u), first_tag);
    put(rt, frame.at(0x44u), second_tag);
    if (adjuster != 0u) call_virtual(rt, ctx, adjuster, 0x18u, {adjuster, matrix});
    if (u8_at(rt, frame.at(0x3Cu)) != 0u) {
        put_float(rt, position + 0x4u, upward);
        put(rt, record + 0x50u, first_tag);
        put(rt, record + 0x54u, second_tag);
        put(rt, direction, 0u);
        put_float(rt, direction + 0x4u, 1.0f);
        put(rt, direction + 0x8u, 0u);
    } else {
        put_float(rt, position + 0x4u, float_at(rt, matrix + 0xCu));
        first_tag = word(rt, frame.at(0x40u));
        second_tag = word(rt, frame.at(0x44u));
        const float y = float_at(rt, frame.at(0x2Cu));
        const float z = float_at(rt, frame.at(0x30u));
        const float x = float_at(rt, frame.at(0x28u));
        put(rt, record + 0x50u, first_tag);
        put(rt, record + 0x54u, second_tag);
        put_float(rt, direction, x);
        put_float(rt, direction + 0x4u, y);
        put_float(rt, direction + 0x8u, z);
        const float squared = call_float(rt, ctx, 0x08B4A720u, {direction});
        call(rt, ctx, 0x08B4A5E8u, {direction}, {1.0f / std::sqrt(squared)});
    }
    put_float(rt, unit, float_at(rt, direction));
    put_float(rt, unit + 0x4u, float_at(rt, direction + 0x4u));
    put_float(rt, unit + 0x8u, float_at(rt, direction + 0x8u));
    call(rt, ctx, 0x08B4A5E8u, {unit}, {float_of(0x3D23D70Au)});
    call(rt, ctx, 0x08B4AA34u, {position, position, unit});
    give_pair(ctx, first_tag, second_tag);
}

} // namespace st_088AE41C_r153
} // namespace gt::game

GT_DECOMP(0x088AE41Cu, gt::game::st_088AE41C_r153::func_088AE41C, gt::ReturnKind::Word);
GT_DECOMP(0x088B243Cu, gt::game::st_088AE41C_r153::func_088B243C, gt::ReturnKind::Word);
GT_DECOMP(0x088CC988u, gt::game::st_088AE41C_r153::func_088CC988, gt::ReturnKind::Word);
