// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_TABLE(u8, data_pool_end, 0x08D721A0u);
GT_TABLE(u8, data_exception_globals, 0x08D721A8u);
GT_GLOBAL(s8, g_library_init_state, 0x08D721B0u);
GT_GLOBAL(u8, g_library_init_counter, 0x08D721B1u);
GT_GLOBAL(u32, g_new_handler, 0x08D721B4u);
GT_GLOBAL(u32, g_listed_mutex, 0x08D721B8u);
GT_GLOBAL(u32, g_08D721BC, 0x08D721BCu);
GT_GLOBAL(Object_08B64260_flag, g_mutex_lock_flag, 0x08D721C4u);
GT_GLOBAL(Object_08B5C2B0, g_locale_facet_1, 0x08D721C8u);
GT_GLOBAL(Object_08B5C2B0, g_locale_facet_2, 0x08D721D4u);
GT_GLOBAL(Object_08C5A260, g_wide_locale_object, 0x08D721DCu);
GT_GLOBAL(Object_08C58EBC, g_byte_locale_payload, 0x08D722A4u);
GT_GLOBAL(Object_08C5905C, g_second_locale_payload, 0x08D722E8u);
GT_GLOBAL(Object_08C595BC, g_word_locale_payload, 0x08D7232Cu);
GT_GLOBAL(Object_08C5A5F4, g_locale_messages, 0x08D72394u);
GT_GLOBAL(Object_08C5A310, g_plain_f_facet, 0x08D723A4u);
GT_GLOBAL(u32, g_08D723A8, 0x08D723A8u);
GT_GLOBAL(Object_08C5A530, g_plain_e_facet, 0x08D723ACu);
GT_GLOBAL(u32, g_08D723B0, 0x08D723B0u);
GT_GLOBAL(Object_08B610C0, g_wide_timepunct_facet, 0x08D723B4u);
GT_GLOBAL(Object_08C593D8, g_plain_d_facet, 0x08D723C8u);
GT_GLOBAL(u32, g_08D723CC, 0x08D723CCu);
GT_GLOBAL(Object_08C592D4, g_plain_c_facet, 0x08D723D0u);
GT_GLOBAL(u32, g_08D723D4, 0x08D723D4u);
GT_GLOBAL(Object_08B60910, g_byte_object, 0x08D723D8u);
GT_GLOBAL(Object_08B60A94, g_second_object, 0x08D723E4u);
GT_GLOBAL(Object_08B646D8, g_flag_codecvt_facet, 0x08D723F0u);
GT_GLOBAL(Object_08C59E90, g_plain_b_facet, 0x08D723FCu);
GT_GLOBAL(u32, g_08D72400, 0x08D72400u);
GT_GLOBAL(Object_08C59B3C, g_plain_a_facet, 0x08D72404u);
GT_GLOBAL(u32, g_08D72408, 0x08D72408u);
GT_GLOBAL(Object_08B60F40, g_word_object, 0x08D7240Cu);
GT_GLOBAL(Object_08C5A97C, g_08D72418, 0x08D72418u);
GT_GLOBAL(Object_08B64CD0, g_stream_ctype_facet, 0x08D72424u);
GT_GLOBAL(Object_08B5D788_result, g_first_table, 0x08D72644u);
GT_GLOBAL(Object_08B5D3DC_first, g_second_table, 0x08D7267Cu);
GT_GLOBAL(Object_08B5E2CC_table_text, g_table_text, 0x08D726B4u);
GT_GLOBAL(u8, g_locale_default_f1, 0x08D726B5u);
GT_GLOBAL(u32, g_table_object, 0x08D726C0u);
GT_GLOBAL(Object_08B5C14C, g_once_initialized_object, 0x08D726D8u);
GT_GLOBAL(Object_08B5D3DC, g_08D726DC, 0x08D726DCu);
GT_GLOBAL(Object_08C53F94, g_stream_buffer_c, 0x08D726F4u);
GT_GLOBAL(Object_08C53F94, g_stream_buffer_b, 0x08D72798u);
GT_GLOBAL(Object_08C53F94, g_stream_buffer_a, 0x08D7283Cu);
GT_GLOBAL(Object_08B5BB0C_s1, g_third_stream_record, 0x08D728E0u);
GT_GLOBAL(Object_08B5C450, g_member_object_c_reference, 0x08D728FCu);
GT_GLOBAL(Object_08B5BB0C_s0, g_second_stream_record, 0x08D72908u);
GT_GLOBAL(Object_08B5C450, g_member_object_b_reference, 0x08D72924u);
GT_GLOBAL(Object_08B5BB0C_s7, g_first_stream_record, 0x08D72930u);
GT_GLOBAL(Object_08B5C450, g_member_object_a_reference, 0x08D7294Cu);
GT_GLOBAL(u32, g_flush_stream_1, 0x08D72958u);
GT_GLOBAL(Object_08C709A4, g_view_object_d, 0x08D7295Cu);
GT_GLOBAL(u32, g_flush_stream_2, 0x08D729E4u);
GT_GLOBAL(Object_08C709A4, g_view_object_c, 0x08D729E8u);
GT_GLOBAL(u32, g_08D729F4, 0x08D729F4u);
GT_GLOBAL(u32, g_flush_stream_3, 0x08D72A70u);
GT_GLOBAL(Object_08C709A4, g_view_object_a, 0x08D72A74u);
GT_GLOBAL(u32, g_stream_method_table, 0x08D72AFCu);
GT_GLOBAL(u32, g_08D72B00, 0x08D72B00u);
GT_GLOBAL(Object_08B6534C, g_view_object_b, 0x08D72B04u);
GT_GLOBAL(u32, g_flush_stream_3_reference, 0x08D72B74u);
GT_GLOBAL(Object_08B60804, g_flush_reference_count, 0x08D72B90u);
GT_GLOBAL(Object_08B60804, g_next_index_counter, 0x08D72B98u);
GT_GLOBAL(u8, g_terminate_called_flag, 0x08D72BA8u);
GT_TABLE(u8, table_bytecode_kinds, 0x08D72BB4u);
GT_GLOBAL(u8, g_unwind_context_state, 0x08D72BD1u);
GT_TABLE(u8, data_bytecode_kinds_end, 0x08D72CE6u);
GT_GLOBAL(Object_08B76940_lock_word, g_lock_word, 0x08D72CECu);
GT_TABLE(u32, table_frame_record_sentinel, 0x08D72CF0u);
GT_GLOBAL(u32, g_frame_record_root, 0x08D72CF4u);
GT_GLOBAL(u32, g_record_list_head, 0x08D72CF8u);
GT_GLOBAL(u32, g_bump_alloc_cursor, 0x08D72CFCu);
GT_GLOBAL(u32, g_bump_alloc_base, 0x08D72D00u);
GT_GLOBAL(u32, g_bump_alloc_end, 0x08D72D04u);
GT_GLOBAL(Object_08B77A54_holder, g_heap_block_holder, 0x08D72D08u);
GT_GLOBAL(Object_08B79E68_chain, g_thread_record_chain, 0x08D72D1Cu);
GT_GLOBAL(u32, g_time_zone_rule_year, 0x08D72E20u);
GT_GLOBAL(u32, g_timezone_daylight, 0x08D72E24u);
GT_GLOBAL(u32, g_has_daylight_saving, 0x08D72E28u);
GT_GLOBAL(u32, g_timezone_previous, 0x08D72E2Cu);
GT_TABLE(u8, data_time_zone_standard_name, 0x08D72E30u);
GT_TABLE(u8, data_time_zone_name, 0x08D72E3Cu);
GT_GLOBAL(u32, g_channel_thread_state, 0x08D72E4Cu);
GT_GLOBAL(u32, g_mixer_thread_stop_flag, 0x08D72E50u);
GT_TABLE(u8, data_channel_data_2, 0x08D72E54u);
GT_TABLE(u8, data_channel_data_1, 0x08D72EC4u);
GT_TABLE(u8, data_mixer_base_offset, 0x08D72ED4u);

}  // namespace gt::game
