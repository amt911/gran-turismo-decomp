// New batch main-3462 (proof batch: no game route reaches these; tools.equiv proves each against its asm for every input).
// Structured C from tools.disasm. Functions skipped on purpose: ll/sc refcounts (0x088886F0, 0x0886A3A4), callee v1 returns
// (0x08B40F28, 0x0885EAFC), floating point (0x08987C7C, 0x08AE16EC, 0x08AE1498, 0x089A8F34), a setjmp-like record (0x08B2E620).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3462_p5 {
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

// 0x0886C3A4 (168 B): two calls on a0's block (the second gets the first's sp+4 out word), then a compare against 0x08D75298
// (the list head) with a release call; returns the word at +0x14 of the second result, or 0 when it is the object at +0x1F8.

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
void func_0886E6F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBF770u);
        for (u32 i = 0; i < 3u; ++i) call(rt, ctx, 0x0886A8B8u, {self, i, 0u});
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        call(rt, ctx, 0x0886AA0Cu, {self, 6u});
        const u32 obj = word(rt, self + 0x70u + 4u);
        if (obj != 0u) {
            call(rt, ctx, word(rt, word(rt, obj)), {obj, word(rt, self + 0x70u)});
            put(rt, self + 0x70u + 4u, 0u);
            put(rt, self + 0x70u, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {self});
}

// 0x0887FB30 (180 B): stores two vtables, five calls (a1 = 5, 2, 4, 6, 3), a virtual release of the member at +0x78, the final
// vtable, and a tail call with a0 = this.

// 0x088E5AE8 (180 B): two calls on this, an optional call into the member at +0xA4, an optional virtual call on the pointer at
// +4, then a tail call through the vtable of *this (+4); v0 = 0 when *this is null.
void func_088E5AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    u32 obj = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088E59A0u, {self});
        call(rt, ctx, 0x088E57CCu, {self});
        if (word(rt, word(rt, self) + 0xA4u) != 0u) {
            call(rt, ctx, 0x08B2E2B8u, {0x4E20u});
            const u32 inner = word(rt, word(rt, self) + 0xA4u);
            if (inner != 0u) call(rt, ctx, word(rt, word(rt, inner) + 0x2Cu), {inner});
            put(rt, word(rt, self) + 0xA4u, 0u);
        }
        const u32 b = word(rt, self + 4u);
        if (b != 0u) call(rt, ctx, word(rt, word(rt, b) + 4u), {b});
        obj = word(rt, self);
        if (obj != 0u) {
            tail = true;
            target = word(rt, word(rt, obj) + 4u);
        }
    }
    if (tail) {
        tail_call(ctx, target, {obj});
        return;
    }
    ctx.gpr[2] = 0u;
}

// 0x08A99AB4 (176 B): vtable store, a call on this and a1, then a length (rounded down to 4) from the slot, a call that yields a
// block, a call into 0x08C2DC4C with that block, and a flag byte cleared on this.

// 0x08A9C594 (188 B): a call on this+0x4C, a call on the member at +0x78 (a constant when it is null), a call with sp, then either
// a call on the block at +0x14 or a counter update; the last call is on this+0x4C and its result is v0.
void func_08A9C594(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 s2 = self + 0x4Cu;
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    call(rt, ctx, 0x08B344E0u, {s2, a1});
    const u32 field = word(rt, self + 0x78u);
    const u32 s0 = field + 0x14u;
    if (field == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB25E0u});
    call(rt, ctx, 0x08A6D2D4u, {sp, a1});
    const u32 x = word(rt, s0 + 4u);
    const u32 y = word(rt, s0 + 8u);
    if (x == y) {
        call(rt, ctx, 0x08B8A03Cu, {s0, x, sp});
    } else {
        u32 v1 = x;
        if (x != 0u) {
            call(rt, ctx, 0x08A76ABCu, {x, sp, sp});
            v1 = word(rt, s0 + 4u);
        }
        put(rt, s0 + 4u, v1 + 4u);
    }
    call(rt, ctx, 0x08A5B9ECu, {sp});
    call(rt, ctx, 0x08B3457Cu, {s2});
}

// 0x08A6BB28 (192 B): stores into the out block at sp+4..sp+0xC through four calls, then the same member test as 0x0886C3A4
// with a release call; v0 = 0x08D74FD0 when the test skips it.
void func_08A6BB28(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = ctx.gpr[29];
    const u32 s2 = word(rt, holder);
    if (s2 == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB05D8u});
    call(rt, ctx, 0x08B85EB8u, {sp + 4u, a1, sp + 1u});
    call(rt, ctx, 0x08A6D2D4u, {sp + 8u, sp + 4u});
    call(rt, ctx, 0x08A81F80u, {s2, sp + 8u});
    call(rt, ctx, 0x08A5B9ECu, {sp + 8u});
    const u32 v = word(rt, sp + 4u);
    const u32 s0 = v - 0xCu;
    if (s0 == 0x08D74FD0u) {
        ctx.gpr[2] = 0x08D74FD0u;
    } else {
        const u32 r = call(rt, ctx, 0x08B60804u, {v - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r) <= 0) ctx.gpr[2] = call(rt, ctx, 0x08B8542Cu, {s0, sp});
    }
}

// 0x08962520 (192 B): two optional blocks, each with calls on its member at +0x6C / +0x40 and a compare; the second block ends in a
// tail call with its member as a0. v0 is left as the last call set it when the second block is null.
void func_08962520(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    bool tail = false;
    u32 tail_arg = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, holder);
        if (first != 0u) {
            const u32 s1 = first + 0x6Cu;
            call(rt, ctx, 0x08B34888u, {s1});
            const u32 v = call(rt, ctx, 0x08B2D1A8u, {first + 8u});
            if (v != word(rt, first + 0x68u)) call(rt, ctx, 0x08B34B2Cu, {s1});
            call(rt, ctx, 0x08B34B24u, {s1});
        }
        const u32 second = word(rt, holder + 8u);
        if (second != 0u) {
            const u32 s1 = second + 0x40u;
            call(rt, ctx, 0x08B34888u, {s1});
            const u32 v = call(rt, ctx, 0x08BE3B38u, {second + 8u, 0x80u});
            if (v != word(rt, second + 0x3Cu)) call(rt, ctx, 0x08B34B2Cu, {s1});
            tail = true;
            tail_arg = s1;
        }
    }
    if (tail) tail_call(ctx, 0x08B34B24u, {tail_arg});
}

} // namespace
} // namespace new_batch_main_3462_p5
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3462_p5::name, gt::ReturnKind::kind)
NEWM(0x0886E6F8u, func_0886E6F8, Word);
NEWM(0x088E5AE8u, func_088E5AE8, Word);
NEWM(0x08A9C594u, func_08A9C594, Word);
NEWM(0x08A6BB28u, func_08A6BB28, Word);
NEWM(0x08962520u, func_08962520, Word);
