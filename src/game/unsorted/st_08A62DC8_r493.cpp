// Structured rewrites of functions from 08A62DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A62DC8_r493 {

using namespace gt::game::structured;

// With a2 == 1: 0x08A82F70 fills the frame slot with a handle; the object *a3 gets its vtable +0x40 method called and
// 0x08A82C24(handle, -, its 64-bit result) follows; the slot is released. Otherwise v0 = 1.
void func_08A82FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A82F70u, {scratch});
        const u32 handle = word(rt, scratch);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB16C0u});
        const u32 object = word(rt, cell);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
        const u32 low = call_virtual(rt, ctx, object, 0x40u, {object});
        const u32 high = given_high(ctx);
        call(rt, ctx, 0x08A82C24u, {handle, 0u, low, high});
        call(rt, ctx, guest::holder_destroy, {scratch});
    }
}

} // namespace st_08A62DC8_r493
} // namespace gt::game

GT_DECOMP(0x08A82FB0u, gt::game::st_08A62DC8_r493::func_08A82FB0, gt::ReturnKind::Word);
