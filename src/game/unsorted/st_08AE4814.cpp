// Structured rewrites of functions from 08AE4814 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Packs its arguments (a0 object, a1 value, flag flag, a3 level, t0/t1 amounts, t2 mode, t3 offset and the three words on the
// caller's stack) into a 0x10 record in the frame and sends it to 0x08AE4568 or 0x08AE85E8.
GT_FUNCTION(0x08AE4814u, send_packed_parameter_message, Void,
            (Game &game, Ptr<Object_08AE3678> object, u32 value, u32 flag, s32 level, s32 amount_a, s32 amount_b, u32 mode, s32 offset)) {
    Frame frame(game, 0x50u);
    const u32 record = frame.at(0u);
    // The caller's stack words, just above the frame.
    const u32 stacked = word(game, frame.at(0x50u));
    const s32 stacked_amount = s32_at(game, frame.at(0x54u));
    const u32 flag_a = flag == 1u ? 1u : 0u;
    const u32 level_bits = level < 0 ? 0u : static_cast<u32>(std::min<s32>(level, 0x7F));
    const u32 amount_a_bits = amount_a < 0 ? 0u : static_cast<u32>(std::min<s32>(amount_a, 0xF));
    const u32 amount_b_bits = amount_b < 0 ? 0u : static_cast<u32>(std::min<s32>(amount_b, 0xF));
    u32 mode_bits;
    u32 offset_bits;
    if (offset < 0) {
        mode_bits = mode == 1u ? 6u : 2u;
        offset_bits = static_cast<u32>(offset + 0x7F);
    } else {
        mode_bits = mode == 1u ? 4u : 0u;
        offset_bits = static_cast<u32>(0x7F - offset);
    }
    const u32 flag_b = stacked == 1u ? 1u : 0u;
    const u32 tail_bits = stacked_amount < 0 ? 0u : static_cast<u32>(std::min<s32>(stacked_amount, 0x1F));
    const u32 first_word = (flag_a << 15) | (level_bits << 8) | (amount_a_bits << 4) | amount_b_bits;
    const u32 second_word = (mode_bits << 13) | (offset_bits << 6) | (flag_b << 5) | tail_bits;
    put(game, record, 0x10u);
    put(game, record + 0x4u, value);
    const u32 stacked_extra = word(game, frame.at(0x58u));
    put(game, record + 0x8u, first_word);
    put(game, record + 0xCu, second_word);
      // a callee that leaves v0 alone gives this back
    if (stacked_extra != 0u) {
        send_to_same_id_voices(game, object, record);
    } else {
        dispatch_record_message(game, static_cast<u32>(object->message_id), record);
    }
}

// (a0 < 0x20, a1 < 3, a2, a3 >= a2): checks the bounds, adds the row's words +0xC/+0x10 to a2 and a3 and stores the sums at the
// ((a1*32 + a0)*16 + 0x08D40A38) record's +0x8C..+0x98, answering that base; reports through 0x08AD83B8 on failure.
GT_FUNCTION(0x08AE9630u, set_entry_subrange, Void, (Game &game, u32 index, u32 row_index, u32 low, u32 high)) {
    GT_SHARED_FRAME(0x10u);
    bool failed = index >= 0x20u || row_index >= 3u;
    if (!failed && signed_of(high) < signed_of(low)) failed = true;
    if (!failed) {
        const Ptr<Object_08AE9630_row> row = &g_numbered_entry_table + row_index * 16u;
        const u32 low_word = row->low_word;
        const u32 high_word = row->high_word;
        const u32 sum_a2 = low_word + low;
        const u32 sum_a3 = low_word + high;
        const bool bad = signed_of(sum_a2) < signed_of(low_word) || signed_of(high_word) < signed_of(sum_a2) ||
                         signed_of(sum_a3) < signed_of(low_word) || signed_of(high_word) < signed_of(sum_a3);
        if (bad) {
            failed = true;
        } else {
            const Ptr<Object_08AE9630_base> base = ((row_index * 32u + index) * 16u) + &g_numbered_entry_table;
            base->sum_a2_copy = sum_a2;
            base->f90 = sum_a3;
            base->range_count = sum_a3 - sum_a2 + 1u;
            base->sum_a2 = sum_a2;
        }
    }
    if (failed) {
        const u32 reporting = g_log_flags->flags & 1u;
        if (reporting != 0u) {
              // a callee that leaves v0 alone gives this back
            log_formatted_message(game, g_logger->log_handle, text_08C91AB4, 0xB2u, text_08C91ABC, index, row_index, low, high);
        }
    }
}

} // namespace gt::game
