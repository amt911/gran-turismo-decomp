// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 value_truth(Game &game, u32 value_holder, u32 message) {
    u32 answer = 0u;
    u32 vtable = 0u;
    const u32 value = word(game, value_holder);
    if (value == 0u) gt_core_null_object_check(game);
    vtable = word(game, value);
    answer = word(game, vtable + 0x3Cu);
    const GuestResult truth = call_pointer(game, answer, {value});
    return truth.v0;
}

// flagged_byte_property(result, _, mode, value) with the member's maker, messages and offsets: o = the maker
// holder's object (null: gt_core_null_object_check(message)); mode 0: the result becomes whether the byte o + field is set;
// mode 1: the byte o + base + set_field = value's truth and o + base + flag_field = 1; other modes do nothing (v0 1).
u32 flagged_byte_property(Game &game, u32 result, u32 source, u32 mode, u32 value_holder, u32 maker, u32 message, u32 field, u32 value_message, u32 base, u32 flag_field, u32 set_field) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 4u);
        call_address(game, maker, {address_of(holder), source});
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 byte = u8_at(game, object + field);
        {
            u32 temporary = frame.at(8u);
            u32 byte_given = byte != 0u ? 1u : 0u;
            adhoc_new_integer_object(game, temporary, byte_given);
            if (result != temporary) gt_core_holder_reset(game, result, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        return gt_core_holder_destroy(game, &holder);
    }
    low_word_before(game, 1u);
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, holder, 0u);
    call_address(game, maker, {address_of(holder), source});
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 truth = value_truth(game, value_holder, value_message) != 0u ? 1u : 0u;
    put8(game, object + base + flag_field, static_cast<u8>(mode));
    put8(game, object + base + set_field, static_cast<u8>(truth));
    return gt_core_holder_destroy(game, &holder);
}

} // namespace

GT_FUNCTION(0x0898097Cu, mToolTipFace_alpha_proportional, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0897E844u, text_08CA3400, 0x124u, text_08CA3390, 0xF0u, 0xC4u, 0x34u);
}

GT_FUNCTION(0x08980A84u, mToolTipFace_num_proportional, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0897E844u, text_08CA3400, 0x125u, text_08CA3390, 0xF0u, 0xC4u, 0x35u);
}

GT_FUNCTION(0x08980B8Cu, mToolTipFace_multiline, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0897E844u, text_08CA3400, 0x126u, text_08CA3390, 0xF0u, 0xC4u, 0x36u);
}

GT_FUNCTION(0x08980C94u, mToolTipFace_equalized, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0897E844u, text_08CA3400, 0x127u, text_08CA3390, 0xF0u, 0xC4u, 0x37u);
}

GT_FUNCTION(0x08981F34u, mToolTipFace_parse_enable, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0897E844u, text_08CA3400, 0x198u, text_08CA3390, 0xF0u, 0xC4u, 0xA8u);
}

GT_FUNCTION(0x0898203Cu, mToolTipFace_wordwrap, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0897E844u, text_08CA3400, 0x199u, text_08CA3390, 0xF0u, 0xC4u, 0xA9u);
}

GT_FUNCTION(0x0898B79Cu, mTextFace_alpha_proportional, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x089896CCu, text_08CA39F0, 0x124u, text_08CA39E8, 0xF0u, 0xC4u, 0x34u);
}

GT_FUNCTION(0x0898B8A4u, mTextFace_num_proportional, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x089896CCu, text_08CA39F0, 0x125u, text_08CA39E8, 0xF0u, 0xC4u, 0x35u);
}

GT_FUNCTION(0x0898B9ACu, mTextFace_multiline, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x089896CCu, text_08CA39F0, 0x126u, text_08CA39E8, 0xF0u, 0xC4u, 0x36u);
}

GT_FUNCTION(0x0898BAB4u, mTextFace_equalized, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x089896CCu, text_08CA39F0, 0x127u, text_08CA39E8, 0xF0u, 0xC4u, 0x37u);
}

GT_FUNCTION(0x0898CD54u, mTextFace_parse_enable, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x089896CCu, text_08CA39F0, 0x198u, text_08CA39E8, 0xF0u, 0xC4u, 0xA8u);
}

GT_FUNCTION(0x0898CE5Cu, mTextFace_wordwrap, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x089896CCu, text_08CA39F0, 0x199u, text_08CA39E8, 0xF0u, 0xC4u, 0xA9u);
}

GT_FUNCTION(0x0898E7B0u, mTextBoxFace_alpha_proportional, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0898E170u, text_08CA3CB8, 0x164u, text_08CA3C7C, 0x130u, 0xC4u, 0x34u);
}

GT_FUNCTION(0x0898E8B8u, mTextBoxFace_num_proportional, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0898E170u, text_08CA3CB8, 0x165u, text_08CA3C7C, 0x130u, 0xC4u, 0x35u);
}

GT_FUNCTION(0x0898E9C0u, mTextBoxFace_multiline, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0898E170u, text_08CA3CB8, 0x166u, text_08CA3C7C, 0x130u, 0xC4u, 0x36u);
}

GT_FUNCTION(0x0898EAC8u, mTextBoxFace_equalized, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0898E170u, text_08CA3CB8, 0x167u, text_08CA3C7C, 0x130u, 0xC4u, 0x37u);
}

GT_FUNCTION(0x0898FD68u, mTextBoxFace_parse_enable, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0898E170u, text_08CA3CB8, 0x1D8u, text_08CA3C7C, 0x130u, 0xC4u, 0xA8u);
}

GT_FUNCTION(0x0898FE70u, mTextBoxFace_wordwrap, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value_holder)) {
    return flagged_byte_property(game, result, source, mode, value_holder, 0x0898E170u, text_08CA3CB8, 0x1D9u, text_08CA3C7C, 0x130u, 0xC4u, 0xA9u);
}

} // namespace gt::game
