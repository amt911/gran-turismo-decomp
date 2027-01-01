// Structured rewrites of functions from 08AE4518 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sends a 4/9-word message (kind 4, the seven values, with the signed half at the target of the word at object+0x24 after
// the first one) to 0x08AE85E8, which receives the signed half at object+0x1A.
GT_FUNCTION(0x08AE4518u, send_type_4_message, Void, (Game &game, Ptr<Object_08AE3678> object, u32 value1, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)) {
    GT_FRAME(0x50u);
    const u32 message = frame.at(0u);
    put(game, message, 0x4u);
    put(game, message + 0x4u, value1);
    const Ptr<s16> target = object->id_pointer;
    put(game, message + 0x8u, static_cast<u32>(*target));
    put(game, message + 0xCu, value2);
    put(game, message + 0x10u, value3);
    put(game, message + 0x14u, value4);
    put(game, message + 0x18u, value5);
    put(game, message + 0x1Cu, value6);
    put(game, message + 0x20u, value7);
    dispatch_record_message(game, static_cast<u32>(object->message_id), message);
}

// When `flag` is zero, forwards to 0x08AE4814 with the arguments after `flag` and the stack words moved up by one place;
// otherwise does nothing.
GT_FUNCTION(0x08AE493Cu, send_parameter_message_if_unflagged, Void, (Game &game, Ptr<Object_08AE3678> object, u32 value, u32 flag, u32 second, u32 level, u32 amount_a, u32 amount_b, u32 mode)) {
    Frame frame(game, 0x20u);
    const u32 offset = word(game, frame.at(0x20u));
    if (flag != 0u) {
        return;
    }
    const u32 stacked_second = word(game, frame.at(0x24u));
    const u32 stacked_third = word(game, frame.at(0x28u));
    const u32 stacked_fourth = word(game, frame.at(0x2Cu));
    put(game, frame.at(0u), stacked_second);
    put(game, frame.at(0x4u), stacked_third);
    put(game, frame.at(0x8u), stacked_fourth);
    send_packed_parameter_message(game, object, value, second, level, amount_a, amount_b, mode, offset);
}

// Calls the object's +0x34 handler and sends {0xD, a1, 1, answer} to 0x08AE85E8 with the signed half at object+0x1A.
GT_FUNCTION(0x08AE5B50u, send_command_13_mode_1, Void, (Game &game, Ptr<Object_08AE3678> object, u32 index)) {
    GT_FRAME(0x50u);
    const u32 answer = call_pointer(game, object->handler, {object}).v0;
    const u32 block = frame.at(0u);
    put(game, block, 0xDu);
    put(game, block + 0x4u, index);
    put(game, block + 0x8u, 1u);
    put(game, block + 0xCu, answer);
    dispatch_record_message(game, static_cast<u32>(object->message_id), block);
}

// Calls the object's +0x34 handler twice; returns the second answer.
GT_FUNCTION(0x08AE5BA8u, call_handler_twice, Void, (Game &game, Ptr<Object_08AE3678> object, u32 operand)) {
    GT_FRAME(0x10u);
    call_pointer(game, object->handler, {object, operand});
    call_pointer(game, object->handler, {object});
}

// Looks up record a0 (160-byte records, table pointer at 0x08D40978+0x24, count at +0x28) whose +0xC has bit 0 set;
// answers the record, or 0 (first reporting through 0x08AD83B8 when a1 is non-null and 0x08CDFB3C bit 1 is set).
GT_FUNCTION(0x08AE655Cu, get_active_record_2, Word, (Game &game, s32 index, u32 reporter)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE655C_table> table = pointer_cast<Object_08AE655C_table>(&g_pool_table);
    if (index >= 0) {
        const s32 last = static_cast<s32>(table->record_count - 1u);
        if (!(last < index)) {
            const Ptr<Object_08AE655C_result> record = table->f24 + static_cast<u32>(index) * 160u;
            if ((record->flags & 1u) != 0u) {
                return record;
            }
        }
    }
    if (reporter != 0u && (g_log_flags->flags & 2u) != 0u) {
        log_formatted_message(game, g_log_target, text_08C91908, 0x17Cu, text_08C91914);
    }
    return 0u;
}

// Reads the words at +4..+0x20 of the source record, runs 0x08AE753C on the object with the +4 word (shift 0) and 0x08ADC1CC
// on the +8 word; when that answers nonzero, 0x08AE7618 runs with the words (the +0xC one less 0x3E8) and a nonzero answer
// gets the +0x10 word stored at +0x40, then 0x08ADC230 runs on the +8 word. Returns the last call's answer.
GT_FUNCTION(0x08AE7CD8u, start_voice_group_from_offset_record, Word, (Game &game, Ptr<Object_08AE753C> object, Ptr<Object_08AE7CD8_1> source)) {
    GT_FRAME(0x30u);
    const u32 key = source->f4;
    const u32 kind = source->kind;
    const u32 mode_code = source->mode_code;
    const u32 stored = source->f10;
    const u32 first = source->f14;
    const u32 count = source->count;
    const u32 second = source->f1C;
    const u32 third = source->f20;
    release_matching_voice_groups(game, object, key, 0u);
    const u32 answer = try_add_record_reference(game, kind);
    if (answer != 0u) {
        const Ptr<Object_08AE740C> result = create_voice_group_from_record(game, object, key, kind, mode_code - 0x3E8u, first, count, second, third);
        if (result != 0u) result->f40 = stored;
        return release_record_reference(game, kind);
    }
    return answer;
}

} // namespace gt::game
