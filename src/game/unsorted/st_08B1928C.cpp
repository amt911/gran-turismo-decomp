// Structured rewrites of functions from 08B1928C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the name (a1) in the scope's list at scope+0xC using strcmp; on a miss, with recurse_word (low byte) set, retries in the
// parent scope at scope+0x30. Returns the matching list node, or 0.
GT_FUNCTION(0x08B1928Cu, find_scope_entry_by_name, Word, (Game &game, Ptr<Object_08B1928C> scope, Ptr<u8> name, u32 recurse_word)) {
    u32 recurse = recurse_word & 0xFFu;
    for (;;) {
        GT_FRAME(0x20u);
        Ptr<Object_08B1928C_result> entry = scope->head;
        if (entry == 0u) {
            return 0u;
        }
        while (entry != 0u) {
            if (gt_libc_strcmp(game, entry->name, name) == 0u) {
                return entry;
            }
            entry = entry->next;
        }
        if (recurse == 0u) return 0u;
        scope = scope->parent_scope;
        if (scope == 0u) return 0u;
        recurse = 1u;
    }
}

// out = record (a0): when *a1 is set and a2 is non-null, calls 0x08B194E0(out, *a1, *(a1+4), a2, a3); otherwise clears the record at out.
// Returns out.
GT_FUNCTION(0x08B19538u, fill_record_from_source, Void, (Game &game, Ptr<Object_08B194E0> out, Ptr<Object_08B19538_1> source, u32 other, u32 extra)) {
    GT_FRAME(0x10u);
    const u32 value = source->f0;
    if (value != 0u && other != 0u) {
        fill_record_or_clear(game, out, value, source->f4, other, extra);
    } else {
        out->f0 = 0u;
        out->f4 = 0u;
        out->f8 = 0u;
    }
}

// Calls 0x08B34888(self), clears byte self+0x2C, then tail-calls 0x08B34B24(self).
GT_FUNCTION(0x08B1A088u, clear_flag_locked_2, Void, (Game &game, Ptr<Object_08B1A088> self)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, address_of(self->lock));
        put8(game, self + 0x2Cu, 0u);
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// Allocates a 0x30-byte object (0x08B62344), runs 0x08B28D34(object), sets flags +0x2C = 1 and +0x2D = 0, stores it at *self,
// then allocates a 0x10-byte control block (vtable 0x08CD9310, counts 1/1, object at +0xC) stored at self+4 and
// tail-calls 0x08B8E380(self+4, object, object, 1).
GT_FUNCTION(0x08B1A2ACu, Class_08CD9310_construct, Void, (Game &game, Ptr<Object_08B1A0B4> self)) {
    Ptr<Object_08B1A088> object = 0u;
    {
        GT_FRAME(0x10u);
        object = static_cast<u32>(operator_new(game, 0x30u));
        RecursiveLock_reset(game, address_of(object->lock));
        put8(game, object + 0x2Cu, 1u);
        put8(game, object + 0x2Du, 0u);
        self->f0 = object;
        const Ptr<Object_08C4E810> block = static_cast<u32>(operator_new(game, 0x10u));
        block->method_table = pointer_cast<Object_08B1A17C_table>(methods_08CD9310);
        block->use_count = 1u;
        block->weak_count = 1u;
        block->owned_object = object;
        self->shared = block;
    }
    ignore_variadic_arguments(game, self + 4u, object, object, 1u);
}

// With phase (a0) 1 or 0 and priority (a1) 0xFFFF, tail-calls 0x08B1A5B4 or 0x08B1A3F4 with 0x08D6896C; returns 0xFFFF.
GT_FUNCTION(0x08B1A5E8u, init_or_destroy_global, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B1A5B4(game, &g_08D6896C);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) func_08B1A3F4(game, pointer_cast<Object_08B19F60>(&g_08D6896C));
}

// With mode (value) 1 or 0 and argument (argument) 0xFFFF, runs the startup sequence for that mode and tail-calls 0x08C19CEC or 0x08C19C60;
// otherwise returns 0xFFFF for mode 1/0 and 1 for any other mode.
GT_FUNCTION(0x08B1A904u, func_08B1A904, Word, (Game &game, u32 value, u32 argument)) {
    {
        GT_FRAME(0x10u);
        const u32 mode = value;
        const u32 argument_value = argument;
        if (mode == 1u) {
            if (argument_value != 0xFFFFu) return 0xFFFFu;
            Class_08CD0E18_construct(game, &g_system_config, text_08CB5344);
            LightMutex_create(game, &g_shutdown_lock);
            frame.close();
            return Class_08CD0E30_construct(game, &g_exit_game_flag_object, text_08CB5354, 0u);
        }
        if (mode != 0u) return 1u;
        if (argument_value != 0xFFFFu) return 0xFFFFu;
        Class_08CD0E30_destroy(game, &g_exit_game_flag_object);
        LightMutex_delete_mutex(game, &g_shutdown_lock);
        frame.close();
        return Class_08CD0E18_destroy(game, &g_system_config);
    }
}

// Copies up to count (a2) 16-bit items from the stream state seeded with source (a1) into dst (a0) via
// 0x08B1AE1C(&state, 1); a zero item is stored and ends the copy. Returns 0 when a zero item ended it, dst otherwise.
GT_FUNCTION(0x08B1AEACu, convert_utf8_to_utf16_bounded, Void, (Game &game, Ptr<u16> dst, Ptr<s8> source, s32 remaining)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), source);
    Ptr<u16> at = dst;
    while (remaining > 0) {
        --remaining;
        const u32 item = decode_utf8_character(game, frame.at(0u), 1u) & 0xFFFFu;
        *at = item;
        ++at;
        if (item == 0u) {
            return;
        }
    }
}

// Reads a record at a0 (s16 at +0, bytes at +2 and +3) and tail-calls 0x08B1B2F4 with them.
GT_FUNCTION(0x08B1B40Cu, func_08B1B40C, Word, (Game &game, Ptr<Object_08B1B40C> record)) {
    return convert_date_to_day_number(game, static_cast<u32>(s16(record->year)), record->month, record->day);
}

// Reads three bytes at a0 and tail-calls 0x08B1B5E0 with them.
GT_FUNCTION(0x08B1B60Cu, func_08B1B60C, Word, (Game &game, Ptr<Object_08B1B60C> record)) {
    return convert_hms_to_seconds(game, record->hours, record->minutes, record->f2);
}

// Calls 0x08B1BE58(a1), then 0x08B1BAA4(self, result); returns the first result when the second is nonzero, else -1.
GT_FUNCTION(0x08B1BE60u, get_value_if_accepted, Word, (Game &game, Ptr<u32> self, Ptr<Object_08B1BE58> a1)) {
    GT_FRAME(0x10u);
    const u32 first_result = func_08B1BE58(game, a1);
    const u32 second_result = func_08B1BAA4(game, self, first_result);
    return second_result != 0u ? first_result : 0xFFFFFFFFu;
}

// When a1 is set, stores 0x08B1BE60(self, a1) into self+8.
GT_FUNCTION(0x08B1BF1Cu, store_accepted_value, Void, (Game &game, Ptr<Object_08B1BF1C> self, Ptr<Object_08B1BE58> other)) {
    GT_FRAME(0x10u);
    if (other != 0u) {
        const u32 result = get_value_if_accepted(game, address_of(self->f0), other);
        self->accepted_value = result;
    }
}

// Calls 0x08B28DC4(self + 0x98), then tail-calls 0x08B28DC4(self).
GT_FUNCTION(0x08B1BFACu, delete_both_mutexes_2, Void, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x98u);
    }
    LightMutex_delete_mutex(game, self);
}

} // namespace gt::game
