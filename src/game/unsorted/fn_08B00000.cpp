// Functions from 08B00000 on, in address order.
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// advance_motion_step(this): the words 0, 1, 2, 3 are copied to 4, 5, 6, 7 and the words 8, 9, 10 to 11, 12, 13; this[0xE2] (a halfword) |= 0x2000;
// integrate_motion_step(this, this, this + 0x20, w1, t0 = w2, t1 = w3, t2 = w8, t3 = w9) runs, then func_08AFEA88(this) and the tail call update_bounding_box(this).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B00220u, advance_motion_step, Void, (Game &game, Ptr<Object_08AFD67C> self, float angle)) {
    const u32 flags = self->flags;
    const u32 w0 = self->rotation_x;
    const u32 w1 = self->rotation_y;
    const u32 w2 = self->rotation_z;
    const u32 w3 = self->rotation_w;
    const u32 w8 = bits(self->position.x);
    const u32 w9 = bits(self->position.y);
    const u32 w10 = bits(self->position.z);
    self->previous_rotation_x = w0;
    self->previous_rotation_y = w1;
    self->previous_rotation_z = w2;
    self->previous_rotation_w = w3;
    self->position_x = w8;
    self->f30 = w9;
    self->f34 = w10;
    self->flags = static_cast<u16>(flags | 0x2000u);
    {
        GT_FRAME(0x10u);
        integrate_motion_step(game, self, self, address_of(self->position.x), angle);
        func_08AFEA88(game, self);
    }
    update_bounding_box(game, self);
}

GT_FUNCTION(0x08B00764u, func_08B00764, Word, (Game &game, Ptr<Object_08AFD524> first, Ptr<Object_08B0066C_1> second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    return transform_block_vertices(game, first, second, third, first, first + 0x20u);
}

// clear_chain_low_bits(element, list): unless the element's flag 4 (+0xE2) is set, walks the chain of
// 8-byte nodes from the element's first index (+0xEC; the nodes at list->+0x44, each with the next
// index at +6, negative to end) clearing bit 0 of every node.
GT_FUNCTION(0x08B00DF0u, clear_chain_low_bits, Void, (Game &game, Ptr<Object_08B00DF0> element, Ptr<Object_08AFD994_1> list)) {
    const Ptr<Object_089AFA10_2> nodes_at = list + 0x44u;
    auto index = s32(element->index);
    if (index < 0 || (element->flags & 4u) != 0u) return;
    Ptr<Object_08B01070> node = nodes_at->begin + static_cast<u32>(index) * 8u;
    while (node != 0u) {
        node->keep_flag = static_cast<u16>(node->keep_flag & ~1u);
        index = node->next;
        if (index < 0) return;
        node = nodes_at->begin + static_cast<u32>(index) * 8u;
    }
}

// Removes the elements of a container's chain that the owner does not keep, updating the owner's head index.
// `owner` is the owner object and `container` the container whose chain and records are inspected.
GT_FUNCTION(0x08B00E90u, prune_element_chain, Void, (Game &game, Ptr<Object_08AFD524> owner, Ptr<Object_08AFD994_1> container)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u32, local_40, 0x40u);
    const u32 chain = frame.at(0x60u);
    const u32 iterator = frame.at(0x80u);
    const u32 answer = frame.at(0x90u);

    const s32 head = owner->chain_head;
    if (head < 0) return;

    // The chain block for the head element, and the iterator on it.
    const Ptr<Object_089AFA10_2> vector = container + 0x44u;
    const Ptr<Object_08B00E90_base> base = pointer_cast<Object_08B00E90_base>(vector->begin);
    const Ptr<Object_08B01070> first = base + (static_cast<u32>(head) << 3);
    s32 first_index = -1;
    if (first != 0u) first_index = static_cast<std::int16_t>(static_cast<s32>(first - base) >> 3);
    put16(game, chain, static_cast<std::uint16_t>(first_index));
    put16(game, chain + 2u, 0xFFFFu);
    put(game, chain + 4u, 0u);
    put(game, chain + 8u, vector);
    Ptr<Object_08B01070> element = 0u;
    if (first_index >= 0) element = vector->begin + (static_cast<u32>(first_index) << 3);
    put(game, iterator, local_40);
    put(game, iterator + 4u, vector);
    put(game, iterator + 8u, element);
    put(game, iterator + 0xCu, 0u);

    while (element != 0u) {
        bool keep = (element->keep_flag & 1u) != 0u;
        if (!keep) {
            const Ptr<Object_08AFD524> record = container->record_array.begin + static_cast<u32>(element->index) * 0xF0u;
            keep = (record->flags & owner->flags & 4u) != 0u;
        }
        if (!keep) {
            erase_list_node(game, answer, chain, iterator);
            put(game, iterator, word(game, answer));
            put(game, iterator + 4u, word(game, answer + 4u));
            put(game, iterator + 8u, word(game, answer + 8u));
            put(game, iterator + 0xCu, word(game, answer + 0xCu));
            register_target_index(game, container, element);
            element = word(game, iterator + 8u);
            continue;
        }
        put(game, iterator + 0xCu, element);
        const s32 next = element->next;
        put(game, iterator + 8u, next >= 0 ? word(game, word(game, iterator + 4u)) + (static_cast<u32>(next) << 3) : 0u);
        element = word(game, iterator + 8u);
    }
    owner->chain_head = static_cast<std::uint16_t>(u16_at(game, chain));
}

// 0x08B01070 (a0 = a node holding a signed half index at +4, a1 = the container): a negative index answers itself; else
// the record at container[+0x60] + index * 84 is walked through its signed half link at +0x52, each handed to
// 0x08B014BC(container, record, next * 84, next); +4 becomes 0xFFFF and v0 = -1.
GT_FUNCTION(0x08B01070u, release_node_chain_2, Void, (Game &game, Ptr<Object_08B01070> self, Ptr<Object_08AFD994_1> container)) {
    GT_FRAME(0x50u);
    const s32 first = self->f4;
    if (first < 0) {
        return;
    }
    Ptr<Object_08B014BC_1> record = container->node_array.begin + 84u * static_cast<u32>(first);
    while (record != 0u) {
        const s32 next = s16_at(game, record + 0x52u);
        const u32 following =
            next >= 0 ? container->node_array.begin + 84u * static_cast<u32>(next) : 0u;
        append_to_list(game, container, record);
        record = following;
    }
    self->f4 = 0xFFFFFFFFu;
}

// 0x08B01154 (self = a record, a1 = an object): follows the chain of 84-byte nodes at *(a1 + 0x60) starting from the record's
// signed halfword at +4 (a negative start ends at once, v0 = it): each node's byte +0x51 is cleared and its halfword +0x52
// gives the next index; v0 = 12 * the negative index that ended the chain, or 0 when a node is missing.
GT_FUNCTION(0x08B01154u, clear_chain_flags, Void, (Game &game, Ptr<Object_08B01154> self, Ptr<Object_08AFD994_1> object)) {
    GT_FRAME(0x30u);
    u32 index = static_cast<u32>(static_cast<s16>(self->index));
    if (static_cast<s32>(index) < 0) {
        return;
    }
    Ptr<Object_08C49C28_1> node = object->node_array.begin + 84u * index;
    for (;;) {
        if (node == 0u) return;
        node->f51 = 0u;
        index = static_cast<u32>(static_cast<s16>(node->index));
        if (static_cast<s32>(index) < 0) return;
        node = object->node_array.begin + 84u * index;
    }
}

// notify_array_objects(this): the virtual +0xC (object, this) of every object in the array +0xA8..+0xAC.
GT_FUNCTION(0x08B0151Cu, notify_array_objects, Void, (Game &game, Ptr<Object_08AFD994_1> self)) {
    const u32 end = bits(self->node_array.step_scale);
    GT_FRAME(0x10u);
    for (Ptr<u32> at = word(game, self + 0xA8u); at != end; ++at) {
        const Ptr<Object_08B0151C_object> object = *at;
        call_pointer(game, object->method_table->fC, {object, self});
    }
}

GT_FUNCTION(0x08B0157Cu, remove_value_from_list, Void, (Game &game, Ptr<Object_08AFD994_1> self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, argument_value, 0u);
    argument_value = value;
    const Ptr<Object_08C47150_1> found = find_word_2(game, word(game, self + 0xA8u), bits(self->node_array.step_scale), address_of(argument_value));
    if (bits(self->node_array.step_scale) != found) erase_word_at(game, self + 0xA8u, found);
}

// 0x08B0162C: appends a1 to the queue at owner+0x38. When its word at +4 equals the one at +8 (and after the same check
// for a null +4, which stores 4) 0x08C47468(queue, +4 word, &a1, queue) grows it; otherwise the word at +4 is written
// and the pointer advanced by 4. v0 is the queue's word at +8 (the grow call's result on that path).
GT_FUNCTION(0x08B0162Cu, append_value_to_queue, Void, (Game &game, Ptr<Object_08AFD994_1> owner, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_089AFA10_2> queue = owner + 0x38u;
    local_0 = value;
    const Ptr<Object_08C47468_1> begin = pointer_cast<Object_08C47468_1>(queue->end);
    const u32 capacity = queue->capacity;
    if (begin == capacity) {
        insert_word_into_queue(game, queue, begin, address_of(local_0));
        return;
    }
    if (begin == 0u) {
        queue->end = 4u;
        return;
    }
    begin->f0 = value;
    queue->end = queue->end + 4u;
}

// 0x08B018A4 (a0 = the table's owner, a1 = an index): the record is the word at +0 of a0 plus 240 bytes per index.
// When bit 7 of its u16 at +0xE2 is set, the halfword index is pushed into the container at a0 + 0x2C — the cursor at
// +0x30 is compared with +0x34, a full container goes to 0x08C47EA4(container, cursor, &half), otherwise the half is
// stored and the cursor reloaded and advanced by two (a null cursor becomes 2, as the branch-likely pair leaves it) —
// and the bits 0x2084 are cleared, that being v0. A clear bit changes nothing and answers 0.
GT_FUNCTION(0x08B018A4u, clear_entry_flag_and_list, Word, (Game &game, Ptr<Object_08B018A4> self, u32 index)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B018A4_record> record = self->records + index * 240u;
    const u32 flags = record->fE2;
    if ((flags & 0x80u) == 0u) return 0u;
    const u16 half = static_cast<u16>(index);
    const Ptr<Object_089AFA10_2> container = address_of(self->container);
    const Ptr<Object_08C47EA4_1> cursor = pointer_cast<Object_08C47EA4_1>(container->end);
    if (cursor == container->capacity) {
        put16(game, frame.at(0u), half);
        insert_halfword(game, container, cursor, frame.at(0u));
    } else {
        if (cursor != 0u) {
            cursor->index = half;
            container->end = container->end + 2u;
        } else {
            container->end = 0x2u;
        }
    }
    const u32 cleared = record->fE2 & 0xDF7Bu;
    record->fE2 = static_cast<u16>(cleared);
    return cleared;
}

// 08B01A9C: a lookup; when it answers nothing, a second lookup and a store of the half-word fields of the record.
GT_FUNCTION(0x08B01A9Cu, find_or_add_node, Word, (Game &game, Ptr<Object_08AFD994_1> self, u32 key, u32 index)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B01A9C_result> record = find_tagged_list_node_by_key(game, self, key, index);
    if (record == 0u) {
        record = add_tagged_record(game, self, key, index);
        if (record != 0u) {
            const Ptr<Object_08B01A9C_base> base = self->record_array.begin + ((key << 8u) - (key << 4u));
            record->f6 = static_cast<u32>(base->fEC);
            const s32 delta = static_cast<s32>(record - bits(self->record_array.rest_limit));
            base->fEC = static_cast<u32>(delta >> 3);
        }
    }
    return record;
}

// Pushes a 6-byte node on the list at +0x88 and returns the new count.
GT_FUNCTION(0x08B0208Cu, push_node_and_count, Word, (Game &game, Ptr<Object_08B0208C> self, Ptr<Object_08B0208C_1> node)) {
    const Ptr<Object_08B0208C_list> list = address_of(self->f88);
    node->next_index = self->f88.head_index;
    s32 index = -1;
    if (node != 0u) {
        const u32 base = self->base_holder->f0;
        const u32 halves = static_cast<u32>(static_cast<s32>(node - base) >> 1);
        index = static_cast<s16>(halves * 0xAAAAAAABu);
    }
    const s32 head = s16(list->head_index);
    const u32 index16 = static_cast<u32>(index);
    if (head == -1) list->tail_index = static_cast<u16>(index16);
    const u32 count = list->count;
    list->head_index = static_cast<u16>(index16);
    list->count = count + 1u;
    return count + 1u;
}

// acquire_item_slot(pool, item) -> the item's 6-byte slot (pool +0x7C): the one it holds (flag 0x4000 of
// +0xE2, index +0xEA), else a new one from add_sentinel_record linked at the head of the pool's list (+0x98:
// head, tail, count) and stamped with the item's index (240-byte items from pool +0x0) and a use count.
GT_FUNCTION(0x08B023C4u, acquire_item_slot, Word, (Game &game, Ptr<Object_08AFD994_1> pool, Ptr<Object_08AFD524> item)) {
    constexpr u32 kThirdInverse = 0xAAAAAAABu;
    constexpr u32 kFifteenthInverse = 0xEEEEEEEFu;  // exact division by 3, 15
    if ((item->flags & 0x4000u) != 0u) {
        return pool->node_array.f1C + static_cast<u32>(s16(item->slot_index)) * 6u;
    }
    u32 slot;
    {
        GT_FRAME(0x10u);
        slot = add_sentinel_record(game, pool);
    }
    const Ptr<Object_08B0225C_result> result = slot;
    if (slot == 0u) return result;
    const Ptr<Object_08C47DFC_1> list = pool + 152u;
    Ptr<Object_08B0225C_result>(slot)->f4 = static_cast<u16>((static_cast<u32>(list->index)));
    const auto from_list = static_cast<u32>(static_cast<s32>(slot - word(game, pool->node_array.f40)) >> 1) * kThirdInverse;
    const u32 index = static_cast<u32>(static_cast<s16>(from_list));
    if (list->index == -1) list->f2 = static_cast<u16>(index);
    list->index = static_cast<u16>(index);
    list->count += 1u;
    const u32 flags = item->flags;
    item->link_index = 0xFFFFu;
    const u32 own = static_cast<u32>(static_cast<s32>(slot - pool->node_array.f1C) >> 1) * kThirdInverse;
    item->flags = static_cast<u16>((flags | 0x4000u));
    item->slot_index = static_cast<u16>(own);
    const u32 number = static_cast<u32>(static_cast<s32>(item - pool->record_array.begin) >> 4) * kFifteenthInverse;
    const u32 uses = Ptr<Object_08B0225C_result>(slot)->f2;
    const auto count = static_cast<u32>((static_cast<s32>(uses << 18) >> 18) + 1);
    Ptr<Object_08B0225C_result>(slot)->f0 = static_cast<u16>(number);
    Ptr<Object_08B0225C_result>(slot)->f2 = static_cast<u16>(((uses & ~0x3FFFu) | (count & 0x3FFFu)));
    return result;
}

// Walks a list of nodes, returning each to the pool's free list, then empties the list.
GT_FUNCTION(0x08B024DCu, release_list_nodes, Word, (Game &game, Ptr<Object_08B024DC> self)) {
    const Ptr<Object_08B024DC_list> list = address_of(self->list);
    const s32 first = self->list.head_index;
    GT_FRAME(0x20u);
    Ptr<Object_08B024DC_following> node = 0u;
    if (first >= 0) node = self->list.table->nodes + static_cast<u32>(first) * 6u;
    const Ptr<Object_08B024DC_table> table = list->table;
    const Ptr<Object_08B024DC_pool> pool = address_of(self->f88);
    while (node != 0u) {
        const s32 next = node->next_index;
        Ptr<Object_08B024DC_following> following = 0u;
        if (next >= 0) following = table->nodes + static_cast<u32>(next) * 6u;
        node->next_index = self->f88.f0;
        const u32 base = self->base_holder->f0;
        const u32 halves = static_cast<u32>(static_cast<s32>(node - base) >> 1);
        const u32 index = halves * 0xAAAAAAABu;
        const auto half_index = static_cast<u16>(index);
        node = following;
        if (s16(pool->f0) == -1) pool->tail_index = half_index;
        const u32 count = pool->count;
        pool->f0 = half_index;
        pool->count = count + 1u;
    }
    list->tail_index = 0xFFFFu;
    list->count = 0u;
    list->head_index = 0xFFFFu;
    return 0xFFFFFFFFu;
}

// 0x08B025D4(self, index): with the 0x4000 flag set on the record at word(self) + index*0xF0, reorders that record in
// the 0xE8/0xEA/0xE2 link fields: the 6-byte table entry at self+0x7C + (s16)record[0xEA]*6 is looked up in the map
// rooted at self+0xA0 (08C46D74 / 08C48004), the chosen index is written back and the matching map node is taken
// (08C48120). Then 08B01778 rebuilds and the record is linked into the ring at self+0xC (index at self+0x1C, nodes at
// word(self+0x24), 0xF0 bytes each). The stack words with no store (0x30, 0x34, 0x50, 0x70's upper bytes) are read as the
// original reads them: the frame's own stale contents, not a modelled value.
GT_FUNCTION(0x08B025D4u, release_record_2, Void, (Game &game, Ptr<Object_08AFD994_1> self, u32 index)) {
    GT_FRAME(0xF0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    GT_LOCAL(u32, local_40, 0x40u);
    GT_LOCAL(u32, local_44, 0x44u);
    GT_LOCAL(u32, local_48, 0x48u);
    GT_LOCAL(u32, local_4C, 0x4Cu);
    GT_LOCAL(u32, local_50, 0x50u);
    GT_LOCAL(u32, local_54, 0x54u);
    GT_LOCAL(u32, local_58, 0x58u);
    GT_LOCAL(u32, local_5C, 0x5Cu);
    GT_LOCAL(u32, local_64, 0x64u);
    GT_LOCAL(u32, local_68, 0x68u);
    GT_LOCAL(u32, local_6C, 0x6Cu);
    GT_LOCAL(u32, local_74, 0x74u);
    GT_LOCAL(u32, local_78, 0x78u);
    GT_LOCAL(u32, local_7C, 0x7Cu);
    const Ptr<Object_08AFD524> base = pointer_cast<Object_08AFD524>(self->record_array.begin);
    const Ptr<Object_08AFD524> record = base + index * 0xF0u;
    clear_element_chain(game, record, self);
    if ((record->flags & 0x4000u) != 0u) {
        const Ptr<Object_08C470A4> table = self->node_array.f1C;
        const Ptr<Object_08B025D4_slot> slot = table + static_cast<u32>(static_cast<s32>(static_cast<s16>(record->slot_index))) * 6u;
        const s32 entry = static_cast<s16>(slot->entry_index);
        put8(game, frame.at(0x70u), self);
        const u32 p10 = word(game, frame.at(0x70u));
        const u32 p30 = local_30;
        const u32 p34 = local_34;
        const Ptr<Object_08AFD524> target = base + static_cast<u32>(entry) * 0xF0u;
        put(game, frame.at(0x10u), p10);
        local_0 = p30;
        local_4 = p34;
        local_7C = 0u;
        local_78 = target;
        local_74 = self;
        local_40 = p10;
        local_44 = self;
        local_48 = target;
        local_4C = 0u;
        put(game, frame.at(0xA0u), p10);
        put(game, frame.at(0xA4u), self);
        put(game, frame.at(0xA8u), target);
        put(game, frame.at(0xACu), 0u);
        local_3C = 0u;
        local_38 = 0u;
        put(game, frame.at(0x90u), p30);
        put(game, frame.at(0x94u), p34);
        put(game, frame.at(0x98u), 0u);
        put(game, frame.at(0x9Cu), 0u);
        local_14 = self;
        local_18 = target;
        local_1C = 0u;
        local_8 = 0u;
        local_C = 0u;
        put(game, frame.at(0x84u), 0u);
        put8(game, frame.at(0x8Cu), u8_at(game, frame.at(0x10u)));
        put(game, frame.at(0x88u), self);
        s32 node_index = -1;
        if (target != 0u) {
            const u32 shifted = static_cast<u32>(static_cast<s32>(target - base) >> 4);
            node_index = static_cast<s16>(shifted * 0xEEEEEEEFu);
        }
        put16(game, frame.at(0x82u), static_cast<u16>(-1));
        put16(game, frame.at(0x80u), static_cast<u16>(node_index));
        Ptr<Object_08AFD524> walk = 0u;
        if (node_index >= 0) walk = self->record_array.begin + static_cast<u32>(node_index) * 0xF0u;
        put(game, frame.at(0xA4u), self);
        put8(game, frame.at(0x60u), u8_at(game, frame.at(0x8Cu)));
        put(game, frame.at(0xA8u), walk);
        put(game, frame.at(0xA0u), word(game, frame.at(0x60u)));
        local_6C = 0u;
        local_68 = walk;
        local_64 = self;
        put(game, frame.at(0xACu), 0u);
        for (;;) {
            const Ptr<Object_08AFD524> current = word(game, frame.at(0xA8u));
            if (current == 0u) break;
            if (record == current) {
                allocate_pool_slot(game, frame.at(0xB0u), frame.at(0x80u), frame.at(0xA0u));
                put(game, frame.at(0xA0u), word(game, frame.at(0xB0u)));
                put(game, frame.at(0xA4u), word(game, frame.at(0xB4u)));
                put(game, frame.at(0xA8u), word(game, frame.at(0xB8u)));
                put(game, frame.at(0xACu), word(game, frame.at(0xBCu)));
            } else {
                put(game, frame.at(0xACu), current);
                const u32 next = forward_variadic_call(game, current, frame.at(0xA0u), self);
                const s32 next_index = static_cast<s16>(static_cast<u16>(next));
                if (next_index >= 0) put(game, frame.at(0xA8u), word(game, word(game, frame.at(0xA4u))) + static_cast<u32>(next_index) * 0xF0u);
                else put(game, frame.at(0xA8u), 0u);
            }
        }
        const u32 chosen = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, frame.at(0x80u)))));
        slot->entry_index = static_cast<u16>(chosen);
        if (static_cast<s32>(chosen) < 0) slot->flags = static_cast<u16>(slot->flags | 0x8000u);
    }
    set_entry_flag_and_unlist(game, self, index);
    const s32 link = static_cast<s16>(u16_at(game, self + 0x1Cu));
    const Ptr<Object_08B025D4_links> links = word(game, self + 0x24u);
    Ptr<Object_08B00DF0> node = 0u;
    if (link >= 0) node = links->elements + static_cast<u32>(link) * 0xF0u;
    put(game, frame.at(0xA8u), node);
    put(game, frame.at(0xA4u), links);
    put(game, frame.at(0xA0u), local_50);
    local_5C = 0u;
    local_58 = node;
    local_54 = links;
    put(game, frame.at(0xACu), 0u);
    for (;;) {
        const Ptr<Object_08B025D4_current> current = word(game, frame.at(0xA8u));
        if (current == 0u) break;
        if (record == current) {
            erase_record_list_node(game, frame.at(0xC0u), self + 0x1Cu, frame.at(0xA0u));
            local_20 = word(game, frame.at(0xC0u));
            local_24 = word(game, frame.at(0xC4u));
            local_28 = word(game, frame.at(0xC8u));
            local_2C = word(game, frame.at(0xCCu));
            break;
        }
        put(game, frame.at(0xACu), current);
        const s32 step = static_cast<s16>(static_cast<u16>(current->fE8));
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, frame.at(0xA4u))) + static_cast<u32>(step) * 0xF0u;
        put(game, frame.at(0xA8u), next);
    }
    const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x0Cu))));
    const Ptr<Object_08C48120_1> ring = self + 0x0Cu;
    s32 position = -1;
    record->next_index = static_cast<u16>(first);
    if (record != 0u) {
        const u32 delta = static_cast<u32>(static_cast<s32>(record - word(game, word(game, self + 0x14u))) >> 4);
        position = static_cast<s16>(delta * 0xEEEEEEEFu);
    }
    if (static_cast<s16>(u16(ring->index)) == -1) ring->position = static_cast<u16>(position);
    ring->index = static_cast<u16>(position);
    const u32 count = ring->count + 1u;
    ring->count = count;
}

// merge_chains_in_key_order with the two entries of the owner's table (6 elements each) that the objects' signed halfwords at +0xEA select
GT_FUNCTION(0x08B02FA4u, merge_chains_of_two_objects, Word, (Game &game, Ptr<Object_08AFD994_1> owner, Ptr<Object_08AFD524> first, Ptr<Object_08AFD524> second, Ptr<Object_08AFD524> fourth, Ptr<Object_08B02F64_4> fifth, Ptr<Object_08AFD524> sixth, Ptr<Object_08AFD524> seventh, Ptr<Object_08AFD994_1> eighth)) {
    const Ptr<Object_08C470A4> table = owner->node_array.f1C;
    const u32 first_offset = static_cast<u32>(static_cast<s32>(static_cast<s16>(first->slot_index))) * 6u;
    const u32 second_offset = static_cast<u32>(static_cast<s32>(static_cast<s16>(second->slot_index))) * 6u;
    return merge_chains_in_key_order(game, owner, table + first_offset, table + second_offset, fourth, fifth, sixth, seventh, eighth);
}

// 0x08B0305C: the first call's answer becomes the second argument of the tail call (a0 = this, a2/a3 pass through).
GT_FUNCTION(0x08B0305Cu, acquire_and_chain_item, Word, (Game &game, Ptr<Object_08AFD994_1> self, Ptr<Object_08AFD524> second, Ptr<Object_08AFD524> third)) {
    GT_FRAME(0x10u);
    const u32 answer = acquire_item_slot(game, self, second);
    frame.close();
    return add_item_to_chain(game, self, answer, second, third);
}

// sort_indices_with_comparator(this, compare): sorts the halfword array +0x2C..+0x30 (introsort_indices_by_column introsort to depth
// 2 * log2(n), then final_insertion_sort_indices insertion sort) with the comparator {compare, this}.
GT_FUNCTION(0x08B030A8u, sort_indices_with_comparator, Void, (Game &game, Ptr<Object_08AFD994_1> self, u32 value)) {
    const Ptr<Object_08C49038> begin = self->record_array.f2C;
    const Ptr<Object_08C46E38_1> end = self->record_array.max_count;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C49140_2, local_0, 0u);
    local_0.f4 = self;
    local_0.f0 = value;
    if (begin == end) return;
    auto n = static_cast<s32>(end - begin) >> 1;
    u32 depth = 0u;
    if (n != 1) {
        do {
            n >>= 1;
            ++depth;
        } while (n != 1);
        depth <<= 1;
    }
    (void)introsort_indices_by_column(game, pointer_cast<u16>(begin), pointer_cast<u16>(end), depth, pointer_cast<Object_08C496A4_3>(&local_0));
    final_insertion_sort_indices(game, begin, end, &local_0);
}

// 0x08B03170 (a0 = the object, a1 = a point, a2 = a second argument, a3 = optional float out): walks the 0x10-byte entries of the object from +0xE0 for ((word +0x1FC >> 12)
// & 0xF) of them, the entry address in the stack word at frame + 0 (the callees read it there). For each entry 0x08C46364(0x08C45D84(&cursor), a2) gives a value that
// ends the walk with -1 (nothing written) when it is above 0; otherwise 0x08BBBEC4(a1, 0x08C45D7C(&cursor)) is the distance: when it is above 0 and the value is higher than the
// best so far (-FLT_MAX at first) the best and its index are kept. v0 = the best index (-1 when none); *a3, when set, gets the negated best value.
GT_FUNCTION(0x08B03170u, find_closest_facing_plane, Word, (Game &game, Ptr<Object_08B03170> object, Ptr<Object_08B03170_1> point, Ptr<Vector4> argument_value, Ptr<float> out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08C45D7C, local_0, 0u);
    u32 best_index = 0xFFFFFFFFu;
    float best = std::bit_cast<float>(0xFF7FFFFFu);
    const u32 end = object + 0xE0u + (((object->packed_counts >> 12) & 0xFu) << 4);
    u32 cursor = object + 0xE0u;
    local_0.f0 = cursor;
    if (cursor != end) {
        u32 index = 0u;
        do {
            const Ptr<Vector4> handle = func_08C45D84(game, pointer_cast<Object_08C45D84>(&local_0));
            const float answer = func_08C46364(game, handle, argument_value);
            const float reach = answer;
            if (0.0f < reach) {
                return 0xFFFFFFFFu;
            }
            const Ptr<Object_08B03170_second> second = func_08C45D7C(game, &local_0);
            const float answer_2 = func_08BBBEC4(game, address_of(point->point), address_of(second->f0));
            const float distance = answer_2;
            cursor = local_0.f0 + 0x10u;
            if (!(distance <= 0.0f) && !(reach <= best)) {
                best = reach;
                best_index = index;
            }
            ++index;
            local_0.f0 = cursor;
        } while (cursor != end);
    }
    if (out != 0u) *out = -best;
    return best_index;
}

// Copies the three words of `source` into a four-part vector on the stack, with 1.0f as the fourth, and calls find_closest_facing_plane with it.
GT_FUNCTION(0x08B03408u, find_closest_facing_plane_to_point, Word, (Game &game, Ptr<Object_08B03170> object, Ptr<Object_08B03408_1> owner, Ptr<Object_08B03408_2> source, Ptr<float> out)) {
    const u32 x = source->x;
    const u32 y = source->y;
    const u32 z = source->z;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Vector4, position, 0u);
        bits(position.x) = x;
        bits(position.y) = y;
        bits(position.z) = z;
        bits(position.w) = 0x3F800000u;
        return find_closest_facing_plane(game, object, address_of(owner->f0), &position, out);
    }
}

GT_FUNCTION(0x08B039F0u, func_08B039F0, Word, (Game &game, Ptr<Object_08B039F0> self)) {
    return draw_element_chain(game, self->element_chain);
}

// resize_work_arrays on the part at +0xC8 of the object that +0x0 points to.
GT_FUNCTION(0x08B039F8u, func_08B039F8, Void, (Game &game, Ptr<Object_08B039F8> self, u32 first, u32 second)) {
    resize_work_arrays(game, address_of(self->f0->fC8), first, second);
}

GT_FUNCTION(0x08B03A04u, func_08B03A04, Void, (Game &game, Ptr<Object_088A386C_1> self, u32 index)) {
    release_record_2(game, self->list, index);
}

GT_FUNCTION(0x08B03A0Cu, func_08B03A0C, Word, (Game &game, Ptr<Object_08B03A0C> self, u32 index)) {
    return clear_entry_flag_and_list(game, self->entry_list, index);
}

GT_FUNCTION(0x08B03A14u, func_08B03A14, Word, (Game &game, Ptr<Object_08B03A14> self, u32 index)) {
    return set_entry_flag_and_unlist(game, self->entry_list, index);
}

GT_FUNCTION(0x08B03A1Cu, func_08B03A1C, Void, (Game &game, Ptr<Object_0887ACD0_1> self, u32 value)) {
    append_value_to_queue(game, self->body_simulation, value);
}

GT_FUNCTION(0x08B03A24u, func_08B03A24, Word, (Game &game, Ptr<Object_08B03A24> self, u32 value)) {
    return remove_value_from_queue(game, self->queue, value);
}

// func_08B03A2C(this, v): the byte +0xC4 of the object +0x0 = v.
GT_FUNCTION(0x08B03A2Cu, func_08B03A2C, Void, (Game &game, Ptr<Object_0887ACD0_1> self, u32 byte_value)) {
    put8(game, self->body_simulation + 196u, byte_value & 255u);
}

GT_FUNCTION(0x08B03A38u, func_08B03A38, Word, (Game &game, Ptr<Object_08B03A38> self, Ptr<Object_08B01680_1> value)) {
    return add_object_and_notify(game, self->object_list, value);
}

GT_FUNCTION(0x08B03A40u, func_08B03A40, Void, (Game &game, Ptr<Object_088A386C_1> self, u32 value)) {
    remove_value_from_list(game, self->list, value);
}

// get_element_3(holder **h, i) -> &(**h)[i] (stride 0xF0).
GT_FUNCTION(0x08B03BB4u, get_element_3, Word, (Game &game, Ptr<Object_08B03BB4> self, u32 index)) {
    return self->f0->f0 + index * 0xF0u;
}

} // namespace gt::game
