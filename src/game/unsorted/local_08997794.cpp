// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Walks the list given by push_registered_name_node(0) (next node at +0xC): converts each node's name into two temporary strings on the
// frame, looks the name up in the tree at `self`, then releases both strings.
GT_FUNCTION(0x08997794u, register_listed_names, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    constexpr u32 empty_string = &g_empty_string_sentinel;
    GT_FRAME(0x50u);
    // Drops one reference of a string's cell (12 bytes before its text) and frees it at the last one.
    const auto release = [&](u32 text) {
        const u32 cell = text - 0xCu;
        if (cell == empty_string) return;
        const u32 references = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, cell);
    };
    func_08A02C2C(game, self);
    Ptr<Object_08997794_node> node = push_registered_name_node(game, 0u);
    while (node != 0u) {
        String_from_text(game, frame.at(4u), node->text_id, frame.at(2u));
        String_copy(game, frame.at(0x10u), frame.at(4u));
        put(game, frame.at(0x14u), node);
        const u64 found = find_or_insert_string_key_3(game, self, frame.at(0x10u));
        const u32 low = static_cast<u32>(found);
        const u32 high = static_cast<u32>(found >> 32);
        put(game, frame.at(0x24u), high);
        put(game, frame.at(0x8u), low);
        put8(game, frame.at(0xCu), high);
        put(game, frame.at(0x20u), low);
        release(word(game, frame.at(0x10u)));
        release(word(game, frame.at(4u)));
        node = node->next;
    }
}

// Equality of two objects of one class (1 equal, 0 at the first difference): slot 0x24 answers, words +0x18 and +0x1C, slot 0x114
// answers, the pointers at +0x24 (null when the word at pointer + 4 is zero), then words +0x28, +0x2C and +0x30.
GT_FUNCTION(0x089D5690u, mKeyPressEvent_is_equal, Word, (Game &game, Ptr<mKeyPressEvent> first, Ptr<Object_089D5690_1> second)) {
    GT_FRAME(0x10u);
    const u32 first_kind = call_virtual(game, first, 0x24u, {first}).v0;
    const u32 second_kind = call_virtual(game, second, 0x24u, {second}).v0;
    if (first_kind != second_kind) return 0u;
    if (first->f18 != second->f18) return 0u;
    if (first->f1C != second->f1C) return 0u;
    const u32 first_answer = call_virtual(game, first, 0x114u, {first}).v0;
    const u32 second_answer = call_virtual(game, second, 0x114u, {second}).v0;
    if (first_answer != second_answer) return 0u;
    const auto counted = [&](Ptr<Object_089D5690_pointer_counted> pointer) { return pointer != 0u && pointer->f4 != 0u ? pointer.address : 0u; };
    const u32 first_pointer = counted(first->f24);
    const u32 second_pointer = counted(second->counted_pointer);
    if (first_pointer != second_pointer) return 0u;
    if (first->f28 != second->f28) return 0u;
    if (first->f2C != second->f2C) return 0u;
    return first->f30 == second->f30 ? 1u : 0u;
}

} // namespace gt::game
