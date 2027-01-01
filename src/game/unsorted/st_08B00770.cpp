// Structured rewrites of functions from 08B00770 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tests the objects of request (+0x38) against self, places them for each entry of self's table (+0xD8) and clips the request's node list.
// Arguments: self, request, a value handed to the callees, and a byte flag that limits the search by self+0xD0. v0 = 1 when something was placed.
GT_FUNCTION(0x08B00770u, collide_with_listed_objects, Word, (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_08AFD994_1> request, u32 owner, u32 flag_word)) {
    Frame frame(game, 0x380u);
    const u32 flag = flag_word & 0xFFu;
    const u32 flags = self->flags;
    if ((flags & 0x2000u) == 0u) {
        return 0u;
    }
    const Ptr<Object_089AFA10_2> list = request + 0x38u;
    const u32 count = static_cast<u32>(signed_of(list->end - list->begin) >> 2);
    const u32 start = (flags & 0x201u) != 0u ? 1u : 0u;
    u32 limit = 0xFFFFFFFFu;
    if (flag != 0u) {
        limit = self->collision_limit;
        if (signed_of(limit) < 0) {
            return 0u;
        }
    }
    if (signed_of(start) >= signed_of(count)) {
        return 0u;
    }

    const Ptr<Object_08BAE2B0> base = address_of(self->position);
    u32 hits = 0u;
    for (u32 which = start; which != count; ++which) {
        const u32 object = word(game, list->begin + which * 4u);
        const float radius = self->collision_shape->reach;
        if (call_virtual(game, object, 0x10u, {object, base, limit}, {radius}).v0 != 0u) hits |= 1u << (which & 31u);
    }
    if (hits == 0u) {
        return 0u;
    }

    const u32 slots = frame.at(0xA0u);
    const u32 first_key = 0xFFFFFFFFu - start;
    u32 key = first_key;
    for (u32 which = start; which != count; ++which, --key) {
        if ((hits & (1u << (which & 31u))) == 0u) continue;
        const Ptr<u16> made = find_tagged_list_node_by_key(game, request, owner, key);
        put(game, slots + which * 4u, made);
        if (made == 0u) continue;
        *made &= ~1u;
        clear_chain_flags(game, pointer_cast<Object_08B01154>(made), request);
    }

    u32 any = 0u;
    const u32 entries = self->collision_shape->element_count;
    const u32 table_a = frame.at(0x120u);
    const u32 table_b = frame.at(0x200u);
    const u32 hit_point = frame.at(0x60u);
    const u32 node_point = frame.at(0x80u);
    const u32 span_out = frame.at(0x34u);
    for (u32 outer = 0u; outer != entries; ++outer) {
        transform_block_vertices(game, self, table_a, outer, self + 0x10u, self + 0x2Cu);
        const s32 units = signed_of(func_08B00764(game, self, table_b, outer));
        u32 left = first_key;
        for (u32 which = start; which != count; ++which, --left) {
            if ((hits & (1u << (which & 31u))) == 0u) continue;
            const Ptr<Object_08B00770_slot> slot = slots + which * 4u;
            const Ptr<Object_08B00770_listed> listed = slot->f0;
            const u32 object = word(game, list->begin + which * 4u);
            s32 index = -1;
            if (listed != 0u) index = listed->index;

            u32 processed = 0u;
            for (s32 part = 0; part < units; ++part) {
                const u32 first = func_08C45D94(game, table_a + part * 16u);
                const Ptr<Vector4> second = func_08C45D94(game, table_b + part * 16u);
                if (signed_of(call_virtual(game, object, 0xCu, {object, hit_point, first, second, limit}).v0) < 0) continue;
                const u64 span = func_08BAC270(game, second, base);
                const Ptr<float> span_low = static_cast<u32>(span);
                const Ptr<float> span_high = static_cast<u32>(span >> 32);
                put(game, frame.at(0x2E0u), span_low);
                put(game, frame.at(0x2E4u), span_high);
                put(game, frame.at(0x20u), span_low);
                put(game, frame.at(0x24u), span_high);
                subtract_vectors(game, span_out, span_low, span_high);
                const u32 x = word(game, hit_point);
                const u32 y = word(game, hit_point + 4u);
                const u32 z = word(game, hit_point + 8u);
                put(game, frame.at(0x28u), x);
                put(game, frame.at(0x2Cu), y);
                put(game, frame.at(0x30u), z);
                // The stack arguments of the call below.
                put(game, frame.at(0x0Cu), frame.at(0x28u));
                put(game, frame.at(0x14u), hit_point);
                put(game, frame.at(0x00u), 0u);
                put(game, frame.at(0x04u), 0u);
                put(game, frame.at(0x08u), second);
                const Ptr<Object_08B011F0_result> made = set_keyed_element_vectors(game, request, pointer_cast<Object_08B01D1C_1>(slot), 0u, owner, outer, static_cast<u32>(part), span_out, left);
                if (made == 0u) {
                    return any;
                }
                const Ptr<Vector4> direction = func_08C45D9C(game, second);
                const float angle = func_08C46364(game, hit_point, direction);
                processed |= 1u << (part & 31);
                made->angle = -angle;
                any = 1u;
                const Ptr<Object_088A82F8_2> table = self->collision_shape;
                const float middle_y = (table->y_coordinate + float_at(game, hit_point + 0x14u)) * 0.5f;
                const float middle_x = (table->x_coordinate + float_at(game, hit_point + 0x10u)) * 0.5f;
                made->f24 = middle_y;
                made->f28 = middle_x;
                made->f2C = psp_mul(self->collision_shape->z_coordinate, float_at(game, hit_point + 0x18u));
                const Ptr<Object_08B00770_listed> target = slot->f0;
                target->flags |= 1u;
            }
            if (index < 0) continue;

            // The request's list of 0x54-byte nodes, linked by the index at +0x52. A list iterator is laid out on the stack.
            const Ptr<Object_089AFA10_2> link = address_of(request->node_array);
            const u32 stale = word(game, frame.at(0x40u));
            Ptr<Object_08B011F0_result> node = link->begin + static_cast<u32>(index) * 0x54u;
            put(game, hit_point, stale);
            put(game, frame.at(0x4Cu), 0u);
            put(game, frame.at(0x48u), node);
            put(game, frame.at(0x44u), link);
            put(game, frame.at(0x50u), stale);
            put(game, frame.at(0x54u), link);
            put(game, frame.at(0x58u), node);
            put(game, frame.at(0x5Cu), 0u);
            put(game, frame.at(0x64u), link);
            put(game, frame.at(0x68u), node);
            put(game, frame.at(0x6Cu), 0u);
            while (node != 0u) {
                const u32 part = node->part;
                if (signed_of(outer) == s8(node->outer) && (processed & (1u << (part & 31u))) == 0u) {
                    const Ptr<Vector4> shape = func_08C45DA4(game, table_b + part * 16u);
                    const Ptr<Vector4> sized = func_08C467D4(game, shape);
                    if (signed_of(call_virtual(game, object, 0xCu, {object, node_point, base, sized, limit}).v0) >= 0) {
                        node->f51 = 1u;
                        const float angle = func_08C46364(game, node_point, shape);
                        any = 1u;
                        node->angle = -angle;
                        const u64 span = func_08BAC270(game, sized, base);
                        const Ptr<float> span_low = static_cast<u32>(span);
                        const Ptr<float> span_high = static_cast<u32>(span >> 32);
                        put(game, frame.at(0x2E0u), span_low);
                        put(game, frame.at(0x2E4u), span_high);
                        put(game, frame.at(0x18u), span_low);
                        put(game, frame.at(0x1Cu), span_high);
                        subtract_vectors(game, address_of(node->span), span_low, span_high);
                        const u32 y = word(game, node_point + 4u);
                        const u32 z = word(game, node_point + 8u);
                        const u32 x = word(game, node_point);
                        put(game, frame.at(0x10u), node_point);
                        node->x = x;
                        node->y = y;
                        node->z = z;
                        const Ptr<Object_08B00770_listed> target = slot->f0;
                        target->flags |= 1u;
                    }
                }
                const s32 next = node->f52;
                if (next < 0) break;
                node = link->begin + static_cast<u32>(next) * 0x54u;
            }
        }
    }

    for (u32 which = start; which != count; ++which) {
        if ((hits & (1u << (which & 31u))) == 0u) continue;
        const Ptr<u16> object = word(game, slots + which * 4u);
        if (object != 0u && (*object & 1u) != 0u) remove_unflagged_chain_nodes(game, pointer_cast<Object_08B012D8>(object), request);
    }
    return any;
}

// Records the 0x54-byte element `node` (index in self's table at +0x74, -1 for null) as the latest one of the record at self+0x6C
// (first at +2 when it was empty), links the previous index into node+0x52 and counts it at record+4. v0 = the new count.
GT_FUNCTION(0x08B014BCu, append_to_list, Void, (Game &game, Ptr<Object_08AFD994_1> self, Ptr<Object_08B014BC_1> node)) {
    const Ptr<Object_08C46CB0_1> record = self + 0x6Cu;
    put16(game, node + 0x52u, u16(record->next));
    s32 index = -1;
    if (node != 0u) {
        const u32 table = word(game, word(game, self + 0x74u));
        // Exact division by 0x54: shift by 2, then multiply by the inverse of 21.
        const u32 words = static_cast<u32>(signed_of(node - table) >> 2);
        index = static_cast<s16>(words * 0x3CF3CF3Du);
    }
    if (record->next == -1) record->index = static_cast<u32>(index);
    const u32 count = record->count + 1u;
    record->next = static_cast<u32>(index);
    record->count = count;
}

// Appends `value` to the vector at self+0xA8 (end +4, limit +8), growing it through 0x08C475C8 when full, then calls the value's
// virtual function at +8 with self.
GT_FUNCTION(0x08B01680u, add_object_and_notify, Word, (Game &game, Ptr<Object_08B01680> self, Ptr<Object_08B01680_1> value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089AFA10_2> vector = address_of(self->vector);
    GT_LOCAL(u32, slot, 0u);
    Ptr<Object_08C46F94_1> end = vector->end;
    const u32 limit = vector->capacity;
    slot = value;
    if (end == limit) {
        insert_word_value(game, vector, end, address_of(slot));
    } else {
        if (end != 0u) {
            end->f0 = value;
            end = vector->end;
        }
        vector->end = end + 4u;
    }
    const u32 object = slot;
    return call_virtual(game, object, 8u, {object, self}).v0;
}

// Returns the 16-byte entry of `entries` with the smallest float at +4 (the first on ties); the count is bits 8-11 of entries+0x1FC.
GT_FUNCTION(0x08B03124u, find_lowest_entry, Word, (Game &game, Ptr<Object_08B03124> entries)) {
    const Ptr<Object_08B03124> end = entries + bit_field(entries->packed_counts, 8u, 4u) * 16u;
    Ptr<Object_08B03124> best = entries;
    for (u32 entry = entries; entry != end; entry += 16u) {
        const float lowest = best->distance;
        if (float_at(game, entry + 4u) < lowest) best = entry;
    }
    return best;
}

// Address of element `index` (0xF0 bytes each) of the table that object->+0 points to.
GT_FUNCTION(0x08B03B98u, get_element_2, Word, (Game &game, Ptr<Object_08B03B98> self, u32 index)) {
    const Ptr<Object_08B03B98_holder> holder = self->holder;
    return holder->f0 + index * 0xF0u;
}

// Takes the object 0x08B03BB4 returns for self: if its flags (+0xE2) have bit 14, clears bit 14 of its 6-byte entry (+0xEA)
// in self's table (+0x7C); always clears bit 2 of the flags. v0 = the new flags.
GT_FUNCTION(0x08B03C78u, clear_element_flags, Void, (Game &game, Ptr<Object_088A386C_1> self, u32 a1)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B03C78_object> object = get_element_3(game, pointer_cast<Object_08B03BB4>(self), a1);
    if ((object->fE2 & 0x4000u) != 0u) {
        const Ptr<Object_08AFD994_1> owner = self->list;
        const s32 index = object->index;
        const Ptr<Object_08B03C78_entry> entry = owner->node_array.f1C + static_cast<u32>(index) * 6u;
        entry->flags &= ~0x4000u;
    }
    const u32 flags = object->fE2 & ~4u;
    object->fE2 = flags;
}

// Calls 0x08B556C0 on the two 16-byte entries named by each byte pair at self+0x1C0; the number of pairs is bits 25-29 of
// self+0x1FC, read again after every call.
GT_FUNCTION(0x08B05370u, draw_line_pairs, Void, (Game &game, Ptr<Object_08B05370> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B05370_pair> pair = address_of(self->pairs);
    for (s32 done = 0; done < signed_of(bit_field(self->flags, 25u, 5u)); ++done, ++pair) {
        const u32 first = pair->first_index;
        const u32 second = pair->second_index;
        render::draw_line(game, self + first * 16u, self + second * 16u);
    }
}

// Calls 0x08B05444 on each element of a chain in the table at self+0x24 (0xF0 bytes each, next index at +0xE8), starting at
// the index in self+0x1C.
GT_FUNCTION(0x08B05500u, draw_element_chain, Word, (Game &game, Ptr<Object_08B05500> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const s32 first_index = self->first_index;
    const Ptr<Object_08B05500_table> table = self->table;
    Ptr<Object_08AFD524> element = 0u;
    if (first_index >= 0) element = self->table->elements + static_cast<u32>(first_index) * 0xF0u;
    Ptr<Object_08AFD524> result = local_0;  // what v0 holds when the chain is empty
    while (element != 0u) {
        draw_element_lines(game, element);
        const s32 next = element->next_index;
        result = static_cast<u32>(next);
        if (next < 0) break;
        const Ptr<Object_08AFD524> elements = table->elements;
        result = elements;
        element = elements + static_cast<u32>(next) * 0xF0u;
    }
    return result;
}

// Calls every handler that is set in the 16-entry table of 8 bytes at object+0x20 (function at +0xC, its argument at +0x10).
GT_FUNCTION(0x08B084F0u, call_all_handlers, Void, (Game &game, Ptr<Object_08B08450> object)) {
    GT_FRAME(0x10u);
    u32 entry = object + 0x20u;
    for (u32 i = 0u; i != 16u; ++i, entry += 8u) {
        const u32 handler = word(game, entry + 0xCu);
        if (handler != 0u) call_pointer(game, handler, {word(game, entry + 0x10u)});
    }
}

// When `value` is non-zero, goes on into 0x08B088F0 with the word at holder+0 and the value.
GT_FUNCTION(0x08B089BCu, func_08B089BC, Void, (Game &game, Ptr<Object_08B089BC> holder, Ptr<Object_08B088F0_1> value)) {
    if (value == 0u) return;
    copy_192_byte_block(game, holder->destination, value);
}

// Word +0x40 of the object's table (at object+0) when the byte flag is set, else 0.
GT_FUNCTION(0x08B08A3Cu, get_table_word_if_flagged, Word, (Game &game, Ptr<Object_08B08A3C> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    u32 value = 0u;
    if (flag != 0u) value = object->table->f40;
    return value;
}

// memset of the second argument's block with zero; the length is the third argument, passed through.
GT_FUNCTION(0x08B08AACu, func_08B08AAC, Word, (Game &game, u32, Ptr<u8> dest, u32 count)) {
    return gt_libc_memset(game, dest, 0u, count);
}

} // namespace gt::game
