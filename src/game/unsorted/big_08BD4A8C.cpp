// Big function 0x08BD4A8C: one step of a task object (a0 = object), the entry of the tasks 0x08BD.. builds. See the
// description below; drafted in batch 270 and repaired against the asm, re-checked here with a hand-built corpus.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BD4A8C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct `jal`: v0 / v1 / f0 of the callee stay in the context, as the instruction after the delay slot sees them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v1, 0(object); lw v0, offset(v1); jalr v0` call: v0 starts as the target, which an empty virtual returns.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// One `ll/sc` count down of the word at `address`: true when the old value was 1 (the count reached zero). Leaves
// a0 = the old value, v1 = the address and v0 = 1, like the loop's last pass.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[4] = old;
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// The same as a count up; a0 is not written (every increment loop here takes its `ll` into v0).
u32 count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old;
}
// The shared-object release the destructors repeat: the use count (+4) goes down and, when that was the last use, the
// virtual slot 8 runs; then the weak count (+8) goes down and, when that was the last one, slot 0xC runs (a0 = object).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

} // namespace
} // namespace big_08BD4A8C
} // namespace gt::game

