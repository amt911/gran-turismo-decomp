// Structured rewrites of functions from 08A8D1E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8D1E0 {

using namespace gt::game::structured;

// Builds a property from the object of 0x08A9DD14, makes a wrapper from it and hands `self` to the wrapper's +0x28 virtual;
// then the holder of 0x08A8CE2C(self, other) receives `value` through its +0x1C virtual. All holders are destroyed.
void func_08A8D1E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 other = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 source_holder = frame.at(0u);
    const u32 property_holder = frame.at(0x4u);
    const u32 wrapper_holder = frame.at(0x8u);
    const u32 target_holder = frame.at(0xCu);

    call(rt, ctx, 0x08A9DD14u, {source_holder});
    const u32 source = word(rt, source_holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D6Cu});
    const u32 property = call(rt, ctx, 0x08A9BC30u, {source});
    call(rt, ctx, 0x08A7C0F0u, {property_holder, property});
    call(rt, ctx, guest::holder_destroy, {source_holder});

    call(rt, ctx, 0x08A7B544u, {wrapper_holder, 0x08CF6F04u, property_holder});
    const u32 wrapper = word(rt, wrapper_holder);
    if (wrapper == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D74u});
    call_virtual(rt, ctx, wrapper, 0x28u, {wrapper, self});

    call(rt, ctx, 0x08A8CE2Cu, {target_holder, self, other});
    const u32 target = word(rt, target_holder);
    give(ctx, target);
    if (target != 0u) {
        const u32 table = word(rt, target);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0x1Cu), {target, value});
    }
    call(rt, ctx, guest::holder_destroy, {target_holder});
    call(rt, ctx, guest::holder_destroy, {wrapper_holder});
    call(rt, ctx, guest::holder_destroy, {property_holder});
}

} // namespace st_08A8D1E0
} // namespace gt::game

GT_DECOMP(0x08A8D1E0u, gt::game::st_08A8D1E0::func_08A8D1E0, gt::ReturnKind::Word);
