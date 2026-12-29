// Functions from 088C8000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/globals/08CE6.hpp"
#include "gt/globals/08CE7.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08CEE.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/pixels.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// a0 = a scene object, a1 = an argument object. Returns 0 while a0+4 or the byte at a0+8 is zero, or when a0+0 is
// zero; a negative signed a0+0xC is returned as is. Otherwise sets up the graphics state, calls 0x08AF6CE0 with the
// entry for index = a0+0xC, runs the two 0x088C7948 passes once when a0+0xC4 >= 0, the 0x088C8130 branch when
// a0+0x148 < 0, and the 0x088C7D50 branch when both floats are non-negative. Ends in the tail jump to 0x08AFBEF4.
GT_FUNCTION(0x088C8330u, func_088C8330, Word, (Game &game, Ptr<Object_088C7948> self, u32 argument)) {
    GT_FRAME(0x10u);
    if (self->f4 == 0u) return 0u;
    if (self->f8 == 0u) return 0u;
    if (self->f0 == 0u) return 0u;
    const u32 index = self->fC;
    if (static_cast<s32>(index) < 0) return index;
    render::leave_switches(game, 0x481u);
    render::enable(game, 0x6Fu);
    render::set_alpha_test_scaled(game, 6u, 0.05f);
    render::disable(game, 0x6Au);
    render::disable(game, 0x64u);
    render::disable(game, 0x78u);
    render::enable(game, 0x8002u);
    render::enable(game, 0x70u);
    render::disable(game, 0x6Cu);
    render::set_depth_written(game, 0u);
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
    render::disable(game, 0x6Du);
    render::set_texture_option(game, 0u, 1u);
    render::set_texture_option(game, 2u, 0x8000u);
    render::set_texture_option(game, 1u, 0u);
    render::set_texture_option(game, 5u, 1u);
    render::set_texture_option(game, 6u, 1u);
    render::set_texture_option(game, 4u, 1u);
    render::set_texture_option(game, 3u, 1u);
    render::flush_texture(game);
    render::set_blend(game, 0x400u, 0x302u, 0x303u);
    render::enable(game, 2u);
    const u32 current = self->fC;
    const Ptr<Object_088C8330_table> table = self->f0;
    const u32 entries = table->f18;
    const u32 entry = (((current << 2) + (current << 4)) - current) << 3;
    func_08AF6CE0(game, entries + entry);
    float value = self->fC4;
    if (0.0f <= value) {
        func_088C7948(game, self, address_of(self->f44), 1u);
        func_088C7948(game, self, address_of(self->f84), 0u);
        value = self->fC4;
    }
    if (0.0f <= value && self->f148 < 0.0f) {
        render::disable(game, 2u);
        func_088C8130(game, self, argument);
    }
    render::set_blend(game, 0x400u, 0x302u, 0x303u);
    if (0.0f <= self->fC4 && 0.0f <= self->f148) {
        render::disable(game, 2u);
        func_088C7D50(game, self, argument, 0.3f);
    }
    render::disable(game, 0x8002u);
    render::set_depth_written(game, 1u);
    render::enable(game, 0x6Au);
    frame.close();
    return func_08AFBEF4(game);
}

GT_FUNCTION(0x088C85C0u, func_088C85C0, Word, (Game &game, u32, u32 a1)) {
    u32 kept_v1 = 0u;
    constexpr u32 kTarget30D4 = &g_08CE30D4;
    constexpr u32 kGuardD208 = &g_08CDD208;
      // the original's lui, shared by both addresses
    kept_v1 = word(game, kGuardD208);
    if (kept_v1 != 0u) return func_088C8330(game, kTarget30D4, a1);
    return kTarget30D4 & 0xFFFF0000u;
}

// Reads two points through 0x088D32E0 (the kind chosen by two query calls), at `angle` and at `angle + 1`,
// builds an orthonormal basis with the float-vector helpers, and transforms the four rows of `out` by it. A null id
// query clears self[8] and answers 0.
GT_FUNCTION(0x088C85E4u, func_088C85E4, Void, (Game &game, Ptr<Object_088C85E4> self, Ptr<Object_088C85E4_1> out, u32 mode_arg, float angle)) {
    const auto handle = [&] { return u32(self->f4); };  // read again for each call
    GT_FRAME(0x100u);
    GT_LOCAL(Object_088D32E0, local_0, 0u);
    GT_LOCAL(Object_088D32E0, local_C, 0xCu);
    GT_LOCAL(float[8], local_18, 0x18u);
    GT_LOCAL(float[4], local_38, 0x38u);
    GT_LOCAL(Vector4, local_48, 0x48u);
    if (func_088D2C30(game, handle(), 0x6u) == 0u) {
        self->f8 = 0u;
        return;
    }
    const u32 wanted = mode_arg & 0xFFu;
    u32 kind;
    u32 mode;
    if (wanted != 0u) {
        if (func_088D2C30(game, handle(), 0x9u) != 0u) {
            kind = 0x9u;
            mode = 0x8u;
        } else if (func_088D2C30(game, handle(), 0x2u) != 0u) {
            kind = 0x2u;
            mode = 0x1u;
        } else {
            kind = 0x6u;
            mode = 0x5u;
        }
    } else {
        if (func_088D2C30(game, handle(), 0x8u) != 0u) {
            kind = 0x8u;
            mode = 0x7u;
        } else if (func_088D2C30(game, handle(), 0x1u) != 0u) {
            kind = 0x1u;
            mode = 0x0u;
        } else {
            kind = 0x6u;
            mode = 0x5u;
        }
    }
    func_088D32E0(game, &local_C, handle(), kind, angle);
    const float here_x = local_C.f0.x;
    const float here_y = local_C.f0.y;
    const float here_z = local_C.f0.z;
    local_18[4] = here_x;
    local_18[5] = here_y;
    local_18[6] = here_z;
    local_18[7] = 1.0f;
    func_088D32E0(game, &local_0, handle(), kind, angle + 1.0f);
    const float ahead_x = local_0.f0.x;
    const float ahead_y = local_0.f0.y;
    const float ahead_z = local_0.f0.z;
    local_18[0] = local_18[4];
    local_18[1] = local_18[5];
    local_18[2] = local_18[6];
    local_18[3] = 1.0f;
    local_38[0] = ahead_x;
    local_38[1] = ahead_y;
    local_38[2] = ahead_z;
    local_18[7] = 1.0f;
    local_38[3] = 1.0f;
    local_C.f0.x = ahead_x;
    local_C.f0.y = ahead_y;
    local_C.f0.z = ahead_z;
    // the up vector (0, 1, 0, 0)
    put_float(game, frame.at(0x58u), 0.0f);
    put_float(game, frame.at(0x5Cu), 1.0f);
    put_float(game, frame.at(0x60u), 0.0f);
    put_float(game, frame.at(0x64u), 0.0f);
    func_08B4A8D4(game, &local_18[0], &local_18[0], &local_38[0]);
    const float forward_x = local_18[0];
    const float forward_y = local_18[1];
    const float forward_z = local_18[2];
    local_18[7] = 1.0f;
    local_48.x = forward_x;
    local_48.y = forward_y;
    local_48.z = forward_z;
    local_48.w = 0.0f;
    const float forward_length_squared = func_08B4A744(game, &local_48);
    func_08B4A6A0(game, &local_48.x, 1.0f / std::sqrt(forward_length_squared));
    put_float(game, frame.at(0x64u), 0.0f);
    const float up_length_squared = func_08B4A744(game, frame.at(0x58u));
    func_08B4A6A0(game, frame.at(0x58u), 1.0f / std::sqrt(up_length_squared));
    func_08B4A82C(game, frame.at(0x78u), frame.at(0x58u), pointer_cast<Vector3>(&local_48));
    for (u32 k = 0u; k < 3u; ++k) put_float(game, frame.at(0x68u + 4u * k), float_at(game, frame.at(0x78u + 4u * k)));
    put_float(game, frame.at(0x74u), 0.0f);  // the product as a direction (w = 0), then the matrix rows
    put_float(game, frame.at(0x90u), float_at(game, frame.at(0x78u)));
    put_float(game, frame.at(0x94u), float_at(game, frame.at(0x7Cu)));
    put_float(game, frame.at(0x98u), float_at(game, frame.at(0x80u)));
    put_float(game, frame.at(0x9Cu), 0.0f);
    put_float(game, frame.at(0xA0u), float_at(game, frame.at(0x58u)));
    put_float(game, frame.at(0xA4u), float_at(game, frame.at(0x5Cu)));
    put_float(game, frame.at(0xA8u), float_at(game, frame.at(0x60u)));
    put_float(game, frame.at(0xACu), float_at(game, frame.at(0x64u)));
    put_float(game, frame.at(0xB0u), local_48.x);
    put_float(game, frame.at(0xB4u), local_48.y);
    put_float(game, frame.at(0xB8u), local_48.z);
    put_float(game, frame.at(0xBCu), local_48.w);
    put_float(game, frame.at(0xC0u), local_18[4]);
    put_float(game, frame.at(0xC4u), local_18[5]);
    put_float(game, frame.at(0xC8u), local_18[6]);
    put_float(game, frame.at(0xCCu), local_18[7]);
    // a small mode flips the choice taken from the argument
    const u32 choice = mode < 2u ? wanted ^ 1u : wanted;
    const float offset_x = choice != 0u ? 1.5f : -1.5f;
    out->f0 = 0.0f;
    out->f4 = 1.0f;
    out->f8 = 0.0f;
    out->fC = 1.0f;
    out->f10 = offset_x;
    out->f14 = 1.0f;
    out->f18 = 0.0f;
    out->f1C = 1.0f;
    out->f20 = offset_x;
    out->f24 = 2.5f;
    out->f28 = 0.0f;
    out->f2C = 1.0f;
    out->f30 = 0.0f;
    out->f34 = 2.5f;
    out->f38 = 0.0f;
    out->f3C = 1.0f;
    func_08B4A774(game, out, frame.at(0x90u), out);
    func_08B4A774(game, out + 0x10u, frame.at(0x90u), out + 0x10u);
    func_08B4A774(game, out + 0x20u, frame.at(0x90u), out + 0x20u);
    func_08B4A774(game, out + 0x30u, frame.at(0x90u), out + 0x30u);
}

// Sets a global pointer and returns it.
GT_FUNCTION(0x088C8940u, func_088C8940, Word, (Game &game)) {
    g_08CE3BB8 = methods_08CBF518;
    return methods_08CBF518;
}

// Static object setup: writes its vtable and jumps to the registration.
GT_FUNCTION(0x088C8954u, func_088C8954, Word, (Game &game)) {
    g_08CE3BC0 = methods_08CC1730;
    return func_08AF20E8(game, &g_08CE3BC0);
}

// Samples two edges of the ground from distance x to a little further: picks the surface kind of each edge, then stores 20 pairs of
// points snapped to the ground, 24 bytes each, at self + 0x8E4.
GT_FUNCTION(0x088C9088u, func_088C9088, Void, (Game &game, Ptr<Object_088C9088> self, float x)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(Object_088C9088_from_copy_vector, local_18, 0x18u);
    GT_LOCAL(Object_088C9088_from_copy_vector, local_24, 0x24u);
    GT_LOCAL(Object_088C9088_from_copy_vector, local_30, 0x30u);
    GT_LOCAL(Object_088C9088_from_copy_vector, local_3C, 0x3Cu);
    GT_LOCAL(Vector3, local_48, 0x48u);
    GT_LOCAL(Vector3, local_54, 0x54u);
    GT_LOCAL(Object_088C9088_from_copy_vector, local_60, 0x60u);
    GT_LOCAL(Object_088C9088_out, local_6C, 0x6Cu);
    const auto copy_vector = [&](Ptr<Object_088C9088_out> to, Ptr<Object_088C9088_from_copy_vector> from) {
        const u32 first = from->f0;
        const u32 second = from->f4;
        const u32 third = from->f8;
        to->f0 = first;
        to->f4 = second;
        to->f8 = third;
    };

    u32 first_kind = 9u;
    if (func_088D2C30(game, self->f4, 9u) == 0u)
        first_kind = func_088D2C30(game, self->f4, 2u) != 0u ? 2u : 6u;
    u32 second_kind = 8u;
    if (func_088D2C30(game, self->f4, 8u) == 0u)
        second_kind = func_088D2C30(game, self->f4, 1u) != 0u ? 1u : 6u;

    const float x_far = x + float_of(0x3F99999Au);
    func_088D32E0(game, pointer_cast<Object_088D32E0>(&local_18), self->f4, first_kind, x);
    func_088D32E0(game, pointer_cast<Object_088D32E0>(&local_24), self->f4, first_kind, x_far);
    func_088D32E0(game, pointer_cast<Object_088D32E0>(&local_30), self->f4, second_kind, x);
    func_088D32E0(game, pointer_cast<Object_088D32E0>(&local_3C), self->f4, second_kind, x_far);

    copy_vector(pointer_cast<Object_088C9088_out>(&local_48), &local_30);
    func_08B4AA68(game, &local_48.x, &local_48.x, pointer_cast<float>(&local_18));
    copy_vector(pointer_cast<Object_088C9088_out>(&local_54), &local_3C);
    func_08B4AA68(game, &local_54.x, &local_54.x, pointer_cast<float>(&local_24));

    const float near_length = std::sqrt(func_08B4A720(game, &local_48));
    const float far_length = std::sqrt(func_08B4A720(game, &local_54));
    const float near_step = near_length / 20.0f;
    const float far_step = far_length / 20.0f;
    func_08B4A5E8(game, &local_48.x, 1.0f / std::sqrt(func_08B4A720(game, &local_48)));
    func_08B4A5E8(game, &local_54.x, 1.0f / std::sqrt(func_08B4A720(game, &local_54)));

    for (s32 i = 0; i != 20; ++i) {
        const float index = static_cast<float>(i);
        float near_distance = psp_mul(near_step, index);
        float far_distance = psp_mul(far_step, index);
        if (near_length < near_distance) near_distance = near_length;
        if (far_length < far_distance) far_distance = far_length;

        copy_vector(pointer_cast<Object_088C9088_out>(&local_C), pointer_cast<Object_088C9088_from_copy_vector>(&local_48));
        func_08B4A5E8(game, &local_C, near_distance);
        copy_vector(pointer_cast<Object_088C9088_out>(&local_60), &local_18);
        func_08B4AA34(game, pointer_cast<float>(&local_60), pointer_cast<float>(&local_60), &local_C);

        copy_vector(pointer_cast<Object_088C9088_out>(&local_0), pointer_cast<Object_088C9088_from_copy_vector>(&local_54));
        func_08B4A5E8(game, &local_0, far_distance);
        copy_vector(&local_6C, &local_24);
        func_08B4AA34(game, pointer_cast<float>(&local_6C), pointer_cast<float>(&local_6C), &local_0);

        func_088C896C(game, pointer_cast<Object_088C896C>(self), pointer_cast<Vector3>(&local_60));
        func_088C896C(game, pointer_cast<Object_088C896C>(self), pointer_cast<Vector3>(&local_6C));

        const Ptr<Object_088C9088_out> out = address_of(self->f8E4[i]);
        copy_vector(out, &local_60);
        copy_vector(out + 12u, pointer_cast<Object_088C9088_from_copy_vector>(&local_6C));
    }
}

GT_FUNCTION(0x088C95C4u, func_088C95C4, Void, (Game &game, u32, Ptr<Object_088C9544_1> value, Ptr<Object_08861CB0_1> source)) {
    func_088C9544(game, pointer_cast<Object_088C85E4>(&g_08CE30D4), value, source);
}

// 0x088C95D0: initialises the container at a0 (flag at +8, the two counts from value / a2, -1 sentinels); v0 = -1.
GT_FUNCTION(0x088C95D0u, func_088C95D0, Void, (Game &game, Ptr<Object_088C95D0> self, u32 value, u32 a2)) {
    self->f8 = 1u;
    self->f10 = value;
    self->fC = a2;
    self->f0 = 0xFFFFFFFFu;
    self->f30 = 0xFFFFFFFFu;
    self->f34 = 0xFFFFFFFFu;
    self->f28 = 0u;
}

// 0x088C9600: clears the container at a0 and writes -1 into its sentinel fields; v0 = -1.
GT_FUNCTION(0x088C9600u, func_088C9600, Void, (Game &game, Ptr<Object_088C9600> self)) {
    self->f24 = 0xFFFFFFFFu;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f28 = 0u;
    self->f0 = 0xFFFFFFFFu;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0xFFFFFFFFu;
    self->f20 = 0xFFFFFFFFu;
}

// func_08808550 with other constants:
GT_FUNCTION(0x088C9774u, func_088C9774, Word, (Game &game)) {
    g_08CE6DE0 = 0u;
    return ((data_08CEEDE0) & 0xFFFF0000u);
}

GT_FUNCTION(0x088C9780u, func_088C9780, Void, (Game &game)) {
    func_088C9600(game, pointer_cast<Object_088C9600>(&g_08CE3BD0));
}

// Flips a global toggle at 0x08CE6DE0 between 0 and 1; returns the new value.
GT_FUNCTION(0x088C978Cu, func_088C978C, Word, (Game &game)) {
    const u32 old = g_08CE6DE0;
    const u32 next = 1u - old;
    g_08CE6DE0 = next;
    return next;
}

GT_FUNCTION(0x088C97B4u, func_088C97B4, Word, (Game &game)) {
    return g_08CE6DE0 != 0u ? 1u : 0u;
}

// func_088C97C4(_, v): the global 0x08CE3BE4 = v; func_088C97A4(_, _, v): the global 0x08CE6DE0 = the byte v.
GT_FUNCTION(0x088C97C4u, func_088C97C4, Void, (Game &game, u32, Ptr<Object_088C4D5C> value)) {
    g_08CE3BE4 = value;
}

GT_FUNCTION(0x088C97D0u, func_088C97D0, Void, (Game &game, Ptr<u32>, Ptr<Object_088C7844_1> value)) {
    func_088C9630(game, pointer_cast<Object_088C9630>(&g_08CE3BD0), value);
}

// Static constructor / destructor of one global object (a0: construct, a1: priority).
GT_FUNCTION(0x088C97DCu, func_088C97DC, Word, (Game &game, u32 construct, u32 priority)) {
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        GT_FRAME(0x10u);
        const Ptr<Object_088C97DC_state> state = pointer_cast<Object_088C97DC_state>(&g_08CE3BD0);
        state->f24 = 0xFFFFFFFFu;
        state->f4 = 0xFFFFFFFFu;
        state->f1C = 0xFFFFFFFFu;
        state->f20 = 0xFFFFFFFFu;
        state->f30 = 0xFFFFFFFFu;
        state->f34 = 0xFFFFFFFFu;
        state->f8 = 0u;
        state->fC = 0u;
        state->f10 = 0u;
        state->f14 = 0u;
        state->f18 = 0u;
        state->f28 = 0u;
        state->f0 = 0xFFFFFFFFu;
        func_08B28DCC(game, &g_08CE3C08);
        // The original then spins in an empty delay loop, which leaves these values.
        return 0xFFFFFFFFu;
    }
    if (construct != 0u) {
        return 0xFFFFu;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    return func_08B28DC4(game, &g_08CE3C08);
}

// 0x088C98F0: same as 0x088C7920 — copies the 3-float vector at source into dest and sets dest.w = 1.0f (f0 = 1.0f).
GT_FUNCTION(0x088C98F0u, func_088C98F0, Void, (Game &game, Ptr<Vector3> source, Ptr<Object_088C98F0_1> dest)) {
    float kept_f0 = 0.0f;
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    kept_f0 = 1.0f;
    dest->fC = bits_of(kept_f0);
    dest->f0 = bits_of(x);
    dest->f4 = bits_of(y);
    dest->f8 = bits_of(z);
}

// Graphics pass of the object (self) with context: sets up the render state, draws each of its stages with two images and,
// if the index at +0x24 is not negative, an extra layer. Does nothing while the object is not ready.
GT_FUNCTION(0x088C9F48u, func_088C9F48, Word, (Game &game, Ptr<Object_088C9918> self, u32 context)) {
    GT_FRAME(0x30u);
    s32 extra_index = 0;
    if (self->fC == 0u || self->f10 == 0u) return 0u;
    const u32 ready = self->f14;
    if (ready == 0u) return 0u;
    const Ptr<Object_088C9F48_first_owner> resources = self->f18;
    if (resources == 0u) return ready;
    const s32 first_image = signed_of(self->f1C);
    if (first_image < 0) return static_cast<u32>(first_image);
    const s32 second_image = signed_of(self->f20);
    if (second_image < 0) return static_cast<u32>(second_image);
    if (func_08AF6D14(game, pointer_cast<Object_08AF6D14>(resources)) == 0u) return 0u;

    render::leave_switches(game, 0x481u);
    render::enable(game, 0x6Fu);
    render::set_alpha_test_scaled(game, 6u, float_of(0x3D4CCCCDu));
    render::disable(game, 0x6Au);
    render::disable(game, 0x64u);
    render::disable(game, 0x78u);
    render::enable(game, 0x8002u);
    render::enable(game, 0x70u);
    render::disable(game, 0x6Cu);
    render::set_depth_written(game, 0u);
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
    render::set_texture_option(game, 0u, 1u);
    render::set_texture_option(game, 2u, 0x8000u);
    render::set_texture_option(game, 1u, 0u);
    render::set_texture_option(game, 5u, 1u);
    render::set_texture_option(game, 6u, 1u);
    render::set_texture_option(game, 4u, 1u);
    render::set_texture_option(game, 3u, 1u);
    render::flush_texture(game);
    render::set_blend(game, 0x400u, 0x302u, 0x303u);
    render::enable(game, 2u);

    for (s32 index = 0; index < signed_of(self->f28); ++index) {
        const u32 stage = self + static_cast<u32>(index) * 0x108u;
        const u32 first = self->f1C;
        const Ptr<Object_088C9F48_first_owner> first_owner = self->f18;
        const Ptr<Object_08AF6CE0> first_array = first_owner->f18;
        func_08AF6CE0(game, first_array + first * 152u);
        func_088C9918(game, self, address_of(self->f60[index]), 0u);
        func_088C9918(game, self, stage + 0xA0u, 1u);
        const u32 second = self->f20;
        const Ptr<Object_088C9F48_first_owner> second_owner = self->f18;
        const Ptr<Object_08AF6CE0> second_array = second_owner->f18;
        func_08AF6CE0(game, second_array + second * 152u);
        func_088C9918(game, self, stage + 0xE0u, 0u);
        func_088C9918(game, self, stage + 0x120u, 1u);
    }

    extra_index = self->f24;
    if (extra_index >= 0) {
        const Ptr<Object_08AF6CE0> array = self->f18->f18;
        func_08AF6CE0(game, array + static_cast<u32>(extra_index) * 152u);
        render::set_blend(game, 0x400u, 0x302u, 1u);
        func_088C9C08(game, self, context);
        render::disable(game, 0x8002u);
        render::set_depth_written(game, 1u);
        render::enable(game, 0x6Du);
    }
    frame.close();
    if (extra_index >= 0) return render::enable(game, 0x6Au);
    return func_08AFBEF4(game);
}

// func_088CA28C / func_088C85C0(): a global object's update, when its guard word is set.
GT_FUNCTION(0x088CA28Cu, func_088CA28C, Word, (Game &game, u32, u32 context)) {
    u32 kept_v1 = 0u;
    constexpr u32 kTarget3BD0 = &g_08CE3BD0;
    constexpr u32 kGuard6DE0 = &g_08CE6DE0;
      // the original's lui, shared by both addresses
    kept_v1 = word(game, kGuard6DE0);
    if (kept_v1 != 0u) return func_088C9F48(game, kTarget3BD0, context);
    return kTarget3BD0 & 0xFFFF0000u;
}

// Tail calls with a global's address in a0: func_088CA2B0 (0x08CE3BD0 -> func_088C95D0), func_088C9780 (0x08CE3BD0 ->
// func_088C9600), func_088C95C4 (0x08CE30D4 -> func_088C9544), func_088C78B4 (0x08CE30D4 -> func_088C7834).
GT_FUNCTION(0x088CA2B0u, func_088CA2B0, Void, (Game &game, u32, u32 value, u32 a2)) {
    func_088C95D0(game, pointer_cast<Object_088C95D0>(&g_08CE3BD0), value, a2);
}

GT_FUNCTION(0x088CA548u, func_088CA548, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = static_cast<u32>(g_08CE6DF0);
    if (kept_v1 == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(func_08B6441C(game, &g_08CE6DF0)) != 0u) {
            if (false) put8(game, &g_08CE6DFC, static_cast<u8>(0u));
            else g_08CE6DFC = 0u;
            g_08CE6DF8 = methods_08CC3488;
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08CE6DF0));
            (void)func_08B77B1C(game, 0x088CA654u);
        }
    }
    return &g_08CE6DF8;
}

GT_FUNCTION(0x088CA5BCu, func_088CA5BC, Void, (Game &game, Ptr<u32> self, Ptr<Object_088CA5BC_1> arg)) {
    {
        GT_FRAME(0x20u);
        if (g_08CE6DE8 == 0 && static_cast<u32>(func_08B6441C(game, &g_08CE6DE8)) != 0u) {
            g_08CE6E00 = methods_08CC34B8;
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08CE6DE8));
            (void)func_08B77B1C(game, 0x088CA668u);
        }
        func_088C97D0(game, self, arg->f1C);
    }
    func_08AF1DC8(game, arg->f4, &g_08CE6E00, 0x10000u);
}

// func_088C8940 with other constants:
GT_FUNCTION(0x088CA654u, func_088CA654, Word, (Game &game)) {
    g_08CE6DF8 = methods_08CBF518;
    return methods_08CBF518;
}

// func_088C8954 with other constants:
GT_FUNCTION(0x088CA668u, func_088CA668, Word, (Game &game)) {
    g_08CE6E00 = methods_08CC1730;
    return func_08AF20E8(game, &g_08CE6E00);
}

// Basis/sampling step for the object at self+0xC: picks a mode and variant through virtual slot 0x18 according to the
// flag byte, samples twice with func_088CA2BC and twice with func_088C969C, builds an orthonormal matrix from frame
// vectors and transforms the four 16-byte output vectors through it. scale is f12.
GT_FUNCTION(0x088CA740u, func_088CA740, Void, (Game &game, Ptr<Object_088C969C> self, Ptr<Object_088CA740_1> out, u32 flag, float scale)) {
    flag &= 0xFFu;
    GT_FRAME(0xF0u);
    GT_LOCAL(float[4], local_0, 0u);
    GT_LOCAL(Vector4, local_30, 0x30u);
    GT_LOCAL(Vector3, local_60, 0x60u);
    const u32 vec_a = frame.at(0x10u);
    const u32 vec_b = frame.at(0x40u);
    const u32 vec_c = frame.at(0x20u);
    u32 mode;
    u32 variant;
    if (flag != 0u) {
        const u32 object = self->fC;
        if (call_virtual(game, object, 0x18u, {object, 9u}).v0 != 0u) {
            mode = 9u;
            variant = 8u;
        } else if (call_virtual(game, self->fC, 0x18u, {self->fC, 2u}).v0 != 0u) {
            mode = 2u;
            variant = 1u;
        } else {
            mode = 6u;
            variant = 5u;
        }
    } else {
        const u32 object = self->fC;
        if (call_virtual(game, object, 0x18u, {object, 8u}).v0 != 0u) {
            mode = 8u;
            variant = 7u;
        } else if (call_virtual(game, self->fC, 0x18u, {self->fC, 1u}).v0 != 0u) {
            mode = 1u;
            variant = 0u;
        } else {
            mode = 6u;
            variant = 5u;
        }
    }
    u32 low = self->f30;
    u32 high = self->f34;
    u64 sampled = func_088CA2BC(game, self, mode, low, high, vec_a, vec_b, 0.0f, scale);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    self->f30 = low;
    self->f34 = high;
    sampled = func_088CA2BC(game, self, mode, low, high, vec_c, 0u, 0.0f, scale + 1.0f);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    self->f30 = low;
    self->f34 = high;
    sampled = func_088C969C(game, self, mode, low, high, vec_a);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    self->f30 = low;
    self->f34 = high;
    sampled = func_088C969C(game, self, mode, low, high, vec_c);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    self->f30 = low;
    self->f34 = high;
    local_0[0] = float_at(game, vec_a);
    local_0[1] = float_at(game, vec_a + 4u);
    local_0[2] = float_at(game, vec_a + 8u);
    local_0[3] = 1.0f;
    put_float(game, frame.at(0x1Cu), 1.0f);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put(game, frame.at(0x4Cu), 0u);
    func_08B4A8D4(game, &local_0[0], &local_0[0], vec_c);
    put_float(game, frame.at(0x1Cu), 1.0f);
    local_30.x = local_0[0];
    local_30.y = local_0[1];
    local_30.z = local_0[2];
    bits(local_30.w) = 0u;
    const float length_a = std::sqrt(func_08B4A744(game, &local_30));
    func_08B4A6A0(game, &local_30.x, 1.0f / length_a);
    put(game, frame.at(0x4Cu), 0u);
    const float length_b = std::sqrt(func_08B4A744(game, vec_b));
    func_08B4A6A0(game, vec_b, 1.0f / length_b);
    func_08B4A82C(game, &local_60, vec_b, pointer_cast<Vector3>(&local_30));
    put_float(game, frame.at(0x80u), float_at(game, vec_b));
    put_float(game, frame.at(0x84u), float_at(game, vec_b + 4u));
    put_float(game, frame.at(0x88u), float_at(game, vec_b + 8u));
    put_float(game, frame.at(0x8Cu), float_at(game, vec_b + 0xCu));
    put_float(game, frame.at(0x90u), local_30.x);
    put_float(game, frame.at(0x94u), local_30.y);
    put_float(game, frame.at(0x98u), local_30.z);
    put_float(game, frame.at(0x9Cu), local_30.w);
    put_float(game, frame.at(0xA0u), float_at(game, vec_a));
    put_float(game, frame.at(0xA4u), float_at(game, vec_a + 4u));
    put_float(game, frame.at(0xA8u), float_at(game, vec_a + 8u));
    put_float(game, frame.at(0xACu), float_at(game, vec_a + 0xCu));
    const float cross_x = local_60.x;
    const float cross_y = local_60.y;
    const float cross_z = local_60.z;
    put_float(game, frame.at(0x70u), cross_x);
    put_float(game, frame.at(0x74u), cross_y);
    put_float(game, frame.at(0x78u), cross_z);
    put(game, frame.at(0x7Cu), 0u);
    put_float(game, frame.at(0x50u), cross_x);
    put_float(game, frame.at(0x54u), cross_y);
    put_float(game, frame.at(0x58u), cross_z);
    put(game, frame.at(0x5Cu), 0u);
    if (variant < 2u) flag ^= 1u;
    const float two = 2.0f;
    const Ptr<Vector4> second = address_of(out->f10);
    const Ptr<Vector4> third = address_of(out->f20);
    const Ptr<Vector4> fourth = address_of(out->f30);
    if (flag != 0u) {
        out->f0 = 0u;
        out->f4 = 1.0f;
        out->f8 = 0u;
        out->fC = 1.0f;
        second->x = 1.0f;
        second->y = 1.0f;
        second->z = 0.0f;
        second->w = 1.0f;
        third->x = 1.0f;
        third->y = two;
        third->z = 0.0f;
        third->w = 1.0f;
        fourth->x = 0.0f;
        fourth->y = two;
        fourth->w = 1.0f;
        fourth->z = 0.0f;
    } else {
        out->f0 = 0u;
        out->f4 = 1.0f;
        out->f8 = 0u;
        out->fC = 1.0f;
        second->x = -1.0f;
        second->y = 1.0f;
        second->z = 0.0f;
        second->w = 1.0f;
        third->x = -1.0f;
        third->y = two;
        third->z = 0.0f;
        third->w = 1.0f;
        fourth->x = 0.0f;
        fourth->y = two;
        fourth->z = 0.0f;
        fourth->w = 1.0f;
    }
    func_08B4A774(game, out, frame.at(0x70u), out);
    func_08B4A774(game, second, frame.at(0x70u), second);
    func_08B4A774(game, third, frame.at(0x70u), third);
    func_08B4A774(game, fourth, frame.at(0x70u), fourth);
}

// func_088CA28C with other constants:
GT_FUNCTION(0x088CB320u, func_088CB320, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    constexpr u32 kTarget3BD0 = &g_08CE3BD0;
    constexpr u32 kGuard6DE0 = &g_08CE6DE0;
      // the original's lui, shared by both addresses
    kept_v1 = word(game, kGuard6DE0);
    if (kept_v1 != 0u) return func_088CB26C(game, kTarget3BD0);
    return kTarget3BD0 & 0xFFFF0000u;
}

GT_FUNCTION(0x088CB344u, func_088CB344, Word, (Game &game)) {
    return func_088CB320(game);
}

GT_FUNCTION(0x088CB34Cu, func_088CB34C, Void, (Game &game, Ptr<Object_088CB34C> self, u32 value)) {
    self->f30 = 0xFFFFFFFFu;
    self->f63C = value;
    self->f2C = 0xFFFFFFFFu;
}

// Clears four words of the state block.
GT_FUNCTION(0x088CB37Cu, func_088CB37C, Void, (Game &game)) {
    Ptr<u32> address = table_08CDD20C;
    do {
        *address = 0u;
        ++address;
    } while (address != &g_08CDD21C);
}

// func_088CB3A4(): the flag +0x634 of the four entries func_088CB360 gives.
GT_FUNCTION(0x088CB3A4u, func_088CB3A4, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (u32 i = 0u; i < 4u; ++i) put8(game, func_088CB360(game, i) + 1588u, 1u);
}

// Flips the flag of entry a1 (1 - value).
GT_FUNCTION(0x088CB3F0u, func_088CB3F0, DoubleWord, (Game &game, u32, u32 a1)) {
    u64 result = 0u;
    const Ptr<Object_088CB3F0_slot> slot = a1 * 4u + table_08CDD20C;
    const u32 old = slot->f0;
    const u32 flipped = 1u - old;
    result = pair(flipped, old);
    slot->f0 = flipped;
    return result;
}

// func_088CB414(_, i, v): the word i of the table at 0x08CDD20C = the byte v.
GT_FUNCTION(0x088CB414u, func_088CB414, Void, (Game &game, Ptr<Object_088CB414>, u32 index, u32 flag)) {
    table_08CDD20C[index] = flag & 255u;
}

// func_088CB430(-, i) -> whether the word i of the table at 0x08CDD20C is set.
GT_FUNCTION(0x088CB430u, func_088CB430, Word, (Game &game, Ptr<Object_088CB414>, u32 index)) {
    constexpr u32 kPresenceTable = table_08CDD20C;
    return word(game, (index << 2) + kPresenceTable) != 0u ? 1u : 0u;
}

// func_088CB44C(this, v): +0xC = v.
GT_FUNCTION(0x088CB44Cu, func_088CB44C, Void, (Game &game, Ptr<Object_088CB414> self, Ptr<Object_088C4D5C> value)) {
    self->fC = value;
}

// 0x088CB454: func_088CB430(a0, 0) with a1 zeroed in the delay slot; v0 = sltu(zero, answer), a 0/1 flag.
GT_FUNCTION(0x088CB454u, func_088CB454, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 answer = func_088CB430(game, 0u, 0u);
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088CB4C0u, func_088CB4C0, Word, (Game &game)) {
    return g_08CE7410;
}

GT_FUNCTION(0x088CB4CCu, func_088CB4CC, Void, (Game &game, float value)) {
    bits(g_08CE7414) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x088CB4D8u, func_088CB4D8, Float, (Game &game)) {
    return g_08CE7414;
}

GT_FUNCTION(0x088CB4E4u, func_088CB4E4, Void, (Game &game, float value)) {
    bits(g_08CE7418) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x088CB4F0u, func_088CB4F0, Float, (Game &game)) {
    return g_08CE7418;
}

// func_088CB4FC() -> the float at +0x60C of record 0 (func_088CB360(0)).
GT_FUNCTION(0x088CB4FCu, func_088CB4FC, Float, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088CB4FC_record> record = func_088CB360(game, 0u);
    return record->f60C;
}

GT_FUNCTION(0x088CB51Cu, func_088CB51C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return func_088CB360(game, 0u) + 0x628u;
}

// func_088CB7F0(this, a, source, b): with a source, its virtuals +0x10 / +0x14 / +0x18 give +0x60C, +0x610
// and +0x614 = +0x610 - the third; the points func_088CB668 gives for +0x610 and +0x614 go to +0x61C and
// +0x628, y raised by 1.4.
GT_FUNCTION(0x088CB7F0u, func_088CB7F0, Void, (Game &game, Ptr<Object_088CB668> self, Ptr<Object_088CB668_1> a, u32 source, Ptr<Object_088C4D5C> b)) {
    constexpr float kLift = 1.4f;
    if (source == 0u) return;
    GT_FRAME(0x40u);
    GT_LOCAL(Vector3, point, 4u);
    // the first getter is called with the frame in a1 (the original sets it before the call)
    self->f60C = call_slot(game, source, 16u, {source, frame.at(0u)}).f0;
    self->f610 = call_slot(game, source, 20u, {source, frame.at(0u)}).f0;
    const float third = call_slot(game, source, 24u, {source, frame.at(0u)}).f0;
    const float at = self->f610;
    self->f614 = at - third;
    for (const auto [distance, target] : {std::pair{1552u, 1564u}, std::pair{1556u, 1576u}}) {
        (void)func_088CB668(game, self, a, b, &point, distance == 1552u ? at : float_at(game, self + distance));
        const float y = point.y + kLift;
        put(game, self + target, bits(point.x));
        put(game, self + target + 8u, bits(point.z));
        put_float(game, self + target + 4u, y);
    }
}

// func_088CB910(-, vec3 *from, vec4 *to): to = {from->x, from->y, from->z, 1.0f}.
GT_FUNCTION(0x088CB910u, func_088CB910, Void, (Game &game, Ptr<Object_088CB910>, Ptr<Object_088CB910_1> from, Ptr<Object_088CB910_2> to)) {
    const u32 x = from->f0;
    const u32 y = from->f4;
    const u32 z = from->f8;
    to->fC = 0x3F800000u;  // 1.0f
    to->f0 = x;
    to->f4 = y;
    to->f8 = z;
}

// func_088CB938 / func_088CB51C() -> &records[0] + 0x61C / + 0x628.
GT_FUNCTION(0x088CB938u, func_088CB938, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return func_088CB360(game, 0u) + 0x61Cu;
}

// func_088CB958(this, x, y): +0x8 = y; func_088CB34C(func_088CB360(i), x) for i in 0..3.
GT_FUNCTION(0x088CB958u, func_088CB958, Void, (Game &game, Ptr<Object_088CB414> self, u32 x, u32 result_edd4)) {
    self->f8 = result_edd4;
    GT_FRAME(0x10u);
    for (u32 i = 0u; i < 4u; ++i) (void)func_088CB34C(game, func_088CB360(game, i), x);
}

// Resets two record tables of the object at a0: word +0x2C = -1; 36 records of 0x28 bytes from +0x30 (words +8..+0x1C
// zeroed, then the record's words +0x50, +0x54 and +0x58 zeroed); then 36 records of 0x24 bytes from +0x64C (words -0xC..+8
// zeroed, float 1.0 at +0x65C, words +0x658 and +0x660 zeroed); word +0x63C = 0.
GT_FUNCTION(0x088CBBC8u, func_088CBBC8, Void, (Game &game, Ptr<Object_088CBBC8> self)) {
    float kept_f0 = 0.0f;
    self->f2C = 0xFFFFFFFFu;
    u32 record = self;
    u32 slot = self + 0x30u;
    for (u32 n = 0u; n != 36u; ++n) {
        for (u32 off = 8u; off <= 0x1Cu; off += 4u) put(game, slot + off, 0u);
        slot += 0x28u;
        put(game, record + 0x50u, 0u);
        put(game, record + 0x54u, 0u);
        put(game, record + 0x58u, 0u);
        record += 0x28u;
    }
    kept_f0 = std::bit_cast<float>(0x3F800000u);
    record = self;
    Ptr<Object_088CBBC8_slot2> slot2 = address_of(self->f64C);
    for (u32 n = 0u; n != 36u; ++n) {
        put(game, slot2 - 0xCu, 0u);
        put(game, slot2 - 8u, 0u);
        put(game, slot2 - 4u, 0u);
        slot2->f0 = 0u;
        slot2->f4 = 0u;
        slot2->f8 = 0u;
        ++slot2;
        put_float(game, record + 0x65Cu, kept_f0);
        put(game, record + 0x660u, 0u);
        put(game, record + 0x658u, 0u);
        record += 0x24u;
    }
    self->f63C = 0u;
}

// 0x088CBC70: a two-way entry point on (a0, a1). (1, 0xFFFF) initialises the four 0xB60-byte blocks at 0x08CE6E10; they
// hold a table at +0x38 (0x24 records of 9 zeroed words) and one at +0x640 (0x24 records of six zeroed words, a 1.0 and a
// zero); (0, 0xFFFF) tears the same four blocks down. Every other combination only answers 0xFFFF (the init path 0x08CE9B90).
GT_FUNCTION(0x088CBC70u, func_088CBC70, Word, (Game &game, u32 selector, u32 code)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    if (selector == 1u) {
        if (code != 0xFFFFu) {
            return 0xFFFFu;
        }
        for (u32 block = 0; block < 4u; ++block) {
            const Ptr<Object_088CBC70_base> base = data_08CE6E10 + 0xB60u * block;
            const Ptr<Object_088CBC70_words> words = data_08CE6E38 + 0xB60u * block;
            func_08B28DCC(game, address_of(base->f0));
            words->f0 = 0u;
            words->f4 = 0xFFFFFFFFu;
            words->f8 = 0xFFFFFFFFu;
            words->f5D8 = 2u;
            words->f5DC = float_of(0x3ECCCCCDu);
            words->f5CC = 0u;
            words->f5D4 = 0u;
            words->f5C8 = 0u;
            words->f5D0 = 0u;
            words->f5E0 = 4.0f;
            words->f5E4 = 0u;
            words->f5E8 = 0u;
            words->f60C = 0u;
            words->f60D = 0u;
            words->f610 = 0u;
            words->f614 = 0u;
            for (u32 i = 0; i < 0x24u; ++i) {
                const u32 at = base + 0x28u * i;
                put(game, at + 0x38u, 0u);
                put(game, at + 0x3Cu, 0u);
                put(game, at + 0x40u, 0u);
                put(game, at + 0x44u, 0u);
                put(game, at + 0x48u, 0u);
                put(game, at + 0x4Cu, 0u);
                put(game, at + 0x50u, 0u);
                put(game, at + 0x54u, 0u);
                put(game, at + 0x58u, 0u);
            }
            for (u32 i = 0; i < 0x24u; ++i) {
                base->f640[i].f0 = 0u;
                base->f640[i].f4 = 0u;
                base->f640[i].f8 = 0u;
                base->f640[i].fC = 0u;
                base->f640[i].f10 = 0u;
                base->f640[i].f14 = 0u;
                base->f640[i].f1C = 1.0f;
                base->f640[i].f20 = 0u;
                base->f640[i].f18 = 0u;
            }
        }
        return table_08CE9B90;
    }
    if (selector != 0u) {
        return 0xFFFFu;
    }
    if (code != 0xFFFFu) {
        return 0xFFFFu;
    }
    result = 0xFFFFu;
    for (u32 block = 0; block < 4u; ++block) {
        const Ptr<Object_088CBBC8> base = data_08CE9030 - 0xB60u * block;
        func_088CBBC8(game, base);
        result = func_08B28DC4(game, base);
    }
    return result;
}

// func_088CBE6C(): func_088CBBC8(func_088CB360(i)) for i in 0..3.
GT_FUNCTION(0x088CBE6Cu, func_088CBE6C, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (u32 i = 0u; i < 4u; ++i) (void)func_088CBBC8(game, func_088CB360(game, i));
}

// func_088CBEB0(this): wraps the angles +0x5E0, +0x5E4, +0x5E8 into [0, period) — period from the virtual
// +0x14 of +0x63C — and the steps +0x5D8, +0x5DC into [0, 36).
GT_FUNCTION(0x088CBEB0u, func_088CBEB0, Void, (Game &game, Ptr<Object_088CB668> self)) {
    float period;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088CB668_state> source = self->f63C;
        period = call_pointer(game, source->f0->f14, {source}).f0;
    }
    for (const u32 offset : {1504u, 1508u, 1512u}) {
        float angle = float_at(game, self + offset);
        if (period <= angle) {
            angle = angle - period;
            put_float(game, self + offset, angle);
        }
        if (angle < 0.0f) put_float(game, self + offset, period + angle);
    }
    for (const u32 offset : {1496u, 1500u}) {
        auto step = static_cast<s32>(word(game, self + offset));
        if (step >= 36) {
            step -= 36;
            put(game, self + offset, static_cast<u32>(step));
        }
        if (step < 0) put(game, self + offset, static_cast<u32>(step + 36));
    }
}

// func_088CBFD4(): the address of a function-local static object (0x08CE9BA0) built on first use: the guard byte at 0x08CE9B98 is tested; when 0 and func_08B6441C(guard) lets this caller build it, the object gets
// vtable 0x08CC34D8 (stored in the delay slot of the release), words +4, +0xC, +0x10 = 0 and +0x14 = -1, func_08B64494(guard, object) releases the guard, and func_08B77B1C(0x088CC95C) registers the
// destructor. v0 = the object's address.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the guard byte already set and func_08B6441C answering 0 (both land on the epilogue with v0 = the object's address): the compared cases always build.
GT_FUNCTION(0x088CBFD4u, func_088CBFD4, Word, (Game &game)) {
    constexpr Ptr<s8> guard = table_08CE9B98;
    constexpr Ptr<Object_088CB414> object = &g_08CE9BA0;
    GT_FRAME(0x10u);
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        object->f14 = 0xFFFFFFFFu;
        object->f4 = 0u;
        object->fC = 0u;
        object->f10 = 0u;
        object->f0 = methods_08CC34D8;
        func_08B64494(game, pointer_cast<Object_08B64494>(guard));
        func_08B77B1C(game, 0x088CC95Cu);
    }
    return object;
}

} // namespace gt::game
