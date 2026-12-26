// New batch main-895 (functions the gate could not feed useful inputs before the shape lines below existed).
// Hand-written structured C from tools.disasm; every call passes the argument registers the callee reads, the frame is
// the prologue's `addiu sp`, and v0 is the asm's v0 on the single exit path of each function.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_895 {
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
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// func_08A11E74 / func_08A11EC0 (a0 = object, 0x10 frame): the base constructor func_08A76ACC runs first, then the vtable
// 0x08CCC510 and the clear bytes are stored over it; v0 ends as the vtable, which is what the `lui/addiu` pair left there.
void construct_list_node(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    (void)call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CCC510u);
    put8(rt, self + 0x1Du, 1u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put8(rt, self + 0x1Cu, 0u);
    put8(rt, self + 0x1Eu, 0u);
    ctx.gpr[2] = 0x08CCC510u;
}

// The factory shape these functions share (0x20 frame): func_08A5BC20(size, 4) allocates the block, the constructor
// runs on it, and the block goes into the frame word the final "register" call reads through a1. That pointer is
// stored in the jal's delay slot, so it lands before the call. v0 is the registering call's, as the asm leaves it.
void allocate_construct_register(Runtime &rt, AllegrexContext &ctx, u32 size, u32 construct, u32 register_it) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    (void)call(rt, ctx, construct, {block});
    put(rt, frame.at(0u), block);
    (void)call(rt, ctx, register_it, {self, frame.at(0u)});
}

} // namespace
} // namespace new_batch_main_895
} // namespace gt::game

#define NEW895(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_895::name, gt::ReturnKind::kind)
