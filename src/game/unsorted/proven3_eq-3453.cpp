// New batch main-3453 (draft-only, for formal proof by tools.equiv). Structured C from tools.disasm.
// Shapes: five "lookup, match, then call" functions (one helper), vtable constructors/destructors with a
// virtual release of a member (one helper), and a few plain field/copy functions.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3453_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Shape A: s0 = *a1; if s0 == 0 return 0; f = first(a0); if match(s0, f) == 0 return 0; destroy(a0, *a1); return 1.
void lookup_then_match(Runtime &rt, AllegrexContext &ctx, u32 first) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    const u32 s0 = word(rt, block);
    if (s0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 found = call(rt, ctx, first, {self, block});
    if (call(rt, ctx, 0x08A76F20u, {s0, found}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A5BAD8u, {self, word(rt, block)});
    ctx.gpr[2] = 1u;
}

// Shape B: the member at `block` holds a value (word 0) and an object (word 4). The object's destructor
// (the first slot of its vtable) is called with the object and the value; both words are then cleared.
void release_pair(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 object = word(rt, block + 4u);
    if (object == 0u) return;
    const u32 argument = word(rt, block);
    const u32 table = word(rt, object);
    call(rt, ctx, word(rt, table), {object, argument});
    put(rt, block + 4u, 0u);
    put(rt, block, 0u);
}

}  // namespace
}  // namespace new_batch_main_3453_p3
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3453_p3::name, gt::ReturnKind::kind)
