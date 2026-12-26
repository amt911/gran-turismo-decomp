// Main-session batch 1609: 30 functions re-drafted from the batch-11 drafts that mismatched the gate or were skipped twice.
// Structured C from tools.disasm: each delay slot runs before its call or jump (a `beqz` slot runs on both paths), v0 / v1 /
// f0 end as the asm leaves them on every exit (a `lui v0` the body does not reuse is kept), and every argument register a
// callee reads is set before the `jal`. Addresses are the relocated ones tools.disasm prints. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1609 {
namespace {

using namespace gt::game::hot;
using u32 = std::uint32_t;

// v0 / v1 / f0 of a call stay in the context as the callee left them: a callee that never writes v0 hands the caller's value on.
inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call with a0-a3 set as the original sets them before the `jal`, in order; a register not listed keeps its value.
inline u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 address,
                    std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result.v0;
}
// The same with $f12-$f15 as well.
inline u32 call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 address,
                     std::initializer_list<u32> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result.v0;
}
inline void put8(psprecomp::Runtime &rt, u32 address, u32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}

// s0 / s1 are callee-saved: the bodies that set them put the caller's values back before they return.
class SavedRegisters {
public:
    explicit SavedRegisters(psprecomp::AllegrexContext &ctx) : ctx_(ctx), s0_(ctx.gpr[16]), s1_(ctx.gpr[17]) {}
    ~SavedRegisters() {
        ctx_.gpr[16] = s0_;
        ctx_.gpr[17] = s1_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 s0_;
    u32 s1_;
};

// --- tagged objects: a tag byte at +4 and a vtable word at +0, then a tail call on the object + 8 ----------------------------

// `sb` stores the tag at +4; the word at +4 is read back with its upper 24 bits cleared (`ins`), so it is the tag, and stored.
// v0 is the vtable and v1 the object; a2 is left as the tag the stored word holds.
void tagged_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 tag, u32 vtable, u32 tail) {
    const u32 self = ctx.gpr[4];
    put8(rt, self + 0x4u, tag);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = self;
    put(rt, self, vtable);
    ctx.gpr[6] = tag;
    put(rt, self + 0x4u, tag);
    tail_call(ctx, tail, {self + 0x8u});
}
// --- v = func_08A5D444(a0, a1), then a tail call with (a1, v) ----------------------------------------------------------------

// 0x08A80288 / 0x08A86C50: s0 = a1 is kept across the call; the tail callee gets s0 and the call's answer.
void swap_into_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 tail) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 answer;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = second;
        answer = call_set(rt, ctx, 0x08A5D444u, {first, second});
    }
    tail_call(ctx, tail, {second, answer});
}
// --- a call with a second argument, then the object itself as the result -----------------------------------------------------

// s0 = a0; the call gets (a0, second) and a2/a3 as they came; v0 = the object. `second` is computed by the caller, before the
// argument registers are written.
void call_with_second_then_self(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, u32 second) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    ctx.gpr[5] = second;
    (void)call_set(rt, ctx, target, {self, second});
    ctx.gpr[2] = self;
}
// 0x08BB8B40 / 0x08BB8B6C / 0x08BB8B98 / 0x08BB8D28 / 0x08BB8E40 (a0, a1): func_088F19DC(a0, a1, N) runs, then v0 = a0.
void call_with_third_then_self(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 third) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    (void)call_set(rt, ctx, 0x088F19DCu, {self, second, third});
    ctx.gpr[2] = self;
}
// --- the object and its first word / vtable slot -----------------------------------------------------------------------------

// --- the singleton's slot ----------------------------------------------------------------------------------------------------

// 0x08AD08A4 shape: the first call runs under a 0x10 frame with no arguments set; then `lui v0` (0x08D00000 is the
// high half of the singleton 0x08CFFAAC, relocated) overwrites v0, the singleton is loaded from v0 + LO, its vtable goes to
// v1, and slot `slot` is tail-called with the singleton. v0 is left as the lui set it.
void singleton_slot_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first_call, u32 slot) {
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_set(rt, ctx, first_call, {});
    }
    ctx.gpr[2] = 0x08D00000u;
    const u32 object = word(rt, 0x08CFFAACu);
    ctx.gpr[4] = object;
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    tail_call(ctx, word(rt, table + slot), {object});
}
// 0x08B193CC (a0 = object, a1): s0 = a0 is kept; func_08B1935C(a0, a1) answers, then func_08B18C78(object, answer) is a tail call.

// 0x08B2E030: a 64-bit value. func_08B2DF58() answers v1:v0 (the low word in v0, the high in v1); the low word gets 0x7E90
// added, and v1 gets the carry out of that add. v0 and v1 both return.

// 0x08A8DBF8 / 0x08A8DC28 / 0x08A8DC58 / 0x08A8DC88 (a0, a1): func_08A8DB94(&local, a0, a1, N) fills a 0x20 local, which
// func_08A5B9EC(&local) releases; v0 = that second call's result.
void build_and_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 kind) {
    GuestFrame frame(ctx, 0x20u);
    (void)call_set(rt, ctx, 0x08A8DB94u, {frame.at(0u), ctx.gpr[4], ctx.gpr[5], kind});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x0888B85C (a0, a1, a2): a 0x1C-byte record at sp gets 0x1C, a1 at +8 and a2 at +0xC; func_088936A4(a0[0x18], &record) runs
// and its result is the return value. The delay slot loads a0[0x18] before the jump; v0 = 0x1C is the last value set before it.

} // namespace
} // namespace new_batch_main_1609
} // namespace gt::game

#define NEW_MAIN_1609(address, name, kind) \
    GT_DECOMP(address, gt::game::new_batch_main_1609::name, gt::ReturnKind::kind)

