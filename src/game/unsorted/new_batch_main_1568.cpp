// Draft batch main-session 1568 (30 functions, unverified: the verification scripts gate them later).
// Nineteen are list walks over a global head: node = *head; while (node) { obj = node.obj; obj->vtbl[slot](obj); node = node.next; }.
// There v0 is the lui of the head global when the list is empty, else the last callee's result.
// The rest are one-off shapes (a tail call, a counter, a store through a0) read straight from the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1568 {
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

// lui/lw pair over the head global: v0 keeps the lui (the high half of the global's address, rounded for the low half's sign).
void list_walk(Runtime &rt, AllegrexContext &ctx, u32 head, u32 lui_value, u32 obj_offset, u32 next_offset, u32 slot) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = lui_value;
    u32 node = word(rt, head);
    while (node != 0u) {
        const u32 obj = word(rt, node + obj_offset);
        const u32 vtable = word(rt, obj);
        call(rt, ctx, word(rt, vtable + slot), {obj});
        node = word(rt, node + next_offset);
    }
}

#define NEW1568(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1568::name, gt::ReturnKind::kind)

}  // namespace
}  // namespace new_batch_main_1568
}  // namespace gt::game
