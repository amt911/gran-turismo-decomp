// Structured rewrites of functions from 0881A208 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills the string holder `destination`: with `flag` set from the fixed text at 0x08CF6ED8, otherwise from three numbers of the
// reader's object, each passed as an integer object to virtual +0xA0 of a new target object.
GT_FUNCTION(0x0881A208u, MCalendar_today, Word, (Game &game, u32 destination, u32 reader_source, u32 flag)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_0881799C_1, local_34, 0x34u);
    GT_LOCAL(Object_0881799C_2, local_38, 0x38u);
    GT_LOCAL(Object_0881799C_3, local_3C, 0x3Cu);
    if (flag != 0u) {
        GT_LOCAL(u32, text, 8u);
        Holder_copy_2(game, address_of(text), &g_empty_holder);
        if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
        return gt_core_holder_destroy(game, &text);
    }
    GT_LOCAL(u32, reader, 0x30u);
    mCalendar_holder_from(game, &reader, reader_source);
    const u32 held = reader;
    if (held == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881799C> source = func_08817A54(game, held);
    gt_core_holder_destroy(game, &reader);

    GT_LOCAL(u32, target, 0x40u);
    local_34.half = 0u;
    local_38.byte1 = 0u;
    local_3C.byte2 = 0u;
    get_date_parts_from_days(game, source, &local_34, &local_38, &local_3C);
    hMap_new_object(game, &target);

    // Frame offsets of each entry's temporaries, the format of its name and the number it carries.
    struct Entry {
        u32 text;
        u32 name;
        u32 text_pad;
        u32 format;
        u32 number;
        u32 integer;
        u32 free_pad;
    };
    const Entry entries[3] = {
        {0x28u, 0x2Cu, 0x5u, text_08C98E94, 0x34u, 0x24u, 0x2u},
        {0x1Cu, 0x20u, 0x4u, text_08C98E9C, 0x38u, 0x18u, 0x1u},
        {0x10u, 0x14u, 0x3u, text_08C98EA4, 0x3Cu, 0x0Cu, 0x0u},
    };
    const u32 empty_string_header = &g_empty_string_sentinel;
    for (const Entry &entry : entries) {
        const Ptr<Object_0881A208_object> object = target;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(entry.text);
        const u32 name = frame.at(entry.name);
        const u32 integer = frame.at(entry.integer);
        const u32 setter = object->method_table->fA0;
        String_from_text(game, text, entry.format, frame.at(entry.text_pad));
        StringObject_make(game, name, text);
        adhoc_new_integer_object(game, integer, word(game, frame.at(entry.number)));
        call_address(game, setter, {object, name, integer});
        gt_core_holder_destroy(game, integer);
        gt_core_holder_destroy(game, name);

        const u32 characters = word(game, text);
        const u32 header = characters - 0xCu;
        if (header != empty_string_header) {
            const s32 uses_left = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (uses_left <= 0) String_free_block(game, header);
        }
    }
    if (destination != address_of(target)) gt_core_holder_reset(game, destination, target);
    return gt_core_holder_destroy(game, &target);
}

// Allocates 0x1C bytes, constructs an object there with 0x0881A5B4(memory, source) and hands the pointer to 0x08A76AB4 for `holder`.
GT_FUNCTION(0x0881A664u, mCalendar_new_object_for, Void, (Game &game, Ptr<u32> holder, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<mCalendar> memory = allocate_memory(game, 0x1Cu, 4u);
    mCalendar_construct(game, memory);
    put(game, frame.at(0u), memory);
    Holder_copy(game, holder, frame.at(0u));
}

// Copies a record from `source` to `destination`: three 16-byte blocks, then word(source) entries of 34 bytes from the pointer at
// +0x30. Returns the end of the copied entries.
GT_FUNCTION(0x0881B324u, serialize_header_and_entries, Void, (Game &game, Ptr<Object_0881AA7C> source, Ptr<Object_0881B324_1> destination)) {
    GT_FRAME(0x10u);
    const bool aligned = ((source | destination) & 3u) == 0u;
    for (u32 block = 0u; block < 0x30u; block += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = word(game, source + block + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<u32> to = destination + block + i * 4u;
            if (aligned) {
                *to = words[i];
            } else {
                put_unaligned(game, to, words[i]);
            }
        }
    }
    const Ptr<Object_0880D054_2> entries = address_of(destination->entries);
    gt_libc_memcpy(game, entries, source->entries, source->entry_count * 34u);
}

// Records `key` in `self` if 0x0881A8C0 counts fewer than 10: writes the key to the slot 0x0881A880 gives, increments the slot's byte
// at base + 2 and the totals at self + 4 (only if 0x0881A8F0 answered zero) and self + 8. Returns 1 if recorded, else 0.
GT_FUNCTION(0x0881B758u, add_owned_car, Word, (Game &game, Ptr<Object_0881A880> self, Ptr<Object_0881A880> a1, u32 key, u32 tag, u32 base)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(get_color_owned_count(game, self, a1, key, tag, base));
    // a1 is not set again here: the callee receives what the previous call left in it.
    const u32 duplicates = get_owned_car_count(game, self, a1, key, tag);
    if (count >= 10) {
        return 0u;
    }
    const Ptr<u16> entry = get_entry_by_code(game, self, 0u, key, tag);
    const Ptr<Object_0881B758_slot> slot = entry + base;
    const u32 amount = slot->amount;
    *entry = key;
    slot->amount = amount + 1u;
    if (duplicates == 0u) self->unique_owned_count += 1u;
    self->owned_count += 1u;
    return 1u;
}

// Removes one of `key` from `self`: decrements the slot's byte at extra + 2 and the totals, and on the last one removes the favorite
// and runs 0x0881AC4C and 0x0881AC30. Returns 1 if there was one to remove, else 0.
GT_FUNCTION(0x0881B9B4u, remove_owned_car, Word, (Game &game, Ptr<Object_0881A880> self, u32 a1, u32 key, Ptr<Object_0881A880> tag, u32 extra)) {
    GT_FRAME(0x20u);
    // Where a1 is not set, the callee receives what the previous call left in it.
    const s32 count = signed_of(get_color_owned_count(game, self, a1, key, tag, extra));
    const u32 second = get_owned_car_count(game, self, a1, key, tag);
    if (count <= 0) {
        return 0u;
    }
    const Ptr<Object_0881B9B4_slot> slot = get_entry_by_code(game, self, a1, key, tag) + extra;
    slot->f2 -= 1u;
    if (second == 1u) self->unique_owned_count -= 1u;
    self->owned_count -= 1u;
    if (count == 1) {
        CarCollection_remove_favorite(game, self, 1u, key, tag, extra);
        remove_ridden_car_entry(game, self, 1u, key, tag, extra);
        remove_added_car_entry(game, self, a1, key, tag, extra);
    }
    return 1u;
}

// Adds a car (64-bit code a2:a3, color t0) to the 30 records of 8 bytes at self + 0x354: returns 0 if it is already there, else stores
// it at the first empty record (or the last one, after 0x0881ACC0, when full) and returns 1.
GT_FUNCTION(0x0881BAC0u, CarCollection_push_favorite, Word, (Game &game, Ptr<Object_0881A880> self, u32, u32 code_low, u32 code_high, u32 color)) {
    GT_FRAME(0x50u);
    const u32 car = frame.at(0u);
    const u32 saved_color = frame.at(0x10u);  // read back from the stack, as the original does
    put(game, saved_color, color);
    u32 index = 0x1Du;
    s32 used = 0;
    Ptr<Object_0881AFA0_1> record = address_of(self->favorite_entries[0u]);
    for (;;) {
        const u64 code = CarParameter_car_code(game, record);
        const u32 record_color = CarParameter_color(game, record);
        ++record;
        const u32 low = static_cast<u32>(code);
        const u32 high = static_cast<u32>(code >> 32);
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            if (used >= 0) {
                index = static_cast<u32>(used);
            } else {
                shift_car_parameters_down(game, self, 1u, 1u);
            }
            break;
        }
        ++used;
        if (low == code_low && high == code_high && word(game, saved_color) == record_color) {
            return 0u;
        }
        if (used == 30) {
            shift_car_parameters_down(game, self, 1u, 1u);
            break;
        }
    }
    create_car_parameter(game, car, 0u);
    set_car_code(game, car, 0u, code_low, code_high);
    CarParameter_set_color(game, car, word(game, saved_color));
    CarParameter_deep_copy(game, address_of(self->favorite_entries[index]), car);
    release_info_and_object(game, car);
    return 1u;
}

// When `count` is positive: gets a handle from the object 0x0881BD98 returns, asks the object at *object_slot through virtual +0xDC
// and passes both to 0x0881B660.
GT_FUNCTION(0x0881BDD8u, MCarCollection_deserializeForTransferring, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_0881BDD8_3> object_slot)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    GT_LOCAL(u32, holder, 0u);
    mCarCollection_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> held = holder;
    if (held == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A774> handle = func_0881B068(game, held);
    gt_core_holder_destroy(game, &holder);
    const u32 object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B660_1> answer = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    deserialize_for_transfer(game, handle, answer);
}

} // namespace gt::game
