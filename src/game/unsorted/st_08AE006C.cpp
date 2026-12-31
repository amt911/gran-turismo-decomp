// Structured rewrites of functions from 08AE006C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Formats the message at 0x08B373EC into the frame buffer with format (a0) and the variadic arguments a2..t3 plus f12,
// then 0x08ADFC5C clamps a1 to [-0x80, 0x80] and 0x08AE1280 is called with the buffer, its result, the message and f12.
GT_FUNCTION(0x08AE1418u, set_levels_by_formatted_name, Void,
            (Game &game, u32 format, u32 amount, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, float value)) {
    GT_SHARED_FRAME(0x440u);
    GT_LOCAL(s8, buffer, 0u);
    GT_LOCAL(u32[6], message, 0x428u);
    message[0] = extra2;
    message[1] = extra3;
    message[2] = extra4;
    message[3] = extra5;
    message[4] = extra6;
    message[5] = extra7;
    gt_libc_vsprintf(game, address_of(buffer), format, address_of(message[0]));
    const s32 signed_amount = signed_of(amount);
    const u32 clamped = static_cast<u32>(signed_amount < -0x80 ? -0x80 : (signed_amount < 0x80 ? signed_amount : 0x80));
    const u32 result = func_08ADFC5C(game, clamped);
    set_levels_by_name(game, &buffer, result, value);
}

// Formats the message at 0x08B373EC into the frame buffer with format (a0) and the variadic arguments a1..t3, then calls
// 0x08AE1280 with the buffer, the volume (f12) clamped and scaled to an integer, the message and f13.
GT_FUNCTION(0x08AE1498u, set_float_levels_by_formatted_name, Void,
            (Game &game, u32 format, u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7, float volume, float value)) {
    GT_SHARED_FRAME(0x440u);
    GT_LOCAL(s8, buffer, 0u);
    GT_LOCAL(u32[7], message, 0x424u);
    message[0] = extra1;
    message[1] = extra2;
    message[2] = extra3;
    message[3] = extra4;
    message[4] = extra5;
    message[5] = extra6;
    message[6] = extra7;
    gt_libc_vsprintf(game, address_of(buffer), format, address_of(message[0]));
    const float lowest = g_float_levels_lowest;
    float level = lowest;
    if (volume < lowest) {
        const float other = g_float_levels_other;
        level = volume < other ? other : volume;
    }
    const float scaled = level * g_float_levels_scale;
    const u32 truncated = static_cast<u32>(gt::trunc_word(scaled));
    set_levels_by_name(game, &buffer, truncated, value);
}

// Looks up the record (36 bytes each) at table 0x08D40930 index (a0) in the range word(+0x28); when its +0xC has bit 0 set
// the record is returned. Otherwise, with a1 != 0 and bit 1 of 0x08CDFB3C set, the error is logged; v0 is 0.
GT_FUNCTION(0x08AE2C98u, get_active_record, Word, (Game &game, s32 index, u32 complain)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE2C98_table> table = pointer_cast<Object_08AE2C98_table>(&g_voice_system);
    if (index >= 0) {
        const s32 last = signed_of(table->count - 1u);
        if (!(last < index)) {
            const Ptr<Object_08AE2C98_result> record = table->records + static_cast<u32>(index) * 36u;
            if ((record->fC & 1u) != 0u) {
                return record;
            }
        }
    }
    if (complain != 0u && (g_log_flags->flags & 2u) != 0u) {
        log_formatted_message(game, g_log_target, text_08C9145C, 0xC3u, text_08C91468);
    }
    return 0u;
}

// Returns the unsigned byte at (0x08ADA9A0's result for the signed half at object +0x1C) + offset (a1).
GT_FUNCTION(0x08AE30E0u, get_record_byte_at_offset, Word, (Game &game, Ptr<Object_08AE30E0> object, u32 offset, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 base = get_read_pointer(game, static_cast<u32>(object->read_index));
    return u8_at(game, base + offset);
}

// Reads one byte through 0x08ADACC8 into a one-byte stack buffer for the signed half at object +0x1C, and returns it.
GT_FUNCTION(0x08AE3110u, read_byte_from_ring_buffer, Word, (Game &game, Ptr<Object_08AE3110> object, u32, u32, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    put8(game, buffer, 0u);
    read_from_ring_buffer_2(game, static_cast<u32>(object->buffer_index), buffer, 1u, fourth, fifth, sixth, seventh, eighth);
    return u8_at(game, buffer);
}

// Calls 0x08AE4120 on self with f12 = the float at 0x08CB6128 and adds its result to the word at self +0x4C.
GT_FUNCTION(0x08AE4144u, add_scaled_time, Void, (Game &game, Ptr<Object_08AE3678> self, u32 time)) {
    GT_FRAME(0x10u);
    const u32 result = scale_time_by_factor(game, self, time, g_add_scaled_time_factor);
    self->clock += result;
}

// a0 = the object, a1-a3 and t0-t3 = the values of a message: a 1 goes at message +0, the signed half at word(+0x24) +0
// goes at +8 and the register arguments a1, a2, a3, t0, t1, t2, t3 fill +4, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20; then
// 0x08AE85E8 is called with the signed half at object +0x1A and the message.
GT_FUNCTION(0x08AE44C8u, send_type_1_message, Void,
            (Game &game, Ptr<Object_08AE3678> object, u32 extra1, u32 extra2, u32 extra3, u32 extra4, u32 extra5, u32 extra6, u32 extra7)) {
    GT_FRAME(0x50u);
    const u32 message = frame.at(0u);
    const u32 kind = static_cast<u32>(*object->id_pointer);
    put(game, message, 1u);
    put(game, message + 4u, extra1);
    put(game, message + 8u, kind);
    put(game, message + 0xCu, extra2);
    put(game, message + 0x10u, extra3);
    put(game, message + 0x14u, extra4);
    put(game, message + 0x18u, extra5);
    put(game, message + 0x1Cu, extra6);
    put(game, message + 0x20u, extra7);
    dispatch_record_message(game, static_cast<u32>(object->message_id), message);
}

} // namespace gt::game
