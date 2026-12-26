// shape_batch_14: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_14 {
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
[[maybe_unused]] s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
} // namespace

void func_08880760(Runtime &rt, AllegrexContext &ctx) {
    // Starts the request once: stores the 64-bit handle and, unless it is -1, marks the object busy.
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    u32 started = 0u;
    if (word(rt, self) == 0u) {
        const u32 low = call(rt, ctx, 0x08931014u, {request});
        const u32 high = ctx.gpr[3];
        put(rt, self + 0x28u, low);
        put(rt, self + 0x2Cu, high);
        const u32 stored = word(rt, self + 0x28u);
        if (stored != 0xFFFFFFFFu || word(rt, self + 0x2Cu) != stored) {
            put(rt, self, 6u);
            call(rt, ctx, 0x0886BC14u, {owner});
            put(rt, self + 0x38u, word(rt, self + 0x38u) | 2u);
            started = 1u;
        }
    }
    ctx.gpr[2] = started;
    ctx.gpr[3] = started;
}

void func_089D53BC(Runtime &rt, AllegrexContext &ctx) {
    // Creates a 0x3C-byte object and returns it through a smart pointer assigned to a0.
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x3Cu, 4u});
    const GuestResult made = call_guest(rt, ctx, 0x089D6378u, {object, 0u, 0u, 0u, 0u, 0u}, {0.0f, 0.0f});
    ctx.gpr[2] = made.v0;
    ctx.gpr[3] = made.v1;
    put(rt, object, 0x08CC9888u);
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x089D5E8Cu, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

} // namespace shape_batch_14
} // namespace gt::game

#define SHAPE14(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_14::name, gt::ReturnKind::kind)

SHAPE14(0x08880760u, func_08880760, Word);
SHAPE14(0x089D53BCu, func_089D53BC, Word);
