// Structured rewrites of functions from 08A95220 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A95220 {

using namespace gt::game::structured;

// Combines `other` (holder pointer) with `self` through their vtable +0xD8/+0xDC/+0xE0 slots and
// stores the temporary into the holder at `destination`, retaining it and releasing the old one.
// Arguments: a0 = self, a1 = destination, a2 (unused), a3 = other.
void func_08A95220(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    const u32 fifth = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 own = call_virtual(rt, ctx, self, 0xD8u, {self});
    const u32 object = word(rt, other);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    const u32 object_size = call_virtual(rt, ctx, object, 0xD8u, {object});
    call(rt, ctx, 0x08A951B8u, {frame.at(0u), own + object_size, fifth, other});
    const u32 temporary = word(rt, frame.at(0u));
    if (temporary == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2180u, own + object_size, fifth, other});
    const u32 holder = word(rt, temporary);
    const u32 swap = word(rt, holder + 0xE0u);
    const u32 value = call_virtual(rt, ctx, self, 0xDCu, {self, 0u});
    call_pointer(rt, ctx, swap, {temporary, 0u, value, own});
    const u32 again = word(rt, frame.at(0u));
    if (again == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2180u, 0u, value, own});
    const u32 source = word(rt, word(rt, again) + 0xE0u);
    const u32 target = word(rt, other);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu, 0u, value, own});
    const u32 value2 = call_virtual(rt, ctx, target, 0xDCu, {target, 0u, value, own});
    call_pointer(rt, ctx, source, {again, own, value2, object_size});
    if (destination != frame.at(0u)) {
        call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u)), value2, object_size});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u), word(rt, frame.at(0u)), value2, object_size});
}

} // namespace st_08A95220
} // namespace gt::game

GT_DECOMP(0x08A95220u, gt::game::st_08A95220::func_08A95220, gt::ReturnKind::Word);
