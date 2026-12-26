// New batch (main session 461): functions earlier drafts mismatched in the gate or left untouched, rewritten by hand from
// `tools.disasm`. DRAFT ONLY — nothing here has been through the differential gate yet.
//
//  0x089006DC  constructor: three vtable words, then one member constructor per sub-object, then a tail call. The earlier
//              draft (commit 4428e4c) omitted the func_08BA1BA8(object + 0x10) call, which is the one that sets the
//              function-local static behind 0x08D75498 / 0x08D75C68 — the gate's whole RAM difference.
//  0x08AFFECC  quaternion/matrix update of a node: reads bit 0 of the halfword +0xE2, builds a rotation from the
//              quaternion at +0xB0, multiplies it into the two quaternions the engine hands back, then picks the child
//              0x08B03124 returns with the smallest +4 and composes the result with +0x20.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_461 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0-a3 (then t0-t3) set like the original's `jal`, and the float arguments in f12 upwards. The
// callee's v0, v1 and f0 are the caller's afterwards, as after the `jal` (the context holds them too).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, address, arguments).v0;
}

// 0x089006DC (a0 = the object): constructor. The three vtable words go to +0, +4 and +8, then the member constructors run
// one after another on `object + offset` (each field is defaulted right where the asm stores it — a store in a `jal`'s
// delay slot happens before that call), and the body ends in a tail call to 0x089000CC, whose result is v0.
//
// The call order and the argument of every call are the whole contract here: 0x08BA1BA8 — called with the object's +0x10
// (the callee ignores it) between 0x08BA1E24 and 0x08BA1704 — builds the function-local static guarded by 0x08D75498.
void func_089006DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float one = 1.0f;
    const float half = 0.5f;
    const float nine_tenths = std::bit_cast<float>(0x3F666666u);   // 0.9
    const float hundred = std::bit_cast<float>(0x42C80000u);       // 100.0
    const float thousand = std::bit_cast<float>(0x447A0000u);      // 1000.0
    const float two_hundred = std::bit_cast<float>(0x43480000u);   // 200.0
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);         // 0.1
    u32 result;
    {   // The frame goes away before the tail call, like the original's `addiu sp, sp, 0x50` in the `j`'s delay slot.
        GuestFrame frame(ctx, 0x50u);

        put(rt, object, 0x08CC5408u);
        put(rt, object + 4u, 0x08CC5438u);
        put(rt, object + 8u, 0x08CC5454u);

        (void)call(rt, ctx, 0x08BA0210u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA0140u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA1C34u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA2360u, {object + 0x10u});
        put_float(rt, object + 0x10u, one);
        (void)call(rt, ctx, 0x08BA22D4u, {object + 0x14u});
        put_float(rt, object + 0x14u, nine_tenths);
        (void)call(rt, ctx, 0x08BA21E4u, {object + 0x18u});
        put_float(rt, object + 0x18u, thousand);
        (void)call(rt, ctx, 0x08BA20F4u, {object + 0x1Cu});
        put_float(rt, object + 0x1Cu, one);
        (void)call(rt, ctx, 0x08BA2004u, {object + 0x20u});
        put(rt, object + 0x20u, 0u);
        (void)call(rt, ctx, 0x08BA1F14u, {object + 0x24u});
        put_float(rt, object + 0x24u, two_hundred);
        (void)call(rt, ctx, 0x08BA1E24u, {object + 0x28u});
        put(rt, object + 0x28u, 0u);
        (void)call(rt, ctx, 0x08BA1BA8u, {object + 0x10u});
        (void)call(rt, ctx, 0x08BA1704u, {object + 0x2Cu});
        (void)call(rt, ctx, 0x08BA1678u, {object + 0x3Cu});
        put_float(rt, object + 0x3Cu, hundred);
        (void)call(rt, ctx, 0x08BA1588u, {object + 0x40u});
        put_float(rt, object + 0x40u, thousand);
        (void)call(rt, ctx, 0x08BA1498u, {object + 0x44u});
        put(rt, object + 0x44u, 0u);
        (void)call(rt, ctx, 0x08BA1AB8u, {object + 0x2Cu});
        (void)call(rt, ctx, 0x08BA3718u, {object + 0x48u});
        (void)call(rt, ctx, 0x08B9FE44u, {object + 0x3E8u});
        (void)call(rt, ctx, 0x08BA1964u, {object + 0x3E8u});
        (void)call(rt, ctx, 0x08BC624Cu, {object + 0x3F8u});

        const u32 quaternion = object + 0x3F8u;
        put_float(rt, quaternion, one);
        put_float(rt, quaternion + 4u, one);
        put_float(rt, quaternion + 8u, one);
        put_float(rt, quaternion + 0xCu, half);
        (void)call(rt, ctx, 0x08BCC9C8u, {quaternion});

        (void)call(rt, ctx, 0x08BCBD68u, {object + 0x408u});
        (void)call(rt, ctx, 0x08BCBCDCu, {object + 0x40Cu});
        (void)call(rt, ctx, 0x08BCBBECu, {object + 0x410u});
        (void)call(rt, ctx, 0x08BCBAFCu, {object + 0x414u});
        (void)call(rt, ctx, 0x08BCBA0Cu, {object + 0x418u});
        (void)call(rt, ctx, 0x08BCB91Cu, {object + 0x41Cu});
        (void)call(rt, ctx, 0x08BCB82Cu, {object + 0x420u});
        (void)call(rt, ctx, 0x08BCB73Cu, {object + 0x424u});
        (void)call(rt, ctx, 0x08BCB64Cu, {object + 0x428u});
        (void)call(rt, ctx, 0x08BCB55Cu, {object + 0x42Cu});

        put_float(rt, object + 0x42Cu, tenth);
        put_float(rt, object + 0x414u, tenth);
        put_float(rt, object + 0x41Cu, tenth);
        put_float(rt, object + 0x424u, tenth);
        put_float(rt, object + 0x428u, half);
        put_float(rt, object + 0x408u, one);
        put_float(rt, object + 0x40Cu, half);
        put_float(rt, object + 0x410u, half);
        put_float(rt, object + 0x418u, half);
        put_float(rt, object + 0x420u, half);
        (void)call(rt, ctx, 0x08BCC93Cu, {object + 0x408u});

        (void)call(rt, ctx, 0x08BC5B70u, {object + 0x430u});
        (void)call(rt, ctx, 0x08BC5C54u, {object + 0x440u});
        const u32 vector = object + 0x430u;
        put(rt, vector, 0u);
        put_float(rt, vector + 0xCu, one);
        put(rt, vector + 4u, 0u);
        put(rt, vector + 8u, 0u);
        put_float(rt, object + 0x440u, one);
        (void)call(rt, ctx, 0x08BCC84Cu, {vector});

        (void)call(rt, ctx, 0x08BBA094u, {object + 0x444u});
        (void)call(rt, ctx, 0x08BCC75Cu, {object + 0x444u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x454u});
        (void)call(rt, ctx, 0x08BCC66Cu, {object + 0x454u});
        put(rt, frame.at(0u), object + 0x464u);
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x464u});
        (void)call(rt, ctx, 0x08BCC57Cu, {object + 0x464u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x474u});
        (void)call(rt, ctx, 0x08BCC48Cu, {object + 0x474u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x484u});
        (void)call(rt, ctx, 0x08BCC39Cu, {object + 0x484u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x494u});
        (void)call(rt, ctx, 0x08BCC2ACu, {object + 0x494u});
        (void)call(rt, ctx, 0x08BBA1DCu, {object + 0x4A4u});
        (void)call(rt, ctx, 0x08BCC1BCu, {object + 0x4A4u});

        (void)call(rt, ctx, 0x08BC52E0u, {object + 0x4A8u});
        put_float(rt, object + 0x4A8u, hundred);
        (void)call(rt, ctx, 0x08BC53B0u, {object + 0x4ACu});
        put_float(rt, object + 0x4ACu, thousand);
        (void)call(rt, ctx, 0x08BC5480u, {object + 0x4B0u});
        put(rt, object + 0x4B0u, 0u);
        (void)call(rt, ctx, 0x08BC5550u, {object + 0x4B4u});
        rt.memory().store8(object + 0x4B4u, 0u);
        result = call(rt, ctx, 0x08BCC0CCu, {object + 0x4A8u});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, 0x089000CCu, {object});
}

} // namespace
} // namespace new_batch_main_461
} // namespace gt::game

#define NEW461(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_461::name, gt::ReturnKind::kind)
NEW461(0x089006DCu, func_089006DC, Word);
