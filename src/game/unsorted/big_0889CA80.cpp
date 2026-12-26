// Big function 0x0889CA80 (byte-identical code to 0x0889C2C0 at another address; a0 = out {object, control block}, a1 = host object (virtuals +0xFC and +0x104), a2 / a3 = the
// two blocks the object copies, t0 = flag byte, t1 = the user word handed on): builds a 0xBA0-byte object (constructor
// 0x08BACF7C(object, a2, a3)), wraps it in a 0x10-byte control block {vtable 0x08CC23B8, 1, 1, object}, links the shared
// pointer with 0x08B8E380 and registers its sub-tasks, each under a name that 0x088A0DD4(kind, 0, host->virtual 0x104(),
// buffer, 0x20) formats into the 0x20-byte buffer at frame +0x24:
//   * kind 4 (flag byte 0) or 5: 0x0890A188(object + 0x20, a2, buffer, 0x08CA08BC, 0, t1, {object, control});
//   * kind 6 or 7: 0x0890A78C(object + 0x28, a2, buffer, 0, t1, {object, control});
//   * kind 0xA: 0x08BAC9EC(object + 0x58, a2, buffer, 0x08CA08C4, t1, 0x08BAC228, 0x10, {0, 0});
//   * when host virtual +0xFC answers non-zero, kind 3: 0x0890A78C(object + 0x60, a3, buffer, 0, t1, {object, control}).
// Each {object, control} pair held in the frame is retained before and released after its call.
// NOT decompiled: the path where the control block's allocation returns null (0x0889C358..0x0889C6DC, the inline
// destructor of the half-built object); operator new never returns null in the game, and no gate case reaches it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0889CA80 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;


u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// jalr through slot `slot` of the vtable of `value`; v1 = the table, v0 = the slot (what the asm loads last).
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 value, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, value);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// One more reference on a non-null holder (ll/sc: v0 = 1 afterwards).
void retain(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    put(rt, value + 4u, word(rt, value + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// Drops one reference; the virtuals run as the counters reach zero.
void release(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    const u32 count = word(rt, value + 4u);
    put(rt, value + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, value, 0x08u, {value});
    const u32 weak = word(rt, value + 8u);
    put(rt, value + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, value, 0x0Cu, {value});
}


} // namespace
} // namespace big_0889CA80
} // namespace gt::game

