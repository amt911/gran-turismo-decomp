// New batch main-3462 (proof batch: no game route reaches these; tools.equiv proves each against its asm for every input).
// Structured C from tools.disasm. Functions skipped on purpose: ll/sc refcounts (0x088886F0, 0x0886A3A4), callee v1 returns
// (0x08B40F28, 0x0885EAFC), floating point (0x08987C7C, 0x08AE16EC, 0x08AE1498, 0x089A8F34), a setjmp-like record (0x08B2E620).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3462_p3 {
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

// 0x08B0FE5C (164 B): copies the 8-byte record at a2 to a local buffer, calls 0x08B0F570 on it, then copies the 0x3C bytes
// at sp+0x10 to a0's block. v0 = a0, v1 = the last word loaded.
void func_08B0FE5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    ctx.gpr[7] &= 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 sp = ctx.gpr[29];
    const u32 source_lo = word(rt, source);
    const u32 source_hi = word(rt, source + 4u);
    put(rt, sp + 4u, source_hi);
    put(rt, sp, source_lo);
    put(rt, sp + 8u, 0u);
    put(rt, sp + 0xCu, 0u);
    call(rt, ctx, 0x08B0F570u, {sp + 0x10u, ctx.gpr[5], sp, ctx.gpr[7]});
    u32 src = sp + 0x10u;
    const u32 end = sp + 0x40u;
    u32 out = dest;
    while (src != end) {
        const u32 w0 = word(rt, src);
        const u32 w1 = word(rt, src + 4u);
        const u32 w2 = word(rt, src + 8u);
        const u32 w3 = word(rt, src + 0xCu);
        put(rt, out, w0);
        put(rt, out + 4u, w1);
        put(rt, out + 8u, w2);
        put(rt, out + 0xCu, w3);
        src += 0x10u;
        out += 0x10u;
    }
    const u32 t2 = word(rt, src + 8u);
    const u32 t0 = word(rt, src);
    const u32 t1 = word(rt, src + 4u);
    put(rt, out + 8u, t2);
    put(rt, out, t0);
    put(rt, out + 4u, t1);
    ctx.gpr[3] = t0;
    ctx.gpr[2] = dest;
}

// 0x0886C3A4 (168 B): two calls on a0's block (the second gets the first's sp+4 out word), then a compare against 0x08D75298
// (the list head) with a release call; returns the word at +0x14 of the second result, or 0 when it is the object at +0x1F8.
void func_0886C3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    u32 s0 = word(rt, self + 4u);
    call(rt, ctx, 0x08B93CD8u, {sp + 4u, a1, sp + 1u, a3});
    s0 += 0x1F4u;
    const u32 s1 = call(rt, ctx, 0x08B93D94u, {s0, sp + 4u});
    const u32 v1 = word(rt, sp + 4u);
    const u32 node = v1 - 0xCu;
    if (node != 0x08D75298u) {
        const u32 r = call(rt, ctx, 0x08B60804u, {v1 - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r) <= 0) call(rt, ctx, 0x08B93554u, {node, sp});
    }
    const u32 check = word(rt, self + 4u) + 0x1F8u;
    u32 result = 0u;
    if (check != s1) result = word(rt, s1 + 0x14u);
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Shared shape of 0x08A90488 and 0x08AAC570 (they differ only in the first call): the slot at a1 holds a pointer; when it is
// non-null, two calls, then either a release (returns 1) or a third call and a final release. Returns v0.
u32 release_chain(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 self, u32 slot, u32 sp) {
    const u32 s0 = word(rt, slot);
    if (s0 == 0u) {
        call(rt, ctx, 0x08A5BAD8u, {self, 0u});
        return 1u;
    }
    const u32 a = call(rt, ctx, first_call, {self, 0u});
    const u32 b = call(rt, ctx, 0x08A76F20u, {s0, a});
    if (b != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
        return 1u;
    }
    call(rt, ctx, 0x08A76AA0u, {sp, a});
    u32 s3 = 0u;
    const u32 v = word(rt, sp);
    if (v != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {self, v});
        s3 = 1u;
    }
    call(rt, ctx, 0x08A5B9ECu, {sp});
    return s3;
}

// 0x08A90488 (172 B): see release_chain.

// 0x08AAC570 (172 B): see release_chain.

// 0x0886E6F8 (176 B): stores the vtable, three calls with a1 = 0..2 and a2 = 0, three calls with a1 = 2, 5, 6, then a release of
// the member at +0x74 and a tail call with a0 = this.

// 0x0887FB30 (180 B): stores two vtables, five calls (a1 = 5, 2, 4, 6, 3), a virtual release of the member at +0x78, the final
// vtable, and a tail call with a0 = this.
void func_0887FB30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC11C8u);
        put(rt, self + 0x70u, 0x08CC1204u);
        call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        call(rt, ctx, 0x0886AA0Cu, {self, 4u});
        call(rt, ctx, 0x0886AA0Cu, {self, 6u});
        call(rt, ctx, 0x0886AA0Cu, {self, 3u});
        const u32 obj = word(rt, self + 0x74u + 4u);
        if (obj != 0u) {
            call(rt, ctx, word(rt, word(rt, obj)), {obj, word(rt, self + 0x70u + 4u)});
            put(rt, self + 0x74u + 4u, 0u);
            put(rt, self + 0x70u + 4u, 0u);
        }
        put(rt, self + 0x70u, 0x08CC1180u);
    }
    tail_call(ctx, 0x0886A858u, {self});
}

// 0x088E5AE8 (180 B): two calls on this, an optional call into the member at +0xA4, an optional virtual call on the pointer at
// +4, then a tail call through the vtable of *this (+4); v0 = 0 when *this is null.

// 0x08A99AB4 (176 B): vtable store, a call on this and a1, then a length (rounded down to 4) from the slot, a call that yields a
// block, a call into 0x08C2DC4C with that block, and a flag byte cleared on this.
void func_08A99AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = ctx.gpr[29];
    const u32 s1 = self + 0x14u;
    call(rt, ctx, 0x08A782D8u, {self, slot});
    put(rt, self, 0x08CB7108u);
    const u32 n = (word(rt, slot + 0x18u) - word(rt, slot + 0x14u)) & ~3u;
    put(rt, s1 + 4u, 0u);
    put(rt, s1, 0u);
    put(rt, s1 + 8u, 0u);
    const u32 r = call(rt, ctx, 0x08A5BC20u, {n, 4u});
    const u32 s0 = r + n;
    put(rt, s1, r);
    put(rt, s1 + 4u, r);
    const u32 a = word(rt, slot + 0x14u);
    const u32 b = word(rt, slot + 0x18u);
    put(rt, s1 + 8u, s0);
    const u32 ret = call(rt, ctx, 0x08C2DC4Cu, {a, b, r, sp});
    put(rt, s1 + 4u, ret);
    rt.memory().store8(self + 0x20u, 0u);
    ctx.gpr[2] = ret;
}

// 0x08A9C594 (188 B): a call on this+0x4C, a call on the member at +0x78 (a constant when it is null), a call with sp, then either
// a call on the block at +0x14 or a counter update; the last call is on this+0x4C and its result is v0.

// 0x08A6BB28 (192 B): stores into the out block at sp+4..sp+0xC through four calls, then the same member test as 0x0886C3A4
// with a release call; v0 = 0x08D74FD0 when the test skips it.

// 0x08962520 (192 B): two optional blocks, each with calls on its member at +0x6C / +0x40 and a compare; the second block ends in a
// tail call with its member as a0. v0 is left as the last call set it when the second block is null.

} // namespace
} // namespace new_batch_main_3462_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3462_p3::name, gt::ReturnKind::kind)
NEWM(0x08B0FE5Cu, func_08B0FE5C, Word);
NEWM(0x0886C3A4u, func_0886C3A4, Word);
NEWM(0x0887FB30u, func_0887FB30, Word);
NEWM(0x08A99AB4u, func_08A99AB4, Word);
