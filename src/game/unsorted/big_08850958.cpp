// 0x08850958 (a0 = the Adhoc result holder, a1 = unused, a2 = argc, a3 = argv): an Adhoc native taking two arguments,
// a value object (argv[0]) and an Adhoc array (argv[1], cast to its class by 0x08A98674 -> 0x08A985C8). The value's
// virtual method +0x3C answers the point count; the array's 11 elements each answer a halfword through their virtual
// method +0x3C and fill shorts[1..11] (shorts[0] is zero). 0x08949730(count, shorts, lows, highs) derives two 12-short
// tables from them (a scaled copy and a running minimum / maximum); both are boxed with 0x08A85B1C into two new 12-element
// arrays (0x08A98C1C), the two arrays go into a new 2-element array (0x08A98C1C) and that array is assigned to the
// result holder. The 0x08A5BB7C error stub is a `jr ra`, so a null object goes on and faults reading through null.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08850958 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Virtual method +0x3C of `object` (a0 = the object): the original loads the target into v0 and the table into v1.
u32 call_value(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x3Cu);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    return call(rt, ctx, target, {object});
}

// `if (slot != &source) slot = source` for an Adhoc Ref: 0x08A5BAD8(slot, the Ref's object).
void assign(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 source) {
    if (slot != source) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, source)});
}

} // namespace
} // namespace big_08850958
} // namespace gt::game

