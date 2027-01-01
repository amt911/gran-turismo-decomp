// Structured rewrites of functions from 08AB8DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08ABA314, then walks the list at 0x08CFFA18 and calls virtual slot +0x14 of each node's object.
GT_FUNCTION(0x08AB9588u, notify_all_listed_objects_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    notify_all_second_list_objects(game);
    u32 result = 0x08D00000u;
    for (Ptr<Object_08AB9588_node> node = g_listed_object_list_head; node != 0u; node = node->next) {
        const u32 object = node->f0;
        result = call_virtual(game, object, 0x14u, {object}).v0;
    }
    return result;
}

} // namespace gt::game
