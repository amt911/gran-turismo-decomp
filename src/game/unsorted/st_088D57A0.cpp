// Structured rewrites of functions from 088D57A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (holder, first, second): 0x089312DC(bswap(word(*holder + 0x2C)), bswap(word(*holder + 0x28))) runs and its answer is the fourth
// argument of the tail call 0x08B3767C(first, second, 0x08CA0AAC, answer).
GT_FUNCTION(0x088D5FDCu, format_database_string, Void, (Game &game, Ptr<Object_088D5FDC> self, u32 first, u32 second)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088D5FDC_record> record = self->record;
        const u32 high = __builtin_bswap32(record->high_word);
        const u32 low = __builtin_bswap32(record->low_word);
        result = get_database_string_for_key(game, low, high);
    }
    gt_libc_snprintf(game, first, second, text_08CA0AAC, result);
}

// (holder, first, second): like 0x088D5FDC, the fourth argument of the tail call 0x08B3767C is the answer of 0x089312DC and the
// format is 0x08CA0AB4.
GT_FUNCTION(0x088D6048u, format_database_string_alternate, Void, (Game &game, Ptr<Object_088D5FDC> self, u32 first, u32 second)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088D5FDC_record> record = self->record;
        const u32 high = __builtin_bswap32(record->high_word);
        const u32 low = __builtin_bswap32(record->low_word);
        result = get_database_string_for_key(game, low, high);
    }
    gt_libc_snprintf(game, first, second, text_08CA0AB4, result);
}

// (holder): 0x0892FFE0(bswap(word(*holder + 0x2C)), bswap(word(*holder + 0x28)), 0x08CE9BE8, 0x40) runs; v0 = 0x08CE9BE8 unless
// it answers 0, then 0.
GT_FUNCTION(0x088D60B4u, get_string_by_record_ids, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088D5AA8_result> record = self->inner;
    const u32 high = __builtin_bswap32(record->course_code_high);
    const u32 low = __builtin_bswap32(record->course_code_low);
    const u32 answer = copy_string_by_ids(game, low, high, table_record_id_string_buffer, 0x40u);
    return answer == 0u ? 0u : table_record_id_string_buffer.address;
}

// (object, key): 0x088D4D88(object) gives a table; with no table v0 = key. Otherwise the key is searched among the first four
// big-endian halfwords of the table: v0 = index of the first match, 0xFFFFFFFF if none, v1 = table + 2 * index (or table + 8).
GT_FUNCTION(0x088D6294u, find_key_in_first_four, Word, (Game &game, Ptr<Object_08861CB0_1> object, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<u16> table = func_088D4D88(game, object);
    if (table == 0u) {
        return key;
    }
    Ptr<u16> cursor = table;
    u32 result = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 raw = *cursor;
        const s32 sign_extended = signed_of(__builtin_bswap32(raw)) >> 16;
        ++cursor;
        if (key == static_cast<u32>(sign_extended)) {
            result = index;
            break;
        }
    }
    return result;
}

// (object, a1, a2, a3): when word(object + 0x640) is set, 0x088F8A14(word(object + 0x14C)) gives the fourth argument and the tail
// call is 0x088E4878(word(object + 0x640), a1, a2, result, a3); otherwise the tail call is 0x088DD714(object, a1, a2, a3).
GT_FUNCTION(0x088D69D0u, forward_or_set_up_race_entry, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 first, u32 second, u32 third)) {
    bool active = false;
    u32 slot;
    u32 mapped;
    {
        GT_FRAME(0x20u);
        slot = object->race_session.channel.node.f4;
        if (slot != 0u) {
            active = true;
            mapped = func_088F8A14(game, word(game, object + 0x14Cu), first);
        }
    }
    if (active) func_088E4878(game, slot, first, second, mapped, third);
    else set_up_race_entry_if_allowed(game, object, first, second);
}

// (object): word(object + 0x640) zero returns it as 0. Otherwise 0x088E5218(slot) runs; when it is non-zero the byte at
// word(object + 0x130) + 0x1B is incremented, and 0x088E51D0(slot, that byte) is tail-called.
GT_FUNCTION(0x088D6AD0u, send_confirmation_code, Void, (Game &game, Ptr<Object_088D6AD0> object)) {
    u32 slot;
    u32 counter;
    {
        GT_FRAME(0x10u);
        slot = object->child;
        if (slot == 0u) {
            return;
        }
        if (is_match_confirmed(game, pointer_cast<u32>(Ptr<Object_088E49D8>(slot))) != 0u) {
            const Ptr<Object_088D6AD0_counter> record = object->counter;
            record->confirmation_code_count += 1u;
        }
        counter = object->counter;
        slot = object->child;
    }
    send_code_and_clear_flag(game, slot, Ptr<Object_088D6AD0_counter>(counter)->confirmation_code_count);
}

// (object, a1, a2, a3, t0): word(object + 0x640) zero returns 0. Otherwise 0x088D9B9C(object, a1) gives a record; if its +0x1C is
// 1 the tail call is 0x088E46DC(slot, word(record + 0x2E4), a2, a3, t0), else v0 = 1.
GT_FUNCTION(0x088D7658u, forward_slot_call_to_listener, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 first, u32 second, u32 third, u32 fourth)) {
    Ptr<Object_088D7658_record> result = 0u;
    bool tail = false;
    u32 slot;
    u32 offset;
    {
        GT_FRAME(0x20u);
        slot = object->race_session.channel.node.f4;
        if (slot == 0u) {
            return 0u;
        }
        const Ptr<Object_088D7658_record> record = get_slot(game, object, first); result = record;
        if (record->call_kind == 1u) {
            tail = true;
            slot = object->race_session.channel.node.f4;
            offset = record->f2E4;
        } else {
            result = 1u;
        }
    }
    if (tail) return func_088E46DC(game, slot, offset, second, third, fourth);
    return result;
}

// (object, index): 0 when index is negative or not below 0x088D9F80(object, index). Otherwise looks at the record at
// word(object + 0xC0) + index * 760: when word(object + 0x640) is set and the record's +0x1C is 1, or byte +0x2B4 is zero and
// word +0x2C8 is not 1, answers 0. Else selector = word(record + 0x1FC): >= 0 calls 0x088DE8D4(object, selector) then
// 0x088DE8D4(object, index); -1 or -3 calls 0x088DE8D4(object, index); anything else answers 0. v0 = the last call's answer.
GT_FUNCTION(0x088D7D04u, withdraw_entry_and_linked, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 index)) {
    GT_FRAME(0x10u);
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(func_088D9F80(game, object))) {
        const u32 scaled = ((index << 7) - (index << 5) - index) << 3;
        const Ptr<Object_088D7D04_record> record = object->slot_table + scaled;
        bool blocked = false;
        if (object->race_session.channel.node.f4 != 0u && record->entry_kind == 1u) blocked = true;
        if (!blocked && !(record->f2B4 == 0u && record->f2C8 != 1u)) {
            const s32 selector = record->selector;
            if (selector >= 0) {
                withdraw_entry(game, object, static_cast<u32>(selector));
                withdraw_entry(game, object, index);
            } else if (selector == -1 || selector == -3) {
                withdraw_entry(game, object, index);
            }
        }
    }
}

// (object, a1, t2, a3, t0): 0x088D876C(object, a1), 0x088D8074(object, t2, a2, a3), then tail call 0x088D80C0(object, t0).
GT_FUNCTION(0x088D88A8u, notify_menu_layout_change, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 first, u32 second, u32 third, u32 fourth, u32, u32 sixth)) {
    {
        GT_FRAME(0x20u);
        release_binding_2(game, object, first);
        notify_object_and_clear_words(game, object, sixth, second, third);
    }
    func_088D80C0(game, object);
}

// (object, clear, stop): byte(object + 0x5B4) = 0; when clear (low byte) is non-zero word(object + 0x640) = 0; 0x08B3457C runs on
// object + 0xC8 (v0 = its answer); when the old word +0x640 was non-zero and stop (low byte) is zero the tail call is
// 0x088E4160(object + 0xC8).
GT_FUNCTION(0x088D9BBCu, stop_race_session_and_unlock, Void, (Game &game, Ptr<Object_08865F04_2> object, u32 clear_word, u32 stop_word)) {
    const u32 clear = clear_word & 0xFFu;
    const u32 stop = stop_word & 0xFFu;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088DE24C_2> old = object->race_session.channel.node.f4;
        object->lock_busy = 0u;
        if (clear != 0u) object->race_session.channel.node.f4 = 0u;
        gt_libc_page_heap_heap_unlock(game, object + 0xC8u);
        tail = old != 0u && stop == 0u;
    }
    if (tail) func_088E4160(game);
}

} // namespace gt::game
