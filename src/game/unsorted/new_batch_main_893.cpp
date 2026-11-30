// New batch main 893 (main session): thunks/trampolines, structured C from tools.disasm.
// Comparable by synthetic cases (likely): every function here fills a slot from a named global and then hands
// the same object to a nearby worker; a0 is a pointer to the slot, a1 the object. Before registering: run the
// four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_893 {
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

// The thunks: the entry a0 / a1 are kept in s1 / s0, the named global is stored through a0 by `first`, the frame
// pops in the jump's delay slot and the work goes on in a tail call that gets the entry a0 / a1 back.
void reset_global_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 slot = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, first, {slot, 0x08CF6ED8u});
    }
    tail_call(ctx, tail, {slot, object});
}

// 0x08A41168 (a0 = this): base constructor 0x08A76ACC, then its own vtable at +0 and +0x14 / +0x18 / +0x1C cleared;
// v0 is left holding the vtable.
void func_08A41168(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CB89B8u);
    const u32 link = self + 0x14u; // v1 = s0 + 0x14, the base of the three cleared words
    put(rt, self + 0x14u, 0u);
    put(rt, link + 8u, 0u);
    put(rt, link + 4u, 0u);
    ctx.gpr[3] = link;
    ctx.gpr[2] = 0x08CB89B8u;
}

void func_08A22164(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A21FA4u); }
void func_08A23CCC(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A23BE0u); }
void func_08A2A2E4(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A2A238u); }
void func_08A2A324(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A2A238u); }
void func_08A2E574(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A2E4C8u); }
void func_08A2E5B4(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A2E4C8u); }
void func_08A33718(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A33558u); }
void func_08A346DC(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A34318u); }
void func_08A3777C(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A376D0u); }
void func_08A38078(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A37F8Cu); }
void func_08A3D064(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A3CCCCu); }
void func_08A3DA60(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A3D804u); }
void func_08A40D38(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A40C4Cu); }
void func_08A43F08(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A76AB4u, 0x08A43DFCu); }
void func_08A51E40(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A52AB0u, 0x08A51D94u); }
void func_08A51E80(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A52AB0u, 0x08A51D94u); }
void func_08A52310(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A52AB0u, 0x08A52264u); }
void func_08A52A58(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A7C0D8u, 0x08A5296Cu); }
void func_08A5338C(Runtime &rt, AllegrexContext &ctx) { reset_global_then_tail(rt, ctx, 0x08A52AB0u, 0x08A532A0u); }
} // namespace
} // namespace new_batch_main_893
} // namespace gt::game

#define NEWM893(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_893::name, gt::ReturnKind::kind)
NEWM893(0x08A22164u, func_08A22164, Word);
NEWM893(0x08A23CCCu, func_08A23CCC, Word);
NEWM893(0x08A2A2E4u, func_08A2A2E4, Word);
NEWM893(0x08A2A324u, func_08A2A324, Word);
NEWM893(0x08A2E574u, func_08A2E574, Word);
NEWM893(0x08A2E5B4u, func_08A2E5B4, Word);
NEWM893(0x08A33718u, func_08A33718, Word);
NEWM893(0x08A346DCu, func_08A346DC, Word);
NEWM893(0x08A3777Cu, func_08A3777C, Word);
NEWM893(0x08A38078u, func_08A38078, Word);
NEWM893(0x08A3D064u, func_08A3D064, Word);
NEWM893(0x08A3DA60u, func_08A3DA60, Word);
NEWM893(0x08A40D38u, func_08A40D38, Word);
NEWM893(0x08A41168u, func_08A41168, Word);
NEWM893(0x08A43F08u, func_08A43F08, Word);
NEWM893(0x08A51E40u, func_08A51E40, Word);
NEWM893(0x08A51E80u, func_08A51E80, Word);
NEWM893(0x08A52310u, func_08A52310, Word);
NEWM893(0x08A52A58u, func_08A52A58, Word);
NEWM893(0x08A5338Cu, func_08A5338C, Word);
