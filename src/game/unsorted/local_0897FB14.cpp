// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- list walkers (16 functions) ------------------------------------------------------------------------------------
// a0 = self. `first_call(self)` prepares, `list_call(0)` answers the head of a singly linked list (next at +0x0C); for
// every node, a name is built from two stack temporaries (0x08B85EB8(&text, node->word, &flag) then
// 0x08B88F44(&name, &text)) and handed to 0x08BE9D90(self, &name), then both temporaries are released: when a temporary is
// not the shared empty 0x08D74FD0, 0x08B60804(&temporary - 4, -1) drops a reference and a non-positive answer goes on to
// 0x08B8542C(&temporary - 0xC). The 16 functions differ only in the two getters they call.
void walk_list(Game &game, u32 self, u32 first_call, u32 list_call) {
    constexpr u32 kEmptyTemporary = &g_empty_string_sentinel;
    GT_FRAME(0x50u);
    const u32 text = frame.at(0x4u);
    const u32 flag = frame.at(0x2u);
    const u32 name = frame.at(0x10u);
    call_address(game, first_call, {self});
    u32 node = call_address(game, list_call, {0u}).v0;
    if (node == 0u) return;
    for (;;) {
        String_from_text(game, text, word(game, node), flag);
        String_copy(game, name, text);
        put(game, frame.at(0x14u), node);  // the delay slot of the jal stores s1 before the call runs
        const u64 named = find_or_insert_string_key_3(game, self, name);
        put(game, frame.at(0x24u), static_cast<u32>(named >> 32));
        put(game, frame.at(0x8u), static_cast<u32>(named));
        put8(game, frame.at(0xCu), static_cast<u32>(named >> 32));
        put(game, frame.at(0x20u), static_cast<u32>(named));
        const u32 temporary = word(game, name);
        if (temporary - 0xCu != kEmptyTemporary) {
            if (static_cast<s32>(exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, temporary - 0xCu);
            }
        }
        const u32 other = word(game, text);
        if (other - 0xCu != kEmptyTemporary) {
            if (static_cast<s32>(exchange_and_add(game, other - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, other - 0xCu);
            }
        }
        node = word(game, node + 0xCu);
        if (node == 0u) return;
    }
}

} // namespace

GT_FUNCTION(0x0897FB14u, walk_list_registering_names, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    walk_list(game, self, 0x0896BF44u, 0x08BEEA3Cu);
}

} // namespace gt::game
