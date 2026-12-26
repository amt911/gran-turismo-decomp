// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Asks the object in `range` (virtual slot 0x50) twice, combines the owner's 64-bit value (+0x18) with the second answer
// (func_08B702B4), builds a temporary holder from it, assigns it to `destination` and destroys the temporary.
GT_FUNCTION(0x08A5E338u, func_08A5E338, Word, (Game &game, u32 owner, u32 destination, u32, u32 range)) {
    Frame frame(game, 0x30u);
    const u32 first = word(game, range);
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0x50u, {first});
    const u32 second = word(game, range);
    const u32 low = word(game, owner + 0x18u);
    const u32 high = word(game, owner + 0x1Cu);
    if (second == 0u) gt_core_null_object_check(game);
    const GuestResult limits = call_virtual(game, second, 0x50u, {second});
    const u64 built = func_08B702B4(game, low, high, limits.v0, limits.v1);
    const u32 temporary = frame.at(0u);
    adhoc_new_long_object(game, temporary, 0u, static_cast<u32>(built), static_cast<u32>(built >> 32));
    if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// Appends a 0xC-byte record of the owner's fields to the vector `list` (end +4, capacity +8), then walks the owner's pointer
// array from the back: each element's virtual slot +0x14 fills a record, appended when it answers non-zero.
GT_FUNCTION(0x08A61C58u, func_08A61C58, Word, (Game &game, u32 owner, u32 list)) {
    Frame frame(game, 0x40u);
    const u32 first_record = frame.at(0u);
    const u32 record = frame.at(0xCu);
    const u32 field34 = word(game, owner + 0x34u);
    const u32 field3c = word(game, owner + 0x3Cu);
    u32 cursor = word(game, list + 4u);
    const u32 field18 = word(game, owner + 0x18u);
    u32 result = word(game, list + 8u);
    put(game, first_record + 4u, field34);
    put(game, first_record, field18);
    put(game, first_record + 8u, field3c);
    if (cursor == result) {
        result = func_08C1FC90(game, list, cursor, first_record);
    } else {
        if (cursor != 0u) {
            put(game, cursor + 8u, field3c);
            put(game, cursor, field18);
            put(game, cursor + 4u, field34);
        }
        put(game, list + 4u, word(game, list + 4u) + 0xCu);
    }
    const u32 begin = word(game, owner + 0x24u);
    u32 slot = word(game, owner + 0x28u);
    if (slot == begin) return result;
    do {
        slot -= 4u;
        put(game, record, 0u);
        put(game, record + 4u, 0u);
        put(game, record + 8u, 0u);
        const u32 element = word(game, slot);
        result = call_virtual(game, element, 0x14u, {element, record}).v0;
        if (result == 0u) continue;
        cursor = word(game, list + 4u);
        result = word(game, list + 8u);
        if (cursor == result) {
            result = func_08C1FC90(game, list, cursor, record);
        } else {
            if (cursor != 0u) {
                const u32 second = word(game, record + 4u);
                const u32 third = word(game, record + 8u);
                result = word(game, record);
                put(game, cursor + 4u, second);
                put(game, cursor, result);
                put(game, cursor + 8u, third);
            }
            put(game, list + 4u, word(game, list + 4u) + 0xCu);
        }
    } while (slot != begin);
    return result;
}

} // namespace gt::game
