// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 member_function(Runtime &rt, u32 &object, u32 function, u32 adjustment) {
    object += static_cast<u32>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) return word(rt, word(rt, object) + function);
    return function;
}

} // namespace

// func_08BF1184(self, a1, objects, a3, holder): v = holder->+0's virtual slot 0xFC (func_08A5BB7C(0x08CA42E0) first when
// that object is 0); p = the member function (self->+0x14, self->+0x18) called on objects->+0; then a tail jump to the
// member function (self->+0x1C, self->+0x20) on p with v.
GT_FUNCTION(0x08BF1184u, func_08BF1184, Word, (Game &game, u32 self, u32, u32 objects, u32, u32 a4)) {
    const u32 object = word(game, a4);
    Frame frame(game, 0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0xFCu, {object}).v0;
    u32 first = word(game, objects);
    const u32 first_function = member_function(game, first, word(game, self + 0x14u), word(game, self + 0x18u));
    const u32 part = call_address(game, first_function, {first, word(game, self + 0x14u), word(game, objects), first_function}).v0;
    u32 second = part;
    const u32 second_function = member_function(game, second, word(game, self + 0x1Cu), word(game, self + 0x20u));
    frame.close();
    return call_address(game, second_function, {second, value}).v0;
}

} // namespace gt::game
