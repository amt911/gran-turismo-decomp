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
namespace new_batch_main_3465_p15 {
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

// 089DCD6C: resizes the active vector of 16-byte elements (bit 9 of +0x140 picks it) to `want` elements, then
// copies `want` elements from the source array into it.
void func_089DCD6C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 want = ctx.gpr[6];
    const u32 sp = ctx.gpr[29];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    ctx.gpr[19] = self;
    ctx.gpr[18] = want;
    ctx.fpr[0] = 1.0f;
    const u32 bit = (word(rt, self + 0x140u) >> 9) & 1u;
    put_float(rt, sp, 1.0f);
    const u32 offset = 0x110u + 12u * bit;
    put_float(rt, sp + 0xCu, 1.0f);
    const u32 vector = self + offset + 0xCu;
    put_float(rt, sp + 8u, 1.0f);
    put_float(rt, sp + 4u, 1.0f);
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    const bool shrink = want < count;
    ctx.gpr[16] = source;
    ctx.gpr[2] = count;
    ctx.gpr[3] = shrink ? 1u : 0u;
    if (shrink) {
        call_full(rt, ctx, 0x08C06570u, {vector, begin + (want << 4), end, begin});
    } else {
        call_full(rt, ctx, 0x08C0729Cu, {vector, end, want - count, sp});
    }
    if (want != 0u) {
        ctx.gpr[17] = 0u;
        do {
            const u32 active = (word(rt, self + 0x140u) >> 9) & 1u;
            const u32 element_offset = ctx.gpr[17] << 4;
            const u32 from = ctx.gpr[16];
            ctx.gpr[3] = active << 2;
            ctx.gpr[2] = 12u * active + self;
            const u32 data = word(rt, ctx.gpr[2] + 0x11Cu);
            ++ctx.gpr[17];
            ctx.gpr[16] += 0x10u;
            call_full(rt, ctx, 0x089641C4u, {element_offset + data, from, element_offset});
        } while (ctx.gpr[17] != want);
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
}

// 08BFAD84: two list operations through a0, then a virtual call on the object at +0x1C; v0 is that call's result.

// 0892A698: sets up a range of 16-byte elements from a list header and calls the element helpers.

// 08A8C72C: walks the list at +0x34 and, per element, calls two helpers; then frees the tail node's block.

// 089E67FC: destructor-shaped: resets the vtable, releases the tail chain and the members, then the base.

// 08BCFEF8: takes a reference on the owner, calls the member through its offset, then drops the owner's references.

// 08A26F3C: updates the object's cached value at +0x34 (a float scaled to an int, clamped to 999999) and calls its helpers.

} // namespace
} // namespace new_batch_main_3465_p15
} // namespace gt::game

#define NEWMAIN3465(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3465_p15::name, gt::ReturnKind::kind)

NEWMAIN3465(0x089DCD6Cu, func_089DCD6C, Word);
