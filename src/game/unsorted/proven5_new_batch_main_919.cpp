// Main-session batch 919: nine- to eleven-instruction functions (36 / 40 / 44 bytes) written by hand from `tools.disasm` as
// structured C. Delay slots are read as "before the branch / call" (a `bnel` delay slot only when the branch is taken); the
// callee-saved register a body uses (s0) is set where the asm sets it, since a callee may read it, and put back before the
// return or the tail call; v0 (or f0 for the float one) ends as the asm leaves it on every exit path; the frame of each body
// is the original's `addiu sp, sp, -N`. No names: none has evidence.
//
// Not written, not registered (see the batch report): func_08B61F9C and func_08B645CC, whose bodies end in a `jal` with no
// epilogue of their own, reaching 0x08B6459C -> 0x08B64564 -> jalr on the word at 0x08CE0E54 (never returns); 0x08B645CC also
// stores a0 as the callee left it, which the call helper does not hand back. func_08BAA4E0 steps a0 by 0xAC in place from a0
// until it equals a1, so an unconstrained a1 can walk the whole address space storing words: skipped rather than risk it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_919_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// v0 / v1 / f0 of a call stay in the context like the callee left them, so the next instruction sees them.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    take(ctx, call_guest(rt, ctx, target, arguments, {}));
    return ctx.gpr[2];
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// Allegrex `seb` / `wsbw`: the low byte, sign-extended to 32 bits.
inline u32 sext8(u32 value) {
    const u32 byte = value & 0xFFu;
    return (byte & 0x80u) != 0u ? (byte | 0xFFFFFF00u) : byte;
}
// s0 is callee-saved and compared: bodies that use it set it like the original and the caller's value comes back.
class SavedS0 {
public:
    explicit SavedS0(AllegrexContext &ctx) : ctx_(ctx), s0_(ctx.gpr[16]) {}
    ~SavedS0() { ctx_.gpr[16] = s0_; }
    SavedS0(const SavedS0 &) = delete;
    SavedS0 &operator=(const SavedS0 &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s0_;
};

// --- tagged objects: a tag byte at +4, a vtable word at +0, then a tail call on the object + 8 (0x08A64E60 / EE0 / F3C) -----

void tagged_object_tail(Runtime &rt, AllegrexContext &ctx, u32 tag, u32 vtable, u32 tail) {
    const u32 self = ctx.gpr[4];
    put8(rt, self + 4u, tag);      // sb: the tag byte
    ctx.gpr[2] = vtable;          // the address, loaded before it is stored
    put(rt, self, vtable);        // vtable word at +0
    put(rt, self + 4u, tag);      // the word +4 reloaded with its upper 24 bits cleared (`ins a2, zero, 8, 24`)
    tail_call(ctx, tail, {self + 8u, ctx.gpr[5], tag});
}

// --- one call on this, then this itself as the result of the next call ------------------------------------------------

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: func_N(a0) runs under a 0x10 frame with s0 = a0, then
// v0 = s0 (this body's own argument, still in s0 after the call).
void call_then_self(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    {
        SavedS0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, target, {self});
    }
    ctx.gpr[2] = self;
}
// 0x08A5176C / 0x08B1B99C: func_N(this) runs, then the work goes on in a tail call with this as a0.
void call_then_tail_self(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 self = ctx.gpr[4];
    {
        SavedS0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, first, {self});
    }
    tail_call(ctx, tail, {self});
}
// 0x08B114A4: func_N(a0) runs with s0 = a1, then a1 (the second argument) goes to the tail call as a0.
void call_then_tail_second(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        SavedS0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = second;
        call(rt, ctx, first, {self});
    }
    tail_call(ctx, tail, {second});
}
// 0x08A72600 / 0x08A98290: func_08A5D444(a0, a1) runs with s0 = a1, then the answer goes to the tail call as a1 and a1 to it as a0.
void swap_into_tail(Runtime &rt, AllegrexContext &ctx, u32 tail) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 answer;
    {
        SavedS0 saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = second;
        answer = call(rt, ctx, 0x08A5D444u, {first, second});
    }
    tail_call(ctx, tail, {second, answer});
}

// --- the bodies -----------------------------------------------------------------------------------------------------------

// 0x08805774: func_08AB7754(a0..a3) runs under a 0x10 frame, then the table word 0x08D6950C and the pointer word 0x08D69524
// go to func_08B49414 as a0 / a1 (tail call).

// 0x0885C1FC (a0, a1 = index, a2 = base): v0 = the byte at a2 + word(word(a0)) + a1 * 392 + 0x40. The index arithmetic is
// the original's (`sll` by 6 and 3, `subu` -> 56, `sll` by 3, `subu` -> 392), all unsigned.
void func_0885C1FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[6];
    const u32 table = word(rt, ctx.gpr[4]);
    const u32 times56 = (ctx.gpr[5] << 6) - (ctx.gpr[5] << 3);
    const u32 first = word(rt, table);
    const u32 offset = (times56 << 3) - times56 + first;
    ctx.gpr[3] = times56;
    ctx.gpr[2] = rt.memory().load8(base + offset + 0x40u);
}

// 0x088BF94C (a0 = a byte, a1 = object): the object at word(a1 + 0x24) gets the byte at +0x15 and +0x10, and zero words at
// +0x84, +0x20, +0x54, +0x7C and +0x80; then func_088BF82C runs with the object (tail call).
void func_088BF94C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    const u32 byte = ctx.gpr[4] & 0xFFu;
    const u32 inner = word(rt, self + 0x24u);
    ctx.gpr[2] = inner;
    put8(rt, inner + 0x15u, byte);
    put(rt, inner + 0x84u, 0u);
    put8(rt, inner + 0x10u, byte);
    put(rt, inner + 0x20u, 0u);
    put(rt, inner + 0x54u, 0u);
    put(rt, inner + 0x7Cu, 0u);
    put(rt, inner + 0x80u, 0u);  // the jump's delay slot runs before the tail call
    tail_call(ctx, 0x088BF82Cu, {self});
}

// 0x088FDD68: func_088FD9AC(a0) runs under a 0x10 frame; v1 = the word at +8 of its answer, sign-extended from its low byte
// (`wsbw v1, v1`), and f0 = those bits as a float (`mtc1 v1, f0`).

// 0x08930864: func_089306DC(0, 0) runs under a 0x10 frame; v0 = 1 when it answered non-zero (`sltu v0, zero, v0`).
void func_08930864(Runtime &rt, AllegrexContext &ctx) {
    u32 answer;
    {
        GuestFrame frame(ctx, 0x10u);
        answer = call(rt, ctx, 0x089306DCu, {0u, 0u});
    }
    ctx.gpr[2] = answer != 0u ? 1u : 0u;
}

// 0x08A17E90 (a0 = object, a1 / a2 / a3 = arguments): with word(word(a0)) zero the arguments go on as (a1, a2, a3), else as
// (a1, a3, a2) with a3 unchanged; both paths tail-call func_089672C8 with a0 = the first argument.
void func_08A17E90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    const u32 table = word(rt, self);
    const u32 flag = word(rt, table);
    ctx.gpr[2] = table;
    ctx.gpr[3] = flag;
    if (flag == 0u) {
        tail_call(ctx, 0x089672C8u, {second, third, fourth, fourth});
    } else {
        tail_call(ctx, 0x089672C8u, {second, fourth, third, fourth});
    }
}

// 0x08A5176C: func_08B2E924(this) runs under a 0x10 frame with s0 = this, then func_08A5159C(this) takes over.
void func_08A5176C(Runtime &rt, AllegrexContext &ctx) { call_then_tail_self(rt, ctx, 0x08B2E924u, 0x08A5159Cu); }

// 0x08A64E60: tag 3, vtable 0x08CD2908, then func_08A75D04 on the object + 8.

// 0x08A65EE0: tag 0x15, vtable 0x08CD2BD8, then func_08A75D04 on the object + 8.
void func_08A65EE0(Runtime &rt, AllegrexContext &ctx) {
    tagged_object_tail(rt, ctx, 0x15u, 0x08CD2BD8u, 0x08A75D04u);
}

// 0x08A66F3C: tag 0x25, vtable 0x08CD2E58, then func_08A75D04 on the object + 8.

// 0x08A72600: func_08A5D444(a0, a1) then func_08A8DC58(a1, its answer).

// 0x08A98290: func_08A5D444(a0, a1) then func_08A8DC88(a1, its answer).
void func_08A98290(Runtime &rt, AllegrexContext &ctx) { swap_into_tail(rt, ctx, 0x08A8DC88u); }

// 0x08AC4440: five zero words at +0x120..+0x130 of the object, then func_08B0C99C on the object + 8 (tail call).
void func_08AC4440(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x120u, 0u);
    put(rt, self + 0x124u, 0u);
    put(rt, self + 0x128u, 0u);
    put(rt, self + 0x12Cu, 0u);
    put(rt, self + 0x130u, 0u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
    tail_call(ctx, 0x08B0C99Cu, {self + 8u});
}

// 0x08ACCD34 (a0, a1 = object, a2 = a word, a3 = an argument): a2 is stored at the global 0x08D00408 and its address becomes
// a3; the tail call func_08C7AD20 gets word(a1+0xB4), word(a1+0xBC), word(a1+0xD0), 0x08D00408 and a3 as t0.

// 0x08AD0878: func_08B2F0D4(a0..a3) runs under a 0x10 frame, then slot 0x24 of the vtable of the singleton word 0x08CFFAAC
// is tail-called with the singleton as a0.

// 0x08AD08D8: func_08B1A8D4(a0) and then func_08B1AB08(a0) run under a 0x10 frame; v0 = 0.
void func_08AD08D8(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1A8D4u, {ctx.gpr[4]});
        call(rt, ctx, 0x08B1AB08u, {ctx.gpr[4]});
    }
    ctx.gpr[2] = 0u;
}

// 0x08B114A4: func_08B11434(a0) runs with s0 = a1, then func_08B10A40(a1) takes over.
void func_08B114A4(Runtime &rt, AllegrexContext &ctx) { call_then_tail_second(rt, ctx, 0x08B11434u, 0x08B10A40u); }

// 0x08B120E0: func_08C7B200(this) runs under a 0x10 frame with s0 = this, then func_08B2EE2C(this + 0x4D8) takes over.

// 0x08B1B99C: func_08B2E224(this) then func_08B2E28C(this), both with this in a0.
void func_08B1B99C(Runtime &rt, AllegrexContext &ctx) { call_then_tail_self(rt, ctx, 0x08B2E224u, 0x08B2E28Cu); }

// 0x08B31960: v0 = 1 when func_08C7B1F8(a0) answered exactly 1 (`xori v0, v0, 1` then `sltiu v0, v0, 1`).

// 0x08B322A0: func_08C7ADF0(a0) runs under a 0x10 frame, then the byte 0x08D6916C is cleared (`sb zero` in the return's delay).

// 0x08BE96DC: func_08B88F44(this, 0) runs under a 0x10 frame with s0 = this; v0 = this.

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
void func_08C31850(Runtime &rt, AllegrexContext &ctx) { call_then_self(rt, ctx, 0x08AA9028u); }
void func_08C32AD4(Runtime &rt, AllegrexContext &ctx) { call_then_self(rt, ctx, 0x08AA9B68u); }

} // namespace
} // namespace new_batch_main_919_p5
} // namespace gt::game

#define NEW919(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_919_p5::name, gt::ReturnKind::kind)
NEW919(0x0885C1FCu, func_0885C1FC, Word);
NEW919(0x088BF94Cu, func_088BF94C, Word);
NEW919(0x08930864u, func_08930864, Word);
NEW919(0x08A17E90u, func_08A17E90, Word);
NEW919(0x08A5176Cu, func_08A5176C, Word);
NEW919(0x08A65EE0u, func_08A65EE0, Word);
NEW919(0x08A98290u, func_08A98290, Word);
NEW919(0x08AC4440u, func_08AC4440, Word);
NEW919(0x08AD08D8u, func_08AD08D8, Word);
NEW919(0x08B114A4u, func_08B114A4, Word);
NEW919(0x08B1B99Cu, func_08B1B99C, Word);
NEW919(0x08C31850u, func_08C31850, Word);
NEW919(0x08C32AD4u, func_08C32AD4, Word);
