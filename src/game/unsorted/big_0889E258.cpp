// 0x0889E258 (a0 = the owner, a1 = a counted pointer pair {raw, control block}): installs a callback record in the
// owner's lock-protected slot. The control block's use count (+4) is raised twice around reading the owner's lock
// object (word +0x24) and the lock (0x08B34888) is taken. When the lock object's word +0x2C is zero 0x0889DE18(owner)
// runs instead. Otherwise the count is raised again, a 16-byte record (vtable 0x08CC2530, owner, raw, control; its
// count raised once more) is allocated with operator new, the slot at lock+0x34 is replaced (a previous holder is
// notified through its vtable slot 0 and cleared) and its second word becomes the once-initialised function-local
// static at 0x08D75F10 (guard 0x08D75F08, vtable 0x08CC2560), then one reference is dropped. The lock is released
// (0x08B34B24) and the two references taken at the start are dropped: a count reaching zero runs the control block's
// slot 8 (dispose) and, when the weak count (+8) also reaches zero, slot 0xC (destroy; a tail jump the last time).
// Written by hand from tools.disasm (draft reps-0889E258-1).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0889E258 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;  // a1 as the callee left it: a later call the original makes without setting a1 reads it
    return result.v0;
}
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address and v1 = the vtable.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    return call(rt, ctx, target, arguments);
}

// ll/sc increment / decrement of a count word; the decrement answers the value before.
void increment(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

} // namespace
} // namespace big_0889E258
} // namespace gt::game

