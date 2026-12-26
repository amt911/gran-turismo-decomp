// shape_batch_42: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_42 {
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
} // namespace

// Allegrex trunc.w.s: toward zero; NaN and out of range give 0x7FFFFFFF.
[[maybe_unused]] u32 truncate_word(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<u32>(static_cast<s32>(value));
}

// The word at an unaligned address (lwl/lwr, swl/swr).
[[maybe_unused]] u32 load_unaligned(Runtime &rt, u32 address) {
    u32 value = 0;
    for (u32 byte = 0; byte < 4; ++byte) value |= static_cast<u32>(rt.memory().load8(address + byte)) << (byte * 8u);
    return value;
}
[[maybe_unused]] void store_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 byte = 0; byte < 4; ++byte) rt.memory().store8(address + byte, static_cast<std::uint8_t>(value >> (byte * 8u)));
}

} // namespace shape_batch_42
} // namespace gt::game

#define SHAPE42(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_42::name, gt::ReturnKind::kind)
