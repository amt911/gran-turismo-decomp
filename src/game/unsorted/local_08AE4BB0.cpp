// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 evaluate(Game &game, u32 self, u32 deflt) {
    return evaluate_value_node(game, self, deflt);
}

void keep_message(Game &game, u32 self, u32 saved) {
    put(game, self + 0x48u, saved);
    put(game, self + 0x4Cu, 0u);
}

u32 div_lo(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(dividend) / static_cast<s32>(divisor));
}

u32 div_hi(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<u32>(static_cast<s32>(dividend) % static_cast<s32>(divisor));
}

} // namespace

// Dispatch a SESQ message object's opcode (a0 = interpreter context, a1 = message object, a2 = unknown-message flag).
GT_FUNCTION(0x08AE4BB0u, execute_sequence_command, Word, (Game &game, Ptr<Object_08AE3158> context, Ptr<Object_08AE3678> message, u32 flag)) {
    Frame frame(game, 0x50u);
    const u32 saved = message->current_position;  // s4: restored by the arms that keep the message

    u32 token;
    for (;;) {
        token = call_pointer(game, message->handler, {message}).v0;
        if ((token & 0xF0u) >= 0xA0u) break;
        // Below 0xA0 the object is a compound message: expand it through fn_38 while it reports progress, else give up.
        if (static_cast<s32>(call_pointer(game, message->f38, {message}).v0) <= 0) {
            return 0u;
        }
    }

    switch (token) {  // the original indexes the table at 0x08C91574 by token - 0xB0 (< 0x50); anything else is the default arm
    case 0xB0u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        (void)evaluate(game, message, 0u);
        request_voice_start(game, context, message, value1, value2, value3);
        return 1u;
    }
    case 0xB1u: {
        const u32 value1 = evaluate(game, message, 0u);
        send_value_to_owner_voices(game, context, message, value1, 0u);
        return 1u;
    }
    case 0xB2u: {
        const u32 value1 = evaluate(game, message, 0u);
        send_value_to_owner_voices(game, context, message, value1, 1u);
        return 1u;
    }
    case 0xB3u: {
        const u32 value1 = evaluate(game, message, 0u);
        if (get_code_if_in_chain(game, context, message, value1) == 0u) {
            return 1u;
        }
        keep_message(game, message, saved);
        return 0u;
    }
    case 0xC0u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        const u32 value4 = evaluate(game, message, 0u);
        const u32 value5 = evaluate(game, message, 0u);
        const u32 value6 = evaluate(game, message, 0u);
        send_timed_table_message(game, message, value1, value2, value3, value4, value5, value6);
        return 1u;
    }
    case 0xC1u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        send_two_value_message(game, message, value1, value2, value3);
        return 1u;
    }
    case 0xC2u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0xCu);
        const u32 value3 = evaluate(game, message, 0xCu);
        const u32 value4 = evaluate(game, message, 0u);
        send_three_value_message(game, message, value1, value2, value3, value4);
        return 1u;
    }
    case 0xC3u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        const u32 value4 = evaluate(game, message, 0u);
        const u32 value5 = evaluate(game, message, 0u);
        const u32 value6 = evaluate(game, message, 0u);
        const u32 value7 = evaluate(game, message, 0u);
        const u32 value8 = evaluate(game, message, 0u);
        const u32 value9 = evaluate(game, message, 0u);
        const u32 value10 = evaluate(game, message, 0u);
        const u32 value11 = evaluate(game, message, 0u);
        put(game, frame.at(0u), value8);
        put(game, frame.at(4u), value9);
        put(game, frame.at(8u), value10);
        put(game, frame.at(0xCu), value11);
        send_parameter_message_if_unflagged(game, message, value1, value2, value3, value4, value5, value6, value7);
        return 1u;
    }
    case 0xD0u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        const u32 value4 = evaluate(game, message, 0x1000u);
        send_type_0_message(game, message, value1, value2, value3, value4);
        return 1u;
    }
    case 0xD1u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        send_value_message(game, message, value1, 0u, value2);
        return 1u;
    }
    case 0xD2u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        send_value_message(game, message, value1, 1u, value2);
        return 1u;
    }
    case 0xD3u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        if (value2 == 0u) {
            // a0 is the signed halfword at +0x1A of the message object.
            const u32 half = static_cast<u32>(message->message_id);
            if ((find_key_status(game, half, value1) & 1u) != 0u) {
                keep_message(game, message, saved);
                return 0u;
            }
            return 1u;
        }
        if (value2 != 1u) {
            return 1u;
        }
        if (has_voice_with_key(game, message, value1) == 0u) {
            return 1u;
        }
        keep_message(game, message, saved);
        return 0u;
    }
    case 0xD4u:
    case 0xD5u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0x1000u);
        const u32 value4 = evaluate(game, message, 0x80u);
        const u32 value5 = evaluate(game, message, 0u);
        const u32 value6 = evaluate(game, message, 0u);
        const u32 value7 = evaluate(game, message, 0u);
        if (token == 0xD4u) {
            send_type_1_message(game, message, value1, value2, value3, value4, value5, value6, value7);
        } else {
            send_type_4_message(game, message, value1, value2, value3, value4, value5, value6, value7);
        }
        return 1u;
    }
    case 0xE0u:
    case 0xE1u:
    case 0xE2u:
    case 0xE3u:
    case 0xE4u:
    case 0xE5u:
    case 0xE6u:
    case 0xE7u:
    case 0xE8u: {
        // The arithmetical message: fn_34 answer t, fn_08AE3D30(self, t & 0xF) picks the destination, and the two
        // operands come from the evaluations that follow.
        const u32 t = call_pointer(game, message->handler, {message}).v0;
        const u32 destination = read_bcd_number(game, message, t & 0xFu);
        const u32 left = evaluate(game, message, 0u);
        const u32 right = evaluate(game, message, 0u);
        const u32 kind = t & 0xF0u;
        if (kind != 0x30u && kind != 0x40u) {  // a target that is neither the sequence nor a data register
            return 1u;
        }
        u32 value = left;
        switch (token - 0xE0u) {
        case 0x0u: break;                                        // s5 alone
        case 0x1u: value = left + right; break;
        case 0x2u: value = left - right; break;
        case 0x3u: value = left * right; break;                  // mult: the low word
        case 0x4u: value = div_lo(left, func_08AE4BA4(game, right, 1u)); break;  // the divisor is func_08AE4BA4(s6, 1)
        case 0x5u: value = div_hi(left, func_08AE4BA4(game, right, 1u)); break;
        case 0x6u: value = left & right; break;
        case 0x7u: value = left | right; break;
        default: value = left ^ right; break;
        }
        if (kind == 0x30u) {
            set_table_word(game, destination, value);
        } else {
            set_indexed_variable(game, message, destination, value);
        }
        return 1u;
    }
    case 0xF0u:
        return 1u;
    case 0xF1u: {
        const u32 value1 = evaluate(game, message, 0u);
        add_scaled_time(game, message, value1);
        return 1u;
    }
    case 0xF2u: {
        const u32 value1 = evaluate(game, message, 0u);
        if (jump_to_position(game, message, value1, saved) != 0u) {
            return 0u;
        }
        return 1u;
    }
    case 0xF3u: {
        const u32 value1 = evaluate(game, message, 0u);
        push_loop_point(game, message, value1);
        return 1u;
    }
    case 0xF4u: {
        if (advance_control_change_slot(game, message) != 0u) {
            return 1u;
        }
        keep_message(game, message, saved);
        return 0u;
    }
    case 0xF5u:
    case 0xF6u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        // 0xF5 returns when the two differ; 0xF6 when they are equal.
        const bool same = value1 == value2;
        if (token == 0xF5u ? !same : same) {
            return 1u;
        }
        if (jump_to_position(game, message, value3, saved) != 0u) {
            return 0u;
        }
        return 1u;
    }
    case 0xF7u:
    case 0xF8u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        // 0xF7 leaves when !(r1 < r2); 0xF8 leaves when r2 < r1. Both signed (`slt`).
        const bool ordered = token == 0xF7u ? static_cast<s32>(value1) < static_cast<s32>(value2)
                                         : static_cast<s32>(value2) < static_cast<s32>(value1);
        if (token == 0xF7u ? !ordered : ordered) {
            return 1u;
        }
        if (jump_to_position(game, message, value3, saved) != 0u) {
            return 0u;
        }
        return 1u;
    }
    case 0xF9u: {
        const u32 value1 = evaluate(game, message, 0u);
        const Ptr<Object_08AE3708_current_entry> owner = message->current_entry;
        push_entry_queue_item(game, owner->slots->queue_id, value1);
        return 1u;
    }
    case 0xFAu: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        flag_matching_entries(game, message, value1, value2);
        return 1u;
    }
    case 0xFBu: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        mark_matching_voices(game, message, value1, value2, value3);
        return 1u;
    }
    case 0xFEu: {
        (void)evaluate(game, message, 0u);
        if ((g_log_flags->flags & 4u) != 0u) {  // the debug flag's bit 2 traces the message
            print_formatted_message(game, text_08C9156C);
        }
        return 1u;
    }
    case 0xFFu:
        message->stop_flag = 1u;
        return 1u;
    default: {
        if ((g_log_flags->flags & 1u) != 0u) {  // the debug flag's bit 0 logs the unknown message
            log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x7FFu, text_08C91550);
        }
        if (flag != 0u) message->stop_flag = 1u;
        return 1u;
    }
    }
}

} // namespace gt::game
