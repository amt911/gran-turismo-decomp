// Structured rewrites of functions from 08A9661C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9661C {

using namespace gt::game::structured;

// Stores in the holder `a1` a new integer object: the signed byte at a0+0x14 combined by 0x08B67720 with the number that
// virtual +0x34 of the object *a3 returns, truncated.
void func_08A9661C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 object_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const SavedAndReloaded callers(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    put_float(rt, frame.at(0x20u), float_argument(ctx, 8));  // the caller's f20
    const float number = static_cast<float>(s8_at(rt, source + 0x14u));
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB21E8u});
    const s32 factor = signed_of(call_virtual(rt, ctx, object, 0x34u, {object}));
    const float answer = call_float(rt, ctx, 0x08B67720u, {}, {number, static_cast<float>(factor)});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), static_cast<u32>(gt::trunc_word(answer))});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A9661C
} // namespace gt::game

GT_DECOMP(0x08A9661Cu, gt::game::st_08A9661C::func_08A9661C, gt::ReturnKind::Word);
