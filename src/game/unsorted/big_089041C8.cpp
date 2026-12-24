// Big function 0x089041C8 (a0 = the mesh object, a1 = passed through, a2 = the node (six floats: lower corner, then
// upper corner), a3 = the segment's first point, t0 = its second point, t1 = the byte-table index, t2 = the level,
// t3 = the cell lane): the recursive binary subdivision of a segment against an axis-aligned node. One byte of the
// table at object+0x80 gives the split axis (top two bits) and the split position (low six bits, in 1/64 steps);
// the segment is cut at that plane, the node is copied with one lane pinned to the plane height, and each half
// recurses with the level lowered. A negative level hands the job to 0x08903B30 (the segment against the cell's
// triangles). Returns 1 as soon as a child reports a hit, else 0.
// Drafted by the equivalence fuzzer's batch; fixed against the asm: the negative-level call passes the segment's
// first point in a2 (the original moves a3 into a2 before the jal), not the node.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089041C8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSelf = 0x089041C8u;
constexpr u32 kCellTest = 0x08903B30u;   // (object, argument, p0, p1, lane, index, level, lane): the segment against a cell
constexpr u32 kTableOffset = 0x80u;      // the object's split-byte table

// A direct call: v0, v1 and f0 are the callee's afterwards.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_089041C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 node = ctx.gpr[6];
    const u32 first = ctx.gpr[7];
    const u32 second = ctx.gpr[8];
    const u32 index = ctx.gpr[9];
    const s32 level = static_cast<s32>(ctx.gpr[10]);
    const u32 lane = ctx.gpr[11];
    GuestFrame frame(ctx, 0x70u);
    const u32 split = frame.at(0u);   // the cut point (three floats)
    const u32 copy = frame.at(0xCu);  // the node copy (six floats)

    const auto answer = [&](u32 value) {
        ctx.gpr[2] = value;
    };
    const auto recurse = [&](u32 p0, u32 p1, u32 child_index, u32 child_lane) {
        return call(rt, ctx, kSelf, {self, argument, copy, p0, p1, child_index, static_cast<u32>(level - 1), child_lane}) != 0u;
    };

    if (level < 0) {
        call(rt, ctx, kCellTest, {self, argument, first, second, lane, index, static_cast<u32>(level), lane});
        return;
    }

    const u32 packed = rt.memory().load8(word(rt, self + kTableOffset) + index);
    const u32 axis = packed >> 6;
    const float fraction = (static_cast<float>(packed & 0x3Fu) + 0.5f) * 0.015625f;
    const float height = psp_mul(float_at(rt, node + 4u * axis), 1.0f - fraction) +
                         psp_mul(fraction, float_at(rt, node + 0xCu + 4u * axis));
    const float to_first = float_at(rt, first + 4u * axis) - height;
    const float to_second = float_at(rt, second + 4u * axis) - height;
    const u32 child_lane = lane * 2u;
    const u32 far_index = index + (1u << (static_cast<u32>(level) & 31u));
    const u32 near_index = index + 1u;

    if (psp_mul(to_first, to_second) < 0.0f) {
        // The segment crosses the plane: the cut point is the weighted mix of its two ends.
        const float span = float_at(rt, second + 4u * axis) - float_at(rt, first + 4u * axis);
        const float along = psp_mul(height - float_at(rt, first + 4u * axis), 1.0f / span);
        const float rest = psp_mul(to_second, 1.0f / span);
        const float first_x = float_at(rt, first);
        const float first_y = float_at(rt, first + 4u);
        const float first_z = float_at(rt, first + 8u);
        const float second_x = float_at(rt, second);
        const float second_y = float_at(rt, second + 4u);
        const float second_z = float_at(rt, second + 8u);
        for (u32 i = 0u; i < 6u; ++i) put_float(rt, copy + 4u * i, float_at(rt, node + 4u * i));
        put_float(rt, split + 8u, psp_mul(rest, first_z) + psp_mul(along, second_z));
        put_float(rt, split, psp_mul(rest, first_x) + psp_mul(along, second_x));
        put_float(rt, split + 4u, psp_mul(rest, first_y) + psp_mul(along, second_y));
        put_float(rt, split + 4u * axis, height);  // `swc1 f20, 0(s6)`, s6 = sp + 4 * axis: the cut point's own lane
        if (to_first < 0.0f) {
            put_float(rt, copy + 0xCu + 4u * axis, height);
            if (recurse(first, split, near_index, child_lane)) return answer(1u);
            put_float(rt, copy + 0xCu + 4u * axis, float_at(rt, node + 0xCu + 4u * axis));
            put_float(rt, copy + 4u * axis, height);
            if (recurse(split, second, far_index, child_lane + 1u)) return answer(1u);
            return answer(0u);
        }
        put_float(rt, copy + 4u * axis, height);
        if (recurse(first, split, far_index, child_lane + 1u)) return answer(1u);
        put_float(rt, copy + 0xCu + 4u * axis, height);
        put_float(rt, copy + 4u * axis, float_at(rt, node + 4u * axis));
        if (recurse(split, second, near_index, child_lane)) return answer(1u);
        return answer(0u);
    }

    // No crossing: one child over a copy of the node with one lane pinned to the height.
    for (u32 i = 0u; i < 6u; ++i) put_float(rt, copy + 4u * i, float_at(rt, node + 4u * i));
    if (to_first < 0.0f) {
        put_float(rt, copy + 0xCu + 4u * axis, height);
        if (recurse(first, second, near_index, child_lane)) return answer(1u);
    } else {
        put_float(rt, copy + 4u * axis, height);
        if (recurse(first, second, far_index, child_lane + 1u)) return answer(1u);
    }
    return answer(0u);
}

} // namespace
} // namespace big_089041C8
} // namespace gt::game
GT_DECOMP(0x089041C8u, gt::game::big_089041C8::func_089041C8, gt::ReturnKind::Word);

