// Functions from 08904000 on, in address order.
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08904A04(this, a1, p): y = p[1]; unless y < this[9] (the float at +0x24): f = min(y, this[0xC]) (this[0xC] is +0x30), and func_089041C8(this, a1, this + 0x20, &v, &w, 0, the halfword at +0x4C minus 1, 0) runs with the
// frame v = {p[0], f, p[2]} and w = {p[0], this[9], p[2]}. v0 = 0 when y < this[9], else the call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): y below the limit (the `bc1t` lands on the epilogue with v0 = 0 from its delay slot).
GT_FUNCTION(0x08904A04u, func_08904A04, Word, (Game &game, u32 self, u32 a1, u32 vector)) {
    Frame frame(game, 0x30u);
    const float y = float_at(game, vector + 4u);
    const float limit = float_at(game, self + 0x24u);
    if (y < limit) return 0u;
    const float upper = float_at(game, self + 0x30u);
    const float x = float_at(game, vector);
    float f = y;
    put_float(game, frame.at(0u), x);
    if (upper < y) f = upper;
    const u32 count = u16_at(game, self + 0x4Cu) - 1u;
    const float z = float_at(game, vector + 8u);
    put_float(game, frame.at(4u), f);
    put_float(game, frame.at(0xCu), x);
    put_float(game, frame.at(0x10u), limit);
    put_float(game, frame.at(0x14u), z);
    put_float(game, frame.at(8u), z);
    return func_089041C8(game, self, a1, self + 0x20u, frame.at(0u), frame.at(0xCu), 0u, count, 0u);
}

// func_08904E08(self, p, q; f0 result): the best fractional position of the point p over the polyline records of a group. q[4] (a signed key) <= 0 asks func_08904A04(self, sp, p) with sp[0x30] = 0 and sp[0x34] = -1 first (0.0f, with nothing changed, when it answers 0; its two words go to q[4] and q[0]). The group is the record self[0x7C] + 16 * q[4]: count = its halfword [2] and start = its halfword [4] (-1.0f when the range is empty). For every index k of the range the points a = self[0x60] + 40 * self[0x64][2 * k] and b = the next one (index + 1, or 0 when it equals the halfword self[0x3C]) are tried with func_08905594(sp, p, a, b, a + 0xC, b + 0xC) and, when that answers 0, func_08905594(sp, p, a + 0xC, b + 0xC, a + 0x18, b + 0x18); an answer gives sp[8] (a distance): when |sp[8]| is below the best so far (FLT_MAX at the start) the position is f = a[0x24] + (b[0x24] (+ self[0x14] when it is below a[0x24]) - a[0x24]) * sp[0] (wrapped by subtracting self[0x14] when above it) and the best becomes |sp[8]|. f0 = the last position (-1.0f when nothing was found).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (signed_of(key) <= 0) {`; `if (call_set(rt, ctx, 0x08904A04u, {self, frame.at(0u), p}) == 0u) {`; `key = word(rt, frame.at(0x34u));`; `if (!(signed_of(start) < signed_of(end))) {`; `const u32 b = (next == limit ? 0u : next * 40u) + base;`; `if (!(f3 < f21)) continue;`; `if (g < f2) g = g + f4;`; `if (f4 < f20) f20 = f20 - f4;`.
GT_FUNCTION(0x08904E08u, func_08904E08, Float, (Game &game, u32 self, u32 p, u32 q)) {
    Frame frame(game, 0x80u);
    u32 key = word(game, q + 4u);
    float f20;
    if (signed_of(key) <= 0) {
        put(game, frame.at(0x34u), 0xFFFFFFFFu);
        f20 = 0.0f;
        put(game, frame.at(0x30u), 0u);
        if (func_08904A04(game, self, frame.at(0u), p) == 0u) {
            return f20;
        }
        key = word(game, frame.at(0x34u));
        const u32 first = word(game, frame.at(0x30u));
        put(game, q + 4u, key);
        put(game, q, first);
    }
    const u32 group = word(game, self + 0x7Cu) + (key << 4u);
    f20 = -1.0f;
    const u32 head = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, group + 2u))));
    const u32 start = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, group + 4u))));
    const u32 end = start + head;
    if (!(signed_of(start) < signed_of(end))) {
        return f20;
    }
    const u32 count = end - start;
    u32 cursor = start << 1u;
    float f21 = std::bit_cast<float>(0x7F7FFFFFu);
    for (u32 k = 0u; k != count; ++k, cursor += 2u) {
        const u32 base = word(game, self + 0x60u);
        const u32 limit = u16_at(game, self + 0x3Cu);
        const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, cursor + word(game, self + 0x64u))))));
        const u32 a = base + index * 40u;
        const u32 next = index + 1u;
        const u32 b = (next == limit ? 0u : next * 40u) + base;
        const u32 a_c = a + 0xCu, b_c = b + 0xCu;
        float f0;
        if (func_08905594(game, frame.at(0u), p, a, b, a_c, b_c) == 0u) {
            f0 = float_at(game, frame.at(8u));
            if (func_08905594(game, frame.at(0u), p, a_c, b_c, a + 0x18u, b + 0x18u) == 0u) continue;
            f0 = float_at(game, frame.at(8u));
        } else {
            f0 = float_at(game, frame.at(8u));
        }
        const float f3 = std::fabs(f0);
        if (!(f3 < f21)) continue;
        const float f2 = float_at(game, a + 0x24u);
        float g = float_at(game, b + 0x24u);
        const float f4 = float_at(game, self + 0x14u);
        if (g < f2) g = g + f4;
        g = g - f2;
        g = hot::psp_mul(g, float_at(game, frame.at(0u)));
        f20 = f2 + g;
        f21 = f3;
        if (f4 < f20) f20 = f20 - f4;
    }
    return f20;
}

// func_08905500(self, a1, a2, a3) -> 0 when func_088FB728(self + 0x20, &a, &b, a2, a3) fails, otherwise
// func_089041C8(self, a1, self + 0x20, &a, &b, 0, self->+0x4C (halfword) - 1, 0); a and b sit at frame +0 and +0xC.
GT_FUNCTION(0x08905500u, func_08905500, Word, (Game &game, u32 self, u32 second, u32 third, u32 fourth)) {
    const u32 part = self + 0x20u;
    Frame frame(game, 0x40u);
    const u32 first_out = frame.at(0u);
    const u32 second_out = frame.at(0xCu);
    if (func_088FB728(game, part, first_out, second_out, third, fourth) == 0u) {
        return 0u;
    }
    return func_089041C8(game, self, second, part, first_out, second_out, 0u, u16_at(game, self + 0x4Cu) - 1u, 0u);
}

// 0x089057C8: builds a rotation matrix at a0 from a1's yaw (+0x24), two half-word extents (+0x10/+0x14) and a scale pair
// (+0x18..+0x20); v0 ends as a0+4.
GT_FUNCTION(0x089057C8u, func_089057C8, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    const s32 extent_x = static_cast<s32>(word(game, source + 0x10u));
    const s32 extent_y = static_cast<s32>(word(game, source + 0x14u));
    put(game, self + 0x28u, static_cast<u32>(extent_x));
    put(game, self + 0x2Cu, static_cast<u32>(extent_y));
    const float radians = 0.017453292f;
    const float angle = float_at(game, source + 0x24u) * radians;
    func_08B67C24(game, frame.at(0u), frame.at(0x4u), angle);
    const float sine = float_at(game, frame.at(0u));
    const float cosine = float_at(game, frame.at(0x4u));
    const float neg_x = -float_at(game, source + 0x18u);
    const float scale_y = float_at(game, source + 0x20u);
    const float scale_z = float_at(game, source + 0x1Cu);
    const float cosine_y = scale_y * cosine;
    const float sine_y = scale_y * sine;
    const float z_cosine = scale_z * cosine_y;
    const float x_sine = sine_y * neg_x;
    const float z_sine = scale_z * sine_y;
    const float x_cosine = cosine_y * neg_x;
    const float diff = x_sine - z_cosine;
    const float sum = x_cosine + z_sine;
    const float half_extent_x = static_cast<float>((extent_x / 2));
    const float half_extent_y = static_cast<float>((extent_y / 2));
    put_float(game, self + 0x4u, cosine_y);
    put_float(game, self + 0x10u, -sine_y);
    put_float(game, self + 0x1Cu, sum + half_extent_x);
    put_float(game, self + 0x20u, diff + half_extent_y);
    put(game, self + 0x24u, 0u);
    put_float(game, self + 0x8u, sine_y);
    put_float(game, self + 0x14u, cosine_y);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x18u, 0u);
    return self + 0x4u;
}

GT_FUNCTION(0x089058D8u, func_089058D8, Void, (Game &game, u32 source, u32 offsets, u32 out)) {
    // Builds a scaled and translated 3x3 matrix (rows of three floats at a2) from a0 and a1.
    const u32 width_bits = word(game, source + 0x28u);
    float scale_x = float_at(game, offsets + 8u);
    const u32 height_bits = word(game, source + 0x2Cu);
    const float width = static_cast<float>(static_cast<s32>(width_bits));
    float scale_y = float_at(game, offsets + 0xCu);
    const float height = static_cast<float>(static_cast<s32>(height_bits));
    const float first = float_at(game, source + 4u);
    scale_x = scale_x / width;
    scale_y = scale_y / height;
    put_float(game, out, hot::psp_mul(scale_x, first));
    put_float(game, out + 0xCu, hot::psp_mul(scale_x, float_at(game, source + 0x10u)));
    const float move_x = float_at(game, offsets);
    put_float(game, out + 0x18u, float_at(game, source + 0x1Cu) + move_x);
    put_float(game, out + 4u, hot::psp_mul(scale_y, float_at(game, source + 8u)));
    put_float(game, out + 0x10u, hot::psp_mul(scale_y, float_at(game, source + 0x14u)));
    const float base_y = float_at(game, source + 0x20u);
    const float move_y = float_at(game, offsets + 4u);
    put_float(game, out + 0x20u, 1.0f);
    const float total = base_y + move_y;
    put_float(game, out + 8u, 1.0f);
    put_float(game, out + 0x1Cu, total);
    put_float(game, out + 0x14u, 1.0f);
}

// Copies the global word at 08CE9F2C to *a0.
GT_FUNCTION(0x08905964u, func_08905964, Void, (Game &game, u32 a0)) {
    put(game, a0, word(game, 0x08CE9F2Cu));
}

// Copies the global float at 08CE9F28 to *a0.
GT_FUNCTION(0x08905974u, func_08905974, Float, (Game &game, u32 a0)) {
    const float value = float_at(game, 0x08CE9F28u);
    put_float(game, a0, value);
    return value;
}

GT_FUNCTION(0x0890599Cu, func_0890599C, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 member = word(game, self + 0x0u);
        if (member != 0u) {
            func_08B59ADC(game, member);
            put(game, self + 0x0u, 0u);
        }
    }
}

GT_FUNCTION(0x089059D4u, func_089059D4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        for (u32 offset = 0x58u; offset < 0x98u; offset += 0x10u) func_0890599C(game, self + offset);
    }
    func_0890599C(game, self + 0x98u);
}

GT_FUNCTION(0x08905A94u, func_08905A94, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        func_08905A18(game, word(game, self + 0x48u));
    }
    if (flag != 0u) func_089059D4(game, self);
}

GT_FUNCTION(0x089060C8u, func_089060C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) func_089060A4(game, word(game, self + offset));
    }
    func_089060A4(game, word(game, self + 0x14u));
}

GT_FUNCTION(0x0890610Cu, func_0890610C, Void, (Game &game, u32 self)) {
    if (self == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08AF9010(game, self);
    }
    const u32 list = word(game, self + 0x68u);
    func_08AF93DC(game, word(game, list), list, 0x08C8A554u, 2u);
}

GT_FUNCTION(0x08906160u, func_08906160, Void, (Game &game, u32 self)) {
    u32 handle;
    {
        Frame frame(game, 0x10u);
        for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x18u}) func_0890610C(game, word(game, self + offset));
        handle = word(game, self + 0x84u);
    }
    if (handle != 0u) func_08AF7B0C(game, handle, 0xFFFFFFFFu);
}

GT_FUNCTION(0x089061D0u, func_089061D0, Void, (Game &game, u32 self)) {
    func_08906160(game, word(game, self + 72u));
}

GT_FUNCTION(0x08906304u, func_08906304, Float, (Game &game, u32 a0, u32 a1)) {
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f4 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a1);
    kept_f3 = float_at(game, a1 + 4u);
    answer = float_at(game, a0);
    kept_f2 = float_at(game, a0 + 4u);
    kept_f4 = float_at(game, a1 + 8u);
    answer_2 = hot::psp_mul(answer, kept_f1);
    kept_f2 = hot::psp_mul(kept_f2, kept_f3);
    kept_f1 = float_at(game, a0 + 8u);
    kept_f3 = float_at(game, a0 + 0xCu);
    answer_3 = answer_2 + kept_f2;
    kept_f1 = hot::psp_mul(kept_f1, kept_f4);
    answer_4 = answer_3 + kept_f1;
    return answer_4 + kept_f3;
}

GT_FUNCTION(0x0890633Cu, func_0890633C, Void, (Game &)) {
}

GT_FUNCTION(0x08906344u, func_08906344, Void, (Game &)) {
}

GT_FUNCTION(0x0890634Cu, func_0890634C, Void, (Game &game, u32 a0)) {
    put(game, 0x08CE9F3Cu, a0);
}

GT_FUNCTION(0x08906358u, func_08906358, Void, (Game &)) {
}

GT_FUNCTION(0x08906360u, func_08906360, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08906368u, func_08906368, Void, (Game &)) {
}

GT_FUNCTION(0x08906370u, func_08906370, Word, (Game &)) {
    return 0u;
}

// func_0890638C(this, x): stores x at +0x154 of *this.
GT_FUNCTION(0x0890638Cu, func_0890638C, Void, (Game &game, u32 a0, float f0)) {
    const u32 object = word(game, a0);
    put(game, object + 0x154u, std::bit_cast<u32>(f0));
}

// func_08906398(holder) -> the byte at +0x158 of the object it points to.
GT_FUNCTION(0x08906398u, func_08906398, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0) + 0x158u);
}

// 0x089063A8: reads the 48-byte entry a2 of a0's table at +0x30 and tests its halfword at +0x2E: for a1 == 2 returns 1 when
// bit 2 (0x4) is clear, for a1 == 1 when bit 3 (0x8) is clear, and 1 for any other a1 (leaf, no calls).
GT_FUNCTION(0x089063A8u, func_089063A8, Word, (Game &game, u32 a0, u32 kind, u32 a2)) {
    const u32 entry = word(game, a0 + 0x30u) + ((a2 << 6) - (a2 << 4));
    if (kind == 2u) {
        return (u16_at(game, entry + 0x2Eu) & 0x4u) == 0u ? 1u : 0u;
    } else if (kind == 1u) {
        return (u16_at(game, entry + 0x2Eu) & 0x8u) == 0u ? 1u : 0u;
    } else {
        return 1u;
    }
}

// func_08906498(this): when func_08906398(this) holds, func_089060C8 on the word at +0x48 of the object
// at +0x14 of *this.
GT_FUNCTION(0x08906498u, func_08906498, Void, (Game &game, u32 self)) {
    u32 holds;
    {
        Frame frame(game, 0x10u);
        holds = func_08906398(game, self);
    }
    if (holds == 0u) return;
    const u32 object = word(game, self);
    const u32 inner = word(game, object + 0x14u);
    func_089060C8(game, word(game, inner + 0x48u));
}

// Fills `record` from the state self[0] and submits its parts to record[4] / record[0xC]; returns 0 if 0x08906398(self) fails or record[4]
// is null, else 1.
// Arguments: self, record, (unused), object with a virtual at +0x5C, fields, and a flag byte for the second field.
GT_FUNCTION(0x089064D8u, func_089064D8, Word, (Game &game, u32 self, u32 record, u32, u32 object, u32 fields, u32 flag)) {
    flag &= 0xFFu;
    Frame frame(game, 0x20u);
    if (func_08906398(game, self) == 0u || word(game, record + 4u) == 0u) return 0u;
    func_08909928(game, record, fields + 8u);
    if (flag != 0u) func_08909998(game, record, fields + 4u);
    put(game, record + 0x1Cu, word(game, word(game, self) + 0x13Cu));
    put(game, record + 0x20u, word(game, word(game, self) + 0x14Cu));

    const u32 base = word(game, self);
    const u32 answer = call_virtual(game, object, 0x5Cu, {object}).v0;
    const u32 table = word(game, word(game, word(game, self) + 0x14u) + 0x48u);
    const u32 inverted = bit_field(answer, 7, 1) ^ 1u;
    const u32 made = func_08BD2D74(game, inverted, word(game, table + 0x28u), word(game, table + 0x38u));
    func_089099B8(game, base + 0x28u, made);
    func_08AF1DC8(game, word(game, record + 4u), base + 0x1Cu, 0x189u);

    u32 state = word(game, self);
    if (word(game, state + 0x68u) != 0u) {
        func_08AF1DC8(game, word(game, record + 4u), state + 0x64u, 0x60000u);
        state = word(game, self);
    }
    if (word(game, state + 0x84u) != 0u) {
        func_08AF1DC8(game, word(game, record + 4u), state + 0x80u, 0x20u);
        state = word(game, self);
    }
    func_08905AE4(game, word(game, state + 0x14u));
    state = word(game, self);
    if (word(game, state + 0xE8u) != 0u) {
        func_08AF1DC8(game, word(game, record + 0xCu), state + 0xE4u, 8u);
        state = word(game, self);
    }
    if (word(game, state + 0xCCu) != 0u) {
        func_08AF1DC8(game, word(game, record + 0xCu), state + 0xC8u, 0x20u);
    }
    return 1u;
}

// func_089076F0 with other constants:
GT_FUNCTION(0x08907654u, func_08907654, Word, (Game &game, u32 self, u32 index)) {
    u32 result = 0u;
    if (self == __builtin_bswap32(word(game, self + 4u))) {
        const bool in_range = static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(word(game, self + 0x10u)));
        if (in_range) {
            const u32 entry = __builtin_bswap32(word(game, self + 0x14u)) + (index << 5);
            result = __builtin_bswap32(word(game, entry + 4u));
        }
    }
    return result;
}

// Lookup in a self-referencing table with byte-swapped fields: when word(self + 4) is self and a1 < word(self + 0x18), returns
// the byte-swapped word at +4 of entry a1 (32 bytes each, from word(self + 0x1C)); otherwise 0. v0 and v1 hold the result.
GT_FUNCTION(0x089076F0u, func_089076F0, Word, (Game &game, u32 self, u32 index)) {
    u32 result = 0u;
    if (self == __builtin_bswap32(word(game, self + 4u))) {
        const bool in_range = static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(word(game, self + 0x18u)));
        if (in_range) {
            const u32 entry = __builtin_bswap32(word(game, self + 0x1Cu)) + (index << 5);
            result = __builtin_bswap32(word(game, entry + 4u));
        }
    }
    return result;
}

// 0x08907910 (a0 = a table of 0x10-byte rows with its count in word +0, f12 = a float; f0 = the interpolated float): the row pair is chosen from the count and
// the float. Below 2 rows the single row is 0 with its neighbour -1 (count 1) or 2 with 0 (0 rows). Otherwise the floats at base +0x14, +0x24, +0x34, … are
// searched for the first above f12: the found step i gives rows i (at base + (i << 4)) and i - 1 (at base + ((2 i) << 3)), and a float below all of them gives
// the last pair (count - 1, count - 2). The two rows' +4 words are the span's ends: the difference, 1.0 when it is zero, plus the two rows' +8 and +0xC words
// and the +0x10 word of the first feed a cubic (the -2.0 and 3.0 coefficients), added to the second row's +8 word times the span.
GT_FUNCTION(0x08907910u, func_08907910, Float, (Game &game, u32 base, float value)) {
    const u32 count = word(game, base);
    u32 low_index, high_index;
    if (static_cast<s32>(count) < 2) {
        if (count == 1u) {
            low_index = 0u;
            high_index = 0xFFFFFFFFu;
        } else {
            low_index = 2u;
            high_index = 0u;
        }
    } else {
        u32 position = count - 1u;
        u32 cursor = base + 0x14u;
        for (u32 step = 1u; step < count; ++step) {
            if (value < float_at(game, cursor)) {
                position = step;
                break;
            }
            cursor += 0x10u;
        }
        low_index = position << 1u;
        high_index = position - 1u;
    }
    const u32 high = base + (high_index << 4u);
    const u32 low = base + (low_index << 3u);
    const float high_begin = float_at(game, high + 0x4u);
    const float low_begin = float_at(game, low + 0x4u);
    float span = low_begin - high_begin;
    if (span == 0.0f) span = 1.0f;
    const float high_start = float_at(game, high + 0x8u);
    const float low_start = float_at(game, low + 0x8u);
    const float offset = value - high_begin;
    const float control = float_at(game, high + 0x10u);
    const float slope = low_start - high_start;
    const float low_end = float_at(game, low + 0xCu);
    const float t = offset / span;
    const float slope_t = slope / span;
    const float doubled = hot::psp_mul(control, -2.0f);
    const float sum = control + low_end;
    const float doubled_t = doubled - low_end;
    const float scaled = hot::psp_mul(slope_t, -2.0f);
    const float triple = hot::psp_mul(slope_t, 3.0f);
    const float a = sum + scaled;
    const float b = doubled_t + triple;
    const float c = hot::psp_mul(t, a);
    const float d = b + c;
    const float e = hot::psp_mul(t, d);
    const float f = control + e;
    const float g = hot::psp_mul(t, f);
    return high_start + hot::psp_mul(span, g);
}

// func_08907A44(this, bool on): func_08907910 when on, func_08907874 otherwise.
GT_FUNCTION(0x08907A44u, func_08907A44, Float, (Game &game, u32 a0, u32 a1, float f0_given)) {
    const u32 next_a1 = a1 & (0xFFu);
    return call_address(game, next_a1 != 0u ? 0x08907910u : 0x08907874u, {a0, next_a1}, {f0_given}).f0;
}

// func_08907AA0(this): the whole number of rows between two floats: a = trunc(this[6] / this[5]), b = trunc(this[9][1] / this[5]) (this[9] is the pointer at +0x24); v0 = max(a - b - 1, 1).
// Branches the routes do not take (checked against the asm by hand): the `max` answering 1 (a difference below 2); the compared cases always answer the difference.
GT_FUNCTION(0x08907AA0u, func_08907AA0, Word, (Game &game, u32 self)) {
    const u32 other = word(game, self + 0x24u);
    const float f2 = float_at(game, self + 0x14u), f0 = float_at(game, self + 0x18u);
    const float f1 = float_at(game, other + 4u);
    const float a = f0 / f2, b = f1 / f2;
    const s32 whole = static_cast<s32>(truncated_word(a));
    const s32 other_whole = static_cast<s32>(truncated_word(b));
    const s32 rows = whole - other_whole - 1;
    return static_cast<u32>(rows > 1 ? rows : 1);
}

// Binary search over 124-byte records by their float key: index of the last one not above x, or -1.
GT_FUNCTION(0x08907B3Cu, func_08907B3C, Word, (Game &game, u32 self, float x)) {
    const u32 records = word(game, self + 0x24u);
    if (x < float_at(game, records + 0x4u)) return 0xFFFFFFFFu;
    s32 high = static_cast<s32>(word(game, self + 0x20u));
    if (high <= 0) return 0xFFFFFFFFu;
    s32 low = 0;
    do {
        const s32 middle = static_cast<s32>(static_cast<u32>(high) + static_cast<u32>(low)) >> 1;
        const u32 record = (static_cast<u32>(middle) << 7) - (static_cast<u32>(middle) << 2) + records;
        if (x < float_at(game, record + 0x4u)) high = middle;
        else low = middle + 1;
    } while (low < high);
    return static_cast<u32>(low - 1);
}

// Last key below the time of a frame, -1 when none.
GT_FUNCTION(0x08907CB4u, func_08907CB4, Word, (Game &game, u32 self, u32 a1, float offset)) {
    const float step = static_cast<float>(static_cast<s32>(a1));
    const u32 count = word(game, self + 0x34u);
    const float limit = hot::psp_mul(step, float_at(game, self + 0x14u)) + offset;
    s32 index = static_cast<s32>(count - 1u);
    if (index >= 0) {
        const u32 keys = word(game, self + 0x38u);
        while (index >= 0 && !(float_at(game, keys + static_cast<u32>(index) * 4u) < limit)) --index;
    } else {
        index = -1;
    }
    return static_cast<u32>(index);
}

// An element of the word array, -1 when out of range or absent.
GT_FUNCTION(0x08907D30u, func_08907D30, Word, (Game &game, u32 self, s32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < static_cast<s32>(word(game, self + 0x3Cu))) {
        const u32 items = word(game, self + 0x40u);
        if (items != 0u) value = word(game, items + (static_cast<u32>(index) << 2));
    }
    return value;
}

GT_FUNCTION(0x08907D5Cu, func_08907D5C, Word, (Game &game, u32 self)) {
    return word(game, self + 44u);
}

GT_FUNCTION(0x08907D64u, func_08907D64, Word, (Game &)) {
    return 0u;
}

// func_08907E44(self = a0, results = a1, limit = a2, first = a3, f12 / f13 / f14): grid walk. func_08907D64(self,
// first, f12) gives the base index, func_08907D5C(self, first) the span and func_08907D6C(self, first, f12) the start
// step; the cell table is at self + 0x30 with 0x30-byte cells. The backward walk (+ a3) then the forward acceptance
// walk (a1) fill `results` (s5 + 4 * n) with matching cell pointers; v0 = the number stored.
GT_FUNCTION(0x08907E44u, func_08907E44, Word,
            (Game &game, u32 self, u32 results, u32 limit, u32 first, float f21_init, float f20, float f22)) {
    Frame frame(game, 0x30u);

    float f21 = f21_init;

    const u32 r_base = func_08907D64(game);
    const u32 r_span = func_08907D5C(game, self);
    const u32 r_start = func_08907D6C(game, self, first, f21_init);
    const u32 base = r_base;
    const u32 span = r_span;
    u32 a2v = r_start;

    float f1 = hot::psp_mul(f22, 0.25f);
    if (!(f1 <= f20)) f1 = f20;
    u32 t1 = 0;
    if (signed_of(a2v) < 0) {
        return 0u;
    }
    u32 t0 = word(game, self + 0x30u);
    u32 a1v = base + a2v;
    u32 a0v = a1v;
    u32 a3v = a2v;
    u32 output = results;
    float f2 = float_at(game, t0 + ((a0v << 6) - (a0v << 4)) + 0x10u);
    float f3 = f21;

    for (;;) {
        {
            const u32 cell = t0 + ((a0v << 6) - (a0v << 4));
            const float value = float_at(game, cell + 0x10u);
            a3v -= 1u;
            if ((f2 - value) < f1 && signed_of(t1) < signed_of(limit)) {
                if (signed_of(a3v) < 0) {
                    f2 = f2 + f22;
                    f3 = f3 + f22;
                    a3v += span;
                }
                a0v = a3v + base;
                const u32 cell2 = t0 + ((a0v << 6) - (a0v << 4));
                if (float_at(game, cell2 + 0x10u) <= f3) {
                    // the cell pointer (`addu $v0, $t0, $v1` at 08907F34) is what is tested at +0x14 and stored
                    if (f3 < float_at(game, cell2 + 0x14u)) {
                        put(game, output, cell2);
                        t1 += 1u;
                        output += 4u;
                        t0 = word(game, self + 0x30u);
                    }
                }
                continue;
            }
        }
        for (;;) {
            const u32 cell = t0 + ((a1v << 6) - (a1v << 4));
            const float low = float_at(game, cell + 0x10u);
            a2v += 1u;
            const bool more = signed_of(a2v) < signed_of(span);
            a1v = base + a2v;  // `addu $a1, $s2, $a2` sits in the delay slot of the exit branch: it runs on every iteration
            if (!(low <= f21)) {
                return t1;
            }
            if (!(signed_of(t1) < signed_of(limit))) {
                return t1;
            }
            if (f21 < float_at(game, cell + 0x14u)) {
                put(game, results + (t1 << 2), cell);
                t1 += 1u;
                t0 = word(game, self + 0x30u);
            }
            if (!more) {
                f21 = f21 - f22;
                a2v -= span;
                a1v = base + a2v;
            }
        }
    }
}

} // namespace gt::game
