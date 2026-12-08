// Main-session batch 3585 (draft, verified by proof: no route reaches these). Structured C from tools.disasm: delay slots
// run before their call/branch, v0/v1 follow the original on every exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3585_p15 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of the callee are what the next instruction sees, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 half(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put_half(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }

// 0x08A09824 (a0 = self, f12 = position, clamped to [0, 1]): inserts the position into the knot vector at self+0xE8,
// builds a temporary vector of rows * (knots + 1) 16-byte entries with the matching row duplicated, and assigns it to
// the vector at self+0x100.

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
// v0 = the last rank seen (-1 when nothing was built).

// Copy of the 0x3C-byte record the two name lookups fill: three 16-byte blocks, then three words in `tail` order.
void copy_record(Runtime &rt, u32 destination, u32 source, const u32 (&tail)[3]) {
    for (u32 block = 0u; block < 0x30u; block += 0x10u) {
        const u32 a = word(rt, source + block);
        const u32 b = word(rt, source + block + 4u);
        const u32 c = word(rt, source + block + 8u);
        const u32 d = word(rt, source + block + 0xCu);
        put(rt, destination + block, a);
        put(rt, destination + block + 4u, b);
        put(rt, destination + block + 8u, c);
        put(rt, destination + block + 0xCu, d);
    }
    u32 values[3];
    for (u32 i = 0u; i < 3u; ++i) values[i] = word(rt, source + 0x30u + tail[i]);
    for (u32 i = 0u; i < 3u; ++i) put(rt, destination + 0x30u + tail[i], values[i]);
}

// 0x08AD0C9C (a0 = self, a1 = array of 8 name pointers): sizes every named resource, loads them (through a temporary
// area when memory allows) and creates one object per loaded name at self+0x74+4*i. Ends in the unlock tail call.

// 0x08B3177C (a0 = self): while the field at +0xC is not negative, either restarts (state 8) when the stored 64-bit
// time is stale / more than 10 s away, or goes on with the update at 0x08B31600.
void func_08B3177C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, self + 0xCu);
    ctx.gpr[2] = state;
    if (static_cast<s32>(state) < 0) return;
    const u32 pending = rt.memory().load8(self + 8u);
    ctx.gpr[2] = pending;
    const u32 lock = self + 0x8FCu;
    if (pending != 0u) {
        rt.memory().store8(self + 8u, 0u);
        tail_call(ctx, 0x08B3027Cu, {self});
        return;
    }
    call(rt, ctx, 0x08B344E0u, {lock});
    bool expired = false;
    if (rt.memory().load8(self + 5u) == 0u && static_cast<s32>(word(rt, self + 0x12A8u)) < 0) {
        const u32 low = call(rt, ctx, 0x08B2E05Cu, {});
        const s32 high = static_cast<s32>(ctx.gpr[3]);
        const s32 limit_high = static_cast<s32>(word(rt, self + 0x12B4u));
        if (limit_high < high) {
            expired = true;
        } else if (limit_high == high) {
            expired = word(rt, self + 0x12B0u) < low;
        }
    }
    bool restart = expired;
    call(rt, ctx, 0x08B3457Cu, {lock});
    if (!expired) {
        ctx.gpr[2] = self + 0x10000u;
        const u32 timed = rt.memory().load8(self + 0x9648u);
        ctx.gpr[3] = timed;
        if (timed != 0u) {
            const u32 now_low = call(rt, ctx, 0x08B2E05Cu, {});
            const u32 now_high = ctx.gpr[3];
            const u32 start_low = word(rt, self + 0x9640u);
            const u32 start_high = word(rt, self + 0x9644u);
            u32 low = now_low - start_low;
            const u32 borrow = now_low < low ? 1u : 0u;
            u32 high = now_high - start_high - borrow;
            const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
            low ^= sign;
            high ^= sign;
            const u32 magnitude_low = low - sign;
            const u32 carry = low < magnitude_low ? 1u : 0u;
            const s32 magnitude_high = static_cast<s32>(high - sign - carry);
            ctx.gpr[2] = sign;
            if (magnitude_high > 0) {
                restart = true;
            } else if (magnitude_high == 0) {
                const u32 over = 0x00989680u < magnitude_low ? 1u : 0u;
                ctx.gpr[2] = over;
                restart = over != 0u;
            }
        }
    }
    if (restart) {
        call(rt, ctx, 0x08B2F70Cu, {self, 8u});
        tail_call(ctx, 0x08B3027Cu, {self});
        return;
    }
    tail_call(ctx, 0x08B31600u, {self});
}

} // namespace
} // namespace new_batch_main_3585_p15
} // namespace gt::game

#define NEW3585(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3585_p15::name, gt::ReturnKind::kind)
NEW3585(0x08B3177Cu, func_08B3177C, Word);
