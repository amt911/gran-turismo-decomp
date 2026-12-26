// New batch (main-session batch 1036): three long functions an earlier draft left unverified (two of them skipped twice as
// too hard), written as structured C from `tools.disasm`.
//  0x08AFE3F8 — three 3x3 products through the math library; the first one goes through a temporary when its result would
//               overwrite one of its operands.
//  0x088C0738 — the start-light / countdown state machine of a driving task: the bearing of the target from the car, how
//               many wheels count as raised, the phase bytes of the state record, and the light handed through the input
//               object's virtual +0x24 into 0x088BF978.
//  0x089DCE68 — rebuilds one of two vectors of 16-byte elements from a holder object's children (the +0x7C count decides
//               the size, the +0x54 floats of the children fill the elements).
// Delay slots: plain branches run their delay slot on both paths, the branch-likely ones (beql/bnel/bc1tl/bc1fl) only when
// taken; the two "stale value" reads that this creates are modelled where they happen (088C0738 +0xA54 and +0xB08).
// v0 is what the original leaves on every exit path (the last call's result, or the -1 the state machine returns).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1036 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves the callee's v0 / v1 / f0 in the context like the original's jal does.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 starts as the target, afterwards it is the callee's.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

// `((a0 * b0 + 0.0f) + a1 * b1) + a2 * b2`, the order the original's unrolled loops use.
float dot3(float a0, float b0, float a1, float b1, float a2, float b2) {
    float sum = psp_mul(a0, b0);
    const float second = psp_mul(a1, b1);
    sum += 0.0f;
    const float third = psp_mul(a2, b2);
    sum += second;
    sum += third;
    return sum;
}

// --- 0x089DCE68 ---
// The message the null checks pass to 0x08A5BB7C (an empty function in this build: the check only survives as the
// argument load).
constexpr u32 kNullMessage = 0x08CA74F8u;

// The +0x54 float of child `index` of `owner` (built through the vtable's +0x84 into the frame slot at `slot_offset`).
// The float is stored before the child is released (the store sits in the release call's delay slot).
void child_float(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 owner, u32 slot_offset, u32 index,
                 u32 destination) {
    const u32 slot = frame.at(slot_offset);
    call_virtual(rt, ctx, owner, 0x84u, {slot, owner, index});
    const u32 child = word(rt, slot);
    if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
    const GuestResult value = call_indirect(rt, ctx, word(rt, word(rt, child) + 0x54u), {child}, {});
    put_float(rt, frame.at(destination), value.f0);
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// std::vector<16-byte element>::resize through the two helpers the original calls: erase the tail past `count` when the
// vector is longer (0x08C06570(vector, begin + count*16, end)), otherwise insert `count - size` copies of the 16 bytes at
// `fill` at the end (0x08C0729C(vector, end, n, fill)).
void vector_resize(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 count, u32 fill) {
    const u32 begin = word(rt, vector + 0xCu);
    const u32 end = word(rt, vector + 0x10u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    if (count < size) call(rt, ctx, 0x08C06570u, {vector, begin + (count << 4), end});
    else call(rt, ctx, 0x08C0729Cu, {vector, end, count - size, fill});
}

// The vector teardown: read the three fields, zero them, hand the old storage back (the element loop 0x08C06684 and the
// heap free 0x08B35254, only when the storage existed).
void vector_destroy(Runtime &rt, AllegrexContext &ctx, u32 vector) {
    const u32 begin = word(rt, vector + 0xCu);
    const u32 end = word(rt, vector + 0x10u);
    put(rt, vector + 0xCu, 0u);
    put(rt, vector + 0x10u, 0u);
    put(rt, vector + 0x14u, 0u);
    ctx.gpr[2] = vector;  // the asm's v0 is still the vector at this call
    call(rt, ctx, 0x08C06684u, {begin, end});
    if (begin != 0u) call(rt, ctx, 0x08B35254u, {begin});
}

// (a0 = sequence object, a1 = pointer to its holder). The object owns two vectors of 16-byte values at +0x11C and
// +0x128; bit 9 of (a0+0x140 ^ 0x200) selects one. The holder's vtable +0x7C gives the element count and the +0x78 slot
// of element 0 decides how the values are built:
//  - 0: the vector is destroyed;
//  - +0x78 count 0: one element holding the +0x54 float of up to four children (+0x84 virtual), the rest 1.0f;
//  - otherwise: `count` elements, each holding three (child kind 3) or four (kind 4) +0x54 floats of its children, the
//    missing one 1.0f. A kind that is neither keeps the previous values.

} // namespace
} // namespace new_batch_main_1036
} // namespace gt::game

#define NEW1036(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1036::name, gt::ReturnKind::kind)
