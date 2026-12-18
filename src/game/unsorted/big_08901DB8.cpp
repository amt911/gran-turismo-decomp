// 0x08901DB8 (a0 = self, a1 = argument handed on, a2 = node, a3 = out_a, t0 = out_b, t1 = table index, t2 = level, t3 = lane):
// one step of a binary subdivision of a segment (out_a .. out_b, three floats each) against a box node (six floats: low corner
// +0, high corner +0xC). The byte at [[self + 0x98] + index] names the cut: its top two bits the axis k, its low six bits the
// position as a fraction (byte & 0x3F + 0.5) / 64 between the node's low and high lane k. A negative level hands the segment to
// 0x0890171C (the leaf test). Otherwise the cut height is compared with both end points: when they lie on opposite sides the
// segment is split at the crossing (the split point is written at sp+0) and both halves recurse, each against a copy of the
// node with the cut pinned; otherwise the one side the segment is on recurses. A non-zero answer from any recursion is
// returned as 1, else 0. The frame (0x70) holds the split point (sp+0) and the node copy (sp+0xC) the callees are handed.
// Repaired from the 2026-12-16 draft against the asm: the argument registers re-read after each call, the copy's lanes and
// the lane numbers (lane * 2 for the low child, lane * 2 + 1 for the high one).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_08901DB8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSelf = 0x08901DB8u;
constexpr u32 kLeafTest = 0x0890171Cu;
constexpr u32 kTableOffset = 0x98u;

void func_08901DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 node = ctx.gpr[6];
    const u32 out_a = ctx.gpr[7];
    const u32 out_b = ctx.gpr[8];
    const u32 index = ctx.gpr[9];
    const s32 level = static_cast<s32>(ctx.gpr[10]);
    const u32 lane = ctx.gpr[11];
    GuestFrame frame(ctx, 0x70u);
    const auto answer = [&](s32 value) {
        ctx.gpr[2] = static_cast<u32>(value);
    };
    const auto recurse = [&](u32 child_node, u32 a3, u32 t0, u32 table_index, s32 child_level, u32 child_lane) {
        return static_cast<s32>(call_guest(rt, ctx, kSelf,
                                           {self, argument, child_node, a3, t0, table_index, static_cast<u32>(child_level), child_lane}, {})
                                    .v0);
    };
    if (level < 0) {
        ctx.gpr[2] = call_guest(rt, ctx, kLeafTest, {self, argument, out_a, out_b, lane, index, static_cast<u32>(level), lane}, {}).v0;
        return;
    }
    const u32 byte = rt.memory().load8(word(rt, self + kTableOffset) + index);
    const unsigned k = byte >> 6;
    const float weight = (static_cast<float>(byte & 0x3Fu) + 0.5f) * 0.015625f;
    const float height = psp_mul(float_at(rt, node + 4u * k), 1.0f - weight) + psp_mul(weight, float_at(rt, node + 0xCu + 4u * k));
    const float to_a = float_at(rt, out_a + 4u * k) - height;
    const float to_b = float_at(rt, out_b + 4u * k) - height;
    const u32 child_lane = lane * 2u;
    const u32 copy = frame.at(0xCu);
    const u32 split = frame.at(0u);
    const u32 child_index = index + (1u << (static_cast<u32>(level) & 31u));
    if (psp_mul(to_a, to_b) < 0.0f) {
        // The segment crosses the cut: the crossing point goes to the split slot, the node copy gets the cut pinned per half.
        const float span = float_at(rt, out_b + 4u * k) - float_at(rt, out_a + 4u * k);
        const float inverse = 1.0f / span;
        const float along = psp_mul(inverse, height - float_at(rt, out_a + 4u * k));
        const float rest = psp_mul(to_b, inverse);
        const float point_a0 = float_at(rt, out_a);
        const float point_a1 = float_at(rt, out_a + 4u);
        const float point_a2 = float_at(rt, out_a + 8u);
        const float point_b0 = float_at(rt, out_b);
        const float point_b1 = float_at(rt, out_b + 4u);
        const float point_b2 = float_at(rt, out_b + 8u);
        for (u32 i = 0; i < 6u; ++i) put_float(rt, copy + 4u * i, float_at(rt, node + 4u * i));
        put_float(rt, split + 8u, psp_mul(rest, point_a2) + psp_mul(along, point_b2));
        put_float(rt, split, psp_mul(rest, point_a0) + psp_mul(along, point_b0));
        put_float(rt, split + 4u, psp_mul(rest, point_a1) + psp_mul(along, point_b1));
        put_float(rt, split + 4u * k, height);
        if (to_a < 0.0f) {
            put_float(rt, copy + 0xCu + 4u * k, height);
            if (recurse(copy, out_a, split, index + 1u, level - 1, child_lane) != 0) { answer(1); return; }
            put_float(rt, copy + 0xCu + 4u * k, float_at(rt, node + 0xCu + 4u * k));
            put_float(rt, copy + 4u * k, height);
            if (recurse(copy, split, out_b, child_index, level - 1, child_lane + 1u) != 0) { answer(1); return; }
            answer(0);
            return;
        }
        put_float(rt, copy + 4u * k, height);
        if (recurse(copy, out_a, split, child_index, level - 1, child_lane + 1u) != 0) { answer(1); return; }
        put_float(rt, copy + 0xCu + 4u * k, height);
        put_float(rt, copy + 4u * k, float_at(rt, node + 4u * k));
        if (recurse(copy, split, out_b, index + 1u, level - 1, child_lane) != 0) { answer(1); return; }
        answer(0);
        return;
    }
    // No crossing: one child over a copy of the node with one lane pinned to the cut.
    for (u32 i = 0; i < 6u; ++i) put_float(rt, copy + 4u * i, float_at(rt, node + 4u * i));
    if (to_a < 0.0f) {
        put_float(rt, copy + 0xCu + 4u * k, height);
        if (recurse(copy, out_a, out_b, index + 1u, level - 1, child_lane) != 0) { answer(1); return; }
    } else {
        put_float(rt, copy + 4u * k, height);
        if (recurse(copy, out_a, out_b, child_index, level - 1, child_lane + 1u) != 0) { answer(1); return; }
    }
    answer(0);
}

} // namespace
} // namespace big_08901DB8
} // namespace gt::game

GT_DECOMP(0x08901DB8u, gt::game::big_08901DB8::func_08901DB8, gt::ReturnKind::Word);
