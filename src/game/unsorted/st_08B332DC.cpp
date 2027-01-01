// Structured rewrites of functions from 08B332DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08B3.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes the lock 0x08D691D8 with 0x08B34D40, copies its words +0x10/+0x14 to the pair at `out` (a0), then tail-calls
// 0x08B34D80 with the lock.
GT_FUNCTION(0x08B332DCu, get_locked_word_pair, Void, (Game &game, Ptr<Object_08B332DC> out)) {
    constexpr Ptr<Object_08B332DC_lock> lock = pointer_cast<Object_08B332DC_lock>(&g_controller_sampling_state);
    {
        GT_FRAME(0x10u);
        enter_critical_section(game, pointer_cast<Object_08B2C2C8>(lock));
        const u32 low = lock->low_word;
        const u32 high = lock->high_word;
        out->low = low;
        out->high = high;
    }
    leave_critical_section(game, pointer_cast<Object_08B2C2C8>(lock));
}

// Sets the state at 0x08D69214 for `phase` (a0 = 0 or 1) when priority (a1) is 0xFFFF: tail-calls 0x08B34DA0 for phase 0
// and 0x08B34DA8 for phase 1. Otherwise returns 0xFFFF.
GT_FUNCTION(0x08B338ECu, construct_or_destroy_static, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B34DA8(game, &g_tracked_file_table_lock);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) func_08B34DA0(game);
}

// Calls 0x08B33898 on `object` (a0) under the lock 0x08D69214 (0x08B34D40 / 0x08B34D80): returns 1 when the lookup
// result is non-negative, else 0.
GT_FUNCTION(0x08B33A7Cu, is_handle_in_table, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    enter_critical_section(game, &g_tracked_file_table_lock);
    const u32 found = find_key_position(game, object);
    leave_critical_section(game, &g_tracked_file_table_lock);
    return (~found) >> 31;
}

// Runs the setup sequence on a fresh frame (0x08B34DA8, 0x08B34D40, 0x08B34D80, 0x08B34DA0), storing the negated
// word at 0x08D69270 into 0x08CE0DA0 before 0x08B34D80.
GT_FUNCTION(0x08B34228u, store_negated_event_count, Void, (Game &game)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B2C2C8, local_0, 0u);
    func_08B34DA8(game, &local_0);
    enter_critical_section(game, &local_0);
    const u32 negated = 0u - g_power_mode_event_count;
    g_08CE0DA0 = negated;
    leave_critical_section(game, &local_0);
    func_08B34DA0(game);
}

// Applies `mode` (a1): 1 runs the setup sequence (bumping the counter at 0x08D69270 into 0x08CE0DA0), 2 or a negative
// mode calls 0x08B34228; then calls every handler in the list at 0x08D77404 (handler at +8 of the entry, mode, value
// at +0xC). Returns 0.
GT_FUNCTION(0x08B34270u, notify_mode_handlers, Word, (Game &game, u32, u32 mode)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08B2C2C8, local_0, 0u);
        if (mode == 1u) {
            func_08B34DA8(game, &local_0);
            enter_critical_section(game, &local_0);
            const u32 count = g_power_mode_event_count + 1u;
            g_08CE0DA0 = count;
            g_power_mode_event_count = count;
            leave_critical_section(game, &local_0);
            func_08B34DA0(game);
        } else if (mode == 2u || signed_of(mode) < 0) {
            store_negated_event_count(game);
        }
        Ptr<Object_08B34270_node> node = g_mode_handlers;
        while (node != 0u) {
            const Ptr<Object_08B34270_entry> entry = node->entry;
            const u32 handler = entry->handler;
            if (handler != 0u) call_pointer(game, handler, {mode, entry->context});
            node = node->next;
        }
    }
    return 0u;
}

// Sets the state at 0x08D69278 for `phase` (a0 = 0 or 1) when priority (a1) is 0xFFFF: tail-calls 0x08B28DC4 for phase 0
// and 0x08B28DCC for phase 1. Otherwise returns 0xFFFF.
GT_FUNCTION(0x08B3553Cu, construct_or_destroy_static_mutex, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return LightMutex_create(game, &g_08D69278);
        return 0xFFFFu;
    }
    if (phase != 0u) return 0xFFFFu;
    if (priority == 0xFFFFu) return LightMutex_delete_mutex(game, &g_08D69278);
    return 0xFFFFu;
}

// Reads one character with 0x08B38A14 (-1 at end). If it is a digit, reads the digit run through 0x08B38938 into a
// stack buffer, converts it with 0x08B77BFC and stores the word at `out` (a1). Then calls 0x08B388FC(self) (a0 = self).
// Returns 1 when a character was read, 0 at the end.
GT_FUNCTION(0x08B38A84u, read_optional_number, Word, (Game &game, Ptr<Object_08B388FC> self, Ptr<Object_08B38A84_1> out)) {
    u32 result = 0u;
    {
        GT_FRAME(0x40u);
        const u32 buffer = frame.at(0u);
        const s32 first = signed_of(read_next_non_space_char(game, self));
        if (first != -1) {
            if (static_cast<u32>(first - 0x30) < 10u) {
                u32 cursor = buffer;
                s32 digit = first;
                for (;;) {
                    *Ptr<u8>{cursor} = static_cast<u32>(digit);
                    ++cursor;
                    digit = signed_of(get_next_escaped_char(game, self));
                    if (digit == -1 || static_cast<u32>(digit - 0x30) >= 10u) break;
                }
                *Ptr<u8>{cursor} = 0u;
                const u32 value = func_08B77BFC(game, buffer);
                out->f0 = value;
            }
            step_back_utf8_char(game, self);
            result = 1u;
        }
    }
    return result;
}

} // namespace gt::game
