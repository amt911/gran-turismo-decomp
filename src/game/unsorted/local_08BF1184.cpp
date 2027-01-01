// Functions that share the helpers of this file.
#include "gt/types/08BF.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 member_function(Game &game, u32 &object, u32 function, u32 adjustment) {
    object += static_cast<u32>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) return word(game, word(game, object) + function);
    return function;
}

} // namespace

// Class_08CCE2A0_pass_value_through_members(self, a1, objects, a3, holder): v = holder->+0's virtual slot 0xFC (gt_core_null_object_check(0x08CA42E0) first when
// that object is 0); p = the member function (self->+0x14, self->+0x18) called on objects->+0; then a tail jump to the
// member function (self->+0x1C, self->+0x20) on p with v.
GT_FUNCTION(0x08BF1184u, Class_08CCE2A0_pass_value_through_members, Word, (Game &game, Ptr<Object_08BF1184> self, u32, Ptr<Object_08BF1184_2> objects, u32, Ptr<Object_08BF1184_4> holder)) {
    const u32 object = holder->f0;
    GT_FRAME(0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0xFCu, {object}).v0;
    u32 first = objects->f0;
    const u32 first_function = member_function(game, first, self->f14, self->f18);
    const u32 part = call_address(game, first_function, {first, self->f14, objects->f0, first_function}).v0;
    u32 second = part;
    const u32 second_function = member_function(game, second, self->f1C, self->second_adjust);
    frame.close();
    return call_address(game, second_function, {second, value}).v0;
}

} // namespace gt::game
