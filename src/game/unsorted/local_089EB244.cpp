// Functions that share the helpers of this file.
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Under the global lock, takes over the pending index of `self` (+0x19C into +0x1A0), then, for a non-negative index, updates its entry
// and notifies the listeners at +0x188 (code 2) and, if the index changed, +0x18C (code 3). `value` is the word handed to them.
GT_FUNCTION(0x089EB244u, commit_selection_and_notify, Void, (Game &game, Ptr<mIconBox> self, u32 value)) {
    constexpr u32 kLock = &g_m_icon_box_items_mutex;
    GT_FRAME(0x70u);
    const u32 base = frame.at(0u);
    const Ptr<u32> key = base + 0x20u;
    gt_libc_page_heap_heap_lock(game, kLock);
    const u32 index = word(game, self + 0x19Cu);
    u32 previous = word(game, self + 0x1A0u);
    if (index != previous) {
        put(game, self + 0x1A0u, index);
    } else {
        previous = 0xFFFFFFFFu;
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
    if (static_cast<s32>(index) < 0) return;
    func_08A983D8(game, key, &g_empty_holder);
    if (is_item_visible(game, pointer_cast<Object_089699D8>(self), index) == 0u) {
        set_item_visible(game, pointer_cast<Object_089699D8>(self), index, 1u);
        set_item_short_value(game, pointer_cast<Object_089699D8>(self), index, 0u);
        if (has_item_flag_bit17(game, pointer_cast<Object_089699D8>(self), index) != 0u && has_item_flag_bit18(game, pointer_cast<Object_089699D8>(self), index) != 0u) {
            ArrayObject_make(game, base + 0x1Cu, 1u);
            gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(key), word(game, base + 0x1Cu));
            gt_core_holder_destroy(game, base + 0x1Cu);
            const Ptr<Object_0881AFA0_1> member = word(game, *key + 0x14u);
            adhoc_new_integer_object(game, base + 0x18u, index);
            if (member != base + 0x18u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), word(game, base + 0x18u));
            gt_core_holder_destroy(game, base + 0x18u);
        }
    }
    if (word(game, self + 0x188u) != 0u && *key != 0u) {
        for (u32 slot = base + 0x28u; slot < base + 0x30u; slot += 4u) Holder_make_empty(game, slot);
        put(game, base + 0x10u, value);
        Holder_copy_2(game, base + 0x14u, base + 0x10u);
        gt_core_holder_reset(game, base + 0x28u, word(game, base + 0x14u));
        gt_core_holder_destroy(game, base + 0x14u);
        gt_core_holder_reset(game, base + 0x2Cu, *key);
        Holder_make_empty(game, base + 0x24u);
        const u32 listener = word(game, self + 0x188u);
        if (listener == 0u) gt_core_null_object_check(game);
        call_virtual(game, listener, 0xCCu, {listener, base + 0x24u, 2u, base + 0x28u});
        gt_core_holder_destroy(game, base + 0x24u);
        for (u32 slot = base + 0x2Cu; slot >= base + 0x28u; slot -= 4u) gt_core_holder_destroy(game, slot);
    }
    if (self->f18C != 0u && previous != index) {
        for (u32 slot = base + 0x28u; slot < base + 0x34u; slot += 4u) Holder_make_empty(game, slot);
        put(game, base + 8u, value);
        Holder_copy_2(game, base + 0xCu, base + 8u);
        gt_core_holder_reset(game, base + 0x28u, word(game, base + 0xCu));
        gt_core_holder_destroy(game, base + 0xCu);
        adhoc_new_integer_object(game, base + 4u, index);
        gt_core_holder_reset(game, base + 0x2Cu, word(game, base + 4u));
        gt_core_holder_destroy(game, base + 4u);
        adhoc_new_integer_object(game, base, previous);
        gt_core_holder_reset(game, base + 0x30u, word(game, base));
        gt_core_holder_destroy(game, base);
        Holder_make_empty(game, base + 0x24u);
        const u32 listener = self->f18C;
        if (listener == 0u) gt_core_null_object_check(game);
        call_virtual(game, listener, 0xCCu, {listener, base + 0x24u, 3u, base + 0x28u});
        gt_core_holder_destroy(game, base + 0x24u);
        for (u32 slot = base + 0x30u; slot >= base + 0x28u; slot -= 4u) gt_core_holder_destroy(game, slot);
    }
    gt_core_holder_destroy(game, key);
}

// Vector insert of one 0x28-byte element: `container` holds begin, end and capacity end; the element at `source` goes in at `position`.
// With room the later elements slide up one place; without it the elements move to a larger buffer.
GT_FUNCTION(0x08BF5120u, insert_vector_element_with_reallocation, Void, (Game &game, Ptr<Object_08BE5A78> container, Ptr<Object_089A0774> position, Ptr<Object_089A0774> source)) {
    constexpr u32 kElement = 0x28u;
    constexpr u32 kVtable = methods_08CCE6E0;
    GT_FRAME(0x50u);
    const u32 base = frame.at(0u);
    // The words at +4 to +0x1C of an element, all read before the first is written.
    const auto copy_head = [&game](Ptr<Object_08BF5120_to_copy_head> to, Ptr<Object_08BF5120_from_copy_head> from) {
        u32 fields[7];
        for (u32 field = 0u; field < 7u; ++field) fields[field] = from->f4[field];
        for (u32 field = 0u; field < 7u; ++field) to->f4[field] = fields[field];
    };
    Ptr<Object_089A0774> end = pointer_cast<Object_089A0774>(container->end);
    if (end == container->capacity) {
        u32 count = static_cast<u32>(static_cast<s32>(end - container->begin) >> 3) * 0xCCCCCCCDu;
        // The test below reads what the length error leaves, should it return.
        if (count == 0x06666666u) count = static_cast<u32>(throw_length_error(game, text_08CA4B44));
        u32 capacity = 0xFFFFFFF0u;
        if (count == 0u) {
            capacity = kElement;
        } else {
            const u32 doubled = count << 1;
            if (doubled >= count) capacity = (doubled << 3) + (doubled << 5);
        }
        const Ptr<Object_089A0774> buffer = allocate_memory(game, capacity, 4u);
        const Ptr<Object_08BF5120_created> created = copy_40_byte_range_returning_end(game, pointer_cast<Object_08BE5DC0_2>(container->begin), position, pointer_cast<Object_08BE6BD4_2>(buffer));
        if (created != 0u) {
            copy_head(pointer_cast<Object_08BF5120_to_copy_head>(created), pointer_cast<Object_08BF5120_from_copy_head>(source));
            const u32 last_field = bits(source->f24);
            const u32 other_field = bits(source->f20);
            created->method_table = kVtable;
            created->f20 = other_field;
            created->f24 = last_field;
        }
        const Ptr<Object_089A0774> tail = copy_40_byte_range_returning_end(game, pointer_cast<Object_08BE5DC0_2>(position), container->end, address_of(created->tail_record));
        destroy_40_byte_elements(game, container->begin, container->end, base);
        const Ptr<Object_089A0774> old_begin = container->begin;
        if (old_begin != 0u) free_memory(game, old_begin);
        container->capacity = buffer + capacity;
        container->end = pointer_cast<Object_08BECEAC_2>(tail);
        container->begin = buffer;
        return;
    }
    Ptr<Object_08BF5120_last> last = end - kElement;
    if (end != 0u) {
        copy_head(pointer_cast<Object_08BF5120_to_copy_head>(end), pointer_cast<Object_08BF5120_from_copy_head>(last));
        const u32 last_field = last->last_field;
        const u32 other_field = last->f20;
        end->method_table = kVtable;
        bits(end->f24) = last_field;
        bits(end->f20) = other_field;
        end = pointer_cast<Object_089A0774>(container->end);
        last = end - kElement;
    }
    const u32 count = static_cast<u32>(static_cast<s32>(last - position) >> 3) * 0xCCCCCCCDu;
    container->end = end + kElement;
    // A copy of the source element on the frame, from +4 on.
    u32 fields[9];
    for (u32 field = 0u; field < 9u; ++field) fields[field] = source->f4[field];
    for (u32 field = 0u; field < 7u; ++field) put(game, base + 8u + 4u * field, fields[field]);
    put(game, base + 4u, kVtable);
    put(game, base + 0x24u, fields[7]);
    put(game, base + 0x28u, fields[8]);
    if (static_cast<s32>(count) > 0) {
        u32 destination = end;
        u32 shifting = last;
        u32 carried = end - 0x30u;
        u32 trailing = end - 8u;
        u32 index = 0u;
        do {
            shifting -= kElement;
            destination -= kElement;
            copy_head(destination, shifting);
            ++index;
            const u32 first_word = word(game, carried);
            const u32 second_word = word(game, carried + 4u);
            carried -= kElement;
            put(game, trailing, first_word);
            put(game, trailing + 4u, second_word);
            trailing -= kElement;
        } while (index != count);
    }
    // The copy written at the position, whose own vtable stays.
    const u32 at_10 = word(game, base + 0x10u);
    const u32 at_8 = word(game, base + 8u);
    const u32 at_14 = word(game, base + 0x14u);
    bits(position->fC) = at_10;
    const u32 at_18 = word(game, base + 0x18u);
    position->f4[0u] = at_8;
    bits(position->f10) = at_14;
    bits(position->f14) = at_18;
    const u32 at_1c = word(game, base + 0x1Cu);
    const u32 at_20 = word(game, base + 0x20u);
    const u32 at_c = word(game, base + 0xCu);
    bits(position->f18) = at_1c;
    position->f4[1u] = at_c;
    bits(position->f1C) = at_20;
    const u32 at_28 = word(game, base + 0x28u);
    const u32 at_24 = word(game, base + 0x24u);
    put(game, base + 4u, kVtable);
    bits(position->f24) = at_28;
    bits(position->f20) = at_24;
    func_089D6684(game, base + 4u);
}

} // namespace gt::game
