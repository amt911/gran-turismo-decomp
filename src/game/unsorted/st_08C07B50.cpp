// Structured rewrites of functions from 08C07B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls two virtuals of the pair at *holder through the self's slots (+0x14/+0x18 and +0x1C/+0x20), builds a
// shared holder from the second result, moves it into *output, then releases the first holder (possibly through
// 0x08B8542C). Arguments: self, output holder, holder.
GT_FUNCTION(0x08C07B50u, func_08C07B50, Void, (Game &game, u32 self, u32 output, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    const u32 adjust = word(game, self + 0x14u);
    const u32 member = word(game, self + 0x18u);
    const u32 target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, word(game, target) + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, object}).v0;
    const u32 second_member = word(game, self + 0x20u);
    const u32 second_plain = word(game, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, word(game, second_target) + second_plain) : second_plain;
    const u32 answer_2 = call_pointer(game, second_function, {second_target, second_member, answer}).v0;
    func_08B88F44(game, frame.at(4u), answer_2);
    func_08BE9EEC(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 block = word(game, frame.at(4u));
    if (block - 0xCu != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, block - 0xCu);
    }
}

// Looks up the first virtual through the slots at self+0x14/0x18 on *base, feeds the result to the second slot
// pair at +0x1C/0x20, copies word(selected+0x10) into a 0x10-byte holder at sp+0x10, moves it into *destination
// and destroys the temporary. Arguments: self, destination holder, base pointer.
GT_FUNCTION(0x08C08C6Cu, func_08C08C6C, Word, (Game &game, u32 self, u32 destination, u32 a2)) {
    const u32 base = word(game, a2);
    Frame frame(game, 0x40u);
    const u32 member = word(game, self + 0x18u);
    const u32 adjust = word(game, self + 0x14u);
    const u32 target = base + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, word(game, target) + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, base, member}).v0;
    const u32 second_member = word(game, self + 0x20u);
    const u32 second_plain = word(game, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, word(game, second_target) + second_plain) : second_plain;
    const u32 selected = call_pointer(game, second_function, {second_target, answer}).v0;
    func_0896418C(game, frame.at(0x10u), selected);
    put(game, frame.at(0x20u), word(game, selected + 0x10u));
    func_08BEFE64(game, frame.at(0u), frame.at(0x10u));
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Moves the 0x40-byte records between source+0x40 and the container's end (at +4) down by one record, then drops
// the end by 0x40 and destroys the freed record through its first virtual. Arguments: container, source buffer.
// Returns the source buffer.
GT_FUNCTION(0x08C0CA90u, func_08C0CA90, Word, (Game &game, u32 container, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 end = word(game, container + 4u);
    const s32 count = signed_of(end - (source + 0x40u)) >> 6;
    if (source + 0x40u != end && count > 0) {
        u32 from = source + 0x40u;
        u32 to = source;
        for (s32 i = 0; i < count; ++i) {
            put(game, to + 8u, word(game, from + 8u));
            put_float(game, to + 0xCu, float_at(game, from + 0xCu));
            put_float(game, to + 0x10u, float_at(game, from + 0x10u));
            put_float(game, to + 0x14u, float_at(game, from + 0x14u));
            put_float(game, to + 0x18u, float_at(game, from + 0x18u));
            put_float(game, to + 0x1Cu, float_at(game, from + 0x1Cu));
            put(game, to + 4u, word(game, from + 4u));
            func_089FB570(game, to + 0x20u, from + 0x20u);
            func_089FB570(game, to + 0x30u, from + 0x30u);
            from += 0x40u;
            to += 0x40u;
        }
    }
    const u32 last = word(game, container + 4u) - 0x40u;
    put(game, container + 4u, last);
    call_virtual(game, last, 0u, {last});
    return source;
}

// Calls 08AA2A30(argument, a1, pointer, a3) and 08A03ED8(sp, argument+4, pointer, a3), then performs the two
// virtual lookups through self's slot pairs (+0x14/0x18 and +0x1C/0x20), the second on the first's result with
// a1 = the first call's result and a2 = sp. Arguments: self, a1, pointer, a3, argument (t0).
GT_FUNCTION(0x08C10B60u, func_08C10B60, Word, (Game &game, u32 self, u32 a1_in, u32 pointer, u32 a3_in, u32 argument_t0)) {
    Frame frame(game, 0x40u);
    const u32 made = func_08AA2A30(game, argument_t0);
    func_08A03ED8(game, frame.at(0u), argument_t0 + 4u);
    const u32 base = word(game, pointer);
    const u32 size1 = word(game, self + 0x18u);
    const u32 inner1 = word(game, self + 0x14u);
    const u32 at1 = base + static_cast<u32>(signed_of(size1) >> 1);
    const u32 target1 = (size1 & 1u) != 0u ? word(game, word(game, at1) + inner1) : inner1;
    const u32 first = call_address(game, target1, {at1, size1, inner1, target1}).v0;
    const u32 size2 = word(game, self + 0x20u);
    const u32 inner2 = word(game, self + 0x1Cu);
    const u32 at2 = first + static_cast<u32>(signed_of(size2) >> 1);
    const u32 target2 = (size2 & 1u) != 0u ? word(game, word(game, at2) + inner2) : inner2;
    return call_pointer(game, target2, {at2, made, frame.at(0u), target1}).v0;
}

// The list at a0 keeps its end pointer at +4. When that end is not a1 + 4, 0x08B79BAC(a1, a1 + 4, end - (a1 + 4))
// moves the rest; then the end pointer drops by 4. Returns a1.
GT_FUNCTION(0x08C12584u, func_08C12584, Void, (Game &game, u32 list, u32 first)) {
    Frame frame(game, 0x10u);
    const u32 next = first + 4u;
    const u32 end = word(game, list + 4u);
    if (next != end) gt_libc_memmove(game, first, next, end - next);
    put(game, list + 4u, word(game, list + 4u) - 4u);
}

// Same two virtual lookups and temporary-holder move as 08C08C6C, on the same slot layout of self.
// Arguments: self, destination holder, base pointer.
GT_FUNCTION(0x08C13080u, func_08C13080, Word, (Game &game, u32 self, u32 destination, u32 a2)) {
    const u32 base = word(game, a2);
    Frame frame(game, 0x40u);
    const u32 member = word(game, self + 0x18u);
    const u32 adjust = word(game, self + 0x14u);
    const u32 target = base + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, word(game, target) + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, base, member}).v0;
    const u32 second_member = word(game, self + 0x20u);
    const u32 second_plain = word(game, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, word(game, second_target) + second_plain) : second_plain;
    const u32 selected = call_pointer(game, second_function, {second_target, answer}).v0;
    func_0896418C(game, frame.at(0x10u), selected);
    put(game, frame.at(0x20u), word(game, selected + 0x10u));
    func_08BEFE64(game, frame.at(0u), frame.at(0x10u));
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Constructor of the object at a0: vtable 0x08CD04B0, +0x14 cleared, two 0x08B28BE0 members at +0xD8 and +0xAC,
// 0x08A1A9A0 at +0x18, base 0x08A2A4B0, then tail-calls 0x08A5BC54(this, 0x1B0, 4).
GT_FUNCTION(0x08C15DB8u, func_08C15DB8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD04B0u);
        put(game, self + 0x14u, 0u);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08A1A9A0(game, self + 0x18u);
        func_08A2A4B0(game, self);
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
