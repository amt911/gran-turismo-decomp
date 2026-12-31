// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// mode 1 only: takes a handle to an object, asks the holder's member for its string (vtable slot 0xC), applies both into a
// result handle, moves that into `out` and releases the temporaries.
u32 apply_member_string(Game &game, u32 out, u32 source, u32 mode, u32 holder, void (*fill_handle)(Game &, u32, u32),
                        void (*apply)(Game &, u32, u32, u32)) {
    GT_FRAME(0x30u);
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, object_slot, 0xCu);
    GT_LOCAL(u32, string_slot, 4u);
    GT_LOCAL(u32, target_slot, 8u);
    fill_handle(game, address_of(object_slot), source);
    const u32 object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    call_virtual(game, member, 0xCu, {address_of(string_slot), member});
    apply(game, address_of(target_slot), object, address_of(string_slot));
    const u32 produced = target_slot;
    if (out != address_of(target_slot)) gt_core_holder_reset(game, out, produced);
    gt_core_holder_destroy(game, &target_slot);
    const u32 data = string_slot;
    const u32 representation = data - 0xCu;
    constexpr u32 empty_representation = &g_empty_string_sentinel;
    if (representation != empty_representation) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    return gt_core_holder_destroy(game, &object_slot);
}

} // namespace

// createWidget: with mode 1, builds a widget from the holder's string into `out`.
GT_FUNCTION(0x089C7314u, MManager_createWidget, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return apply_member_string(game, out, source, mode, holder, with_words<mManager_holder_from>, with_words<get_widget_by_name>);
}

// Array bsearch: with mode 1, searches for the holder's string and puts the result into `out`.
GT_FUNCTION(0x08A9A09Cu, Array_bsearch, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return apply_member_string(game, out, source, mode, holder, with_words<hArray_holder_from>, with_words<find_index_by_name_value>);
}

// Array join: with mode 1, joins with the holder's string and puts the result into `out`.
GT_FUNCTION(0x08A9A310u, Array_join, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return apply_member_string(game, out, source, mode, holder, with_words<hArray_holder_from>, with_words<join_texts_with_separator>);
}

} // namespace gt::game
