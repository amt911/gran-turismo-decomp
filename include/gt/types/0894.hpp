// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(CarState, 0x784) {
    GT_STRUCT_BEGIN(CarState, 0x784)
    GT_MEMBER(u8[2], slot_state, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(s8, balance_mode, 0x3);
    GT_MEMBER(u8, transmission_type, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, option_flags, 0x7);
    GT_MEMBER(u8, tire_offset, 0x8);
    GT_MEMBER(u8, side_mode, 0x9);
    GT_MEMBER(u8, action_mask, 0xb);
    GT_MEMBER(u8, state_flags, 0xc);
    GT_MEMBER(u8, engine_stopped, 0xd);
    GT_MEMBER(u8, override_flag, 0xe);
    GT_MEMBER(u8, angle_reset_flag, 0xf);
    GT_MEMBER(float[3], position, 0x10);
    GT_MEMBER(Vector3, forward, 0x1c);
    GT_MEMBER(Vector3, right, 0x28);
    GT_MEMBER(Vector3, up, 0x34);
    GT_MEMBER(float, ground_x, 0x40);
    GT_MEMBER(float, ground_y, 0x44);
    GT_MEMBER(float, ground_height, 0x48);
    GT_MEMBER(Vector3, forward_axis, 0x4c);
    GT_MEMBER(Vector3, side_axis, 0x58);
    GT_MEMBER(Object_0893C3E4_2, ground_normal, 0x64);
    GT_MEMBER(Wheel[4], wheels, 0x70);
    GT_MEMBER(u32[8], f4D0, 0x4d0);
    GT_MEMBER(float, rate_factor, 0x4f0);
    GT_MEMBER(float, per_frame_rate, 0x4f4);
    GT_MEMBER(float, suspension_factor, 0x4f8);
    GT_MEMBER(float, f4FC, 0x4fc);
    GT_MEMBER(u16, f500, 0x500);
    GT_MEMBER(u16, f502, 0x502);
    GT_MEMBER(u16, f504, 0x504);
    GT_MEMBER(u16, f506, 0x506);
    GT_MEMBER(s16, input_value, 0x508);
    GT_MEMBER(u8, f50A, 0x50a);
    GT_MEMBER(u8, brake_active, 0x50b);
    GT_MEMBER(u8, gear_state, 0x50c);
    GT_MEMBER(u8, f50D, 0x50d);
    GT_MEMBER(u8, previous_bits, 0x50e);
    GT_MEMBER(u8, new_bits, 0x50f);
    GT_MEMBER(s8, drive_direction, 0x510);
    GT_MEMBER(s8, rearm_flag, 0x511);
    GT_MEMBER(u8, f512, 0x512);
    GT_MEMBER(float, scaled_input, 0x518);
    GT_MEMBER(float, steering_range, 0x51c);
    GT_MEMBER(float, steering_angle, 0x520);
    GT_MEMBER(float, shift, 0x524);
    GT_MEMBER(float, lower_steering_limit, 0x528);
    GT_MEMBER(float, upper_steering_limit, 0x52c);
    GT_MEMBER(float, throttle, 0x530);
    GT_MEMBER(float, throttle_input, 0x534);
    GT_MEMBER(float, brake, 0x538);
    GT_MEMBER(float, brake_input, 0x53c);
    GT_MEMBER(s8[6], balance, 0x540);
    GT_MEMBER(float, brake_slip_position, 0x550);
    GT_MEMBER(float, brake_slip_velocity, 0x554);
    GT_MEMBER(float, drive_slip_position, 0x558);
    GT_MEMBER(float, drive_slip_velocity, 0x55c);
    GT_MEMBER(float, sensitivity, 0x560);
    GT_MEMBER(float, f564, 0x564);
    GT_MEMBER(float, travel_factor, 0x568);
    GT_MEMBER(float, f56C, 0x56c);
    GT_MEMBER(float, traction_control_position, 0x570);
    GT_MEMBER(float, traction_control_velocity, 0x574);
    GT_MEMBER(u8, f578, 0x578);
    GT_MEMBER(u8, limiter_flag, 0x579);
    GT_MEMBER(u8, f57A, 0x57a);
    GT_MEMBER(u8, gauge_mode, 0x57b);
    GT_MEMBER(float, engine_torque, 0x57c);
    GT_MEMBER(float, extra_torque, 0x580);
    GT_MEMBER(float, f584, 0x584);
    GT_MEMBER(u16[2], rpm_history, 0x588);
    GT_MEMBER(u16, rpm_display, 0x58c);
    GT_MEMBER(s16, rpm_limit, 0x58e);
    GT_MEMBER(float, engine_speed, 0x590);
    GT_MEMBER(float, f594, 0x594);
    GT_MEMBER(float, engine_speed_rate, 0x598);
    GT_MEMBER(float, f59C, 0x59c);
    GT_MEMBER(float, f5A0, 0x5a0);
    GT_MEMBER(float, curve_average, 0x5a4);
    GT_MEMBER(float, drag_factor, 0x5a8);
    GT_MEMBER(float, offset_position, 0x5ac);
    GT_MEMBER(float, offset_velocity, 0x5b0);
    GT_MEMBER(u32, f5B8, 0x5b8);
    GT_MEMBER(float, f5BC, 0x5bc);
    GT_MEMBER(u8, f5C0, 0x5c0);
    GT_MEMBER(u8, f5C1, 0x5c1);
    GT_MEMBER(u16, f5C2, 0x5c2);
    GT_MEMBER(float, boost_timer, 0x5c4);
    GT_MEMBER(float, f5C8, 0x5c8);
    GT_MEMBER(float, f5CC, 0x5cc);
    GT_MEMBER(float, f5D0, 0x5d0);
    GT_MEMBER(float, f5D4, 0x5d4);
    GT_MEMBER(float, effective_weight, 0x5d8);
    GT_MEMBER(float, mass, 0x5dc);
    GT_MEMBER(u32, throttle_snapshot, 0x5e0);
    GT_MEMBER(float, engine_speed_upper, 0x5e4);
    GT_MEMBER(float, engine_speed_current, 0x5e8);
    GT_MEMBER(float, f5EC, 0x5ec);
    GT_MEMBER(float, drive_factor, 0x5f0);
    GT_MEMBER(float, drive_torque, 0x5f4);
    GT_MEMBER(u8, gear, 0x5f8);
    GT_MEMBER(u8, f5F9, 0x5f9);
    GT_MEMBER(u8, f5FA, 0x5fa);
    GT_MEMBER(float[2], driven_wheel_speeds, 0x5fc);
    GT_MEMBER(float[2], f604, 0x604);
    GT_MEMBER(u8[2], f60C, 0x60c);
    GT_MEMBER(u8, aid_latch, 0x60e);
    GT_MEMBER(u8, aid_side, 0x60f);
    GT_MEMBER(float[2], control_values, 0x610);
    GT_MEMBER(float, f618, 0x618);
    GT_MEMBER(u8, write_index, 0x678);
    GT_MEMBER(u8, read_index, 0x679);
    GT_MEMBER(u8, history_countdown, 0x67a);
    GT_MEMBER(float, first_curve_damping, 0x67c);
    GT_MEMBER(float, second_curve_damping, 0x680);
    GT_MEMBER(float, slope_force, 0x684);
    GT_MEMBER(float[2], suspension_offsets, 0x688);
    GT_MEMBER(u32, first_wheel_surface, 0x690);
    GT_MEMBER(u32, second_wheel_surface, 0x694);
    GT_MEMBER(float, wheel_load, 0x698);
    GT_MEMBER(u8, wheels_below_limit, 0x69c);
    GT_MEMBER(u8, grounded_count, 0x69d);
    GT_MEMBER(u8, flagged_count, 0x69e);
    GT_MEMBER(float, f6A0, 0x6a0);
    GT_MEMBER(float, f6A4, 0x6a4);
    GT_MEMBER(float, downforce_share, 0x6a8);
    GT_MEMBER(float, f6AC, 0x6ac);
    GT_MEMBER(float, f6B0, 0x6b0);
    GT_MEMBER(float, f6B4, 0x6b4);
    GT_MEMBER(float, lateral_acceleration, 0x6b8);
    GT_MEMBER(float, vertical_offset, 0x6bc);
    GT_MEMBER(float, wheel_sum_ratio, 0x6c0);
    GT_MEMBER(float, speed, 0x6c4);
    GT_MEMBER(float, lateral_speed, 0x6c8);
    GT_MEMBER(Object_08955358_result, velocity, 0x6cc);
    GT_MEMBER(float, f6D8, 0x6d8);
    GT_MEMBER(float, planar_speed, 0x6dc);
    GT_MEMBER(float, yaw_torque, 0x6e0);
    GT_MEMBER(float, pitch_rate, 0x6e4);
    GT_MEMBER(float, euler_roll_rate, 0x6e8);
    GT_MEMBER(u32, yaw_rate, 0x6ec);
    GT_MEMBER(float, body_pitch_rate, 0x6f0);
    GT_MEMBER(float, roll_rate, 0x6f4);
    GT_MEMBER(float, body_yaw_rate, 0x6f8);
    GT_MEMBER(float[3], euler, 0x6fc);
    GT_MEMBER(u32[1], ground_pitch, 0x708);
    GT_MEMBER(float, ground_roll, 0x70c);
    GT_MEMBER(float, speed_limit, 0x714);
    GT_MEMBER(float, spring_current, 0x718);
    GT_MEMBER(float, spring_change, 0x71c);
    GT_MEMBER(float, velocity_factor, 0x720);
    GT_MEMBER(float, phase, 0x724);
    GT_MEMBER(u32, f728, 0x728);
    GT_MEMBER(u32, f72C, 0x72c);
    GT_MEMBER(u8, assist_mode, 0x730);
    GT_MEMBER(u8, traction_active, 0x731);
    GT_MEMBER(u8, f732, 0x732);
    GT_MEMBER(u8, f733, 0x733);
    GT_MEMBER(u8, f734, 0x734);
    GT_MEMBER(u8, f735, 0x735);
    GT_MEMBER(u8, f736, 0x736);
    GT_MEMBER(s8, shift_light_level, 0x737);
    GT_MEMBER(float, f738, 0x738);
    GT_MEMBER(float, f73C, 0x73c);
    GT_MEMBER(float, stored_level, 0x740);
    GT_MEMBER(float, f744, 0x744);
    GT_MEMBER(s8, stored_mode, 0x748);
    GT_MEMBER(s8, f749, 0x749);
    GT_MEMBER(u8, countdown, 0x74a);
    GT_MEMBER(u8, flags, 0x74b);
    GT_MEMBER(u16, f74C, 0x74c);
    GT_MEMBER(u8, f74E, 0x74e);
    GT_MEMBER(u8, gear_change_flag, 0x74f);
    GT_MEMBER(float, smoothed_first_pedal, 0x750);
    GT_MEMBER(float, smoothed_brake, 0x754);
    GT_MEMBER(float, damped_x, 0x758);
    GT_MEMBER(float, damped_y, 0x75c);
    GT_MEMBER(float, f760, 0x760);
    GT_MEMBER(float, x, 0x764);
    GT_MEMBER(float, y, 0x768);
    GT_MEMBER(float, z, 0x76c);
    GT_MEMBER(u32, f770, 0x770);
    GT_MEMBER(u32, f774, 0x774);
    GT_MEMBER(Object_0893F010_base, f778, 0x778);
};

GT_STRUCT(Object_08940218_1, 0xe) {
    GT_STRUCT_BEGIN(Object_08940218_1, 0xe)
    GT_MEMBER(s8, setting, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(s8, kind, 0x4);
    GT_MEMBER(s8, mode, 0x5);
    GT_MEMBER(s8, f6, 0x6);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(s8, index, 0xa);
    GT_MEMBER(s8, enabled, 0xb);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08940610_record, 0x38) {
    GT_STRUCT_BEGIN(Object_08940610_record, 0x38)
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08940A98_record, 0xbc) {
    GT_STRUCT_BEGIN(Object_08940A98_record, 0xbc)
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(u8, fB8, 0xb8);
    GT_MEMBER(u8, fB9, 0xb9);
};

GT_STRUCT(Object_08940BF8_record, 0x88) {
    GT_STRUCT_BEGIN(Object_08940BF8_record, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08940BF8_record_v2, 0xa4) {
    GT_STRUCT_BEGIN(Object_08940BF8_record_v2, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_0894106C_record, 0xf0) {
    GT_STRUCT_BEGIN(Object_0894106C_record, 0xf0)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fD0, 0xd0);
    GT_MEMBER(u8, fE9, 0xe9);
    GT_MEMBER(u8, fEA, 0xea);
    GT_MEMBER(u8, fEB, 0xeb);
    GT_MEMBER(u8, fEC, 0xec);
    GT_MEMBER(u8, fED, 0xed);
};

GT_STRUCT(Object_0894106C_record_v2, 0x110) {
    GT_STRUCT_BEGIN(Object_0894106C_record_v2, 0x110)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_08942548_tyre, 0x268) {
    GT_STRUCT_BEGIN(Object_08942548_tyre, 0x268)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Object_0894161C, curve, 0x224);
};

GT_STRUCT(Object_089426C4_gear_entry, 0x84) {
    GT_STRUCT_BEGIN(Object_089426C4_gear_entry, 0x84)
    GT_MEMBER(float[1], f80, 0x80);
};

GT_STRUCT(Object_089426C4_gearbox, 0x4a) {
    GT_STRUCT_BEGIN(Object_089426C4_gearbox, 0x4a)
    GT_MEMBER(u16, f36, 0x36);
    GT_MEMBER(u16, clamped_value, 0x48);
};

GT_STRUCT(Object_089426C4_settings, 0x1a1) {
    GT_STRUCT_BEGIN(Object_089426C4_settings, 0x1a1)
    GT_MEMBER(u8, mass_increment, 0x3);
    GT_MEMBER(u8, weight_increment, 0x4);
    GT_MEMBER(u8, step, 0x7);
    GT_MEMBER(u8, downforce_extra, 0xa);
    GT_MEMBER(u8, low_value, 0x108);
    GT_MEMBER(u8, high_value, 0x109);
    GT_MEMBER(u8, f15F, 0x15f);
    GT_MEMBER(u8, f164, 0x164);
    GT_MEMBER(u8, f165, 0x165);
    GT_MEMBER(u8, f19A, 0x19a);
    GT_MEMBER(u8, high_power_strength, 0x19b);
    GT_MEMBER(u8, f19C, 0x19c);
    GT_MEMBER(u8, f19D, 0x19d);
    GT_MEMBER(u8, first_percent, 0x19e);
    GT_MEMBER(u8, second_percent, 0x19f);
    GT_MEMBER(u8, third_percent, 0x1a0);
};

GT_STRUCT(Object_089426C4_source, 0x99) {
    GT_STRUCT_BEGIN(Object_089426C4_source, 0x99)
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(s8, f8E, 0x8e);
    GT_MEMBER(s8, f90, 0x90);
    GT_MEMBER(u8, f98, 0x98);
};

GT_STRUCT(Object_089426C4_source_v2, 0x95) {
    GT_STRUCT_BEGIN(Object_089426C4_source_v2, 0x95)
    GT_MEMBER(u8, f92, 0x92);
    GT_MEMBER(u8, f94, 0x94);
};

GT_STRUCT(Object_089426C4_torque_curve, 0x14c) {
    GT_STRUCT_BEGIN(Object_089426C4_torque_curve, 0x14c)
    GT_MEMBER(Object_0894161C, curve, 0x0);
    GT_MEMBER(float, rolling_coefficient, 0x148);
};

GT_STRUCT(Object_089426C4_tyre, 0x230) {
    GT_STRUCT_BEGIN(Object_089426C4_tyre, 0x230)
    GT_MEMBER(float, friction, 0x8);
    GT_MEMBER(float, friction_gain, 0x16c);
    GT_MEMBER(Object_0894161C, f224, 0x224);
};

GT_STRUCT(Object_0894499C_cell, 0x541) {
    GT_STRUCT_BEGIN(Object_0894499C_cell, 0x541)
    GT_MEMBER(s8, f540, 0x540);
};

GT_STRUCT(Object_08944AAC_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08944AAC_entry, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08945664_tyre_state, 0x254) {
    GT_STRUCT_BEGIN(Object_08945664_tyre_state, 0x254)
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(u8, f251, 0x251);
};

GT_STRUCT(Object_08945664_velocity, 0x14) {
    GT_STRUCT_BEGIN(Object_08945664_velocity, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08945664_wheel, 0xec) {
    GT_STRUCT_BEGIN(Object_08945664_wheel, 0xec)
    GT_MEMBER(float, angle, 0x24);
    GT_MEMBER(float, direction_x, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, ratio, 0x3c);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, torque_factor, 0x58);
    GT_MEMBER(u8, column_index, 0xe9);
};

GT_STRUCT(Object_08945EF8_object, 0x72c) {
    GT_STRUCT_BEGIN(Object_08945EF8_object, 0x72c)
    GT_MEMBER(float, f724, 0x724);
    GT_MEMBER(float, f728, 0x728);
};

GT_STRUCT(Object_08945F6C_entry, 0xc0) {
    GT_STRUCT_BEGIN(Object_08945F6C_entry, 0xc0)
    GT_MEMBER(float, fBC, 0xbc);
};

GT_STRUCT(Object_08945F6C_point, 0x10) {
    GT_STRUCT_BEGIN(Object_08945F6C_point, 0x10)
    GT_MEMBER(float, ground_height, 0xc);
};

GT_STRUCT(Object_08946130_left_wheel, 0x38) {
    GT_STRUCT_BEGIN(Object_08946130_left_wheel, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08946130_right_wheel, 0x38) {
    GT_STRUCT_BEGIN(Object_08946130_right_wheel, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08946130_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08946130_vector, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08946130_wheel, 0x34) {
    GT_STRUCT_BEGIN(Object_08946130_wheel, 0x34)
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
};

GT_STRUCT(Object_08946130_wheel_v2, 0x54) {
    GT_STRUCT_BEGIN(Object_08946130_wheel_v2, 0x54)
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u8, f53, 0x53);
};

GT_STRUCT(Object_089468C0_high, 0x0) {
    GT_STRUCT_BEGIN(Object_089468C0_high, 0x0)
};

GT_STRUCT(Object_08946A28, 0xc) {
    GT_STRUCT_BEGIN(Object_08946A28, 0xc)
    GT_MEMBER(s16, count, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
    GT_MEMBER(Ptr<float>, keys, 0x8);
};

GT_STRUCT(Object_08946C70_record, 0x74) {
    GT_STRUCT_BEGIN(Object_08946C70_record, 0x74)
    GT_MEMBER(float, angle, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_08946D80_wheel, 0xa4) {
    GT_STRUCT_BEGIN(Object_08946D80_wheel, 0xa4)
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, fA0, 0xa0);
};

GT_STRUCT(Object_08946EC0_contact, 0x24) {
    GT_STRUCT_BEGIN(Object_08946EC0_contact, 0x24)
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u8, slot_mod3, 0x20);
    GT_MEMBER(u8, tyre_flags, 0x21);
};

GT_STRUCT(Object_08946EC0_geometry, 0x30) {
    GT_STRUCT_BEGIN(Object_08946EC0_geometry, 0x30)
    GT_MEMBER(u8, flags, 0x2f);
};

GT_STRUCT(Object_08946EC0_tyre, 0x6c) {
    GT_STRUCT_BEGIN(Object_08946EC0_tyre, 0x6c)
    GT_MEMBER(float, f68, 0x68);
};

GT_STRUCT(Object_08946EC0_wheel, 0xbc) {
    GT_STRUCT_BEGIN(Object_08946EC0_wheel, 0xbc)
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(u8, fB9, 0xb9);
};

GT_STRUCT(Object_08946EC0_wheel_v2, 0xbc) {
    GT_STRUCT_BEGIN(Object_08946EC0_wheel_v2, 0xbc)
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(u8, fB9, 0xb9);
};

GT_STRUCT(Object_08946EC0_wheel_v3, 0xec) {
    GT_STRUCT_BEGIN(Object_08946EC0_wheel_v3, 0xec)
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_08947918_record, 0x38) {
    GT_STRUCT_BEGIN(Object_08947918_record, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08947AB8, 0xc) {
    GT_STRUCT_BEGIN(Object_08947AB8, 0xc)
    GT_MEMBER(Ptr<Object_08947AB8_object>, f8, 0x8);
};

GT_STRUCT(Object_08947AB8_object, 0x77e) {
    GT_STRUCT_BEGIN(Object_08947AB8_object, 0x77e)
    GT_MEMBER(s8, f77D, 0x77d);
};

GT_STRUCT(Object_08947F70_entry, 0x88) {
    GT_STRUCT_BEGIN(Object_08947F70_entry, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_08947F70_second, 0x9c) {
    GT_STRUCT_BEGIN(Object_08947F70_second, 0x9c)
    GT_MEMBER(float, level, 0x98);
};

GT_STRUCT(Object_08947F70_third, 0x38) {
    GT_STRUCT_BEGIN(Object_08947F70_third, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_089481B8_record, 0x14) {
    GT_STRUCT_BEGIN(Object_089481B8_record, 0x14)
    GT_MEMBER(u32, feedback_level_limit, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089481FC_target, 0x78) {
    GT_STRUCT_BEGIN(Object_089481FC_target, 0x78)
    GT_MEMBER(float, limit, 0x0);
    GT_MEMBER(Object_0894161C, curve, 0x6c);
};

GT_STRUCT(Object_089481FC_wheel, 0xea) {
    GT_STRUCT_BEGIN(Object_089481FC_wheel, 0xea)
    GT_MEMBER(u8, column_index, 0xe9);
};

GT_STRUCT(Object_08948324_first, 0xa0) {
    GT_STRUCT_BEGIN(Object_08948324_first, 0xa0)
    GT_MEMBER(float, torque, 0x9c);
};

GT_STRUCT(Object_08948324_same, 0x9c) {
    GT_STRUCT_BEGIN(Object_08948324_same, 0x9c)
    GT_MEMBER(float, slip, 0x98);
};

GT_STRUCT(Object_08948324_second, 0xa0) {
    GT_STRUCT_BEGIN(Object_08948324_second, 0xa0)
    GT_MEMBER(float, torque, 0x9c);
};

GT_STRUCT(Object_08948324_side_state, 0x38) {
    GT_STRUCT_BEGIN(Object_08948324_side_state, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08948324_side_state_v2, 0x38) {
    GT_STRUCT_BEGIN(Object_08948324_side_state_v2, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08948324_side_state_v3, 0x38) {
    GT_STRUCT_BEGIN(Object_08948324_side_state_v3, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08948324_side_state_v4, 0xa0) {
    GT_STRUCT_BEGIN(Object_08948324_side_state_v4, 0xa0)
    GT_MEMBER(float, f9C, 0x9c);
};

GT_STRUCT(Object_08948AE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08948AE4, 0x8)
    GT_MEMBER(u8[4], input_record, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08948B54, 0x18) {
    GT_STRUCT_BEGIN(Object_08948B54, 0x18)
    GT_MEMBER(s8, level, 0x3);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_08948CD4, 0x14) {
    GT_STRUCT_BEGIN(Object_08948CD4, 0x14)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
};

GT_STRUCT(Object_08948D04_record_a, 0xc) {
    GT_STRUCT_BEGIN(Object_08948D04_record_a, 0xc)
    GT_MEMBER(float, first_factor, 0x8);
};

GT_STRUCT(Object_08948D04_record_b, 0xc) {
    GT_STRUCT_BEGIN(Object_08948D04_record_b, 0xc)
    GT_MEMBER(float, second_factor, 0x8);
};

GT_STRUCT(Object_089494D4_ratios, 0x6) {
    GT_STRUCT_BEGIN(Object_089494D4_ratios, 0x6)
    GT_MEMBER(u8, second_end, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, third_end, 0x2);
    GT_MEMBER(u8, third_start, 0x3);
    GT_MEMBER(u8, first_end, 0x4);
    GT_MEMBER(u8, first_start, 0x5);
};

GT_STRUCT(Object_08949960, 0x10) {
    GT_STRUCT_BEGIN(Object_08949960, 0x10)
    GT_MEMBER(Ptr<Object_08949960_C>, fC, 0xc);
};

GT_STRUCT(Object_08949960_C, 0x1478) {
    GT_STRUCT_BEGIN(Object_08949960_C, 0x1478)
    GT_MEMBER(float, f1474, 0x1474);
};

GT_STRUCT(Object_0894996C, 0xc) {
    GT_STRUCT_BEGIN(Object_0894996C, 0xc)
    GT_MEMBER(Ptr<Object_0894996C_8>, f8, 0x8);
};

GT_STRUCT(Object_0894996C_8, 0x5bc) {
    GT_STRUCT_BEGIN(Object_0894996C_8, 0x5bc)
    GT_MEMBER(float, f5B8, 0x5b8);
};

GT_STRUCT(Object_08949978, 0xc) {
    GT_STRUCT_BEGIN(Object_08949978, 0xc)
    GT_MEMBER(Ptr<Object_08949978_8>, f8, 0x8);
};

GT_STRUCT(Object_08949978_8, 0x5c0) {
    GT_STRUCT_BEGIN(Object_08949978_8, 0x5c0)
    GT_MEMBER(float, f5BC, 0x5bc);
};

GT_STRUCT(Object_08949B04_record, 0x107) {
    GT_STRUCT_BEGIN(Object_08949B04_record, 0x107)
    GT_MEMBER(u8, f102, 0x102);
    GT_MEMBER(u8, ramp_k, 0x104);
    GT_MEMBER(u8, ramp_m, 0x106);
};

GT_STRUCT(Object_08949C24, 0x268) {
    GT_STRUCT_BEGIN(Object_08949C24, 0x268)
    GT_MEMBER(float, weighted, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float[24], f8, 0x8);
    GT_MEMBER(float, ratio, 0x68);
    GT_MEMBER(Object_0894161C, curve_fourth, 0x6c);
    GT_MEMBER(float[8], f78, 0x78);
    GT_MEMBER(float[8], f98, 0x98);
    GT_MEMBER(float, fB8, 0xb8);
    GT_MEMBER(Object_0894161C, curve_fifth, 0xbc);
    GT_MEMBER(float[6], fC8, 0xc8);
    GT_MEMBER(float[6], fE0, 0xe0);
    GT_MEMBER(Object_0894161C, curve_entries, 0xf8);
    GT_MEMBER(float, f104, 0x104);
    GT_MEMBER(float[2], f130, 0x130);
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(float, f168, 0x168);
    GT_MEMBER(float, f16C, 0x16c);
    GT_MEMBER(Object_0894161C, f170, 0x170);
    GT_MEMBER(float, f17C, 0x17c);
    GT_MEMBER(Object_0894161C, curve_third, 0x1ac);
    GT_MEMBER(float[8], f1C4, 0x1c4);
    GT_MEMBER(float[16], f1E4, 0x1e4);
    GT_MEMBER(Object_0894161C, curve_sixth, 0x224);
    GT_MEMBER(float[4], f230, 0x230);
    GT_MEMBER(float[4], f240, 0x240);
    GT_MEMBER(u8, f250, 0x250);
    GT_MEMBER(u8, f251, 0x251);
    GT_MEMBER(u8, f253, 0x253);
    GT_MEMBER(float, f254, 0x254);
    GT_MEMBER(float, f258, 0x258);
    GT_MEMBER(float, f25C, 0x25c);
    GT_MEMBER(float, f260, 0x260);
    GT_MEMBER(float, f264, 0x264);
};

GT_STRUCT(Object_0894A15C_b, 0x251) {
    GT_STRUCT_BEGIN(Object_0894A15C_b, 0x251)
    GT_MEMBER(u8, f250, 0x250);
};

GT_STRUCT(Object_0894A15C_c, 0x8) {
    GT_STRUCT_BEGIN(Object_0894A15C_c, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0894A520_entry, 0xea) {
    GT_STRUCT_BEGIN(Object_0894A520_entry, 0xea)
    GT_MEMBER(u8, index, 0xe9);
};

GT_STRUCT(Object_0894A600_first, 0x38) {
    GT_STRUCT_BEGIN(Object_0894A600_first, 0x38)
    GT_MEMBER(float, step, 0x34);
};

GT_STRUCT(Object_0894A600_second, 0x38) {
    GT_STRUCT_BEGIN(Object_0894A600_second, 0x38)
    GT_MEMBER(float, step, 0x34);
};

GT_STRUCT(Object_0894AA7C_wheel, 0x74) {
    GT_STRUCT_BEGIN(Object_0894AA7C_wheel, 0x74)
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_0894AC4C_first, 0x8c) {
    GT_STRUCT_BEGIN(Object_0894AC4C_first, 0x8c)
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f88, 0x88);
};

GT_STRUCT(Object_0894AC4C_first_v2, 0x90) {
    GT_STRUCT_BEGIN(Object_0894AC4C_first_v2, 0x90)
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f8C, 0x8c);
};

GT_STRUCT(Object_0894AC4C_record, 0x54) {
    GT_STRUCT_BEGIN(Object_0894AC4C_record, 0x54)
    GT_MEMBER(u8, f53, 0x53);
};

GT_STRUCT(Object_0894AC4C_second, 0x8) {
    GT_STRUCT_BEGIN(Object_0894AC4C_second, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0894AC4C_second_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_0894AC4C_second_v2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0894AE54_contact, 0x1c) {
    GT_STRUCT_BEGIN(Object_0894AE54_contact, 0x1c)
    GT_MEMBER(float, dir_x, 0xc);
    GT_MEMBER(float, dir_y, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0894AE54_given, 0x84) {
    GT_STRUCT_BEGIN(Object_0894AE54_given, 0x84)
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_0894AE54_record, 0x90) {
    GT_STRUCT_BEGIN(Object_0894AE54_record, 0x90)
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, centre, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, speed, 0x74);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
};

GT_STRUCT(Object_0894B310_again, 0x88) {
    GT_STRUCT_BEGIN(Object_0894B310_again, 0x88)
    GT_MEMBER(float, brake_factor, 0x84);
};

GT_STRUCT(Object_0894B310_contact, 0x14) {
    GT_STRUCT_BEGIN(Object_0894B310_contact, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0894B310_contact_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_0894B310_contact_v2, 0x24)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_0894B310_given, 0x21) {
    GT_STRUCT_BEGIN(Object_0894B310_given, 0x21)
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_0894B310_given_v2, 0x58) {
    GT_STRUCT_BEGIN(Object_0894B310_given_v2, 0x58)
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_0894B310_given_v3, 0x30) {
    GT_STRUCT_BEGIN(Object_0894B310_given_v3, 0x30)
    GT_MEMBER(u8, f2F, 0x2f);
};

GT_STRUCT(Object_0894B310_tyre, 0x252) {
    GT_STRUCT_BEGIN(Object_0894B310_tyre, 0x252)
    GT_MEMBER(u8, f251, 0x251);
};

GT_STRUCT(Object_0894B310_tyre_v2, 0x1b8) {
    GT_STRUCT_BEGIN(Object_0894B310_tyre_v2, 0x1b8)
    GT_MEMBER(Object_0894161C, fBC, 0xbc);
    GT_MEMBER(Object_0894161C, fF8, 0xf8);
    GT_MEMBER(Object_0894161C, f1AC, 0x1ac);
};

GT_STRUCT(Object_0894B310_tyre_v3, 0x78) {
    GT_STRUCT_BEGIN(Object_0894B310_tyre_v3, 0x78)
    GT_MEMBER(Object_0894161C, f6C, 0x6c);
};

GT_STRUCT(Object_0894B310_wheel, 0x94) {
    GT_STRUCT_BEGIN(Object_0894B310_wheel, 0x94)
    GT_MEMBER(float, f90, 0x90);
};

GT_STRUCT(Object_0894B310_wheel_v2, 0x94) {
    GT_STRUCT_BEGIN(Object_0894B310_wheel_v2, 0x94)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f90, 0x90);
};

GT_STRUCT(Object_0894B310_wheel_v3, 0x94) {
    GT_STRUCT_BEGIN(Object_0894B310_wheel_v3, 0x94)
    GT_MEMBER(float, f90, 0x90);
};

GT_STRUCT(Object_0894B310_wheel_v4, 0x94) {
    GT_STRUCT_BEGIN(Object_0894B310_wheel_v4, 0x94)
    GT_MEMBER(u8, f53, 0x53);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f90, 0x90);
};

GT_STRUCT(Object_0894B310_wheel_v5, 0xec) {
    GT_STRUCT_BEGIN(Object_0894B310_wheel_v5, 0xec)
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_0894B310_wheel_v6, 0x6c) {
    GT_STRUCT_BEGIN(Object_0894B310_wheel_v6, 0x6c)
    GT_MEMBER(float, f68, 0x68);
};

GT_STRUCT(Object_0894CA04_truncated, 0x0) {
    GT_STRUCT_BEGIN(Object_0894CA04_truncated, 0x0)
};

GT_STRUCT(Object_0894CD28_block, 0x2108) {
    GT_STRUCT_BEGIN(Object_0894CD28_block, 0x2108)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Object_08BDFFB0, elements, 0x8);
};

GT_STRUCT(Object_0894CD28_element, 0xc) {
    GT_STRUCT_BEGIN(Object_0894CD28_element, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0894CE2C, 0xc) {
    GT_STRUCT_BEGIN(Object_0894CE2C, 0xc)
    GT_MEMBER(Ptr<Object_0894CE2C_array>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0894CE2C_array, 0x2100) {
    GT_STRUCT_BEGIN(Object_0894CE2C_array, 0x2100)
    GT_MEMBER(Ptr<u32>, vtable, 0x0);
};

GT_STRUCT(Object_0894D084, 0xe0) {
    GT_STRUCT_BEGIN(Object_0894D084, 0xe0)
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_0894D2E0_6, 0x2) {
    GT_STRUCT_BEGIN(Object_0894D2E0_6, 0x2)
    GT_MEMBER(u8, colour_index, 0x1);
};

GT_STRUCT(Object_0894D6D0_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_0894D6D0_entry, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_0894D6D0_head, 0x778) {
    GT_STRUCT_BEGIN(Object_0894D6D0_head, 0x778)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u32, f690, 0x690);
    GT_MEMBER(u32, f694, 0x694);
    GT_MEMBER(u32, f770, 0x770);
    GT_MEMBER(u32, f774, 0x774);
};

GT_STRUCT(Object_0894D6D0_record, 0x38) {
    GT_STRUCT_BEGIN(Object_0894D6D0_record, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0894D934_object, 0x271) {
    GT_STRUCT_BEGIN(Object_0894D934_object, 0x271)
    GT_MEMBER(u8, state, 0x270);
};

GT_STRUCT(Object_0894DB6C_source, 0x30) {
    GT_STRUCT_BEGIN(Object_0894DB6C_source, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_0894DB6C_target, 0x30) {
    GT_STRUCT_BEGIN(Object_0894DB6C_target, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_0894DCF8_block, 0x10) {
    GT_STRUCT_BEGIN(Object_0894DCF8_block, 0x10)
    GT_MEMBER(Ptr<CarRecord>, fC, 0xc);
};

GT_STRUCT(Object_0894DD9C_car, 0xc) {
    GT_STRUCT_BEGIN(Object_0894DD9C_car, 0xc)
    GT_MEMBER(Ptr<Object_0894DD9C_constants_v2>, f8, 0x8);
};

GT_STRUCT(Object_0894DD9C_constants, 0x708) {
    GT_STRUCT_BEGIN(Object_0894DD9C_constants, 0x708)
    GT_MEMBER(u32, f690, 0x690);
    GT_MEMBER(u32, f694, 0x694);
    GT_MEMBER(float, f6F0, 0x6f0);
    GT_MEMBER(float, f6F4, 0x6f4);
    GT_MEMBER(float, f6F8, 0x6f8);
    GT_MEMBER(float, f6FC, 0x6fc);
    GT_MEMBER(float, f700, 0x700);
    GT_MEMBER(float, f704, 0x704);
};

GT_STRUCT(Object_0894DD9C_constants_v2, 0x708) {
    GT_STRUCT_BEGIN(Object_0894DD9C_constants_v2, 0x708)
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(u32, f6D4, 0x6d4);
    GT_MEMBER(float, f6F8, 0x6f8);
    GT_MEMBER(float, f704, 0x704);
};

GT_STRUCT(Object_0894DD9C_constants_v3, 0x708) {
    GT_STRUCT_BEGIN(Object_0894DD9C_constants_v3, 0x708)
    GT_MEMBER(float, f6F8, 0x6f8);
    GT_MEMBER(float, f704, 0x704);
};

GT_STRUCT(Object_0894DD9C_record, 0x3c) {
    GT_STRUCT_BEGIN(Object_0894DD9C_record, 0x3c)
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_0894DD9C_record_v2, 0x30) {
    GT_STRUCT_BEGIN(Object_0894DD9C_record_v2, 0x30)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_0894E678_base, 0x13b) {
    GT_STRUCT_BEGIN(Object_0894E678_base, 0x13b)
    GT_MEMBER(u8, selected, 0x139);
    GT_MEMBER(u8, f13A, 0x13a);
};

GT_STRUCT(Object_0894E678_state, 0x8) {
    GT_STRUCT_BEGIN(Object_0894E678_state, 0x8)
    GT_MEMBER(u32, selected, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0894E738_record, 0x24) {
    GT_STRUCT_BEGIN(Object_0894E738_record, 0x24)
    GT_MEMBER(float, slip_strength, 0x1c);
    GT_MEMBER(u8, is_fixed, 0x21);
};

GT_STRUCT(Object_0894E738_source, 0x44) {
    GT_STRUCT_BEGIN(Object_0894E738_source, 0x44)
    GT_MEMBER(float, angle, 0x24);
    GT_MEMBER(float, slip, 0x3c);
    GT_MEMBER(float, f40, 0x40);
};

GT_STRUCT(Object_0894E9C0_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_0894E9C0_entry, 0x1c)
    GT_MEMBER(float, limit, 0x8);
    GT_MEMBER(float, pull_gain, 0x10);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0894E9C0_item, 0x14) {
    GT_STRUCT_BEGIN(Object_0894E9C0_item, 0x14)
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0894E9C0_item_v2, 0xec) {
    GT_STRUCT_BEGIN(Object_0894E9C0_item_v2, 0xec)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_0894E9C0_item_v3, 0xf8) {
    GT_STRUCT_BEGIN(Object_0894E9C0_item_v3, 0xf8)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, fF0, 0xf0);
    GT_MEMBER(float, fF4, 0xf4);
};

GT_STRUCT(Object_0894E9C0_other, 0x68) {
    GT_STRUCT_BEGIN(Object_0894E9C0_other, 0x68)
    GT_MEMBER(float[4], wheel_angles, 0x58);
};

GT_STRUCT(Object_0894E9C0_pose, 0x1c) {
    GT_STRUCT_BEGIN(Object_0894E9C0_pose, 0x1c)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0894E9C0_pose_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_0894E9C0_pose_v2, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0894E9C0_source, 0x74) {
    GT_STRUCT_BEGIN(Object_0894E9C0_source, 0x74)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_0894E9C0_source_v2, 0x4c) {
    GT_STRUCT_BEGIN(Object_0894E9C0_source_v2, 0x4c)
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
};

GT_STRUCT(Object_0894F438_table, 0x1c2) {
    GT_STRUCT_BEGIN(Object_0894F438_table, 0x1c2)
    GT_MEMBER(u8, f1B8, 0x1b8);
    GT_MEMBER(u8, f1BB, 0x1bb);
    GT_MEMBER(u8, f1BE, 0x1be);
    GT_MEMBER(u8, f1C1, 0x1c1);
};

GT_STRUCT(Object_0894F438_target, 0x28) {
    GT_STRUCT_BEGIN(Object_0894F438_target, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0894F6C8_entry, 0xea) {
    GT_STRUCT_BEGIN(Object_0894F6C8_entry, 0xea)
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_0894F6C8_entry_v2, 0x28) {
    GT_STRUCT_BEGIN(Object_0894F6C8_entry_v2, 0x28)
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_0894FE10_given_v2, 0x58) {
    GT_STRUCT_BEGIN(Object_0894FE10_given_v2, 0x58)
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_0894FE10_slot, 0xea) {
    GT_STRUCT_BEGIN(Object_0894FE10_slot, 0xea)
    GT_MEMBER(u8, fE9, 0xe9);
};

}  // namespace gt::game
