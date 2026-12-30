// Structured rewrites of functions from 088184F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The teardown that 0x088184F0 and 0x0881C378 share apart from the vtable: the member at +0x18, if any, is handed the word
// at +0x14 through its vtable[0] and both are cleared; then 0x08A780B0 runs and 0x08A5BC54(object, 0x1C, 4) finishes.
static void destroy_with_member_302(Game &game, u32 object, u32 vtable) {
    {
        GT_FRAME(0x10u);
        put(game, object, vtable);
        const u32 member = word(game, object + 0x18u);
        if (member != 0u) {
            call_virtual(game, member, 0u, {member, word(game, object + 0x14u)});
            put(game, object + 0x18u, 0u);
            put(game, object + 0x14u, 0u);
        }
        SlotObject_destroy(game, object);
    }
    free_memory(game, object);
}

// Destructor of the object in a0 (vtable 0x08CBE1F0): detaches the member at +0x18, then runs the base teardown.
GT_FUNCTION(0x088184F0u, mCalendar_destroy_and_free, Void, (Game &game, Ptr<mCalendar> object)) {
    destroy_with_member_302(game, object, methods_of_mCalendar);
}

// Builds a string into the holder a0: for a mode a1 below 3, the one made from 0x08CF6ED8; otherwise 0x08B1B2F4 of what the
// virtual +0x3C of the three objects held at a2 answers. The temporary holder is released.
GT_FUNCTION(0x08818680u, MCalendar_dateToDay, Word, (Game &game, u32 destination, s32 mode, Ptr<u32> holders)) {
    GT_FRAME(0x30u);
    if (mode < 3) {
        GT_LOCAL(u32, temporary, 0u);
        Holder_copy_2(game, address_of(temporary), &g_empty_holder);
        if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
    u32 answers[3];
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 object = holders[i];
        if (object == 0u) gt_core_null_object_check(game);
        answers[i] = call_virtual(game, object, 0x3Cu, {object}).v0;
    }
    GT_LOCAL(u32, temporary, 4u);
    const u32 built = convert_date_to_day_number(game, answers[0], answers[1], answers[2]);
    hUInt_new_object_for_2(game, &temporary, built);
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Initialises the object a0 for a1 entries of 34 bytes: clears its two 0x190-byte tables at +0x34 and +0x1C4, allocates the
// entries (kept at +0x30) and clears them.
GT_FUNCTION(0x0881A7ACu, initialize_entry_table, Word, (Game &game, Ptr<Object_0881A774> object, u32 count)) {
    const u32 bytes = count * 34u;
    Ptr<Object_0880D054_2> entries = 0u;
    {
        GT_FRAME(0x10u);
        object->id_high = 0xFFFFFFFFu;
        object->entry_header[0u].f0 = count;
        object->id_low = 0xFFFFFFFFu;
        object->entry_header[0u].f4 = 0u;
        object->entry_header[0u].f8 = 0u;
        object->entry_header[0u].fC = 0u;
        gt_libc_memset(game, object + 0x34u, 0u, 0x190u);
        gt_libc_memset(game, address_of(object->f1C4), 0u, 0x190u);
        entries = allocate_aligned_with_retry(game, 0x10u, bytes);
        object->entries = entries;
    }
    return gt_libc_memset(game, address_of(entries->buffer[0u]), 0u, bytes);
}

// Address of the 34-byte entry of the table at a0+0x30 whose index 0x089301C4(key, tag) gives.
GT_FUNCTION(0x0881A880u, get_entry_by_code, Word, (Game &game, Ptr<Object_0881A880> object, u32, u32 key, u32 tag)) {
    GT_FRAME(0x10u);
    const u32 index = find_name_index_in_first_table(game, key, tag);
    return object->entry_base + index * 34u;
}

// Bit t1 of the high nibble of byte 2 + t0 of the entry that 0x0881A840 finds with the same arguments.
GT_FUNCTION(0x0881A9CCu, CarCollection_get_flg, Word, (Game &game, Ptr<s32> collection, u32 index, u32 code_low, u32 code_high, u32 offset, u32 bit)) {
    GT_FRAME(0x10u);
    const u32 entry = get_car_record(game, collection, index, code_low, code_high);
    const u32 flags = u8_at(game, entry + offset + 2u) >> 4;
    return flags >> (bit & 31u) & 1u;
}

// Counts the cars of the 30 slots (8 bytes each, from core+0x354) up to the first whose 64-bit car code is all ones.
GT_FUNCTION(0x0881AF30u, CarCollection_get_car_count_favorite, Word, (Game &game, u32 core)) {
    const u32 slots = core + 0x354u;
    GT_FRAME(0x20u);
    u32 count = 0u;
    for (; count < 30u; ++count) {
        if (CarParameter_car_code(game, slots + count * 8u) == ~u64{0}) break;
    }
    return count;
}

// Asks 0x0881B820 about the pair (a0, a1) in both orders and stores the answers at a2 and a3.
GT_FUNCTION(0x0881B950u, add_unowned_colors_both_ways, Void, (Game &game, Ptr<Object_0881A880> first, Ptr<Object_0881A880> second, Ptr<Object_0881B950_2> first_result, Ptr<Object_0881B950_3> second_result)) {
    GT_FRAME(0x20u);
    first_result->f0 = add_unowned_car_colors(game, first, second, 1u);
    second_result->f0 = add_unowned_car_colors(game, second, first, 1u);
}

// Destructor of the object in a0 (vtable 0x08CBE450): same teardown as 0x088184F0.
GT_FUNCTION(0x0881C378u, mCarCollection_destroy_and_free, Void, (Game &game, Ptr<Object_0881C378> object)) {
    destroy_with_member_302(game, object, methods_of_mCarCollection);
}

// With a count a2 above 0, formats into the holder a0 the favourite of the object at *a3, picked by the number that the text
// of 0x0881BD98 stands for.
GT_FUNCTION(0x0881E8E4u, MCarCollection_getFavoriteByIndex, Void, (Game &game, u32 destination, u32 source, s32 count, Ptr<Object_0881E8E4_3> object_pointer)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    GT_LOCAL(u32, text_holder, 4u);
    mCarCollection_holder_from(game, &text_holder, source);
    const Ptr<Object_0881B068> text = text_holder;
    if (text == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881AF04> number = func_0881B068(game, text);
    gt_core_holder_destroy(game, &text_holder);
    const u32 object = object_pointer->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 collection = call_virtual(game, object, 0x3Cu, {object}).v0;
    const Ptr<Object_08857B24_1> favorite = CarCollection_get_favorite_by_index(game, number, collection);
    GT_LOCAL(u32, result, 0u);
    make_car_parameter_holder(game, address_of(result), favorite, 0u);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    gt_core_holder_destroy(game, &result);
}

// Static init / exit of the globals at 0x08CE2AD8: (1, 0xFFFF) sets up 0x08CE2AE0 and clears the two pointers; (0, 0xFFFF)
// drops their weak references and tears 0x08CE2AE0 down. Anything else does nothing.
GT_FUNCTION(0x088209A0u, init_or_destroy_callback_globals, Word, (Game &game, u32 mode, u32 priority)) {
    {
        GT_FRAME(0x10u);
        if (mode == 1u) {
            if (priority != 0xFFFFu) return 0xFFFFu;
            LightMutex_create(game, &g_event_callback_mutex);
            g_first_event_callback = 0u;
            g_second_event_callback = 0u;
            return 0x08CE0000u;
        }
        if (mode != 0u || priority != 0xFFFFu) return 0xFFFFu;
        for (Ptr<u32> slot = &g_second_event_callback; slot <= &g_first_event_callback; ++slot) {
            const u32 block = *slot;
            if (block != 0u) gt_core_object_release_weak(game, block);
        }
    }
    return LightMutex_delete_mutex(game, &g_event_callback_mutex);
}

// Looks up the two objects for (a0, a1) and, when both exist, has 0x0899C764 build a value from them and a string made from
// a0, hands it to the first and releases the temporaries.
GT_FUNCTION(0x08820D1Cu, post_event_to_callbacks, Void, (Game &game, u32 owner, u32 key)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08809BB0_1> target = get_first_event_callback(game);
    const u32 source = get_second_event_callback(game);  // the asm sets no argument here
    if (target == 0u || source == 0u) return;
    const u32 name = frame.at(4u);
    GT_LOCAL(u32, value, 8u);
    String_from_text(game, name, owner, frame.at(1u));
    add_new_script_event(game, address_of(value), target, source, name, key);
    func_089A9324(game, target, &value);
    gt_core_holder_destroy(game, &value);
    // The string's header is 12 bytes before its text; the shared empty one is not counted.
    const u32 text = word(game, name);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 previous = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (previous <= 0) String_free_block(game, header);
    }
}

// Resizes the 2-byte range a0 (begin, end at +0 / +4) around the position 0x088212D0(a1) gives, below the middle through
// 0x08B8A828 and otherwise through 0x08B8AB38, then moves the range's length in bytes from a1 to its start.
GT_FUNCTION(0x088219F8u, assign_wide_string, Void, (Game &game, Ptr<Object_088219F8> range, Ptr<Object_088219F8_1> source)) {
    GT_FRAME(0x20u);
    const u32 position = get_wide_string_length(game, address_of(source->f0));
    const Ptr<Object_088219F8_begin> begin = range->begin;
    const Ptr<u8> end = range->end;
    const u32 half = static_cast<u32>(signed_of(end - begin) >> 1);
    const u32 tag = frame.at(0u);
    put16(game, tag, 0u);
    if (position < half) {
        erase_halfword_range(game, range, begin + position * 2u, end);
    } else {
        insert_halfword_copies(game, range, end, position - half, tag);
    }
    const Ptr<Object_088219F8_begin> first = range->begin;
    const u32 bytes = (range->end - first) & ~1u;
    gt_libc_memmove(game, pointer_cast<u8>(first), pointer_cast<u8>(source), bytes);
}

} // namespace gt::game
