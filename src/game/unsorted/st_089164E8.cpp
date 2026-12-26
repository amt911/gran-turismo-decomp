// Structured rewrites of functions from 089164E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds four quad output records (out, out+0x10, out+0x20, out+0x30) from a holder's vector (+4) and a parameter angle:
// two 0x088D32E0 samples are combined, cross products and unit vectors are computed, and the matrix 0x08B4A774 transforms each quad.
GT_FUNCTION(0x089164E8u, func_089164E8, Void, (Game &game, u32 holder, u32 out, float parameter)) {
    const u32 one = 0x3F800000u;
    const u32 half = 0x3F000000u;
    const u32 minus_half = 0xBF000000u;
    const u32 fifth = 0x3E4CCCCDu;
    const u32 six_fifths = 0x3F99999Au;
    Frame frame(game, 0x100u);
    const u32 sp = frame.at(0u);
    const u32 first_quad = out;
    const u32 second_quad = out + 0x10u;
    const u32 third_quad = out + 0x20u;
    const u32 fourth_quad = out + 0x30u;
    func_088D32E0(game, sp + 0xCu, word(game, holder + 4u), 6u, parameter);
    put(game, sp + 0x28u, word(game, sp + 0xCu));
    put(game, sp + 0x2Cu, word(game, sp + 0x10u));
    put(game, sp + 0x30u, word(game, sp + 0x14u));
    put(game, sp + 0x34u, one);
    func_088D32E0(game, sp, word(game, holder + 4u), 6u, parameter + 1.0f);
    const u32 first_x = word(game, sp + 0x28u);
    const u32 first_y = word(game, sp + 0x2Cu);
    const u32 first_z = word(game, sp + 0x30u);
    const u32 sample_x = word(game, sp + 0u);
    const u32 sample_y = word(game, sp + 4u);
    const u32 sample_z = word(game, sp + 8u);
    put(game, sp + 0x18u, first_x);
    put(game, sp + 0x1Cu, first_y);
    put(game, sp + 0x20u, first_z);
    put(game, sp + 0x38u, sample_x);
    put(game, sp + 0x3Cu, sample_y);
    put(game, sp + 0x40u, sample_z);
    put(game, sp + 0xCu, sample_x);
    put(game, sp + 0x10u, sample_y);
    put(game, sp + 0x14u, sample_z);
    put(game, sp + 0x5Cu, one);
    put(game, sp + 0x34u, one);
    put(game, sp + 0x44u, one);
    put(game, sp + 0x24u, one);
    put(game, sp + 0x58u, 0u);
    put(game, sp + 0x60u, 0u);
    put(game, sp + 0x64u, 0u);
    func_08B4A8D4(game, sp + 0x18u, sp + 0x18u, sp + 0x38u);
    put(game, sp + 0x34u, one);
    put(game, sp + 0x48u, word(game, sp + 0x18u));
    put(game, sp + 0x4Cu, word(game, sp + 0x1Cu));
    put(game, sp + 0x50u, word(game, sp + 0x20u));
    put(game, sp + 0x54u, 0u);
    const float first_length = std::sqrt(func_08B4A744(game, sp + 0x48u));
    func_08B4A6A0(game, sp + 0x48u, 1.0f / first_length);
    put(game, sp + 0x64u, 0u);
    const float second_length = std::sqrt(func_08B4A744(game, sp + 0x58u));
    func_08B4A6A0(game, sp + 0x58u, 1.0f / second_length);
    func_08B4A82C(game, sp + 0x78u, sp + 0x58u, sp + 0x48u);
    const u32 cross_x = word(game, sp + 0x78u);
    const u32 cross_y = word(game, sp + 0x7Cu);
    const u32 cross_z = word(game, sp + 0x80u);
    put(game, sp + 0xA0u, word(game, sp + 0x58u));
    put(game, sp + 0xA4u, word(game, sp + 0x5Cu));
    put(game, sp + 0xA8u, word(game, sp + 0x60u));
    put(game, sp + 0xACu, word(game, sp + 0x64u));
    put(game, sp + 0xB0u, word(game, sp + 0x48u));
    put(game, sp + 0xB4u, word(game, sp + 0x4Cu));
    put(game, sp + 0xB8u, word(game, sp + 0x50u));
    put(game, sp + 0xBCu, word(game, sp + 0x54u));
    put(game, sp + 0xC0u, word(game, sp + 0x28u));
    put(game, sp + 0xC4u, word(game, sp + 0x2Cu));
    put(game, sp + 0xC8u, word(game, sp + 0x30u));
    put(game, sp + 0xCCu, word(game, sp + 0x34u));
    put(game, sp + 0x90u, cross_x);
    put(game, sp + 0x94u, cross_y);
    put(game, sp + 0x98u, cross_z);
    put(game, sp + 0x9Cu, 0u);
    put(game, sp + 0x68u, cross_x);
    put(game, sp + 0x6Cu, cross_y);
    put(game, sp + 0x70u, cross_z);
    put(game, sp + 0x74u, 0u);
    put(game, first_quad + 0x0u, half);
    put(game, first_quad + 0x4u, fifth);
    put(game, first_quad + 0x8u, 0u);
    put(game, first_quad + 0xCu, one);
    put(game, second_quad + 0x0u, minus_half);
    put(game, second_quad + 0x4u, fifth);
    put(game, second_quad + 0x8u, 0u);
    put(game, second_quad + 0xCu, one);
    put(game, third_quad + 0x0u, minus_half);
    put(game, third_quad + 0x4u, six_fifths);
    put(game, third_quad + 0x8u, 0u);
    put(game, third_quad + 0xCu, one);
    put(game, fourth_quad + 0x0u, half);
    put(game, fourth_quad + 0x4u, six_fifths);
    put(game, fourth_quad + 0x8u, 0u);
    put(game, fourth_quad + 0xCu, one);
    const u32 matrix = sp + 0x90u;
    func_08B4A774(game, first_quad, matrix, first_quad);
    func_08B4A774(game, second_quad, matrix, second_quad);
    func_08B4A774(game, third_quad, matrix, third_quad);
    func_08B4A774(game, fourth_quad, matrix, fourth_quad);
}

// Projects the position through camera (self + 8 + index*4) and the clip/view/projection matrices and writes the screen point to out:
// returns 1 and the half-space coordinates when depth >= 0, else 0 and (0, 0).
GT_FUNCTION(0x08918498u, func_08918498, Word, (Game &game, u32 self, u32 index, u32 position, u32 out)) {
    Frame frame(game, 0xD0u);
    const u32 clip = frame.at(0u);
    const u32 view = frame.at(0x10u);
    const u32 projection = frame.at(0x20u);
    const u32 matrix = frame.at(0x60u);
    const u32 camera = word(game, self + index * 4u + 8u);
    const float x = float_at(game, position);
    const float y = float_at(game, position + 4u);
    const float z = float_at(game, position + 8u);
    func_08927A88(game, matrix, camera);
    put_float(game, clip, x);
    put_float(game, clip + 4u, y);
    put_float(game, clip + 8u, z);
    put_float(game, clip + 0xCu, 1.0f);
    func_08B4A774(game, view, matrix, clip);
    const float view_x = float_at(game, view);
    const float view_y = float_at(game, view + 4u);
    const float view_z = float_at(game, view + 8u);
    const float view_w = float_at(game, view + 0xCu);
    func_08928D74(game, projection, camera);
    put_float(game, view, view_x);
    put_float(game, view + 4u, view_y);
    put_float(game, view + 8u, view_z);
    put_float(game, view + 0xCu, view_w);
    func_08B4A774(game, clip, projection, view);
    const float depth = float_at(game, clip + 8u);
    const float w = float_at(game, clip + 0xCu);
    const float clip_x = float_at(game, clip);
    const float clip_y = float_at(game, clip + 4u);
    if (depth < 0.0f) {
        put_float(game, out, 0.0f);
        put_float(game, out + 4u, 0.0f);
        return 0u;
    }
    put_float(game, out, psp_mul(clip_x / w, 0.5f) + 0.5f);
    put_float(game, out + 4u, 0.5f - psp_mul(clip_y / w, 0.5f));
    return 1u;
}

// Zeroes the four output words (a0), then for each of the a3 list entries (a2) that is not null calls 0x08907A44(entry, byte 0x08CF212C)
// with f12 = the fill value and stores f0 into the entry's slot; returns the output.
GT_FUNCTION(0x08918CDCu, func_08918CDC, Void, (Game &game, u32 out, u32, u32 list, u32 count, float fill)) {
    Frame frame(game, 0x30u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 0xCu, 0u);
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i < count; ++i) {
            const u32 entry = word(game, list + 4u * i);
            if (entry != 0u) {
                const float value = func_08907A44(game, entry, u8_at(game, 0x08CF212Cu), fill);
                put_float(game, out + 4u * i, value);
            }
        }
    }
}

// With the owner's field +0x61C, 0x088D390C(owner->0x61C, frame, frame + 0xC, 6) fills the frame from the record's float +0xC (f13 = 0);
// its six floats become the block's +0x40 and +0x50 triples, then 0x088D2BC8(owner->0x61C, record->+0xC) is stored at record +0xC.
GT_FUNCTION(0x0891A8F0u, func_0891A8F0, Void, (Game &game, u32 record, u32 block, u32 owner)) {
    Frame frame(game, 0x30u);
    func_088D390C(game, word(game, owner + 0x61Cu), frame.at(0u), frame.at(0xCu), 6u, float_at(game, record + 0xCu), 0.0f);
    put_float(game, block + 0x40u, float_at(game, frame.at(0u)));
    put_float(game, block + 0x44u, float_at(game, frame.at(4u)));
    put_float(game, block + 0x48u, float_at(game, frame.at(8u)));
    put_float(game, block + 0x50u, float_at(game, frame.at(0xCu)));
    put_float(game, block + 0x54u, float_at(game, frame.at(0x10u)));
    put_float(game, block + 0x58u, float_at(game, frame.at(0x14u)));
    const float value = func_088D2BC8(game, word(game, owner + 0x61Cu), float_at(game, record + 0xCu));
    put_float(game, record + 0xCu, value);
}

// Stores the vtable 0x08CC5DC8 at a0 and destroys the 13 objects at a0 + 0x250 + 4*i through their virtual +4 (clearing each word),
// then tail-calls 0x08925FF8(a0).
GT_FUNCTION(0x0891FDE8u, func_0891FDE8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        put(game, self, 0x08CC5DC8u);
        for (u32 i = 0u; i < 13u; ++i) {
            const u32 object = word(game, self + 0x250u + 4u * i);
            if (object != 0u) {
                call_virtual(game, object, 4u, {object});
                put(game, self + 0x250u + 4u * i, 0u);
            }
        }
    }
    return func_08925FF8(game, self);
}

// Constructs the object: 0x08925FE4(self), vtable 0x08CC5EC0, 0x08926398 on the five members (+0x1C, +0x48, +0x74, +0xA0, +0xCC),
// stores a2 at +8, then 0x08926488(member, name, 1) on each with its name string, the last one as a tail call.
GT_FUNCTION(0x08922CF8u, func_08922CF8, Void, (Game &game, u32 self, u32 a1, u32 extra)) {
    {
        Frame frame(game, 0x20u);
        func_08925FE4(game, self, a1);
        put(game, self, 0x08CC5EC0u);
        for (u32 i = 0u; i < 5u; ++i) func_08926398(game, self + 0x1Cu + 0x2Cu * i);
        put(game, self + 8u, extra);
        func_08926488(game, self + 0x1Cu, 0x08CDDD08u, 1u);
        func_08926488(game, self + 0x48u, 0x08CDDCD8u, 1u);
        func_08926488(game, self + 0x74u, 0x08CDDCF0u, 1u);
        func_08926488(game, self + 0xA0u, 0x08CDDCF0u, 1u);
    }
    func_08926488(game, self + 0xCCu, 0x08CDDCF0u, 1u);
}

} // namespace gt::game
