// New batch main-1033 (main session draft, unverified): functions earlier drafts skipped as too hard or that
// mismatched the original. Written by hand from `tools.disasm` as structured C.
// Skipped (not registered): 0x08B2531C and 0x08C5E4B0. Both are ~410-instruction machines whose blocks re-enter each
// other through `j` into the middle of another loop (0x08B2531C twice per bit-buffer refill, 0x08C5E4B0 through
// eleven shared tails), so a draft would have to guess the state a re-entry expects instead of translating it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1033 {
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
// A callee that answers 64 bits: v0 is the low word, v1 the high one (func_088D9C70).
GuestResult call64(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the target's own address is in v0 for its prologue).
GuestResult vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + slot), arguments, {});
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The tally of races that ended after their deadline (bumped at 0x088E0D54, cleared at 0x088E0D84).
constexpr u32 kLateFinishes = 0x08CE9C34u;

} // namespace
} // namespace new_batch_main_1033
} // namespace gt::game

#define NEW1033(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1033::name, gt::ReturnKind::kind)
