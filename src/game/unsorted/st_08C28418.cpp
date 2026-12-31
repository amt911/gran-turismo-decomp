// Structured rewrites of functions from 08C28418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes the range that the two arguments select (its first and last node), counts its nodes, passes the range to
// 0x08C286C4 and returns the count.
GT_FUNCTION(0x08C2973Cu, erase_map_range_by_key, Void, (Game &game, Ptr<Object_08C28648> self, Ptr<Object_08C287AC_1> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B5F174> first = find_string_tree_lower_bound(game, self, key);
    const u32 last = find_lower_bound_by_method(game, self, key);
    u32 count = 0u;
    for (Ptr<Object_08B5F174> node = first; node != last; ++count) node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    local_0 = first;
    local_4 = last;
    erase_tree_range(game, self, first, last);
}

// Calls the getter held as a member pointer at +0x14/+0x18 of the first argument on the object `*second`, then calls the
// method at +0x24/+0x28 on what it returned, with a temporary holder built from the third argument.
GT_FUNCTION(0x08C29D7Cu, Class_08CD4228_set_value_via_member_chain, Word, (Game &game, Ptr<Object_08C29D7C> self, Ptr<Object_08C29D7C_1> object_slot, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 getter_flags = self->getter_flags;
    const u32 object = object_slot->f0;
    const u32 getter = self->getter;
    const Ptr<Object_08C29D7C_adjusted> adjusted = object + static_cast<u32>(signed_of(getter_flags) >> 1);
    u32 getter_target = getter;
    if ((getter_flags & 1u) != 0u) getter_target = word(game, adjusted->f0 + getter);
    const u32 result = call_pointer(game, getter_target, {adjusted, object, getter, getter_flags}).v0;

    const u32 method_flags = self->f28;
    const Ptr<Object_08C29D7C_base> base = result + static_cast<u32>(signed_of(method_flags) >> 1);
    u32 method;
    if ((method_flags & 1u) != 0u) {
        const u32 offset = self->offset;
        const Ptr<Object_08C29D7C_entry> entry = base->entry_base + offset;
        method = entry->method;
    } else {
        method = self->offset;
    }
    copy_holder_2(game, address_of(local_0), source);
    call_pointer(game, method, {base, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

// Frees a tree of 0x18-byte nodes from the second argument: the child at +0xC (recursively), the members at +0x14 and
// +0x10 and the node itself, then the next node at +8. The first argument is only passed down.
GT_FUNCTION(0x08C2AE10u, destroy_class_list_subtree, Void, (Game &game, Ptr<Object_08C2AE10> self, Ptr<Object_08C2AE10_1> node)) {
    GT_FRAME(0x20u);
    while (node != 0u) {
        destroy_class_list_subtree(game, self, node->child);
        const Ptr<Object_08C2AE10_1> next = node->next;
        gt_core_holder_destroy(game, node + 0x14u);
        Symbol_release(game, address_of(node->symbol));
        free_memory(game, node);
        node = next;
    }
}

// Frees every 0xC-byte node of the circular list whose sentinel is the argument: the holder at +8, then the node.
GT_FUNCTION(0x08C2AF5Cu, free_circular_holder_list, Void, (Game &game, Ptr<Object_08C2AF5C> sentinel)) {
    GT_FRAME(0x10u);
    Ptr<Object_08C2AF5C_next> node = sentinel->next;
    while (node != sentinel) {
        const Ptr<Object_08C2AF5C_next> next = node->f0;
        gt_core_holder_destroy(game, address_of(node->holder));
        free_memory(game, node);
        node = next;
    }
}

// Frees a tree of 0x24-byte nodes from the second argument: the child at +0xC (recursively), the string at +0x1C (unless
// it is the empty one), the member at +0x10 and the node itself, then the next node at +8.
GT_FUNCTION(0x08C2BA70u, destroy_string_symbol_subtree, Void, (Game &game, u32 self, Ptr<Object_08B5F174> node)) {
    GT_FRAME(0x30u);
    while (node != 0u) {
        destroy_string_symbol_subtree(game, self, node->rightmost.f0);
        const Ptr<Object_08C4F1B4> characters = node->entry.fC;
        const Ptr<Object_08B5F174> next = node->leftmost.leftmost;
        const u32 representation = characters - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 uses_before = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (uses_before <= 0) String_free_block(game, representation);
        }
        Symbol_release(game, node + 0x10u);
        free_memory(game, node);
        node = next;
    }
}

// Takes the range that the two arguments select (its first and last node), counts its nodes, passes the range to
// 0x08C2BD64 and returns the count.
GT_FUNCTION(0x08C2BE98u, erase_change_record_range_by_key, Void, (Game &game, Ptr<Object_08C2B064> self, Ptr<u32> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B5F174> first = find_lower_bound_for_range_count(game, self, key);
    const Ptr<Object_08B5F174> last = find_upper_bound_3(game, self, key);
    u32 count = 0u;
    for (Ptr<Object_08B5F174> node = first; node != last; ++count) node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    local_0 = first;
    local_4 = last;
    erase_tree_range_2(game, self, first, last);
}

// Constructs `count` (second argument) 12-byte records from the first argument on, each a copy of the one record at the
// third argument.
GT_FUNCTION(0x08C2C2F0u, fill_construct_records, Void, (Game &game, u32 record, u32 count, Ptr<Object_08C2C2F0_2> source)) {
    GT_FRAME(0x20u);
    for (u32 index = 0u; index != count; ++index, record += 0xCu) {
        if (record == 0u) continue;
        Symbol_copy(game, record, address_of(source->symbol));
        const u32 value = source->f4;
        put(game, record + 4u, value);
        Holder_copy_3(game, record + 8u, source + 8u);
    }
}

// Constructs `count` (second argument) 12-byte records from the first argument on, each a copy of the one record at the
// third argument.
GT_FUNCTION(0x08C2C3F0u, fill_construct_records_2, Void, (Game &game, u32 record, u32 count, Ptr<Object_08C2C3F0_2> source)) {
    GT_FRAME(0x20u);
    for (u32 index = 0u; index != count; ++index, record += 0xCu) {
        if (record == 0u) continue;
        Symbol_copy(game, record, address_of(source->symbol));
        const u32 value = source->f4;
        put(game, record + 4u, value);
        Holder_copy_3(game, record + 8u, source + 8u);
    }
}

// Erases the holder at `position` (second argument) from the vector whose end pointer is at +4 of the first argument:
// the later holders move down one place and the last is destroyed. Returns `position`.
GT_FUNCTION(0x08C2E0ACu, erase_holder_at, Void, (Game &game, Ptr<Object_08C2E0AC> vector, Ptr<Object_08C2E0AC_1> position)) {
    GT_FRAME(0x20u);
    Ptr<u32> source = address_of(position->f4);
    u32 end = vector->f4;
    if (source != end) {
        const s32 count = signed_of(end - source) >> 2;
        if (count > 0) {
            u32 target = position;
            for (s32 index = 0; index != count; ++index, ++source, target += 4u) {
                if (source != target) gt_core_holder_reset(game, target, *source);
            }
            end = vector->f4;
        }
    }
    end -= 4u;
    vector->f4 = end;
    gt_core_holder_destroy(game, end);
}

} // namespace gt::game
