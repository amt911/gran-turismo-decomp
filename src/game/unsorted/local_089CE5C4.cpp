// Functions that share the helpers of this file.
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a temporary holder from `source`, asks each of the two members of `members` for a value through its table and hands both
// to `finish` on the held object; then destroys the holder. Only mode 2 does it, any other mode returns 2.
template <class Init, class Finish>
u32 combine_member_pair(Game &game, u32 source, u32 mode, u32 members, Init init, u32 second_method, Finish finish) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0u);
    if (mode != 2u) return 2u;
    init(game, address_of(holder), source);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = word(game, members);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 second = word(game, members + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = call_virtual(game, second, second_method, {second}).v0;
    finish(game, object, first_value, second_value);
    return gt_core_holder_destroy(game, &holder);
}

} // namespace

// MListBox_setItemInsensitive: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089CE5C4u, MListBox_setItemInsensitive, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, with_words<mListBox_holder_from>, 0x30u, with_words<set_item_flag_bit20_locked>);
}

// MListBox_setItemActive: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089CE750u, MListBox_setItemActive, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, with_words<mListBox_holder_from>, 0x30u, with_words<set_item_flag_bit19_locked>);
}

// MListBox_setItemUpdate: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089CEA18u, MListBox_setItemUpdate, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, with_words<mListBox_holder_from>, 0x3Cu, with_words<set_item_flags_locked>);
}

// MListBox_setItemVisibleEvent: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089CEBA4u, MListBox_setItemVisibleEvent, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, with_words<mListBox_holder_from>, 0x30u, with_words<set_item_flag_bit18_locked>);
}

// MListBox_setItemVisibleValue: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089CED30u, MListBox_setItemVisibleValue, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, with_words<mListBox_holder_from>, 0x30u, with_words<set_item_flag_bit17_locked>);
}

// MListBox_setItemVisible: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089CEEBCu, MListBox_setItemVisible, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, with_words<mListBox_holder_from>, 0x30u, with_words<set_item_flag_bit16_locked>);
}

// MIconBox_setItemInsensitive: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089E6BB0u, MIconBox_setItemInsensitive, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, mIconBox_holder_from_2, 0x30u, with_words<set_item_flag_bit20>);
}

// MIconBox_setItemActive: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089E6D90u, MIconBox_setItemActive, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, mIconBox_holder_from_2, 0x30u, with_words<set_item_flag_bit19>);
}

// MIconBox_setItemUpdate: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089E709Cu, MIconBox_setItemUpdate, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, mIconBox_holder_from_2, 0x3Cu, with_words<set_item_short_value>);
}

// MIconBox_setItemVisibleEvent: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089E7270u, MIconBox_setItemVisibleEvent, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, mIconBox_holder_from_2, 0x30u, with_words<set_item_flag_bit18>);
}

// MIconBox_setItemVisibleValue: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089E7450u, MIconBox_setItemVisibleValue, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, mIconBox_holder_from_2, 0x30u, with_words<set_item_flag_bit17>);
}

// MIconBox_setItemVisible: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x089E7630u, MIconBox_setItemVisible, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, mIconBox_holder_from_2, 0x30u, with_words<set_item_visible>);
}

// Array_move: the member pair of `members` applied to the object made from `source` (mode 2 only).
GT_FUNCTION(0x08A98F80u, Array_move, Word, (Game &game, u32, u32 source, u32 mode, u32 members)) {
    return combine_member_pair(game, source, mode, members, with_words<hArray_holder_from>, 0x3Cu, with_words<shift_string_elements_2>);
}

} // namespace gt::game
