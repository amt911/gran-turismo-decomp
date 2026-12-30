// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(Object_08AF4BF8_matrix, g_global_matrix, 0x08D47080u);
GT_GLOBAL(Object_08ACD7F4_1, g_static_mutex, 0x08D470C4u);
GT_GLOBAL(Object_08C40C90_result, g_static_globals_start, 0x08D470F8u);
GT_GLOBAL(u32, g_current_track, 0x08D471B8u);
GT_GLOBAL(u32, g_sprite_index_base, 0x08D471BCu);
GT_GLOBAL(u32, g_sprite_owner, 0x08D471C0u);
GT_GLOBAL(Object_08C40C90_result, g_sprite_entries, 0x08D471C4u);
GT_GLOBAL(float, g_fog_colour_scale, 0x08D47204u);
GT_GLOBAL(u8, g_08D47210, 0x08D47210u);
GT_GLOBAL(u8, g_08D47211, 0x08D47211u);
GT_GLOBAL(u8, g_08D47212, 0x08D47212u);
GT_GLOBAL(u8, g_08D47213, 0x08D47213u);
GT_GLOBAL(u8, g_08D47214, 0x08D47214u);
GT_GLOBAL(u8, g_08D47259, 0x08D47259u);
GT_GLOBAL(u32, g_index_bound_low, 0x08D4725Cu);
GT_GLOBAL(u32, g_index_bound_high, 0x08D47260u);
GT_GLOBAL(u32, g_range_low, 0x08D47264u);
GT_GLOBAL(u32, g_range_high, 0x08D47268u);
GT_GLOBAL(float, g_band_ratio, 0x08D4726Cu);
GT_GLOBAL(float, g_band_exponent, 0x08D47270u);
GT_GLOBAL(u8, g_08D47274, 0x08D47274u);
GT_GLOBAL(u8, g_08D47275, 0x08D47275u);
GT_GLOBAL(u32, g_08D47278, 0x08D47278u);
GT_GLOBAL(u32, g_08D4727C, 0x08D4727Cu);
GT_GLOBAL(u32, g_08D47288, 0x08D47288u);
GT_GLOBAL(u32, g_08D4728C, 0x08D4728Cu);
GT_GLOBAL(u32, g_08D47290, 0x08D47290u);
GT_GLOBAL(u32, g_track_stamp, 0x08D47294u);
GT_GLOBAL(u32, g_08D472A0, 0x08D472A0u);
GT_GLOBAL(u32, g_08D472A4, 0x08D472A4u);
GT_GLOBAL(u8, g_08D472AC, 0x08D472ACu);
GT_GLOBAL(u32, g_script_mode, 0x08D472B0u);
GT_GLOBAL(u32, g_08D472B4, 0x08D472B4u);
GT_GLOBAL(u8, g_08D472B8, 0x08D472B8u);
GT_GLOBAL(u8, g_object_matrix_active, 0x08D472FCu);
GT_TABLE(u8, table_tetrahedron_guard, 0x08D47308u);
GT_TABLE(float, table_tetrahedron_tolerance, 0x08D47310u);
GT_GLOBAL(u32, g_08D47344, 0x08D47344u);
GT_GLOBAL(u32, g_08D47348, 0x08D47348u);
GT_GLOBAL(Object_08B09738, g_ring_buffer, 0x08D4734Cu);
GT_TABLE(u8, data_light_mutex, 0x08D47394u);
GT_GLOBAL(u32, g_current_manager, 0x08D473BCu);
GT_GLOBAL(Object_08ACD7F4_1, g_record_mutex, 0x08D473C0u);
GT_GLOBAL(Object_08ACD7F4_1, g_session_mutex, 0x08D473E8u);
GT_GLOBAL(Object_08B1F844, g_global_list, 0x08D47414u);
GT_GLOBAL(u32, g_object_node_list_head, 0x08D47418u);
GT_TABLE(u8, data_all_objects_heap_lock, 0x08D47420u);
GT_GLOBAL(u32, g_global_objects_memory, 0x08D47448u);
GT_GLOBAL(u32, g_thread_flag, 0x08D4744Cu);
GT_GLOBAL(u32, g_08D47450, 0x08D47450u);
GT_GLOBAL(Object_08B2C2C8, g_critical_section, 0x08D47454u);
GT_GLOBAL(Object_08B1F928, g_sorted_list, 0x08D4745Cu);
GT_GLOBAL(u32, g_second_global_list, 0x08D47460u);
GT_GLOBAL(Object_08ACD404_1, g_list_lock, 0x08D47468u);
GT_GLOBAL(u8, g_global_lists_is_ready, 0x08D47494u);
GT_GLOBAL(u8, g_callback_thread_active, 0x08D47495u);
GT_GLOBAL(u32, g_kept_answer, 0x08D47498u);
GT_GLOBAL(u32, g_callback_thread_id, 0x08D4749Cu);
GT_GLOBAL(Object_08B84D4C, g_08D474C0, 0x08D474C0u);
GT_TABLE(u8, table_save_key_block, 0x08D47500u);
GT_GLOBAL(Object_08B84C34, g_save_key_block_object, 0x08D47540u);
GT_TABLE(u8, data_08D47554, 0x08D47554u);
GT_GLOBAL(Object_08AD6334, g_08D477D4, 0x08D477D4u);
GT_GLOBAL(Object_08ACD7F4_1, g_file_request_mutex, 0x08D477F0u);
GT_GLOBAL(Object_08ACD7F4_1, g_aligned_read_mutex, 0x08D47840u);
GT_TABLE(u8, data_static_buffer, 0x08D47880u);

}  // namespace gt::game
