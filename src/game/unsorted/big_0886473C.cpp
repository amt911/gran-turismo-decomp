// Big function 0x0886473C (a0 = the owner object): destroys the range container at +0x4490 / +0x44A0. The three
// words at +0x44A0 are moved into a stack temporary and cleared, the range is destroyed (0x08B8FE44) and its first
// block freed (0x08B35254), 0x08B90024 clears what is left; the temporary's words +0x1C / +0x20 / +0x24 / +0x28
// then go to +0x44AC / +0x44B0 (a shared holder) / +0x44B4 / +0x44B8 (a shared holder). The two temporary holders
// are released, the range is destroyed a second time and the sub-object at +0x4490 is destroyed (0x0896275C).
// A shared holder keeps a retain counter at +4 and a weak counter at +8; the virtual slots +8 / +0xC of the holder
// run when each counter falls from 1 to 0.
// Drafted by the equivalence fuzzer's batch; fixed against the asm: 0x08B35254 is called with a1 = the temporary.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0886473C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kDestroyRange = 0x08B8FE44u;
constexpr u32 kFreeBlock = 0x08B35254u;
constexpr u32 kClearRange = 0x08B90024u;
constexpr u32 kDestroySub = 0x0896275Cu;

// A direct call: v0, v1 and f0 are the callee's afterwards.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// A virtual call through slot `slot` of the holder's vtable: v0 = the slot's function and v1 = the vtable as the
// original's `lw v1,0(s0); lw v0,slot(v1); jalr v0` leaves them; afterwards v0 / v1 are the callee's.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 value, u32 slot) {
    const u32 table = word(rt, value);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, {value}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Drops one reference of the shared holder `value`; the virtuals run as the counters reach zero. v0 follows the
// original: 1 after each successful `sc` / `addiu v0,zero,1`, the callee's result after a virtual.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    const u32 count = word(rt, value + 4u);
    put(rt, value + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, value, 0x08u);
    const u32 weak = word(rt, value + 8u);
    put(rt, value + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, value, 0x0Cu);
}

// Stores `value` in the holder slot, retaining it and releasing the previous holder.
void assign_holder(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    if (value == word(rt, slot)) return;
    if (value != 0u) {
        put(rt, value + 4u, word(rt, value + 4u) + 1u);
        ctx.gpr[2] = 1u;
    }
    release_holder(rt, ctx, word(rt, slot));
    put(rt, slot, value);
}

void func_0886473C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    const u32 temporary = frame.at(0x10u);
    for (u32 i = 0u; i < 7u; ++i) put(rt, temporary + i * 4u, 0u);
    if (self + 0x44A0u != temporary) {
        const u32 first = word(rt, self + 0x44A0u);
        const u32 second = word(rt, self + 0x44A4u);
        const u32 third = word(rt, self + 0x44A8u);
        put(rt, self + 0x44A0u, 0u);
        put(rt, self + 0x44A4u, 0u);
        put(rt, self + 0x44A8u, 0u);
        put(rt, frame.at(0x0Cu), third);
        put(rt, frame.at(0x04u), first);
        put(rt, frame.at(0x08u), second);
        ctx.gpr[2] = first;
        call(rt, ctx, kDestroyRange, {first, second, frame.at(0x01u), third});
        const u32 begin = word(rt, frame.at(0x04u));
        if (begin != 0u) call(rt, ctx, kFreeBlock, {begin, temporary});
        call(rt, ctx, kClearRange, {self + 0x44A0u, temporary});
        ctx.gpr[2] = word(rt, frame.at(0x1Cu));
        put(rt, self + 0x44ACu, ctx.gpr[2]);
        assign_holder(rt, ctx, self + 0x44B0u, word(rt, frame.at(0x20u)));
        ctx.gpr[2] = word(rt, frame.at(0x24u));
        put(rt, self + 0x44B4u, ctx.gpr[2]);
        assign_holder(rt, ctx, self + 0x44B8u, word(rt, frame.at(0x28u)));
    }
    release_holder(rt, ctx, word(rt, frame.at(0x28u)));
    release_holder(rt, ctx, word(rt, frame.at(0x20u)));
    call(rt, ctx, kDestroyRange, {word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), frame.at(0x00u)});
    const u32 begin = word(rt, frame.at(0x10u));
    if (begin != 0u) call(rt, ctx, kFreeBlock, {begin, word(rt, frame.at(0x14u))});
    call(rt, ctx, kDestroySub, {self + 0x4490u});
}

} // namespace
} // namespace big_0886473C
} // namespace gt::game

GT_DECOMP(0x0886473Cu, gt::game::big_0886473C::func_0886473C, gt::ReturnKind::Word);
