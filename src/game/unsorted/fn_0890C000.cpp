// Functions from 0890C000 on, in address order.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Scales the float vector at a1 (x, y, z, w) by the scalar f12 into the vector at a0; w is copied, not scaled.
// Products are taken in the operand order of the original. v0 = a0.
GT_FUNCTION(0x0890E370u, func_0890E370, Word, (Game &game, u32 dst, u32 src, float scale)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, src);
    kept_f1 = hot::psp_mul(kept_f1, scale);
    put(game, dst, bits_of(kept_f1));
    kept_f0 = float_at(game, src + 4u);
    kept_f0 = hot::psp_mul(scale, kept_f0);
    put(game, dst + 4u, bits_of(kept_f0));
    kept_f1 = float_at(game, src + 8u);
    const float next_f0 = hot::psp_mul(scale, kept_f1);
    put(game, dst + 8u, bits_of(next_f0));
    kept_f0 = float_at(game, src + 0xCu);
    put(game, dst + 0xCu, bits_of(kept_f0));
    return dst;
}

// func_0890E3A4(flag, x, y, z) -> func_08B57D90(p, (y - p * k) / (1 - k)) for k = min(z, 0.99) and p =
// flag ? -1000000 : x.
GT_FUNCTION(0x0890E3A4u, func_0890E3A4, Word, (Game &game, u32 a0, float x, float y, float z)) {
    const float limit = std::bit_cast<float>(0x3F7D70A4u);
    const float k = z < limit ? z : limit;
    const float p = (a0 & 0xFFu) != 0u ? -1000000.0f : x;
    const float q = (y - hot::psp_mul(p, k)) / (1.0f - k);
    Frame frame(game, 0x30u);
    return func_08B57D90(game, p, q);
}

// func_0890E41C(self, mode, size): sets up a pass of four draw-state objects (the ids 0x65 .. 0x68 of func_08B57AB8 / func_08B57820 / func_08B57968, with the matrices func_08B567F4 writes to sp + 0x50 and sp + 0x90). func_08AF83AC(), func_08B56A00(1), func_08B567F4(sp + 0x50), then func_08AF2924(mode): non-zero gives func_08AF4B4C(sp + 0x50; f12 = self[4], f13 = self[0xC]) and func_08B568DC(sp + 0x50); zero gives f20 = self[4] * func_08B84A2C(0.30...f (0x3E9C88BB), self[8]) and func_08AF4B4C(sp + 0x50; f12 = f20 * func_08B84A2C(sp[0x64], self[8]), f13 = self[0xC]) and func_08B568DC. Then func_08B56A00(0), func_08AF7DF4(self[0x20], self[0x24], self[0x28]), func_08AF7E0C(1.0f, 1.0f, 1.0f) and func_0890E3A4(0; self[0x30], self[0x34], self[0x38]). The records at sp, sp + 0x10 and sp + 0x20 come from func_0890E370(sp + 16 * k, src; f12 = 0.5f (or the entry 0.5f * size[k] for k = 0, 1 and size[2] for k = 2 when size is not null)) with src = self + 0x4C, self + 0x5C (s0 + 0x20, s0 = self + 0x3C) and self + 0x6C (k = 2 only when size is not null; else s3 stays s0 + 0x30 itself). Eleven func_08B57AB8 / func_08B57820 / func_08B57968 calls bind them to the ids 0x65, 0x66 and 0x67 (0x67 also gets the four floats sp[0x98], sp[0xA8], sp[0xB8], 0.0f), 180.0f is the f12 of every func_08B57968; func_08B5371C(1, 0, 1, 2), func_08B58874(0x65), func_08B54FB8(0x66 .. 0x68), the vector (self[0x3DC], self[0x3E0], self[0x3E4], 1.0f) goes to func_08B57780(0, sp + 0x40), func_08B58874(0x64) and the tail of the function is func_08B52DDC(self[0x10] three times, 1.0f); v0 = its result.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (size != 0u) half = psp_mul(float_at(rt, size), half);`; `if (size != 0u) half = psp_mul(float_at(rt, size + 4u), half);`; `if (size != 0u) s3 = call_setf(rt, ctx, 0x0890E370u, {frame.at(0x20u), s3}, {float_at(rt, size + 8u)}).v0;`.
GT_FUNCTION(0x0890E41Cu, func_0890E41C, Word, (Game &game, u32 self, u32 mode, u32 size)) {
    Frame frame(game, 0x100u);
    const u32 matrix = frame.at(0x50u);
    func_08AF83AC(game);
    func_08B56A00(game, 1u);
    func_08B567F4(game, matrix);
    if (func_08AF2924(game, mode) != 0u) {
        func_08AF4B4C(game, matrix, float_at(game, self + 4u), float_at(game, self + 0xCu));
    } else {
        float f20 = float_at(game, self + 4u);
        const float scale = func_08B84A2C(game, std::bit_cast<float>(0x3E9C88BBu), float_at(game, self + 8u));
        f20 = hot::psp_mul(f20, scale);
        const float factor = func_08B84A2C(game, float_at(game, frame.at(0x64u)), float_at(game, self + 8u));
        func_08AF4B4C(game, matrix, hot::psp_mul(f20, factor), float_at(game, self + 0xCu));
    }
    func_08B568DC(game, matrix);
    func_08B56A00(game, 0u);
    func_08AF7DF4(game, float_at(game, self + 0x20u), float_at(game, self + 0x20u + 4u), float_at(game, self + 0x20u + 8u));
    const u32 s0 = self + 0x3Cu;
    func_08AF7E0C(game, 1.0f, 1.0f, 1.0f);
    func_0890E3A4(game, 0u, float_at(game, self + 0x30u), float_at(game, self + 0x34u), float_at(game, self + 0x38u));
    float half = 0.5f;
    if (size != 0u) half = hot::psp_mul(float_at(game, size), half);
    const u32 id_65_0 = func_0890E370(game, frame.at(0u), self + 0x4Cu, half);
    half = 0.5f;
    if (size != 0u) half = hot::psp_mul(float_at(game, size + 4u), half);
    const u32 id_65_1 = func_0890E370(game, frame.at(0x10u), s0 + 0x20u, half);
    u32 s3 = s0 + 0x30u;
    if (size != 0u) s3 = func_0890E370(game, frame.at(0x20u), s3, float_at(game, size + 8u));
    func_08B57AB8(game, 0x65u, 0u, id_65_0);
    func_08B57AB8(game, 0x65u, 1u, id_65_1);
    func_08B57AB8(game, 0x65u, 4u, s3);
    func_08B57AB8(game, 0x65u, 0xDu, s0);
    const float turn = std::bit_cast<float>(0x43340000u);
    func_08B57968(game, 0x65u, 7u, turn);
    func_08B57AB8(game, 0x66u, 0u, id_65_0);
    func_08B57AB8(game, 0x66u, 1u, id_65_1);
    func_08B57820(game, 0x66u, 4u, 0u);
    func_08B57AB8(game, 0x66u, 0xDu, s0);
    func_08B57968(game, 0x66u, 7u, turn);
    func_08B56A00(game, 0u);
    func_08B567F4(game, frame.at(0x90u));
    put(game, frame.at(0x30u), word(game, frame.at(0x98u)));
    put(game, frame.at(0x38u), word(game, frame.at(0xB8u)));
    put(game, frame.at(0x34u), word(game, frame.at(0xA8u)));
    put(game, frame.at(0x3Cu), 0u);
    func_08B57820(game, 0x67u, 0u, 0u);
    func_08B57820(game, 0x67u, 1u, 0u);
    func_08B57AB8(game, 0x67u, 4u, s3);
    func_08B57AB8(game, 0x67u, 0xDu, frame.at(0x30u));
    func_08B57968(game, 0x67u, 7u, turn);
    func_08B5371C(game, 1u, 0u, 1u, 2u);
    func_08B58874(game, 0x65u);
    func_08B54FB8(game, 0x66u);
    func_08B54FB8(game, 0x67u);
    func_08B54FB8(game, 0x68u);
    put(game, frame.at(0x40u), word(game, self + 0x3DCu));
    put(game, frame.at(0x44u), word(game, self + 0x3DCu + 4u));
    put(game, frame.at(0x48u), word(game, self + 0x3DCu + 8u));
    put_float(game, frame.at(0x4Cu), 1.0f);
    func_08B57780(game, 0u, frame.at(0x40u));
    func_08B58874(game, 0x64u);
    const float size_value = float_at(game, self + 0x10u);
    return func_08B52DDC(game, size_value, size_value, size_value, 1.0f);
}

// Static constructor: builds the two singletons' records.
GT_FUNCTION(0x0890E764u, func_0890E764, Word, (Game &game, u32 initialize, u32 priority)) {
    Frame frame(game, 0x10u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 first = func_08B9BFC0(game);
    const u32 first_value = func_08B9BF48(game);
    put(game, first + 0x8u, first_value);
    put(game, first + 0x4u, 0x08CA175Cu);
    const u32 second = func_08B9BED0(game);
    const u32 second_value = func_08B9BFC0(game);
    put(game, second + 0x8u, second_value);
    put(game, second + 0x4u, 0x08CA1768u);
    return 0x08CA1768u;
}

// func_0892A3E4 with other constants:
GT_FUNCTION(0x0890F1A0u, func_0890F1A0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

// func_0890F1B0(this): +0x8 = +0x0 = +0x4 = 0.
GT_FUNCTION(0x0890F1B0u, func_0890F1B0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0890F65Cu, func_0890F65C, Void, (Game &)) {
}

// 0x0890F90C (a0 = object, a1 = argument, a2 = holder with a vtable, f12 = scale): the holder's virtuals +0x6C and +0x7C and the object's bytes
// +0 / +1 pick a pair (f1, f2): (10, 0) | (0.5, 1) | (1, 0); it is stored at +0x18 + {0xC, 4, 8}; then 0x082B47B4(a1, f12 = x * x * y with
// x = +0x18, y = +4), 0x082B4BDC(a0 + 8, scale) and a tail call of 0x082B4BDC(a0 + 0x18, scale).
GT_FUNCTION(0x0890F90Cu, func_0890F90C, Void, (Game &game, u32 object, u32 argument_value, u32 holder, float scale)) {
    const u32 block = object + 0x18u;
    {
        Frame frame(game, 0x20u);
        float f1;
        float f2;
        const u32 first = call_pointer(game, word(game, word(game, holder) + 0x6Cu), {holder}, {scale}).v0;
        bool far_pair = false;
        if (first == 0u) {
            far_pair = true;
        } else {
            const u32 second = call_pointer(game, word(game, word(game, holder) + 0x7Cu), {holder}).v0;
            if (second != 0u) {
                far_pair = true;
            } else if (u8_at(game, object) != 0u) {
                far_pair = true;
            }
        }
        if (far_pair) {
            f1 = 10.0f;
            f2 = 0.0f;
        } else if (u8_at(game, object + 1u) != 0u) {
            f1 = 0.5f;
            f2 = 1.0f;
        } else {
            f1 = 1.0f;
            f2 = 0.0f;
        }
        put_float(game, block + 0xCu, f1);
        put_float(game, block + 0x4u, f2);
        put_float(game, block + 0x8u, f1);
        const float x = float_at(game, object + 0x18u);
        const float y = float_at(game, object + 0x4u);
        const float product = hot::psp_mul(x, hot::psp_mul(x, y));
        func_08AB87B4(game, argument_value, product);
        func_08AB8BDC(game, object + 8u, scale);
    }
    func_08AB8BDC(game, block, scale);
}

// func_0890FA6C with other constants:
GT_FUNCTION(0x0890FA08u, func_0890FA08, Void, (Game &game, u32 self)) {
    put8(game, self + 1u, 1u);
    put(game, self + 4u, 0x3F800000u);
    put8(game, self, 0u);
    put8(game, self + 2u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_08AB8B80(game, self + 8u);
        (void)func_08AB8B80(game, self + 24u);
    }
    put8(game, self + 41u, 0xFFu);
    put8(game, self + 40u, 0xFFu);
    put8(game, self + 42u, 0u);
    put(game, self + 44u, 0u);
    func_0890F878(game, self);
}

// func_0890FA6C(this): byte +0x1 = 1, +0x4 = 1.0, bytes +0x0 = +0x2 = 0, func_08AB8B80(this + 8) and (this + 0x18),
// bytes +0x29 = +0x28 = -1, byte +0x2A = 0, +0x2C = 0, then func_0890F878(this) (tail call).
GT_FUNCTION(0x0890FA6Cu, func_0890FA6C, Word, (Game &game, u32 self)) {
    put8(game, self + 1u, 1u);
    put(game, self + 4u, 0x3F800000u);
    put8(game, self, 0u);
    put8(game, self + 2u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_08AB8B80(game, self + 8u);
        (void)func_08AB8B80(game, self + 24u);
    }
    put8(game, self + 41u, 0xFFu);
    put8(game, self + 40u, 0xFFu);
    put8(game, self + 42u, 0u);
    put(game, self + 44u, 0u);
    return func_0890F878(game, self);
}

// func_0890FDA4(this, a, b, list, x): with a and a list, a pending reset (+0x2) first clears this (func_08AB8870(a),
// +0x28 / +0x29 = 0xFF, +0x2A, +0x8, +0x18 = 0, +0x80 / +0x84 = 0xDEADBEEF); then, when the list has items
// (virtual +0x8), func_0890F90C(this, a, b, x) and func_0890FC28(this, a, b, list, x).
GT_FUNCTION(0x0890FDA4u, func_0890FDA4, Void, (Game &game, u32 self, u32 a, u32 b, u32 list, float x)) {
    u32 answer = 0u;
    if (a == 0u || list == 0u) return;
    {
        Frame frame(game, 0x30u);
        if (u8_at(game, self + 2u) != 0u) {
            put8(game, self + 2u, 0u);
            (void)func_08AB8870(game, a);
            put8(game, self + 41u, 0xFFu);
            put8(game, self + 40u, 0xFFu);
            put8(game, self + 42u, 0u);
            put(game, self + 8u, 0u);
            put(game, self + 24u, 0u);
            put(game, self + 128u, 0xDEADBEEFu);
            put(game, self + 132u, 0xDEADBEEFu);
        }
        answer = call_pointer(game, word(game, word(game, list) + 8u), {list}).v0;
        if (static_cast<s32>(answer) <= 0) return;
        (void)func_0890F90C(game, self, a, b, x);
    }
    func_0890FC28(game, self, a, b, list, x);
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x0890FEB0 (208 insns): per-frame update of a camera-like object (self = a0, out = a1, obj = a2 with a vtable).
// The float argument (f12) is kept across the calls. Frame 0x80.
GT_FUNCTION(0x0890FEB0u, func_0890FEB0, Word, (Game &game, u32 self, u32 out, u32 obj, float fa)) {
    Frame frame(game, 0x80u);
    const u32 state = call_pointer(game, word(game, word(game, obj) + 0x24u), {obj}, {fa}).v0;
    const s32 st = s8_at(game, self + 0x28u);
    const u32 old80 = word(game, self + 0x80u);
    put(game, self + 0x80u, state);

    bool rebuild;
    if (st < 0) {
        put8(game, self + 0x28u, 0);
        rebuild = true;
    } else {
        rebuild = state != old80;
    }

    // `sw $v0/$a0, 0x30($sp)` on both paths: a0 = self + 0x70 (the delay slot of the compare), reloaded for 0x08AB8930 below
    put(game, frame.at(0x30u), self + 0x70u);

    if (rebuild) {
        put_float(game, self + 0x58u, float_at(game, self + 0x30u));
        put_float(game, self + 0x5Cu, float_at(game, self + 0x34u));
        put_float(game, self + 0x60u, float_at(game, self + 0x38u));
        put_float(game, self + 0x64u, float_at(game, self + 0x3Cu));
        put_float(game, self + 0x68u, float_at(game, self + 0x40u));
        put_float(game, self + 0x6Cu, float_at(game, self + 0x44u));
        put_float(game, self + 0x70u, float_at(game, self + 0x48u));
        put_float(game, self + 0x74u, float_at(game, self + 0x4Cu));
        put_float(game, self + 0x78u, float_at(game, self + 0x50u));
        put_float(game, self + 0x7Cu, float_at(game, self + 0x54u));

        const u32 ub = u8_at(game, self + 0x28u);
        const s32 ramp_flag = s8_at(game, self + 0x2Au);
        const s32 flipped = static_cast<s8>(1 - static_cast<s32>(ub));  // `seb`
        put8(game, self + 0x28u, static_cast<u32>(flipped));
        s32 other = -1;
        if (ramp_flag != 0) other = static_cast<s8>(1 - flipped);
        put8(game, self + 0x29u, static_cast<u32>(other));
        put_float(game, self + 0x0Cu, 1.0f);
        put(game, self + 0x08u, 0);

        const u32 mode = call_pointer(game, word(game, word(game, obj) + 0x60u), {obj}).v0;
        const float interval = (mode == 4u) ? 2.0f : 10.0f;
        put_float(game, self + 0x14u, interval);
        put_float(game, self + 0x10u, interval);
        func_08AB8720(game, out);
    }

    // Common tail (both paths).
    const u32 scratch = frame.at(0x0Cu);
    call_pointer(game, word(game, word(game, obj) + 0x10u), {obj, scratch});
    put_float(game, self + 0x30u, float_at(game, scratch));
    put_float(game, self + 0x34u, float_at(game, scratch + 4u));
    put_float(game, self + 0x38u, float_at(game, scratch + 8u));

    call_pointer(game, word(game, word(game, obj) + 0x14u), {obj, frame.at(0x18u)});
    put_float(game, self + 0x48u, float_at(game, frame.at(0x18u)));
    put_float(game, self + 0x4Cu, float_at(game, frame.at(0x1Cu)));
    put_float(game, self + 0x50u, float_at(game, frame.at(0x20u)));
    put_float(game, self + 0x54u, float_at(game, frame.at(0x24u)));

    call_pointer(game, word(game, word(game, obj) + 0x18u), {obj, scratch});
    put_float(game, self + 0x3Cu, float_at(game, scratch));
    put_float(game, self + 0x40u, float_at(game, scratch + 4u));
    put_float(game, self + 0x44u, float_at(game, scratch + 8u));

    put8(game, self + 0x2Au, 1u);
    func_08AB8A28(game, out, static_cast<u32>(s8_at(game, self + 0x28u)), self + 0x30u);
    func_08AB8930(game, out, static_cast<u32>(s8_at(game, self + 0x28u)), self + 0x48u);
    func_08AB8A04(game, out, static_cast<u32>(s8_at(game, self + 0x28u)), self + 0x3Cu);

    // The +0x64..+0x6C floats go to the stack argument, then the call takes f12 (the entry's f12, kept in f20).
    const u32 vec = frame.at(0x00u);
    put_float(game, vec, float_at(game, self + 0x64u));
    put_float(game, vec + 4u, float_at(game, self + 0x68u));
    put_float(game, vec + 8u, float_at(game, self + 0x6Cu));
    func_08B4A5E8(game, vec, fa);

    func_08B4AA34(game, self + 0x58u, self + 0x58u, vec);
    func_08AB8A28(game, out, static_cast<u32>(1 - s8_at(game, self + 0x28u)), self + 0x58u);
    func_08AB8930(game, out, static_cast<u32>(1 - s8_at(game, self + 0x28u)), word(game, frame.at(0x30u)));
    func_08AB8A04(game, out, static_cast<u32>(1 - s8_at(game, self + 0x28u)), self + 0x64u);
    func_08AB897C(game, out, static_cast<u32>(s8_at(game, self + 0x28u)), 0u, float_at(game, self + 0x08u));

    const s32 side = s8_at(game, self + 0x28u);
    const s32 ramp = s8_at(game, self + 0x29u);
    float blend = 0.0f;
    if (ramp >= 0) blend = 1.0f - float_at(game, self + 0x08u);
    return func_08AB897C(game, out, static_cast<u32>(1 - side), 1u, blend);
}

} // namespace gt::game
