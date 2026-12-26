// Functions that share the helpers of this file.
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

// 0x088068B0 (a0 = result out, a1 = key, a2 = count, a3 = eight object pointers): with a count of 8 or more, query the objects
// through their virtual methods, build the record in the table at the +0x1C / +0x18 object (a 10-entry table of 24-byte records,
// +0xF0 into it when the first object's flag is set), find the record with the same (s2, s3) pair and the first one with a smaller
// word +8, shift the records up and insert the new one; then build the result (the index or -1) at sp and move it to a0.
GT_FUNCTION(0x088068B0u, adhoc_init_0032F8_insert_088068B0, Void, (Game &game, u32 result_out, u32 key, s32 count, u32 objects)) {
    Frame frame(game, 0x60u);
    if (count < 8) return;
    const u32 kNullMessage = 0x08C97DA8u;
    const u32 flag = call_virtual_checked(game, word(game, objects), kNullMessage, 0x30u).v0;
    const u32 s5 = call_virtual_checked(game, word(game, objects + 4u), kNullMessage, 0x3Cu).v0;
    const GuestResult pair = call_virtual_checked(game, word(game, objects + 8u), kNullMessage, 0x50u);
    const u32 s2 = pair.v0;
    const u32 s3 = pair.v1;
    const u32 byte0 = call_virtual_checked(game, word(game, objects + 0xCu), kNullMessage, 0x3Cu).v0;
    const u32 byte1 = call_virtual_checked(game, word(game, objects + 0x10u), kNullMessage, 0x3Cu).v0;
    const u32 byte2 = call_virtual_checked(game, word(game, objects + 0x14u), kNullMessage, 0x3Cu).v0;
    const u32 byte3 = call_virtual_checked(game, word(game, objects + 0x18u), kNullMessage, 0x3Cu).v0;
    const GuestResult last = call_virtual_checked(game, word(game, objects + 0x1Cu), kNullMessage, 0x40u);
    const u32 s6 = last.v0;
    const u32 s7 = last.v1;
    const u32 temporary = frame.at(4u);
    func_08A57854(game, temporary, key);
    const u32 holder = word(game, temporary);
    if (holder == 0u) gt_core_null_object_check(game);
    u32 table = word(game, holder + 0x1Cu);
    if (table == 0u) {
        table = word(game, holder + 0x18u);
        if (table == 0u) gt_core_null_object_check(game);
        table = word(game, table + 0xCu);
    }
    gt_core_holder_destroy(game, temporary);
    if (flag != 0u) table += 0xF0u;
    s32 match = 9;
    s32 slot = 10;
    for (s32 index = 0; index < 10; ++index) {
        const u32 record = table + static_cast<u32>(index) * 0x18u;
        if (word(game, record) == s2 && word(game, record + 4u) == s3) match = index;
        if (index < slot && static_cast<s32>(word(game, record + 8u)) < static_cast<s32>(s5)) slot = index;
    }
    u32 position = 0xFFFFFFFFu;
    if (!(match < slot)) {
        if (slot < match) {
            // shift the records [slot, match - 1] up by one
            for (s32 from = match - 1; from >= slot; --from) {
                const u32 source = table + static_cast<u32>(from) * 0x18u;
                const u32 target = source + 0x18u;
                put(game, target, word(game, source));
                put(game, target + 4u, word(game, source + 4u));
                put(game, target + 8u, word(game, source + 8u));
                for (u32 b = 0u; b < 4u; ++b) put8(game, target + 0xCu + b, u8_at(game, source + 0xCu + b));
                put(game, target + 0x10u, word(game, source + 0x10u));
                put(game, target + 0x14u, word(game, source + 0x14u));
            }
        }
        const u32 record = table + static_cast<u32>(slot) * 0x18u;
        put(game, record + 0x10u, s6);
        put(game, record + 0x14u, s7);
        put(game, record + 8u, s5);
        put(game, record, s2);
        put(game, record + 4u, s3);
        put8(game, record + 0xCu, static_cast<u8>(byte0));
        put8(game, record + 0xDu, static_cast<u8>(byte1));
        put8(game, record + 0xEu, static_cast<u8>(byte2));
        put8(game, record + 0xFu, static_cast<u8>(byte3));
        position = static_cast<u32>(slot);
    }
    adhoc_new_integer_object(game, frame.at(0u), position);
    if (result_out != frame.at(0u)) gt_core_holder_reset(game, result_out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
