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

// Draws the three nested slices of the scene described by block, using owner for the shared source object,
// then releases the slices and returns the result of the last release call.
GT_FUNCTION(0x0890E900u, func_0890E900, Word, (Game &game, u32 block, u32 owner)) {
    Frame frame(game, 0x470u);
    put(game, frame.at(0x408u), block);
    put(game, frame.at(0x40Cu), owner);
    const u32 source = func_08AF2834(game, owner);
    const s32 rows = static_cast<s32>(word(game, source + 0x18u));
    const s32 count = static_cast<s32>(word(game, source + 0x1Cu));
    for (u32 slice = 0u; slice < 3u; ++slice) func_08AFB4B4(game, frame.at(0xF0u + 0xD4u * slice));

    const s32 half_h = static_cast<s32>(static_cast<u32>(rows) + (static_cast<u32>(rows) >> 31u)) >> 1;
    const s32 half_v = static_cast<s32>(static_cast<u32>(count) + (static_cast<u32>(count) >> 31u)) >> 1;
    put(game, frame.at(0x404u), static_cast<u32>(half_h));
    func_08AFAD8C(game, frame.at(0xF0u), static_cast<u32>(half_h), static_cast<u32>(half_v), 0u, 0u, 0u);
    const s32 quarter_h = (rows < 0 ? rows + 3 : rows) >> 2;
    const s32 quarter_v = (count < 0 ? count + 3 : count) >> 2;
    func_08AFAD8C(game, frame.at(0x1C4u), static_cast<u32>(quarter_h), static_cast<u32>(quarter_v), 0u, 0u, 0u);
    const s32 eighth_h = (rows < 0 ? rows + 7 : rows) >> 3;
    const s32 eighth_v = (count < 0 ? count + 7 : count) >> 3;
    put(game, frame.at(0x400u), static_cast<u32>(eighth_h));
    func_08AFAD8C(game, frame.at(0x298u), static_cast<u32>(eighth_h), static_cast<u32>(eighth_v), 0u, 0u, 0u);

    // A slice without its +4 or +8 word is not drawn: the three slices are released without the source.
    const bool empty = word(game, frame.at(0xF4u)) == 0u || word(game, frame.at(0xF8u)) == 0u ||
                       word(game, frame.at(0x1C8u)) == 0u || word(game, frame.at(0x1CCu)) == 0u ||
                       word(game, frame.at(0x29Cu)) == 0u || word(game, frame.at(0x2A0u)) == 0u;
    if (!empty) {
        func_08AFBF3C(game);
        func_08B58874(game, 0x6Du);
        call_virtual(game, source, 0x24u, {frame.at(0x370u), source});

        u32 from = frame.at(0x370u);
        u32 to = frame.at(0x68u);
        do {
            const u32 first_word = word(game, from);
            const u32 second_word = word(game, from + 4u);
            const u32 third_word = word(game, from + 8u);
            const u32 fourth_word = word(game, from + 0xCu);
            put(game, to, first_word);
            put(game, to + 4u, second_word);
            put(game, to + 8u, third_word);
            put(game, to + 0xCu, fourth_word);
            from += 0x10u;
            to += 0x10u;
        } while (from != frame.at(0x3F0u));
        const u32 tail_second = word(game, from + 4u);
        const u32 tail_first = word(game, from);
        put(game, to + 4u, tail_second);
        put(game, to, tail_first);
        const float half_h_float = static_cast<float>(static_cast<s32>(word(game, frame.at(0x404u))));
        func_08B52578(game, frame.at(0x68u));

        const float rows_float = static_cast<float>(rows);
        const float count_float = static_cast<float>(count);
        func_08B58874(game, 2u);
        func_08B5A838(game, 1.0f, 1.0f, 1.0f, 1.0f);

        call_virtual(game, frame.at(0xF0u), 0x18u, {frame.at(0xF0u)});
        func_0890E7DC(game, 0.0f, 0.0f, half_h_float, static_cast<float>(half_v), 0.0f, 0.0f,
                      rows_float, count_float);
        put(game, frame.at(0x410u), frame.at(0xF0u));
        call_virtual(game, frame.at(0xF0u), 0x3Cu, {frame.at(0xF0u), 0u, 0u});

        call_virtual(game, frame.at(0x1C4u), 0x18u, {frame.at(0x1C4u)});
        func_0890E7DC(game, 0.0f, 0.0f, static_cast<float>(quarter_h), static_cast<float>(quarter_v), 0.0f, 0.0f,
                      half_h_float, static_cast<float>(half_v));
        call_virtual(game, frame.at(0x1C4u), 0x3Cu, {frame.at(0x1C4u), 0u, 0u});

        call_virtual(game, frame.at(0x298u), 0x18u, {frame.at(0x298u)});
        const float eighth_h_float = static_cast<float>(static_cast<s32>(word(game, frame.at(0x400u))));
        func_0890E7DC(game, 0.0f, 0.0f, eighth_h_float, static_cast<float>(eighth_v), 0.0f, 0.0f,
                      static_cast<float>(quarter_h), static_cast<float>(quarter_v));

        func_08B56A00(game, 1u);
        func_08B567F4(game, frame.at(0x28u));

        const u32 block_ptr = word(game, frame.at(0x408u));
        const float matrix = float_at(game, frame.at(0x3Cu));
        const float depth = float_at(game, block_ptr + 0xCu);
        const float base = float_at(game, block_ptr + 0x8u);
        const float product = psp_mul(psp_mul(depth, matrix), 0.5f);
        const float range = depth / count_float;
        const float ratio = psp_mul(product, base) / (product + base);
        const float squared = psp_mul(ratio, ratio);
        const float remainder = psp_mul(base, squared);
        call_virtual(game, source, 0x18u, {source});

        func_08B58874(game, 0x70u);
        func_08B58874(game, 0x6Du);
        func_08B58A74(game, 0u);

        const u32 view = word(game, 0x08CDD7F4u);
        for (u32 slice = 0u; slice < 3u; ++slice) {
            const u32 object = frame.at(0xF0u + 0xD4u * slice);
            for (u32 step = 0u; step != 2u; ++step) {
                const u32 step_block = word(game, frame.at(0x408u));
                const float table = float_at(game, 0x08C8A5E4u + 4u * slice);
                const float depth_word = float_at(game, step_block + 0x4u);
                const float margin = ratio - float_at(game, step_block + 0x8u);
                float value = psp_mul(range, (table + static_cast<float>(step)) - 1.0f);
                value = psp_mul(value, depth_word);
                value = psp_mul(value, margin);
                put_float(game, frame.at(0x4u), remainder / (squared + value));
                put_float(game, frame.at(0x0u), remainder / (squared - value));
                call_virtual(game, object, 0x3Cu, {object, 0u, 0u});
                for (u32 edge = 0u; edge != 2u; ++edge) {
                    const float entry = float_at(game, frame.at(4u * edge));
                    if (entry < 0.0f) continue;
                    put_float(game, frame.at(0x10u), -entry);
                    put(game, frame.at(0x8u), view);
                    put(game, frame.at(0xCu), word(game, 0x08CDD7F4u + 4u));
                    put(game, frame.at(0x14u), word(game, 0x08CDD7F4u + 0xCu));
                    func_08B5A7F0(game, frame.at(0x18u), frame.at(0x8u));
                    const float second = float_at(game, frame.at(0x24u));
                    const float first = float_at(game, frame.at(0x20u));
                    if (first < -second) continue;
                    if (second < first) continue;
                    const float scaled = psp_mul(psp_mul(first / second, 0.5f) + 0.5f, 65535.0f);
                    func_08B55570(game, truncated_word(scaled));
                    func_08B587A8(game, edge != 0u ? 4u : 6u);
                    if (slice != 0u) {
                        func_08B54FB8(game, 0x8002u);
                        func_08B5A838(game, 1.0f, 1.0f, 1.0f, 1.0f);
                    } else {
                        func_08B58874(game, 0x8002u);
                        func_08B58444(game, 0x302u, 0x303u);
                        func_08B5A838(game, 1.0f, 1.0f, 1.0f, 0.5f);
                    }
                    const u32 drawn = word(game, frame.at(0x410u));
                    func_0890E7DC(game, 0.0f, 0.0f, rows_float, count_float, 0.0f, 0.0f,
                                  static_cast<float>(static_cast<s32>(word(game, drawn + 4u))),
                                  static_cast<float>(static_cast<s32>(word(game, drawn + 8u))));
                }
            }
            put(game, frame.at(0x410u), word(game, frame.at(0x410u)) + 0xD4u);
        }
        func_08B587A8(game, 5u);
        func_08B58A74(game, 1u);
        func_08B54FB8(game, 0x70u);
        func_08B56A00(game, 0u);
        func_08B58874(game, 0x6Du);
        func_08AF2864(game, word(game, frame.at(0x40Cu)));
    }

    u32 result = 0u;
    for (u32 slice = 0u; slice < 3u; ++slice) {
        const u32 object = frame.at(0x298u - 0xD4u * slice);
        result = call_virtual(game, object, 0u, {object}).v0;
    }
    return result;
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
