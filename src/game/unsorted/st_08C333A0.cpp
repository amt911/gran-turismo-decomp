// Structured rewrites of functions from 08C333A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Inserts the text holder into the list of `owner` as a new 0x18-byte node (sorted by 0x08B36170 when `force_left` is clear and
// `node` is not the list head); returns the new node.
GT_FUNCTION(0x08C333A0u, insert_text_node_2, Word, (Game &game, Ptr<Object_08C333A0> owner, u32 force_left, Ptr<Object_08C333A0_2> node, Ptr<Object_08C333A0_3> holder)) {
    GT_FRAME(0x30u);
    const u32 head = owner + 4u;
    bool left = true;
    if (force_left == 0u && node != head) {
        const Ptr<Object_08838DA8_1> holder_text = holder->holder_text;
        const Ptr<Object_08838DA8_1> node_text = node->node_text;
        const u32 holder_length = word(game, holder_text - 0xCu);
        const u32 node_length = word(game, node_text - 0xCu);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = gt_libc_memcmp(game, holder_text, node_text, shorter);
        const s32 order = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (order >= 0) left = false;
    }
    const Ptr<Object_08C333A0_result> made = allocate_memory(game, 0x18u, 4u);
    const Ptr<Object_08C333A0_part> part = address_of(made->part);
    if (part != 0u) {
        String_copy(game, pointer_cast<Object_08B88F44>(part), address_of(holder->holder_text));
        part->f4 = holder->f4;
    }
    tree_insert_and_rebalance(game, left ? 1u : 0u, pointer_cast<Object_08B5F2B8_1>(made), pointer_cast<Object_08B5F2B8_1>(node), head);
    owner->f14 += 1u;
    return made;
}

// Destroys each 4-byte holder element in [first, last).
GT_FUNCTION(0x08C351DCu, destroy_holders_3, Void, (Game &game, Ptr<u32> value, u32 end, u32)) {
    const Ptr<u32> first = value;
    const u32 last = end;
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 4u) {
        gt_core_holder_destroy(game, element);
    }
}

// Copies the 0xC-byte records in [source, end) to destination (the word at +0, the string through 0x08AAE214 at +4 and the
// byte at +8); returns the destination after the last record.
GT_FUNCTION(0x08C3564Cu, copy_construct_word_string_byte_records, Word, (Game &game, Ptr<Object_08C35198> value, u32 source_end, u32 destination)) {
    const Ptr<Object_08C35198> source = value;
    const u32 end = source_end;
    GT_FRAME(0x20u);
    for (u32 from = source; from != end; from += 0xCu, destination += 0xCu) {
        if (destination != 0u) {
            put(game, destination, word(game, from));
            func_08AAE214(game, destination + 4u, from + 4u);
            put8(game, destination + 8u, u8_at(game, from + 8u));
        }
    }
    return destination;
}

} // namespace gt::game
