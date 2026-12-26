// New batch main-session 1573 (drafted, unverified: Claude's verdict runs the gate). Structured C from tools.disasm.
// 0x08B9BB28 .. 0x08BBCF3C, 0x08C4CBD8: one-time guard getters (22 functions, the same shape): a guard byte at G is tested;
// while it is zero, 0x08B6441C(G) answers whether to clear the slot S and run 0x08B64494(G). v0 = S on every path.
// 0x0886C0C4, 0x088D4570, 0x088F11B4, 0x08915D24, 0x08968708, 0x089DA284, 0x08A3DB0C, 0x08A8E1A4: see each comment.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1573 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The guard template: `if (byte(G) == 0 && 0x08B6441C(G) != 0) { S+8 = S+4 = S = 0; 0x08B64494(G); } v0 = S`.
// The three zero stores run before the second call (the last one sits in its delay slot).
void guard_slot(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 slot) {
    GuestFrame frame(ctx, 0x10u);
    if (signed_byte(rt, guard) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, slot + 8u, 0u);
            put(rt, slot + 4u, 0u);
            put(rt, slot, 0u);
            call(rt, ctx, 0x08B64494u, {guard});
        }
    }
    ctx.gpr[2] = slot;
}

// 0x089DA284 (a0 = object, a1 = index): the method at vtable+0x1D0 is the last callee. When the byte at +0x8C is set, the index
// becomes word(vtable+0x1C8)(object, index) - index - 1; then the method runs with (object, index) and v0 = word(answer + 4).

// 0x08A3DB0C (a0 = this): this+0 = the constant 0x004CD3B0 (a lui/addiu pair with no relocation in the disassembly, stored before
// the first call); 0x08A3D718(word(this+0x14)); when the object at this+0x18 exists, its slot 0 gets (object, word(this+0x14)), then
// this+0x18 and this+0x14 are zeroed. Then the tail call 0x08A780B0(this).

} // namespace
} // namespace new_batch_main_1573
} // namespace gt::game

#define NEW1573(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1573::name, gt::ReturnKind::kind)
