// Big function 0x08AE740C (a0 = a handle object: ring links {next, prev} at +0/+4, a state word at +0xC, the owner
// id (halfword) at +0x34, a signed count byte at +0x36 and a table of halfword slot ids at +0x38 + 2 * i).
// A teardown: the sub-object at +0x14 is reset (0x08AE6E4C), every slot id of the table that is not negative has
// its entry in the 0x38-byte table at 0x08D41B6C released (0x08AEF874, then 0x08AEF1A8 clears bit 0 of the entry's
// byte +4), the owner id (when not negative) is released by 0x08ADC230, the state word is cleared and the object is
// moved out of its ring and put at the head of the ring whose head word is 0x08D409A4.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE740C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kResetSubobject = 0x08AE6E4Cu;
constexpr u32 kReleaseEntry = 0x08AEF874u;
constexpr u32 kClearEntryBit = 0x08AEF1A8u;
constexpr u32 kReleaseOwner = 0x08ADC230u;
constexpr u32 kRingHead = 0x08D409A4u;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's; the argument registers hold what the caller set.
void call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

} // namespace

void func_08AE740C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);  // the original's register save area: callees run below it

    call_set(rt, ctx, kResetSubobject, {self + 0x14u});
    for (s32 index = 0; index < signed_byte(rt, self + 0x36u); ++index) {
        const u32 slot_address = self + 0x38u + 2u * static_cast<u32>(index);
        const s32 slot = signed_half(rt, slot_address);
        if (slot >= 0) {
            call_set(rt, ctx, kReleaseEntry, {static_cast<u32>(slot), 3u, 0u, 0u});
            call_set(rt, ctx, kClearEntryBit, {static_cast<u32>(signed_half(rt, slot_address))});
        }
    }
    const s32 owner = signed_half(rt, self + 0x34u);
    if (owner >= 0) call_set(rt, ctx, kReleaseOwner, {static_cast<u32>(owner)});

    put(rt, self + 0xCu, 0u);
    const u32 next = word(rt, self);
    if (next != self) {
        put(rt, next + 4u, word(rt, self + 4u));
        const u32 previous = word(rt, self + 4u);
        put(rt, self + 4u, self);
        put(rt, previous, next);
        put(rt, self, self);
    }
    const u32 head = word(rt, kRingHead);
    put(rt, self + 4u, kRingHead);
    put(rt, head + 4u, self);
    const u32 tail = word(rt, self + 4u);
    put(rt, self, head);
    put(rt, tail, self);
    ctx.gpr[2] = tail;
}

} // namespace big_08AE740C
} // namespace gt::game

GT_DECOMP(0x08AE740Cu, gt::game::big_08AE740C::func_08AE740C, gt::ReturnKind::Word);
