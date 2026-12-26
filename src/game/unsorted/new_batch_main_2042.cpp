// New batch main 2042 (draft only): five functions drafted before that mismatched the original in the gate, rewritten
// by hand from `tools.disasm` as structured C (named locals, `G[n]` only at the call boundary, v0 as the original
// leaves it on every exit path, delay slots before the call / branch, callee-saved registers untouched so they come
// back as they went in). Draft batch, not verified: nothing here is claimed done until the differential gate passes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2042 {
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

struct CallResult {
    u32 v0;
    float f0;
};
// v0 and f0 of the callee as the next instruction of the original sees them.
CallResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.f0};
}

s32 signed_word(Runtime &rt, u32 address) { return static_cast<s32>(word(rt, address)); }

// The original copies a record with `lw`/`sw` in 4-word blocks and a two-word tail.
void copy_words(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 at = 0u; at < bytes; at += 4u) put(rt, destination + at, word(rt, source + at));
}

// 0x08917300 (a0 = container, a1 = count): resets the container through 08BDC338 and releases the temporary it returned
// on the frame; then fills the array at +0 with `count` 8-byte pairs — an object from alloc(0x18) built by 08916A50
// (its answer is discarded: the original keeps the *allocation* in s0 and hands that to 08B8E380 and to the node at
// +0xC; the old draft used 08916A50's return, which is 1, and then stored through it, faulting at address 1) and a
// 0x10 node (vtable 0x08CC5890, counts 1/1, +0xC = the object). Each new object chains the previous one at +0 and the
// node it replaced is released (count at +4, virtuals at +8/+0xC when it reaches 1). v0 ends as &array[count-1]. The
// two `lw $s0, 0xC($sp)` / `lw $s0, 4($sp)` the original makes are values a callee stored on the frame (the temporary
// and the replaced node), which the body reads back through frame.at(), not unmodelled register reloads.

} // namespace
} // namespace new_batch_main_2042
} // namespace gt::game

#define NEW2042(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2042::name, gt::ReturnKind::kind)
