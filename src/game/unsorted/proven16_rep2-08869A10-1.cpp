// New batch main-3467 (main-session draft for tools.equiv proof). Structured C from tools.disasm.
// Skipped (not drafted): 08873FA4 (its jalr leaves ra clobbered on one exit), 08AB8C44 (float), 08B01F0C (9+ arguments),
// 089C8A00, 08B0ED20, 089A5994 (not yet analysed to the proof's standard).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3467_p16 {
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

// Copies `words` 32-bit words from src to dst, word by word, lowest address first.
void copy_words(Runtime &rt, u32 dst, u32 src, u32 words) {
    for (u32 i = 0; i < words; ++i) {
        put(rt, dst + 4u * i, word(rt, src + 4u * i));
    }
}

// Shared body of func_08BEB8D8, func_08BFC2B4 and func_08BF6CB4: their asm is the same; only the addresses of
// internal labels differ. A call through a pointer-to-member: bit 0 of the flags word selects a vtable slot.
void adjusted_member_call(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = ctx.gpr[29];
    const u32 tmp = sp + 4u;

    const u32 flags = word(rt, self + 0x18u);
    const u32 this_base = word(rt, ctx.gpr[5]);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 this_adj = this_base + static_cast<u32>(static_cast<s32>(flags) >> 1);
    const u32 fn = (flags & 1u) ? word(rt, word(rt, this_adj) + adjust) : adjust;
    const u32 result = call(rt, ctx, fn, {this_adj});

    const u32 field28 = word(rt, self + 0x28u);
    const u32 field24 = word(rt, self + 0x24u);
    const u32 shifted28 = static_cast<u32>(static_cast<s32>(field28) >> 1);
    const u32 s2 = (field28 & 1u) ? word(rt, word(rt, result + shifted28) + field24) : field24;

    call(rt, ctx, 0x08BE9070u, {tmp, out});
    call(rt, ctx, s2, {result + shifted28, tmp});

    const u32 v1 = word(rt, tmp);
    const u32 s0 = v1 - 0xCu;
    if (s0 != 0x08D74FD0u) {
        const u32 r = call(rt, ctx, 0x08B60804u, {v1 - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {s0, sp});
        }
    }
}

// Shared body of func_0885B97C and func_0885BA8C: same asm, addresses shifted only. Four optional
// release steps on the object's fields 0x7C, 0x80, 0x84, 0x88, then an array destroy (392-byte elements, count
// before the array), then a tail call.
void release_chain_and_array(Runtime &rt, AllegrexContext &ctx) {
    const u32 s1 = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);

    u32 a0 = word(rt, s1);
    u32 s0 = word(rt, a0 + 0x7Cu);
    if (s0 != 0u) {
        call(rt, ctx, 0x088D5CF0u, {s0});
        call(rt, ctx, 0x08B64654u, {s0});
        a0 = word(rt, s1);
    }
    s0 = word(rt, a0 + 0x80u);
    if (s0 != 0u) {
        call(rt, ctx, 0x08894028u, {s0});
        call(rt, ctx, 0x08B64654u, {s0});
        a0 = word(rt, s1);
    }
    s0 = word(rt, a0 + 0x84u);
    if (s0 != 0u) {
        call(rt, ctx, 0x08893CC0u, {s0});
        call(rt, ctx, 0x08B64654u, {s0});
        a0 = word(rt, s1);
    }
    s0 = word(rt, a0 + 0x88u);
    if (s0 != 0u) {
        call(rt, ctx, 0x088D435Cu, {s0});
        call(rt, ctx, 0x08B64654u, {s0});
        a0 = word(rt, s1);
    }

    const u32 array = word(rt, a0);
    if (array != 0u) {
        const u32 count = word(rt, array - 4u);
        u32 end = array + count * 392u;
        if (array != end) {
            do {
                end -= 0x188u;
                call(rt, ctx, 0x0885D3A0u, {end});
            } while (word(rt, word(rt, s1)) != end);
        }
        call(rt, ctx, 0x08B61FC0u, {end - 8u});
        a0 = word(rt, s1);
    }
    call(rt, ctx, 0x08B64654u, {a0});
    tail_call(ctx, 0x08B28DC4u, {s1 + 8u});
}


// A direct call that leaves v0, v1, a1 and f0 as the callee did, as after the `jal`: the next call (and the exit)
// sees them. Used by func_08869A10 only.
void call_through(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
}

// Shutdown of an object: two vtable-free setup calls, a stored vtable word, one optional release of field 0x84
// through its vtable, then the 0x2C object's reference drop (release through its slot 0xC on the last reference).
void func_08869A10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];

    call_through(rt, ctx, 0x08869D70u, {self + 0x1B0u});
    call_through(rt, ctx, 0x0887B1ECu, {self + 0x74u});
    call_through(rt, ctx, 0x0886A2ECu, {self + 0x1B0u});

    const u32 a = word(rt, self + 0x1A4u);
    const u32 b = word(rt, self + 0x1A8u);
    ctx.gpr[2] = 0x08CD70F8u;
    put(rt, self + 0x1A0u, 0x08CD70F8u);
    call_through(rt, ctx, 0x08B8E4D0u, {a, b, sp});
    const u32 held = word(rt, self + 0x1A4u);
    ctx.gpr[2] = 0x08CD0000u;
    if (held != 0u) {
        call_through(rt, ctx, 0x08B35254u, {held});
    }
    ctx.gpr[2] = 0x08CD7118u;
    put(rt, self + 0x1A0u, 0x08CD7118u);
    call_through(rt, ctx, 0x0890B62Cu, {self + 0x90u});

    const u32 held2 = word(rt, self + 0x84u);
    if (held2 != 0u) {
        const u32 vtable = word(rt, held2);
        const u32 fn = word(rt, vtable);
        ctx.gpr[3] = vtable;
        call_indirect(rt, ctx, fn, {held2, word(rt, self + 0x80u)});
        put(rt, self + 0x84u, 0u);
        put(rt, self + 0x80u, 0u);
    }

    call_through(rt, ctx, 0x0887AD7Cu, {self + 0x74u});
    call_through(rt, ctx, 0x08B28BE0u, {self + 0x48u});
    call_through(rt, ctx, 0x08B9355Cu, {self + 0x30u, word(rt, self + 0x38u)});

    const u32 obj = word(rt, self + 0x2Cu);
    ctx.gpr[3] = obj + 8u;
    if (obj != 0u) {
        const u32 old = word(rt, obj + 8u);
        put(rt, obj + 8u, old - 1u);
        ctx.gpr[2] = 1u;
        ctx.gpr[5] = old;
        if (old == 1u) {
            const u32 vtable = word(rt, obj);
            ctx.gpr[3] = vtable;
            const u32 fn = word(rt, vtable + 0xCu);
            call_indirect(rt, ctx, fn, {obj, old});
        }
    }
    call_through(rt, ctx, 0x08B28DC4u, {self});
}

// Copies a 15-word block to the stack, copies it again, and reports (as v0 and a1) whether its first word is zero;
// on zero it clears the field at 0x1C and calls the object at 0x20 with the second argument.

// Reference-counted pointer assignment: the value at src is copied to self+0xC, and self+0x10 takes the pointer at
// src+4 (count incremented first). The old pointer is released (its slot 8 on the last count, then slot 0xC), and
// the object at self is finished through its slot 0xC; then tail call into 0x08B3457C.

#define NEWM3467(address, name) GT_DECOMP(address, gt::game::new_batch_main_3467_p16::name, gt::ReturnKind::Word)
NEWM3467(0x08869A10u, func_08869A10);

}  // namespace
}  // namespace new_batch_main_3467_p16
}  // namespace gt::game
