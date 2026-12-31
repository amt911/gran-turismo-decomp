// Structured rewrites of functions from 08ADD6FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADD6FC {

using namespace gt::game::structured;

namespace {

// Stack bytes for one pointer per entry slot (the count at 0x08D4069C), rounded up to 16.
static u32 entry_list_bytes_110(Runtime &rt) {
    return (word(rt, &g_entry_capacity) * 4u + 0xFu) & ~0xFu;
}

} // namespace

} // namespace st_08ADD6FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADD6FC;

// Binary search by name in a table {+0 string base, +4 fallback index, +8 count, +0xC name offsets, +0x10 result}. A match stores its
// index at a2 and returns +0x10; a miss returns 0 and stores the fallback index (when >= 0) at a3 if *a3 is still negative.
GT_FUNCTION(0x08ADD6FCu, find_table_entry_by_name, Word, (Game &game, Ptr<Object_08ADD6FC> object, Ptr<u8> name, Ptr<u32> index_out, Ptr<u32> fallback_out)) {
    GT_FRAME(0x30u);
    const u32 base = object->base;
    if (base == 0u) {
        return 0u;
    }
    s32 last = signed_of(object->count - 1u);
    s32 first = 0;
    if (last >= 0) {
        do {
            const s32 middle = first + ((last - first) >> 1);
            const u32 offset = object->offsets[middle];
            const Ptr<u8> entry_name = offset == 0u ? table_entry_default_text.address : base + offset;
            const s32 order = signed_of(gt_libc_strcmp(game, entry_name, name));
            if (order == 0) {
                *index_out = static_cast<u32>(middle);
                return object->f10;
            }
            if (order > 0) last = middle - 1;
            else first = middle + 1;
        } while (last >= first);
    }
    const s32 fallback = object->fallback;
    if (fallback >= 0 && signed_of(*fallback_out) < 0) *fallback_out = static_cast<u32>(fallback);
    return 0u;
}

// Sets the word +0x2B4 of the object at 0x08D40674 to a0; on a change, when bit 2 of 0x08CDFB3C is set, logs it through
// 0x08AD8464 with one of two strings.
GT_FUNCTION(0x08ADEB40u, set_and_log_state, Void, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    constexpr Ptr<Object_08ADEB40_object> object = pointer_cast<Object_08ADEB40_object>(&g_settings_pool);
    if (object->state == value) {
        return;
    }
    const u32 log_flags = g_log_flags->flags;
    object->state = value;
    if ((log_flags & 4u) == 0u) return;
    const u32 text = value != 0u ? text_08C91034.address : text_08C91048.address;
    print_formatted_message(game, text_08C91038, text, value);
}

// 0x08ADBF4C(a0, a1, &count, a3); on success with count > 0 returns 0x08ADEBA0(1, a0, a1, a2, a3, 0). Otherwise reports the
// failure (when bit 0 of 0x08CDFB3C is set) and returns -2.
GT_FUNCTION(0x08ADF39Cu, post_slot_data_request, Word, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08ADBF4C_2, local_0, 0u);
    if (get_slot_data(game, self, first, &local_0) != 0u) {
        const u32 count = local_0.size;
        if (signed_of(count) > 0) {
            return create_pool_object(game, 1u, self, first, second, third, 0u);
        }
    }
    if ((g_log_flags->flags & 1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x46Fu, text_08C910CC, self, first, second);
    }
    return 0xFFFFFFFEu;
}

// For entry a0: drops the slot it holds (+0x22); when a2 > 0 takes a new one with 0x08ADA488(a1, a2, a3), and lets the
// entry's table (+0x90, +0x1C) give two parameters for 0x08ADA644.
GT_FUNCTION(0x08AE0830u, replace_entry_block, Word, (Game &game, u32 index, u32 first, s32 count, u32 third, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08ADDF88> entry = get_available_entry(game, index, text_08C91198);
    if (entry == 0u) return entry;
    const s32 held = entry->named_entry_id;
    u32 result = static_cast<u32>(held);
    if (held >= 0) {
        release_entry_reference(game, static_cast<u32>(held));
        result = 0xFFFFFFFFu;
        entry->named_entry_id = 0xFFFFFFFFu;
    }
    if (count <= 0) return result;
    const u32 slot = create_block_without_handle(game, first, static_cast<u32>(count), third);
    entry->named_entry_id = slot;
    if (static_cast<s16>(slot) < 0) return slot;
    const u32 callback = entry->callback_table->f1C;
    if (callback == 0u) {
        return 0u;
    }
    call_pointer(game, callback, {entry, address_of(local_0), frame.at(4u)});
    const u32 param_a = local_0;
    const u32 param_b = word(game, frame.at(4u));
    return align_buffer_range(game, static_cast<u32>(entry->named_entry_id), param_a, param_b);
}

// Moves entry a0's level (+0x2A) to a1, clamped to +-0x1000: over f12 time units when positive, else at once. a2 != 0 sets
// the byte +0xE9 to 1.
GT_FUNCTION(0x08AE0EB0u, set_level_over_time, Word, (Game &game, Ptr<Object_08ADDF88> entry, s32 level, u32 mark, float duration)) {
    if (level < -0x1000) level = -0x1000;
    else if (level > 0x1000) level = 0x1000;
    GT_FRAME(0x20u);
    call_enter_hook(game);
    if (0.0f < duration) {
        const u32 current = entry->current_level;
        entry->elapsed = 0.0f;
        entry->target_level = static_cast<u32>(level);
        entry->duration = duration;
        entry->start_level = current;
    } else {
        entry->current_level = static_cast<u32>(level);
        entry->duration = 0.0f;
        entry->elapsed = 0.0f;
        store_scaled_sine_values(game, entry, 0u);
    }
    if (mark != 0u) entry->stage = 1u;
    return call_leave_hook(game);
}

// Calls 0x08AE0EB0(entry, a2, 0; f12) for each of the a1 entry pointers at a0.
GT_FUNCTION(0x08AE0F64u, set_levels_over_time, Void, (Game &game, Ptr<u32> entries, s32 count, u32 level, float duration)) {
    GT_FRAME(0x20u);
    for (s32 i = 0; i < count; ++i) {
        set_level_over_time(game, entries[i], level, 0u, duration);
    }
}

} // namespace gt::game
