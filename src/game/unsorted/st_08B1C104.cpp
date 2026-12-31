// Structured rewrites of functions from 08B1C104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1C104 {

using namespace gt::game::structured;

} // namespace st_08B1C104
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B1C104;

// Sets bit (index & 31) of the word at ptr; returns 1 in v0.
GT_FUNCTION(0x08B1C104u, set_bit_2, Word, (Game &game, Ptr<Object_08B1BE30> ptr, u32 index)) {
    const u32 bit = 1u << (index & 31u);
    const u32 value = ptr->key;
    ptr->key = bit | value;
    return 1u;
}

// Calls 0x08B1BE38 on key, then 0x08B1C140(self, first_result); returns first_result when the second is nonzero, else -1.
GT_FUNCTION(0x08B1C158u, get_value_if_accepted_2, Word, (Game &game, Ptr<u32> self, Ptr<Object_08B1BE38> key)) {
    GT_FRAME(0x10u);
    const u32 first_result = func_08B1BE38(game, key);
    const u32 second = func_08B1C140(game, self, first_result);
    return second != 0u ? first_result : 0xFFFFFFFFu;
}

// When arg is nonzero, stores 0x08B1C1A4(self) at self+8 and 0x08B1C158(self, arg) at self+0xC.
GT_FUNCTION(0x08B1C218u, cache_value_for_key, Void, (Game &game, Ptr<Object_08B1BE30> self, Ptr<Object_08B1BE38> arg)) {
    GT_FRAME(0x10u);
    if (arg != 0u) {
        self->first_index = find_key_value_with_fallback(game, address_of(self->key), arg);
        self->second_index = get_value_if_accepted_2(game, address_of(self->key), arg);
    }
}

// Calls 0x08B1C2B4(self) and stores -1 at self+8 and self+4; returns -1.
GT_FUNCTION(0x08B1C2BCu, func_08B1C2BC, Void, (Game &game, Ptr<Object_08B1C2BC> self)) {
    GT_FRAME(0x10u);
    func_08B1C2B4(game, self);
    self->f8 = 0xFFFFFFFFu;
    self->slot_index = 0xFFFFFFFFu;
}

// Sets bit (index & 31) of the word at ptr; returns 1 in v0.
GT_FUNCTION(0x08B1C324u, set_bit_3, Word, (Game &game, Ptr<Object_08B1BE50> ptr, u32 index)) {
    const u32 bit = 1u << (index & 31u);
    const u32 value = ptr->flags;
    ptr->flags = bit | value;
    return 1u;
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A30; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B1C388u, func_08B1C388, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) Class_08CD9340_construct_2(game, &g_counter_1);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) Class_08CD9340_destroy(game, &g_counter_1);
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A50; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B1C40Cu, func_08B1C40C, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) Class_08CD9340_construct_2(game, &g_counter_2);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) Class_08CD9340_destroy(game, &g_counter_2);
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A70; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B1C4A4u, func_08B1C4A4, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) Class_08CD9340_construct_2(game, &g_counter_3);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) Class_08CD9340_destroy(game, &g_counter_3);
}

// Calls 0x08B34D40(self+4); stores at self+0x10/0x14 a 64-bit amount (hi, lo): as it is when positive or hi==0&&lo!=0, else self-amount;
// calls 0x08B34D80(self+4); tail-calls 0x08B1C68C(self, a1, lo, hi).
GT_FUNCTION(0x08B1C820u, advance_counter_and_wake, Void, (Game &game, Ptr<Object_08B1C500> self, u32 arg1, u32 lo, u32 hi)) {
    GT_FRAME(0x20u);
    enter_critical_section(game, address_of(self->critical_section));
    bool subtract;
    if (signed_of(hi) > 0) subtract = false;
    else if (hi != 0u) subtract = true;
    else subtract = (lo == 0u);
    if (subtract) {
        const u32 low = self->counter_low;
        const u32 high = self->counter_high;
        const u32 difference = low - lo;
        const u32 borrow = low < difference ? 1u : 0u;
        lo = difference;
        hi = (high - hi) - borrow;
    }
    self->counter_low = lo;
    self->counter_high = hi;
    leave_critical_section(game, address_of(self->critical_section));
    frame.close();
    remove_entries_up_to_key(game, self, arg1, lo, hi);
}

// Variadic format wrapper: puts the six values in a va_list on the stack, formats into the buffer of `self` (+0) with its size (+4),
// then calls 0x08B1CB80(self).
GT_FUNCTION(0x08B1CCC0u, format_string, Word, (Game &game, Ptr<Object_08B1262C> self, u32 format, u32 value_1, u32 value_2, u32 value_3, u32 value_4, u32 value_5, u32 value_6)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[6], local_28, 0x28u);
    local_28[0] = value_1;
    local_28[1] = value_2;
    local_28[2] = value_3;
    local_28[3] = value_4;
    local_28[4] = value_5;
    local_28[5] = value_6;
    local_0 = address_of(local_28[0]);
    gt_libc_vsnprintf(game, self->buffer, self->capacity, format, address_of(local_28[0]));
    return terminate_and_update_length(game, self);
}

// Variadic format wrapper: puts the six values in a va_list on the stack, formats into the buffer of `self` (+0) from the offset at +8,
// with what is left of its size (+4), then calls 0x08B1CB80(self).
GT_FUNCTION(0x08B1CD20u, append_formatted_string, Word, (Game &game, Ptr<Object_08B1262C> self, u32 format, u32 value_1, u32 value_2, u32 value_3, u32 value_4, u32 value_5, u32 value_6)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[6], local_28, 0x28u);
    const u32 offset = self->length;
    const u32 size = self->capacity;
    const Ptr<u8> buffer = self->buffer;
    local_28[0] = value_1;
    local_28[1] = value_2;
    local_28[2] = value_3;
    local_28[3] = value_4;
    local_28[4] = value_5;
    local_28[5] = value_6;
    local_0 = address_of(local_28[0]);
    gt_libc_vsnprintf(game, buffer + offset, size - offset, format, address_of(local_28[0]));
    return terminate_and_update_length(game, self);
}

} // namespace gt::game

