// Functions from 08AF4000 on, in address order.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Asks virtual +0x28 of the first of the two children; 5500.0f without any.
GT_FUNCTION(0x08AF4010u, func_08AF4010, Float, (Game &game, u32 self)) {
    float result = 0.0f;
    u32 child = word(game, self + 0x4u);
    if (child == 0u) {
        child = word(game, self + 0x8u);
        float_before(game, std::bit_cast<float>(0x45ABE000u)); result = std::bit_cast<float>(0x45ABE000u);
        if (child == 0u) return result;
    }
    const u32 table = word(game, child);
    const u32 method = word(game, table + 0x28u);
    low_word_before(game, method);
    return call_address(game, method, {child}).f0;
}

// func_08AF4054(this, x): +0x8 = x, +0x4 = 0. func_08AF26C0(this, x): +0x50 of *this = x.
GT_FUNCTION(0x08AF4054u, func_08AF4054, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 0x8u, a1);
    put(game, a0 + 0x4u, 0u);
}

// func_08AF4088(this, source) -> this: the virtual +0xC (this, object) of source's +0x4 or +0x8 object,
// or func_08B4E648 / func_08B4E734 with a fresh local when it has neither.
GT_FUNCTION(0x08AF4088u, func_08AF4088, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x50u);
    u32 object = word(game, source + 0x4u);
    if (object == 0u) object = word(game, source + 0x8u);
    if (object != 0u) (void)call_pointer(game, word(game, word(game, object) + 0xCu), {self, object});
    else {
        (void)func_08B4E648(game, frame.at(0u));
        (void)func_08B4E734(game, self, frame.at(0u));
    }
    return self;
}

// Forwards vtable slot 0x10 to the first of the two children; 1.0 without one.
GT_FUNCTION(0x08AF40F0u, func_08AF40F0, Float, (Game &game, u32 self)) {
    u32 child = word(game, self + 0x4u);
    if (child == 0u) {
        child = word(game, self + 0x8u);
        float_before(game, 1.0f);
        if (child == 0u) return 1.0f;
    }
    const u32 table = word(game, child);
    const u32 method = word(game, table + 0x10u);
    low_word_before(game, method);
    return call_address(game, method, {child}).f0;
}

// Forwards a virtual size query to the first child present; 8.0 by default.
GT_FUNCTION(0x08AF418Cu, func_08AF418C, Float, (Game &game, u32 self)) {
    u32 child = word(game, self + 0x4u);
    if (child == 0u) {
        child = word(game, self + 0x8u);
        float_before(game, 8.0f);
        if (child == 0u) return 8.0f;
    }
    const u32 vtable = word(game, child);
    const u32 target = word(game, vtable + 0x18u);
    low_word_before(game, target);
    return call_address(game, target, {child}).f0;
}

// func_08AF4010 with other constants:
GT_FUNCTION(0x08AF41CCu, func_08AF41CC, Float, (Game &game, u32 self)) {
    float result = 0.0f;
    u32 child = word(game, self + 0x4u);
    if (child == 0u) {
        child = word(game, self + 0x8u);
        float_before(game, std::bit_cast<float>(0x3A83126Fu)); result = std::bit_cast<float>(0x3A83126Fu);
        if (child == 0u) return result;
    }
    const u32 table = word(game, child);
    const u32 method = word(game, table + 0x1Cu);
    low_word_before(game, method);
    return call_address(game, method, {child}).f0;
}

GT_FUNCTION(0x08AF4210u, func_08AF4210, Float, (Game &game, u32 self)) {
    float result = 0.0f;
    u32 child = word(game, self + 0x4u);
    if (child == 0u) {
        child = word(game, self + 0x8u);
        float_before(game, std::bit_cast<float>(0x3CBF258Cu)); result = std::bit_cast<float>(0x3CBF258Cu);
        if (child == 0u) return result;
    }
    const u32 table = word(game, child);
    const u32 method = word(game, table + 0x20u);
    low_word_before(game, method);
    return call_address(game, method, {child}).f0;
}

// func_08AF40F0 with other constants:
GT_FUNCTION(0x08AF4254u, func_08AF4254, Float, (Game &game, u32 self)) {
    u32 child = word(game, self + 0x4u);
    if (child == 0u) {
        child = word(game, self + 0x8u);
        float_before(game, 1.0f);
        if (child == 0u) return 1.0f;
    }
    const u32 table = word(game, child);
    const u32 method = word(game, table + 0x24u);
    low_word_before(game, method);
    return call_address(game, method, {child}).f0;
}

GT_FUNCTION(0x08AF42FCu, func_08AF42FC, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    put(game, a0 + 0x34u, bits_of(f2));
    put(game, a0 + 0x2Cu, bits_of(f0));
    put(game, a0 + 0x30u, bits_of(f1));
}

GT_FUNCTION(0x08AF430Cu, func_08AF430C, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    put(game, a0 + 0x28u, bits_of(f2));
    put(game, a0 + 0x20u, bits_of(f0));
    put(game, a0 + 0x24u, bits_of(f1));
}

GT_FUNCTION(0x08AF431Cu, func_08AF431C, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    put(game, a0 + 0x1Cu, bits_of(f2));
    put(game, a0 + 0x14u, bits_of(f0));
    put(game, a0 + 0x18u, bits_of(f1));
}

// func_08AF432C(a0, a1): func_08B509EC with the eight floats a1[5..12] (f12-f19) and a1[13] on the stack. v0 = a0.
GT_FUNCTION(0x08AF432Cu, func_08AF432C, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), word(game, source + 0x34u));
    (void)func_08B509EC(game, self, float_at(game, source + 0x14u), float_at(game, source + 0x18u), float_at(game, source + 0x1Cu), float_at(game, source + 0x20u), float_at(game, source + 0x24u), float_at(game, source + 0x28u), float_at(game, source + 0x2Cu), float_at(game, source + 0x30u));
    return self;
}

GT_FUNCTION(0x08AF437Cu, func_08AF437C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 56u);
}

GT_FUNCTION(0x08AF4384u, func_08AF4384, Float, (Game &game, u32 self)) {
    return float_at(game, self + 60u);
}

GT_FUNCTION(0x08AF438Cu, func_08AF438C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 64u);
}

GT_FUNCTION(0x08AF4394u, func_08AF4394, Float, (Game &game, u32 self)) {
    return float_at(game, self + 68u);
}

GT_FUNCTION(0x08AF439Cu, func_08AF439C, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08AF43ACu, func_08AF43AC, Float, (Game &game, u32 self)) {
    return float_at(game, self + 76u);
}

// func_XXXXXXXX (copy_three): see copy_three.
GT_FUNCTION(0x08AF43B4u, func_08AF43B4, Void, (Game &game, u32 self, u32 source)) {
    put(game, self + 0x00000014u, word(game, source));
    const u32 middle = word(game, source + 4u);
    put(game, self + 0x00000018u, middle);
    const u32 last = word(game, source + 8u);
    put(game, self + 0x0000001Cu, last);
}

GT_FUNCTION(0x08AF43D0u, func_08AF43D0, Void, (Game &game, u32 self, u32 source)) {
    put(game, self + 0x00000020u, word(game, source));
    const u32 middle = word(game, source + 4u);
    put(game, self + 0x00000024u, middle);
    const u32 last = word(game, source + 8u);
    put(game, self + 0x00000028u, last);
}

GT_FUNCTION(0x08AF43ECu, func_08AF43EC, Void, (Game &game, u32 self, u32 source)) {
    put(game, self + 0x0000002Cu, word(game, source));
    const u32 middle = word(game, source + 4u);
    put(game, self + 0x00000030u, middle);
    const u32 last = word(game, source + 8u);
    put(game, self + 0x00000034u, last);
}

// func_XXXXXXXX (float_setter): see float_setter.
GT_FUNCTION(0x08AF4458u, func_08AF4458, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000004u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08AF4460u, func_08AF4460, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000010u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08AF4468u, func_08AF4468, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000008u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08AF4470u, func_08AF4470, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x0000000Cu, std::bit_cast<u32>(f0));
}

// func_08AF4604(o, p) -> o: func_08B4E360(floats p[1] * 0.0174533, p[4], p[2], p[3]).
GT_FUNCTION(0x08AF4604u, func_08AF4604, Word, (Game &game, u32 o, u32 p)) {
    Frame frame(game, 0x10u);
    const float radians = hot::psp_mul(float_at(game, p + 4u), std::bit_cast<float>(0x3C8EFA35u));
    (void)func_08B4E360(game, o, radians, float_at(game, p + 16u), float_at(game, p + 8u), float_at(game, p + 12u));
    return o;
}

// func_08AF484C(object): sets its vtable (a base destructor or constructor).
GT_FUNCTION(0x08AF484Cu, func_08AF484C, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtable72F8 = 0x08CD72F8u;
    put(game, a0, kVtable72F8);
    return kVtable72F8;
}

GT_FUNCTION(0x08AF485Cu, func_08AF485C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD72F8u);
    return 0x08CD72F8u;
}

GT_FUNCTION(0x08AF486Cu, func_08AF486C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD72F8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AF487Cu, func_08AF487C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08B4E734(game, self, 0x08D47080u);
        return self;
    }
}

GT_FUNCTION(0x08AF48ACu, func_08AF48AC, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08AF48CCu, func_08AF48CC, Float, (Game &)) {
    return std::bit_cast<float>(0x3A83126Fu);
}

GT_FUNCTION(0x08AF48E0u, func_08AF48E0, Float, (Game &)) {
    return std::bit_cast<float>(0x3CBF258Cu);
}

GT_FUNCTION(0x08AF48F4u, func_08AF48F4, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08AF4904u, func_08AF4904, Float, (Game &)) {
    return std::bit_cast<float>(0x45ABE000u);
}

// Half of the product of +0x14 and the argument.
GT_FUNCTION(0x08AF4918u, func_08AF4918, Void, (Game &, u32, float)) {
}

// 0x08AF4930 (a0 = the object; v0 = f0 = an angle in degrees): 0x08B65F0C is called twice with f12 = (word +0x24 + 1) / word +0x14 and
// (word +0x24 - 1) / word +0x14; f0 is the absolute difference of the two results, times 180 and divided by pi.
GT_FUNCTION(0x08AF4930u, func_08AF4930, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const float center = float_at(game, self + 0x24u);
    const float scale = float_at(game, self + 0x14u);
    const float next_f0 = (center + 1.0f) / scale;
    const float answer = func_08B65F0C(game, next_f0);
    const float upper = answer;
    const float next_f0_2 = (center - 1.0f) / scale;
    const float answer_2 = func_08B65F0C(game, next_f0_2);
    const float span = hot::psp_mul(std::fabs(upper - answer_2), 180.0f);
    return span / std::bit_cast<float>(0x40490FDBu);
}

// 0x08AF49EC (72 B): float ratio: (field +0x20 - 1.0) * scale(a0) / field +0x00; f0 result.
GT_FUNCTION(0x08AF49ECu, func_08AF49EC, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    float t = float_at(game, self + 0x20u);
    t = true ? t - 1.0f : t + 1.0f;
    const float scale = func_08AF49B4(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = float_at(game, self + 0x00u);
    return product / divisor;
}

// 0x08AF4A34 (72 B): float ratio: (field +0x20 + 1.0) * scale(a0) / field +0x00.
GT_FUNCTION(0x08AF4A34u, func_08AF4A34, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    float t = float_at(game, self + 0x20u);
    t = false ? t - 1.0f : t + 1.0f;
    const float scale = func_08AF49B4(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = float_at(game, self + 0x00u);
    return product / divisor;
}

// 0x08AF4A7C (72 B): float ratio: (field +0x24 + 1.0) * scale(a0) / field +0x14.
GT_FUNCTION(0x08AF4A7Cu, func_08AF4A7C, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    float t = float_at(game, self + 0x24u);
    t = false ? t - 1.0f : t + 1.0f;
    const float scale = func_08AF49B4(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = float_at(game, self + 0x14u);
    return product / divisor;
}

// 0x08AF4AC4 (72 B): float ratio: (field +0x24 - 1.0) * scale(a0) / field +0x14.
GT_FUNCTION(0x08AF4AC4u, func_08AF4AC4, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    float t = float_at(game, self + 0x24u);
    t = true ? t - 1.0f : t + 1.0f;
    const float scale = func_08AF49B4(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = float_at(game, self + 0x14u);
    return product / divisor;
}

GT_FUNCTION(0x08AF4B0Cu, func_08AF4B0C, Float, (Game &game, u32 a0)) {
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0);
    answer = float_at(game, a0 + 0x14u);
    return answer / kept_f1;
}

// func_08AF4B4C(this, near, far): the depth terms of a projection — +0x28 = -(far + near) / (far - near),
// +0x38 = -2 far near / (far - near); a zero plane comes from func_08AF49B4 (near) or func_08AF49D0
// (far), nothing when both are zero.
GT_FUNCTION(0x08AF4B4Cu, func_08AF4B4C, Void, (Game &game, u32 self, float near_plane, float far_plane)) {
    float kept_f0 = 0.0f;
    if (near_plane == 0.0f) {
        if (far_plane == 0.0f) {
            kept_f0 = 0.0f;
            return;
        }
        Frame frame(game, 0x20u);
        near_plane = func_08AF49B4(game, self);
    } else if (far_plane == 0.0f) {
        Frame frame(game, 0x20u);
        far_plane = func_08AF49D0(game, self);
    }
    const float product = hot::psp_mul(hot::psp_mul(far_plane, -2.0f), near_plane);
    const float sum = -(far_plane + near_plane);
    const float depth = far_plane - near_plane;
    kept_f0 = product / depth;
    put(game, self + 0x38u, std::bit_cast<u32>(kept_f0));
    put(game, self + 0x28u, std::bit_cast<u32>(sum / depth));
}

// Static constructor: identity 4x4 matrix at 0x08D47080.
GT_FUNCTION(0x08AF4BF8u, func_08AF4BF8, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 matrix = 0x08D47080u;
    put_float(game, matrix + 0x3Cu, 1.0f);
    put_float(game, matrix, 1.0f);
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u}) put(game, matrix + offset, 0u);
    put_float(game, matrix + 0x14u, 1.0f);
    for (const u32 offset : {0x24u, 0x34u, 0x8u, 0x18u}) put(game, matrix + offset, 0u);
    put_float(game, matrix + 0x28u, 1.0f);
    for (const u32 offset : {0x38u, 0xCu, 0x1Cu, 0x2Cu}) put(game, matrix + offset, 0u);
    return 0xFFFFu;
}

// 0x08AF4CBC: vtable slot +8 of *a0 with (sp, a0), then func_08AF4930(sp); v0 = the second call.
GT_FUNCTION(0x08AF4CBCu, func_08AF4CBC, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 target = word(game, word(game, self) + 8u);
    call_pointer(game, target, {frame.at(0u), self});
    return func_08AF4930(game, frame.at(0u));
}

GT_FUNCTION(0x08AF4DC4u, func_08AF4DC4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08B4E734(game, self, 0x08D47080u);
        return self;
    }
}

// func_08AF4DF4(this, a, b) -> this: a viewport over (a, b) (defaults func_08AFAA04 / func_08AFAA1C), the
// rest cleared, +0x30 = -1.
GT_FUNCTION(0x08AF4DF4u, func_08AF4DF4, Void, (Game &game, u32 self, u32 a, u32 b)) {
    {
        Frame frame(game, 0x10u);
        if (a == 0u) a = func_08AFAA04(game);
        if (b == 0u) b = func_08AFAA1C(game);
    }
    put(game, self + 0x8u, a);
    put(game, self + 0xCu, b);
    put(game, self + 0x30u, 0xFFFFFFFFu);
    put(game, self, a);
    put(game, self + 0x4u, b);
    for (u32 offset = 0x10u; offset <= 0x28u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0x2Cu; offset <= 0x2Eu; ++offset) put8(game, self + offset, 0u);
}

GT_FUNCTION(0x08AF4E94u, func_08AF4E94, Void, (Game &)) {
}

GT_FUNCTION(0x08AF4E9Cu, func_08AF4E9C, Void, (Game &game, u32 a0)) {
    put8(game, a0 + 0x425u, 0u);
    put8(game, a0 + 0x424u, 0u);
}

// func_08AF4EA8(this): bytes +0x426 and +0x427 = 0; func_08AFAD8C(r, 480, 272, mode, 0, 0) on this (1), this + 0xD4 (1) and this +
// 0x350 (11), then func_08AF4E9C(this) (tail call).
GT_FUNCTION(0x08AF4EA8u, func_08AF4EA8, Void, (Game &game, u32 self)) {
    put8(game, self + 1062u, 0u);
    put8(game, self + 1063u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_08AFAD8C(game, self, 480u, 272u, 1u, 0u, 0u);
        (void)func_08AFAD8C(game, self + 212u, 480u, 272u, 1u, 0u, 0u);
        (void)func_08AFAD8C(game, self + 848u, 480u, 272u, 11u, 0u, 0u);
    }
    func_08AF4E9C(game, self);
}

// func_08AF4F24(this, i): the flag byte i at +0x424 = 1.
GT_FUNCTION(0x08AF4F24u, func_08AF4F24, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, a1 + a0 + 0x424u, 1u);
}

// func_08AF4F90(this, i): under the lock at 0x08D470C4, channel i (enabled by byte +0x424 + i) gets
// func_08B52D58 on its 212-byte block at +0x1D4 when both +0x427 and +0x426 are set, else at +0x2C;
// +0x426 = +0x427. A disabled channel gets func_08B58B10(0).
GT_FUNCTION(0x08AF4F90u, func_08AF4F90, Void, (Game &game, u32 self, u32 i)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, 0x08D470C4u);
        if (u8_at(game, self + i + 0x424u) == 0u) {
            (void)func_08B58B10(game, 0u);
        } else {
            const bool both = u8_at(game, self + 0x427u) != 0u && u8_at(game, self + 0x426u) != 0u;
            (void)func_08B52D58(game, self + i * 212u + (both ? 468u : 44u));
            put8(game, self + 0x426u, static_cast<u8>(u8_at(game, self + 0x427u)));
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08D470C4u);
}

// func_08AF52E4(a, b, c) -> |d / func_08C3FB5C(...) * c+0x38 / s^2| from the frame func_08B5A668(0, &f, a,
// 1, 1) and func_08B5A75C fill; -1 when the frame's +0xC is not positive.
GT_FUNCTION(0x08AF52E4u, func_08AF52E4, Float, (Game &game, u32 a, u32 b, u32 c)) {
    Frame frame(game, 0x40u);
    (void)func_08B5A668(game, 0u, frame.at(12u), a, 1u, 1u);
    float result = -1.0f;
    if (!(float_at(game, frame.at(24u)) <= 0.0f)) {
        (void)func_08B5A75C(game, frame.at(0u), b);
        float scaled = float_at(game, frame.at(8u));
        const float divisor = func_08C3FB5C(game, frame.at(0u), frame.at(12u));
        const float s = float_at(game, frame.at(8u));
        scaled = scaled / divisor;
        const float factor = float_at(game, c + 0x38u) / hot::psp_mul(s, s);
        result = std::bit_cast<float>(std::bit_cast<u32>(hot::psp_mul(scaled, factor)) & 0x7FFFFFFFu);
    }
    return result;
}

// func_08AF5394(float out[16], const float n[3], const float p[4]): the matrix I - p n^T / (n . p) (rows of
// four; the last column 0, 0, 0, 1), p re-read for each element.
GT_FUNCTION(0x08AF5394u, func_08AF5394, Void, (Game &game, u32 out, u32 n, u32 p)) {
    const float n0 = float_at(game, n), n1 = float_at(game, n + 4u), n2 = float_at(game, n + 8u);
    const float p0 = float_at(game, p);
    const float inverse = 1.0f / (hot::psp_mul(n0, p0) + hot::psp_mul(n1, float_at(game, p + 4u)) + hot::psp_mul(n2, float_at(game, p + 8u)));
    const float s[3] = {hot::psp_mul(n0, inverse), hot::psp_mul(n1, inverse), hot::psp_mul(n2, inverse)};
    put_float(game, out, 1.0f - hot::psp_mul(p0, s[0]));
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = row == 0u ? 1u : 0u; column < 3u; ++column) {
            const float element = float_at(game, p + row * 4u);
            if (column == 2u) put_float(game, out + row * 16u + 12u, row == 3u ? 1.0f : 0.0f);
            const float product = hot::psp_mul(s[column], element);
            put_float(game, out + row * 16u + column * 4u, (row == column ? 1.0f : 0.0f) - product);
        }
    }
}

GT_FUNCTION(0x08AF54ACu, func_08AF54AC, Void, (Game &)) {
}

GT_FUNCTION(0x08AF54B4u, func_08AF54B4, Void, (Game &)) {
}

// 0x08AF5630 (a0 = record, a1 = value): 0x08C3FD78(*[a0+0xA0], u16[a0+0x9A], 4, a1) gives an entry whose word +0 is
// the answer (0 when null).
GT_FUNCTION(0x08AF5630u, func_08AF5630, Word, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, self + 0xA0u);
    const u32 half = u16_at(game, self + 0x9Au);
    const u32 found = func_08C3FD78(game, table, half, 4u, second);
    u32 value = 0u;
    if (found != 0u) value = word(game, found);
    return value;
}

// Calls func_08B4E648 and func_08B4E734 on two stack buffers (sp+0x40 and sp), then func_08AF5A4C with five arguments.
GT_FUNCTION(0x08AF5B68u, func_08AF5B68, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0xA0u);
    const u32 sp = frame.at(0u);
    const u32 buffer = sp + 0x40u;
    const u32 field = word(game, self + 0x9Cu);
    if (field == 0u) {
        return field;
    }
    func_08B4E648(game, buffer);
    const u32 count = static_cast<u32>(u16_at(game, self + 0x8Cu));
    func_08B4E734(game, sp, buffer);
    return func_08AF5A4C(game, self, count, sp, a1, a2);
}

// Widens three pairs of bounds with the points that a record's flags select.
GT_FUNCTION(0x08AF5F54u, func_08AF5F54, Void, (Game &game, u32 bounds, u32 record)) {
    u32 points = record;
    for (u32 i = 0u; i != 3u; ++i) {
        if (((u8_at(game, record + 0xDu) >> i) & 1u) != 0u) {
            u32 flags = u8_at(game, record + 0xFu);
            if (((flags >> i) & 1u) != 0u) {
                float upper = float_at(game, points + 0x28u);
                const float current = float_at(game, bounds + 0xCu);
                if (upper < current) upper = current;
                put_float(game, bounds + 0xCu, upper);
                flags = u8_at(game, record + 0xFu);
            }
            if ((flags & (8u << i)) != 0u) {
                float lower = float_at(game, points + 0x34u);
                const float current = float_at(game, bounds + 0xCu);
                if (!(lower < current)) lower = current;
                put_float(game, bounds + 0xCu, lower);
            }
        } else {
            put_float(game, bounds + 0xCu, float_at(game, points + 0x5Cu));
        }
        u32 other = u8_at(game, record + 0xEu);
        if ((other & (9u >> i)) != 0u) {
            if (((other >> i) & 1u) != 0u) {
                float upper = float_at(game, points + 0x10u);
                const float current = float_at(game, bounds);
                if (upper < current) upper = current;
                put_float(game, bounds, upper);
                other = u8_at(game, record + 0xEu);
            }
            if ((other & (8u << i)) != 0u) {
                float lower = float_at(game, points + 0x1Cu);
                const float current = float_at(game, bounds);
                if (!(lower < current)) lower = current;
                put_float(game, bounds, lower);
            }
        } else {
            put_float(game, bounds, float_at(game, points + 0x50u));
        }
        bounds += 4u;
        points += 4u;
    }
}

// Widens three per-axis maxima and minima by the bounds of a flagged source.
GT_FUNCTION(0x08AF6084u, func_08AF6084, Void, (Game &game, u32 bounds, u32 source)) {
    const auto widen = [&game](u32 at, u32 from, bool upper) {
        const float candidate = float_at(game, from);
        const float current = float_at(game, at);
        const bool below = candidate < current;
        put_float(game, at, upper ? (below ? current : candidate) : (below ? candidate : current));
    };
    for (u32 axis = 0u; axis != 3u; ++axis) {
        const u32 values = source + axis * 4u;
        if (((u8_at(game, source + 0xDu) >> axis) & 1u) != 0u) {
            u32 sides = u8_at(game, source + 0xFu);
            if (((sides >> axis) & 1u) != 0u) {
                widen(bounds + 0xCu, values + 0x28u, true);
                sides = u8_at(game, source + 0xFu);
            }
            if ((sides & (8u << axis)) != 0u) widen(bounds + 0xCu, values + 0x34u, false);
        }
        u32 flags = u8_at(game, source + 0xEu);
        if ((flags & (9u >> axis)) != 0u) {
            if (((flags >> axis) & 1u) != 0u) {
                widen(bounds + 0x0u, values + 0x10u, true);
                flags = u8_at(game, source + 0xEu);
            }
            if ((flags & (8u << axis)) != 0u) widen(bounds + 0x0u, values + 0x1Cu, false);
        }
        bounds += 4u;
    }
}

GT_FUNCTION(0x08AF6434u, func_08AF6434, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD7348u);
    return 0x08CD7348u;
}

GT_FUNCTION(0x08AF6444u, func_08AF6444, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD7348u);
    return 0x08CD7348u;
}

GT_FUNCTION(0x08AF6454u, func_08AF6454, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD7348u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AF6464u, func_08AF6464, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AF646Cu, func_08AF646C, Float, (Game &)) {
    return 0.0f;
}

// Runs the script byte code of the machine `vm` from `offset` in its code, on a value stack in the frame, until the outer return, the stack
// leaves its bounds or 10000 instructions have run. vm: +0 code, +4 and +8 global tables. `object` answers the two call opcodes.
GT_FUNCTION(0x08AF6474u, func_08AF6474, Void, (Game &game, u32 vm, u32 offset, u32 object)) {
    enum Opcode : u32 {
        kPushLocal = 0x10u,
        kPushImmediate = 0x11u,
        kPushTable = 0x12u,
        kPopLocal = 0x13u,
        kPopTable = 0x14u,
        kReserve = 0x20u,
        kPushFrameBase = 0x21u,
        kCall = 0x22u,
        kReturn = 0x23u,
        kJumpAbsolute = 0x24u,
        kJumpRelative = 0x25u,
        kJumpZero = 0x26u,
        kJumpNonZero = 0x27u,
        kPop = 0x28u,
        kAdd = 0x30u,
        kSub = 0x31u,
        kMul = 0x32u,
        kDiv = 0x33u,
        kMod = 0x34u,
        kLess = 0x35u,
        kLessEqual = 0x36u,
        kGreater = 0x37u,
        kGreaterEqual = 0x38u,
        kEqual = 0x39u,
        kNotEqual = 0x3Au,
        kNegate = 0x3Bu,
        kIntToFloat = 0x3Cu,
        kAnd = 0x40u,
        kOr = 0x41u,
        kXor = 0x42u,
        kShiftLeft = 0x44u,
        kShiftRight = 0x45u,
        kBitwiseNot = 0x46u,
        kFloatAdd = 0x80u,
        kFloatSub = 0x81u,
        kFloatMul = 0x82u,
        kFloatDiv = 0x83u,
        kFloatMod = 0x84u,
        kFloatLess = 0x85u,
        kFloatLessEqual = 0x86u,
        kFloatGreater = 0x87u,
        kFloatGreaterEqual = 0x88u,
        kFloatEqual = 0x89u,
        kFloatNotEqual = 0x8Au,
        kFloatNegate = 0x8Bu,
        kFloatToInt = 0x8Cu,
        kRandom = 0xA0u,
        kSin = 0xA1u,
        kCos = 0xA2u,
        kTan = 0xA3u,
        kSqrt = 0xA4u,
        kHalfCosine = 0xA5u,
        kPow = 0xB0u,
        kAtan2 = 0xB1u,
        kFraction = 0xB2u,
        kCallWord = 0xC0u,
        kCallFloat = 0xC1u,
    };
    // The prologue spins `v0 = 0x113` down to -1 without touching memory; the next instruction reloads v0 from vm + 0,
    // so the spin has no observable effect and is omitted.
    Frame frame(game, 0x490u);

    const u32 stack_low = frame.at(0x10u);
    const u32 stack_high = frame.at(0x410u);
    u32 ip = word(game, vm) + offset;
    u32 stack = frame.at(0x14u);
    u32 frame_base = frame.at(0x10u);
    u32 instructions = 0u;

    const auto byte = [&game](u32 address) { return u8_at(game, address); };
    const auto half_le = [&game](u32 address) {
        return (u8_at(game, address + 1u) << 8u) | u8_at(game, address);
    };
    const auto signed_half_le = [&half_le](u32 address) { return static_cast<s32>(static_cast<s16>(static_cast<u16>(half_le(address)))); };

    bool finished = false;
    while (!finished) {
        ++instructions;
        if (instructions == 0x2711u) {
            break;
        }
        if (stack < stack_low) {
            break;
        }
        if (!(stack < stack_high)) {
            break;
        }
        const u32 opcode = byte(ip);
        if (opcode - 0x10u >= 0xB2u) {
            ip += 1u;
            continue;
        }
        switch (opcode) {
        case kPushLocal: {  // push local[sign-extended 16-bit big-endian index]
            const s32 index = static_cast<s16>(static_cast<u16>((byte(ip + 2u) << 8u) | byte(ip + 1u)));
            stack += 4u;
            put(game, stack, word(game, frame_base + static_cast<u32>(index) * 4u));
            ip += 3u;
            break;
        }
        case kPushImmediate: {  // push little-endian immediate
            const u32 immediate = byte(ip + 1u) | (byte(ip + 2u) << 8u) | (byte(ip + 3u) << 16u) | (byte(ip + 4u) << 24u);
            stack += 4u;
            put(game, stack, immediate);
            ip += 5u;
            break;
        }
        case kPushTable: {  // push global table[15-bit index], bit 15 picks vm[1] over vm[2]
            const u32 index = half_le(ip + 1u);
            const u32 table = word(game, vm + 4u + ((index >> 15u) << 2u));
            stack += 4u;
            put(game, stack, word(game, table + (index & 0x7FFFu) * 4u));
            ip += 3u;
            break;
        }
        case kPopLocal: {  // pop into local[sign-extended 16-bit big-endian index]
            const s32 index = static_cast<s16>(static_cast<u16>((byte(ip + 2u) << 8u) | byte(ip + 1u)));
            const u32 top = word(game, stack);
            stack -= 4u;
            put(game, frame_base + static_cast<u32>(index) * 4u, top);
            ip += 3u;
            break;
        }
        case kPopTable: {  // pop into global table[15-bit index], bit 15 picks vm[1] over vm[2]
            const u32 index = half_le(ip + 1u);
            const u32 table = word(game, vm + 4u + ((index >> 15u) << 2u));
            const u32 top = word(game, stack);
            stack -= 4u;
            put(game, table + (index & 0x7FFFu) * 4u, top);
            ip += 3u;
            break;
        }
        case kReserve:  // reserve a byte-count of stack words
            stack += byte(ip + 1u) * 4u;
            ip += 2u;
            break;
        case kPushFrameBase:  // push the frame base one word above the stack pointer and skip a word
            put(game, stack + 4u, frame_base);
            stack += 8u;
            ip += 1u;
            break;
        case kCall: {  // call: save the return address, frame below it, jump to base + offset
            const u32 arguments = byte(ip + 1u);
            const u32 target = half_le(ip + 2u);
            const u32 slot = stack - arguments * 4u;
            put(game, slot, ip + 4u);
            frame_base = slot - 4u;
            ip = word(game, vm) + target;
            break;
        }
        case kReturn: {  // return: move the top to the caller's argument slot, restore the frame
            if (frame_base == stack_low) {
                finished = true;
                break;
            }
            const u32 arguments = byte(ip + 1u);
            const u32 top = word(game, stack);
            const u32 old_frame = frame_base;
            stack = old_frame - 4u;
            put(game, old_frame - arguments * 4u - 4u, top);
            ip = word(game, old_frame + 4u);
            frame_base = word(game, old_frame);
            break;
        }
        case kJumpAbsolute:  // jump to base + little-endian 16-bit offset
            ip = word(game, vm) + half_le(ip + 1u);
            break;
        case kJumpRelative:  // jump ip + 3 + sign-extended 16-bit offset
            ip = ip + 3u + static_cast<u32>(signed_half_le(ip + 1u));
            break;
        case kJumpZero: {  // pop, jump when the value is zero
            const s32 offset = signed_half_le(ip + 1u);
            const u32 top = word(game, stack);
            stack -= 4u;
            ip = top == 0u ? ip + 3u + static_cast<u32>(offset) : ip + 3u;
            break;
        }
        case kJumpNonZero: {  // pop, jump when the value is not zero
            const s32 offset = signed_half_le(ip + 1u);
            const u32 top = word(game, stack);
            stack -= 4u;
            ip = top != 0u ? ip + 3u + static_cast<u32>(offset) : ip + 3u;
            break;
        }
        case kPop:  // pop
            stack -= 4u;
            ip += 1u;
            break;
        case kAdd: {  // add
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, a + b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kSub: {  // sub
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, a - b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kMul: {  // mul (low 32 bits)
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, a * b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kDiv: {  // signed div; a zero divisor pops without touching the word below
            const u32 divisor = word(game, stack);
            if (divisor != 0u) {
                const s32 dividend = s32_at(game, stack - 4u);
                put(game, stack - 4u, static_cast<u32>(quotient(dividend, static_cast<s32>(divisor))));
            }
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kMod: {  // signed remainder (the div runs even for a zero divisor)
            const s32 dividend = static_cast<s32>(word(game, stack - 4u));
            const s32 divisor = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, static_cast<u32>(remainder(dividend, divisor)));
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kLess: {  // signed less than
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, a < b ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kLessEqual: {  // signed less or equal
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, b < a ? 0u : 1u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kGreater: {  // signed greater than
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, b < a ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kGreaterEqual: {  // signed greater or equal
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, a < b ? 0u : 1u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kEqual: {  // equal
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, (a ^ b) == 0u ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kNotEqual: {  // not equal
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, (a ^ b) != 0u ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kNegate:  // negate the top word
            put(game, stack, 0u - word(game, stack));
            ip += 1u;
            break;
        case kIntToFloat:  // integer to float on the top word
            put_float(game, stack, static_cast<float>(static_cast<s32>(word(game, stack))));
            ip += 1u;
            break;
        case kAnd: {  // and
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, a & b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kOr: {  // or
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, a | b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kXor: {  // xor
            const u32 a = word(game, stack - 4u), b = word(game, stack);
            put(game, stack - 4u, a ^ b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kShiftLeft:  // logical shift left by one, in place
            put(game, stack, word(game, stack) << 1u);
            ip += 1u;
            break;
        case kShiftRight:  // arithmetic shift right by one, in place
            put(game, stack, static_cast<u32>(static_cast<s32>(word(game, stack)) >> 1));
            ip += 1u;
            break;
        case kBitwiseNot:  // bitwise not of the top word, in place (nor $v0, $zero, $v0)
            put(game, stack, ~word(game, stack));
            ip += 1u;
            break;
        case kFloatAdd: {  // float add
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a + b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatSub: {  // float sub
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a - b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatMul: {  // float mul (the PSP's inf * 0 NaN)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, psp_mul(a, b));
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatDiv: {  // float div; a zero divisor pops without touching the word below
            const float divisor = float_at(game, stack);
            if (divisor != 0.0f) {
                const float dividend = float_at(game, stack - 4u);
                put_float(game, stack - 4u, dividend / divisor);
            }
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatMod: {  // fmod: 0x08B6728C(a, b)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            const float quotient = func_08B6728C(game, a, b);
            put_float(game, stack - 4u, quotient);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatLess: {  // float less than
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a < b ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatLessEqual: {  // float less or equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a <= b ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatGreater: {  // float greater than
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, b < a ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatGreaterEqual: {  // float greater or equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, b <= a ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatEqual: {  // float equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a == b ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatNotEqual: {  // float not equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a == b ? 0.0f : 1.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatNegate: {  // float negate, in place (sign bit, as neg.s)
            const u32 bits = word(game, stack) ^ (1u << 31u);
            put(game, stack, bits);
            ip += 1u;
            break;
        }
        case kFloatToInt: {  // float to int (trunc.w.s) stored as word bits, in place
            put(game, stack, truncated_word(float_at(game, stack)));
            ip += 1u;
            break;
        }
        case kRandom: {  // random: x * 2^-31 * (float)(signed 0x08B7AD4C())
            const float scale = std::bit_cast<float>(0x30000000u);
            float scaled = psp_mul(float_at(game, stack), scale);
            const u32 random = func_08B7AD4C(game);
            scaled = psp_mul(scaled, static_cast<float>(static_cast<s32>(random)));
            put_float(game, stack, scaled);
            ip += 1u;
            break;
        }
        case kSin: {  // sin: 0x08B66524
            const float value = float_at(game, stack);
            put_float(game, stack, func_08B66524(game, value));
            ip += 1u;
            break;
        }
        case kCos: {  // cos: 0x08B662C4
            const float value = float_at(game, stack);
            put_float(game, stack, func_08B662C4(game, value));
            ip += 1u;
            break;
        }
        case kTan: {  // tan: 0x08B66604
            const float value = float_at(game, stack);
            put_float(game, stack, func_08B66604(game, value));
            ip += 1u;
            break;
        }
        case kSqrt: {  // square root
            put_float(game, stack, std::sqrt(float_at(game, stack)));
            ip += 1u;
            break;
        }
        case kHalfCosine: {  // 0.5 - 0.5 * cos(x)
            const float value = float_at(game, stack);
            const float cosine = func_08B662C4(game, value);
            put_float(game, stack, psp_mul(cosine, -0.5f) + 0.5f);
            ip += 1u;
            break;
        }
        case kPow: {  // pow: 0x08B67720(a, b)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            const float power = func_08B67720(game, a, b);
            put_float(game, stack - 4u, power);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kAtan2: {  // atan2: 0x08B66FBC(a, b)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            const float angle = func_08B66FBC(game, a, b);
            put_float(game, stack - 4u, angle);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFraction: {  // fractional part of a / b, computed as (1/b) * (a - b * trunc(a/b))
            const float b = float_at(game, stack);
            const float a = float_at(game, stack - 4u);
            const float reciprocal = 1.0f / b;
            const float ratio = psp_mul(a, reciprocal);
            const u32 truncated = truncated_word(ratio);
            const float whole = static_cast<float>(static_cast<s32>(truncated));
            const float rest = a - psp_mul(b, whole);
            put_float(game, stack - 4u, psp_mul(reciprocal, rest));
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kCallWord: {  // call object[0][8](object, first16, &global[second15]); bit 15 picks vm[1] over vm[2]
            const u32 first = half_le(ip + 1u);
            const u32 second = half_le(ip + 3u);
            stack += 4u;
            u32 returned = 0u;
            if (object != 0u) {
                const u32 table = word(game, vm + 4u + ((second >> 15u) << 2u));
                returned = call_virtual(game, object, 8u, {object, first, table + (second & 0x7FFFu) * 4u}).v0;
            }
            put(game, stack, returned);
            ip += 5u;
            break;
        }
        case kCallFloat: {  // call object[0][12](object, first16, &global[second15]) and push the float result
            const u32 first = half_le(ip + 1u);
            const u32 second = half_le(ip + 3u);
            stack += 4u;
            float returned = 0.0f;
            if (object != 0u) {
                const u32 table = word(game, vm + 4u + ((second >> 15u) << 2u));
                returned = call_virtual(game, object, 0xCu, {object, first, table + (second & 0x7FFFu) * 4u}).f0;
            }
            put_float(game, stack, returned);
            ip += 5u;
            break;
        }
        default:  // reserved jump-table slots and unassigned bytes: a one-byte nop
            ip += 1u;
            break;
        }
    }
}

GT_FUNCTION(0x08AF6CE0u, func_08AF6CE0, Word, (Game &game, u32 a0)) {
    return func_08B52578(game, a0);
}

// func_08AF6D14(p) -> whether the word at p is 0x74585333 (it adds 0x8BA7ACCD and tests for 0).
GT_FUNCTION(0x08AF6D14u, func_08AF6D14, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0x8BA7ACCDu == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AF6E90u, func_08AF6E90, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x30u);
    if (kept_v1 != 0u) return u16_at(game, kept_v1);
    return 1u;
}

// func_08AF6EA8(this, name) -> the index of the entry (152 bytes, name at +0x94, count at +0x14) whose name
// func_08B35FD8 matches, or -1.
GT_FUNCTION(0x08AF6EA8u, func_08AF6EA8, Word, (Game &game, u32 self, u32 name)) {
    const auto count = static_cast<s32>(u16_at(game, self + 0x14u));
    Frame frame(game, 0x20u);
    const u32 entries = word(game, self + 0x18u);
    for (s32 i = 0; i < count; ++i) {
        if (gt_libc_strcmp(game, name, word(game, entries + static_cast<u32>(i) * 152u + 0x94u)) == 0u) {
            return static_cast<u32>(i);
        }
    }
    return 0xFFFFFFFFu;
}

// Address of the 0x98-byte entry whose u16 id at +0x8C equals a1, or 0.
GT_FUNCTION(0x08AF6F1Cu, func_08AF6F1C, Word, (Game &game, u32 table, u32 id)) {
    const u32 count = u16_at(game, table + 0x14u);
    u32 result = 0u;
    if (count != 0u) {
        u32 entry = word(game, table + 0x18u);
        u32 index = 0u;
        do {
            if (u16_at(game, entry + 0x8Cu) == id) {
                result = entry;
                break;
            }
            ++index;
            entry += 0x98u;
        } while (index != count);
    }
    return result;
}

// Lowest non-zero value among the records' table slots.
GT_FUNCTION(0x08AF6F6Cu, func_08AF6F6C, Word, (Game &game, u32 self)) {
    const u32 count = u16_at(game, self + 0x14u);
    s32 lowest = 0;
    if (count != 0u) {
        u32 record = word(game, self + 0x18u);
        const u32 table = word(game, self + 0x1Cu);
        for (u32 i = 0u; i != count; ++i) {
            const u32 slot = (static_cast<u32>(s16_at(game, record + 0x8Eu)) << 5) + table;
            record += 0x98u;
            const s32 value = static_cast<s32>(word(game, slot));
            if (lowest == 0 || value < lowest) lowest = value;
        }
    }
    return static_cast<u32>(lowest);
}

GT_FUNCTION(0x08AF7030u, func_08AF7030, Void, (Game &game, u32 self, u32 a1)) {
    const auto kind = static_cast<s32>(a1);
    Frame frame(game, 0x20u);
    for (s32 i = 0; i < static_cast<s32>(u16_at(game, self + 0x34u)); ++i) {
        const u32 entry = word(game, self + 0x38u) + static_cast<u32>(i) * 28u;
        if (kind < 0 || u8_at(game, entry) == static_cast<u32>(kind)) func_08AF6FE0(game, entry);
    }
}

GT_FUNCTION(0x08AF70B4u, func_08AF70B4, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = u16_at(game, a0 + 0x14u) - 1u;
    put16(game, a0 + 0x14u, answer);
}

// Entry walkers by kind: func_08AF70C4 (func_08AF70B4), func_08AF7030 (func_08AF6FE0).
GT_FUNCTION(0x08AF70C4u, func_08AF70C4, Void, (Game &game, u32 self, u32 a1)) {
    const auto kind = static_cast<s32>(a1);
    Frame frame(game, 0x20u);
    for (s32 i = 0; i < static_cast<s32>(u16_at(game, self + 0x34u)); ++i) {
        const u32 entry = word(game, self + 0x38u) + static_cast<u32>(i) * 28u;
        if (kind < 0 || u8_at(game, entry) == static_cast<u32>(kind)) func_08AF70B4(game, entry);
    }
}

// func_08AF7214(this): func_08AF7148(entry, &material entry's index (12 bytes, +0x2C)) for each 28-byte
// entry at +0x38 (count +0x34).
GT_FUNCTION(0x08AF7214u, func_08AF7214, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    for (s32 i = 0; i < static_cast<s32>(u16_at(game, self + 0x34u)); ++i) {
        const u32 entry = word(game, self + 0x38u) + static_cast<u32>(i) * 28u;
        const u32 index = u16_at(game, entry + 0x6u);
        func_08AF7148(game, entry, word(game, self + 0x2Cu) + index * 12u);
    }
}

// Clears the byte at +0xB when the one at +8 is not negative.
GT_FUNCTION(0x08AF7290u, func_08AF7290, Word, (Game &game, u32 self)) {
    const s32 state = s8_at(game, self + 0x8u);
    if (state >= 0) put8(game, self + 0xBu, 0u);
    return static_cast<u32>(state);
}

// func_08AF72A4(this): refreshes the cached handle +0x1C (func_08B527B4 / func_08B52814(0x88EB, +0x4,
// +0x0)) unless already valid (bit 7 of +0x8); 0 without +0x0.
GT_FUNCTION(0x08AF72A4u, func_08AF72A4, Void, (Game &game, u32 self)) {
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const u32 source = word(game, self);
    if (source == 0u) {
        put(game, self + 0x1Cu, 0u);
        return;
    }
    answer = static_cast<u32>(s8_at(game, self + 0x8u));
    if (static_cast<s32>(answer) < 0) return;
    Frame frame(game, 0x10u);
    if (u8_at(game, self + 0xBu) == 0u) {
        answer_2 = func_08B527B4(game, 0x88EBu, word(game, self + 0x4u), source);
        put(game, self + 0x1Cu, answer_2);
        put8(game, self + 0x8u, static_cast<u8>(u8_at(game, self + 0x8u) | 0x80u));
    } else {
        answer_3 = func_08B52814(game, 0x88EBu, word(game, self + 0x4u), source);
        put(game, self + 0x1Cu, answer_3);
    }
}

// func_08AF7320(this): unless bit 5 of the flags byte at +0x8 is set, clears bit 7 (after
// func_08B5281C(+0x1C) when it was set).
GT_FUNCTION(0x08AF7320u, func_08AF7320, Void, (Game &game, u32 self)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 flags = u8_at(game, self + 0x8u);
    answer = flags & 32u;
    if (answer != 0u) return;
    if ((flags & 0x80u) != 0u) {
        {
            Frame frame(game, 0x10u);
            (void)func_08B5281C(game, word(game, self + 0x1Cu));
        }
        flags = u8_at(game, self + 0x8u);
    }
    answer_2 = flags & 127u;
    put8(game, self + 0x8u, static_cast<u8>(answer_2));
}

// Sets or clears bit 5 of the flag byte at +8.
GT_FUNCTION(0x08AF7374u, func_08AF7374, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    u32 flags = u8_at(game, self + 0x8u);
    if (enable != 0u) {
        flags |= 0x20u;
    } else {
        flags &= ~0x20u;
    }
    put8(game, self + 0x8u, static_cast<u8>(flags));
    return flags;
}

// func_08AF7398(this): refreshes the cached handle +0x8 (as func_08AF72A4) for the buffer +0x4 of half(+0x2)
// elements of 4 or 2 bytes (byte +0x1 is 3 for 4).
GT_FUNCTION(0x08AF7398u, func_08AF7398, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    const u32 flags = u8_at(game, self);
    if (static_cast<s8>(flags) < 0) return;
    const u32 element = u8_at(game, self + 0x1u) != 3u ? 2u : 4u;
    const u32 size = element * u16_at(game, self + 0x2u);
    {
        bool first = (flags & 1u) != 0u;
        u32 data = word(game, self + 0x4u);
        u32 out = self + 0x8u;
        Frame frame(game, 0x10u);
        answer = call_address(game, first ? 0x08B527B4u : 0x08B52814u, {0x88EBu, size, data}).v0;
        put(game, out, answer);
        if (first) put8(game, self, static_cast<u8>(u8_at(game, self) | 0x80u));
    }
}

// func_08AF7420(this): clears bit 7 of the first byte, calling func_08B5281C(the word at +0x8) first
// when it is set.
GT_FUNCTION(0x08AF7420u, func_08AF7420, Word, (Game &game, u32 self)) {
    u32 value = u8_at(game, self);
    if ((value & 0x80u) != 0u) {
        {
            Frame frame(game, 0x10u);
            (void)func_08B5281C(game, word(game, self + 0x8u));
        }
        value = u8_at(game, self);
    }
    put8(game, self, static_cast<u8>(value & 0x7Fu));
    return value & 0x7Fu;
}

// func_08AF7460(this, rect): func_08C3FEB8(rect, this + 0x94), then func_08B522BC(this, rect[0], rect[2],
// rect[1], rect[3]).
GT_FUNCTION(0x08AF7460u, func_08AF7460, Void, (Game &game, u32 self, u32 rect)) {
    {
        Frame frame(game, 0x10u);
        func_08C3FEB8(game, rect, self + 0x94u);
    }
    func_08B522BC(game, self, word(game, rect), word(game, rect + 0x8u), word(game, rect + 0x4u), word(game, rect + 0xCu));
}

GT_FUNCTION(0x08AF74ACu, func_08AF74AC, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x50u);
    const u32 count = static_cast<u16>(u16_at(game, self + 0x16u));
    const u32 begin = word(game, self + 0x1Cu);
    const u32 end = begin + (count << 5);
    const u32 vtable = 0x08AF7374u;
    put(game, frame.at(0x00u), vtable);
    put(game, frame.at(0x04u), 0u);
    put8(game, frame.at(0x08u), static_cast<u8>(flag));
    put(game, frame.at(0x18u), vtable);
    put(game, frame.at(0x1Cu), 0u);
    put8(game, frame.at(0x20u), static_cast<u8>(flag));
    return func_08C40088(game, frame.at(0x30u), begin, end, frame.at(0u));
}

// 0x08AF75DC (a0 = object): func_08C3FF20(base, base + (index << 5), block) with base = object[+0x1C], index = the halfword at +0x16
// and block = { 0x08AF7290, 0 } on the stack.
GT_FUNCTION(0x08AF75DCu, func_08AF75DC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 index = u16_at(game, self + 0x16u);
    const u32 base = word(game, self + 0x1Cu);
    const u32 block = frame.at(0u);
    put(game, block, 0x08AF7290u);
    put(game, block + 4u, 0u);
    return static_cast<u32>(func_08C3FF20(game, base, base + (index << 5), block));
}

// func_08AF7684(this, x): func_08C4045C(x, this); marks the byte at +0xB when x's range (+0x0 / +0x4,
// or +0xC set) is not empty.
GT_FUNCTION(0x08AF7684u, func_08AF7684, Void, (Game &game, u32 self, u32 x)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_08C4045C(game, x, self);
    }
    answer = word(game, x + 0xCu);
    kept_v1 = word(game, x + 0x4u);
    if (answer == 0u && kept_v1 == 0u) return;
    const u32 first = word(game, x);
    if (first != kept_v1) put8(game, self + 0xBu, 1u);
}

GT_FUNCTION(0x08AF76E8u, func_08AF76E8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C4063C(game, a1, (a0 + 0x4u));
}

// func_08AF76F8(this, x): func_08C406A4(x, this + 8, the half +0x4) (tail call).
GT_FUNCTION(0x08AF76F8u, func_08AF76F8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C406A4(game, a1, a0 + 8u, u16_at(game, a0 + 4u));
}

GT_FUNCTION(0x08AF770Cu, func_08AF770C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C407B4(game, a1, (a0 + 0x4u));
}

// func_08AF771C(this, base): relocates a loaded track block to its new address and data base — the pointer
// fields (+0xC, +0x18, +0x1C, +0x28, +0x2C, +0x30, +0x38, counts beside them) fixed by the
// func_08C3FEB8 family from {this - old this, base - old base}.
GT_FUNCTION(0x08AF771Cu, func_08AF771C, Void, (Game &game, u32 self, u32 base)) {
    Frame frame(game, 0x20u);
    const u32 old_self = word(game, self + 0x8u), old_base = word(game, self + 0x20u);
    const u32 delta = frame.at(0u);
    put(game, delta + 0x4u, base - old_base);
    put(game, delta + 0x0u, self - old_self);
    put(game, delta + 0xCu, old_base);
    put(game, delta + 0x8u, old_self);
    if (base == 0u) {
        put(game, delta + 0xCu, 0u);
        put(game, delta + 0x4u, 0u);
    }
    put(game, self + 0x20u, base);
    put(game, self + 0x8u, self);
    (void)func_08C3FEB8(game, delta, self + 0xCu);
    (void)func_08C403CC(game, delta, self + 0x18u, u16_at(game, self + 0x14u));
    (void)func_08C40554(game, delta, self + 0x1Cu, u16_at(game, self + 0x16u));
    (void)func_08C4081C(game, delta, self + 0x28u, u16_at(game, self + 0x24u));
    (void)func_08C404C4(game, delta, self + 0x2Cu, u16_at(game, self + 0x26u));
    (void)func_08C401C4(game, delta, self + 0x30u);
    func_08C40724(game, delta, self + 0x38u, u16_at(game, self + 0x34u));
}

// func_08AF7A70(this, kind, x): func_08AF77DC(entry, x) for each 28-byte entry of `kind` (all for a
// negative kind).
GT_FUNCTION(0x08AF7A70u, func_08AF7A70, Void, (Game &game, u32 self, u32 a1, float x)) {
    const auto kind = static_cast<s32>(a1);
    Frame frame(game, 0x30u);
    for (s32 i = 0; i < static_cast<s32>(u16_at(game, self + 0x34u)); ++i) {
        const u32 entry = word(game, self + 0x38u) + static_cast<u32>(i) * 28u;
        if (kind < 0 || u8_at(game, entry) == static_cast<u32>(kind))
            func_08AF77DC(game, entry, x);
    }
}

// True when the value lies in the global range.
GT_FUNCTION(0x08AF7C24u, func_08AF7C24, Word, (Game &game, s32 high_side)) {
    const s32 low_side = static_cast<s32>(static_cast<u32>(high_side));
    u32 inside = 1u;
    if (low_side < static_cast<s32>(word(game, 0x08D47264u))) inside = 0u;
    else if (static_cast<s32>(word(game, 0x08D47268u)) < high_side) inside = 0u;
    return inside;
}

// True when the interval [a0, a1] touches the global range.
GT_FUNCTION(0x08AF7C58u, func_08AF7C58, Word, (Game &game, s32 high_side, s32 low_side)) {
    u32 inside = 1u;
    if (low_side < static_cast<s32>(word(game, 0x08D47264u))) inside = 0u;
    else if (static_cast<s32>(word(game, 0x08D47268u)) < high_side) inside = 0u;
    return inside;
}

// func_08AF7CC4(i): draws sprite i of the table at 0x08D471C4 (16 bytes each, i offset by 0x08D471BC) with
// the GU calls — unless an owner is set (0x08D471C0), which draws its own 152-byte entry (func_08AF6CE0).
GT_FUNCTION(0x08AF7CC4u, func_08AF7CC4, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 index = word(game, 0x08D471BCu) + a0;
    if (const u32 owner = word(game, 0x08D471C0u); owner != 0u) {
        func_08AF6CE0(game, word(game, owner + 24u) + index * 152u);
        return;
    }
    if (static_cast<s32>(index) >= 4) return;
    const u32 entry = 0x08D471C4u + (index << 4);
    answer = word(game, entry);
    if (answer == 0u) return;
    {
        Frame frame(game, 0x10u);
        (void)func_08B571D0(game, 0xFFFFFFFFu);
        (void)func_08B55AF8(game, 0u, word(game, entry), word(game, entry + 12u), word(game, entry + 4u));
        (void)func_08B55924(game, 0u, word(game, entry + 4u), word(game, entry + 8u));
        (void)func_08B55820(game, 1.0f, 1.0f);
        (void)func_08B557E0(game, 0.0f, 0.0f);
        for (const auto [state, value] : {std::pair{3u, 1u}, std::pair{4u, 1u}, std::pair{2u, 0x8000u}, std::pair{0u, 0u},
                                          std::pair{8u, 0u}})
            (void)func_08B55AAC(game, state, value);
    }
    func_08B55AAC(game, 9u, 0u);
}

// func_08AF7DF4(x in $f12, y in $f13, z in $f14): sets the global vector at 0x08D47204.
GT_FUNCTION(0x08AF7DF4u, func_08AF7DF4, Void, (Game &game, float f0, float f1, float f2)) {
    constexpr u32 kGlobalVec3 = 0x08D47204u;
    put(game, kGlobalVec3 + 0x8u, std::bit_cast<u32>(f2));
    put(game, kGlobalVec3, std::bit_cast<u32>(f0));
    put(game, kGlobalVec3 + 0x4u, std::bit_cast<u32>(f1));
}

// func_08AF7E0C(x, y, z): func_08B57D6C with each coordinate multiplied by the global scale.
GT_FUNCTION(0x08AF7E0Cu, func_08AF7E0C, Void, (Game &game, float f0, float f1, float f2)) {
    constexpr u32 kScaleBy = 0x08D47204u;
    const float next_f2 = hot::psp_mul(float_at(game, kScaleBy + 0x8u), f2);
    const float next_f0 = hot::psp_mul(float_at(game, kScaleBy), f0);
    const float next_f1 = hot::psp_mul(float_at(game, kScaleBy + 0x4u), f1);
    func_08B57D6C(game, next_f0, next_f1, next_f2);
}

GT_FUNCTION(0x08AF7E30u, func_08AF7E30, Word, (Game &game)) {
    return word(game, 0x08D47290u);
}

GT_FUNCTION(0x08AF7E3Cu, func_08AF7E3C, Word, (Game &game)) {
    return word(game, 0x08D4728Cu);
}

GT_FUNCTION(0x08AF7E48u, func_08AF7E48, Word, (Game &game)) {
    return word(game, 0x08D47288u);
}

// Clears five global words.
GT_FUNCTION(0x08AF7E54u, func_08AF7E54, Void, (Game &game)) {
    put(game, 0x08D47290u, 0u);
    put(game, 0x08D47278u, 0u);
    put(game, 0x08D4727Cu, 0u);
    put(game, 0x08D4728Cu, 0u);
    put(game, 0x08D47288u, 0u);
}

GT_FUNCTION(0x08AF7E84u, func_08AF7E84, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08AF7E8Cu, func_08AF7E8C, Float, (Game &)) {
    return 0.0f;
}

// Stores the byte a0 at 0x08D47275.
GT_FUNCTION(0x08AF7E94u, func_08AF7E94, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47275u, static_cast<u8>(a0));
    return 0x08D40000u;
}

// Stores the byte a0 at 0x08D47274.
GT_FUNCTION(0x08AF7EA0u, func_08AF7EA0, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47274u, static_cast<u8>(a0));
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7EACu, func_08AF7EAC, Void, (Game &game, float f0)) {
    put(game, 0x08CE0A14u, std::bit_cast<u32>(f0));
}

// Sets the word at 0x08D472B0 to 1.
GT_FUNCTION(0x08AF7EB8u, func_08AF7EB8, Word, (Game &game)) {
    put(game, 0x08D472B0u, 1u);
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7EC8u, func_08AF7EC8, Word, (Game &game)) {
    put(game, 0x08D472B0u, 0u);
    return ((0x08D472B0u + 0x8000u) & 0xFFFF0000u);
}

// Is the global state equal to 1.
GT_FUNCTION(0x08AF7ED4u, func_08AF7ED4, Word, (Game &game)) {
    return word(game, 0x08D472B0u) == 1u ? 1u : 0u;
}

GT_FUNCTION(0x08AF7EE8u, func_08AF7EE8, Void, (Game &game, u32 a0)) {
    put(game, 0x08D472B4u, a0);
}

// Stores the byte a0 at 0x08D472B8.
GT_FUNCTION(0x08AF7EF4u, func_08AF7EF4, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D472B8u, static_cast<u8>(a0));
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7F00u, func_08AF7F00, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    result = word(game, 0x08CE0A08u);
    put(game, 0x08CE0A08u, a0);
    return result;
}

// Stores four floats into globals.
GT_FUNCTION(0x08AF7F10u, func_08AF7F10, Void, (Game &game, float f0, float f1, float f2, float f3)) {
    put_float(game, 0x08CE0A1Cu, f0);
    put_float(game, 0x08D47270u, f1);
    put_float(game, 0x08D4726Cu, f2);
    put_float(game, 0x08CE0A18u, f3);
}

GT_FUNCTION(0x08AF7F34u, func_08AF7F34, Void, (Game &game, u32 a0)) {
    put(game, 0x08CE0A04u, a0);
}

// Stores the byte a0 at 0x08CE0A0C.
GT_FUNCTION(0x08AF7F40u, func_08AF7F40, Word, (Game &game, u32 a0)) {
    put8(game, 0x08CE0A0Cu, static_cast<u8>(a0));
    return 0x08CE0000u;
}

// Stores the byte a0 at 0x08D47214.
GT_FUNCTION(0x08AF7F4Cu, func_08AF7F4C, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47214u, static_cast<u8>(a0));
    return 0x08D40000u;
}

// func_0895DC6C with other constants:
GT_FUNCTION(0x08AF7F58u, func_08AF7F58, Word, (Game &game)) {
    return u8_at(game, 0x08D47214u);
}

// Stores the byte a0 at 0x08D47213.
GT_FUNCTION(0x08AF7F64u, func_08AF7F64, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47213u, static_cast<u8>(a0));
    return 0x08D40000u;
}

// Stores the byte a0 at 0x08D47212.
GT_FUNCTION(0x08AF7F70u, func_08AF7F70, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47212u, static_cast<u8>(a0));
    return 0x08D40000u;
}

// Stores the byte a0 at 0x08D47211.
GT_FUNCTION(0x08AF7F7Cu, func_08AF7F7C, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47211u, static_cast<u8>(a0));
    return 0x08D40000u;
}

// Stores the byte a0 at 0x08D47210.
GT_FUNCTION(0x08AF7F88u, func_08AF7F88, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47210u, static_cast<u8>(a0));
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7F94u, func_08AF7F94, Word, (Game &game)) {
    return u8_at(game, 0x08D47212u);
}

// Stores the byte a0 at 0x08D47259.
GT_FUNCTION(0x08AF7FA0u, func_08AF7FA0, Word, (Game &game, u32 a0)) {
    put8(game, 0x08D47259u, static_cast<u8>(a0));
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7FACu, func_08AF7FAC, Word, (Game &game)) {
    return u8_at(game, 0x08D47259u);
}

// Increments a global counter.
GT_FUNCTION(0x08AF7FB8u, func_08AF7FB8, Word, (Game &game)) {
    const u32 count = word(game, 0x08D47294u) + 1u;
    put(game, 0x08D47294u, count);
    return count;
}

GT_FUNCTION(0x08AF7FCCu, func_08AF7FCC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AF7FD4u, func_08AF7FD4, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0xB2BBB3CDu == 0u ? 1u : 0u;
}

// Fills a descriptor at a1 from the header at a0: +0 points to a0, +0xC to a1+0x30, and +0x14 / +0x10
// advance by the two 16-bit counts at a0+0x20 and a0+0x1E (times 4); v0 = a1.
GT_FUNCTION(0x08AF7FF8u, func_08AF7FF8, Word, (Game &game, u32 header, u32 out)) {
    u32 cursor = out + 0x30u;
    put(game, out + 0xCu, cursor);
    cursor += static_cast<u32>(u16_at(game, header + 0x20u)) << 2;
    put(game, out + 0x14u, cursor);
    const u32 second = static_cast<u32>(u16_at(game, header + 0x1Eu));
    put(game, out, header);
    cursor += second << 2;
    put(game, out + 0x10u, cursor);
    return out;
}

} // namespace gt::game
