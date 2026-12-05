// New batch main-3463 (draft, for proof). Structured C from tools.disasm; each body follows its asm path by path.
// Verified later by tools.equiv (formal proof against the original asm), not by a route.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3463_p5 {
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
void func_08B59CA4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 base = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 cur = unsigned_byte(rt, base + 0x205u);
    if (cur == 0xFFu) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 first = base + (cur << 4);
    if (word(rt, first + 0xCu) == key) {
        ctx.gpr[2] = word(rt, first + 0x8u);
        return;
    }
    u32 index = unsigned_byte(rt, first + 2u);
    for (;;) {
        if (index == 0xFFu) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 node = base + (index << 4);
        if (word(rt, node + 0xCu) == key) break;
        index = unsigned_byte(rt, node + 2u);
    }
    if (cur == index) {
        ctx.gpr[2] = word(rt, base + (index << 4) + 0x8u);
        return;
    }
    const u32 table = base + 0x204u;
    call(rt, ctx, 0x08B59BC0u, {base, table, index});
    call(rt, ctx, 0x08B59B7Cu, {base, table, 3u, index});
    ctx.gpr[2] = word(rt, base + (index << 4) + 0x8u);
}

// func_08B4211C (232 bytes): teardown of the object at a0: two sub-objects, the 0xB0 owner (two virtual
// calls, then a release), a pending slot at 0x930, then a tail call to func_08B3457C with a0 = self + 0x12C.

}  // namespace
}  // namespace new_batch_main_3463_p5
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3463_p5::name, gt::ReturnKind::kind)
NEWM(0x08B59CA4u, func_08B59CA4, Word);
