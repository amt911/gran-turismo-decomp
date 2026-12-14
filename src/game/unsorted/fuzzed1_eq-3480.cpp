// Main-session batch 3480 (drafted for the equivalence proof, tools.equiv). Structured C from tools.disasm.
// Drafted: 0x08A13FC8 (484 B), 0x08920C68 (528 B). Skipped (not confident of the exact register or stack model yet):
// 0x088D63E8 (lazy static init + alignment copy loops), 0x08B00484, 0x08C773A4 (variable-size stack), 0x08B044C0, 0x0897F6A4.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3480_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08A13FC8 (a0 = object): constructor. Calls the base init, sets the vtable, the 1.0 floats and several sub-objects.

// 0x08920C68 (a0 = object, a2/a3 = two words): constructor. Runs the sub-object constructors, stores the vtables and the
// fields, calls the vtable slot +8 of nine sub-objects, and returns 5.
void func_08920C68(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 obj = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];

    call(rt, ctx, 0x08925FE4u, {obj, a1, a2, a3});
    put(rt, obj, 0x08CC5EE0u);
    for (u32 i = 0; i < 3; ++i) call(rt, ctx, 0x08926398u, {obj + 0x40u + 0x2Cu * i, a1, a2, a3});
    for (u32 i = 0; i < 3; ++i) call(rt, ctx, 0x08926398u, {obj + 0xC4u + 0x2Cu * i, a1, a2, a3});
    for (u32 i = 0; i < 3; ++i) call(rt, ctx, 0x08926398u, {obj + 0x148u + 0x2Cu * i, a1, a2, a3});

    put(rt, obj + 0x08u, a3);
    put(rt, obj + 0x0Cu, a2);
    put(rt, obj + 0x10u, 0u);
    put(rt, obj + 0x18u, 0u);
    put(rt, obj + 0x1Cu, 0u);
    put(rt, obj + 0x14u, 0u);
    put(rt, obj + 0x20u, 0u);
    put(rt, obj + 0x2Cu, 0u);
    put(rt, obj + 0x24u, 0u);
    put(rt, obj + 0x28u, 0u);
    put(rt, obj + 0x30u, 0u);
    put(rt, obj + 0x3Cu, 0u);
    put(rt, obj + 0x34u, 0u);
    put(rt, obj + 0x38u, 0u);

    const u32 pad = obj + 0x30u;
    call(rt, ctx, word(rt, word(rt, obj + 0x40u) + 8u), {obj + 0x40u, 0x08CDDCC0u, 1u, pad});
    call(rt, ctx, word(rt, word(rt, obj + 0x6Cu) + 8u), {obj + 0x6Cu, 0x08CDDCC0u, 1u, pad});
    call(rt, ctx, word(rt, word(rt, obj + 0x98u) + 8u), {obj + 0x98u, 0x08CDDCC0u, 1u, pad});
    call(rt, ctx, word(rt, word(rt, obj + 0xC4u) + 8u), {obj + 0xC4u, 0x08CDDCA8u, 1u, pad});
    call(rt, ctx, word(rt, word(rt, obj + 0xF0u) + 8u), {obj + 0xF0u, 0x08CDDCA8u, 1u, pad});
    call(rt, ctx, word(rt, word(rt, obj + 0x11Cu) + 8u), {obj + 0x11Cu, 0x08CDDCA8u, 1u, pad});
    call(rt, ctx, word(rt, word(rt, obj + 0x148u) + 8u), {obj + 0x148u, 0x08CDDC90u, 1u, pad});
    call(rt, ctx, word(rt, word(rt, obj + 0x174u) + 8u), {obj + 0x174u, 0x08CDDC90u, 1u, pad});
    const u32 last = word(rt, word(rt, obj + 0x1A0u) + 8u);
    call(rt, ctx, last, {obj + 0x1A0u, 0x08CDDC78u, 1u, last});

    put(rt, obj + 0x1CCu, 5u);
    ctx.gpr[2] = 5u;
}

}  // namespace
}  // namespace new_batch_main_3480_f1
}  // namespace gt::game

#define NEW_MAIN(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3480_f1::name, gt::ReturnKind::kind)
NEW_MAIN(0x08920C68u, func_08920C68, Word);
