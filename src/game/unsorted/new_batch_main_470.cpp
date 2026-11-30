// New batch 470 (main session): two functions an earlier draft mismatched the original on
// (0x089FA8B4 faulted on a missing array holder, 0x088F7D54 returned a stale v0), rewritten from
// `tools.disasm`. Unverified until the differential gate runs.
//
// Every call passes the argument registers the original sets before the jal; a jal's delay slot runs
// before the callee (a store there is overwritten by the callee, not after it); v0 is set where the
// original sets it and left alone elsewhere, so every exit returns what the asm returns; frames the
// callees read are reproduced (GuestFrame), the dead stack is not.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_470 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's jal (a callee that never
// writes v0 leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-$f14 and a float result in $f0.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// --- 0x089FA8B4 ---

// The colour conversion the original applies to each component: below zero gives 0, up to one scales by
// 255 (truncated toward zero), above one clamps at 255. NaN takes the scaling path, as `c.lt.s`
// against 0 and 1 both answer false; trunc.w.s of the NaN is the PSP's 0x7FFFFFFF.
u32 component_byte(AllegrexContext &ctx, float value) {
    if (value < 0.0f) return ctx.fpu_float_to_word(0.0f, 1u);
    if (!(1.0f < value)) return ctx.fpu_float_to_word(psp_mul(value, 255.0f), 1u);
    return ctx.fpu_float_to_word(255.0f, 1u);
}

// `dst = *scratch` unless they are the same holder, then the scratch is destroyed (the original's
// func_08A5BAD8 / func_08A5B9EC pair).
void hand_back(Runtime &rt, AllegrexContext &ctx, u32 dst, u32 scratch) {
    if (dst != scratch) call(rt, ctx, 0x08A5BAD8u, {dst, word(rt, scratch)});
    call(rt, ctx, 0x08A5B9ECu, {scratch});
}

// The reference-counted release of a std::string's representation (the same sequence as
// src/game/adhoc/value.cpp's string_release): the shared empty representation is left alone, a
// positive last count stops it, otherwise the allocation at chars - 0xC is freed with `allocator`.
void string_release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 representation = chars - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {representation, allocator});
}

// 0x089FA8B4 (a0 = out holder, a1 = source): *out = nil, then out gets a new Adhoc array of four
// entries built at sp + 0x2C (0x08A98C1C out, 4 on both paths). A one-element source gives the four
// colour components of its single value; otherwise each entry i is an array of the four components of
// value i (component flag +0x10 negative), or one element holding value i as a string (flag at least
// zero). The scratch holders are built at sp + 0x28 - 4*i / sp + 0x10 - 4*i, as the original's
// unrolled blocks do.

// --- 0x088F7D54 ---

// 0x088F7D54 (a0 = particle, a1 = emitter, f12 = step): advances one particle of an emitter.
//   * the life at +0x30 grows by the step; the decay at +0x38 is replaced by itself * 1.0273 and the
//     growth at +0x6C is integrated through the VFPU's exp2 (mtv S020, vmov.q C000, C020,
//     vexp2.s S010, S000; the prefix is vpfxs X, X, X, X, whose data field is 0), with
//     1.4426950 = log2 e; the tick (1 - step * decay) clamps at 0.01.
//   * the spawn ring at +0x74 (20-byte entries, the signed halfword at +0x10 a 1/4096 position)
//     advances one index at +0xFC per entry up to the count at +0xFD, converting each position and
//     reporting a resting entry through 0x088F7528 (mode 6) once.
//   * the flag word at +0x100 selects the paths: 0x800 one 0x088F6F04 update, 0x400 the surface
//     normal, 0x200 a bounce, otherwise the free-flight integration; 0x100 is cleared when the life is
//     above the position, and +0x100 comes back as v0 then.

} // namespace
} // namespace new_batch_main_470
} // namespace gt::game

#define MAIN470(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_470::name, gt::ReturnKind::kind)
