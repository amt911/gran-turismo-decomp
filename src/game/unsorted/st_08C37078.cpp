// Structured rewrites of functions from 08C37078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C37078 {

using namespace gt::game::structured;

namespace {

// One component of `vector * matrix` for a 3x3 float matrix with rows at +0, +0xC and +0x18.
static float transformed_axis_r519(Runtime &rt, u32 matrix, u32 axis, float x, float y, float z) {
    const u32 column = matrix + axis * 4u;
    float sum = psp_mul(x, float_at(rt, column)) + 0.0f;  // the + 0 turns -0 into +0
    sum = sum + psp_mul(y, float_at(rt, column + 0xCu));
    return sum + psp_mul(z, float_at(rt, column + 0x18u));
}

} // namespace

} // namespace st_08C37078
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C37078;

// Calls 0x08AA2920/0x08AA29A8-style `first` on argument 4, then the member function (+0x14, +0x18) of the object on
// *argument 2, and tail calls the member function (+0x1C, +0x20) of what that returns, passing on the first result.
static u32 member_chain_tail_r519(Game &game, u32 object, u32 a1, u32 holder, u32 a3, u32 value_source, u32 first) {
    u32 self = 0u;
    u32 target = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        value = call_address(game, first, {value_source, a1, holder, a3}).v0;
        const u32 adjust = word(game, object + 0x18u);
        const u32 base = word(game, holder);
        const u32 function = word(game, object + 0x14u);
        const u32 receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
        u32 method = function;
        if ((adjust & 1u) != 0u) {
            const u32 entry = word(game, receiver) + function;
            method = word(game, entry);
        }
        const u32 result = call_address(game, method, {receiver, adjust, function, method}).v0;

        const u32 next_adjust = word(game, object + 0x20u);
        self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        if ((next_adjust & 1u) != 0u) {
            const u32 offset = word(game, object + 0x1Cu);
            const u32 entry = word(game, self) + offset;
            low_word_before(game, entry);
            target = word(game, entry);
        } else {
            low_word_before(game, 0u);
            target = word(game, object + 0x1Cu);
        }
    }
    return call_address(game, target, {self, value}).v0;
}

// Chains two member functions of the object (+0x14/+0x18 on *a2, then +0x1C/+0x20 on its result), builds a temporary
// from the value with 0x08BF3BD0, assigns it to a1 and destroys it. a0 = object, a1 = destination, a2 = holder.
GT_FUNCTION(0x08C37078u, Class_08CD5690_call_uint_getter_chain, Word, (Game &game, Ptr<Object_08C36BAC> object, u32 destination, Ptr<Object_08C37078_2> holder)) {
    GT_FRAME(0x20u);
    const u32 adjust = object->adjust;
    const u32 base = holder->base;
    const u32 function = object->function;
    const Ptr<Object_08C37078_receiver> receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 method = function;
    if ((adjust & 1u) != 0u) method = word(game, receiver->method_table + function);
    const u32 result = call_pointer(game, method, {receiver, function, base, adjust}).v0;

    const u32 next_adjust = object->next_adjust;
    const Ptr<Object_08C37078_self> self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_method = 0u;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = object->offset;
        next_method = word(game, self->method_table + offset);
    } else {
        next_method = object->offset;
    }
    const u32 value = call_pointer(game, next_method, {self, result}).v0;

    GT_LOCAL(u32, temporary, 0u);
    assign_uint_value(game, address_of(temporary), value);
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Member function chain of `object` on *holder, ending in a tail call that receives what 0x08AA2920(first_argument) returned.
GT_FUNCTION(0x08C38290u, Class_08CD59B0_call_member_chain_with_result, Word, (Game &game, Ptr<Object_08C38290> object, u32 second_argument, u32 holder, u32 fourth_argument, u32 first_argument)) {
    return member_chain_tail_r519(game, object, second_argument, holder, fourth_argument, first_argument, 0x08AA2920u);
}

// Member function chain of `object` on *holder, ending in a tail call that receives what 0x08AA29A8(first_argument) returned.
GT_FUNCTION(0x08C38400u, Class_08CD5920_call_member_chain_with_result, Word, (Game &game, Ptr<Object_08C38290> object, u32 second_argument, u32 holder, u32 fourth_argument, u32 first_argument)) {
    return member_chain_tail_r519(game, object, second_argument, holder, fourth_argument, first_argument, 0x08AA29A8u);
}

} // namespace gt::game
