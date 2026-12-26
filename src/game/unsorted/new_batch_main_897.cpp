// New batch (main session 897): functions the extra seeds made emittable, written as structured C from `tools.disasm`.
// Draft only: the differential gate decides which land. Twenty-nine are one shape: a0 = size, a1 = 4 goes to
// func_08A5BC20 (allocate), the block gets its constructor, the block's address lands at 0(sp) in the registrar call's
// delay slot and the registrar takes (this, &block); v0 is the registrar's answer. The thirtieth (0x089FE4A8) runs the
// base constructor, stores two vtable words into the object and tail-calls func_08A17B10 on its +0x120 sub-object.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_897 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// a0 = size, a1 = 4: func_08A5BC20 allocates the block, `ctor` initialises it, then `registrar` takes (this, &block)
// with the block's address stored at 0(sp). s0 holds the block and s1 this, as in the original, and both come back at
// the exit the frame's `lw`s restore; v0 is the registrar's answer.
void allocate_construct_register(Runtime &rt, AllegrexContext &ctx, u32 size, u32 ctor, u32 registrar) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[17] = self;
        const u32 object = call(rt, ctx, 0x08A5BC20u, {size, 4u});
        ctx.gpr[16] = object;
        (void)call(rt, ctx, ctor, {object});
        put(rt, frame.at(0u), object);
        (void)call(rt, ctx, registrar, {self, frame.at(0u)});
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
}

} // namespace
} // namespace new_batch_main_897
} // namespace gt::game

#define NEW897(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_897::name, gt::ReturnKind::kind)
