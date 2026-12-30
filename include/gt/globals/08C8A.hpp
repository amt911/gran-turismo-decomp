// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08AF.hpp"

namespace gt::game {

GT_TABLE(u32, methods_08C8A120, 0x08C8A120u);
GT_TABLE(u8, data_08C8A21C, 0x08C8A21Cu);
GT_TABLE(u8, data_particle_scales, 0x08C8A220u);
GT_TABLE(u8, data_particle_corner_frames, 0x08C8A2A0u);
GT_TABLE(u8, data_config_colors, 0x08C8A320u);
GT_TABLE(float, table_speed_values, 0x08C8A364u);
GT_TABLE(u8, data_08C8A384, 0x08C8A384u);
GT_TABLE(float, table_size_class_scales, 0x08C8A388u);
GT_TABLE(u32, table_particle_types, 0x08C8A3A8u);
GT_TABLE(u32, table_config_name_slots, 0x08C8A408u);
GT_GLOBAL(Object_088F6FC8_origin, g_viewport_origin, 0x08C8A420u);
GT_TABLE(u8, data_default_item_name, 0x08C8A444u);
GT_TABLE(u8, data_third_table_entry, 0x08C8A45Cu);
GT_TABLE(u8, data_default_second_table_data, 0x08C8A46Cu);
GT_TABLE(u8, data_static_type_descriptor, 0x08C8A47Cu);
GT_TABLE(u32, method_08C8A4D8, 0x08C8A4D8u);
GT_GLOBAL(u32, g_08C8A4DC, 0x08C8A4DCu);
GT_TABLE(u32, method_08C8A4E0, 0x08C8A4E0u);
GT_GLOBAL(u32, g_08C8A4E4, 0x08C8A4E4u);
GT_TABLE(u32, method_08C8A4E8, 0x08C8A4E8u);
GT_GLOBAL(u32, g_08C8A4EC, 0x08C8A4ECu);
GT_GLOBAL(Object_08AF92E8_2, g_resource_playback_state, 0x08C8A554u);
GT_TABLE(u8, data_scene_slice_values, 0x08C8A5E4u);
GT_TABLE(u8, data_08C8A5F4, 0x08C8A5F4u);
GT_TABLE(u8, data_08C8A5F8, 0x08C8A5F8u);
GT_TABLE(u32, table_camera_parameters, 0x08C8A620u);
GT_GLOBAL(float, g_driver_view_sway_low, 0x08C8A638u);
GT_TABLE(u32, methods_08C8A648, 0x08C8A648u);
GT_GLOBAL(u32, g_default_flags, 0x08C8A87Cu);
GT_GLOBAL(float, g_replay_camera_lens_factor, 0x08C8A880u);
GT_GLOBAL(float, g_global_scale, 0x08C8A884u);
GT_GLOBAL(float, g_replay_camera_lens_numerator, 0x08C8A888u);
GT_GLOBAL(float, g_replay_camera_scale, 0x08C8A88Cu);
GT_TABLE(u8, data_08C8A8A8, 0x08C8A8A8u);
GT_TABLE(u8, data_named_key_entries, 0x08C8AAA4u);
GT_TABLE(u8, data_tuner_size, 0x08C8AB0Cu);
GT_GLOBAL(Object_0892C8DC_entry, g_name_index_entry, 0x08C8AB10u);
GT_TABLE(u8, data_maker_size, 0x08C8AE9Cu);

}  // namespace gt::game
