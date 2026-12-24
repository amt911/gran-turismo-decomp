// Structured rewrites of functions from 08A6DA50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6DA50 {

using namespace gt::game::structured;

// Asks the object held at *a3 for a string and compares it with the string at self+0x14. a1 is the holder that receives a new
// bool object: true when self's string is greater than the returned one. The returned string is then released.
void func_08A6DA50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    const u32 member = word(rt, source);
    if (member == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CB06B8u, result, argument(ctx, 2), source});
    }
    call_virtual(rt, ctx, member, 0xCu, {frame.at(4u), member, argument(ctx, 2), argument(ctx, 3)});

    const u32 own = word(rt, self + 0x14u);
    const u32 other = word(rt, frame.at(4u));
    const u32 own_length = word(rt, own - 0xCu);
    put(rt, frame.at(0xCu), own_length);
    const u32 other_length = word(rt, other - 0xCu);
    const u32 shorter = other_length < own_length ? frame.at(0x10u) : frame.at(0xCu);
    put(rt, frame.at(0x10u), other_length);
    s32 difference = signed_of(own_length - other_length);
    const s32 order = signed_of(call(rt, ctx, guest::memcmp, {own, other, word(rt, shorter), shorter}));
    if (order != 0) difference = order;

    u32 left_in_a1 = call_full(rt, ctx, guest::new_bool_object,
                               {frame.at(8u), difference > 0 ? 1u : 0u, argument(ctx, 2), argument(ctx, 3)}).a1;
    if (result != frame.at(8u)) {
        left_in_a1 = call_full(rt, ctx, guest::holder_reset, {result, word(rt, frame.at(8u))}).a1;
    }
    // The destructor is handed whatever the previous callee left in a1.
    call(rt, ctx, guest::holder_destroy, {frame.at(8u), left_in_a1});

    // Release of the returned copy-on-write string: its header is 0xC bytes before the characters, the count at +8.
    const u32 characters = word(rt, frame.at(4u));
    const u32 header = characters - 0xCu;
    give(ctx, 0x08D74FD0u);  // the shared empty string, which is never released
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu, argument(ctx, 2)}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u), argument(ctx, 2)});
    }
}

} // namespace st_08A6DA50
} // namespace gt::game

GT_DECOMP(0x08A6DA50u, gt::game::st_08A6DA50::func_08A6DA50, gt::ReturnKind::Word);
