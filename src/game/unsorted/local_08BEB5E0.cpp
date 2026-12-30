// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the two dispatches of the invoker: first through the table at +0x14/+0x18, then through the one at
// +0x24/+0x28, passing value_argument to second_call, and tail-calls the second result with the pointer and value.
u32 tagged_int(Game &game, u32 invoker, u32 pointer, u32 value_argument, u32 second_call) {
    GT_FRAME(0x10u);
    const u32 tag = word(game, invoker + 0x18u);
    const u32 index = word(game, pointer);
    const u32 base = word(game, invoker + 0x14u);
    const u32 at = index + static_cast<u32>(static_cast<s32>(tag) >> 1);
    u32 function = base;
    if ((tag & 1u) != 0u) function = word(game, word(game, at) + base);
    high_word_before(game, tag & 1u);
    const u32 result = call_pointer(game, function, {at, index, base, tag}).v0;
    const u32 second_tag = word(game, invoker + 0x28u);
    const u32 half = static_cast<u32>(static_cast<s32>(second_tag) >> 1);
    const u32 second_at = result + half;
    u32 second_function;
    u32 second_pointer = second_at;
    u32 low;
    u32 high;
    if ((second_tag & 1u) == 0u) {
        second_function = word(game, invoker + 0x24u);
        low = 0u;
        high = half;
    } else {
        const u32 second_base = word(game, invoker + 0x24u);
        const u32 sum = word(game, second_at) + second_base;
        second_function = word(game, sum);
        low = sum;
        high = second_base;
    }
    low_word_before(game, low);
    high_word_before(game, high);
    const GuestResult value = call_address(game, second_call, {value_argument});
    low_word_before(game, value.v0);
    high_word_before(game, value.v1);
    frame.close();
    return call_address(game, second_function, {second_pointer, value.v0}).v0;
}

} // namespace

// Dispatches through the invoker's tagged tables and tail-calls the result with the pointer and the value from func_08BE9068.
GT_FUNCTION(0x08BEB5E0u, Class_08CCDC00_dispatch_tagged_int_call, Word, (Game &game, Ptr<Object_08BEB5E0> invoker, u32 pointer, u32 value_argument)) {
    return tagged_int(game, invoker, pointer, value_argument, 0x08BE9068u);
}

// Dispatches through the invoker's tagged tables and tail-calls the result with the pointer and the value from get_bool_value.
GT_FUNCTION(0x08BF41D0u, Class_08CCE698_invoke_with_converted_int, Word, (Game &game, Ptr<Object_08BEB5E0> invoker, u32 pointer, u32 value_argument)) {
    return tagged_int(game, invoker, pointer, value_argument, 0x08B8C590u);
}

// Dispatches through the invoker's tagged tables and tail-calls the result with the pointer and the value from get_bool_value.
GT_FUNCTION(0x08BFF398u, Class_08CCEF68_dispatch_tagged_call, Word, (Game &game, Ptr<Object_08BEB5E0> invoker, u32 pointer, u32 value_argument)) {
    return tagged_int(game, invoker, pointer, value_argument, 0x08B8C590u);
}

} // namespace gt::game
