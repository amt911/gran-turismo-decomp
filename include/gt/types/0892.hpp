// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08920064_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08920064_result, 0x4)
    GT_MEMBER(Ptr<Object_08920064_result_0>, method_table, 0x0);
};

GT_STRUCT(Object_08920064_result_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08920064_result_0, 0xc8)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_089201B4, 0x38) {
    GT_STRUCT_BEGIN(Object_089201B4, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, owner, 0x8);
    GT_MEMBER(Object_08926398, smoother, 0xc);
};

GT_STRUCT(Object_0892020C, 0x14) {
    GT_STRUCT_BEGIN(Object_0892020C, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
    GT_MEMBER(float, camera_roll, 0xc);
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_089202E4, 0x14) {
    GT_STRUCT_BEGIN(Object_089202E4, 0x14)
    GT_MEMBER(u32, pad_id, 0x8);
    GT_MEMBER(float, steering_value, 0xc);
    GT_MEMBER(u8, use_steering_value, 0x10);
};

GT_STRUCT(Object_089202E4_pad, 0x4) {
    GT_STRUCT_BEGIN(Object_089202E4_pad, 0x4)
    GT_MEMBER(Ptr<Object_089202E4_table>, table_pointer, 0x0);
};

GT_STRUCT(Object_089202E4_table, 0x34) {
    GT_STRUCT_BEGIN(Object_089202E4_table, 0x34)
    GT_MEMBER(u32, method_index, 0x30);
};

GT_STRUCT(Object_08920468, 0x38) {
    GT_STRUCT_BEGIN(Object_08920468, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
    GT_MEMBER(float, yaw, 0xc);
    GT_MEMBER(float, pitch, 0x10);
    GT_MEMBER(float, drift, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, translation_x, 0x1c);
    GT_MEMBER(float, translation_y, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, speed, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, animated, 0x35);
};

GT_STRUCT(Object_08920470_to, 0x10) {
    GT_STRUCT_BEGIN(Object_08920470_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08920470, 0x1e4) {
    GT_STRUCT_BEGIN(Object_08920470, 0x1e4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08920470_to, f10, 0x10);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f1E0, 0x1e0);
};

GT_STRUCT(Object_0892052C_pad, 0x4) {
    GT_STRUCT_BEGIN(Object_0892052C_pad, 0x4)
    GT_MEMBER(Ptr<Object_0892052C_table>, table_pointer, 0x0);
};

GT_STRUCT(Object_0892052C_table, 0x18) {
    GT_STRUCT_BEGIN(Object_0892052C_table, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0892063C, 0x10) {
    GT_STRUCT_BEGIN(Object_0892063C, 0x10)
    GT_MEMBER(Ptr<Object_0892063C_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0892063C_8>, f8, 0x8);
    GT_MEMBER(float, yaw, 0xc);
};

GT_STRUCT(Object_0892063C_0, 0x18) {
    GT_STRUCT_BEGIN(Object_0892063C_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0892063C_8, 0x24d) {
    GT_STRUCT_BEGIN(Object_0892063C_8, 0x24d)
    GT_MEMBER(u8, f24C, 0x24c);
};

GT_STRUCT(Object_0892331C_turn, 0x10) {
    GT_STRUCT_BEGIN(Object_0892331C_turn, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08920BA8, 0xf8) {
    GT_STRUCT_BEGIN(Object_08920BA8, 0xf8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, owner, 0x8);
    GT_MEMBER(Object_0892331C_turn, turn, 0xc);
    GT_MEMBER(Object_08926398[5], tilt_filters, 0x1c);
};

GT_STRUCT(Object_08920C68, 0x1d4) {
    GT_STRUCT_BEGIN(Object_08920C68, 0x1d4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_0891FC34_3>, owner, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[4], f30, 0x30);
    GT_MEMBER(Object_08926398[9], f40, 0x40);
    GT_MEMBER(u32, countdown, 0x1cc);
    GT_MEMBER(u8, f1D0, 0x1d0);
};

GT_STRUCT(Object_08920C68_11C, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_11C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_148, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_148, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_174, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_174, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_1A0, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_1A0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_40, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_40, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_6C, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_6C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_98, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_98, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_C4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08920C68_F0, 0xc) {
    GT_STRUCT_BEGIN(Object_08920C68_F0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08926440, 0x14) {
    GT_STRUCT_BEGIN(Object_08926440, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, rate, 0xc);
    GT_MEMBER(float, last_time, 0x10);
};

GT_STRUCT(Object_089248A8_result, 0x10) {
    GT_STRUCT_BEGIN(Object_089248A8_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08920E78_1, 0x2e8) {
    GT_STRUCT_BEGIN(Object_08920E78_1, 0x2e8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08926440, ground_x, 0x10);
    GT_MEMBER(Object_08926440, ground_y, 0x3c);
    GT_MEMBER(Object_08926398, f68, 0x68);
    GT_MEMBER(Object_08926398, f94, 0x94);
    GT_MEMBER(Object_08926440, pitch_slip, 0xc0);
    GT_MEMBER(Object_08926440, yaw_slip, 0xec);
    GT_MEMBER(Object_08926514, pitch_engine, 0x118);
    GT_MEMBER(Object_08926514, yaw_engine, 0x174);
    GT_MEMBER(Object_089248A8_result, f1D0, 0x1d0);
    GT_MEMBER(Object_08926398[6], filters, 0x1e0);
};

GT_STRUCT(Object_08920E78_1_264, 0x2c) {
    GT_STRUCT_BEGIN(Object_08920E78_1_264, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08920E78_sub, 0x4) {
    GT_STRUCT_BEGIN(Object_08920E78_sub, 0x4)
    GT_MEMBER(Ptr<Object_08920E78_sub_0>, table_pointer, 0x0);
};

GT_STRUCT(Object_08920E78_sub_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08920E78_sub_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08921088_filter, 0x4) {
    GT_STRUCT_BEGIN(Object_08921088_filter, 0x4)
    GT_MEMBER(Ptr<Object_08921088_filter_0>, table_pointer, 0x0);
};

GT_STRUCT(Object_08921088_filter_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08921088_filter_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089211A0, 0x30) {
    GT_STRUCT_BEGIN(Object_089211A0, 0x30)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
    GT_MEMBER(Vector4, angles, 0xc);
    GT_MEMBER(Vector4, rate, 0x1c);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_0892125C, 0x30) {
    GT_STRUCT_BEGIN(Object_0892125C, 0x30)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Vector4, orientation_vector, 0xc);
    GT_MEMBER(Vector4, rotation, 0x1c);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08921584_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08921584_object, 0x4)
    GT_MEMBER(Ptr<Object_08921584_object_0>, table_pointer, 0x0);
};

GT_STRUCT(Object_08921584_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08921584_object_0, 0x34)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08921AF0, 0x20) {
    GT_STRUCT_BEGIN(Object_08921AF0, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, default_flags, 0x1c);
};

GT_STRUCT(Object_08921D18_input, 0x4) {
    GT_STRUCT_BEGIN(Object_08921D18_input, 0x4)
    GT_MEMBER(Ptr<Object_08921D18_input_0>, table_pointer, 0x0);
};

GT_STRUCT(Object_08921D18_input_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08921D18_input_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08921E24_1, 0xb1) {
    GT_STRUCT_BEGIN(Object_08921E24_1, 0xb1)
    GT_MEMBER(u8, view_changed_flag, 0xb0);
};

GT_STRUCT(Object_08921E24_view, 0x4) {
    GT_STRUCT_BEGIN(Object_08921E24_view, 0x4)
    GT_MEMBER(Ptr<Object_08921E24_view_0>, f0, 0x0);
};

GT_STRUCT(Object_08921E24_view_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08921E24_view_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08922DF4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08922DF4_1, 0x18)
    GT_MEMBER(float, position_x, 0x0);
    GT_MEMBER(float, position_y, 0x4);
    GT_MEMBER(float, position_z, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08922DF4, 0x218) {
    GT_STRUCT_BEGIN(Object_08922DF4, 0x218)
    GT_MEMBER(Object_08922DF4_1, camera_pose, 0x200);
};

GT_STRUCT(Object_08922EB8_position, 0xc) {
    GT_STRUCT_BEGIN(Object_08922EB8_position, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, position_y, 0x4);
    GT_MEMBER(float, position_z, 0x8);
};

GT_STRUCT(Object_08922EB8_angles, 0xc) {
    GT_STRUCT_BEGIN(Object_08922EB8_angles, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, rotation_y, 0x4);
    GT_MEMBER(float, rotation_z, 0x8);
};

GT_STRUCT(Object_08922EB8_1, 0x5c) {
    GT_STRUCT_BEGIN(Object_08922EB8_1, 0x5c)
    GT_MEMBER(Object_08922EB8_position, position, 0x40);
    GT_MEMBER(Object_08922EB8_angles, f50, 0x50);
};

GT_STRUCT(Object_089230A4_1, 0x74) {
    GT_STRUCT_BEGIN(Object_089230A4_1, 0x74)
    GT_MEMBER(float, view_angle_degrees, 0x70);
};

GT_STRUCT(Object_0892331C_table, 0x18) {
    GT_STRUCT_BEGIN(Object_0892331C_table, 0x18)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0892331C_tuning, 0x2c) {
    GT_STRUCT_BEGIN(Object_0892331C_tuning, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, lift, 0x18);
    GT_MEMBER(float, pitch_gain, 0x28);
};

GT_STRUCT(Object_08923E0C_v0, 0xc) {
    GT_STRUCT_BEGIN(Object_08923E0C_v0, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, position_y, 0x4);
    GT_MEMBER(float, position_z, 0x8);
};

GT_STRUCT(Object_08923E0C_1, 0x58) {
    GT_STRUCT_BEGIN(Object_08923E0C_1, 0x58)
    GT_MEMBER(Object_08923E0C_v0, position, 0x40);
    GT_MEMBER(float, orientation_x, 0x50);
    GT_MEMBER(float, orientation_y, 0x54);
};

GT_STRUCT(Object_08924268_1, 0x58) {
    GT_STRUCT_BEGIN(Object_08924268_1, 0x58)
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, x_input, 0x50);
    GT_MEMBER(float, y_input, 0x54);
};

GT_STRUCT(Object_08924690_1, 0x74) {
    GT_STRUCT_BEGIN(Object_08924690_1, 0x74)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08924DB8_built, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v10, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v10, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v11, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v11, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v12, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v12, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v3, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v4, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v5, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v5, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v6, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v6, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v7, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v7, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v8, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_built_v9, 0x8) {
    GT_STRUCT_BEGIN(Object_08924DB8_built_v9, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08924DB8_first_quad, 0xc) {
    GT_STRUCT_BEGIN(Object_08924DB8_first_quad, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08924DB8_second_quad, 0xc) {
    GT_STRUCT_BEGIN(Object_08924DB8_second_quad, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08925BCC, 0x3c) {
    GT_STRUCT_BEGIN(Object_08925BCC, 0x3c)
    GT_MEMBER(u32, low_flag_bits, 0x30);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08925BFC, 0x28) {
    GT_STRUCT_BEGIN(Object_08925BFC, 0x28)
    GT_MEMBER(u32, flags, 0x24);
};

GT_STRUCT(Object_08925C1C, 0x30) {
    GT_STRUCT_BEGIN(Object_08925C1C, 0x30)
    GT_MEMBER(u32, flags, 0x2c);
};

GT_STRUCT(Object_08925C7C, 0x14) {
    GT_STRUCT_BEGIN(Object_08925C7C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08925CD4_part, 0xf8) {
    GT_STRUCT_BEGIN(Object_08925CD4_part, 0xf8)
    GT_MEMBER(u32, bit_flags, 0xf4);
};

GT_STRUCT(Object_08925D10_given, 0x2c) {
    GT_STRUCT_BEGIN(Object_08925D10_given, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08925D10_given_v2, 0x28) {
    GT_STRUCT_BEGIN(Object_08925D10_given_v2, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08925D10_seconds, 0x30) {
    GT_STRUCT_BEGIN(Object_08925D10_seconds, 0x30)
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_089299D0, 0x8) {
    GT_STRUCT_BEGIN(Object_089299D0, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08925D10_thirds, 0x34) {
    GT_STRUCT_BEGIN(Object_08925D10_thirds, 0x34)
    GT_MEMBER(Object_089299D0, thirds_data, 0x2c);
};

GT_STRUCT(Object_08925F98, 0x8) {
    GT_STRUCT_BEGIN(Object_08925F98, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0892623C_1>, f4, 0x4);
};

GT_STRUCT(Object_08925FE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08925FE4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08926008, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08926008, 0x1c4)
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u8, fB1, 0xb1);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u8, fBC, 0xbc);
    GT_MEMBER(u32, f1C0, 0x1c0);
};

GT_STRUCT(Object_0892607C, 0x1c4) {
    GT_STRUCT_BEGIN(Object_0892607C, 0x1c4)
    GT_MEMBER(u32, counter, 0x1c0);
};

GT_STRUCT(Object_089260C8, 0x4) {
    GT_STRUCT_BEGIN(Object_089260C8, 0x4)
    GT_MEMBER(Ptr<Object_089260C8_table>, table_pointer, 0x0);
};

GT_STRUCT(Object_089260C8_table, 0x48) {
    GT_STRUCT_BEGIN(Object_089260C8_table, 0x48)
    GT_MEMBER(u32, call_target, 0x44);
};

GT_STRUCT(Object_089260EC, 0x1e4) {
    GT_STRUCT_BEGIN(Object_089260EC, 0x1e4)
    GT_MEMBER(Ptr<Object_0891FC34_3>, f1E0, 0x1e0);
};

GT_STRUCT(Object_0892623C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0892623C_1, 0x4)
    GT_MEMBER(Ptr<Object_0892623C_1_0>, table_pointer, 0x0);
};

GT_STRUCT(Object_0892623C_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_0892623C_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089262EC, 0x8) {
    GT_STRUCT_BEGIN(Object_089262EC, 0x8)
    GT_MEMBER(Ptr<Object_089262EC_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089262EC_0, 0x10) {
    GT_STRUCT_BEGIN(Object_089262EC_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892632C, 0x8) {
    GT_STRUCT_BEGIN(Object_0892632C, 0x8)
    GT_MEMBER(Ptr<Object_0892632C_answer_2>, f0, 0x0);
    GT_MEMBER(u32, answer, 0x4);
};

GT_STRUCT(Object_0892632C_answer_2, 0x14) {
    GT_STRUCT_BEGIN(Object_0892632C_answer_2, 0x14)
    GT_MEMBER(u32, call_target, 0x10);
};

GT_STRUCT(Object_08926384, 0x10) {
    GT_STRUCT_BEGIN(Object_08926384, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08926398_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08926398_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08926488, 0x2c) {
    GT_STRUCT_BEGIN(Object_08926488, 0x2c)
    GT_MEMBER(Ptr<Object_08926488_answer>, f0, 0x0);
    GT_MEMBER(u32[3], f14, 0x14);
    GT_MEMBER(u32, scaled_value, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08926488_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08926488_1, 0x18)
    GT_MEMBER(u32[3], f0, 0x0);
    GT_MEMBER(float, frame_scaled_value, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08926488_answer, 0x14) {
    GT_STRUCT_BEGIN(Object_08926488_answer, 0x14)
    GT_MEMBER(u32, method_address, 0x10);
};

GT_STRUCT(Object_08926548, 0x2c) {
    GT_STRUCT_BEGIN(Object_08926548, 0x2c)
    GT_MEMBER(float, first_scaled_value, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08926564, 0x20) {
    GT_STRUCT_BEGIN(Object_08926564, 0x20)
    GT_MEMBER(float, start_value, 0xc);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, factor, 0x18);
    GT_MEMBER(float, divisor, 0x1c);
};

GT_STRUCT(Object_08926610, 0x2c) {
    GT_STRUCT_BEGIN(Object_08926610, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, current_value, 0x4);
    GT_MEMBER(float, previous_value, 0x8);
    GT_MEMBER(float, velocity, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, stiffness, 0x14);
    GT_MEMBER(float, damping, 0x18);
    GT_MEMBER(float, mass, 0x1c);
    GT_MEMBER(float, limit, 0x20);
    GT_MEMBER(float, cap, 0x24);
    GT_MEMBER(float, floor, 0x28);
};

GT_STRUCT(Object_0892675C_result, 0x10) {
    GT_STRUCT_BEGIN(Object_0892675C_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892675C, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0892675C, 0x1f4)
    GT_MEMBER(Object_0892675C_result, vector_result, 0x1e4);
};

GT_STRUCT(Object_0892675C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_0892675C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08926AB8, 0x1f4) {
    GT_STRUCT_BEGIN(Object_08926AB8, 0x1f4)
    GT_MEMBER(Ptr<Object_08926AB8_0>, method_table, 0x0);
    GT_MEMBER(Vector4, vector, 0x1e4);
};

GT_STRUCT(Object_08926AB8_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08926AB8_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08926AE0, 0x1f8) {
    GT_STRUCT_BEGIN(Object_08926AE0, 0x1f8)
    GT_MEMBER(Object_08926008, state_and_entries, 0x10);
    GT_MEMBER(u32, update_count, 0x1f4);
};

GT_STRUCT(Object_08926AE0_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08926AE0_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08926C2C, 0x1d4) {
    GT_STRUCT_BEGIN(Object_08926C2C, 0x1d4)
    GT_MEMBER(Object_08926008, f10, 0x10);
};

GT_STRUCT(Object_089271E8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089271E8_object, 0x4)
    GT_MEMBER(Ptr<Object_089271E8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_089271E8_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_089271E8_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08927278, 0x2184) {
    GT_STRUCT_BEGIN(Object_08927278, 0x2184)
    GT_MEMBER(u32[13], entries, 0x1f70);
    GT_MEMBER(u32, f1FA4, 0x1fa4);
    GT_MEMBER(u32, f1FB0, 0x1fb0);
    GT_MEMBER(u8, f2180, 0x2180);
};

GT_STRUCT(Object_089272FC, 0x2010) {
    GT_STRUCT_BEGIN(Object_089272FC, 0x2010)
    GT_MEMBER(Object_08925A90, f1FD4, 0x1fd4);
};

GT_STRUCT(Object_08927350_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08927350_entry, 0x8)
    GT_MEMBER(u32, record_id, 0x0);
};

GT_STRUCT(Object_08927350_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08927350_2, 0xc)
    GT_MEMBER(Object_08927350_entry, entry, 0x4);
};

GT_STRUCT(Object_08927440_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08927440_object, 0x4)
    GT_MEMBER(Ptr<Object_08927440_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08927440_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08927440_object_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089274C8_record, 0x8) {
    GT_STRUCT_BEGIN(Object_089274C8_record, 0x8)
    GT_MEMBER(Ptr<Object_08927148_1>, entry_index, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08927758_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08927758_object, 0x4)
    GT_MEMBER(Ptr<Object_08927758_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08927758_object_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08927758_object_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0892779C, 0x0) {
    GT_STRUCT_BEGIN(Object_0892779C, 0x0)
};

GT_STRUCT(Object_089277BC_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_089277BC_answer, 0x4)
    GT_MEMBER(Ptr<Object_089277BC_table>, method_table, 0x0);
};

GT_STRUCT(Object_089277BC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089277BC_table, 0xc)
    GT_MEMBER(u32, method_address, 0x8);
};

GT_STRUCT(Object_0892795C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0892795C_object, 0x4)
    GT_MEMBER(Ptr<Object_0892795C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0892795C_object_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_0892795C_object_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_089279E0_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_089279E0_answer, 0x4)
    GT_MEMBER(Ptr<Object_089279E0_table>, method_table, 0x0);
};

GT_STRUCT(Object_089279E0_table, 0x30) {
    GT_STRUCT_BEGIN(Object_089279E0_table, 0x30)
    GT_MEMBER(u32, method_address, 0x2c);
};

GT_STRUCT(Object_08927AC0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08927AC0_object, 0x4)
    GT_MEMBER(Ptr<Object_08927AC0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08927AC0_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08927AC0_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08927B04_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08927B04_child, 0x4)
    GT_MEMBER(Ptr<Object_08927B04_child_0>, method_table, 0x0);
};

GT_STRUCT(Object_08927B04_child_0, 0x44) {
    GT_STRUCT_BEGIN(Object_08927B04_child_0, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08927B84_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08927B84_object, 0x4)
    GT_MEMBER(Ptr<Object_08927B84_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08927B84_object_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08927B84_object_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08927EAC_found, 0x58) {
    GT_STRUCT_BEGIN(Object_08927EAC_found, 0x58)
    GT_MEMBER(u32, has_entry_data, 0x54);
};

GT_STRUCT(Object_089280F4_answer, 0x94) {
    GT_STRUCT_BEGIN(Object_089280F4_answer, 0x94)
    GT_MEMBER(float, raw_value, 0x90);
};

GT_STRUCT(Object_08928124_block, 0x98) {
    GT_STRUCT_BEGIN(Object_08928124_block, 0x98)
    GT_MEMBER(s32, record_value, 0x94);
};

GT_STRUCT(Object_08928154_answer, 0x9c) {
    GT_STRUCT_BEGIN(Object_08928154_answer, 0x9c)
    GT_MEMBER(float, record_value, 0x98);
};

GT_STRUCT(Object_08928174_answer, 0xa0) {
    GT_STRUCT_BEGIN(Object_08928174_answer, 0xa0)
    GT_MEMBER(float, f9C, 0x9c);
};

GT_STRUCT(Object_08928194_1, 0x20f0) {
    GT_STRUCT_BEGIN(Object_08928194_1, 0x20f0)
    GT_MEMBER(float, x, 0x20e4);
    GT_MEMBER(float, y, 0x20e8);
    GT_MEMBER(float, z, 0x20ec);
};

GT_STRUCT(Object_089281B8_1, 0x0) {
    GT_STRUCT_BEGIN(Object_089281B8_1, 0x0)
};

GT_STRUCT(Object_089282E0_record, 0xcd) {
    GT_STRUCT_BEGIN(Object_089282E0_record, 0xcd)
    GT_MEMBER(u8, mode, 0xcc);
};

GT_STRUCT(Object_08928794_record, 0xac) {
    GT_STRUCT_BEGIN(Object_08928794_record, 0xac)
    GT_MEMBER(float, fA8, 0xa8);
};

GT_STRUCT(Object_08928920_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08928920_record, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089289D0_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_089289D0_entry, 0x14)
    GT_MEMBER(u32, mode, 0x10);
};

GT_STRUCT(Object_08928A80_floats, 0x10) {
    GT_STRUCT_BEGIN(Object_08928A80_floats, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, first_y, 0x4);
    GT_MEMBER(u32, first_z, 0x8);
    GT_MEMBER(u32, first_w, 0xc);
};

GT_STRUCT(Object_08928A80_o, 0x4) {
    GT_STRUCT_BEGIN(Object_08928A80_o, 0x4)
    GT_MEMBER(Ptr<Object_08928A80_o_0>, method_table, 0x0);
};

GT_STRUCT(Object_08928A80_o_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08928A80_o_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08928A80_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08928A80_object, 0x4)
    GT_MEMBER(Ptr<Object_08928A80_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08928A80_object_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08928A80_object_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08928A80_scene, 0xc1) {
    GT_STRUCT_BEGIN(Object_08928A80_scene, 0xc1)
    GT_MEMBER(u8, fC0, 0xc0);
};

GT_STRUCT(Object_08928D44_block, 0x84) {
    GT_STRUCT_BEGIN(Object_08928D44_block, 0x84)
    GT_MEMBER(float, angle_degrees, 0x80);
};

GT_STRUCT(Object_08928D74_record, 0x8c) {
    GT_STRUCT_BEGIN(Object_08928D74_record, 0x8c)
    GT_MEMBER(float, wide_x, 0x84);
    GT_MEMBER(float, wide_y, 0x88);
};

GT_STRUCT(Object_08928E24_t0, 0x10) {
    GT_STRUCT_BEGIN(Object_08928E24_t0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089293E4, 0x10) {
    GT_STRUCT_BEGIN(Object_089293E4, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x4);
    GT_MEMBER(Ptr<Object_0891FC34_3>, lookup_object, 0x8);
    GT_MEMBER(u32, tertiary_method_table, 0xc);
};

GT_STRUCT(Object_089293E4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089293E4_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08929424_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08929424_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08929574_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08929574_1, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, scale_y, 0x4);
    GT_MEMBER(float, scale_z, 0x8);
};

GT_STRUCT(Object_08929574_found, 0xa8) {
    GT_STRUCT_BEGIN(Object_08929574_found, 0xa8)
    GT_MEMBER(float, uniform_scale, 0xa4);
};

GT_STRUCT(Object_08929620, 0x8) {
    GT_STRUCT_BEGIN(Object_08929620, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08929620_inner>, inner, 0x4);
};

GT_STRUCT(Object_08929620_inner, 0x2138) {
    GT_STRUCT_BEGIN(Object_08929620_inner, 0x2138)
    GT_MEMBER(u8, f2114, 0x2114);
    GT_MEMBER(u32, f2130, 0x2130);
    GT_MEMBER(u32, flags, 0x2134);
};

GT_STRUCT(Object_0892969C_record, 0x88) {
    GT_STRUCT_BEGIN(Object_0892969C_record, 0x88)
    GT_MEMBER(float, first_record_value, 0x84);
};

GT_STRUCT(Object_089296BC_record, 0x8c) {
    GT_STRUCT_BEGIN(Object_089296BC_record, 0x8c)
    GT_MEMBER(float, second_record_value, 0x88);
};

GT_STRUCT(Object_089296DC_given, 0xb0) {
    GT_STRUCT_BEGIN(Object_089296DC_given, 0xb0)
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_089296DC_record, 0xa8) {
    GT_STRUCT_BEGIN(Object_089296DC_record, 0xa8)
    GT_MEMBER(float, fA4, 0xa4);
};

GT_STRUCT(Object_089297D8_given, 0x74) {
    GT_STRUCT_BEGIN(Object_089297D8_given, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08929864_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08929864_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_089298A8, 0x8) {
    GT_STRUCT_BEGIN(Object_089298A8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089298C8, 0x3c) {
    GT_STRUCT_BEGIN(Object_089298C8, 0x3c)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_089298A8, f2C, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_0892991C, 0x3c) {
    GT_STRUCT_BEGIN(Object_0892991C, 0x3c)
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, first_low_byte, 0x16);
    GT_MEMBER(u8, first_byte1, 0x17);
    GT_MEMBER(u8, first_byte2, 0x18);
    GT_MEMBER(u8, first_high_byte, 0x19);
    GT_MEMBER(u8, second_low_byte, 0x1a);
    GT_MEMBER(u8, second_byte1, 0x1b);
    GT_MEMBER(u8, second_byte2, 0x1c);
    GT_MEMBER(u8, second_high_byte, 0x1d);
    GT_MEMBER(u8, second_last, 0x1e);
    GT_MEMBER(u8, last, 0x1f);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, held, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_089298A8, f2C, 0x2c);
    GT_MEMBER(u32, count, 0x34);
    GT_MEMBER(u32, tail_second, 0x38);
};

GT_STRUCT(Object_08929C50, 0x8) {
    GT_STRUCT_BEGIN(Object_08929C50, 0x8)
    GT_MEMBER(Ptr<Object_08929C50_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08929C78_1>, registry, 0x4);
};

GT_STRUCT(Object_08929C50_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08929C50_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08929C78_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08929C78_1, 0x8)
    GT_MEMBER(Ptr<Object_0892A1A0_result>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08929CD0_3, 0x24) {
    GT_STRUCT_BEGIN(Object_08929CD0_3, 0x24)
    GT_MEMBER(u32, hash_flags, 0x20);
};

GT_STRUCT(Object_08929D98, 0x8) {
    GT_STRUCT_BEGIN(Object_08929D98, 0x8)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08929E4C, 0x4) {
    GT_STRUCT_BEGIN(Object_08929E4C, 0x4)
    GT_MEMBER(Ptr<Object_08929E4C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08929E4C_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08929E4C_0, 0x1c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08929E9C, 0x4) {
    GT_STRUCT_BEGIN(Object_08929E9C, 0x4)
    GT_MEMBER(Ptr<Object_08929E9C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08929E9C_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08929E9C_0, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08929EEC, 0x8) {
    GT_STRUCT_BEGIN(Object_08929EEC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08929EF8, 0x8) {
    GT_STRUCT_BEGIN(Object_08929EF8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08929FD8_first, 0x8) {
    GT_STRUCT_BEGIN(Object_08929FD8_first, 0x8)
    GT_MEMBER(Ptr<Object_08929FD8_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08929D98>, entry, 0x4);
};

GT_STRUCT(Object_0892A0A4, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A0A4, 0x8)
    GT_MEMBER(Ptr<Object_0892A0A4_result>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_0892A0A4_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_0892A0A4_result, 0x1c)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_0892A0F8, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A0F8, 0x8)
    GT_MEMBER(Ptr<Object_0892A0F8_result>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_0892A0F8_result, 0x10) {
    GT_STRUCT_BEGIN(Object_0892A0F8_result, 0x10)
    GT_MEMBER(u16, key, 0x0);
};

GT_STRUCT(Object_0892A14C, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A14C, 0x8)
    GT_MEMBER(Ptr<Object_0892A14C_result>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892B268, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B268, 0x8)
    GT_MEMBER(Ptr<Object_0892B268_begin>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892AD90, 0x8) {
    GT_STRUCT_BEGIN(Object_0892AD90, 0x8)
    GT_MEMBER(Ptr<Object_0892AD90_cursor>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_0892A14C_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_0892A14C_result, 0x1c)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(Object_0892B268, parameter_commands, 0x4);
    GT_MEMBER(Object_0892AD90, change_pairs, 0x10);
};

GT_STRUCT(Object_0892A1A0_result, 0x10) {
    GT_STRUCT_BEGIN(Object_0892A1A0_result, 0x10)
    GT_MEMBER(u16, key, 0x0);
};

GT_STRUCT(Object_0892A1F4, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A1F4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892A1F4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A1F4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892A2B0, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A2B0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A2C0, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A2C0, 0xc)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BDDBA0_2>, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A2C0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A2C0_1, 0x8)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892A2C0_from, 0x2) {
    GT_STRUCT_BEGIN(Object_0892A2C0_from, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_0892A2C0_to, 0x2) {
    GT_STRUCT_BEGIN(Object_0892A2C0_to, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_0892A37C, 0x1c) {
    GT_STRUCT_BEGIN(Object_0892A37C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_0892A1F4, byte_range, 0x4);
    GT_MEMBER(Object_0892A2C0, byte_pairs, 0x10);
};

GT_STRUCT(Object_0892A37C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A37C_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A3C4, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A3C4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A3D4, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A3D4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A3E4, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A3E4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A3F4, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A3F4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A404, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A404, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A414, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A414, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A424, 0x1c) {
    GT_STRUCT_BEGIN(Object_0892A424, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_0892A414, f4, 0x4);
    GT_MEMBER(Object_0892A3E4, f10, 0x10);
};

GT_STRUCT(Object_0892A454, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A454, 0xc)
    GT_MEMBER(Ptr<Object_08BDE18C_2>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BDE44C_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_0892A454_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A454_1, 0x8)
    GT_MEMBER(u32, wanted_count, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_0892A58C, 0x10) {
    GT_STRUCT_BEGIN(Object_0892A58C, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(Object_0892A454, records, 0x4);
};

GT_STRUCT(Object_0892A58C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A58C_1, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892A5A4, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A5A4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A5E4, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A5E4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A5F4, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A5F4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A68C, 0x10) {
    GT_STRUCT_BEGIN(Object_0892A68C, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(Object_0892A454, f4, 0x4);
};

GT_STRUCT(Object_0892A698, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A698, 0xc)
    GT_MEMBER(Ptr<Object_0892A58C>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BDD878_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_0892A698_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0892A698_1, 0x8)
    GT_MEMBER(u32, wanted_count, 0x0);
    GT_MEMBER(Ptr<u32>, base, 0x4);
};

GT_STRUCT(Object_0892A7A4, 0x10) {
    GT_STRUCT_BEGIN(Object_0892A7A4, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(Object_0892A454, f4, 0x4);
};

GT_STRUCT(Object_0892A7B0, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A7B0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A7C0, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A7C0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A7D0, 0xc) {
    GT_STRUCT_BEGIN(Object_0892A7D0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892A7F0_2, 0xa) {
    GT_STRUCT_BEGIN(Object_0892A7F0_2, 0xa)
    GT_MEMBER(u16, key, 0x2);
    GT_MEMBER(Object_08B215B8_2, f4, 0x4);
};

GT_STRUCT(Object_0892B268_extra, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B268_extra, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892A7F0_3, 0x38) {
    GT_STRUCT_BEGIN(Object_0892A7F0_3, 0x38)
    GT_MEMBER(u8, flags, 0x0);
    GT_MEMBER(u8, kind, 0x1);
    GT_MEMBER(u8, count, 0x2);
    GT_MEMBER(u16, handle, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u16, first_capped_handle, 0x8);
    GT_MEMBER(u16, second_capped_half, 0xa);
    GT_MEMBER(u16, third_capped_half, 0xc);
    GT_MEMBER(u16, fourth_capped_half, 0xe);
    GT_MEMBER(u16, fifth_capped_handle, 0x10);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, parameter_flags, 0x14);
    GT_MEMBER(u32, record_bits, 0x20);
    GT_MEMBER(Object_0892B268_extra, extra, 0x2c);
    GT_MEMBER(u32, amount, 0x34);
};

GT_STRUCT(Object_0892A7F0_from, 0x10) {
    GT_STRUCT_BEGIN(Object_0892A7F0_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892A7F0_to, 0x10) {
    GT_STRUCT_BEGIN(Object_0892A7F0_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892AD90_cursor, 0x2) {
    GT_STRUCT_BEGIN(Object_0892AD90_cursor, 0x2)
    GT_MEMBER(u8, key, 0x0);
    GT_MEMBER(u8, id, 0x1);
};

GT_STRUCT(Object_0892AE14_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0892AE14_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, capped_value, 0x4);
};

GT_STRUCT(Object_0892B0A0, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B0A0, 0x8)
    GT_MEMBER(Ptr<Object_0892B0A0_cursor>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_0892B0A0_cursor, 0x2) {
    GT_STRUCT_BEGIN(Object_0892B0A0_cursor, 0x2)
    GT_MEMBER(u8, command, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_0892B180_2, 0xa) {
    GT_STRUCT_BEGIN(Object_0892B180_2, 0xa)
    GT_MEMBER(Object_08B21590, signed_entries, 0x4);
};

GT_STRUCT(Object_0892B268_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B268_answer, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892B268_begin, 0x2) {
    GT_STRUCT_BEGIN(Object_0892B268_begin, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_0892B410, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B410, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892B428, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B428, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0892B6B0, 0xe) {
    GT_STRUCT_BEGIN(Object_0892B6B0, 0xe)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_0892B724, 0x18) {
    GT_STRUCT_BEGIN(Object_0892B724, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_0892B758, 0x18) {
    GT_STRUCT_BEGIN(Object_0892B758, 0x18)
    GT_MEMBER(u32, previous_input, 0x0);
    GT_MEMBER(u8, enabled, 0x4);
    GT_MEMBER(u32, begin_index, 0x8);
    GT_MEMBER(u32, end_index, 0xc);
    GT_MEMBER(u32, current_index, 0x10);
    GT_MEMBER(u8, toggle_flag, 0x14);
    GT_MEMBER(u8, pressed_bit5, 0x15);
    GT_MEMBER(u8, pressed_bit6, 0x16);
    GT_MEMBER(u8, moved, 0x17);
};

GT_STRUCT(Object_0892B770, 0x5) {
    GT_STRUCT_BEGIN(Object_0892B770, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_0892B974_member, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B974_member, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, held, 0x4);
};

GT_STRUCT(Object_0892B974, 0x268) {
    GT_STRUCT_BEGIN(Object_0892B974, 0x268)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, source, 0x2c);
    GT_MEMBER(Object_08B242AC, queue, 0x40);
    GT_MEMBER(Object_0892B974_member, member, 0x260);
};

GT_STRUCT(Object_0892BA30_current, 0x9c) {
    GT_STRUCT_BEGIN(Object_0892BA30_current, 0x9c)
    GT_MEMBER(u32, resource, 0x0);
    GT_MEMBER(Object_0892B724, f78, 0x78);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_0892BB04_kept_v1, 0x98) {
    GT_STRUCT_BEGIN(Object_0892BB04_kept_v1, 0x98)
    GT_MEMBER(u32, held_object, 0x0);
    GT_MEMBER(Object_0892B428, f90, 0x90);
};

GT_STRUCT(Object_0892BB78, 0x264) {
    GT_STRUCT_BEGIN(Object_0892BB78, 0x264)
    GT_MEMBER(Ptr<Object_0892BB78_260>, f260, 0x260);
};

GT_STRUCT(Object_0892BB78_260, 0x0) {
    GT_STRUCT_BEGIN(Object_0892BB78_260, 0x0)
};

GT_STRUCT(Object_0892BB90, 0x264) {
    GT_STRUCT_BEGIN(Object_0892BB90, 0x264)
    GT_MEMBER(Ptr<Object_0892BB90_260>, f260, 0x260);
};

GT_STRUCT(Object_0892BB90_260, 0x0) {
    GT_STRUCT_BEGIN(Object_0892BB90_260, 0x0)
};

GT_STRUCT(Object_0892BB9C_record, 0x9c) {
    GT_STRUCT_BEGIN(Object_0892BB9C_record, 0x9c)
    GT_MEMBER(Ptr<Object_0892BCC0_object>, f0, 0x0);
    GT_MEMBER(Object_0892991C, input, 0x4);
    GT_MEMBER(u16, f40, 0x40);
    GT_MEMBER(u16, f5C, 0x5c);
    GT_MEMBER(u16, f5E, 0x5e);
    GT_MEMBER(u16, f60, 0x60);
    GT_MEMBER(Object_0892B758, f78, 0x78);
    GT_MEMBER(Object_0892B410, f90, 0x90);
    GT_MEMBER(u32, kind, 0x98);
};

GT_STRUCT(Object_0892BCC0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0892BCC0_object, 0x4)
    GT_MEMBER(Ptr<Object_0892BCC0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0892BCC0_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0892BCC0_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0892BF4C, 0x14) {
    GT_STRUCT_BEGIN(Object_0892BF4C, 0x14)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0892C4B8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_0892C4B8_1, 0x18)
    GT_MEMBER(Ptr<Object_088A5748_table>, method_table, 0x0);
    GT_MEMBER(u32, key_first, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_0892F868_target>, target, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0892C778, 0x8) {
    GT_STRUCT_BEGIN(Object_0892C778, 0x8)
    GT_MEMBER(Ptr<Object_08941D74_1>, f4, 0x4);
};

GT_STRUCT(Object_0892C790, 0xc) {
    GT_STRUCT_BEGIN(Object_0892C790, 0xc)
    GT_MEMBER(Ptr<Object_08941D74_1>, f8, 0x8);
};

GT_STRUCT(Object_0892C7A8, 0x10) {
    GT_STRUCT_BEGIN(Object_0892C7A8, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892C7B8, 0x14) {
    GT_STRUCT_BEGIN(Object_0892C7B8, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0892C810_1, 0x22) {
    GT_STRUCT_BEGIN(Object_0892C810_1, 0x22)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8[32], f2, 0x2);
};

GT_STRUCT(Object_0892C8DC_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_0892C8DC_entry, 0x8)
    GT_MEMBER(u32, name, 0x0);
};

GT_STRUCT(Object_0892C9F0_0_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_0892C9F0_0_v2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892C9F0_2, 0x6) {
    GT_STRUCT_BEGIN(Object_0892C9F0_2, 0x6)
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_0892CA0C_2, 0x25) {
    GT_STRUCT_BEGIN(Object_0892CA0C_2, 0x25)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_0892CB48_2, 0x76) {
    GT_STRUCT_BEGIN(Object_0892CB48_2, 0x76)
    GT_MEMBER(u16, f22, 0x22);
    GT_MEMBER(u16[24], f24, 0x24);
    GT_MEMBER(u8, bonus_b, 0x56);
    GT_MEMBER(u8, f57, 0x57);
    GT_MEMBER(u8, f58, 0x58);
    GT_MEMBER(u8, level_count, 0x59);
    GT_MEMBER(u8[24], f5A, 0x5a);
    GT_MEMBER(u8, f72, 0x72);
    GT_MEMBER(u8, f73, 0x73);
    GT_MEMBER(u8, f74, 0x74);
};

GT_STRUCT(Object_0892CD18_2, 0x14) {
    GT_STRUCT_BEGIN(Object_0892CD18_2, 0x14)
    GT_MEMBER(u16, handling_a, 0x0);
    GT_MEMBER(u16, handling_b, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
};

GT_STRUCT(Object_0892CD74_2, 0x2a) {
    GT_STRUCT_BEGIN(Object_0892CD74_2, 0x2a)
    GT_MEMBER(u16, f1E, 0x1e);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u8, last_valid_index, 0x24);
    GT_MEMBER(u8, f29, 0x29);
};

GT_STRUCT(Object_0892CDD4_2, 0x10) {
    GT_STRUCT_BEGIN(Object_0892CDD4_2, 0x10)
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, fF, 0xf);
};

GT_STRUCT(Object_0892CE18_2, 0x6) {
    GT_STRUCT_BEGIN(Object_0892CE18_2, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_0892CE74_2, 0x1e) {
    GT_STRUCT_BEGIN(Object_0892CE74_2, 0x1e)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8[4], f13, 0x13);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8[5], f18, 0x18);
};

GT_STRUCT(Object_0892CF40_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0892CF40_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0892CF9C_2, 0xa) {
    GT_STRUCT_BEGIN(Object_0892CF9C_2, 0xa)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, bonus_a, 0x8);
};

GT_STRUCT(Object_0892D108_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0892D108_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0892D164_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0892D164_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0892D1C0_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0892D1C0_2, 0xc)
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, bonus_a, 0xa);
};

GT_STRUCT(Object_0892D32C_2, 0x12) {
    GT_STRUCT_BEGIN(Object_0892D32C_2, 0x12)
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, bonus_a, 0x10);
    GT_MEMBER(u8, bonus_b, 0x11);
};

GT_STRUCT(Object_0892D3E0_2, 0x7) {
    GT_STRUCT_BEGIN(Object_0892D3E0_2, 0x7)
    GT_MEMBER(u8, handling_a_percent, 0x3);
    GT_MEMBER(u8, handling_b_percent, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
};

GT_STRUCT(Object_0892D47C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0892D47C_2, 0x8)
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_0892D520_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0892D520_2, 0x8)
    GT_MEMBER(u8, first_percent, 0x3);
    GT_MEMBER(u8, second_percent, 0x4);
    GT_MEMBER(u8, third_percent, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, fifth_percent, 0x7);
};

GT_STRUCT(Object_0892D648_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0892D648_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0892D6A4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0892D6A4_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0892D730_2, 0xb) {
    GT_STRUCT_BEGIN(Object_0892D730_2, 0xb)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, interpolation_start, 0x9);
    GT_MEMBER(u8, interpolation_end, 0xa);
};

GT_STRUCT(Object_0892DBB4_2, 0xa) {
    GT_STRUCT_BEGIN(Object_0892DBB4_2, 0xa)
    GT_MEMBER(u8, first_interpolation_step, 0x3);
    GT_MEMBER(u8, first_interpolation_start, 0x4);
    GT_MEMBER(u8, first_interpolation_end, 0x5);
    GT_MEMBER(u8, second_interpolation_step, 0x7);
    GT_MEMBER(u8, second_interpolation_start, 0x8);
    GT_MEMBER(u8, second_interpolation_end, 0x9);
};

GT_STRUCT(Object_0892DC20_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_0892DC20_2, 0x1c)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
};

GT_STRUCT(Object_0892E424_2, 0x34) {
    GT_STRUCT_BEGIN(Object_0892E424_2, 0x34)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
};

GT_STRUCT(Object_0892EEC0_block248, 0x10) {
    GT_STRUCT_BEGIN(Object_0892EEC0_block248, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892EEC0_block258, 0x38) {
    GT_STRUCT_BEGIN(Object_0892EEC0_block258, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0892EEC0_block300, 0x18) {
    GT_STRUCT_BEGIN(Object_0892EEC0_block300, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0892EEC0, 0x318) {
    GT_STRUCT_BEGIN(Object_0892EEC0, 0x318)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f1E8, 0x1e8);
    GT_MEMBER(Object_0892EEC0_block248, f248, 0x248);
    GT_MEMBER(Object_0892EEC0_block258, f258, 0x258);
    GT_MEMBER(u8, f290, 0x290);
    GT_MEMBER(Object_0892EEC0_block300, f300, 0x300);
};

GT_STRUCT(Object_0892EFB4, 0x318) {
    GT_STRUCT_BEGIN(Object_0892EFB4, 0x318)
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f1E8, 0x1e8);
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(u32, f24C, 0x24c);
    GT_MEMBER(u32, f250, 0x250);
    GT_MEMBER(u32, f254, 0x254);
    GT_MEMBER(u32, f258, 0x258);
    GT_MEMBER(u8, f290, 0x290);
    GT_MEMBER(u32, f300, 0x300);
    GT_MEMBER(u32, f304, 0x304);
    GT_MEMBER(u32, f308, 0x308);
    GT_MEMBER(u32, f30C, 0x30c);
    GT_MEMBER(u32, f310, 0x310);
    GT_MEMBER(u32, f314, 0x314);
};

GT_STRUCT(Object_0892F0A8_at_, 0x2) {
    GT_STRUCT_BEGIN(Object_0892F0A8_at_, 0x2)
    GT_MEMBER(u16, signed_value, 0x0);
};

GT_STRUCT(Object_0892F878_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_0892F878_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892F868_target_10, 0x10) {
    GT_STRUCT_BEGIN(Object_0892F868_target_10, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0892F868_target, 0x20) {
    GT_STRUCT_BEGIN(Object_0892F868_target, 0x20)
    GT_MEMBER(Object_0892F878_entry[1], entry, 0x0);
    GT_MEMBER(Object_0892F868_target_10[1], entries, 0x10);
};

GT_STRUCT(Object_0892FC20_1, 0x18) {
    GT_STRUCT_BEGIN(Object_0892FC20_1, 0x18)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, source_field, 0xc);
    GT_MEMBER(Ptr<u8>, guard, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

}  // namespace gt::game
