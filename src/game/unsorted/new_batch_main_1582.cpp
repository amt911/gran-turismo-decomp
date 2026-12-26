// New batch main-1582 (main-session drafts, unverified). Structured C from tools.disasm: named locals, G[n] only at the call boundary,
// v0 as the asm on every exit, delay slots applied before the call or branch they sit in.
// Functions skipped as unsure: 08931350, 08AE1418, 08B1B074, 0893215C, 08B2B55C (they rely on caller-saved registers left by a callee).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1582 {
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
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Object with a vtable: vt = [obj]; the slot is read at vt + offset.

// Object with a vtable at the first word: stores its vtable, then a counter-driven walk.

// The call of the lookup object: the byte flags decide s0.


// Walks sixteen bucket heads; each node is (next at +0xC, end at +4): total of (end - node) less 0x10 per node.

void func_08AAD678(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 i = 0; i < 26u; ++i) {
            call(rt, ctx, 0x08A696E4u, {self + 4u * i, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        }
        put(rt, self + 0x78u, self + 0x6Cu);
        put(rt, self + 0x7Cu, 0u);
        put(rt, self + 0x6Cu, 0u);
        put(rt, self + 0x70u, 0u);
        put(rt, self + 0x74u, self + 0x6Cu);
        put(rt, self + 0x80u, 0u);
        call(rt, ctx, 0x08B28DCCu, {self + 0x84u});
    }
    tail_call(ctx, 0x08AACE40u, {self, 1u});
}


}  // namespace
}  // namespace new_batch_main_1582
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1582::name, gt::ReturnKind::kind)
NEWM(0x08AAD678u, func_08AAD678, Word);
