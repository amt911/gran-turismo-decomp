// New batch (main session, batch 3472). Structured C from tools.disasm; verified for every input by tools.equiv (no game route reaches these).
// Skipped: 0x08A63C5C (jump through a register table), 0x08862150 (calls 0x05954C, then 0x08866174 reads a0 the callee left),
// 0x089E02C4 (float state and a busy-wait loop).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3472_p13 {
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

// The function at vtable slot `offset` of the object `object`.
u32 vfn(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// ll/sc add of `delta` to the word at `address`; returns the old word (the asm's `addiu` on the ll result).
u32 add_word(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

// --- 0x08BDE18C / 0x08BDE44C / 0x08BDEAD8: copy the records [first, end) to dst (28-byte records: a word, then two
// 12-byte vectors at +4 and +0x10). Each vector is re-allocated with the size of the source range, and filled by a
// copy routine that returns its end pointer. An empty destination (0) is skipped, but the walk still advances.
// Returns dst + 0x1C * count.
void copy_record(Runtime &rt, AllegrexContext &ctx, u32 cur, u32 d, u32 sp) {
    put(rt, d, word(rt, cur));
    const u32 begin1_src = word(rt, cur + 4u);
    const u32 end1_src = word(rt, cur + 8u);
    put(rt, d + 4u, 0u);
    put(rt, d + 8u, 0u);
    put(rt, d + 12u, 0u);
    const s32 half1 = static_cast<s32>(end1_src - begin1_src) >> 1;
    u32 size1 = 0u;
    u32 block1 = 0u;
    if (half1 != 0) {
        size1 = static_cast<u32>(half1) << 1;
        block1 = call(rt, ctx, 0x08B35DA0u, {size1});
    }
    put(rt, d + 8u, block1);
    put(rt, d + 4u, block1);
    const u32 end1 = block1 + size1;
    const u32 from1 = word(rt, cur + 4u);
    const u32 to1 = word(rt, cur + 8u);
    put(rt, d + 12u, end1);
    const u32 ret1 = call(rt, ctx, 0x08BDD8D8u, {from1, to1, block1, sp + 1u});
    put(rt, d + 8u, ret1);

    const u32 begin2_src = word(rt, cur + 0x10u);
    const u32 end2_src = word(rt, cur + 0x14u);
    put(rt, d + 0x10u, 0u);
    const s32 half2 = static_cast<s32>(end2_src - begin2_src) >> 1;
    put(rt, d + 0x14u, 0u);
    put(rt, d + 0x18u, 0u);
    u32 size2 = 0u;
    u32 block2 = 0u;
    if (half2 != 0) {
        size2 = static_cast<u32>(half2) << 1;
        block2 = call(rt, ctx, 0x08B35DA0u, {size2});
    }
    put(rt, d + 0x14u, block2);
    const u32 end2 = block2 + size2;
    put(rt, d + 0x10u, block2);
    const u32 from2 = word(rt, cur + 0x14u);
    const u32 at2 = word(rt, cur + 0x10u);
    put(rt, d + 0x18u, end2);
    const u32 ret2 = call(rt, ctx, 0x08BDD910u, {at2, from2, block2, sp});
    put(rt, d + 0x14u, ret2);
}

void relocate_records(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 sp = ctx.gpr[29];
    if (first == end) {
        ctx.gpr[2] = out;
        return;
    }
    put(rt, sp + 0x10u, end);
    u32 cur = first;
    do {
        if (out != 0u) copy_record(rt, ctx, cur, out, sp);
        cur += 0x1Cu;
        out += 0x1Cu;
    } while (cur != word(rt, sp + 0x10u));
    ctx.gpr[2] = out;
}

// --- 0x08BA7B0C / 0x08BA9498 / 0x08BDC6EC: copy `count` 8-byte entries (a word, then a counted pointer: the new pointer is
// retained, the old one released, and freed through its vtable when the last reference goes) from src to dst, then call
// `finish(dst, container end, sp)` and move the container's end back by the bytes not used.
void copy_counted(Runtime &rt, AllegrexContext &ctx, u32 finish) {
    const u32 container = ctx.gpr[4];
    const u32 dst_begin = ctx.gpr[5];
    const u32 src_begin = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 sp = ctx.gpr[29];
    const s32 count = static_cast<s32>(word(rt, container + 4u) - src_begin) >> 3;
    put(rt, sp + 0x10u, src_begin);
    u32 dst = dst_begin;
    u32 src = src_begin;
    for (s32 i = 0; i < count; ++i) {
        const u32 first = word(rt, src);
        const u32 old_second = word(rt, dst + 4u);
        put(rt, dst, first);
        const u32 second = word(rt, src + 4u);
        if (second != old_second) {
            if (second != 0u) add_word(rt, second + 4u, 1u);
            const u32 slot = word(rt, dst + 4u);
            if (slot != 0u) {
                if (add_word(rt, slot + 4u, 0xFFFFFFFFu) == 1u) {
                    call(rt, ctx, vfn(rt, slot, 8u), {slot});
                    if (add_word(rt, slot + 8u, 0xFFFFFFFFu) == 1u) call(rt, ctx, vfn(rt, slot, 0xCu), {slot});
                }
            }
            put(rt, dst + 4u, second);
        }
        dst += 8u;
        src += 8u;
    }
    call(rt, ctx, finish, {dst, word(rt, container + 4u), sp});
    const u32 used = (word(rt, sp + 0x10u) - dst_begin) & ~7u;
    put(rt, container + 4u, word(rt, container + 4u) - used);
    ctx.gpr[2] = dst_begin;
}

// --- 0x089BB55C: walk two parallel lists (+0x44 heads, +0x18 next) and recurse on the paired members (+0xC, then +0x54),
// then build the temporaries at sp+4..sp+0x10 and release them.
void walk_pairs(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 sp = ctx.gpr[29];
    call(rt, ctx, 0x089BA708u, {self, other});
    u32 list_self = word(rt, self + 0x44u);
    u32 list_other = word(rt, other + 0x44u);
    while (list_self != 0u) {
        u32 a = word(rt, list_self + 0xCu);
        if (a != 0u) {
            u32 b = word(rt, list_other + 0xCu);
            for (;;) {
                call(rt, ctx, 0x089BB55Cu, {a, b});
                a = word(rt, a + 0x54u);
                b = word(rt, b + 0x54u);
                if (a == 0u) break;
            }
        }
        list_self = word(rt, list_self + 0x18u);
        list_other = word(rt, list_other + 0x18u);
    }
    call(rt, ctx, 0x08A76AA0u, {sp + 8u});
    call(rt, ctx, 0x08A5D438u, {sp + 0xCu});
    call(rt, ctx, vfn(rt, other, 0x10Cu), {other, sp + 0xCu, 0x08CF6F30u});
    const u32 head = word(rt, sp + 0xCu);
    if (head != 0u) {
        const u32 vt = word(rt, head);
        const u32 method = word(rt, vt + 0x1Cu);
        put(rt, sp, self);
        call(rt, ctx, 0x089BAC3Cu, {sp + 4u, sp});
        call(rt, ctx, method, {head, sp + 8u, sp + 4u});
        call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
    }
    if (word(rt, sp + 8u) != 0u) {
        call(rt, ctx, 0x08A76AA0u, {sp + 0x10u});
        const u32 held = word(rt, sp + 8u);
        if (held == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5CA8u});
        call(rt, ctx, vfn(rt, held, 0xCCu), {held, sp + 0x10u, 0u, 0u});
        call(rt, ctx, 0x08A5B9ECu, {sp + 0x10u});
    }
    call(rt, ctx, 0x08A5B9ECu, {sp + 0xCu});
    call(rt, ctx, 0x08A5B9ECu, {sp + 8u});
}

} // namespace

// 0x088CF168 (a0 = self, a1 = other): n = other->vt[0x8C](other); n <= 0 gives 1. Else count, over i < n, the non-zero
// results of other's vt[0x9C], [0x90], [0x94], [0x98]; then the first counts decide 1, 2 or the float test on self.
void func_088CF168(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 obj = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const s32 n = static_cast<s32>(call(rt, ctx, vfn(rt, obj, 0x8Cu), {obj}));
    if (n <= 0) {
        ctx.gpr[2] = 1u;
        return;
    }
    u32 hits_a = 0u;
    u32 hits_b = 0u;
    u32 hits_c = 0u;
    u32 hits_d = 0u;
    for (s32 i = 0; i < n; ++i) {
        const u32 index = static_cast<u32>(i);
        const u32 r1 = call(rt, ctx, vfn(rt, obj, 0x9Cu), {obj, index});
        hits_a += r1 != 0u ? 1u : 0u;
        const u32 r2 = call(rt, ctx, vfn(rt, obj, 0x90u), {obj, index});
        hits_b += r2 != 0u ? 1u : 0u;
        const u32 r3 = call(rt, ctx, vfn(rt, obj, 0x94u), {obj, index});
        hits_c += r3 != 0u ? 1u : 0u;
        const u32 r4 = call(rt, ctx, vfn(rt, obj, 0x98u), {obj, index});
        hits_d += r4 != 0u ? 1u : 0u;
    }
    if (hits_a == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const s32 r5 = static_cast<s32>(call(rt, ctx, vfn(rt, obj, 0x88u), {obj}));
    if (r5 > 0) {
        ctx.gpr[2] = 2u;
        return;
    }
    const u32 count = static_cast<u32>(n);
    if (count == hits_b || count == hits_c || count == hits_d) {
        ctx.gpr[2] = 2u;
        return;
    }
    const float level = float_at(rt, self + 0x28u);
    const float limit = float_at(rt, self + 0x140u);
    ctx.gpr[2] = level <= limit ? 2u : 0u;
}




} // namespace new_batch_main_3472_p13
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3472_p13::name, gt::ReturnKind::kind)
NEWM(0x088CF168u, func_088CF168, Word);
