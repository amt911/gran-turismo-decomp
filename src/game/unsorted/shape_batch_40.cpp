// shape_batch_40: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_40 {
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
// A sign-extended halfword, as `lh` reads it.
[[maybe_unused]] s32 half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
} // namespace

// Copies twelve words of the object's data out.
void func_08C59FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 source = word(rt, self + 0x8u);
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) {
        const u32 value = word(rt, source + 0x64u + offset);
        ctx.gpr[(offset & 4u) != 0u ? 3 : 2] = value;
        put(rt, out + offset, value);
    }
}

} // namespace shape_batch_40
} // namespace gt::game

#define SHAPE40(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_40::name, gt::ReturnKind::kind)

SHAPE40(0x08C59FCCu, func_08C59FCC, Void);
