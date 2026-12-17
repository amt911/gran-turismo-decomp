// Main-session batch 1147 (5 functions, draft only, unverified): re-drafts of batch 1123's allocate-construct-store shapes.
// Each one: block = allocate(size, 4) (0x08A5BC20: sltiu leaves a2 = size < 5 and a3 untouched); object = ctor(block, ...);
// local = object; sink(this, &local). v0 is the sink's result, as the asm leaves it.
// Gate notes from batch 1123 (not yet located in the asm): RAM differences at the block and at this[0] (08A8956C, 08A89EB0,
// 08A95150, 08A96060), a fault at 0x5 (08A940BC). Claude's gate decides whether these pass.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1147_p14 {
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

// The allocator used by every block below: v0 = allocate(size, 4).
constexpr u32 kAllocate = 0x08A5BC20u;

// Shape shared by four functions: block = allocate(size, 4); object = ctor(block, arg, a2, a3); local = object; sink(this, &local).
// The allocator leaves a2 = (size < 5) for the constructor; a3 is the caller's, untouched by the allocator.
void allocate_construct_store(Runtime &rt, AllegrexContext &ctx, u32 size, u32 ctor, u32 arg, u32 sink) {
    const u32 self = ctx.gpr[4];
    const u32 a3 = ctx.gpr[7];
    const u32 residual_a2 = size < 5u ? 1u : 0u;
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, kAllocate, {size, 4u});
    const u32 object = call(rt, ctx, ctor, {block, arg, residual_a2, a3});
    put(rt, frame.at(0u), object);
    call(rt, ctx, sink, {self, frame.at(0u)});
}

// Three-word variant (08A95150): block = allocate(size, 4); object = ctor(block, 0, arg, 0x10); local = object; sink(this, &local).
void allocate_construct_store_wide(Runtime &rt, AllegrexContext &ctx, u32 size, u32 ctor, u32 arg) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, kAllocate, {size, 4u});
    const u32 object = call(rt, ctx, ctor, {block, 0u, arg, 0x10u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// 0x08A8956C: allocate 0x148, construct with a1, store the object, sink 0x08A71E10.

// 0x08A89EB0: allocate 0x18, construct with a1, sink 0x08A76AB4.

// 0x08A940BC: allocate 0x28, construct with a1, sink 0x08A71E10.

// 0x08A95150: allocate 0x24, construct with (0, a1, 0x10), sink 0x08A76AB4.

// 0x08A96060: allocate 0x18, construct with a1 sign-extended from a byte (seb), sink 0x08A76AB4.
// Body written out here (the shared helper above does not spill s0/s1/s2/ra, which this function's asm does):
// prologue spills the caller's s0 (0x10), s1 (0x14), s2 (0x18) and ra (0x1C) before its first call; the epilogue
// reloads them. s2 = self, s1 = seb(a1) live only in registers.
void func_08A96060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_ra = ctx.gpr[31];
    const u32 arg = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[5])));
    const u32 a3 = ctx.gpr[7];
    // The allocator leaves a2 = (size < 5); size is 0x18 here, so a2 = 0.
    const u32 residual_a2 = 0u;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x18u), saved_s2);
    put(rt, frame.at(0x14u), saved_s1);
    put(rt, frame.at(0x10u), saved_s0);
    put(rt, frame.at(0x1Cu), saved_ra);
    ctx.gpr[18] = self;
    ctx.gpr[17] = arg;
    const u32 block = call(rt, ctx, kAllocate, {0x18u, 4u});
    // `addu s0, v0` is the delay slot of this jal: s0 holds the allocator's block, not the constructor's result.
    ctx.gpr[16] = block;
    call(rt, ctx, 0x08A95AACu, {block, arg, residual_a2, a3});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[31] = saved_ra;
}

} // namespace
} // namespace new_batch_main_1147_p14
} // namespace gt::game

#define NEWM1147(address, name) GT_DECOMP(address, gt::game::new_batch_main_1147_p14::name, gt::ReturnKind::Word)
NEWM1147(0x08A96060u, func_08A96060);
