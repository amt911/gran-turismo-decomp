// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// A virtual dispatch through a holder in t0: index = t0[1], offset = t0[0]. An odd index means the offset is a vtable
// slot (base + index/2 is the object), an even one the function itself. The result is built at sp+4 (int through
// 0x08A85B1C or float through 0x08A87EEC) and both temporaries are released.
u32 dispatch_builder(Game &game, u32 destination, u32 a1, u32 a2, u32 a3, u32 holder, u32 first, u32 builder, bool float_result) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 index = word(game, holder + 4u);
    const u32 offset = word(game, holder);
    call_address(game, first, {address_of(local_0), a1, a2, a3});
    const u32 base = local_0;
    const u32 half = static_cast<u32>(static_cast<s32>(index) >> 1);
    const u32 address = base + half;
    const u32 target = (index & 1u) != 0u ? word(game, word(game, address) + offset) : offset;
    GT_LOCAL(u32, temporary, 4u);
    const GuestResult result = call_address(game, target, {address});
    if (float_result) {
        call_address(game, builder, {address_of(temporary)}, {result.f0});
    } else {
        call_address(game, builder, {address_of(temporary), result.v0});
    }
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    gt_core_holder_destroy(game, &temporary);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// 0x08BFFC10 / 0x08C0AF24 / 0x08C0B060 / 0x08C0B204 / 0x08C1984C / 0x08C1B07C: dispatch through the holder in t0 and
// build the result (int or float).
GT_FUNCTION(0x08C1984Cu, build_value_via_holder, Word, (Game &game, u32 destination, u32 first, u32 second, u32 third, Ptr<Object_08C1984C_4> holder)) {
    return dispatch_builder(game, destination, first, second, third, holder, 0x08A23C8Cu, 0x08A87EECu, true);
}

} // namespace gt::game
