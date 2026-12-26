// New batch main-1114 (draft, unverified). Structured C from tools.disasm: constructors that call a base constructor and
// then store a vtable, pointer-out wrappers (store a half/byte of the callee's result), stack-copy callers and tail calls.
// Synthetic input shapes: gt-ops/shapes/shapes_main1114.txt. Before registering: the four audits and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1114 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Constructor shape: base(this, kind, a1) first, then *this = vtable and v0 = vtable.
void base_then_vtable(Runtime &rt, AllegrexContext &ctx, u32 base, u32 kind, u32 vtable) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    call(rt, ctx, base, {self, kind, arg});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}

// 0x08AA646C / 0x08AA64A4: v0 = a0; the half-word result of callee(a0, a1) is stored at a1.
void call_store_half(Runtime &rt, AllegrexContext &ctx, u32 callee) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 result = call(rt, ctx, callee, {self, out});
    rt.memory().store16(out, static_cast<std::uint16_t>(result));
    ctx.gpr[2] = self;
}

// 0x08AA6500 / 0x08AA6538 / 0x08AA6570: v0 = a0; the byte result of callee(a0, a1) is stored at a1.
void call_store_byte(Runtime &rt, AllegrexContext &ctx, u32 callee) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 result = call(rt, ctx, callee, {self, out});
    rt.memory().store8(out, static_cast<std::uint8_t>(result));
    ctx.gpr[2] = self;
}

// The call-then-tail-call shape: callee(a0, a1) first, then tail_call(a0, a1) after the frame is popped.
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 callee, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, callee, {self, arg});
    }
    tail_call(ctx, tail, {self, arg});
}

} // namespace
} // namespace new_batch_main_1114
} // namespace gt::game

#define NEW1114(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1114::name, gt::ReturnKind::kind)

namespace gt::game::new_batch_main_1114 {
namespace {

// 0x08AC1164: t1 is a byte (a5); the 8-byte value at t0 (a4) is copied to the frame, a4 = frame.

// 0x08B0FBC8: t0 is a byte (a4); the 8-byte value at a3 is copied to +8 / +0xC, a3 = frame.

// 0x08ABCEF0: base 0x08ABD2E4(this); vtable at this, byte +0x84 = 0, the global at 0x08CFFAAC = this.
// v0 is the lui base of that global store: the address minus the store offset.

// 0x08ADDB6C: result of 0x08AEB82C(0x08D40644 as left by 0x08AD8C5C(0x08D40644, 0)) after the call to 0x08AEB808.

// 0x08AE2580: the same as 0x08ADDB6C with the object at 0x08D40688.

} // namespace
} // namespace gt::game::new_batch_main_1114

