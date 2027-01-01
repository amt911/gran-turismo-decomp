// Structured rewrites of functions from 08C1B4D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destroys a subtree of the tree `tree`: recurses into each node's +0xC child, frees the node (0x18 bytes) and goes on along +8.
GT_FUNCTION(0x08C1EC60u, destroy_global_symbol_tree, Void, (Game &game, u32 tree, Ptr<Object_08C1EC60_1> node)) {
    GT_FRAME(0x10u);
    while (node != 0u) {
        destroy_global_symbol_tree(game, tree, node->fC);
        const Ptr<Object_08C1EC60_1> next = node->next;
        free_memory(game, node);
        node = next;
    }
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Tears down an object: calls 0x08C1B474 on it, installs the table 0x08CD1E60 and continues with 0x08B28DCC on its member at +0x110.
GT_FUNCTION(0x08C1B4D8u, Class_08CD1E60_construct, Word, (Game &game, Ptr<Object_08C1B4A0> object)) {
    {
        GT_FRAME(0x10u);
        Class_08CD1E70_construct(game, address_of(object->method_table));
        object->method_table = methods_08CD1E60;
    }
    return LightMutex_create(game, address_of(object->light_mutex));
}

// Takes the bounds of a range from 0x08C1B7AC and 0x08C1BC9C (object, key), counts the steps between them and passes the range to
// 0x08C1C304. Returns the count.
GT_FUNCTION(0x08C1C42Cu, erase_dom_node_key_entries, Void, (Game &game, Ptr<Object_0896BF44> object, Ptr<u32> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B5F174> first = func_08C1B7AC(game, object, key);
    const Ptr<Object_08B5F174> last = find_upper_bound_by_string_2(game, object, key);
    u32 count = 0u;
    if (first != last) {
        Ptr<Object_08B5F174> cursor = first;
        do {
            cursor = tree_increment(game, pointer_cast<Object_08B5F100>(cursor));
            ++count;
        } while (cursor != last);
    }
    local_0 = first;
    local_4 = last;
    erase_node_range(game, object, first, last);
}

// Takes the bounds of a range from 0x08C1BAF8 and 0x08C1BA58 (object, key), counts the steps between them and passes the range to
// 0x08C1C4B8. Returns the count.
GT_FUNCTION(0x08C1C5E0u, erase_attribute_key_entries, Void, (Game &game, Ptr<Object_0896BF44> object, Ptr<u32> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B5F174> first = lower_bound_string_for_erase_range_2(game, object, key);
    const Ptr<Object_08B5F174> last = find_upper_bound_by_string(game, object, key);
    u32 count = 0u;
    if (first != last) {
        Ptr<Object_08B5F174> cursor = first;
        do {
            cursor = tree_increment(game, pointer_cast<Object_08B5F100>(cursor));
            ++count;
        } while (cursor != last);
    }
    local_0 = first;
    local_4 = last;
    erase_node_range_2(game, object, first, last);
}

// std::string::find(character, position): the offset of the character (searched by 0x08B79998) from the start of the string, or -1.
// The string's length is the word 0xC bytes before its characters.
GT_FUNCTION(0x08C1C89Cu, find_character, Word, (Game &game, Ptr<Object_08C1C89C> string, u32 character, Ptr<u8> position)) {
    GT_FRAME(0x10u);
    const u32 text = string->text;
    const u32 length = word(game, text - 0xCu);
    if (position < length) {
        const u32 extended = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
        const u32 found = find_byte_in_memory(game, address_of(position[text]), extended, length - position);
        if (found != 0u) {
            return found - text;
        }
    }
    return 0xFFFFFFFFu;
}

// Inserts a new 0x14-byte node holding *value_slot into the tree of `tree` next to `parent`; it goes left when forced, at the
// header, or when its string compares lower. Returns the node (and the new size in v1).
GT_FUNCTION(0x08C1CF0Cu, insert_string_pointer_node, Word, (Game &game, Ptr<Object_08C1CF0C> tree, u32 force_left, Ptr<Object_08B5F174> parent, Ptr<Object_08C1CF0C_3> value_slot)) {
    const Ptr<Object_08B5F174> header = address_of(tree->tree_header);
    GT_FRAME(0x20u);
    bool left = true;
    if (force_left == 0u && parent != header) {
        const Ptr<Object_08A4FC60> value = value_slot->f0;
        const Ptr<Object_08A4FC60> parent_value = parent->entry.f0;
        const Ptr<u8> text = value->name;
        const Ptr<u8> parent_text = parent_value->name;
        left = signed_of(gt_libc_strcmp(game, text, parent_text)) < 0;
    }
    const Ptr<Object_08B5F174> node = static_cast<u32>(gt_libc_malloc(game, 0x14u));
    if (node + 0x10u != 0u) node->entry.f0 = value_slot->f0;
    tree_insert_and_rebalance(game, left ? 1u : 0u, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(parent), header);
    const u32 size = tree->tree_header.entry.f0 + 1u;
    tree->tree_header.entry.f0 = size;
    return node;
}

// Inserts a new 0x18-byte node holding the two words at `source` into the tree of `tree` next to `parent`; it goes left when
// forced, at the header, or when its signed key is lower. Returns the node (and the new size in v1).
GT_FUNCTION(0x08C1ED4Cu, insert_int_keyed_node, Word, (Game &game, Ptr<Object_08C1ED4C> tree, u32 force_left, Ptr<Object_08C1ED4C_2> parent, Ptr<Object_08C1ED4C_3> source)) {
    const u32 header = tree + 4u;
    GT_FRAME(0x20u);
    bool left = true;
    if (force_left == 0u && parent != header) left = signed_of(source->low) < parent->key;
    const Ptr<Object_08C1ED4C_result> node = allocate_memory(game, 0x18u, 4u);
    if (node + 0x10u != 0u) {
        const u32 high = source->high;
        const u32 low = source->low;
        node->low = low;
        node->f14 = high;
    }
    tree_insert_and_rebalance(game, left ? 1u : 0u, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(parent), header);
    const u32 size = tree->size + 1u;
    tree->size = size;
    return node;
}

// Empties the list with sentinel `list`: destroys the holder at +8 of each node and frees the node (0xC bytes).
GT_FUNCTION(0x08C1F510u, clear_thread_group_holder_list, Void, (Game &game, Ptr<Object_08C1F510> list)) {
    GT_FRAME(0x10u);
    Ptr<Object_08C1F510_next> node = list->f0;
    if (node == list) return;
    Ptr<Object_08C1F510_next> next = node->next;
    for (;;) {
        gt_core_holder_destroy(game, address_of(node->holder));
        free_memory(game, node);
        node = next;
        if (node == list) break;
        next = node->next;
    }
}

// Converts `source` with 0x08A61624 and hands the result, with the object's member at +8, to 0x08A7DF34.
GT_FUNCTION(0x08C1F830u, Class_08CD2E08_remove_entry_by_member_path, Void, (Game &game, Ptr<Object_08A61778> object, Ptr<Object_08A61584> source)) {
    u32 converted;
    {
        GT_FRAME(0x10u);
        converted = func_08A61624(game, source);
    }
    remove_entry_by_path_2(game, converted, address_of(object->symbol_vector));
}

// Builds three temporary holders from `source` and `context`, gives the last one to the object (0x08A7C5C8) and destroys them.
GT_FUNCTION(0x08C203C8u, create_and_add_from_source, Void, (Game &game, Ptr<Object_08808D54> object, u32 context, Ptr<u32> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 0u);
    GT_LOCAL(u32, second, 4u);
    GT_LOCAL(Object_08A7C5C8_1, third, 8u);
    Holder_copy_3(game, address_of(first), source);
    copy_holder_via_temporary(game, address_of(second), &first);
    create_and_add_object(game, address_of(third), context, object, address_of(second));
    call_method_with_resolved_value(game, object, &third);
    gt_core_holder_destroy(game, &third.value_holder);
    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
}

// Makes a temporary holder from the object's word at +8 (0x08A5FA8C), passes it to 0x08A61584 on `target` and destroys it.
GT_FUNCTION(0x08C211D0u, Class_08CD32B0_push_unsigned_value, Word, (Game &game, Ptr<Object_08A61958> object, Ptr<Object_08A61584> target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, holder, 0u);
    hUInt_new_object_for_2(game, &holder.holder, object->unsigned_value.f0);
    func_08A61584(game, target, &holder);
    return gt_core_holder_destroy(game, &holder.holder);
}

// Describes `object` into the three words at `out` (its +8 pointer, an index from 0x08A905B4, its +0x10 word) and returns 1;
// returns 0 when the +8 pointer is null.
GT_FUNCTION(0x08C213F0u, Class_08CD36C0_get_current_location, Word, (Game &game, Ptr<Object_08C1F654> object, Ptr<Object_08C213F0_1> out)) {
    GT_FRAME(0x20u);
    Ptr<Object_08A905B4> owner = object->owner;
    if (owner == 0u) {
        return 0u;
    }
    const Ptr<Object_08A61DD4_object> record = owner->code_object;
    const Ptr<Object_08A61DD4_result> end = object->fC;
    if (record == 0u) {
        gt_core_null_object_check(game);
        owner = object->owner;
    }
    const s32 index = (signed_of(end - record->slots) >> 2) - 1;
    out->f0 = find_nonzero_key_backward(game, owner, static_cast<u32>(index));
    out->owner = object->owner;
    out->output = object->output;
    return 1u;
}

} // namespace gt::game
