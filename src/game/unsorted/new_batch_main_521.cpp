// Main-session batch 521: 30 small functions (52-68 bytes), started from the earlier drafts (new_batch_12 @ 14850bee,
// new_batch_main_3 @ c187d234) and re-read instruction by instruction against `tools.disasm`. Shapes: a 64-bit result
// filtered on its signed high word, global-state resets guarded by a flag, "one call then tail call" forwarders,
// constructor-shaped vtable stores with a member call and a tail call, a ring free, and one `jalr $a1` with a
// multiple-inheritance pointer adjustment. No names: none has evidence. DRAFT ONLY: the differential gate has not run.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_521 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The registers a callee's results stay in after a call, as the original's `jal` leaves them.
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call with a0-a3 / t0-t3 set like the original sets them before the `jal`; v0 / v1 / f0 afterwards are the
// callee's, and a callee that writes no v0 hands the caller's previous one on (call_guest starts it with the caller's).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    take(ctx, result);
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    u32 reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_set(rt, ctx, target, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// s0-s1 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), s0_(ctx.gpr[16]), s1_(ctx.gpr[17]) {}
    ~SavedRegisters() {
        ctx_.gpr[16] = s0_;
        ctx_.gpr[17] = s1_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s0_;
    u32 s1_;
};

// --- 52 bytes ---

// 0x08C6FEA8 (a0 = this, a1 = a method): calls the method with `this + vtable[-3]` (the pointer adjustment of a
// multiple-inheritance base), the target still in a1, and answers `this`. v0 holds the vtable across the call.

// --- 56 bytes ---

// 0x08AC1028 (t0 = a two-word source, t1 = a flag; a0-a3 pass through): builds a 16-byte block on the frame (the two
// source words at +8 / +0xC, zeros at +0 / +4), hands it over in t0 with t1 masked to a byte, and calls 0x08AC0F08.

// 0x08AC4658 (an initializer): 0x08C7ACD8(a0), 0x08B2EE2C(0x08CFFCB8), 0x08B2B6F4(0x08CFFCF4), then a tail call to
// 0x08B35254 with its result.

// 0x08B1213C: 0x08B343D0() answers a 64-bit value; a negative high word is replaced by the pair (0, 0).

// 0x08B13358 (a0 = this): 0x08B2EEB8(this + 0x4D8), 0x08B1D7F0(0x08CB4B88, 0), then a tail call to 0x08C7B220 with
// its result.

// --- 60 bytes ---

// 0x0887E978 (a0 = this, f12 = a scale): 0x0887C5A4(this + 0x64), then a tail call to 0x0888119C(this->0x70) with f12
// = the scale; f20 holds the scale across the first call and comes back before the jump.
void func_0887E978(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u);
    const float scale = ctx.fpr[12];
    const float saved_f20 = ctx.fpr[20];
    const u32 self = ctx.gpr[4];
    ctx.fpr[20] = scale;
    {
        SavedRegisters saved(ctx);
        ctx.gpr[16] = self;
        call_set(rt, ctx, 0x0887C5A4u, {self + 0x64u});
    }
    ctx.fpr[12] = scale;
    ctx.fpr[20] = saved_f20;
    tail_call(ctx, 0x0888119Cu, {word(rt, self + 0x70u)});
}

// 0x0889968C (a0 = an output float, a1 = a holder): the object at holder->0xB04's virtual +0x74, called as
// (object, 1, object), and its f0 stored into the output.

// 0x0891352C (a0 = this): 0x08B344E0(this), 0x08912F40(this), 0x08AB93B4(this + 0xB0), the byte at this + 0x29
// cleared, then a tail call to 0x08B3457C(this).

// 0x08A7CB20 (a0 = this, a1 / a2 pass through): fills a 0x20-byte frame local (0x08A91A38), hands it to
// 0x08A7C5C8(this, &local) and releases it (0x08A5B9EC).

// 0x08AA6298 (a0 = this, a1 = an output pair): 0x08AA623C(this) answers a 64-bit value stored at *a1 and +4; v0 =
// this.

// 0x08AC0124 (a0 = this): stores the vtable word 0x08CD6450, 0x08AC00D8(this, a1-a3), 0x08B28BE0(this + 4), then a
// tail call to 0x08B64654(this).

// 0x08AEEEB8 (a0-a3, t0, t1): calls 0x08AEED10 with the arguments moved up one register and 2 in a1 — a0, 2, a1, a2,
// a3, t0, t1, t0 (a2..t3 shifted, the old t0 copied to both t1 and t3).

// 0x08B0E31C (a0 = this): 0x08B34888(this + 4), the byte at this + 0xE8 cleared, then a tail call to
// 0x08B34B24(this + 4).

// 0x08B0EC2C (a0 = this, unchanged): four initializers (0x08B17F10, 0x08B17F00, 0x08B10FE8, 0x08B17F08), then a tail
// call to 0x08B17F18(this).

// 0x08B10474 (a0 = this): the byte at this + 0x9C set to 1, 0x08B28C74(this + 0x64), 0x08B2E224(this->0x90), then a
// tail call to 0x08B103EC(this).

// 0x08B19FB0 (a0 = this): 0x08B34888(this), the byte at this + 0x2C set to 1, 0x08B34CA0(this), then a tail call to
// 0x08B34B24(this).

// 0x08B617A8 (a0-a2): 0x08B61664(a0, a1, a2), then a tail call to 0x08B61484(its result, a1, a2).

// --- 64 bytes ---

// 0x0883A45C: when the byte at 0x08CE2C20 is zero, 0x08930864() and 0x08930844() run and the byte becomes 1; v0 is
// the byte when it was already set, else the second call's result. (The original indexes both accesses off a base
// register holding 0x08CDC500, the .data base.)

// 0x088BBE0C (a0 is ignored, a1 = a key): 0x088BBC40(key); when it answers non-zero, 0x088BBDB8(key) gives an object
// and f0 = its float at +0x14, otherwise f0 = 0.

// 0x08A61280 (a0 = this): stores the vtable word 0x08CD2468, 0x08C1F510(this + 0x18), releases the holder at
// this + 0x14 (0x08A5B9EC), then a tail call to 0x08A780B0(this).

// 0x08A8DB4C (a0 = this, a1 passes through): fills a 0x20-byte frame local (0x08A75BDC), 0x08A8DAB4(this, &local, 1),
// then releases the local (0x08A75A88).

// 0x08B2E064: 0x08C7A9E8(); 0x80020064 tails to 0x08B32A34(0x7D0), anything else to 0x08C7A988(0x7D0) — the `bne`
// delay slot puts 0x7D0 in a0 on both paths.

// 0x08B2E9F8: releases the global at 0x08D690F8 (the flag at 0x08D690F4 cleared first) and clears the pointer; v0
// is the word that was there.

// 0x08B2F0D4: when the byte at 0x08D6915C is set, clear it and release the word at 0x08D69158; v0 is the byte.

// 0x08B336F0: when the word at 0x08D69208 is positive, 0x08C7B138(it) and 0x08C7A9C0(it, re-read), then the word is
// cleared; v0 is the word.

// --- 68 bytes ---

// 0x08A215F0 (a0 = this, a1 = an argument): 0x08A2159C(this); 0x08ABC318(a1, 1) lands at this + 0x14; v0 = (it != 0).

// 0x08B32350: when the word at 0x08CE0C88 is not negative, 0x08C7AF28(it); then 0x08C7AF40(), 0x08C7AF58(), and a
// tail call to 0x08B2EE2C(0x08D690FC). The `bltz` delay slot puts the value in a0 on both paths.

// 0x08B32994 (a0 = this): vtable 0x08CDA730, 0x08B3252C(this), 0x08B31918(this + 0x18), vtable 0x08CDA7A8 (and v0).

// 0x08BBC0A0 (a0 = a ring head): frees every node of the ring (0x08B35254) until the link comes back to this; the
// next link is read before each free.

// 0x08C723C8 (a0 = this): 0x08C5477C(this + vtable[-3], 0xA), 0x08C72194(this, that), then a tail call to
// 0x08C7030C(that).

} // namespace
} // namespace new_batch_main_521
} // namespace gt::game

#define NEW521(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_521::name, gt::ReturnKind::kind)
NEW521(0x0887E978u, func_0887E978, Word);
