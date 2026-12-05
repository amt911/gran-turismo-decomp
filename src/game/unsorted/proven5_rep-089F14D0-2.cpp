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
namespace new_batch_main_3457_p5 {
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

// 0x08BB1B9C: copies the (a2 - a1) & ~3 bytes of the buffer tail: calls 0x08B79BAC(a1, a2, n), then 0x08BB1B8C(n + a1, *(a0+4), sp)
// and *(a0+4) -= the byte count; v0 = a1.

// 0x08BB1C2C: the same as 0x08BB1B9C with 0x08BB1C1C as its second callee.

// 0x088E6C00: calls 0x08B344E0(*a0+0xEC), then the vtable slot 0x50 of **a0 with a1; v0 = 1 when the answer has byte+4 and byte+6
// set, else 0. Finally calls 0x08B3457C(*a0+0xEC).

// 0x088E6C80: the same first half as 0x088E6C00; v0 = 1 when the answer has byte+6 set, else 0.

// 0x089F14D0: allocates 0x2C bytes (align 4) with 0x08A5BC20, runs 0x089F12C4(block, a1, a2, a3) and passes the block in the
// stack slot to 0x089FDAB0(a0, sp).
void func_089F14D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    // Prologue spills, before the first call, as the original stores them: s0 at +0x10, s1 +0x14,
    // s2 +0x18, s3 +0x1C, s4 +0x20, ra +0x24 (the caller's values at entry).
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x20u), ctx.gpr[20]);
    put(rt, frame.at(0x24u), ctx.gpr[31]);
    // s-registers hold the arguments across the calls (callees spill them).
    ctx.gpr[20] = first;
    ctx.gpr[17] = a1;
    ctx.gpr[19] = a3;
    ctx.gpr[18] = a2;
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    ctx.gpr[16] = block;
    call(rt, ctx, 0x089F12C4u, {block, a1, a2, a3});
    put(rt, ctx.gpr[29], ctx.gpr[16]);
    call(rt, ctx, 0x089FDAB0u, {first, ctx.gpr[29]});
    ctx.gpr[31] = word(rt, frame.at(0x24u));
    ctx.gpr[20] = word(rt, frame.at(0x20u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}

// 0x08B9688C: for each word p from a0 up to a1 (exclusive, step 4): v = *p, if v-0xC is not 0x08D75298 and 0x08B60804(v-4, -1) is
// <= 0, calls 0x08B93554(v-0xC, sp). v0 = the last v read.

// 0x08B09824: calls 0x08B344E0(0x08D473E8), 0x08B09394(*a0), 0x08B3177C(*a0+0x120); when *(*a0+0x110) is set calls its vtable
// slot 0x20 on it; when *a0's byte 0x11C is set calls 0x08B093D4(a0). Tail-calls 0x08B3457C(0x08D473E8).

// 0x089D6070: calls 0x089D5DF4(sp) (a pair of words at sp); with the first word as a pointer, calls 0x08A85B1C(sp+4, word(s0+0x2C) & 0xF),
// 0x08A5BAD8(a0, word(sp+4)) when a0 != sp+4, then 0x08A5B9EC(sp+4) and 0x08A5B9EC(sp).
} // namespace
} // namespace new_batch_main_3457_p5
} // namespace gt::game

#define NEW_MAIN_3457(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3457_p5::name, gt::ReturnKind::kind)
NEW_MAIN_3457(0x089F14D0u, func_089F14D0, Word);
