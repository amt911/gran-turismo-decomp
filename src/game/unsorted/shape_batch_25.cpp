// shape_batch_25: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_25 {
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

// Deleting destructor: drops the six shared references and the member at +0x20, then frees the object.
void func_08BAE8E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        gt::GuestFrame frame(ctx, 0x10);
        if (self == 0) return;
        // A count block: strong count at +4 (slot 8 disposes), weak count at +8 (slot 0xC destroys). ll/sc leaves 1 in v0.
        const auto release = [&](u32 block) {
            if (block == 0) return;
            const u32 strong = word(rt, block + 4);
            put(rt, block + 4, strong - 1);
            ctx.gpr[2] = 1;
            if (strong != 1) return;
            gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, block) + 8), {block});
            const u32 weak = word(rt, block + 8);
            put(rt, block + 8, weak - 1);
            ctx.gpr[2] = 1;
            if (weak == 1) gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, block) + 0xC), {block});
        };
        release(word(rt, self + 0x58));
        release(word(rt, self + 0x50));
        call(rt, ctx, 0x08B28DC4u, {self + 0x20});
        release(word(rt, self + 0x1C));
        release(word(rt, self + 0x14));
        release(word(rt, self + 0xC));
        release(word(rt, self + 4));
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

} // namespace shape_batch_25
} // namespace gt::game

#define SHAPE25(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_25::name, gt::ReturnKind::kind)

SHAPE25(0x08BAE8E0u, func_08BAE8E0, Word);
