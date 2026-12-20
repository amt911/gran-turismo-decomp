// Big function 0x088C9088 (written by hand from the asm).
//
// a0 = a ground-sampling object whose word +4 is the track query owner (0x088D2C30 asks it whether a surface kind is
// present: 9, else 2/6 for the first kind; 8, else 1/6 for the second), f12 = the lateral position x.
// It samples the track edge at x and at x + 1.2 for both kinds (0x088D32E0 fills a 3-float point per call: sp+0x18,
// sp+0x24 for the first kind, sp+0x30, sp+0x3C for the second), takes the two direction vectors (second - first,
// 0x08B4AA68) at sp+0x48 and sp+0x54, their lengths (0x08B4A720 squared length, then sqrt) and normalizes them
// (0x08B4A5E8 with 1 / length). Then for each of 20 steps i it walks a distance of min(length / 20 * i, length) along each
// direction from the first point (0x08B4A5E8 scale, 0x08B4AA34 add), snaps both points to the ground (0x088C896C) and
// stores the pair (6 floats) at this + 0x8E4 + 24 * i. The last v0 is the loop bound 0x28 (the original's delay-slot
// `li v0, 0x28` before the loop test).
// Frame (0xD0): sp+0..0xC scratch vectors, sp+0x18/0x24/0x30/0x3C the sampled points, sp+0x48/0x54 the directions,
// sp+0x60/0x6C the stepped points.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C9088 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSurfaceQuery = 0x088D2C30u;   // (owner, kind): nonzero when the kind is present
constexpr u32 kSamplePoint = 0x088D32E0u;    // (out vec3, owner, kind; f12 = x): the edge point
constexpr u32 kVectorSub = 0x08B4AA68u;      // (out, a, b)
constexpr u32 kVectorAdd = 0x08B4AA34u;      // (out, a, b)
constexpr u32 kSquaredLength = 0x08B4A720u;  // (vec): f0 = squared length
constexpr u32 kVectorScale = 0x08B4A5E8u;    // (vec; f12 = factor): in place
constexpr u32 kSnapToGround = 0x088C896Cu;   // (this, vec): in place

constexpr float kEdgeStep = std::bit_cast<float>(0x3F99999Au);  // 1.2
constexpr float kSteps = 20.0f;

// A guest `jal` with its argument registers set as the original sets them before the `jal`; what the call does not
// pass keeps the value the context holds. Afterwards v0 / v1 / f0 are the callee's.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    if (floats.size() != 0u) ctx.fpr[12] = *floats.begin();
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void copy_vector(Runtime &rt, u32 to, u32 from) {
    put(rt, to, word(rt, from));
    put(rt, to + 4u, word(rt, from + 4u));
    put(rt, to + 8u, word(rt, from + 8u));
}

void sample_ground(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    GuestFrame frame(ctx, 0xD0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    u32 first_kind = 9u;
    if (call_set(rt, ctx, kSurfaceQuery, {word(rt, self + 4u), 9u}).v0 == 0u)
        first_kind = call_set(rt, ctx, kSurfaceQuery, {word(rt, self + 4u), 2u}).v0 != 0u ? 2u : 6u;
    u32 second_kind = 8u;
    if (call_set(rt, ctx, kSurfaceQuery, {word(rt, self + 4u), 8u}).v0 == 0u)
        second_kind = call_set(rt, ctx, kSurfaceQuery, {word(rt, self + 4u), 1u}).v0 != 0u ? 1u : 6u;

    const float x_far = x + kEdgeStep;
    (void)call_set(rt, ctx, kSamplePoint, {sp(0x18u), word(rt, self + 4u), first_kind}, {x});
    (void)call_set(rt, ctx, kSamplePoint, {sp(0x24u), word(rt, self + 4u), first_kind}, {x_far});
    (void)call_set(rt, ctx, kSamplePoint, {sp(0x30u), word(rt, self + 4u), second_kind}, {x});
    (void)call_set(rt, ctx, kSamplePoint, {sp(0x3Cu), word(rt, self + 4u), second_kind}, {x_far});

    // The directions along the edge: second point minus first, for the near and the far sample.
    copy_vector(rt, sp(0x48u), sp(0x30u));
    (void)call_set(rt, ctx, kVectorSub, {sp(0x48u), sp(0x48u), sp(0x18u)});
    copy_vector(rt, sp(0x54u), sp(0x3Cu));
    (void)call_set(rt, ctx, kVectorSub, {sp(0x54u), sp(0x54u), sp(0x24u)});

    const float near_length = std::sqrt(call_set(rt, ctx, kSquaredLength, {sp(0x48u)}).f0);
    const float far_length = std::sqrt(call_set(rt, ctx, kSquaredLength, {sp(0x54u)}).f0);
    const float near_step = near_length / kSteps;
    const float far_step = far_length / kSteps;
    (void)call_set(rt, ctx, kVectorScale, {sp(0x48u)},
                   {1.0f / std::sqrt(call_set(rt, ctx, kSquaredLength, {sp(0x48u)}).f0)});
    (void)call_set(rt, ctx, kVectorScale, {sp(0x54u)},
                   {1.0f / std::sqrt(call_set(rt, ctx, kSquaredLength, {sp(0x54u)}).f0)});

    for (s32 i = 0; i != 20; ++i) {
        const float index = static_cast<float>(i);
        float near_distance = psp_mul(near_step, index);
        float far_distance = psp_mul(far_step, index);
        if (near_length < near_distance) near_distance = near_length;
        if (far_length < far_distance) far_distance = far_length;

        copy_vector(rt, sp(0xCu), sp(0x48u));
        (void)call_set(rt, ctx, kVectorScale, {sp(0xCu)}, {near_distance});
        copy_vector(rt, sp(0x60u), sp(0x18u));
        (void)call_set(rt, ctx, kVectorAdd, {sp(0x60u), sp(0x60u), sp(0xCu)});

        copy_vector(rt, sp(0u), sp(0x54u));
        (void)call_set(rt, ctx, kVectorScale, {sp(0u)}, {far_distance});
        copy_vector(rt, sp(0x6Cu), sp(0x24u));
        (void)call_set(rt, ctx, kVectorAdd, {sp(0x6Cu), sp(0x6Cu), sp(0u)});

        (void)call_set(rt, ctx, kSnapToGround, {self, sp(0x60u)});
        (void)call_set(rt, ctx, kSnapToGround, {self, sp(0x6Cu)});

        const u32 out = self + 0x8E4u + static_cast<u32>(i) * 24u;
        copy_vector(rt, out, sp(0x60u));
        copy_vector(rt, out + 12u, sp(0x6Cu));
    }
    ctx.gpr[2] = 0x28u;
}

} // namespace

void func_088C9088(Runtime &rt, AllegrexContext &ctx) { sample_ground(rt, ctx); }

} // namespace big_088C9088
} // namespace gt::game

GT_DECOMP(0x088C9088u, gt::game::big_088C9088::func_088C9088, gt::ReturnKind::Void);
