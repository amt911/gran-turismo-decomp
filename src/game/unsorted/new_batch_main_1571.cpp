// New batch main 1571 (draft-only, unverified). Structured C from tools.disasm; the gate has not run on these.
// Groups: destructor-shaped vtable calls (0x08881CA4, 0x088F1110, 0x08AD075C), a modulo getter (0x08ADA9D8), comparers and
// loops (0x08AFC8D0, 0x089180E8), a u16 string copier (0x08B1AD88), three dispatch-then-tail functions (0x08B2B1D0 family),
// and nineteen cached-byte getters (0x08932E00 family, one key pair per object, output byte read from the frame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1571 {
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

// 0x08881CA4: v0 = 0; inner = [a0+0xC]; when [inner+0x16F0] < 0 return 0. Else obj = 0x0886B08C([a0+8]) and tail-call
// the slot at +0x34 of obj's vtable with (obj, [inner+0x16F0]).
void func_08881CA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0u;
    u32 obj;
    u32 target;
    u32 argument;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 0xCu);
        if (static_cast<s32>(word(rt, inner + 0x16F0u)) < 0) return;
        obj = call(rt, ctx, 0x0886B08Cu, {word(rt, self + 0x8u)});
        target = word(rt, word(rt, obj) + 0x34u);
        argument = word(rt, word(rt, self + 0xCu) + 0x16F0u);
    }
    tail_call(ctx, target, {obj, argument});
}

// 0x08AD075C: 0x08B1A3F4(this+0x368); obj = [this+0x364]. When obj is set, call vtable[0] of obj with (obj, [this+0x360]),
// then clear [this+0x364] and [this+0x360]. Tail-call 0x08B0C808(this+0x248, a1) after the frame is popped.

// 0x088F1110: obj = [a1+8]; r = obj->vtable[0x20](obj, a2). r == 0 gives f0 = 0.0 and v0 = 0. Otherwise tail-call
// r->vtable[0x20](r, a3, a2); a2 is never changed here, so the callee sees the entry value.

// 0x08ADA9D8: p = 0x08AD9E74(a0, 0x08C90C94). p == 0 gives 0. Else p[+0x28] + ((p[+0x38] + a1) % p[+0x2C]), signed.
// The asm traps (break 0,7) on a zero divisor; a draft cannot trap, so the remainder is taken as 0 there (and for -1).
void func_08ADA9D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 p = call(rt, ctx, 0x08AD9E74u, {self, 0x08C90C94u});
    if (p == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const s32 numerator = static_cast<s32>(word(rt, p + 0x38u) + offset);
    const s32 divisor = static_cast<s32>(word(rt, p + 0x2Cu));
    const s32 remainder = (divisor == 0 || divisor == -1) ? 0 : numerator % divisor;
    ctx.gpr[2] = word(rt, p + 0x28u) + static_cast<u32>(remainder);
}

// 0x08AFC8D0: equal when [a0+4] == [a1+4]. Then p = [a0], q = [a1]: p == 0 gives (q == 0), p != 0 gives
// (q != 0 and 0x08B35FD8(p, q) == 0). Returns 0 or 1.
void func_08AFC8D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, a0 + 0x4u) != word(rt, a1 + 0x4u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 p = word(rt, a0);
    const u32 q = word(rt, a1);
    if (p == 0u) {
        ctx.gpr[2] = (q != 0u) ? 0u : 1u;
        return;
    }
    if (q == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 r = call(rt, ctx, 0x08B35FD8u, {p, q});
    ctx.gpr[2] = (r == 0u) ? 1u : 0u;
}

// 0x08B1AD88: copies a 0-terminated u16 string from a1 to a0, one 0x08B1AC90(dst, char, 1) per char (its result is the next
// dst), then a zero byte at the end. Returns the original a0.
void func_08B1AD88(Runtime &rt, AllegrexContext &ctx) {
    const u32 start = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    u32 dst = start;
    u32 c = static_cast<u32>(rt.memory().load16(src));
    if (c != 0u) {
        u32 s0 = src + 2u;
        do {
            dst = call(rt, ctx, 0x08B1AC90u, {dst, c, 1u});
            c = static_cast<u32>(rt.memory().load16(s0));
            s0 += 2u;
        } while (c != 0u);
    }
    rt.memory().store8(dst, 0u);
    ctx.gpr[2] = start;
}

// 0x08B2B1D0 family: r = 0x08B2B118(a0). r == 0 gives 0. Else tail-call the slot at +OFF of r's vtable with (r, a0, a1).



// 0x089180E8: k = 0; loop { n = 0x08917938(a0); if (!(k < n)) return 1; r = 0x08918068(a0, k); k++; if (r == 0) return 0; }
void func_089180E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    s32 k = 0;
    for (;;) {
        const s32 count = static_cast<s32>(call(rt, ctx, 0x08917938u, {self}));
        if (!(k < count)) {
            ctx.gpr[2] = 1u;
            return;
        }
        const u32 r = call(rt, ctx, 0x08918068u, {self, static_cast<u32>(k)});
        ++k;
        if (r == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
}

// The cached-byte getters (caller holds the frame): the key pair at [a0+key] (both -1 means none) returns -1 at once.
// Else x = 0x089363FC(-1); t0 = sp; 0x08936584(x, a1, key pair) fills the byte at sp+out, which is the result
// (sign-extended for the lb variant).
void cached_byte(Runtime &rt, AllegrexContext &ctx, u32 key, u32 out, bool signed_result) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    if (word(rt, self + key) == 0xFFFFFFFFu && word(rt, self + key + 4u) == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 x = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    const u32 slot = ctx.gpr[29];
    ctx.gpr[8] = slot;
    call(rt, ctx, 0x08936584u, {x, a1, word(rt, self + key), word(rt, self + key + 4u)});
    const u32 raw = rt.memory().load8(slot + out);
    ctx.gpr[2] = signed_result ? static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(raw))) : raw;
}

void func_08932E00(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x18u, 0x2u, false); }
void func_08932E60(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x20u, 0x2u, false); }
void func_08932EC0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); cached_byte(rt, ctx, 0x48u, 0x1Au, true); }
void func_08932F20(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0x38u, 0xEu, false); }
void func_08932F80(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0x50u, 0x2u, false); }
void func_08932FE0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0x78u, 0xAu, false); }
void func_08933040(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0xD8u, 0x2u, false); }
void func_089330A0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xE0u, 0x2u, false); }
void func_08933100(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x70u, 0x4u, false); }
void func_08933160(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x80u, 0x6u, false); }
void func_089331C0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x88u, 0x6u, false); }
void func_08933220(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x90u, 0x6u, false); }
void func_08933280(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x98u, 0x6u, false); }
void func_089332E0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xA0u, 0x8u, false); }
void func_08933340(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0xA8u, 0x8u, false); }
void func_08933400(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xB8u, 0x2u, false); }
void func_08933460(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xC0u, 0x2u, false); }
void func_089334C0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xD0u, 0x6u, false); }
void func_08933520(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xF0u, 0x4u, false); }

} // namespace
} // namespace new_batch_main_1571
} // namespace gt::game

#define NEW1571(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1571::name, gt::ReturnKind::kind)
NEW1571(0x08ADA9D8u, func_08ADA9D8, Word);
NEW1571(0x08AFC8D0u, func_08AFC8D0, Word);
NEW1571(0x08B1AD88u, func_08B1AD88, Word);
NEW1571(0x08881CA4u, func_08881CA4, Word);
NEW1571(0x089180E8u, func_089180E8, Word);
NEW1571(0x08932E00u, func_08932E00, Word);
NEW1571(0x08932E60u, func_08932E60, Word);
NEW1571(0x08932EC0u, func_08932EC0, Word);
NEW1571(0x08932F20u, func_08932F20, Word);
NEW1571(0x08932F80u, func_08932F80, Word);
NEW1571(0x08932FE0u, func_08932FE0, Word);
NEW1571(0x08933040u, func_08933040, Word);
NEW1571(0x089330A0u, func_089330A0, Word);
NEW1571(0x08933100u, func_08933100, Word);
NEW1571(0x08933160u, func_08933160, Word);
NEW1571(0x089331C0u, func_089331C0, Word);
NEW1571(0x08933220u, func_08933220, Word);
NEW1571(0x08933280u, func_08933280, Word);
NEW1571(0x089332E0u, func_089332E0, Word);
NEW1571(0x08933340u, func_08933340, Word);
NEW1571(0x08933400u, func_08933400, Word);
NEW1571(0x08933460u, func_08933460, Word);
NEW1571(0x089334C0u, func_089334C0, Word);
NEW1571(0x08933520u, func_08933520, Word);
