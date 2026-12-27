// Structured rewrites of functions from 08A61780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A61780 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers as the original holds them across its calls (some callees spill them and a later read finds
// them on the dead stack); the caller's values are restored on exit.
struct KeptRegisters_r20 {
    AllegrexContext &ctx;
    u32 before[8];
    explicit KeptRegisters_r20(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 8u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_r20() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r20(const KeptRegisters_r20 &) = delete;
    KeptRegisters_r20 &operator=(const KeptRegisters_r20 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

} // namespace

// Constructs the base at self+8 from `other`, then tail-calls 0x08AA6404(other, self+0x14) to read the member there.
void func_08A61780(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved prologue(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        KeptRegisters_r20 kept(ctx);
        kept.saved(0, other);
        kept.saved(1, self);
        call(rt, ctx, 0x08A75F54u, {self + 0x8u, other});
    }
    tail_call(ctx, 0x08AA6404u, {other, self + 0x14u});
}

// The same as 0x08A61780: constructs the base at self+8 from `other`, then tail-calls 0x08AA6404(other, self+0x14).
void func_08A617C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved prologue(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        KeptRegisters_r20 kept(ctx);
        kept.saved(0, other);
        kept.saved(1, self);
        call(rt, ctx, 0x08A75F54u, {self + 0x8u, other});
    }
    tail_call(ctx, 0x08AA6404u, {other, self + 0x14u});
}

} // namespace st_08A61780
} // namespace gt::game

GT_DECOMP(0x08A61780u, gt::game::st_08A61780::func_08A61780, gt::ReturnKind::Word);
GT_DECOMP(0x08A617C4u, gt::game::st_08A61780::func_08A617C4, gt::ReturnKind::Word);
