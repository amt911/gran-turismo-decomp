// Structured rewrites of functions from 08C10A58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C10A58 {

using namespace gt::game::structured;

// Chains two pointer-to-member calls (self+0x14 on *source, then self+0x1C on its answer) and builds a holder from the
// result and its word +0x10, which is stored into destination. context (t0) goes to 0x08AA2A30, whose value feeds the second call.
void func_08C10A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 extra = call(rt, ctx, 0x08AA2A30u,
                           {argument(ctx, 4), destination, source, argument(ctx, 3), argument(ctx, 4)});

    const u32 object = word(rt, source);
    const u32 first_code = word(rt, self + 0x18u);
    const u32 first_member = word(rt, self + 0x14u);
    const u32 first_this = object + static_cast<u32>(signed_of(first_code) >> 1);
    u32 first_target = first_member;
    if ((first_code & 1u) != 0u) {
        const u32 entry = word(rt, first_this) + first_member;
        give(ctx, entry);
        first_target = word(rt, entry);
    }
    const u32 middle = call(rt, ctx, first_target, {first_this, first_code, first_member, first_target});

    const u32 second_code = word(rt, self + 0x20u);
    const u32 second_this = middle + static_cast<u32>(signed_of(second_code) >> 1);
    u32 second_target;
    if ((second_code & 1u) != 0u) {
        const u32 offset = word(rt, self + 0x1Cu);
        second_target = word(rt, word(rt, second_this) + offset);
    } else {
        second_target = word(rt, self + 0x1Cu);
    }
    const u32 answer = call_pointer(rt, ctx, second_target, {second_this, extra});

    const u32 local = frame.at(0x10u);
    call(rt, ctx, 0x0896418Cu, {local, answer});
    put(rt, frame.at(0x20u), word(rt, answer + 0x10u));
    call(rt, ctx, 0x08BEFE64u, {frame.at(0u), local});
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08C10A58
} // namespace gt::game

GT_DECOMP(0x08C10A58u, gt::game::st_08C10A58::func_08C10A58, gt::ReturnKind::Word);
