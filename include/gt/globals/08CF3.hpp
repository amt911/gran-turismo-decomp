// Written by tools/globals.py from config/globals.tsv; do not edit it.
#pragma once

#include "gt/globals.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

GT_GLOBAL(u32, g_08CF3000, 0x08CF3000u);
GT_GLOBAL(float, g_heading_angle, 0x08CF3004u);
GT_GLOBAL(float, g_08CF3008, 0x08CF3008u);
GT_GLOBAL(float, g_08CF300C, 0x08CF300Cu);
GT_GLOBAL(float, g_speed_b_clamped, 0x08CF3010u);
GT_GLOBAL(float, g_08CF3014, 0x08CF3014u);
GT_GLOBAL(float, g_speed_a_clamped, 0x08CF3018u);
GT_GLOBAL(Object_08951944, g_parameter_block_1, 0x08CF301Cu);
GT_GLOBAL(Object_08951944, g_parameter_block_2, 0x08CF312Cu);
GT_GLOBAL(Object_08951944, g_parameter_block_3, 0x08CF323Cu);
GT_GLOBAL(Object_08954898_out, g_speed_state_table, 0x08CF334Cu);
GT_GLOBAL(float, g_speed_state_0_threshold, 0x08CF3384u);
GT_GLOBAL(float, g_speed_state_3_threshold, 0x08CF33A4u);
GT_GLOBAL(float, g_speed_state_threshold, 0x08CF33C0u);
GT_GLOBAL(float, g_08CF33CC, 0x08CF33CCu);
GT_GLOBAL(float, g_speed_state_5_threshold, 0x08CF33DCu);
GT_GLOBAL(float, g_first_value_scale, 0x08CF3400u);
GT_GLOBAL(float, g_first_value_origin, 0x08CF3404u);
GT_GLOBAL(float, g_second_value_low_bound, 0x08CF3408u);
GT_TABLE(float, table_converted_points, 0x08CF340Cu);
GT_TABLE(u8, data_interpolation_key, 0x08CF3410u);
GT_GLOBAL(float, g_second_value_high_bound, 0x08CF3414u);
GT_GLOBAL(Vector4, g_08CF3430, 0x08CF3430u);
GT_GLOBAL(Object_08958354_target, g_suspension_record_table, 0x08CF3440u);
GT_GLOBAL(float, g_feedback_settings, 0x08CF34D0u);
GT_GLOBAL(Object_0894161C, g_feedback_curve, 0x08CF3514u);
GT_GLOBAL(float, g_velocity_projection_rate, 0x08CF3540u);
GT_GLOBAL(float, g_roll_input_ease, 0x08CF3544u);
GT_GLOBAL(float, g_pitch_input_ease, 0x08CF3548u);
GT_GLOBAL(float, g_motion_extrapolation_scale, 0x08CF354Cu);
GT_GLOBAL(u32, g_extrapolation_counter, 0x08CF3550u);
GT_GLOBAL(float, g_pose_limit_21, 0x08CF3554u);
GT_GLOBAL(float, g_pose_limit_20, 0x08CF3558u);
GT_GLOBAL(float, g_pose_reach, 0x08CF355Cu);
GT_GLOBAL(float, g_pose_limit_22, 0x08CF3560u);
GT_GLOBAL(float, g_pose_turning_factor, 0x08CF3564u);
GT_GLOBAL(float, g_pose_offset_limit, 0x08CF3568u);
GT_GLOBAL(float, g_pose_limit_23, 0x08CF356Cu);
GT_TABLE(u8, data_spring_gain_position, 0x08CF3570u);
GT_TABLE(u8, data_spring_gain_rate, 0x08CF3588u);
GT_GLOBAL(Object_0895B454_target, g_slip_feedback_settings, 0x08CF35A0u);
GT_GLOBAL(u32, g_slip_feedback_output_c, 0x08CF35C4u);
GT_GLOBAL(u32, g_slip_feedback_output_d, 0x08CF35C8u);
GT_GLOBAL(u32, g_second_feedback_enabled, 0x08CF35CCu);
GT_GLOBAL(u32, g_third_feedback_enabled, 0x08CF35DCu);
GT_TABLE(u8, table_scaled_byte_constants_is_ready, 0x08CF35ECu);
GT_GLOBAL(u8, g_parameter_level, 0x08CF35EDu);
GT_GLOBAL(u8, g_parameters_loaded, 0x08CF35EEu);
GT_GLOBAL(Object_0895EEF8, g_wheel_angle_limits, 0x08CF35F0u);
GT_GLOBAL(Object_0894161C, g_wheel_angle_input_curve, 0x08CF3614u);
GT_GLOBAL(Object_0894161C, g_wheel_angle_reduction_curve, 0x08CF3630u);
GT_GLOBAL(Object_0894161C, g_wheel_angle_factor_curve, 0x08CF3644u);
GT_GLOBAL(u8, g_wheel_drive_brake_disabled, 0x08CF3650u);
GT_GLOBAL(u8, g_08CF3651, 0x08CF3651u);
GT_GLOBAL(u8, g_08CF3652, 0x08CF3652u);
GT_GLOBAL(u32, g_08CF3664, 0x08CF3664u);
GT_GLOBAL(Object_08963D84, g_tuning_parameters, 0x08CF3668u);
GT_GLOBAL(u8, g_global_flag, 0x08CF38F0u);
GT_GLOBAL(u32, g_global_integer_value, 0x08CF38F4u);
GT_GLOBAL(s8, g_class_registration_guard_flag, 0x08CF3900u);
GT_GLOBAL(u32, g_class_registration_type_table, 0x08CF3908u);
GT_GLOBAL(Object_08A920E0, g_widget_event_class_record, 0x08CF3A38u);
GT_GLOBAL(u32, g_08CF3A4C, 0x08CF3A4Cu);
GT_GLOBAL(Object_0897D534, g_widget_class_registry, 0x08CF3A54u);
GT_GLOBAL(Object_08A920E0, g_widget_class_record, 0x08CF3A64u);
GT_GLOBAL(u32, g_08CF3A78, 0x08CF3A78u);
GT_TABLE(u8, data_widget_first_entry, 0x08CF3EE0u);
GT_GLOBAL(Object_08ACD7F4_1, g_widget_enlist_mutex, 0x08CF3EF0u);
GT_GLOBAL(Object_08ACD7F4_1, g_widget_focus_lock, 0x08CF3F18u);
GT_GLOBAL(Object_08ACD7F4_1, g_widget_light_mutex, 0x08CF3F40u);
GT_GLOBAL(Object_08A920E0, g_watcher_class_record, 0x08CF3F68u);
GT_GLOBAL(u32, g_watcher_class, 0x08CF3F7Cu);
GT_GLOBAL(Object_0897D534, g_vector_interpolator_registry_entry_1, 0x08CF3F84u);
GT_GLOBAL(Object_0897D534, g_vector_interpolator_registry_entry_2, 0x08CF3F94u);
GT_GLOBAL(Object_08A920E0, g_vector_interpolator_class_record, 0x08CF3FA4u);
GT_GLOBAL(u32, g_vector_interpolator_class, 0x08CF3FB8u);
GT_GLOBAL(Object_08BEC8E8, g_vector_interpolator_global_node_1, 0x08CF3FC0u);
GT_GLOBAL(Object_08BEC8E8, g_vector_interpolator_global_node_2, 0x08CF3FD0u);
GT_GLOBAL(Object_08BEC8A8, g_vector_interpolator_node_1, 0x08CF3FE0u);
GT_GLOBAL(Object_08BEC8A8, g_vector_interpolator_node_2, 0x08CF3FF0u);

}  // namespace gt::game
