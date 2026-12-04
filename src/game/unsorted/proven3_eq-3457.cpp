// New batch main-3457 (draft for formal proof). Structured C from tools.disasm: named locals, G[n] only at the call boundary,
// v0 as the asm on every exit. Callee-clobbered argument registers are read from ctx at the call, as the asm does.
// Skipped (not drafted): 0x08ADFFF4 (variable-size alloca frame), 0x089C5000 (float result in f0), 0x08B6250C (a0 left by a
// callee is passed to the next call), 0x089A4070 (float argument in f12), 0x08804028 (global-address ambiguity).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3457_p3 {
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

// 0x088FEA18: resets the record at a0+0x10 and a0+0xB, then, when the object at a0+4 is set, calls its vtable slot 0 and clears the pair.
void func_088FEA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {self + 0x10u});
    rt.memory().store8(self + 0xBu, static_cast<std::uint8_t>(0));
    call(rt, ctx, 0x088FE6BCu, {self});
    call(rt, ctx, 0x088FE308u, {self});
    call(rt, ctx, 0x08B3457Cu, {self + 0x10u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x10u});
    const u32 obj = word(rt, self + 4u);
    ctx.gpr[3] = obj;
    if (obj != 0u) {
        const u32 vtable = word(rt, obj);
        ctx.gpr[3] = vtable;
        const u32 fn = word(rt, vtable);
        call(rt, ctx, fn, {obj, word(rt, self)});
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    }
}

// 0x08860484: sets the busy byte at *a0+0x3FDB, calls 0x08860080, then 0x088D7DFC with the object's field at +0x5AC and a3 = *a0 + 0x3E7C,
// clears the busy byte again and leaves *a0 in v1.

// 0x08B245FC: sets *a0 = 64-bit-low sum of a1+0x10 and a1+8*a1+0x14 (mult-add, low word), calls 0x08B24AE8 for the high word; v0 = a0.

// 0x088E5750: calls the vtable slot 0x38 of *(*a0); when true and the record at **a0 has its flag set, returns 0 for the
// range test (v1 = the field at +0x548 when read), else 1.

// 0x08AB47A0: writes the vtable 0x08CD4A58 to *a0; when the object at a0+0x24 is not 0x08D74FD0 it runs 0x08B60804 and, if that
// is <= 0, 0x08B8542C; then calls 0x08B1E9F0 (a0+0x14) and tail-returns the result of 0x08A780B0 (a0).

// 0x08B2D234: calls 0x08B34D40(a0+0x58), sums (end - node - 0x10) over the 16 list heads at a0+0x10+4k and each node chain,
// calls 0x08B34D80(a0+0x58), v0 = the sum.

// 0x08B242AC: calls 0x08B344E0(a0+0x1C); when a1 != 0 calls 0x08B24A8C(a0, a1); calls 0x08B3457C(a0+0x1C); when *(a0+0xC) != 0
// tail-calls 0x08B28C74(a0+0x44).
void func_08B242AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 lock = self + 0x1Cu;
        call(rt, ctx, 0x08B344E0u, {lock});
        if (a1 != 0u) call(rt, ctx, 0x08B24A8Cu, {self, a1});
        const u32 next = word(rt, self + 0xCu);
        call(rt, ctx, 0x08B3457Cu, {lock});
        tail = next != 0u;
    }
    if (tail) tail_call(ctx, 0x08B28C74u, {self + 0x44u});
}

// 0x08BB1B9C: copies the (a2 - a1) & ~3 bytes of the buffer tail: calls 0x08B79BAC(a1, a2, n), then 0x08BB1B8C(n + a1, *(a0+4), sp)
// and *(a0+4) -= the byte count; v0 = a1.
void func_08BB1B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 count = (a2 - a1) & ~3u;
    const u32 n = word(rt, self + 4u) - a2;
    call(rt, ctx, 0x08B79BACu, {a1, a2, n});
    const u32 remaining = word(rt, self + 4u);
    call(rt, ctx, 0x08BB1B8Cu, {n + a1, remaining, ctx.gpr[29]});
    put(rt, self + 4u, word(rt, self + 4u) - count);
    ctx.gpr[2] = a1;
}

// 0x08BB1C2C: the same as 0x08BB1B9C with 0x08BB1C1C as its second callee.
void func_08BB1C2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 count = (a2 - a1) & ~3u;
    const u32 n = word(rt, self + 4u) - a2;
    call(rt, ctx, 0x08B79BACu, {a1, a2, n});
    const u32 remaining = word(rt, self + 4u);
    call(rt, ctx, 0x08BB1C1Cu, {n + a1, remaining, ctx.gpr[29]});
    put(rt, self + 4u, word(rt, self + 4u) - count);
    ctx.gpr[2] = a1;
}

// 0x088E6C00: calls 0x08B344E0(*a0+0xEC), then the vtable slot 0x50 of **a0 with a1; v0 = 1 when the answer has byte+4 and byte+6
// set, else 0. Finally calls 0x08B3457C(*a0+0xEC).
void func_088E6C00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {word(rt, self) + 0xECu});
    const u32 obj = word(rt, self);
    const u32 fn = word(rt, word(rt, obj) + 0x50u);
    const u32 answer = call(rt, ctx, fn, {obj, a1});
    u32 flag = 0u;
    if (answer != 0u && rt.memory().load8(answer + 0x4u) != 0u && rt.memory().load8(answer + 0x6u) != 0u) flag = 1u;
    call(rt, ctx, 0x08B3457Cu, {word(rt, self) + 0xECu});
    ctx.gpr[2] = flag;
}

// 0x088E6C80: the same first half as 0x088E6C00; v0 = 1 when the answer has byte+6 set, else 0.
void func_088E6C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {word(rt, self) + 0xECu});
    const u32 obj = word(rt, self);
    const u32 fn = word(rt, word(rt, obj) + 0x50u);
    const u32 answer = call(rt, ctx, fn, {obj, a1});
    u32 flag = 0u;
    if (answer != 0u && rt.memory().load8(answer + 0x6u) != 0u) flag = 1u;
    call(rt, ctx, 0x08B3457Cu, {word(rt, self) + 0xECu});
    ctx.gpr[2] = flag;
}

// 0x089F14D0: allocates 0x2C bytes (align 4) with 0x08A5BC20, runs 0x089F12C4(block, a1, a2, a3) and passes the result in the
// stack slot to 0x089FDAB0(a0, sp).

// 0x08B9688C: for each word p from a0 up to a1 (exclusive, step 4): v = *p, if v-0xC is not 0x08D75298 and 0x08B60804(v-4, -1) is
// <= 0, calls 0x08B93554(v-0xC, sp). v0 = the last v read.

// 0x08B09824: calls 0x08B344E0(0x08D473E8), 0x08B09394(*a0), 0x08B3177C(*a0+0x120); when *(*a0+0x110) is set calls its vtable
// slot 0x20 on it; when *a0's byte 0x11C is set calls 0x08B093D4(a0). Tail-calls 0x08B3457C(0x08D473E8).

// 0x089D6070: calls 0x089D5DF4(sp) (a pair of words at sp); with the first word as a pointer, calls 0x08A85B1C(sp+4, word(s0+0x2C) & 0xF),
// 0x08A5BAD8(a0, word(sp+4)) when a0 != sp+4, then 0x08A5B9EC(sp+4) and 0x08A5B9EC(sp).
void func_089D6070(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    const u32 pair = sp + 4u;
    call(rt, ctx, 0x089D5DF4u, {sp});
    const u32 s0 = word(rt, sp);
    if (s0 == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6E2Cu});
    const u32 mask = word(rt, s0 + 0x2Cu) & 0xFu;
    call(rt, ctx, 0x08A85B1Cu, {pair, mask});
    if (self != pair) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, pair)});
    call(rt, ctx, 0x08A5B9ECu, {pair});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}
} // namespace
} // namespace new_batch_main_3457_p3
} // namespace gt::game

#define NEW_MAIN_3457(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3457_p3::name, gt::ReturnKind::kind)
NEW_MAIN_3457(0x088FEA18u, func_088FEA18, Word);
NEW_MAIN_3457(0x08B242ACu, func_08B242AC, Word);
NEW_MAIN_3457(0x08BB1B9Cu, func_08BB1B9C, Word);
NEW_MAIN_3457(0x08BB1C2Cu, func_08BB1C2C, Word);
NEW_MAIN_3457(0x088E6C00u, func_088E6C00, Word);
NEW_MAIN_3457(0x088E6C80u, func_088E6C80, Word);
NEW_MAIN_3457(0x089D6070u, func_089D6070, Word);
