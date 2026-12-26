// Main-session batch 1148 (5 functions, draft only, unverified): structured C from tools.disasm.
// Shape: block = allocate(size, 4); ctor(block, arg); local = block; sink(this, &local).
// The constructors return their vtable in v0, not the object: the asm's `addu $s0, $v0, $zero` sits in the
// delay slot of the ctor `jal`, so it captures the *allocator's* v0 (the block) before the call runs.
// The local handed to the sink is the block, and v0 is the sink's result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1148 {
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

// block = allocate(size, 4); ctor(block, arg); local = block; sink(this, &local); v0 = the sink's v0.
void allocate_construct_store(Runtime &rt, AllegrexContext &ctx, u32 size, u32 ctor, u32 arg, u32 sink) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    call(rt, ctx, ctor, {block, arg});
    put(rt, frame.at(0u), block);
    call(rt, ctx, sink, {self, frame.at(0u)});
}

} // namespace
} // namespace new_batch_main_1148
} // namespace gt::game

#define NEW1148(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1148::name, gt::ReturnKind::kind)
