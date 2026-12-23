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
// The same with the callee's float arguments in $f12-$f15.
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
void swap_floats(Runtime &rt, u32 first, u32 second) {
    const float value = float_at(rt, first);
    put_float(rt, first, float_at(rt, second));
    put_float(rt, second, value);
}

// ---- 0x08C5355C: solves a 2x2 linear system ----
// a0 = the matrix in column-major order (m00, m10, m01, m11), a1 = the two-float answer, a2 = b (two floats). The
// matrix and b are copied into the frame. Row 0 is swapped with row 1 (in the matrix and in b) when |m00| < |m10|; the
// pivot's magnitude is what the two zero checks compare, and 0x08B4D1BC then leaves row 1 = row 1 + factor * row 0
// and b[1] += factor * b[0] with factor = -m10/m00 (the caller adds b's part itself). A zero pivot answers 0.
// Otherwise the back substitution writes b[1]/m11 and then (b[0] - x1*m01)/m00 to a1 and v0 = 1.

// ---- 0x08889628: copy-assigns a container of intrusive reference-counted pointers (this = a0, source = a1) ----
// 0x08889244 prepares this from the source; the source's +0x10 count picks the sub-container at this+0x40, whose
// 0x44-byte block is 12*count+0x10 past this. Its pointer range is appended or assigned a range (0x08BA9DB8 /
// 0x08BA9710), the appended temporary is released, and then every element is copied: 0x088884C4 answers each
// {value, fresh} pair, fresh is counted twice on the assignment path (as the original does), the old pointer in the
// element's +4 is released with the new one stored in its slot right after the old +4 count dropped (the original's
// store sits in the delay slot of the branch around the destructor call), and the temporary is released again.
// v0 is what the last executed call or refcount store left, as in the original.
u32 refcount_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;  // a real `sc` leaves 1 on success
    return old;
}
void refcount_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[2] = 1u;
}
// A `lw v0, slot(vtable); jalr v0` call on a reference-counted object: the vtable word is re-read before every call.
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    call(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}
// One intrusive reference dropped: -1 at +4; on the last one the destructor at vtable slot 8 runs, then -1 at +8;
// on that last one the deallocator at vtable slot 0xC runs.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, ctx, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u, {object});
    if (refcount_decrement(rt, ctx, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu, {object});
}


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
// a0 = the two-word answer {tag 0x08CDA908, object}, a1 = the owner, a2 = the state word. The pair at frame + 0x18 holds
// {0x08CDA908, 0} while the work runs, and the object it ends with is what the answer carries, with one extra count.
// State 0: 0x08B62344 allocates 0x24 bytes, 0x08B39484 constructs them from owner + 0xC, the object is counted, copied
// into the pair (its old object released: the count at +4 drops, and at zero the object's vtable slot +4 runs with it),
// the temporary pair destroyed (0x08C50CCC), and 0x08B39148(owner) stored as the state. State 2: 0x08B1EB40(word(owner))
// answers a second key, 0x08B39148(owner) is stored, 0x08B396D4 fills a temporary pair from the owner and the state, its
// object is copied into the pair the same way, and when the state is 3 the owner's byte at +0xD decides whether
// 0x08B39548(0x24-byte object, 4, that key, pair) replaces it once more. Any other state answers the pair as it stands.
// The address checks between two frame pairs never match; the copies keep them for the shape. v0 = a0.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 remaining = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, remaining);
    if (remaining != 0u) return;
    call(rt, ctx, word(rt, word(rt, object) + 4u), {object});
}


//// END FUNCTIONS
} // namespace
} // namespace new_batch_main_221_f23
} // namespace gt::game

#define NEW221(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_221_f23::name, gt::ReturnKind::kind)
//// END REGISTRATIONS
