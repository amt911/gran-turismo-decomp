// New batch main-3463 (draft, for proof). Structured C from tools.disasm; each body follows its asm path by path.
// Verified later by tools.equiv (formal proof against the original asm), not by a route.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3463_p7 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return static_cast<std::uint8_t>(rt.memory().load8(a)); }

// func_08985E1C (204 bytes): quoted-string writer. Emits '"', then each byte of the string object
// at *a1 (length at -0xC) with '"' and '\' escaped, then '"'. Tail-calls the last emit.

// func_08B59CA4 (200 bytes): walks the 16-byte record chain at +0x0..+0x205 of the object (a0) for key a1.
// Returns the record's word at +8 when found at the current index or after the chain; else 0.
// When the match is a different index than the current one, two helpers reconcile it first.

// func_08B4211C (232 bytes): teardown of the object at a0: two sub-objects, the 0xB0 owner (two virtual
// calls, then a release), a pending slot at 0x930, then a tail call to func_08B3457C with a0 = self + 0x12C.
void func_08B4211C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 part = self + 0x12Cu;
    {
        // The frame lives until the asm's `addiu $sp, $sp, 0x10` in the delay slot of the final `j`.
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {part});
        call(rt, ctx, 0x08B3EAE4u, {self + 0x154u});
        if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0xA4u), {self}) != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, self) + 0x40u), {self});
        }
        const u32 owner = word(rt, self + 0xB0u);
        if (owner != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, owner) + 0xCu), {owner});
            const u32 owner2 = word(rt, self + 0xB0u);
            call_indirect(rt, ctx, word(rt, word(rt, owner2)), {owner2});
            const u32 owner3 = word(rt, self + 0xB0u);
            call(rt, ctx, 0x08B2CE7Cu, {self + 0xCCu, owner3});
            put(rt, self + 0xB0u, 0u);
        }
        call(rt, ctx, 0x08B41AF4u, {self, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B3EBFCu, {self + 0x8DCu});
        const u32 pending = word(rt, self + 0x930u);
        if (pending != 0u) {
            call(rt, ctx, 0x08B2CE7Cu, {self + 0xCCu, pending});
            put(rt, self + 0x930u, 0u);
        }
        call(rt, ctx, 0x08B404C8u, {self});
        call(rt, ctx, 0x08B3FF98u, {self});
    }
    // Tail jump: a0 = part, sp already restored, ra left as the caller's.
    tail_call(ctx, 0x08B3457Cu, {part});
}

}  // namespace
}  // namespace new_batch_main_3463_p7
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3463_p7::name, gt::ReturnKind::kind)
NEWM(0x08B4211Cu, func_08B4211C, Word);
