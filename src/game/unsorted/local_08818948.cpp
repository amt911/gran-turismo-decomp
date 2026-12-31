// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 signed_remainder(s32 dividend, s32 divisor) {
    if (divisor == 0) return static_cast<u32>(dividend);
    if (dividend == static_cast<s32>(0x80000000u) && divisor == -1) return 0u;
    return static_cast<u32>(dividend % divisor);
}

void own_release_block(Game &game, u32 value, u32 release_argument) {
    const u32 inner = value - 0xCu;
    if (inner == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, value - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, inner);
}

// A counted-range description (two instances: 0x0881888C subtracts the range's ends, 0x08818948 adds them; a0 =
// destination, a1 = a count, a2 = a pointer to the holder pointer): with a positive count the holder (reported through
// 0x08A5BB7C(0x08C98D34) when null) answers the range's end through its virtual +0x3C and the start through 0x08817924,
// and 0x08A85B1C(sp + 4, end +/- start) describes it; otherwise 0x08A76AAC(sp, 0x08CF6ED8) builds an empty description.
// 0x08A5BAD8 assigns it to a0 unless it is its own frame cell and 0x08A5B9EC releases it.
u32 counted_range(Game &game, u32 out, s32 count, u32 holder_ref, bool sum) {
    GT_FRAME(0x20u);
    u32 cell = frame.at(0u);
    if (count > 0) {
        cell = frame.at(4u);
        const u32 object = word(game, holder_ref);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 end = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
        const u32 begin = func_08817924(game);
        adhoc_new_integer_object(game, cell, sum ? end + begin : end - begin);
    } else {
        Holder_copy_2(game, cell, &g_empty_holder);
    }
    if (out != cell) gt_core_holder_reset(game, out, word(game, cell));
    return gt_core_holder_destroy(game, cell);
}

enum class Field { SignedHalf, SignedByte };

u32 divide_through(Game &game, u32 self, u32 out, u32 holder_ref, u32 vtable_offset, u32 guard_text, Field kind) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 holder = word(game, holder_ref);
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, vtable_offset, {holder});
    holder = word(game, holder_ref);
    const u32 dividend = kind == Field::SignedHalf ? static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, self + 0x14u)))))
                                                   : static_cast<u32>(static_cast<s32>(static_cast<s8>((u8_at(game, self + 0x14u)))));
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 divisor = call_virtual(game, holder, vtable_offset, {holder}).v0;
    const u32 value = signed_remainder(static_cast<s32>(dividend), static_cast<s32>(divisor));
    adhoc_new_integer_object(game, address_of(local_0), value);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08818948u, MCalendar_gameDayToDay, Word, (Game &game, u32 out, s32 count, Ptr<Object_08818948_2> holder_ref)) {
    return counted_range(game, out, count, holder_ref, true);
}

// 0x08A1F520 (a1 = a selector, holder = a pointer to the holder pointer): selector 0 answers 0x08A4D2F0(word 0x08CF68E8),
// any selector other than 1 answers 1, and 1 releases the holder's object: its virtual +0xC writes into sp + 4,
// 0x08A4D2F0(0x08CF68E8, sp[1]) runs, and the block at sp[1] (reported through 0x08A5BB7C(0x08CAA480) when the holder is
// null) is freed through 0x08B60804(-1) and 0x08B8542C unless it is the shared empty 0x08D74FD0 or 0x08B60804 answers > 0.
GT_FUNCTION(0x08A1F520u, MAX_LAPTIME1000_UnloadLatinFont, Void, (Game &game, u32, Ptr<u8> which, Ptr<Object_08A1F520_2> holder)) {
    GT_FRAME(0x20u);
    if (which == 0u) {
        func_08A4D2F0(game, g_game_global, which);
        return;
    }
    if (which != 1u) {
        return;
    }
    const Ptr<Object_08A1F520_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->fC, {frame.at(4u), object});
    func_08A4D2F0(game, g_game_global, word(game, frame.at(4u)));
    own_release_block(game, word(game, frame.at(4u)), frame.at(0u));
}

// 0x08A24C50 (a0 = object): 0x08A237A8 runs, the blocks behind the pointers at +0x68 and +0x64 are released (the first
// with sp + 1 as the release argument, the second with sp), and the two members at +0x34 and +0x10 plus the object go
// through 0x08AB9194 / 0x08AB9194 / 0x08AB9118.
GT_FUNCTION(0x08A24C50u, func_08A24C50, Void, (Game &game, Ptr<Object_08A237A8> self)) {
    GT_FRAME(0x20u);
    free_buffer_3(game, self);
    own_release_block(game, self->second_release.f0, frame.at(1u));
    own_release_block(game, self->first_release.f0, frame.at(0u));
    Class_08CD5F28_destroy(game, address_of(self->f34));
    Class_08CD5F28_destroy(game, address_of(self->f10));
    func_08AB9118(game);
}

GT_FUNCTION(0x08A737ECu, divide_signed_half_member, Word, (Game &game, Ptr<Object_08A737EC> self, u32 out, u32, u32 holder_ref)) {
    return divide_through(game, self, out, holder_ref, 0x38u, text_08CB0BA8, Field::SignedHalf);
}

GT_FUNCTION(0x08A96560u, divide_signed_byte_through, Word, (Game &game, Ptr<Object_08A737EC> self, u32 out, u32, u32 holder_ref)) {
    return divide_through(game, self, out, holder_ref, 0x34u, text_08CB21E8, Field::SignedByte);
}

// 0x08A9FDA0 (a0 = object, a1 = an optional argument): a null argument comes from the word at +4 of the holder at
// 0x08CF6FDC; 0x08B85EB8(sp + 4, argument, sp + 1) builds a record, 0x08A6D2D4(sp + 8, sp + 4) copies it,
// 0x08A76ABC(a0, sp + 8) assigns it, 0x08A5B9EC(sp + 8) releases it and the block at sp + 4 is released. v0 = a0.
GT_FUNCTION(0x08A9FDA0u, assign_string_or_default_2, Word, (Game &game, u32 self, u32 argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (argument_value == 0u) argument_value = word(game, g_empty_symbol + 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), argument_value, frame.at(1u));
    StringObject_make(game, &local_8, &local_4);
    Holder_copy_3(game, self, &local_8);
    gt_core_holder_destroy(game, &local_8);
    own_release_block(game, local_4, frame.at(0u));
    return self;
}

} // namespace gt::game
