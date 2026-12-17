// Main-session batch 3465 (draft for the equivalence proof, tools.equiv). Structured C from tools.disasm.
// Skipped: 08875234 (ll/sc refcount loop over a vtable list), 08A5FFE8 (float arguments and conversions).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3465_p27 {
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

// A jal whose callee's v0, v1 and f0 are all used afterwards.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The vtable slot of object `object` at `offset`: word(word(object) + offset).
u32 vslot(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// cvt.w.s (truncate) with the PSP's saturation.
s32 trunc_s32(float f) {
    if (std::isnan(f) || f >= 2147483648.0f) return 0x7FFFFFFF;
    if (f < -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(f);
}

// 089202E4: float result (f0). A flag word at 0x08CF28A0 decides the final zeroing; v0 is the flag's high half.

// 08C2A304: pointer-to-member call (odd word = vtable slot) through a0, then a second one on its result.

// 08B95C50: lazily built static pair of list nodes; returns the address of the second slot.

// 08A7E4F0 and 08A7E5E8 are the same code at two addresses: construct the node from the source node.
void shared_copy_body(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    call(rt, ctx, 0x08A782D8u, {self, src});
    put(rt, self, 0x08CB6DA8u);
    const u32 counter = 0x08CFF05Cu;
    const u32 old = word(rt, counter);
    put(rt, counter, old + 1u);
    put(rt, self + 0x14u, old);
    call(rt, ctx, 0x08A6972Cu, {self + 0x18u, src + 0x18u, old});
    const u32 a0v = word(rt, src + 0x1Cu);
    put(rt, self + 0x1Cu, a0v);
    if (a0v != 0u) call(rt, ctx, 0x08A5BA08u, {a0v});
    const u32 s0 = self + 0x20u;
    const u32 s2b = src + 0x20u;
    put(rt, s0 + 8u, 0u);
    const u32 a2v = self + 0x24u;
    const u32 a1v = word(rt, s2b + 8u);
    put(rt, s0 + 0x14u, 0u);
    put(rt, s0 + 4u, 0u);
    put(rt, s0 + 0xCu, a2v);
    put(rt, s0 + 0x10u, a2v);
    if (a1v != 0u) {
        const u32 r = call(rt, ctx, 0x08C27F70u, {s0});
        put(rt, self + 0x28u, r);
        u32 node = r;
        for (;;) {
            const u32 nxt = word(rt, node + 8u);
            if (nxt == 0u) break;
            node = nxt;
        }
        put(rt, self + 0x2Cu, node);
        u32 n = word(rt, self + 0x28u);
        for (;;) {
            const u32 nxt = word(rt, n + 0xCu);
            if (nxt == 0u) break;
            n = nxt;
        }
        put(rt, s0 + 0x10u, n);
        const u32 tail = word(rt, s2b + 0x14u);
        put(rt, s0 + 0x14u, tail);
        ctx.gpr[2] = tail;
    }
}


// 08BEC948: as 08C2A304, first call through t0 returns the object, the result is a float pair printed through a helper.

// 089DCD6C: fills four floats with 1.0 in the stack, then runs over the object's slot table (count from its bounds).

// 08BFAD84: two list operations through a0, then a virtual call on the object at +0x1C; v0 is that call's result.

// 0892A698: sets up a range of 16-byte elements from a list header and calls the element helpers.

// 08A8C72C: walks the list at +0x34 and, per element, calls two helpers; then frees the tail node's block.
void func_08A8C72C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 sp = ctx.gpr[29];
    const u32 s5 = self + 0x34u;
    const u32 list = word(rt, s5 + 4u) + 0xCu;
    u32 i = 0u;
    u32 slot = 0u;
    // v0/v1 are kept as the original leaves them before each call: some callees pass them through untouched.
    for (;;) {
        const u32 begin = word(rt, list);
        const u32 end = word(rt, list + 4u);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        slot = begin + (i << 2);
        ctx.gpr[2] = i < count ? 1u : 0u;
        ctx.gpr[3] = begin;
        if (!(i < count)) break;
        const u32 element = word(rt, slot);
        const u32 made = call_full(rt, ctx, 0x08A65A54u, {arg, slot}).v0;
        call_full(rt, ctx, 0x08A8C5D0u, {self, element, made});
        ++i;
    }
    const u32 obj = word(rt, s5 + 4u);
    call_full(rt, ctx, 0x08B5C094u, {obj, slot});
    const u32 vec = obj + 0xCu;
    call_full(rt, ctx, 0x08C2AA40u, {word(rt, obj + 0xCu), word(rt, vec + 4u), sp});
    const u32 capacity_end = word(rt, vec + 8u);
    const u32 data = word(rt, obj + 0xCu);
    const u32 capacity = static_cast<u32>(static_cast<s32>(capacity_end - data) >> 2);
    ctx.gpr[2] = capacity;
    if (data != 0u) call_full(rt, ctx, 0x08A5BC54u, {data, capacity << 2, 4u});
    call_full(rt, ctx, 0x08A69D68u, {obj + 8u});
    call_full(rt, ctx, 0x08A5BC54u, {obj, 0x18u, 4u});
}

// 089E67FC: destructor-shaped: resets the vtable, releases the tail chain and the members, then the base.

// 08BCFEF8: takes a reference on the owner, calls the member through its offset, then drops the owner's references.

// 08A26F3C: updates the object's cached value at +0x34 (a float scaled to an int, clamped to 999999) and calls its helpers.

} // namespace
} // namespace new_batch_main_3465_p27
} // namespace gt::game

#define NEWMAIN3465(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3465_p27::name, gt::ReturnKind::kind)

NEWMAIN3465(0x08A8C72Cu, func_08A8C72C, Word);
