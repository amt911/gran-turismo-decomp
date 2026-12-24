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

} // namespace
} // namespace big_089041C8
} // namespace gt::game

