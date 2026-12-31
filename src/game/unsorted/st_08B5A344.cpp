// Structured rewrites of functions from 08B5A344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/screen.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the object (a0) from the source (a1) with value a2 at +0: copies two arrays of `count` references (retaining each
// non-null one) and duplicates up to six strings, stopping at the first null one.
GT_FUNCTION(0x08B5CFFCu, construct_copy_from_source, Word, (Game &game, Ptr<Object_08B5CFFC> object, Ptr<Object_08B5CFFC_1> source, u32 value)) {
    GT_FRAME(0x20u);
    const OnException nothing_leaves([&] { func_08B6459C(game); });
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    u32 count = source->count;
    object->f0 = value;
    object->elements = 0u;
    object->count = count;
    object->second_elements = 0u;
    object->entries = 0u;
    const OnException cleanup([&] { release_buffers_and_table(game, pointer_cast<Object_08B5CC1C>(object)); });
    const Ptr<u32> first_array = static_cast<u32>(operator_new_array(game, count * 4u));
    count = object->count;
    object->elements = first_array;
    if (count != 0u) {
        u32 index = 0u;
        do {
            const Ptr<Object_08B5CFFC_element> element = source->elements[index];
            object->elements[index] = element;
            if (element != 0u) {
                func_08B6085C(game, address_of(element->f4), 1u);
                count = object->count;
            }
            ++index;
        } while (index < count);
    }

    const Ptr<u32> second_array = static_cast<u32>(operator_new_array(game, count * 4u));
    count = object->count;
    object->second_elements = second_array;
    if (count != 0u) {
        u32 index = 0u;
        do {
            const Ptr<Object_08B5CFFC_element_v2> element = source->fC[index];
            object->second_elements[index] = element;
            if (element != 0u) {
                func_08B6085C(game, address_of(element->f4), 1u);
                count = object->count;
            }
            ++index;
        } while (index < count);
    }

    const u32 strings = static_cast<u32>(operator_new_array(game, 0x18u));
    u32 result = strings;
    object->entries = strings;
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, strings + offset, 0u);

    for (u32 offset = 0u; offset != 0x18u; offset += 4u) {
        const Ptr<Object_08B5CFFC_entry> entry = source->entries + offset;
        const u32 text = entry->text;
        if (text == 0u) {
            return entry;
        }
        const u32 size = gt_libc_strlen(game, text) + 1u;
        const Ptr<Object_08B5CFFC_slot> slot = object->entries + offset;
        const u32 copy = static_cast<u32>(operator_new_array(game, size));
        const u32 copies = object->entries;
        const u32 texts = source->entries;
        slot->f0 = copy;
        const Ptr<u8> from = word(game, texts + offset);
        const Ptr<Object_0880D054_2> to = word(game, copies + offset);
        result = gt_libc_memcpy(game, to, from, size);
    }
    return result;
}

// Compares the text, read forwards, against the string at *expected (its length at string - 0xC), read backwards from the end of
// the shorter of the two: answers whether it matches, also checking the text byte after the compared part against the string's
// first byte.
GT_FUNCTION(0x08B60568u, verify_digit_grouping, Word, (Game &game, u32 text, u32 length, Ptr<Object_08B60568_2> expected)) {
    const Ptr<s8> pattern = expected->pattern;
    const u32 text_last = length - 1u;
    u32 remaining = word(game, pattern - 0xCu) - 1u;
    GT_FRAME(0x10u);
    const u32 count = text_last < remaining ? text_last : remaining;

    bool match = true;
    if (count != 0u) {
        u32 done = 0u;
        do {
            match = pattern[remaining] == s8_at(game, text + done);
            ++done;
            --remaining;
        } while (done != count && match);
    }

    const s32 following = s8_at(game, text + count);
    if (remaining != 0u && match) {
        // The rest of the pattern must all be that byte.
        for (u32 step = 0u;; ++step) {
            match = s8_at(game, pattern + remaining - step) == following;
            if (step == remaining - 1u || !match) break;
        }
    }

    if (following <= 0) {
        return match ? 1u : 0u;
    }
    return match && following >= *pattern ? 1u : 0u;
}

// Creates an object from a2 and, unless 0x08B61534 reports the slot (a0) busy, stores in it what 0x08B78750 makes of a1 and
// the object. Returns the slot (with its flag at +4 set) or 0.
GT_FUNCTION(0x08B615E0u, open_stream_into_slot, Word, (Game &game, Ptr<Object_08B61528> slot, u32 source, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B77F84_2> object = get_file_open_mode(game, key);
    if (object != 0u && func_08B61534(game, pointer_cast<u32>(slot)) == 0u) {
        const Ptr<Object_08B6197C_1> handle = open_stream_for_current_thread(game, source, object);
        slot->handle = handle;
        if (handle != 0u) {
            slot->is_open = 1u;
            return slot;
        }
    }
    return 0u;
}

// Closes the slot (a0): if its flag at +4 is set, repeats 0x08B77E28 on the handle while it fails with error 4. Clears the
// handle and returns the slot on success, 0 otherwise.
GT_FUNCTION(0x08B61674u, close_stream_slot, Word, (Game &game, Ptr<Object_08B61674> slot)) {
    GT_FRAME(0x10u);
    if (func_08B61534(game, pointer_cast<u32>(slot)) == 0u) {
        return 0u;
    }
    if (slot->f4 != 0u) {
        const Ptr<u32> error = get_thread_record(game);
        *error = 0u;
        while (close_stream_2(game, slot->file) != 0u) {
            if (*Ptr<u32>{get_thread_record(game)} != 4u) {
                slot->file = 0u;
                return 0u;
            }
        }
    }
    slot->file = 0u;
    return slot;
}

// Calls 0x08B7E894 on the handle of the object (a0) with a1 and a2, again while it returns -1 with error 4. Returns its result.
GT_FUNCTION(0x08B61718u, read_retrying_on_interrupt, Word, (Game &game, Ptr<Object_08B61528> object, u32 buffer, u32 size)) {
    GT_FRAME(0x20u);
    u32 result;
    do {
        const u32 handle = func_08B61664(game, pointer_cast<Object_08B61664>(object));
        result = func_08B7E894(game, handle, buffer, size);
        if (result != 0xFFFFFFFFu) break;
    } while (*Ptr<u32>{get_thread_record(game)} == 4u);
    return result;
}

// Parses the text (a0) into the 8-byte value at a1 under the locale at 0x08CB5B14; on failure sets bit 2 of the state word
// at a2. Does nothing if that bit is already set.
GT_FUNCTION(0x08B61A80u, scan_long_double_c_locale, Void, (Game &game, u32 text, Ptr<Object_08B61A80_1> out, Ptr<u32> state)) {
    GT_FRAME(0x30u);
    const u32 failed = *state & 4u;
    if (failed != 0u) {
        return;
    }
    const u32 current_locale = set_name_if_known(game, 0u, 0u);
    const Ptr<u8> saved_locale = duplicate_string_2(game, current_locale);
    set_name_if_known(game, 0u, table_c_locale_name);
    const Ptr<u32> error = get_thread_record(game);
    *error = 0u;
    const u32 matched = scan_string(game, text, text_08CB5B18, frame.at(0x0u));

    if (matched != 0u && matched != 0xFFFFFFFFu && *Ptr<u32>{get_thread_record(game)} != 0x22u) {
        const u32 low = word(game, frame.at(0x0u));
        const u32 high = word(game, frame.at(0x4u));
        out->low = low;
        out->high = high;
    } else {
        *state |= 4u;
    }
    set_name_if_known(game, 0u, saved_locale);
    gt_libc_free(game, saved_locale);
}

// Converts the text (a0) to a 64-bit value stored at a1, under the locale at 0x08CB5B14; if nothing was read or it is out of
// range, sets bit 2 of the state word at a2. Does nothing if that bit is already set.
GT_FUNCTION(0x08B61CDCu, parse_double_c_locale, Void, (Game &game, Ptr<u8> text, Ptr<Object_08B61CDC_1> out, Ptr<u32> state)) {
    GT_FRAME(0x30u);
    const u32 failed = *state & 4u;
    if (failed != 0u) {
        return;
    }
    const u32 current_locale = set_name_if_known(game, 0u, 0u);
    const Ptr<u8> saved_locale = duplicate_string_2(game, current_locale);
    set_name_if_known(game, 0u, table_c_locale_name);
    const Ptr<u32> error = get_thread_record(game);
    *error = 0u;
    const u64 value = parse_double_current_thread(game, text, frame.at(0x0u));
    const u32 end = word(game, frame.at(0x0u));

    if (text != end && *Ptr<u32>{get_thread_record(game)} != 0x22u) {
        out->f0 = static_cast<u32>(value);
        out->f4 = static_cast<u32>(value >> 32);
    } else {
        *state |= 4u;
    }
    set_name_if_known(game, 0u, saved_locale);
    gt_libc_free(game, saved_locale);
}

// Frees the block at a0: a block of the 512-byte pool at 0x08D6E1A0 has its bit cleared in the used mask with interrupts
// suspended; any other goes to free() from 0x50 bytes before.
GT_FUNCTION(0x08B61DF4u, free_pooled_block, Void, (Game &game, u32 block)) {
    constexpr u32 pool_begin = data_exception_pool;
    constexpr u32 pool_end = data_pool_end;
    constexpr Ptr<Object_08B61DF4_used_mask> used_mask = &g_pool_used_mask;
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (block >= pool_begin && block < pool_end) {
            const u32 offset = block - pool_begin;
            const u32 slot = offset >> 9;
            const u32 interrupts = platform::cpu_suspend_intr(game);
            const u32 used = used_mask->used_mask;
            used_mask->used_mask = used & ~(1u << (slot & 31u));
            g_pool_interrupt_state = interrupts;
            platform::cpu_resume_intr(game, interrupts);
            return;
        }
    }
    gt_libc_free(game, block - 0x50u);
}

// Asks the object (a0, virtual +0x18) about the handle at *a2 through a 16-byte record; if bits 1-2 of the record's flags
// are both set, stores the record's first word at a2 and returns 1, else 0.
GT_FUNCTION(0x08B62E34u, ClassTypeInfo_do_upcast_to, Word, (Game &game, Ptr<Object_08B62E34> object, u32 mode, Ptr<Object_08B62E34_2> handle)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B62E34_table> table = object->table;
    const u32 current = handle->current;
    put(game, frame.at(0x8u), 0x10u);
    const u32 method = table->method;
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x4u), 0u);
    put(game, frame.at(0xCu), 0u);
    call_pointer(game, method, {object, mode, current, frame.at(0x0u)});
    if ((word(game, frame.at(0x4u)) & 6u) != 6u) {
        return 0u;
    }
    handle->current = word(game, frame.at(0x0u));
    return 1u;
}

} // namespace gt::game
