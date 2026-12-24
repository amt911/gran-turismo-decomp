// Big function 0x08AF3870 (draft from the equivalence fuzzer's pool, fixed against the asm; verified by synthetic cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AF3870 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its answer (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The compiler's virtual call: the callee is the word at `offset` of the table at *object; v0 = its answer.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + offset), arguments);
}
float f32(Runtime &rt, u32 address) { return float_at(rt, address); }
// The FPU's square root: a negative argument answers the PSP's default NaN (0x7FC00000), not the host's.
float psp_sqrt(float value) {
    return value < 0.0f ? std::bit_cast<float>(0x7FC00000u) : std::sqrt(value);
}
void set_f32(Runtime &rt, u32 address, float value) { put_float(rt, address, value); }

// A guest call with float arguments and a float answer; v0 / v1 / f0 end as the callee left them.
float float_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// ---- 0x08AF3870 ----

// (a0 = output object, a1 = the node/camera object, a2 = a vertex count, a3 = the vertex array, t0 = a transform matrix):
// fits the counted vertices into four passes. Each pass builds a view matrix (0x08B509EC) from the floating box the previous
// pass shrank, projects every vertex through it (0x08B4ACE0) keeping the two extreme (x/-z, y/-z) vertices, turns those
// extrema into two projection scales (0x08AF3270) and shrinks the box toward the centre at +0x58. The camera's own two
// vtable calls fill the matrices at 0xB0 / 0xF0; the final pass writes the view at +0x60 and copies the matrix at 0xF0 into
// +0x20. v0 is not a return value (Void).
void func_08AF3870(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x240u);
    const u32 self = ctx.gpr[4];                       // s3
    const u32 camera = ctx.gpr[5];                     // s0
    const s32 count = static_cast<s32>(ctx.gpr[6]);    // s4
    const u32 vertices = ctx.gpr[7];                   // [sp+0x1F0]
    const u32 transform = ctx.gpr[8];                  // [sp+0x1F4]
    put(rt, frame.at(0x1F0u), vertices);
    put(rt, frame.at(0x1F4u), transform);

    vcall(rt, ctx, camera, 0xCu, {frame.at(0xB0u), camera});
    call(rt, ctx, 0x08B507B8u, {frame.at(0xB0u)});
    vcall(rt, ctx, camera, 8u, {frame.at(0xF0u), camera});
    const float focal = float_call(rt, ctx, 0x08AF4B0Cu, {frame.at(0xF0u)}, {}); // f21

    put(rt, frame.at(0x58u), 0u);
    set_f32(rt, frame.at(0x64u), f32(rt, frame.at(0xE0u)));
    set_f32(rt, frame.at(0x68u), f32(rt, frame.at(0xE4u)));
    set_f32(rt, frame.at(0x6Cu), f32(rt, frame.at(0xE8u)));
    put(rt, frame.at(0x5Cu), 0u);
    set_f32(rt, frame.at(0x70u), f32(rt, frame.at(0xC0u)));
    set_f32(rt, frame.at(0x74u), f32(rt, frame.at(0xC4u)));
    set_f32(rt, frame.at(0x78u), f32(rt, frame.at(0xC8u)));
    put(rt, frame.at(0x60u), 0u);

    // The centre starts as the sum of the transformed vertices.
    if (count > 0) {
        for (s32 i = 0; i != count; ++i) {
            const u32 vertex = vertices + static_cast<u32>(i) * 12u;
            set_f32(rt, frame.at(0x7Cu), f32(rt, vertex));
            set_f32(rt, frame.at(0x80u), f32(rt, vertex + 4u));
            set_f32(rt, frame.at(0x84u), f32(rt, vertex + 8u));
            call(rt, ctx, 0x08B4ACE0u, {frame.at(0x88u), transform, frame.at(0x7Cu)});
            call(rt, ctx, 0x08B4AA34u, {frame.at(0x58u), frame.at(0x58u), frame.at(0x88u)});
        }
    }
    float_call(rt, ctx, 0x08B4A610u, {frame.at(0x58u)}, {static_cast<float>(count)});

    auto build_view = [&](u32 destination) {
        put_float(rt, frame.at(0x0u), f32(rt, frame.at(0x78u)));
        float_call(rt, ctx, 0x08B509ECu, {destination},
                   {f32(rt, frame.at(0x64u)), f32(rt, frame.at(0x68u)), f32(rt, frame.at(0x6Cu)),
                    f32(rt, frame.at(0x58u)), f32(rt, frame.at(0x5Cu)), f32(rt, frame.at(0x60u)),
                    f32(rt, frame.at(0x70u)), f32(rt, frame.at(0x74u))});
    };

    for (u32 pass = 0; pass != 4u; ++pass) {
        build_view(frame.at(0x130u));
        call(rt, ctx, 0x08B4E9CCu, {frame.at(0x170u), frame.at(0x130u), transform});

        // The two extreme projected vertices start at the float extremes.
        put_float(rt, frame.at(0x1B0u), std::bit_cast<float>(0x7F7FFFFFu));
        put_float(rt, frame.at(0x1B4u), std::bit_cast<float>(0x7F7FFFFFu));
        put_float(rt, frame.at(0x1B8u), std::bit_cast<float>(0xFF7FFFFFu));
        put_float(rt, frame.at(0x1BCu), std::bit_cast<float>(0xFF7FFFFFu));

        if (count > 0) {
            for (s32 i = 0; i != count; ++i) {
                const u32 vertex = vertices + static_cast<u32>(i) * 12u;
                set_f32(rt, frame.at(0x94u), f32(rt, vertex));
                set_f32(rt, frame.at(0x98u), f32(rt, vertex + 4u));
                set_f32(rt, frame.at(0x9Cu), f32(rt, vertex + 8u));
                call(rt, ctx, 0x08B4ACE0u, {frame.at(0xA0u), frame.at(0x170u), frame.at(0x94u)});
                for (u32 component = 0u; component != 2u; ++component) {
                    const u32 extreme = frame.at(0x1B0u) + 4u * component;
                    const u32 extremes = frame.at(0x130u) + 0xA0u + 0xCu * component;
                    const float depth = f32(rt, frame.at(0xA8u));
                    const float value = f32(rt, frame.at(0xA0u) + 4u * component) / (-depth);
                    if (value < f32(rt, extreme)) {
                        set_f32(rt, extreme, value);
                        set_f32(rt, extremes - 0x10u, f32(rt, frame.at(0xA0u)));
                        set_f32(rt, extremes - 0xCu, f32(rt, frame.at(0xA4u)));
                        set_f32(rt, extremes - 8u, depth);
                    }
                    if (f32(rt, extreme + 8u) < value) {
                        set_f32(rt, extreme + 8u, value);
                        set_f32(rt, extremes + 8u, f32(rt, frame.at(0xA0u)));
                        set_f32(rt, extremes + 0xCu, f32(rt, frame.at(0xA4u)));
                        set_f32(rt, extremes + 0x10u, depth);
                    }
                }
            }
        }

        // The two projection scales, one per axis, from the extreme points' depth range.
        for (u32 component = 0u; component != 2u; ++component) {
            const u32 extreme = frame.at(0x1B0u) + 4u * component;
            const u32 output = self + 4u * component;
            const u32 scale_slot = frame.at(0x7Cu) + 4u * component;
            const u32 value_slot = frame.at(0x88u) + 4u * component;
            const float far = f32(rt, extreme + 8u);
            const float near = f32(rt, extreme);
            const float plus = f32(rt, output + 4u);
            const float minus = f32(rt, output + 0xCu);
            const float one = 1.0f;
            float product = near * far;
            const float scaled_plus = plus * near;
            const float scaled_minus = minus * near;
            float difference = plus - minus;
            const float determinant = product - one;
            const float cross_plus = far * scaled_plus;
            product = plus * far;
            const float cross_minus = minus * far;
            const float far_scaled = far * scaled_minus;
            difference = difference - cross_plus;
            product = product - scaled_minus;
            const float cross = cross_minus - scaled_plus;
            const float negated = scaled_plus - cross_minus;
            const float sum = difference + far_scaled;
            const float adjusted = (product * -4.0f) * cross;
            const float depth = near + far;
            const float squared = sum * sum + adjusted;
            const float root = psp_sqrt(squared);
            float chosen;
            if (negated == 0.0f) {
                chosen = depth / determinant;
            } else {
                const float half = 0.5f / negated;
                const float candidate = half * (sum + root);
                const float alternate = half * (sum - root);
                const float check_first = near * candidate;
                const float check_second = far * candidate;
                chosen = (one <= check_first || one <= check_second) ? alternate : candidate;
            }
            set_f32(rt, value_slot, chosen);
            const float value = f32(rt, value_slot);
            const float spread = minus - plus;
            const float first = near * value;
            const float second = far * value;
            const float upper = far + value;
            const float lower = near + value;
            const float upper_ratio = upper / (one - second);
            const float lower_ratio = lower / (one - first);
            set_f32(rt, scale_slot, (upper_ratio - lower_ratio) / spread);
        }

        // One projection matrix element per axis from the two scales and the object's own two floats.
        {
            const float x_scale = f32(rt, frame.at(0x7Cu));
            const float y_scale = f32(rt, frame.at(0x80u));
            const float combined = focal * y_scale;
            if (combined < x_scale) {
                const float first = x_scale / focal;
                const float one_over_x = 1.0f / x_scale;
                const float one_over_first = 1.0f / first;
                put_float(rt, frame.at(0xF0u), one_over_x);
                const float answer = float_call(rt, ctx, 0x08AF3270u, {},
                                                {first, f32(rt, self + 8u), f32(rt, self + 0x10u),
                                                 f32(rt, frame.at(0x1B4u)), f32(rt, frame.at(0x1BCu))});
                put_float(rt, frame.at(0x104u), one_over_first);
                set_f32(rt, frame.at(0x8Cu), answer);
            } else {
                const float one_over_y = 1.0f / y_scale;
                const float one_over_combined = 1.0f / combined;
                const float answer = float_call(rt, ctx, 0x08AF3270u, {},
                                                {combined, f32(rt, self + 4u), f32(rt, self + 0xCu),
                                                 f32(rt, frame.at(0x1B0u)), f32(rt, frame.at(0x1B8u))});
                put_float(rt, frame.at(0x104u), one_over_y);
                put_float(rt, frame.at(0xF0u), one_over_combined);
                set_f32(rt, frame.at(0x88u), answer);
            }
        }

        // The centre moves by the two scaled view rows; the eye is re-anchored to it.
        put_float(rt, frame.at(0x4Cu), f32(rt, frame.at(0x58u)));
        put_float(rt, frame.at(0x54u), f32(rt, frame.at(0x60u)));
        put_float(rt, frame.at(0x50u), f32(rt, frame.at(0x5Cu)));
        call(rt, ctx, 0x08B4AA68u, {frame.at(0x4Cu), frame.at(0x4Cu), frame.at(0x64u)});
        const float length = float_call(rt, ctx, 0x08B4A720u, {frame.at(0x4Cu)}, {});
        const float magnitude = psp_sqrt(length);

        put_float(rt, frame.at(0x28u), f32(rt, frame.at(0x130u)));
        put_float(rt, frame.at(0x2Cu), f32(rt, frame.at(0x140u)));
        put_float(rt, frame.at(0x30u), f32(rt, frame.at(0x150u)));
        float_call(rt, ctx, 0x08B4A5E8u, {frame.at(0x28u)}, {magnitude});
        put_float(rt, frame.at(0x34u), f32(rt, frame.at(0x28u)));
        put_float(rt, frame.at(0x38u), f32(rt, frame.at(0x2Cu)));
        put_float(rt, frame.at(0x3Cu), f32(rt, frame.at(0x30u)));
        float_call(rt, ctx, 0x08B4A5E8u, {frame.at(0x34u)}, {f32(rt, frame.at(0x88u))});

        put_float(rt, frame.at(0x10u), f32(rt, frame.at(0x134u)));
        put_float(rt, frame.at(0x14u), f32(rt, frame.at(0x144u)));
        put_float(rt, frame.at(0x18u), f32(rt, frame.at(0x154u)));
        float_call(rt, ctx, 0x08B4A5E8u, {frame.at(0x10u)}, {magnitude});
        put_float(rt, frame.at(0x1Cu), f32(rt, frame.at(0x10u)));
        put_float(rt, frame.at(0x20u), f32(rt, frame.at(0x14u)));
        put_float(rt, frame.at(0x24u), f32(rt, frame.at(0x18u)));
        float_call(rt, ctx, 0x08B4A5E8u, {frame.at(0x1Cu)}, {f32(rt, frame.at(0x8Cu))});

        put_float(rt, frame.at(0x40u), f32(rt, frame.at(0x34u)));
        put_float(rt, frame.at(0x44u), f32(rt, frame.at(0x38u)));
        put_float(rt, frame.at(0x48u), f32(rt, frame.at(0x3Cu)));
        call(rt, ctx, 0x08B4AA34u, {frame.at(0x40u), frame.at(0x40u), frame.at(0x1Cu)});
        call(rt, ctx, 0x08B4AA68u, {frame.at(0x58u), frame.at(0x58u), frame.at(0x40u)});
    }

    // The final view at +0x60 and the projection-side matrix at +0x20.
    build_view(self + 0x60u);
    call(rt, ctx, 0x08B4E734u, {self + 0x20u, frame.at(0xF0u)});
}

} // namespace
} // namespace big_08AF3870
} // namespace gt::game

#define BIG08AF3870(address, name, kind) GT_DECOMP(address, gt::game::big_08AF3870::name, gt::ReturnKind::kind)
BIG08AF3870(0x08AF3870u, func_08AF3870, Void);
