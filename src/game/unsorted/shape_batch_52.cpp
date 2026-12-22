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

// Stores two words at 0x08D4725C and 0x08D47260; a1 = -1 becomes 0x7FFFFFFF and a0 is complemented when -1.
void func_08AF95E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4];
    u32 second = ctx.gpr[5];
    const u32 first = (~value == 0u) ? 0x80000000u : value;
    if (second == 0xFFFFFFFFu) second = 0x7FFFu << 16 | 0xFFFFu;
    put(rt, 0x08D4725Cu, first);
    put(rt, 0x08D4725Cu + 4u, second);
}

// Copies seven words (0x48..0x60) from this[8] into a1.
void func_08C59F8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = word(rt, ctx.gpr[4] + 8u);
    const u32 dest = ctx.gpr[5];
    put(rt, dest, word(rt, source + 0x48u));
    put(rt, dest + 4u, word(rt, source + 0x4Cu));
    put(rt, dest + 8u, word(rt, source + 0x50u));
    put(rt, dest + 0xCu, word(rt, source + 0x54u));
    put(rt, dest + 0x10u, word(rt, source + 0x58u));
    put(rt, dest + 0x14u, word(rt, source + 0x5Cu));
    put(rt, dest + 0x18u, word(rt, source + 0x60u));
}

} // namespace shape_batch_52
} // namespace gt::game

#define SHAPE52(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_52::name, gt::ReturnKind::kind)
SHAPE52(0x08AF95E8u, func_08AF95E8, Void);
SHAPE52(0x08C59F8Cu, func_08C59F8C, Void);
