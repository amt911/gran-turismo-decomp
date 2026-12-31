// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"

namespace gt::game {

GT_TABLE(u8, data_four_constant_table, 0x08CDF018u);
GT_TABLE(u8, data_four_constant_table_end, 0x08CDF038u);
GT_TABLE(u8, data_08CDF190, 0x08CDF190u);
GT_TABLE(u8, data_08CDF3E8, 0x08CDF3E8u);
GT_TABLE(u8, data_08CDF3F8, 0x08CDF3F8u);
GT_TABLE(u32, table_halfword_entries, 0x08CDF4A8u);
GT_TABLE(u32, table_word_entries, 0x08CDF4F0u);
GT_GLOBAL(u32, g_character_range_count, 0x08CDF56Cu);
GT_GLOBAL(Object_08A4FA18_row, g_character_range_table, 0x08CDF570u);
GT_TABLE(u8, data_range_length_table, 0x08CDF572u);
GT_GLOBAL(Object_08A4F4D8_entry, g_range_start_offset_entry, 0x08CDF574u);
GT_GLOBAL(u32, g_range_table, 0x08CDF63Cu);
GT_GLOBAL(u16, g_range_table_extra, 0x08CDF640u);
GT_GLOBAL(u16, g_character_code_key_tail, 0x08CDF648u);
GT_GLOBAL(Object_08A4F8B4_entry, g_font_entry_table, 0x08CDF64Cu);
GT_TABLE(u8, data_font_second_template, 0x08CDF700u);
GT_TABLE(u8, data_first_font_template, 0x08CDF72Cu);
GT_TABLE(u8, data_sprite_quad_template, 0x08CDF758u);
GT_GLOBAL(u32, g_list_head, 0x08CDF7BCu);
GT_GLOBAL(u32, g_named_entry_count, 0x08CDF7C0u);
GT_GLOBAL(u32, g_named_entry_kind_0b, 0x08CDF7C4u);
GT_GLOBAL(u32, g_named_entry_kind_0c, 0x08CDF7C8u);
GT_GLOBAL(u32, g_named_entry_kind_0d, 0x08CDF7CCu);
GT_GLOBAL(u32, g_named_entry_kind_0e, 0x08CDF7D0u);
GT_GLOBAL(u32, g_named_entry_kind_0f, 0x08CDF7D4u);
GT_GLOBAL(u32, g_08CDF7D8, 0x08CDF7D8u);
GT_GLOBAL(u32, g_named_entry_kind_10, 0x08CDF7DCu);
GT_GLOBAL(u32, g_08CDF7E0, 0x08CDF7E0u);
GT_GLOBAL(u32, g_08CDF7E4, 0x08CDF7E4u);
GT_GLOBAL(u32, g_08CDF7E8, 0x08CDF7E8u);
GT_GLOBAL(u32, g_08CDF7EC, 0x08CDF7ECu);
GT_GLOBAL(u32, g_named_entry_kind_11, 0x08CDF7F0u);
GT_GLOBAL(u32, g_named_entry_kind_12, 0x08CDF7F4u);
GT_GLOBAL(u32, g_named_entry_kind_13, 0x08CDF7F8u);
GT_GLOBAL(u32, g_named_entry_kind_14, 0x08CDF7FCu);
GT_GLOBAL(u32, g_08CDF800, 0x08CDF800u);
GT_GLOBAL(u32, g_named_entry_kind_15, 0x08CDF804u);
GT_GLOBAL(u32, g_08CDF808, 0x08CDF808u);
GT_TABLE(u8, data_record_table, 0x08CDF80Cu);
GT_TABLE(u32, table_type_names, 0x08CDFA60u);
GT_TABLE(u32, methods_08CDFA84, 0x08CDFA84u);
GT_TABLE(u8, data_dither_table, 0x08CDFA88u);
GT_GLOBAL(Object_089C5148_3, g_selected_entry_highlight_points, 0x08CDFB10u);
GT_GLOBAL(float, g_08CDFB18, 0x08CDFB18u);
GT_GLOBAL(float, g_08CDFB1C, 0x08CDFB1Cu);
GT_GLOBAL(float, g_08CDFB2C, 0x08CDFB2Cu);
GT_TABLE(u32, methods_08CDFB30, 0x08CDFB30u);
GT_TABLE(u32, methods_08CDFB34, 0x08CDFB34u);
GT_TABLE(u32, methods_08CDFB38, 0x08CDFB38u);
GT_GLOBAL(Object_08AD90AC_log_flags, g_log_flags, 0x08CDFB3Cu);
GT_GLOBAL(Object_08AD90AC_logger, g_logger, 0x08CDFB40u);
GT_GLOBAL(u32, g_log_target, 0x08CDFB44u);
GT_GLOBAL(Object_08AD9E08, g_08CDFB48, 0x08CDFB48u);
GT_GLOBAL(Object_08ADAEBC_result, g_slot_descriptor, 0x08CDFB4Cu);
GT_GLOBAL(u32, g_slot_descriptor_id, 0x08CDFB5Cu);
GT_TABLE(u8, data_string_record_table, 0x08CDFB84u);
GT_TABLE(u32, table_pool_object_callbacks, 0x08CDFBB4u);
GT_GLOBAL(Object_08AE3BE8_1, g_active_record_release_message, 0x08CDFC6Cu);
GT_TABLE(u32, methods_08CDFC70, 0x08CDFC70u);
GT_TABLE(u32, methods_08CDFC80, 0x08CDFC80u);
GT_TABLE(u32, methods_08CDFC88, 0x08CDFC88u);
GT_TABLE(u32, methods_08CDFC90, 0x08CDFC90u);
GT_TABLE(u32, methods_08CDFC98, 0x08CDFC98u);
GT_TABLE(u32, methods_08CDFCA0, 0x08CDFCA0u);
GT_TABLE(u32, table_timed_messages, 0x08CDFCC4u);
GT_TABLE(u32, table_08CDFD84, 0x08CDFD84u);
GT_GLOBAL(Object_08AE4568_1, g_record_release_message, 0x08CDFDB8u);
GT_TABLE(u32, methods_08CDFDBC, 0x08CDFDBCu);
GT_TABLE(u8, data_sine_coarse_table, 0x08CDFE18u);
GT_TABLE(u8, data_sine_fine_table, 0x08CDFF9Cu);

}  // namespace gt::game
