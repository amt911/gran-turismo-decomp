// shape_batch_57: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_57 {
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

// Destructor of a game object at a0: sets its two vtable pointers, tears down the 4 entries of the
// array at +0x114 (object pointers whose first word is a virtual function) and the 4 entries at
// +0x84 (pointers to objects at +0x114), resets the vtable pointers, then tail-calls func_08B64654.
void func_08BAE6A4(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x20);
    const u32 self = ctx.gpr[4];
    u32 object = 0;
    put(rt, self + 0x0, 0x08CC2CB8u);
    put(rt, self + 0x4, 0x08CC2DDCu);
    const u32 array = self + 0x114;
    if (array != 0 && array != self + 0x144) {
        u32 slot = self + 0x138;
        for (s32 count = 4; count != 0; --count) {
            object = word(rt, slot);
            slot -= 0xC;
            const u32 entry = object - 0xC;
            const u32 fn = word(rt, object);
            call(rt, ctx, fn, {entry});
        }
    }
    const u32 sub = self + 0xA4;
    if (sub != 0 && sub != self + 0x114) {
        u32 slot = self + 0xF8;
        for (s32 count = 4; count != 0; --count) {
            object = word(rt, slot);
            slot -= 0x1C;
            const u32 entry = object - 0x1C;
            const u32 fn = word(rt, object);
            call(rt, ctx, fn, {entry});
        }
    }
    put(rt, self + 0x4, 0x08CC16A0u);
    put(rt, self + 0x0, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace shape_batch_57
} // namespace gt::game

#define SHAPE57(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_57::name, gt::ReturnKind::kind)
SHAPE57(0x08BAE6A4u, func_08BAE6A4, Word);
