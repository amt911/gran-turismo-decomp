// Big function 0x08889628: copy-assigns a container of intrusive reference-counted pointers (this = a0, source = a1).
// 0x08889244 prepares this from the source; the source's +0x10 count picks the sub-container at this+0x40, whose
// 0x44-byte block is 12*count+0x10 past this. Its pointer range is appended or assigned a range (0x08BA9DB8 /
// 0x08BA9710), the appended temporary is released, and then every element is copied: 0x088884C4 answers each
// {value, fresh} pair, fresh is counted twice on the assignment path (as the original does), the old pointer in the
// element's +4 is released with the new one stored in its slot right after the old +4 count dropped (the original's
// store sits in the delay slot of the branch around the destructor call), and the temporary is released again.
// v0 is what the last executed call or refcount store left, as in the original; $a1 is what the last call left (the
// release virtuals are handed that stale register, not the value).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08889628 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 and a1 hold the callee's, as after the original's `jal` / `jalr`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The ll/sc decrement of a count: the value before it (a real `sc` leaves 1 in v0 on success).
u32 refcount_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;
    return old;
}
void refcount_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[2] = 1u;
}
// A `lw v0, slot(vtable); jalr v0` call on a reference-counted object (a0 = the object, a1 = the stale register).
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    call(rt, ctx, target, {object, ctx.gpr[5]});
}
// One intrusive reference dropped: -1 at +4; on the last one the destructor at vtable slot 8 runs, then -1 at +8;
// on that last one the deallocator at vtable slot 0xC runs.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, ctx, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u);
    if (refcount_decrement(rt, ctx, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu);
}

} // namespace

} // namespace big_08889628
} // namespace gt::game

