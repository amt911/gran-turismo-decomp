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

// 0x08A2B6F4 (a0 = this): finds the entry under key 0x08D69170 in a stack record, runs the two lookups, the
// insert-like call 0x08B85EB8 and the cleanups; returns through the last call (v0 as the asm).
void func_08A2B6F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 sp = ctx.gpr[29];
    if (call(rt, ctx, 0x08B32138u, {0x08D69170u, sp + 0x1Cu}) == 0u) return;

    const u32 key = sp + 0x18u;
    call(rt, ctx, 0x08A6BA44u, {key});
    const u32 handle = call(rt, ctx, 0x08A6BBE8u, {key, 0x08CAC004u});

    const u32 slot = sp + 0x14u;
    call(rt, ctx, 0x08A85B1Cu, {slot, word(rt, sp + 0x1Cu)});
    assign_and_release(rt, ctx, handle, slot);

    const u32 second = call(rt, ctx, 0x08A6BBE8u, {key, 0x08CAC00Cu});
    const u32 first_slot = sp + 0x0Cu;
    const u32 second_slot = sp + 0x10u;
    call(rt, ctx, 0x08B85EB8u, {first_slot, sp + 0x20u, sp + 0x01u});
    call(rt, ctx, 0x08A6D2D4u, {second_slot, first_slot});
    assign_and_release(rt, ctx, second, second_slot);

    const u32 inner = word(rt, sp + 0x0Cu);
    const u32 owner = inner - 0x0Cu;
    if (owner != 0x08D74FD0u) {
        const u32 r = call(rt, ctx, 0x08B60804u, {inner - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r) <= 0) call(rt, ctx, 0x08B8542Cu, {owner, sp});
    }

    const u32 third = call(rt, ctx, 0x08A6BBE8u, {key, 0x08CAC018u});
    call(rt, ctx, 0x08A950D0u, {sp + 0x08u, sp + 0x28u, 6u, 0x10u});
    assign_and_release(rt, ctx, third, sp + 0x08u);

    const u32 fourth_slot = sp + 0x04u;
    call(rt, ctx, 0x08A76ABCu, {fourth_slot, key});
    assign_and_release(rt, ctx, self, fourth_slot);
    call(rt, ctx, 0x08A5B9ECu, {key});
}

// 0x08A8ED98 (a0 = this): constructor-shaped: stores the vtable 0x08CCD480 at +0, builds the two members at +0x20 and
// +0x24 through 0x08AAE204, then clears the parts at +0x44..+0x7C through 0x08C2xxxx, and runs the sequence of teardowns.

} // namespace
} // namespace new_batch_main_3477_p28
} // namespace gt::game

#define NEW_MAIN(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3477_p28::name, gt::ReturnKind::kind)
NEW_MAIN(0x08A2B6F4u, func_08A2B6F4, Word);
