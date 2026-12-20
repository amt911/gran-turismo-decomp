// 0x08AF3300 (a0 = self, a1 = a camera-like object with virtual slots 0xC / 0x8 that fill 0x40-byte matrices, a2 = point count,
// a3 = array of 3-float points, t0 = a matrix operand): fits a view of the points. Written by hand from `tools/disasm` as
// structured C. It copies the object's matrix to self + 0x20, then four times: derives an eye/target pair from the previous
// pass (0x08B4AA68 / 0x08B4AA34 vector difference / sum, 0x08B4A5E8 scale), builds a look-at matrix with 0x08B509EC, multiplies it
// (0x08B4E9CC), projects every point with 0x08B4ACE0 and keeps, per axis, the smallest and largest x/y ratio (and the
// projected point that gave it) in the frame's extent block at sp + 0x1B0; the extents and self's rectangle (+4..+0x10)
// select the axis (a1 = max-x ratio <= max-y ratio) the next pass solves along. After the fourth pass it writes the final matrix
// into self + 0x60. The frame floats sit at the original's offsets because the callees read and write them; the stack float
// argument of 0x08B509EC (its ninth) is stored at sp + 0.
// Not reached by the corpus: see the commit message.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AF3300 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-; v0, v1 and f0 land in the context as after the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v0, 0(object); lw v1, slot(v0); jalr v1`: v0 = the vtable, v1 = the slot's function before the call.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[2] = table;
    ctx.gpr[3] = word(rt, table + slot);
    call_indirect(rt, ctx, ctx.gpr[3], arguments);
}


// The operand order of a float operation decides which NaN `add.s` / `sub.s` / `div.s` hands on when both operands are
// NaN, and the multiply is the PSP's (psp_mul: inf * 0 is 0x7FC00000); each stays a call so the original's `fs op ft` order holds.
[[gnu::noinline]] float add(float first, float second) { return first + second; }
[[gnu::noinline]] float sub(float first, float second) { return first - second; }
[[gnu::noinline]] float div(float first, float second) { return first / second; }
// neg.s flips the sign bit even of a NaN; out of line so `a + -b` is not folded into `a - b`.
[[gnu::noinline]] float neg(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u); }

constexpr u32 kSub = 0x08B4AA68u;   // (out, a, b): out = a - b, three floats
constexpr u32 kAdd = 0x08B4AA34u;   // (out, a, b): out = a + b, three floats
constexpr u32 kScale = 0x08B4A5E8u; // (vector, $f12): vector *= f12
constexpr u32 kLookAt = 0x08B509ECu;
constexpr u32 kProject = 0x08B4ACE0u; // (out, matrix, point)

void copy_word(Runtime &rt, u32 to, u32 from) { put(rt, to, word(rt, from)); }

// 0x08B509EC with the eight float registers the original loads and its ninth argument at sp + 0.
u32 look_at(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 out, u32 first, u32 second) {
    put_float(rt, frame.at(0x00u), float_at(rt, frame.at(0x70u)));
    const GuestResult result =
        call_f(rt, ctx, kLookAt, {out},
               {float_at(rt, frame.at(0x5Cu)), float_at(rt, frame.at(0x60u)), float_at(rt, frame.at(0x64u)),
                float_at(rt, first), float_at(rt, first + 4u), float_at(rt, first + 8u), float_at(rt, frame.at(0x68u)),
                float_at(rt, frame.at(0x6Cu))});
    (void)second;
    return result.v0;
}

} // namespace

void func_08AF3300(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x240u);
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 points = ctx.gpr[7];
    const u32 operand = ctx.gpr[8];
    const u32 matrix = frame.at(0xF0u);
    const u32 camera = frame.at(0xB0u);
    const u32 extents = frame.at(0x1B0u);
    const u32 projected = frame.at(0x170u);
    const u32 combined = frame.at(0x130u);

    call_slot(rt, ctx, object, 0xCu, {matrix, object});
    call(rt, ctx, 0x08B507B8u, {matrix});
    call_slot(rt, ctx, object, 0x8u, {camera, object});
    call(rt, ctx, 0x08B4E734u, {self + 0x20u, camera});

    const float inverse_height = div(1.0f, float_at(rt, self + 0x34u));
    const float inverse_width = div(1.0f, float_at(rt, self + 0x20u));
    copy_word(rt, frame.at(0x5Cu), frame.at(0x120u));
    copy_word(rt, frame.at(0x60u), frame.at(0x124u));
    copy_word(rt, frame.at(0x64u), frame.at(0x128u));
    copy_word(rt, frame.at(0x68u), frame.at(0x100u));
    copy_word(rt, frame.at(0x6Cu), frame.at(0x104u));
    copy_word(rt, frame.at(0x70u), frame.at(0x108u));
    copy_word(rt, frame.at(0x74u), frame.at(0x110u));
    copy_word(rt, frame.at(0x78u), frame.at(0x114u));
    copy_word(rt, frame.at(0x7Cu), frame.at(0x118u));
    put_float(rt, frame.at(0x14u), inverse_height);
    put_float(rt, frame.at(0x10u), inverse_width);

    for (u32 pass = 0u; pass < 4u; ++pass) {
        // The first look-at: eye = the 0x5C vector, target = it minus the 0x74 vector (stored at 0x80).
        copy_word(rt, frame.at(0x80u), frame.at(0x5Cu));
        copy_word(rt, frame.at(0x84u), frame.at(0x60u));
        copy_word(rt, frame.at(0x88u), frame.at(0x64u));
        call(rt, ctx, kSub, {frame.at(0x80u), frame.at(0x80u), frame.at(0x74u)});
        ctx.gpr[2] = 0xFFFFFFFFu;  // the two `bnez v0, .` spin loops at 0x08AF3430 / 0x08AF3440 leave v0 = -1
        look_at(rt, ctx, frame, combined, frame.at(0x80u), 0u);
        call(rt, ctx, 0x08B4E9CCu, {projected, combined, operand});

        put(rt, frame.at(0x1B4u), 0x7F7FFFFFu);
        put(rt, frame.at(0x1BCu), 0xFF7FFFFFu);
        put(rt, frame.at(0x1B0u), 0x7F7FFFFFu);
        put(rt, frame.at(0x1B8u), 0xFF7FFFFFu);
        if (count > 0) {
            u32 point = points;
            for (s32 index = 0; index < count; ++index, point += 0xCu) {
                const float x = float_at(rt, point);
                const float y = float_at(rt, point + 4u);
                const float z = float_at(rt, point + 8u);
                put_float(rt, frame.at(0x8Cu), x);
                put_float(rt, frame.at(0x90u), y);
                put_float(rt, frame.at(0x94u), z);
                call(rt, ctx, kProject, {frame.at(0x98u), projected, frame.at(0x8Cu)});
                u32 minimum = extents;
                u32 record = frame.at(0x1D0u);
                u32 component = frame.at(0x98u);
                for (u32 axis = 0u; axis < 2u; ++axis, minimum += 4u, record += 0xCu, component += 4u) {
                    float depth = float_at(rt, frame.at(0xA0u));
                    const float numerator = float_at(rt, component);
                    const float lowest = float_at(rt, minimum);
                    depth = neg(depth);
                    const float ratio = div(numerator, depth);
                    if (ratio < lowest) {
                        put_float(rt, minimum, ratio);
                        put_float(rt, record - 0x10u, float_at(rt, frame.at(0x98u)));
                        put_float(rt, record - 0xCu, float_at(rt, frame.at(0x9Cu)));
                        put_float(rt, record - 0x8u, float_at(rt, frame.at(0xA0u)));
                    }
                    if (float_at(rt, minimum + 8u) < ratio) {
                        put_float(rt, minimum + 8u, ratio);
                        put_float(rt, record + 0x8u, float_at(rt, frame.at(0x98u)));
                        put_float(rt, record + 0xCu, float_at(rt, frame.at(0x9Cu)));
                        put_float(rt, record + 0x10u, float_at(rt, frame.at(0xA0u)));
                    }
                }
            }
        }

        // The axis whose extent ratio is larger.
        float width = float_at(rt, self + 0x10u);
        const float left = float_at(rt, self + 8u);
        float height = float_at(rt, self + 0xCu);
        const float top = float_at(rt, self + 4u);
        width = sub(width, left);
        float x_extent = float_at(rt, frame.at(0x1B8u));
        x_extent = sub(x_extent, float_at(rt, frame.at(0x1B0u)));
        height = sub(height, top);
        float y_extent = float_at(rt, frame.at(0x1BCu));
        height = psp_mul(height, inverse_width);
        width = psp_mul(inverse_height, width);
        y_extent = sub(y_extent, float_at(rt, frame.at(0x1B4u)));
        x_extent = div(x_extent, height);
        y_extent = div(y_extent, width);
        const u32 i = (x_extent <= y_extent) ? 1u : 0u;
        const u32 j = i ^ 1u;

        // First solve (axis i).
        const float scale_i = float_at(rt, frame.at(0x10u + 4u * i));
        float high = float_at(rt, self + 0xCu + 4u * i);
        float low = float_at(rt, self + 4u + 4u * i);
        high = psp_mul(scale_i, high);
        low = psp_mul(low, scale_i);
        const u32 near_i = frame.at(0x1C0u) + 12u * i;
        const u32 far_i = frame.at(0x1D8u) + 12u * i;
        float q0 = float_at(rt, near_i + 8u);
        float q1 = float_at(rt, far_i + 8u);
        float t2 = psp_mul(low, high);
        q0 = neg(q0);
        q1 = neg(q1);
        const float anchor_near = float_at(rt, frame.at(0x1C0u) + 16u * i);
        float t4 = psp_mul(q0, t2);
        t2 = psp_mul(q1, t2);
        const float t6 = psp_mul(high, anchor_near);
        q1 = psp_mul(high, q1);
        q0 = psp_mul(low, q0);
        t4 = sub(t4, t2);
        float anchor_far = float_at(rt, frame.at(0x1D8u) + 16u * i);
        high = sub(high, low);
        q0 = sub(q0, q1);
        low = psp_mul(low, anchor_far);
        t4 = sub(t4, t6);
        q0 = sub(q0, anchor_near);
        t4 = add(t4, low);
        anchor_far = add(anchor_far, q0);
        t4 = div(t4, high);
        anchor_far = div(anchor_far, high);

        // Second solve (axis j), using the first's result as the base value (f12).
        const float scale_j = float_at(rt, frame.at(0x10u + 4u * j));
        float high_j = float_at(rt, self + 0xCu + 4u * j);
        float low_j = float_at(rt, self + 4u + 4u * j);
        const u32 near_j = frame.at(0x1C0u) + 12u * j;
        const u32 far_j = frame.at(0x1D8u) + 12u * j;
        ctx.gpr[2] = far_j;  // v0 keeps this address (0x08AF36B4) up to the final 0x08B509EC call, which returns it
        high_j = psp_mul(scale_j, high_j);
        low_j = psp_mul(low_j, scale_j);
        put_float(rt, frame.at(0x10u + 4u * i + 8u), t4);
        const float base = anchor_far;
        float r1 = float_at(rt, near_j + 8u);
        const float r5 = float_at(rt, far_j + 8u);
        float r6 = float_at(rt, frame.at(0x1C0u) + 16u * j);
        r1 = sub(anchor_far, r1);
        const float r2 = sub(anchor_far, r5);
        float r4 = float_at(rt, frame.at(0x1D8u) + 16u * j);
        low_j = psp_mul(low_j, r1);
        high_j = psp_mul(high_j, r1);
        r6 = psp_mul(r6, r2);
        r4 = psp_mul(r1, r4);
        low_j = psp_mul(r2, low_j);
        high_j = psp_mul(r2, high_j);
        r1 = add(r1, r2);
        low_j = add(low_j, high_j);
        low_j = sub(low_j, r6);
        low_j = sub(low_j, r4);
        low_j = div(low_j, r1);
        const float eye_x = float_at(rt, frame.at(0x74u));
        put_float(rt, frame.at(0x10u + 4u * j + 8u), low_j);
        const float eye_y = float_at(rt, frame.at(0x78u));
        put_float(rt, frame.at(0x38u), eye_x);
        const float eye_z = float_at(rt, frame.at(0x7Cu));
        put_float(rt, frame.at(0x3Cu), eye_y);
        put_float(rt, frame.at(0x40u), eye_z);
        call_f(rt, ctx, kScale, {frame.at(0x38u)}, {base});

        const float c0 = float_at(rt, frame.at(0x140u));
        const float scale_a = float_at(rt, frame.at(0x18u));
        const float c1 = float_at(rt, frame.at(0x130u));
        put_float(rt, frame.at(0x30u), c0);
        const float c2 = float_at(rt, frame.at(0x150u));
        put_float(rt, frame.at(0x2Cu), c1);
        put_float(rt, frame.at(0x34u), c2);
        call_f(rt, ctx, kScale, {frame.at(0x2Cu)}, {scale_a});

        const float d0 = float_at(rt, frame.at(0x38u));
        const float d1 = float_at(rt, frame.at(0x3Cu));
        put_float(rt, frame.at(0x44u), d0);
        const float d2 = float_at(rt, frame.at(0x40u));
        put_float(rt, frame.at(0x48u), d1);
        put_float(rt, frame.at(0x4Cu), d2);
        call(rt, ctx, kSub, {frame.at(0x44u), frame.at(0x44u), frame.at(0x2Cu)});

        const float e0 = float_at(rt, frame.at(0x144u));
        const float e1 = float_at(rt, frame.at(0x134u));
        const float scale_b = float_at(rt, frame.at(0x1Cu));
        put_float(rt, frame.at(0x24u), e0);
        const float e2 = float_at(rt, frame.at(0x154u));
        put_float(rt, frame.at(0x20u), e1);
        put_float(rt, frame.at(0x28u), e2);
        call_f(rt, ctx, kScale, {frame.at(0x20u)}, {scale_b});

        const float g0 = float_at(rt, frame.at(0x44u));
        const float g1 = float_at(rt, frame.at(0x48u));
        put_float(rt, frame.at(0x50u), g0);
        const float g2 = float_at(rt, frame.at(0x4Cu));
        put_float(rt, frame.at(0x54u), g1);
        put_float(rt, frame.at(0x58u), g2);
        call(rt, ctx, kSub, {frame.at(0x50u), frame.at(0x50u), frame.at(0x20u)});
        call(rt, ctx, kAdd, {frame.at(0x5Cu), frame.at(0x5Cu), frame.at(0x50u)});
    }

    copy_word(rt, frame.at(0x98u), frame.at(0x5Cu));
    copy_word(rt, frame.at(0x9Cu), frame.at(0x60u));
    copy_word(rt, frame.at(0xA0u), frame.at(0x64u));
    call(rt, ctx, kSub, {frame.at(0x98u), frame.at(0x98u), frame.at(0x74u)});
    ctx.gpr[2] = look_at(rt, ctx, frame, self + 0x60u, frame.at(0x98u), 0u);
}

} // namespace big_08AF3300
} // namespace gt::game

GT_DECOMP(0x08AF3300u, gt::game::big_08AF3300::func_08AF3300, gt::ReturnKind::Word);
