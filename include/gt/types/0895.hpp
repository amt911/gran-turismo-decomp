// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089506D8, 0x16a) {
    GT_STRUCT_BEGIN(Object_089506D8, 0x16a)
    GT_MEMBER(u8[2], f168, 0x168);
};

GT_STRUCT(Object_08950714_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08950714_1, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_0895077C_2, 0xd0) {
    GT_STRUCT_BEGIN(Object_0895077C_2, 0xd0)
    GT_MEMBER(u16, fCE, 0xce);
};

GT_STRUCT(Object_089511BC, 0x84) {
    GT_STRUCT_BEGIN(Object_089511BC, 0x84)
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u16[7], gear_ratios, 0x36);
    GT_MEMBER(u16[30], limit_bits, 0x44);
    GT_MEMBER(float[1], divisors, 0x80);
};

GT_STRUCT(Object_089511BC_1, 0xce) {
    GT_STRUCT_BEGIN(Object_089511BC_1, 0xce)
    GT_MEMBER(u16, final_drive_ratio, 0xcc);
};

GT_STRUCT(Object_089514A4_entry, 0x1e5) {
    GT_STRUCT_BEGIN(Object_089514A4_entry, 0x1e5)
    GT_MEMBER(u8, step_count, 0x1c8);
    GT_MEMBER(u8, extra_length, 0x1ca);
    GT_MEMBER(u8, f1CC, 0x1cc);
    GT_MEMBER(s8, shift, 0x1e2);
    GT_MEMBER(u8, f1E4, 0x1e4);
};

GT_STRUCT(Object_08951904, 0x4) {
    GT_STRUCT_BEGIN(Object_08951904, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0895190C, 0x4) {
    GT_STRUCT_BEGIN(Object_0895190C, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08951944, 0x110) {
    GT_STRUCT_BEGIN(Object_08951944, 0x110)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, per_hundred, 0x4);
    GT_MEMBER(float, fifth_ratio, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(float[1], f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u8, is_valid_range, 0x50);
    GT_MEMBER(float, low_value, 0x54);
    GT_MEMBER(float, high_value, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(u8, f64, 0x64);
    GT_MEMBER(float, before_value, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float[2], f70, 0x70);
    GT_MEMBER(float[2], f78, 0x78);
    GT_MEMBER(float[2], f80, 0x80);
    GT_MEMBER(float[2], f88, 0x88);
    GT_MEMBER(float[2], f90, 0x90);
    GT_MEMBER(float[2], f98, 0x98);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u8, fA9, 0xa9);
    GT_MEMBER(u8[2], fFC, 0xfc);
    GT_MEMBER(float[2], f100, 0x100);
    GT_MEMBER(float[2], f108, 0x108);
};

GT_STRUCT(Object_08951944_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08951944_1, 0x54)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8[3], factors, 0x6);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f2E, 0x2e);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f31, 0x31);
    GT_MEMBER(u8, low, 0x32);
    GT_MEMBER(u8, high, 0x33);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, f35, 0x35);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u8, after, 0x3b);
    GT_MEMBER(s16[2], f3C, 0x3c);
    GT_MEMBER(s16[2], f40, 0x40);
    GT_MEMBER(s16[2], f44, 0x44);
    GT_MEMBER(s16[2], f48, 0x48);
    GT_MEMBER(s16[2], f4C, 0x4c);
    GT_MEMBER(s16[2], f50, 0x50);
};

GT_STRUCT(Object_08951944_source, 0x2b) {
    GT_STRUCT_BEGIN(Object_08951944_source, 0x2b)
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f2A, 0x2a);
};

GT_STRUCT(Object_089525C0, 0xc) {
    GT_STRUCT_BEGIN(Object_089525C0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089525E0, 0xc) {
    GT_STRUCT_BEGIN(Object_089525E0, 0xc)
    GT_MEMBER(Ptr<Object_089525E0_object>, f8, 0x8);
};

GT_STRUCT(Object_089525E0_object, 0x6) {
    GT_STRUCT_BEGIN(Object_089525E0_object, 0x6)
    GT_MEMBER(s8, f5, 0x5);
};

GT_STRUCT(Object_08952A5C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08952A5C_1, 0x14)
    GT_MEMBER(float, start_value, 0x0);
    GT_MEMBER(float, brake, 0x4);
    GT_MEMBER(float, steering_angle, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08952B68_given, 0x2c) {
    GT_STRUCT_BEGIN(Object_08952B68_given, 0x2c)
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08952B68_params, 0x100) {
    GT_STRUCT_BEGIN(Object_08952B68_params, 0x100)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float[2], travel_scales, 0x4);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(float, pull_speed_scale, 0x10);
    GT_MEMBER(float, pull_offset, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(float, first_strength_coefficient, 0x1c);
    GT_MEMBER(float, second_strength_coefficient, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(u32, selection_word, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, first_velocity_coefficient, 0x30);
    GT_MEMBER(u32, transmission_word, 0x34);
    GT_MEMBER(float, second_travel_coefficient, 0x38);
    GT_MEMBER(float, second_velocity_coefficient, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
    GT_MEMBER(float, force_scale, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(float, speed_low, 0x54);
    GT_MEMBER(float, speed_high, 0x58);
    GT_MEMBER(float, initial_steer, 0x5c);
    GT_MEMBER(float, replacement_steer, 0x60);
    GT_MEMBER(u8, f64, 0x64);
    GT_MEMBER(float, second_speed_low, 0x68);
    GT_MEMBER(float, second_speed_high, 0x6c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u8, clamp_negative_shift, 0xa9);
    GT_MEMBER(u8[1], fFC, 0xfc);
};

GT_STRUCT(Object_08952B68_row, 0x10c) {
    GT_STRUCT_BEGIN(Object_08952B68_row, 0x10c)
    GT_MEMBER(float, fAC, 0xac);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(float, fEC, 0xec);
    GT_MEMBER(float, fF4, 0xf4);
    GT_MEMBER(float, f100, 0x100);
    GT_MEMBER(float, f108, 0x108);
};

GT_STRUCT(Object_08952B68_row_v2, 0x9c) {
    GT_STRUCT_BEGIN(Object_08952B68_row_v2, 0x9c)
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f98, 0x98);
};

GT_STRUCT(Object_08954560, 0x38) {
    GT_STRUCT_BEGIN(Object_08954560, 0x38)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08954618, 0x38) {
    GT_STRUCT_BEGIN(Object_08954618, 0x38)
    GT_MEMBER(float, wheel_x, 0x0);
    GT_MEMBER(float, wheel_z, 0x4);
    GT_MEMBER(float, wheel_y, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, kind, 0x2d);
    GT_MEMBER(u8, f2E, 0x2e);
    GT_MEMBER(u8, flags, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0895469C_point, 0x8) {
    GT_STRUCT_BEGIN(Object_0895469C_point, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_089547A0_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_089547A0_entry, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08954898_in, 0x8) {
    GT_STRUCT_BEGIN(Object_08954898_in, 0x8)
    GT_MEMBER(u8[2], f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08954898_o, 0x1c) {
    GT_STRUCT_BEGIN(Object_08954898_o, 0x1c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08954898_out, 0xdc) {
    GT_STRUCT_BEGIN(Object_08954898_out, 0xdc)
    GT_MEMBER(Object_08954898_o[6], f0, 0x0);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(float, angle_radians, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, start_value, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(float, fD8, 0xd8);
};

GT_STRUCT(Object_08954AEC_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08954AEC_record, 0x14)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08954AEC_row, 0x1c) {
    GT_STRUCT_BEGIN(Object_08954AEC_row, 0x1c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08954AEC_table, 0x74) {
    GT_STRUCT_BEGIN(Object_08954AEC_table, 0x74)
    GT_MEMBER(Object_08954AEC_row[2], state_rows, 0x0);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, upper_threshold, 0x70);
};

GT_STRUCT(Object_08954B78_state_at_, 0xc) {
    GT_STRUCT_BEGIN(Object_08954B78_state_at_, 0xc)
    GT_MEMBER(u8, speed_state, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08954E80_row, 0xdc) {
    GT_STRUCT_BEGIN(Object_08954E80_row, 0xdc)
    GT_MEMBER(float, start_value, 0xbc);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fD8, 0xd8);
};

GT_STRUCT(Object_08954F2C_table, 0xfc) {
    GT_STRUCT_BEGIN(Object_08954F2C_table, 0xfc)
    GT_MEMBER(u8, fF8, 0xf8);
    GT_MEMBER(u8, fF9, 0xf9);
    GT_MEMBER(u8, fFA, 0xfa);
    GT_MEMBER(u8, fFB, 0xfb);
};

GT_STRUCT(Object_08954FF8_wheel, 0xb0) {
    GT_STRUCT_BEGIN(Object_08954FF8_wheel, 0xb0)
    GT_MEMBER(float, slip, 0x34);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, temperature, 0xac);
};

GT_STRUCT(Object_08955140_entry, 0xb0) {
    GT_STRUCT_BEGIN(Object_08955140_entry, 0xb0)
    GT_MEMBER(float, temperature, 0xac);
};

GT_STRUCT(Object_08955140_table, 0x9c) {
    GT_STRUCT_BEGIN(Object_08955140_table, 0x9c)
    GT_MEMBER(float[1], temperature_values, 0x98);
};

GT_STRUCT(Object_089551BC_found, 0x38) {
    GT_STRUCT_BEGIN(Object_089551BC_found, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_089551E0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089551E0_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08955278, 0x10) {
    GT_STRUCT_BEGIN(Object_08955278, 0x10)
    GT_MEMBER(Ptr<Object_08955278_C>, fC, 0xc);
};

GT_STRUCT(Object_08955278_C, 0x148) {
    GT_STRUCT_BEGIN(Object_08955278_C, 0x148)
    GT_MEMBER(float, f144, 0x144);
};

GT_STRUCT(Object_08955290_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08955290_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, negated_y, 0x4);
    GT_MEMBER(u32, negated_x, 0x8);
};

GT_STRUCT(Object_089552B4, 0x10) {
    GT_STRUCT_BEGIN(Object_089552B4, 0x10)
    GT_MEMBER(Ptr<Object_089552B4_q>, fC, 0xc);
};

GT_STRUCT(Object_089552B4_q, 0x74) {
    GT_STRUCT_BEGIN(Object_089552B4_q, 0x74)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_089552C8, 0x10) {
    GT_STRUCT_BEGIN(Object_089552C8, 0x10)
    GT_MEMBER(Ptr<Object_089552C8_q>, fC, 0xc);
};

GT_STRUCT(Object_089552C8_q, 0x74) {
    GT_STRUCT_BEGIN(Object_089552C8_q, 0x74)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_089552DC, 0x10) {
    GT_STRUCT_BEGIN(Object_089552DC, 0x10)
    GT_MEMBER(Ptr<Object_089552DC_object>, fC, 0xc);
};

GT_STRUCT(Object_089552DC_object, 0xc) {
    GT_STRUCT_BEGIN(Object_089552DC_object, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08955324, 0xc) {
    GT_STRUCT_BEGIN(Object_08955324, 0xc)
    GT_MEMBER(Ptr<Object_08955324_object>, f8, 0x8);
};

GT_STRUCT(Object_08955324_object, 0x698) {
    GT_STRUCT_BEGIN(Object_08955324_object, 0x698)
    GT_MEMBER(u32, f690, 0x690);
    GT_MEMBER(u32, f694, 0x694);
};

GT_STRUCT(Object_08955340, 0xc) {
    GT_STRUCT_BEGIN(Object_08955340, 0xc)
    GT_MEMBER(Ptr<Object_08955340_8>, f8, 0x8);
};

GT_STRUCT(Object_08955340_8, 0x71c) {
    GT_STRUCT_BEGIN(Object_08955340_8, 0x71c)
    GT_MEMBER(float, f718, 0x718);
};

GT_STRUCT(Object_08955390, 0xc) {
    GT_STRUCT_BEGIN(Object_08955390, 0xc)
    GT_MEMBER(Ptr<Object_08955390_inner>, f8, 0x8);
};

GT_STRUCT(Object_08955390_inner, 0x69e) {
    GT_STRUCT_BEGIN(Object_08955390_inner, 0x69e)
    GT_MEMBER(u8, f69D, 0x69d);
};

GT_STRUCT(Object_0895539C, 0xc) {
    GT_STRUCT_BEGIN(Object_0895539C, 0xc)
    GT_MEMBER(Ptr<Object_0895539C_inner>, f8, 0x8);
};

GT_STRUCT(Object_0895539C_inner, 0x69f) {
    GT_STRUCT_BEGIN(Object_0895539C_inner, 0x69f)
    GT_MEMBER(u8, f69E, 0x69e);
};

GT_STRUCT(Object_089553A8, 0x10) {
    GT_STRUCT_BEGIN(Object_089553A8, 0x10)
    GT_MEMBER(Ptr<Object_089553A8_inner>, f8, 0x8);
    GT_MEMBER(Ptr<Object_089553A8_C>, fC, 0xc);
};

GT_STRUCT(Object_089553A8_s0, 0x11) {
    GT_STRUCT_BEGIN(Object_089553A8_s0, 0x11)
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_089553A8_C, 0x281) {
    GT_STRUCT_BEGIN(Object_089553A8_C, 0x281)
    GT_MEMBER(Object_089553A8_s0, f270, 0x270);
};

GT_STRUCT(Object_089553A8_inner, 0x733) {
    GT_STRUCT_BEGIN(Object_089553A8_inner, 0x733)
    GT_MEMBER(u8, count, 0x732);
};

GT_STRUCT(Object_089554A8_result, 0x24) {
    GT_STRUCT_BEGIN(Object_089554A8_result, 0x24)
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

GT_STRUCT(Object_08955730, 0xc) {
    GT_STRUCT_BEGIN(Object_08955730, 0xc)
    GT_MEMBER(Ptr<Object_08955730_member>, f8, 0x8);
};

GT_STRUCT(Object_08955730_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08955730_member, 0x4)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(s8, kind, 0x3);
};

GT_STRUCT(Object_08955774, 0x10) {
    GT_STRUCT_BEGIN(Object_08955774, 0x10)
    GT_MEMBER(Ptr<Object_08955774_q>, entity, 0x8);
    GT_MEMBER(Ptr<Object_0895F4EC_body_parts>, body_parts, 0xc);
};

GT_STRUCT(Object_08955774_q_618, 0xc) {
    GT_STRUCT_BEGIN(Object_08955774_q_618, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08955774_q, 0x750) {
    GT_STRUCT_BEGIN(Object_08955774_q, 0x750)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(u8, flags, 0xc);
    GT_MEMBER(float[3], position, 0x10);
    GT_MEMBER(Object_08955774_q_618[8], position_history, 0x618);
    GT_MEMBER(u8, sample_count, 0x678);
    GT_MEMBER(u8, f679, 0x679);
    GT_MEMBER(u8, state, 0x67a);
    GT_MEMBER(float, slipstream_total, 0x67c);
    GT_MEMBER(s16, f74C, 0x74c);
};

GT_STRUCT(Object_0895579C, 0xc) {
    GT_STRUCT_BEGIN(Object_0895579C, 0xc)
    GT_MEMBER(Ptr<Object_0895579C_owner>, f8, 0x8);
};

GT_STRUCT(Object_0895579C_owner, 0x74c) {
    GT_STRUCT_BEGIN(Object_0895579C_owner, 0x74c)
    GT_MEMBER(u8, f74B, 0x74b);
};

GT_STRUCT(Object_089557AC, 0xc) {
    GT_STRUCT_BEGIN(Object_089557AC, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089557E4, 0xc) {
    GT_STRUCT_BEGIN(Object_089557E4, 0xc)
    GT_MEMBER(Ptr<Object_089557E4_record>, f8, 0x8);
};

GT_STRUCT(Object_089557E4_record, 0x74e) {
    GT_STRUCT_BEGIN(Object_089557E4_record, 0x74e)
    GT_MEMBER(u8, f74B, 0x74b);
    GT_MEMBER(s16, f74C, 0x74c);
};

GT_STRUCT(Object_089557FC, 0xc) {
    GT_STRUCT_BEGIN(Object_089557FC, 0xc)
    GT_MEMBER(Ptr<Object_089557FC_inner>, f8, 0x8);
};

GT_STRUCT(Object_089557FC_inner, 0x74e) {
    GT_STRUCT_BEGIN(Object_089557FC_inner, 0x74e)
    GT_MEMBER(s16, f74C, 0x74c);
};

GT_STRUCT(Object_08955830, 0xc) {
    GT_STRUCT_BEGIN(Object_08955830, 0xc)
    GT_MEMBER(Ptr<Object_08955830_object>, f8, 0x8);
};

GT_STRUCT(Object_08955830_object, 0x710) {
    GT_STRUCT_BEGIN(Object_08955830_object, 0x710)
    GT_MEMBER(float, closeness, 0x700);
    GT_MEMBER(float, other_closeness, 0x70c);
};

GT_STRUCT(Object_08955A3C_entry, 0xfc) {
    GT_STRUCT_BEGIN(Object_08955A3C_entry, 0xfc)
    GT_MEMBER(float, blend, 0xf8);
};

GT_STRUCT(Object_08955A3C_table, 0xfc) {
    GT_STRUCT_BEGIN(Object_08955A3C_table, 0xfc)
    GT_MEMBER(float[1], blend_values, 0xf8);
};

GT_STRUCT(Object_08955AD0_records_C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08955AD0_records_C8, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08955AD0_records, 0xd4) {
    GT_STRUCT_BEGIN(Object_08955AD0_records, 0xd4)
    GT_MEMBER(Object_08955AD0_records_C8[1], wheel_records, 0xc8);
};

GT_STRUCT(Object_08955AD0_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08955AD0_vector, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08956470_second, 0x110) {
    GT_STRUCT_BEGIN(Object_08956470_second, 0x110)
    GT_MEMBER(float, scale, 0x10c);
};

GT_STRUCT(Object_089564F0, 0xc) {
    GT_STRUCT_BEGIN(Object_089564F0, 0xc)
    GT_MEMBER(Ptr<Object_089564F0_object>, f8, 0x8);
};

GT_STRUCT(Object_089564F0_object, 0x6c0) {
    GT_STRUCT_BEGIN(Object_089564F0_object, 0x6c0)
    GT_MEMBER(float, f6BC, 0x6bc);
};

GT_STRUCT(Object_08956508, 0xc) {
    GT_STRUCT_BEGIN(Object_08956508, 0xc)
    GT_MEMBER(Ptr<Object_08956508_record>, f8, 0x8);
};

GT_STRUCT(Object_08956508_record, 0xf) {
    GT_STRUCT_BEGIN(Object_08956508_record, 0xf)
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, fE, 0xe);
};

GT_STRUCT(Object_08956540_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_08956540_record, 0x1c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08956650_given, 0xd0) {
    GT_STRUCT_BEGIN(Object_08956650_given, 0xd0)
    GT_MEMBER(float, fCC, 0xcc);
};

GT_STRUCT(Object_08956650_record, 0x4c) {
    GT_STRUCT_BEGIN(Object_08956650_record, 0x4c)
    GT_MEMBER(float[1], far_values, 0x48);
};

GT_STRUCT(Object_08956758_result, 0x88) {
    GT_STRUCT_BEGIN(Object_08956758_result, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_089567C0_contact, 0x18) {
    GT_STRUCT_BEGIN(Object_089567C0_contact, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089567C0_record_C8, 0xc) {
    GT_STRUCT_BEGIN(Object_089567C0_record_C8, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089567C0_record, 0x110) {
    GT_STRUCT_BEGIN(Object_089567C0_record, 0x110)
    GT_MEMBER(u32[3], f34, 0x34);
    GT_MEMBER(u32[2], ground_pitch, 0x40);
    GT_MEMBER(u32[4], f48, 0x48);
    GT_MEMBER(u32[4], f58, 0x58);
    GT_MEMBER(u32[4], f68, 0x68);
    GT_MEMBER(u32[4], f78, 0x78);
    GT_MEMBER(u32[4], f88, 0x88);
    GT_MEMBER(u32[4], f98, 0x98);
    GT_MEMBER(u32[4], fA8, 0xa8);
    GT_MEMBER(u32[4], fB8, 0xb8);
    GT_MEMBER(Object_089567C0_record_C8[4], fC8, 0xc8);
    GT_MEMBER(u32[4], fF8, 0xf8);
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_089567C0_wheel, 0xfc) {
    GT_STRUCT_BEGIN(Object_089567C0_wheel, 0xfc)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fF8, 0xf8);
};

GT_STRUCT(Object_08956930_entry, 0x58) {
    GT_STRUCT_BEGIN(Object_08956930_entry, 0x58)
    GT_MEMBER(float, lean_value, 0x54);
};

GT_STRUCT(Object_08956B20_entry, 0x38) {
    GT_STRUCT_BEGIN(Object_08956B20_entry, 0x38)
    GT_MEMBER(float, angle_offset, 0x20);
    GT_MEMBER(float, weighted_angle, 0x34);
};

GT_STRUCT(Object_08956E9C, 0xc) {
    GT_STRUCT_BEGIN(Object_08956E9C, 0xc)
    GT_MEMBER(Ptr<Object_08956E9C_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08956E9C_state>, state, 0x8);
};

GT_STRUCT(Object_08956E9C_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08956E9C_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08956E9C_state, 0x74e) {
    GT_STRUCT_BEGIN(Object_08956E9C_state, 0x74e)
    GT_MEMBER(u8, f74B, 0x74b);
    GT_MEMBER(s16, counter, 0x74c);
};

GT_STRUCT(Object_08957044_entry, 0x2) {
    GT_STRUCT_BEGIN(Object_08957044_entry, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, high_threshold, 0x1);
};

GT_STRUCT(Object_08957154_q, 0x738) {
    GT_STRUCT_BEGIN(Object_08957154_q, 0x738)
    GT_MEMBER(u8, f512, 0x512);
    GT_MEMBER(float, f534, 0x534);
    GT_MEMBER(float, f5E0, 0x5e0);
    GT_MEMBER(u8, f5F9, 0x5f9);
    GT_MEMBER(u8, f69D, 0x69d);
    GT_MEMBER(u8, shift_light_flag, 0x737);
};

GT_STRUCT(Object_089571E0_table, 0x7) {
    GT_STRUCT_BEGIN(Object_089571E0_table, 0x7)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, five_value, 0x5);
    GT_MEMBER(u8, six_value, 0x6);
};

GT_STRUCT(Object_089572C4_params, 0xc) {
    GT_STRUCT_BEGIN(Object_089572C4_params, 0xc)
    GT_MEMBER(float, low_gain, 0x4);
    GT_MEMBER(float, base_grip, 0x8);
};

GT_STRUCT(Object_08957924, 0x120) {
    GT_STRUCT_BEGIN(Object_08957924, 0x120)
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(u16, f11E, 0x11e);
};

GT_STRUCT(Object_089582F8, 0x18) {
    GT_STRUCT_BEGIN(Object_089582F8, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08958354_source, 0x6) {
    GT_STRUCT_BEGIN(Object_08958354_source, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_08958354_target, 0x18) {
    GT_STRUCT_BEGIN(Object_08958354_target, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08958410_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08958410_record, 0x18)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(float, max_value, 0xc);
    GT_MEMBER(float, low_threshold, 0x10);
    GT_MEMBER(float, high_threshold, 0x14);
};

GT_STRUCT(Object_08958410_result, 0xea) {
    GT_STRUCT_BEGIN(Object_08958410_result, 0xea)
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_089584F4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089584F4_table, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, limit, 0x4);
    GT_MEMBER(float, rate, 0x8);
};

GT_STRUCT(Object_0895861C_wheel, 0xd0) {
    GT_STRUCT_BEGIN(Object_0895861C_wheel, 0xd0)
    GT_MEMBER(float, load_offset, 0xcc);
};

GT_STRUCT(Object_08958974_motion, 0xc) {
    GT_STRUCT_BEGIN(Object_08958974_motion, 0xc)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08958974_table, 0x70) {
    GT_STRUCT_BEGIN(Object_08958974_table, 0x70)
    GT_MEMBER(float, low_speed_threshold, 0x50);
    GT_MEMBER(float, high_speed_threshold, 0x54);
    GT_MEMBER(float, high_speed_span_scale, 0x58);
    GT_MEMBER(float, mid_speed_span_scale, 0x5c);
    GT_MEMBER(float, high_speed_gain, 0x60);
    GT_MEMBER(float, mid_speed_gain, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, mid_speed_low, 0x6c);
};

GT_STRUCT(Object_08958B94_record, 0x9) {
    GT_STRUCT_BEGIN(Object_08958B94_record, 0x9)
    GT_MEMBER(u8, feedback_flag, 0x8);
};

GT_STRUCT(Object_08958D50_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08958D50_record, 0xc)
    GT_MEMBER(Ptr<Object_08958D50_record_8>, f8, 0x8);
};

GT_STRUCT(Object_08958D50_record_8, 0x4) {
    GT_STRUCT_BEGIN(Object_08958D50_record_8, 0x4)
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_089590A4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089590A4_table, 0xc)
    GT_MEMBER(u32, callback, 0x8);
};

GT_STRUCT(Object_0895936C_block, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895936C_block, 0xa0)
    GT_MEMBER(u32, entry_value, 0x9c);
};

GT_STRUCT(Object_0895A0D8_1, 0x34) {
    GT_STRUCT_BEGIN(Object_0895A0D8_1, 0x34)
    GT_MEMBER(u32, sample_time, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, packed_angles, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(float[2], position, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float[2], f14, 0x14);
    GT_MEMBER(float, body_yaw_rate, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u16[2], f2C, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
};

GT_STRUCT(Object_08959704_2, 0x34) {
    GT_STRUCT_BEGIN(Object_08959704_2, 0x34)
    GT_MEMBER(u32, sample_time, 0x0);
    GT_MEMBER(u8, animation_reference, 0x7);
    GT_MEMBER(float, angle, 0x10);
    GT_MEMBER(float, side, 0x14);
    GT_MEMBER(float, forward, 0x18);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_089593B8, 0xd4) {
    GT_STRUCT_BEGIN(Object_089593B8, 0xd4)
    GT_MEMBER(u32, start_id, 0x0);
    GT_MEMBER(Object_0895A0D8_1, first_sample, 0x4);
    GT_MEMBER(u32, second_timestamp, 0x38);
    GT_MEMBER(Object_08959704_2, second_sample, 0x3c);
    GT_MEMBER(u32, start_time, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, used_before, 0x75);
    GT_MEMBER(u8, f76, 0x76);
    GT_MEMBER(u8, f77, 0x77);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u32[3], f7C, 0x7c);
    GT_MEMBER(u32[3], f8C, 0x8c);
    GT_MEMBER(u32, stop, 0x9c);
    GT_MEMBER(u32, state, 0xa0);
    GT_MEMBER(u32, count, 0xa4);
    GT_MEMBER(u32, record_count, 0xa8);
    GT_MEMBER(u32, total_left, 0xac);
    GT_MEMBER(u32, max_left, 0xb0);
    GT_MEMBER(u32, large_left_count, 0xb4);
    GT_MEMBER(u32, total_moved, 0xb8);
    GT_MEMBER(u32, max_moved, 0xbc);
    GT_MEMBER(u32, large_moved_count, 0xc0);
    GT_MEMBER(u32, total_earlier, 0xc4);
    GT_MEMBER(u32, max_earlier, 0xc8);
    GT_MEMBER(u32, since_first, 0xcc);
    GT_MEMBER(u32, large_earlier_count, 0xd0);
};

GT_STRUCT(Object_089594D8_base, 0x24) {
    GT_STRUCT_BEGIN(Object_089594D8_base, 0x24)
    GT_MEMBER(u8, count, 0x8);
    GT_MEMBER(u8, used_percent, 0x9);
    GT_MEMBER(u8, percent, 0xb);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f23, 0x23);
};

GT_STRUCT(Object_089596B0_answer, 0x79) {
    GT_STRUCT_BEGIN(Object_089596B0_answer, 0x79)
    GT_MEMBER(u8, entry_countdown, 0x78);
};

GT_STRUCT(Object_089596D4_owner, 0x79) {
    GT_STRUCT_BEGIN(Object_089596D4_owner, 0x79)
    GT_MEMBER(u8, f78, 0x78);
};

GT_STRUCT(Object_08959704_1, 0x34) {
    GT_STRUCT_BEGIN(Object_08959704_1, 0x34)
    GT_MEMBER(float[2], current_value, 0x8);
    GT_MEMBER(float, position, 0x10);
    GT_MEMBER(float[2], f14, 0x14);
    GT_MEMBER(float, spin, 0x1c);
    GT_MEMBER(float, speed_x, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, spin_increment, 0x28);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_089599F0_settings, 0x78) {
    GT_STRUCT_BEGIN(Object_089599F0_settings, 0x78)
    GT_MEMBER(u8, boost_value, 0x77);
};

GT_STRUCT(Object_08959B58_given, 0x98) {
    GT_STRUCT_BEGIN(Object_08959B58_given, 0x98)
    GT_MEMBER(float[3], f7C, 0x7c);
    GT_MEMBER(float[3], f8C, 0x8c);
};

GT_STRUCT(Object_08959C9C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08959C9C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08959EE4_answer_2, 0xa4) {
    GT_STRUCT_BEGIN(Object_08959EE4_answer_2, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08959F1C_answer_2, 0xa4) {
    GT_STRUCT_BEGIN(Object_08959F1C_answer_2, 0xa4)
    GT_MEMBER(u32, entry_state, 0xa0);
};

GT_STRUCT(Object_0895A004_car, 0x77) {
    GT_STRUCT_BEGIN(Object_0895A004_car, 0x77)
    GT_MEMBER(u8, entry_counter, 0x76);
};

GT_STRUCT(Object_0895A050_block, 0xc) {
    GT_STRUCT_BEGIN(Object_0895A050_block, 0xc)
    GT_MEMBER(Ptr<Object_0895A050_block_8>, f8, 0x8);
};

GT_STRUCT(Object_0895A050_block_8, 0x4) {
    GT_STRUCT_BEGIN(Object_0895A050_block_8, 0x4)
    GT_MEMBER(s8, f3, 0x3);
};

GT_STRUCT(Object_0895A0D8_animation, 0x88) {
    GT_STRUCT_BEGIN(Object_0895A0D8_animation, 0x88)
    GT_MEMBER(u8, f76, 0x76);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_0895A0D8_entry, 0x90) {
    GT_STRUCT_BEGIN(Object_0895A0D8_entry, 0x90)
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
};

GT_STRUCT(Object_0895A0D8_state, 0x708) {
    GT_STRUCT_BEGIN(Object_0895A0D8_state, 0x708)
    GT_MEMBER(u8, animation_index, 0x0);
    GT_MEMBER(float[2], f10, 0x10);
    GT_MEMBER(float, angle, 0x520);
    GT_MEMBER(float, first_angle, 0x534);
    GT_MEMBER(float, second_angle, 0x538);
    GT_MEMBER(u16, f58E, 0x58e);
    GT_MEMBER(u8, level, 0x5f8);
    GT_MEMBER(u8, flags, 0x5f9);
    GT_MEMBER(float[2], f6CC, 0x6cc);
    GT_MEMBER(float, f6F8, 0x6f8);
    GT_MEMBER(float, f704, 0x704);
};

GT_STRUCT(Object_0895A2F8_base, 0x1408) {
    GT_STRUCT_BEGIN(Object_0895A2F8_base, 0x1408)
    GT_MEMBER(float, constant, 0x13d8);
    GT_MEMBER(float, per_speed_squared, 0x1404);
};

GT_STRUCT(Object_0895A2F8_entry, 0x2d) {
    GT_STRUCT_BEGIN(Object_0895A2F8_entry, 0x2d)
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_0895A2F8_entry_v3, 0x2d) {
    GT_STRUCT_BEGIN(Object_0895A2F8_entry_v3, 0x2d)
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_0895A2F8_lane, 0xea) {
    GT_STRUCT_BEGIN(Object_0895A2F8_lane, 0xea)
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_0895A2F8_wheel, 0x90) {
    GT_STRUCT_BEGIN(Object_0895A2F8_wheel, 0x90)
    GT_MEMBER(u8, f53, 0x53);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
};

GT_STRUCT(Object_0895B454_target, 0x4c) {
    GT_STRUCT_BEGIN(Object_0895B454_target, 0x4c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
};

GT_STRUCT(Object_0895B8C4_first, 0x38) {
    GT_STRUCT_BEGIN(Object_0895B8C4_first, 0x38)
    GT_MEMBER(float, before_value, 0x34);
};

GT_STRUCT(Object_0895B8C4_second, 0x38) {
    GT_STRUCT_BEGIN(Object_0895B8C4_second, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895B8C4_table, 0x4c) {
    GT_STRUCT_BEGIN(Object_0895B8C4_table, 0x4c)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, band_bound_a, 0x34);
    GT_MEMBER(float, band_bound_b, 0x38);
    GT_MEMBER(u32, second_ramp_enabled, 0x3c);
    GT_MEMBER(u32, second_scale_select, 0x40);
    GT_MEMBER(float, band_bound_c, 0x44);
    GT_MEMBER(float, band_bound_d, 0x48);
};

GT_STRUCT(Object_0895BFC4_entry_w, 0x8) {
    GT_STRUCT_BEGIN(Object_0895BFC4_entry_w, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0895BFC4_s0, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895BFC4_s0, 0xa0)
    GT_MEMBER(float, factor, 0x34);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, net_torque, 0x9c);
};

GT_STRUCT(Object_0895C0C8_entry, 0x94) {
    GT_STRUCT_BEGIN(Object_0895C0C8_entry, 0x94)
    GT_MEMBER(float, wheel_value, 0x90);
};

GT_STRUCT(Object_0895C140_first, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895C140_first, 0xa0)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f9C, 0x9c);
};

GT_STRUCT(Object_0895C140_second, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895C140_second, 0xa0)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, torque, 0x9c);
};

GT_STRUCT(Object_0895C394_given, 0x94) {
    GT_STRUCT_BEGIN(Object_0895C394_given, 0x94)
    GT_MEMBER(float, f90, 0x90);
};

GT_STRUCT(Object_0895C394_given_v2, 0x94) {
    GT_STRUCT_BEGIN(Object_0895C394_given_v2, 0x94)
    GT_MEMBER(float, f90, 0x90);
};

GT_STRUCT(Object_0895C394_given_v3, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895C394_given_v3, 0xa0)
    GT_MEMBER(float, f9C, 0x9c);
};

GT_STRUCT(Object_0895C394_wheel, 0x54) {
    GT_STRUCT_BEGIN(Object_0895C394_wheel, 0x54)
    GT_MEMBER(u8, f53, 0x53);
};

GT_STRUCT(Object_0895D7CC_base_table_value, 0xac) {
    GT_STRUCT_BEGIN(Object_0895D7CC_base_table_value, 0xac)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(float[1], fA8, 0xa8);
};

GT_STRUCT(Object_0895D7CC_entry_cursor, 0x15) {
    GT_STRUCT_BEGIN(Object_0895D7CC_entry_cursor, 0x15)
    GT_MEMBER(u8[1], f14, 0x14);
};

GT_STRUCT(Object_0895D7CC_first, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895D7CC_first, 0xa0)
    GT_MEMBER(float, torque, 0x9c);
};

GT_STRUCT(Object_0895D7CC_given, 0x38) {
    GT_STRUCT_BEGIN(Object_0895D7CC_given, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895D7CC_given_v2, 0x38) {
    GT_STRUCT_BEGIN(Object_0895D7CC_given_v2, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895D7CC_one, 0x38) {
    GT_STRUCT_BEGIN(Object_0895D7CC_one, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895D7CC_one_v2, 0x38) {
    GT_STRUCT_BEGIN(Object_0895D7CC_one_v2, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895D7CC_record, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895D7CC_record, 0xa0)
    GT_MEMBER(float, switch_value, 0x90);
    GT_MEMBER(float, f9C, 0x9c);
};

GT_STRUCT(Object_0895D7CC_scale_base, 0xd4) {
    GT_STRUCT_BEGIN(Object_0895D7CC_scale_base, 0xd4)
    GT_MEMBER(float[2], f1C, 0x1c);
    GT_MEMBER(float[2], f24, 0x24);
    GT_MEMBER(float[41], f2C, 0x2c);
    GT_MEMBER(float[1], fD0, 0xd0);
};

GT_STRUCT(Object_0895D7CC_scale_base_table_value, 0xac) {
    GT_STRUCT_BEGIN(Object_0895D7CC_scale_base_table_value, 0xac)
    GT_MEMBER(float[1], fA8, 0xa8);
};

GT_STRUCT(Object_0895D7CC_second, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895D7CC_second, 0xa0)
    GT_MEMBER(float, torque, 0x9c);
};

GT_STRUCT(Object_0895D7CC_target, 0x38) {
    GT_STRUCT_BEGIN(Object_0895D7CC_target, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895D7CC_two, 0x38) {
    GT_STRUCT_BEGIN(Object_0895D7CC_two, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895D7CC_two_v2, 0x38) {
    GT_STRUCT_BEGIN(Object_0895D7CC_two_v2, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0895DC78, 0xc) {
    GT_STRUCT_BEGIN(Object_0895DC78, 0xc)
    GT_MEMBER(Ptr<Object_0895DC78_member>, f8, 0x8);
};

GT_STRUCT(Object_0895DC78_member, 0x5) {
    GT_STRUCT_BEGIN(Object_0895DC78_member, 0x5)
    GT_MEMBER(u8, kind, 0x4);
};

GT_STRUCT(Object_0895DEC8_entry, 0x168) {
    GT_STRUCT_BEGIN(Object_0895DEC8_entry, 0x168)
    GT_MEMBER(float, f164, 0x164);
};

GT_STRUCT(Object_0895DEC8_sample, 0xec) {
    GT_STRUCT_BEGIN(Object_0895DEC8_sample, 0xec)
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u8, column, 0xe9);
};

GT_STRUCT(Object_0895E6A8_1, 0x9) {
    GT_STRUCT_BEGIN(Object_0895E6A8_1, 0x9)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, negative_slip_threshold, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0895E6A8_table, 0x110) {
    GT_STRUCT_BEGIN(Object_0895E6A8_table, 0x110)
    GT_MEMBER(u8, f10A, 0x10a);
    GT_MEMBER(u8, f10E, 0x10e);
    GT_MEMBER(u8, f10F, 0x10f);
};

GT_STRUCT(Object_0895EB5C_element, 0xf0) {
    GT_STRUCT_BEGIN(Object_0895EB5C_element, 0xf0)
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(float, coefficient, 0xa8);
    GT_MEMBER(u8, surface_index, 0xe9);
    GT_MEMBER(u8, fED, 0xed);
};

GT_STRUCT(Object_0895EC4C_wheel, 0xf0) {
    GT_STRUCT_BEGIN(Object_0895EC4C_wheel, 0xf0)
    GT_MEMBER(float, slip, 0x34);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, wear, 0xa4);
    GT_MEMBER(u8, surface_index, 0xe9);
    GT_MEMBER(u8, fED, 0xed);
};

GT_STRUCT(Object_0895EEF8, 0x60) {
    GT_STRUCT_BEGIN(Object_0895EEF8, 0x60)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, inverse, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, divisor, 0x20);
    GT_MEMBER(Object_0894161C, f24, 0x24);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(Object_0894161C, f40, 0x40);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(Object_0894161C, f54, 0x54);
};

GT_STRUCT(Object_0895EEF8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0895EEF8_1, 0xc)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_0895F0F0, 0x1c) {
    GT_STRUCT_BEGIN(Object_0895F0F0, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0895F0F8, 0x30) {
    GT_STRUCT_BEGIN(Object_0895F0F8, 0x30)
    GT_MEMBER(float, scale_factor, 0x10);
    GT_MEMBER(Object_0894161C, curve, 0x24);
};

GT_STRUCT(Object_0895F174, 0xc) {
    GT_STRUCT_BEGIN(Object_0895F174, 0xc)
    GT_MEMBER(Ptr<Object_0895F174_source>, source, 0x8);
};

GT_STRUCT(Object_0895F174_source, 0x1c) {
    GT_STRUCT_BEGIN(Object_0895F174_source, 0x1c)
    GT_MEMBER(float, first_component, 0x10);
    GT_MEMBER(float, second_component, 0x14);
    GT_MEMBER(float, third_component, 0x18);
};

GT_STRUCT(Object_0895F194_offset, 0x0) {
    GT_STRUCT_BEGIN(Object_0895F194_offset, 0x0)
};

GT_STRUCT(Object_0895F194_offset_v2, 0x0) {
    GT_STRUCT_BEGIN(Object_0895F194_offset_v2, 0x0)
};

GT_STRUCT(Object_0895F4EC_body_parts, 0xc) {
    GT_STRUCT_BEGIN(Object_0895F4EC_body_parts, 0xc)
    GT_MEMBER(float, reach, 0x8);
};

GT_STRUCT(Object_0895F7C0_given, 0x680) {
    GT_STRUCT_BEGIN(Object_0895F7C0_given, 0x680)
    GT_MEMBER(u32, f67C, 0x67c);
};

GT_STRUCT(Object_0895FA54_source_v2, 0xd) {
    GT_STRUCT_BEGIN(Object_0895FA54_source_v2, 0xd)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_0895FA54_table, 0xe2) {
    GT_STRUCT_BEGIN(Object_0895FA54_table, 0xe2)
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, percent, 0x1f);
    GT_MEMBER(u8[2], divisors, 0x20);
    GT_MEMBER(u8, hundredths, 0x22);
    GT_MEMBER(u8, gear_count, 0x23);
    GT_MEMBER(u8, bonus, 0x34);
    GT_MEMBER(u8[24], f68, 0x68);
    GT_MEMBER(s16[24], f80, 0x80);
    GT_MEMBER(u8[24], fB0, 0xb0);
    GT_MEMBER(u8[24], fC8, 0xc8);
    GT_MEMBER(u8[1], fE0, 0xe0);
};

GT_STRUCT(Object_0895FE5C_table, 0x1e3) {
    GT_STRUCT_BEGIN(Object_0895FE5C_table, 0x1e3)
    GT_MEMBER(u8, f131, 0x131);
    GT_MEMBER(u8, f132, 0x132);
    GT_MEMBER(u8, f133, 0x133);
    GT_MEMBER(u8, f161, 0x161);
    GT_MEMBER(u8, f162, 0x162);
    GT_MEMBER(u8, speed_kmh, 0x167);
    GT_MEMBER(u8, f1E0, 0x1e0);
    GT_MEMBER(u8, f1E1, 0x1e1);
    GT_MEMBER(u8, f1E2, 0x1e2);
};

GT_STRUCT(Object_0895FF70, 0x34) {
    GT_STRUCT_BEGIN(Object_0895FF70, 0x34)
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u8, f32, 0x32);
    GT_MEMBER(u8, f33, 0x33);
};

GT_STRUCT(Object_0895FFBC_contact, 0x14) {
    GT_STRUCT_BEGIN(Object_0895FFBC_contact, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0895FFBC_given, 0x16c) {
    GT_STRUCT_BEGIN(Object_0895FFBC_given, 0x16c)
    GT_MEMBER(float, f168, 0x168);
};

GT_STRUCT(Object_0895FFBC_tyre, 0x254) {
    GT_STRUCT_BEGIN(Object_0895FFBC_tyre, 0x254)
    GT_MEMBER(Object_08946B38, f1AC, 0x1ac);
    GT_MEMBER(u8, f250, 0x250);
};

GT_STRUCT(Object_0895FFBC_tyre_v2, 0x251) {
    GT_STRUCT_BEGIN(Object_0895FFBC_tyre_v2, 0x251)
    GT_MEMBER(u8, f250, 0x250);
};

GT_STRUCT(Object_0895FFBC_wheel, 0xec) {
    GT_STRUCT_BEGIN(Object_0895FFBC_wheel, 0xec)
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_0895FFBC_wheel_v2, 0x88) {
    GT_STRUCT_BEGIN(Object_0895FFBC_wheel_v2, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_0895FFBC_wheel_v3, 0x88) {
    GT_STRUCT_BEGIN(Object_0895FFBC_wheel_v3, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

}  // namespace gt::game
