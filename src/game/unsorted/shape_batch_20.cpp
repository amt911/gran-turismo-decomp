// shape_batch_20: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_20 {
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

// A float-argument call that returns f0; v0 and v1 are left as the callee did.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.f0;
}

// lwl/lwr and swl/swr: a word at any alignment.
u32 load_any(Runtime &rt, u32 address) {
    u32 value = 0;
    for (u32 i = 0; i < 4u; ++i) value |= static_cast<u32>(rt.memory().load8(address + i)) << (8u * i);
    return value;
}
void store_any(Runtime &rt, u32 address, u32 value) {
    for (u32 i = 0; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}
} // namespace

} // namespace shape_batch_20
} // namespace gt::game

#define SHAPE20(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_20::name, gt::ReturnKind::kind)

