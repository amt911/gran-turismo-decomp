// Functions that share the helpers of this file.
#include "gt/types/08C1.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct Dispatch {
    u32 function;   // the address the tail call / indirect call goes to
    u32 pointer;    // the adjusted pointer (the tail call's first argument)
    u32 v0;         // what the original holds in v0 when the second call starts
    u32 v1;         // and in v1
};

Dispatch second_dispatch(Game &game, u32 invoker, u32 pointer) {
    const u32 tag = word(game, invoker + 0x28u);
    const u32 half = static_cast<u32>(static_cast<s32>(tag) >> 1);
    const u32 at = pointer + half;
    if ((tag & 1u) == 0u) return {word(game, invoker + 0x24u), at, 0u, half};
    const u32 base = word(game, invoker + 0x24u);
    const u32 sum = word(game, at) + base;
    return {word(game, sum), at, sum, base};
}

u32 first_dispatch(Game &game, u32 invoker, u32 index) {
    const u32 tag = word(game, invoker + 0x18u);
    const u32 base = word(game, invoker + 0x14u);
    const u32 at = index + static_cast<u32>(static_cast<s32>(tag) >> 1);
    if ((tag & 1u) == 0u) {
        return call_pointer(game, base, {at}).v0;
    }
    const u32 table = word(game, at);
    return call_pointer(game, word(game, table + base), {at}).v0;
}

} // namespace

GT_FUNCTION(0x08C13170u, Class_08CD0158_call_setter_with_color, Word, (Game &game, Ptr<Object_08C13170> invoker, Ptr<Object_08C13170_1> object, u32 value_argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    read_color_from_array(game, &local_0, value_argument);
    return call_address(game, target.function, {target.pointer, address_of(local_0)}).v0;
}

} // namespace gt::game
