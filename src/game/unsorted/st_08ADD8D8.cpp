// Structured rewrites of functions from 08ADD8D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADD8D8 {

using namespace gt::game::structured;

} // namespace st_08ADD8D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADD8D8;

// Returns entry number a0 (0x100 bytes each, table at 0x08D40674) when it is in use and free to take, else 0. With a1 != 0 a
// failure is reported through 0x08AD83B8.
GT_FUNCTION(0x08ADDCD4u, get_available_entry, Word, (Game &game, s32 index, u32 report)) {
    GT_FRAME(0x10u);
    constexpr Ptr<Object_08ADDCD4_table> table = pointer_cast<Object_08ADDCD4_table>(&g_settings_pool);
    if (index >= 0 && signed_of(table->f28 - 1u) >= index) {
        const Ptr<Object_08ADDF88> entry = table->f24 + static_cast<u32>(index) * 0x100u;
        if ((entry->flags & 1u) != 0u && (entry->node_flags[0u].f1 & 2u) == 0u && entry->stage <= 0) {
            return entry;
        }
    }
    if (report != 0u && (g_log_flags->flags & 2u) != 0u) {
        log_formatted_message(game, g_log_target, text_08C90FE4, 0x5Bu, text_08C90FF0, report, static_cast<u32>(index));
    }
    return 0u;
}

// Finds the object for (owner, 0x08C9114C) and sets its signed 16-bit fields +0x24/+0x26 to x/y clamped to [-0x1000, 0x1000];
// when either differs, the object is refreshed with 0x08ADDF88(object, 1). v0: 0x1000 with no object, else the last field read or the refresh result.
GT_FUNCTION(0x08AE006Cu, set_clamped_xy, Word, (Game &game, u32 owner, s32 x, s32 y)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> object = get_available_entry(game, owner, text_08C9114C);
    if (object == 0u) return 0x1000u;
    const u32 clamped_x = static_cast<u32>(x < -0x1000 ? -0x1000 : (x < 0x1000 ? x : 0x1000));
    const u32 clamped_y = static_cast<u32>(y < -0x1000 ? -0x1000 : (y < 0x1000 ? y : 0x1000));
    s32 current = s16(object->x);
    bool changed = current != signed_of(clamped_x);
    if (!changed) {
        current = s16(object->y);
        changed = current != signed_of(clamped_y);
    }
    const u32 result = static_cast<u32>(current);
    if (changed) {
        object->x = clamped_x;
        object->y = clamped_y;
        return store_scaled_sine_values(game, object, 1u);
    }
    return result;
}

// Takes the node 0x08AE2C98 returns (a1 = 0); when there is one, 0x08AE3BE8 runs on (self, 0x08CDFC6C), the node is unlinked
// from its ring when alone (links at +0/+4), its +0xC is cleared and it is linked into the ring headed by 0x08D40944.
// v0 is the word at node +4 after the linking (0 when there is no node).
GT_FUNCTION(0x08AE2FE8u, release_active_record, Void, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE2FE8_after> node = get_active_record(game, self, 0u);
    if (node == 0u) return;
    dispatch_message_by_code(game, self, &g_active_record_release_message);
    const Ptr<Object_08AE2FE8_after> next = node->next;
    node->fC = 0u;
    if (next != node) {
        const Ptr<Object_08AE2FE8_after> after = node->after;
        next->after = after;
        const Ptr<Object_08AE2FE8_after> previous = node->after;
        node->after = node;
        previous->next = next;
        node->next = node;
    }
    const Ptr<Object_08AE2FE8_after> head = g_active_record_head;
    node->after = pointer_cast<Object_08AE2FE8_after>(&g_active_record_head);
    head->after = node;
    const Ptr<Object_08AE2FE8_after> link = node->after;
    node->next = head;
    link->next = node;
}

// Object in a0: counter at +0x6C, flag byte at +0x5A, entry at +0x10 whose +0x10 is a slot list. A negative counter is an
// error (logged when bit 0 of 0x08CDFB3C is set, result 1); the flag byte just decrements the counter. Otherwise the slot
// list index (signed half at +0xEA) and limit (+0xEC) decide whether a slot is taken: the share at +0xF0 scaled by
// 0x08CB6124 is subtracted from +0x4C and bit 0x100 is set on entry +0xC; then the byte at +0x70 of the counter cell is
// used to pick word(+0x74 + counter*4) into +0x48 or decrement the counter. Returns 1 or 0 in v0.
GT_FUNCTION(0x08AE3708u, advance_control_change_slot, Word, (Game &game, Ptr<Object_08AE3678> self)) {
    GT_FRAME(0x10u);
    const u32 counter = self->loop_count;
    if (signed_of(counter) < 0) {
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x275u, text_08C91508);
        }
        return 1u;
    }
    if (self->f5A != 0) {
        self->loop_count = counter - 1u;
        return 1u;
    }
    const Ptr<Object_08AE3708_current_entry> entry = self->current_entry;
    const Ptr<Object_08AE3708_slots> slots = entry->slots;
    const s32 index = slots->index;
    bool slot = true;
    u32 cursor = counter;
    if (index >= 0) {
        const u32 answer = get_entry_value_2(game, static_cast<u32>(index));
        const s32 limit = slots->limit;
        slot = limit < signed_of(answer);
        if (slot) {
            const float share = psp_mul(slots->share, g_control_change_share);
            const u32 amount = static_cast<u32>(gt::trunc_word(share));
            const u32 total = self->clock;
            const Ptr<Object_08AE3708_current_entry> current_entry = self->current_entry;  // read again after the call
            self->clock = total - amount;
            current_entry->flags |= 0x100u;
            cursor = self->loop_count;
        }
    }
    if (!slot) {
        return 0u;
    }
    const Ptr<Object_08AE3708_cell> cell = cursor + self;
    const u32 byte = cell->f70;
    const s32 tag = signed_of(static_cast<u32>(static_cast<s8>(byte)));
    bool take = tag < 0;
    if (!take) {
        cell->f70 = byte - 1u;
        take = tag > 0;
    }
    if (take) {
        self->current_position = self->f74[cursor];
    } else {
        self->loop_count = cursor - 1u;
    }
    return 1u;
}

// a0 = the object, a1 = a code, a2 = a value; v0 = 1 on the error paths, else 0: code -1 sets the byte at +0x55 and
// answers 1; code -2 stores the value at +0x48 and a zero at +0x4C, answering 1. A code of 0 up to word(+0x44) - 1
// (signed) makes +0x48 = word(+0x40) + code and answers 0; any other code, and every negative one, is logged when bit 0
// of 0x08CDFB3C is set (0x08AD83B8(word(0x08CDFB40), 0x08C9145C, 0x484, 0x08C91538)) and answers 1.
GT_FUNCTION(0x08AE417Cu, jump_to_position, Word, (Game &game, Ptr<Object_08AE3678> object, u32 code, u32 value)) {
    GT_FRAME(0x10u);
    if (code == 0xFFFFFFFFu) {
        object->stop_flag = 1u;
        return 1u;
    }
    if (code == 0xFFFFFFFEu) {
        object->current_position = value;
        object->clock = 0u;
        return 1u;
    }
    if (signed_of(code) >= 0 && signed_of(code) <= signed_of(object->length - 1u)) {
        object->current_position = object->start_position + code;
        return 0u;
    }
    if ((g_log_flags->flags & 1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x484u, text_08C91538, code);
    }
    return 1u;
}

} // namespace gt::game

