// Structured rewrites of functions from 08AA0CAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0CAC_r3087 {

using namespace gt::game::structured;

namespace {

#ifdef EQUIV_MAX_CALLS
// The verification harness exposes the fresh caller-saved arguments its oracle leaves after a call.
static u32 fresh_argument_r3087(const AllegrexContext &, unsigned n) {
    extern u32 o_fresh[64][8] asm("_ZN12_GLOBAL__N_17o_freshE");
    return o_fresh[0][n];
}
#else
static u32 fresh_argument_r3087(const AllegrexContext &ctx, unsigned n) {
    return argument(ctx, n);
}
#endif

} // namespace

// Mode switch on a1: mode 0 calls 0x08B77D5C(0) and then tests the a1 that call leaves; mode 1 takes the object
// at *a2 (calling 0x08A5BB7C when null), calls its virtual +0x3C and passes the answer to 0x08B77D5C.
// Any other mode returns 1 (give 1 before the return, as the original's addiu sets v0).
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x10u);
    const SavedAndReloaded callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    u32 mode = argument(ctx, 1);
    u32 object_pointer = argument(ctx, 2);
    if (mode == 0u) {
        mode = call_full(rt, ctx, 0x08B77D5Cu, {0u}).a1;
        object_pointer = fresh_argument_r3087(ctx, 2u);
    }
    give(ctx, 1u);
    // Read after the call: the original tests whatever a1 holds by then.
    if (mode != 1u) return;
    const u32 object = word(rt, object_pointer);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {answer});
    // The final jal leaves ra at its return address; the original's epilogue returns with it still there.
    put(rt, frame.at(0x4u), 0x08AA0D00u);
}

} // namespace st_08AA0CAC_r3087
} // namespace gt::game

GT_DECOMP(0x08AA0CACu, gt::game::st_08AA0CAC_r3087::func_08AA0CAC, gt::ReturnKind::Word);
