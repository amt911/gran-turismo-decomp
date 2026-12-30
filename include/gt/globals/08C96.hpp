// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"

namespace gt::game {

GT_TABLE(u8, data_arctangent_subtrahends, 0x08C96024u);
GT_TABLE(u8, data_arctangent_minuends, 0x08C96034u);
GT_TABLE(u8, data_power_base_log_high, 0x08C96048u);
GT_TABLE(u8, data_power_scaled_sum_low, 0x08C96058u);
GT_TABLE(u8, data_power_base_values, 0x08C96068u);
GT_TABLE(u8, data_08C96078, 0x08C96078u);
GT_TABLE(u8, data_quadrant_reference_values, 0x08C96180u);
GT_TABLE(u8, data_08C96200, 0x08C96200u);
GT_TABLE(u8, data_08C96208, 0x08C96208u);
GT_TABLE(u8, data_08C96210, 0x08C96210u);
GT_TABLE(u8, data_signed_zeros, 0x08C96218u);
GT_TABLE(u8, data_08C96220, 0x08C96220u);
GT_TABLE(u8, data_08C96228, 0x08C96228u);
GT_TABLE(u8, data_08C96230, 0x08C96230u);
GT_TABLE(s32, table_08C96238, 0x08C96238u);
GT_TABLE(u8, data_turn_angle_table, 0x08C96550u);
GT_GLOBAL(Object_08B6C518_address_load, g_double_angle_reduction_table, 0x08C965D0u);
GT_TABLE(u8, data_precision_table, 0x08C96610u);
GT_TABLE(u8, data_angle_reduction_coefficients, 0x08C96620u);
GT_TABLE(u8, data_row_count_table, 0x08C9664Cu);
GT_GLOBAL(u32, g_math_constant_low, 0x08C96690u);
GT_GLOBAL(u32, g_math_constant_high, 0x08C96694u);
GT_GLOBAL(u32, g_math_mode, 0x08C96698u);
GT_TABLE(u8, data_08C966A0, 0x08C966A0u);
GT_GLOBAL(Object_08B70F70, g_double_fallback_result, 0x08C966B0u);
GT_TABLE(u8, text_08C96B94, 0x08C96B94u);
GT_TABLE(u8, text_08C96B9C, 0x08C96B9Cu);
GT_TABLE(u32, methods_08C96BC8, 0x08C96BC8u);
GT_TABLE(u8, text_08C96BCC, 0x08C96BCCu);
GT_TABLE(u8, table_character_classes, 0x08C96BD9u);
GT_TABLE(u8, table_recognized_name, 0x08C96E5Cu);
GT_TABLE(u8, data_08C96E60, 0x08C96E60u);
GT_TABLE(u8, text_08C96E90, 0x08C96E90u);
GT_TABLE(u8, data_08C96EA0, 0x08C96EA0u);
GT_TABLE(u8, data_08C96ED0, 0x08C96ED0u);
GT_TABLE(u8, data_08C96F00, 0x08C96F00u);
GT_TABLE(u8, data_08C96F1C, 0x08C96F1Cu);
GT_TABLE(u32, methods_08C96F38, 0x08C96F38u);

}  // namespace gt::game
