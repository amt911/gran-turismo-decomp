// Structured rewrites of functions from 08B38DF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B38DF0 {

using namespace gt::game::structured;

namespace {

// The first active node in the slots after `index` of a four-slot map (values at +0, flags at +0x20), or 0.
static u32 first_active_after_639(Game &game, u32 map, u32 index, u32 count) {
    for (u32 next = index + 1u; next < 4u; ++next) {
        if (signed_of(next) < signed_of(count) && signed_of(next) >= 0 && u8_at(game, map + 0x20u + next) != 0u) {
            const u32 node = word(game, map + next * 4u);
            if (node != 0u) return node;
        }
    }
    return 0u;
}

} // namespace

} // namespace st_08B38DF0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B38DF0;

// Destructor of `object`: releases the members at +0x1C and +0x14 and the counted buffer at +0x10, then runs
// 0x08B64654 on the object.
GT_FUNCTION(0x08B38DF0u, Class_08CDA928_destroy_and_free, Void, (Game &game, Ptr<Object_08B38C00> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = pointer_cast<Object_08B38C00_0>(methods_08CDA928);
        Class_08CDA908_destroy(game, address_of(object->f1C));
        Class_08CDA908_destroy(game, address_of(object->f14));
        const Ptr<Object_08C4F1B4> buffer = object->buffer;
        object->fC = methods_08CDA8F8;
        if (buffer != 0u) {
            const u32 references = buffer->reference_count - 1u;
            buffer->reference_count = references;
            if (references == 0u) call_pointer(game, buffer->method_table->f4, {buffer});
        }
        object->method_table = pointer_cast<Object_08B38C00_0>(methods_08CD9428);
    }
    operator_delete(game, object);
}

// Builds `object` from `source` with 0x08B3DF80(object, source, 2, 1), then runs the hook at 0x08D694F0, if set, with
// (object, source, 1).
GT_FUNCTION(0x08B3A584u, build_object_2_1_with_hook, Word, (Game &game, u32 object, u32 source)) {
    {
        GT_FRAME(0x10u);
        func_08B3DF80(game);
    }
    const u32 hook = g_report_message_hook;
      // the high half of the hook's address
    if (hook != 0u) return call_address(game, hook, {object, source, 1u}).v0;
    return 0x08D70000u;
}

// Initialises `object`: field +0x10 = 1000, the half at +0x28 = -1, the 0x20 bytes at +0x34 and the other fields zeroed.
GT_FUNCTION(0x08B3E280u, init_object_with_1000, Word, (Game &game, Ptr<Object_08B3E280> object)) {
    GT_FRAME(0x10u);
    object->x = 1000u;
    object->f18 = 0u;
    object->f20 = 0u;
    object->f1C = 0u;
    object->f24 = 0u;
    object->voice_group = 0xFFFFu;
    object->voice_id = 0u;
    object->block = 0u;
    object->f8 = 0u;
    object->size = 0u;
    object->f14 = 0u;
    object->f15 = 0u;
    object->f2C = 0u;
    object->f30 = 0u;
    const u32 result = gt_libc_memset(game, address_of(object->f34), 0u, 0x20u);
    object->heap = 0u;
    object->f54 = 0u;
    object->f58 = 0u;
    return result;
}

// Resets `object`: the words at +8 and +0xC become -1, 0x08B3F838 clears the member at +0x12, the rest is zeroed.
GT_FUNCTION(0x08B3E788u, reset_record_3, Word, (Game &game, Ptr<Object_08B3E788> object)) {
    GT_FRAME(0x10u);
    object->fC = 0xFFFFFFFFu;
    object->f8 = 0xFFFFFFFFu;
    object->id = 0u;
    object->f2 = 0u;
    object->f4 = 0u;
    object->f5 = 0u;
    object->f10 = 0u;
    clear_record_words_and_bytes(game, object + 0x12u);
    object->version_low = 0u;
    object->version_high = 0u;
    put(game, object + 0x28u, 0u);
    for (u32 offset = 0x30u; offset <= 0x44u; offset += 4u) put(game, object + offset, 0u);
    return 0u;
}

// Clears the two 0x320-byte blocks of `object` and the two words at +0x640 and +0x644.
GT_FUNCTION(0x08B3E8B4u, clear_both_blocks, Word, (Game &game, Ptr<Object_08B3E8B4> object)) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, address_of(object->first_block), 0u, 0x320u);
    const u32 result = gt_libc_memset(game, address_of(object->second_block), 0u, 0x320u);
    object->throttle_counter = 0u;
    object->f640 = 0u;
    return result;
}

// Copies the first 0x320 bytes of `object` to +0x320, then selection-sorts the 8-byte entries there (count at +0x644,
// all but the last position) so that the largest sign-extended low word comes first.
GT_FUNCTION(0x08B3E908u, sort_entries_descending, Void, (Game &game, Ptr<Object_08B3E908> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B3E908_entries> entries = object + 0x320u;
    for (u32 offset = 0u; offset != 0x320u; offset += 4u) put(game, entries + offset, word(game, object + offset));
    const u32 count = object->entry_count;
    const s32 last = signed_of(count - 1u);
    if (last <= 0) {
        return;
    }
    u32 index = 0u;
    do {
        const Ptr<Object_08B3E908_entries> slot = entries + index * 8u;
        const u32 low = slot->low;
        const u32 high = slot->high;
        u32 position = index;
        u32 best_low = low;
        s32 best_high = signed_of(low) >> 31;
        if (signed_of(index + 1u) < signed_of(count)) {
            for (u32 scan = index + 1u; scan != count; ++scan) {
                const s32 other_high = signed_of(entries[scan].high);
                const u32 other_low = entries[scan].low;
                if (best_high < other_high || (best_high == other_high && best_low < other_low)) {
                    best_low = other_low;
                    best_high = signed_of(other_low) >> 31;
                    position = scan;
                }
            }
        }
        const Ptr<Object_08B3E908_entries> target = entries + position * 8u;
        target->low = low;
        target->high = high;
        slot->low = best_low;
        slot->high = static_cast<u32>(best_high);
        ++index;
    } while (signed_of(index) < last);
}

// Forwards to the handler at object+0xC, if any, with (a1, a2, word at object+0x14); returns the object otherwise.
GT_FUNCTION(0x08B3ED00u, call_primary_handler, Void, (Game &game, Ptr<Object_08B3ED00> object, u32 a1, u32 a2)) {
    const u32 handler = object->handler;
    if (handler != 0u) {
        call_address(game, handler, {a1, a2, object->f14});
    }
}

// Forwards to the handler at object+0x10, if any, with (channel, a2, word at object+0x14); returns the object otherwise.
GT_FUNCTION(0x08B3ED24u, call_channel_handler, Void, (Game &game, Ptr<Object_08B3ED24> object, u32 channel, u32 a2)) {
    const u32 handler = object->handler;
    if (handler != 0u) {
        call_address(game, handler, {channel, a2, object->f14});
    }
}

// Removes `key` from a four-slot map (nodes at +0, keys at +0x10, active bytes at +0x20, count +0x24, used +0x28,
// owner +0x2C): unlinks the node from its neighbours and hands node[0] and then the node to 0x08B2CE7C.
GT_FUNCTION(0x08B3F4D0u, unlink_and_free_map_entry, Void, (Game &game, Ptr<Object_08B3EBF4> map, u32 key)) {
    GT_FRAME(0x10u);
    const u32 count = map->count;
    if (count == 0u) return;
    u32 index = 0u;
    for (;;) {
        const u32 active = map->flags.f0[index];
        u32 seen = active;
        if (active != 0u) {
            seen = map->seen.f0[index];
            if (key == seen) break;
        }
        ++index;
        if (index == count) {
            return;
        }
    }
    const Ptr<Object_08B3F4D0_slot> slot = address_of(map->slots[index]);
    const Ptr<Object_08B3F4D0_node> node = slot->node;
    if (node == 0u) return;
    const u32 payload = node->payload;
    if (payload == 0u) return;

    const u32 used = map->used_count;
    slot->node = 0u;
    map->flags.f0[index] = 0u;
    map->used_count = used - 1u;

    // The nearest active node before the removed one.
    Ptr<Object_08B3F4D0_before> before = 0u;
    for (u32 step = 0u; step != index && before == 0u; ++step) {
        const u32 previous = index - 1u - step;
        if (signed_of(previous) < signed_of(count) && map->flags.f0[previous] != 0u) {
            before = pointer_cast<Object_08B3F4D0_before>(map->slots[previous].node);
        }
    }
    const Ptr<Object_08B3F4D0_after> after = first_active_after_639(game, map, index, count);
    if (before != 0u) {
        if (after != 0u) after->f4 = before;
        before->next = after;
    } else if (after != 0u) {
        after->f4 = 0u;
    }
    free_block_3(game, map->pool, payload);
    const u32 owner = map->pool;
    frame.close();
    free_block_3(game, owner, node);
}

// Compares `left` with `right`: through 0x08B3F964 (16) when 0x08B3F910(left) says so, else as 16 equal bytes.
GT_FUNCTION(0x08B3F9E0u, is_sixteen_byte_key_equal, Word, (Game &game, Ptr<Object_08838DA8_1> left, Ptr<Object_08838DA8_1> right)) {
    GT_FRAME(0x10u);
    if (has_nonzero_key(game, pointer_cast<Object_08B3F7CC>(left)) != 0u) {
        return has_matching_key(game, pointer_cast<Object_08B3F7CC>(left), pointer_cast<Object_08B3F964_1>(right));
    }
    const u32 difference = gt_libc_memcmp(game, left, right, 0x10u);
    return difference == 0u ? 1u : 0u;
}

// When `enabled` (a1) and 0x08B3F910(object) both are nonzero, fills a stack buffer with 0x08B3FA98 and returns
// 0x08B3F964(object, buffer); otherwise returns 0.
GT_FUNCTION(0x08B3FAC4u, is_matching_reset_key, Word, (Game &game, Ptr<Object_08B3F7CC> object, u32 enabled, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    if (enabled == 0u) return 0u;
    GT_LOCAL(Object_08B3F964_1, buffer, 4u);
    if ((result = has_nonzero_key(game, object)) == 0u) return result;
    reset_record_2(game, pointer_cast<Object_08B3F7CC>(&buffer));
    return has_matching_key(game, object, &buffer);
}

// Clears `object` with 0x08B3F838, passes `source` to 0x08B3F7B4, then runs 0x08B3F7A8(object, 2).
GT_FUNCTION(0x08B3FE20u, func_08B3FE20, Word, (Game &game, Ptr<u8> object, u32 source)) {
    {
        GT_FRAME(0x10u);
        clear_record_words_and_bytes(game, object);
        func_08B3F7B4(game, pointer_cast<Object_08B3F7B4>(object), source);
    }
    return func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(object));
}

} // namespace gt::game
