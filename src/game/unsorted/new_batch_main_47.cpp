// Main-session batch 47, draft: three of the ten large functions (297-303 instructions) the extra seeds made emittable,
// written by hand as structured C from `tools.disasm`. They are not a family: a reference-counted reset, a field-by-field
// sync driven by a difference mask, and a 4x4 matrix inverse.
// Not drafted: 0x0894106C (already decompiled in hot_batch_117.cpp, unregistered there because the full gate compared 0),
// 0x08BC9A34 (refcount/lock dance with four jalr destructor paths), 0x08A24584 (four repeated key/value insert blocks),
// 0x08C366E8 (tree/vector insertion with asserts), 0x08B0BCBC and 0x08A076B4 (0x520/0x7E0 frames with lazy global init)
// and 0x0894AE54 (a four-element force loop) — each needs more care than a draft without a gate can carry.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_47 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the big bodies use: s0-s7, fp and f20-f31.
struct SavedAll {
    AllegrexContext &ctx;
    u32 gpr[9];
    float fpr[12];
    explicit SavedAll(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) gpr[i] = c.gpr[16u + i];
        gpr[8] = c.gpr[30];
        for (unsigned i = 0u; i < 12u; ++i) fpr[i] = c.fpr[20u + i];
    }
    ~SavedAll() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = gpr[i];
        ctx.gpr[30] = gpr[8];
        for (unsigned i = 0u; i < 12u; ++i) ctx.fpr[20u + i] = fpr[i];
    }
};

// A shared_ptr-style release: the strong count at +4 goes down by one and, when it was the last, the object's virtual at
// +8 runs; then the weak count at +8 goes down and its virtual at +0xC runs when that was the last.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, strong);
    if (strong != 0u) return;
    ctx.gpr[2] = call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    const u32 weak = word(rt, object + 8u) - 1u;
    put(rt, object + 8u, weak);
    if (weak != 0u) return;
    ctx.gpr[2] = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// The matching assignment: a new object gets a reference, the old one is released, then the slot takes the new pointer.
void assign_object(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 object) {
    if (object == word(rt, slot)) return;
    if (object != 0u) put(rt, object + 4u, word(rt, object + 4u) + 1u);
    release_object(rt, ctx, word(rt, slot));
    put(rt, slot, object);
}

// 0x08B50EFC: the inverse of a 4x4 matrix given as 16 floats — f12-f19 are rows 0 and 1, the eight stack arguments at
// the caller's sp+0x20..0x3C (this frame's +0xA0..+0xBC) are rows 2 and 3 — written to the 16 pointers a0-a3, t0-t3 and
// the eight stack words at this frame's +0x80..+0x9C; f0 = the determinant. The body is one straight-line cofactor
// expansion, so its locals are named after the FPU registers it moves through: the order of the float operations is the
// identity of the function and has to be read against `tools.disasm`. The registers it spills to its frame are locals.
} // namespace
} // namespace new_batch_main_47
} // namespace gt::game

#define MAIN47(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_47::name, gt::ReturnKind::kind)
