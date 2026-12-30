// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B2.hpp"

namespace gt::game {

GT_TABLE(u8, data_name_table_4_names, 0x08C930D0u);
GT_TABLE(u8, data_name_table_8_names, 0x08C930F0u);
GT_TABLE(u8, data_name_table_7_names, 0x08C93130u);
GT_TABLE(u8, data_list_node_type, 0x08C93168u);
GT_TABLE(s8, table_utf8_character_lengths, 0x08C9316Cu);
GT_TABLE(u8, data_month_start_days, 0x08C9326Cu);
GT_TABLE(u16, table_year_starts, 0x08C932A0u);
GT_TABLE(u8, data_default_string, 0x08C932C4u);
GT_TABLE(u32, methods_08C93310, 0x08C93310u);
GT_TABLE(u8, data_empty_container, 0x08C93340u);
GT_GLOBAL(u32, g_twister_seed0, 0x08C93344u);
GT_GLOBAL(u32, g_twister_seed1, 0x08C93348u);
GT_TABLE(u8, data_08C9334C, 0x08C9334Cu);
GT_TABLE(u8, data_08C9344C, 0x08C9344Cu);
GT_TABLE(u8, data_initial_key_state, 0x08C9354Cu);
GT_TABLE(u8, data_key_state_initial_a, 0x08C9356Cu);
GT_TABLE(u8, data_key_state_initial_b, 0x08C9366Cu);
GT_TABLE(u8, data_08C9376C, 0x08C9376Cu);
GT_TABLE(u32, table_compression_mode_entries, 0x08C93798u);
GT_TABLE(u8, table_lz77_length_codes, 0x08C937C0u);
GT_TABLE(u8, table_lz77_distance_codes, 0x08C937E0u);
GT_TABLE(u8, data_length_class_table, 0x08C93800u);
GT_TABLE(u8, data_compression_ranges, 0x08C93900u);
GT_TABLE(u8, data_08C93940, 0x08C93940u);
GT_GLOBAL(Object_08B29070_table, g_decimal_magnitude_table, 0x08C93A00u);
GT_TABLE(u8, table_module_load_text, 0x08C93A74u);
GT_TABLE(u8, text_08C93B34, 0x08C93B34u);
GT_TABLE(u8, data_mutex_name, 0x08C93B48u);
GT_TABLE(u8, data_08C93B4C, 0x08C93B4Cu);
GT_TABLE(u8, data_08C93BA4, 0x08C93BA4u);
GT_TABLE(u8, text_08C93BB0, 0x08C93BB0u);
GT_TABLE(u8, text_08C93BC0, 0x08C93BC0u);
GT_TABLE(u8, text_08C93BD0, 0x08C93BD0u);
GT_TABLE(u8, text_08C93BE0, 0x08C93BE0u);
GT_TABLE(u8, data_08C93D10, 0x08C93D10u);

}  // namespace gt::game
