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

// Looks up the first virtual through the slots at self+0x14/0x18 on *base, feeds the result to the second slot
// pair at +0x1C/0x20, copies word(selected+0x10) into a 0x10-byte holder at sp+0x10, moves it into *destination
// and destroys the temporary. Arguments: self, destination holder, base pointer.
void func_08C08C6C(Runtime &rt, AllegrexContext &ctx) {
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

// Copies the 0x2C-byte records between a2 and word(this + 4) to a1 (two words, eight floats at +8..+0x24, the word
// at +0x28), calls 0x08C15E7C(end of the copy, word(this + 4), sp), then lowers word(this + 4) by (a2 - a1) with
// the low 2 bits cleared. Returns a1.
void func_08C15E8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 words = signed_of(word(rt, self + 4u) - third) >> 2;
    const s32 count = static_cast<s32>(static_cast<u32>(words) * 0xBA2E8BA3u);  // mult / mflo
    u32 call_argument = destination;
    if (count > 0) {
        u32 target = destination;
        u32 origin = third;
        for (s32 index = 0; index < count; ++index) {
            put(rt, target, word(rt, origin));
            put(rt, target + 4u, word(rt, origin + 4u));
            if (target + 8u != origin + 8u) {
                put(rt, target + 0xCu, word(rt, origin + 0xCu));
                put(rt, target + 8u, word(rt, origin + 8u));
                put(rt, target + 0x14u, word(rt, origin + 0x14u));
                put(rt, target + 0x10u, word(rt, origin + 0x10u));
            }
            if (target + 0x18u != origin + 0x18u) {
                put(rt, target + 0x1Cu, word(rt, origin + 0x1Cu));
                put(rt, target + 0x18u, word(rt, origin + 0x18u));
                put(rt, target + 0x24u, word(rt, origin + 0x24u));
                put(rt, target + 0x20u, word(rt, origin + 0x20u));
            }
            put(rt, target + 0x28u, word(rt, origin + 0x28u));
            target += 0x2Cu;
            origin += 0x2Cu;
        }
        call_argument = target;
    }
    call(rt, ctx, 0x08C15E7Cu, {call_argument, word(rt, self + 4u), frame.at(0u)});
    const u32 distance = (third - destination) & ~3u;
    put(rt, self + 4u, word(rt, self + 4u) - distance);
    give(ctx, destination);
}

} // namespace st_08C07B50
} // namespace gt::game

GT_DECOMP(0x08C07B50u, gt::game::st_08C07B50::func_08C07B50, gt::ReturnKind::Word);
GT_DECOMP(0x08C08C6Cu, gt::game::st_08C07B50::func_08C08C6C, gt::ReturnKind::Word);
GT_DECOMP(0x08C12584u, gt::game::st_08C07B50::func_08C12584, gt::ReturnKind::Word);
GT_DECOMP(0x08C13080u, gt::game::st_08C07B50::func_08C13080, gt::ReturnKind::Word);
GT_DECOMP(0x08C15DB8u, gt::game::st_08C07B50::func_08C15DB8, gt::ReturnKind::Word);
GT_DECOMP(0x08C15E8Cu, gt::game::st_08C07B50::func_08C15E8C, gt::ReturnKind::Word);
