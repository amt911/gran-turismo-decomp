// Functions that share the helpers of this file.
#include "gt/types/08B5.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 compare(Game &game, u32 owner, u32 result, u32 argv, u32 first, u32 second) {
    Holder_make_empty(game, result);
    for (u32 slot = argv; slot != argv + 8u; slot += 4u) (void)Holder_make_empty(game, slot);
    if (argv != first) (void)gt_core_holder_reset(game, argv, word(game, first));
    if (argv + 4u != second) (void)gt_core_holder_reset(game, argv + 4u, word(game, second));
    u32 comparator = word(game, owner + 0x2Cu);
    if (comparator == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, comparator) + 0xCCu), {comparator, result, 2u, argv});
    comparator = word(game, result);
    if (comparator == 0u) (void)gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, word(game, word(game, comparator) + 0x30u), {comparator}).v0;
    gt_core_holder_destroy(game, argv + 4u);
    gt_core_holder_destroy(game, argv);
    gt_core_holder_destroy(game, result);
    return answer;
}

} // namespace

GT_FUNCTION(0x08C28AC0u, insert_unique_by_comparator, DoubleWord, (Game &game, Ptr<Object_08C28918> map, Ptr<Object_08C28918_3> key)) {
    GT_FRAME(0x60u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const Ptr<u32> result_ref = sp(0x0u);
    const Ptr<Object_08C28AC0_argv> argv = sp(0xCu);
    const Ptr<Object_08C28AC0_flag_slot> flag_slot = sp(0x8u);

    put(game, sp(0x20u), 0u);
    put(game, sp(0x24u), 0u);
    Ptr<Object_08B5F174> parent = address_of(map->tree_header);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(map->tree_header.parent.root);
    u32 inserted = 1u;
    bool descend_done = false;
    if (node != 0u) {
        u32 answer;
        for (;;) {
            answer = compare(game, map->comparator, result_ref, argv, key, node + 0x10u) & 0xFFu;
            const Ptr<Object_08B5F174> next = word(game, node + (answer == 0u ? 0xCu : 0x8u));
            if (next == 0u) break;
            node = next;
        }
        parent = node;
        if (answer == 0u) {
            descend_done = true;  // straight to the second comparison
        }
    }
    bool need_compare = descend_done;
    if (!descend_done) {
        // Empty map, or a true result on the last step: insert at once when the parent is the leftmost node.
        if (parent == map->tree_header.leftmost.leftmost) {
            node = insert_string_pair_node(game, map, 0u, pointer_cast<Object_08B5F2B8_1>(parent), key);
            inserted = 1u;
        } else {
            node = get_previous_tree_node(game, parent);
            need_compare = true;
        }
    }
    if (need_compare) {
        const u32 answer = compare(game, map->comparator, result_ref, argv, node + 0x10u, key);
        if (answer == 0u) {
            inserted = 0u;
        } else {
            node = insert_string_pair_node(game, map, 0u, pointer_cast<Object_08B5F2B8_1>(parent), key);
            inserted = 1u;
        }
    }
    put8(game, flag_slot, static_cast<u8>(inserted));
    const u32 flag_word = flag_slot->f0;
    put(game, sp(0x20u), node);
    put(game, sp(0x24u), flag_word);
    return pair(word(game, sp(0x20u)), word(game, sp(0x24u)));
}

} // namespace gt::game
