// Main-session batch 1110: thin wrappers (structured C from tools.disasm). Each one saves what the prologue saves, calls with the
// argument registers the callee reads and answers the v0 the asm leaves on every path; the two functions whose tail target is
// outside .text (0x08AC735C -> 0x08C7AA38, 0x08B2DE6C -> 0x08C7AA78) are left out.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1110 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0 is the object across the call; the epilogue restores it.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};

// The output slot is pre-set with a1 and read back afterwards, written or not by the callee (the `sw $a1, 0x0($sp)` at the top).
void lookup_into_slot(Runtime &rt, AllegrexContext &ctx, u32 callee, bool forwards_two) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), ctx.gpr[5]);
    if (forwards_two) {
        call(rt, ctx, callee, {frame.at(0u), ctx.gpr[4], ctx.gpr[6], ctx.gpr[7]});
    } else {
        call(rt, ctx, callee, {frame.at(0u), ctx.gpr[4]});
    }
    ctx.gpr[2] = word(rt, frame.at(0u));
}

// func(a0, a1): the object is returned in v0 after the call.
void call_and_return_self(Runtime &rt, AllegrexContext &ctx, u32 callee, u32 argument1) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call(rt, ctx, callee, {self, argument1});
    ctx.gpr[2] = self;
}

// func(a0, a1, a2, a3): a2 / a3 are the caller's, passed on untouched.
void call_and_return_self4(Runtime &rt, AllegrexContext &ctx, u32 callee) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call(rt, ctx, callee, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    ctx.gpr[2] = self;
}

// func(a0, a1) with the word at +offset of the object cleared afterwards; v0 stays the callee's.
void release_and_clear(Runtime &rt, AllegrexContext &ctx, u32 callee, u32 offset) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call(rt, ctx, callee, {self, ctx.gpr[5]});
    put(rt, self + offset, 0u);
}

// 0x08ACC980 / 0x08ACC9A8: the first call takes a2 as well, the tail call gets the object.

} // namespace

#define NEW1110(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1110::name, gt::ReturnKind::kind)

} // namespace new_batch_main_1110
} // namespace gt::game
