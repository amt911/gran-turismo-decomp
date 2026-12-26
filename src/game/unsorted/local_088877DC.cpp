// Functions that share the helpers of this file.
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

GT_FUNCTION(0x088877DCu, func_088877DC, Void, (Game &game, u32 container, u32 table_owner, u32 source)) {
    u32 answer = 0u;
    Frame frame(game, 0x70u);
    u32 count = 0u;      // s6
    bool sized = false;  // the source named a non-empty record table
    if (source != 0u) {
        const u32 table = word(game, table_owner + 4u);
        const s32 records = (static_cast<s32>(word(game, table + 0x24u)) - static_cast<s32>(word(game, table + 0x20u))) >> 4;
        if (records != 0) {
            count = call_pointer(game, word(game, word(game, source) + 8u), {source}).v0;
            put(game, frame.at(0u), 0u);  // the temporary pair 0x08BA82A8 fills in and 0x088875CC releases
            put(game, frame.at(4u), 0u);
            const s32 available =
                (static_cast<s32>(word(game, container + 0xCu)) - static_cast<s32>(word(game, container + 8u))) >> 3;
            if (static_cast<u32>(count) < static_cast<u32>(available)) {
                // Room enough: keep the first `count` elements and destroy the rest in place.
                func_08BA7B0C(game, container + 8u, word(game, container + 8u) + count * 8u, word(game, container + 0xCu));
            } else {
                // Not enough: 0x08BA82A8 rebuilds the array, leaving its old pair at the frame for 0x088875CC.
                func_08BA82A8(game, container + 8u, word(game, container + 0xCu), count - static_cast<u32>(available), frame.at(0u));
            }
            func_088875CC(game, frame.at(0u));
            sized = true;
        }
    }
    if (!sized) {
        // No source or no records: destroy every element and drop the "once" object.
        func_08BA7B0C(game, container + 8u, word(game, container + 8u), word(game, container + 0xCu));
        const u32 block = word(game, container + 0x1Cu);
        put(game, container + 0x18u, 0u);
        put(game, container + 0x1Cu, 0u);
        own_release_block(game, block);
        return;
    }

    // Every element still holding a pointer is dropped (its control block released), while the source is asked about
    // each index for its side effects.
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 first = source_at(game, source, 0x1Cu, index);
            const u32 second = source_at(game, source, 0x20u, index);
            const u32 element = word(game, container + 8u) + index * 8u;
            if (word(game, element) == 0u) continue;
            // The element is dropped when the source has no first / second answer for it, else when the first answer's
            // own slot 0x24 says so.
            bool drop = true;
            if (second != 0u && first != 0u) {
                if (call_pointer(game, word(game, word(game, first) + 0x24u), {first}).v0 == 0u) drop = false;
            }
            const u32 block = word(game, element + 4u);
            if (!drop) continue;
            put(game, element, 0u);
            put(game, element + 4u, 0u);
            own_release_block(game, block);
        }
    }
    // The second walk: which elements still hold a pointer (s4), and whether the source has elements at all (s5).
    bool no_pointers = true;
    bool source_has_elements = true;
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            if (word(game, word(game, container + 8u) + index * 8u) != 0u) no_pointers = false;
            const u32 first = source_at(game, source, 0x1Cu, index);
            const u32 second = source_at(game, source, 0x20u, index);
            if (second != 0u && first != 0u) source_has_elements = false;
        }
    }

    // The "once" object: dropped when nothing uses it any more, rebuilt through the maker when the source has
    // elements, and always told about the source.
    u32 once = word(game, container + 0x18u);
    if (once != 0u && no_pointers) {
        const u32 block = word(game, container + 0x1Cu);
        put(game, container + 0x18u, 0u);
        put(game, container + 0x1Cu, 0u);
        own_release_block(game, block);
        once = 0u;
    }
    if (!source_has_elements) {
        if (once == 0u) {
            const u32 maker = word(game, container + 0x20u);
            call_pointer(game, word(game, word(game, maker) + 8u), {frame.at(0x10u), maker, word(game, table_owner + 4u)});
            put(game, container + 0x18u, word(game, frame.at(0x10u)));
            {
                u32 slot = container + 0x1Cu;
                u32 new_block = word(game, frame.at(0x14u));
                const u32 old = word(game, slot);
                  // v0 on the way out when both blocks are the same (null) one
                if (new_block != old) {
                    if (new_block != 0u) count_up(game, new_block + 4u);
                    if (old != 0u) own_release_block(game, old);
                    put(game, slot, new_block);
                }
                own_release_block(game, new_block);
            }
            once = word(game, container + 0x18u);
        }
        if (once != 0u)
            call_pointer(game, word(game, word(game, once) + 8u), {once, table_owner, source});
    }

    // Every element: the source's per-index answers, then a rebuilt element (through the factory, when the record
    // index is in range) handed the source's values.
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 element = word(game, container + 8u) + index * 8u;
            const u32 first = source_at(game, source, 0x1Cu, index);
            const u32 second = source_at(game, source, 0x20u, index);
            const u32 third = source_at(game, source, 0x24u, index);
            const u32 entity = source_at(game, source, 0x18u, index);
            s32 record_index = -1;
            if (entity != 0u)
                record_index = static_cast<s32>(call_pointer(game, word(game, word(game, entity) + 8u), {entity}).v0);
            if (first == 0u || second == 0u) continue;
            if (word(game, element) == 0u) {
                if (record_index < 0) continue;
                const u32 table = word(game, table_owner + 4u);
                const s32 records =
                    (static_cast<s32>(word(game, table + 0x24u)) - static_cast<s32>(word(game, table + 0x20u))) >> 4;
                answer = record_index < records ? 1u : 0u;   // the slt, v0 on the way out of the last turn
                if (answer == 0u) continue;
                const u32 record = word(game, table + 0x20u) + static_cast<u32>(record_index) * 16u;
                const u32 factory = word(game, container + 0x14u);
                call_pointer(game, word(game, word(game, factory) + 8u), {frame.at(8u), factory, second, record, table + 0x10u});
                put(game, element, word(game, frame.at(8u)));
                {
                    u32 slot = element + 4u;
                    u32 new_block = word(game, frame.at(0xCu));
                    const u32 old = word(game, slot);
                      // v0 on the way out when both blocks are the same (null) one
                    if (new_block != old) {
                        if (new_block != 0u) count_up(game, new_block + 4u);
                        if (old != 0u) own_release_block(game, old);
                        put(game, slot, new_block);
                    }
                    own_release_block(game, new_block);
                }
            }
            const u32 pointer = word(game, element);
            if (pointer != 0u && word(game, container + 0x18u) != 0u)
                call_pointer(game, word(game, word(game, pointer) + 0x1Cu), {pointer, table_owner, second, third});
        }
    }
}

} // namespace gt::game
