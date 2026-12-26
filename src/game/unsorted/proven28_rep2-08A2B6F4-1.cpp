// New batch main-3477 (draft for formal proof, tools.equiv). Structured C from tools.disasm.
// Only functions whose every path is read from the asm. Calls keep the asm's targets, argument registers and order.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3477_p28 {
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

// 0x08A2B6F4's repeated tail: assigns the temporary at `slot` to `target` (unless they are the same object), then
// destroys the temporary. The asm loads $a1 before the branch, so the destructor call sees the loaded word, or $a1
// as the assignment left it.
void assign_and_release(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot) {
    u32 a1 = word(rt, slot);
    if (target != slot) a1 = call_guest(rt, ctx, 0x08A5BAD8u, {target, a1}, {}).a1;
    call(rt, ctx, 0x08A5B9ECu, {slot, a1});
}

// 0x08A8ED98 (a0 = this): constructor-shaped: stores the vtable 0x08CCD480 at +0, builds the two members at +0x20 and
// +0x24 through 0x08AAE204, then clears the parts at +0x44..+0x7C through 0x08C2xxxx, and runs the sequence of teardowns.

} // namespace
} // namespace new_batch_main_3477_p28
} // namespace gt::game

#define NEW_MAIN(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3477_p28::name, gt::ReturnKind::kind)
