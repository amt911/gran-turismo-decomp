// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C60DE8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C60DE8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, character, 0x4);
};

GT_STRUCT(Object_08C60DE8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C60DE8_2, 0x8)
    GT_MEMBER(Ptr<Object_08C60DE8_right_stream>, f0, 0x0);
    GT_MEMBER(u32, character, 0x4);
};

GT_STRUCT(Object_08C60DE8_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08C60DE8_entry, 0xc)
    GT_MEMBER(Ptr<Object_08C60DE8_entry_8>, f8, 0x8);
};

GT_STRUCT(Object_08C60DE8_entry_8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C60DE8_entry_8, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C60DE8_right_stream, 0x10) {
    GT_STRUCT_BEGIN(Object_08C60DE8_right_stream, 0x10)
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C60DE8_state_peek, 0x10) {
    GT_STRUCT_BEGIN(Object_08C60DE8_state_peek, 0x10)
    GT_MEMBER(Ptr<u8>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C61010_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C61010_1, 0x8)
    GT_MEMBER(Ptr<Object_08C5FBAC_3>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C61010_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C61010_2, 0x8)
    GT_MEMBER(Ptr<Object_08C61010_right_buffer>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C61010_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61010_entry, 0xc)
    GT_MEMBER(Ptr<Object_08C61010_facet>, f8, 0x8);
};

GT_STRUCT(Object_08C61010_facet, 0x14) {
    GT_STRUCT_BEGIN(Object_08C61010_facet, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C61010_right_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C61010_right_buffer, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C61238_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61238_1, 0xc)
    GT_MEMBER(Ptr<Object_08C61238_answer>, f8, 0x8);
};

GT_STRUCT(Object_08C61238_answer, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61238_answer, 0xc)
    GT_MEMBER(u32, grouping_string, 0x8);
};

GT_STRUCT(Object_08C61274_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61274_1, 0xc)
    GT_MEMBER(Ptr<Object_08C61274_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C61274_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_08C61274_answer, 0x18)
    GT_MEMBER(u32, currency_symbol_string, 0x14);
};

GT_STRUCT(Object_08C612B0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C612B0_1, 0xc)
    GT_MEMBER(Ptr<Object_08C612B0_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C612B0_answer, 0x20) {
    GT_STRUCT_BEGIN(Object_08C612B0_answer, 0x20)
    GT_MEMBER(u32, positive_sign_string, 0x1c);
};

GT_STRUCT(Object_08C612EC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C612EC_1, 0xc)
    GT_MEMBER(Ptr<Object_08C612EC_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C612EC_answer, 0x28) {
    GT_STRUCT_BEGIN(Object_08C612EC_answer, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C61328_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61328_1, 0xc)
    GT_MEMBER(Ptr<Object_08C61328_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C61328_answer, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61328_answer, 0xc)
    GT_MEMBER(u32, grouping_string, 0x8);
};

GT_STRUCT(Object_08C61364_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61364_1, 0xc)
    GT_MEMBER(Ptr<Object_08C61364_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C61364_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_08C61364_answer, 0x18)
    GT_MEMBER(u32, currency_symbol_string, 0x14);
};

GT_STRUCT(Object_08C613A0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C613A0_1, 0xc)
    GT_MEMBER(Ptr<Object_08C613A0_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C613A0_answer, 0x20) {
    GT_STRUCT_BEGIN(Object_08C613A0_answer, 0x20)
    GT_MEMBER(u32, positive_sign_string, 0x1c);
};

GT_STRUCT(Object_08C613DC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C613DC_1, 0xc)
    GT_MEMBER(Ptr<Object_08C613DC_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C613DC_answer, 0x28) {
    GT_STRUCT_BEGIN(Object_08C613DC_answer, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C61418_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61418_1, 0xc)
    GT_MEMBER(Ptr<Object_08C61418_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C61418_answer, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61418_answer, 0xc)
    GT_MEMBER(u32, grouping_string, 0x8);
};

GT_STRUCT(Object_08C61454_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61454_1, 0xc)
    GT_MEMBER(Ptr<Object_08C61454_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C61454_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_08C61454_answer, 0x18)
    GT_MEMBER(u32, true_name_string, 0x14);
};

GT_STRUCT(Object_08C61490_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C61490_1, 0xc)
    GT_MEMBER(Ptr<Object_08C61490_answer>, answer, 0x8);
};

GT_STRUCT(Object_08C61490_answer, 0x20) {
    GT_STRUCT_BEGIN(Object_08C61490_answer, 0x20)
    GT_MEMBER(u32, false_name_string, 0x1c);
};

GT_STRUCT(Object_08C61C54_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C61C54_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C61C54_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C61C54_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C61C54_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C61C54_3, 0x70)
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
};

GT_STRUCT(Object_08C61C54_cache_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C61C54_cache_slot, 0x4)
    GT_MEMBER(Ptr<Object_08C61C54_facet>, f0, 0x0);
};

GT_STRUCT(Object_08C61C54_facet, 0x38) {
    GT_STRUCT_BEGIN(Object_08C61C54_facet, 0x38)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(s8, f11, 0x11);
    GT_MEMBER(s8, f12, 0x12);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<s8>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Ptr<s8>, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08C61C54_locale_body, 0x10) {
    GT_STRUCT_BEGIN(Object_08C61C54_locale_body, 0x10)
    GT_MEMBER(Ptr<Object_08C61C54_cache_slot>, fC, 0xc);
};

GT_STRUCT(Object_08C637BC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C637BC_1, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u32, next, 0x4);
};

GT_STRUCT(Object_08C637BC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C637BC_2, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u32, next, 0x4);
};

GT_STRUCT(Object_08C637BC_facet, 0x38) {
    GT_STRUCT_BEGIN(Object_08C637BC_facet, 0x38)
    GT_MEMBER(u8, grouping, 0x10);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, pattern, 0x34);
};

GT_STRUCT(Object_08C637BC_locale_body, 0x10) {
    GT_STRUCT_BEGIN(Object_08C637BC_locale_body, 0x10)
    GT_MEMBER(Ptr<u32>, fC, 0xc);
};

GT_STRUCT(Object_08C637BC_state_word, 0x4) {
    GT_STRUCT_BEGIN(Object_08C637BC_state_word, 0x4)
    GT_MEMBER(u32, flags, 0x0);
};

GT_STRUCT(Object_08C64BB4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C64BB4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C64BB4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C64BB4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C64D48_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C64D48_1, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C64D48_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C64D48_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C64D48_cache, 0x30) {
    GT_STRUCT_BEGIN(Object_08C64D48_cache, 0x30)
    GT_MEMBER(s8, state, 0x1c);
};

GT_STRUCT(Object_08C6500C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6500C_1, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u8, failed, 0x4);
};

GT_STRUCT(Object_08C6500C_2, 0x70) {
    GT_STRUCT_BEGIN(Object_08C6500C_2, 0x70)
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
};

GT_STRUCT(Object_08C6500C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6500C_4, 0x4)
    GT_MEMBER(Ptr<u8>, digits, 0x0);
};

GT_STRUCT(Object_08C6500C_cache_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6500C_cache_slot, 0x4)
    GT_MEMBER(Ptr<Object_08C6500C_punct>, punct, 0x0);
};

GT_STRUCT(Object_08C6500C_ctype, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C6500C_ctype, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C6500C_final_ios, 0xc) {
    GT_STRUCT_BEGIN(Object_08C6500C_final_ios, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C6500C_ios_flags, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6500C_ios_flags, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C6500C_ios_loaded, 0x70) {
    GT_STRUCT_BEGIN(Object_08C6500C_ios_loaded, 0x70)
    GT_MEMBER(Ptr<Object_08C6500C_ios_loaded_6C>, cache_slot_table, 0x6c);
};

GT_STRUCT(Object_08C6500C_ios_loaded_6C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6500C_ios_loaded_6C, 0x10)
    GT_MEMBER(Ptr<Object_08C6500C_cache_slot>, fC, 0xc);
};

GT_STRUCT(Object_08C6500C_punct, 0x3c) {
    GT_STRUCT_BEGIN(Object_08C6500C_punct, 0x3c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, grouping_length, 0xc);
    GT_MEMBER(s8, f11, 0x11);
    GT_MEMBER(s8, separator, 0x12);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, first_sign, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, second_sign_length, 0x28);
    GT_MEMBER(u32, fraction, 0x2c);
    GT_MEMBER(u32, first_pattern, 0x30);
    GT_MEMBER(u32, second_pattern, 0x34);
    GT_MEMBER(s8, atoms, 0x38);
};

GT_STRUCT(Object_08C65724_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C65724_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C65E3C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C65E3C_1, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u8, failed, 0x4);
};

GT_STRUCT(Object_08C65F04_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C65F04_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C65F04_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C65F04_3, 0x70)
    GT_MEMBER(Object_08B5C450, f6C, 0x6c);
};

GT_STRUCT(Object_08C65F04_ctype, 0x30) {
    GT_STRUCT_BEGIN(Object_08C65F04_ctype, 0x30)
    GT_MEMBER(s8, f1C, 0x1c);
};

GT_STRUCT(Object_08C65F04_digits_string, 0x4) {
    GT_STRUCT_BEGIN(Object_08C65F04_digits_string, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C66D44_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C66D44_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C66DAC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C66DAC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, pair_flag, 0x4);
};

GT_STRUCT(Object_08C66DAC_atoms, 0x5) {
    GT_STRUCT_BEGIN(Object_08C66DAC_atoms, 0x5)
    GT_MEMBER(u8, first_atom, 0x0);
    GT_MEMBER(u8, second_atom, 0x1);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C66DAC_record, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C66DAC_record, 0x2c)
    GT_MEMBER(u32, groups, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, grouped, 0x10);
    GT_MEMBER(u8, separator, 0x25);
    GT_MEMBER(Object_08C66DAC_atoms, atoms, 0x26);
};

GT_STRUCT(Object_08C67154_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C67154_1, 0x8)
    GT_MEMBER(u32, sink, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C67154_cache, 0x24) {
    GT_STRUCT_BEGIN(Object_08C67154_cache, 0x24)
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, true_length, 0x18);
    GT_MEMBER(Ptr<u8>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C67404_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C67404_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, failed, 0x4);
};

GT_STRUCT(Object_08C67404_cache, 0x28) {
    GT_STRUCT_BEGIN(Object_08C67404_cache, 0x28)
    GT_MEMBER(u32, groups, 0x8);
    GT_MEMBER(u32, groups_size, 0xc);
    GT_MEMBER(u8, grouped, 0x10);
    GT_MEMBER(s8, f24, 0x24);
    GT_MEMBER(s8, separator, 0x25);
    GT_MEMBER(u8, atoms, 0x26);
};

GT_STRUCT(Object_08C67404_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C67404_slot, 0x4)
    GT_MEMBER(Ptr<Object_08C67404_cache>, f0, 0x0);
};

GT_STRUCT(Object_08C676F0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C676F0_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, extra, 0x4);
};

GT_STRUCT(Object_08C67778_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C67778_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C67B7C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C67B7C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, last_byte, 0x4);
};

GT_STRUCT(Object_08C6843C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6843C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C684A4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C684A4_1, 0x8)
    GT_MEMBER(u32, begin_buffer, 0x0);
    GT_MEMBER(u32, begin_char, 0x4);
};

GT_STRUCT(Object_08C684A4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C684A4_2, 0x8)
    GT_MEMBER(u32, end_buffer, 0x0);
    GT_MEMBER(u32, end_char, 0x4);
};

GT_STRUCT(Object_08C684A4_locale, 0x4) {
    GT_STRUCT_BEGIN(Object_08C684A4_locale, 0x4)
    GT_MEMBER(Ptr<Object_08C684A4_locale_0>, slot_table, 0x0);
};

GT_STRUCT(Object_08C684A4_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C684A4_3, 0x70)
    GT_MEMBER(Object_08C684A4_locale, locale, 0x6c);
};

GT_STRUCT(Object_08C684A4_literals, 0x19) {
    GT_STRUCT_BEGIN(Object_08C684A4_literals, 0x19)
    GT_MEMBER(s8, minus_sign, 0x0);
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(s8, f4, 0x4);
    GT_MEMBER(s8, f12, 0x12);
    GT_MEMBER(s8, f18, 0x18);
};

GT_STRUCT(Object_08C684A4_cache, 0x64) {
    GT_STRUCT_BEGIN(Object_08C684A4_cache, 0x64)
    GT_MEMBER(u32, groups, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, use_grouping, 0x10);
    GT_MEMBER(s8, f24, 0x24);
    GT_MEMBER(s8, thousands_separator, 0x25);
    GT_MEMBER(Object_08C684A4_literals, f4A, 0x4a);
};

GT_STRUCT(Object_08C684A4_locale_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C684A4_locale_0, 0x10)
    GT_MEMBER(Ptr<Object_08C684A4_slot>, fC, 0xc);
};

GT_STRUCT(Object_08C684A4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C684A4_slot, 0x4)
    GT_MEMBER(Ptr<Object_08C684A4_cache>, cache, 0x0);
};

GT_STRUCT(Object_08C69534_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C69534_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C69534_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C69534_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C699FC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C699FC_1, 0x8)
    GT_MEMBER(u32, begin_buffer, 0x0);
    GT_MEMBER(s32, begin_char, 0x4);
};

GT_STRUCT(Object_08C699FC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C699FC_2, 0x8)
    GT_MEMBER(u32, end_buffer, 0x0);
    GT_MEMBER(s32, end_char, 0x4);
};

GT_STRUCT(Object_08C699FC_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C699FC_3, 0x70)
    GT_MEMBER(u32, format_flags, 0xc);
    GT_MEMBER(Ptr<Object_08C699FC_3_6C>, cache_table, 0x6c);
};

GT_STRUCT(Object_08C699FC_3_6C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C699FC_3_6C, 0x10)
    GT_MEMBER(Ptr<Object_08C699FC_cache_slot>, fC, 0xc);
};

GT_STRUCT(Object_08C699FC_cache, 0x28) {
    GT_STRUCT_BEGIN(Object_08C699FC_cache, 0x28)
    GT_MEMBER(u32, grouping_first, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, sign_flag, 0x10);
    GT_MEMBER(u32, first_string, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, second_string, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(s8, sign_char, 0x24);
    GT_MEMBER(s8, alternate_sign_char, 0x25);
};

GT_STRUCT(Object_08C699FC_cache_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C699FC_cache_slot, 0x4)
    GT_MEMBER(Ptr<Object_08C699FC_cache>, cache, 0x0);
};

GT_STRUCT(Object_08C6A670_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6A670_1, 0x8)
    GT_MEMBER(u32, left_low, 0x0);
    GT_MEMBER(u32, left_high, 0x4);
};

GT_STRUCT(Object_08C6A670_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6A670_2, 0x8)
    GT_MEMBER(u32, right_low, 0x0);
    GT_MEMBER(u32, right_high, 0x4);
};

GT_STRUCT(Object_08C6A6C0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6A6C0_1, 0x8)
    GT_MEMBER(Ptr<Object_08C6A6C0_a_node>, f0, 0x0);
    GT_MEMBER(u32, a_value, 0x4);
};

GT_STRUCT(Object_08C6A6C0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6A6C0_2, 0x8)
    GT_MEMBER(u32, b_start, 0x0);
    GT_MEMBER(u32, b_value, 0x4);
};

GT_STRUCT(Object_08C6A6C0_a_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6A6C0_a_node, 0x10)
    GT_MEMBER(u32, cursor, 0x8);
    GT_MEMBER(u32, limit, 0xc);
};

GT_STRUCT(Object_08C6AC7C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6AC7C_1, 0x8)
    GT_MEMBER(u32, begin_buffer, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6AC7C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6AC7C_2, 0x8)
    GT_MEMBER(u32, end_buffer, 0x0);
    GT_MEMBER(u32, end_char, 0x4);
};

GT_STRUCT(Object_08C6AC7C_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6AC7C_3, 0x10)
    GT_MEMBER(u32, base_field, 0xc);
};

GT_STRUCT(Object_08C6AC7C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6AC7C_4, 0x4)
    GT_MEMBER(u32, error_flags, 0x0);
};

GT_STRUCT(Object_08C6AC7C_atoms, 0x5) {
    GT_STRUCT_BEGIN(Object_08C6AC7C_atoms, 0x5)
    GT_MEMBER(s8, plus_sign, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(u8, digits, 0x4);
};

GT_STRUCT(Object_08C6AC7C_cache, 0x50) {
    GT_STRUCT_BEGIN(Object_08C6AC7C_cache, 0x50)
    GT_MEMBER(u32, groups, 0x8);
    GT_MEMBER(u32, groups_size, 0xc);
    GT_MEMBER(u8, use_grouping, 0x10);
    GT_MEMBER(s8, decimal_point, 0x24);
    GT_MEMBER(s8, thousands_separator, 0x25);
    GT_MEMBER(Object_08C6AC7C_atoms, atoms, 0x4a);
};

GT_STRUCT(Object_08C6B8AC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6B8AC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6B8AC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6B8AC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6B8FC_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6B8FC_3, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C6C51C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6C51C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6C51C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6C51C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6D18C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6D18C_1, 0x8)
    GT_MEMBER(u32, a_node, 0x0);
    GT_MEMBER(u32, a_value, 0x4);
};

GT_STRUCT(Object_08C6D18C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6D18C_2, 0x8)
    GT_MEMBER(u32, b_node, 0x0);
    GT_MEMBER(u32, b_value, 0x4);
};

GT_STRUCT(Object_08C6D18C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6D18C_4, 0x4)
    GT_MEMBER(u32, watched, 0x0);
};

GT_STRUCT(Object_08C6D258_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6D258_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6D258_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6D258_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6D2A8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_1, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u32, character, 0x4);
};

GT_STRUCT(Object_08C6D2A8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6D2A8_locale, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_locale, 0x4)
    GT_MEMBER(Ptr<Object_08C6D2A8_locale_0>, cell_table, 0x0);
};

GT_STRUCT(Object_08C6D2A8_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_3, 0x70)
    GT_MEMBER(u32, basefield, 0xc);
    GT_MEMBER(Object_08C6D2A8_locale, f6C, 0x6c);
};

GT_STRUCT(Object_08C6D2A8_5, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_5, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C6D2A8_atoms, 0x5) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_atoms, 0x5)
    GT_MEMBER(s8, negative_sign, 0x0);
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(u8, zero_digit, 0x4);
};

GT_STRUCT(Object_08C6D2A8_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_cell, 0x4)
    GT_MEMBER(Ptr<Object_08C6D2A8_punctuation>, punctuation, 0x0);
};

GT_STRUCT(Object_08C6D2A8_locale_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_locale_0, 0x10)
    GT_MEMBER(Ptr<Object_08C6D2A8_cell>, fC, 0xc);
};

GT_STRUCT(Object_08C6D2A8_punctuation, 0x50) {
    GT_STRUCT_BEGIN(Object_08C6D2A8_punctuation, 0x50)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, has_separator, 0x10);
    GT_MEMBER(s8, f24, 0x24);
    GT_MEMBER(s8, separator_char, 0x25);
    GT_MEMBER(Object_08C6D2A8_atoms, atoms, 0x4a);
};

GT_STRUCT(Object_08C6E03C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6E03C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6E03C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6E03C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6E08C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6E08C_1, 0x8)
    GT_MEMBER(u32, first_low, 0x0);
    GT_MEMBER(u32, first_high, 0x4);
};

GT_STRUCT(Object_08C6E08C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6E08C_2, 0x8)
    GT_MEMBER(u32, second_low, 0x0);
    GT_MEMBER(u32, second_high, 0x4);
};

GT_STRUCT(Object_08C6E08C_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C6E08C_3, 0x70)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08C6E08C_3_6C>, f6C, 0x6c);
};

GT_STRUCT(Object_08C6E08C_3_6C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6E08C_3_6C, 0x10)
    GT_MEMBER(Ptr<Object_08C6E08C_cache_entry>, fC, 0xc);
};

GT_STRUCT(Object_08C6E08C_cache, 0x28) {
    GT_STRUCT_BEGIN(Object_08C6E08C_cache, 0x28)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, has_separator, 0x10);
    GT_MEMBER(s8, f24, 0x24);
    GT_MEMBER(s8, f25, 0x25);
};

GT_STRUCT(Object_08C6E08C_cache_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6E08C_cache_entry, 0x4)
    GT_MEMBER(Ptr<Object_08C6E08C_cache>, cache, 0x0);
};

GT_STRUCT(Object_08C6E08C_out_flags_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6E08C_out_flags_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C6E08C_out_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6E08C_out_value, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C6EDBC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6EDBC_1, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C6EDBC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6EDBC_2, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C6EE0C_right_stop, 0x2) {
    GT_STRUCT_BEGIN(Object_08C6EE0C_right_stop, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08C6F004, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6F004, 0x4)
    GT_MEMBER(Ptr<u8>, empty_rep, 0x0);
};

GT_STRUCT(Object_08C6F004_length, 0x0) {
    GT_STRUCT_BEGIN(Object_08C6F004_length, 0x0)
};

GT_STRUCT(Object_08C6F004_piece_end, 0x2) {
    GT_STRUCT_BEGIN(Object_08C6F004_piece_end, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08C6F458, 0x28) {
    GT_STRUCT_BEGIN(Object_08C6F458, 0x28)
    GT_MEMBER(u32[7], method_table, 0x0);
    GT_MEMBER(Object_08B5C450, reference, 0x1c);
    GT_MEMBER(Ptr<Object_08B6197C_1>, stream, 0x20);
    GT_MEMBER(u32, current_char, 0x24);
};

GT_STRUCT(Object_08C6F528, 0x24) {
    GT_STRUCT_BEGIN(Object_08C6F528, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C6F6B4_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C6F6B4_1, 0x24)
    GT_MEMBER(Ptr<Object_08B6197C_1>, stream, 0x20);
};

GT_STRUCT(Object_08C6F818_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6F818_1, 0x4)
    GT_MEMBER(Ptr<u8>, source, 0x0);
};

GT_STRUCT(Object_08C6F818_bad, 0x18) {
    GT_STRUCT_BEGIN(Object_08C6F818_bad, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C6F818_bad_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C6F818_bad_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C6F818_info, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C6F818_info, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C6F818_info_v2, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C6F818_info_v2, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C6F818_state, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6F818_state, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C6FA80_cursor, 0x1) {
    GT_STRUCT_BEGIN(Object_08C6FA80_cursor, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08C6FA80_early, 0x18) {
    GT_STRUCT_BEGIN(Object_08C6FA80_early, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C6FA80_header, 0x70) {
    GT_STRUCT_BEGIN(Object_08C6FA80_header, 0x70)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B5C450, shared_reference, 0x6c);
};

GT_STRUCT(Object_08C6FA80_stream, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6FA80_stream, 0x10)
    GT_MEMBER(Ptr<Object_08C6FA80_cursor>, cursor, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C6FA80_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C6FA80_table, 0x1c)
    GT_MEMBER(u32, table_base, 0x18);
};

GT_STRUCT(Object_08C6FA80_tail, 0x18) {
    GT_STRUCT_BEGIN(Object_08C6FA80_tail, 0x18)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C6FE74, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6FE74, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08C6FEE4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6FEE4, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C6FEE4_object, 0x76) {
    GT_STRUCT_BEGIN(Object_08C6FEE4_object, 0x76)
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_08C6FF50, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6FF50, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C6FF50_base, 0x8) {
    GT_STRUCT_BEGIN(Object_08C6FF50_base, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C6FF68, 0x4) {
    GT_STRUCT_BEGIN(Object_08C6FF68, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C6FF68_base, 0xc) {
    GT_STRUCT_BEGIN(Object_08C6FF68_base, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C6FF80, 0x8c) {
    GT_STRUCT_BEGIN(Object_08C6FF80, 0x8c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B6534C, subobject, 0x4);
};

GT_STRUCT(Object_08C6FFE8_ios, 0x10) {
    GT_STRUCT_BEGIN(Object_08C6FFE8_ios, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

}  // namespace gt::game
