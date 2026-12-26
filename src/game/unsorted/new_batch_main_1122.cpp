// Main-session batch 1122 (draft, unverified). Structured C from tools.disasm; no gate has run on these.
// Skipped (not drafted): 08ADFA18, 08ADFA70 and 08A5BD34 (varargs spills), 08B28FDC and 08A87E8C (float arguments),
// 08ABDEEC (vtable dispatch with a variadic tail; no input shape can make the vtable slot valid).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1122 {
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

// Allocate a block (0x08A5BC20, size and align 4), build the value in it with `build`, store the result in a local
// and pass &local with a0 (the object) to `store`; v0 is that last call's result.
void alloc_build_store(Runtime &rt, AllegrexContext &ctx, u32 size, u32 build, u32 argument, u32 store) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    const u32 built = call(rt, ctx, build, {block, argument});
    put(rt, frame.at(0u), built);
    call(rt, ctx, store, {self, frame.at(0u)});
}

// Build a text object in a local (0x08B37640 takes the value as a third argument), read the owner's word at +0x20
// before the measure call, measure the local (0x08B35F60) and hand the owner, the local and the measure to 0x08BEED1C.
void text_value_then_pass(Runtime &rt, AllegrexContext &ctx, u32 text, u32 value) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 temp = frame.at(0u);
    call(rt, ctx, 0x08B37640u, {temp, text, value});
    const u32 owner = word(rt, self + 0x20u);
    const u32 measured = call(rt, ctx, 0x08B35F60u, {temp});
    call(rt, ctx, 0x08BEED1Cu, {owner, temp, measured});
    ctx.gpr[2] = self;
}

} // namespace

} // namespace new_batch_main_1122
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1122::name, gt::ReturnKind::kind)
