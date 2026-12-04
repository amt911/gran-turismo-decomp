// Main-session batch 1: twelve- to twenty-four-instruction functions written as structured C from `tools.disasm` and
// verified by synthetic cases. Two shapes:
//  * constructors: the vtable word at *this, a member constructor on `this + offset`, sometimes a second vtable word at
//    `this + 0x38`, then the base constructor either by a plain return or by a tail call of `this`;
//  * the "destroy the owned block, then tail-call the base" shape: the word at `owned + 4` is the block's vtable and its
//    first slot destroys it, the owner's pointer at `this + offset` as the second argument.
// Every call passes the argument registers the original sets before the `jal` (a0-a3 in order); the ones it leaves alone
// keep the caller's value, which is what the callee saw. A `jal`'s delay slot runs before the call, so the stores that sit
// there (a vtable word, a list link) happen first. v0 is set as the original leaves it on every exit path. No names: none
// has evidence.
//
// Dropped after the synthetic gate, never compared (every generated case faults in the original, which the harness cannot
// compare, and no route reaches them): 0x08A21A4C, 0x089C6B20, 0x08B10348, 0x08A61240, 0x08927B84, 0x089B4D50,
// 0x08B32950 (its callee reaches a sceNet import), 0x08A357FC, 0x08A8123C, 0x089BFD4C, 0x0899E24C, 0x0887E6F0, 0x0892BC00.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// v0 / v1 / f0 of the callee stay in the context: the next instruction of the original sees them, and a callee that sets no
// v0 hands the caller's own v0 on (the caller's v0 is what call_guest starts the callee with).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
// A guest call with the argument registers set the way the original sets them before the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments);
}

// s0-s3 are callee-saved: the original keeps `this` and its arguments in them across calls and puts the caller's values
// back before it returns or tail-calls.
struct SavedS {
    AllegrexContext &ctx;
    u32 s0, s1, s2, s3;
    explicit SavedS(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]), s2(c.gpr[18]), s3(c.gpr[19]) {}
    ~SavedS() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
        ctx.gpr[18] = s2;
        ctx.gpr[19] = s3;
    }
};

// f20 / f21 likewise: the original parks the float argument in them and reloads f12 from f20 before it leaves.
struct SavedF {
    AllegrexContext &ctx;
    float f20, f21;
    explicit SavedF(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~SavedF() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// 0x08B557B0 (12): copies f12-f15 into a 0x20-byte frame and passes the frame and its upper half by address, so the callee
// reads the four floats as two pairs. v0 = the callee's result.

// 0x08ADF83C (17): found = 0x08ADDD88(a0, 0x08C91130, f12); when it is non-null, 0x08ADF670(found, 0, f12).

// 0x089947C4 (19) and 0x0899485C (19): the word at +0x118 / +0x11C, read between a lock and an unlock of 0x08CF4470
// (the load sits in the second call's delay slot, so it happens before it).
void locked_word_reader(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B344E0u, {0x08CF4470u});
    const u32 value = word(rt, self + offset);
    call_set(rt, ctx, 0x08B3457Cu, {0x08CF4470u});
    ctx.gpr[2] = value;
}

// 0x08931F48 (21) and 0x08931F9C (21): vtable 0x08CC67A8, the empty 0x0893168C(this, a1, a2, a3) — it only clears
// word(this + 0x18), so a1 still holds its argument afterwards — then a tail call of 0x08931D70(this, a1, a2, a3).
void initialise_three_arguments(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    {
        SavedS saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[18] = second;
        ctx.gpr[19] = third;
        put(rt, self, 0x08CC67A8u);
        call_set(rt, ctx, 0x0893168Cu, {self, ctx.gpr[5], second, third});
    }
    tail_call(ctx, 0x08931D70u, {self, ctx.gpr[5], second, third});
}

// 0x089B7124 (21): vtable 0x08CCAC10, second vtable 0x08CCAE6C at +0x38, 0x08A5B9EC on +0x134, +0x130 and +0x12C,
// tail 0x089A29E4(this).
void func_089B7124(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        SavedS saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CCAC10u);
        put(rt, self + 0x38u, 0x08CCAE6Cu);
        call_set(rt, ctx, 0x08A5B9ECu, {self + 0x134u});
        call_set(rt, ctx, 0x08A5B9ECu, {self + 0x130u});
        call_set(rt, ctx, 0x08A5B9ECu, {self + 0x12Cu});
    }
    tail_call(ctx, 0x089A29E4u, {self});
}

// 0x088C6454 (22): vtable 0x08CC3348, then a 0x18-byte block from 0x08B62344(0x18) filled with vtable 0x08CC3420, five zero
// words, a zero byte at +0x14, and stored at word(this + 4). v0 = the block.

// 0x08ABA064 (22): vtable 0x08CD5FB8, a list node at this + 4 linked in front of word(0x08D77180) (the link store is the
// jal's delay slot), 0x08C3C138(this + 0xC, this), then word(this + 0x18) = -1 and v0 = -1.

// 0x08B1CF70 (22): vtable 0x08CD9350, 0x08B28DCC(this + 4), then the two arguments at +0x2C / +0x30 and a zero at +0x34.
// v0 = the constructor's result.

// 0x08B2C9B0 (22): vtable 0x08CDA710, 0x08B2C2C8(this + 0x58), then a tail call of 0x08B2C8A0(this, a1, a2).

// 0x08845A78 (24): vtable 0x08CBD678, then the block at word(this + 0x18) is destroyed through the first slot of its
// vtable (a0 = block, a1 = word(this + 0x14)) and both words are cleared, then a tail call of the base destructor with this.

} // namespace
} // namespace new_batch_main_1
} // namespace gt::game

#define MAIN1(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1::name, gt::ReturnKind::kind)
MAIN1(0x089B7124u, func_089B7124, Word);
