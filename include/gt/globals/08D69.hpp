// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(u32, g_callback_list_head, 0x08D690C0u);
GT_GLOBAL(Object_08ACD404_1, g_global_waiter_lock, 0x08D690C4u);
GT_GLOBAL(u32, g_suspend_state, 0x08D690F0u);
GT_GLOBAL(u8, g_callback_pending_flag, 0x08D690F4u);
GT_GLOBAL(u32, g_singleton_thread, 0x08D690F8u);
GT_GLOBAL(Object_08B2EDD4, g_network_module_entry_102, 0x08D690FCu);
GT_GLOBAL(Object_08B2EDD4, g_network_module_entry_101, 0x08D69110u);
GT_GLOBAL(Object_08B2EDD4, g_network_module_entry_100, 0x08D69124u);
GT_GLOBAL(Object_08B1C500, g_pump_counter, 0x08D69138u);
GT_GLOBAL(u32, g_global_thread, 0x08D69158u);
GT_GLOBAL(u8, g_global_thread_busy, 0x08D6915Cu);
GT_GLOBAL(u32, g_event_matcher, 0x08D69160u);
GT_GLOBAL(Object_08B2F1B4, g_adhoc_matching_block, 0x08D69164u);
GT_GLOBAL(u32, g_network_mode, 0x08D69168u);
GT_GLOBAL(u8, g_network_initialized, 0x08D6916Cu);
GT_GLOBAL(Object_08B31950, g_network_manager, 0x08D69170u);
GT_GLOBAL(u32, g_adhoc_scan_state, 0x08D69174u);
GT_GLOBAL(u32, g_08D69178, 0x08D69178u);
GT_GLOBAL(Object_08B20BE0, g_static_object_list_node, 0x08D6918Cu);
GT_GLOBAL(Object_08B32A98, g_static_object_slot_0, 0x08D69198u);
GT_GLOBAL(u32, g_static_object_chain_node, 0x08D691A4u);
GT_GLOBAL(u32, g_static_object_handle, 0x08D691A8u);
GT_GLOBAL(Object_08B218D4, g_static_object_instance, 0x08D691ACu);
GT_GLOBAL(Object_08B32FDC_1, g_id_request_packet, 0x08D691B4u);
GT_GLOBAL(u32, g_08D691C8, 0x08D691C8u);
GT_GLOBAL(u32, g_id_request_handle, 0x08D691CCu);
GT_GLOBAL(Object_08B218D4, g_id_request_object, 0x08D691D0u);
GT_GLOBAL(Object_08B331B0, g_controller_sampling_state, 0x08D691D8u);
GT_GLOBAL(u32, g_thread_object, 0x08D691E0u);
GT_GLOBAL(u8, g_thread_stopped_flag, 0x08D691E4u);
GT_GLOBAL(Object_08C19CEC, g_controller_poll_globals, 0x08D691F0u);
GT_GLOBAL(u32, g_umd_notify_value, 0x08D69204u);
GT_GLOBAL(u32, g_umd_callback_handle, 0x08D69208u);
GT_GLOBAL(u32, g_umd_drive_counter, 0x08D6920Cu);
GT_GLOBAL(u8, g_umd_drive_is_ready, 0x08D69210u);
GT_GLOBAL(Object_08B2C2C8, g_tracked_file_table_lock, 0x08D69214u);
GT_TABLE(u32, table_tracked_file_handles, 0x08D6921Cu);
GT_TABLE(u32, table_key_positions, 0x08D69220u);
GT_GLOBAL(u32, g_tracked_file_count, 0x08D6925Cu);
GT_GLOBAL(Object_08B1A8E4, g_power_listener_object, 0x08D69260u);
GT_GLOBAL(u32, g_power_mode_event_count, 0x08D69270u);
GT_GLOBAL(u32, g_memory_stick_callback_handle, 0x08D69274u);
GT_GLOBAL(Object_08ACD7F4_1, g_08D69278, 0x08D69278u);
GT_TABLE(u8, data_08D692A0, 0x08D692A0u);
GT_GLOBAL(u32, g_memory_block_list_head, 0x08D69408u);
GT_GLOBAL(u32, g_reserved_region_size, 0x08D694C0u);
GT_GLOBAL(u32, g_reserved_region_base, 0x08D694C4u);
GT_GLOBAL(u32, g_08D694C8, 0x08D694C8u);
GT_GLOBAL(u32, g_08D694CC, 0x08D694CCu);
GT_GLOBAL(u32, g_empty_label, 0x08D694D4u);
GT_GLOBAL(u32, g_08D694D8, 0x08D694D8u);
GT_GLOBAL(u32, g_element_bit_count, 0x08D694E4u);
GT_GLOBAL(u32, g_build_object_1_hook, 0x08D694ECu);
GT_GLOBAL(u32, g_report_message_hook, 0x08D694F0u);
GT_GLOBAL(u32, g_08D694F4, 0x08D694F4u);
GT_GLOBAL(u32, g_08D694F8, 0x08D694F8u);
GT_GLOBAL(u32, g_global_thread_buffer, 0x08D694FCu);
GT_GLOBAL(u32, g_global_thread_object, 0x08D69500u);
GT_GLOBAL(u32, g_connection_count, 0x08D69508u);
GT_GLOBAL(Object_08B48E44, g_unit_system, 0x08D6950Cu);
GT_TABLE(u8, data_08D69510, 0x08D69510u);
GT_GLOBAL(u32, g_language_id, 0x08D69514u);
GT_GLOBAL(Object_08B49858, g_language_setting, 0x08D69524u);
GT_TABLE(u8, data_language_table, 0x08D69528u);
GT_GLOBAL(u8, g_language_table_is_ready, 0x08D69598u);
GT_GLOBAL(u32, g_08D6959C, 0x08D6959Cu);
GT_GLOBAL(u32, g_08D695BC, 0x08D695BCu);
GT_GLOBAL(u32, g_08D695C0, 0x08D695C0u);
GT_GLOBAL(float, g_morph_amount, 0x08D695C4u);
GT_GLOBAL(Object_08B54810, g_mesh_copy_pool, 0x08D695C8u);

}  // namespace gt::game
