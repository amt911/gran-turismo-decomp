// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Script method "read a member of a native object": if mode is 1, takes the object of `source` with `fetch`, converts the script value held
// by `holder` (its virtual method +0x3C) with `convert`, boxes the result with `box` and stores it in `target`. Returns 1 for
// other modes, else what releasing the last holder leaves.
u32 convert_object_member(Game &game, u32 target, u32 source, u32 mode, u32 holder, void (*fetch)(Game &, u32, u32),
                          u32 (*convert)(Game &, u32, u32), void (*box)(Game &, u32, u32)) {
    if (mode != 1u) return 1u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, result, 0u);
    GT_LOCAL(u32, slot, 4u);
    fetch(game, address_of(slot), source);
    const u32 object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 script_value = word(game, holder);
    if (script_value == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, script_value, 0x3Cu, {script_value}).v0;
    box(game, address_of(result), convert(game, object, value));
    if (target != address_of(result)) gt_core_holder_reset(game, target, result);
    gt_core_holder_destroy(game, &result);
    return gt_core_holder_destroy(game, &slot);
}

} // namespace

// Script method MUpdateContext_getLastPadButtonState: see convert_object_member.
GT_FUNCTION(0x08979240u, MUpdateContext_getLastPadButtonState, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, with_words<mUpdateContext_holder_from>, with_words<func_08977280>, adhoc_new_integer_object);
}

// Script method MListBox_getItemVisibleValue: see convert_object_member.
GT_FUNCTION(0x089D11E4u, MListBox_getItemVisibleValue, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, with_words<mListBox_holder_from>, with_words<get_record_flag_bit17_locked>, adhoc_new_bool_object);
}

// Script method MListBox_getItemVisibleEvent: see convert_object_member.
GT_FUNCTION(0x089D12B0u, MListBox_getItemVisibleEvent, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, with_words<mListBox_holder_from>, with_words<get_record_flag_bit18_locked>, adhoc_new_bool_object);
}

// Script method MListBox_getItemUpdate: see convert_object_member.
GT_FUNCTION(0x089D137Cu, MListBox_getItemUpdate, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, with_words<mListBox_holder_from>, with_words<get_item_flags_locked>, adhoc_new_integer_object);
}

// Script method MListBox_getItemActive: see convert_object_member.
GT_FUNCTION(0x089D1448u, MListBox_getItemActive, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, with_words<mListBox_holder_from>, with_words<get_record_flag_bit19_locked>, adhoc_new_bool_object);
}

// Script method MListBox_getItemInsensitive: see convert_object_member.
GT_FUNCTION(0x089D1514u, MListBox_getItemInsensitive, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, with_words<mListBox_holder_from>, with_words<get_record_flag_bit20_locked>, adhoc_new_bool_object);
}

// Script method MIconBox_getItemVisibleValue: see convert_object_member.
GT_FUNCTION(0x089E9B94u, MIconBox_getItemVisibleValue, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, mIconBox_holder_from_2, with_words<has_item_flag_bit17>, adhoc_new_bool_object);
}

// Script method MIconBox_getItemVisibleEvent: see convert_object_member.
GT_FUNCTION(0x089E9C60u, MIconBox_getItemVisibleEvent, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, mIconBox_holder_from_2, with_words<has_item_flag_bit18>, adhoc_new_bool_object);
}

// Script method MIconBox_getItemUpdate: see convert_object_member.
GT_FUNCTION(0x089E9D2Cu, MIconBox_getItemUpdate, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, mIconBox_holder_from_2, with_words<get_item_short_value>, adhoc_new_integer_object);
}

// Script method MIconBox_getItemActive: see convert_object_member.
GT_FUNCTION(0x089E9DF8u, MIconBox_getItemActive, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, mIconBox_holder_from_2, with_words<has_item_flag_bit19>, adhoc_new_bool_object);
}

// Script method MIconBox_getItemInsensitive: see convert_object_member.
GT_FUNCTION(0x089E9EC4u, MIconBox_getItemInsensitive, Word, (Game &game, u32 target, u32 source, u32 mode, u32 holder)) {
    return convert_object_member(game, target, source, mode, holder, mIconBox_holder_from_2, with_words<has_item_flag_bit20>, adhoc_new_bool_object);
}

} // namespace gt::game
