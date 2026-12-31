// Functions that share the helpers of this file.
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Asks the object in `range` (virtual slot 0x50) twice, combines the owner's 64-bit value (+0x18) with the second answer
// (divide_unsigned_int64), builds a temporary holder from it, assigns it to `destination` and destroys the temporary.
GT_FUNCTION(0x08A5E338u, divide_unsigned_long, Word, (Game &game, Ptr<Object_08A5E338> owner, u32 destination, u32, Ptr<Object_08A5E338_3> range)) {
    GT_FRAME(0x30u);
    const u32 first = range->f0;
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0x50u, {first});
    const u32 second = range->f0;
    const u32 low = owner->low;
    const u32 high = owner->high;
    if (second == 0u) gt_core_null_object_check(game);
    const GuestResult limits = call_virtual(game, second, 0x50u, {second});
    const u64 built = divide_unsigned_int64(game, low, high, limits.v0, limits.v1);
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_long_object(game, &temporary, 0u, static_cast<u32>(built), static_cast<u32>(built >> 32));
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Appends a 0xC-byte record of the owner's fields to the vector `list` (end +4, capacity +8), then walks the owner's pointer
// array from the back: each element's virtual slot +0x14 fills a record, appended when it answers non-zero.
GT_FUNCTION(0x08A61C58u, append_owner_records, Word, (Game &game, Ptr<Object_08A61C58> owner, Ptr<Object_08A61C58_1> list)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08C1FC90_2, first_record, 0u);
    GT_LOCAL(Object_08C1FC90_2, record, 0xCu);
    const u32 field34 = owner->f34;
    const u32 field3c = owner->f3C;
    Ptr<Object_08C1FC40> cursor = list->end;
    const u32 field18 = owner->f18;
    u32 result = list->capacity;
    first_record.f4 = field34;
    first_record.f0 = field18;
    first_record.f8 = field3c;
    if (cursor == result) {
        result = insert_twelve_byte_record(game, list, cursor, &first_record);
    } else {
        if (cursor != 0u) {
            cursor->records[0u].f8 = field3c;
            cursor->records[0u].f0 = field18;
            cursor->records[0u].f4 = field34;
        }
        list->end = list->end + 0xCu;
    }
    const u32 begin = owner->begin;
    u32 slot = owner->slot;
    if (slot == begin) return result;
    do {
        slot -= 4u;
        record.f0 = 0u;
        record.f4 = 0u;
        record.f8 = 0u;
        const u32 element = *Ptr<u32>{slot};
        result = call_virtual(game, element, 0x14u, {element, address_of(record)}).v0;
        if (result == 0u) continue;
        cursor = list->end;
        result = list->capacity;
        if (cursor == result) {
            result = insert_twelve_byte_record(game, list, cursor, &record);
        } else {
            if (cursor != 0u) {
                const u32 second = record.f4;
                const u32 third = record.f8;
                result = record.f0;
                cursor->records[0u].f4 = second;
                cursor->records[0u].f0 = result;
                cursor->records[0u].f8 = third;
            }
            list->end = list->end + 0xCu;
        }
    } while (slot != begin);
    return result;
}

} // namespace gt::game
