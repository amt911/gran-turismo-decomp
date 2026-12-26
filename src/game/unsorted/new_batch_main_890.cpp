// New batch main-890: the "select then assign" wrappers of the 0x08CF6ED8 family (a0 = object, a1 = handle record: the
// first call receives a1 = 0x08CF6ED8 and the tail call the caller's a1), two vtable constructors, one three-argument
// constructor and one float step. Structured C from tools.disasm; every body is 16 instructions, frame 0x10.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_890 {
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

// The two forms of the prologue: s0 only, or s0 and s1.
struct Saved0 {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved0(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved0() { ctx.gpr[16] = s0; }
};
struct Saved1 {
    AllegrexContext &ctx;
    u32 s0, s1;
    explicit Saved1(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]) {}
    ~Saved1() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
};

// lw s0,0(a1)-style wrappers: s0 = a1 and s1 = a0 (in the jal's delay slot), a1 = 0x08CF6ED8 for the first call (a0, a2,
// a3 unchanged), then a0 = s1 / a1 = s0 and the work continues in a tail call to `tail` with the frame popped.
void select_then_tail(Runtime &rt, AllegrexContext &ctx, u32 select, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 handle = ctx.gpr[5];
    {
        Saved1 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = handle;
        ctx.gpr[17] = self;
        call(rt, ctx, select, {self, 0x08CF6ED8u});
    }
    tail_call(ctx, tail, {self, handle});
}

// The constructors of the 0x089767F0 shape: the base's constructor gets (a0, 1), then the vtable at +0x38 and the one at
// +0 receive their tables; v0 holds the +0x38 table, which is the last value the original writes to it.
void vtable_ctor(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable_at_0x38, u32 vtable_at_0) {
    const u32 self = ctx.gpr[4];
    {
        Saved0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, base, {self, 1u});
        ctx.gpr[2] = vtable_at_0x38;
        ctx.gpr[3] = vtable_at_0;
        put(rt, self + 0x38u, vtable_at_0x38);
        put(rt, self + 0x0u, vtable_at_0);
    }
}

// 0x088588AC: same shape as 0x08854804, another assign tail.

// 0x0890F838 (a0, a1 = object, a2 = a3, a3): first call gets a2 = a3 (its copy sits before the jal), then a1 = 0,
// then f12 = 50.0f and the tail call with a0 = a1.

// 0x08974918: the same shape, its own selection helper.

// 0x0897DBDC: the same shape, another assign tail.

// 0x089898DC: the same selection helper, another assign tail.

// 0x08992860: its own selection helper and assign tail.

// 0x08995594: the shared selection helper 0x089948F4, its own assign tail.

// 0x0899AF8C: byte-identical body to 0x0899AF4C.

// 0x0899BAC4: its own selection helper and assign tail.

#undef NEW890
#define NEW890(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_890::name, gt::ReturnKind::kind)

} // namespace
} // namespace new_batch_main_890
} // namespace gt::game
