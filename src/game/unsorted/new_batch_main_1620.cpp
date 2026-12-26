// New batch main-1620 (main-session batch 1620, unverified draft). Structured C from tools.disasm; every function
// here was read against its asm. Redrafts of the gate's mismatches had no gate detail in drafts/fix_info.txt, so each
// one was re-derived from the asm (v0 on exit, delay slots before the call, argument registers the callee reads).
// Before registering: run the audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1620 {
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

// Restores s0-s7 on exit, as the asm's epilogue does for the registers it saved.
struct SavedS {
    AllegrexContext &ctx;
    u32 s[8];
    explicit SavedS(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8; ++i) s[i] = c.gpr[16 + i];
    }
    ~SavedS() {
        for (unsigned i = 0; i < 8; ++i) ctx.gpr[16 + i] = s[i];
    }
};

// 0x08808CC8 (a0 = arg0, a1, a2 = passed on): allocates 0x1C bytes, sets the vtable and three members, then calls
// the last member's callee with arg0 and the new object's pointer in a 4-byte frame slot; v0 = that result.

// 0x089FA1F4 (a0 = object, a1 = pair of words {begin, end}): allocates end-begin rounded down to 32 bytes, stores the
// begin/end/size pointers, then calls with the pair's first two words and the block; v0 = that result.

// 0x089FA30C (a0 = object, a1 = pair): as 0x089FA1F4, but the last word is the pair's word at +0xC and v0 = that word.

// 0x0884CC98 (a0 = arg0, a1..t1 = args): allocates 0x28 bytes, calls the builder with the block and the args, stores
// its result in a frame slot and passes it to the final callee with arg0; v0 = that callee's result.

// 0x0899C7F4 and 0x0899CA0C: the same shape, calling 0x0899C6E0 / 0x0899C900 as the builder.

// 0x089C3B74 (a0 = out, a1, a2 = args, f12 / f13 = floats): allocates 0x2C bytes, calls the builder with the block,
// a1, a2 and the two floats, stores its result for the final callee (a0 = out, a1 = frame slot); f20 / f21 kept.

// 0x08AFB6B4 and 0x08AFB74C (identical bodies): the base constructor on a0, the vtable, two frame-local helpers
// (0x08AFB4B4 and 0x08AFB0F8 with the frame), then the final call with a0 and the six argument registers.
void build_pair(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x100u);
    const u32 sp = frame.at(0);
    ctx.gpr[16] = self;
    ctx.gpr[17] = a1;
    ctx.gpr[18] = a2;
    ctx.gpr[19] = a3;
    ctx.gpr[20] = t0;
    ctx.gpr[21] = t1;
    call(rt, ctx, 0x08AFB4E8u, {self});
    put(rt, self, 0x08CD7848u);
    call(rt, ctx, 0x08AFB4B4u, {sp});
    call(rt, ctx, 0x08AFB0F8u, {sp});
    call(rt, ctx, 0x08AFAE68u, {self, a1, a2, a3, t0, t1});
}
// 0x08B4F548 (a0 = object, a1 = source pointer): f0 = 0x08C524CC(a1); the two 3-float results go through the frame
// and the 0.9 branch picks the callees; v0 = the last callee's result.
void lerp_pair(Runtime &rt, AllegrexContext &ctx, u32 source, u32 target, u32 below_target, u32 above_target, u32 done) {
    const u32 self = ctx.gpr[4];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0);
    ctx.gpr[16] = source;
    ctx.gpr[17] = self;
    const float t = call_indirect(rt, ctx, target, {source}, {}).f0;
    const float limit = std::bit_cast<float>(0x3F666666u);
    if (t < limit) {
        call(rt, ctx, below_target, {source, sp, sp + 4u, sp + 8u});
        call_indirect(rt, ctx, done, {self}, {float_at(rt, sp), float_at(rt, sp + 4u), float_at(rt, sp + 8u)});
    } else {
        call(rt, ctx, above_target, {source, sp, sp + 4u, sp + 8u});
        call_indirect(rt, ctx, 0x08B4C804u, {self}, {float_at(rt, sp), float_at(rt, sp + 4u), float_at(rt, sp + 8u)});
    }
}
void func_08B4F548(Runtime &rt, AllegrexContext &ctx) {
    lerp_pair(rt, ctx, ctx.gpr[5], 0x08C524CCu, 0x08B50994u, 0x08B5099Cu, 0x08B4C6BCu);
}
void func_08B4F82C(Runtime &rt, AllegrexContext &ctx) {
    lerp_pair(rt, ctx, ctx.gpr[5], 0x08C524CCu, 0x08C52718u, 0x08C52670u, 0x08B4C6BCu);
}

} // namespace
} // namespace new_batch_main_1620
} // namespace gt::game

#define NEW1620(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1620::name, gt::ReturnKind::kind)
NEW1620(0x08B4F548u, func_08B4F548, Word);
NEW1620(0x08B4F82Cu, func_08B4F82C, Word);
