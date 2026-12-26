// New batch main 1120 (main-session drafts, structured C from tools.disasm, unverified by this session).
// Constructors that run a base constructor and then store a vtable plus a pair of words, allocate-and-assign helpers, and
// lock/body/unlock wrappers that end in a tail call. Registration kinds are Word: every one of them leaves a value in v0 on
// its exit path (the vtable address, a copied word, a callee's result, or the tail target's).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1120 {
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

// this = a0: the base constructor runs first, then the word pair at +0x18/+0x1C of the source (a1) is copied in and the
// vtable is stored at +0. v0 is the copied first word (0x08A82B8C, 0x08A8A8D8, 0x08A8A924).
void copy_pair_then_vtable(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, base, {self, source});
    const u32 first = word(rt, source + 0x18u);
    const u32 second = word(rt, source + 0x1Cu);
    put(rt, self + 0x18u, first);
    put(rt, self + 0x1Cu, second);
    put(rt, self, vtable);
    ctx.gpr[2] = first;
}

// this = a0, the two words arrive in a2/a3 and are stored at +0x18/+0x1C after the base constructor; v0 = the vtable
// (0x08A5D750, 0x08A82AA0, 0x08A8A838).
void store_pair_then_vtable(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, base, {self, ctx.gpr[5], second, third});
    put(rt, self + 0x18u, second);
    put(rt, self + 0x1Cu, third);
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}

// this = a0: alloc(size, 4), construct the block, hand its address (the local at sp+0) to finish(this, &local); v0 = finish's
// (0x08A60ED0, 0x08A62B48, 0x08A81444, 0x08A9417C, 0x08A98AC0).
void allocate_then_assign(Runtime &rt, AllegrexContext &ctx, u32 size, u32 construct, u32 finish) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    call(rt, ctx, construct, {block});
    put(rt, frame.at(0u), block);
    const u32 result = call(rt, ctx, finish, {self, frame.at(0u)});
    ctx.gpr[2] = result;
}

// this = a0: lock(this + lock_offset), run body(this), unlock(lock); v0 = body's result
// (0x08B1F968, 0x08B1FB14, 0x08B1FB60).
void locked_body(Runtime &rt, AllegrexContext &ctx, u32 lock_offset, u32 body, u32 unlock) {
    const u32 self = ctx.gpr[4];
    const u32 lock = self + lock_offset;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 result = call(rt, ctx, body, {self});
    call(rt, ctx, unlock, {lock});
    ctx.gpr[2] = result;
}

// 0x08B10C24: lock(this + 0x14), body(this, a1), then the tail call is the unlock with the lock's address.

} // namespace
} // namespace new_batch_main_1120
} // namespace gt::game

#define NEW1120(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1120::name, gt::ReturnKind::kind)
