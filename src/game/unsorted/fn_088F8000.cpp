// Functions from 088F8000 on, in address order.
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088F82D0u, func_088F82D0, Void, (Game &game, u32 self, u32 view)) {
    constexpr u32 kS000 = 0x00u, kS001 = 0x20u, kS002 = 0x40u, kS003 = 0x60u;
    constexpr u32 kS010 = 0x01u, kS011 = 0x21u, kS012 = 0x41u, kS013 = 0x61u;
    constexpr u32 kC000 = 0x00u, kC010 = 0x01u, kC020 = 0x02u, kC030 = 0x03u;
    constexpr u32 kS100 = 0x04u;
    constexpr float kOne = 1.0f;
    constexpr u32 kS020 = 0x02u, kS021 = 0x22u, kS022 = 0x42u, kS023 = 0x62u;
    constexpr u32 kS030 = 0x03u, kS031 = 0x23u, kS032 = 0x43u, kS033 = 0x63u;
    Frame frame(game, 0x70u);

    vfpu::move_to(game.ctx, 0u, kS013);                      // mtv zero, S013
    vfpu::unary(game.ctx, 0u, kS003, kS013, 1u);             // vmov.s S003, S013
    vfpu::load_scalar(game.rt, game.ctx, kS000, view + 0xE0u);
    vfpu::load_scalar(game.rt, game.ctx, kS010, self);
    vfpu::load_scalar(game.rt, game.ctx, kS001, view + 0xE4u);
    vfpu::load_scalar(game.rt, game.ctx, kS002, view + 0xE8u);
    vfpu::load_scalar(game.rt, game.ctx, kS011, self + 4u);
    vfpu::load_scalar(game.rt, game.ctx, kS012, self + 8u);
    float half = float_at(game, self + 0x2Cu);
    float near_scale = float_at(game, self + 0x6Cu);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, kC010, kC010, kC000, 4u);  // vsub.q C010, C010, C000
    half = hot::psp_mul(half, 0.5f);
    vfpu::unary(game.ctx, 0u, kC000, kC010, 4u);                      // vmov.q C000, C010
    const float half_squared = hot::psp_mul(half, half);
    vfpu::dot(game.ctx, kS000, kC010, kC010, 3u);                     // vdot.t S000, C010, C010
    vfpu::unary(game.ctx, 0u, kS100, kS000, 1u);                      // vmov.s S100, S000
    if (near_scale < kOne) near_scale = kOne;
    vfpu::move_to(game.ctx, 0x4702C753u, kS020);
    vfpu::move_to(game.ctx, bits_of(near_scale), kS010);
    vfpu::move_to(game.ctx, bits_of(kOne), kS023);
    vfpu::move_to(game.ctx, 0x471BEDA4u, kS021);
    vfpu::move_to(game.ctx, 0x4730442Eu, kS022);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS000, kS020, kS010, 1u);  // vdiv.s S000..S003 = S02x / S010
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS001, kS021, kS010, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS002, kS022, kS010, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS003, kS023, kS010, 1u);
    const float size = hot::psp_mul(half_squared, 500.0f);
    vfpu::unary(game.ctx, 0u, kC020, kC000, 4u);                      // vmov.q C020, C000
    vfpu::move_to(game.ctx, bits_of(kOne), kS033);
    vfpu::move_to(game.ctx, 0x59682A88u, kS030);
    vfpu::unary(game.ctx, 20u, kC020, kC000, 3u);                     // vexp2.t C020, C000
    vfpu::move_to(game.ctx, 0x5A0B8105u, kS031);
    vfpu::move_to(game.ctx, bits_of(size), kS010);
    vfpu::move_to(game.ctx, 0x5A8115F2u, kS032);
    vfpu::scale(game.ctx, kC030, kC030, kS010, 4u);                   // vscl.q C030, C030, S010
    vfpu::vector_init(game.ctx, kC010, 4u, true);                     // vone.q C010
    vfpu::binary(game.ctx, vfpu::Binary::Sub, kC020, kC020, kC010, 4u);  // vsub.q C020, C020, C010
    vfpu::unary(game.ctx, 0u, kC000, kC020, 4u);                      // vmov.q C000, C020
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS000, kS030, kS020, 1u);  // vdiv.s
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS001, kS031, kS021, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS002, kS032, kS022, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS000, kS000, kS100, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS001, kS001, kS100, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS002, kS002, kS100, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS003, kS003, kS100, 1u);
    vfpu::store_scalar(game.rt, game.ctx, kS002, frame.at(8u));
    vfpu::store_scalar(game.rt, game.ctx, kS000, frame.at(0u));
    vfpu::store_scalar(game.rt, game.ctx, kS001, frame.at(4u));
    // The clamp helper leaves v0 as the caller had it: the bits of the size.
    {
        func_088F64D4(game, frame.at(0u), kOne);
    }
    constexpr float kBlueLimit = 0.7f;
    if (kBlueLimit < float_at(game, frame.at(8u))) put_float(game, frame.at(8u), kBlueLimit);
    const u32 count = u8_at(game, self + 0xFDu);
    put_float(game, frame.at(0xCu), 0.5f);
    if (static_cast<s32>(count) <= 0) return;
    u32 index = u8_at(game, self + 0xFCu);

    put(game, frame.at(0x24u), count + 1u);
    const u32 block = func_08B550E0(game, (count + 1u) << 4u);
    put(game, frame.at(0x20u), block);
    const float blue = hot::psp_mul(float_at(game, frame.at(8u)), 255.0f);
    const float green = hot::psp_mul(float_at(game, frame.at(4u)), 255.0f);
    const float red = hot::psp_mul(float_at(game, frame.at(0u)), 255.0f);
    const u32 blue_bits = truncated_word(blue);
    const u32 green_bits = truncated_word(green);
    const u32 red_bits = truncated_word(red);
    const u32 colour = ((blue_bits << 16u) + (green_bits << 8u)) + red_bits;
    u32 vertex = word(game, frame.at(0x20u));
    bool first = true;
    float alpha = 0.0f;
    const u32 entries = self + 0x74u;
    for (u32 done = 0u; done != count; ++done) {
        const u32 entry = entries + index * 20u;
        float level = static_cast<float>(s16_at(game, entry + 0x10u));
        level = hot::psp_mul(level, float_of(0x39800000u));
        if (kOne < level) {
            level = kOne;
        } else if (level < 0.0f) {
            level = 0.0f;
        }
        ++index;
        alpha = first ? 0.0f : hot::psp_mul(level, 255.0f);
        (void)func_088F8804(game, frame.at(0x10u), entry, view);
        const float limit = float_of(0x4F000000u);
        const float shifted = alpha - limit;
        const bool wide = limit <= alpha;
        u32 alpha_bits = truncated_word(alpha);
        if (static_cast<s32>(index) >= 6) index = 0u;
        if (wide) alpha_bits = truncated_word(shifted) | 0x80000000u;
        put(game, vertex, colour | (alpha_bits << 24u));
        first = false;
        put(game, vertex + 4u, word(game, frame.at(0x10u)));
        put(game, vertex + 8u, word(game, frame.at(0x14u)));
        put(game, vertex + 0xCu, word(game, frame.at(0x18u)));
        vertex += 0x10u;
    }
    const u32 anchor = self + 0x3Cu;
    func_088F8688(game, anchor, self, view);
    put(game, anchor + 0xCu, 0x66000000u | colour);
    put(game, vertex, 0xFF000000u | colour);
    put(game, vertex + 4u, word(game, self + 0x3Cu));
    put(game, vertex + 8u, word(game, anchor + 4u));
    put(game, vertex + 0xCu, word(game, anchor + 8u));
    func_08B555F8(game, word(game, frame.at(0x20u)));
    func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0u);
    func_08B55588(game, 2u, word(game, frame.at(0x24u)));
}

// Transforms the point at a1 (floats x, y, z) by the matrix at a2 into the three floats at a0: component r = x*m[+0x40+4r] + y*m[+0x50+4r]
// + z*m[+0x60+4r] + m[+0x70+4r], summed in that order. f0 ends as the last row's z term, z*m[+0x68].
GT_FUNCTION(0x088F8688u, func_088F8688, Void, (Game &game, u32 out, u32 point, u32 matrix)) {
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 step = row * 4u;
        // The point is read again for every row, after the previous row's store: out may be the point itself.
        const float x = float_at(game, point);
        const float y = float_at(game, point + 4u);
        const float z = float_at(game, point + 8u);
        const float xt = hot::psp_mul(x, float_at(game, matrix + 0x40u + step));
        const float yt = hot::psp_mul(y, float_at(game, matrix + 0x50u + step));
        const float zt = hot::psp_mul(z, float_at(game, matrix + 0x60u + step));
        put_float(game, out + step, xt + yt + zt + float_at(game, matrix + 0x70u + step));
    }
}

GT_FUNCTION(0x088F8734u, func_088F8734, Void, (Game &game, u32 input, u32 out, u32 matrix)) {
    float answer = 0.0f;
    Frame frame(game, 0x20u);
    func_08B5A7A8(game, frame.at(0u), input);
    const float next_f0 = float_at(game, frame.at(8u));
    const float next_f1 = std::bit_cast<float>(0x3A83126Fu);
    {
        const float result = func_088F77AC(game, next_f0, next_f1);
        answer = result;
    }

    const float d = answer;
    const float negd = -d;
    const float x = float_at(game, frame.at(0u));
    const float y = float_at(game, frame.at(4u));
    const float out0 = -(hot::psp_mul(x, float_at(game, matrix + 0xC0u)) + hot::psp_mul(y, float_at(game, matrix + 0xC4u))
                         + hot::psp_mul(d, float_at(game, matrix + 0xC8u)) + hot::psp_mul(negd, float_at(game, matrix + 0xCCu))) / d;
    const float out1 = -(hot::psp_mul(x, float_at(game, matrix + 0xD0u)) + hot::psp_mul(y, float_at(game, matrix + 0xD4u))
                         + hot::psp_mul(d, float_at(game, matrix + 0xD8u)) + hot::psp_mul(negd, float_at(game, matrix + 0xDCu))) / d;
    put_float(game, out, out0);
    put_float(game, out + 0xCu, negd);
    put_float(game, out + 8u, d);
    put_float(game, out + 4u, out1);
}

GT_FUNCTION(0x088F8804u, func_088F8804, Void, (Game &game, u32 out, u32 a, u32 b)) {
    const float denominator = float_at(game, b + 0x130u) + float_at(game, b + 0x130u);
    const float x = (float_at(game, a) * float_at(game, a + 0xCu) * float_at(game, b + 0x110u)
                     - float_at(game, a + 8u) * float_at(game, b + 0x114u)) / denominator;
    put_float(game, out, x);
    const float y = (float_at(game, a + 4u) * float_at(game, a + 0xCu) * float_at(game, b + 0x118u)
                     - float_at(game, a + 8u) * float_at(game, b + 0x11Cu)) / (float_at(game, b + 0x130u) + float_at(game, b + 0x130u));
    put_float(game, out + 4u, y);
    const float z = float_at(game, a + 8u);
    put_float(game, out + 0xCu, 1.0f);
    put_float(game, out + 8u, z);
}

GT_FUNCTION(0x088F8884u, func_088F8884, Void, (Game &game, u32 self)) {
    constexpr u32 kVtable3E60 = 0x08CC3E60u;
    put(game, self, kVtable3E60);
    put8(game, self + 0xCu, 1u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x4u, 0u);
    for (u32 offset = 0x8u; offset <= 0xBu; ++offset) put8(game, self + offset, 0u);
}

// func_088F8884 with other constants:
GT_FUNCTION(0x088F88B4u, func_088F88B4, Word, (Game &game, u32 self)) {
    constexpr u32 kVtable3E60 = 0x08CC3E60u;
    put(game, self, kVtable3E60);
    put8(game, self + 0xCu, 1u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x4u, 0u);
    for (u32 offset = 0x8u; offset <= 0xBu; ++offset) put8(game, self + offset, 0u);
    return kVtable3E60;
}

// func_088F88E4 / func_088F88FC(this, u8 value): the byte at +0x9 / +0x8 unless the one at +0xA is set.
GT_FUNCTION(0x088F88E4u, func_088F88E4, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 next_a1 = a1 & (0xFFu);
    answer = u8_at(game, a0 + 0xAu); result = answer;
    if (answer == 0u) put8(game, a0 + 0x9u, static_cast<u8>(next_a1));
    return result;
}

GT_FUNCTION(0x088F88FCu, func_088F88FC, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 next_a1 = a1 & (0xFFu);
    answer = u8_at(game, a0 + 0xAu); result = answer;
    if (answer == 0u) put8(game, a0 + 0x8u, static_cast<u8>(next_a1));
    return result;
}

GT_FUNCTION(0x088F8914u, func_088F8914, Void, (Game &)) {
}

GT_FUNCTION(0x088F891Cu, func_088F891C, Void, (Game &)) {
}

GT_FUNCTION(0x088F8924u, func_088F8924, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 9u, 1u);
    put8(game, a0 + 8u, 0u);
    put8(game, a0 + 0xAu, 1u);
    return 1u;
}

GT_FUNCTION(0x088F8938u, func_088F8938, Void, (Game &game, u32 self)) {
    put8(game, self + 10u, 0u);
}

GT_FUNCTION(0x088F8940u, func_088F8940, Void, (Game &)) {
}

GT_FUNCTION(0x088F8948u, func_088F8948, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088F8950u, func_088F8950, Word, (Game &)) {
    return 0u;
}

// Resets the state flags, with the first one set.
GT_FUNCTION(0x088F8958u, func_088F8958, Word, (Game &game, u32 self)) {
    put8(game, self + 0x8u, 1u);
    put(game, self + 0x10u, 0u);
    put8(game, self + 0x9u, 0u);
    put8(game, self + 0xAu, 0u);
    put8(game, self + 0xBu, 0u);
    return 1u;
}

GT_FUNCTION(0x088F8974u, func_088F8974, Void, (Game &)) {
}

GT_FUNCTION(0x088F897Cu, func_088F897C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC3EC8u);
    return 0x08CC3EC8u;
}

GT_FUNCTION(0x088F898Cu, func_088F898C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC3EC8u);
    return 0x08CC3EC8u;
}

GT_FUNCTION(0x088F899Cu, func_088F899C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3EC8u);
    func_08B64654(game, self);
}

// func_088F89AC(this): +0x2C = 0; for i in 0..3: the words +4+8i and +8+8i cleared, the bytes +0x24+i and +0x28+i = -1.
GT_FUNCTION(0x088F89ACu, func_088F89AC, Void, (Game &game, u32 self)) {
    put(game, self + 44u, 0u);
    for (u32 i = 0u; i < 4u; ++i) {
        put(game, self + 4u + 8u * i, 0u);
        put(game, self + 8u + 8u * i, 0u);
        put8(game, self + 36u + i, 0xFFu);
        put8(game, self + 40u + i, 0xFFu);
    }
}

GT_FUNCTION(0x088F8A14u, func_088F8A14, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 next_a0 = a0 + (a1);
    return static_cast<u32>(s8_at(game, next_a0 + 0x24u));
}

// Clears bit a1 of the bit set at +0x2C.
GT_FUNCTION(0x088F8A58u, func_088F8A58, Void, (Game &game, u32 a0, s32 bit)) {
    const u32 address = a0 + 0x2Cu + (static_cast<u32>(bit >> 5) << 2);
    const u32 old = word(game, address);
    const u32 mask = ~(1u << (static_cast<u32>(bit) & 31u));
    put(game, address, old & mask);
}

// func_088F8A84(this, i, value): the byte table at +0x24, entry i (func_088F8A14 reads it).
GT_FUNCTION(0x088F8A84u, func_088F8A84, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 next_a0 = a0 + (a1);
    put8(game, next_a0 + 0x24u, static_cast<u8>(a2));
}

// func_088F8A84 with other constants:
GT_FUNCTION(0x088F8A90u, func_088F8A90, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 next_a0 = a0 + (a1);
    put8(game, next_a0 + 0x28u, static_cast<u8>(a2));
}

GT_FUNCTION(0x088F8A9Cu, func_088F8A9C, Word, (Game &)) {
    return 8u;
}

// func_088F8AA4(this, i) -> how many of entry i's two words (+0x4 + 8i) are set; 0 when i (0..3) is
// masked in the bit set +0x2C.
GT_FUNCTION(0x088F8AA4u, func_088F8AA4, Word, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    if (0 <= i && i < 4 && ((static_cast<s32>(word(game, self + 44u + static_cast<u32>((i >> 5) << 2))) >> (i & 31)) & 1) != 0) {
        return 0u;
    }
    const u32 entry = self + (static_cast<u32>(i) << 3) + 4u;
    return (word(game, entry) != 0u ? 1u : 0u) + (word(game, entry + 4u) != 0u ? 1u : 0u);
}

// func_088F8B18(this) -> the sum of func_088F8AA4(this, i) over the bits i in 0..3 that are clear in the bit set +0x2C.
GT_FUNCTION(0x088F8B18u, func_088F8B18, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    u32 total = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 bits = word(game, self + 44u);
        if (((bits >> i) & 1u) == 0u) total += func_088F8AA4(game, self, i);
    }
    return total;
}

// func_088F8CC0(this, i, j) -> word j of pair i (8 bytes from +0x4), or 0 for i in 0..3 masked at +0x2C.
GT_FUNCTION(0x088F8CC0u, func_088F8CC0, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    const auto i = static_cast<s32>(a1);
    const u32 at = self + ((a1 * 2u + a2) << 2);
    if (i >= 0 && i < 4 && ((word(game, self + 44u + ((static_cast<u32>(i) >> 5) << 2)) >> (i & 31)) & 1u) != 0u) {
        return 0u;
    }
    return word(game, at + 4u);
}

// func_088F8D0C(this, i, j) -> the word at this->+4 + (2i + j) * 4, or 0 when i is 0..3 and bit i
// of the mask at +0x2C is set.
GT_FUNCTION(0x088F8D0Cu, func_088F8D0C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    const auto i = static_cast<s32>(a1);
    if (i >= 0 && i < 4 &&
        ((word(game, self + 0x2Cu + static_cast<u32>(i >> 5) * 4u) >> (i & 31)) & 1u) != 0u) {
        return 0u;
    }
    return word(game, (static_cast<u32>(i) * 2u + a2) * 4u + self + 0x4u);
}

// func_088F8D58(this, i) -> the word picked by the signed byte index at +0x24 + i
// (this->+4 + (2i + index) * 4); 0 when that index is negative, or when i is 0..3 and bit i of the
// mask at +0x2C is set.
GT_FUNCTION(0x088F8D58u, func_088F8D58, Word, (Game &game, u32 self, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    if (i >= 0 && i < 4) {
        const u32 mask = word(game, self + 0x2Cu + static_cast<u32>(i >> 5) * 4u);
        if (((mask >> (i & 31)) & 1u) != 0u) {
            return 0u;
        }
    }
    const auto index = static_cast<s32>(static_cast<s8>(u8_at(game, self + static_cast<u32>(i) + 0x24u)));
    return index < 0 ? 0u : word(game, self + static_cast<u32>(i * 2 + index) * 4u + 0x4u);
}

// 0x088F8DB4: for an index a1 in 0..3, the bit a1 of the word at a0 + 0x2C + 4 * (a1 >> 5) makes the result 0. Otherwise the signed
// byte at a0 + a1 + 0x24 (negative: result 0) selects the word at 4 * (2 * a1 + byte) + a0 + 4.
GT_FUNCTION(0x088F8DB4u, func_088F8DB4, Word, (Game &game, u32 base, u32 index)) {
    const u32 table = base + 0x2Cu;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < 4) {
        const u32 bits = word(game, table + (static_cast<u32>(static_cast<s32>(index) >> 5u) << 2));
        if ((static_cast<u32>(static_cast<s32>(bits) >> (index & 31u)) & 1u) != 0u) {
            return 0u;
        }
    }
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (base + index + 0x24u)))));
    if (static_cast<s32>(byte) < 0) {
        return 0u;
    }
    const u32 entry = (((index << 1) + byte) << 2) + base;
    return word(game, entry + 4u);
}

// func_088F9350(this): virtual +0x30 of each of the four entries (func_088F8D58) whose bit in the mask at
// +0x2C is clear.
GT_FUNCTION(0x088F9350u, func_088F9350, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0; i < 4u; ++i) {
        if (((word(game, self + 0x2Cu + ((i >> 5) << 2)) >> (i & 31u)) & 1u) != 0u) continue;
        const u32 entry = func_088F8D58(game, self, i);
        if (entry != 0u) call_slot(game, entry, 0x30u, {entry});
    }
}

// func_088F946C with other constants:
GT_FUNCTION(0x088F9458u, func_088F9458, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC3EC8u);
    put(game, a0 + 44u, 0u);
    func_088F89AC(game, a0);
}

// func_088F946C(this): vtable 0x08CC3EC8, then func_088F89AC(this) (tail call).
GT_FUNCTION(0x088F946Cu, func_088F946C, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC3EC8u);
    put(game, a0 + 44u, 0u);
    func_088F89AC(game, a0);
}

// func_088F9480(this, v, bit, index): the word at (+0x4 + 8 bit + 4 index) = v; with v the bit `bit` of the bit set
// +0x2C is cleared and nothing else happens, otherwise it is set (only 0..3) and the signed bytes +0x24 / +0x28
// (+ bit) that equal `index` become -1.
GT_FUNCTION(0x088F9480u, func_088F9480, Void, (Game &game, u32 self, u32 value, u32 bit, u32 index)) {
    put(game, self + bit * 8u + index * 4u + 4u, value);
    const s32 signed_bit = static_cast<s32>(bit);
    const u32 at = self + 44u + (static_cast<u32>(signed_bit >> 5) << 2);
    if (value != 0u) {
        put(game, at, word(game, at) & ~(1u << (bit & 31u)));
        return;
    }
    if (signed_bit >= 0 && signed_bit < 4) put(game, at, word(game, at) | (1u << (bit & 31u)));
    for (const u32 offset : {36u, 40u}) {
        const u32 byte_at = bit + self + offset;
        if (static_cast<u32>(s8_at(game, byte_at)) == index)
            put8(game, byte_at, 0xFFu);
    }
}

// Forwards to 08B1BF1C on the member at +0x40.
GT_FUNCTION(0x088F9528u, func_088F9528, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = word(game, a0 + 0x8u);
    const u32 argument_value = word(game, a1 + 0x10u);
    func_08B1BF1C(game, member + 0x40u, argument_value);
}

// func_08909A28 with other constants:
GT_FUNCTION(0x088F9538u, func_088F9538, Word, (Game &game, u32 a0)) {
    const u32 p = word(game, a0 + 0x8u);
    return p != 0u ? p + 0x18u : 0u;
}

// Static initialiser: sets a global float to 400.
GT_FUNCTION(0x088F9548u, func_088F9548, Word, (Game &game, u32 initialise, u32 priority)) {
    u32 result = 0u;
    result = 0xFFFFu;
    if (initialise == 1u) {
        result = 0x08CF0000u;
        if (priority == 0xFFFFu) put_float(game, 0x08CE9ECCu, 400.0f);
    }
    return result;
}

// Records the node +0x18 in the block at +8 and passes both to 08AF1DC8.
GT_FUNCTION(0x088F957Cu, func_088F957C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 block = word(game, a0 + 0x8u);
    const u32 first = word(game, a1 + 0x4u);
    const u32 node = block + 0x18u;
    if (block == 0u || node == 0u) return;
    put(game, block + 0xCu, node);
    func_08AF1DC8(game, first, block, 0x90u);
}

// func_088F960C(this): when this->ptr8's flag byte +0x14 is clear and it has a source at +0x10,
// sets the flag to the source's virtual +8 (source, &ptr8->member4).
GT_FUNCTION(0x088F960Cu, func_088F960C, Void, (Game &game, u32 a0)) {
    const u32 q = word(game, a0 + 0x8u);
    if (u8_at(game, q + 0x14u) != 0u) return;
    const u32 source = word(game, q + 0x10u);
    if (source == 0u) return;
    Frame frame(game, 0x10u);
    const u32 flag = call_pointer(game, word(game, word(game, source) + 0x8u), {source, q + 0x4u}).v0;
    put8(game, q + 0x14u, static_cast<u8>(flag));
}

// Refreshes the byte at state+0x14 through the helper's virtual +8, asks `source` (virtual +0x28) for an item, resizes the
// entry list of the owner's state to the item's size (virtual +8) and fills it from the item (virtual +0xC), then 0x08B1C324(list, index).
// a0 = owner, a1 = request, a2 = source. Returns the last call's result, or the item when the request has no list.
GT_FUNCTION(0x088F9658u, func_088F9658, Word, (Game &game, u32 owner, u32 request, u32 source)) {
    Frame frame(game, 0x60u);
    const u32 state = word(game, owner + 8u);
    if (u8_at(game, state + 0x14u) == 0u) {
        const u32 helper = word(game, state + 0x10u);
        if (helper != 0u) {
            const GuestResult flag = call_virtual(game, helper, 8u, {helper, state + 4u});
            put8(game, state + 0x14u, flag.v0);
        }
    }
    const u32 object = word(game, owner + 8u);
    const GuestResult made = call_virtual(game, source, 0x28u, {source});
    const u32 item = made.v0;
    if (item == 0u) return item;
    const u32 list = object + 0x40u;
    const u32 request_list = word(game, request + 0x10u);
    const u32 old_index = word(game, list + 4u);
    if (request_list == 0u) return item;
    func_08B1BEEC(game, list, request_list);
    const u32 index = word(game, list + 4u);
    const u32 old_entry = object + old_index * 12u + 0x10u;
    const u32 old_vector = old_entry + 0xCu;
    const u32 old_begin = word(game, old_vector);
    const u32 old_end = word(game, old_vector + 4u);
    const s32 old_count = static_cast<s32>(old_end - old_begin) >> 5;
    const u32 vector = object + index * 12u + 0x10u + 0xCu;
    const u32 wanted = call_virtual(game, item, 8u, {item, old_begin}).v0;
    for (u32 offset = 0x10u; offset < 0x30u; offset += 4u) put(game, frame.at(offset), 0u);
    const u32 first = word(game, vector);
    const u32 last = word(game, vector + 4u);
    const u32 have = static_cast<u32>(static_cast<s32>(last - first) >> 5);
    if (wanted < have) {
        func_08BBA6AC(game, vector, first + (wanted << 5), last);
    } else {
        func_08BBB178(game, vector, last, wanted - have, frame.at(0x10u));
    }
    u32 cursor = word(game, vector);
    if (static_cast<s32>(wanted) > 0) {
        u32 i = 0;
        do {
            const GuestResult got = call_virtual(game, item, 0xCu, {item, i, frame.at(0u)});
            const bool in_range = static_cast<s32>(i) < old_count;
            if (got.v0 != 0u || !in_range) {
                func_088FFFF8(game, cursor, frame.at(0u));
            } else {
                const u32 from = word(game, old_vector) + (i << 5);
                u32 words[8];
                for (u32 k = 0; k < 8u; ++k) words[k] = word(game, from + 4u * k);
                for (u32 k = 0; k < 8u; ++k) put(game, cursor + 4u * k, words[k]);
            }
            ++i;
            cursor += 0x20u;
        } while (i != wanted);
    }
    return func_08B1C324(game, list, index);
}

// 0x088F9888 (a0 = self, a1 = value): vtable 0x08CC3F08, +4 = 0, an 0x18-byte block from 0x08B62344 with vtable
// 0x08CC3FD8 at +0 / 0x08CC4004 at +4 / zero +8..+0x10 / byte +0x14 = 0 stored at +8; the guarded 0x08D76140 global
// (vtable 0x08CC4090) initialized once; then the block is read again from self+8, self+0xC = 0x08D7614C and
// block+0x10 = the value. Returns the block.
GT_FUNCTION(0x088F9888u, func_088F9888, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC3F08u);
    put(game, self + 4u, 0u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, block, 0x08CC3FD8u);
    put(game, block + 4u, 0x08CC4004u);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    put(game, block + 0x10u, 0u);
    put8(game, block + 0x14u, 0u);
    put(game, self + 8u, block);
    if (s8_at(game, 0x08D76140u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76140u)) != 0u) {
        put(game, 0x08D7614Cu, 0x08CC4090u);
        func_08B64494(game, 0x08D76140u);
    }
    const u32 kept = word(game, self + 8u);
    put(game, self + 0xCu, 0x08D7614Cu);
    put(game, kept + 0x10u, value);
    return kept;
}

// 0x088F9A58 (a0 = this, a1 = tag): constructor. this+4 = 0; a new 0x4C-byte object (vtable 0x08CC3F68, zeroed fields and a
// 3 x 12-byte block at +0x1C, 0x08B1C2BC(object + 0x40)) goes to this+8; a function-local static (guard 0x08D76138, slot
// 0x08D76148) is created on first use and its address stored at this+0xC; the tag goes to object+0x10. v0 = the object.
GT_FUNCTION(0x088F9A58u, func_088F9A58, Word, (Game &game, u32 self, u32 tag)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC3F38u);
    put(game, self + 4u, 0u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x4Cu));
    put(game, object, 0x08CC3F68u);
    put(game, object + 4u, 0x08CC3FA0u);
    put(game, object + 0x18u, 0x08CC3FBCu);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x10u, 0u);
    put8(game, object + 0x14u, 0u);
    u32 block = object + 0x1Cu;
    for (u32 index = 0; index < 3u; ++index) {
        put(game, block, 0u);
        put(game, block + 4u, 0u);
        put(game, block + 8u, 0u);
        block += 0xCu;
    }
    func_08B1C2BC(game, object + 0x40u);
    put(game, self + 8u, object);
    const u32 guard = 0x08D76138u;
    const u32 slot = 0x08D76148u;
    if (s8_at(game, guard) == 0) {
        if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            if (slot != 0u) put(game, slot, 0x08CC4060u);
            func_08B64494(game, guard);
        }
    }
    const u32 created = word(game, self + 8u);
    put(game, self + 0xCu, slot);
    put(game, created + 0x10u, tag);
    return created;
}

GT_FUNCTION(0x088F9C78u, func_088F9C78, Word, (Game &game, u32 self)) {
    return word(game, self);
}

// 0x088F9C80 (a0 = holder of a table, a1 = a key): the table's records are at word(holder) + 4 .. + 8, four bytes each with a
// signed halfword key at +0 and a value at +2. v0 = the value (its low 17 bits sign-extended) of the first record whose key is
// `key`, -1 when none is.
GT_FUNCTION(0x088F9C80u, func_088F9C80, Word, (Game &game, u32 a0, u32 key)) {
    const u32 container = word(game, a0);
    const u32 end = word(game, container + 8u);
    u32 record = word(game, container + 4u);
    if (record == end) {
        return 0xFFFFFFFFu;
    }
    for (;;) {
        if (static_cast<u32>(s16_at(game, record)) == key) {
            const u32 value = u16_at(game, record + 2u);
            return static_cast<u32>(static_cast<s32>(value << 17) >> 17);
        }
        const u32 next = record + 4u;
        if (end == next) {
            return 0xFFFFFFFFu;
        }
        record = next;
    }
}

// Number of words between the two pointers.
GT_FUNCTION(0x088FA074u, func_088FA074, Word, (Game &game, u32 a0)) {
    const u32 vector = word(game, a0);
    const u32 begin = word(game, vector + 0x4u);
    const u32 end = word(game, vector + 0x8u);
    return static_cast<u32>(static_cast<s32>(end - begin) >> 2);
}

// 0x088FA08C (a0 = out pointer, a1 = value): allocates 0x20 bytes, vtable 0x08CC40C0 at +0, clears +4/+8/+0xC/+0x10/
// +0x14/+0x18, stores a1 at +0x1C, *a0 = it, then the 0x08D76150 one-time init (table 0x08D76158, 0x08CC40E0, hook
// 0x08B64494) at out+4. v0 = the flag byte, sign-extended, when set, else 0x08B6441C's answer / 0x08B64494's result.
GT_FUNCTION(0x088FA08Cu, func_088FA08C, Word, (Game &game, u32 out, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 allocated = static_cast<u32>(func_08B62344(game, 0x20u));
    put(game, allocated, 0x08CC40C0u);
    const u32 first = allocated + 4u;
    const u32 second = allocated + 0x10u;
    put(game, first + 8u, 0u);
    put(game, first + 4u, 0u);
    put(game, allocated + 4u, 0u);
    put(game, allocated + 0x10u, 0u);
    put(game, second + 8u, 0u);
    put(game, second + 4u, 0u);
    put(game, allocated + 0x1Cu, value);
    put(game, out, allocated);
    u32 result = static_cast<u32>(s8_at(game, 0x08D76150u));
    if (result == 0u) {
        result = static_cast<u32>(func_08B6441C(game, 0x08D76150u));
        if (result != 0u) {
            put(game, 0x08D76158u, 0x08CC40E0u);
            result = static_cast<u32>(func_08B64494(game, 0x08D76150u));
        }
    }
    put(game, out + 4u, 0x08D76158u);
    return result;
}

GT_FUNCTION(0x088FA314u, func_088FA314, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 result = 0u;
    if (object != 0u && (word(game, object) & 0x1u) != 0u) result = 1u;
    return result;
}

// Byte field (bits 5-12) of the record at +4, or 0 without one.
GT_FUNCTION(0x088FA33Cu, func_088FA33C, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    u32 field = 0u;
    if (record != 0u) field = (word(game, record) >> 5) & 0xFFu;
    return field;
}

// Byte field (bits 13-20) of the record at +4, or 0 without one.
GT_FUNCTION(0x088FA358u, func_088FA358, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    u32 field = 0u;
    if (record != 0u) field = (word(game, record) >> 13) & 0xFFu;
    return field;
}

// Whether the attached record exists and has flag 0x2 set.
GT_FUNCTION(0x088FA374u, func_088FA374, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x2u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x4 set.
GT_FUNCTION(0x088FA39Cu, func_088FA39C, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x4u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x8 set.
GT_FUNCTION(0x088FA3C4u, func_088FA3C4, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x8u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x10 set.
GT_FUNCTION(0x088FA3ECu, func_088FA3EC, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x10u) != 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088FA414u, func_088FA414, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088FA41Cu, func_088FA41C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088FA424u, func_088FA424, Word, (Game &)) {
    return 1u;
}

// func_088FA42C(self, point, key, f12 = radius) -> 1 when the point (x +0, z +8) lies within radius of one of the segments
// that func_088FAD1C(&range, self->+4, &key, point) selects: halfword node indices [begin, end) into 16-byte nodes
// {x, z at +8, link at +0xC}, each segment running from a node to node + 1, or back by the negative link. The test is the
// squared distance to the start when the projection is negative, to the end when it overruns, else the perpendicular one.
GT_FUNCTION(0x088FA42Cu, func_088FA42C, Word, (Game &game, u32 self, u32 point, u32 key, float f0)) {
    const float radius2 = hot::psp_mul(f0, f0);
    Frame frame(game, 0x50u);
    put(game, frame.at(4u), key);
    const float pz = float_at(game, point + 8u);
    const float px = float_at(game, point);
    put(game, frame.at(0u), key);
    const u32 range = frame.at(0x20u);
    func_088FAD1C(game, range, word(game, self + 4u), frame.at(0u));
    const u32 nodes = word(game, range);
    u32 cursor = word(game, range + 4u);
    const u32 end = word(game, range + 8u);
    put(game, frame.at(8u), nodes);
    put(game, frame.at(0xCu), cursor);
    put(game, frame.at(0x10u), end);
    while (cursor < end && nodes != 0u) {
        const u32 node = nodes + (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, cursor)))) << 4);
        cursor += 2u;
        const u32 link = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, node + 0xCu))));
        u32 other = node + 0x10u;
        if (signed_of(link) < 0) other += link << 4;
        const float nz = float_at(game, node + 8u);
        const float nx = float_at(game, node);
        const float oz = float_at(game, other + 8u);
        const float ox = float_at(game, other);
        const float dz = pz - nz;
        const float dx = px - nx;
        const float sz = oz - nz;
        const float sx = ox - nx;
        const float near2 = hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz);
        const float length2 = hot::psp_mul(sx, sx) + hot::psp_mul(sz, sz);
        const float dot = hot::psp_mul(sx, dx) + hot::psp_mul(sz, dz);
        bool inside;
        if (dot < 0.0f) {
            inside = near2 < radius2;
        } else {
            const float ex = px - ox;
            const float ez = pz - oz;
            float distance2 = hot::psp_mul(ex, ex) + hot::psp_mul(ez, ez);
            const float start2 = hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz);
            if (!(length2 < dot)) distance2 = start2 - hot::psp_mul(dot, dot) / length2;
            inside = distance2 < radius2;
        }
        if (inside) {
            return 1u;
        }
    }
    return 0u;
}

// func_088FAB04(self, out) -> -1 when func_088FABD8(self->+4, record) fails; otherwise func_08BBBE68(out, record + 0x1C),
// out->+0x10 = out->+0x14 = 0.5, out->+0x18 = 0, and the record's +0x30 (or -1 when its +0x34 is negative).
GT_FUNCTION(0x088FAB04u, func_088FAB04, Word, (Game &game, u32 self, u32 out, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    const u32 record = frame.at(0u);
    put(game, record + 0x30u, 0u);
    put(game, record + 0x34u, 0xFFFFFFFFu);
    if (func_088FABD8(game, word(game, self + 4u), record, a2, a3) == 0u) {
        return 0xFFFFFFFFu;
    }
    func_08BBBE68(game, out, record + 0x1Cu);
    const u32 high = word(game, record + 0x34u);
    const u32 low = word(game, record + 0x30u);
    put_float(game, out + 0x14u, 0.5f);
    put(game, out + 0x18u, 0u);
    put_float(game, out + 0x10u, 0.5f);
    return signed_of(high) < 0 ? 0xFFFFFFFFu : low;
}

// func_088FAB84(this, a, b) -> func_08902554(this->second (+0x4), a, b, 0) when set, else
// func_08904A04(this->first, a, b, 0) when set, else 0.
GT_FUNCTION(0x088FAB84u, func_088FAB84, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    if (const u32 second = word(game, self + 0x4u); second != 0u)
        result = func_08902554(game, second, a1, a2);
    else if (const u32 first = word(game, self); first != 0u)
        result = func_08904A04(game, first, a1, a2);
    return result;
}

GT_FUNCTION(0x088FABD8u, func_088FABD8, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (const u32 first = word(game, self + 4u); first != 0u) result = func_08903208(game, first, a1, a2, a3);
    else if (const u32 second = word(game, self); second != 0u) result = func_08905500(game, second, a1, a2, a3);
    return result;
}

GT_FUNCTION(0x088FAC2Cu, func_088FAC2C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (const u32 first = word(game, self + 4u); first != 0u) result = func_089030EC(game, first, a1, a2, a3);
    else if (const u32 second = word(game, self); second != 0u) result = func_08904970(game, second, a1, a2, a3);
    return result;
}

// func_088FAC80(out, pair, x) -> out: func_08902F00(out, second, x) or func_08905300(out, first, x), or
// (0, 0) when the pair is empty.
GT_FUNCTION(0x088FAC80u, func_088FAC80, Void, (Game &game, u32 out, u32 pair, u32 a2, float f0)) {
    if (const u32 second = word(game, pair + 0x4u); second != 0u) {
        Frame frame(game, 0x10u);
        (void)func_08902F00(game, out, second, a2, f0);
    } else if (const u32 first = word(game, pair); first != 0u) {
        Frame frame(game, 0x10u);
        (void)func_08905300(game, out, first, a2, f0);
    } else {
        put(game, out, 0u);
        put(game, out + 0x4u, 0u);
    }
}

// func_088FACE8(this) -> func_089012D4(second) or func_0890379C(first), 0 with neither.
GT_FUNCTION(0x088FACE8u, func_088FACE8, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, float f0, float f1, float f2, float f3)) {
    if (const u32 second = word(game, self + 0x4u); second != 0u) {
        func_089012D4(game, second, a1, a2, a3, f0, f1, f2, f3);
        return;
    }
    const u32 first = word(game, self);
    if (first != 0u) func_0890379C(game, first, a1, a2, a3, f0, f1, f2, f3);
}

// 0x088FAD1C (a0 = the output record, a1 = the source): a 12-byte value is copied into a0 from a frame temporary that
// func_08900D94(frame, source->+4, a2) builds when source->+4 is set, else func_089032FC(frame + 0x10, source->+0, a2)
// when source->+0 is set (neither set leaves a0 untouched); v0 = a0.
GT_FUNCTION(0x088FAD1Cu, func_088FAD1C, Void, (Game &game, u32 target, u32 source, u32 argument_value)) {
    Frame frame(game, 0x30u);
    const u32 pointer = word(game, source + 4u);
    if (pointer != 0u) {
        func_08900D94(game, frame.at(0u), pointer, argument_value);
        put(game, target + 4u, word(game, frame.at(4u)));
        put(game, target, word(game, frame.at(0u)));
        put(game, target + 8u, word(game, frame.at(8u)));
    } else {
        const u32 other = word(game, source);
        if (other != 0u) {
            func_089032FC(game, frame.at(0x10u), other, argument_value);
            put(game, target + 4u, word(game, frame.at(0x14u)));
            put(game, target, word(game, frame.at(0x10u)));
            put(game, target + 8u, word(game, frame.at(0x18u)));
        }
    }
}

// Tests one flag bit in whichever of the two sources is attached.
GT_FUNCTION(0x088FADA8u, func_088FADA8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    const u32 primary = word(game, self + 0x4u);
    u32 result = 0u;
    if (primary != 0u) {
        result = word(game, primary + 0x38u) & (mask != 0u ? 1u : 0u);
    } else {
        const u32 fallback = word(game, self);
        if (fallback != 0u) result = (word(game, fallback + 0x94u) & mask) != 0u ? 1u : 0u;
    }
    return result;
}

// Tests a flag mask in whichever of the two sources is attached.
GT_FUNCTION(0x088FADF0u, func_088FADF0, Word, (Game &game, u32 self, u32 mask)) {
    const u32 primary = word(game, self + 0x4u);
    u32 result = 0u;
    if (primary != 0u) {
        result = (word(game, primary + 0x3Cu) & mask) != 0u ? 1u : 0u;
    } else {
        const u32 fallback = word(game, self);
        if (fallback != 0u) result = (word(game, fallback + 0x98u) & mask) != 0u ? 1u : 0u;
    }
    return result;
}

// func_088FAE2C(this) -> func_08900DE8(second) or func_08903350(first), 0 with neither.
GT_FUNCTION(0x088FAE2Cu, func_088FAE2C, Word, (Game &game, u32 self, u32 a1)) {
    if (const u32 second = word(game, self + 0x4u); second != 0u) {
        return func_08900DE8(game, second, a1);
    }
    const u32 first = word(game, self);
    if (first != 0u) return func_08903350(game, first, a1);
    return first;
}

// func_088FAE2C with other constants:
GT_FUNCTION(0x088FAE9Cu, func_088FAE9C, Word, (Game &game, u32 self, u32 a1)) {
    if (const u32 second = word(game, self + 0x4u); second != 0u) {
        return func_08900E48(game, second, a1);
    }
    const u32 first = word(game, self);
    if (first != 0u) return func_089033B0(game, first, a1);
    return first;
}

// func_088FB000(pair) -> the float at +0x1C of pair->second, else of pair->first, else 0.0.
GT_FUNCTION(0x088FB000u, func_088FB000, Float, (Game &game, u32 a0)) {
    const u32 second = word(game, a0 + 0x4u);
    const u32 first = word(game, a0);
    float result = 0.0f;
    if (second != 0u) result = float_at(game, second + 0x1Cu);
    else if (first != 0u) result = float_at(game, first + 0x1Cu);
    return result;
}

// func_088FB028(pair) -> the float at +0x14 of pair->second, else of pair->first, else 0.0.
GT_FUNCTION(0x088FB028u, func_088FB028, Float, (Game &game, u32 a0)) {
    const u32 second = word(game, a0 + 0x4u);
    const u32 first = word(game, a0);
    float result = 0.0f;
    if (second != 0u) result = float_at(game, second + 0x14u);
    else if (first != 0u) result = float_at(game, first + 0x14u);
    return result;
}

// Index of a 16-byte entry in whichever table is attached.
GT_FUNCTION(0x088FB050u, func_088FB050, Word, (Game &game, u32 self, u32 entry)) {
    const u32 primary = word(game, self + 0x4u);
    u32 result = 0u;
    if (primary != 0u) {
        result = static_cast<u32>(static_cast<s32>(entry - word(game, primary + 0xA0u)) >> 4);
    } else {
        const u32 fallback = word(game, self);
        if (fallback != 0u) result = static_cast<u32>(static_cast<s32>(entry - word(game, fallback + 0x84u)) >> 4);
    }
    return result;
}

// Address of a 16-byte entry in whichever table is attached.
GT_FUNCTION(0x088FB08Cu, func_088FB08C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 offset = a1 << 4;
    const u32 primary = word(game, self + 0x4u);
    u32 result = 0x08C8A45Cu;
    if (primary != 0u) {
        result = word(game, primary + 0xA0u) + offset;
    } else {
        const u32 fallback = word(game, self);
        if (fallback != 0u) result = word(game, fallback + 0x84u) + offset;
    }
    return result;
}

GT_FUNCTION(0x088FB144u, func_088FB144, Word, (Game &game, u32 self, float f0, float f1, float f2)) {
    if (const u32 second = word(game, self + 0x4u); second != 0u) {
        return func_089011E4(game, second, f0, f1, f2);
    }
    const u32 first = word(game, self);
    if (first != 0u) return func_089036AC(game, first, f0, f1, f2);
    return first;
}

// func_088FB1B4 / func_088FB144(this): func_08900E70 / func_089011E4 (second) or func_089033D8 /
// func_089036AC (first), 0 with neither (the pair holders of func_088FACE8).
GT_FUNCTION(0x088FB1B4u, func_088FB1B4, Word, (Game &game, u32 self, float f0)) {
    if (const u32 second = word(game, self + 0x4u); second != 0u) {
        return func_08900E70(game, second, f0);
    }
    const u32 first = word(game, self);
    if (first != 0u) return func_089033D8(game, first, f0);
    return first;
}

// func_08903350 with other constants:
GT_FUNCTION(0x088FB1ECu, func_088FB1EC, Word, (Game &game, u32 a0, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 value = 0u;
    if (i < static_cast<s32>(u16_at(game, a0 + 0x8u)))
        value = word(game, (a1 << 3) + word(game, a0 + 0x14u));
    return value;
}

// Address of an 8-byte element, or zero past the count.
GT_FUNCTION(0x088FB24Cu, func_088FB24C, Word, (Game &game, u32 self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(u16_at(game, self + 0x8u)))
        element = word(game, self + 0x14u) + (static_cast<u32>(index) << 3);
    return element;
}

// 0x088FB274: with a1, a2 float triples and i = a3, t = (f12 - a1[i]) / a2[i]; stores a0[k] = a1[k] + t * a2[k] for k = 0..2.
// f0..f2 and f12 and v0 = a1 + 4i keep the values the asm leaves.
GT_FUNCTION(0x088FB274u, func_088FB274, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const u32 next_a3 = a3 << (2);
    kept_f0 = float_at(game, (next_a3 + a1));
    const u32 next_a3_2 = next_a3 + (a2);
    kept_f2 = float_at(game, next_a3_2);
    const float next_f0 = f0 - kept_f0;
    kept_f0 = float_at(game, a2);
    kept_f1 = float_at(game, a1);
    const float next_f0_2 = next_f0 / kept_f2;
    kept_f0 = hot::psp_mul(next_f0_2, kept_f0);
    kept_f1 = kept_f1 + kept_f0;
    put_float(game, a0, kept_f1);
    kept_f0 = float_at(game, a2 + 4u);
    kept_f1 = float_at(game, a1 + 4u);
    kept_f0 = hot::psp_mul(next_f0_2, kept_f0);
    kept_f1 = kept_f1 + kept_f0;
    put_float(game, a0 + 4u, kept_f1);
    kept_f2 = float_at(game, a2 + 8u);
    kept_f0 = float_at(game, a1 + 8u);
    const float next_f0_3 = hot::psp_mul(next_f0_2, kept_f2);
    kept_f0 = kept_f0 + next_f0_3;
    put_float(game, a0 + 8u, kept_f0);
}

// 0x088FB2D0 (a0 = float array A, a1 = float array B, a2 = first index, below 3): a leaf that builds a 2-bit code over the indices
// from a2 up to 2. Per index: bit 0 when B[i] < A[i], else bit 1 when A[i + 3] < B[i]; the code is shifted left by 2 per index.
// Returns the code in v0 and v1.
GT_FUNCTION(0x088FB2D0u, func_088FB2D0, Word, (Game &game, u32 a0, u32 a1, u32 first)) {
    u32 code = 0u;
    if (static_cast<s32>(first) < 3) {
        u32 a = a0 + (first << 2);
        u32 b = a1 + (first << 2);
        u32 index = first;
        do {
            const float b_value = float_at(game, b);
            const float a_value = float_at(game, a);
            code <<= 2;
            if (b_value < a_value) {
                code |= 1u;
            } else if (float_at(game, a + 0xCu) < b_value) {
                code |= 2u;
            }
            ++index;
            a += 4u;
            b += 4u;
        } while (index != 3u);
    }
    return code;
}

// Re-splits two boxes while their flags (from func_088FB2D0 against `object`) still overlap, at most while depth < 3.
// Gives 0 when both flag sets share a bit, 1 when both are clear or the depth limit is reached.
GT_FUNCTION(0x088FB3D8u, func_088FB3D8, Word, (Game &game, u32 object, u32 first, u32 second, u32 depth)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(depth) >= 3) return 1u;
    put(game, frame.at(0u), func_088FB2D0(game, object, first, depth));
    const u32 answer = func_088FB2D0(game, object, second, depth);
    u32 low = word(game, frame.at(0u));
    put(game, frame.at(4u), answer);
    if ((answer & low) != 0u) return 0u;
    u32 either = answer | low;
    while (either != 0u) {
        const u32 start = low != 0u ? first : second;
        const u32 slot = frame.at(low != 0u ? 0u : 4u);
        const u32 flags = word(game, slot);
        static constexpr struct {
            u32 flag;
            u32 offset;
            u32 mode;
        } kRules[] = {{1u, 8u, 2u}, {2u, 0x14u, 2u}, {4u, 4u, 1u}, {8u, 0x10u, 1u}, {0x10u, 0u, 0u}, {0x20u, 0xCu, 0u}};
        for (const auto &rule : kRules) {
            if ((flags & rule.flag) == 0u) continue;
            func_088FB338(game, start, first, second, rule.mode, float_at(game, object + rule.offset));
            break;
        }
        put(game, slot, func_088FB2D0(game, object, start, depth));
        low = word(game, frame.at(0u));
        const u32 high = word(game, frame.at(4u));
        if ((high & low) != 0u) return 0u;
        either = high | low;
    }
    return 1u;
}

// func_088FB560(this, n): adds n to the word at +0x8 when it is set.
GT_FUNCTION(0x088FB560u, func_088FB560, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 0x8u);
    const u32 next_a1 = a1 + (value);
    if (value != 0u) put(game, a0 + 0x8u, next_a1);
}

// func_088FB578(entry, delta): the pointer +0x4 += delta when set.
GT_FUNCTION(0x088FB578u, func_088FB578, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 4u);
    const u32 next_a1 = a1 + (value);
    if (value != 0u) put(game, a0 + 4u, next_a1);
}

// Fills a two-word handle from whichever of the two sources is attached.
GT_FUNCTION(0x088FB590u, func_088FB590, Word, (Game &game, u32 out, u32 self)) {
    const u32 primary = word(game, self + 0x4u);
    if (primary != 0u) {
        const u32 first = word(game, primary + 0xACu);
        const u32 second = word(game, primary + 0xB0u);
        put(game, out, first);
        put(game, out + 0x4u, second);
    } else {
        const u32 fallback = word(game, self);
        if (fallback != 0u) {
            const u32 first = u16_at(game, fallback + 0x52u);
            const u32 second = word(game, fallback + 0x90u);
            put(game, out, first);
            put(game, out + 0x4u, second);
        } else {
            put(game, out, 0u);
            put(game, out + 0x4u, 0u);
        }
    }
    return out;
}

// 0x088FB5D8 (a0 = the output, a1 = the source, a2 = two floats): the word at +4 of the source (else the word at +0)
// selects the branch: 0x08902884(out, first, sp + 8, source) with the two floats at sp + 8 / sp + 0xC, or
// 0x08904A8C(out, second, sp, source) with them at sp / sp + 4; neither leaves three zero words at the output.
// v0 = the output.
GT_FUNCTION(0x088FB5D8u, func_088FB5D8, Void, (Game &game, u32 out, u32 source, u32 values)) {
    Frame frame(game, 0x20u);
    const u32 first = word(game, source + 4u);
    if (first != 0u) {
        put_float(game, frame.at(8u), float_at(game, values));
        put_float(game, frame.at(0xCu), float_at(game, values + 4u));
        func_08902884(game, out, first, frame.at(8u));
        return;
    }
    const u32 second = word(game, source);
    if (second != 0u) {
        put_float(game, frame.at(0u), float_at(game, values));
        put_float(game, frame.at(4u), float_at(game, values + 4u));
        func_08904A8C(game, out, second, frame.at(0u));
        return;
    }
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
}

// func_088FB590 with other constants:
GT_FUNCTION(0x088FB668u, func_088FB668, Word, (Game &game, u32 out, u32 self)) {
    const u32 primary = word(game, self + 0x4u);
    if (primary != 0u) {
        const u32 first = word(game, primary + 0x4Cu);
        const u32 second = word(game, primary + 0x50u);
        put(game, out, first);
        put(game, out + 0x4u, second);
    } else {
        const u32 fallback = word(game, self);
        if (fallback != 0u) {
            const u32 first = u16_at(game, fallback + 0x3Au);
            const u32 second = word(game, fallback + 0x5Cu);
            put(game, out, first);
            put(game, out + 0x4u, second);
        } else {
            put(game, out, 0u);
            put(game, out + 0x4u, 0u);
        }
    }
    return out;
}

// Splits a box into two halves at a coordinate of one axis.
GT_FUNCTION(0x088FB6B0u, func_088FB6B0, Void, (Game &game, u32 source, u32 first, u32 second, u32 a3, float scale)) {
    const u32 index = a3 << 2;
    const auto copy_pair = [&](u32 from_a, u32 from_b, u32 to_a, u32 to_b) {
        const u32 a = word(game, from_a);
        const u32 b = word(game, from_b);
        put(game, to_a, a);
        put(game, to_b, b);
    };
    copy_pair(source, source + 0xCu, first, first + 0xCu);
    copy_pair(source + 0x4u, source + 0x10u, first + 0x4u, first + 0x10u);
    copy_pair(source + 0x8u, source + 0x14u, first + 0x8u, first + 0x14u);
    copy_pair(source, source + 0xCu, second, second + 0xCu);
    copy_pair(source + 0x4u, source + 0x10u, second + 0x4u, second + 0x10u);
    copy_pair(source + 0x14u, source + 0x8u, second + 0x14u, second + 0x8u);
    put_float(game, index + first + 0xCu, scale);
    put_float(game, index + second, scale);
}

// func_088FB970(this, delta): relocates the pointers +0x14, +0x18, +0x1C, +0x10 (when set) by delta, then
// func_088FB578(entry, delta) for each of the +0x8 (halfword) 8-byte entries of the table +0x14.
GT_FUNCTION(0x088FB970u, func_088FB970, Void, (Game &game, u32 self, u32 delta)) {
    for (const u32 offset : {20u, 24u, 28u, 16u}) {
        const u32 value = word(game, self + offset);
        if (value != 0u) put(game, self + offset, value + delta);
    }
    if (static_cast<s32>(u16_at(game, self + 8u)) <= 0) return;
    Frame frame(game, 0x10u);
    s32 i = 0;
    do {
        (void)func_088FB578(game, word(game, self + 20u) + (static_cast<u32>(i) << 3), delta);
        ++i;
    } while (i < static_cast<s32>(u16_at(game, self + 8u)));
}

// func_088FBA1C(this, x, const pair *p) -> the non-negative distance of the +0x4 path (func_0890265C) or,
// without one, the +0x0 path (func_08904E08), for (x, *p); 0 with neither.
GT_FUNCTION(0x088FBA1Cu, func_088FBA1C, Float, (Game &game, u32 self, u32 x, u32 pair)) {
    Frame frame(game, 0x30u);
    float value;
    if (const u32 path = word(game, self + 0x4u); path != 0u) {
        put(game, frame.at(28u), word(game, pair + 0x4u));
        put(game, frame.at(24u), word(game, pair));
        value = func_0890265C(game, path, x, frame.at(24u));
    } else if (const u32 other = word(game, self); other != 0u) {
        put(game, frame.at(20u), word(game, pair + 0x4u));
        put(game, frame.at(16u), word(game, pair));
        value = func_08904E08(game, other, x, frame.at(16u));
    } else {
        return 0.0f;
    }
    return 0.0f < value ? value : 0.0f;
}

GT_FUNCTION(0x088FBACCu, func_088FBACC, Void, (Game &)) {
}

GT_FUNCTION(0x088FBAD4u, func_088FBAD4, Void, (Game &)) {
}

GT_FUNCTION(0x088FBADCu, func_088FBADC, Void, (Game &)) {
}

GT_FUNCTION(0x088FBAE4u, func_088FBAE4, Void, (Game &)) {
}

// Virtual call through slot +0x3C.
GT_FUNCTION(0x088FBAECu, func_088FBAEC, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x3Cu);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

// Adds the named entry to the list at +0x528 of the object's owner.
GT_FUNCTION(0x088FBB00u, func_088FBB00, Void, (Game &game, u32 self, u32 reference)) {
    u32 name;
    {
        Frame frame(game, 0x10u);
        const u32 owner = call_pointer(game, word(game, word(game, self) + 0x3Cu), {self}).v0;
        if (owner == 0u) return;
        name = word(game, reference);
        func_08AB8864(game, name);
        func_08910C6C(game);
    }
    func_08910C74(game);
}

// func_088FBB70(this) -> &object->member3C of this's virtual +0x30 result when that object's word at
// +0x18 is set, else NULL.
GT_FUNCTION(0x088FBB70u, func_088FBB70, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = call_pointer(game, word(game, word(game, self) + 0x30u), {self}).v0;
    return (object != 0u && word(game, object + 0x18u) != 0u) ? object + 0x3Cu : 0u;
}

GT_FUNCTION(0x088FBBB0u, func_088FBBB0, Void, (Game &game, u32 self, u32 argument_value)) {
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        target = call_pointer(game, word(game, word(game, self) + 0x30u), {self, argument_value}).v0;
    }
    if (target != 0u) func_08961374(game, target + 0x540u, argument_value);
}

GT_FUNCTION(0x088FBBFCu, func_088FBBFC, Word, (Game &)) {
    return 0u;
}

// Field 0x0u of the object at +0x28.
GT_FUNCTION(0x088FBC04u, func_088FBC04, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x28u);
    return word(game, object + 0x0u);
}

// Field 0x0u of the object at +0x28.
GT_FUNCTION(0x088FBC10u, func_088FBC10, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x28u);
    return word(game, object + 0x0u);
}

GT_FUNCTION(0x088FBC1Cu, func_088FBC1C, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x088FBC24u, func_088FBC24, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x088FBC2Cu, func_088FBC2C, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

// Field 0x0u of the object at +0x2C.
GT_FUNCTION(0x088FBC34u, func_088FBC34, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x2Cu);
    return word(game, object + 0x0u);
}

// The list head at +0x2C: when its first entry exists, the entry's sub-object at +4 has zero at +0x2C and func_08906398
// accepts the entry's +0x34 address, the result is head + 0x6C; else 0.
GT_FUNCTION(0x088FBC40u, func_088FBC40, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, self + 0x2Cu);
    u32 result = 0u;
    const u32 first = word(game, holder);
    if (first != 0u) {
        const u32 p = first + 0x34u;
        if (word(game, word(game, first + 4u) + 0x2Cu) == 0u) {
            const u32 accepted = func_08906398(game, p);
            if (accepted != 0u) result = word(game, holder) + 0x6Cu;
        }
    }
    return result;
}

// func_088FBC98(this, x, object): with an object whose virtuals +0x68 and +0x6C hold, func_089624FC(x's
// +0x8) holding and an id (virtual +0x38, 64-bit) other than -1: the virtual +0x40(this, x's +0x8, object)
// unless this has a current item (virtual +0x30). Otherwise, with a current item, its +0x540 is reset
// (func_08961310) and the virtual +0x44(this) runs.
GT_FUNCTION(0x088FBC98u, func_088FBC98, Void, (Game &game, u32 self, u32 x, u32 object)) {
    u32 current;
    bool usable = false;
    {
        Frame frame(game, 0x20u);
        current = call_pointer(game, word(game, word(game, self) + 48u), {self, x, object}).v0;
        if (object != 0u && call_pointer(game, word(game, word(game, object) + 104u), {object}).v0 != 0u &&
            call_pointer(game, word(game, word(game, object) + 108u), {object}).v0 != 0u &&
            func_089624FC(game, word(game, x + 8u)) != 0u) {
            high_word_before(game, word(game, object));  // v1 = the vtable at the jalr: a method with no high word leaves it
            const GuestResult id = call_pointer(game, word(game, word(game, object) + 56u), {object});
            usable = id.v0 != 0xFFFFFFFFu || id.v1 != 0xFFFFFFFFu;
        }
        if (usable) {
            if (current != 0u) return;
        } else {
            if (current == 0u) {
                return;
            }
            (void)func_08961310(game, current + 1344u);
        }
    }
    if (usable) call_slot(game, self, 64u, {self, word(game, x + 8u), object});
    else call_slot(game, self, 68u, {self});
}

} // namespace gt::game
