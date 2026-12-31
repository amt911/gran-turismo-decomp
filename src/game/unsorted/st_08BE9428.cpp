// Structured rewrites of functions from 08BE9428 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x0896A35C with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
GT_FUNCTION(0x08BE9428u, mWidget_get_window_position, Word, (Game &game, Ptr<Object_08BE9428> self, u32 value)) {
    GT_FRAME(0x10u);
    get_rectangle_by_mode(game, value, address_of(self->x), address_of(self->y), 0u, 0u);
    return self;
}

// Evaluates two floats (0x08AA2898 on t0 and t0+4), calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1), then
// tail-calls the member at self+0x1C/+0x20 on its answer + (adjust >> 1) with (that pointer, object, float1, float2).
// a0 = self, a1 = ? (unused), a2 = holder, t0 = source.
GT_FUNCTION(0x08BFC0C4u, Class_08CCEC48_call_member_chain_with_floats, Word, (Game &game, Ptr<Object_08BFC0C4> self, u32, Ptr<Object_08BFC0C4_2> holder, u32, u32 source)) {
    float first_value;
    float second_value;
    u32 target;
    u32 second;
    u32 object;
    {
        GT_FRAME(0x20u);
        first_value = get_held_float(game, source);
        second_value = get_held_float(game, source + 4u);
        const u32 adjust = self->adjust;
        const u32 base = holder->base;
        const u32 function = self->function;
        const Ptr<Object_08BFC0C4_receiver> receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
        u32 callee = function;
        if ((adjust & 1u) != 0u) {
            const u32 entry = receiver->f0 + function;
            callee = word(game, entry);
            low_word_before(game, entry);
        }
        object = call_address(game, callee, {receiver, adjust, function, callee}).v0;
        const u32 second_adjust = self->second_adjust;
        const u32 second_function = self->second_function;
        second = object + static_cast<u32>(signed_of(second_adjust) >> 1);
        target = second_function;
        u32 slot = 0u;
        if ((second_adjust & 1u) != 0u) {
            slot = Ptr<Object_08BFC0C4_second>(second)->f0 + second_function;
            target = word(game, slot);
        }
        // v0 at the jump: 0, or the address of the table slot of a virtual member.
        low_word_before(game, slot);
    }
    return call_address(game, target, {second, object}, {first_value, second_value}).v0;
}

} // namespace gt::game
