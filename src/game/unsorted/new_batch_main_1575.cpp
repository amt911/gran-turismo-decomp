// New batch main-1575 (30 functions, unverified draft). Phase A functions, structured C from tools.disasm.
// All 30 share one shape: a1 points at a word `object`; a null object gives 0. Otherwise `prepared` = pre(a0, a1),
// then the result is 1 when 0x08A76F20(object, prepared) is nonzero, else 0. A nonzero result also calls 0x08A5BAD8(a0, *a1)
// and returns 1. Only the `pre` callee differs per function.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1575 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The shared shape (asm: 0x08974...-0x08974828 pattern, identical in all 30). Arguments are read once at entry.
void guarded_pair(Runtime &rt, AllegrexContext &ctx, u32 pre) {
    GuestFrame frame(ctx, 0x10u);
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 object = word(rt, a1);
    if (object == 0u) {
        ctx.gpr[2] = 0u;
    } else {
        // pre(a0, a1) first; its result is the second argument of 0x08A76F20(object, result).
        const u32 prepared = call(rt, ctx, pre, {a0, a1});
        const u32 ok = call(rt, ctx, 0x08A76F20u, {object, prepared});
        if (ok == 0u) {
            ctx.gpr[2] = 0u;
        } else {
            // The delay slot of this call loads *a1 (a1 is still the entry value in the asm).
            call(rt, ctx, 0x08A5BAD8u, {a0, word(rt, a1)});
            ctx.gpr[2] = 1u;
        }
    }
}

} // namespace

// 0x089747C0: pre = 0x089742B0.
// 0x08977EE8: pre = 0x08977258.
void func_08977EE8(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x08977258u); }
// 0x0897DA38: pre = 0x0897D6CC.
void func_0897DA38(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x0897D6CCu); }
// 0x0898E058: pre = 0x0898D81C.
void func_0898E058(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x0898D81Cu); }
// 0x089938BC: pre = 0x08993240.
void func_089938BC(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x08993240u); }
// 0x089945F4: pre = 0x08994494.
void func_089945F4(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x08994494u); }
// 0x08996438: pre = 0x08995C78.
// 0x08999904: pre = 0x08999680.
void func_08999904(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x08999680u); }
// 0x0899C3E8: pre = 0x0899C24C.
void func_0899C3E8(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x0899C24Cu); }
// 0x0899DF68: pre = 0x0899D00C.
// 0x089A0BD0: pre = 0x089A06D8.
// 0x089A2898: pre = 0x089A24F0.
void func_089A2898(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089A24F0u); }
// 0x089A31E0: pre = 0x089A2B5C.
void func_089A31E0(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089A2B5Cu); }
// 0x089A6BB4: pre = 0x089A692C.
void func_089A6BB4(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089A692Cu); }
// 0x089AB66C: pre = 0x089A88F4.
void func_089AB66C(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089A88F4u); }
// 0x089B4C04: pre = 0x089B4800.
// 0x089B53E0: pre = 0x089B4FD0.
void func_089B53E0(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089B4FD0u); }
// 0x089B608C: pre = 0x089B57F0.
// 0x089B9548: pre = 0x089B92B0.
// 0x089BB290: pre = 0x089BA3E8.
void func_089BB290(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089BA3E8u); }
// 0x089BED34: pre = 0x089BE7FC.
void func_089BED34(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089BE7FCu); }
// 0x089C2120: pre = 0x089C16F4.
// 0x089C58D0: pre = 0x089C413C.
void func_089C58D0(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089C413Cu); }
// 0x089CAC88: pre = 0x089CA6CC.
// 0x089CD4F4: pre = 0x089CC8D4.
void func_089CD4F4(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089CC8D4u); }
// 0x089D5CDC: pre = 0x089D5B6C.
// 0x089D89E8: pre = 0x089D8380.
// 0x089DB29C: pre = 0x089DA8BC.
void func_089DB29C(Runtime &rt, AllegrexContext &ctx) { guarded_pair(rt, ctx, 0x089DA8BCu); }
// 0x089E0FEC: pre = 0x089DF9F0.
// 0x089E5A44: pre = 0x089E4D54.

} // namespace new_batch_main_1575
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1575::name, gt::ReturnKind::kind)
NEWM(0x08977EE8u, func_08977EE8, Word);
NEWM(0x0897DA38u, func_0897DA38, Word);
NEWM(0x0898E058u, func_0898E058, Word);
NEWM(0x089938BCu, func_089938BC, Word);
NEWM(0x089945F4u, func_089945F4, Word);
NEWM(0x08999904u, func_08999904, Word);
NEWM(0x0899C3E8u, func_0899C3E8, Word);
NEWM(0x089A2898u, func_089A2898, Word);
NEWM(0x089A31E0u, func_089A31E0, Word);
NEWM(0x089A6BB4u, func_089A6BB4, Word);
NEWM(0x089AB66Cu, func_089AB66C, Word);
NEWM(0x089B53E0u, func_089B53E0, Word);
NEWM(0x089BB290u, func_089BB290, Word);
NEWM(0x089BED34u, func_089BED34, Word);
NEWM(0x089C58D0u, func_089C58D0, Word);
NEWM(0x089CD4F4u, func_089CD4F4, Word);
NEWM(0x089DB29Cu, func_089DB29C, Word);
