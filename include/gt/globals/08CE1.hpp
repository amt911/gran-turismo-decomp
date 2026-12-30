// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_TABLE(u8, data_08CE11F4, 0x08CE11F4u);
GT_GLOBAL(u32, g_08CE11F8, 0x08CE11F8u);
GT_GLOBAL(u8, g_timezone_rules, 0x08CE11FCu);
GT_GLOBAL(u32, g_daylight_start_time, 0x08CE1210u);
GT_GLOBAL(u32, g_daylight_end_time, 0x08CE122Cu);
GT_GLOBAL(u32, g_timezone_north_flag, 0x08CE1234u);
GT_GLOBAL(u32, g_timezone_names, 0x08CE1238u);
GT_GLOBAL(u32, g_environment_table, 0x08CE1240u);
GT_TABLE(u32, table_08CE1248, 0x08CE1248u);
GT_GLOBAL(u32, g_08CE1288, 0x08CE1288u);
GT_GLOBAL(u32, g_08CE128C, 0x08CE128Cu);
GT_GLOBAL(u32, g_08CE1290, 0x08CE1290u);
GT_GLOBAL(u32, g_08CE1294, 0x08CE1294u);
GT_GLOBAL(u32, g_base64_table, 0x08CE1298u);
GT_TABLE(u8, data_base64_decode_table, 0x08CE129Cu);
GT_GLOBAL(u8, g_static_constructors_is_ready, 0x08CE1400u);
GT_GLOBAL(Object_08B5F174, g_exception_frames, 0x08CE1404u);
GT_TABLE(u32, table_08CE141C, 0x08CE141Cu);
GT_GLOBAL(Object_08B84D4C, g_08CE1428, 0x08CE1428u);
GT_GLOBAL(Object_08B84C34, g_08CE143C, 0x08CE143Cu);
GT_TABLE(u8, data_script_binding_entry_1, 0x08CE1450u);
GT_TABLE(u8, data_script_binding_entry_2, 0x08CE1478u);
GT_TABLE(u8, data_script_binding_entry_3, 0x08CE14A0u);
GT_TABLE(u8, data_script_binding_entry_4, 0x08CE14C8u);
GT_TABLE(u8, data_script_binding_entry_5, 0x08CE14F0u);
GT_TABLE(u8, data_script_binding_entry_6, 0x08CE1518u);
GT_TABLE(u8, data_script_binding_entry_7, 0x08CE1540u);
GT_TABLE(u8, data_script_binding_entry_8, 0x08CE1568u);
GT_TABLE(u8, data_script_binding_entry_9, 0x08CE1590u);
GT_TABLE(u8, data_script_binding_entry_10, 0x08CE15B8u);
GT_TABLE(u8, data_script_binding_entry_11, 0x08CE15E0u);
GT_TABLE(u8, data_script_binding_entry_12, 0x08CE1608u);
GT_TABLE(u8, data_script_binding_entry_13, 0x08CE1630u);
GT_TABLE(u8, data_script_binding_entry_14, 0x08CE1658u);
GT_TABLE(u8, data_script_binding_entry_15, 0x08CE1680u);
GT_TABLE(u8, data_script_binding_entry_16, 0x08CE16A8u);
GT_TABLE(u8, data_script_binding_entry_17, 0x08CE16D0u);
GT_TABLE(u8, data_script_binding_entry_18, 0x08CE16F8u);
GT_TABLE(u8, data_script_binding_entry_19, 0x08CE1720u);
GT_TABLE(u8, data_script_binding_entry_20, 0x08CE1748u);
GT_TABLE(u8, data_script_binding_entry_21, 0x08CE1770u);
GT_GLOBAL(Object_08B1DDEC, g_global_binding_node_1, 0x08CE1798u);
GT_GLOBAL(Object_08B1D4DC, g_global_binding_value_1, 0x08CE17B0u);
GT_GLOBAL(Object_08B1DDEC, g_global_binding_node_2, 0x08CE17C0u);
GT_GLOBAL(Object_08B1D4DC, g_global_binding_value_2, 0x08CE17D8u);
GT_GLOBAL(Object_08B1DDEC, g_global_binding_node_3, 0x08CE17E8u);
GT_GLOBAL(Object_08B1D4DC, g_global_binding_value_3, 0x08CE1800u);
GT_GLOBAL(Object_08B1DDEC, g_global_binding_node_4, 0x08CE1810u);
GT_GLOBAL(Object_08B1D4DC, g_global_binding_value_4, 0x08CE1828u);
GT_GLOBAL(Object_08B1DDEC, g_global_binding_node_5, 0x08CE1838u);
GT_GLOBAL(Object_08B1D4DC, g_global_binding_value_5, 0x08CE1850u);
GT_GLOBAL(Object_08B1DDEC, g_global_binding_node_6, 0x08CE1860u);
GT_GLOBAL(Object_08B1D4DC, g_global_binding_value_6, 0x08CE1878u);
GT_TABLE(u32, table_08CE1888, 0x08CE1888u);
GT_TABLE(u32, table_08CE1938, 0x08CE1938u);
GT_GLOBAL(Object_08B0CE24, g_08CE19E8, 0x08CE19E8u);
GT_TABLE(u32, table_08CE1EE0, 0x08CE1EE0u);
GT_GLOBAL(Object_08B1DDEC, g_global_binding_node_7, 0x08CE1EECu);
GT_GLOBAL(Object_08B1D4DC, g_global_binding_value_7, 0x08CE1F08u);
GT_GLOBAL(u32, g_static_list_next_node, 0x08CE1F18u);
GT_GLOBAL(u32, g_static_list_object_node, 0x08CE1F1Cu);
GT_GLOBAL(u32, g_static_list2_next_node, 0x08CE1F20u);
GT_GLOBAL(u32, g_static_list2_node_pointer, 0x08CE1F24u);
GT_GLOBAL(u32, g_08CE1F28, 0x08CE1F28u);
GT_GLOBAL(u32, g_mutex_list_head, 0x08CE1F30u);
GT_GLOBAL(Object_08ACEFD4, g_08CE1F38, 0x08CE1F38u);

}  // namespace gt::game
