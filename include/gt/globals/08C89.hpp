// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"

namespace gt::game {

GT_TABLE(u8, data_look_at_vectors, 0x08C89118u);
GT_TABLE(u32, table_child_frame_values, 0x08C89124u);
GT_TABLE(u32, table_child_frame_values_2, 0x08C89130u);
GT_TABLE(u8, table_string_map, 0x08C8913Cu);
GT_TABLE(u8, table_default_tag, 0x08C89158u);
GT_TABLE(u32, table_camera_rig_values, 0x08C8918Cu);
GT_TABLE(u8, data_08C891EC, 0x08C891ECu);
GT_GLOBAL(Object_08875330_result, g_member_function_record, 0x08C891F0u);
GT_GLOBAL(u32, g_bit_start, 0x08C8981Cu);
GT_GLOBAL(u32, g_bit_length, 0x08C89820u);
GT_GLOBAL(u32, g_08C89824, 0x08C89824u);
GT_GLOBAL(u32, g_08C89828, 0x08C89828u);
GT_GLOBAL(u32, g_08C8982C, 0x08C8982Cu);
GT_GLOBAL(u32, g_08C89830, 0x08C89830u);
GT_GLOBAL(u32, g_08C89834, 0x08C89834u);
GT_GLOBAL(u32, g_08C89838, 0x08C89838u);
GT_TABLE(u8, data_input_state_masks, 0x08C8983Cu);
GT_TABLE(u8, data_record_type_descriptor, 0x08C89848u);
GT_TABLE(u8, data_object_entries, 0x08C8984Cu);
GT_TABLE(u8, data_string_index_table, 0x08C89898u);
GT_GLOBAL(u32, g_lookup_table_key, 0x08C898D0u);
GT_GLOBAL(Object_0888195C_pair_value, g_lookup_table_pair_value, 0x08C898D8u);
GT_TABLE(u32, table_setting_names, 0x08C8994Cu);
GT_GLOBAL(u32, g_named_point_x_bits, 0x08C89980u);
GT_GLOBAL(u32, g_named_point_y_bits, 0x08C89984u);
GT_GLOBAL(u32, g_named_point_z_bits, 0x08C89988u);
GT_TABLE(u8, data_08C899B4, 0x08C899B4u);
GT_TABLE(u8, data_08C899F4, 0x08C899F4u);
GT_GLOBAL(u32, g_08C899F8, 0x08C899F8u);
GT_GLOBAL(Object_08AF92E8_2, g_source_object_playback_state, 0x08C89A00u);
GT_GLOBAL(u32, g_08C89A10, 0x08C89A10u);
GT_GLOBAL(u32, g_08C89A14, 0x08C89A14u);
GT_TABLE(u8, table_08C89A48, 0x08C89A48u);
GT_TABLE(u8, data_08C89A54, 0x08C89A54u);
GT_TABLE(u8, data_08C89A5C, 0x08C89A5Cu);
GT_TABLE(u8, data_08C89A64, 0x08C89A64u);
GT_GLOBAL(u32, g_node_request_pair, 0x08C89A6Cu);
GT_GLOBAL(Object_0888A0F4_origin, g_dispatch_origin, 0x08C89A74u);
GT_TABLE(u8, table_entry_initialization_data, 0x08C89A84u);
GT_GLOBAL(Object_08AF92E8_2, g_playback_state, 0x08C89A88u);
GT_TABLE(u8, data_default_model_code, 0x08C89CDCu);
GT_TABLE(u32, table_pair_flags, 0x08C89CF8u);
GT_TABLE(u32, table_pair_flags_2, 0x08C89D08u);
GT_TABLE(u32, methods_08C89D9C, 0x08C89D9Cu);
GT_TABLE(u8, table_record_parameter_defaults, 0x08C89DC0u);
GT_TABLE(u32, table_nearest_point_ids, 0x08C89DC4u);
GT_TABLE(u8, data_nearest_point_table_end, 0x08C89DD0u);
GT_TABLE(u32, table_nearest_candidate_ids, 0x08C89DE0u);
GT_TABLE(u8, data_nearest_candidate_table_end, 0x08C89DF4u);
GT_TABLE(u8, data_08C89E64, 0x08C89E64u);
GT_TABLE(u32, methods_08C89E7C, 0x08C89E7Cu);
GT_TABLE(u8, table_request_string, 0x08C89F2Cu);
GT_TABLE(u32, methods_08C89F30, 0x08C89F30u);
GT_TABLE(u8, data_clamped_field_limits, 0x08C89F6Cu);

}  // namespace gt::game
