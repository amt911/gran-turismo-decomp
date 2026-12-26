// Structured rewrites of functions from 08BE9428 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08BE9428u, func_08BE9428, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    func_0896A35C(game, value, self, self + 4u, 0u, 0u);
    return self;
}

// Evaluates two floats (0x08AA2898 on t0 and t0+4), calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1), then
// tail-calls the member at self+0x1C/+0x20 on its answer + (adjust >> 1) with (that pointer, object, float1, float2).
// a0 = self, a1 = ? (unused), a2 = holder, t0 = source.
GT_FUNCTION(0x08BFC0C4u, func_08BFC0C4, Word, (Game &game, u32 self, u32, u32 holder, u32, u32 source)) {
    float first_value;
    float second_value;
    u32 target;
    u32 second;
    u32 object;
    {
        Frame frame(game, 0x20u);
        first_value = func_08AA2898(game, source);
        second_value = func_08AA2898(game, source + 4u);
        const u32 adjust = word(game, self + 0x18u);
        const u32 base = word(game, holder);
        const u32 function = word(game, self + 0x14u);
        const u32 receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(game, word(game, receiver) + function);
        object = call_pointer(game, callee, {receiver, adjust, function}).v0;
        const u32 second_adjust = word(game, self + 0x20u);
        const u32 second_function = word(game, self + 0x1Cu);
        second = object + static_cast<u32>(signed_of(second_adjust) >> 1);
        target = second_function;
        if ((second_adjust & 1u) != 0u) target = word(game, word(game, second) + second_function);
        low_word_before(game, target);
    }
    return call_address(game, target, {second, object}, {first_value, second_value}).v0;
}

} // namespace gt::game
