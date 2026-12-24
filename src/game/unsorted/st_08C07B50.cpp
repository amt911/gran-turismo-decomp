// Structured rewrites of functions from 08C07B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C07B50 {

using namespace gt::game::structured;

// Calls two virtuals of the pair at *holder through the self's slots (+0x14/+0x18 and +0x1C/+0x20), builds a
// shared holder from the second result, moves it into *output, then releases the first holder (possibly through
// 0x08B8542C). Arguments: self, output holder, holder.
void func_08C07B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 member = word(rt, self + 0x18u);
    const u32 target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    const u32 answer = call_pointer(rt, ctx, function, {target, adjust, object});
    const u32 second_member = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    call_pointer(rt, ctx, second_function, {second_target, second_member, answer});
    call(rt, ctx, 0x08B88F44u, {frame.at(4u), given(ctx)});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 block = word(rt, frame.at(4u));
    if (block - 0xCu != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
    }
}

// The list at a0 keeps its end pointer at +4. When that end is not a1 + 4, 0x08B79BAC(a1, a1 + 4, end - (a1 + 4))
// moves the rest; then the end pointer drops by 4. Returns a1.
void func_08C12584(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 next = first + 4u;
    const u32 end = word(rt, list + 4u);
    if (next != end) call(rt, ctx, 0x08B79BACu, {first, next, end - next});
    put(rt, list + 4u, word(rt, list + 4u) - 4u);
    give(ctx, first);
}

// Same two virtual lookups and temporary-holder move as 08C08C6C, on the same slot layout of self.
// Arguments: self, destination holder, base pointer.
void func_08C13080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 base = word(rt, argument(ctx, 2));
    GuestFrame frame(ctx, 0x40u);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 target = base + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    const u32 answer = call_pointer(rt, ctx, function, {target, adjust, base, member});
    const u32 second_member = word(rt, self + 0x20u);
    const u32 second_plain = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(rt, word(rt, second_target) + second_plain) : second_plain;
    const u32 selected = call_pointer(rt, ctx, second_function, {second_target, answer});
    call(rt, ctx, 0x0896418Cu, {frame.at(0x10u), selected});
    put(rt, frame.at(0x20u), word(rt, selected + 0x10u));
    call(rt, ctx, 0x08BEFE64u, {frame.at(0u), frame.at(0x10u)});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Constructor of the object at a0: vtable 0x08CD04B0, +0x14 cleared, two 0x08B28BE0 members at +0xD8 and +0xAC,
// 0x08A1A9A0 at +0x18, base 0x08A2A4B0, then tail-calls 0x08A5BC54(this, 0x1B0, 4).
void func_08C15DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD04B0u);
        put(rt, self + 0x14u, 0u);
        call(rt, ctx, 0x08B28BE0u, {self + 0xD8u});
        call(rt, ctx, 0x08B28BE0u, {self + 0xACu});
        call(rt, ctx, 0x08A1A9A0u, {self + 0x18u});
        call(rt, ctx, 0x08A2A4B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x000001B0u, 4u});
}

} // namespace st_08C07B50
} // namespace gt::game

GT_DECOMP(0x08C07B50u, gt::game::st_08C07B50::func_08C07B50, gt::ReturnKind::Word);
GT_DECOMP(0x08C12584u, gt::game::st_08C07B50::func_08C12584, gt::ReturnKind::Word);
GT_DECOMP(0x08C13080u, gt::game::st_08C07B50::func_08C13080, gt::ReturnKind::Word);
GT_DECOMP(0x08C15DB8u, gt::game::st_08C07B50::func_08C15DB8, gt::ReturnKind::Word);
