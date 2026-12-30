// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_cell(Game &game, u32 data, u32 flag) {
    constexpr u32 kEmptyCell = &g_empty_string_sentinel;
      // the delay slot of the empty-cell branch
    if (data - 0xCu == kEmptyCell) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the positive-answer branch
    if (static_cast<s32>(references) <= 0) (void)String_free_block(game, data - 0xCu);
}

// --- string-map name registrars (nine functions) -----------------------------------------------------------------
// a0 = self. `base(self)` constructs the base object, `first(0)` answers the head of a list whose next pointer is at
// +0x0C. For each node: its word at +0 is turned into a temporary string at sp + 4 (0x08B85EB8(text, node->word, &flag)
// with the flag byte at sp + 2), copied into the pair at sp + 0x10 (0x08B88F44(pair, text)) whose second word at
// sp + 0x14 is the node itself, and the pair is inserted into self's map (0x08BE9D90(self, pair)). Both temporaries are
// released (0x08B60804 / 0x08B8542C; the first with the scratch byte sp + 1, the second with sp), and the second cell
// word is loaded into v0 before its release, so v0 ends as the asm leaves it when the list runs out.
void register_names(Game &game, u32 self, u32 base, u32 first_function) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    call_address(game, base, {self});
    u32 node = call_address(game, first_function, {0u}).v0;
    if (node == 0u) return;  // v0 = the list call's answer, 0
    for (;;) {
        String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), word(game, node), frame.at(2u));
        String_copy(game, frame.at(0x10u), &local_4);
        put(game, frame.at(0x14u), node);  // the pair's second word, the delay slot of the insert
        find_or_insert_string_key_3(game, self, frame.at(0x10u));
        release_cell(game, word(game, frame.at(0x10u)), frame.at(1u));
          // `lw v0, 4(sp)` at the head of the second cleanup
        release_cell(game, local_4, frame.at(0u));
        node = word(game, node + 0xCu);
        if (node == 0u) return;
    }
}

} // namespace

GT_FUNCTION(0x08974F64u, func_08974F64, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089D8F3Cu, 0x08BEC8A8u);
}

GT_FUNCTION(0x089C2FACu, func_089C2FAC, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A10020u, 0x08BFFDC0u);
}

GT_FUNCTION(0x089CAF8Cu, func_089CAF8C, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A0DF1Cu, 0x08C01D9Cu);
}

GT_FUNCTION(0x089E6624u, func_089E6624, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0899B04Cu, 0x08C09670u);
}

} // namespace gt::game
