// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B4.hpp"

namespace gt::game {

GT_TABLE(u32, methods_08C950F0, 0x08C950F0u);
GT_GLOBAL(Object_08B29930_constants, g_salsa20_constants, 0x08C95408u);
GT_GLOBAL(Object_08B29930_finger, g_salsa20_finger, 0x08C95418u);
GT_GLOBAL(u32, g_salsa20_salt, 0x08C95428u);
GT_TABLE(u8, data_08C95494, 0x08C95494u);
GT_GLOBAL(Object_08B4956C_triple, g_language_table_triple, 0x08C9550Cu);
GT_TABLE(u8, data_default_ordinal_suffix, 0x08C955B4u);
GT_TABLE(u32, methods_08C955B8, 0x08C955B8u);
GT_TABLE(u8, data_command_addresses, 0x08C955E4u);
GT_TABLE(u8, data_matrix_word_entries, 0x08C9565Cu);
GT_TABLE(u8, data_matrix_half_entries, 0x08C9566Cu);
GT_TABLE(u32, methods_08C95674, 0x08C95674u);
GT_TABLE(u32, methods_08C956C8, 0x08C956C8u);
GT_TABLE(u32, methods_08C956F8, 0x08C956F8u);
GT_TABLE(u8, data_psp_list_item, 0x08C95980u);
GT_TABLE(u8, text_08C95D18, 0x08C95D18u);
GT_TABLE(u8, text_08C95D28, 0x08C95D28u);
GT_TABLE(u8, data_08C95D4C, 0x08C95D4Cu);
GT_TABLE(u8, data_money_punctuation, 0x08C95DF8u);
GT_TABLE(u8, data_number_punctuation, 0x08C95DFCu);
GT_TABLE(u8, data_string_table_shared_text, 0x08C95E00u);
GT_GLOBAL(u32, g_static_names, 0x08C95ED8u);
GT_TABLE(u8, data_ios_init_value_true, 0x08C95F64u);
GT_TABLE(u8, data_ios_init_value_false, 0x08C95F70u);
GT_GLOBAL(u32, g_money_punctuation_text, 0x08C95FF4u);

}  // namespace gt::game
