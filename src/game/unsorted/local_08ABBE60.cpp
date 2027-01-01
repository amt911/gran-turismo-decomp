// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_virtual_at(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    return call_virtual(game, object, slot, arguments).v0;
}

} // namespace

// 0x08ABBE60(out, first, second, third): walks the list at 0x08D7718C (next at +0, object at +4) and asks each object's
// virtual slot 0x38 with (object, out, first, second, third); the first non-zero answer ends the walk and is 1. A walk
// that finds nothing stores a 0 byte at out and answers 0.
GT_FUNCTION(0x08ABBE60u, find_effect_code_listener_entry, Word, (Game &game, Ptr<u8> out, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    Ptr<Object_08ABBE60_node> node = g_handlers_list_head;
    u32 result = 0u;
    while (node != 0u) {
        const u32 object = node->f4;
        if (call_virtual_at(game, object, 0x38u, {object, out, first, second, third}) != 0u) {
            result = 1u;
            break;
        }
        node = node->next;
    }
    if (node == 0u) {
        *out = 0u;
        result = 0u;
    }
    return result;
}

} // namespace gt::game
