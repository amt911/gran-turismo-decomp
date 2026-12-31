// Structured rewrites of functions from 08AE0104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE0104 {

using namespace gt::game::structured;

namespace {

// The value limited to [-0x80, 0x80], both ends included.
static u32 clamp_to_128_838(u32 value) {
    const s32 number = signed_of(value);
    if (number < -0x80) return static_cast<u32>(-0x80);
    return number < 0x80 ? value : 0x80u;
}

// A list node whose word at +8 is negative ends its list: the node, or 0 for such a node. v0 keeps the sign test.
static u32 live_node_838(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const bool ended = s32_at(rt, node + 8u) < 0;
    give(ctx, ended ? 1u : 0u);
    return ended ? 0u : node;
}

} // namespace

} // namespace st_08AE0104
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE0104;

// Clamps the two values (a1, a2) to [-0x80, 0x80], converts each with 0x08ADFC5C and hands them to 0x08AE006C with the object (a0).
GT_FUNCTION(0x08AE0104u, set_xy_from_integers, Word, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 first = clamp_to_128_838(a1);
    const u32 second = clamp_to_128_838(a2);
    GT_FRAME(0x10u);
    const u32 first_converted = func_08ADFC5C(game, first);
    const u32 second_converted = func_08ADFC5C(game, second);
    return set_clamped_xy(game, object, first_converted, second_converted);
}

// Forwards the first three arguments to 0x08AE0830 with 0 as the fourth argument.
GT_FUNCTION(0x08AE0814u, replace_entry_block_default, Word, (Game &game, u32 index, u32 first, u32 count, u32, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    GT_FRAME(0x10u);
    return replace_entry_block(game, index, first, count, 0u, fifth, sixth, seventh, eighth);
}

// Clamps the two values (a1, a2) to [-0x80, 0x80], converts each with 0x08ADFC5C and hands them to 0x08AE22E8 with the object (a0).
GT_FUNCTION(0x08AE2434u, set_clamped_category_levels, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 first = clamp_to_128_838(a1);
    const u32 second = clamp_to_128_838(a2);
    GT_FRAME(0x10u);
    const u32 first_converted = func_08ADFC5C(game, first);
    const u32 second_converted = func_08ADFC5C(game, second);
    set_category_levels(game, object, first_converted, second_converted);
}

// Clamps two floats (f12, f13) to the limits at 0x08CB6118..0x08CB6114 (NaN becomes the upper one), scales them by the float at
// 0x08CB611C and passes the truncated values to 0x08AE22E8 with the object (a0).
GT_FUNCTION(0x08AE24B0u, set_category_levels_from_floats, Void, (Game &game, u32 object, u32, u32, u32, u32, u32, u32, u32, float first, float second)) {
    GT_FRAME(0x10u);
    const float highest = g_category_levels_highest;
    const float lowest = g_category_levels_lowest;
    if (!(first < highest)) first = highest;
    else if (first < lowest) first = lowest;
    if (!(second < highest)) second = highest;
    else if (second < lowest) second = lowest;
    const float scale = g_category_levels_scale;
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(second, scale)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(first, scale)));
    set_category_levels(game, object, first_scaled, second_scaled);
}

// Sends the pair {0x15, a1}, built on the stack, to 0x08AE85E8 for the target held at object (a0) +0x98.
GT_FUNCTION(0x08AE2980u, send_command_21, Word, (Game &game, Ptr<Object_08AE2980> object, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    const u32 target = object->target;
    put(game, frame.at(0x0u), 0x15u);
    put(game, frame.at(0x4u), value);
    return dispatch_record_message(game, target, frame.at(0x0u));
}

// Free space of the buffer (a0): the capacity at +0x44 minus the used span from +0x40 to +0x48.
GT_FUNCTION(0x08AE30A8u, func_08AE30A8, Word, (Game &game, Ptr<Object_08AE30A8> buffer)) {
    const u32 used = buffer->f48 - buffer->start_offset;
    return buffer->capacity - used;
}

// Calls 0x08ADAB0C with the signed halfword at object (a0) +0x1C.
GT_FUNCTION(0x08AE313Cu, get_record_filled_size, Word, (Game &game, Ptr<Object_08AE313C> object, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    return get_filled_size(game, static_cast<u32>(object->f1C));
}

// Calls 0x08AE3604 with a0 and the word at a1 +4.
GT_FUNCTION(0x08AE3AECu, free_voices_for_message, Word, (Game &game, Ptr<Object_08AE3158> object, Ptr<Object_08AE3AEC_1> source, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    return free_voices_by_key(game, object, source->key);
}

// Flags (byte +0x5A) entries of the list at 0x08D40938: every entry of a node whose head matches (id at *(a0+0x24), a1, a2),
// and in other nodes the entries that match those three themselves.
GT_FUNCTION(0x08AE4230u, flag_matching_entries, Void, (Game &game, Ptr<Object_08AE3678> query, u32 key, u32 extra)) {
    const u32 first_node = g_voice_list;
    const Ptr<s16> id_address = query->id_pointer;
    Ptr<Object_08AE4230_node> node = live_node_838(game.rt, game.ctx, first_node);
    const u32 id = static_cast<u32>(*id_address);
    while (node != 0u) {
        const Ptr<Object_08AE4230_head> head = node->head;
        bool node_matches = false;
        if (head != 0u && static_cast<u32>(head->f12) == id && head->key == key) {
            node_matches = head->extra == extra;
        }
        for (Ptr<Object_08AE4230_entry> entry = live_node_838(game.rt, game.ctx, node->first_entry); entry != 0u;
             entry = live_node_838(game.rt, game.ctx, entry->next)) {
            if (node_matches || (static_cast<u32>(entry->f18) == id &&
                                 static_cast<u32>(entry->key) == key &&
                                 static_cast<u32>(entry->extra) == extra)) {
                entry->f5A = 1u;
            }
        }
        node = live_node_838(game.rt, game.ctx, node->f4);
    }
}

// The first argument, or the second one when the first is zero.
GT_FUNCTION(0x08AE4BA4u, func_08AE4BA4, Word, (Game &, u32 preferred, u32 fallback)) {
    return preferred != 0u ? preferred : fallback;
}

// Handles the next code byte of a stream object (a1): the high nibble picks the command, the low one is its operand.
// a0 goes to the 0x80 / 0x90 commands; a non-zero a2 sets byte +0x55 on an unknown command. Returns 0 only when 0xB0 fails.
GT_FUNCTION(0x08AE5D60u, process_next_stream_event, Word, (Game &game, u32 value, Ptr<Object_08AE3678> object, u32 flag)) {
    GT_FRAME(0x30u);
    const u32 read_method = object->read_method;
    const u32 previous_position = object->current_position;
    u32 code;
    if ((call_pointer(game, read_method, {object}).v0 & 0x80u) != 0u) {
        const u32 fetched = call_pointer(game, object->handler, {object}).v0;
        code = fetched & 0xFFu;
        object->f54 = fetched;
    } else {
        code = object->f54;
    }
    const u32 command = code & 0xF0u;
    const u32 operand = code & 0xFu;
    if (command >= u32(object->command_min) && command <= u32(object->command_max) && operand >= u32(object->operand_min) &&
        operand <= object->operand_max) {
        const u32 high_byte = call_pointer(game, object->f30, {object, 1u}).v0 << 8;
        const u32 peek_method = object->f30;
        // v0 still holds the shifted high byte at this call: an empty method hands it back
        low_word_before(game, high_byte);
        const u32 low_byte = call_address(game, peek_method, {object, 0u}).v0;
        const u32 packed = code << 16 | high_byte | low_byte;
        const Ptr<Object_08AE3708_slots> table = object->current_entry->slots;
        push_entry_queue_item(game, table->queue_id, packed);
    }
    switch (command) {
    case 0x80u:
        send_channel_note_command(game, value, object, operand, 0u);
        break;
    case 0x90u:
        send_channel_note_command(game, value, object, operand, 1u);
        break;
    case 0xA0u:
        call_handler_twice(game, object, operand);
        break;
    case 0xB0u:
        if (handle_control_change(game, object, operand) == 0u) {
            object->current_position = previous_position;
            object->clock = 0u;
            return 0u;
        }
        break;
    case 0xC0u:
        send_command_13_mode_1(game, object, operand);
        break;
    case 0xD0u:
        call_handler(game, object, operand);
        break;
    case 0xE0u:
        send_command_13_mode_5(game, object, operand);
        break;
    case 0xF0u:
        read_stream_event(game, object, operand);
        break;
    default:
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x9AAu, text_08C918EC, code);
        }
        if (flag != 0u) object->stop_flag = 1u;
        call_pointer(game, object->handler, {object});
        break;
    }
    return 1u;
}

} // namespace gt::game

