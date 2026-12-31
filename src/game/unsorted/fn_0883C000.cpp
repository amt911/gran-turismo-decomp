// Functions from 0883C000 on, in address order.
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0883D8C8u, MSpecDB_getCarYear, Void, (Game &game, u32 destination, u32 count, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        const u64 pair = get_code_from_value(game, key);
        const u32 value = SpecDB_get_car_year(game, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
        adhoc_new_integer_object(game, address_of(local_0), value);
        if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

GT_FUNCTION(0x0883DA48u, MSpecDB_CarCode32ToCarCode64, Void, (Game &game, u32 self, u32 count, Ptr<Object_0883DA48_2> arguments)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_0883DA48_object> object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0883DA48_table> table = object->table;
    const u32 raw = call_pointer(game, table->method, {object}).v0;
    const u64 value = SpecDB_car_code_32_to_64(game, raw);
    adhoc_new_long_object(game, &local_0, count, static_cast<u32>(value), static_cast<u32>(value >> 32));
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 0x0883E3E0 (a0 = an object; v0 = the last call's): 0x08931098(object) gives a count and 0x08A98C1C(handle +0xC, count)
// fills that handle with the count. For each index below it, 0x089311B4(index, buffer +0x10, 0x40) reads an entry (a
// negative result skips it); otherwise the handle's target (a null one calls the assert 0x08A5BB7C(0x08C9C42C)) gives the
// entry at +0x14 + index * 4, 0x08B85EB8(item +4, buffer, byte +1) and 0x08A6D2D4(entries +8, item +4) fill two temporary
// handles, the entry is released (0x08A5BAD8 unless it is the +8 handle) and so is +8 (0x08A5B9EC); the block at +4 is freed
// (0x08B60804, then 0x08B8542C(byte +0) when it does not report a positive count) unless its base is 0x08D74FD0. At the end
// the object's handle (0x08A5BAD8 unless it is the +0xC one) and +0xC are released.
GT_FUNCTION(0x0883E3E0u, MSpecDB_getCourseLabelList, Word, (Game &game, u32 object)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, handle, 0xCu);
    GT_LOCAL(u32, item, 4u);
    GT_LOCAL(u32, entries, 8u);
    GT_LOCAL(u8, buffer, 0x10u);
    const u32 count = func_08931098(game);
    ArrayObject_make(game, &handle, count);
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u;; ++index) {
            if (static_cast<s32>(func_089311B4(game, index, address_of(buffer), 0x40u)) >= 0) {
                const Ptr<Object_0883E3E0_target> target = handle;
                if (target == 0u) gt_core_null_object_check(game);
                String_from_text(game, pointer_cast<Object_08B85EB8>(&item), &buffer, frame.at(0x1u));
                StringObject_make(game, &entries, &item);
                const u32 entry = target->elements + (index << 2);
                if (entry != address_of(entries)) gt_core_holder_reset(game, entry, entries);
                gt_core_holder_destroy(game, &entries);
                const u32 block = item;
                const u32 base = block - 0xCu;
                if (base != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, block - 0x4u, 0xFFFFFFFFu)) <= 0)
                    String_free_block(game, base);
            }
            if (count == index + 1u) break;
        }
    }
    if (object != address_of(handle)) gt_core_holder_reset(game, object, handle);
    return gt_core_holder_destroy(game, &handle);
}

GT_FUNCTION(0x0883E924u, MSpecDB_CourseCode32ToCourseCode64, Void, (Game &game, u32 self, u32 count, Ptr<Object_0883E924_2> arguments)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_0883E924_object> object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0883E924_table> table = object->table;
    const u32 raw = call_pointer(game, table->method, {object}).v0;
    const u64 value = SpecDB_course_code_32_to_64(game, raw);
    adhoc_new_long_object(game, &local_0, count, static_cast<u32>(value), static_cast<u32>(value >> 32));
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x0883F8E8u, MSpecDB_getCourseMaxEntry, Void, (Game &game, u32 destination, u32 count, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        const u64 pair = get_int64_value(game, key);
        const u32 value = SpecDB_get_course_max_entry(game, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
        adhoc_new_integer_object(game, address_of(local_0), value);
        if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

// 0x0883F9A8 (a0 = the object): calls 0x08931090 for a count and 0x08A98A70 on a cell; then for each of the count
// entries, 0x0893119C (index, cell, 0x40) and, when it is >= 0, a fill of the record's list (0x08B85EB8, 0x08A6D2D4,
// 0x08B8A03C or 0x08A76ABC) and a size check through 0x08B60804 / 0x08B8542C; then the release.
GT_FUNCTION(0x0883F9A8u, MSpecDB_getCarLabelList, Word, (Game &game, u32 object)) {
    GT_FRAME(0x80u);
    const u32 cell1 = frame.at(0x1u);
    GT_LOCAL(u32, cell4, 4u);
    GT_LOCAL(u32, cell8, 8u);
    GT_LOCAL(u32, cell12, 0xCu);
    GT_LOCAL(u8, cell16, 0x10u);
    const u32 count = SpecDB_get_car_label_count(game);
    hArray_new_object(game, &cell12);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        do {
            const u32 result = func_0893119C(game, index, address_of(cell16), 0x40u);
            const Ptr<Object_0883F9A8_entry> entry = cell12;
            if (static_cast<s32>(result) >= 0) {
                if (entry == 0u) gt_core_null_object_check(game);
                String_from_text(game, pointer_cast<Object_08B85EB8>(&cell4), &cell16, cell1);
                const Ptr<Object_08B8A03C> slot = address_of(entry->f14);
                StringObject_make(game, &cell8, &cell4);
                const Ptr<Object_08B859C4_1> cur = slot->end;
                if (cur == slot->capacity) {
                    insert_into_holder_vector(game, slot, entry->f14.end, &cell8);
                } else {
                    Ptr<Object_08B859C4_1> next = cur;
                    if (cur != 0u) {
                        Holder_copy_3(game, cur, &cell8);
                        next = slot->end;
                    }
                    slot->end = next + 4u;
                }
                gt_core_holder_destroy(game, &cell8);
                const u32 value = cell4;
                const u32 header = value - 0xCu;
                if (header != &g_empty_string_sentinel) {
                    const u32 n = exchange_and_add(game, value - 4u, 0xFFFFFFFFu);
                    if (static_cast<s32>(n) <= 0) String_free_block(game, header);
                }
            }
            index += 1u;
        } while (count != index);
    }
    const u32 released = cell12;
    if (object != address_of(cell12)) gt_core_holder_reset(game, object, released);
    return gt_core_holder_destroy(game, &cell12);
}

} // namespace gt::game
