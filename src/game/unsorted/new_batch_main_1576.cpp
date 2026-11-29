// New batch main-1576: draft-only, unverified. Functions with the shared shape read from the asm of tools.disasm:
//   s0 = *a1; if s0 == 0 return 0;
//   x = inner(a0, a1)                       (a0 and a1 are still the entry values)
//   if func_08A76F20(s0, x) == 0 return 0
//   func_08A5BAD8(a0, *a1)                  (result dropped; *a1 loaded in its delay slot)
//   return 1
// Only the inner target differs per function. The 29 addresses in this batch share the prologue (lw s0 at +0x18,
// calls at +0x24, +0x30 and +0x40) and the same epilogue. 08A2DE64 does not have this shape and is skipped.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1576 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Returns v0 and leaves it in ctx.gpr[2] as the asm does on every exit path.
u32 test_then_act(Runtime &rt, AllegrexContext &ctx, u32 inner) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 s0 = word(rt, a1);
    if (s0 == 0u) {
        ctx.gpr[2] = 0u;
        return 0u;
    }
    const u32 x = call(rt, ctx, inner, {a0, a1});
    if (call(rt, ctx, 0x08A76F20u, {s0, x}) == 0u) {
        ctx.gpr[2] = 0u;
        return 0u;
    }
    call(rt, ctx, 0x08A5BAD8u, {a0, word(rt, a1)});
    ctx.gpr[2] = 1u;
    return 1u;
}

void func_089F0E60(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x089F0C2Cu); }
void func_089F7D44(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x089F789Cu); }
void func_08A01220(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A003C0u); }
void func_08A03C14(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A03A84u); }
void func_08A0BD6C(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A0B9F4u); }
void func_08A144F8(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A141E8u); }
void func_08A216E0(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A214D4u); }
void func_08A23D0C(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A2397Cu); }
void func_08A2D1C0(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A2D114u); }
void func_08A35374(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A34D40u); }
void func_08A36F04(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A36D38u); }
void func_08A377FC(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A3762Cu); }
void func_08A37F20(Runtime &rt, AllegrexContext &ctx) { test_then_act(rt, ctx, 0x08A37D18u); }

} // namespace
} // namespace new_batch_main_1576
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1576::name, gt::ReturnKind::kind)
NEWM(0x089F0E60u, func_089F0E60, Word);
NEWM(0x089F7D44u, func_089F7D44, Word);
NEWM(0x08A01220u, func_08A01220, Word);
NEWM(0x08A03C14u, func_08A03C14, Word);
NEWM(0x08A0BD6Cu, func_08A0BD6C, Word);
NEWM(0x08A144F8u, func_08A144F8, Word);
NEWM(0x08A216E0u, func_08A216E0, Word);
NEWM(0x08A23D0Cu, func_08A23D0C, Word);
NEWM(0x08A2D1C0u, func_08A2D1C0, Word);
NEWM(0x08A35374u, func_08A35374, Word);
NEWM(0x08A36F04u, func_08A36F04, Word);
NEWM(0x08A377FCu, func_08A377FC, Word);
NEWM(0x08A37F20u, func_08A37F20, Word);
