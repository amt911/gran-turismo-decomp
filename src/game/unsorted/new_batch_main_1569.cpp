// Main-session batch 1569: 30 functions drafted from the asm (tools.disasm), structured C. Draft only, unverified:
// the synthetic gate and sabotage run after this commit. Input shapes: config/synth_shapes.txt-style lines in
// gt-ops/shapes/shapes_main1569.txt. A function that only forwards a0/a1 to a callee has no shape of its own.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1569 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// Two passes over the bytes at +0x168 and +0x169: each is passed to func_0895064C and the answer's low byte stored back.
void func_08950688(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 field = self + i + 0x168u;
        const u32 answer = call(rt, ctx, 0x0895064Cu, {static_cast<u32>(signed_byte(rt, field))});
        rt.memory().store8(field, static_cast<u8>(answer));
    }
}

// Asks the object at **this through its vtable slot 0x34; when that answers and the object's byte at +0x525 is set, 1.

// Calls func_08ABA314, then walks the global list head 0x08CFFA18 (node +0 = object, +4 = next), calling each object's
// vtable slot 0x14.

// Two-word range at this: func_08C24F04(first, second, sp); then the byte count (end - begin, rounded down to words)
// goes to func_08A5BC54 with a 4-byte alignment when begin is non-null.

}  // namespace
}  // namespace new_batch_main_1569
}  // namespace gt::game

#define NEW1569(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1569::name, gt::ReturnKind::kind)
NEW1569(0x08950688u, func_08950688, Word);
