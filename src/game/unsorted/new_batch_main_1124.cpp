// New batch main-session 1124: 27 functions drafted from tools.disasm (structured C, unverified).
// Skipped (unsure): 08B1CD20 (six stack arguments), 08ADFFF4 (dynamic stack allocation), 08B28ED4 (float argument pair).
// Shape of most of them: allocate a 0x18..0x20 block, let a constructor-like callee fill it, store the block at sp+0, then call
// the consumer with (self, sp). The delay slot of each such jal stores v0 before the call, so the stored value is the allocation.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1124 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Unaligned 16-byte copy (lwl/lwr, swl/swr) of the words at src to dst, after a call(dst, src). v0 = the first word.
void copy16_words_after_call(Runtime &rt, AllegrexContext &ctx, u32 callee) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    call(rt, ctx, callee, {dst, src});
    const u32 w0 = word(rt, src);
    const u32 w1 = word(rt, src + 4u);
    const u32 w2 = word(rt, src + 8u);
    const u32 w3 = word(rt, src + 12u);
    put(rt, dst, w0);
    put(rt, dst + 4u, w1);
    put(rt, dst + 8u, w2);
    put(rt, dst + 12u, w3);
    ctx.gpr[2] = w0;
}

// 16-byte copy by eight halfwords (lhu/sh), after a call(dst, src). v0 = the halfword at src+0xE (loaded first).
void copy16_halves_after_call(Runtime &rt, AllegrexContext &ctx, u32 callee) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    call(rt, ctx, callee, {dst, src});
    std::uint16_t halves[8];
    for (u32 i = 0; i < 8u; ++i) halves[i] = static_cast<std::uint16_t>(rt.memory().load16(src + 2u * i));
    for (u32 i = 0; i < 8u; ++i) rt.memory().store16(dst + 2u * i, halves[i]);
    ctx.gpr[2] = halves[7];
}

} // namespace

// 0x08A7C9E8 (a0 = self, a1, a2): three locals on the stack, four callees, v0 = the last callee's.

// 0x08B28ACC and 0x08B28B44 (a0 = object, a1, a2, a3, t0): call 0x08B27250 on the object, set the vtable 0x08CD9678
// and zero +0xA4, then tail-call 0x08B28AA4 with (object, a1, a2, a3, t0). The fifth argument travels in t0.


// 0x08B245FC (a0 = dst, a1 = src): call 0x08B344E0 on src+0x1C; lo = word(src+0x10) + word(src+8) * word(src+0x14);
// r = 0x08B24AE8(src); dst[4] = r, dst[0] = lo; call 0x08B3457C on src+0x1C; returns dst.

} // namespace new_batch_main_1124
} // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1124::name, gt::ReturnKind::kind)
