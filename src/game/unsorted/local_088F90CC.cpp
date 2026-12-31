// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/088F.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 for_each_node(Game &game, u32 head, u32 high, u32 slot) {
    GT_FRAME(0x10u);
    low_word_before(game, high);
    u32 node = word(game, head);
    u32 result = high;
    while (node != 0u) {
        const u32 object = word(game, node + 4u);
        result = call_virtual(game, object, slot, {object}).v0;
        node = word(game, node);
    }
    return result;
}

} // namespace

// call_next_method_on_all_objects(self): for each of 4 slots whose bit in the mask word at self + 0x2C is clear, the two objects at
// self + 8 x slot + 4 and + 8 (when set) get their virtual slot 0x40.
GT_FUNCTION(0x088F90CCu, call_next_method_on_all_objects, Word, (Game &game, Ptr<Object_088F90CC> self)) {
    GT_FRAME(0x20u);
    Ptr<u32> result = 0u;
    for (u32 slot = 0u; slot < 4u; ++slot) {
        const Ptr<u32> mask_address = address_of(self->slot_masks[slot >> 5]);
        result = mask_address;
        if (((*mask_address >> (slot & 31u)) & 1u) != 0u) continue;
        for (u32 part = 0u; part < 2u; ++part) {
            const Ptr<u32> object = word(game, self + slot * 8u + 4u + part * 4u);
            result = object;
            if (object != 0u) result = call_slot(game, object, 0x40u, {object}).v0;
        }
    }
    return result;
}

// Walks the global node list at 0x08D77184 and calls virtual slot 0x68 on each node's object at +4.
GT_FUNCTION(0x08ABB16Cu, func_08ABB16C, Word, (Game &game)) {
    return for_each_node(game, &g_nodes_list_head, 0x08D70000u, 0x68u);
}

// Walks the global node list at 0x08D77184 and calls virtual slot 0x64 on each node's object at +4.
GT_FUNCTION(0x08ABB1B8u, func_08ABB1B8, Word, (Game &game)) {
    return for_each_node(game, &g_nodes_list_head, 0x08D70000u, 0x64u);
}

// Walks the global node list at 0x08D7734C and calls virtual slot 0x8 on each node's object at +4.
GT_FUNCTION(0x08B0D178u, call_method_on_all_items, Word, (Game &game)) {
    return for_each_node(game, &g_item_list_head, 0x08D70000u, 0x8u);
}

// Walks the global node list at 0x08D7734C and calls virtual slot 0xC on each node's object at +4.
GT_FUNCTION(0x08B0D1C4u, end_all_items, Word, (Game &game)) {
    return for_each_node(game, &g_item_list_head, 0x08D70000u, 0xCu);
}

} // namespace gt::game
