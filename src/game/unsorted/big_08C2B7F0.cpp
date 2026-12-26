// 0x08C2B7F0: synthetic-shape verified draft (equiv drafts, fixed against the asm). See config/synth_shapes.txt for the shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_08C2B7F0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The batch files' convention: a guest call whose result ends in v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call that leaves v0/v1/f0 as the callee left them (a 64-bit result, a float result).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call (`lw v1, 0(object); lw v0, slot(v1); jalr v0`), keeping v0/v1/f0 as the callee
// leaves them: the callee starts with v0 = its own address, as the original's `lw v0, slot(v1)` leaves it.
GuestResult call_slot_keep(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                           std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void store16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(load8(rt, address)); }
constexpr u32 kNodeSize = 0xCu;
constexpr u32 kNodeHolder = 8u;
} // namespace
} // namespace big_08C2B7F0
} // namespace gt::game

