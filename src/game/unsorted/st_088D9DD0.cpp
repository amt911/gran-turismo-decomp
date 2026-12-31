// Structured rewrites of functions from 088D9DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D9DD0 {

using namespace gt::game::structured;

} // namespace st_088D9DD0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D9DD0;

// Forwards to the sub-object at self+0x5C8: while that word is set, 0x08917918(obj, 1) runs; it returns early when that
// result is 7, and again after a second call (on the same word) when the result is 6. Otherwise the object's vtable slot
// +0x30 is tail-called with (obj, self, a1); v0 is 0 when the word is unset, else the last call's result.
GT_FUNCTION(0x088D9DD0u, forward_to_attached_object, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088D9DD0_1> extra)) {
    u32 target = 0u;
    Ptr<Object_0888E77C_2> object = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0888E77C_2> first = self->observer;
        if (first == 0u) return;
        const u32 state = get_second_element_value(game, first);
        if (state == 7u) return;
        const u32 again = get_second_element_value(game, self->observer);
        if (again == 6u) return;
        object = self->observer;
        target = object->method_table->f30;
    }
    call_address(game, target, {object, self, extra});
}

// Forwards to the member at self+0x5C8: its virtual slot +0x18 with (member, 0), or 0 without a member.
GT_FUNCTION(0x088DA820u, call_member_query_with_zero, Word, (Game &game, Ptr<Object_088DA820> self)) {
    const Ptr<Object_088DA820_member> member = self->member;
    if (member == 0u) return 0u;
    const Ptr<Object_088DA820_table> table = member->table;
    const u32 method = table->method;
    return call_pointer(game, method, {member, 0u}).v0;
}

// Forwards to the member at self+0x5C8: its virtual slot +0x3C with (member, 0), or 0 without a member.
GT_FUNCTION(0x088DA850u, call_member_method_with_zero, Word, (Game &game, Ptr<Object_088DA850> self)) {
    const Ptr<Object_088DA850_member> member = self->member;
    if (member == 0u) return 0u;
    const Ptr<Object_088DA850_table> table = member->f0;
    const u32 method = table->method;
    return call_pointer(game, method, {member, 0u}).v0;
}

// 0x088D9F80(self, index) first; when it answers non-zero, v0 is the signed maximum of -1 and the word at
// word(self + 0xC0) + index * 760 + 0x1FC, else -1.
GT_FUNCTION(0x088DA9E0u, get_slot_value_or_minus_one, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    GT_FRAME(0x10u);
    const u32 offset = index * 760u;
    u32 best = 0xFFFFFFFFu;
    if (func_088D9F80(game, self) != 0u) {
        const Ptr<Object_088DA9E0_entry> entry = self->slot_table + offset;
        const u32 value = entry->slot_value;
        best = signed_of(value) > signed_of(best) ? value : best;
    }
    return best;
}

// The 64-bit time left until the deadline at word(self + 0x130) + 0x38 (v1:v0, capped at 60000); 0 once reached or when
// 0x088DAA84(self) answers non-zero; 60000 with no deadline.
GT_FUNCTION(0x088DAC34u, get_time_until_start, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 left = 0u;
    if (func_088DAA84(game, self) == 0u) {
        const u64 now = get_time_milliseconds(game, self);
        const Ptr<Object_088DC180> record = word(game, self + 0x130u);
        const u32 low = record->start_deadline_low;
        const u32 high = record->start_deadline_high;
        if ((low | high) == 0u) {
            left = 60000u;
        } else if (static_cast<u32>(now >> 32) < high || (static_cast<u32>(now >> 32) == high && static_cast<u32>(now) < low)) {
            const u32 difference = low - static_cast<u32>(now);
            const u32 borrow = low < difference ? 1u : 0u;
            const u32 difference_high = high - static_cast<u32>(now >> 32) - borrow;
            left = (difference_high != 0u || 60000u < difference) ? 60000u : difference;
        }
    }
    return pair(left, 0u);
}

// 0x088E4AA8(word(self + 0x640)) decides: the halfword at word(self + 0x130) + 0x10 is copied to its +0xA, or +0xA is
// cleared; then word(self + 0x640), when present, is tail-called as 0x088E4360(object, 0xB, 1, 0), else v0 = 0.
GT_FUNCTION(0x088DC718u, update_ready_count_target, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (is_query_true_and_both_flagged(game, self->race_session.channel.node.f4) != 0u) {
        const Ptr<Object_088DC180> record = word(game, self + 0x130u);
        record->state_records[0u].fA = record->target_count;
    } else {
        put16(game, word(game, self + 0x130u) + 0xAu, 0u);
    }
    const Ptr<Object_088DE24C_2> object = self->race_session.channel.node.f4;
    if (object == 0u) {
        return;
    }
    frame.close();
    func_088E4360(game, object);
}

// Message dispatch (self, kind, -, first, second, sixth, ...): kind 0 goes to the listener at self+0x134's virtual +0xC0
// with (listener, a1, first, second) (a1 = the fourth argument register), kind 1 tail-calls 0x088DA964(self, first, sixth,
// second), anything else answers 1.
GT_FUNCTION(0x088DC804u, dispatch_message_by_kind, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 kind, u32 sixth, u32 first, u32 second, Ptr<u32> pointer)) {
    if (kind == 0u) {
        const Ptr<Object_0888B208> listener = word(game, self + 0x134u);
        if (listener == 0u) return listener;
        return call_slot(game, listener, 0xC0u, {listener, *pointer, first, second}).v0;
    }
    if (kind == 1u) return clear_slot_flags_and_object(game, self, first);
    return 1u;
}

} // namespace gt::game

