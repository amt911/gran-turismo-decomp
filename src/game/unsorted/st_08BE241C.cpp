// Structured rewrites of functions from 08BE241C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE241C {

using namespace gt::game::structured;

namespace {

// Words +4 to +0x1C of a record: all are read before any is written. Returns the word read at +4.
static u32 copy_record_head_661(Game &game, u32 destination, u32 source) {
    u32 fields[7];
    for (u32 i = 0u; i < 7u; ++i) fields[i] = word(game, source + 4u + i * 4u);
    for (u32 i = 0u; i < 7u; ++i) put(game, destination + 4u + i * 4u, fields[i]);
    return fields[0];
}

} // namespace

} // namespace st_08BE241C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE241C;

// Deleting destructor of the object: releases its shared blocks and its string, moving the vtable down the class chain,
// drops one weak use of the block at +0x24 and frees the object with 0x08B64654.
GT_FUNCTION(0x08BE241Cu, Class_08CC6868_destroy_and_free, Void, (Game &game, Ptr<Object_08BE079C_2> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_08BE068C_table>(methods_08CC6868);
    release_block(game, object->f84);
    release_block(game, object->f7C);
    release_block(game, object->f74);
    const u32 text = object->text.string_data;
    const u32 header = text - 0xCu;
      // the header of the shared empty string, which is never released
    if (header != data_shared_empty_cell && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        free_memory_3(game, header);
    }
    release_block(game, object->f4C);
    release_block(game, object->f44);
    release_block(game, object->f3C);
    object->method_table = pointer_cast<Object_08BE068C_table>(methods_08CC6888);
    release_block(game, object->f2C);
    const u32 weak_block = object->weak_block;
    if (weak_block != 0u && count_down(game, weak_block + 8u)) call_virtual(game, weak_block, 0xCu, {weak_block});
    object->method_table = pointer_cast<Object_08BE068C_table>(methods_08CC3000);
    operator_delete(game, object);
}

// Takes a node of at least `size` bytes (rounded up to `alignment`) with an aligned start from the list at list+4,
// splitting it with 0x08BE3BD0 as needed, and moves it to the list at list+8. Returns the node, or 0.
GT_FUNCTION(0x08BE3C80u, allocate_aligned_block, Word, (Game &game, Ptr<Object_08BE3BD0> list, u32 requested_size, u32 mode)) {
    const u32 alignment_mask = mode - 1u;
    const u32 size = (alignment_mask + requested_size) & ~alignment_mask;
    GT_FRAME(0x20u);
    for (Ptr<Object_08BE3BD0_1> node = list->free_head.next; node != 0u; node = node->next) {
        u32 capacity = node->capacity;
        if (capacity < size) continue;
        const u32 start = node->start;
        const u32 padding = ((alignment_mask + start) & ~alignment_mask) - start;
        if (capacity < size + padding) continue;
        if (padding != 0u) {
            if (split_off_block(game, list, node, padding) == 0u) break;
            capacity = node->capacity;
        }
        if (size != capacity) {
            node = split_off_block(game, list, node, size);
            if (node == 0u) break;
        }
        const Ptr<Object_08BE3BD0_1> previous = node->previous;
        if (previous != 0u) {
            previous->next = node->next;
        } else {
            const Ptr<Object_08BE3BD0_head> head_slot = node->head;
            head_slot->next = node->next;
        }
        const Ptr<Object_08BE3BD0_1> next = node->next;
        if (next != 0u) next->previous = node->previous;
        node->head = address_of(list->allocated_head);
        node->previous = 0u;
        node->next = list->allocated_head.next;
        const Ptr<Object_08BE3BD0_1> used_head = list->allocated_head.next;
        if (used_head != 0u) used_head->previous = node;
        list->allocated_head.next = node;
        return node;
    }
    return 0u;
}

// Destroys and frees the record at object+0xC, if any: its three members, then the shared block at record+4.
GT_FUNCTION(0x08BE46A8u, Class_08CC6928_destroy_owned_record, Void, (Game &game, Ptr<Object_08BE41B0> object)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = object->owned_record;
        if (record == 0u) return;
        clear_node_list(game, record + 0x98u);
        func_08B28BE0(game);
        Class_08CDA710_destroy(game, address_of(Ptr<Object_08BE45C4>(record)->member));
        release_block(game, Ptr<Object_08BE45C4>(record)->counted);
    }
    operator_delete(game, record);
}

// Fills `count` 0x30-byte records at `destination` with copies of the one record at `source`, with vtable 0x08CCDE00.
GT_FUNCTION(0x08BE6674u, construct_copies_n_2, Void, (Game &game, u32 destination, u32 count, u32 source)) {
      // the high half of the vtable address
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (destination != 0u) {
            copy_record_head_661(game, destination, source);
            put(game, destination, methods_08CCDE00);
            for (u32 offset = 0x20u; offset < 0x30u; offset += 4u) put(game, destination + offset, word(game, source + offset));
        }
        destination += 0x30u;
    } while (count != done);
}

// Copy-constructs the 0x28-byte records of [first, end) into `destination`, with vtable 0x08CCE6E0. Returns the end of
// the destination.
GT_FUNCTION(0x08BE6BD4u, copy_40_byte_range_returning_end, Word, (Game &game, Ptr<Object_08BE5DC0_2> source, u32 end, Ptr<Object_08BE6BD4_2> destination)) {
    if (source != end) {
        do {
            if (destination != 0u) {
                copy_record_head_661(game, destination, source);
                const u32 field_20 = bits(source->f20);
                const u32 field_24 = bits(source->f24);
                destination->method_table = methods_08CCE6E0;
                bits(destination->f20) = field_20;
                bits(destination->f24) = field_24;
            }
            ++source;
            ++destination;
        } while (source != end);
    }
    return destination;
}

// Fills `count` 0x28-byte records at `destination` with copies of the one record at `source`, with vtable 0x08CCE6E0.
GT_FUNCTION(0x08BE6D44u, construct_40byte_record_copies, Void, (Game &game, Ptr<Object_08BE6D44> destination, u32 count, Ptr<Object_08BE6D44_2> source)) {
      // the high half of the vtable address
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (destination != 0u) {
            copy_record_head_661(game, destination, source);
            const u32 field_20 = source->f20;
            const u32 field_24 = source->f24;
            destination->f0 = methods_08CCE6E0;
            destination->f20 = field_20;
            destination->f24 = field_24;
        }
        ++destination;
    } while (count != done);
}

// Sets the object's vtable, calls 0x08965A3C on it, then passes it to 0x08A5BC54 with 0x34 and 4.
GT_FUNCTION(0x08BE72E0u, mButtonReleaseEvent_destroy_and_free, Void, (Game &game, Ptr<mButtonReleaseEvent> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_mButtonEvent;
        mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(object));
    }
    free_memory(game, object);
}

// Forwards to virtual slot 0x38 of the object as (object, a1, data, count - 1, data + 4), from a2 = count, a3 = data.
GT_FUNCTION(0x08BE8C18u, forward_split_arguments, Word, (Game &game, Ptr<Object_08BE8C18> object, u32 a1, u32 count, u32 data)) {
    const Ptr<Object_08BE8C18_table> table = object->table;
    const u32 target = table->f38;
    low_word_before(game, table);
    return call_address(game, target, {object, a1, data, count - 1u, data + 4u}).v0;
}

// Passes a stack copy of the two floats at `source` to 0x089762F4 for the object. Returns the object.
GT_FUNCTION(0x08BE90D8u, make_float_pair_object, Void, (Game &game, u32 object, Ptr<Object_08BE90D8_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089762F4_1, local_0, 0u);
    const u32 x = source->x;
    const u32 y = source->y;
    bits(local_0.y) = y;
    bits(local_0.x) = x;
    make_float_pair_array(game, object, &local_0);
}

// Calls 0x08969D2C with pointers to stack copies of the two floats at a1 (first, then second).
GT_FUNCTION(0x08BE9188u, mWidget_set_screen_position, Void, (Game &game, Ptr<Object_08808D54> object, Ptr<Object_08BE9188_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 x = source->x;
    const u32 y = source->y;
    bits(local_4) = x;
    bits(local_0) = y;
    set_rectangle_from_screen_coords(game, object, &local_4, &local_0, 0u, 0u);
}

// Calls 0x08969D2C with only its second pointer set, to a stack copy of the float argument.
GT_FUNCTION(0x08BE91C0u, mWidget_set_sy, Void, (Game &game, Ptr<Object_08808D54> object, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    bits(local_0) = bits_of(value);
    set_rectangle_from_screen_coords(game, object, 0u, &local_0, 0u, 0u);
}

// Calls 0x08969D2C with only its first pointer set, to a stack copy of the float argument.
GT_FUNCTION(0x08BE91ECu, mWidget_set_sx, Void, (Game &game, Ptr<Object_08808D54> object, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    bits(local_0) = bits_of(value);
    set_rectangle_from_screen_coords(game, object, &local_0, 0u, 0u, 0u);
}

} // namespace gt::game
