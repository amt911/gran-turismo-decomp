// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/declared.hpp"

namespace gt::game {

GT_STRUCT(Object_0894161C, 0xc) {
    GT_STRUCT_BEGIN(Object_0894161C, 0xc)
    GT_MEMBER(s16, key_count, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(Ptr<float>, keys, 0x4);
    GT_MEMBER(Ptr<float>, f8, 0x8);
};

GT_STRUCT(Object_0894BFA0, 0x100) {
    GT_STRUCT_BEGIN(Object_0894BFA0, 0x100)
    GT_MEMBER(Object_0894161C, f0, 0x0);
    GT_MEMBER(float[24], angles, 0xc);
    GT_MEMBER(float[24], f6C, 0x6c);
    GT_MEMBER(u16, limit, 0xcc);
    GT_MEMBER(u16, fCE, 0xce);
    GT_MEMBER(float, rate, 0xd0);
    GT_MEMBER(u16[2], limits, 0xd4);
    GT_MEMBER(u8[2], modes, 0xd8);
    GT_MEMBER(u8, soft_limit_enabled, 0xdb);
    GT_MEMBER(float, soft_limit, 0xdc);
    GT_MEMBER(float, soft_limit_ratio, 0xe0);
    GT_MEMBER(float[2], base_values, 0xe4);
    GT_MEMBER(float[2], gains, 0xec);
    GT_MEMBER(float[2], quadratic_coeffs, 0xf4);
    GT_MEMBER(float, multiplier_limit, 0xfc);
};

GT_STRUCT(Object_0893EB08, 0xf0) {
    GT_STRUCT_BEGIN(Object_0893EB08, 0xf0)
    GT_MEMBER(u8, drivetrain_type, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, driven_axle, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, override_flag, 0x4);
    GT_MEMBER(float, ratio, 0x8);
    GT_MEMBER(float, viscous_coupling, 0xc);
    GT_MEMBER(u8, gear_count, 0x10);
    GT_MEMBER(u8, gearbox_type, 0x11);
    GT_MEMBER(u8, profile_type, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8[2], axle_types, 0x14);
    GT_MEMBER(u8, channel_floor, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(float, input, 0x18);
    GT_MEMBER(float[2], torque_split, 0x1c);
    GT_MEMBER(float[2], f24, 0x24);
    GT_MEMBER(float[2], f2C, 0x2c);
    GT_MEMBER(u16, f34, 0x34);
    GT_MEMBER(u16[7], rpm_offsets, 0x36);
    GT_MEMBER(u16[2], f44, 0x44);
    GT_MEMBER(u16[8], rpm_thresholds, 0x48);
    GT_MEMBER(float[10], gear_ratios, 0x58);
    GT_MEMBER(float[10], gear_speeds, 0x80);
    GT_MEMBER(float[2], axle_torque_factors, 0xa8);
    GT_MEMBER(float[2], inverse_spring, 0xb0);
    GT_MEMBER(float[2], fB8, 0xb8);
    GT_MEMBER(float[2], fC0, 0xc0);
    GT_MEMBER(float[2], fD0, 0xd0);
    GT_MEMBER(float[2], inertia, 0xd8);
    GT_MEMBER(float, coupling_rate, 0xe0);
    GT_MEMBER(float, rpm_rate, 0xe4);
    GT_MEMBER(float[2], fE8, 0xe8);
};

GT_STRUCT(Object_0893D6A4, 0x74) {
    GT_STRUCT_BEGIN(Object_0893D6A4, 0x74)
    GT_MEMBER(float[2], position_thresholds, 0x0);
    GT_MEMBER(float, high, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float[2], spring_rates, 0x10);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, negative_knee_output, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, positive_knee_output, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, difference_scale, 0x38);
    GT_MEMBER(float[2], accel_divisor, 0x3c);
    GT_MEMBER(float, maximum, 0x44);
    GT_MEMBER(float, damper_coefficient, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, gain, 0x50);
    GT_MEMBER(u8, f5C, 0x5c);
};

GT_STRUCT(CarRecord_460, 0x10) {
    GT_STRUCT_BEGIN(CarRecord_460, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(CarRecord_480, 0x10) {
    GT_STRUCT_BEGIN(CarRecord_480, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_0894268C_result, 0x268) {
    GT_STRUCT_BEGIN(Object_0894268C_result, 0x268)
    GT_MEMBER(float[135], f8, 0x8);
    GT_MEMBER(Object_0894161C, f224, 0x224);
    GT_MEMBER(u8, f250, 0x250);
    GT_MEMBER(u8, f251, 0x251);
};

GT_STRUCT(Object_08945630, 0x34) {
    GT_STRUCT_BEGIN(Object_08945630, 0x34)
    GT_MEMBER(float, drive_slip_gain, 0x0);
    GT_MEMBER(float, drive_slip_threshold, 0x4);
    GT_MEMBER(float, drive_keep_factor, 0x8);
    GT_MEMBER(u8[4], drive_slip_flags, 0xc);
    GT_MEMBER(float, brake_slip_gain, 0x10);
    GT_MEMBER(float, brake_slip_threshold, 0x14);
    GT_MEMBER(float, brake_keep_factor, 0x18);
    GT_MEMBER(u8[4], brake_slip_flags, 0x1c);
    GT_MEMBER(float, traction_gain, 0x20);
    GT_MEMBER(float, slip_scale_factor, 0x24);
    GT_MEMBER(float, slip_threshold, 0x28);
    GT_MEMBER(float, tyre_factor, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f31, 0x31);
    GT_MEMBER(u8, f32, 0x32);
    GT_MEMBER(u8, f33, 0x33);
};

GT_STRUCT(CarRecord, 0x14a0) {
    GT_STRUCT_BEGIN(CarRecord, 0x14a0)
    GT_MEMBER(float, x_position, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, width, 0x8);
    GT_MEMBER(float, height, 0xc);
    GT_MEMBER(float[2], f10, 0x10);
    GT_MEMBER(float, wheel_base, 0x18);
    GT_MEMBER(float, track, 0x1c);
    GT_MEMBER(float[2], axle_shares, 0x20);
    GT_MEMBER(float[2], half_track_widths, 0x28);
    GT_MEMBER(float[4], x_offsets, 0x30);
    GT_MEMBER(float[4], y_offsets, 0x40);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(u8, layout, 0x52);
    GT_MEMBER(u8, f53, 0x53);
    GT_MEMBER(float, height_track_ratio, 0x54);
    GT_MEMBER(float, pitch, 0x58);
    GT_MEMBER(float, roll_height, 0x5c);
    GT_MEMBER(float[2], axle_heights, 0x60);
    GT_MEMBER(float, mass, 0x68);
    GT_MEMBER(float, sprung_mass, 0x6c);
    GT_MEMBER(float, x_shift, 0x70);
    GT_MEMBER(u32, y_shift, 0x74);
    GT_MEMBER(float, max_steering_angle, 0x78);
    GT_MEMBER(float, steering_lock, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(Object_0894161C, first_curve, 0x84);
    GT_MEMBER(float, first_curve_data_a, 0x90);
    GT_MEMBER(float, first_curve_data_b, 0xa8);
    GT_MEMBER(Object_0894161C, second_curve, 0xc0);
    GT_MEMBER(float, second_curve_data_a, 0xcc);
    GT_MEMBER(float, second_curve_data_b, 0xe4);
    GT_MEMBER(Object_0894161C, third_curve, 0xfc);
    GT_MEMBER(float, third_curve_data_a, 0x108);
    GT_MEMBER(float, third_curve_data_b, 0x120);
    GT_MEMBER(float[2], side_values, 0x138);
    GT_MEMBER(float, first_inertia, 0x140);
    GT_MEMBER(float, second_inertia, 0x144);
    GT_MEMBER(float, third_inertia, 0x148);
    GT_MEMBER(float, inverse_first_inertia, 0x14c);
    GT_MEMBER(float, front_moment_factor, 0x150);
    GT_MEMBER(float, rear_moment_factor, 0x154);
    GT_MEMBER(float, front_torque_factor, 0x158);
    GT_MEMBER(float, rear_torque_factor, 0x15c);
    GT_MEMBER(float[2], pitch_factors, 0x160);
    GT_MEMBER(float[2], axle_factor, 0x168);
    GT_MEMBER(Object_0894BFA0, engine, 0x170);
    GT_MEMBER(Object_0893EB08, vehicle_state, 0x270);
    GT_MEMBER(Object_0893D6A4[2], axles, 0x360);
    GT_MEMBER(Object_0894161C[2], steering_curve, 0x448);
    GT_MEMBER(CarRecord_460[2], f460, 0x460);
    GT_MEMBER(CarRecord_480[2], f480, 0x480);
    GT_MEMBER(float[2], camber_gain, 0x4a0);
    GT_MEMBER(Object_0894268C_result[6], tyres, 0x4a8);
    GT_MEMBER(u8[24], locked_values, 0x1318);
    GT_MEMBER(u8[24], f1330, 0x1330);
    GT_MEMBER(float, slip_factor, 0x1348);
    GT_MEMBER(float, f134C, 0x134c);
    GT_MEMBER(float[2], f1350, 0x1350);
    GT_MEMBER(float, f1358, 0x1358);
    GT_MEMBER(float, f135C, 0x135c);
    GT_MEMBER(float, target_speed, 0x1360);
    GT_MEMBER(float, performance_score, 0x1368);
    GT_MEMBER(float[2], camber, 0x136c);
    GT_MEMBER(float[2], toe, 0x1374);
    GT_MEMBER(float[2], grip, 0x137c);
    GT_MEMBER(float[2], lateral_offset, 0x1384);
    GT_MEMBER(float, angle, 0x138c);
    GT_MEMBER(float, scale, 0x1390);
    GT_MEMBER(float, turn_scale, 0x1394);
    GT_MEMBER(float[2], angle_offset, 0x1398);
    GT_MEMBER(float[2], brake, 0x13a0);
    GT_MEMBER(float, rear_share, 0x13a8);
    GT_MEMBER(float, control_gain, 0x13ac);
    GT_MEMBER(float, f13B0, 0x13b0);
    GT_MEMBER(float[2], brake_curve, 0x13b4);
    GT_MEMBER(float[2], brake_value, 0x13bc);
    GT_MEMBER(float[2], brake_limit, 0x13c4);
    GT_MEMBER(float, weight, 0x13cc);
    GT_MEMBER(float[2], axle_track, 0x13d0);
    GT_MEMBER(float, front_load, 0x13d8);
    GT_MEMBER(float, rear_load, 0x13dc);
    GT_MEMBER(s16, limit_value, 0x13e0);
    GT_MEMBER(s8, halve_flag, 0x13e2);
    GT_MEMBER(u8, f13E3, 0x13e3);
    GT_MEMBER(float, f13E4, 0x13e4);
    GT_MEMBER(float[2], base_angle, 0x13e8);
    GT_MEMBER(float[2], angle_factor, 0x13f0);
    GT_MEMBER(float, extra_travel, 0x13f8);
    GT_MEMBER(float, f13FC, 0x13fc);
    GT_MEMBER(float, drag_factor, 0x1400);
    GT_MEMBER(float[2], axle_drag, 0x1404);
    GT_MEMBER(u8, hundreds_value, 0x140c);
    GT_MEMBER(u8, thousands_value, 0x140d);
    GT_MEMBER(u8, suspension_type, 0x140e);
    GT_MEMBER(u8, aid_mode, 0x140f);
    GT_MEMBER(float, low_limit, 0x1410);
    GT_MEMBER(float, high_limit, 0x1414);
    GT_MEMBER(float, aid_rate, 0x1418);
    GT_MEMBER(float, ride_force, 0x141c);
    GT_MEMBER(float[2], f1420, 0x1420);
    GT_MEMBER(float[2], f1428, 0x1428);
    GT_MEMBER(Object_08945630, f1430, 0x1430);
    GT_MEMBER(u32, f1464, 0x1464);
    GT_MEMBER(float, side_scale, 0x1468);
    GT_MEMBER(u8, kind, 0x146c);
    GT_MEMBER(u8, f146D, 0x146d);
    GT_MEMBER(u8, f146E, 0x146e);
    GT_MEMBER(float, f1470, 0x1470);
    GT_MEMBER(float, reset_value, 0x1474);
    GT_MEMBER(float, f1478, 0x1478);
    GT_MEMBER(u8, count, 0x149d);
    GT_MEMBER(u8, f149E, 0x149e);
};

GT_STRUCT(Vector3, 0xc) {
    GT_STRUCT_BEGIN(Vector3, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_0893C3E4_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0893C3E4_2, 0xc)
    GT_MEMBER(float[3], f0, 0x0);
};

GT_STRUCT(Wheel, 0x118) {
    GT_STRUCT_BEGIN(Wheel, 0x118)
    GT_MEMBER(float, speed, 0x34);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, load, 0x54);
    GT_MEMBER(u8, kind, 0xe9);
    GT_MEMBER(float, f100, 0x100);
    GT_MEMBER(float, f104, 0x104);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_08955358_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08955358_result, 0xc)
    GT_MEMBER(float[3], velocity, 0x0);
};

GT_STRUCT(Object_0893F010_base, 0xc) {
    GT_STRUCT_BEGIN(Object_0893F010_base, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_0896E9F4_inner, 0x10) {
    GT_STRUCT_BEGIN(Object_0896E9F4_inner, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0896D850_children, 0x10) {
    GT_STRUCT_BEGIN(Object_0896D850_children, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xc);
};

GT_STRUCT(Object_0896AD58_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0896AD58_slot, 0x4)
    GT_MEMBER(Ptr<Object_0897D738>, current, 0x0);
};

GT_STRUCT(Object_089B8F38, 0x14) {
    GT_STRUCT_BEGIN(Object_089B8F38, 0x14)
    GT_MEMBER(Ptr<Object_08808D54>, manager, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08808D54>, f10, 0x10);
};

GT_STRUCT(Object_08A7CE50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7CE50_1, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08993480_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08993480_slot, 0x4)
    GT_MEMBER(u32, node, 0x0);
};

GT_STRUCT(Object_089AFA10_2, 0x58) {
    GT_STRUCT_BEGIN(Object_089AFA10_2, 0x58)
    GT_MEMBER(Ptr<Object_08B014BC_1>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C46F94_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
    GT_MEMBER(Ptr<Object_08AFEC54_1>, records, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08B058A0_row>, rows, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, max_count, 0x30);
    GT_MEMBER(u32, item_count, 0x34);
    GT_MEMBER(u32, row_count, 0x38);
    GT_MEMBER(u32, constraint_count, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, rest_limit, 0x44);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(float, step_scale, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_089B09CC_first_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089B09CC_first_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089B09CC_second_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089B09CC_second_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089B09CC_third_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089B09CC_third_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Vector4, 0x10) {
    GT_STRUCT_BEGIN(Vector4, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, w, 0xc);
};

GT_STRUCT(Object_08BFA998, 0xc) {
    GT_STRUCT_BEGIN(Object_08BFA998, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08983F74_floats, 0x10) {
    GT_STRUCT_BEGIN(Object_08983F74_floats, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, x1, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089613A8, 0x18) {
    GT_STRUCT_BEGIN(Object_089613A8, 0x18)
    GT_MEMBER(Ptr<Object_0897F6A4_first>, next, 0x0);
    GT_MEMBER(Ptr<Object_089613A8>, prev, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BF9054, 0x8) {
    GT_STRUCT_BEGIN(Object_08BF9054, 0x8)
    GT_MEMBER(Ptr<Object_089A9DDC_begin>, begin, 0x0);
    GT_MEMBER(Ptr<u8>, end, 0x4);
};

GT_STRUCT(Object_088173AC, 0x8) {
    GT_STRUCT_BEGIN(Object_088173AC, 0x8)
    GT_MEMBER(Ptr<Object_089DADCC>, device, 0x0);
    GT_MEMBER(Ptr<Object_088173AC_flag_owner>, handle, 0x4);
};

GT_STRUCT(Object_0880B184_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B184_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2C2C8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2C2C8, 0x8)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(u32, interrupt_state, 0x4);
};

GT_STRUCT(Object_08B1F1C4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1F1C4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B2C2C8, f8, 0x8);
};

GT_STRUCT(Object_08ACD404_1, 0xf0) {
    GT_STRUCT_BEGIN(Object_08ACD404_1, 0xf0)
    GT_MEMBER(Ptr<Object_08B34748_answer>, waiters, 0x0);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B34748_answer>, head, 0x8);
    GT_MEMBER(Ptr<Object_08B34748_answer>, tail, 0xc);
    GT_MEMBER(Ptr<Object_08B34748_answer>, first_node, 0x10);
    GT_MEMBER(Ptr<Object_08B34748_answer>, last_node, 0x14);
    GT_MEMBER(Ptr<Object_08B34748_answer>, owner_thread, 0x18);
    GT_MEMBER(u32, id, 0x1c);
    GT_MEMBER(Ptr<Object_08B34748_answer>, depth, 0x20);
    GT_MEMBER(Ptr<Object_08B34748_answer>, handover_count, 0x24);
    GT_MEMBER(u8, is_waiting, 0x28);
    GT_MEMBER(u8, is_pending, 0x29);
    GT_MEMBER(Object_08B1F1C4, node, 0x2c);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(Ptr<Object_08B242AC>, list, 0xac);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u8, fC5, 0xc5);
    GT_MEMBER(u32, reference, 0xe4);
    GT_MEMBER(u8, fE8, 0xe8);
};

GT_STRUCT(Object_08ACD7F4_1, 0x118) {
    GT_STRUCT_BEGIN(Object_08ACD7F4_1, 0x118)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Object_08ACD404_1, channel, 0x28);
};

GT_STRUCT(Object_0886A074, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A074, 0x8)
    GT_MEMBER(Ptr<Object_0886A074_member_owner>, member_owner, 0x4);
};

GT_STRUCT(Object_08869230, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869230, 0x1b8)
    GT_MEMBER(Object_0886A074, source_text, 0x1b0);
};

GT_STRUCT(Object_0886A464, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A464, 0x8)
    GT_MEMBER(Ptr<Object_0886A464_base>, base, 0x4);
};

GT_STRUCT(Object_08869220, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869220, 0x1b8)
    GT_MEMBER(Object_0886A464, command, 0x1b0);
};

GT_STRUCT(Object_08869D04, 0x8) {
    GT_STRUCT_BEGIN(Object_08869D04, 0x8)
    GT_MEMBER(Ptr<Object_0886A13C>, f4, 0x4);
};

GT_STRUCT(Object_08869244, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869244, 0x1b8)
    GT_MEMBER(Object_08869D04, f1B0, 0x1b0);
};

GT_STRUCT(Object_0886A020, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A020, 0x8)
    GT_MEMBER(Ptr<Object_0886A020_4>, f4, 0x4);
};

GT_STRUCT(Object_0886978C, 0x1b8) {
    GT_STRUCT_BEGIN(Object_0886978C, 0x1b8)
    GT_MEMBER(Object_0886A020, f1B0, 0x1b0);
};

GT_STRUCT(Object_08869BB4, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869BB4, 0x1b8)
    GT_MEMBER(Object_0886A020, object_registry, 0x1b0);
};

GT_STRUCT(Object_088693CC, 0x1b8) {
    GT_STRUCT_BEGIN(Object_088693CC, 0x1b8)
    GT_MEMBER(Object_0886A020, f1B0, 0x1b0);
};

GT_STRUCT(Object_08869B28, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869B28, 0x1b8)
    GT_MEMBER(Object_0886A020, f1B0, 0x1b0);
};

GT_STRUCT(Object_088693C4, 0x1c5) {
    GT_STRUCT_BEGIN(Object_088693C4, 0x1c5)
    GT_MEMBER(u8, f1C4, 0x1c4);
};

GT_STRUCT(Object_08B9355C, 0x18) {
    GT_STRUCT_BEGIN(Object_08B9355C, 0x18)
    GT_MEMBER(Ptr<Object_08B9355C_1>, node, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08869D28_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08869D28_1, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0887AA74>, entry_store, 0x4);
    GT_MEMBER(Ptr<u32>, child, 0x8);
};

GT_STRUCT(Object_0890B3D0, 0x104) {
    GT_STRUCT_BEGIN(Object_0890B3D0, 0x104)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, fE4, 0xe4);
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_08869C6C, 0xc) {
    GT_STRUCT_BEGIN(Object_08869C6C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886A5C8>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_088697E8, 0x1bc) {
    GT_STRUCT_BEGIN(Object_088697E8, 0x1bc)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_08B9355C, f30, 0x30);
    GT_MEMBER(Object_08869D28_1, f74, 0x74);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(Object_0890B3D0, f90, 0x90);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(u32, f1A8, 0x1a8);
    GT_MEMBER(Object_08869C6C, f1B0, 0x1b0);
};

GT_STRUCT(Object_08869CCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08869CCC, 0x8)
    GT_MEMBER(Ptr<Object_08869CCC_object>, f4, 0x4);
};

GT_STRUCT(Object_08869148, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08869148, 0x1c4)
    GT_MEMBER(Object_08869CCC, f1B0, 0x1b0);
    GT_MEMBER(u32, f1BC, 0x1bc);
    GT_MEMBER(Ptr<Object_08869148_last>, f1C0, 0x1c0);
};

GT_STRUCT(Object_0880D054_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880D054_2, 0x4)
    GT_MEMBER(u8[4], buffer, 0x0);
};

GT_STRUCT(Object_08810010_entries, 0x4) {
    GT_STRUCT_BEGIN(Object_08810010_entries, 0x4)
    GT_MEMBER(Ptr<Object_08810010_record>, record, 0x0);
};

GT_STRUCT(Object_0880E0F8, 0x4) {
    GT_STRUCT_BEGIN(Object_0880E0F8, 0x4)
    GT_MEMBER(Ptr<Object_0880E0F8_row>, row_table, 0x0);
};

GT_STRUCT(Object_08B89338, 0x8) {
    GT_STRUCT_BEGIN(Object_08B89338, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B893E8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B893E8, 0x8)
    GT_MEMBER(Ptr<Object_08B892A0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B892A0_1>, end, 0x4);
};

GT_STRUCT(Object_08B4AD10_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08B4AD10_1, 0x20)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, m10, 0x4);
    GT_MEMBER(float, m01, 0xc);
    GT_MEMBER(float, m11, 0x10);
    GT_MEMBER(float, m02, 0x18);
    GT_MEMBER(float, m12, 0x1c);
};

GT_STRUCT(Object_08818168_record, 0x94) {
    GT_STRUCT_BEGIN(Object_08818168_record, 0x94)
    GT_MEMBER(u32, final_word, 0x90);
};

GT_STRUCT(Object_08B89DAC, 0xa4) {
    GT_STRUCT_BEGIN(Object_08B89DAC, 0xa4)
    GT_MEMBER(u32, write_position, 0x4);
    GT_MEMBER(u32, read_position, 0x8);
    GT_MEMBER(u32, entry_count, 0xc);
    GT_MEMBER(Object_08818168_record, f10, 0x10);
};

GT_STRUCT(Object_08B89CD4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B89CD4, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0899CB44_from, 0x4) {
    GT_STRUCT_BEGIN(Object_0899CB44_from, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881AFA0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0881AFA0_1, 0x8)
    GT_MEMBER(Object_0899CB44_from[1], car_parameter, 0x0);
    GT_MEMBER(Ptr<Object_08BAE120>, info_object, 0x4);
};

GT_STRUCT(Object_08857B24_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08857B24_1, 0x8)
    GT_MEMBER(u32, shared, 0x0);
};

GT_STRUCT(Object_08B8A03C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B8A03C, 0x14)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08B859C4_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
};

GT_STRUCT(Object_08B93AE8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08B93AE8_result, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B93AE8_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B93AE8_result>, fC, 0xc);
    GT_MEMBER(u32, key, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089BA6E8_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BA6E8_2, 0x1c)
    GT_MEMBER(Object_08B93AE8_result, member_list, 0x4);
};

GT_STRUCT(Object_0881BF5C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BF5C_2, 0x4)
    GT_MEMBER(u32[1], item, 0x0);
};

GT_STRUCT(Object_0881E0AC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881E0AC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088219F8, 0xc) {
    GT_STRUCT_BEGIN(Object_088219F8, 0xc)
    GT_MEMBER(Ptr<Object_088219F8_begin>, begin, 0x0);
    GT_MEMBER(Ptr<u8>, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088296FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088296FC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08861CB0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08861CB0_1, 0x8)
    GT_MEMBER(Ptr<Object_088D5AA8_result>, inner, 0x0);
    GT_MEMBER(Ptr<Object_08BB8500>, owner, 0x4);
};

GT_STRUCT(Object_08BE5A78, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE5A78, 0xc)
    GT_MEMBER(Ptr<Object_089A0774>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BECEAC_2>, end, 0x4);
    GT_MEMBER(Ptr<Object_0897434C>, capacity, 0x8);
};

GT_STRUCT(Object_08838DA8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08838DA8_1, 0x10)
    GT_MEMBER(u8, fifth_key_byte, 0x4);
    GT_MEMBER(u8, sixth_key_byte, 0x5);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0883B950, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B950, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896E38_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08896E38_1, 0x24)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, next_head, 0x4);
    GT_MEMBER(u8[4], f8, 0x8);
    GT_MEMBER(u8[4], fC, 0xc);
    GT_MEMBER(u8[4], f10, 0x10);
    GT_MEMBER(u8[4], f14, 0x14);
    GT_MEMBER(u8[4], f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0886B5A4, 0x18) {
    GT_STRUCT_BEGIN(Object_0886B5A4, 0x18)
    GT_MEMBER(Ptr<Object_08B1FD24_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886B5A4>, prev, 0x4);
    GT_MEMBER(Ptr<Object_0886B5A4>, next, 0x8);
    GT_MEMBER(u32[3], key, 0xc);
};

GT_STRUCT(Object_0887C4B4, 0xc) {
    GT_STRUCT_BEGIN(Object_0887C4B4, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0887C2BC>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, instance, 0x8);
};

GT_STRUCT(Object_0885C1D0_3, 0x30) {
    GT_STRUCT_BEGIN(Object_0885C1D0_3, 0x30)
    GT_MEMBER(Ptr<Object_08897130_result>, record, 0x0);
    GT_MEMBER(Object_08896E38_1, f8, 0x8);
};

GT_STRUCT(Object_08896D7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08896D7C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896D94, 0x24) {
    GT_STRUCT_BEGIN(Object_08896D94, 0x24)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, next_head, 0x4);
    GT_MEMBER(u8[4], f8, 0x8);
    GT_MEMBER(u8[4], fC, 0xc);
    GT_MEMBER(u8[4], f10, 0x10);
    GT_MEMBER(u8[4], f14, 0x14);
    GT_MEMBER(u8[4], f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(Object_08896D7C, f20, 0x20);
};

GT_STRUCT(Object_08866510_4, 0x30) {
    GT_STRUCT_BEGIN(Object_08866510_4, 0x30)
    GT_MEMBER(Ptr<Object_088972BC_block>, block, 0x0);
    GT_MEMBER(Ptr<Object_088978B4_object>, static_object, 0x4);
    GT_MEMBER(Object_08896D94, codes, 0x8);
};

GT_STRUCT(Object_088661B8_5, 0x30) {
    GT_STRUCT_BEGIN(Object_088661B8_5, 0x30)
    GT_MEMBER(Ptr<Object_08897470_dest>, f0, 0x0);
    GT_MEMBER(Object_08896D94, f8, 0x8);
};

GT_STRUCT(Object_088A5928, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5928, 0x4)
    GT_MEMBER(Ptr<Object_088A5928_0>, f0, 0x0);
};

GT_STRUCT(Object_0889793C, 0x30) {
    GT_STRUCT_BEGIN(Object_0889793C, 0x30)
    GT_MEMBER(Ptr<Object_0889793C_block>, block, 0x0);
    GT_MEMBER(Object_08896D94, codes, 0x8);
};

GT_STRUCT(Object_08B21AAC, 0x11c) {
    GT_STRUCT_BEGIN(Object_08B21AAC, 0x11c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x4);
};

GT_STRUCT(Object_08B240C0, 0x134) {
    GT_STRUCT_BEGIN(Object_08B240C0, 0x134)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, buffer, 0x10);
    GT_MEMBER(u32, size, 0x14);
    GT_MEMBER(u32, count, 0x18);
    GT_MEMBER(Object_08ACD7F4_1, lock, 0x1c);
};

GT_STRUCT(Object_08B21A98, 0x268) {
    GT_STRUCT_BEGIN(Object_08B21A98, 0x268)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B240C0, buffer, 0x40);
};

GT_STRUCT(Object_08867DE8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08867DE8_2, 0x4)
    GT_MEMBER(Ptr<Object_08867DE8_2_0>, holder, 0x0);
};

GT_STRUCT(Object_0888E77C_2, 0x24) {
    GT_STRUCT_BEGIN(Object_0888E77C_2, 0x24)
    GT_MEMBER(Ptr<Object_0888E77C_2_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08907AA0>, f4, 0x4);
    GT_MEMBER(u32[2], element_refs, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(Object_08867DE8_2, name, 0x1c);
    GT_MEMBER(Ptr<Object_0888E77C_2>, self_ref, 0x20);
};

GT_STRUCT(Object_08889BB4, 0x8) {
    GT_STRUCT_BEGIN(Object_08889BB4, 0x8)
    GT_MEMBER(Ptr<Object_08893280>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BBB6C8>, deleter, 0x4);
};

GT_STRUCT(Object_0888A9B8_0, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888A9B8_0, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f11, 0x11);
};

GT_STRUCT(Object_0888A878, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888A878, 0xa8)
    GT_MEMBER(u8[16], name, 0x0);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, flagged, 0x12);
    GT_MEMBER(u8, level, 0x13);
    GT_MEMBER(s16, position, 0x14);
    GT_MEMBER(u32, link, 0x18);
    GT_MEMBER(u32, link2, 0x1c);
    GT_MEMBER(u32, key_low, 0x20);
    GT_MEMBER(u32, key_high, 0x24);
    GT_MEMBER(u32[16], time_gaps, 0x28);
    GT_MEMBER(u32[16], scaled_time_gaps, 0x68);
};

GT_STRUCT(Object_08867DE8_extra, 0x1b0) {
    GT_STRUCT_BEGIN(Object_08867DE8_extra, 0x1b0)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u32[100], colours, 0x1c);
};

GT_STRUCT(Object_0888A9B8, 0x1c38) {
    GT_STRUCT_BEGIN(Object_0888A9B8, 0x1c38)
    GT_MEMBER(Object_0888A9B8_0[20], entries, 0x0);
    GT_MEMBER(u32[20], indices, 0xd20);
    GT_MEMBER(u32, fD70, 0xd70);
    GT_MEMBER(Object_0888A878[9], nodes, 0xd78);
    GT_MEMBER(s16[4], f1558, 0x1558);
    GT_MEMBER(Object_08867DE8_extra[4], extras, 0x1560);
    GT_MEMBER(s16[4], f1C20, 0x1c20);
    GT_MEMBER(s16, f1C28, 0x1c28);
    GT_MEMBER(s16[4], layout_indices, 0x1c2a);
    GT_MEMBER(s16, entry_count, 0x1c32);
    GT_MEMBER(u8, f1C34, 0x1c34);
    GT_MEMBER(u8, colour_mode, 0x1c35);
};

GT_STRUCT(Object_08865E54, 0x28) {
    GT_STRUCT_BEGIN(Object_08865E54, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08895E74_2>, owner, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, listener, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, enabled, 0x18);
    GT_MEMBER(u8, uses_state, 0x19);
    GT_MEMBER(u32, last_state_flags, 0x1c);
    GT_MEMBER(u32, state_value, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08890448_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08890448_1, 0x8)
    GT_MEMBER(Ptr<Object_088940EC_result>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08894028_object>, f4, 0x4);
};

GT_STRUCT(Object_08890418_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08890418_1, 0x8)
    GT_MEMBER(Ptr<Object_08893E30_record>, record, 0x0);
    GT_MEMBER(Ptr<Object_08893CC0_object>, f4, 0x4);
};

GT_STRUCT(Object_08860740_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_08860740_entry, 0x50)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(s16, record_index, 0x1e);
    GT_MEMBER(u32, slot_index, 0x24);
    GT_MEMBER(Ptr<Object_08866510>, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_088676F0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088676F0_2, 0x8)
    GT_MEMBER(Ptr<Object_088676F0_begin>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_088FEB9C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088FEB9C_slot, 0x4)
    GT_MEMBER(Ptr<Object_088D8B20_previous>, previous, 0x0);
};

GT_STRUCT(Object_088D8B20_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088D8B20_1, 0x10)
    GT_MEMBER(Ptr<Object_08863348_first_data>, f0, 0x0);
    GT_MEMBER(Object_088FEB9C_slot, first_previous, 0x4);
    GT_MEMBER(Ptr<Object_088D8B20_middle>, middle, 0x8);
    GT_MEMBER(Object_088FEB9C_slot, second_previous, 0xc);
};

GT_STRUCT(Object_08B90E50_member_44a0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B90E50_member_44a0, 0x8)
    GT_MEMBER(Ptr<Object_088E884C_1>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08B907C4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B907C4, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B90E50_member_44ec, 0x8) {
    GT_STRUCT_BEGIN(Object_08B90E50_member_44ec, 0x8)
    GT_MEMBER(u32, block_handle, 0x4);
};

GT_STRUCT(Object_0890F10C, 0xc) {
    GT_STRUCT_BEGIN(Object_0890F10C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0890F10C_block>, block, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF1274_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF1274_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF1274_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B8EA8C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8EA8C, 0xc)
    GT_MEMBER(Ptr<Object_08BA9498_1>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BA7AC8_1>, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088884F0, 0x1c) {
    GT_STRUCT_BEGIN(Object_088884F0, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088885E4_counted>, counted_object, 0x4);
    GT_MEMBER(u32, secondary_method_table, 0x8);
    GT_MEMBER(Object_08B8EA8C, entries, 0xc);
    GT_MEMBER(u32, maker_id, 0x18);
};

GT_STRUCT(Object_0888832C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0888832C_1, 0x4)
    GT_MEMBER(Ptr<Object_0888832C_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_0888832C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0888832C_2, 0x4)
    GT_MEMBER(Ptr<Object_0888832C_2_0>, method_table, 0x0);
};

GT_STRUCT(Object_088877DC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_slot, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_block>, f0, 0x0);
};

GT_STRUCT(Object_088870B8, 0x28) {
    GT_STRUCT_BEGIN(Object_088870B8, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B8EA8C, element_list, 0x8);
    GT_MEMBER(Ptr<Object_0888832C_1>, factory, 0x14);
    GT_MEMBER(Ptr<Object_088877DC_once>, f18, 0x18);
    GT_MEMBER(Object_088877DC_slot, child_block, 0x1c);
    GT_MEMBER(Ptr<Object_0888832C_2>, maker, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088FBB70, 0x10) {
    GT_STRUCT_BEGIN(Object_088FBB70, 0x10)
    GT_MEMBER(Ptr<Object_088FBB70_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, first_method_table, 0x8);
    GT_MEMBER(u32, second_method_table, 0xc);
};

GT_STRUCT(Object_088F2824_renderer, 0x4) {
    GT_STRUCT_BEGIN(Object_088F2824_renderer, 0x4)
    GT_MEMBER(Ptr<Object_088F2BA8>, f0, 0x0);
};

GT_STRUCT(Object_088F27F0, 0x10) {
    GT_STRUCT_BEGIN(Object_088F27F0, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088F2824_renderer, renderer, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F95A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088F95A8, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BBB630>, part, 0x8);
    GT_MEMBER(Ptr<u32>, fC, 0xc);
};

GT_STRUCT(Object_088F24E8_renderer, 0x4) {
    GT_STRUCT_BEGIN(Object_088F24E8_renderer, 0x4)
    GT_MEMBER(Ptr<Object_088F1AC4>, lock_base, 0x0);
};

GT_STRUCT(Object_088F1C40, 0x10) {
    GT_STRUCT_BEGIN(Object_088F1C40, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088F24E8_renderer, renderer, 0x8);
    GT_MEMBER(u32, handler, 0xc);
};

GT_STRUCT(Object_08867D0C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08867D0C_1, 0x10)
    GT_MEMBER(Ptr<Object_088CD73C_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08865F04_2>, owner, 0x4);
    GT_MEMBER(Object_08889BB4, f8, 0x8);
};

GT_STRUCT(Object_08B90E50_member_4658, 0x14) {
    GT_STRUCT_BEGIN(Object_08B90E50_member_4658, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08861CB0_lock, 0x4) {
    GT_STRUCT_BEGIN(Object_08861CB0_lock, 0x4)
    GT_MEMBER(u32, held_value, 0x0);
};

GT_STRUCT(Object_088D45D8_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088D45D8_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D45D8_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088D45D8_1, 0x30)
    GT_MEMBER(Object_088D45D8_1_0[1], members, 0x0);
    GT_MEMBER(u32, size, 0x10);
    GT_MEMBER(Ptr<u8>, source_data, 0x14);
    GT_MEMBER(s8, f28, 0x28);
    GT_MEMBER(s8, f29, 0x29);
    GT_MEMBER(s8, f2A, 0x2a);
    GT_MEMBER(s16, f2C, 0x2c);
};

GT_STRUCT(Object_0885E4DC_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E4DC_entry, 0x50)
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_08917840, 0x14) {
    GT_STRUCT_BEGIN(Object_08917840, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08917E5C, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E5C, 0xc)
    GT_MEMBER(u32[1], elements, 0x8);
};

GT_STRUCT(Object_08896EFC, 0x4) {
    GT_STRUCT_BEGIN(Object_08896EFC, 0x4)
    GT_MEMBER(Ptr<Object_08896EFC_target>, target, 0x0);
};

GT_STRUCT(Object_08894098, 0x4) {
    GT_STRUCT_BEGIN(Object_08894098, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08893C40, 0x4) {
    GT_STRUCT_BEGIN(Object_08893C40, 0x4)
    GT_MEMBER(Ptr<Object_08893C40_target>, f0, 0x0);
};

GT_STRUCT(Object_088915E0, 0x4) {
    GT_STRUCT_BEGIN(Object_088915E0, 0x4)
    GT_MEMBER(Ptr<Object_0889111C>, record, 0x0);
};

GT_STRUCT(Object_08891838, 0x4) {
    GT_STRUCT_BEGIN(Object_08891838, 0x4)
    GT_MEMBER(Ptr<Object_088917B4>, replay_buffer, 0x0);
};

GT_STRUCT(Object_088915E8, 0x4) {
    GT_STRUCT_BEGIN(Object_088915E8, 0x4)
    GT_MEMBER(Ptr<Object_08891140>, pending_data, 0x0);
};

GT_STRUCT(Object_08865F44, 0x19) {
    GT_STRUCT_BEGIN(Object_08865F44, 0x19)
    GT_MEMBER(u8, is_available, 0x18);
};

GT_STRUCT(Object_08865F60, 0x1a) {
    GT_STRUCT_BEGIN(Object_08865F60, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_088916C0, 0x4) {
    GT_STRUCT_BEGIN(Object_088916C0, 0x4)
    GT_MEMBER(Ptr<Object_08891650>, buffer, 0x0);
};

GT_STRUCT(Object_088D8F8C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088D8F8C_1, 0x1c)
    GT_MEMBER(Ptr<Object_088E884C_1>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08B8F680>, end, 0x4);
    GT_MEMBER(u32, capacity_end, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088D8CA8_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_088D8CA8_1, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_088D8F8C_1, entry_vector, 0x20);
};

GT_STRUCT(Object_0890EFC0, 0xc) {
    GT_STRUCT_BEGIN(Object_0890EFC0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0890EFC0_block>, f4, 0x4);
    GT_MEMBER(u32, held, 0x8);
};

GT_STRUCT(Object_0890F1C0, 0x8) {
    GT_STRUCT_BEGIN(Object_0890F1C0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, previous, 0x4);
};

GT_STRUCT(Object_08893664, 0x4) {
    GT_STRUCT_BEGIN(Object_08893664, 0x4)
    GT_MEMBER(Ptr<Object_08893230>, f0, 0x0);
};

GT_STRUCT(Object_08889CF0, 0x4) {
    GT_STRUCT_BEGIN(Object_08889CF0, 0x4)
    GT_MEMBER(Ptr<Object_08889CF0_object>, f0, 0x0);
};

GT_STRUCT(Object_08917E70, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E70, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917E80, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E80, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_088F27F8, 0xc) {
    GT_STRUCT_BEGIN(Object_088F27F8, 0xc)
    GT_MEMBER(Ptr<Object_088F27F8_object>, f8, 0x8);
};

GT_STRUCT(Object_08895E74_2, 0x268) {
    GT_STRUCT_BEGIN(Object_08895E74_2, 0x268)
    GT_MEMBER(Ptr<Object_08895E74_2_60>, f60, 0x60);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_0892BB04_kept_v1>, f260, 0x260);
};

GT_STRUCT(Object_0888AD94_record, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888AD94_record, 0xa8)
    GT_MEMBER(u8[16], name, 0x0);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u32, link, 0x18);
    GT_MEMBER(u32, link2, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32[16], f28, 0x28);
    GT_MEMBER(u32[1], scaled_time_gaps, 0x68);
};

GT_STRUCT(Object_0888B88C_uses, 0x1b0) {
    GT_STRUCT_BEGIN(Object_0888B88C_uses, 0x1b0)
    GT_MEMBER(u16, use_count, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u32[1], f1C, 0x1c);
};

GT_STRUCT(Object_08891534, 0x4) {
    GT_STRUCT_BEGIN(Object_08891534, 0x4)
    GT_MEMBER(Ptr<Object_088910C0>, replay_buffer, 0x0);
};

GT_STRUCT(Object_08896CC8, 0x8) {
    GT_STRUCT_BEGIN(Object_08896CC8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[1], f4, 0x4);
};

GT_STRUCT(Object_0888E77C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0888E77C_4, 0x4)
    GT_MEMBER(Ptr<Object_0888E77C_4_0>, f0, 0x0);
};

GT_STRUCT(Object_0887ACD0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0887ACD0_1, 0x4)
    GT_MEMBER(Ptr<Object_08AFD994_1>, body_simulation, 0x0);
};

GT_STRUCT(Object_088DAF78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088DAF78_1, 0x4)
    GT_MEMBER(Ptr<Object_088CE7F0_result>, container, 0x0);
};

GT_STRUCT(Object_08B1F7B4, 0x0) {
    GT_STRUCT_BEGIN(Object_08B1F7B4, 0x0)
};

GT_STRUCT(Object_0892B9DC_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_0892B9DC_1, 0x2c)
    GT_MEMBER(Object_08B1F7B4, f2C, 0x2c);
};

GT_STRUCT(Object_0892B9DC, 0x264) {
    GT_STRUCT_BEGIN(Object_0892B9DC, 0x264)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x4);
    GT_MEMBER(Ptr<u32>, f260, 0x260);
};

GT_STRUCT(Object_08917E54, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E54, 0xc)
    GT_MEMBER(Ptr<Object_08927278>, f8, 0x8);
};

GT_STRUCT(Object_08891708, 0x4) {
    GT_STRUCT_BEGIN(Object_08891708, 0x4)
    GT_MEMBER(Ptr<Object_08891650>, resource, 0x0);
};

GT_STRUCT(Object_08B21590, 0x6) {
    GT_STRUCT_BEGIN(Object_08B21590, 0x6)
    GT_MEMBER(u16, count, 0x2);
    GT_MEMBER(u16[1], entries, 0x4);
};

GT_STRUCT(Object_088F8A20_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088F8A20_slot, 0x4)
    GT_MEMBER(u32[1], bitmask, 0x0);
};

GT_STRUCT(Object_08B19F10, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B19F10, 0xf0)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x0);
};

GT_STRUCT(Object_088A71A4_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088A71A4_1, 0x0)
};

GT_STRUCT(Object_08B5F1F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5F1F8_1, 0x4)
    GT_MEMBER(Ptr<Object_08B5F2B8_1>, root, 0x0);
};

GT_STRUCT(Object_08B5F444_leftmost_ref, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5F444_leftmost_ref, 0x4)
    GT_MEMBER(Ptr<Object_08B5F174>, leftmost, 0x0);
};

GT_STRUCT(Object_08B5F444_rightmost_ref, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5F444_rightmost_ref, 0x4)
    GT_MEMBER(Ptr<Object_08B5F174>, f0, 0x0);
};

GT_STRUCT(Object_08C34990_part, 0x10) {
    GT_STRUCT_BEGIN(Object_08C34990_part, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, key, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B5F174, 0x20) {
    GT_STRUCT_BEGIN(Object_08B5F174, 0x20)
    GT_MEMBER(u32, node_colour, 0x0);
    GT_MEMBER(Object_08B5F1F8_1, parent, 0x4);
    GT_MEMBER(Object_08B5F444_leftmost_ref, leftmost, 0x8);
    GT_MEMBER(Object_08B5F444_rightmost_ref, rightmost, 0xc);
    GT_MEMBER(Object_08C34990_part, entry, 0x10);
};

GT_STRUCT(Object_0890B92C_target_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B92C_target_slot, 0x4)
    GT_MEMBER(Ptr<Object_08AF11A0>, f0, 0x0);
};

GT_STRUCT(Object_08ABEAEC_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_08ABEAEC_slot, 0x10)
    GT_MEMBER(u32, capacity, 0x0);
    GT_MEMBER(u32, used_count, 0x4);
    GT_MEMBER(Ptr<Object_08ABEAEC_buffer>, buffer, 0x8);
    GT_MEMBER(Ptr<u32>, stack, 0xc);
};

GT_STRUCT(Object_08ABEAEC_slot_base, 0x218) {
    GT_STRUCT_BEGIN(Object_08ABEAEC_slot_base, 0x218)
    GT_MEMBER(Object_08ABEAEC_slot[16], slots, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, tail, 0x100);
};

GT_STRUCT(Object_088750E4, 0x4) {
    GT_STRUCT_BEGIN(Object_088750E4, 0x4)
    GT_MEMBER(u32, script, 0x0);
};

GT_STRUCT(Object_08875114, 0x4) {
    GT_STRUCT_BEGIN(Object_08875114, 0x4)
    GT_MEMBER(Ptr<Object_08869F08_result>, inner, 0x0);
};

GT_STRUCT(Object_08875120, 0x4) {
    GT_STRUCT_BEGIN(Object_08875120, 0x4)
    GT_MEMBER(Ptr<Object_08875514>, f0, 0x0);
};

GT_STRUCT(Object_08875128, 0x4) {
    GT_STRUCT_BEGIN(Object_08875128, 0x4)
    GT_MEMBER(Ptr<Object_0887551C>, f0, 0x0);
};

GT_STRUCT(Object_08875130, 0x4) {
    GT_STRUCT_BEGIN(Object_08875130, 0x4)
    GT_MEMBER(Ptr<Object_08875524>, f0, 0x0);
};

GT_STRUCT(Object_08875088, 0x4) {
    GT_STRUCT_BEGIN(Object_08875088, 0x4)
    GT_MEMBER(Ptr<Object_08875974>, f0, 0x0);
};

GT_STRUCT(Object_08875038, 0x4) {
    GT_STRUCT_BEGIN(Object_08875038, 0x4)
    GT_MEMBER(Ptr<Object_088765D4>, created_object, 0x0);
};

GT_STRUCT(Object_08875138, 0x4) {
    GT_STRUCT_BEGIN(Object_08875138, 0x4)
    GT_MEMBER(Ptr<Object_08875138_object>, subobject, 0x0);
};

GT_STRUCT(Object_0886A9E0_table, 0x24) {
    GT_STRUCT_BEGIN(Object_0886A9E0_table, 0x24)
    GT_MEMBER(u32, counter, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, target, 0x20);
};

GT_STRUCT(Object_0886AAA4_1, 0x14) {
    GT_STRUCT_BEGIN(Object_0886AAA4_1, 0x14)
    GT_MEMBER(Ptr<Object_0886AAA4_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886A9C0>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24>, source, 0x8);
    GT_MEMBER(Ptr<Object_08880D70>, target, 0xc);
    GT_MEMBER(u32, flags, 0x10);
};

GT_STRUCT(Object_08AC2204, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AC2204, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC1E18_1>, f4, 0x4);
    GT_MEMBER(u32[2], entries, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08BA42D0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BA42D0, 0x8)
    GT_MEMBER(Ptr<Object_0887DF4C_first_target>, target, 0x0);
    GT_MEMBER(Ptr<Object_08BA42D0_control>, control, 0x4);
};

GT_STRUCT(Object_0887D38C, 0x64) {
    GT_STRUCT_BEGIN(Object_0887D38C, 0x64)
    GT_MEMBER(Ptr<Object_08C3C850_vtable>, method_table, 0x0);
    GT_MEMBER(Object_08AC2204, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AC1E18_1>, record_table, 0x30);
    GT_MEMBER(Ptr<u32>, slot_index, 0x34);
    GT_MEMBER(Ptr<Object_08AC2204>, entry_table, 0x38);
    GT_MEMBER(u16, entry_count, 0x3c);
    GT_MEMBER(u16, is_enabled, 0x3e);
    GT_MEMBER(u32, accumulator, 0x40);
    GT_MEMBER(Ptr<Object_0886A9E0_1>, f50, 0x50);
    GT_MEMBER(Ptr<Object_0887D3BC_block>, block, 0x54);
    GT_MEMBER(Object_08BA42D0, slot, 0x58);
    GT_MEMBER(Ptr<Object_0886AF24>, f60, 0x60);
};

GT_STRUCT(Object_08B93AB0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B93AB0, 0x24)
    GT_MEMBER(Object_08B5F174, tree, 0x4);
};

GT_STRUCT(Object_0887D33C, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D33C, 0x54)
    GT_MEMBER(Ptr<Object_0887D33C_child>, child, 0x50);
};

GT_STRUCT(Object_0887D398, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D398, 0x54)
    GT_MEMBER(Ptr<Object_0886B1A0_result>, f50, 0x50);
};

GT_STRUCT(Object_0887D310, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D310, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08872548_1, 0x50) {
    GT_STRUCT_BEGIN(Object_08872548_1, 0x50)
    GT_MEMBER(Ptr<Object_08872548_table>, method_table, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(Vector3, f14, 0x14);
    GT_MEMBER(Vector3, f20, 0x20);
    GT_MEMBER(Vector3, f2C, 0x2c);
    GT_MEMBER(float, distance, 0x38);
    GT_MEMBER(float, depth, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
};

GT_STRUCT(Object_0887C900, 0x8) {
    GT_STRUCT_BEGIN(Object_0887C900, 0x8)
    GT_MEMBER(Ptr<Object_0887C900_4>, base, 0x4);
};

GT_STRUCT(Object_0887D364, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D364, 0x54)
    GT_MEMBER(Ptr<Object_0887D364_child>, child, 0x50);
};

GT_STRUCT(Object_08B93D94_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08B93D94_result, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B93D94_result>, first_child, 0x8);
    GT_MEMBER(Ptr<Object_08B93D94_result>, second_child, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, string, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B93D94, 0x1f4) {
    GT_STRUCT_BEGIN(Object_08B93D94, 0x1f4)
    GT_MEMBER(Object_08B93D94_result, header, 0x4);
};

GT_STRUCT(Object_0896BF44, 0x24) {
    GT_STRUCT_BEGIN(Object_0896BF44, 0x24)
    GT_MEMBER(Object_08B5F174, string_tree, 0x4);
};

GT_STRUCT(Object_08B95120, 0x18) {
    GT_STRUCT_BEGIN(Object_08B95120, 0x18)
    GT_MEMBER(Ptr<Object_08B95120_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AF43EC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF43EC_1, 0xc)
    GT_MEMBER(float, up_x, 0x0);
    GT_MEMBER(float, up_y, 0x4);
    GT_MEMBER(float, up_z, 0x8);
};

GT_STRUCT(Object_08AF43B4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF43B4_1, 0xc)
    GT_MEMBER(float[3], position, 0x0);
};

GT_STRUCT(Object_0886CBE8_1_98, 0xc) {
    GT_STRUCT_BEGIN(Object_0886CBE8_1_98, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0886CBE8_1, 0xbc) {
    GT_STRUCT_BEGIN(Object_0886CBE8_1, 0xbc)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, m03, 0xc);
    GT_MEMBER(Object_08AF43EC_1, row_1, 0x10);
    GT_MEMBER(float, m13, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, m21, 0x24);
    GT_MEMBER(float, m22, 0x28);
    GT_MEMBER(float, m23, 0x2c);
    GT_MEMBER(Object_08AF43B4_1, rotation_vector, 0x30);
    GT_MEMBER(float, rotation_w, 0x3c);
    GT_MEMBER(Vector3, position, 0x40);
    GT_MEMBER(float, rotation_x, 0x50);
    GT_MEMBER(float, rotation_y, 0x54);
    GT_MEMBER(float, rotation_z, 0x58);
    GT_MEMBER(Ptr<Object_08870218_child>, child, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, text, 0x88);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(float, angle, 0x90);
    GT_MEMBER(float, rate, 0x94);
    GT_MEMBER(Object_0886CBE8_1_98[3], pending_items, 0x98);
};

GT_STRUCT(Object_0886CE44_list_a, 0x18) {
    GT_STRUCT_BEGIN(Object_0886CE44_list_a, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, head, 0xc);
    GT_MEMBER(u32, tail, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886CE44_list_b, 0x18) {
    GT_STRUCT_BEGIN(Object_0886CE44_list_b, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, head, 0xc);
    GT_MEMBER(u32, tail, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886CE44_list_c, 0x18) {
    GT_STRUCT_BEGIN(Object_0886CE44_list_c, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, head, 0xc);
    GT_MEMBER(u32, tail, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886CE44_v1, 0x24) {
    GT_STRUCT_BEGIN(Object_0886CE44_v1, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, pair_first, 0x10);
    GT_MEMBER(u32, pair_second, 0x14);
    GT_MEMBER(u32, second_pair_first, 0x18);
    GT_MEMBER(u32, second_pair_second, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_0886DB78_result, 0x6) {
    GT_STRUCT_BEGIN(Object_0886DB78_result, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_0887C5A4, 0x8) {
    GT_STRUCT_BEGIN(Object_0887C5A4, 0x8)
    GT_MEMBER(Ptr<Object_0887C3AC>, queue, 0x4);
};

GT_STRUCT(Object_08872834_1, 0x38) {
    GT_STRUCT_BEGIN(Object_08872834_1, 0x38)
    GT_MEMBER(float, angle, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, aspect_ratio, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AF322C, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF322C, 0x14)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089F09EC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089F09EC_1, 0xc)
    GT_MEMBER(Ptr<Object_0880D054_2>, string_data, 0x0);
};

GT_STRUCT(Object_0886F85C, 0x14) {
    GT_STRUCT_BEGIN(Object_0886F85C, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, holder, 0x10);
};

GT_STRUCT(Object_088845A0_second_array, 0x1c) {
    GT_STRUCT_BEGIN(Object_088845A0_second_array, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088845A0_element_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_088845A0_element_v2, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0886FA90, 0xd8) {
    GT_STRUCT_BEGIN(Object_0886FA90, 0xd8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24>, content, 0x8);
    GT_MEMBER(Ptr<Object_088737EC>, record_holder, 0xc);
    GT_MEMBER(Ptr<Object_08870FBC_second_obj>, second_obj, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_088845A0_second_array[4], second_array, 0x18);
    GT_MEMBER(Object_088845A0_element_v2[4], f88, 0x88);
};

GT_STRUCT(Object_0886FDB0, 0x14) {
    GT_STRUCT_BEGIN(Object_0886FDB0, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08870210, 0x14) {
    GT_STRUCT_BEGIN(Object_08870210, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886CBE8_1>, owner, 0xc);
    GT_MEMBER(Ptr<u32>, f10, 0x10);
};

GT_STRUCT(Object_088CDE3C_state, 0x10) {
    GT_STRUCT_BEGIN(Object_088CDE3C_state, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A84B0, 0xb8) {
    GT_STRUCT_BEGIN(Object_088A84B0, 0xb8)
    GT_MEMBER(u8, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, virtual_answers, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
};

GT_STRUCT(Object_088CDD7C, 0x24) {
    GT_STRUCT_BEGIN(Object_088CDD7C, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(Vector3, f14, 0x14);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_0888233C_1_514, 0x20) {
    GT_STRUCT_BEGIN(Object_0888233C_1_514, 0x20)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0888233C_1, 0xad8) {
    GT_STRUCT_BEGIN(Object_0888233C_1, 0xad8)
    GT_MEMBER(float, quaternion_x, 0x0);
    GT_MEMBER(float, quaternion_y, 0x4);
    GT_MEMBER(float, quaternion_z, 0x8);
    GT_MEMBER(float, quaternion_w, 0xc);
    GT_MEMBER(Object_088CDE3C_state, state, 0x34);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, id_first, 0x50);
    GT_MEMBER(u32, id_second, 0x54);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float[4], fB8, 0xb8);
    GT_MEMBER(float[44], fC8, 0xc8);
    GT_MEMBER(Object_088A84B0[4], parts, 0x178);
    GT_MEMBER(Object_088CDD7C[4], shapes, 0x458);
    GT_MEMBER(float[11], f4E8, 0x4e8);
    GT_MEMBER(Object_0888233C_1_514[31], f514, 0x514);
    GT_MEMBER(u8, f8F8, 0x8f8);
    GT_MEMBER(u16, fAB4, 0xab4);
    GT_MEMBER(u16, fAB6, 0xab6);
    GT_MEMBER(u32, fAB8, 0xab8);
    GT_MEMBER(u32, counts, 0xabc);
    GT_MEMBER(u32, fAC0, 0xac0);
    GT_MEMBER(u8, fAC4, 0xac4);
    GT_MEMBER(u8, name, 0xac5);
};

GT_STRUCT(Object_0890AFC0, 0x8) {
    GT_STRUCT_BEGIN(Object_0890AFC0, 0x8)
    GT_MEMBER(Ptr<Object_0887AA74>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, holder, 0x4);
};

GT_STRUCT(Object_08AF43D0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF43D0_1, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08B98FB8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B98FB8, 0x8)
    GT_MEMBER(Ptr<Object_08874820_new_holder>, holder, 0x0);
    GT_MEMBER(Ptr<Object_08874820_new_block>, block, 0x4);
};

GT_STRUCT(Object_08909D98, 0x10) {
    GT_STRUCT_BEGIN(Object_08909D98, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<Object_08909D98_block>, f4, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08BACF7C_record, 0xd4) {
    GT_STRUCT_BEGIN(Object_08BACF7C_record, 0xd4)
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u8, fD0, 0xd0);
    GT_MEMBER(u8, fD1, 0xd1);
    GT_MEMBER(u8, fD2, 0xd2);
};

GT_STRUCT(Object_0888619C_halves, 0x6) {
    GT_STRUCT_BEGIN(Object_0888619C_halves, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16[1], f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
};

GT_STRUCT(Object_08B4B114_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4B114_1, 0x40)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, m10, 0x10);
    GT_MEMBER(float, m11, 0x14);
    GT_MEMBER(float, m12, 0x18);
    GT_MEMBER(u32, m13, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
    GT_MEMBER(float, m33, 0x3c);
};

GT_STRUCT(Object_0889A5BC_list, 0xc) {
    GT_STRUCT_BEGIN(Object_0889A5BC_list, 0xc)
    GT_MEMBER(Ptr<Object_08AF5D60_4>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0889AD18, 0x8) {
    GT_STRUCT_BEGIN(Object_0889AD18, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, owner, 0x4);
};

GT_STRUCT(Object_0889966C, 0x8) {
    GT_STRUCT_BEGIN(Object_0889966C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
};

GT_STRUCT(Object_08BACF7C_v1_b20, 0x10) {
    GT_STRUCT_BEGIN(Object_08BACF7C_v1_b20, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BACB08, 0x10) {
    GT_STRUCT_BEGIN(Object_08BACB08, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BACF7C_a1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BACF7C_a1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BACF7C_a3, 0xc) {
    GT_STRUCT_BEGIN(Object_08BACF7C_a3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BACF7C_t0, 0xc) {
    GT_STRUCT_BEGIN(Object_08BACF7C_t0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0889FBA0, 0xac8) {
    GT_STRUCT_BEGIN(Object_0889FBA0, 0xac8)
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(u32, fAB8, 0xab8);
    GT_MEMBER(u32, fAC0, 0xac0);
    GT_MEMBER(u8, fAC4, 0xac4);
    GT_MEMBER(u8, fAC5, 0xac5);
};

GT_STRUCT(Object_088737EC_1074, 0x24) {
    GT_STRUCT_BEGIN(Object_088737EC_1074, 0x24)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08B99268, 0x8) {
    GT_STRUCT_BEGIN(Object_08B99268, 0x8)
    GT_MEMBER(Ptr<Object_08874C04_entry>, entry, 0x0);
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08B0C23C, 0x34) {
    GT_STRUCT_BEGIN(Object_08B0C23C, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B0DC34, 0x130) {
    GT_STRUCT_BEGIN(Object_08B0DC34, 0x130)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x4);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(Object_08B0C23C, file_request, 0xf8);
};

GT_STRUCT(Object_08AC0290_1, 0x150) {
    GT_STRUCT_BEGIN(Object_08AC0290_1, 0x150)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AC0248_1>, stream, 0x8);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(Object_08B0DC34, archive_data, 0x20);
};

GT_STRUCT(Object_08AD0700, 0x398) {
    GT_STRUCT_BEGIN(Object_08AD0700, 0x398)
    GT_MEMBER(Object_08AC0290_1, archive_data, 0x248);
};

GT_STRUCT(Object_08B9A258, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9A258, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD07B8, 0x398) {
    GT_STRUCT_BEGIN(Object_08AD07B8, 0x398)
    GT_MEMBER(Object_08AC0290_1, f248, 0x248);
};

GT_STRUCT(Object_08AD04AC, 0x434) {
    GT_STRUCT_BEGIN(Object_08AD04AC, 0x434)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f215, 0x215);
    GT_MEMBER(u32, f414, 0x414);
    GT_MEMBER(u32, f418, 0x418);
    GT_MEMBER(u32, f41C, 0x41c);
    GT_MEMBER(u32, f420, 0x420);
    GT_MEMBER(u32, f424, 0x424);
    GT_MEMBER(u32, f428, 0x428);
    GT_MEMBER(float, f42C, 0x42c);
    GT_MEMBER(u32, f430, 0x430);
};

GT_STRUCT(Object_08AF4470, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF4470, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF4468, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4468, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF4458, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF4458, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF43EC, 0x38) {
    GT_STRUCT_BEGIN(Object_08AF43EC, 0x38)
    GT_MEMBER(u32, up_x, 0x2c);
    GT_MEMBER(u32, up_y, 0x30);
    GT_MEMBER(u32, up_z, 0x34);
};

GT_STRUCT(Object_08AF43B4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF43B4, 0x20)
    GT_MEMBER(u32, position_x, 0x14);
    GT_MEMBER(u32, position_y, 0x18);
    GT_MEMBER(u32, position_z, 0x1c);
};

GT_STRUCT(Object_08B8ED98, 0x38) {
    GT_STRUCT_BEGIN(Object_08B8ED98, 0x38)
    GT_MEMBER(Ptr<Object_08B8ED98_block>, block, 0x4);
    GT_MEMBER(u32, block_handle, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B9A958, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9A958, 0x1c)
    GT_MEMBER(Ptr<Object_088E884C_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9AB4C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9AB4C, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AC26A4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC26A4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0890E41C_s0, 0x40) {
    GT_STRUCT_BEGIN(Object_0890E41C_s0, 0x40)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Vector4, f20, 0x20);
    GT_MEMBER(Vector4, vector_4, 0x30);
};

GT_STRUCT(Object_0887C8E8, 0x8) {
    GT_STRUCT_BEGIN(Object_0887C8E8, 0x8)
    GT_MEMBER(Ptr<Object_0887C894>, block, 0x0);
    GT_MEMBER(Ptr<Object_0887C894>, f4, 0x4);
};

GT_STRUCT(Object_0887CA00, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CA00, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_0887C8E8, block, 0x4);
};

GT_STRUCT(Object_08B9B6E0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9B6E0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BA3718, 0x8) {
    GT_STRUCT_BEGIN(Object_08BA3718, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A3E4F8_inner, 0x8) {
    GT_STRUCT_BEGIN(Object_08A3E4F8_inner, 0x8)
    GT_MEMBER(Ptr<Object_08A3D710>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C1B6D0>, method_table, 0x4);
};

GT_STRUCT(Object_088854A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088854A8, 0x10)
    GT_MEMBER(Ptr<Object_088854A8_C>, fC, 0xc);
};

GT_STRUCT(Object_08899E34, 0x8) {
    GT_STRUCT_BEGIN(Object_08899E34, 0x8)
    GT_MEMBER(Ptr<Object_088737EC>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BACAE8>, shared_pointer, 0x4);
};

GT_STRUCT(Object_088A8568, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A8568, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088A8AC4_1>, left_value, 0x4);
    GT_MEMBER(Ptr<Object_088A8AC4_1>, right_value, 0x8);
    GT_MEMBER(float, left_weight, 0xc);
    GT_MEMBER(float, right_weight, 0x10);
    GT_MEMBER(u32, secondary_method_table, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088A09DC_small, 0x14) {
    GT_STRUCT_BEGIN(Object_088A09DC_small, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, rest_weight, 0xc);
    GT_MEMBER(float, weight, 0x10);
};

GT_STRUCT(Object_0889FC80, 0xd8) {
    GT_STRUCT_BEGIN(Object_0889FC80, 0xd8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x4);
    GT_MEMBER(Ptr<Object_088A09DC_1>, left_object, 0x8);
    GT_MEMBER(Ptr<Object_088A09DC_1>, right_object, 0xc);
    GT_MEMBER(float, left_weight, 0x10);
    GT_MEMBER(float, right_weight, 0x14);
    GT_MEMBER(Object_088A8568[4], f18, 0x18);
    GT_MEMBER(Object_088A09DC_small[4], f88, 0x88);
};

GT_STRUCT(Object_08AF7FF8_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AF7FF8_1, 0x2c)
    GT_MEMBER(Ptr<Object_088853F0_1>, header, 0x0);
    GT_MEMBER(Ptr<Object_08AF6474_2>, bytecode, 0x4);
    GT_MEMBER(Ptr<float>, float_pool, 0xc);
    GT_MEMBER(Ptr<u8>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08AF92E8_table>, handler_table, 0x14);
    GT_MEMBER(float, height, 0x1c);
    GT_MEMBER(s16, current_frame, 0x20);
    GT_MEMBER(u16, f22, 0x22);
    GT_MEMBER(u32, flags, 0x28);
};

GT_STRUCT(Object_08885790_position, 0xc) {
    GT_STRUCT_BEGIN(Object_08885790_position, 0xc)
    GT_MEMBER(u32, position_y, 0x4);
    GT_MEMBER(u32, position_z, 0x8);
};

GT_STRUCT(Object_08BA7D2C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BA7D2C, 0xc)
    GT_MEMBER(Ptr<Object_08BA76B8>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BA76B8_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08BA7990_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08BA7990_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1C2BC, 0x50) {
    GT_STRUCT_BEGIN(Object_08B1C2BC, 0x50)
    GT_MEMBER(u32, slot_index, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_088877DC_slot_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_slot_v2, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_block>, f0, 0x0);
};

GT_STRUCT(Object_08BA9710, 0xc) {
    GT_STRUCT_BEGIN(Object_08BA9710, 0xc)
    GT_MEMBER(Ptr<Object_08BA8D90>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BA8D90_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08B1BF1C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1BF1C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, accepted_value, 0x8);
};

GT_STRUCT(Object_08BBB988_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB988_entry, 0x4)
    GT_MEMBER(u16, index, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BAAD9C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BAAD9C, 0xc)
    GT_MEMBER(Ptr<Object_08BAA4E0>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BAA4E0_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08B1BE50, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1BE50, 0x8)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08896FB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08896FB8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D0DC4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088D0DC4_slot, 0x4)
    GT_MEMBER(u32, magic, 0x0);
};

GT_STRUCT(Object_088D1858_result, 0x10) {
    GT_STRUCT_BEGIN(Object_088D1858_result, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0888C228_1, 0x1cc) {
    GT_STRUCT_BEGIN(Object_0888C228_1, 0x1cc)
    GT_MEMBER(float, current_position, 0x0);
    GT_MEMBER(float, previous_position, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, limit_position, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, current_lap, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, lap_count, 0x1c);
    GT_MEMBER(float, limit_step, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8, is_flagged, 0x27);
    GT_MEMBER(float, tick_offset, 0x28);
    GT_MEMBER(u32, slot_index, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u8, mode, 0x34);
    GT_MEMBER(u32, extra_input_step, 0x38);
    GT_MEMBER(u8, negative_difference_flag, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(u32, countdown, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u32, passage_state, 0x54);
    GT_MEMBER(u8, current_value, 0x58);
    GT_MEMBER(u8, previous_value, 0x59);
    GT_MEMBER(u8, f5A, 0x5a);
    GT_MEMBER(u8, f5B, 0x5b);
    GT_MEMBER(u32, passing_vehicle_count, 0x5c);
    GT_MEMBER(u32, position, 0x70);
    GT_MEMBER(u32, accumulated_value, 0x74);
    GT_MEMBER(u32, time, 0x78);
    GT_MEMBER(u32, lowest_value, 0x7c);
    GT_MEMBER(u32[16], previous_samples, 0x80);
    GT_MEMBER(u32[16], sample_values, 0xc0);
    GT_MEMBER(u32[16], current_values, 0x100);
    GT_MEMBER(u32, last_row_crossing_time, 0x140);
    GT_MEMBER(u32[16], best_deltas, 0x144);
    GT_MEMBER(Object_088D0DC4_slot[4], crossing_slots, 0x184);
    GT_MEMBER(u32, total_time, 0x194);
    GT_MEMBER(u8, f198, 0x198);
    GT_MEMBER(u8, f199, 0x199);
    GT_MEMBER(Vector4, from_position, 0x19c);
    GT_MEMBER(Vector4, target_position, 0x1ac);
    GT_MEMBER(Object_088D1858_result, f1BC, 0x1bc);
};

GT_STRUCT(Object_0888F3CC, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F3CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888F53C, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F53C, 0x8)
    GT_MEMBER(Ptr<Object_0888F53C_1>, header, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08890788_table_compact, 0x8) {
    GT_STRUCT_BEGIN(Object_08890788_table_compact, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088A6F74, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6F74, 0x4)
    GT_MEMBER(Ptr<Object_088A6DEC>, car_parameter, 0x0);
};

GT_STRUCT(Object_088D53FC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D53FC, 0x4)
    GT_MEMBER(Ptr<Object_088D53FC_source>, source, 0x0);
};

GT_STRUCT(Object_088A34BC_member_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088A34BC_member_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, member, 0x4);
};

GT_STRUCT(Object_08B34584, 0x28) {
    GT_STRUCT_BEGIN(Object_08B34584, 0x28)
    GT_MEMBER(u32, owner, 0x20);
    GT_MEMBER(u32, recursion_count, 0x24);
};

GT_STRUCT(Object_08B1C920, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1C920, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u8>, cursor, 0x4);
    GT_MEMBER(u8, current_byte, 0x8);
    GT_MEMBER(u32, bit_count, 0xc);
};

GT_STRUCT(Object_0892B440, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B440, 0x8)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_088970D4, 0x4) {
    GT_STRUCT_BEGIN(Object_088970D4, 0x4)
    GT_MEMBER(Ptr<Object_088970D4_0>, f0, 0x0);
};

GT_STRUCT(Object_088F9420_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088F9420_1, 0x0)
};

GT_STRUCT(Object_088FED3C_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_088FED3C_holder, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, current, 0x4);
};

GT_STRUCT(Object_08BAEF98, 0x4) {
    GT_STRUCT_BEGIN(Object_08BAEF98, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088FF228_target, 0x8) {
    GT_STRUCT_BEGIN(Object_088FF228_target, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BAEF98, f4, 0x4);
};

GT_STRUCT(Object_088FF228_target_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_088FF228_target_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BAEF98, f4, 0x4);
};

GT_STRUCT(Object_08898918_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08898918_1, 0x48)
    GT_MEMBER(Ptr<Object_08903350>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900DE8>, f4, 0x4);
    GT_MEMBER(Object_088FED3C_holder[2], shared_buffer_holders, 0x10);
    GT_MEMBER(Ptr<Object_088FE3A4_owner>, owner, 0x20);
    GT_MEMBER(Object_088FF228_target, resource_table, 0x28);
    GT_MEMBER(Object_088FF228_target_v2, second_resource_table, 0x34);
    GT_MEMBER(Ptr<Object_08900058>, f3C, 0x3c);
    GT_MEMBER(u32, last, 0x40);
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_088F93EC_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088F93EC_1, 0x0)
};

GT_STRUCT(Object_088FE5B4_entry, 0x60) {
    GT_STRUCT_BEGIN(Object_088FE5B4_entry, 0x60)
    GT_MEMBER(s16, index, 0x2c);
};

GT_STRUCT(Object_08899D84_3C, 0x18) {
    GT_STRUCT_BEGIN(Object_08899D84_3C, 0x18)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08899D84_A8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08899D84_A8, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088AA230_block, 0xad8) {
    GT_STRUCT_BEGIN(Object_088AA230_block, 0xad8)
    GT_MEMBER(Object_0888233C_1, matrix, 0x0);
};

GT_STRUCT(Object_08899D84, 0xc68) {
    GT_STRUCT_BEGIN(Object_08899D84, 0xc68)
    GT_MEMBER(Ptr<Object_08899D84_0>, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x4);
    GT_MEMBER(Ptr<Object_088A3654>, inner_object, 0x8);
    GT_MEMBER(Ptr<Car>, car, 0xc);
    GT_MEMBER(Ptr<Object_088A5928>, car_parameters, 0x10);
    GT_MEMBER(u8[4], f14, 0x14);
    GT_MEMBER(u8, is_active, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float[1], f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, active_value, 0x30);
    GT_MEMBER(float, blend_value, 0x34);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(Object_08899D84_3C[4], particle_effects, 0x3c);
    GT_MEMBER(u8, spawn_flag, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(Object_08899D84_A8[4], fA8, 0xa8);
    GT_MEMBER(Object_08B4B114_1, transform, 0x150);
    GT_MEMBER(Object_088AA230_block, f190, 0x190);
};

GT_STRUCT(Object_08BAC46C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BAC46C, 0xc)
    GT_MEMBER(Ptr<Object_08BAC354_1>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BAC354_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08AF6474_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF6474_2, 0x18)
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(float, z, 0xc);
    GT_MEMBER(u32, optional_index, 0x10);
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_088AA774_block, 0x4) {
    GT_STRUCT_BEGIN(Object_088AA774_block, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088AA774_base_E0, 0x10) {
    GT_STRUCT_BEGIN(Object_088AA774_base_E0, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088AA774_base, 0x200) {
    GT_STRUCT_BEGIN(Object_088AA774_base, 0x200)
    GT_MEMBER(Vector4[14], f0, 0x0);
    GT_MEMBER(Object_088AA774_base_E0[12], fE0, 0xe0);
    GT_MEMBER(float, f1A0, 0x1a0);
    GT_MEMBER(float, f1A4, 0x1a4);
    GT_MEMBER(float, f1A8, 0x1a8);
    GT_MEMBER(float, f1AC, 0x1ac);
    GT_MEMBER(float, f1B0, 0x1b0);
    GT_MEMBER(float, f1B4, 0x1b4);
    GT_MEMBER(float, f1B8, 0x1b8);
    GT_MEMBER(float, f1BC, 0x1bc);
    GT_MEMBER(u8[56], f1C0, 0x1c0);
    GT_MEMBER(u32, f1F8, 0x1f8);
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_0889C2C0_5, 0x4) {
    GT_STRUCT_BEGIN(Object_0889C2C0_5, 0x4)
    GT_MEMBER(Ptr<Object_0890A188_user>, user, 0x0);
};

GT_STRUCT(Object_0891126C, 0x8) {
    GT_STRUCT_BEGIN(Object_0891126C, 0x8)
    GT_MEMBER(Ptr<Object_08911594_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08911780, 0x4) {
    GT_STRUCT_BEGIN(Object_08911780, 0x4)
    GT_MEMBER(Ptr<Object_08911130>, records, 0x0);
};

GT_STRUCT(Object_08B1BE30, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1BE30, 0x10)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, first_index, 0x8);
    GT_MEMBER(u32, second_index, 0xc);
};

GT_STRUCT(Object_089592BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089592BC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089592BC_4, 0x4) {
    GT_STRUCT_BEGIN(Object_089592BC_4, 0x4)
    GT_MEMBER(u32, record_count, 0x0);
};

GT_STRUCT(Object_088D176C_address_store, 0x4) {
    GT_STRUCT_BEGIN(Object_088D176C_address_store, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A6C80_to, 0x180) {
    GT_STRUCT_BEGIN(Object_088A6C80_to, 0x180)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8[4], f4, 0x4);
    GT_MEMBER(u32[8], f8, 0x8);
};

GT_STRUCT(Object_0892C9F0, 0x180) {
    GT_STRUCT_BEGIN(Object_0892C9F0, 0x180)
    GT_MEMBER(Object_088A6C80_to[1], primary_record, 0x0);
};

GT_STRUCT(Object_0892F0A8_1, 0x180) {
    GT_STRUCT_BEGIN(Object_0892F0A8_1, 0x180)
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
};

GT_STRUCT(Object_0896108C, 0x10) {
    GT_STRUCT_BEGIN(Object_0896108C, 0x10)
    GT_MEMBER(Ptr<Object_088A7F1C_holder>, items, 0x0);
    GT_MEMBER(u32, capacity, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B05370_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B05370_0, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08B05370_pair, 0x2) {
    GT_STRUCT_BEGIN(Object_08B05370_pair, 0x2)
    GT_MEMBER(u8, first_index, 0x0);
    GT_MEMBER(u8, second_index, 0x1);
};

GT_STRUCT(Object_08B05370, 0x200) {
    GT_STRUCT_BEGIN(Object_08B05370, 0x200)
    GT_MEMBER(Object_08B05370_0[28], f0, 0x0);
    GT_MEMBER(Object_08B05370_pair, pairs, 0x1c0);
    GT_MEMBER(u32, flags, 0x1fc);
};

GT_STRUCT(Object_08AD2174_point, 0x50) {
    GT_STRUCT_BEGIN(Object_08AD2174_point, 0x50)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B4BA68_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B4BA68_1, 0xc)
    GT_MEMBER(Vector3, vector, 0x0);
};

GT_STRUCT(Object_08AD1040, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD1040, 0x7c)
    GT_MEMBER(Vector3, f40, 0x40);
    GT_MEMBER(Object_08B4BA68_1, f4C, 0x4c);
    GT_MEMBER(Object_08B4BA68_1, f58, 0x58);
    GT_MEMBER(u32[3], f64, 0x64);
    GT_MEMBER(float, factor, 0x70);
    GT_MEMBER(float, spatial_factor, 0x74);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, pending, 0x79);
};

GT_STRUCT(Object_08AD11C4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AD11C4, 0x1c)
    GT_MEMBER(u32, root_bits, 0x0);
    GT_MEMBER(float, level, 0x4);
    GT_MEMBER(float, limit, 0x18);
};

GT_STRUCT(Object_08AD272C_sync, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD272C_sync, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AD272C_listener>, listener, 0x4);
};

GT_STRUCT(Object_08C3DAA0, 0x3d9a) {
    GT_STRUCT_BEGIN(Object_08C3DAA0, 0x3d9a)
    GT_MEMBER(u16, f3D98, 0x3d98);
};

GT_STRUCT(Object_08AD1518, 0x4040) {
    GT_STRUCT_BEGIN(Object_08AD1518, 0x4040)
    GT_MEMBER(Object_08AD2174_point[3], points, 0xc0);
    GT_MEMBER(u32, point_index, 0x1c0);
    GT_MEMBER(Object_08AD1040, state_block, 0x1d0);
    GT_MEMBER(float, scale, 0x254);
    GT_MEMBER(float, factor, 0x258);
    GT_MEMBER(float, weight, 0x25c);
    GT_MEMBER(float, f260, 0x260);
    GT_MEMBER(float, f264, 0x264);
    GT_MEMBER(float, root, 0x26c);
    GT_MEMBER(u8, f278, 0x278);
    GT_MEMBER(u8, f279, 0x279);
    GT_MEMBER(u8, f27A, 0x27a);
    GT_MEMBER(Object_08AD11C4, state, 0x27c);
    GT_MEMBER(Object_08AD272C_sync, sync, 0x29c);
    GT_MEMBER(Object_08C3DAA0, pool, 0x2a4);
};

GT_STRUCT(Object_08B2C2E0, 0x60) {
    GT_STRUCT_BEGIN(Object_08B2C2E0, 0x60)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, first_free_block, 0x4);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, fC, 0xc);
    GT_MEMBER(u32[16], free_lists, 0x10);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, boundary_block, 0x50);
    GT_MEMBER(u32, min_block_size, 0x54);
    GT_MEMBER(Object_08B2C2C8, lock, 0x58);
};

GT_STRUCT(Object_088AEFD4, 0x8) {
    GT_STRUCT_BEGIN(Object_088AEFD4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08898918_1>, f4, 0x4);
};

GT_STRUCT(Object_088AF0B0, 0x8) {
    GT_STRUCT_BEGIN(Object_088AF0B0, 0x8)
    GT_MEMBER(Ptr<Object_088AF0B0_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B0818_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0818_2, 0x8)
    GT_MEMBER(Ptr<Object_08A5D460>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088AFB3C_next>, control, 0x4);
};

GT_STRUCT(Object_088B0AA0, 0x24) {
    GT_STRUCT_BEGIN(Object_088B0AA0, 0x24)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0AA0>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BD8780_from, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD8780_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08909FC8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08909FC8_1, 0x8)
    GT_MEMBER(Ptr<Object_08909FC8>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, f4, 0x4);
};

GT_STRUCT(Object_0890F1C0_address, 0x4) {
    GT_STRUCT_BEGIN(Object_0890F1C0_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BAED18_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BAED18_result, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BAED18_result>, next, 0x8);
    GT_MEMBER(Ptr<Object_08BAED18_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_088B0638_counted>, counted_value, 0x18);
};

GT_STRUCT(Object_08BAED18, 0x20) {
    GT_STRUCT_BEGIN(Object_08BAED18, 0x20)
    GT_MEMBER(Object_08BAED18_result, end, 0x4);
};

GT_STRUCT(Object_08BB0C58_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB0C58_1, 0x8)
    GT_MEMBER(Ptr<Object_088B4398>, elements, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_088BA534_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088BA534_1, 0xc)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f6, 0x6);
};

GT_STRUCT(Object_088BC9A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088BC9A8, 0x10)
    GT_MEMBER(Ptr<CarRecord>, car_record, 0x0);
    GT_MEMBER(Ptr<Object_088BC31C_scale_object>, scale_object, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, data_table, 0x8);
    GT_MEMBER(u32, index, 0xc);
};

GT_STRUCT(Object_088C37C0, 0x30) {
    GT_STRUCT_BEGIN(Object_088C37C0, 0x30)
    GT_MEMBER(Ptr<Object_088B5670_1>, rail, 0x1c);
    GT_MEMBER(Ptr<Object_088C37C0_q>, tracking_state, 0x24);
    GT_MEMBER(Ptr<Object_088B5D30>, last_object, 0x28);
    GT_MEMBER(Ptr<Object_088B5534>, source_object, 0x2c);
};

GT_STRUCT(Object_088B6600_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6600_result, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B66E8_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088B66E8_result, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B67DC_2, 0x48) {
    GT_STRUCT_BEGIN(Object_088B67DC_2, 0x48)
    GT_MEMBER(Object_088B66E8_result[8], vertices, 0x0);
    GT_MEMBER(u32, count, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_088B5DA4, 0x19c) {
    GT_STRUCT_BEGIN(Object_088B5DA4, 0x19c)
    GT_MEMBER(float, col0_x, 0x0);
    GT_MEMBER(float, col0_y, 0x8);
    GT_MEMBER(float, col1_x, 0x10);
    GT_MEMBER(float, col1_y, 0x18);
    GT_MEMBER(float, col2_x, 0x20);
    GT_MEMBER(float, col2_y, 0x28);
    GT_MEMBER(float, col3_x, 0x30);
    GT_MEMBER(float, col3_y, 0x38);
    GT_MEMBER(float, right_x, 0x40);
    GT_MEMBER(float, right_z, 0x44);
    GT_MEMBER(float, right_y, 0x48);
    GT_MEMBER(float, up_x, 0x50);
    GT_MEMBER(float, up_z, 0x54);
    GT_MEMBER(float, up_y, 0x58);
    GT_MEMBER(float, back_x, 0x60);
    GT_MEMBER(float, back_z, 0x64);
    GT_MEMBER(float, back_y, 0x68);
    GT_MEMBER(float, origin_x, 0x70);
    GT_MEMBER(float, origin_y, 0x78);
    GT_MEMBER(float, high_bound, 0x80);
    GT_MEMBER(float, low_bound, 0x84);
    GT_MEMBER(Object_088B6600_result, f88, 0x88);
    GT_MEMBER(Object_088B6600_result, f90, 0x90);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(Object_088B67DC_2[3], polygon_records, 0xa4);
    GT_MEMBER(u32[3], f17C, 0x17c);
    GT_MEMBER(u32, record_count, 0x188);
    GT_MEMBER(u32, state, 0x18c);
    GT_MEMBER(float, f190, 0x190);
    GT_MEMBER(float, f194, 0x194);
    GT_MEMBER(u32, f198, 0x198);
};

GT_STRUCT(Object_088C12B0_wheel0, 0x118) {
    GT_STRUCT_BEGIN(Object_088C12B0_wheel0, 0x118)
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u8, fED, 0xed);
};

GT_STRUCT(Object_088C22C8_record, 0x118) {
    GT_STRUCT_BEGIN(Object_088C22C8_record, 0x118)
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_088C7948_8E4, 0x18) {
    GT_STRUCT_BEGIN(Object_088C7948_8E4, 0x18)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08BAB554_first, 0x50) {
    GT_STRUCT_BEGIN(Object_08BAB554_first, 0x50)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08BBB6F8, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBB6F8, 0xc)
    GT_MEMBER(Ptr<Object_08BBB6E8>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BBB6E8>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08BBB908, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBB908, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_088D04F0, 0x8) {
    GT_STRUCT_BEGIN(Object_088D04F0, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, extra_value, 0x4);
};

GT_STRUCT(Object_088D04FC, 0x8) {
    GT_STRUCT_BEGIN(Object_088D04FC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088D0514, 0xa0) {
    GT_STRUCT_BEGIN(Object_088D0514, 0xa0)
    GT_MEMBER(u32[16], f0, 0x0);
    GT_MEMBER(u32[16], f40, 0x40);
    GT_MEMBER(Object_088D04FC, maximum_record, 0x80);
    GT_MEMBER(Object_088D04FC, second_maximum_record, 0x88);
    GT_MEMBER(Object_088D04F0, f98, 0x98);
};

GT_STRUCT(Object_088D08B0, 0x25) {
    GT_STRUCT_BEGIN(Object_088D08B0, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_088D0918, 0x27) {
    GT_STRUCT_BEGIN(Object_088D0918, 0x27)
    GT_MEMBER(u8, f26, 0x26);
};

GT_STRUCT(Object_088D2D10_1, 0x38) {
    GT_STRUCT_BEGIN(Object_088D2D10_1, 0x38)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, normal_x, 0x1c);
    GT_MEMBER(float, normal_y, 0x20);
    GT_MEMBER(float, normal_z, 0x24);
    GT_MEMBER(float, plane_offset, 0x28);
    GT_MEMBER(float, hit_t, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088FE3C0_3, 0xc) {
    GT_STRUCT_BEGIN(Object_088FE3C0_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, heading, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D4768_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088D4768_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D4768_1, 0x28) {
    GT_STRUCT_BEGIN(Object_088D4768_1, 0x28)
    GT_MEMBER(Object_088D4768_1_0[2], f0, 0x0);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088EF554, 0x93) {
    GT_STRUCT_BEGIN(Object_088EF554, 0x93)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u8, f64, 0x64);
    GT_MEMBER(u8, f65, 0x65);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u8, f69, 0x69);
    GT_MEMBER(u8, f6A, 0x6a);
    GT_MEMBER(u8, f6B, 0x6b);
    GT_MEMBER(u8, f6C, 0x6c);
    GT_MEMBER(u8, f6D, 0x6d);
    GT_MEMBER(u8, f72, 0x72);
    GT_MEMBER(u8, f73, 0x73);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f79, 0x79);
    GT_MEMBER(u8, f7A, 0x7a);
    GT_MEMBER(u8, f7B, 0x7b);
    GT_MEMBER(u8, f7E, 0x7e);
    GT_MEMBER(u8, f7F, 0x7f);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u8, f92, 0x92);
};

GT_STRUCT(Object_088EF470, 0x93) {
    GT_STRUCT_BEGIN(Object_088EF470, 0x93)
    GT_MEMBER(u8, f92, 0x92);
};

GT_STRUCT(Object_088EF448, 0x93) {
    GT_STRUCT_BEGIN(Object_088EF448, 0x93)
    GT_MEMBER(u8, f92, 0x92);
};

GT_STRUCT(Object_088E70B0, 0x10) {
    GT_STRUCT_BEGIN(Object_088E70B0, 0x10)
    GT_MEMBER(u32, index, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, owner, 0x8);
    GT_MEMBER(Ptr<Object_088DB5CC_1>, extra, 0xc);
};

GT_STRUCT(Object_088E7E94, 0x2f8) {
    GT_STRUCT_BEGIN(Object_088E7E94, 0x2f8)
    GT_MEMBER(u32, slot_id, 0x0);
    GT_MEMBER(u32, entry_type, 0x4);
    GT_MEMBER(u32, mode, 0x8);
    GT_MEMBER(Ptr<Object_088A3710>, linked_object, 0xc);
    GT_MEMBER(u8, is_loaded, 0x10);
    GT_MEMBER(u8, busy_flag, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, first_ready_flag, 0x14);
    GT_MEMBER(u8, second_ready_flag, 0x15);
    GT_MEMBER(u8, second_shown_state, 0x16);
    GT_MEMBER(u8, first_shown_state, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u32, is_player, 0x1c);
    GT_MEMBER(s16, f20, 0x20);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u32, linked_entry_id, 0x24);
    GT_MEMBER(u32, linked_value, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_0888C228_1, track_progress, 0x30);
    GT_MEMBER(u32, f1FC, 0x1fc);
    GT_MEMBER(Object_088D0514, max_records, 0x200);
    GT_MEMBER(s8, value_b, 0x2a0);
    GT_MEMBER(s8, value_a, 0x2a1);
    GT_MEMBER(u8, mode_flag, 0x2a2);
    GT_MEMBER(u32[3], counts, 0x2a4);
    GT_MEMBER(Ptr<Object_088E7E94_2B0>, f2B0, 0x2b0);
    GT_MEMBER(u8, pending_flag, 0x2b4);
    GT_MEMBER(u8, live_state, 0x2b5);
    GT_MEMBER(u8, effective_flag, 0x2b7);
    GT_MEMBER(u32, mirrored_index, 0x2b8);
    GT_MEMBER(u32, f2BC, 0x2bc);
    GT_MEMBER(u32, f2C0, 0x2c0);
    GT_MEMBER(u32, state, 0x2c4);
    GT_MEMBER(u32, f2C8, 0x2c8);
    GT_MEMBER(u32, timestamp_low, 0x2d0);
    GT_MEMBER(u32, timestamp_high, 0x2d4);
    GT_MEMBER(u32, stamp_low, 0x2d8);
    GT_MEMBER(u32, stamp_high, 0x2dc);
    GT_MEMBER(u32, mirrored_word, 0x2e0);
    GT_MEMBER(Ptr<Object_088DB990>, attached_vector, 0x2e4);
    GT_MEMBER(Object_088E70B0, f2E8, 0x2e8);
};

GT_STRUCT(Object_088F024C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088F024C_1, 0x1c)
    GT_MEMBER(Ptr<Object_08865F04_2>, vehicle, 0x0);
    GT_MEMBER(u32, watcher, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BB8758_result>, table, 0x10);
    GT_MEMBER(Ptr<Object_088EF814>, part, 0x14);
    GT_MEMBER(Ptr<Object_088DB5CC_1>, f18, 0x18);
};

GT_STRUCT(Object_08BB8758_result_24, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB8758_result_24, 0x8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08BB8758_result, 0x6c) {
    GT_STRUCT_BEGIN(Object_08BB8758_result, 0x6c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_08BB8758_result_24[8], entries, 0x24);
    GT_MEMBER(u8, remaining_count, 0x6b);
};

GT_STRUCT(Object_088EF814, 0x2) {
    GT_STRUCT_BEGIN(Object_088EF814, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8F680, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F680, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8F680_4>, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC1048_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC1048_cursor, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1ED60, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1ED60, 0x4)
    GT_MEMBER(u32, random_state, 0x0);
};

GT_STRUCT(Object_08BBBC8C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBBC8C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FA08C_first, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA08C_first, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088FA08C_second, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA08C_second, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08905000_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08905000_2, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08902C00_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08902C00_2, 0xc)
    GT_MEMBER(Object_08905000_2, point, 0x0);
};

GT_STRUCT(Object_088FB578, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB578, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08961374, 0x4) {
    GT_STRUCT_BEGIN(Object_08961374, 0x4)
    GT_MEMBER(Ptr<Object_08BDFFD0_1>, head, 0x0);
};

GT_STRUCT(Object_08961310, 0xc) {
    GT_STRUCT_BEGIN(Object_08961310, 0xc)
    GT_MEMBER(Ptr<Object_08961310>, next, 0x0);
    GT_MEMBER(Ptr<Object_08961310>, prev, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890640C, 0x4) {
    GT_STRUCT_BEGIN(Object_0890640C, 0x4)
    GT_MEMBER(Ptr<Object_0890640C_0>, f0, 0x0);
};

GT_STRUCT(Object_08906378, 0x4) {
    GT_STRUCT_BEGIN(Object_08906378, 0x4)
    GT_MEMBER(Ptr<Object_0890638C_object>, f0, 0x0);
};

GT_STRUCT(Object_089064D8, 0x4) {
    GT_STRUCT_BEGIN(Object_089064D8, 0x4)
    GT_MEMBER(Ptr<Object_089064D8_base>, f0, 0x0);
};

GT_STRUCT(Object_089064D8_4, 0x0) {
    GT_STRUCT_BEGIN(Object_089064D8_4, 0x0)
};

GT_STRUCT(Object_089000BC, 0x4a8) {
    GT_STRUCT_BEGIN(Object_089000BC, 0x4a8)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32[4], f3EC, 0x3ec);
    GT_MEMBER(float, f3FC, 0x3fc);
    GT_MEMBER(float, f400, 0x400);
    GT_MEMBER(float, f404, 0x404);
    GT_MEMBER(float, f408, 0x408);
    GT_MEMBER(float, f40C, 0x40c);
    GT_MEMBER(float, f410, 0x410);
    GT_MEMBER(float, f414, 0x414);
    GT_MEMBER(float, f418, 0x418);
    GT_MEMBER(float, f41C, 0x41c);
    GT_MEMBER(float, f420, 0x420);
    GT_MEMBER(u32[3], f424, 0x424);
    GT_MEMBER(float, f430, 0x430);
    GT_MEMBER(float, f434, 0x434);
    GT_MEMBER(float, f49C, 0x49c);
    GT_MEMBER(float, f4A0, 0x4a0);
    GT_MEMBER(float, f4A4, 0x4a4);
};

GT_STRUCT(Object_089000CC, 0x4bc) {
    GT_STRUCT_BEGIN(Object_089000CC, 0x4bc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x4);
    GT_MEMBER(u32, third_method_table, 0x8);
    GT_MEMBER(Object_089000BC, fog_control, 0xc);
    GT_MEMBER(u8, fog_mode, 0x4b4);
    GT_MEMBER(u32, cached_value, 0x4b8);
};

GT_STRUCT(Object_08910FA0, 0x8) {
    GT_STRUCT_BEGIN(Object_08910FA0, 0x8)
    GT_MEMBER(Ptr<Object_08910EE0>, created_object, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD2A58, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD2A58, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C40364_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C40364_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C402FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C402FC_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF7684>, array, 0x0);
};

GT_STRUCT(Object_08C4022C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4022C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4015C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4015C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BC09EC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC09EC, 0xc)
    GT_MEMBER(Ptr<Object_08BC08E4>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BC08E4_1>, f4, 0x4);
    GT_MEMBER(u32, end_of_storage, 0x8);
};

GT_STRUCT(Object_08BD2BD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2BD8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2C20, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2C20, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2D24, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2D24, 0x4)
    GT_MEMBER(u32, table_pointer, 0x0);
};

GT_STRUCT(Object_08BD2C38, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2C38, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0890673C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0890673C_1, 0x8)
    GT_MEMBER(Ptr<Object_0890673C_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD31AC, 0x28) {
    GT_STRUCT_BEGIN(Object_08BD31AC, 0x28)
    GT_MEMBER(Ptr<Object_08BD31AC_answer>, answer, 0x4);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BD31C0, 0x18) {
    GT_STRUCT_BEGIN(Object_08BD31C0, 0x18)
    GT_MEMBER(Ptr<Object_08BD31AC_answer>, answer, 0x4);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BD5B0C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5B0C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD5AF4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5AF4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD5B3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5B3C_1, 0x4)
    GT_MEMBER(Ptr<Object_08BD5B54_1>, array, 0x0);
};

GT_STRUCT(Object_08BD5BEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5BEC_1, 0x4)
    GT_MEMBER(Ptr<Object_08908EF0>, first_entry, 0x0);
};

GT_STRUCT(Object_08BD5B24_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5B24_1, 0x4)
    GT_MEMBER(Ptr<Object_08908F00>, entries, 0x0);
};

GT_STRUCT(Object_089099A0, 0x14) {
    GT_STRUCT_BEGIN(Object_089099A0, 0x14)
    GT_MEMBER(Ptr<Object_08909B60>, child, 0x0);
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(float, z, 0xc);
    GT_MEMBER(Ptr<u16>, table, 0x10);
};

GT_STRUCT(Object_0890A78C_fields, 0x10) {
    GT_STRUCT_BEGIN(Object_0890A78C_fields, 0x10)
    GT_MEMBER(Ptr<Object_088737EC_result>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08873ADC_node>, first_counted, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08873ADC_node>, second_counted, 0xc);
};

GT_STRUCT(Object_0890AD68, 0xc) {
    GT_STRUCT_BEGIN(Object_0890AD68, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, handle, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890AD68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0890AD68_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0890B014, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B014, 0x4)
    GT_MEMBER(Ptr<Object_0890B014_word_address>, word_address, 0x0);
};

GT_STRUCT(Object_0890F664_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0890F664_1, 0x4)
    GT_MEMBER(Ptr<Object_08AD1518>, f0, 0x0);
};

GT_STRUCT(Object_08AB8B80, 0x10) {
    GT_STRUCT_BEGIN(Object_08AB8B80, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0890F878, 0xa8) {
    GT_STRUCT_BEGIN(Object_0890F878, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AB8B80, f8, 0x8);
    GT_MEMBER(Object_08AB8B80, f18, 0x18);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_089101F0_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_089101F0_cursor, 0x8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_089109A0, 0x4c) {
    GT_STRUCT_BEGIN(Object_089109A0, 0x4c)
    GT_MEMBER(Ptr<Vector4>, table, 0x40);
    GT_MEMBER(s8, count, 0x44);
    GT_MEMBER(s8, mode, 0x46);
    GT_MEMBER(s8, below, 0x47);
    GT_MEMBER(u8, weight_index, 0x48);
    GT_MEMBER(u8, f49, 0x49);
};

GT_STRUCT(Object_08910C7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08910C7C, 0x4)
    GT_MEMBER(Ptr<Object_08910B8C>, attach_state, 0x0);
};

GT_STRUCT(Object_08AB91D8, 0x24) {
    GT_STRUCT_BEGIN(Object_08AB91D8, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, handler, 0x1c);
    GT_MEMBER(u32, handler_arg, 0x20);
};

GT_STRUCT(Object_08911ED8_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08911ED8_2, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A24D04>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08914268_key, 0x8) {
    GT_STRUCT_BEGIN(Object_08914268_key, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08915E94_10, 0x10) {
    GT_STRUCT_BEGIN(Object_08915E94_10, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_089264E8, 0x30) {
    GT_STRUCT_BEGIN(Object_089264E8, 0x30)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, rate, 0xc);
    GT_MEMBER(u32, counter, 0x2c);
};

GT_STRUCT(Object_08926514, 0x5c) {
    GT_STRUCT_BEGIN(Object_08926514, 0x5c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, heading, 0x4);
    GT_MEMBER(float, old_angle, 0x8);
    GT_MEMBER(float, turn_rate, 0xc);
    GT_MEMBER(float, saved_angle, 0x10);
    GT_MEMBER(Object_089264E8, extra_value, 0x2c);
};

GT_STRUCT(Object_08926398, 0x2c) {
    GT_STRUCT_BEGIN(Object_08926398, 0x2c)
    GT_MEMBER(Ptr<Object_08926398_0>, method_table, 0x0);
    GT_MEMBER(float, target, 0x4);
    GT_MEMBER(float, current_value, 0x8);
    GT_MEMBER(float, rate, 0xc);
    GT_MEMBER(u32, current_bits, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, limit, 0x20);
    GT_MEMBER(float, high_limit, 0x24);
    GT_MEMBER(float, low_limit, 0x28);
};

GT_STRUCT(Object_08926784, 0x14) {
    GT_STRUCT_BEGIN(Object_08926784, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, heading, 0x4);
    GT_MEMBER(float, previous_heading, 0x8);
    GT_MEMBER(float, turn, 0xc);
    GT_MEMBER(float, saved_heading, 0x10);
};

GT_STRUCT(Object_08BDCDC4_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDCDC4_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08925A90, 0x3c) {
    GT_STRUCT_BEGIN(Object_08925A90, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08865F04_1>, record_table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, record_index, 0xc);
    GT_MEMBER(u32, state_flags, 0x10);
    GT_MEMBER(u32, previous_state_flags, 0x14);
    GT_MEMBER(u32, added_state_flags, 0x18);
    GT_MEMBER(float, seconds, 0x1c);
    GT_MEMBER(float, thirds, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, mask, 0x28);
    GT_MEMBER(u32, filtered_value, 0x2c);
    GT_MEMBER(u32, second_state_flags, 0x30);
    GT_MEMBER(u32, second_previous_state_flags, 0x34);
    GT_MEMBER(u32, second_added_state_flags, 0x38);
};

GT_STRUCT(Object_08926AB8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08926AB8_1, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08928880_1, 0x8c) {
    GT_STRUCT_BEGIN(Object_08928880_1, 0x8c)
    GT_MEMBER(Object_08926AB8_1, vector, 0x5c);
    GT_MEMBER(u32, flags, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, lookup_result, 0x78);
    GT_MEMBER(float, divided_value, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08928E24_t2, 0xc) {
    GT_STRUCT_BEGIN(Object_08928E24_t2, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08928E24_a1, 0xc) {
    GT_STRUCT_BEGIN(Object_08928E24_a1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, method_table, 0x4);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
};

GT_STRUCT(Object_08928E24_a3, 0xc) {
    GT_STRUCT_BEGIN(Object_08928E24_a3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08928E24_a1>, f4, 0x4);
    GT_MEMBER(u32, second_record, 0x8);
};

GT_STRUCT(Object_08927148_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08927148_1, 0x10)
    GT_MEMBER(Ptr<Object_089274C8_record>, records, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, current_index, 0x8);
    GT_MEMBER(u32, next_index, 0xc);
};

GT_STRUCT(Object_08B215B8_2, 0x6) {
    GT_STRUCT_BEGIN(Object_08B215B8_2, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(s16[1], f4, 0x4);
};

GT_STRUCT(Object_08B242AC, 0x134) {
    GT_STRUCT_BEGIN(Object_08B242AC, 0x134)
    GT_MEMBER(u32, write_index, 0x4);
    GT_MEMBER(u32, read_index, 0x8);
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, stride, 0x14);
    GT_MEMBER(u32, capacity, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_08ACD404_1, waiter, 0x44);
};

GT_STRUCT(Object_08941978_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08941978_1, 0x18)
    GT_MEMBER(u8, difference_scale, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, count, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, damper_coefficient, 0xd);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(s16, f10, 0x10);
    GT_MEMBER(s16, first_angle, 0x12);
    GT_MEMBER(s16, high, 0x14);
    GT_MEMBER(s16, second_angle, 0x16);
};

GT_STRUCT(Object_08957478_first_copy_tables, 0xc) {
    GT_STRUCT_BEGIN(Object_08957478_first_copy_tables, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_08941D74_1, 0xc0) {
    GT_STRUCT_BEGIN(Object_08941D74_1, 0xc0)
    GT_MEMBER(u8, limit, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, angle, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, count_fourth, 0x8);
    GT_MEMBER(u8, count_first, 0x9);
    GT_MEMBER(u8, count_second, 0xa);
    GT_MEMBER(u8, count_sixth, 0xb);
    GT_MEMBER(u8, count_fifth, 0xc);
    GT_MEMBER(u8, count_third, 0xf);
    GT_MEMBER(u8[8], f10, 0x10);
    GT_MEMBER(u8[8], f18, 0x18);
    GT_MEMBER(u8[8], f20, 0x20);
    GT_MEMBER(u8[8], f28, 0x28);
    GT_MEMBER(u8[8], f30, 0x30);
    GT_MEMBER(u8[8], f38, 0x38);
    GT_MEMBER(u8[8], f40, 0x40);
    GT_MEMBER(u8[8], header, 0x48);
    GT_MEMBER(u8[6], f50, 0x50);
    GT_MEMBER(u8[6], f56, 0x56);
    GT_MEMBER(u8[4], f5C, 0x5c);
    GT_MEMBER(u8[4], f60, 0x60);
    GT_MEMBER(u8[32], f64, 0x64);
    GT_MEMBER(u8[8], f94, 0x94);
    GT_MEMBER(u8[1], f9C, 0x9c);
};

GT_STRUCT(Object_08948D04_1, 0xa4) {
    GT_STRUCT_BEGIN(Object_08948D04_1, 0xa4)
    GT_MEMBER(float, base_time, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u16, first_half, 0x8);
    GT_MEMBER(u16, second_half, 0xa);
    GT_MEMBER(u16, limit, 0xc);
    GT_MEMBER(u16[25], kept_values, 0xe);
    GT_MEMBER(float[24], f40, 0x40);
    GT_MEMBER(float[1], fA0, 0xa0);
};

GT_STRUCT(Object_089511BC_2, 0x58) {
    GT_STRUCT_BEGIN(Object_089511BC_2, 0x58)
    GT_MEMBER(u32, gear_count, 0x0);
    GT_MEMBER(u16[10], limit_bits, 0x4);
    GT_MEMBER(u16[10], gear_ratios, 0x18);
    GT_MEMBER(float[10], scaled_ratios, 0x2c);
    GT_MEMBER(float[1], converted_ratios, 0x54);
};

GT_STRUCT(Object_08940BF8_entry, 0x24) {
    GT_STRUCT_BEGIN(Object_08940BF8_entry, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
};

GT_STRUCT(Object_0895FA54, 0x298) {
    GT_STRUCT_BEGIN(Object_0895FA54, 0x298)
    GT_MEMBER(Object_0894161C, f0, 0x0);
    GT_MEMBER(float[8], fC, 0xc);
    GT_MEMBER(float[8], f2C, 0x2c);
    GT_MEMBER(float, factor, 0x4c);
    GT_MEMBER(float[2], f50, 0x50);
    GT_MEMBER(float[2], f58, 0x58);
    GT_MEMBER(float[2], f60, 0x60);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float[24], scale_factors, 0x74);
    GT_MEMBER(float[24], inverse_divisors, 0xd4);
    GT_MEMBER(float, tenths_factor, 0x134);
    GT_MEMBER(float, percent_factor, 0x138);
    GT_MEMBER(float[2], f13C, 0x13c);
    GT_MEMBER(float, f144, 0x144);
    GT_MEMBER(float[24], f148, 0x148);
    GT_MEMBER(float[24], f1A8, 0x1a8);
    GT_MEMBER(float[24], f208, 0x208);
    GT_MEMBER(u8[24], f268, 0x268);
    GT_MEMBER(u8[24], f280, 0x280);
};

GT_STRUCT(Object_089571E0, 0x14) {
    GT_STRUCT_BEGIN(Object_089571E0, 0x14)
    GT_MEMBER(float, first_ratio, 0x0);
    GT_MEMBER(float, second_ratio, 0x4);
    GT_MEMBER(float, third_ratio, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089426C4_5, 0x2b0) {
    GT_STRUCT_BEGIN(Object_089426C4_5, 0x2b0)
    GT_MEMBER(u8, is_loaded, 0x0);
    GT_MEMBER(Object_0895FA54, parameter_record, 0x4);
    GT_MEMBER(Object_089571E0, settings_ratios, 0x29c);
};

GT_STRUCT(Object_08946B38, 0xc) {
    GT_STRUCT_BEGIN(Object_08946B38, 0xc)
    GT_MEMBER(s16, count, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
    GT_MEMBER(Ptr<float>, keys, 0x8);
};

GT_STRUCT(Object_08949AC4, 0x10) {
    GT_STRUCT_BEGIN(Object_08949AC4, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
};

GT_STRUCT(WheelContact, 0x38) {
    GT_STRUCT_BEGIN(WheelContact, 0x38)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_089551E0_v, 0xc) {
    GT_STRUCT_BEGIN(Object_089551E0_v, 0xc)
    GT_MEMBER(u32[1], f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0894CFD8_result, 0x44) {
    GT_STRUCT_BEGIN(Object_0894CFD8_result, 0x44)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_089551E0_v, velocity, 0x14);
    GT_MEMBER(Object_08940BF8_entry, f20, 0x20);
};

GT_STRUCT(Object_08BDFFB0, 0x2100) {
    GT_STRUCT_BEGIN(Object_08BDFFB0, 0x2100)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, present, 0x8);
    GT_MEMBER(float, slipstream_weight, 0x67c);
    GT_MEMBER(Object_08945630, f14AC, 0x14ac);
    GT_MEMBER(WheelContact[4], f1E70, 0x1e70);
    GT_MEMBER(Object_0894CFD8_result, f1F50, 0x1f50);
    GT_MEMBER(Object_08949AC4, f2000, 0x2000);
};

GT_STRUCT(Object_0895E63C, 0x6c) {
    GT_STRUCT_BEGIN(Object_0895E63C, 0x6c)
    GT_MEMBER(float, negative_slip_threshold, 0x0);
    GT_MEMBER(float, reduction_factor, 0x4);
    GT_MEMBER(float, upper_slip_threshold, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, lower_slip_threshold, 0x10);
    GT_MEMBER(float, base_value_2, 0x14);
    GT_MEMBER(float, top_value, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, low_value, 0x50);
    GT_MEMBER(float, scaling_reduction, 0x54);
    GT_MEMBER(float, slip_start, 0x58);
    GT_MEMBER(float, base_factor, 0x5c);
    GT_MEMBER(float, slip_end, 0x60);
    GT_MEMBER(float, end_factor, 0x64);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u8, f69, 0x69);
};

GT_STRUCT(Object_08961468, 0x48) {
    GT_STRUCT_BEGIN(Object_08961468, 0x48)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886D0CC_second_block>, third_block, 0x8);
    GT_MEMBER(Ptr<Object_0886D0CC_second_block>, second_block, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(Ptr<Object_0886D0CC_second_block>, f44, 0x44);
};

GT_STRUCT(Object_089624F4, 0x0) {
    GT_STRUCT_BEGIN(Object_089624F4, 0x0)
};

GT_STRUCT(Object_08BE3B38, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE3B38, 0x8)
    GT_MEMBER(Ptr<Object_08BE3B38_node>, head, 0x4);
};

GT_STRUCT(Object_08BE3BD0_head, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE3BD0_head, 0x4)
    GT_MEMBER(Ptr<Object_08BE3BD0_1>, next, 0x0);
};

GT_STRUCT(Object_08BE3BD0, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE3BD0, 0xc)
    GT_MEMBER(Object_08BE3BD0_head, free_head, 0x4);
    GT_MEMBER(Object_08BE3BD0_head, allocated_head, 0x8);
};

GT_STRUCT(Object_08BE3F0C, 0x124) {
    GT_STRUCT_BEGIN(Object_08BE3F0C, 0x124)
    GT_MEMBER(Ptr<Object_08BE3F0C_head>, free_head, 0x4);
    GT_MEMBER(Ptr<Object_08BE3F0C_head>, f8, 0x8);
    GT_MEMBER(Object_08ACD7F4_1, lock, 0xc);
};

GT_STRUCT(Object_089B8804, 0x1c) {
    GT_STRUCT_BEGIN(Object_089B8804, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08808D54>, owner, 0x4);
    GT_MEMBER(u32, node_count, 0x8);
    GT_MEMBER(Ptr<Object_08808D54>, head, 0xc);
    GT_MEMBER(Ptr<Object_08808D54>, tail, 0x10);
    GT_MEMBER(Ptr<Object_089B8804>, prev_node, 0x14);
    GT_MEMBER(Ptr<Object_089B8804>, next_node, 0x18);
};

GT_STRUCT(Object_08BF5ADC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BF5ADC, 0x8)
    GT_MEMBER(Ptr<Object_08BF5ADC>, next, 0x0);
    GT_MEMBER(Ptr<Object_08BF5ADC>, f4, 0x4);
};

GT_STRUCT(Object_08BF7980, 0x18) {
    GT_STRUCT_BEGIN(Object_08BF7980, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BF7980_1>, root, 0x8);
    GT_MEMBER(u32, header, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08969500_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08969500_3, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08998838_source_8, 0xc) {
    GT_STRUCT_BEGIN(Object_08998838_source_8, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08998838_source, 0x18) {
    GT_STRUCT_BEGIN(Object_08998838_source, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08998838_source_8[1], f8, 0x8);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08984824_second_sub, 0x14) {
    GT_STRUCT_BEGIN(Object_08984824_second_sub, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08984824_third_sub, 0x14) {
    GT_STRUCT_BEGIN(Object_08984824_third_sub, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089ACCA0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089ACCA0_1, 0xc)
    GT_MEMBER(Ptr<Object_08984824_answer>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08984824_answer>, end, 0x4);
    GT_MEMBER(float, storage_end, 0x8);
};

GT_STRUCT(Object_0897D5D0, 0xf0) {
    GT_STRUCT_BEGIN(Object_0897D5D0, 0xf0)
    GT_MEMBER(Ptr<Object_0897D5D0_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, style, 0x30);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, f35, 0x35);
    GT_MEMBER(u8, f36, 0x36);
    GT_MEMBER(u8, f37, 0x37);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(float, width, 0x40);
    GT_MEMBER(float, height, 0x44);
    GT_MEMBER(float, shadow_value, 0x48);
    GT_MEMBER(Object_08984824_second_sub, f50, 0x50);
    GT_MEMBER(float, outline_value, 0x70);
    GT_MEMBER(Object_08984824_third_sub, outline_color, 0x80);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(float, nextline_offset, 0xa0);
    GT_MEMBER(float, type_spacing, 0xa4);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u8, fA9, 0xa9);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fB8, 0xb8);
    GT_MEMBER(float, scale_x, 0xbc);
    GT_MEMBER(float, scale_y, 0xc0);
    GT_MEMBER(u8, is_multiline, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(Object_089ACCA0_1, left_vector, 0xcc);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Object_089ACCA0_1, right_vector, 0xe4);
};

GT_STRUCT(Object_0898D5A0_vec_b, 0x8) {
    GT_STRUCT_BEGIN(Object_0898D5A0_vec_b, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0898D5A0_vec_a, 0x8) {
    GT_STRUCT_BEGIN(Object_0898D5A0_vec_a, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A6A23C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6A23C_1, 0xc)
    GT_MEMBER(Ptr<Object_0881B068>, reference, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A0A12C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A0A12C_1, 0x8)
    GT_MEMBER(Ptr<u8>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_0898449C_1, 0xec) {
    GT_STRUCT_BEGIN(Object_0898449C_1, 0xec)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, style, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(u32[6], f70, 0x70);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float, nextline_offset, 0xa0);
    GT_MEMBER(float, type_spacing, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(Object_08A0A12C_1, fCC, 0xcc);
    GT_MEMBER(u8, fD4, 0xd4);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Object_08A0A12C_1, right_vector, 0xe4);
};

GT_STRUCT(Object_08A13784_1, 0x38) {
    GT_STRUCT_BEGIN(Object_08A13784_1, 0x38)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u32, name, 0x4);
    GT_MEMBER(u8, f34, 0x34);
};

GT_STRUCT(Object_089EDA30_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_089EDA30_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089EDA30_1, 0x260) {
    GT_STRUCT_BEGIN(Object_089EDA30_1, 0x260)
    GT_MEMBER(Object_089EDA30_1_0[28], f0, 0x0);
    GT_MEMBER(u8[128], f1C4, 0x1c4);
    GT_MEMBER(u32, f244, 0x244);
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(u32, f24C, 0x24c);
    GT_MEMBER(u32, f250, 0x250);
    GT_MEMBER(u32, f254, 0x254);
    GT_MEMBER(u32, f258, 0x258);
    GT_MEMBER(u8, f25C, 0x25c);
};

GT_STRUCT(Object_08B29034, 0xc) {
    GT_STRUCT_BEGIN(Object_08B29034, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, z_position, 0x8);
};

GT_STRUCT(Object_08C0A8A0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C0A8A0, 0xc)
    GT_MEMBER(u32, start, 0x0);
    GT_MEMBER(Ptr<Object_08C0A860_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_089749A4_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089749A4_result, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08974718_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08974718_result, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE5A78_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE5A78_1, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Object_089749A4_result, f20, 0x20);
    GT_MEMBER(Object_08974718_result, f28, 0x28);
};

GT_STRUCT(Object_08974C20_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08974C20_3, 0x4)
    GT_MEMBER(Ptr<Object_089761DC_object>, f0, 0x0);
};

GT_STRUCT(Object_089FD5AC, 0x18) {
    GT_STRUCT_BEGIN(Object_089FD5AC, 0x18)
    GT_MEMBER(Ptr<Object_08BEDE24_1>, head, 0x0);
    GT_MEMBER(Ptr<Object_089FD5AC>, tail, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BEDDC4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEDDC4, 0x8)
    GT_MEMBER(Ptr<Object_08BEDDC4_next>, next, 0x0);
    GT_MEMBER(Ptr<Object_08BEDDC4>, prev, 0x4);
};

GT_STRUCT(Object_08BEDF34, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEDF34, 0x4)
    GT_MEMBER(Ptr<Object_08BEDE24_1>, head, 0x0);
};

GT_STRUCT(Object_08B487AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B487AC, 0x8)
    GT_MEMBER(Ptr<Object_08B489D0>, owned_buffer, 0x0);
    GT_MEMBER(u8, is_loaded, 0x4);
};

GT_STRUCT(Object_089C3CF0, 0x14) {
    GT_STRUCT_BEGIN(Object_089C3CF0, 0x14)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m10, 0xc);
    GT_MEMBER(float, m11, 0x10);
};

GT_STRUCT(Object_0897F1D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F1D8_1, 0x4)
    GT_MEMBER(Ptr<u8>, text_data, 0x0);
};

GT_STRUCT(Object_08B60804, 0x4) {
    GT_STRUCT_BEGIN(Object_08B60804, 0x4)
    GT_MEMBER(u32, reference_count, 0x0);
};

GT_STRUCT(Object_08991140_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08991140_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08991140_vector_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_08991140_vector_v2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A0774, 0x28) {
    GT_STRUCT_BEGIN(Object_089A0774, 0x28)
    GT_MEMBER(Ptr<Object_089A0774_0>, method_table, 0x0);
    GT_MEMBER(u32[2], f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_089B1124_v3Block, 0x10) {
    GT_STRUCT_BEGIN(Object_089B1124_v3Block, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089B1124_a2Block, 0x10) {
    GT_STRUCT_BEGIN(Object_089B1124_a2Block, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08BF8B64, 0x18) {
    GT_STRUCT_BEGIN(Object_08BF8B64, 0x18)
    GT_MEMBER(Ptr<Object_08BF8B64>, next, 0x0);
    GT_MEMBER(Ptr<Object_08BF8B64>, prev, 0x4);
    GT_MEMBER(u32, holder, 0x8);
};

GT_STRUCT(Object_08B4AC54_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4AC54_1, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_089A90B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089A90B4_1, 0x10)
    GT_MEMBER(Object_08B4AC54_1[1], f0, 0x0);
};

GT_STRUCT(Object_089ACCA0_3, 0xc) {
    GT_STRUCT_BEGIN(Object_089ACCA0_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B4EB70, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4EB70, 0x24)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, m10, 0xc);
    GT_MEMBER(float, m11, 0x10);
    GT_MEMBER(float, m12, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, m22, 0x20);
};

GT_STRUCT(Object_08B2080C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2080C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08A19BA0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A19BA0, 0x34)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, cached_result, 0x2c);
    GT_MEMBER(u32, answer, 0x30);
};

GT_STRUCT(Object_08A19688, 0x34) {
    GT_STRUCT_BEGIN(Object_08A19688, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, string, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, core_holder, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B8634C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8634C, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C00EB8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C00EB8_result, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C00EB8_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C00EB8_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, node_text, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C00EB8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C00EB8, 0x1c)
    GT_MEMBER(Object_08C00EB8_result, header_node, 0x4);
};

GT_STRUCT(Object_08BE7BDC_result, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE7BDC_result, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[2], f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08BF1070, 0x8) {
    GT_STRUCT_BEGIN(Object_08BF1070, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08C0DBBC_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0DBBC_1, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089E8408_current, 0xc) {
    GT_STRUCT_BEGIN(Object_089E8408_current, 0xc)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32[1], capacity, 0x8);
};

GT_STRUCT(Object_089DE7D4_third, 0x14) {
    GT_STRUCT_BEGIN(Object_089DE7D4_third, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089F3108_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089F3108_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F9B34, 0x40) {
    GT_STRUCT_BEGIN(Object_089F9B34, 0x40)
    GT_MEMBER(Ptr<Object_08BE6028>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, end, 0x4);
    GT_MEMBER(Ptr<Object_08BE6028>, capacity, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089E67FC_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_089E67FC_cursor, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0B06C, 0x9) {
    GT_STRUCT_BEGIN(Object_08B0B06C, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A3D710, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3D710, 0x1c)
    GT_MEMBER(Ptr<Object_08B0B630_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_08B0B1F8>, block, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089F7BD4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089F7BD4_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089F9B34_result, 0x20) {
    GT_STRUCT_BEGIN(Object_089F9B34_result, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089F9B54, 0x4) {
    GT_STRUCT_BEGIN(Object_089F9B54, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FA424_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FA424_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FA8A0, 0x8) {
    GT_STRUCT_BEGIN(Object_089FA8A0, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08BF913C, 0x10) {
    GT_STRUCT_BEGIN(Object_08BF913C, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089FD8B0_node>, fC, 0xc);
};

GT_STRUCT(Object_08A03ED8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A03ED8_1, 0x4)
    GT_MEMBER(u32, array, 0x0);
};

GT_STRUCT(Object_08C12584, 0x8) {
    GT_STRUCT_BEGIN(Object_08C12584, 0x8)
    GT_MEMBER(Ptr<Object_08C12584_1>, start, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08C13880, 0xc) {
    GT_STRUCT_BEGIN(Object_08C13880, 0xc)
    GT_MEMBER(Ptr<Object_08BEF140>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08A09824_end>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08A0AF00, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0AF00, 0x14)
    GT_MEMBER(float, first_component, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, third_component, 0x8);
    GT_MEMBER(float, fourth_component, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A0B050, 0x40) {
    GT_STRUCT_BEGIN(Object_08A0B050, 0x40)
    GT_MEMBER(float, red, 0x0);
    GT_MEMBER(float, green, 0x4);
    GT_MEMBER(float, blue, 0x8);
    GT_MEMBER(float, alpha, 0xc);
    GT_MEMBER(u32, color_index, 0x10);
    GT_MEMBER(Object_08C0DBBC_1, f20, 0x20);
};

GT_STRUCT(Object_08B2EDD4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2EDD4, 0x14)
    GT_MEMBER(u32, state, 0x0);
    GT_MEMBER(u8, active, 0x4);
    GT_MEMBER(Ptr<u8>, name, 0x8);
    GT_MEMBER(u32, module_id, 0xc);
    GT_MEMBER(u32, handle, 0x10);
};

GT_STRUCT(Object_08ACCB50, 0x564) {
    GT_STRUCT_BEGIN(Object_08ACCB50, 0x564)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B2EDD4, member_a, 0x4);
    GT_MEMBER(Object_08B2EDD4, f18, 0x18);
    GT_MEMBER(Object_08B2EDD4, member_c, 0x2c);
    GT_MEMBER(Object_08AC0290_1, movie_file, 0x40);
    GT_MEMBER(u32, worker_thread_handle, 0x300);
    GT_MEMBER(u8, is_running, 0x304);
    GT_MEMBER(u8, enabled, 0x305);
    GT_MEMBER(u8, stop_requested, 0x306);
    GT_MEMBER(u32, mpeg_size, 0x308);
    GT_MEMBER(u32, mpeg_data, 0x30c);
    GT_MEMBER(u32, ring_size, 0x310);
    GT_MEMBER(u32, ring_data, 0x314);
    GT_MEMBER(u32, offset, 0x318);
    GT_MEMBER(u32, copy, 0x31c);
    GT_MEMBER(u32, start_time, 0x320);
    GT_MEMBER(u32, end_time, 0x324);
    GT_MEMBER(u32, video_count, 0x328);
    GT_MEMBER(u32, audio_count, 0x32c);
    GT_MEMBER(u32, f330, 0x330);
    GT_MEMBER(Object_08ACD404_1, f360, 0x360);
    GT_MEMBER(Object_08ACD404_1, f474, 0x474);
};

GT_STRUCT(Object_08ABFF0C, 0x14) {
    GT_STRUCT_BEGIN(Object_08ABFF0C, 0x14)
    GT_MEMBER(Ptr<Object_08ABFE9C>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A1A8C0, 0x180) {
    GT_STRUCT_BEGIN(Object_08A1A8C0, 0x180)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ABFF0C, f30, 0x30);
    GT_MEMBER(Object_08ABFF0C, f44, 0x44);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x68);
};

GT_STRUCT(Object_08C16984, 0xc) {
    GT_STRUCT_BEGIN(Object_08C16984, 0xc)
    GT_MEMBER(Ptr<Object_08C15F9C>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C15F9C>, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A15800_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A15800_1, 0x2c)
    GT_MEMBER(Ptr<Object_08808D54>, owner, 0x0);
    GT_MEMBER(u32, first_key, 0x4);
    GT_MEMBER(float[4], f8, 0x8);
    GT_MEMBER(float[4], f18, 0x18);
    GT_MEMBER(u32, signed_key, 0x28);
};

GT_STRUCT(Object_08A17B10, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17B10, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AAE4E4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AAE4E4_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08A8D308_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D308_2, 0x4)
    GT_MEMBER(Ptr<Object_08AAE5F0>, f0, 0x0);
};

GT_STRUCT(Object_08A8D574_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D574_source, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACA880_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACA880_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AB87C0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AB87C0, 0x4)
    GT_MEMBER(Ptr<Object_08A22090_result>, f0, 0x0);
};

GT_STRUCT(Object_08C1ABE0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1ABE0, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08B1B60C, 0x3) {
    GT_STRUCT_BEGIN(Object_08B1B60C, 0x3)
    GT_MEMBER(u8, hours, 0x0);
    GT_MEMBER(u8, minutes, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08B1B40C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1B40C, 0x8)
    GT_MEMBER(u16, year, 0x0);
    GT_MEMBER(u8, month, 0x2);
    GT_MEMBER(u8, day, 0x3);
    GT_MEMBER(Object_08B1B60C, time, 0x4);
};

GT_STRUCT(Object_08B1ED7C, 0x9c8) {
    GT_STRUCT_BEGIN(Object_08B1ED7C, 0x9c8)
    GT_MEMBER(u32[624], state, 0x0);
    GT_MEMBER(u32, f9C0, 0x9c0);
    GT_MEMBER(u32, f9C4, 0x9c4);
};

GT_STRUCT(Object_08B1EDE8, 0x9c4) {
    GT_STRUCT_BEGIN(Object_08B1EDE8, 0x9c4)
    GT_MEMBER(u32[624], state, 0x0);
    GT_MEMBER(u32, index, 0x9c0);
};

GT_STRUCT(Object_08C1B4A0, 0x228) {
    GT_STRUCT_BEGIN(Object_08C1B4A0, 0x228)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x110);
};

GT_STRUCT(Object_08C1B56C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1B56C, 0x10)
    GT_MEMBER(u32, cursor, 0x8);
    GT_MEMBER(u32, held, 0xc);
};

GT_STRUCT(Object_08C1B60C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1B60C, 0x14)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, used_count, 0xc);
    GT_MEMBER(u8, write_buffer, 0x10);
};

GT_STRUCT(Object_08B34890, 0x28) {
    GT_STRUCT_BEGIN(Object_08B34890, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, extra, 0x1c);
    GT_MEMBER(u32, count, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B21410, 0x5) {
    GT_STRUCT_BEGIN(Object_08B21410, 0x5)
    GT_MEMBER(u8, bit_count, 0x4);
};

GT_STRUCT(Object_08C1B84C_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1B84C_result, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C1B84C_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C1B84C_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x10);
};

GT_STRUCT(Object_08C1B84C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1B84C, 0x18)
    GT_MEMBER(Object_08C1B84C_result, sentinel, 0x4);
};

GT_STRUCT(Object_08A4DF6C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4DF6C, 0x4)
    GT_MEMBER(Ptr<u8>, cursor, 0x0);
};

GT_STRUCT(Object_08C1CC2C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1CC2C, 0x24)
    GT_MEMBER(Object_08B5F174, tree_header, 0x4);
};

GT_STRUCT(Object_08C1CF0C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1CF0C, 0x24)
    GT_MEMBER(Object_08B5F174, tree_header, 0x4);
};

GT_STRUCT(Object_08C2F130, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2F130, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C2B54C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2B54C, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(Ptr<u32>, end, 0x4);
    GT_MEMBER(u32, capacity_end, 0x8);
};

GT_STRUCT(Object_08C2F130_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F130_1, 0x8)
    GT_MEMBER(Ptr<u32>, source, 0x0);
    GT_MEMBER(u32, source_end, 0x4);
};

GT_STRUCT(Object_08C2B54C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2B54C_1, 0x8)
    GT_MEMBER(Ptr<u32>, source_begin, 0x0);
    GT_MEMBER(u32, source_end, 0x4);
};

GT_STRUCT(Object_08C22ED8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C22ED8, 0xc)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C1FC00_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08AA6404_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6404_1, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_08AA6394_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6394_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA63CC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA63CC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA6310_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA6310_1, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA62D4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA62D4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA6298_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA6298_1, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08A62DC8_parameters, 0x8) {
    GT_STRUCT_BEGIN(Object_08A62DC8_parameters, 0x8)
    GT_MEMBER(Ptr<Object_08A84910_1>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08B8D750, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8D750, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C24AEC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C24AEC, 0xc)
    GT_MEMBER(Ptr<u8>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08A70D40_begin>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C24A70, 0x8) {
    GT_STRUCT_BEGIN(Object_08C24A70, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
};

GT_STRUCT(Object_08A75DB8, 0xc) {
    GT_STRUCT_BEGIN(Object_08A75DB8, 0xc)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08B89054_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B89054_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C28648_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C28648_1, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C28648_1>, left, 0x8);
    GT_MEMBER(Ptr<Object_08C28648_1>, next, 0xc);
    GT_MEMBER(u32, holder, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C28648, 0x24) {
    GT_STRUCT_BEGIN(Object_08C28648, 0x24)
    GT_MEMBER(Ptr<Object_08A80F84>, comparator, 0x0);
    GT_MEMBER(Object_08C28648_1, header, 0x4);
};

GT_STRUCT(Object_08A8220C, 0x28) {
    GT_STRUCT_BEGIN(Object_08A8220C, 0x28)
    GT_MEMBER(s8[20], f0, 0x0);
    GT_MEMBER(Object_08B8A03C, container, 0x14);
};

GT_STRUCT(Object_08C2AB98, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2AB98, 0x4)
    GT_MEMBER(Ptr<Object_08C2AB98_0>, f0, 0x0);
};

GT_STRUCT(Object_08C2B7F0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2B7F0, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C2B7F0_finish>, finish, 0x4);
    GT_MEMBER(u32, capacity_end, 0x8);
};

GT_STRUCT(Object_08C2B010_best, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2B010_best, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C2B010_best>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C2B010_best>, fC, 0xc);
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08C2B010, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2B010, 0x18)
    GT_MEMBER(Object_08C2B010_best, end_node, 0x4);
};

GT_STRUCT(Object_08C2ABE4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2ABE4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C2C09C_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C2DB60_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2DB60_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08A9ACC8_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9ACC8_element, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C301B0, 0x18) {
    GT_STRUCT_BEGIN(Object_08C301B0, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C301B0_1>, subtree, 0x8);
    GT_MEMBER(u32, first_node, 0xc);
    GT_MEMBER(u32, sentinel, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C2F9A4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2F9A4, 0xc)
    GT_MEMBER(Ptr<Object_08A9CEFC_end>, head, 0x0);
    GT_MEMBER(Ptr<Object_08C2F9A4>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C30F28, 0xc) {
    GT_STRUCT_BEGIN(Object_08C30F28, 0xc)
    GT_MEMBER(Ptr<Object_08AA6178_1>, begin, 0x0);
    GT_MEMBER(Ptr<u32>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C345A8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C345A8, 0x24)
    GT_MEMBER(Object_08B5F174, header, 0x4);
};

GT_STRUCT(Object_08C2AE10, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2AE10, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C2AE10_1>, subtree, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C356C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C356C8, 0xc)
    GT_MEMBER(Ptr<Object_08C35198>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C35198_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C379F8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C379F8_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08B1EB50, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1EB50, 0xc)
    GT_MEMBER(Ptr<Object_08B376F4>, target, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B1EB50_old_table>, table, 0x8);
};

GT_STRUCT(Object_08B1EA48, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1EA48, 0xc)
    GT_MEMBER(Ptr<Object_08B3772C>, searcher, 0x0);
    GT_MEMBER(s32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B1EA48_entries>, entries, 0x8);
};

GT_STRUCT(Object_08C37A54, 0xc) {
    GT_STRUCT_BEGIN(Object_08C37A54, 0xc)
    GT_MEMBER(Ptr<u8>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08AB8644, 0x4) {
    GT_STRUCT_BEGIN(Object_08AB8644, 0x4)
    GT_MEMBER(Ptr<Object_08AD1528>, global_instance, 0x0);
};

GT_STRUCT(Object_08AD1A3C_1, 0xad8) {
    GT_STRUCT_BEGIN(Object_08AD1A3C_1, 0xad8)
    GT_MEMBER(Object_0888233C_1, matrix, 0x0);
};

GT_STRUCT(Object_08B1DDEC, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DDEC, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, next, 0x14);
};

GT_STRUCT(Object_08C3C65C, 0x34) {
    GT_STRUCT_BEGIN(Object_08C3C65C, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, flags, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, pair_low, 0x28);
    GT_MEMBER(u32, pair_high, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08AD5AC4_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD5AC4_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AD5B4C_holder>, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08AD5834, 0x110) {
    GT_STRUCT_BEGIN(Object_08AD5834, 0x110)
    GT_MEMBER(Object_08AD5AC4_result[2], entries, 0x0);
    GT_MEMBER(Ptr<Object_08AD5CE8_records>, records, 0x24);
    GT_MEMBER(u32, total, 0x28);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, scale, 0x38);
    GT_MEMBER(Object_0886B5A4, registry_node, 0x48);
    GT_MEMBER(u8[32], table_indices, 0x64);
    GT_MEMBER(u32[32], table_values, 0x84);
    GT_MEMBER(float, parameter_scale, 0x104);
    GT_MEMBER(float, gain_scale, 0x108);
    GT_MEMBER(u8, is_registered, 0x10c);
};

GT_STRUCT(Object_08AD5990, 0x108) {
    GT_STRUCT_BEGIN(Object_08AD5990, 0x108)
    GT_MEMBER(float[1], f104, 0x104);
};

GT_STRUCT(Object_08C3D0C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3D0C8, 0xc)
    GT_MEMBER(Ptr<Object_08AC9CC8_begin>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C3D0A4_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08AD5098_from, 0x44) {
    GT_STRUCT_BEGIN(Object_08AD5098_from, 0x44)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08B1BC98, 0x118) {
    GT_STRUCT_BEGIN(Object_08B1BC98, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
};

GT_STRUCT(Object_08AFA5C0_0_v2, 0xd4) {
    GT_STRUCT_BEGIN(Object_08AFA5C0_0_v2, 0xd4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AFA5C0, 0xd4) {
    GT_STRUCT_BEGIN(Object_08AFA5C0, 0xd4)
    GT_MEMBER(Object_08AFA5C0_0_v2[1], picture, 0x0);
};

GT_STRUCT(Object_08AF5164, 0x428) {
    GT_STRUCT_BEGIN(Object_08AF5164, 0x428)
    GT_MEMBER(Object_08AFA5C0, first_sub, 0x1a8);
    GT_MEMBER(Object_08AFA5C0, second_sub, 0x27c);
    GT_MEMBER(u8, f426, 0x426);
    GT_MEMBER(u8, f427, 0x427);
};

GT_STRUCT(Object_08B2AE10_storage_end, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AE10_storage_end, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B2A934_address>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2A908, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2A908, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B2AE10_storage_end, storage, 0x4);
};

GT_STRUCT(Object_08B2ABE4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2ABE4_1, 0xc)
    GT_MEMBER(Ptr<u32>, bits, 0x4);
    GT_MEMBER(u32, bits_end, 0x8);
};

GT_STRUCT(Object_08AD230C_region, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD230C_region, 0x38)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, initial_value, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, stored_a, 0x24);
    GT_MEMBER(u32, stored_b, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08AD230C, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD230C, 0x7c)
    GT_MEMBER(u16, previous_head, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, next_free, 0x8);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08AD230C_region, region, 0x20);
    GT_MEMBER(u8, f58, 0x58);
    GT_MEMBER(u8, f59, 0x59);
    GT_MEMBER(u8, f5A, 0x5a);
    GT_MEMBER(u8, f5B, 0x5b);
    GT_MEMBER(u8, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(float, initial_value, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(Ptr<Object_08AD230C_1>, f78, 0x78);
};

GT_STRUCT(Object_08C3DB68, 0x88) {
    GT_STRUCT_BEGIN(Object_08C3DB68, 0x88)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(Object_08AD230C, fC, 0xc);
};

GT_STRUCT(Object_08AD8960_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD8960_2, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_08AD8C18, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD8C18, 0x10)
    GT_MEMBER(Ptr<Object_08AD8C18>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AD8C18>, tail, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C3F598, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3F598, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08B52578_params, 0x10) {
    GT_STRUCT_BEGIN(Object_08B52578_params, 0x10)
    GT_MEMBER(u32[2], texture_commands, 0x0);
    GT_MEMBER(u8, row_count, 0xa);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B52578_row_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B52578_row_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08B52578_row, 0x10) {
    GT_STRUCT_BEGIN(Object_08B52578_row, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B52578_row_8[1], f8, 0x8);
};

GT_STRUCT(Object_08B5596C_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B5596C_2, 0x2c)
    GT_MEMBER(u32[1], f0, 0x0);
    GT_MEMBER(u8, option_19, 0x4);
    GT_MEMBER(u8, option_20, 0x5);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, packed_bit_field, 0x14);
    GT_MEMBER(u8, option_3, 0x18);
    GT_MEMBER(u8, option_4, 0x19);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, option_6, 0x1d);
    GT_MEMBER(u8, option_10, 0x20);
    GT_MEMBER(u8, option_11, 0x22);
    GT_MEMBER(u8, option_2, 0x24);
    GT_MEMBER(u8, option_0, 0x25);
    GT_MEMBER(u8, option_1, 0x26);
    GT_MEMBER(u8, low_byte, 0x28);
    GT_MEMBER(u8, middle_byte, 0x29);
    GT_MEMBER(u8, high_byte, 0x2a);
};

GT_STRUCT(Object_08AF6D2C_1, 0x98) {
    GT_STRUCT_BEGIN(Object_08AF6D2C_1, 0x98)
    GT_MEMBER(u32, list, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08B5596C_2, option_table, 0x18);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(s16, row_index, 0x8e);
};

GT_STRUCT(Object_08B5284C, 0xb8) {
    GT_STRUCT_BEGIN(Object_08B5284C, 0xb8)
    GT_MEMBER(u32, block, 0x0);
    GT_MEMBER(u32, format, 0x4);
    GT_MEMBER(Ptr<Object_08B52870_1>, width, 0x8);
    GT_MEMBER(u32, height, 0xc);
    GT_MEMBER(u32, x, 0x10);
    GT_MEMBER(u32, y, 0x14);
    GT_MEMBER(Ptr<Object_08B52870_1>, right, 0x18);
    GT_MEMBER(u32, bottom, 0x1c);
    GT_MEMBER(Object_08AF6D2C_1, f20, 0x20);
};

GT_STRUCT(Object_08B52A64, 0x20) {
    GT_STRUCT_BEGIN(Object_08B52A64, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, format, 0x4);
    GT_MEMBER(u32, width, 0x8);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B54720, 0x25) {
    GT_STRUCT_BEGIN(Object_08B54720, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08B52C8C, 0x45) {
    GT_STRUCT_BEGIN(Object_08B52C8C, 0x45)
    GT_MEMBER(Object_08B54720, f20, 0x20);
};

GT_STRUCT(Object_08BAE2B0, 0xc) {
    GT_STRUCT_BEGIN(Object_08BAE2B0, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08AFD524, 0xf0) {
    GT_STRUCT_BEGIN(Object_08AFD524, 0xf0)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, quat_y, 0x4);
    GT_MEMBER(float, quat_z, 0x8);
    GT_MEMBER(float, quat_w, 0xc);
    GT_MEMBER(Object_08BAE2B0, position, 0x20);
    GT_MEMBER(Object_08BAE2B0, velocity, 0x38);
    GT_MEMBER(Object_08BAE2B0, angular_velocity, 0x44);
    GT_MEMBER(Object_08BAE2B0, f50, 0x50);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(float[3], f98, 0x98);
    GT_MEMBER(float[3], fA4, 0xa4);
    GT_MEMBER(Vector4, plane_origin, 0xb0);
    GT_MEMBER(float, body_offset_x, 0xc0);
    GT_MEMBER(float, body_offset_y, 0xc4);
    GT_MEMBER(float, body_scale, 0xc8);
    GT_MEMBER(u32, collision_limit, 0xd0);
    GT_MEMBER(float, accumulated_impulse, 0xd4);
    GT_MEMBER(Ptr<Object_088A82F8_2>, collision_shape, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(s16, fE0, 0xe0);
    GT_MEMBER(u16, flags, 0xe2);
    GT_MEMBER(s16, assigned_index, 0xe4);
    GT_MEMBER(s16, rank, 0xe6);
    GT_MEMBER(s16, next_index, 0xe8);
    GT_MEMBER(u16, slot_index, 0xea);
    GT_MEMBER(s16, chain_head, 0xec);
    GT_MEMBER(u16, link_index, 0xee);
};

GT_STRUCT(Object_08C45E6C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C45E6C, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08C45E58, 0xc) {
    GT_STRUCT_BEGIN(Object_08C45E58, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AFD67C_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFD67C_vector, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AFDCD8_entries, 0x2) {
    GT_STRUCT_BEGIN(Object_08AFDCD8_entries, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AFFCF4_result, 0x200) {
    GT_STRUCT_BEGIN(Object_08AFFCF4_result, 0x200)
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_08AFFCF4_block, 0x200) {
    GT_STRUCT_BEGIN(Object_08AFFCF4_block, 0x200)
    GT_MEMBER(Object_08AFFCF4_result[1], results, 0x0);
};

GT_STRUCT(Object_08C47034_result, 0x54) {
    GT_STRUCT_BEGIN(Object_08C47034_result, 0x54)
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float[7], f34, 0x34);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08B014BC_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08B014BC_1, 0x54)
    GT_MEMBER(Object_08C47034_result[1], records, 0x0);
};

GT_STRUCT(Object_08C471AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C471AC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08C4B43C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4B43C, 0xc)
    GT_MEMBER(Ptr<Object_08C498C4>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C498C4_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08B084F0_entry_C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B084F0_entry_C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B084F0_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08B084F0_entry, 0x14)
    GT_MEMBER(Object_08B084F0_entry_C[1], fC, 0xc);
};

GT_STRUCT(Object_08B4173C_table, 0x488) {
    GT_STRUCT_BEGIN(Object_08B4173C_table, 0x488)
    GT_MEMBER(u32[128], entries, 0x0);
    GT_MEMBER(u32[128], wanted_values, 0x200);
    GT_MEMBER(u8[128], used_flags, 0x400);
    GT_MEMBER(u32, slot_count, 0x480);
    GT_MEMBER(u32, used_count, 0x484);
};

GT_STRUCT(Object_08B3F4D0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3F4D0_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B3F4D0_node>, node, 0x0);
};

GT_STRUCT(Object_08B3EBFC_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3EBFC_result, 0x10)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3EBFC_flags, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3EBFC_flags, 0x4)
    GT_MEMBER(u8[2], f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08B3EBF4, 0x30) {
    GT_STRUCT_BEGIN(Object_08B3EBF4, 0x30)
    GT_MEMBER(Object_08B3F4D0_slot[1], slots, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B3EBFC_result, seen, 0x10);
    GT_MEMBER(Object_08B3EBFC_flags, flags, 0x20);
    GT_MEMBER(u32, count, 0x24);
    GT_MEMBER(u32, used_count, 0x28);
    GT_MEMBER(u32, pool, 0x2c);
};

GT_STRUCT(Object_08B40514_destination_address, 0x10) {
    GT_STRUCT_BEGIN(Object_08B40514_destination_address, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3F7CC, 0x16) {
    GT_STRUCT_BEGIN(Object_08B3F7CC, 0x16)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, key, 0x2);
};

GT_STRUCT(Object_08B08450, 0xcd8) {
    GT_STRUCT_BEGIN(Object_08B08450, 0xcd8)
    GT_MEMBER(Ptr<Object_088EAB7C_vtable>, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08B084F0_entry, f20, 0x20);
    GT_MEMBER(u8, record_type, 0xac);
    GT_MEMBER(u8, busy_flag, 0xad);
    GT_MEMBER(Ptr<Object_08B46270>, owner, 0xb0);
    GT_MEMBER(u16, fB4, 0xb4);
    GT_MEMBER(u8[5], flags, 0xb6);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, request_id, 0xc0);
    GT_MEMBER(u32, pass_count, 0xc4);
    GT_MEMBER(u32, held_members, 0xc8);
    GT_MEMBER(Object_08B2C2E0, allocator, 0xcc);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x12c);
    GT_MEMBER(Object_08B4173C_table, table, 0x454);
    GT_MEMBER(Object_08B3EBF4, slot_map, 0x8dc);
    GT_MEMBER(u32[8], timestamps, 0x910);
    GT_MEMBER(Ptr<Object_08B3E8B4>, throttle_state, 0x930);
    GT_MEMBER(u16, group_limit, 0x934);
    GT_MEMBER(u8, slot_kind, 0x936);
    GT_MEMBER(u16, scale, 0x938);
    GT_MEMBER(u32, record_id, 0x93c);
    GT_MEMBER(u32, current_value, 0x940);
    GT_MEMBER(u32, search_flag, 0x944);
    GT_MEMBER(s16[32], table_entries, 0x948);
    GT_MEMBER(u32, f988, 0x988);
    GT_MEMBER(u32, f98C, 0x98c);
    GT_MEMBER(u8, f990, 0x990);
    GT_MEMBER(u8, string_buffer, 0x998);
    GT_MEMBER(Object_08B40514_destination_address, destination_buffer, 0x9b8);
    GT_MEMBER(Object_08B3F7CC, list_entry, 0xbb8);
    GT_MEMBER(u32, size, 0xcd4);
};

GT_STRUCT(Object_08B088AC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B088AC, 0x4)
    GT_MEMBER(u32, held_object, 0x0);
};

GT_STRUCT(Object_08B2F44C_9D0, 0x98) {
    GT_STRUCT_BEGIN(Object_08B2F44C_9D0, 0x98)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_08B30660_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08B30660_slot, 0x8)
    GT_MEMBER(u32, key_low, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
};

GT_STRUCT(Object_08B2F1B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2F1B4, 0x4)
    GT_MEMBER(u32, block, 0x0);
};

GT_STRUCT(Object_08B2F44C_base, 0x9640) {
    GT_STRUCT_BEGIN(Object_08B2F44C_base, 0x9640)
    GT_MEMBER(u32, low, 0x9638);
    GT_MEMBER(u32, high, 0x963c);
};

GT_STRUCT(Object_08B2F44C, 0x19640) {
    GT_STRUCT_BEGIN(Object_08B2F44C, 0x19640)
    GT_MEMBER(u8, is_initialized, 0x4);
    GT_MEMBER(u8, is_enabled, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, pending, 0x8);
    GT_MEMBER(u32, matching_id, 0xc);
    GT_MEMBER(u32, send_count, 0x10);
    GT_MEMBER(u32, callback, 0x14);
    GT_MEMBER(u32, callback_arg, 0x18);
    GT_MEMBER(u8, name_buffer, 0x1c);
    GT_MEMBER(Object_08838DA8_1, mac_address, 0xa0);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u32, entry_count, 0x8f8);
    GT_MEMBER(Object_08B2F44C_9D0[15], member_slots, 0x9d0);
    GT_MEMBER(Object_08B30660_slot[16], slots, 0x95b8);
    GT_MEMBER(u32, time_low, 0x9638);
    GT_MEMBER(u32, time_high, 0x963c);
    GT_MEMBER(u32, start_low, 0x9640);
    GT_MEMBER(u32, start_high, 0x9644);
    GT_MEMBER(u8, is_timed, 0x9648);
    GT_MEMBER(Object_08B2F1B4, block_slot, 0x964c);
    GT_MEMBER(Object_08B2F44C_base, f10000, 0x10000);
};

GT_STRUCT(Object_08B2F1EC, 0x9650) {
    GT_STRUCT_BEGIN(Object_08B2F1EC, 0x9650)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u32, f8F8, 0x8f8);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x8fc);
    GT_MEMBER(u32, f12A8, 0x12a8);
    GT_MEMBER(u32, f12B0, 0x12b0);
    GT_MEMBER(u32, f12B4, 0x12b4);
    GT_MEMBER(u8, f12B8, 0x12b8);
    GT_MEMBER(u8, f95B8, 0x95b8);
    GT_MEMBER(Object_08B2F1B4, memory_block, 0x964c);
};

GT_STRUCT(Object_08B15FC0_address_reverse, 0x4) {
    GT_STRUCT_BEGIN(Object_08B15FC0_address_reverse, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B15FC0_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B15FC0_entry, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(Object_08B15FC0_address_reverse, f4, 0x4);
    GT_MEMBER(Object_08B15FC0_address_reverse, f8, 0x8);
    GT_MEMBER(Object_08B15FC0_address_reverse, fC, 0xc);
};

GT_STRUCT(Object_08B137E0_current, 0x8) {
    GT_STRUCT_BEGIN(Object_08B137E0_current, 0x8)
    GT_MEMBER(u32, current0, 0x0);
    GT_MEMBER(u32, current1, 0x4);
};

GT_STRUCT(Object_08B125F0_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B125F0_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0CE24>, owner, 0x4);
};

GT_STRUCT(Object_08B17E84, 0x8) {
    GT_STRUCT_BEGIN(Object_08B17E84, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08B1F928, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1F928, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886B5A4>, head, 0x4);
    GT_MEMBER(Ptr<Object_0886B5A4>, tail, 0x8);
};

GT_STRUCT(Object_08B1E97C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1E97C, 0x10)
    GT_MEMBER(Ptr<Object_08B1E9F0_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, buffer, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B784B0_result, 0x5c) {
    GT_STRUCT_BEGIN(Object_08B784B0_result, 0x5c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, flags, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08B783B8_result, 0x68) {
    GT_STRUCT_BEGIN(Object_08B783B8_result, 0x68)
    GT_MEMBER(Ptr<Object_08B783B8_result>, next, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08B784B0_result>, records, 0x8);
    GT_MEMBER(Object_08B784B0_result, record_data, 0xc);
};

GT_STRUCT(Object_08C5086C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5086C, 0xc)
    GT_MEMBER(Ptr<Object_08C50744>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C50744_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08B37C24_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B37C24_1, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, length, 0x4);
};

GT_STRUCT(Object_08B38E74_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08B38E74_vector, 0xc)
    GT_MEMBER(Ptr<Object_08C4F48C_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3E7FC_1, 0x50) {
    GT_STRUCT_BEGIN(Object_08B3E7FC_1, 0x50)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(Object_08B3F7CC, record, 0x12);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08C53CDC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C53CDC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5C450, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C450, 0x4)
    GT_MEMBER(Ptr<Object_08B5CC1C>, shared_reference, 0x0);
};

GT_STRUCT(Object_08B61528, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61528, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, handle, 0x0);
    GT_MEMBER(u8, is_open, 0x4);
};

GT_STRUCT(Object_08B61664, 0x4) {
    GT_STRUCT_BEGIN(Object_08B61664, 0x4)
    GT_MEMBER(Ptr<Object_08B7831C>, file, 0x0);
};

GT_STRUCT(Object_08B6166C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6166C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B61674, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61674, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, file, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B7B3C0_1, 0x1) {
    GT_STRUCT_BEGIN(Object_08B7B3C0_1, 0x1)
    GT_MEMBER(u8[1], f0, 0x0);
};

GT_STRUCT(Object_08B789A4_base_release_ungetc, 0x400) {
    GT_STRUCT_BEGIN(Object_08B789A4_base_release_ungetc, 0x400)
    GT_MEMBER(u8[2], pushback_buffer, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08B7B3C0_1, f3FD, 0x3fd);
};

GT_STRUCT(Object_08B733F0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B733F0, 0xc)
    GT_MEMBER(u32, target, 0x8);
};

GT_STRUCT(Object_08B7450C_output, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7450C_output, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B7721C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B7721C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B64C80, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64C80, 0x4)
    GT_MEMBER(Ptr<Object_08B64C80_descriptor>, descriptor, 0x0);
};

GT_STRUCT(Object_08B6543C_member, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6543C_member, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6534C, 0x88) {
    GT_STRUCT_BEGIN(Object_08B6534C, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B6534C_node>, callback_list, 0x18);
    GT_MEMBER(Object_08B6543C_member, inline_records, 0x24);
    GT_MEMBER(u32, capacity, 0x64);
    GT_MEMBER(Ptr<Object_08B6543C_member>, records, 0x68);
    GT_MEMBER(Object_08B5C450, locale, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(Ptr<Object_08C54C20_child>, child, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08B93CD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B93CD8, 0x4)
    GT_MEMBER(u32, string_data, 0x0);
};

GT_STRUCT(Object_08BBB450_slot, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBB450_slot, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBAA74_row, 0x60) {
    GT_STRUCT_BEGIN(Object_08BBAA74_row, 0x60)
    GT_MEMBER(s16, record_index, 0x2c);
};

GT_STRUCT(Object_08BBD1B8, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBD1B8, 0xc)
    GT_MEMBER(Ptr<Object_08BBD5F8>, head, 0x0);
    GT_MEMBER(Ptr<Object_08BBD5F8>, tail, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08BCF61C_head, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCF61C_head, 0x4)
    GT_MEMBER(Ptr<Object_08BCF61C_node>, f0, 0x0);
};

GT_STRUCT(Object_08BC3E48_to, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC3E48_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC728C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC728C_slot, 0x4)
    GT_MEMBER(u32, previous_value, 0x0);
};

GT_STRUCT(Object_08BCF958, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCF958, 0x4)
    GT_MEMBER(Ptr<Object_08BCF828>, control, 0x0);
};

GT_STRUCT(Object_08BD319C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD319C, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08BE5988, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE5988, 0x60)
    GT_MEMBER(Ptr<Object_08BE5988_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float[5], fC, 0xc);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08C11318_target_assign_part, 0x60) {
    GT_STRUCT_BEGIN(Object_08C11318_target_assign_part, 0x60)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE5CA4_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE5CA4_member, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE6244, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE6244, 0xc)
    GT_MEMBER(Ptr<Object_08BE7730>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BE7730_1>, end, 0x4);
    GT_MEMBER(Ptr<Object_08C10EE8_2>, capacity, 0x8);
};

GT_STRUCT(Object_08BE6BD4_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE6BD4_2, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08BEDD64, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEDD64, 0x8)
    GT_MEMBER(Ptr<Object_08BEDD64_next>, next, 0x0);
    GT_MEMBER(Ptr<Object_08BEDD64>, f4, 0x4);
};

GT_STRUCT(Object_08BEF140, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEF140, 0x4)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08C01C34, 0x18) {
    GT_STRUCT_BEGIN(Object_08C01C34, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C01C34_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_089C946C_node>, head, 0xc);
    GT_MEMBER(Ptr<Object_089C946C_node>, tail, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C22DDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C22DDC, 0xc)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C2C1FC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2C1FC, 0xc)
    GT_MEMBER(Ptr<Object_08C2B76C_2>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C2B76C_2>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C4F48C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F48C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C53F94, 0x84) {
    GT_STRUCT_BEGIN(Object_08C53F94, 0x84)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08B5C450, reference, 0x1c);
    GT_MEMBER(Object_08B61528, file, 0x24);
    GT_MEMBER(u32, mode, 0x2c);
    GT_MEMBER(u32[6], f30, 0x30);
    GT_MEMBER(u32[6], f48, 0x48);
    GT_MEMBER(u32[6], f60, 0x60);
    GT_MEMBER(u32, buffer_pointer, 0x78);
    GT_MEMBER(u32, buffer_size, 0x7c);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u8, f82, 0x82);
};

GT_STRUCT(Object_08C7863C, 0xa4) {
    GT_STRUCT_BEGIN(Object_08C7863C, 0xa4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B5C450, reference, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Object_08B61528, f24, 0x24);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08C78724, 0x88) {
    GT_STRUCT_BEGIN(Object_08C78724, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08C553B0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C553B0_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

}  // namespace gt::game
