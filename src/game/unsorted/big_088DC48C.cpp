// 0x088DC48C (a0 = the scene object `self`): the end-of-update refresh of a race scene (the layout: +0x14 the
// entity owner, +0x148 / +0x14C / +0x5CC the three listener objects, +0x154 an effect, +0x594 a recorder, +0x5C8 a
// holder, +0x618 two small tables, +0x640 the record writer, +0x130 the state block). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088DC48C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_of(u32 value) { return static_cast<s32>(value); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// A guest call with its argument registers (a0-a3, t0-t3) set as the original sets them before the jal, and
// v0 / v1 / f0 left in the context as the callee leaves them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (an empty virtual
// returns its target, not the caller's previous v0).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}
// The word at `offset` of the object's vtable (the word at object[0]).
u32 slot_of(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// ---------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------

} // namespace
} // namespace big_088DC48C
} // namespace gt::game

#define BIG088DC48C(address, name, kind) GT_DECOMP(address, gt::game::big_088DC48C::name, gt::ReturnKind::kind)
