// Structured rewrites of functions from 08A25D14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A25D14 {

using namespace gt::game::structured;

// With count > 0: takes the object at *ptr (checked when null), calls its virtual at +0x54 and passes the result
// and 0.5 as a float to new_float_object with a frame slot; that slot goes to self (holder_reset unless it is self)
// and is released.
void func_08A25D14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 ptr = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 object = word(rt, ptr);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAFBCu});
    const float speed = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    const float torque = call_float(rt, ctx, guest::get_torque_for_display, {0x08D6950Cu}, {speed});
    call(rt, ctx, guest::new_float_object, {frame.at(0u)}, {torque + 0.5f});
    if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A25D14
} // namespace gt::game

GT_DECOMP(0x08A25D14u, gt::game::st_08A25D14::func_08A25D14, gt::ReturnKind::Word);
