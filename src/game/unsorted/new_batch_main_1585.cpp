// New batch main 1585: 19 functions drafted from `tools.disasm` as structured C (draft; the gate has not run).
// Re-drafts of the old batch-13 candidates (0x08ABC388 from commit a5d88c23) and new drafts of the rest.
// Skipped on purpose (unsure of the argument registers or the instruction set): 0x08890A1C (wsbw byte swaps),
// the six 0x60-byte wrappers that pass $t0/$t1 (0x08B0F3A4, 0x08B0FAEC, 0x08B0FCA4, 0x08B0FD48, 0x08B0FF00,
// 0x08B0FFA4), 0x08AE16EC (float + alloca), 0x08AFA2BC ($t0 argument), 0x0886C3A4 (a2 set for callees),
// 0x08987C7C (a1 after the first call).
//
// Every call passes the argument registers the original sets before the `jal`; a delay slot runs before its
// jump/call; v0 is the asm's on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1585 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// `lb`: the byte at an address, sign-extended.
inline u32 sign_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }

// A call that leaves v0 / v1 / f0 as the callee returned them (as the `jal` does in the original).
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A `jal` with the argument registers the original sets (a0-a3, then t0-t3) written into ctx first.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// `lw v1, slot(vtable); jalr v1`: the target is not in v0, so v0 keeps what the code set before the call.
inline GuestResult call_indirect_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {});
}

// 0x089AB6D8 (a0 = self): 0x089AA658 writes a handle to a temp; the handle goes through 0x089A717C, then (when that
// is non-zero) through 0x089A7120. A non-zero second answer runs 0x089A6A68(self), otherwise 0x089A6A7C(self, temp).
// Both paths release the temp through 0x08A5B9EC. v0 = self.

// 0x08A1C8A8 (a0 = self): vtable 0x08CD0B38, the base is 0x08A76ACC(self), self+0x14 = 0x08B62344(1); self+0x18 is the
// static slot at 0x08D77120 (set to 0x08CD0D88 and released by 0x08B64494 when the guard at 0x08D77118 is clear and
// 0x08B6441C answers non-zero). v0 = the last call's answer.

// 0x08B0FC00 (a0 = out, a2 = source, a3 = flag): a 16-byte temp {0, 0, src[0], src[1]} is built on the stack, 0x08B0F570
// fills a 0x3C-byte buffer through (buffer, a1, temp, flag), and the buffer is copied to out. v0 = out.

// 0x08B0FE5C: the same wrapper as 0x08B0FC00 with the temp laid out as {src[0], src[1], 0, 0}.

// 0x0888A554 (a0 = self): a 32-byte block from 0x08B62344, its fields -1 at +0x18 and +0x1C and zero elsewhere, is
// stored at self+0. The guard byte at 0x08D75E78 (clear) and 0x08B6441C answer decide the object at 0x08D75E84
// (vtable 0x08CC1B48, released through 0x08B64494); self+4 = 0x08D75E84. v0 as the last call left it.

// The release of the object held at holder+0 (and its next at holder+4), the same in 0x08887520 and 0x088886F0:
// the object's virtual at +8 runs first; the strong count at +4 drops by one under ll/sc, and at zero the virtual at
// vtable+8 runs, then the weak count at +8 drops, and at zero the vtable's slot +0xC is tail-called.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 target = word(rt, holder);
    if (target != 0u) call_indirect(rt, ctx, word(rt, word(rt, target) + 8u), {target});
    const u32 node = word(rt, holder + 4u);
    if (node == 0u) return;
    const u32 strong = word(rt, node + 4u);
    put(rt, node + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    if (strong != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, node) + 8u), {node});
    const u32 weak = word(rt, node + 8u);
    put(rt, node + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    ctx.gpr[2] = word(rt, node);
    tail_call(ctx, word(rt, word(rt, node) + 0xCu), {node});
}

}  // namespace
}  // namespace new_batch_main_1585
}  // namespace gt::game

#define NEW1585(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1585::name, gt::ReturnKind::kind)
