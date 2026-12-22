// shape_batch_43: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_43 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

namespace {
// A call to a callee with float arguments: v0, v1 and f0 are left as the callee did.
[[maybe_unused]] float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                                  std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
} // namespace

// Builds a five-float record (a pitch/drag style parameter set) from an angle and three factors.
void func_08AD7AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float gain = ctx.fpr[12];
    const float angle = ctx.fpr[13];
    const float divisor = ctx.fpr[14];
    float ratio = ctx.fpr[15];
    GuestFrame frame(ctx, 0x30u);
    call_float(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)}, {angle});
    const float side = psp_mul(float_at(rt, frame.at(0x4u)), -2.0f);
    const float alpha = psp_mul(float_at(rt, frame.at(0x0u)), 0.5f) / divisor;
    const float floor_value = std::bit_cast<float>(0x39800000u);
    if (!(floor_value < ratio)) ratio = floor_value;
    const float root = std::sqrt(ratio);
    const float inverse = 1.0f / root;
    const float up = psp_mul(alpha, root);
    const float low = 1.0f - up;
    const float high = up + 1.0f;
    const float down = psp_mul(alpha, inverse);
    const float scale = 1.0f / (down + 1.0f);
    const float scaled_gain = psp_mul(gain, scale);
    put_float(rt, out + 0x10u, psp_mul(1.0f - down, scale));
    put_float(rt, out + 0x0u, psp_mul(high, scaled_gain));
    put_float(rt, out + 0x4u, psp_mul(side, scaled_gain));
    put_float(rt, out + 0x8u, psp_mul(low, scaled_gain));
    put_float(rt, out + 0xCu, psp_mul(side, scale));
}

// Whether two nine-float records are equal.
void func_08B4CE6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = ctx.gpr[4];
    const u32 right = ctx.gpr[5];
    const bool equal = float_at(rt, left + 0x0u) == float_at(rt, right + 0x0u) &&
                       float_at(rt, left + 0xCu) == float_at(rt, right + 0xCu) &&
                       float_at(rt, left + 0x18u) == float_at(rt, right + 0x18u) &&
                       float_at(rt, left + 0x4u) == float_at(rt, right + 0x4u) &&
                       float_at(rt, left + 0x10u) == float_at(rt, right + 0x10u) &&
                       float_at(rt, left + 0x1Cu) == float_at(rt, right + 0x1Cu) &&
                       float_at(rt, left + 0x8u) == float_at(rt, right + 0x8u) &&
                       float_at(rt, left + 0x14u) == float_at(rt, right + 0x14u) &&
                       float_at(rt, left + 0x20u) == float_at(rt, right + 0x20u);
    ctx.gpr[2] = equal ? 1u : 0u;
}

// Formats a name from a record into the string at `out`, through a temporary string stream.
void func_08A80468(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 stream = frame.at(0x4u);
    call(rt, ctx, 0x08AAB5DCu, {stream, record});
    const u32 first = call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB1514u});
    const u32 item = word(rt, record + 0x18u);
    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1524u});
    const u32 name = call(rt, ctx, 0x08A5D454u, {item});
    const u32 second = call(rt, ctx, 0x08AABA8Cu, {first, name});
    call(rt, ctx, 0x08AABA8Cu, {second, 0x08CB1534u});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {out, text});
    const u32 data = word(rt, frame.at(0x4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 previous = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(previous) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
    ctx.gpr[2] = out;
}

// Constructs a string joining the pieces two other objects hold.
void func_08B193F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08D752A4u);
    const u32 source = word(rt, other + 0x2Cu);
    if (source != 0u) {
        const u32 base = word(rt, source + 0x8u);
        if (base != 0u) {
            call(rt, ctx, 0x08C4CD2Cu, {base, self});
            if (word(rt, word(rt, self) - 0xCu) != 0u) call(rt, ctx, 0x08B952A8u, {self, 0x08CB5288u, 2u});
            const u32 piece = word(rt, source + 0x4u);
            const u32 length = call(rt, ctx, 0x08B35F60u, {piece});
            call(rt, ctx, 0x08B952A8u, {self, piece, length});
        }
    }
    if (word(rt, word(rt, self) - 0xCu) != 0u) call(rt, ctx, 0x08B952A8u, {self, 0x08CB5288u, 2u});
    const u32 tail = word(rt, other + 0x8u);
    const u32 tail_length = call(rt, ctx, 0x08B35F60u, {tail});
    call(rt, ctx, 0x08B952A8u, {self, tail, tail_length});
    ctx.gpr[2] = self;
}

// A base-2 logarithm of a float; -inf for a zero, NaN for a negative number.
void func_08B8486C(Runtime &rt, AllegrexContext &ctx) {
    const u32 bits = std::bit_cast<u32>(ctx.fpr[12]);
    const u32 mantissa = bits & 0x007FFFFFu;
    const bool large = 0x003504F3 < static_cast<s32>(mantissa);
    ctx.gpr[2] = large ? 1u : 0u;
    if (static_cast<s32>(bits) <= 0) {
        ctx.fpr[0] = std::bit_cast<float>((bits & 0x7FFFFFFFu) != 0u ? 0xFF80FFFFu : 0xFF800000u);
        return;
    }
    u32 numerator = mantissa;
    u32 denominator = mantissa + 0xFF800000u;
    u32 exponent_bits = bits + 0xFF800000u;
    if (large) {
        numerator = mantissa + 0xFF800000u;
        denominator = mantissa;
        exponent_bits = bits;
    }
    const float top = static_cast<float>(static_cast<s32>(numerator));
    const float bottom = static_cast<float>(static_cast<s32>(denominator + 0x01800000u));
    const u32 exponent = static_cast<u32>(static_cast<s32>(exponent_bits) >> 23);
    const float ratio = top / bottom;
    const float whole = static_cast<float>(static_cast<s32>(exponent * 0x004D104Du + 0xDA11FA1Au));
    const float square = psp_mul(ratio, ratio);
    const float scaled = psp_mul(whole, float_at(rt, 0x08CB622Cu));
    float series = psp_mul(square, float_at(rt, 0x08CB6230u)) + float_at(rt, 0x08CB6234u);
    series = psp_mul(series, square) + float_at(rt, 0x08CB6238u);
    ctx.fpr[0] = scaled + psp_mul(ratio, series);
}

// Averages the two halves of a box into the three floats after the object's radius, then stores the radius.
void func_08AF9BBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 low = ctx.gpr[5];
    const u32 high = ctx.gpr[6];
    ctx.gpr[2] = 8u;
    if (rt.memory().load8(self + 0x13u) != 8u) return;
    const u32 faces = word(rt, self + 0x14u);
    ctx.gpr[2] = faces;
    if (faces == 0u) return;
    for (u32 i = 0u; i != 2u; ++i) {
        for (u32 j = 0u; j != 2u; ++j) {
            for (u32 k = 0u; k != 2u; ++k) {
                const u32 corner = faces + i * 0x30u + j * 0x18u + k * 0xCu;
                put(rt, corner + 0x0u, word(rt, (i == 0u ? high : low) + 0x0u));
                put(rt, corner + 0x4u, word(rt, (j == 0u ? high : low) + 0x4u));
                put(rt, corner + 0x8u, word(rt, (k == 0u ? high : low) + 0x8u));
            }
        }
    }
    float sum = 0.0f;
    for (u32 i = 0u; i != 3u; ++i) {
        const float top = float_at(rt, high + i * 4u);
        const float middle = psp_mul(float_at(rt, low + i * 4u) + top, 0.5f);
        put_float(rt, self + 0x4u + i * 4u, middle);
        const float half = float_at(rt, high + i * 4u) - middle;
        sum = sum + psp_mul(half, half);
    }
    put_float(rt, self + 0x0u, std::sqrt(sum));
    ctx.gpr[2] = self + 0xCu;
}

// The sine of half the angle a clamped cosine gives; normalizes the axis into `axis` and stores the doubled angle.
void func_08B4F984(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    const u32 axis = ctx.gpr[5];
    const u32 angle_out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    float cosine = float_at(rt, source + 0xCu);
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;
    const float half = call_float(rt, ctx, 0x08B49F3Cu, {}, {cosine});
    const float sine = call_float(rt, ctx, 0x08B49CC8u, {}, {half});
    if (sine == 0.0f) {
        put_float(rt, axis + 0x8u, 0.0f);
        put_float(rt, axis + 0x0u, 0.0f);
        put_float(rt, axis + 0x4u, 0.0f);
    } else {
        const float inverse = 1.0f / sine;
        put(rt, axis + 0x0u, word(rt, source + 0x0u));
        put(rt, axis + 0x4u, word(rt, source + 0x4u));
        put(rt, axis + 0x8u, word(rt, source + 0x8u));
        call_float(rt, ctx, 0x08B4A5E8u, {axis}, {inverse});
    }
    put_float(rt, angle_out, half + half);
    ctx.fpr[0] = sine;
}

// Walks a list of nodes, returning each to the pool's free list, then empties the list.
void func_08B024DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 list = self + 0x98u;
    const s32 first = static_cast<std::int16_t>(rt.memory().load16(self + 0x98u));
    GuestFrame frame(ctx, 0x20u);
    u32 node = 0u;
    if (first >= 0) node = word(rt, word(rt, self + 0xA0u)) + static_cast<u32>(first) * 6u;
    const u32 table = word(rt, list + 0x8u);
    const u32 pool = self + 0x88u;
    while (node != 0u) {
        const s32 next = static_cast<std::int16_t>(rt.memory().load16(node + 0x4u));
        u32 following = 0u;
        if (next >= 0) following = word(rt, table) + static_cast<u32>(next) * 6u;
        rt.memory().store16(node + 0x4u, rt.memory().load16(self + 0x88u));
        const u32 base = word(rt, word(rt, self + 0x90u));
        const u32 halves = static_cast<u32>(static_cast<s32>(node - base) >> 1);
        const u32 index = halves * 0xAAAAAAABu;
        const auto half_index = static_cast<std::uint16_t>(index);
        node = following;
        if (static_cast<std::int16_t>(rt.memory().load16(pool + 0x0u)) == -1) rt.memory().store16(pool + 0x2u, half_index);
        const u32 count = word(rt, pool + 0x4u);
        rt.memory().store16(pool + 0x0u, half_index);
        put(rt, pool + 0x4u, count + 1u);
    }
    rt.memory().store16(list + 0x2u, 0xFFFFu);
    put(rt, list + 0x4u, 0u);
    rt.memory().store16(list + 0x0u, 0xFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// An inverse square root by two Newton steps from a linear guess; zero for a number not above zero.
void func_08B49A68(Runtime &, AllegrexContext &ctx) {
    const float value = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(value);
    ctx.gpr[2] = bits;
    if (value <= 0.0f) {
        ctx.fpr[0] = 0.0f;
        return;
    }
    const u32 biased = (bits >> 23) & 0xFFu;
    s32 exponent = static_cast<s32>(biased) - 0x7F;
    float mantissa = std::bit_cast<float>((bits & 0x007FFFFFu) | 0x3F800000u);
    float guess;
    if ((exponent & 1) != 0) {
        mantissa = psp_mul(mantissa, 0.5f);
        guess = psp_mul(mantissa, std::bit_cast<float>(0xBF4F5B4Fu)) + std::bit_cast<float>(0x3FE4D456u);
        exponent = static_cast<s32>(biased) - 0x7E;
    } else {
        guess = psp_mul(mantissa, std::bit_cast<float>(0xBE929F9Du)) + std::bit_cast<float>(0x3FA1CE5Bu);
    }
    float estimate = psp_mul(mantissa, guess);
    const u32 scale_bits = static_cast<u32>(0x7F - (exponent >> 1)) << 23;
    ctx.gpr[2] = scale_bits;
    estimate = psp_mul(guess, estimate);
    estimate = 3.0f - estimate;
    estimate = psp_mul(guess, estimate);
    estimate = psp_mul(estimate, 0.5f);
    for (int step = 0; step != 2; ++step) {
        float product = psp_mul(mantissa, estimate);
        product = psp_mul(estimate, product);
        product = 3.0f - product;
        estimate = psp_mul(estimate, product);
        estimate = psp_mul(estimate, 0.5f);
    }
    ctx.fpr[0] = psp_mul(estimate, std::bit_cast<float>(scale_bits));
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08B95EBC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75018u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75018u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75358u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75018u});
    }
    if (rt.memory().load8(0x08D75010u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75010u}) != 0u) {
        put(rt, 0x08D7534Cu + 0x8u, 0x08CBF938u);
        put(rt, 0x08D7534Cu + 0x4u, 0x08D75358u);
        put(rt, 0x08D7534Cu, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75010u});
    }
    ctx.gpr[2] = 0x08D7534Cu;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08B960B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75098u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75098u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75344u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75098u});
    }
    if (rt.memory().load8(0x08D75090u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75090u}) != 0u) {
        put(rt, 0x08D75338u + 0x8u, 0x08CBF934u);
        put(rt, 0x08D75338u + 0x4u, 0x08D75344u);
        put(rt, 0x08D75338u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75090u});
    }
    ctx.gpr[2] = 0x08D75338u;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08B961B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D750C8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750C8u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D7531Cu, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D750C8u});
    }
    if (rt.memory().load8(0x08D750C0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750C0u}) != 0u) {
        put(rt, 0x08D75310u + 0x8u, 0x08CBF92Cu);
        put(rt, 0x08D75310u + 0x4u, 0x08D7531Cu);
        put(rt, 0x08D75310u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D750C0u});
    }
    ctx.gpr[2] = 0x08D75310u;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08B962B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75088u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75088u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75330u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75088u});
    }
    if (rt.memory().load8(0x08D75080u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75080u}) != 0u) {
        put(rt, 0x08D75324u + 0x8u, 0x08CBF930u);
        put(rt, 0x08D75324u + 0x4u, 0x08D75330u);
        put(rt, 0x08D75324u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75080u});
    }
    ctx.gpr[2] = 0x08D75324u;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08B963B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75018u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75018u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75358u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75018u});
    }
    if (rt.memory().load8(0x08D75010u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75010u}) != 0u) {
        put(rt, 0x08D7534Cu + 0x8u, 0x08CBF938u);
        put(rt, 0x08D7534Cu + 0x4u, 0x08D75358u);
        put(rt, 0x08D7534Cu, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75010u});
    }
    ctx.gpr[2] = 0x08D7534Cu;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08BA4E7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75038u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75038u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75E30u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75038u});
    }
    if (rt.memory().load8(0x08D75030u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75030u}) != 0u) {
        put(rt, 0x08D75E24u + 0x8u, 0x08CC1450u);
        put(rt, 0x08D75E24u + 0x4u, 0x08D75E30u);
        put(rt, 0x08D75E24u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75030u});
    }
    ctx.gpr[2] = 0x08D75E24u;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08BA4FF0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75038u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75038u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75E30u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75038u});
    }
    if (rt.memory().load8(0x08D75030u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75030u}) != 0u) {
        put(rt, 0x08D75E24u + 0x8u, 0x08CC1450u);
        put(rt, 0x08D75E24u + 0x4u, 0x08D75E30u);
        put(rt, 0x08D75E24u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75030u});
    }
    ctx.gpr[2] = 0x08D75E24u;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08BA57F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75058u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75058u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75E50u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75058u});
    }
    if (rt.memory().load8(0x08D75050u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75050u}) != 0u) {
        put(rt, 0x08D75E44u + 0x8u, 0x08CC16B0u);
        put(rt, 0x08D75E44u + 0x4u, 0x08D75E50u);
        put(rt, 0x08D75E44u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75050u});
    }
    ctx.gpr[2] = 0x08D75E44u;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08BA5954(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D75058u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75058u}) != 0u) {
        if (rt.memory().load8(0x08D750F0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
            put(rt, 0x08D752A8u + 0x8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 0x4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D750F0u});
        }
        put(rt, 0x08D75E50u, 0x08D752A8u);
        call(rt, ctx, 0x08B64494u, {0x08D75058u});
    }
    if (rt.memory().load8(0x08D75050u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75050u}) != 0u) {
        put(rt, 0x08D75E44u + 0x8u, 0x08CC16B0u);
        put(rt, 0x08D75E44u + 0x4u, 0x08D75E50u);
        put(rt, 0x08D75E44u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D75050u});
    }
    ctx.gpr[2] = 0x08D75E44u;
}

// Builds two type-information style static objects once, the first one's base before it.
void func_08C4478C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(0x08D74FA8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FA8u}) != 0u) {
        if (rt.memory().load8(0x08D74FC8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC8u}) != 0u) {
            put(rt, 0x08D7729Cu + 0x8u, 0x08CD7988u);
            put(rt, 0x08D7729Cu + 0x4u, 0x08D772A8u);
            put(rt, 0x08D7729Cu, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D74FC8u});
        }
        put(rt, 0x08D772B8u, 0x08D7729Cu);
        call(rt, ctx, 0x08B64494u, {0x08D74FA8u});
    }
    if (rt.memory().load8(0x08D74FA0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FA0u}) != 0u) {
        put(rt, 0x08D772ACu + 0x8u, 0x08CD7988u);
        put(rt, 0x08D772ACu + 0x4u, 0x08D772B8u);
        put(rt, 0x08D772ACu, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D74FA0u});
    }
    ctx.gpr[2] = 0x08D772ACu;
}

// Builds a five-float shelving record from an angle, a gain, a divisor and a slope (first variant).
void func_08AD735C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float gain = ctx.fpr[12];
    const float angle = ctx.fpr[13];
    const float divisor = ctx.fpr[14];
    float level = ctx.fpr[15];
    GuestFrame frame(ctx, 0x30u);
    call_float(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)}, {angle});
    const float floor_value = std::bit_cast<float>(0x39800000u);
    const float sine = float_at(rt, frame.at(0x0u));
    const float cosine = float_at(rt, frame.at(0x4u));
    if (!(floor_value < level)) level = floor_value;
    const float root = std::sqrt(level);
    const float root_root = std::sqrt(root);
    const float less = root - 1.0f;
    const float more = root + 1.0f;
    const float minus_two = psp_mul(root, -2.0f);
    const float less_cos = psp_mul(less, cosine);
    const float more_cos = psp_mul(more, cosine);
    const float more_minus = more - less_cos;
    float less_minus = less - more_cos;
    const float less_plus = less + more_cos;
    const float more_plus = more + less_cos;
    less_minus = less_minus + less_minus;
    const float middle = psp_mul(minus_two, less_plus);
    const float alpha = psp_mul(root_root, sine) / divisor;
    float scale = alpha + more_minus;
    const float first = more_plus - alpha;
    const float second = alpha + more_plus;
    const float third = more_minus - alpha;
    scale = 1.0f / scale;
    const float third_part = psp_mul(root, first);
    const float second_part = psp_mul(root, second);
    const float scaled_gain = psp_mul(gain, scale);
    put_float(rt, out + 0x10u, psp_mul(third, scale));
    put_float(rt, out + 0x0u, psp_mul(second_part, scaled_gain));
    put_float(rt, out + 0x4u, psp_mul(middle, scaled_gain));
    put_float(rt, out + 0x8u, psp_mul(third_part, scaled_gain));
    put_float(rt, out + 0xCu, psp_mul(less_minus, scale));
}

// Builds a five-float shelving record from an angle, a gain, a divisor and a slope (second variant).
void func_08AD7B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float gain = ctx.fpr[12];
    const float angle = ctx.fpr[13];
    const float divisor = ctx.fpr[14];
    float level = ctx.fpr[15];
    GuestFrame frame(ctx, 0x30u);
    call_float(rt, ctx, 0x08B498ACu, {frame.at(0x0u), frame.at(0x4u)}, {angle});
    const float floor_value = std::bit_cast<float>(0x39800000u);
    const float sine = float_at(rt, frame.at(0x0u));
    const float cosine = float_at(rt, frame.at(0x4u));
    if (!(floor_value < level)) level = floor_value;
    const float root = std::sqrt(level);
    const float root_root = std::sqrt(root);
    const float less = root - 1.0f;
    const float more = root + 1.0f;
    const float twice = root + root;
    const float less_cos = psp_mul(less, cosine);
    const float more_cos = psp_mul(more, cosine);
    const float more_plus = more + less_cos;
    float less_plus = less + more_cos;
    const float less_minus = less - more_cos;
    const float more_minus = more - less_cos;
    less_plus = psp_mul(less_plus, -2.0f);
    const float middle = psp_mul(twice, less_minus);
    const float alpha = psp_mul(root_root, sine) / divisor;
    float scale = alpha + more_plus;
    const float first = more_minus - alpha;
    const float second = alpha + more_minus;
    const float third = more_plus - alpha;
    scale = 1.0f / scale;
    const float third_part = psp_mul(root, first);
    const float second_part = psp_mul(root, second);
    const float scaled_gain = psp_mul(gain, scale);
    put_float(rt, out + 0x10u, psp_mul(third, scale));
    put_float(rt, out + 0x0u, psp_mul(second_part, scaled_gain));
    put_float(rt, out + 0x4u, psp_mul(middle, scaled_gain));
    put_float(rt, out + 0x8u, psp_mul(third_part, scaled_gain));
    put_float(rt, out + 0xCu, psp_mul(less_plus, scale));
}

// The byte size of an image of a given pixel format (a0), bytes per unit (a1, a3) and pixel count (t1).
void func_08AD9B14(Runtime &, AllegrexContext &ctx) {
    const u32 format = ctx.gpr[4];
    const u32 unit = ctx.gpr[5];
    const u32 block = ctx.gpr[7];
    const bool alternate = ctx.gpr[8] != 0u;
    const s32 count = static_cast<s32>(ctx.gpr[9]);
    if (count < 0) {
        ctx.gpr[2] = static_cast<u32>(count);
        return;
    }
    const u32 total = unit * static_cast<u32>(count);
    switch (format) {
    case 3u: ctx.gpr[2] = (static_cast<u32>(count / 28) * unit) << 4; break;
    case 5u: ctx.gpr[2] = (static_cast<u32>(count / 6) * unit) << 2; break;
    case 6u:
        if (alternate) {
            const s32 frames = static_cast<s32>(static_cast<u32>(count) - 0x100u) / 1536;
            const s32 size = static_cast<s32>(static_cast<u32>(frames) * block);
            ctx.gpr[2] = static_cast<u32>(size > 0 ? size : 0);
        } else {
            const s32 frames = static_cast<s32>(static_cast<u32>(count) + 0x5FFu) / 1536;
            ctx.gpr[2] = static_cast<u32>(frames) * block;
        }
        break;
    case 16u:
    case 17u: ctx.gpr[2] = total << 2; break;
    default: ctx.gpr[2] = total << 1; break;
    }
}

// Claims a 64-byte request slot for a transfer and wakes its worker; returns zero or an error code.
void func_08B82CCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 channel = ctx.gpr[4];
    const u32 buffer = ctx.gpr[5];
    const u32 size = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    if (!(channel < 0x8u)) {
        ctx.gpr[2] = 0x80440005u;
        return;
    }
    if (!(buffer < 0x1001u) || !(size < 0x1001u)) {
        ctx.gpr[2] = 0x8044000Au;
        return;
    }
    const u32 entry = 0x08D73CD4u + (channel << 6);
    if (word(rt, entry) == 0u && (word(rt, entry + 0x18u) & 0x400u) == 0u) {
        ctx.gpr[2] = 0x80440006u;
        return;
    }
    const u32 waiting = word(rt, entry + 0x1Cu);
    const u32 request = 0x08D73ED4u + (channel << 6);
    if (waiting != 0u) {
        const u32 flags = word(rt, entry + 0x18u);
        put(rt, request + 0x8u, buffer);
        put(rt, request + 0x1Cu, 1u);
        put(rt, request + 0xCu, size);
        put(rt, entry + 0x18u, flags | 0x00110000u);
        put(rt, request + 0x2Cu, 0u);
        put(rt, request + 0x20u, 0u);
        rt.memory().store16(request + 0x30u, 0u);
        rt.memory().store16(request + 0x32u, 0u);
        put(rt, request + 0x28u, 0u);
    } else {
        const u32 semaphore = word(rt, 0x08D740E8u);
        rt.memory().store16(entry + 0x30u, 0u);
        put(rt, entry + 0x1Cu, 1u);
        put(rt, entry + 0x8u, buffer);
        put(rt, entry + 0xCu, size);
        put(rt, entry + 0x2Cu, 0u);
        put(rt, entry + 0x20u, 0u);
        rt.memory().store16(entry + 0x32u, 0u);
        put(rt, entry + 0x28u, 0u);
        call(rt, ctx, 0x08C7A9A0u, {semaphore, 1u});
    }
    ctx.gpr[2] = 0u;
}

// Collects up to `max` entries of a looped track that lie between a position and a look-ahead distance.
void func_08907BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 out = ctx.gpr[5];
    const s32 max = static_cast<s32>(ctx.gpr[6]);
    const float ahead = static_cast<float>(static_cast<s32>(ctx.gpr[7]));
    const float position = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    const float target = psp_mul(ahead, float_at(rt, self + 0x14u)) + position;
    float limit = call_float(rt, ctx, 0x08907ADCu, {self}, {target});
    const float length = call_float(rt, ctx, 0x08907A60u, {self}, {});
    call_float(rt, ctx, 0x08907B3Cu, {self}, {limit});
    s32 index = static_cast<s32>(ctx.gpr[2]);
    s32 found = 0;
    if (index >= 0) {
        for (;;) {
            const u32 entry = word(rt, self + 0x24u) + static_cast<u32>(index) * 124u;
            const float begin = float_at(rt, entry + 0x4u);
            const float lap_back = limit - length;
            index = static_cast<s32>(static_cast<u32>(index) + 1u);
            if (!(begin <= limit) || !(found < max)) break;
            if (limit < float_at(rt, entry + 0x8u)) {
                put(rt, out, entry);
                found += 1;
                out += 4u;
            }
            const s32 count = static_cast<s32>(word(rt, self + 0x20u));
            if (!(index < count)) {
                const bool done = limit <= lap_back;
                limit = lap_back;
                index = static_cast<s32>(static_cast<u32>(index) - static_cast<u32>(count));
                if (done) break;
            }
        }
    }
    ctx.gpr[2] = static_cast<u32>(found);
}

// The value of a keyed curve at a time: linear between keys, cut to zero where the values are not negative.
void func_08946A28(Runtime &rt, AllegrexContext &ctx) {
    const u32 curve = ctx.gpr[4];
    const float time = ctx.fpr[12];
    const u32 keys = word(rt, curve + 0x8u);
    if (time <= float_at(rt, keys)) {
        ctx.fpr[0] = float_at(rt, word(rt, curve + 0x4u));
        return;
    }
    const s32 count = static_cast<std::int16_t>(rt.memory().load16(curve + 0x0u));
    const u32 values = word(rt, curve + 0x4u);
    float value = float_at(rt, values);
    const s32 last = count - 1;
    if (last <= 0) {
        ctx.fpr[0] = value;
        return;
    }
    if (0.0f <= value) {
        ctx.fpr[0] = 0.0f;
        return;
    }
    s32 i = 0;
    for (;;) {
        const u32 offset = static_cast<u32>(i) * 4u;
        const float next_key = float_at(rt, keys + offset + 0x4u);
        if (!(next_key < time)) {
            const float key = float_at(rt, keys + offset);
            const float part = (time - key) / (next_key - key);
            const float next_value = float_at(rt, values + offset + 0x4u);
            ctx.fpr[0] = psp_mul(part, next_value) + psp_mul(value, 1.0f - part);
            return;
        }
        const float reached = float_at(rt, values + offset + 0x4u);
        i += 1;
        if (i == last) {
            ctx.fpr[0] = reached;
            return;
        }
        value = float_at(rt, values + static_cast<u32>(i) * 4u);
        if (0.0f <= value) {
            ctx.fpr[0] = 0.0f;
            return;
        }
    }
}

// Widens three per-axis maxima and minima by the bounds of a flagged source.
void func_08AF6084(Runtime &rt, AllegrexContext &ctx) {
    u32 bounds = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const auto widen = [&rt](u32 at, u32 from, bool upper) {
        const float candidate = float_at(rt, from);
        const float current = float_at(rt, at);
        const bool below = candidate < current;
        put_float(rt, at, upper ? (below ? current : candidate) : (below ? candidate : current));
    };
    for (u32 axis = 0u; axis != 3u; ++axis) {
        const u32 values = source + axis * 4u;
        if (((rt.memory().load8(source + 0xDu) >> axis) & 1u) != 0u) {
            u32 sides = rt.memory().load8(source + 0xFu);
            if (((sides >> axis) & 1u) != 0u) {
                widen(bounds + 0xCu, values + 0x28u, true);
                sides = rt.memory().load8(source + 0xFu);
            }
            if ((sides & (8u << axis)) != 0u) widen(bounds + 0xCu, values + 0x34u, false);
        }
        u32 flags = rt.memory().load8(source + 0xEu);
        if ((flags & (9u >> axis)) != 0u) {
            if (((flags >> axis) & 1u) != 0u) {
                widen(bounds + 0x0u, values + 0x10u, true);
                flags = rt.memory().load8(source + 0xEu);
            }
            if ((flags & (8u << axis)) != 0u) widen(bounds + 0x0u, values + 0x1Cu, false);
        }
        bounds += 4u;
    }
}

// Updates a model's transform value, name and child links, then passes the event to its parts.
void func_08889BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    const u32 event = ctx.gpr[5];
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 target = word(rt, handle);
        put(rt, target + 0x10Cu, word(rt, event + 0x20u));
        call(rt, ctx, 0x08B1BF1Cu, {word(rt, handle) + 0x100u, word(rt, event + 0x10u)});
        u32 object = word(rt, handle);
        const s32 selected = static_cast<s32>(word(rt, object + 0x108u));
        u32 slot = 0u;
        if (selected >= 0) slot = object + static_cast<u32>(selected) * 80u + 0x10u;
        put(rt, object + 0x4u, slot);
        if (slot != 0u) {
            for (s32 i = 0;; ++i) {
                const u32 begin = word(rt, slot + 0x40u);
                const u32 end = word(rt, slot + 0x44u);
                const u32 element = begin + static_cast<u32>(i) * 0xACu;
                const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0x2FA0BE83u;
                if (!(i < static_cast<s32>(count))) break;
                put(rt, element + 0xA8u, element);
            }
        }
        object = word(rt, handle);
        u32 part = word(rt, object + 0x110u);
        if (part != 0u) {
            call(rt, ctx, 0x088898DCu, {part, event});
            object = word(rt, handle);
        }
        part = word(rt, object + 0x114u);
        ctx.gpr[2] = part;
        if (part != 0u) {
            call(rt, ctx, 0x088881C8u, {part, event});
            object = word(rt, handle);
        }
        last = word(rt, object + 0x118u);
    }
    if (last != 0u) return gt::tail_call(ctx, 0x088F9528u, {last, event});
}

} // namespace shape_batch_43
} // namespace gt::game

#define SHAPE43(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_43::name, gt::ReturnKind::kind)

SHAPE43(0x08889BCCu, func_08889BCC, Void);
SHAPE43(0x08907BA8u, func_08907BA8, Word);
SHAPE43(0x08946A28u, func_08946A28, Float);
SHAPE43(0x08A80468u, func_08A80468, Word);
SHAPE43(0x08AD735Cu, func_08AD735C, Void);
SHAPE43(0x08AD7AA0u, func_08AD7AA0, Void);
SHAPE43(0x08AD7B90u, func_08AD7B90, Void);
SHAPE43(0x08AD9B14u, func_08AD9B14, Word);
SHAPE43(0x08AF6084u, func_08AF6084, Void);
SHAPE43(0x08AF9BBCu, func_08AF9BBC, Word);
SHAPE43(0x08B024DCu, func_08B024DC, Word);
SHAPE43(0x08B193F8u, func_08B193F8, Word);
SHAPE43(0x08B49A68u, func_08B49A68, Float);
SHAPE43(0x08B4CE6Cu, func_08B4CE6C, Word);
SHAPE43(0x08B4F984u, func_08B4F984, Float);
SHAPE43(0x08B82CCCu, func_08B82CCC, Word);
SHAPE43(0x08B8486Cu, func_08B8486C, Float);
SHAPE43(0x08B95EBCu, func_08B95EBC, Word);
SHAPE43(0x08B960B4u, func_08B960B4, Word);
SHAPE43(0x08B961B4u, func_08B961B4, Word);
SHAPE43(0x08B962B4u, func_08B962B4, Word);
SHAPE43(0x08B963B4u, func_08B963B4, Word);
SHAPE43(0x08BA4E7Cu, func_08BA4E7C, Word);
SHAPE43(0x08BA4FF0u, func_08BA4FF0, Word);
SHAPE43(0x08BA57F4u, func_08BA57F4, Word);
SHAPE43(0x08BA5954u, func_08BA5954, Word);
SHAPE43(0x08C4478Cu, func_08C4478C, Word);
