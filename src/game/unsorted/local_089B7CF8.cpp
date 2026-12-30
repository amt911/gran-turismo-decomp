// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool walk_flagged_nodes(Game &game, u32 object, u32 argument_value, u32 bytes, s32 limit, u32 &tail_object, u32 &tail_argument) {
    u32 answer = 0u;
    GT_FRAME(0x30u);
    answer = word(game, object + 0x124u);
    if (answer == 0u) return false;
    const u32 list = object + 0x138u;
    const u32 marked_index = word(game, list);
    const s32 count = static_cast<s32>(func_08B2080C(game, list));
    s32 steps = limit;
    if (!(limit < count)) steps = static_cast<s32>(func_08B2080C(game, list));
    u32 node = word(game, word(game, object + 0x124u) + 0xF4u);
    if (steps <= 0) return false;
    if (node == 0u) return false;
    u32 index = 0u;
    bool marked = false;
    for (;;) {
        if ((word(game, node + 0xE0u) & 0x1000u) == 0u) {
            const u32 address = bytes + index;
            if (index == marked_index && u8_at(game, address) != 0u) marked = true;
            const u32 value = u8_at(game, address);
            ++index;
            set_flag_bit_three_on_chain(game, node, value);
        }
        node = func_08968A38(game, node);
        if (!(static_cast<s32>(index) < steps)) {
            break;
        }
        if (node == 0u) break;
    }
    if (!marked) return false;
    tail_object = object;
    tail_argument = argument_value;
    return true;
}

} // namespace

GT_FUNCTION(0x089B7CF8u, select_index_from_node_walk, Void, (Game &game, Ptr<Object_089B7CF8> object, u32 request, u32 bytes, u32 limit)) {
    u32 tail_object = 0u;
    u32 tail_argument = 0u;
    if (walk_flagged_nodes(game, object, request, bytes, limit, tail_object, tail_argument)) set_index_and_notify(game, tail_object, tail_argument, 0u);
}

} // namespace gt::game
