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

// 0x08AAC570 (172 B): same shape as release_chain with first call 0x08AAC470, written out here: the final release
// 0x08A5B9EC gets a1 = the word loaded from sp (the asm's delay slot sets a1 = v0 on both paths), which the shared helper
// does not pass.
void func_08AAC570(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = ctx.gpr[29];
    const u32 s0 = word(rt, slot);
    if (s0 == 0u) {
        call(rt, ctx, 0x08A5BAD8u, {self, 0u});
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 a = call(rt, ctx, 0x08AAC470u, {self, 0u});
    const u32 b = call(rt, ctx, 0x08A76F20u, {s0, a});
    if (b != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
        ctx.gpr[2] = 1u;
        return;
    }
    call(rt, ctx, 0x08A76AA0u, {sp, a});
    u32 s3 = 0u;
    const u32 v = word(rt, sp);
    if (v != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {self, v});
        s3 = 1u;
    }
    call(rt, ctx, 0x08A5B9ECu, {sp, v});
    ctx.gpr[2] = s3;
}

// 0x0886E6F8 (176 B): stores the vtable, three calls with a1 = 0..2 and a2 = 0, three calls with a1 = 2, 5, 6, then a release of
// the member at +0x74 and a tail call with a0 = this.

// 0x0887FB30 (180 B): stores two vtables, five calls (a1 = 5, 2, 4, 6, 3), a virtual release of the member at +0x78, the final
// vtable, and a tail call with a0 = this.

// 0x088E5AE8 (180 B): two calls on this, an optional call into the member at +0xA4, an optional virtual call on the pointer at
// +4, then a tail call through the vtable of *this (+4); v0 = 0 when *this is null.

// 0x08A99AB4 (176 B): vtable store, a call on this and a1, then a length (rounded down to 4) from the slot, a call that yields a
// block, a call into 0x08C2DC4C with that block, and a flag byte cleared on this.

// 0x08A9C594 (188 B): a call on this+0x4C, a call on the member at +0x78 (a constant when it is null), a call with sp, then either
// a call on the block at +0x14 or a counter update; the last call is on this+0x4C and its result is v0.

// 0x08A6BB28 (192 B): stores into the out block at sp+4..sp+0xC through four calls, then the same member test as 0x0886C3A4
// with a release call; v0 = 0x08D74FD0 when the test skips it.

// 0x08962520 (192 B): two optional blocks, each with calls on its member at +0x6C / +0x40 and a compare; the second block ends in a
// tail call with its member as a0. v0 is left as the last call set it when the second block is null.

} // namespace
} // namespace new_batch_main_3462_p5
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3462_p5::name, gt::ReturnKind::kind)
NEWM(0x08AAC570u, func_08AAC570, Word);
