// Main-session batch 896: the object-factory copies at their second (duplicate) addresses, one lock-guarded bit read,
// and one tail-call wrapper. Each body is written from tools.disasm; none of these was reached with useful inputs
// before (the factories need a holder pointer for their `out` argument, see shapes_main896.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_896 {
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

// The allocator every factory here calls first (size in a0, align 4 in a1) and the lock word the two calls of the
// guarded getter take in a0.
constexpr u32 kAllocate = 0x08A5BC20u;
constexpr u32 kLockWord = 0x08CF3EF0u;

// make_instance(out, size, construct, init): a fresh object of `size` bytes, constructed in place, then handed to
// init(out, &object) through one stack slot — the store sits in init's call delay slot, and v0 is init's answer.
void make_instance(Runtime &rt, AllegrexContext &ctx, u32 size, u32 construct, u32 init) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = call(rt, ctx, kAllocate, {size, 4u});
    call(rt, ctx, construct, {object});
    put(rt, block, object);
    ctx.gpr[2] = call(rt, ctx, init, {out, block});
}

// 0x08938260 (a0 = output, a1 = bitfield selector, a2 = index): a3 = the word func_08B35F60 picks out of
// (a1 & ~3), and the work continues in a tail call of func_08938088 with a0..a3 as they were.

} // namespace
} // namespace new_batch_main_896
} // namespace gt::game

#define NEW896(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_896::name, gt::ReturnKind::kind)
