// New batch main-1596: structured C from tools.disasm for the functions of main-session batch 1596 (drafted, unverified:
// the verdict runs the gate). Skipped as too hard for a draft: 08B57420 (switch through a jump table), 08A58634, 08BDC6EC.
// Atomic ll/sc counts are plain read-modify-writes (the emulated core is single-threaded). Unaligned lwl/lwr pairs are
// composed from byte loads, so they read the same bytes for any alignment.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1596 {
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

// `lw v1,0(object); lw v0,slot(v1); jalr v0` with a0 = object; v0 / v1 are the callee's, as after the jalr.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 target = word(rt, word(rt, object) + slot);
    return call_indirect(rt, ctx, target, {object});
}

// ll/sc add: returns the word's old value.
u32 add_word(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }


} // namespace
} // namespace new_batch_main_1596
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1596::name, gt::ReturnKind::kind)
