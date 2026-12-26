// Main-session batch 1123 (28 functions, draft only, unverified): structured C from tools.disasm.
// Shapes: allocate(size, 4) -> constructor -> store the object in a guest local -> hand the local and `this` to a sink;
// vtable constructors; a few tail calls. Functions with 64-bit or FPU results are not in this batch.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1123 {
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

// Shape shared by eleven functions: block = allocate(size, 4); object = ctor(block, arg); local = object;
// sink(this, &local). v0 is the sink's result, as the asm leaves it.
void allocate_construct_store(Runtime &rt, AllegrexContext &ctx, u32 size, u32 ctor, u32 arg, u32 sink) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, kAllocate, {size, 4u});
    const u32 object = call(rt, ctx, ctor, {block, arg});
    put(rt, frame.at(0u), object);
    call(rt, ctx, sink, {self, frame.at(0u)});
}

// Three-word tail variant: block = allocate(size, 4); object = ctor(block, 0, arg, 0x10); local = object; sink(this, &local).
void allocate_construct_store_wide(Runtime &rt, AllegrexContext &ctx, u32 size, u32 ctor, u32 arg) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, kAllocate, {size, 4u});
    const u32 object = call(rt, ctx, ctor, {block, 0u, arg, 0x10u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// Shape of 08A7C8A4 / 08A7C910 / 08A7C97C: fill(&slot); transfer(&object, &slot, a2); release(this, object); destroy(&slot).
void fill_transfer_release(Runtime &rt, AllegrexContext &ctx, u32 fill, u32 transfer) {
    const u32 self = ctx.gpr[4];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 object = frame.at(4u);
    call(rt, ctx, fill, {slot});
    call(rt, ctx, transfer, {object, slot, a2});
    call(rt, ctx, 0x08A7C5C8u, {self, object});
    call(rt, ctx, 0x08A5B9ECu, {object});
    call(rt, ctx, 0x08A69D68u, {slot});
}

// 0x08A8956C: allocate 0x148, construct with a1, store the object, sink 0x08A71E10.

// 0x08A89EB0: allocate 0x18, construct with a1, sink 0x08A76AB4.

// 0x08A940BC: allocate 0x28, construct with a1, sink 0x08A71E10.

// 0x08A95150: allocate 0x24, construct with (0, a1, 0x10), sink 0x08A76AB4.

// 0x08A96060: allocate 0x18, construct with a1 sign-extended from a byte, sink 0x08A76AB4.

// 0x08A97A0C: allocate 0x18, construct with a1 & 0xFF, sink 0x08A76AB4.

// 0x08A98C7C: allocate 0x24, construct with a1, sink 0x08A76AB4.

// 0x08AB01CC: allocate 0x18, construct with a1 & 0xFFFF, sink 0x08A76AB4.

// 0x08AB1950: allocate 0x18, construct with a1 & 0xFF, sink 0x08A76AB4.

// 0x08AB2EB0: allocate 0x28, construct with a1, sink 0x08A70EC8.

// 0x08AB59A8: allocate 0x20, construct with a1, sink 0x08A7026C.

// 0x08AB62EC: allocate 0x28, construct with a1, sink 0x08A70EC8.

// 0x08ADB0D8: three calls with no arguments but 0x08D40610 and 0; v0 = the last call's result.

// 0x08B1CCC0: spills a2..t3 into a 0x40-byte frame (a2 at +0x28 ... t3 at +0x3C) and passes &spill as the 3rd-argument
// pointer; the first call takes this->[0] and this->[4] and the spilled a1; then 0x08B1CB80(this); v0 = its result.

// 0x08B1F414: two embedded self-pointers and two calls to 0x08B34DA8 on this+8 and this+0x18, then tail call on this+0x28.

// 0x08B779F0: call 0x08C7A838; v0 = its result.

// 0x08A7C8A4: fill(&slot); transfer(&object, &slot, a2); release(this, object); destroy(&slot).

// 0x08A7C910: as 08A7C8A4 with the transfer 0x08A74A4C.

// 0x08A7C97C: as 08A7C8A4 with the fill 0x08A69B3C.

} // namespace
} // namespace new_batch_main_1123
} // namespace gt::game

#define NEWM1123(address, name) GT_DECOMP(address, gt::game::new_batch_main_1123::name, gt::ReturnKind::Word)
