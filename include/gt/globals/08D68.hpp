// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(Object_08B0DC34, g_name_table_12, 0x08D68888u);
GT_GLOBAL(Object_08B2095C, g_name_table_75, 0x08D68890u);
GT_GLOBAL(Object_08B2095C, g_name_table_43, 0x08D68898u);
GT_GLOBAL(Object_08B2095C, g_name_table_4, 0x08D688A0u);
GT_GLOBAL(Object_08B2095C, g_name_table_8, 0x08D688A8u);
GT_GLOBAL(Object_08B2095C, g_name_table_7, 0x08D688B0u);
GT_GLOBAL(Object_08B18E40_list, g_table_a_list, 0x08D688ECu);
GT_GLOBAL(Object_08B19A8C_table_b, g_table_b_list, 0x08D688FCu);
GT_GLOBAL(Object_08B64494, g_08D68928, 0x08D68928u);
GT_GLOBAL(u32, g_static_instance, 0x08D68930u);
GT_GLOBAL(Object_08B19F10, g_08D6896C, 0x08D6896Cu);
GT_GLOBAL(Object_08C19CEC, g_exit_game_flag_object, 0x08D689D0u);
GT_GLOBAL(u8, g_shutdown_flag, 0x08D689E0u);
GT_GLOBAL(Object_08ACD7F4_1, g_shutdown_lock, 0x08D689E4u);
GT_GLOBAL(Object_08C19C20, g_system_config, 0x08D68A0Cu);
GT_GLOBAL(u8, g_second_flag, 0x08D68A24u);
GT_GLOBAL(u32, g_shutdown_finalizer, 0x08D68A28u);
GT_GLOBAL(u8, g_first_flag, 0x08D68A2Cu);
GT_GLOBAL(u8, g_shutdown_requested, 0x08D68A2Du);
GT_GLOBAL(u8, g_shutdown_hold_flag, 0x08D68A2Eu);
GT_GLOBAL(u8, g_shutdown_walked_flag, 0x08D68A2Fu);
GT_GLOBAL(Object_08B1C500, g_counter_1, 0x08D68A30u);
GT_GLOBAL(Object_08B1C500, g_counter_2, 0x08D68A50u);
GT_GLOBAL(Object_08B1C500, g_counter_3, 0x08D68A70u);
GT_GLOBAL(u32, g_clock_value, 0x08D68A80u);
GT_GLOBAL(u8, g_08D68A90, 0x08D68A90u);
GT_GLOBAL(u8, g_08D68A91, 0x08D68A91u);
GT_GLOBAL(Object_08B1DEB4, g_global_tree, 0x08D68A94u);
GT_GLOBAL(Object_08B1DDEC, g_static_node, 0x08D68AACu);
GT_GLOBAL(Object_08B1DD50, g_path_node, 0x08D68AC4u);
GT_GLOBAL(u32, g_pending_node_list, 0x08D68ADCu);
GT_GLOBAL(u8, g_items_enabled, 0x08D68AE0u);
GT_GLOBAL(Object_08C4E950, g_string_tree, 0x08D68AE8u);
GT_GLOBAL(Object_08B5F174, g_string_tree_end, 0x08D68AECu);
GT_GLOBAL(Object_08ACD7F4_1, g_string_tree_mutex, 0x08D68B00u);
GT_GLOBAL(Object_08B1ED60, g_08D68B2C, 0x08D68B2Cu);
GT_GLOBAL(s8, g_instance_08_is_ready, 0x08D68B30u);
GT_GLOBAL(u32, g_methods_instance_1, 0x08D68B38u);
GT_GLOBAL(u32, g_instance_08_init_flag, 0x08D68B3Cu);
GT_GLOBAL(s8, g_instance_08b_is_ready, 0x08D68B40u);
GT_GLOBAL(u32, g_methods_instance_2, 0x08D68B48u);
GT_GLOBAL(u32, g_instance_08b_init_flag, 0x08D68B4Cu);
GT_GLOBAL(Object_08B20D10, g_two_entry_table, 0x08D68B50u);
GT_GLOBAL(u32, g_08D68B70, 0x08D68B70u);
GT_TABLE(u32, table_destroy_methods, 0x08D68B74u);
GT_GLOBAL(Object_08B21C74, g_default_packet, 0x08D68B7Cu);
GT_GLOBAL(Object_08C19C20, g_remap_config, 0x08D68C74u);
GT_GLOBAL(Object_08B1F844, g_static_list_node, 0x08D68C8Cu);
GT_GLOBAL(u32, g_path_match_node_head, 0x08D68C90u);
GT_TABLE(u8, data_path_match_heap_lock, 0x08D68C98u);
GT_GLOBAL(Object_08ACD404_1, g_locked_counter_lock, 0x08D68CC8u);
GT_GLOBAL(u32, g_locked_counter, 0x08D68CF4u);
GT_GLOBAL(u32, g_usb_send_state, 0x08D68CF8u);
GT_GLOBAL(Object_08B2D45C_state_address, g_usb_device_state, 0x08D68CFCu);
GT_GLOBAL(Object_08B2D61C_state, g_usb_module_state, 0x08D68D00u);
GT_GLOBAL(Object_08B2D314_state_address, g_usb_event_state, 0x08D68D40u);
GT_GLOBAL(u32, g_usb_transfer_module, 0x08D68D44u);
GT_GLOBAL(u32, g_usb_transfer_thread, 0x08D68D48u);
GT_GLOBAL(u8, g_usb_transfer_busy, 0x08D68D4Cu);
GT_GLOBAL(u32, g_usb_send_remaining, 0x08D68D50u);
GT_GLOBAL(u32, g_usb_send_source, 0x08D68D54u);
GT_GLOBAL(Object_08B2D314_handle_address, g_event_handle, 0x08D68D58u);
GT_GLOBAL(u32, g_power_event_mask, 0x08D68D5Cu);
GT_GLOBAL(u32, g_08D68D60, 0x08D68D60u);
GT_GLOBAL(u32, g_08D68D64, 0x08D68D64u);
GT_GLOBAL(u32, g_wide_result_low, 0x08D68D68u);
GT_GLOBAL(u32, g_wide_result_high, 0x08D68D6Cu);
GT_GLOBAL(u32, g_global_thread_handle, 0x08D68D84u);
GT_GLOBAL(Object_08B2E55C_count_address, g_thread_stack_range_count, 0x08D68D88u);
GT_GLOBAL(Object_08B2E13C_entry, g_thread_stack_range_table, 0x08D68DC0u);

}  // namespace gt::game
