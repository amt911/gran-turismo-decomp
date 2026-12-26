// New batch 983 (main session): hand-written structured C from tools.disasm for functions whose earlier drafts
// mismatched the original gate or were skipped. Drafts only: no gate ran here; the shapes of the arguments each
// body dereferences are in gt-ops shapes/shapes_main983.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_983 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A `jal` whose callee also leaves a second answer in $v1 (the 64-bit getters): v0 - v1 is one value.
struct Wide {
    u32 low;
    u32 high;
};
Wide call_wide(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1};
}

// A `lw v0, slot(v1); jalr v0` call whose callee starts with v0 = `entry` (the vtable word the caller had there,
// not the target) and the slot's address in $v1.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 target,
              std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = entry;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                 std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// The callee-saved registers (s0-s7, fp) a function that saves them restores before returning.
struct Saved {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit Saved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;
};
struct SavedFloat20 {
    AllegrexContext &ctx;
    float saved;
    explicit SavedFloat20(AllegrexContext &c) : ctx(c), saved(c.fpr[20]) {}
    ~SavedFloat20() { ctx.fpr[20] = saved; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;
};

// --- 0x08AE6BCC ---
// a0 = a circular list head (its +0 holds the first node), a1 = the value stored at the node's +0x10, a2 = the kind
// (a 13-entry jump table clamps a3's value per kind into a2), a3 = extra, t0 = the count (a float is derived from
// it), t1 = a selector. Builds / relinks the global node at 0x08D409C0 and answers it (0 when nothing is built).

// --- 0x08C7125C ---
// a0 = an object (vtable at +0, the sub-object at self + word(vtable - 0xC)), a2 and a3 = two more arguments for the
// handler. Builds a temporary at sp+0x20 (08C70314) and, through the holder at sub+0x80's slot 0x14 (slot 0x18 when
// sub+0x0C masked with 0x4A is 0x40 or 8), hands it the temporary, the sub-object, the selector byte from sub+0x74
// and a2/a3; a non-zero low byte of the answer's v1 sets bit 0 of sub+0x14 (08C54CFC). When the object's +0xC flag
// has 0x2000 set and 08B62318 is 0, the slot's 0x18 answer -1 also sets that bit. v0 = a0.

// --- 0x08A3C930 ---
// a2 = 1, 2 or 3 (which of a3's three objects take part), a3 = three object pointers. Builds a temporary at sp+0xC
// (08A3A9D0), takes a code from 08A3A318 and a float from 08A3A320 (or the slot 0x30 byte / slot 0x54 float of the
// objects for kinds 2 and 3), then calls 08A3A520 with the temporary's object, the word at sp+8, the code and the
// float. Two reference-counted temporaries (sp+4, sp+8) are released and the temporary destroyed; v0 is not set.
float component_float(Runtime &rt, AllegrexContext &ctx, u32 object);
u32 component_code(Runtime &rt, AllegrexContext &ctx, u32 object);
u32 component_code(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
    return call_indirect(rt, ctx, word(rt, word(rt, object) + 0x30u), {object});
}
float component_float(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    return ctx.fpr[0];
}
} // namespace
} // namespace new_batch_main_983
} // namespace gt::game

#define NEW983(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_983::name, gt::ReturnKind::kind)
