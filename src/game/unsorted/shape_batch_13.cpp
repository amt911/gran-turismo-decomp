// shape_batch_13: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_13 {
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

void func_08B17374(Runtime &rt, AllegrexContext &ctx) {
    // Restarts the buffer window; with nothing pending, flags the stream and signals it.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10);
    const u32 begin = word(rt, self + 0x14);
    const u32 end = word(rt, self + 0x1C);
    put(rt, self + 0x19F4, end - begin);
    call(rt, ctx, 0x08B28C74u, {self + 0x19B0});
    call(rt, ctx, 0x08B28C44u, {self + 0x1984});
    const u32 base = word(rt, self + 0x19EC);
    const u32 size = word(rt, self + 0x19F0);
    put(rt, self + 0x14, base);
    ctx.gpr[2] = base + size;
    put(rt, self + 0x1C, base + size);
    put(rt, self + 0x18, base);
    if (size == 0) {
        const u32 stream = word(rt, self + 0x19E0);
        ctx.gpr[2] = 1;
        rt.memory().store8(stream + 0x15, 1);
        gt::throw_call(frame, ctx, 0x08B7B34Cu, 0x08B173DCu, {self + 0x1878u, 1u});  // longjmp: never back, so no host frame of this call is left
    }
}

} // namespace shape_batch_13
} // namespace gt::game

#define SHAPE13(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_13::name, gt::ReturnKind::kind)

SHAPE13(0x08B17374u, func_08B17374, Void);
