// Structured rewrites of functions from 08826C50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08826C50 {

using namespace gt::game::structured;

// Builds `out` (a0): collects the items of the list at +0x14 of the unit stored by 0x088248E4 into a new list (up to
// four), each item converted by 0x08857EE4, and moves the holder into `out`.
void func_08826C50(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                         {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const u32 holder = frame.at(0x4u);
    const u32 list_holder = frame.at(0x8u);
    const u32 other_holder = frame.at(0xCu);
    call(rt, ctx, 0x088248E4u, {holder});
    const u32 unit = word(rt, holder);
    if (unit == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 list = word(rt, unit + 0x14u);
    call(rt, ctx, 0x08A5B9ECu, {holder});
    const s32 count = signed_of(call(rt, ctx, 0x0885C2B4u, {list}));
    call(rt, ctx, 0x08A98C1Cu, {list_holder, static_cast<u32>(count)});
    if (count > 0) {
        for (u32 index = 0u; index < 4u && index < static_cast<u32>(count); ++index) {
            const u32 item = call(rt, ctx, 0x0885C1ACu, {list, index});
            call(rt, ctx, 0x08A98C1Cu, {other_holder, 2u});
            const u32 array = word(rt, list_holder);
            const u32 destination = word(rt, array + 0x14u) + index * 4u;
            call(rt, ctx, 0x08857EE4u, {frame.at(0u), item, 0u});
            if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
            call(rt, ctx, 0x08A5B9ECu, {other_holder});
        }
    }
    const u32 result = word(rt, list_holder);
    if (out != list_holder) call(rt, ctx, 0x08A5BAD8u, {out, result});
    call(rt, ctx, 0x08A5B9ECu, {list_holder});
}

} // namespace st_08826C50
} // namespace gt::game

GT_DECOMP(0x08826C50u, gt::game::st_08826C50::func_08826C50, gt::ReturnKind::Word);
