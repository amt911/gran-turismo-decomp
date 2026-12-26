// Main-session batch 888: constructor-shaped bodies the earlier seeds emitted but nobody could compare, plus a few
// one-call forwarders. Structured C from tools.disasm, hand-written (no recompiler output).
// The bulk is one shape: base constructor over this, the vtable word stored at +0 and two words zeroed; v0 ends as
// the vtable constant, because the lui/addiu pair that materialises it is the last write to v0. The address the
// vtable constant describes is never read here (only stored), so the constant itself is what the gate sees in v0.
// Two functions (0x0882214C, 0x08822184) build a one-word stack record from a fixed .data word and hand it to the
// constructor as a1; that word is real game data, so the shapes file does not describe it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_888 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0 / s1 as the originals keep them: every body here saves them in its own frame slot and puts them back before it
// returns (or before its tail call), so the caller sees them untouched.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    u32 s1;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]) {}
    ~Saved() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
};

// The constructor shape: base(this), then the vtable word at +0 and two zeroed members (the higher address first,
// as the asm stores them). v0 ends as the vtable constant; the base call's result is overwritten by the lui/addiu.
void construct(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable, u32 zero_high, u32 zero_low,
               bool high_is_byte = false) {
    const u32 self = ctx.gpr[4];
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, base, {self});
        put(rt, self + 0u, vtable);
        if (high_is_byte) {
            rt.memory().store8(self + zero_high, 0u);
        } else {
            put(rt, self + zero_high, 0u);
        }
        put(rt, self + zero_low, 0u);
    }
    ctx.gpr[2] = vtable;
}

// 0x0882214C / 0x08822184: the fixed .data word goes to the first stack slot, a1 = sp, then the base constructor
// takes (this, sp); v0 = this.
void construct_with_stack_word(Runtime &rt, AllegrexContext &ctx, u32 base, u32 source_word) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = self;
    put(rt, frame.at(0u), word(rt, source_word));
    call(rt, ctx, base, {self, frame.at(0u)});
    ctx.gpr[2] = self;
}

// 0x0880BF34: three member destructors (+0x208, +0x30, +0x28 of this), then the frame is dropped and the object
// destructor at 0x08B28DC4 runs as a tail call.

} // namespace
} // namespace new_batch_main_888
} // namespace gt::game

#define NEW888(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_888::name, gt::ReturnKind::kind)
