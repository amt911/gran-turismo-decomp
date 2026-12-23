// Structured rewrites of functions from 089164E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089164E8 {

using namespace gt::game::structured;

// Builds four quad output records (out, out+0x10, out+0x20, out+0x30) from a holder's vector (+4) and a parameter angle:
// two 0x088D32E0 samples are combined, cross products and unit vectors are computed, and the matrix 0x08B4A774 transforms each quad.
void func_089164E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0u);
    const u32 out = argument(ctx, 1u);
    const float parameter = float_argument(ctx, 0u);
    const u32 one = 0x3F800000u;
    const u32 half = 0x3F000000u;
    const u32 minus_half = 0xBF000000u;
    const u32 fifth = 0x3E4CCCCDu;
    const u32 six_fifths = 0x3F99999Au;
    GuestFrame frame(ctx, 0x100u);
    const u32 sp = frame.at(0u);
    const u32 first_quad = out;
    const u32 second_quad = out + 0x10u;
    const u32 third_quad = out + 0x20u;
    const u32 fourth_quad = out + 0x30u;
    call(rt, ctx, 0x088D32E0u, {sp + 0xCu, word(rt, holder + 4u), 6u}, {parameter});
    put(rt, sp + 0x28u, word(rt, sp + 0xCu));
    put(rt, sp + 0x2Cu, word(rt, sp + 0x10u));
    put(rt, sp + 0x30u, word(rt, sp + 0x14u));
    put(rt, sp + 0x34u, one);
    call(rt, ctx, 0x088D32E0u, {sp, word(rt, holder + 4u), 6u}, {parameter + 1.0f});
    const u32 first_x = word(rt, sp + 0x28u);
    const u32 first_y = word(rt, sp + 0x2Cu);
    const u32 first_z = word(rt, sp + 0x30u);
    const u32 sample_x = word(rt, sp + 0u);
    const u32 sample_y = word(rt, sp + 4u);
    const u32 sample_z = word(rt, sp + 8u);
    put(rt, sp + 0x18u, first_x);
    put(rt, sp + 0x1Cu, first_y);
    put(rt, sp + 0x20u, first_z);
    put(rt, sp + 0x38u, sample_x);
    put(rt, sp + 0x3Cu, sample_y);
    put(rt, sp + 0x40u, sample_z);
    put(rt, sp + 0xCu, sample_x);
    put(rt, sp + 0x10u, sample_y);
    put(rt, sp + 0x14u, sample_z);
    put(rt, sp + 0x5Cu, one);
    put(rt, sp + 0x34u, one);
    put(rt, sp + 0x44u, one);
    put(rt, sp + 0x24u, one);
    put(rt, sp + 0x58u, 0u);
    put(rt, sp + 0x60u, 0u);
    put(rt, sp + 0x64u, 0u);
    call(rt, ctx, 0x08B4A8D4u, {sp + 0x18u, sp + 0x18u, sp + 0x38u});
    put(rt, sp + 0x34u, one);
    put(rt, sp + 0x48u, word(rt, sp + 0x18u));
    put(rt, sp + 0x4Cu, word(rt, sp + 0x1Cu));
    put(rt, sp + 0x50u, word(rt, sp + 0x20u));
    put(rt, sp + 0x54u, 0u);
    const float first_length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {sp + 0x48u}));
    call(rt, ctx, 0x08B4A6A0u, {sp + 0x48u}, {1.0f / first_length});
    put(rt, sp + 0x64u, 0u);
    const float second_length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {sp + 0x58u}));
    call(rt, ctx, 0x08B4A6A0u, {sp + 0x58u}, {1.0f / second_length});
    call(rt, ctx, 0x08B4A82Cu, {sp + 0x78u, sp + 0x58u, sp + 0x48u});
    const u32 cross_x = word(rt, sp + 0x78u);
    const u32 cross_y = word(rt, sp + 0x7Cu);
    const u32 cross_z = word(rt, sp + 0x80u);
    put(rt, sp + 0xA0u, word(rt, sp + 0x58u));
    put(rt, sp + 0xA4u, word(rt, sp + 0x5Cu));
    put(rt, sp + 0xA8u, word(rt, sp + 0x60u));
    put(rt, sp + 0xACu, word(rt, sp + 0x64u));
    put(rt, sp + 0xB0u, word(rt, sp + 0x48u));
    put(rt, sp + 0xB4u, word(rt, sp + 0x4Cu));
    put(rt, sp + 0xB8u, word(rt, sp + 0x50u));
    put(rt, sp + 0xBCu, word(rt, sp + 0x54u));
    put(rt, sp + 0xC0u, word(rt, sp + 0x28u));
    put(rt, sp + 0xC4u, word(rt, sp + 0x2Cu));
    put(rt, sp + 0xC8u, word(rt, sp + 0x30u));
    put(rt, sp + 0xCCu, word(rt, sp + 0x34u));
    put(rt, sp + 0x90u, cross_x);
    put(rt, sp + 0x94u, cross_y);
    put(rt, sp + 0x98u, cross_z);
    put(rt, sp + 0x9Cu, 0u);
    put(rt, sp + 0x68u, cross_x);
    put(rt, sp + 0x6Cu, cross_y);
    put(rt, sp + 0x70u, cross_z);
    put(rt, sp + 0x74u, 0u);
    put(rt, first_quad + 0x0u, half);
    put(rt, first_quad + 0x4u, fifth);
    put(rt, first_quad + 0x8u, 0u);
    put(rt, first_quad + 0xCu, one);
    put(rt, second_quad + 0x0u, minus_half);
    put(rt, second_quad + 0x4u, fifth);
    put(rt, second_quad + 0x8u, 0u);
    put(rt, second_quad + 0xCu, one);
    put(rt, third_quad + 0x0u, minus_half);
    put(rt, third_quad + 0x4u, six_fifths);
    put(rt, third_quad + 0x8u, 0u);
    put(rt, third_quad + 0xCu, one);
    put(rt, fourth_quad + 0x0u, half);
    put(rt, fourth_quad + 0x4u, six_fifths);
    put(rt, fourth_quad + 0x8u, 0u);
    put(rt, fourth_quad + 0xCu, one);
    const u32 matrix = sp + 0x90u;
    call(rt, ctx, 0x08B4A774u, {first_quad, matrix, first_quad});
    call(rt, ctx, 0x08B4A774u, {second_quad, matrix, second_quad});
    call(rt, ctx, 0x08B4A774u, {third_quad, matrix, third_quad});
    call(rt, ctx, 0x08B4A774u, {fourth_quad, matrix, fourth_quad});
}

// Updates the object's helper (+4) from a source and a provider (virtual +0x6C fills a frame point): re-keys the helper when
// the source's handle (+0xC, virtual +8) changed, averages the provider's point into the helper, and forwards the results to an optional receiver.
void func_08916D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0u);
    const u32 source = argument(ctx, 1u);
    const u32 flag = argument(ctx, 2u);
    const u32 provider = argument(ctx, 3u);
    const u32 receiver = argument(ctx, 4u);
    GuestFrame frame(ctx, 0x30u);
    if (flag == 0u || provider == 0u) return;
    const u32 helper = self + 4u;
    const u32 handle = word(rt, source + 0xCu);
    if (handle != 0u) {
        const u32 key = call_virtual(rt, ctx, handle, 8u, {handle});
        if (u8_at(rt, self + 0x14u) == 0u || key != word(rt, self + 0x10u)) {
            call(rt, ctx, 0x0890AF70u, {helper, word(rt, source + 0xCu)});
            put8(rt, self + 0x14u, 1u);
            put(rt, self + 0x10u, key);
            call(rt, ctx, 0x0890AEC4u, {helper});
        }
    }
    const u32 count = call_virtual(rt, ctx, provider, 0x6Cu, {provider, frame.at(0u)});
    const u32 point = call(rt, ctx, 0x0890AF40u, {helper});
    if (count != 0u && point != 0u) {
        const float inverse = 1.0f / static_cast<float>(static_cast<s32>(count + 1u));
        for (u32 i = 0u; i < 3u; ++i) {
            const float sum = float_at(rt, frame.at(4u * i)) + float_at(rt, point + 4u * i);
            put_float(rt, frame.at(4u * i), psp_mul(inverse, sum));
        }
        call(rt, ctx, 0x0890AF48u, {helper, frame.at(0u)});
    } else {
        call(rt, ctx, 0x0890AF48u, {helper, 0u});
    }
    call(rt, ctx, 0x0890AEBCu, {helper}, {float_at(rt, source + 0x1Cu)});
    call(rt, ctx, 0x0890AEB4u, {helper, word(rt, source + 0xCu)});
    if (receiver == 0u) return;
    call(rt, ctx, 0x0890AF20u, {helper, frame.at(0u)});
    call_virtual(rt, ctx, receiver, 8u, {receiver, frame.at(0u)});
    const u32 helper_point = call(rt, ctx, 0x0890AF40u, {helper});
    call_virtual(rt, ctx, receiver, 0xCu, {receiver, helper_point});
}

// Projects the position through camera (self + 8 + index*4) and the clip/view/projection matrices and writes the screen point to out:
// returns 1 and the half-space coordinates when depth >= 0, else 0 and (0, 0).
void func_08918498(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0u);
    const u32 index = argument(ctx, 1u);
    const u32 position = argument(ctx, 2u);
    const u32 out = argument(ctx, 3u);
    GuestFrame frame(ctx, 0xD0u);
    const u32 clip = frame.at(0u);
    const u32 view = frame.at(0x10u);
    const u32 projection = frame.at(0x20u);
    const u32 matrix = frame.at(0x60u);
    const u32 camera = word(rt, self + index * 4u + 8u);
    const float x = float_at(rt, position);
    const float y = float_at(rt, position + 4u);
    const float z = float_at(rt, position + 8u);
    call(rt, ctx, 0x08927A88u, {matrix, camera});
    put_float(rt, clip, x);
    put_float(rt, clip + 4u, y);
    put_float(rt, clip + 8u, z);
    put_float(rt, clip + 0xCu, 1.0f);
    call(rt, ctx, 0x08B4A774u, {view, matrix, clip});
    const float view_x = float_at(rt, view);
    const float view_y = float_at(rt, view + 4u);
    const float view_z = float_at(rt, view + 8u);
    const float view_w = float_at(rt, view + 0xCu);
    call(rt, ctx, 0x08928D74u, {projection, camera});
    put_float(rt, view, view_x);
    put_float(rt, view + 4u, view_y);
    put_float(rt, view + 8u, view_z);
    put_float(rt, view + 0xCu, view_w);
    call(rt, ctx, 0x08B4A774u, {clip, projection, view});
    const float depth = float_at(rt, clip + 8u);
    const float w = float_at(rt, clip + 0xCu);
    const float clip_x = float_at(rt, clip);
    const float clip_y = float_at(rt, clip + 4u);
    if (depth < 0.0f) {
        put_float(rt, out, 0.0f);
        put_float(rt, out + 4u, 0.0f);
        give(ctx, 0u);
        return;
    }
    put_float(rt, out, psp_mul(clip_x / w, 0.5f) + 0.5f);
    put_float(rt, out + 4u, 0.5f - psp_mul(clip_y / w, 0.5f));
    give(ctx, 1u);
}

// Zeroes the four output words (a0), then for each of the a3 list entries (a2) that is not null calls 0x08907A44(entry, byte 0x08CF212C)
// with f12 = the fill value and stores f0 into the entry's slot; returns the output.
void func_08918CDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0u);
    const u32 list = argument(ctx, 2u);
    const u32 count = argument(ctx, 3u);
    const float fill = float_argument(ctx, 0u);
    GuestFrame frame(ctx, 0x30u);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 0xCu, 0u);
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i < count; ++i) {
            const u32 entry = word(rt, list + 4u * i);
            if (entry != 0u) {
                const float value = call_float(rt, ctx, 0x08907A44u, {entry, u8_at(rt, 0x08CF212Cu)}, {fill});
                put_float(rt, out + 4u * i, value);
            }
        }
    }
    give(ctx, out);
}

// With the owner's field +0x61C, 0x088D390C(owner->0x61C, frame, frame + 0xC, 6) fills the frame from the record's float +0xC (f13 = 0);
// its six floats become the block's +0x40 and +0x50 triples, then 0x088D2BC8(owner->0x61C, record->+0xC) is stored at record +0xC.
void func_0891A8F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0u);
    const u32 block = argument(ctx, 1u);
    const u32 owner = argument(ctx, 2u);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x088D390Cu, {word(rt, owner + 0x61Cu), frame.at(0u), frame.at(0xCu), 6u}, {float_at(rt, record + 0xCu), 0.0f});
    put_float(rt, block + 0x40u, float_at(rt, frame.at(0u)));
    put_float(rt, block + 0x44u, float_at(rt, frame.at(4u)));
    put_float(rt, block + 0x48u, float_at(rt, frame.at(8u)));
    put_float(rt, block + 0x50u, float_at(rt, frame.at(0xCu)));
    put_float(rt, block + 0x54u, float_at(rt, frame.at(0x10u)));
    put_float(rt, block + 0x58u, float_at(rt, frame.at(0x14u)));
    const float value = call_float(rt, ctx, 0x088D2BC8u, {word(rt, owner + 0x61Cu)}, {float_at(rt, record + 0xCu)});
    put_float(rt, record + 0xCu, value);
}

// Stores the vtable 0x08CC5DC8 at a0 and destroys the 13 objects at a0 + 0x250 + 4*i through their virtual +4 (clearing each word),
// then tail-calls 0x08925FF8(a0).
void func_0891FDE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0u);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CC5DC8u);
        for (u32 i = 0u; i < 13u; ++i) {
            const u32 object = word(rt, self + 0x250u + 4u * i);
            if (object != 0u) {
                call_virtual(rt, ctx, object, 4u, {object});
                put(rt, self + 0x250u + 4u * i, 0u);
            }
        }
    }
    tail_call(ctx, 0x08925FF8u, {self});
}

// Constructs the object: 0x08925FE4(self), vtable 0x08CC5EC0, 0x08926398 on the five members (+0x1C, +0x48, +0x74, +0xA0, +0xCC),
// stores a2 at +8, then 0x08926488(member, name, 1) on each with its name string, the last one as a tail call.
void func_08922CF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0u);
    const u32 extra = argument(ctx, 2u);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08925FE4u, {self});
        put(rt, self, 0x08CC5EC0u);
        for (u32 i = 0u; i < 5u; ++i) call(rt, ctx, 0x08926398u, {self + 0x1Cu + 0x2Cu * i});
        put(rt, self + 8u, extra);
        call(rt, ctx, 0x08926488u, {self + 0x1Cu, 0x08CDDD08u, 1u});
        call(rt, ctx, 0x08926488u, {self + 0x48u, 0x08CDDCD8u, 1u});
        call(rt, ctx, 0x08926488u, {self + 0x74u, 0x08CDDCF0u, 1u});
        call(rt, ctx, 0x08926488u, {self + 0xA0u, 0x08CDDCF0u, 1u});
    }
    tail_call(ctx, 0x08926488u, {self + 0xCCu, 0x08CDDCF0u, 1u});
}

} // namespace st_089164E8
} // namespace gt::game

GT_DECOMP(0x089164E8u, gt::game::st_089164E8::func_089164E8, gt::ReturnKind::Word);
GT_DECOMP(0x08916D48u, gt::game::st_089164E8::func_08916D48, gt::ReturnKind::Word);
GT_DECOMP(0x08918498u, gt::game::st_089164E8::func_08918498, gt::ReturnKind::Word);
GT_DECOMP(0x08918CDCu, gt::game::st_089164E8::func_08918CDC, gt::ReturnKind::Word);
GT_DECOMP(0x0891A8F0u, gt::game::st_089164E8::func_0891A8F0, gt::ReturnKind::Word);
GT_DECOMP(0x0891FDE8u, gt::game::st_089164E8::func_0891FDE8, gt::ReturnKind::Word);
GT_DECOMP(0x08922CF8u, gt::game::st_089164E8::func_08922CF8, gt::ReturnKind::Word);
