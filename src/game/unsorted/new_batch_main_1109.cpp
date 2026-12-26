// New batch main-1109 (draft, unverified): 29 small functions (28-80 bytes) written by hand from `tools.disasm`
// (relocations applied, every branch read as the target it prints) as structured C, in the style of new_batch_3.cpp.
// The gate had no useful inputs for these, so the input shapes that make each case runnable live in
// gt-ops/shapes/shapes_main1109.txt.
// Delay slots are read as "before the branch / call"; a callee-saved register the body writes is set where the asm sets
// it (a callee may read it) and put back before the return or the tail call; `v0` ends as the asm leaves it on every exit
// path. A call passes every argument register the asm sets before the `jal`, in EABI order; a register the asm leaves
// alone keeps the caller's value (call_guest starts from the caller's context). The frame of each body is the original's
// `addiu sp, sp, -N`, on the signature line so `tools.frame_audit` reads it. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1109 {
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
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// --- 28 bytes: thunks that only forward an argument register ---

// 0x08B1A06C: 0x08B1A02C(*(u32 *)a0) — the delay slot loads the object word out of a0.

// 0x08B77AAC: 0x08C7AB10 with the caller's argument registers untouched.

// --- 32 bytes ---

// --- 36 bytes ---

// --- 40 bytes ---

} // namespace
} // namespace new_batch_main_1109
} // namespace gt::game

#define NEW1109(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1109::name, gt::ReturnKind::kind)
