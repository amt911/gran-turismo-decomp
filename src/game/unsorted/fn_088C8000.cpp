// Functions from 088C8000 on, in address order.
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// a0 = a scene object, a1 = an argument object. Returns 0 while a0+4 or the byte at a0+8 is zero, or when a0+0 is
// zero; a negative signed a0+0xC is returned as is. Otherwise sets up the graphics state, calls 0x08AF6CE0 with the
// entry for index = a0+0xC, runs the two 0x088C7948 passes once when a0+0xC4 >= 0, the 0x088C8130 branch when
// a0+0x148 < 0, and the 0x088C7D50 branch when both floats are non-negative. Ends in the tail jump to 0x08AFBEF4.
GT_FUNCTION(0x088C8330u, func_088C8330, Word, (Game &game, u32 self, u32 argument)) {
    Frame frame(game, 0x10u);
    if (word(game, self + 0x04u) == 0u) return 0u;
    if (u8_at(game, self + 0x08u) == 0u) return 0u;
    if (word(game, self) == 0u) return 0u;
    const u32 index = word(game, self + 0x0Cu);
    if (static_cast<s32>(index) < 0) return index;
    func_08B5711C(game, 0x481u);
    func_08B58874(game, 0x6Fu);
    func_08B5877C(game, 6u, 0.05f);
    func_08B54FB8(game, 0x6Au);
    func_08B54FB8(game, 0x64u);
    func_08B54FB8(game, 0x78u);
    func_08B58874(game, 0x8002u);
    func_08B58874(game, 0x70u);
    func_08B54FB8(game, 0x6Cu);
    func_08B58A74(game, 0u);
    func_08B58AD0(game, 1u, 1u, 1u, 1u);
    func_08B54FB8(game, 0x6Du);
    func_08B55AAC(game, 0u, 1u);
    func_08B55AAC(game, 2u, 0x8000u);
    func_08B55AAC(game, 1u, 0u);
    func_08B55AAC(game, 5u, 1u);
    func_08B55AAC(game, 6u, 1u);
    func_08B55AAC(game, 4u, 1u);
    func_08B55AAC(game, 3u, 1u);
    func_08B55B90(game);
    func_08B584D0(game, 0x400u, 0x302u, 0x303u);
    func_08B58874(game, 2u);
    const u32 current = word(game, self + 0x0Cu);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 0x18u);
    const u32 entry = (((current << 2) + (current << 4)) - current) << 3;
    func_08AF6CE0(game, entries + entry);
    float value = float_at(game, self + 0xC4u);
    if (0.0f <= value) {
        func_088C7948(game, self, self + 0x44u, 1u);
        func_088C7948(game, self, self + 0x84u, 0u);
        value = float_at(game, self + 0xC4u);
    }
    if (0.0f <= value && float_at(game, self + 0x148u) < 0.0f) {
        func_08B54FB8(game, 2u);
        func_088C8130(game, self, argument);
    }
    func_08B584D0(game, 0x400u, 0x302u, 0x303u);
    if (0.0f <= float_at(game, self + 0xC4u) && 0.0f <= float_at(game, self + 0x148u)) {
        func_08B54FB8(game, 2u);
        func_088C7D50(game, self, argument, 0.3f);
    }
    func_08B54FB8(game, 0x8002u);
    func_08B58A74(game, 1u);
    func_08B58874(game, 0x6Au);
    frame.close();
    return func_08AFBEF4(game);
}

GT_FUNCTION(0x088C85C0u, func_088C85C0, Word, (Game &game, u32, u32 a1)) {
    u32 kept_v1 = 0u;
    constexpr u32 kTarget30D4 = 0x08CE30D4u;
    constexpr u32 kGuardD208 = 0x08CDD208u;
      // the original's lui, shared by both addresses
    kept_v1 = word(game, kGuardD208);
    if (kept_v1 != 0u) return func_088C8330(game, kTarget30D4, a1);
    return kTarget30D4 & 0xFFFF0000u;
}

// 0x088C85E4(self, out, mode; f12 = angle): reads two vectors through 0x088D32E0 (the kind chosen by two query calls),
// builds an orthonormal basis with the float-vector helpers, and transforms the four rows of `out` by it. A null id
// query clears self[8] and answers 0.
GT_FUNCTION(0x088C85E4u, func_088C85E4, Void, (Game &game, u32 self, u32 out, u32 mode_arg, float angle)) {
    const auto handle = [&] { return word(game, self + 4u); };  // read again for each call
    Frame frame(game, 0x100u);
    if (func_088D2C30(game, handle(), 0x6u) == 0u) {
        put8(game, self + 8u, 0u);
        return;
    }
    u32 masked = mode_arg & 0xFFu;
    u32 kind;
    u32 mode;
    if (masked != 0u) {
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
    func_088D32E0(game, frame.at(0xCu), handle(), kind, angle);
    const float a0 = float_at(game, frame.at(0xCu));
    const float a1 = float_at(game, frame.at(0x10u));
    const float a2 = float_at(game, frame.at(0x14u));
    put_float(game, frame.at(0x28u), a0);
    put_float(game, frame.at(0x2Cu), a1);
    put_float(game, frame.at(0x30u), a2);
    put_float(game, frame.at(0x34u), 1.0f);
    func_088D32E0(game, frame.at(0u), handle(), kind, angle + 1.0f);
    const float b0 = float_at(game, frame.at(0u));
    const float b1 = float_at(game, frame.at(4u));
    const float b2 = float_at(game, frame.at(8u));
    put_float(game, frame.at(0x18u), float_at(game, frame.at(0x28u)));
    put_float(game, frame.at(0x1Cu), float_at(game, frame.at(0x2Cu)));
    put_float(game, frame.at(0x20u), float_at(game, frame.at(0x30u)));
    put_float(game, frame.at(0x24u), 1.0f);
    put_float(game, frame.at(0x38u), b0);
    put_float(game, frame.at(0x3Cu), b1);
    put_float(game, frame.at(0x40u), b2);
    put_float(game, frame.at(0x34u), 1.0f);
    put_float(game, frame.at(0x44u), 1.0f);
    put_float(game, frame.at(0xCu), b0);
    put_float(game, frame.at(0x10u), b1);
    put_float(game, frame.at(0x14u), b2);
    put_float(game, frame.at(0x58u), 0.0f);
    put_float(game, frame.at(0x5Cu), 1.0f);
    put_float(game, frame.at(0x60u), 0.0f);
    put_float(game, frame.at(0x64u), 0.0f);
    func_08B4A8D4(game, frame.at(0x18u), frame.at(0x18u), frame.at(0x38u));
    const float c0 = float_at(game, frame.at(0x18u));
    const float c1 = float_at(game, frame.at(0x1Cu));
    const float c2 = float_at(game, frame.at(0x20u));
    put_float(game, frame.at(0x34u), 1.0f);
    put_float(game, frame.at(0x48u), c0);
    put_float(game, frame.at(0x4Cu), c1);
    put_float(game, frame.at(0x50u), c2);
    put_float(game, frame.at(0x54u), 0.0f);
    const float first = func_08B4A744(game, frame.at(0x48u));
    func_08B4A6A0(game, frame.at(0x48u), 1.0f / std::sqrt(first));
    put_float(game, frame.at(0x64u), 0.0f);
    const float second = func_08B4A744(game, frame.at(0x58u));
    func_08B4A6A0(game, frame.at(0x58u), 1.0f / std::sqrt(second));
    func_08B4A82C(game, frame.at(0x78u), frame.at(0x58u), frame.at(0x48u));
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
    put_float(game, frame.at(0xB0u), float_at(game, frame.at(0x48u)));
    put_float(game, frame.at(0xB4u), float_at(game, frame.at(0x4Cu)));
    put_float(game, frame.at(0xB8u), float_at(game, frame.at(0x50u)));
    put_float(game, frame.at(0xBCu), float_at(game, frame.at(0x54u)));
    put_float(game, frame.at(0xC0u), float_at(game, frame.at(0x28u)));
    put_float(game, frame.at(0xC4u), float_at(game, frame.at(0x2Cu)));
    put_float(game, frame.at(0xC8u), float_at(game, frame.at(0x30u)));
    put_float(game, frame.at(0xCCu), float_at(game, frame.at(0x34u)));
    // movn s2, s2 ^ 1, (s3 < 2): a small mode flips the choice taken from the argument.
      // left in v0 to the end: func_08B4A774 does not touch it (no caller reads it)
    if (mode < 2u) masked ^= 1u;
    const float sign = masked != 0u ? 1.5f : -1.5f;
    put_float(game, out + 0x00u, 0.0f);
    put_float(game, out + 0x04u, 1.0f);
    put_float(game, out + 0x08u, 0.0f);
    put_float(game, out + 0x0Cu, 1.0f);
    put_float(game, out + 0x10u, sign);
    put_float(game, out + 0x14u, 1.0f);
    put_float(game, out + 0x18u, 0.0f);
    put_float(game, out + 0x1Cu, 1.0f);
    put_float(game, out + 0x20u, sign);
    put_float(game, out + 0x24u, 2.5f);
    put_float(game, out + 0x28u, 0.0f);
    put_float(game, out + 0x2Cu, 1.0f);
    put_float(game, out + 0x30u, 0.0f);
    put_float(game, out + 0x34u, 2.5f);
    put_float(game, out + 0x38u, 0.0f);
    put_float(game, out + 0x3Cu, 1.0f);
    func_08B4A774(game, out, frame.at(0x90u), out);
    func_08B4A774(game, out + 0x10u, frame.at(0x90u), out + 0x10u);
    func_08B4A774(game, out + 0x20u, frame.at(0x90u), out + 0x20u);
    func_08B4A774(game, out + 0x30u, frame.at(0x90u), out + 0x30u);
}

// Sets a global pointer and returns it.
GT_FUNCTION(0x088C8940u, func_088C8940, Word, (Game &game)) {
    put(game, 0x08CE3BB8u, 0x08CBF518u);
    return 0x08CBF518u;
}

// Static object setup: writes its vtable and jumps to the registration.
GT_FUNCTION(0x088C8954u, func_088C8954, Word, (Game &game)) {
    put(game, 0x08CE3BC0u, 0x08CC1730u);
    return func_08AF20E8(game, 0x08CE3BC0u);
}

// Samples two edges of the ground from distance x to a little further: picks the surface kind of each edge, then stores 20 pairs of
// points snapped to the ground, 24 bytes each, at self + 0x8E4.
GT_FUNCTION(0x088C9088u, func_088C9088, Void, (Game &game, u32 self, float x)) {
    Frame frame(game, 0xD0u);
    const auto copy_vector = [&](u32 to, u32 from) {
        const u32 first = word(game, from);
        const u32 second = word(game, from + 4u);
        const u32 third = word(game, from + 8u);
        put(game, to, first);
        put(game, to + 4u, second);
        put(game, to + 8u, third);
    };

    u32 first_kind = 9u;
    if (func_088D2C30(game, word(game, self + 4u), 9u) == 0u)
        first_kind = func_088D2C30(game, word(game, self + 4u), 2u) != 0u ? 2u : 6u;
    u32 second_kind = 8u;
    if (func_088D2C30(game, word(game, self + 4u), 8u) == 0u)
        second_kind = func_088D2C30(game, word(game, self + 4u), 1u) != 0u ? 1u : 6u;

    const float x_far = x + float_of(0x3F99999Au);
    func_088D32E0(game, frame.at(0x18u), word(game, self + 4u), first_kind, x);
    func_088D32E0(game, frame.at(0x24u), word(game, self + 4u), first_kind, x_far);
    func_088D32E0(game, frame.at(0x30u), word(game, self + 4u), second_kind, x);
    func_088D32E0(game, frame.at(0x3Cu), word(game, self + 4u), second_kind, x_far);

    copy_vector(frame.at(0x48u), frame.at(0x30u));
    func_08B4AA68(game, frame.at(0x48u), frame.at(0x48u), frame.at(0x18u));
    copy_vector(frame.at(0x54u), frame.at(0x3Cu));
    func_08B4AA68(game, frame.at(0x54u), frame.at(0x54u), frame.at(0x24u));

    const float near_length = std::sqrt(func_08B4A720(game, frame.at(0x48u)));
    const float far_length = std::sqrt(func_08B4A720(game, frame.at(0x54u)));
    const float near_step = near_length / 20.0f;
    const float far_step = far_length / 20.0f;
    func_08B4A5E8(game, frame.at(0x48u), 1.0f / std::sqrt(func_08B4A720(game, frame.at(0x48u))));
    func_08B4A5E8(game, frame.at(0x54u), 1.0f / std::sqrt(func_08B4A720(game, frame.at(0x54u))));

    for (s32 i = 0; i != 20; ++i) {
        const float index = static_cast<float>(i);
        float near_distance = psp_mul(near_step, index);
        float far_distance = psp_mul(far_step, index);
        if (near_length < near_distance) near_distance = near_length;
        if (far_length < far_distance) far_distance = far_length;

        copy_vector(frame.at(0xCu), frame.at(0x48u));
        func_08B4A5E8(game, frame.at(0xCu), near_distance);
        copy_vector(frame.at(0x60u), frame.at(0x18u));
        func_08B4AA34(game, frame.at(0x60u), frame.at(0x60u), frame.at(0xCu));

        copy_vector(frame.at(0u), frame.at(0x54u));
        func_08B4A5E8(game, frame.at(0u), far_distance);
        copy_vector(frame.at(0x6Cu), frame.at(0x24u));
        func_08B4AA34(game, frame.at(0x6Cu), frame.at(0x6Cu), frame.at(0u));

        func_088C896C(game, self, frame.at(0x60u));
        func_088C896C(game, self, frame.at(0x6Cu));

        const u32 out = self + 0x8E4u + static_cast<u32>(i) * 24u;
        copy_vector(out, frame.at(0x60u));
        copy_vector(out + 12u, frame.at(0x6Cu));
    }
}

GT_FUNCTION(0x088C95C4u, func_088C95C4, Void, (Game &game, u32, u32 a1, u32 a2)) {
    func_088C9544(game, 0x08CE30D4u, a1, a2);
}

// 0x088C95D0: initialises the container at a0 (flag at +8, the two counts from a1 / a2, -1 sentinels); v0 = -1.
GT_FUNCTION(0x088C95D0u, func_088C95D0, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put8(game, self + 8u, 1u);
    put(game, self + 0x10u, a1);
    put(game, self + 0xCu, a2);
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 0x30u, 0xFFFFFFFFu);
    put(game, self + 0x34u, 0xFFFFFFFFu);
    put(game, self + 0x28u, 0u);
}

// 0x088C9600: clears the container at a0 and writes -1 into its sentinel fields; v0 = -1.
GT_FUNCTION(0x088C9600u, func_088C9600, Void, (Game &game, u32 self)) {
    put(game, self + 0x24u, 0xFFFFFFFFu);
    put8(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0xFFFFFFFFu);
    put(game, self + 0x20u, 0xFFFFFFFFu);
}

// func_08808550 with other constants:
GT_FUNCTION(0x088C9774u, func_088C9774, Word, (Game &game)) {
    put(game, 0x08CE6DE0u, 0u);
    return ((0x08CE6DE0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x088C9780u, func_088C9780, Void, (Game &game)) {
    func_088C9600(game, 0x08CE3BD0u);
}

// Flips a global toggle at 0x08CE6DE0 between 0 and 1; returns the new value.
GT_FUNCTION(0x088C978Cu, func_088C978C, Word, (Game &game)) {
    const u32 old = word(game, 0x08CE6DE0u);
    const u32 next = 1u - old;
    put(game, 0x08CE6DE0u, next);
    return next;
}

GT_FUNCTION(0x088C97B4u, func_088C97B4, Word, (Game &game)) {
    return word(game, 0x08CE6DE0u) != 0u ? 1u : 0u;
}

// func_088C97C4(_, v): the global 0x08CE3BE4 = v; func_088C97A4(_, _, v): the global 0x08CE6DE0 = the byte v.
GT_FUNCTION(0x088C97C4u, func_088C97C4, Void, (Game &game, u32, u32 a1)) {
    put(game, 0x08CE3BE4u, a1);
}

GT_FUNCTION(0x088C97D0u, func_088C97D0, Void, (Game &game, u32, u32 a1)) {
    func_088C9630(game, 0x08CE3BD0u, a1);
}

// Static constructor / destructor of one global object (a0: construct, a1: priority).
GT_FUNCTION(0x088C97DCu, func_088C97DC, Word, (Game &game, u32 construct, u32 priority)) {
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        Frame frame(game, 0x10u);
        const u32 state = 0x08CE3BD0u;
        put(game, state + 0x24u, 0xFFFFFFFFu);
        put(game, state + 4u, 0xFFFFFFFFu);
        put(game, state + 0x1Cu, 0xFFFFFFFFu);
        put(game, state + 0x20u, 0xFFFFFFFFu);
        put(game, state + 0x30u, 0xFFFFFFFFu);
        put(game, state + 0x34u, 0xFFFFFFFFu);
        put8(game, state + 8u, 0u);
        put(game, state + 0xCu, 0u);
        put(game, state + 0x10u, 0u);
        put(game, state + 0x14u, 0u);
        put(game, state + 0x18u, 0u);
        put(game, state + 0x28u, 0u);
        put(game, state, 0xFFFFFFFFu);
        func_08B28DCC(game, 0x08CE3C08u);
        // The original then spins in an empty delay loop, which leaves these values.
        return 0xFFFFFFFFu;
    }
    if (construct != 0u) {
        return 0xFFFFu;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    return func_08B28DC4(game, 0x08CE3C08u);
}

// 0x088C98F0: same as 0x088C7920 — copies the 3-float vector at source into dest and sets dest.w = 1.0f (f0 = 1.0f).
GT_FUNCTION(0x088C98F0u, func_088C98F0, Void, (Game &game, u32 source, u32 dest)) {
    float kept_f0 = 0.0f;
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    kept_f0 = 1.0f;
    put(game, dest + 0xCu, bits_of(kept_f0));
    put(game, dest, bits_of(x));
    put(game, dest + 4u, bits_of(y));
    put(game, dest + 8u, bits_of(z));
}

// Graphics pass of the object (self) with context: sets up the render state, draws each of its stages with two images and,
// if the index at +0x24 is not negative, an extra layer. Does nothing while the object is not ready.
GT_FUNCTION(0x088C9F48u, func_088C9F48, Word, (Game &game, u32 self, u32 context)) {
    Frame frame(game, 0x30u);
    s32 extra_index = 0;
    if (word(game, self + 0xCu) == 0u || word(game, self + 0x10u) == 0u) return 0u;
    const u32 ready = word(game, self + 0x14u);
    if (ready == 0u) return 0u;
    const u32 resources = word(game, self + 0x18u);
    if (resources == 0u) return ready;
    const s32 first_image = s32_at(game, self + 0x1Cu);
    if (first_image < 0) return static_cast<u32>(first_image);
    const s32 second_image = s32_at(game, self + 0x20u);
    if (second_image < 0) return static_cast<u32>(second_image);
    if (func_08AF6D14(game, resources) == 0u) return 0u;

    func_08B5711C(game, 0x481u);
    func_08B58874(game, 0x6Fu);
    func_08B5877C(game, 6u, float_of(0x3D4CCCCDu));
    func_08B54FB8(game, 0x6Au);
    func_08B54FB8(game, 0x64u);
    func_08B54FB8(game, 0x78u);
    func_08B58874(game, 0x8002u);
    func_08B58874(game, 0x70u);
    func_08B54FB8(game, 0x6Cu);
    func_08B58A74(game, 0u);
    func_08B58AD0(game, 1u, 1u, 1u, 1u);
    func_08B55AAC(game, 0u, 1u);
    func_08B55AAC(game, 2u, 0x8000u);
    func_08B55AAC(game, 1u, 0u);
    func_08B55AAC(game, 5u, 1u);
    func_08B55AAC(game, 6u, 1u);
    func_08B55AAC(game, 4u, 1u);
    func_08B55AAC(game, 3u, 1u);
    func_08B55B90(game);
    func_08B584D0(game, 0x400u, 0x302u, 0x303u);
    func_08B58874(game, 2u);

    for (s32 index = 0; index < s32_at(game, self + 0x28u); ++index) {
        const u32 stage = self + static_cast<u32>(index) * 0x108u;
        const u32 first = word(game, self + 0x1Cu);
        const u32 first_owner = word(game, self + 0x18u);
        const u32 first_array = word(game, first_owner + 0x18u);
        func_08AF6CE0(game, first_array + first * 152u);
        func_088C9918(game, self, stage + 0x60u, 0u);
        func_088C9918(game, self, stage + 0xA0u, 1u);
        const u32 second = word(game, self + 0x20u);
        const u32 second_owner = word(game, self + 0x18u);
        const u32 second_array = word(game, second_owner + 0x18u);
        func_08AF6CE0(game, second_array + second * 152u);
        func_088C9918(game, self, stage + 0xE0u, 0u);
        func_088C9918(game, self, stage + 0x120u, 1u);
    }

    extra_index = s32_at(game, self + 0x24u);
    if (extra_index >= 0) {
        const u32 array = word(game, word(game, self + 0x18u) + 0x18u);
        func_08AF6CE0(game, array + static_cast<u32>(extra_index) * 152u);
        func_08B584D0(game, 0x400u, 0x302u, 1u);
        func_088C9C08(game, self, context);
        func_08B54FB8(game, 0x8002u);
        func_08B58A74(game, 1u);
        func_08B58874(game, 0x6Du);
    }
    frame.close();
    if (extra_index >= 0) return func_08B58874(game, 0x6Au);
    return func_08AFBEF4(game);
}

// func_088CA28C / func_088C85C0(): a global object's update, when its guard word is set.
GT_FUNCTION(0x088CA28Cu, func_088CA28C, Word, (Game &game, u32, u32 a1)) {
    u32 kept_v1 = 0u;
    constexpr u32 kTarget3BD0 = 0x08CE3BD0u;
    constexpr u32 kGuard6DE0 = 0x08CE6DE0u;
      // the original's lui, shared by both addresses
    kept_v1 = word(game, kGuard6DE0);
    if (kept_v1 != 0u) return func_088C9F48(game, kTarget3BD0, a1);
    return kTarget3BD0 & 0xFFFF0000u;
}

// Tail calls with a global's address in a0: func_088CA2B0 (0x08CE3BD0 -> func_088C95D0), func_088C9780 (0x08CE3BD0 ->
// func_088C9600), func_088C95C4 (0x08CE30D4 -> func_088C9544), func_088C78B4 (0x08CE30D4 -> func_088C7834).
GT_FUNCTION(0x088CA2B0u, func_088CA2B0, Void, (Game &game, u32, u32 a1, u32 a2)) {
    func_088C95D0(game, 0x08CE3BD0u, a1, a2);
}

GT_FUNCTION(0x088CA548u, func_088CA548, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = static_cast<u32>(s8_at(game, 0x08CE6DF0u));
    if (kept_v1 == 0u) {
        Frame frame(game, 0x10u);
        if (static_cast<u32>(func_08B6441C(game, 0x08CE6DF0u)) != 0u) {
            if (false) put8(game, 0x08CE6DF8u + 0x4u, static_cast<u8>(0u));
            else put(game, 0x08CE6DF8u + 0x4u, 0u);
            put(game, 0x08CE6DF8u, 0x08CC3488u);
            (void)func_08B64494(game, 0x08CE6DF0u);
            (void)func_08B77B1C(game, 0x088CA654u);
        }
    }
    return 0x08CE6DF8u;
}

GT_FUNCTION(0x088CA5BCu, func_088CA5BC, Void, (Game &game, u32 self, u32 arg)) {
    {
        Frame frame(game, 0x20u);
        if (s8_at(game, 0x08CE6DE8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08CE6DE8u)) != 0u) {
            put(game, 0x08CE6E00u, 0x08CC34B8u);
            (void)func_08B64494(game, 0x08CE6DE8u);
            (void)func_08B77B1C(game, 0x088CA668u);
        }
        func_088C97D0(game, self, word(game, arg + 0x1Cu));
    }
    func_08AF1DC8(game, word(game, arg + 0x4u), 0x08CE6E00u, 0x10000u);
}

// func_088C8940 with other constants:
GT_FUNCTION(0x088CA654u, func_088CA654, Word, (Game &game)) {
    put(game, 0x08CE6DF8u, 0x08CBF518u);
    return 0x08CBF518u;
}

// func_088C8954 with other constants:
GT_FUNCTION(0x088CA668u, func_088CA668, Word, (Game &game)) {
    put(game, 0x08CE6E00u, 0x08CC1730u);
    return func_08AF20E8(game, 0x08CE6E00u);
}

// Basis/sampling step for the object at self+0xC: picks a mode and variant through virtual slot 0x18 according to the
// flag byte, samples twice with func_088CA2BC and twice with func_088C969C, builds an orthonormal matrix from frame
// vectors and transforms the four 16-byte output vectors through it. scale is f12.
GT_FUNCTION(0x088CA740u, func_088CA740, Void, (Game &game, u32 self, u32 out, u32 flag, float scale)) {
    flag &= 0xFFu;
    Frame frame(game, 0xF0u);
    const u32 vec_a = frame.at(0x10u);
    const u32 vec_b = frame.at(0x40u);
    const u32 vec_c = frame.at(0x20u);
    u32 mode;
    u32 variant;
    if (flag != 0u) {
        const u32 object = word(game, self + 0xCu);
        if (call_virtual(game, object, 0x18u, {object, 9u}).v0 != 0u) {
            mode = 9u;
            variant = 8u;
        } else if (call_virtual(game, word(game, self + 0xCu), 0x18u, {word(game, self + 0xCu), 2u}).v0 != 0u) {
            mode = 2u;
            variant = 1u;
        } else {
            mode = 6u;
            variant = 5u;
        }
    } else {
        const u32 object = word(game, self + 0xCu);
        if (call_virtual(game, object, 0x18u, {object, 8u}).v0 != 0u) {
            mode = 8u;
            variant = 7u;
        } else if (call_virtual(game, word(game, self + 0xCu), 0x18u, {word(game, self + 0xCu), 1u}).v0 != 0u) {
            mode = 1u;
            variant = 0u;
        } else {
            mode = 6u;
            variant = 5u;
        }
    }
    u32 low = word(game, self + 0x30u);
    u32 high = word(game, self + 0x34u);
    u64 sampled = func_088CA2BC(game, self, mode, low, high, vec_a, vec_b, 0.0f, scale);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    put(game, self + 0x30u, low);
    put(game, self + 0x34u, high);
    sampled = func_088CA2BC(game, self, mode, low, high, vec_c, 0u, 0.0f, scale + 1.0f);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    put(game, self + 0x30u, low);
    put(game, self + 0x34u, high);
    sampled = func_088C969C(game, self, mode, low, high, vec_a);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    put(game, self + 0x30u, low);
    put(game, self + 0x34u, high);
    sampled = func_088C969C(game, self, mode, low, high, vec_c);
    low = static_cast<u32>(sampled);
    high = static_cast<u32>(sampled >> 32);
    put(game, self + 0x30u, low);
    put(game, self + 0x34u, high);
    put_float(game, frame.at(0x00u), float_at(game, vec_a));
    put_float(game, frame.at(0x04u), float_at(game, vec_a + 4u));
    put_float(game, frame.at(0x08u), float_at(game, vec_a + 8u));
    put_float(game, frame.at(0x0Cu), 1.0f);
    put_float(game, frame.at(0x1Cu), 1.0f);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put(game, frame.at(0x4Cu), 0u);
    func_08B4A8D4(game, frame.at(0u), frame.at(0u), vec_c);
    put_float(game, frame.at(0x1Cu), 1.0f);
    put_float(game, frame.at(0x30u), float_at(game, frame.at(0x00u)));
    put_float(game, frame.at(0x34u), float_at(game, frame.at(0x04u)));
    put_float(game, frame.at(0x38u), float_at(game, frame.at(0x08u)));
    put(game, frame.at(0x3Cu), 0u);
    const float length_a = std::sqrt(func_08B4A744(game, frame.at(0x30u)));
    func_08B4A6A0(game, frame.at(0x30u), 1.0f / length_a);
    put(game, frame.at(0x4Cu), 0u);
    const float length_b = std::sqrt(func_08B4A744(game, vec_b));
    func_08B4A6A0(game, vec_b, 1.0f / length_b);
    func_08B4A82C(game, frame.at(0x60u), vec_b, frame.at(0x30u));
    put_float(game, frame.at(0x80u), float_at(game, vec_b));
    put_float(game, frame.at(0x84u), float_at(game, vec_b + 4u));
    put_float(game, frame.at(0x88u), float_at(game, vec_b + 8u));
    put_float(game, frame.at(0x8Cu), float_at(game, vec_b + 0xCu));
    put_float(game, frame.at(0x90u), float_at(game, frame.at(0x30u)));
    put_float(game, frame.at(0x94u), float_at(game, frame.at(0x34u)));
    put_float(game, frame.at(0x98u), float_at(game, frame.at(0x38u)));
    put_float(game, frame.at(0x9Cu), float_at(game, frame.at(0x3Cu)));
    put_float(game, frame.at(0xA0u), float_at(game, vec_a));
    put_float(game, frame.at(0xA4u), float_at(game, vec_a + 4u));
    put_float(game, frame.at(0xA8u), float_at(game, vec_a + 8u));
    put_float(game, frame.at(0xACu), float_at(game, vec_a + 0xCu));
    const float cross_x = float_at(game, frame.at(0x60u));
    const float cross_y = float_at(game, frame.at(0x64u));
    const float cross_z = float_at(game, frame.at(0x68u));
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
    const u32 second = out + 0x10u;
    const u32 third = out + 0x20u;
    const u32 fourth = out + 0x30u;
    if (flag != 0u) {
        put(game, out, 0u);
        put_float(game, out + 4u, 1.0f);
        put(game, out + 8u, 0u);
        put_float(game, out + 0xCu, 1.0f);
        put_float(game, second, 1.0f);
        put_float(game, second + 4u, 1.0f);
        put(game, second + 8u, 0u);
        put_float(game, second + 0xCu, 1.0f);
        put_float(game, third, 1.0f);
        put_float(game, third + 4u, two);
        put(game, third + 8u, 0u);
        put_float(game, third + 0xCu, 1.0f);
        put(game, fourth, 0u);
        put_float(game, fourth + 4u, two);
        put_float(game, fourth + 0xCu, 1.0f);
        put(game, fourth + 8u, 0u);
    } else {
        put(game, out, 0u);
        put_float(game, out + 4u, 1.0f);
        put(game, out + 8u, 0u);
        put_float(game, out + 0xCu, 1.0f);
        put_float(game, second, -1.0f);
        put_float(game, second + 4u, 1.0f);
        put(game, second + 8u, 0u);
        put_float(game, second + 0xCu, 1.0f);
        put_float(game, third, -1.0f);
        put_float(game, third + 4u, two);
        put(game, third + 8u, 0u);
        put_float(game, third + 0xCu, 1.0f);
        put(game, fourth, 0u);
        put_float(game, fourth + 4u, two);
        put(game, fourth + 8u, 0u);
        put_float(game, fourth + 0xCu, 1.0f);
    }
    func_08B4A774(game, out, frame.at(0x70u), out);
    func_08B4A774(game, second, frame.at(0x70u), second);
    func_08B4A774(game, third, frame.at(0x70u), third);
    func_08B4A774(game, fourth, frame.at(0x70u), fourth);
}

// func_088CA28C with other constants:
GT_FUNCTION(0x088CB320u, func_088CB320, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    constexpr u32 kTarget3BD0 = 0x08CE3BD0u;
    constexpr u32 kGuard6DE0 = 0x08CE6DE0u;
      // the original's lui, shared by both addresses
    kept_v1 = word(game, kGuard6DE0);
    if (kept_v1 != 0u) return func_088CB26C(game, kTarget3BD0);
    return kTarget3BD0 & 0xFFFF0000u;
}

GT_FUNCTION(0x088CB344u, func_088CB344, Word, (Game &game)) {
    return func_088CB320(game);
}

GT_FUNCTION(0x088CB34Cu, func_088CB34C, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 0x30u, 0xFFFFFFFFu);
    put(game, a0 + 0x63Cu, a1);
    put(game, a0 + 0x2Cu, 0xFFFFFFFFu);
}

// Clears four words of the state block.
GT_FUNCTION(0x088CB37Cu, func_088CB37C, Void, (Game &game)) {
    u32 address = 0x08CDD20Cu;
    do {
        put(game, address, 0u);
        address += 4u;
    } while (address != 0x08CDD21Cu);
}

// func_088CB3A4(): the flag +0x634 of the four entries func_088CB360 gives.
GT_FUNCTION(0x088CB3A4u, func_088CB3A4, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 i = 0u; i < 4u; ++i) put8(game, func_088CB360(game, i) + 1588u, 1u);
}

// Flips the flag of entry a1 (1 - value).
GT_FUNCTION(0x088CB3F0u, func_088CB3F0, DoubleWord, (Game &game, u32, u32 a1)) {
    u64 result = 0u;
    const u32 slot = a1 * 4u + 0x08CDD20Cu;
    const u32 old = word(game, slot);
    const u32 flipped = 1u - old;
    result = pair(flipped, old);
    put(game, slot, flipped);
    return result;
}

// func_088CB414(_, i, v): the word i of the table at 0x08CDD20C = the byte v.
GT_FUNCTION(0x088CB414u, func_088CB414, Void, (Game &game, u32, u32 a1, u32 a2)) {
    put(game, 0x08CDD20Cu + (a1 << 2), a2 & 255u);
}

// func_088CB430(-, i) -> whether the word i of the table at 0x08CDD20C is set.
GT_FUNCTION(0x088CB430u, func_088CB430, Word, (Game &game, u32, u32 a1)) {
    constexpr u32 kPresenceTable = 0x08CDD20Cu;
    return word(game, (a1 << 2) + kPresenceTable) != 0u ? 1u : 0u;
}

// func_088CB44C(this, v): +0xC = v.
GT_FUNCTION(0x088CB44Cu, func_088CB44C, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 12u, a1);
}

// 0x088CB454: func_088CB430(a0, 0) with a1 zeroed in the delay slot; v0 = sltu(zero, answer), a 0/1 flag.
GT_FUNCTION(0x088CB454u, func_088CB454, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_088CB430(game, 0u, 0u);
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088CB4C0u, func_088CB4C0, Word, (Game &game)) {
    return word(game, 0x08CE7410u);
}

GT_FUNCTION(0x088CB4CCu, func_088CB4CC, Void, (Game &game, float f0)) {
    put(game, 0x08CE7414u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x088CB4D8u, func_088CB4D8, Float, (Game &game)) {
    return float_at(game, 0x08CE7414u);
}

GT_FUNCTION(0x088CB4E4u, func_088CB4E4, Void, (Game &game, float f0)) {
    put(game, 0x08CE7418u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x088CB4F0u, func_088CB4F0, Float, (Game &game)) {
    return float_at(game, 0x08CE7418u);
}

// func_088CB4FC() -> the float at +0x60C of record 0 (func_088CB360(0)).
GT_FUNCTION(0x088CB4FCu, func_088CB4FC, Float, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 record = func_088CB360(game, 0u);
    return float_at(game, record + 0x60Cu);
}

GT_FUNCTION(0x088CB51Cu, func_088CB51C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_088CB360(game, 0u) + 0x628u;
}

// func_088CB7F0(this, a, source, b): with a source, its virtuals +0x10 / +0x14 / +0x18 give +0x60C, +0x610
// and +0x614 = +0x610 - the third; the points func_088CB668 gives for +0x610 and +0x614 go to +0x61C and
// +0x628, y raised by 1.4.
GT_FUNCTION(0x088CB7F0u, func_088CB7F0, Void, (Game &game, u32 self, u32 a, u32 source, u32 b)) {
    constexpr float kLift = 1.4f;
    if (source == 0u) return;
    Frame frame(game, 0x40u);
    const u32 point = frame.at(4u);
    // the first getter is called with the frame in a1 (the original sets it before the call)
    put_float(game, self + 1548u, call_address(game, word(game, word(game, source) + 16u), {source, frame.at(0u)}).f0);
    put_float(game, self + 1552u, call_address(game, word(game, word(game, source) + 20u), {source, frame.at(0u)}).f0);
    const float third = call_address(game, word(game, word(game, source) + 24u), {source, frame.at(0u)}).f0;
    const float at = float_at(game, self + 1552u);
    put_float(game, self + 1556u, at - third);
    for (const auto [distance, target] : {std::pair{1552u, 1564u}, std::pair{1556u, 1576u}}) {
        (void)func_088CB668(game, self, a, b, point, distance == 1552u ? at : float_at(game, self + distance));
        const float y = float_at(game, point + 4u) + kLift;
        put(game, self + target, word(game, point));
        put(game, self + target + 8u, word(game, point + 8u));
        put_float(game, self + target + 4u, y);
    }
}

// func_088CB910(-, vec3 *from, vec4 *to): to = {from->x, from->y, from->z, 1.0f}.
GT_FUNCTION(0x088CB910u, func_088CB910, Void, (Game &game, u32, u32 from, u32 to)) {
    const u32 x = word(game, from), y = word(game, from + 4u), z = word(game, from + 8u);
    put(game, to + 0xCu, 0x3F800000u);  // 1.0f
    put(game, to, x);
    put(game, to + 0x4u, y);
    put(game, to + 0x8u, z);
}

// func_088CB938 / func_088CB51C() -> &records[0] + 0x61C / + 0x628.
GT_FUNCTION(0x088CB938u, func_088CB938, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_088CB360(game, 0u) + 0x61Cu;
}

// func_088CB958(this, x, y): +0x8 = y; func_088CB34C(func_088CB360(i), x) for i in 0..3.
GT_FUNCTION(0x088CB958u, func_088CB958, Void, (Game &game, u32 self, u32 x, u32 a2)) {
    put(game, self + 8u, a2);
    Frame frame(game, 0x10u);
    for (u32 i = 0u; i < 4u; ++i) (void)func_088CB34C(game, func_088CB360(game, i), x);
}

// Resets two record tables of the object at a0: word +0x2C = -1; 36 records of 0x28 bytes from +0x30 (words +8..+0x1C
// zeroed, then the record's words +0x50, +0x54 and +0x58 zeroed); then 36 records of 0x24 bytes from +0x64C (words -0xC..+8
// zeroed, float 1.0 at +0x65C, words +0x658 and +0x660 zeroed); word +0x63C = 0.
GT_FUNCTION(0x088CBBC8u, func_088CBBC8, Void, (Game &game, u32 self)) {
    float kept_f0 = 0.0f;
    put(game, self + 0x2Cu, 0xFFFFFFFFu);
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
    u32 slot2 = self + 0x64Cu;
    for (u32 n = 0u; n != 36u; ++n) {
        put(game, slot2 - 0xCu, 0u);
        put(game, slot2 - 8u, 0u);
        put(game, slot2 - 4u, 0u);
        put(game, slot2, 0u);
        put(game, slot2 + 4u, 0u);
        put(game, slot2 + 8u, 0u);
        slot2 += 0x24u;
        put_float(game, record + 0x65Cu, kept_f0);
        put(game, record + 0x660u, 0u);
        put(game, record + 0x658u, 0u);
        record += 0x24u;
    }
    put(game, self + 0x63Cu, 0u);
}

// 0x088CBC70: a two-way entry point on (a0, a1). (1, 0xFFFF) initialises the four 0xB60-byte blocks at 0x08CE6E10; they
// hold a table at +0x38 (0x24 records of 9 zeroed words) and one at +0x640 (0x24 records of six zeroed words, a 1.0 and a
// zero); (0, 0xFFFF) tears the same four blocks down. Every other combination only answers 0xFFFF (the init path 0x08CE9B90).
GT_FUNCTION(0x088CBC70u, func_088CBC70, Word, (Game &game, u32 selector, u32 code)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    if (selector == 1u) {
        if (code != 0xFFFFu) {
            return 0xFFFFu;
        }
        for (u32 block = 0; block < 4u; ++block) {
            const u32 base = 0x08CE6E10u + 0xB60u * block;
            const u32 words = 0x08CE6E38u + 0xB60u * block;
            func_08B28DCC(game, base);
            put8(game, words, 0u);
            put(game, words + 4u, 0xFFFFFFFFu);
            put(game, words + 8u, 0xFFFFFFFFu);
            put(game, words + 0x5D8u, 2u);
            put_float(game, words + 0x5DCu, float_of(0x3ECCCCCDu));
            put(game, words + 0x5CCu, 0u);
            put(game, words + 0x5D4u, 0u);
            put(game, words + 0x5C8u, 0u);
            put(game, words + 0x5D0u, 0u);
            put_float(game, words + 0x5E0u, 4.0f);
            put(game, words + 0x5E4u, 0u);
            put(game, words + 0x5E8u, 0u);
            put8(game, words + 0x60Cu, 0u);
            put8(game, words + 0x60Du, 0u);
            put(game, words + 0x610u, 0u);
            put(game, words + 0x614u, 0u);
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
                const u32 at = base + 0x24u * i;
                put(game, at + 0x640u, 0u);
                put(game, at + 0x644u, 0u);
                put(game, at + 0x648u, 0u);
                put(game, at + 0x64Cu, 0u);
                put(game, at + 0x650u, 0u);
                put(game, at + 0x654u, 0u);
                put_float(game, at + 0x65Cu, 1.0f);
                put(game, at + 0x660u, 0u);
                put(game, at + 0x658u, 0u);
            }
        }
        return 0x08CE9B90u;
    }
    if (selector != 0u) {
        return 0xFFFFu;
    }
    if (code != 0xFFFFu) {
        return 0xFFFFu;
    }
    result = 0xFFFFu;
    for (u32 block = 0; block < 4u; ++block) {
        const u32 base = 0x08CE9030u - 0xB60u * block;
        func_088CBBC8(game, base);
        result = func_08B28DC4(game, base);
    }
    return result;
}

// func_088CBE6C(): func_088CBBC8(func_088CB360(i)) for i in 0..3.
GT_FUNCTION(0x088CBE6Cu, func_088CBE6C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 i = 0u; i < 4u; ++i) (void)func_088CBBC8(game, func_088CB360(game, i));
}

// func_088CBEB0(this): wraps the angles +0x5E0, +0x5E4, +0x5E8 into [0, period) — period from the virtual
// +0x14 of +0x63C — and the steps +0x5D8, +0x5DC into [0, 36).
GT_FUNCTION(0x088CBEB0u, func_088CBEB0, Void, (Game &game, u32 self)) {
    float period;
    {
        Frame frame(game, 0x10u);
        const u32 source = word(game, self + 1596u);
        period = call_pointer(game, word(game, word(game, source) + 20u), {source}).f0;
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
    constexpr u32 guard = 0x08CE9B98u, object = 0x08CE9BA0u;
    Frame frame(game, 0x10u);
    const u32 flag = static_cast<u32>(s8_at(game, guard));
    if (flag == 0u && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, object + 0x14u, 0xFFFFFFFFu);
        put(game, object + 4u, 0u);
        put(game, object + 0xCu, 0u);
        put(game, object + 0x10u, 0u);
        put(game, object, 0x08CC34D8u);
        func_08B64494(game, guard);
        func_08B77B1C(game, 0x088CC95Cu);
    }
    return object;
}

} // namespace gt::game
