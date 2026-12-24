// Structured rewrites of functions from 08A2AEDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2AEDC_r3055 {

using namespace gt::game::structured;

// Builds the state for (self, mode, holder): when mode == 1 and holder is non-null, uses the holder's object via its vtable +0xC.
// Hands the chosen holder's bool object to self (or the fresh object to self) and then releases the temporary.
void func_08A2AEDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 state = frame.at(0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    call(rt, ctx, 0x08ACC220u, {state});
    u32 answer;
    if (mode == 1u && word(rt, holder) != 0u) {
        const u32 object = word(rt, holder);
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0xCu), object});
        answer = call(rt, ctx, 0x08ACBDF0u, {state, word(rt, frame.at(0xCu))});
        constexpr u32 kEmpty = 0x08D74FD0u;
        const u32 text = word(rt, frame.at(0xCu));
        const u32 representation = text - 0xCu;
        give(ctx, kEmpty);
        if (representation != kEmpty) {
            const u32 count = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
        }
    } else {
        answer = call(rt, ctx, 0x08ACBDF0u, {state, 0u});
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

} // namespace st_08A2AEDC_r3055
} // namespace gt::game

GT_DECOMP(0x08A2AEDCu, gt::game::st_08A2AEDC_r3055::func_08A2AEDC, gt::ReturnKind::Word);
