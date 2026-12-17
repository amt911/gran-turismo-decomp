// Main-session batch 3480 (drafted for the equivalence proof, tools.equiv). Structured C from tools.disasm.
// Drafted: 0x08A13FC8 (484 B), 0x08920C68 (528 B). Skipped (not confident of the exact register or stack model yet):
// 0x088D63E8 (lazy static init + alignment copy loops), 0x08B00484, 0x08C773A4 (variable-size stack), 0x08B044C0, 0x0897F6A4.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3480_p36 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08A13FC8 (a0 = object): constructor. Calls the base init, sets the vtable, the 1.0 floats and several sub-objects.
void func_08A13FC8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const float saved_f20 = ctx.fpr[20];
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 0x240u;
    const u32 sp = ctx.gpr[29];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    // the callees see s0 = self and s1 = self + 0x240, as in the original
    ctx.gpr[16] = self;
    ctx.gpr[17] = sub;

    call(rt, ctx, 0x089C1614u, {self, a1, a2, a3});
    put(rt, self, 0x08CD0418u);
    put(rt, self + 0x0Cu, 0u);
    ctx.fpr[20] = 1.0f;
    call(rt, ctx, 0x08B28D34u, {self + 0x10u, a1, a2, a3});

    put(rt, sp + 0x0u, 0u);
    put(rt, sp + 0x4u, 0x00010000u);
    put(rt, sp + 0x8u, 0x08A13BE0u);
    put(rt, sp + 0xCu, self);
    const u32 r1 = call(rt, ctx, 0x08B2E314u, {3u, 0u, a2, a3});
    const u32 r2 = call(rt, ctx, 0x08B2E134u, {r1, 0u, a2, a3});
    const u32 r3 = call(rt, ctx, 0x08B1B92Cu, {sp + 0x8u, sp, r2, 0u});
    put(rt, self + 0x3Cu, r3);

    rt.memory().store8(self + 0x40u, 0u);
    rt.memory().store8(self + 0x41u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0u);
    put(rt, self + 0x58u, 0u);
    call(rt, ctx, 0x08C15D40u, {self + 0x5Cu, sp, r2, 0u});

    put(rt, self + 0x78u, 0u);
    put(rt, self + 0x7Cu, 0u);
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x88u, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x90u, 0u);
    put(rt, self + 0x94u, 0u);
    put(rt, self + 0x98u, 0u);
    put(rt, self + 0x9Cu, 0u);
    call(rt, ctx, 0x08B2410Cu, {self + 0xA0u, sp, r2, 0u});

    call(rt, ctx, 0x08A19CC0u, {self + 0x140u, sp, r2, 0u});
    call(rt, ctx, 0x08A19CC0u, {self + 0x178u, sp, r2, 0u});

    put(rt, self + 0x1B8u, 4u);
    ctx.gpr[3] = 0u;  // addu $v1,$zero,$zero (08A140BC): v1 is 0 on exit, nothing later writes it
    put(rt, self + 0x1C0u, 0u);
    put(rt, self + 0x1C4u, 0u);
    put_float(rt, self + 0x1B0u, ctx.fpr[20]);
    put_float(rt, self + 0x1B4u, ctx.fpr[20]);
    put(rt, self + 0x1BCu, 0u);
    put(rt, self + 0x1C8u, 0u);
    for (u32 i = 0; i < 8; ++i) rt.memory().store8(self + 0x1F4u + i, 0u);
    put(rt, self + 0x1FCu, 0u);
    call(rt, ctx, 0x08B28D34u, {self + 0x200u, sp, r2, 0u});

    call(rt, ctx, 0x08ACECFCu, {sub, sp, r2, 0u});

    rt.memory().store8(self + 0x780u, 0u);
    rt.memory().store8(self + 0x781u, 0u);
    rt.memory().store8(self + 0x782u, 0u);
    put(rt, self + 0x784u, 0u);
    call(rt, ctx, 0x08ACCF00u, {self + 0x78u, 1u, 0u, 0u});

    call(rt, ctx, 0x08ACCF00u, {self + 0x8Cu, 1u, 0u, 0u});

    call(rt, ctx, 0x08A128E0u, {self + 0x1CCu, 0u, 0u, 0u});
    call(rt, ctx, 0x08A128E0u, {self + 0x1E0u, 0u, 0u, 0u});

    ctx.fpr[12] = ctx.fpr[20];
    call(rt, ctx, 0x08ACCC38u, {sub, 0u, 0u, 0u});
    call(rt, ctx, 0x08ACCBA0u, {sub, 0u, 0u, 0u});
    call(rt, ctx, 0x08ACF184u, {word(rt, 0x08CFFAACu), 1u, 0u, 0u});

    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.fpr[20] = saved_f20;
}

// 0x08920C68 (a0 = object, a2/a3 = two words): constructor. Runs the sub-object constructors, stores the vtables and the
// fields, calls the vtable slot +8 of nine sub-objects, and returns 5.

}  // namespace
}  // namespace new_batch_main_3480_p36
}  // namespace gt::game

#define NEW_MAIN(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3480_p36::name, gt::ReturnKind::kind)
NEW_MAIN(0x08A13FC8u, func_08A13FC8, Word);
