// shape_batch_52: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_52 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
[[maybe_unused]] inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
[[maybe_unused]] inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
[[maybe_unused]] inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
[[maybe_unused]] inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
[[maybe_unused]] inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
} // namespace

} // namespace shape_batch_52
} // namespace gt::game

#define SHAPE52(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_52::name, gt::ReturnKind::kind)
