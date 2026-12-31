// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The list walkers (a0 = self): `prepare(self)`, then `head(0)` answers the head of a linked list (next at +0x0C); for every node
// 0x08B85EB8(&text, node[0], &flag) and 0x08B88F44(&name, &text) build two temporaries, the node is stored at name + 4 (the delay
// slot of the next call, which reads it) and 0x08BE9D90(self, &name) consumes it; then `name` and `text` are released: when the
// temporary's header (word - 0xC) is not the shared empty 0x08D74FD0, 0x08B60804(word - 4, -1) drops a reference and a
// non-positive answer goes on to 0x08B8542C(word - 0xC, &byte). The v0/v1 of the consumer are also parked in the frame.
void walk_list(Game &game, u32 self, u32 prepare, u32 head) {
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    GT_FRAME(0x50u);
    const u32 text = frame.at(0x4u);
    const u32 flag = frame.at(0x2u);
    const u32 name = frame.at(0x10u);
    call_address(game, prepare, {self});
    u32 node = call_address(game, head, {0u}).v0;
    if (node == 0u) return;
    for (;;) {
        String_from_text(game, text, word(game, node), flag);
        String_copy(game, name, text);
        put(game, name + 4u, node);
        const u64 consumed = find_or_insert_string_key_3(game, self, name);
        put(game, frame.at(0x24u), static_cast<u32>(consumed >> 32));
        put(game, frame.at(0x8u), static_cast<u32>(consumed));
        put8(game, frame.at(0xCu), static_cast<u8>(u8_at(game, (frame.at(0x24u)))));
        put(game, frame.at(0x20u), static_cast<u32>(consumed));
        const u32 first = word(game, name);
        if (first - 0xCu != kEmpty) {
            const u32 answer = exchange_and_add(game, first - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(answer) <= 0) String_free_block(game, first - 0xCu);
        }
        const u32 second = word(game, text);
          // 0x089FFEF8, v0 when the string is the empty one
        if (second - 0xCu != kEmpty) {
            const u32 answer_2 = exchange_and_add(game, second - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(answer_2) <= 0) String_free_block(game, second - 0xCu);
        }
        node = word(game, node + 0xCu);
        if (node == 0u) return;
    }
}

} // namespace

GT_FUNCTION(0x089A4AE4u, func_089A4AE4, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    walk_list(game, self, 0x08A0DF1Cu, 0x08BF5A9Cu);
}

GT_FUNCTION(0x089B8580u, func_089B8580, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    walk_list(game, self, 0x08A0DF1Cu, 0x08BFDEDCu);
}

GT_FUNCTION(0x089B9B48u, walk_list_with_callbacks, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    walk_list(game, self, 0x089BCCDCu, 0x08BFE5A4u);
}

GT_FUNCTION(0x089D0A5Cu, walk_list_2, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    walk_list(game, self, 0x089958A0u, 0x08C02400u);
}

GT_FUNCTION(0x089F88A0u, walk_name_list, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    walk_list(game, self, 0x089D7BE0u, 0x08C0C34Cu);
}

GT_FUNCTION(0x089FFE38u, walk_name_list_2, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    walk_list(game, self, 0x08A10020u, 0x08C0EF40u);
}

} // namespace gt::game
