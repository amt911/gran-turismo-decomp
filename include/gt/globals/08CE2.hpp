// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(Object_08AC84E4, g_08CE2600, 0x08CE2600u);
GT_TABLE(u32, table_08CE261C, 0x08CE261Cu);
GT_GLOBAL(Object_08AC6A10, g_08CE2638, 0x08CE2638u);
GT_GLOBAL(Object_08ABA43C, g_08CE2654, 0x08CE2654u);
GT_GLOBAL(Object_08AC8BDC, g_08CE26A4, 0x08CE26A4u);
GT_GLOBAL(Object_08AC9294, g_08CE26B0, 0x08CE26B0u);
GT_GLOBAL(Object_08B84F9C, g_08CE26BC, 0x08CE26BCu);
GT_GLOBAL(Object_08B84FAC, g_08CE26D0, 0x08CE26D0u);
GT_GLOBAL(Object_08AC2B64, g_08CE27E8, 0x08CE27E8u);
GT_TABLE(u8, data_static_object_init_data, 0x08CE27F0u);
GT_GLOBAL(Object_08AD097C, g_08CE27F4, 0x08CE27F4u);
GT_GLOBAL(Object_08B84FAC, g_08CE2888, 0x08CE2888u);
GT_GLOBAL(Object_08A5BAD8, g_global_holder, 0x08CE28A0u);
GT_TABLE(s8, table_static_entry_is_ready, 0x08CE28D0u);
GT_GLOBAL(Object_08AA3034, g_08CE28D8, 0x08CE28D8u);
GT_GLOBAL(u32, g_game_record_value, 0x08CE28E4u);
GT_GLOBAL(Object_08A920E0, g_hmap_array_class_record, 0x08CE28E8u);
GT_GLOBAL(u32, g_hmap_array_class, 0x08CE28FCu);
GT_TABLE(u8, table_face_render_classes_is_ready, 0x08CE2910u);
GT_GLOBAL(Object_08809650_cursor, g_face_render_class_table, 0x08CE2918u);
GT_GLOBAL(Object_08A920E0, g_render_control_class_record, 0x08CE292Cu);
GT_GLOBAL(u32, g_render_control_class, 0x08CE2940u);
GT_GLOBAL(Object_08A920E0, g_render_control_face_record, 0x08CE2948u);
GT_GLOBAL(u32, g_render_control_face_class, 0x08CE295Cu);
GT_GLOBAL(Object_08A920E0, g_spectator_display_face_record, 0x08CE2964u);
GT_GLOBAL(u32, g_spectator_display_face_class, 0x08CE2978u);
GT_TABLE(u8, data_scene_face_enlist_record, 0x08CE2980u);
GT_GLOBAL(u32, g_scene_face_class, 0x08CE2994u);
GT_GLOBAL(Object_08B88BA0, g_scene_face_class_record, 0x08CE2998u);
GT_GLOBAL(Object_08A920E0, g_painting_booth_class_record, 0x08CE29B8u);
GT_GLOBAL(u32, g_painting_booth_class, 0x08CE29CCu);
GT_GLOBAL(Object_08A920E0, g_race_display_face_class_record, 0x08CE29D4u);
GT_GLOBAL(u32, g_race_display_face_class, 0x08CE29E8u);
GT_GLOBAL(Vector4, g_blank_display_record, 0x08CE29F0u);
GT_GLOBAL(Object_08B4AD10_1, g_minimap_transform, 0x08CE2A04u);
GT_GLOBAL(s8, g_subsystem_registration_guard, 0x08CE2A30u);
GT_GLOBAL(u32, g_subsystem_registration_table, 0x08CE2A38u);
GT_GLOBAL(Object_08A920E0, g_calendar_class_record, 0x08CE2A80u);
GT_GLOBAL(u32, g_mcalendar_class, 0x08CE2A94u);
GT_GLOBAL(Object_08B2095C, g_mcalendar_run_course_event_map, 0x08CE2A9Cu);
GT_GLOBAL(Object_08B2095C, g_mcalendar_garage_event_map, 0x08CE2AA4u);
GT_GLOBAL(Object_08A920E0, g_car_collection_class_record, 0x08CE2AACu);
GT_GLOBAL(u32, g_mcarcollection_class, 0x08CE2AC0u);
GT_GLOBAL(u32, g_entry_array, 0x08CE2ACCu);
GT_GLOBAL(u32, g_entry_array_count, 0x08CE2AD0u);
GT_GLOBAL(u32, g_second_event_callback, 0x08CE2AD8u);
GT_GLOBAL(u32, g_first_event_callback, 0x08CE2ADCu);
GT_GLOBAL(Object_08ACD7F4_1, g_event_callback_mutex, 0x08CE2AE0u);
GT_GLOBAL(u32, g_race_display_state_class, 0x08CE2B10u);
GT_GLOBAL(u32, g_race_display_report_class, 0x08CE2B14u);
GT_GLOBAL(u32, g_seven_member_structure_class, 0x08CE2B18u);
GT_GLOBAL(u32, g_float_structure_class, 0x08CE2B1Cu);
GT_GLOBAL(Object_08A920E0, g_race_operator_class_record, 0x08CE2B20u);
GT_GLOBAL(u32, g_mraceoperator_class, 0x08CE2B34u);
GT_GLOBAL(u32, g_seven_attribute_class, 0x08CE2B3Cu);
GT_GLOBAL(Object_08A920E0, g_organizer_class_record, 0x08CE2B40u);
GT_GLOBAL(u32, g_morganizer_class, 0x08CE2B54u);
GT_GLOBAL(u32, g_second_event_callback_2, 0x08CE2B5Cu);
GT_GLOBAL(u32, g_first_event_callback_2, 0x08CE2B60u);
GT_GLOBAL(Object_08ACD7F4_1, g_organizer_callback_mutex, 0x08CE2B64u);
GT_GLOBAL(u32, g_personal_status_class, 0x08CE2B8Cu);
GT_GLOBAL(u32, g_five_attribute_class, 0x08CE2B90u);
GT_GLOBAL(Object_08A920E0, g_race_fade_actor_class_record, 0x08CE2B94u);
GT_GLOBAL(u32, g_mracefadeactor_class, 0x08CE2BA8u);
GT_GLOBAL(Object_08A920E0, g_race_sound_class_record, 0x08CE2BB0u);
GT_GLOBAL(u32, g_mracesound_class, 0x08CE2BC4u);
GT_GLOBAL(Object_08B2095C, g_racesound_value_map, 0x08CE2BCCu);
GT_GLOBAL(Object_08B209C4, g_racesound_camera_se_volume_second_map, 0x08CE2BD4u);
GT_GLOBAL(Object_08B209C4, g_racesound_camera_se_volume_first_map, 0x08CE2BDCu);
GT_GLOBAL(Object_08A920E0, g_controller_class_record, 0x08CE2BE4u);
GT_GLOBAL(u32, g_mcontroller_class, 0x08CE2BF8u);
GT_GLOBAL(Object_08A920E0, g_race_spec_class_record, 0x08CE2C00u);
GT_GLOBAL(u32, g_mracespec_class, 0x08CE2C14u);
GT_GLOBAL(u8, g_menu_info_is_loaded, 0x08CE2C20u);
GT_GLOBAL(Object_08A920E0, g_replay_info_class_record, 0x08CE2C24u);
GT_GLOBAL(u32, g_mreplayinfo_class, 0x08CE2C38u);
GT_GLOBAL(Object_08A920E0, g_race_build_parameter_class_record, 0x08CE2C40u);
GT_GLOBAL(u32, g_mracebuildparameter_class, 0x08CE2C54u);
GT_GLOBAL(Object_08A920E0, g_gadget_condition_class_record, 0x08CE2C5Cu);
GT_GLOBAL(u32, g_mgadgetcondition_class, 0x08CE2C70u);
GT_GLOBAL(Object_08A920E0, g_game_condition_class_record, 0x08CE2C78u);
GT_GLOBAL(u32, g_mgamecondition_class, 0x08CE2C8Cu);
GT_GLOBAL(Object_08A920E0, g_race_parameter_class_record, 0x08CE2C94u);
GT_GLOBAL(u32, g_mraceparameter_class, 0x08CE2CA8u);
GT_GLOBAL(Object_08A920E0, g_car_thin_class_record, 0x08CE2CB0u);
GT_GLOBAL(u32, g_mcarthin_class, 0x08CE2CC4u);
GT_GLOBAL(Object_08A920E0, g_car_driver_parameter_class_record, 0x08CE2CCCu);
GT_GLOBAL(u32, g_mcardriverparameter_class, 0x08CE2CE0u);
GT_GLOBAL(u32, g_setting_info_count, 0x08CE2CECu);
GT_TABLE(u32, table_wing_setting_descriptor, 0x08CE2CF0u);
GT_TABLE(u32, table_gear_setting_descriptor, 0x08CE2CF4u);
GT_TABLE(u32, table_drivetrain_setting_descriptor, 0x08CE2CF8u);
GT_GLOBAL(u32, g_setting_info_steer_class, 0x08CE2CFCu);
GT_GLOBAL(u32, g_setting_info_racing_modify_class, 0x08CE2D00u);
GT_GLOBAL(u32, g_setting_info_suspension_class, 0x08CE2D04u);
GT_TABLE(u32, table_generic_car_setting_descriptor, 0x08CE2D08u);
GT_GLOBAL(Object_08A920E0, g_car_parameter_class_record, 0x08CE2D0Cu);
GT_GLOBAL(u32, g_mcarparameter_class, 0x08CE2D20u);
GT_GLOBAL(Object_08A920E0, g_car_object_class_record, 0x08CE2D28u);
GT_GLOBAL(u32, g_mcarobject_class, 0x08CE2D3Cu);
GT_GLOBAL(Object_08B88DAC, g_script_binding_class_record, 0x08CE2D7Cu);
GT_GLOBAL(Object_08909628, g_script_binding_record, 0x08CE2D90u);
GT_GLOBAL(Object_08ACD7F4_1, g_car_parameter_record_mutex, 0x08CE2DCCu);
GT_GLOBAL(float, g_owner_view_x, 0x08CE2DF4u);
GT_GLOBAL(float, g_owner_view_y, 0x08CE2DF8u);
GT_GLOBAL(float, g_owner_view_a, 0x08CE2DFCu);
GT_GLOBAL(float, g_owner_view_b, 0x08CE2E00u);
GT_GLOBAL(float, g_owner_view_extra, 0x08CE2E04u);
GT_GLOBAL(u32, g_owner_view_record, 0x08CE2E0Cu);
GT_GLOBAL(Object_0886AD04_counter, g_cbf710_construct_counter, 0x08CE2E28u);
GT_GLOBAL(Object_08ACD7F4_1, g_deferred_release_mutex, 0x08CE2E30u);
GT_GLOBAL(Object_08B93A2C, g_deferred_release_queues, 0x08CE2E58u);
GT_GLOBAL(Object_0886B6F0_end, g_deferred_release_queue_end, 0x08CE2E88u);
GT_GLOBAL(Object_08B64494, g_record_or_default_is_ready, 0x08CE2E90u);
GT_GLOBAL(Object_0887BFCC, g_08CE2E98, 0x08CE2E98u);
GT_TABLE(u16, table_offset_values, 0x08CE2F10u);
GT_GLOBAL(u16, g_offset_table_base, 0x08CE2F36u);
GT_GLOBAL(u8, g_flag_byte, 0x08CE2FA4u);
GT_GLOBAL(float, g_small_on_screen_scale, 0x08CE2FE0u);
GT_GLOBAL(float, g_depth_offset_scale, 0x08CE2FE4u);
GT_GLOBAL(float, g_lit_list_scale_a, 0x08CE2FE8u);
GT_GLOBAL(float, g_lit_list_scale_b, 0x08CE2FECu);

}  // namespace gt::game
