// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 unsigned_remainder(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    return dividend % divisor;
}

// -------------------------------------------------------------------------------------------------------------------------
// A counted-range description (two instances: 0x0881888C subtracts the range's ends, 0x08818948 adds them; a0 =
// destination, a1 = a count, a2 = a pointer to the holder pointer): with a positive count the holder (reported through
// 0x08A5BB7C(0x08C98D34) when null) answers the range's end through its virtual +0x3C and the start through
// 0x08817924 (a constant-argument stub, so its a0 is dead), and 0x08A85B1C(cell, end-start) describes it; otherwise
// 0x08A76AAC(cell, 0x08CF6ED8) builds an empty description. 0x08A5BAD8 assigns it to a0 unless it is its own frame
// cell and 0x08A5B9EC releases it. v0 = the last call's, as the asm leaves it.
u32 counted_range(Game &game, u32 out, s32 count, u32 holder_ref, bool sum) {
    GT_FRAME(0x20u);
    const u32 cell = count > 0 ? frame.at(4u) : frame.at(0u);
    if (count > 0) {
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

u32 release_cell(Game &game, u32 data, u32 flag, u32 empty_cell, u32 dispose) {
    u32 result = 0u;
    const u32 block = data - 0xCu;
    result = empty_cell;
    if (block == empty_cell) return result;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) <= 0) return call_address(game, dispose, {block, flag}).v0;
    return references;
}

} // namespace

GT_FUNCTION(0x0881888Cu, MCalendar_dayToGameDay, Word, (Game &game, u32 out, s32 count, Ptr<Object_0881888C_2> holder_ref)) {
    return counted_range(game, out, count, holder_ref, false);
}

GT_FUNCTION(0x088777E4u, set_child_flag_and_text_command, Void, (Game &game, Ptr<Object_088756F0> factory, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, slot, 4u);
    Tokenizer_start(game, &slot, text);
    const Ptr<u8> first_key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&slot));
    const u32 created = parse_text_or_one(game, factory, first_key);
    const u32 second_key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&slot));
    const Ptr<Object_08872150> found = find_named_child_two(game, factory, text_08CA0074);
    if (found != 0u) set_flag_and_text_2(game, found, created, second_key);
    release_cell(game, slot.f0, frame.at(0u), data_shared_empty_cell, 0x08B93554u);
}

// 0x088798D0 (a0 = a factory): the same temporary, 0x088756F0(factory, 0, key) and, when it answers, the found object's
// virtual at +0x1C; then the same release. v0 is 0x08D75298 on the untouched path.
GT_FUNCTION(0x088798D0u, call_method_on_named_item, Void, (Game &game, Ptr<Object_088756F0> factory, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, slot, 4u);
    Tokenizer_start(game, &slot, text);
    const Ptr<u8> key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&slot));
    const u32 found = find_by_name_and_qualifier(game, factory, 0u, key);
    if (found != 0u) call_virtual(game, found, 0x1Cu, {found});
    release_cell(game, slot.f0, frame.at(0u), data_shared_empty_cell, 0x08B93554u);
}

GT_FUNCTION(0x08AB1E50u, modulo_value_3, Word, (Game &game, Ptr<Object_08AB1E50> self, u32 out, u32, Ptr<Object_08AB1E50_3> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 holder = object->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0x44u, {holder});
    holder = object->holder;
    const u32 dividend = self->f14;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 divisor = call_virtual(game, holder, 0x44u, {holder}).v0;
    adhoc_new_integer_object(game, address_of(local_0), unsigned_remainder(dividend, divisor));
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
