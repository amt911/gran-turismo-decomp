// Structured rewrites of functions from 08A3397C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3397C {

using namespace gt::game::structured;

// Adds two 64-bit numbers reached through two holder objects at `self` (a0) and `source` (a1), stores the sum in the target
// object reached through `self` (+0x14 low, +0x18 high), resets `self`'s holder to the target and frees the temporaries.
void func_08A3397C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);

    // 0x08B2DFB4 returns the left 64-bit value, 0x08A33604 builds a holder in frame slot 0.
    const u64 left = call_wide(rt, ctx, 0x08B2DFB4u, {self, source});
    call(rt, ctx, 0x08A33604u, {frame.at(0u), source});
    const u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CACCECu});
    const u64 right = call_wide(rt, ctx, 0x08B1B668u, {holder + 0x14u});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});

    // 0x08A337A8 builds the target holder in frame slot 4.
    call(rt, ctx, 0x08A337A8u, {frame.at(4u)});
    const u32 target = word(rt, frame.at(4u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CACCECu});

    const u32 low = static_cast<u32>(left) + static_cast<u32>(right);
    const u32 carry = low < static_cast<u32>(left) ? 1u : 0u;
    const u32 high = carry + (static_cast<u32>(left >> 32) + static_cast<u32>(right >> 32));
    const u64 sum = call_wide(rt, ctx, 0x08B1B740u, {low, high});
    const u32 sum_low = static_cast<u32>(sum);
    const u32 sum_high = static_cast<u32>(sum >> 32);
    give_pair(ctx, sum_low, sum_high);

    put(rt, frame.at(0x10u), sum_low);
    put(rt, frame.at(0x14u), sum_high);
    put(rt, frame.at(8u), sum_low);
    put(rt, frame.at(0xCu), sum_high);
    put(rt, target + 0x18u, sum_high);
    put(rt, target + 0x14u, sum_low);
    if (self != frame.at(4u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

} // namespace st_08A3397C
} // namespace gt::game

GT_DECOMP(0x08A3397Cu, gt::game::st_08A3397C::func_08A3397C, gt::ReturnKind::Word);
