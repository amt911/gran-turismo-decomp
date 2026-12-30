// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B5.hpp"

namespace gt::game {

GT_TABLE(u16, table_sine_values, 0x08CE019Cu);
GT_TABLE(u8, data_curve_modulation_table, 0x08CE02A0u);
GT_GLOBAL(u32, g_sorted_table_source, 0x08CE08ACu);
GT_TABLE(u32, table_script_command_names, 0x08CE095Cu);
GT_TABLE(u32, table_script_command_flags, 0x08CE0970u);
GT_TABLE(u32, table_08CE0980, 0x08CE0980u);
GT_TABLE(u32, table_08CE098C, 0x08CE098Cu);
GT_TABLE(u32, table_08CE09A4, 0x08CE09A4u);
GT_TABLE(u8, data_panned_volume_table, 0x08CE09D0u);
GT_GLOBAL(Object_08AF9010_seed, g_mipmap_override_level, 0x08CE0A00u);
GT_GLOBAL(u32, g_band_position_limit, 0x08CE0A04u);
GT_GLOBAL(u32, g_size_on_screen_scale, 0x08CE0A08u);
GT_GLOBAL(u8, g_08CE0A0C, 0x08CE0A0Cu);
GT_GLOBAL(u8, g_display_command_flag, 0x08CE0A0Du);
GT_GLOBAL(float, g_threshold_band, 0x08CE0A14u);
GT_GLOBAL(float, g_band_step_divisor, 0x08CE0A18u);
GT_GLOBAL(float, g_band_scale_factor, 0x08CE0A1Cu);
GT_GLOBAL(u32, g_default_parameter, 0x08CE0A24u);
GT_GLOBAL(u32, g_08CE0A28, 0x08CE0A28u);
GT_GLOBAL(u32, g_08CE0A2C, 0x08CE0A2Cu);
GT_GLOBAL(u32, g_08CE0A30, 0x08CE0A30u);
GT_GLOBAL(Object_08B20DB0_entry, g_packet_entry_table, 0x08CE0A34u);
GT_TABLE(u8, data_08CE0B5C, 0x08CE0B5Cu);
GT_TABLE(u8, data_08CE0BD4, 0x08CE0BD4u);
GT_TABLE(u8, data_08CE0C50, 0x08CE0C50u);
GT_TABLE(u8, data_huffman_code_length_order, 0x08CE0C64u);
GT_GLOBAL(u32, g_08CE0C78, 0x08CE0C78u);
GT_TABLE(u32, methods_08CE0C7C, 0x08CE0C7Cu);
GT_GLOBAL(u32, g_network_clock_frequency, 0x08CE0C80u);
GT_GLOBAL(u32, g_adhoc_handle, 0x08CE0C84u);
GT_GLOBAL(u32, g_08CE0C88, 0x08CE0C88u);
GT_GLOBAL(u32, g_08CE0C8C, 0x08CE0C8Cu);
GT_GLOBAL(u32, g_08CE0D9C, 0x08CE0D9Cu);
GT_GLOBAL(u32, g_08CE0DA0, 0x08CE0DA0u);
GT_TABLE(u8, data_08CE0DA4, 0x08CE0DA4u);
GT_GLOBAL(Object_08B5371C_kLow, g_mesh_light_low, 0x08CE0DA8u);
GT_GLOBAL(u32, g_mesh_light_high, 0x08CE0DB8u);
GT_GLOBAL(u32, g_mesh_ambient_low_color, 0x08CE0DC8u);
GT_GLOBAL(u16, g_color_components, 0x08CE0DCAu);
GT_GLOBAL(u8, g_color_component_byte, 0x08CE0DCBu);
GT_GLOBAL(u32, g_mesh_ambient, 0x08CE0DCCu);
GT_GLOBAL(float, g_size_scale, 0x08CE0DD0u);
GT_GLOBAL(u32, g_library_state, 0x08CE0E04u);
GT_TABLE(u32, methods_08CE0E08, 0x08CE0E08u);
GT_GLOBAL(u8, g_streams_initializing, 0x08CE0E0Cu);
GT_GLOBAL(u32, g_number_punctuation_source, 0x08CE0E10u);
GT_GLOBAL(u32, g_number_punctuation, 0x08CE0E14u);
GT_GLOBAL(u32, g_money_punctuation, 0x08CE0E18u);
GT_TABLE(u8, data_08CE0E1C, 0x08CE0E1Cu);
GT_TABLE(u32, methods_08CE0E54, 0x08CE0E54u);
GT_GLOBAL(u32, g_default_thread_data, 0x08CE0E60u);

}  // namespace gt::game
