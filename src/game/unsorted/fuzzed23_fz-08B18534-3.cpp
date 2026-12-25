// New batch 221 (main session): draft-only, structured C written from `tools.disasm`. The differential gate decides which
// of them land: every body keeps the original's exits (v0 on each path), the call order, the delay slots (a `jal`'s
// delay slot runs before the callee) and the memory it writes. Shapes for the synthetic generator: the argument
// registers each function dereferences, one line per address.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_221_f23 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// ---- 0x08C5355C: solves a 2x2 linear system ----
// a0 = the matrix in column-major order (m00, m10, m01, m11), a1 = the two-float answer, a2 = b (two floats). The
// matrix and b are copied into the frame. Row 0 is swapped with row 1 (in the matrix and in b) when |m00| < |m10|; the
// pivot's magnitude is what the two zero checks compare, and 0x08B4D1BC then leaves row 1 = row 1 + factor * row 0
// and b[1] += factor * b[0] with factor = -m10/m00 (the caller adds b's part itself). A zero pivot answers 0.
// Otherwise the back substitution writes b[1]/m11 and then (b[0] - x1*m01)/m00 to a1 and v0 = 1.

// ---- 0x08889628: copy-assigns a container of intrusive reference-counted pointers (this = a0, source = a1) ----


// ---- 0x08B18534: fills a 0x40-byte entry array from a record file ----
// ---- 0x088ACD24: one animation step of eight 2D entries ----
// a0 = the object: a point at +8 and another at +0x3C, and eight 0x44-byte entries from +0x60. An entry whose +0x24
// bit 1 is set has a point at +0x14/+0x18, a block pointer at +0x40 and a block index at +0x44: the block's 0x44-byte
// cells from +0x74 hold a point per cell. The projection of (entry point - cell) on (next cell - cell) decides:
// outside [0, 1] the flag is cleared and the step skipped; an anti-clockwise next cell (cross > 0) only clears the flag;
// otherwise half of (b * projection - a) is added to the +8 point and taken off the block's +8, and the same half of
// (b * dot(u, b) + u) (u = the object's +0x3C point minus the block's) is added to the +0x3C point and taken off the
// block's +0x3C, unless the cross of u and b is negative. All vectors are 2D, through the 0x08B4ACxx helpers.
// v0 ends as 8, the loop's last comparison value.

// ---- 0x08B398CC: the shared "current object" of a state slot ----

//// END FUNCTIONS
} // namespace
} // namespace new_batch_main_221_f23
} // namespace gt::game

#define NEW221(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_221_f23::name, gt::ReturnKind::kind)
//// END REGISTRATIONS
