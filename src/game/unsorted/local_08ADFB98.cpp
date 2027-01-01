// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The stack array with room for one word per entry of the list (the count is at 0x08D4069C), rounded to 16 bytes.
static u32 alloc_entry_list(Game &game, VariableFrame &list) {
    return list.alloca_bytes(g_entry_capacity * 4u, 0xFu, 4u);
}

} // namespace

// Lists entries through 0x08ADE2B4 (mode 1) into a stack array and passes it to 0x08ADF794 with the value and the float.
GT_FUNCTION(0x08ADFB98u, stop_unflagged_entries, Void, (Game &game, u32 value, float amount)) {
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{30u, 0x18u}, {31u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    const SavedFloats floats(game, frame, 0x20u, 1u);
    call_enter_hook(game);
    VariableFrame list(game, 0u);
    const Ptr<u32> entries = alloc_entry_list(game, list);
    const u32 count = collect_unflagged_nodes(game, entries, 1u);
    call_leave_hook(game);
    stop_listed_entries(game, entries, count, value, amount);
}

// Sets the level of every entry matching the key: the level is clamped to +-0x80, converted by 0x08ADFC5C and applied over the duration.
GT_FUNCTION(0x08AE10E8u, set_levels_by_key, Void, (Game &game, u32 key, u32 requested_level, float duration)) {
    s32 level = signed_of(requested_level);
    GT_FRAME(0x40u);
    const SavedAndReloaded saved(game, frame, {{30u, 0x1Cu}, {31u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const SavedFloats floats(game, frame, 0x30u, 1u);
    call_enter_hook(game);
    VariableFrame list(game, 0u);
    const Ptr<u32> entries = alloc_entry_list(game, list);
    const u32 count = collect_matching_nodes(game, entries, key, 0u);
    call_leave_hook(game);
    if (level < -0x80) {
        level = -0x80;
    } else if (level > 0x80) {
        level = 0x80;
    }
    const u32 converted = func_08ADFC5C(game, static_cast<u32>(level));
    set_levels_over_time(game, entries, signed_of(count), converted, duration);
}

// Sets the two levels (clamped to [-0x1000, 0x1000]) of a category (< 0x20) and, when they change, calls 0x08ADDF88 on every
// listed object of that category. A bad category is reported when the debug flag is set.
GT_FUNCTION(0x08AE22E8u, set_category_levels, Void, (Game &game, u32 category, u32 first_level, u32 second_level)) {
    s32 first = signed_of(first_level);
    s32 second = signed_of(second_level);
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{30u, 0x1Cu}, {18u, 0x18u}, {31u, 0x20u}, {17u, 0x14u}, {16u, 0x10u}});
    if (category >= 0x20u) {
        if ((g_log_flags->flags & 1u) != 0u) log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0xCF5u, text_08C9140C, category);
        return;
    }
    first = first < -0x1000 ? -0x1000 : (first < 0x1000 ? first : 0x1000);
    second = second < -0x1000 ? -0x1000 : (second < 0x1000 ? second : 0x1000);
    const Ptr<Object_08AE22E8_settings> settings = pointer_cast<Object_08AE22E8_settings>(&g_settings_pool);
    if (settings->categories[category].f0 == static_cast<u32>(first) && settings->categories[category].f4 == static_cast<u32>(second)) return;
    settings->categories[category].f4 = static_cast<u32>(second);
    settings->categories[category].f0 = static_cast<u32>(first);
    call_enter_hook(game);
    VariableFrame list(game, 0u);
    const Ptr<u32> objects = list.alloca_bytes(settings->f28 * 4u, 0xFu, 4u);
    const s32 count = signed_of(copy_chain_to_array_2(game, objects));
    call_leave_hook(game);
    if (count <= 0) return;
    Ptr<u32> slot = objects;
    s32 remaining = count;
    do {
        const Ptr<Object_08ADDF88> object = *slot;
        --remaining;
        ++slot;
        if (static_cast<u32>(object->mode) == category) store_scaled_sine_values(game, object, 1u);
    } while (remaining != 0);
}

// Partial sort of the 8-byte pairs: heaps [first, middle), swaps into it every later pair up to last that orders before the top,
// then sorts the heap with 0x08C3E450. 0x08C3E380 sifts one pair down; the first sift gets the incoming fourth register.
GT_FUNCTION(0x08C3E4E8u, partial_sort_wide_keys, Void, (Game &game, Ptr<Object_08AD6A00> first, Ptr<Object_08AD6A00_1> middle, Ptr<Object_08AD6A00> last)) {
    const u32 spare = later_argument(game, 3);
    {
        GT_FRAME(0x30u);
        const Saved saved(game, frame, {{16u, 0u}});
        const s32 bytes = signed_of(middle - first);
        const u32 count = static_cast<u32>(bytes >> 3);
        if (bytes >= 16) {
            const s32 last_parent = static_cast<s32>(count - 2u) / 2;
            Ptr<Object_08C3E4E8_cursor> cursor = first + static_cast<u32>(last_parent) * 8u;
            for (s32 index = last_parent; index >= 0; --index) {
                const u32 low = cursor->f0;
                const u32 high = cursor->f4;
                sift_down_heap_wide_key(game, first, static_cast<u32>(index), count, spare, low, high);
                --cursor;
            }
        }
        for (Ptr<Object_08AD6A00_1> cursor = middle; cursor < last; ++cursor) {
            const s32 high = signed_of(cursor->f4);
            const s32 top_high = signed_of(first->key_high);
            if (top_high < high || (high == top_high && first->key_low < cursor->f0)) {
                const u32 top_low = first->key_low;
                const u32 top_word = first->key_high;
                const u32 low = cursor->f0;
                const u32 value_high = cursor->f4;
                cursor->f0 = top_low;
                cursor->f4 = top_word;
                sift_down_heap_wide_key(game, first, 0u, count, static_cast<u32>(high), low, value_high);
            }
        }
    }
    sort_heap_wide_key(game, first, middle);
}

} // namespace gt::game
