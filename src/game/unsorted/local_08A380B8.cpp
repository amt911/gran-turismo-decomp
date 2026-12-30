// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// lower_bound(*key) in a tree (header at +4, root at +8, node keys unsigned at +16). An empty tree gives end() without reading the key.
u32 tree_lower_bound(Game &game, u32 tree, u32 key_pointer) {
    u32 result = tree + 4u;
    u32 node = word(game, tree + 8u);
    if (node == 0u) return result;
    const u32 key = word(game, key_pointer);
    while (node != 0u) {
        if (word(game, node + 16u) < key) {
            node = word(game, node + 12u);
        } else {
            result = node;
            node = word(game, node + 8u);
        }
    }
    return result;
}

} // namespace

// Puts the vtable in the object, calls get_or_reset_shared_instance(1) and ends in SlotObject_destroy(object).
GT_FUNCTION(0x08A380B8u, mRandom_destroy_2, Word, (Game &game, Ptr<mRandom> object)) {
    GT_FRAME(0x10u);
    object->method_table = methods_of_mRandom;
    get_or_reset_shared_instance(game, 1u);
    frame.close();
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Looks up entry `index`; when found, clamps the level by the floats at 0x08CB60B8 / BC, scales it by the one at 0x08CB60C0,
// truncates it and calls set_level_over_time with the given duration.
GT_FUNCTION(0x08AE1044u, set_float_level_over_time, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32, float level, float duration)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, static_cast<s32>(index), text_08C912F0);
    if (found == 0u) return 0u;
    const float low = g_level_over_time_low;
    float clamped = low;
    if (level < low) {
        const float high = g_level_over_time_high;
        if (level < high) clamped = high;
        else if (level < low) clamped = level;
    }
    const float scaled = psp_mul(clamped, g_level_over_time_scale);
    return set_level_over_time(game, found, static_cast<s32>(truncated_word(scaled)), 0u, duration);
}

// The first node of the tree whose key is not below *key_pointer, or end().
GT_FUNCTION(0x08BF9104u, find_event_tree_lower_bound, Word, (Game &game, u32 tree, u32 key_pointer)) {
    return tree_lower_bound(game, tree, key_pointer);
}

// The first node of the tree whose key is not below *key_pointer, or end().
GT_FUNCTION(0x08BFE7D0u, find_symbol_table_lower_bound, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<u32> key_pointer)) {
    return tree_lower_bound(game, tree, key_pointer);
}

// The first node of the tree whose key is not below *key_pointer, or end().
GT_FUNCTION(0x08C009CCu, find_string_map_lower_bound, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, u32 key_pointer)) {
    return tree_lower_bound(game, tree, key_pointer);
}

// The first node of the tree whose key is not below *key_pointer, or end().
GT_FUNCTION(0x08C1D250u, lower_bound_structure_member, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<u32> key_pointer)) {
    return tree_lower_bound(game, tree, key_pointer);
}

// The first node of the tree whose key is not below *key_pointer, or end().
GT_FUNCTION(0x08C25AF4u, find_tree_lower_bound, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, u32 key_pointer)) {
    return tree_lower_bound(game, tree, key_pointer);
}

} // namespace gt::game
