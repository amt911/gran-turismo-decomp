// A decompiled function (hand-written from `tools.disasm 0880BAD8`; no game bytes) that keeps a float in the callee-saved
// $f20 across two calls (saved at sp+0x10, restored before its tail call): used by test_equiv_real.py. The original's
// swc1/lwc1 slot is a caller-private spill slot, like the s-registers' (a call may not overwrite it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
#include <initializer_list>
namespace gt::game::fixture_f20 {
using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A `jal`: afterwards `v0` holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same where the code after the call reads `v1` or `f0`: those are the callee's (a callee that never writes v0 hands the
// caller's own v0 on, which `call_guest` starts it with).
GuestResult call_keeping(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                         std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate (the disasm prints the unrelocated half).

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, u32 mask) : ctx_(ctx), mask_(mask) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i)
            if (mask_ & (1u << i)) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 mask_;
    u32 saved_[8];
};

// The same for one float register (f20 and up are callee-saved).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned reg) : ctx_(ctx), reg_(reg), value_(ctx.fpr[reg]) {}
    ~SavedFloat() { ctx_.fpr[reg_] = value_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned reg_;
    float value_;
};


// 0x0880BAD8 (a0 = object, a1 = a slot, a2 = a slot, f12 = a scale): 0x08B344E0 locks the object, 0x08869BB4(self + 0x30, the
// words at a1 and a2) gets the scale as f12, and 0x08B3457C unlocks it (a tail call). f20 carries the scale over the calls.
void func_0880BAD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const float value = ctx.fpr[12];
    {
        SavedRegisters saved(ctx, 7u);  // s0, s1, s2
        SavedFloat saved_f20(ctx, 20u);
        GuestFrame frame(ctx, 0x20u);
        // The prologue's stores, in asm order: the caller's f20, ra, s2, s1, s0 (the callees read this frame).
        put_float(rt, frame.at(0x10u), ctx.fpr[20]);
        put(rt, frame.at(0xCu), ctx.gpr[31]);
        put(rt, frame.at(0x8u), ctx.gpr[18]);
        put(rt, frame.at(0x4u), ctx.gpr[17]);
        put(rt, frame.at(0x0u), ctx.gpr[16]);
        ctx.fpr[20] = value;
        ctx.gpr[16] = self;
        ctx.gpr[17] = first;
        ctx.gpr[18] = second;
        call(rt, ctx, 0x08B344E0u, {self});
        ctx.fpr[12] = ctx.fpr[20];
        call_keeping(rt, ctx, 0x08869BB4u, {self + 0x30u, word(rt, first), word(rt, second)}, {ctx.fpr[20]});
    }
    // The epilogue restores s0-s2, f20 and sp before the `j` (its delay slot), so the tail callee sees them restored.
    tail_call(ctx, 0x08B3457Cu, {self});
}
}  // namespace gt::game::fixture_f20

GT_DECOMP(0x0880BAD8u, gt::game::fixture_f20::func_0880BAD8, gt::ReturnKind::Word);
