// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 drop_count(Game &game, u32 at) {
    const u32 old = word(game, at);
    put(game, at, old - 1u);
    return old;
}

void own_release_block(Game &game, u32 block) {
    if (block == 0u) return;
    if (drop_count(game, block + 4u) != 1u) return;
    call_pointer(game, word(game, word(game, block) + 8u), {block});
    if (drop_count(game, block + 8u) != 1u) return;
    call_pointer(game, word(game, word(game, block) + 0xCu), {block});
}

u32 source_at(Game &game, u32 source, u32 offset, u32 index) {
    return call_pointer(game, word(game, word(game, source) + offset), {source, index}).v0;
}

} // namespace

GT_FUNCTION(0x088877DCu, sync_elements_with_source, Void, (Game &game, Ptr<Object_088870B8> container, Ptr<Object_088877DC_1> table_owner, Ptr<Object_088877DC_2> source)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32[2], local_8, 8u);
    u32 count = 0u;      // s6
    bool sized = false;  // the source named a non-empty record table
    if (source != 0u) {
        const Ptr<Object_088877DC_table> table = table_owner->table;
        const s32 records = (static_cast<s32>(table->end) - static_cast<s32>(table->begin)) >> 4;
        if (records != 0) {
            count = call_pointer(game, source->method_table->f8, {source}).v0;
            put(game, frame.at(0u), 0u);  // the temporary pair 0x08BA82A8 fills in and 0x088875CC releases
            put(game, frame.at(4u), 0u);
            const s32 available =
                (static_cast<s32>(container->element_list.end) - static_cast<s32>(container->element_list.begin)) >> 3;
            if (static_cast<u32>(count) < static_cast<u32>(available)) {
                // Room enough: keep the first `count` elements and destroy the rest in place.
                erase_ref_counted_range(game, address_of(container->element_list), container->element_list.begin + count * 8u, pointer_cast<Object_08BA7B0C_2>(container->element_list.end));
            } else {
                // Not enough: 0x08BA82A8 rebuilds the array, leaving its old pair at the frame for 0x088875CC.
                insert_vector_copies(game, address_of(container->element_list), pointer_cast<Object_08BA7B0C_2>(container->element_list.end), count - static_cast<u32>(available), frame.at(0u));
            }
            release_object_and_block(game, frame.at(0u));
            sized = true;
        }
    }
    if (!sized) {
        // No source or no records: destroy every element and drop the "once" object.
        erase_ref_counted_range(game, address_of(container->element_list), pointer_cast<Object_08BA7AC8>(container->element_list.begin), pointer_cast<Object_08BA7B0C_2>(container->element_list.end));
        const Ptr<Object_088877DC_block> block = container->child_block.f0;
        container->f18 = 0u;
        container->child_block.f0 = 0u;
        own_release_block(game, block);
        return;
    }

    // Every element still holding a pointer is dropped (its control block released), while the source is asked about
    // each index for its side effects.
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const Ptr<Object_088877DC_first> first = source_at(game, source, 0x1Cu, index);
            const u32 second = source_at(game, source, 0x20u, index);
            const Ptr<Object_08BA7AC8> element = container->element_list.begin + index * 8u;
            if (element->f0 == 0u) continue;
            // The element is dropped when the source has no first / second answer for it, else when the first answer's
            // own slot 0x24 says so.
            bool drop = true;
            if (second != 0u && first != 0u) {
                if (call_pointer(game, first->method_table->f24, {first}).v0 == 0u) drop = false;
            }
            const Ptr<Object_088877DC_block> block = element->slot.f0;
            if (!drop) continue;
            element->f0 = 0u;
            element->slot.f0 = 0u;
            own_release_block(game, block);
        }
    }
    // The second walk: which elements still hold a pointer (s4), and whether the source has elements at all (s5).
    bool no_pointers = true;
    bool source_has_elements = true;
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            if (container->element_list.begin[index].f0 != 0u) no_pointers = false;
            const u32 first = source_at(game, source, 0x1Cu, index);
            const u32 second = source_at(game, source, 0x20u, index);
            if (second != 0u && first != 0u) source_has_elements = false;
        }
    }

    // The "once" object: dropped when nothing uses it any more, rebuilt through the maker when the source has
    // elements, and always told about the source.
    Ptr<Object_088877DC_once> once = container->f18;
    if (once != 0u && no_pointers) {
        const Ptr<Object_088877DC_block> block = container->child_block.f0;
        container->f18 = 0u;
        container->child_block.f0 = 0u;
        own_release_block(game, block);
        once = 0u;
    }
    if (!source_has_elements) {
        if (once == 0u) {
            const Ptr<Object_0888832C_2> maker = container->maker;
            call_pointer(game, maker->method_table->f8, {frame.at(0x10u), maker, table_owner->table});
            container->f18 = word(game, frame.at(0x10u));
            {
                Ptr<Object_088877DC_slot> slot = address_of(container->child_block);
                Ptr<Object_088877DC_block> new_block = word(game, frame.at(0x14u));
                const Ptr<Object_088877DC_block> old = slot->f0;
                // v0 on the way out when both blocks are the same (null) one
                if (new_block != old) {
                    if (new_block != 0u) count_up(game, new_block + 4u);
                    if (old != 0u) own_release_block(game, old);
                    slot->f0 = new_block;
                }
                own_release_block(game, new_block);
            }
            once = container->f18;
        }
        if (once != 0u)
            call_pointer(game, once->method_table->f8, {once, table_owner, source});
    }

    // Every element: the source's per-index answers, then a rebuilt element (through the factory, when the record
    // index is in range) handed the source's values.
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const Ptr<Object_08BA7AC8> element = container->element_list.begin + index * 8u;
            const u32 first = source_at(game, source, 0x1Cu, index);
            const u32 second = source_at(game, source, 0x20u, index);
            const u32 third = source_at(game, source, 0x24u, index);
            const Ptr<Object_088877DC_entity> entity = source_at(game, source, 0x18u, index);
            s32 record_index = -1;
            if (entity != 0u)
                record_index = static_cast<s32>(call_pointer(game, entity->method_table->f8, {entity}).v0);
            if (first == 0u || second == 0u) continue;
            if (element->f0 == 0u) {
                if (record_index < 0) continue;
                const Ptr<Object_088877DC_table> table = table_owner->table;
                const s32 records =
                    (static_cast<s32>(table->end) - static_cast<s32>(table->begin)) >> 4;
                const u32 answer = record_index < records ? 1u : 0u;   // the slt, v0 on the way out of the last turn
                if (answer == 0u) continue;
                const u32 record = table->begin + static_cast<u32>(record_index) * 16u;
                const Ptr<Object_0888832C_1> factory = container->factory;
                call_pointer(game, factory->method_table->f8, {address_of(local_8[0]), factory, second, record, table + 0x10u});
                element->f0 = local_8[0];
                {
                    Ptr<Object_088877DC_slot_v2> slot = address_of(element->slot);
                    Ptr<Object_088877DC_block> new_block = local_8[1];
                    const Ptr<Object_088877DC_block> old = slot->f0;
                    // v0 on the way out when both blocks are the same (null) one
                    if (new_block != old) {
                        if (new_block != 0u) count_up(game, new_block + 4u);
                        if (old != 0u) own_release_block(game, old);
                        slot->f0 = new_block;
                    }
                    own_release_block(game, new_block);
                }
            }
            const Ptr<Object_088877DC_pointer> pointer = element->f0;
            if (pointer != 0u && container->f18 != 0u)
                call_pointer(game, pointer->method_table->f1C, {pointer, table_owner, second, third});
        }
    }
}

} // namespace gt::game
