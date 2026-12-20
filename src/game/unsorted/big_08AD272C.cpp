// Big function 0x08AD272C (a0 = the pool manager): its shutdown.
//
// Under the lock at +0x40B0 (0x08B344E0, the lw-mutex lock): the manager's sync object at +0x29C is notified
// through 0x08AD5EC8, every pooled node on the live chain (the head index is the halfword at +0x2A4, nodes of 0x7C
// bytes from +0x2B0 chained by the halfword at +6) is released with 0x08AD22D4, and 0x08AD5ED0 ends the
// notification. The lock is dropped (0x08B3457C, then 0x08B28DC4 deletes it). The 128 in-place objects of the pool
// (the last at +0x3E0C - 0x7C) are destroyed from the top down through their virtual slot 0, and the listener at
// +0x2A0 (a1 = the object at +0x29C) is released through its virtual slot 0 before both words are cleared.
// v0 is the last call's, as the original's epilogue leaves it. 0x08AD2E04 is the same code.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AD272C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kDelete = 0x08B28DC4u;
constexpr u32 kSyncBegin = 0x08AD5EC8u;
constexpr u32 kSyncEnd = 0x08AD5ED0u;
constexpr u32 kReleaseNode = 0x08AD22D4u;
constexpr u32 kNodeSize = 0x7Cu;
constexpr u32 kPoolObjects = 0x80u;

} // namespace

void func_08AD272C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x40B0u;
    const u32 sync = self + 0x29Cu;
    const u32 pool = self + 0x2A4u;
    GuestFrame frame(ctx, 0x20u);
    (void)frame;

    (void)call_set(rt, ctx, kLock, {lock});
    (void)call_set(rt, ctx, kSyncBegin, {word(rt, sync)});
    const s32 head = static_cast<std::int16_t>(rt.memory().load16(pool));
    if (head >= 0) {
        u32 node = pool + static_cast<u32>(head) * kNodeSize + 0xCu;
        while (node != 0u) {
            (void)call_set(rt, ctx, kReleaseNode, {self, node});
            const s32 next = static_cast<std::int16_t>(rt.memory().load16(node + 6u));
            node = pool + static_cast<u32>(next) * kNodeSize + 0xCu;
            if (next < 0) break;
        }
    }
    (void)call_set(rt, ctx, kSyncEnd, {word(rt, sync)});
    (void)call_set(rt, ctx, kUnlock, {lock});
    (void)call_set(rt, ctx, kDelete, {lock});

    // The pool's objects (`pool + 0xC` is never null or the end mark), the last one first.
    u32 object = pool + 0x3E0Cu - kNodeSize;
    for (u32 left = kPoolObjects; left != 0u; --left) {
        // `lw v0, 0(s0); lw v1, 0(v0); jalr v1`: v0 holds the vptr and v1 the target, so a callee that never writes
        // v0 (an empty virtual) leaves the vptr in v0.
        const u32 vptr = word(rt, object);
        ctx.gpr[2] = vptr;
        ctx.gpr[3] = word(rt, vptr);
        (void)call_set(rt, ctx, word(rt, vptr), {object});
        object -= kNodeSize;
    }
    const u32 listener = word(rt, sync + 4u);
    if (listener != 0u) {
        (void)call_indirect(rt, ctx, word(rt, word(rt, listener)), {listener, word(rt, sync)});
        put(rt, sync, 0u);
        put(rt, sync + 4u, 0u);
    }
}

} // namespace big_08AD272C
} // namespace gt::game

GT_DECOMP(0x08AD272Cu, gt::game::big_08AD272C::func_08AD272C, gt::ReturnKind::Word);
