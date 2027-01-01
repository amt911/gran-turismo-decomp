// Structured rewrites of functions from 08B50DD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// phase (a0), priority (a1): with priority 0xFFFF, tail-calls 0x08B5BB0C (phase 1) or 0x08B5B714 (phase 0) with 0x08D695B0.
// Otherwise returns 0xFFFF.
GT_FUNCTION(0x08B5209Cu, init_or_flush_static_streams_2, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return initialize_standard_streams_3(game);
    } else if (phase == 0u) {
        return flush_streams_on_last_release_2(game);
    }
    return 0xFFFFu;
}

// Records platform::cpu_suspend_intr's answer at 0x08D6E12C and handles slot slot_number of the list at owner (value) + 0xC: an empty slot calls
// 0x08B6085C(new_entry + 4, 1) and stores new_entry, a filled slot with a non-null new_entry calls the vtable slot +4 of new_entry; then
// platform::cpu_resume_intr(stored answer).
GT_FUNCTION(0x08B5C2F8u, install_slot_entry, Void, (Game &game, Ptr<Object_08B5C2F8> value, Ptr<Object_08B5C2F8_1> new_entry, u32 slot_number)) {
    const Ptr<Object_08B5C2F8> owner = value;
    const Ptr<Object_08B5C2F8_1> handle = new_entry;
    const u32 index = slot_number * 4u;
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    g_08D6E12C = platform::cpu_suspend_intr(game);
    const OnException resume([&] { platform::cpu_resume_intr(game, g_08D6E12C); });
    const Ptr<u32> slot = owner->slot_array + index;
    if (*slot == 0u) {
        func_08B6085C(game, address_of(handle->f4), 1u);
        const Ptr<Object_08B5C2F8_target> target = owner->slot_array + index;
        target->handle = handle;
    } else if (handle != 0u) {
        call_virtual(game, handle, 4u, {handle});
    }
    platform::cpu_resume_intr(game, g_08D6E12C);
}

// Inserts element new_element into the container value at the slot index 0x08B5C2B0(index_key) gives: grows the two arrays when the index is
// past count, retains element, releases the old slot entry, stores element and releases and clears the second array.
GT_FUNCTION(0x08B5D3DCu, install_facet, Void, (Game &game, Ptr<Object_08B5D3DC> value, u32 index_key, Ptr<Object_08B5D3DC_2> new_element)) {
    const OnException nothing_leaves([&] { func_08B6459C(game); });
    const Ptr<Object_08B5D3DC> container = value;
    const u32 temporary = index_key;
    const Ptr<Object_08B5D3DC_2> element = new_element;
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    if (element == 0u) return;
    const u32 index = LocaleId_index_of(game, temporary);
    if (container->facet_count - 1u < index) {
        const u32 new_count = index + 4u;
        const Ptr<Object_08B5D3DC_first> old_first = container->first_table;
        const Ptr<Object_08B5D3DC_first> first = static_cast<u32>(operator_new_array(game, new_count * 4u));
        const OnException cleanup_first([&] { if (first != 0u) operator_delete_array(game, first); });
        u32 old_count = container->facet_count;
        if (old_count != 0u) {
            const Ptr<Object_08B5D3DC_first> source = container->first_table;
            for (u32 i = 0u; i < old_count; ++i) first[i].previous = source[i].previous;
        }
        for (u32 i = old_count; i < new_count; ++i) first[i].previous = 0u;
        const Ptr<Object_08B5D788_result> old_second = container->second_table;
        const Ptr<Object_08B5D788_result> second = static_cast<u32>(operator_new_array(game, new_count * 4u));
        old_count = container->facet_count;
        if (old_count != 0u) {
            const Ptr<Object_08B5D788_result> source = container->second_table;
            for (u32 i = 0u; i < old_count; ++i) second[i].f0 = source[i].f0;
        }
        for (u32 i = old_count; i < new_count; ++i) second[i].f0 = 0u;
        container->facet_count = new_count;
        container->first_table = first;
        container->second_table = second;
        if (old_first != 0u) operator_delete_array(game, old_first);
        if (old_second != 0u) operator_delete_array(game, old_second);
    }
    func_08B6085C(game, address_of(element->reference_count), 1u);
    const Ptr<Object_08B5D3DC_first> slot = container->first_table + index * 4u;
    const Ptr<Object_08B5D3DC_2> previous = slot->previous;
    catching(game, [&] {
        if (previous != 0u && exchange_and_add(game, address_of(previous->reference_count), 0xFFFFFFFFu) == 1u) {
            call_virtual(game, previous, 4u, {previous});
        }
    }, [&](u32 exception) {
        begin_catch(game, exception);
        end_catch(game);
    });
    u32 count = container->facet_count;
    slot->previous = element;
    if (count == 0u) return;
    Ptr<Object_08B5D788_result> items = container->second_table;
    u32 position = 0u;
    do {
        const Ptr<Object_08B5D3DC_item> item = pointer_cast<Object_08B5D3DC_item>(items[position].f0);
        if (item == 0u) continue;
        catching(game, [&] {
            if (exchange_and_add(game, address_of(item->f4), 0xFFFFFFFFu) == 1u) {
                call_virtual(game, item, 4u, {item});
            }
        }, [&](u32 exception) {
            begin_catch(game, exception);
            end_catch(game);
        });
        items = container->second_table;
        count = container->facet_count;
        items[position].f0 = 0u;
    } while (++position < count);
}

// Unless bit 2 of the control word (a2) is set: sets up the per-thread search state, calls 0x08B7DC58(object, frame) and
// either marks the control word (same object, or the probe's node is 0x22) or writes the float result to destination (a1).
GT_FUNCTION(0x08B61BD8u, parse_float_in_c_locale, Void, (Game &game, Ptr<u8> object, Ptr<float> destination, Ptr<Object_08B61BD8_2> control)) {
    GT_FRAME(0x40u);
    const u32 done = control->flags & 0x4u;
    if (done != 0u) return;
    const u32 handle = set_name_if_known(game, 0u, 0u);
    const Ptr<u8> list = duplicate_string_2(game, handle);
    set_name_if_known(game, 0u, table_c_locale_name);
    const Ptr<u32> probe = get_thread_record(game);
    *probe = 0u;
    const float previous = parse_float(game, object, frame.at(0u));
    const u32 stored = word(game, frame.at(0u));
    bool mark = object == stored;
    if (!mark) {
        const Ptr<u32> node = get_thread_record(game);
        mark = *node == 0x22u;
    }
    if (mark) {
        const u32 flags = control->flags | 0x4u;
        control->flags = flags;
    } else {
        *destination = previous;
    }
    set_name_if_known(game, 0u, list);
    gt_libc_free(game, list);
}

} // namespace gt::game
