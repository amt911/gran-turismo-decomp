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

} // namespace shape_batch_43
} // namespace gt::game

#define SHAPE43(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_43::name, gt::ReturnKind::kind)

SHAPE43(0x08907BA8u, func_08907BA8, Word);
SHAPE43(0x08AD735Cu, func_08AD735C, Void);
SHAPE43(0x08AD7AA0u, func_08AD7AA0, Void);
SHAPE43(0x08AD7B90u, func_08AD7B90, Void);
