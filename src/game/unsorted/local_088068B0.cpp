// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult call_virtual_checked(Game &game, u32 object, u32 message, u32 offset) {
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, offset, {object});
}

} // namespace

// With a count of 8 or more: query the eight objects through their virtual methods, build a record in the table at the +0x1C / +0x18 object
// (a 10-entry table of 24-byte records, +0xF0 into it when the first object's flag is set), find the record with the same pair of key words
// and the first one with a smaller word +8, shift the records up and insert the new one; the result (the index or -1) goes to `result_out`.
GT_FUNCTION(0x088068B0u, adhoc_init_0032F8_insert_088068B0, Void, (Game &game, u32 result_out, u32 key, s32 count, Ptr<Object_088068B0_3> objects)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    if (count < 8) return;
    const u32 kNullMessage = text_08C97DA8;
    const u32 flag = call_virtual_checked(game, objects->f0, kNullMessage, 0x30u).v0;
    const u32 order = call_virtual_checked(game, objects->order_object, kNullMessage, 0x3Cu).v0;
    const GuestResult pair = call_virtual_checked(game, objects->pair_object, kNullMessage, 0x50u);
    const u32 pair_first = pair.v0;
    const u32 pair_second = pair.v1;
    const u32 byte0 = call_virtual_checked(game, objects->byte0_object, kNullMessage, 0x3Cu).v0;
    const u32 byte1 = call_virtual_checked(game, objects->byte1_object, kNullMessage, 0x3Cu).v0;
    const u32 byte2 = call_virtual_checked(game, objects->byte2_object, kNullMessage, 0x3Cu).v0;
    const u32 byte3 = call_virtual_checked(game, objects->byte3_object, kNullMessage, 0x3Cu).v0;
    const GuestResult last = call_virtual_checked(game, objects->last_object, kNullMessage, 0x40u);
    const u32 last_first = last.v0;
    const u32 last_second = last.v1;
    GT_LOCAL(u32, temporary, 4u);
    stRecord_holder_from_2(game, &temporary, key);
    const Ptr<Object_088068B0_holder> holder = temporary;
    if (holder == 0u) gt_core_null_object_check(game);
    Ptr<Object_088068B0_table> table = holder->f1C;
    if (table == 0u) {
        table = holder->table;
        if (table == 0u) gt_core_null_object_check(game);
        table = word(game, table + 0xCu);
    }
    gt_core_holder_destroy(game, &temporary);
    if (flag != 0u) ++table;
    s32 match = 9;
    s32 slot = 10;
    for (s32 index = 0; index < 10; ++index) {
        const Ptr<Object_088068B0_record> record = address_of(table->records[index]);
        if (record->pair_first == pair_first && record->pair_second == pair_second) match = index;
        if (index < slot && static_cast<s32>(record->order) < static_cast<s32>(order)) slot = index;
    }
    u32 position = 0xFFFFFFFFu;
    if (!(match < slot)) {
        if (slot < match) {
            // shift the records [slot, match - 1] up by one
            for (s32 from = match - 1; from >= slot; --from) {
                const u32 source = table + static_cast<u32>(from) * 0x18u;
                const Ptr<Object_088068B0_target> target = source + 0x18u;
                target->pair_first = table->records[from].pair_first;
                target->pair_second = table->records[from].pair_second;
                target->order = table->records[from].order;
                for (u32 b = 0u; b < 4u; ++b) target->fC[b] = u8_at(game, source + 0xCu + b);
                target->last_first = table->records[from].last_first;
                target->last_second = table->records[from].last_second;
            }
        }
        const Ptr<Object_088068B0_record> record = address_of(table->records[slot]);
        record->last_first = last_first;
        record->last_second = last_second;
        record->order = order;
        record->pair_first = pair_first;
        record->pair_second = pair_second;
        record->byte0 = static_cast<u8>(byte0);
        record->byte1 = static_cast<u8>(byte1);
        record->byte2 = static_cast<u8>(byte2);
        record->byte3 = static_cast<u8>(byte3);
        position = static_cast<u32>(slot);
    }
    adhoc_new_integer_object(game, address_of(local_0), position);
    if (result_out != address_of(local_0)) gt_core_holder_reset(game, result_out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
