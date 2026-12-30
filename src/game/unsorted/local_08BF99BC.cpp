// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Inserts a value into the tree keyed by the value at `value`, choosing an insertion point from `position`.
// `find` and `insert` are the tree's lookup and insertion functions; returns the resulting node.
inline u32 hint_insert(Game &game, u32 find, u32 insert, u32 self, u32 position, u32 value) {
    GT_FRAME(0x40u);
    const auto do_find = [&]() -> u32 {
        return call_address(game, find, {self, value}).v0;
    };
    const auto do_insert = [&](u32 hint, u32 parent) -> u32 {
        return call_address(game, insert, {self, hint, parent, value}).v0;
    };
    if (self + 4u == position) {
        if (word(game, self + 0x14u) != 0u) {
            const u32 last = word(game, self + 0x10u);
            const u32 key = word(game, value);
            if (word(game, last + 0x10u) < key) return do_insert(0u, last);
        }
        return do_find();
    }
    const u32 key = word(game, value);
    const u32 position_key = word(game, position + 0x10u);
    if (key < position_key) {
        if (position == word(game, self + 0xCu)) return do_insert(position, position);
        const u32 before = get_previous_tree_node(game, position);
        const u32 current_key = word(game, value);
        if (word(game, before + 0x10u) < current_key) {
            if (word(game, before + 0xCu) != 0u) return do_insert(position, position);
            return do_insert(0u, before);
        }
        return do_find();
    }
    if (position_key < key) {
        if (word(game, self + 0x10u) == position) return do_insert(0u, position);
        const u32 after = tree_increment(game, position);
        const u32 after_key = word(game, after + 0x10u);
        const u32 current_key = word(game, value);
        if (current_key < after_key) {
            if (word(game, position + 0xCu) != 0u) return do_insert(after, after);
            return do_insert(0u, position);
        }
        return do_find();
    }
    return position;
}

} // namespace

// Inserts a value into the first tree family; returns the resulting node (or position when keys are equal).
GT_FUNCTION(0x08BF99BCu, hint_insert_first_tree_family, Word, (Game &game, Ptr<Object_089BA6E8_2> self, Ptr<Object_08B5F174> position, u32 value)) {
    return hint_insert(game, 0x08BF98E4u, 0x08BF981Cu, self, position, value);
}

// Inserts a value into the second tree family; returns the resulting node (or position when keys are equal).
GT_FUNCTION(0x08C0154Cu, insert_string_map_entry, Word, (Game &game, Ptr<Object_089BA6E8_2> self, Ptr<Object_08B5F174> position, u32 value)) {
    return hint_insert(game, 0x08C01474u, 0x08C013ACu, self, position, value);
}

// Inserts a value into the third tree family; returns the resulting node (or position when keys are equal).
GT_FUNCTION(0x08C1D530u, insert_structure_member_with_hint, Word, (Game &game, Ptr<Object_089BA6E8_2> self, Ptr<Object_08B5F174> position, u32 value)) {
    return hint_insert(game, 0x08C1D458u, 0x08C1D2DCu, self, position, value);
}

// Inserts a value into the fourth tree family; returns the resulting node (or position when keys are equal).
GT_FUNCTION(0x08C25E64u, insert_hinted_tree_value, Word, (Game &game, Ptr<Object_089BA6E8_2> self, Ptr<Object_08B5F174> position, Ptr<u32> value)) {
    return hint_insert(game, 0x08C25D8Cu, 0x08C25B2Cu, self, position, value);
}

} // namespace gt::game
