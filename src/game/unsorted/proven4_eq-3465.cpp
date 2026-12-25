// Main-session batch 3465 (draft for the equivalence proof, tools.equiv). Structured C from tools.disasm.
// Skipped: 08875234 (ll/sc refcount loop over a vtable list), 08A5FFE8 (float arguments and conversions).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3465_p4 {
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

// The vtable slot of object `object` at `offset`: word(word(object) + offset).
u32 vslot(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// 089202E4: float result (f0). A flag word at 0x08CF28A0 decides the final zeroing; v0 is the flag's high half.

// 08B95C50: lazily built static pair of list nodes; returns the address of the second slot.


// 08BEC948: as 08C2A304, first call through t0 returns the object, the result is a float pair printed through a helper.

// 089DCD6C: fills four floats with 1.0 in the stack, then runs over the object's slot table (count from its bounds).

// 08BFAD84: two list operations through a0, then a virtual call on the object at +0x1C; v0 is that call's result.

// 0892A698: sets up a range of 16-byte elements from a list header and calls the element helpers.

// 08A8C72C: walks the list at +0x34 and, per element, calls two helpers; then frees the tail node's block.

// 089E67FC: destructor-shaped: resets the vtable, releases the tail chain and the members, then the base.

// 08BCFEF8: takes a reference on the owner, calls the member through its offset, then drops the owner's references.
void func_08BCFEF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 owner = word(rt, self + 0x2Cu);
    if (owner != 0u) put(rt, owner + 4u, word(rt, owner + 4u) + 1u);
    const u32 a2v = word(rt, self + 0x34u);
    put(rt, self + 0x18u, arg);
    rt.memory().store8(self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 this_adj = base + static_cast<u32>(static_cast<s32>(a2v) >> 1);
    const u32 off = word(rt, self + 0x30u);
    const u32 target = (a2v & 1u) != 0u ? word(rt, word(rt, this_adj) + off) : off;
    call(rt, ctx, target, {this_adj, base, a2v});
    put(rt, self + 0x18u, 0u);
    const u32 s0 = word(rt, self + 0x1Cu);
    if (owner != 0u) {
        const u32 old = word(rt, owner + 4u);
        put(rt, owner + 4u, old - 1u);
        if (old == 1u) {
            call_indirect(rt, ctx, vslot(rt, owner, 8u), {owner});
            const u32 old2 = word(rt, owner + 8u);
            put(rt, owner + 8u, old2 - 1u);
            if (old2 == 1u) call_indirect(rt, ctx, vslot(rt, owner, 0xCu), {owner});
        }
    }
    ctx.gpr[2] = s0;
}

// 08A26F3C: updates the object's cached value at +0x34 (a float scaled to an int, clamped to 999999) and calls its helpers.

} // namespace
} // namespace new_batch_main_3465_p4
} // namespace gt::game

#define NEWMAIN3465(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3465_p4::name, gt::ReturnKind::kind)

NEWMAIN3465(0x08BCFEF8u, func_08BCFEF8, Word);
