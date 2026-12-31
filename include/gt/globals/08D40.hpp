// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08C3.hpp"

namespace gt::game {

GT_GLOBAL(Object_08ADD674, g_pending_counts, 0x08D40000u);
GT_GLOBAL(s8, g_entry_highlight_is_ready, 0x08D404A0u);
GT_GLOBAL(Object_08C3DF88, g_dynres_string_member, 0x08D404ACu);
GT_GLOBAL(u32, g_global_record_table, 0x08D404CCu);
GT_GLOBAL(u32, g_shared_buffer_ref_count, 0x08D404D0u);
GT_GLOBAL(u32, g_cached_default_string, 0x08D404D4u);
GT_GLOBAL(u32, g_current_instance, 0x08D404DCu);
GT_GLOBAL(Object_08AD5098_to, g_audio_output_entries, 0x08D404E4u);
GT_GLOBAL(u32, g_record_kind, 0x08D4056Cu);
GT_GLOBAL(u32, g_reverb_volume_bits, 0x08D40570u);
GT_GLOBAL(u32, g_reverb_third_field, 0x08D40574u);
GT_GLOBAL(u32, g_reverb_first_channel_bits, 0x08D40578u);
GT_GLOBAL(u32, g_reverb_second_channel_bits, 0x08D4057Cu);
GT_GLOBAL(Object_08B2095C, g_named_slot_table, 0x08D40580u);
GT_TABLE(u8, data_named_slots, 0x08D40588u);
GT_GLOBAL(Object_08B1F844, g_registered_global, 0x08D40598u);
GT_GLOBAL(Object_08AC8D20_kListHeadC, g_object_list_head_c, 0x08D4059Cu);
GT_TABLE(u8, data_object_list_lock, 0x08D405A4u);
GT_GLOBAL(Object_08AD90AC_state, g_sound_system_state, 0x08D405D0u);
GT_GLOBAL(u32, g_08D405D8, 0x08D405D8u);
GT_GLOBAL(u32, g_binary_setting, 0x08D405DCu);
GT_GLOBAL(u32, g_aligned_block_cursor, 0x08D405E0u);
GT_GLOBAL(u32, g_08D405E4, 0x08D405E4u);
GT_GLOBAL(Object_08AD9DE8_slot, g_08D405F0, 0x08D405F0u);
GT_GLOBAL(Object_08AD9FF0_state, g_entry_system_state, 0x08D405FCu);
GT_GLOBAL(Object_08AD8C5C, g_entry_list, 0x08D40600u);
GT_GLOBAL(u32, g_entry_node_head, 0x08D40604u);
GT_GLOBAL(Object_08AD8C5C, g_block_entry_list, 0x08D40610u);
GT_GLOBAL(u32, g_block_entry_candidate, 0x08D40614u);
GT_GLOBAL(u32, g_08D40624, 0x08D40624u);
GT_GLOBAL(Object_08ADD800_table, g_pending_match_table, 0x08D40628u);
GT_GLOBAL(u32, g_live_record_array, 0x08D4062Cu);
GT_GLOBAL(u32, g_entry_count, 0x08D40630u);
GT_GLOBAL(u32, g_listed_record_list, 0x08D40634u);
GT_TABLE(u32, table_chain, 0x08D40638u);
GT_GLOBAL(Object_08ADD674, g_release_record_list, 0x08D40644u);
GT_GLOBAL(u32, g_sgxd_bank_list_head, 0x08D40648u);
GT_GLOBAL(Object_08ADD2AC, g_find_matches_lock, 0x08D40654u);
GT_GLOBAL(u32, g_settings_pool, 0x08D40674u);
GT_GLOBAL(u32, g_pool_object_list_head, 0x08D40678u);
GT_GLOBAL(u32, g_record_chain_head, 0x08D4067Cu);
GT_GLOBAL(u32, g_08D40688, 0x08D40688u);
GT_GLOBAL(u32, g_entry_capacity, 0x08D4069Cu);
GT_GLOBAL(Object_08AE34A8_system, g_voice_system, 0x08D40930u);
GT_GLOBAL(Object_08AE2F08_back, g_free_node_target_head, 0x08D40934u);
GT_GLOBAL(u32, g_voice_list, 0x08D40938u);
GT_GLOBAL(u32, g_active_record_head, 0x08D40944u);
GT_GLOBAL(u32, g_08D40958, 0x08D40958u);
GT_GLOBAL(Object_08AD8C5C, g_voice_node_free_list, 0x08D4095Cu);
GT_GLOBAL(u32, g_08D40970, 0x08D40970u);
GT_GLOBAL(u32, g_voice_list_update_flag, 0x08D40974u);
GT_GLOBAL(Object_08AE6620_table, g_pool_table, 0x08D40978u);
GT_GLOBAL(u32, g_free_slot_sentinel, 0x08D4097Cu);
GT_GLOBAL(u32, g_live_voice_list_head, 0x08D40980u);
GT_GLOBAL(u32, g_slot_pool, 0x08D4098Cu);
GT_GLOBAL(u32, g_08D409A0, 0x08D409A0u);
GT_GLOBAL(u32, g_voice_group_ring, 0x08D409A4u);
GT_GLOBAL(u32, g_voice_group_free_head, 0x08D409A8u);
GT_GLOBAL(u32, g_08D409B8, 0x08D409B8u);
GT_GLOBAL(Object_08AD8C5C, g_fade_node_list, 0x08D409BCu);
GT_GLOBAL(u32, g_parameter_fade_list_head, 0x08D409C0u);
GT_GLOBAL(u32, g_08D409D0, 0x08D409D0u);
GT_GLOBAL(Object_08AE65FC, g_pool_table_record, 0x08D409D4u);
GT_GLOBAL(u32, g_voice_group_request_flag, 0x08D40A34u);
GT_GLOBAL(Object_08AE9540_table, g_numbered_entry_table, 0x08D40A38u);
GT_GLOBAL(u32, g_level_record_table, 0x08D40A3Cu);
GT_GLOBAL(u32, g_08D40A40, 0x08D40A40u);
GT_TABLE(u8, data_table_entry_base, 0x08D40AC4u);
GT_TABLE(u8, data_entry_range_end_offset, 0x08D40AC8u);

}  // namespace gt::game
