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

} // namespace
} // namespace big_08901DB8
} // namespace gt::game

