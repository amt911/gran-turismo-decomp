// Structured rewrites of functions from 08A2ADB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2ADB4 {

using namespace gt::game::structured;

// Builds a state at sp+0x10 (0x08ACC220), asks 0x08ACBEB0 with a stack temporary (or 0) whether the holder should be
// replaced, fills the chosen stack holder with 0x08A97A6C (1 after 0x08A2AA84 if nonzero, 0 otherwise), hands it to
// this (0x08A5BAD8), destroys it (0x08A5B9EC) and ends the state (0x08ACC0F4). a0 = this, a1 = mode, a2 = holder.
void func_08A2ADB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 state = frame.at(0x10u);
    call(rt, ctx, 0x08ACC220u, {state});
    u32 answer;
    if (mode == 1u && word(rt, holder) != 0u) {
        const u32 object = word(rt, holder);
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0xCu), object});
        answer = call(rt, ctx, 0x08ACBEB0u, {state, word(rt, frame.at(0xCu))});
        const u32 text = word(rt, frame.at(0xCu));
        const u32 representation = text - 0xCu;
        if (representation != 0x08D74FD0u) {
            const u32 count = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
        }
    } else {
        answer = call(rt, ctx, 0x08ACBEB0u, {state, 0u});
    }
    const u32 chosen = answer != 0u ? frame.at(0x4u) : frame.at(0x8u);
    if (answer != 0u) {
        call(rt, ctx, 0x08A2AA84u, {state});
        call(rt, ctx, 0x08A97A6Cu, {chosen, 1u});
    } else {
        call(rt, ctx, 0x08A97A6Cu, {chosen, 0u});
    }
    const u32 held = word(rt, chosen);
    if (self != chosen) call(rt, ctx, 0x08A5BAD8u, {self, held});
    call(rt, ctx, 0x08A5B9ECu, {chosen});
    call(rt, ctx, 0x08ACC0F4u, {state});
}

} // namespace st_08A2ADB4
} // namespace gt::game

GT_DECOMP(0x08A2ADB4u, gt::game::st_08A2ADB4::func_08A2ADB4, gt::ReturnKind::Word);
