// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Builds the value of the text at 0x08C8CFE8 with the word at `holder` and hands it to 0x089D72D0 for `self`.
GT_FUNCTION(0x089D7580u, set_easing_type_from_name, Word, (Game &game, Ptr<Object_089D72D0> self, Ptr<Object_089D7580_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, slot, 0u);
    set_entries_and_count_2(game, &slot, data_easing_type_names);
    const u32 value = get_value_or_default(game, pointer_cast<Object_08B209C4>(&slot), holder->default_value, 0u);
    return set_easing_type(game, self, value);
}

// Signed quotient [self+0x19C] / [self+0x158], or -1 when the numerator is negative or the divisor is not positive.
GT_FUNCTION(0x089E4EA0u, compute_horizontal_cursor_position, Word, (Game &game, Ptr<Object_089E4EA0> self)) {
    const s32 numerator = self->numerator;
    if (numerator < 0) return 0xFFFFFFFFu;
    const s32 divisor = self->divisor;
    if (divisor <= 0) return 0xFFFFFFFFu;
    return static_cast<u32>(quotient(numerator, divisor));
}

// Signed remainder [self+0x19C] % [self+0x158], or -1 when the numerator is negative or the divisor is not positive.
GT_FUNCTION(0x089E4EC8u, compute_vertical_cursor_position, Word, (Game &game, Ptr<Object_089E4EC8> self)) {
    const s32 numerator = self->numerator;
    if (numerator < 0) return 0xFFFFFFFFu;
    const s32 divisor = self->divisor;
    if (divisor <= 0) return 0xFFFFFFFFu;
    return static_cast<u32>(remainder(numerator, divisor));
}

// isInstanceOf(object, class): whether the object's class (its virtual at +0x24) is `cls` or derives from it, following the
// chain of parents at +0x38, each with a non-zero +4. Name evidence: it is called before every cast.
GT_FUNCTION(0x08A76F20u, gt_game_isInstanceOf, Word, (Game &game, u32 object, u32 cls)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A76F20_current> current = call_virtual(game, object, 0x24u, {object}).v0;
    if (current == 0u) return 0u;
    if (current == cls) return 1u;
    for (Ptr<Object_08A76F20_parent> parent = current->parent; parent != 0u; parent = parent->f38) {
        if (parent->f4 == 0u) break;
        if (parent == cls) return 1u;
    }
    return 0u;
}

// While the busy flag is set: runs the pump callback and waits.
GT_FUNCTION(0x08B2EFF8u, pump_until_idle, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 busy = g_global_thread_busy;
    if (busy == 0u) return 0u;
    u32 pump = methods_08CE0C7C[0u];
    while (busy != 0u) {
        const GuestResult left = call_pointer(game, pump, {});
        advance_counter_and_wake(game, &g_pump_counter, left.a1, 0xFFFFFFFFu, 0xFFFFFFFFu);
        busy = g_global_thread_busy;
        pump = methods_08CE0C7C[0u];
    }
    return pump;
}

// Printf-style report: the first argument is unused, the other seven are the values. Hands their stack copy to 0x08B3DF80,
// then to the hook at 0x08D694F0 (if installed) with the message at 0x08CB563C.
GT_FUNCTION(0x08B3A5E8u, report_formatted_message, Void, (Game &game, u32, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[7], local_24, 0x24u);
    local_24[0] = first;
    local_24[1] = second;
    local_24[2] = third;
    local_24[3] = fourth;
    local_24[4] = fifth;
    local_24[5] = sixth;
    local_24[6] = seventh;
    local_0 = address_of(local_24[0]);
    func_08B3DF80(game);
    const u32 hook = g_report_message_hook;
    if (hook != 0u) call_pointer(game, hook, {text_08CB563C, local_0, 0u});
}

// Copies `count` 0x28-byte records from `source` to `dest`, giving each the vtable 0x08CCE6E0. A null dest skips the copy
// while the pointer still advances.
GT_FUNCTION(0x08BE6C50u, fill_40_byte_record_copies, Void, (Game &game, Ptr<Object_08BE6BD4_2> dest, u32 count, Ptr<Object_089D76A8> source)) {
    if (count == 0u) return;
    u32 copied = 0u;
    do {
        copied += 1u;
        if (dest != 0u) {
            const float field_0c = source->element[0u].fC;
            const float field_10 = source->element[0u].f10;
            const u32 field_04 = source->element[0u].f4[0u];
            const u32 field_08 = source->element[0u].f4[1u];
            const float field_14 = source->element[0u].f14;
            const float field_18 = source->element[0u].f18;
            const float field_1c = source->element[0u].f1C;
            dest->f4 = field_04;
            dest->f8 = field_08;
            dest->fC = field_0c;
            dest->f10 = field_10;
            dest->f14 = field_14;
            dest->f18 = field_18;
            dest->f1C = field_1c;
            const float field_20 = source->element[0u].f20;
            const float field_24 = source->element[0u].f24;
            dest->method_table = methods_08CCE6E0;
            dest->f20 = field_20;
            dest->f24 = field_24;
        }
        ++dest;
    } while (count != copied);
}

} // namespace gt::game
