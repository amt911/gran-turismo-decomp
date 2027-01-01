// Functions that share the helpers of this file.
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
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

GT_FUNCTION(0x08C05BCCu, Class_08CCF4F0_set_bound_bool, Word, (Game &game, Ptr<Object_08C05BCC> invoker, Ptr<Object_08C05BCC_1> object, u32 value_argument)) {
    GT_FRAME(0x10u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    const u32 value = get_bool_value(game, value_argument);
    frame.close();
    return call_address(game, target.function, {target.pointer, value}).v0;
}

GT_FUNCTION(0x08C076C8u, Class_08CCF6E8_call_member_chain_with_float, Word, (Game &game, Ptr<Object_08C05BCC> invoker, Ptr<Object_08C076C8_1> object, u32 value_argument)) {
    GT_FRAME(0x10u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    const float value = func_08B8C5D4(game, value_argument);
    frame.close();
    return call_address(game, target.function, {target.pointer}, {value}).v0;
}

GT_FUNCTION(0x08C0A460u, Class_08CCF958_set_bound_bool, Word, (Game &game, Ptr<Object_08C05BCC> invoker, Ptr<Object_08C0A460_1> object, u32 value_argument)) {
    GT_FRAME(0x10u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    const u32 value = get_bool_value(game, value_argument);
    frame.close();
    return call_address(game, target.function, {target.pointer, value}).v0;
}

GT_FUNCTION(0x08C0BC20u, Class_08CCFC00_set_bound_bool, Word, (Game &game, Ptr<Object_08C05BCC> invoker, Ptr<Object_08C0BC20_1> object, u32 value_argument)) {
    GT_FRAME(0x10u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    const u32 value = get_bool_value(game, value_argument);
    frame.close();
    return call_address(game, target.function, {target.pointer, value}).v0;
}

GT_FUNCTION(0x08C1344Cu, Class_08CD0110_invoke_with_float_value, Word, (Game &game, Ptr<Object_08C05BCC> invoker, Ptr<Object_08C1344C_1> object, u32 value_argument)) {
    GT_FRAME(0x10u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    const float value = func_08B8C5D4(game, value_argument);
    frame.close();
    return call_address(game, target.function, {target.pointer}, {value}).v0;
}

GT_FUNCTION(0x08C1E858u, Class_08CD22D0_call_setter_with_bool, Word, (Game &game, Ptr<Object_08C05BCC> invoker, Ptr<Object_08C1E858_1> object, u32 value_argument)) {
    GT_FRAME(0x10u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    const u32 value = get_bool_value(game, value_argument);
    frame.close();
    return call_address(game, target.function, {target.pointer, value}).v0;
}

} // namespace gt::game
