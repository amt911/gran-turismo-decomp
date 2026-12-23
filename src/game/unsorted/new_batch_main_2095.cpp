// New batch, main session 2095: six functions redrafted from the asm (tools.disasm) after their earlier drafts mismatched
// the gate or were skipped twice. Structured C: named locals, G[n] only at the call boundary, v0 as the original leaves
// it on every exit. Draft only: the differential gate decides.
// 0x08A09AFC and 0x08A09824 are not here (sorted inserts through several callees whose semantics are not settled).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2095 {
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

// A guest call whose result is v0:v1; v1 is left in $v1 (ctx.gpr[3]) as the original leaves it.
u32 call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// A guest call with float arguments ($f12...) and a float result ($f0).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

u32 unsigned_byte(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The original's ll/sc add on a reference count: returns the value before the add.
u32 atomic_add(Runtime &rt, u32 address, u32 delta) {
    const u32 before = word(rt, address);
    put(rt, address, before + delta);
    return before;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x088FED3C (161 insns): replaces the reference held at self+0x14 by the pair the callee 0x08963418 fills (16-byte
// output on the stack): the new block's count is raised, the old one's dropped (its two virtual releases run when it
// reaches zero), then the self+0x1C slot is refreshed the same way and self+0xB is set to 1.
// Frame 0x40. Stack: 0x00/0x04 = the callee's input pair, 0x08..0x14 = its output.

// ---------------------------------------------------------------------------------------------------------------------
// 0x089248A8 (162 insns): the object's constructor-like setup: writes the vtables of its sub-objects (each initialised by
// 0x089263EC first), runs the 0x08926398 resets of two 3-entry tables, and calls the 0x08926488 / 0x08926514 helpers.
// Finally it runs the vtable methods of the two tables with the object pointers and clears the 0x1D0 block.
// Returns self + 0x1D0 in v0. Frame 0x40. a2 and a3 (saved to the stack by the original) are read back by its
// stores.

// ---------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------
// 0x08AB7988 (165 insns): appends or refreshes records of 0xA4 bytes: for each of the source's records (count at +0x1480),
// the object's records are scanned while 0x08B35FD8 says they match; the first one that does not match gets the
// record's tail (0x80..0xA4) copied over it, and when all match the record is appended (0x80 bytes by 0x08B7C830, then
// the tail) and the object's count rises. Records are 0xA4 bytes; counts at +0x1480; objects with 0x20 or more records
// are left alone. v0 is 0 when the source has records, else unchanged.
void copy_tail(Runtime &rt, u32 dst, u32 rec) {
    for (u32 k = 0u; k < 0x20u; k += 4u) put(rt, dst + 0x80u + k, word(rt, rec + 0x80u + k));
    put(rt, dst + 0xA0u, word(rt, rec + 0xA0u));
}

void func_08AB7988(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    if (static_cast<s32>(word(rt, src + 0x1480u)) <= 0) return;
    u32 i = 0u;
    do {
        const u32 rec = src + i * 0xA4u;
        const u32 n = word(rt, self + 0x1480u);
        if (static_cast<s32>(n) < 0x20) {
            u32 j = 0u;
            while (static_cast<s32>(j) < static_cast<s32>(n) &&
                   call(rt, ctx, 0x08B35FD8u, {self + j * 0xA4u, rec}) != 0u) {
                ++j;
            }
            if (static_cast<s32>(j) < static_cast<s32>(n)) {
                copy_tail(rt, self + j * 0xA4u, rec);
            } else {
                const u32 dst = self + n * 0xA4u;
                call(rt, ctx, 0x08B7C830u, {dst, rec, 0x80u});
                copy_tail(rt, dst, rec);
                put(rt, self + 0x1480u, n + 1u);
            }
        }
        ++i;
    } while (static_cast<s32>(i) < static_cast<s32>(word(rt, src + 0x1480u)));
    ctx.gpr[2] = 0u;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08915970 (178 insns): classifies the entry a1 (its bit in the table at 0x08CDD93C) for the stores at a3 (an int) and
// t0 (a float). Entries 1, 4, 6 and 7 tail-call the three helpers; the others pick a mode from a bit of the entry's
// byte +0xE9 and compute a distance-weighted float from the 0x08955300 result. The callees' v0 is the exit v0 when they
// run last.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08929104 (184 insns): the per-object reset of the sub-objects at +0x290..+0x1D30 and the tables after them; returns
// v0 = 3 (the original's last `addiu v0,zero,3`, not 2: the gate's v0 mismatch).
// Frame 0x40. Stack: 0 = a_290, 4 = a_4e0, 8 = a_900.

} // namespace
} // namespace new_batch_main_2095
} // namespace gt::game

#define NEW2095(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2095::name, gt::ReturnKind::kind)
NEW2095(0x08AB7988u, func_08AB7988, Word);
