// shape_batch_39: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/globals/08D72.hpp"
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_39 {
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

// Value of the entry `index` when its kind byte is 4; anything else is fatal.
void func_08B7296C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    u32 first = self;
    if (index < 0x133) {
        first = rt.memory().load8(table_bytecode_kinds + static_cast<u32>(index));
        const u32 entry = word(rt, self + static_cast<u32>(index) * 4u);
        if (first == 4u) {
            ctx.gpr[2] = word(rt, entry);
            return;
        }
        ctx.gpr[3] = entry;
    }
    gt::throw_call(frame, ctx, 0x08B77B04u, 0x08B729BCu, {first, static_cast<u32>(index), self});
}

} // namespace shape_batch_39
} // namespace gt::game

#define SHAPE39(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_39::name, gt::ReturnKind::kind)
SHAPE39(0x08B7296Cu, func_08B7296C, Word);
