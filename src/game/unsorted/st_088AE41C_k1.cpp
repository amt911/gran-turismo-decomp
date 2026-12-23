// Structured rewrites of functions from 088AE41C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AE41C_k1 {

using namespace gt::game::structured;

namespace {

// Inserts the low `size` bits of value at `position` of the flag word at settings + 0x34; v1 is left holding the new word.
static void set_setting_bits_r01(Runtime &rt, AllegrexContext &ctx, u32 settings, u32 value, unsigned position, unsigned size) {
    const u32 flags = with_bit_field(word(rt, settings + 0x34u), value, position, size);
    put(rt, settings + 0x34u, flags);
    give_pair(ctx, value, flags);
}

} // namespace

// Contact step between the body a0 and the body a1: the impulse from a0's entry number +0x3D0 in a1 moves both velocities (+0x3C) and
// angular velocities (+0x48); with a part at +0x3FC and a strong enough impulse it also records an event at +0x400..+0x43F.
void func_088AE41C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0xD0u);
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

    const u32 entry = other + word(rt, object + 0x3D0u) * 0x44u + 0x60u;
    call(rt, ctx, 0x08B67C24u, {sine_at, cosine_at}, {float_at(rt, object + 0x14u)});
    call(rt, ctx, 0x08B67C24u, {other_sine_at, other_cosine_at}, {float_at(rt, other + 0x14u)});
    const float other_sine = float_at(rt, other_sine_at);
    const float sine = float_at(rt, sine_at);
    const float cosine = float_at(rt, cosine_at);
    const float other_cosine = float_at(rt, other_cosine_at);
    const u32 contact = entry + 4u;
    const u32 point = object + 0x3F0u;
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
    const float torque = call_float(rt, ctx, 0x08B4ABECu, {point, arm});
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
            const float point_y = float_at(rt, point + 0x4u);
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

// Fills a settings record (argument 0) from the virtual getters of a source object (argument 1).
void func_088CD73C(Runtime &rt, AllegrexContext &ctx) {
    const u32 settings = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const auto get = [&](u32 slot) { return call_virtual(rt, ctx, source, slot, {source}); };
    // These getters are reached through a1, so v1 (the second result word) keeps what it held before the call.
    const auto get_keeping_high = [&](u32 slot) {
        const u32 table = word(rt, source);
        return call_pointer(rt, ctx, word(rt, table + slot), {source, table});
    };
    put8(rt, settings + 0x24u, get(0x8u));
    put8(rt, settings + 0x25u, get(0xCu));
    put8(rt, settings + 0x26u, get(0x10u));
    put8(rt, settings + 0x27u, get(0x14u));
    put(rt, settings, get(0x38u));
    put(rt, settings + 0x4u, given_high(ctx));
    put8(rt, settings + 0x34u, get(0x3Cu));
    set_setting_bits_r01(rt, ctx, settings, get(0x40u), 16u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x44u), 17u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x48u), 8u, 5u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x4Cu), 13u, 1u);
    put16(rt, settings + 0x28u, get_keeping_high(0x50u));
    put16(rt, settings + 0x2Au, get(0x54u));
    set_setting_bits_r01(rt, ctx, settings, get(0x58u), 14u, 1u);
    put(rt, settings + 0x8u, get_keeping_high(0x5Cu));
    put(rt, settings + 0xCu, given_high(ctx));
    put16(rt, settings + 0x2Cu, get(0x60u));
    put(rt, settings + 0x18u, get(0x64u));
    set_setting_bits_r01(rt, ctx, settings, get(0x68u), 18u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x6Cu), 15u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x70u), 19u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x78u), 20u, 1u);
    set_setting_bits_r01(rt, ctx, settings, get_keeping_high(0x7Cu), 21u, 1u);
    put(rt, settings + 0x10u, get_keeping_high(0x80u));
    put(rt, settings + 0x14u, given_high(ctx));
    const u32 low = get(0x84u);
    const u32 high = given_high(ctx);
    put(rt, settings + 0x38u, low);
    put(rt, frame.at(0x4u), high);
    put(rt, frame.at(0x14u), high);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x0u), low);
    const u32 table = word(rt, source);
    put(rt, settings + 0x3Cu, call_pointer(rt, ctx, word(rt, table + 0x88u), {source, 0u, table}));
    put(rt, settings + 0x30u, get(0x74u));
}

} // namespace st_088AE41C_k1
} // namespace gt::game

GT_DECOMP(0x088AE41Cu, gt::game::st_088AE41C_k1::func_088AE41C, gt::ReturnKind::Word);
GT_DECOMP(0x088CD73Cu, gt::game::st_088AE41C_k1::func_088CD73C, gt::ReturnKind::Word);
