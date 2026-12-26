// Main-session batch 1141 (draft, unverified): functions an earlier draft (batch 1122) mismatched the gate on.
// Structured C from tools.disasm; each body fixes the difference the gate reported against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1141 {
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

// `jal 0x08A5BC20` allocates the block, `build` constructs on it, and the word that goes into the local is the block
// pointer: the delay slot `addu s0, v0` of the build call runs before it, so it keeps the allocation, not the
// constructor's v0 (the constructor returns its vtable). 0x08A76AB4 then takes the object and the local's address;
// v0 is that last call's.
void alloc_build_store(Runtime &rt, AllegrexContext &ctx, u32 size, u32 build, u32 argument, u32 store) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    call(rt, ctx, build, {block, argument});
    put(rt, frame.at(0u), block);
    call(rt, ctx, store, {self, frame.at(0u)});
}

} // namespace

} // namespace new_batch_main_1141
} // namespace gt::game

#define NEW1141(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1141::name, gt::ReturnKind::kind)
