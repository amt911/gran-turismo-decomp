// Structured rewrites of functions from 08B012D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B012D8 {

using namespace gt::game::structured;

namespace {

// (record index of an address) The original divides an offset by 240 as an exact division: >> 4, then times the inverse of 15.
static u32 record_index_r11(u32 offset) {
    return static_cast<u32>(signed_of(offset) >> 4) * 0xEEEEEEEFu;
}

} // namespace

} // namespace st_08B012D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B012D8;

// Walks the chain of 84-byte nodes that starts at the index in list +4 (the pool is at owner +0x60): a node with byte +0x51 clear
// is handed to 0x08B014BC after 0x08C46CB0 moves the iterator on. The index left in the cursor goes back to list +4.
GT_FUNCTION(0x08B012D8u, remove_unflagged_chain_nodes, Void, (Game &game, Ptr<Object_08B012D8> list, Ptr<Object_08AFD994_1> owner)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u32, local_40, 0x40u);
    const s32 head = list->head_index;
    if (head < 0) {
        return;
    }
    const Ptr<Object_089AFA10_2> pool = address_of(owner->node_array);
    u32 node = pool->begin + static_cast<u32>(head) * 84u;
    // The cursor {current and previous index halves, 0, pool} and the iterator {unused, pool, node, previous node}.
    const u32 cursor = frame.at(0x60u);
    const u32 iterator = frame.at(0x80u);
    const u32 advanced = frame.at(0x90u);
    put(game, cursor + 8u, pool);
    put(game, cursor + 4u, 0u);
    put16(game, cursor + 2u, 0xFFFFu);
    put16(game, cursor, node != 0u ? static_cast<u32>(head) : 0xFFFFFFFFu);
    put(game, iterator + 4u, pool);
    put(game, iterator, local_40);
    put(game, iterator + 8u, node);
    put(game, iterator + 0xCu, 0u);
    node = word(game, iterator + 8u);
    while (node != 0u) {
        if (u8_at(game, node + 0x51u) == 0u) {
            erase_large_list_node(game, advanced, cursor, iterator);
            const u32 unused = word(game, advanced);
            const u32 next_pool = word(game, advanced + 4u);
            put(game, iterator, unused);
            put(game, iterator + 4u, next_pool);
            const u32 next_node = word(game, advanced + 8u);
            const u32 previous = word(game, advanced + 0xCu);
            put(game, iterator + 8u, next_node);
            put(game, iterator + 0xCu, previous);
            append_to_list(game, owner, node);
        } else {
            put(game, iterator + 0xCu, node);
            const s32 next = s16_at(game, node + 0x52u);
            u32 next_node = 0u;
            if (next >= 0) next_node = word(game, word(game, iterator + 4u)) + static_cast<u32>(next) * 84u;
            put(game, iterator + 8u, next_node);
        }
        node = word(game, iterator + 8u);
    }
    const s32 last = s16_at(game, cursor);
    list->head_index = static_cast<u32>(last);
}

// Inserts a copy of a 0xF0-byte record into the container (appended when its slot half is -1, else written at that slot),
// makes it the newest index, counts it and, if record bit 0x80 of +0xE2 is clear, lists its index. Returns the element.
GT_FUNCTION(0x08B02938u, add_record, Word, (Game &game, Ptr<Object_08AFD994_1> container, Ptr<Object_08B02938_1> record)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_08C48120, local_60, 0x60u);
    const Ptr<Object_08C48120_1> slot_address = container + 0xCu;
    const s32 slot = slot_address->index;
    u32 element;
    if (slot == -1) {
        u32 end = container->record_array.end;
        if (end == container->record_array.capacity) {
            insert_240_byte_element(game, container, end, record);
            end = container->record_array.end;
        } else {
            if (end != 0u) {
                for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(game, end + offset, word(game, record + offset));
                end = container->record_array.end;
            }
            end += 0xF0u;
            container->record_array.end = end;
        }
        element = end - 0xF0u;
        if (element == 0u) {
            return 0u;
        }
    } else {
        element = 0u;
        if (slot >= 0) element = word(game, word(game, container + 0x14u)) + static_cast<u32>(slot) * 0xF0u;
        const Ptr<Object_08B02938_table> table = slot_address->table;
        u32 at = 0u;
        if (slot >= 0) at = table->record_base + static_cast<u32>(slot) * 0xF0u;
        // The iterator {unused, table, position, 0} that 0x08C48120 takes.
        put(game, frame.at(0x14u), word(game, frame.at(0x34u)));
        put(game, frame.at(0x18u), table);
        put(game, frame.at(0x1Cu), at);
        put(game, frame.at(0x20u), 0u);
        erase_record_list_node(game, &local_60, slot_address, frame.at(0x14u));
        for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
            const u32 first = word(game, record + offset);
            const u32 second = word(game, record + offset + 4u);
            const u32 third = word(game, record + offset + 8u);
            const u32 fourth = word(game, record + offset + 0xCu);
            put(game, element + offset, first);
            put(game, element + offset + 4u, second);
            put(game, element + offset + 8u, third);
            put(game, element + offset + 0xCu, fourth);
        }
    }
    const u32 index = record_index_r11(element - container->record_array.begin);
    Ptr<Object_08AFD67C>(element)->fE8 = u16_at(game, container + 0x1Cu);
    s32 newest = -1;
    if (element != 0u) newest = static_cast<s16>(record_index_r11(element - word(game, word(game, container + 0x24u))));
    const Ptr<Object_08C48120_1> indices = container + 0x1Cu;
    if (indices->index == -1) indices->position = static_cast<u32>(newest);
    const u32 count = indices->count;
    indices->index = static_cast<u32>(newest);
    indices->count = count + 1u;
    if ((record->fE2 & 0x80u) == 0u) {
        const Ptr<Object_089AFA10_2> list = container + 0x2Cu;
        const Ptr<Object_08C47EA4_1> list_end = pointer_cast<Object_08C47EA4_1>(list->end);
        const u32 capacity_end = list->capacity;
        const u32 half_index = static_cast<u32>(static_cast<s16>(index));
        put16(game, frame.at(0u), half_index);
        if (list_end == capacity_end) {
            insert_halfword(game, list, list_end, frame.at(0u));
        } else if (list_end == 0u) {
            list->end = 2u;
        } else {
            list_end->index = half_index;
            list->end = list->end + 2u;
        }
    }
    return element;
}

// Under the lock at object+4: the integer at +0x108 plus the float each node of the list at +0xFC reports (virtual +0x14 of
// its item), divided by the count at +0x104; 1.0 when the count is 0.
GT_FUNCTION(0x08B0E4B8u, get_list_average_ratio, Float, (Game &game, Ptr<Object_08B0E4B8> object)) {
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, address_of(object->recursive_lock));
    const float raw = object->raw_value;
      // f0 holds the unconverted integer when the first item is asked: an empty method hands it back
    float total = static_cast<float>(signed_of(bits_of(raw)));
    float_before(game, raw);
    for (Ptr<Object_08B0E4B8_node> node = word(game, object + 0xFCu); node != 0u; node = node->next) {
        const Ptr<Object_08B0E4B8_item> item = node->item;
        const Ptr<Object_08B0E4B8_table> table = item->table;
        total += call_pointer(game, table->value_getter, {item}).f0;
    }
    float ratio = 1.0f;
    const s32 count = object->count;
    if (count != 0) ratio = total / static_cast<float>(count);
    RecursiveLock_release(game, address_of(object->recursive_lock));
    return ratio;
}

// Copies 0x1A8 bytes from source into the piece that 0x08B2F948 finds (key = first word of source), under the lock at
// object+0x8FC. v0 = 0 when no piece was found, and then nothing is locked.
GT_FUNCTION(0x08B2F950u, update_entry_data, Void, (Game &game, Ptr<Object_08B2F44C> object, Ptr<Object_08B2F950_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B2F950_piece> piece = func_08B2F948(game, object, source->f0);
    if (piece == 0u) return;
    const u32 lock = object + 0x8FCu;
    gt_libc_page_heap_heap_lock(game, lock);
    for (u32 offset = 0u; offset < 0x1A0u; offset += 0x10u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 4u);
        const u32 third = word(game, source + offset + 8u);
        const u32 fourth = word(game, source + offset + 0xCu);
        put(game, piece + offset, first);
        put(game, piece + offset + 4u, second);
        put(game, piece + offset + 8u, third);
        put(game, piece + offset + 0xCu, fourth);
    }
    const u32 tail_high = source->tail_high;
    const u32 tail_low = source->tail_low;
    piece->f1A4 = tail_high;
    piece->f1A0 = tail_low;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Selector 1 with value 0xFFFF: calls 0x08B32A98 and 0x08B218D4, relinks the list head at 0x08D773F0 to the block at
// 0x08D691A4, then tail-calls 0x08B20BE0. Selector 0 with value 0xFFFF: calls 0x08B20BF8 and 0x08B218E8, then tail-calls
// the virtual +0 of the block at 0x08D69198. Selectors 0 and 1 with another value return 0xFFFF, other selectors 1.
GT_FUNCTION(0x08B32DA0u, construct_or_destroy_static_objects_2, Void, (Game &game, u32 selector, u32 value)) {
    GT_FRAME(0x10u);
    if (selector > 1u) {
        return;
    }
    if (value != 0xFFFFu) {
        return;
    }
    if (selector == 1u) {
        Class_08CDA820_construct(game, &g_static_object_slot_0, &g_id_request_packet);
        func_08B218D4(game, &g_static_object_instance, g_08CE0C8C, &g_static_object_slot_0);
        const u32 old = g_value_chain_head;
        g_value_chain_head = &g_static_object_chain_node;
        g_static_object_chain_node = old;
        g_static_object_handle = &g_static_object_instance;
        frame.close();
        func_08B20BE0(game, &g_static_object_list_node, 0x08B32A3Cu, 0x08B32A54u, 0x08B32A6Cu);
    } else {
        func_08B20BF8(game);
        func_08B218E8(game);
        const Ptr<u32> block = g_static_object_slot_0->method_table;
        frame.close();
        call_address(game, *block, {&g_static_object_slot_0});
    }
}

} // namespace gt::game

