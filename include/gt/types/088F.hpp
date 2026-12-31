// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_088F024C_element, 0x8) {
    GT_STRUCT_BEGIN(Object_088F024C_element, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F05BC_at_, 0x8) {
    GT_STRUCT_BEGIN(Object_088F05BC_at_, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F0868_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088F0868_1, 0xc)
    GT_MEMBER(Ptr<Object_08865F04_2>, vehicle, 0x0);
    GT_MEMBER(u32, watcher, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088F0A20, 0xe4) {
    GT_STRUCT_BEGIN(Object_088F0A20, 0xe4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_088AEFD4, fBC, 0xbc);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(Ptr<Object_088F0A20_handler>, handler, 0xd0);
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_088F0A20_handler, 0x4) {
    GT_STRUCT_BEGIN(Object_088F0A20_handler, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_088F0EF4, 0x8) {
    GT_STRUCT_BEGIN(Object_088F0EF4, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, flags, 0x3);
};

GT_STRUCT(Object_088F1098_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088F1098_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F1098, 0x54) {
    GT_STRUCT_BEGIN(Object_088F1098, 0x54)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_088F1098_entry[2], entries, 0x4);
    GT_MEMBER(float, level, 0x14);
    GT_MEMBER(u8, flags, 0x4f);
    GT_MEMBER(u8, f50, 0x50);
};

GT_STRUCT(Object_088F1110_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088F1110_1, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088F1170, 0x4c) {
    GT_STRUCT_BEGIN(Object_088F1170, 0x4c)
    GT_MEMBER(s16, f44, 0x44);
    GT_MEMBER(s16, f46, 0x46);
    GT_MEMBER(u8, f4A, 0x4a);
};

GT_STRUCT(Object_088F1198, 0x50) {
    GT_STRUCT_BEGIN(Object_088F1198, 0x50)
    GT_MEMBER(s8, f4E, 0x4e);
    GT_MEMBER(u8, f4F, 0x4f);
};

GT_STRUCT(Object_088F11B4, 0x32) {
    GT_STRUCT_BEGIN(Object_088F11B4, 0x32)
    GT_MEMBER(s16, item_count, 0x30);
};

GT_STRUCT(Object_088F11B4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088F11B4_1, 0x8)
    GT_MEMBER(u32, item, 0x4);
};

GT_STRUCT(Object_088F11B4_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_088F11B4_entry, 0x1c)
    GT_MEMBER(float, magnitude, 0x18);
};

GT_STRUCT(Object_088F121C, 0x38) {
    GT_STRUCT_BEGIN(Object_088F121C, 0x38)
    GT_MEMBER(float, first_weight, 0x24);
    GT_MEMBER(float, second_weight, 0x28);
    GT_MEMBER(float, angle, 0x34);
};

GT_STRUCT(Object_088F1588, 0x40) {
    GT_STRUCT_BEGIN(Object_088F1588, 0x40)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, angle, 0x4);
    GT_MEMBER(float, sine, 0x8);
    GT_MEMBER(float, cosine, 0xc);
    GT_MEMBER(float, x, 0x10);
    GT_MEMBER(float, up, 0x14);
    GT_MEMBER(float, length, 0x18);
    GT_MEMBER(s16, start, 0x1c);
    GT_MEMBER(float, heading_angle, 0x20);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
    GT_MEMBER(u16, f34, 0x34);
    GT_MEMBER(u8, fade, 0x36);
    GT_MEMBER(u8, blink, 0x37);
    GT_MEMBER(u16, f38, 0x38);
    GT_MEMBER(s8, f3A, 0x3a);
    GT_MEMBER(u8, countdown, 0x3c);
};

GT_STRUCT(Object_088F1268, 0x54) {
    GT_STRUCT_BEGIN(Object_088F1268, 0x54)
    GT_MEMBER(Object_088F1588, follow_state, 0x14);
};

GT_STRUCT(Object_088F1278, 0x20) {
    GT_STRUCT_BEGIN(Object_088F1278, 0x20)
    GT_MEMBER(Object_088BA534_1, f14, 0x14);
};

GT_STRUCT(Object_088F1288, 0x4) {
    GT_STRUCT_BEGIN(Object_088F1288, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088F1358, 0x1c) {
    GT_STRUCT_BEGIN(Object_088F1358, 0x1c)
    GT_MEMBER(Ptr<Object_088DB5CC_1>, f18, 0x18);
};

GT_STRUCT(Object_088F1588_second, 0x8) {
    GT_STRUCT_BEGIN(Object_088F1588_second, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088F18CC, 0x4) {
    GT_STRUCT_BEGIN(Object_088F18CC, 0x4)
    GT_MEMBER(Ptr<Object_088F18CC_at_>, f0, 0x0);
};

GT_STRUCT(Object_088F18CC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088F18CC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F18CC_at_, 0x5) {
    GT_STRUCT_BEGIN(Object_088F18CC_at_, 0x5)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, high_word, 0x4);
};

GT_STRUCT(Object_088F24E8_list, 0x408) {
    GT_STRUCT_BEGIN(Object_088F24E8_list, 0x408)
    GT_MEMBER(u32, f404, 0x404);
};

GT_STRUCT(Object_088F5BB8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088F5BB8_1, 0x4)
    GT_MEMBER(Ptr<Object_088F5BB8_2>, head, 0x0);
};

GT_STRUCT(Object_088F6FC8, 0x150) {
    GT_STRUCT_BEGIN(Object_088F6FC8, 0x150)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, scale_y, 0x14);
    GT_MEMBER(float, offset, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32[8], matrix_2x4, 0xc0);
    GT_MEMBER(u32, eye_x, 0xe0);
    GT_MEMBER(u32, eye_y, 0xe4);
    GT_MEMBER(u32, eye_z, 0xe8);
    GT_MEMBER(u32[9], matrix_3x3, 0xec);
    GT_MEMBER(float, span_x, 0x110);
    GT_MEMBER(float, sum_x, 0x114);
    GT_MEMBER(float, span_y, 0x118);
    GT_MEMBER(float, sum_y, 0x11c);
    GT_MEMBER(float, f120, 0x120);
    GT_MEMBER(float, f124, 0x124);
    GT_MEMBER(float, f128, 0x128);
    GT_MEMBER(float, f12C, 0x12c);
    GT_MEMBER(float, f130, 0x130);
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, left, 0x138);
    GT_MEMBER(float, f13C, 0x13c);
    GT_MEMBER(float, bottom, 0x140);
    GT_MEMBER(float, top, 0x144);
    GT_MEMBER(u32, width, 0x148);
    GT_MEMBER(u32, height, 0x14c);
};

GT_STRUCT(Object_088F5AFC, 0x174) {
    GT_STRUCT_BEGIN(Object_088F5AFC, 0x174)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_088F5BB8_1, node_list, 0x4);
    GT_MEMBER(Object_088F5BB8_1, free_node_list, 0x8);
    GT_MEMBER(Ptr<Object_088F5BB8_2>, node_array, 0xc);
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(u8, is_allocated, 0x14);
    GT_MEMBER(Ptr<Object_088C7844_1>, source, 0x18);
    GT_MEMBER(u32, entry_index, 0x1c);
    GT_MEMBER(Object_088F6FC8, viewport, 0x20);
    GT_MEMBER(u32, magic, 0x170);
};

GT_STRUCT(Object_088F1AC4, 0x9c4) {
    GT_STRUCT_BEGIN(Object_088F1AC4, 0x9c4)
    GT_MEMBER(u32, index, 0x2c);
    GT_MEMBER(Object_088F24E8_list[2], lists, 0x30);
    GT_MEMBER(Object_088F5AFC, nodes, 0x844);
    GT_MEMBER(float, total, 0x9b8);
    GT_MEMBER(float, level, 0x9bc);
    GT_MEMBER(float, peak, 0x9c0);
};

GT_STRUCT(Object_088F1B60, 0x9d0) {
    GT_STRUCT_BEGIN(Object_088F1B60, 0x9d0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x4);
    GT_MEMBER(u32, f840, 0x840);
    GT_MEMBER(Object_088F5AFC, part_array, 0x844);
    GT_MEMBER(u32, f9B8, 0x9b8);
    GT_MEMBER(u32, f9BC, 0x9bc);
    GT_MEMBER(u8, f9C4, 0x9c4);
    GT_MEMBER(u32, f9C8, 0x9c8);
    GT_MEMBER(u8, f9CC, 0x9cc);
};

GT_STRUCT(Object_088F1C8C, 0xc) {
    GT_STRUCT_BEGIN(Object_088F1C8C, 0xc)
    GT_MEMBER(Ptr<Object_088F1C8C_inner>, inner, 0x8);
};

GT_STRUCT(Object_088F1C8C_inner, 0x9c5) {
    GT_STRUCT_BEGIN(Object_088F1C8C_inner, 0x9c5)
    GT_MEMBER(u8, f9C4, 0x9c4);
};

GT_STRUCT(Object_088F1C98, 0xc) {
    GT_STRUCT_BEGIN(Object_088F1C98, 0xc)
    GT_MEMBER(Ptr<Object_088F1C98_part>, part, 0x8);
};

GT_STRUCT(Object_088F60DC, 0x18) {
    GT_STRUCT_BEGIN(Object_088F60DC, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, element_array, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, is_owned, 0x14);
};

GT_STRUCT(Object_088F1C98_part, 0x9c8) {
    GT_STRUCT_BEGIN(Object_088F1C98_part, 0x9c8)
    GT_MEMBER(Object_088F60DC, f844, 0x844);
    GT_MEMBER(u8, active, 0x9c4);
};

GT_STRUCT(Object_088F1D30_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088F1D30_1, 0x20)
    GT_MEMBER(Ptr<Object_08AF1DE0>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088C7844_1>, f1C, 0x1c);
};

GT_STRUCT(Object_088F1D30_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088F1D30_3, 0x4)
    GT_MEMBER(Ptr<Object_088F1D30_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088F1D30_3_0, 0x28) {
    GT_STRUCT_BEGIN(Object_088F1D30_3_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088F1DA0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088F1DA0_2, 0x4)
    GT_MEMBER(Ptr<Object_088F1DA0_2_0>, method_table, 0x0);
};

GT_STRUCT(Object_088F1DA0_2_0, 0x80) {
    GT_STRUCT_BEGIN(Object_088F1DA0_2_0, 0x80)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_088F1DA0_b, 0x408) {
    GT_STRUCT_BEGIN(Object_088F1DA0_b, 0x408)
    GT_MEMBER(u32[256], entries, 0x4);
    GT_MEMBER(u32, f404, 0x404);
};

GT_STRUCT(Object_088F1DA0_buffer, 0x408) {
    GT_STRUCT_BEGIN(Object_088F1DA0_buffer, 0x408)
    GT_MEMBER(Object_0880D054_2[256], entries, 0x4);
    GT_MEMBER(u32, count, 0x404);
};

GT_STRUCT(Object_088F1DA0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088F1DA0_object, 0x4)
    GT_MEMBER(Ptr<Object_088F1DA0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088F1DA0_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088F1DA0_object_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F200C, 0x30) {
    GT_STRUCT_BEGIN(Object_088F200C, 0x30)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x8);
    GT_MEMBER(u32, third_method_table, 0xc);
    GT_MEMBER(Ptr<Object_08BC2214_shared>, shared, 0x14);
    GT_MEMBER(Object_08BC1048_cursor, f28, 0x28);
};

GT_STRUCT(Object_088F20E4_1, 0x48) {
    GT_STRUCT_BEGIN(Object_088F20E4_1, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, point_y, 0x4);
    GT_MEMBER(float, point_z, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, dx, 0x1c);
    GT_MEMBER(float, dy, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, middle_offset_x, 0x28);
    GT_MEMBER(float, middle_offset_y, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, end_offset_x, 0x34);
    GT_MEMBER(float, end_offset_y, 0x38);
    GT_MEMBER(float, end_offset_z, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
    GT_MEMBER(u8, f41, 0x41);
    GT_MEMBER(u8, range_start, 0x42);
    GT_MEMBER(u16, span, 0x44);
    GT_MEMBER(u16, counter, 0x46);
};

GT_STRUCT(Object_088F24E8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_088F24E8_1, 0x24)
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_088F27F8_object, 0x197) {
    GT_STRUCT_BEGIN(Object_088F27F8_object, 0x197)
    GT_MEMBER(u8, f194, 0x194);
    GT_MEMBER(u8, is_mode_three, 0x195);
    GT_MEMBER(u8, is_mode_zero, 0x196);
};

GT_STRUCT(Object_088F2818, 0xc) {
    GT_STRUCT_BEGIN(Object_088F2818, 0xc)
    GT_MEMBER(Ptr<Object_088F2818_object>, f8, 0x8);
};

GT_STRUCT(Object_088F2818_object, 0x198) {
    GT_STRUCT_BEGIN(Object_088F2818_object, 0x198)
    GT_MEMBER(u8, f197, 0x197);
};

GT_STRUCT(Object_088F2824_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088F2824_1, 0x20)
    GT_MEMBER(u32, config, 0xc);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_088F29A8_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088F29A8_1, 0x20)
    GT_MEMBER(Ptr<Object_08AF1DE0>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088C7844_1>, source, 0x1c);
};

GT_STRUCT(Object_088F4160_counter, 0x4) {
    GT_STRUCT_BEGIN(Object_088F4160_counter, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088F469C_record, 0x38) {
    GT_STRUCT_BEGIN(Object_088F469C_record, 0x38)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, alpha, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088F2BA8, 0x1c0) {
    GT_STRUCT_BEGIN(Object_088F2BA8, 0x1c0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088F2BA8_buffer>, buffer, 0x4);
    GT_MEMBER(u16, active_index, 0x8);
    GT_MEMBER(u16, free_head, 0xa);
    GT_MEMBER(Object_088F4160_counter[6], type_counters, 0xc);
    GT_MEMBER(Ptr<Object_088C7844_1>, head, 0x24);
    GT_MEMBER(u32, head_position, 0x28);
    GT_MEMBER(float, far, 0x2c);
    GT_MEMBER(float, near, 0x30);
    GT_MEMBER(float, base, 0x34);
    GT_MEMBER(u8, fading, 0x38);
    GT_MEMBER(u32, record_size, 0x3c);
    GT_MEMBER(Object_088F469C_record, record, 0x40);
    GT_MEMBER(u8, done, 0x194);
    GT_MEMBER(u8, f195, 0x195);
    GT_MEMBER(u8, f196, 0x196);
    GT_MEMBER(u8, f197, 0x197);
    GT_MEMBER(u32, magic, 0x198);
    GT_MEMBER(float, global, 0x19c);
    GT_MEMBER(float, blend_scale, 0x1a0);
    GT_MEMBER(Ptr<Object_088F3304_scale>, scale, 0x1a4);
    GT_MEMBER(Ptr<Vector3>, corners, 0x1a8);
    GT_MEMBER(Ptr<Vector4>, plane, 0x1ac);
    GT_MEMBER(u32, matrix_id, 0x1b0);
    GT_MEMBER(float, bias, 0x1b4);
    GT_MEMBER(float, colour_scale, 0x1b8);
    GT_MEMBER(float, range, 0x1bc);
};

GT_STRUCT(Object_088F2BA8_4C, 0x38) {
    GT_STRUCT_BEGIN(Object_088F2BA8_4C, 0x38)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088F2D38_row, 0x40) {
    GT_STRUCT_BEGIN(Object_088F2D38_row, 0x40)
    GT_MEMBER(u32, next, 0x0);
    GT_MEMBER(u32, colour, 0x4);
    GT_MEMBER(float, size, 0x8);
    GT_MEMBER(float, width, 0xc);
    GT_MEMBER(float, height, 0x10);
    GT_MEMBER(float, angle, 0x14);
    GT_MEMBER(float, vertical_speed, 0x18);
    GT_MEMBER(u16, f1C, 0x1c);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(float, x, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, z, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, normal_x, 0x30);
    GT_MEMBER(float, normal_y, 0x34);
    GT_MEMBER(float, normal_z, 0x38);
    GT_MEMBER(float, distance, 0x3c);
};

GT_STRUCT(Object_088F2BE8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088F2BE8_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088F2BA8_buffer, 0x3fc4) {
    GT_STRUCT_BEGIN(Object_088F2BA8_buffer, 0x3fc4)
    GT_MEMBER(Object_088F2D38_row[255], rows, 0x0);
    GT_MEMBER(Object_088F2BE8_slot, f3FC0, 0x3fc0);
};

GT_STRUCT(Object_088F2BE8_entry_addr, 0x4) {
    GT_STRUCT_BEGIN(Object_088F2BE8_entry_addr, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088F2F90_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088F2F90_1_0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088F2F90_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088F2F90_1, 0x30)
    GT_MEMBER(Object_088F2F90_1_0[2], f0, 0x0);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_088F2F90_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088F2F90_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F2F90_block, 0x18) {
    GT_STRUCT_BEGIN(Object_088F2F90_block, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, colour, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088F3084_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088F3084_1, 0x10)
    GT_MEMBER(float, depth, 0x8);
    GT_MEMBER(u32, record_index, 0xc);
};

GT_STRUCT(Object_088F3304_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088F3304_1, 0x14)
    GT_MEMBER(float, x_coord, 0x0);
    GT_MEMBER(float, y_coord, 0x4);
    GT_MEMBER(float, z_coord, 0x8);
    GT_MEMBER(float, x_scale, 0xc);
    GT_MEMBER(float, y_scale, 0x10);
};

GT_STRUCT(Object_088F3304_scale, 0x8) {
    GT_STRUCT_BEGIN(Object_088F3304_scale, 0x8)
    GT_MEMBER(float, x_scale, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088F3484_pair_out, 0x8) {
    GT_STRUCT_BEGIN(Object_088F3484_pair_out, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F3484_4, 0x18) {
    GT_STRUCT_BEGIN(Object_088F3484_4, 0x18)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32[2], f8, 0x8);
    GT_MEMBER(Object_088F3484_pair_out, f10, 0x10);
};

GT_STRUCT(Object_088F3484_7, 0xc) {
    GT_STRUCT_BEGIN(Object_088F3484_7, 0xc)
    GT_MEMBER(u32[3], f0, 0x0);
};

GT_STRUCT(Object_088F3564_2, 0x24) {
    GT_STRUCT_BEGIN(Object_088F3564_2, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_088F3564_3, 0x18) {
    GT_STRUCT_BEGIN(Object_088F3564_3, 0x18)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088F360C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088F360C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F381C_item, 0x18) {
    GT_STRUCT_BEGIN(Object_088F381C_item, 0x18)
    GT_MEMBER(u8, kind, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, half_size, 0x8);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088F4160_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088F4160_1, 0x30)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, flags, 0x2);
    GT_MEMBER(u32, particle_type_index, 0x4);
    GT_MEMBER(float, x, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, z, 0x10);
    GT_MEMBER(float, blend, 0x18);
    GT_MEMBER(float, normal_x, 0x1c);
    GT_MEMBER(float, normal_y, 0x20);
    GT_MEMBER(float, normal_z, 0x24);
    GT_MEMBER(float, distance, 0x28);
    GT_MEMBER(float, strength, 0x2c);
};

GT_STRUCT(Object_088F469C_colors, 0x8) {
    GT_STRUCT_BEGIN(Object_088F469C_colors, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_088F469C_source, 0x10) {
    GT_STRUCT_BEGIN(Object_088F469C_source, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F4A38, 0x4) {
    GT_STRUCT_BEGIN(Object_088F4A38, 0x4)
    GT_MEMBER(Ptr<Object_088CE7F8_result>, f0, 0x0);
};

GT_STRUCT(Object_088F4AB8, 0x14) {
    GT_STRUCT_BEGIN(Object_088F4AB8, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088F4AB8_4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088F4C70_buffer>, buffer, 0x8);
    GT_MEMBER(Object_08B1ED60, random_state, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088F4AB8_4, 0x408) {
    GT_STRUCT_BEGIN(Object_088F4AB8_4, 0x408)
    GT_MEMBER(u32[12], f4, 0x4);
    GT_MEMBER(float[244], f34, 0x34);
    GT_MEMBER(u32, f404, 0x404);
};

GT_STRUCT(Object_088F4B9C, 0x8) {
    GT_STRUCT_BEGIN(Object_088F4B9C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088F4B9C_inner>, inner, 0x4);
};

GT_STRUCT(Object_088F4B9C_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_088F4B9C_inner, 0x4)
    GT_MEMBER(Ptr<Object_088F4B9C_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_088F4B9C_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_088F4B9C_vtable, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_088F4BE0_list, 0x408) {
    GT_STRUCT_BEGIN(Object_088F4BE0_list, 0x408)
    GT_MEMBER(u32[256], commands, 0x4);
    GT_MEMBER(u32, count, 0x404);
};

GT_STRUCT(Object_088F4C70_buffer_48, 0x4) {
    GT_STRUCT_BEGIN(Object_088F4C70_buffer_48, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_088F4C70_buffer, 0x408) {
    GT_STRUCT_BEGIN(Object_088F4C70_buffer, 0x408)
    GT_MEMBER(u32[1], command_code, 0x4);
    GT_MEMBER(float[2], point, 0x8);
    GT_MEMBER(float[2], up_axis_first, 0x10);
    GT_MEMBER(float[2], f18, 0x18);
    GT_MEMBER(float[2], up_dot, 0x20);
    GT_MEMBER(float[2], car_copy_second, 0x28);
    GT_MEMBER(float[2], f30, 0x30);
    GT_MEMBER(float[2], f38, 0x38);
    GT_MEMBER(float[2], f40, 0x40);
    GT_MEMBER(Object_088F4C70_buffer_48[239], f48, 0x48);
    GT_MEMBER(u32, offset, 0x404);
};

GT_STRUCT(Object_088F4C70_entries, 0x38) {
    GT_STRUCT_BEGIN(Object_088F4C70_entries, 0x38)
    GT_MEMBER(u32, count, 0x30);
    GT_MEMBER(Ptr<Vector4>, items, 0x34);
};

GT_STRUCT(Object_088F5594, 0x8) {
    GT_STRUCT_BEGIN(Object_088F5594, 0x8)
    GT_MEMBER(Ptr<Object_08BB8EAC>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, instance, 0x4);
};

GT_STRUCT(Object_088F5670, 0x8) {
    GT_STRUCT_BEGIN(Object_088F5670, 0x8)
    GT_MEMBER(Ptr<Object_08BB8EAC>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, holder, 0x4);
};

GT_STRUCT(Object_088F574C_table, 0x28) {
    GT_STRUCT_BEGIN(Object_088F574C_table, 0x28)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_088F587C, 0x3c) {
    GT_STRUCT_BEGIN(Object_088F587C, 0x3c)
    GT_MEMBER(u16, tag, 0x0);
    GT_MEMBER(u16, id, 0x2);
    GT_MEMBER(u32, gear, 0x4);
    GT_MEMBER(float, position_x, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, position_y, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32[1], f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_088F587C_pose, 0x28) {
    GT_STRUCT_BEGIN(Object_088F587C_pose, 0x28)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32[4], f18, 0x18);
};

GT_STRUCT(Object_088F587C_settings, 0x84) {
    GT_STRUCT_BEGIN(Object_088F587C_settings, 0x84)
    GT_MEMBER(float, weight_bias, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, weight_factor, 0x80);
};

GT_STRUCT(Object_088F587C_state, 0x110) {
    GT_STRUCT_BEGIN(Object_088F587C_state, 0x110)
    GT_MEMBER(float, x_offset, 0x0);
    GT_MEMBER(float, y_offset, 0x4);
    GT_MEMBER(float, angle_offset, 0x10);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u8, gear, 0xe9);
    GT_MEMBER(float, f100, 0x100);
    GT_MEMBER(float, scale, 0x104);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_088F6DFC_block, 0x40) {
    GT_STRUCT_BEGIN(Object_088F6DFC_block, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_088F5BB8_2, 0x10c) {
    GT_STRUCT_BEGIN(Object_088F5BB8_2, 0x10c)
    GT_MEMBER(float, x, 0x10);
    GT_MEMBER(float, y, 0x14);
    GT_MEMBER(float, z, 0x18);
    GT_MEMBER(float, ext0, 0x1c);
    GT_MEMBER(float, ext1, 0x20);
    GT_MEMBER(float, ext2, 0x24);
    GT_MEMBER(float, ext3, 0x28);
    GT_MEMBER(float, ext4, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Object_088F6DFC_block, sphere_block, 0x34);
    GT_MEMBER(u8, fFC, 0xfc);
    GT_MEMBER(u8, fFD, 0xfd);
    GT_MEMBER(u32, flags, 0x100);
    GT_MEMBER(Ptr<Object_088F5BB8_2>, previous, 0x104);
    GT_MEMBER(Ptr<Object_088F5BB8_2>, next, 0x108);
};

GT_STRUCT(Object_088F5CE0, 0x8) {
    GT_STRUCT_BEGIN(Object_088F5CE0, 0x8)
    GT_MEMBER(Ptr<Object_088F5CE0_node>, first_list_head, 0x4);
};

GT_STRUCT(Object_088F5CE0_node, 0x10c) {
    GT_STRUCT_BEGIN(Object_088F5CE0_node, 0x10c)
    GT_MEMBER(Ptr<Object_088F5CE0_node>, next_node, 0x108);
};

GT_STRUCT(Object_088F5D00, 0xc) {
    GT_STRUCT_BEGIN(Object_088F5D00, 0xc)
    GT_MEMBER(Ptr<Object_088F5D00_node>, second_list_head, 0x8);
};

GT_STRUCT(Object_088F5D00_node, 0x10c) {
    GT_STRUCT_BEGIN(Object_088F5D00_node, 0x10c)
    GT_MEMBER(Ptr<Object_088F5D00_node>, next_node, 0x108);
};

GT_STRUCT(Object_088F6160, 0x18) {
    GT_STRUCT_BEGIN(Object_088F6160, 0x18)
    GT_MEMBER(u32, element_buffer, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_088F61C0_block, 0x110) {
    GT_STRUCT_BEGIN(Object_088F61C0_block, 0x110)
    GT_MEMBER(u32, element_count, 0x0);
    GT_MEMBER(Object_088F5BB8_2, node_array, 0x4);
};

GT_STRUCT(Object_088F63C8, 0x14) {
    GT_STRUCT_BEGIN(Object_088F63C8, 0x14)
    GT_MEMBER(float, density, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, mass, 0x8);
    GT_MEMBER(float, area, 0xc);
    GT_MEMBER(float, diameter, 0x10);
};

GT_STRUCT(Object_088F6518, 0x2c) {
    GT_STRUCT_BEGIN(Object_088F6518, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_088F65E4, 0x2c) {
    GT_STRUCT_BEGIN(Object_088F65E4, 0x2c)
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, degrees, 0x20);
    GT_MEMBER(float, cosine, 0x24);
    GT_MEMBER(float, sine, 0x28);
};

GT_STRUCT(Object_088F67C0, 0x1c) {
    GT_STRUCT_BEGIN(Object_088F67C0, 0x1c)
    GT_MEMBER(float, x_coefficient, 0x0);
    GT_MEMBER(float, y_coefficient, 0x4);
    GT_MEMBER(float, z_coefficient, 0x8);
    GT_MEMBER(float, offset, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_088F6AE4, 0x1c) {
    GT_STRUCT_BEGIN(Object_088F6AE4, 0x1c)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, w, 0xc);
    GT_MEMBER(float, direction_x, 0x10);
    GT_MEMBER(float, direction_y, 0x14);
    GT_MEMBER(float, direction_z, 0x18);
};

GT_STRUCT(Object_088F6C78_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088F6C78_1, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088F6C78_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088F6C78_2, 0x10)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088F6DC4, 0x14) {
    GT_STRUCT_BEGIN(Object_088F6DC4, 0x14)
    GT_MEMBER(float, factor, 0x10);
};

GT_STRUCT(Object_088F6DC4_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088F6DC4_2, 0x10)
    GT_MEMBER(float, divisor, 0xc);
};

GT_STRUCT(Object_088F7D54_state, 0x40) {
    GT_STRUCT_BEGIN(Object_088F7D54_state, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, decay, 0x4);
    GT_MEMBER(float, strength, 0x18);
    GT_MEMBER(Object_088F67C0, facing_vector, 0x1c);
    GT_MEMBER(float, position, 0x38);
    GT_MEMBER(float, exponent, 0x3c);
};

GT_STRUCT(Object_088F6F04_record, 0x14) {
    GT_STRUCT_BEGIN(Object_088F6F04_record, 0x14)
    GT_MEMBER(s16, f10, 0x10);
    GT_MEMBER(u16, flags, 0x12);
};

GT_STRUCT(Object_088F6F04, 0x104) {
    GT_STRUCT_BEGIN(Object_088F6F04, 0x104)
    GT_MEMBER(Vector3, position, 0x0);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(Vector3, f10, 0x10);
    GT_MEMBER(Object_088F6C78_2, f1C, 0x1c);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, accumulator, 0x30);
    GT_MEMBER(Object_088F7D54_state, state, 0x34);
    GT_MEMBER(Object_088F6F04_record[1], ring_records, 0x74);
    GT_MEMBER(u8, ring_index, 0xfc);
    GT_MEMBER(u8, count, 0xfd);
    GT_MEMBER(u32, flags, 0x100);
};

GT_STRUCT(Object_088F6FC8_origin, 0x10) {
    GT_STRUCT_BEGIN(Object_088F6FC8_origin, 0x10)
    GT_MEMBER(u32, origin_x, 0x0);
    GT_MEMBER(u32, origin_y, 0x4);
    GT_MEMBER(u32, origin_z, 0x8);
    GT_MEMBER(u32, origin_w, 0xc);
};

GT_STRUCT(Object_088F6FC8_viewport, 0xc) {
    GT_STRUCT_BEGIN(Object_088F6FC8_viewport, 0xc)
    GT_MEMBER(s32, width, 0x4);
    GT_MEMBER(s32, height, 0x8);
};

GT_STRUCT(Object_088F7364_3, 0x14) {
    GT_STRUCT_BEGIN(Object_088F7364_3, 0x14)
    GT_MEMBER(float, ext0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, ext2, 0x8);
    GT_MEMBER(float, ext3, 0xc);
    GT_MEMBER(float, ext4, 0x10);
};

GT_STRUCT(Object_088F73EC_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088F73EC_entry, 0x8)
    GT_MEMBER(u32, function_offset, 0x0);
    GT_MEMBER(u32, info, 0x4);
};

GT_STRUCT(Object_088F73EC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088F73EC_object, 0x4)
    GT_MEMBER(u32, slot_base, 0x0);
};

GT_STRUCT(Object_088F73EC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088F73EC_slot, 0x4)
    GT_MEMBER(u32, function, 0x0);
};

GT_STRUCT(Object_088F7440_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088F7440_entry, 0x8)
    GT_MEMBER(u32, target, 0x0);
    GT_MEMBER(u32, flags, 0x4);
};

GT_STRUCT(Object_088F7440_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088F7440_slot, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_088F7490_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088F7490_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, flags, 0x4);
};

GT_STRUCT(Object_088F7490_offset, 0x4) {
    GT_STRUCT_BEGIN(Object_088F7490_offset, 0x4)
    GT_MEMBER(u32, base_offset, 0x0);
};

GT_STRUCT(Object_088F74DC_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088F74DC_entry, 0x8)
    GT_MEMBER(u32, target, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F74DC_offset, 0x4) {
    GT_STRUCT_BEGIN(Object_088F74DC_offset, 0x4)
    GT_MEMBER(u32, base_offset, 0x0);
};

GT_STRUCT(Object_088F7558_3, 0x2c) {
    GT_STRUCT_BEGIN(Object_088F7558_3, 0x2c)
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, offset_factor, 0x18);
    GT_MEMBER(float, denominator, 0x1c);
    GT_MEMBER(float, scale_x, 0x24);
    GT_MEMBER(float, scale_z, 0x28);
};

GT_STRUCT(Object_088F7660, 0x2c) {
    GT_STRUCT_BEGIN(Object_088F7660, 0x2c)
    GT_MEMBER(Vector3, velocity, 0x0);
    GT_MEMBER(Vector3, position, 0x10);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, span_factor, 0x20);
    GT_MEMBER(float, amount_divisor, 0x24);
    GT_MEMBER(float, span_width, 0x28);
};

GT_STRUCT(Object_088F7660_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_088F7660_1, 0x2c)
    GT_MEMBER(float, width, 0x0);
    GT_MEMBER(float, level, 0x4);
    GT_MEMBER(float, exponent, 0x14);
    GT_MEMBER(float, extra_factor, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, scale_a_factor, 0x24);
    GT_MEMBER(float, scale_b_factor, 0x28);
};

GT_STRUCT(Object_088F7BE8, 0x104) {
    GT_STRUCT_BEGIN(Object_088F7BE8, 0x104)
    GT_MEMBER(Vector4, projected_point, 0xec);
    GT_MEMBER(u8, fFD, 0xfd);
    GT_MEMBER(u32, flags, 0x100);
};

GT_STRUCT(Object_088F7BE8_1, 0xe0) {
    GT_STRUCT_BEGIN(Object_088F7BE8_1, 0xe0)
    GT_MEMBER(float, matrix_row0_col0, 0xc0);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, matrix_row0_col2, 0xc8);
    GT_MEMBER(float, matrix_row0_col3, 0xcc);
    GT_MEMBER(float, matrix_row1_col0, 0xd0);
    GT_MEMBER(float, matrix_row1_col1, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, matrix_row1_col3, 0xdc);
};

GT_STRUCT(Object_088F7C30_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088F7C30_record, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F7C30, 0x4c) {
    GT_STRUCT_BEGIN(Object_088F7C30, 0x4c)
    GT_MEMBER(Object_088F7C30_record, record, 0x3c);
};

GT_STRUCT(Object_088F7C30_1, 0x124) {
    GT_STRUCT_BEGIN(Object_088F7C30_1, 0x124)
    GT_MEMBER(float, view_scale, 0x120);
};

GT_STRUCT(Object_088F7C30_block, 0x18) {
    GT_STRUCT_BEGIN(Object_088F7C30_block, 0x18)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, colour, 0x8);
    GT_MEMBER(float, x_coordinate, 0xc);
    GT_MEMBER(float, y_coordinate, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088F7D54_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088F7D54_1, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_088F8688, 0x10) {
    GT_STRUCT_BEGIN(Object_088F8688, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, colour, 0xc);
};

GT_STRUCT(Object_088F82D0_entries, 0x14) {
    GT_STRUCT_BEGIN(Object_088F82D0_entries, 0x14)
    GT_MEMBER(Vector4, position, 0x0);
    GT_MEMBER(s16, level, 0x10);
};

GT_STRUCT(Object_088F82D0, 0x100) {
    GT_STRUCT_BEGIN(Object_088F82D0, 0x100)
    GT_MEMBER(Vector3, position, 0x0);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(Object_088F8688, f3C, 0x3c);
    GT_MEMBER(float, near_scale, 0x6c);
    GT_MEMBER(Object_088F82D0_entries, entries, 0x74);
    GT_MEMBER(u8, index, 0xfc);
    GT_MEMBER(u8, count, 0xfd);
};

GT_STRUCT(Object_088F82D0_1, 0x134) {
    GT_STRUCT_BEGIN(Object_088F82D0_1, 0x134)
    GT_MEMBER(float, f110, 0x110);
    GT_MEMBER(float, f114, 0x114);
    GT_MEMBER(float, f118, 0x118);
    GT_MEMBER(float, f11C, 0x11c);
    GT_MEMBER(float, f130, 0x130);
};

GT_STRUCT(Object_088F82D0_vertex, 0x10) {
    GT_STRUCT_BEGIN(Object_088F82D0_vertex, 0x10)
    GT_MEMBER(u32, colour, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F88B4, 0x14) {
    GT_STRUCT_BEGIN(Object_088F88B4, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088F88E4, 0xb) {
    GT_STRUCT_BEGIN(Object_088F88E4, 0xb)
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_088F88FC, 0xb) {
    GT_STRUCT_BEGIN(Object_088F88FC, 0xb)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_088F8924, 0x54) {
    GT_STRUCT_BEGIN(Object_088F8924, 0x54)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(Object_088661B8_5, f20, 0x20);
    GT_MEMBER(u8, f50, 0x50);
};

GT_STRUCT(Object_088F8938, 0xc) {
    GT_STRUCT_BEGIN(Object_088F8938, 0xc)
    GT_MEMBER(Ptr<Object_088F8938_0>, method_table, 0x0);
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_088F8938_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088F8938_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088F8958, 0x14) {
    GT_STRUCT_BEGIN(Object_088F8958, 0x14)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088F89AC_4, 0x8) {
    GT_STRUCT_BEGIN(Object_088F89AC_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088F89AC, 0x30) {
    GT_STRUCT_BEGIN(Object_088F89AC, 0x30)
    GT_MEMBER(Object_088F89AC_4[4], f4, 0x4);
    GT_MEMBER(u8[4], f24, 0x24);
    GT_MEMBER(u8[4], f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088F89FC_result, 0x4) {
    GT_STRUCT_BEGIN(Object_088F89FC_result, 0x4)
    GT_MEMBER(Ptr<Object_088F89FC_result_0>, method_table, 0x0);
};

GT_STRUCT(Object_088F89FC_result_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088F89FC_result_0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F8A14_next_a0, 0x25) {
    GT_STRUCT_BEGIN(Object_088F8A14_next_a0, 0x25)
    GT_MEMBER(s8, f24, 0x24);
};

GT_STRUCT(Object_088F8A58_address, 0x4) {
    GT_STRUCT_BEGIN(Object_088F8A58_address, 0x4)
    GT_MEMBER(u32, mask_word, 0x0);
};

GT_STRUCT(Object_088F8A58, 0x30) {
    GT_STRUCT_BEGIN(Object_088F8A58, 0x30)
    GT_MEMBER(Object_088F8A58_address[1], f2C, 0x2c);
};

GT_STRUCT(Object_088F8A84_next_a0, 0x25) {
    GT_STRUCT_BEGIN(Object_088F8A84_next_a0, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_088F8A90_next_a0, 0x29) {
    GT_STRUCT_BEGIN(Object_088F8A90_next_a0, 0x29)
    GT_MEMBER(u8, f28, 0x28);
};

GT_STRUCT(Object_088F8A9C_result, 0x0) {
    GT_STRUCT_BEGIN(Object_088F8A9C_result, 0x0)
};

GT_STRUCT(Object_088F9008_result, 0x4) {
    GT_STRUCT_BEGIN(Object_088F9008_result, 0x4)
    GT_MEMBER(Ptr<Object_088F9008_table>, f0, 0x0);
};

GT_STRUCT(Object_088F9008, 0x30) {
    GT_STRUCT_BEGIN(Object_088F9008, 0x30)
    GT_MEMBER(Object_088F9008_result[1], skip_bitmask, 0x2c);
};

GT_STRUCT(Object_088F9008_table, 0x40) {
    GT_STRUCT_BEGIN(Object_088F9008_table, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_088F90CC, 0x30) {
    GT_STRUCT_BEGIN(Object_088F90CC, 0x30)
    GT_MEMBER(u32[1], slot_masks, 0x2c);
};

GT_STRUCT(Object_088F9528, 0xc) {
    GT_STRUCT_BEGIN(Object_088F9528, 0xc)
    GT_MEMBER(Ptr<Object_088F9528_member>, member, 0x8);
};

GT_STRUCT(Object_088F9528_member, 0x4c) {
    GT_STRUCT_BEGIN(Object_088F9528_member, 0x4c)
    GT_MEMBER(Object_08B1BF1C, f40, 0x40);
};

GT_STRUCT(Object_088F9538, 0xc) {
    GT_STRUCT_BEGIN(Object_088F9538, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088F957C, 0x10) {
    GT_STRUCT_BEGIN(Object_088F957C, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BBA578>, state, 0x8);
    GT_MEMBER(Ptr<Object_08BBA65C>, owner, 0xc);
};

GT_STRUCT(Object_088F957C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088F957C_1, 0x8)
    GT_MEMBER(Ptr<Object_08885F78_1>, f4, 0x4);
};

GT_STRUCT(Object_088F95A8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088F95A8_1, 0x8)
    GT_MEMBER(Ptr<Object_08885F78_1>, f4, 0x4);
};

GT_STRUCT(Object_088F9658_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088F9658_1, 0x14)
    GT_MEMBER(Ptr<Object_08B1BE48>, request_list, 0x10);
};

GT_STRUCT(Object_088F9888_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088F9888_1, 0x4)
    GT_MEMBER(Ptr<Object_088F9888_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_088F9888_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088F9888_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088F9E38, 0x4) {
    GT_STRUCT_BEGIN(Object_088F9E38, 0x4)
    GT_MEMBER(Ptr<Object_088F9E38_holder>, holder, 0x0);
};

GT_STRUCT(Object_088F9E38_holder, 0x20) {
    GT_STRUCT_BEGIN(Object_088F9E38_holder, 0x20)
    GT_MEMBER(Object_08BBBC8C, cursor, 0x4);
    GT_MEMBER(Ptr<Object_088A386C_1>, f1C, 0x1c);
};

GT_STRUCT(Object_088F9F00_element, 0x4) {
    GT_STRUCT_BEGIN(Object_088F9F00_element, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_088FA074, 0x4) {
    GT_STRUCT_BEGIN(Object_088FA074, 0x4)
    GT_MEMBER(Ptr<Object_088FA074_vector>, vector, 0x0);
};

GT_STRUCT(Object_088FA074_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA074_vector, 0xc)
    GT_MEMBER(u32, begin, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_088FA08C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FA08C, 0x8)
    GT_MEMBER(Ptr<Object_08BBB988>, allocated_object, 0x0);
    GT_MEMBER(u32, static_data, 0x4);
};

GT_STRUCT(Object_088FA314, 0x8) {
    GT_STRUCT_BEGIN(Object_088FA314, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<u32>, record, 0x4);
};

GT_STRUCT(Object_088FA42C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FA42C, 0x8)
    GT_MEMBER(Ptr<Object_088FAD1C_1>, segments, 0x4);
};

GT_STRUCT(Object_088FA42C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA42C_1, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088FA42C_nodes_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088FA42C_nodes_0, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
};

GT_STRUCT(Object_088FA42C_nodes, 0x10) {
    GT_STRUCT_BEGIN(Object_088FA42C_nodes, 0x10)
    GT_MEMBER(Object_088FA42C_nodes_0[1], f0, 0x0);
};

GT_STRUCT(Object_088FA58C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FA58C, 0x8)
    GT_MEMBER(Ptr<Object_088FAC2C>, segments, 0x4);
};

GT_STRUCT(Object_088FA58C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088FA58C_1, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088FA58C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA58C_2, 0xc)
    GT_MEMBER(u8, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088FA58C_3, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA58C_3, 0xc)
    GT_MEMBER(u8, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088FA60C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FA60C, 0x8)
    GT_MEMBER(Ptr<Object_088FAD1C_1>, segments, 0x4);
};

GT_STRUCT(Object_088FA60C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088FA60C_1, 0x1c)
    GT_MEMBER(float, normal_x, 0x0);
    GT_MEMBER(float, normal_y, 0x4);
    GT_MEMBER(float, normal_z, 0x8);
    GT_MEMBER(float, negative_distance, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_088FA60C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA60C_2, 0xc)
    GT_MEMBER(float, origin_x, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088FA60C_points_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088FA60C_points_0, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(s16, fC, 0xc);
};

GT_STRUCT(Object_088FA60C_points, 0x10) {
    GT_STRUCT_BEGIN(Object_088FA60C_points, 0x10)
    GT_MEMBER(Object_088FA60C_points_0[1], points, 0x0);
};

GT_STRUCT(Object_088FA8AC, 0x8) {
    GT_STRUCT_BEGIN(Object_088FA8AC, 0x8)
    GT_MEMBER(Ptr<Object_088FAD1C_1>, list, 0x4);
};

GT_STRUCT(Object_088FA8AC_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088FA8AC_1, 0x1c)
    GT_MEMBER(float, normal_x, 0x0);
    GT_MEMBER(float, normal_y, 0x4);
    GT_MEMBER(float, normal_z, 0x8);
    GT_MEMBER(float, plane_constant, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_088FA8AC_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA8AC_2, 0xc)
    GT_MEMBER(float, point_x, 0x0);
    GT_MEMBER(float, point_z, 0x8);
};

GT_STRUCT(Object_088FA8AC_3, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA8AC_3, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088FA8AC_vertices_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088FA8AC_vertices_0, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(s16, fC, 0xc);
};

GT_STRUCT(Object_088FA8AC_vertices, 0x10) {
    GT_STRUCT_BEGIN(Object_088FA8AC_vertices, 0x10)
    GT_MEMBER(Object_088FA8AC_vertices_0[1], f0, 0x0);
};

GT_STRUCT(Object_088FAB04, 0x8) {
    GT_STRUCT_BEGIN(Object_088FAB04, 0x8)
    GT_MEMBER(Ptr<Object_088FABD8>, f4, 0x4);
};

GT_STRUCT(Object_088FAB04_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088FAB04_1, 0x1c)
    GT_MEMBER(u32, normal_x, 0x0);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088FAB04_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088FAB04_3, 0x4)
    GT_MEMBER(float, x, 0x0);
};

GT_STRUCT(Object_088FABD8, 0x8) {
    GT_STRUCT_BEGIN(Object_088FABD8, 0x8)
    GT_MEMBER(Ptr<Object_08903350>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900DE8>, f4, 0x4);
};

GT_STRUCT(Object_088FAC2C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FAC2C, 0x8)
    GT_MEMBER(Ptr<Object_08903350>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900DE8>, f4, 0x4);
};

GT_STRUCT(Object_088FAC80, 0x8) {
    GT_STRUCT_BEGIN(Object_088FAC80, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, track_position, 0x4);
};

GT_STRUCT(Object_088FAC80_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088FAC80_2, 0xc)
    GT_MEMBER(Object_08902C00_2, point, 0x0);
};

GT_STRUCT(Object_088FACE8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088FACE8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FAD1C, 0xc) {
    GT_STRUCT_BEGIN(Object_088FAD1C, 0xc)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, cursor, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_088FAD1C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088FAD1C_1, 0x8)
    GT_MEMBER(Ptr<Object_089032FC_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900D94_1>, f4, 0x4);
};

GT_STRUCT(Object_088FAD1C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088FAD1C_2, 0x4)
    GT_MEMBER(u32, index, 0x0);
};

GT_STRUCT(Object_088FADA8, 0x8) {
    GT_STRUCT_BEGIN(Object_088FADA8, 0x8)
    GT_MEMBER(Ptr<Object_088FADA8_fallback>, fallback, 0x0);
    GT_MEMBER(Ptr<Object_088FADA8_primary>, primary, 0x4);
};

GT_STRUCT(Object_088FADA8_fallback, 0x98) {
    GT_STRUCT_BEGIN(Object_088FADA8_fallback, 0x98)
    GT_MEMBER(u32, flags, 0x94);
};

GT_STRUCT(Object_088FADA8_primary, 0x3c) {
    GT_STRUCT_BEGIN(Object_088FADA8_primary, 0x3c)
    GT_MEMBER(u32, flags, 0x38);
};

GT_STRUCT(Object_088FADF0, 0x8) {
    GT_STRUCT_BEGIN(Object_088FADF0, 0x8)
    GT_MEMBER(Ptr<Object_088FADF0_fallback>, fallback, 0x0);
    GT_MEMBER(Ptr<Object_088FADF0_primary>, primary, 0x4);
};

GT_STRUCT(Object_088FADF0_fallback, 0x9c) {
    GT_STRUCT_BEGIN(Object_088FADF0_fallback, 0x9c)
    GT_MEMBER(u32, flags, 0x98);
};

GT_STRUCT(Object_088FADF0_primary, 0x40) {
    GT_STRUCT_BEGIN(Object_088FADF0_primary, 0x40)
    GT_MEMBER(u32, flags, 0x3c);
};

GT_STRUCT(Object_088FAE2C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FAE2C, 0x8)
    GT_MEMBER(Ptr<Object_08903350>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900DE8>, f4, 0x4);
};

GT_STRUCT(Object_088FAE9C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FAE9C, 0x8)
    GT_MEMBER(Ptr<Object_089033B0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900E48>, f4, 0x4);
};

GT_STRUCT(Object_088FB028, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB028, 0x8)
    GT_MEMBER(Ptr<Object_088FB028_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088FB028_second>, f4, 0x4);
};

GT_STRUCT(Object_088FB028_first, 0x18) {
    GT_STRUCT_BEGIN(Object_088FB028_first, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088FB028_second, 0x18) {
    GT_STRUCT_BEGIN(Object_088FB028_second, 0x18)
    GT_MEMBER(float, header_float, 0x14);
};

GT_STRUCT(Object_088FB050, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB050, 0x8)
    GT_MEMBER(Ptr<Object_088FB050_fallback>, fallback, 0x0);
    GT_MEMBER(Ptr<Object_088FB050_primary>, primary, 0x4);
};

GT_STRUCT(Object_088FB050_fallback, 0x88) {
    GT_STRUCT_BEGIN(Object_088FB050_fallback, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_088FB050_primary, 0xa4) {
    GT_STRUCT_BEGIN(Object_088FB050_primary, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_088FB08C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB08C, 0x8)
    GT_MEMBER(Ptr<Object_088FB08C_fallback>, fallback, 0x0);
    GT_MEMBER(Ptr<Object_088FB08C_primary>, f4, 0x4);
};

GT_STRUCT(Object_088FB08C_fallback, 0x88) {
    GT_STRUCT_BEGIN(Object_088FB08C_fallback, 0x88)
    GT_MEMBER(u32, table_base, 0x84);
};

GT_STRUCT(Object_088FB08C_primary, 0xa4) {
    GT_STRUCT_BEGIN(Object_088FB08C_primary, 0xa4)
    GT_MEMBER(u32, table_base, 0xa0);
};

GT_STRUCT(Object_088FB100, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB100, 0x8)
    GT_MEMBER(Ptr<Object_08903350>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900DE8>, f4, 0x4);
};

GT_STRUCT(Object_088FB144, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB144, 0x8)
    GT_MEMBER(Ptr<Object_08903350>, fallback, 0x0);
    GT_MEMBER(u32, preferred, 0x4);
};

GT_STRUCT(Object_088FB1EC, 0x18) {
    GT_STRUCT_BEGIN(Object_088FB1EC, 0x18)
    GT_MEMBER(u16, count, 0x8);
    GT_MEMBER(Ptr<Object_088FB1EC_14>, elements, 0x14);
};

GT_STRUCT(Object_088FB1EC_14, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB1EC_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088FB218, 0x18) {
    GT_STRUCT_BEGIN(Object_088FB218, 0x18)
    GT_MEMBER(u16, count, 0x8);
    GT_MEMBER(Ptr<Object_088FB218_row>, f14, 0x14);
};

GT_STRUCT(Object_088FB218_row, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB218_row, 0x8)
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_088FB24C, 0x18) {
    GT_STRUCT_BEGIN(Object_088FB24C, 0x18)
    GT_MEMBER(u16, count, 0x8);
    GT_MEMBER(u32, elements, 0x14);
};

GT_STRUCT(Object_088FB560, 0x10) {
    GT_STRUCT_BEGIN(Object_088FB560, 0x10)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088FB590, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB590, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FB590_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB590_1, 0x8)
    GT_MEMBER(Ptr<Object_088FB590_fallback>, fallback, 0x0);
    GT_MEMBER(Ptr<Object_088FB590_primary>, f4, 0x4);
};

GT_STRUCT(Object_088FB590_fallback, 0x94) {
    GT_STRUCT_BEGIN(Object_088FB590_fallback, 0x94)
    GT_MEMBER(u16, f52, 0x52);
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_088FB590_primary, 0xb4) {
    GT_STRUCT_BEGIN(Object_088FB590_primary, 0xb4)
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
};

GT_STRUCT(Object_088FB5D8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB5D8_1, 0x8)
    GT_MEMBER(Ptr<Object_08903350>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900DE8>, f4, 0x4);
};

GT_STRUCT(Object_088FB5D8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB5D8_2, 0x8)
    GT_MEMBER(float, lateral, 0x0);
    GT_MEMBER(float, position, 0x4);
};

GT_STRUCT(Object_088FB668, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB668, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FB668_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB668_1, 0x8)
    GT_MEMBER(Ptr<Object_088FB668_fallback>, fallback, 0x0);
    GT_MEMBER(Ptr<Object_088FB668_primary>, primary, 0x4);
};

GT_STRUCT(Object_088FB668_fallback, 0x60) {
    GT_STRUCT_BEGIN(Object_088FB668_fallback, 0x60)
    GT_MEMBER(u16, f3A, 0x3a);
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_088FB668_primary, 0x54) {
    GT_STRUCT_BEGIN(Object_088FB668_primary, 0x54)
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_088FB6B0, 0x4) {
    GT_STRUCT_BEGIN(Object_088FB6B0, 0x4)
    GT_MEMBER(u32, coordinate_a, 0x0);
};

GT_STRUCT(Object_088FB6B0_to_a_copy_pair, 0x4) {
    GT_STRUCT_BEGIN(Object_088FB6B0_to_a_copy_pair, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088FB6B0_to_b_copy_pair, 0x4) {
    GT_STRUCT_BEGIN(Object_088FB6B0_to_b_copy_pair, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088FB6B0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_088FB6B0_1, 0x18)
    GT_MEMBER(Object_088FB6B0_to_a_copy_pair, f0, 0x0);
    GT_MEMBER(Object_088FB6B0_to_a_copy_pair, f4, 0x4);
    GT_MEMBER(Object_088FB6B0_to_a_copy_pair, f8, 0x8);
    GT_MEMBER(Object_088FB6B0_to_b_copy_pair, fC, 0xc);
    GT_MEMBER(Object_088FB6B0_to_b_copy_pair, f10, 0x10);
    GT_MEMBER(Object_088FB6B0_to_b_copy_pair, f14, 0x14);
};

GT_STRUCT(Object_088FB6B0_2, 0x18) {
    GT_STRUCT_BEGIN(Object_088FB6B0_2, 0x18)
    GT_MEMBER(Object_088FB6B0_to_a_copy_pair, f0, 0x0);
    GT_MEMBER(Object_088FB6B0_to_a_copy_pair, f4, 0x4);
    GT_MEMBER(Object_088FB6B0_to_b_copy_pair, f8, 0x8);
    GT_MEMBER(Object_088FB6B0_to_b_copy_pair, fC, 0xc);
    GT_MEMBER(Object_088FB6B0_to_b_copy_pair, f10, 0x10);
    GT_MEMBER(Object_088FB6B0_to_a_copy_pair, f14, 0x14);
};

GT_STRUCT(Object_088FB728_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088FB728_1, 0xc)
    GT_MEMBER(Vector3, point, 0x0);
};

GT_STRUCT(Object_088FB728_3, 0xc) {
    GT_STRUCT_BEGIN(Object_088FB728_3, 0xc)
    GT_MEMBER(Vector3, point, 0x0);
};

GT_STRUCT(Object_088FB8F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088FB8F8_1, 0x4)
    GT_MEMBER(float, x, 0x0);
};

GT_STRUCT(Object_088FB8F8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088FB8F8_2, 0x4)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_088FB970, 0x20) {
    GT_STRUCT_BEGIN(Object_088FB970, 0x20)
    GT_MEMBER(u16, count, 0x8);
    GT_MEMBER(Ptr<Object_088FB578>, table, 0x14);
};

GT_STRUCT(Object_088FBA1C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088FBA1C_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_088FBAEC, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBAEC, 0x4)
    GT_MEMBER(Ptr<Object_088FBAEC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_088FBAEC_vtable, 0x40) {
    GT_STRUCT_BEGIN(Object_088FBAEC_vtable, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_088FBB00, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBB00, 0x4)
    GT_MEMBER(Ptr<Object_088FBB00_0>, f0, 0x0);
};

GT_STRUCT(Object_088FBB00_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088FBB00_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088FBB00_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBB00_1, 0x4)
    GT_MEMBER(Ptr<Object_08AB8864>, name, 0x0);
};

GT_STRUCT(Object_088FBB70_0, 0x38) {
    GT_STRUCT_BEGIN(Object_088FBB70_0, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088FBB70_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_088FBB70_object, 0x1c)
    GT_MEMBER(u32, is_flagged, 0x18);
};

GT_STRUCT(Object_088FBBB0, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBBB0, 0x4)
    GT_MEMBER(Ptr<Object_088FBBB0_0>, f0, 0x0);
};

GT_STRUCT(Object_088FBBB0_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088FBBB0_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088FBBB0_target, 0x544) {
    GT_STRUCT_BEGIN(Object_088FBBB0_target, 0x544)
    GT_MEMBER(Object_08961374, node, 0x540);
};

GT_STRUCT(Object_088FBF58_target, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBF58_target, 0x4)
    GT_MEMBER(Ptr<Object_088FBF58_held>, held, 0x0);
};

GT_STRUCT(Object_088FBE28_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088FBE28_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_088FBF58_target, target, 0x4);
};

GT_STRUCT(Object_088FBE28_slots, 0x20) {
    GT_STRUCT_BEGIN(Object_088FBE28_slots, 0x20)
    GT_MEMBER(Object_088FBE28_slot[3], slot_array, 0x0);
    GT_MEMBER(Ptr<Object_088FBE28_slot>, source_slot, 0x18);
    GT_MEMBER(Ptr<Object_088FBE28_slot>, selected_slot, 0x1c);
};

GT_STRUCT(Object_088FBC04, 0x30) {
    GT_STRUCT_BEGIN(Object_088FBC04, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088FC6C4_control>, control, 0x4);
    GT_MEMBER(Object_088FBE28_slots, slots, 0x10);
};

GT_STRUCT(Object_088FCCCC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088FCCCC_slot, 0x4)
    GT_MEMBER(Ptr<Object_088FCCCC_queue>, f0, 0x0);
};

GT_STRUCT(Object_088FBC04_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088FBC04_result, 0x8)
    GT_MEMBER(Object_088FCCCC_slot, slot, 0x4);
};

GT_STRUCT(Object_088FBC1C, 0x18) {
    GT_STRUCT_BEGIN(Object_088FBC1C, 0x18)
    GT_MEMBER(Ptr<Object_08BA4DC8_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088FC5FC_control>, control, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_088FBC1C_result>, f10, 0x10);
    GT_MEMBER(Ptr<Object_088FC630_counted>, counted_block, 0x14);
};

GT_STRUCT(Object_088FD508_owner_address, 0x4) {
    GT_STRUCT_BEGIN(Object_088FD508_owner_address, 0x4)
    GT_MEMBER(Ptr<Object_088FD508_owner>, owner, 0x0);
};

GT_STRUCT(Object_088FBC1C_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088FBC1C_result, 0x8)
    GT_MEMBER(Object_088FD508_owner_address, owner_address, 0x4);
};

GT_STRUCT(Object_088FBC34_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBC34_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088FBC40, 0x30) {
    GT_STRUCT_BEGIN(Object_088FBC40, 0x30)
    GT_MEMBER(Ptr<Object_088FBC40_holder>, holder, 0x2c);
};

GT_STRUCT(Object_088FBC40_first, 0x8) {
    GT_STRUCT_BEGIN(Object_088FBC40_first, 0x8)
    GT_MEMBER(Ptr<Object_088FBC40_first_4>, f4, 0x4);
};

GT_STRUCT(Object_088FBC40_first_4, 0x30) {
    GT_STRUCT_BEGIN(Object_088FBC40_first_4, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FBC40_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBC40_holder, 0x4)
    GT_MEMBER(Ptr<Object_088FBC40_first>, f0, 0x0);
};

GT_STRUCT(Object_088FBC98_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088FBC98_1, 0x14)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B1BE48>, f10, 0x10);
};

GT_STRUCT(Object_088FBC98_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBC98_2, 0x4)
    GT_MEMBER(Ptr<Object_088FBC98_2_0>, method_table, 0x0);
};

GT_STRUCT(Object_088FBC98_2_0, 0x70) {
    GT_STRUCT_BEGIN(Object_088FBC98_2_0, 0x70)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_088FBC98_current, 0x54c) {
    GT_STRUCT_BEGIN(Object_088FBC98_current, 0x54c)
    GT_MEMBER(Object_08961310, f540, 0x540);
};

GT_STRUCT(Object_088FBDC0_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088FBDC0_1, 0x20)
    GT_MEMBER(Ptr<Object_08B1BE58>, f10, 0x10);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_088FBDC0_object, 0x38) {
    GT_STRUCT_BEGIN(Object_088FBDC0_object, 0x38)
    GT_MEMBER(Ptr<Object_088FBDC0_owner>, f4, 0x4);
    GT_MEMBER(Object_0890640C, f34, 0x34);
};

GT_STRUCT(Object_088FBDC0_owner, 0x30) {
    GT_STRUCT_BEGIN(Object_088FBDC0_owner, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FBF58_held, 0x4) {
    GT_STRUCT_BEGIN(Object_088FBF58_held, 0x4)
    GT_MEMBER(Ptr<Object_088FBF58_held_0>, method_table, 0x0);
};

GT_STRUCT(Object_088FBF58_held_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088FBF58_held_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088FC080, 0x4) {
    GT_STRUCT_BEGIN(Object_088FC080, 0x4)
    GT_MEMBER(Ptr<Object_088FC080_0>, method_table, 0x0);
};

GT_STRUCT(Object_088FC080_0, 0x38) {
    GT_STRUCT_BEGIN(Object_088FC080_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088FC080_object, 0x38) {
    GT_STRUCT_BEGIN(Object_088FC080_object, 0x38)
    GT_MEMBER(Ptr<Object_088FC080_object_4>, f4, 0x4);
    GT_MEMBER(Object_08906378, f34, 0x34);
};

GT_STRUCT(Object_088FC080_object_4, 0x30) {
    GT_STRUCT_BEGIN(Object_088FC080_object_4, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FC0D4, 0x4) {
    GT_STRUCT_BEGIN(Object_088FC0D4, 0x4)
    GT_MEMBER(Ptr<Object_088FC0D4_0>, f0, 0x0);
};

GT_STRUCT(Object_088FC0D4_0, 0x38) {
    GT_STRUCT_BEGIN(Object_088FC0D4_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088FC0D4_r, 0x38) {
    GT_STRUCT_BEGIN(Object_088FC0D4_r, 0x38)
    GT_MEMBER(Ptr<Object_088FC0D4_r_4>, f4, 0x4);
    GT_MEMBER(Object_08906378, f34, 0x34);
};

GT_STRUCT(Object_088FC0D4_r_4, 0x30) {
    GT_STRUCT_BEGIN(Object_088FC0D4_r_4, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FC13C_r, 0x38) {
    GT_STRUCT_BEGIN(Object_088FC13C_r, 0x38)
    GT_MEMBER(Ptr<Object_088FC13C_r_4>, f4, 0x4);
    GT_MEMBER(Object_08906378, f34, 0x34);
};

GT_STRUCT(Object_088FC13C_r_4, 0x30) {
    GT_STRUCT_BEGIN(Object_088FC13C_r_4, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FC1B4, 0x4) {
    GT_STRUCT_BEGIN(Object_088FC1B4, 0x4)
    GT_MEMBER(Ptr<Object_088FC1B4_0>, method_table, 0x0);
};

GT_STRUCT(Object_088FC1B4_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088FC1B4_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088FC1B4_record, 0x38) {
    GT_STRUCT_BEGIN(Object_088FC1B4_record, 0x38)
    GT_MEMBER(Ptr<Object_088FC1B4_record_4>, f4, 0x4);
    GT_MEMBER(Object_08906378, f34, 0x34);
};

GT_STRUCT(Object_088FC1B4_record_4, 0x30) {
    GT_STRUCT_BEGIN(Object_088FC1B4_record_4, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FC214_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088FC214_1, 0x4)
    GT_MEMBER(Ptr<Object_088FC214_table>, table, 0x0);
};

GT_STRUCT(Object_088FC214_entry, 0x558) {
    GT_STRUCT_BEGIN(Object_088FC214_entry, 0x558)
    GT_MEMBER(Ptr<Object_088FC214_entry_4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088FC214_handle>, f18, 0x18);
    GT_MEMBER(Object_08906378, f34, 0x34);
    GT_MEMBER(Object_089613A8, keyed_flag, 0x540);
};

GT_STRUCT(Object_088FC214_entry_4, 0x30) {
    GT_STRUCT_BEGIN(Object_088FC214_entry_4, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FC214_handle, 0x4c) {
    GT_STRUCT_BEGIN(Object_088FC214_handle, 0x4c)
    GT_MEMBER(Ptr<Object_088FC214_holder>, holder, 0x48);
};

GT_STRUCT(Object_088FC214_holder, 0x1c) {
    GT_STRUCT_BEGIN(Object_088FC214_holder, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088FC214_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088FC214_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_088FC2FC, 0x8) {
    GT_STRUCT_BEGIN(Object_088FC2FC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control, 0x4);
};

GT_STRUCT(Object_088FC2FC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088FC2FC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control, 0x4);
};

GT_STRUCT(Object_088FC45C, 0x4) {
    GT_STRUCT_BEGIN(Object_088FC45C, 0x4)
    GT_MEMBER(Ptr<Object_088FC45C_table>, f0, 0x0);
};

GT_STRUCT(Object_088FC45C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_088FC45C_1, 0x24)
    GT_MEMBER(Ptr<Object_08869D1C_1>, word_list, 0x0);
    GT_MEMBER(Ptr<Object_08885F78_1>, first_child, 0x4);
    GT_MEMBER(Ptr<Object_08885F78_1>, second_child, 0x8);
    GT_MEMBER(Ptr<Object_08885F78_1>, last_child, 0xc);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088FC45C_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_088FC45C_receiver, 0x4)
    GT_MEMBER(Ptr<Object_088FC45C_receiver_table>, receiver_table, 0x0);
};

GT_STRUCT(Object_088FC45C_receiver_table, 0x20) {
    GT_STRUCT_BEGIN(Object_088FC45C_receiver_table, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_088FC45C_result, 0x30) {
    GT_STRUCT_BEGIN(Object_088FC45C_result, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088FC45C_table, 0x3c) {
    GT_STRUCT_BEGIN(Object_088FC45C_table, 0x3c)
    GT_MEMBER(u32, method, 0x38);
};

GT_STRUCT(Object_088FC45C_target, 0x6c) {
    GT_STRUCT_BEGIN(Object_088FC45C_target, 0x6c)
    GT_MEMBER(Ptr<Object_088FC45C_result>, f4, 0x4);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(Object_089064D8, f34, 0x34);
    GT_MEMBER(Object_089064D8_4, f6C, 0x6c);
};

GT_STRUCT(Object_088FC5FC_1, 0x18) {
    GT_STRUCT_BEGIN(Object_088FC5FC_1, 0x18)
    GT_MEMBER(Ptr<Object_08BA4DC8_table>, method_table, 0x10);
    GT_MEMBER(Ptr<Object_088FC5FC_control>, f14, 0x14);
};

GT_STRUCT(Object_088FC5FC_control, 0x8) {
    GT_STRUCT_BEGIN(Object_088FC5FC_control, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_088FC630_counted, 0xc) {
    GT_STRUCT_BEGIN(Object_088FC630_counted, 0xc)
    GT_MEMBER(Ptr<Object_088FC630_counted_0>, method_table, 0x0);
    GT_MEMBER(u32, use_count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088FC630_counted_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088FC630_counted_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088FC6C4_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088FC6C4_1, 0x30)
    GT_MEMBER(Ptr<Object_088FC6C4_source>, source, 0x2c);
};

GT_STRUCT(Object_088FC6C4_control, 0x8) {
    GT_STRUCT_BEGIN(Object_088FC6C4_control, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_088FC6C4_source, 0x8) {
    GT_STRUCT_BEGIN(Object_088FC6C4_source, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088FC6C4_control>, control, 0x4);
};

GT_STRUCT(Object_088FCCCC_address_add, 0x4) {
    GT_STRUCT_BEGIN(Object_088FCCCC_address_add, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088FC6FC_block, 0xc) {
    GT_STRUCT_BEGIN(Object_088FC6FC_block, 0xc)
    GT_MEMBER(Ptr<Object_088FC6FC_table>, f0, 0x0);
    GT_MEMBER(Object_088FCCCC_address_add, reference_count, 0x4);
    GT_MEMBER(Object_088FCCCC_address_add, weak_count, 0x8);
};

GT_STRUCT(Object_088FC6FC_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088FC6FC_result, 0x8)
    GT_MEMBER(Ptr<Object_088FBC04_result>, previous_object, 0x0);
    GT_MEMBER(Ptr<Object_088FC6FC_block>, block, 0x4);
};

GT_STRUCT(Object_088FC6FC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088FC6FC_table, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, destroy, 0xc);
};

GT_STRUCT(Object_088FC794, 0x54c) {
    GT_STRUCT_BEGIN(Object_088FC794, 0x54c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_0889C2C0_5, owner, 0x4);
    GT_MEMBER(Ptr<Object_08863348_first_data>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088D8B20_previous>, first_block, 0xc);
    GT_MEMBER(Ptr<Object_088D8B20_middle>, middle_block, 0x10);
    GT_MEMBER(Ptr<Object_088D8B20_previous>, second_block, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, flags, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Object_089000CC, f6C, 0x6c);
    GT_MEMBER(Object_08910FA0, f528, 0x528);
    GT_MEMBER(u32, pair_v0, 0x530);
    GT_MEMBER(u32, pair_v1, 0x534);
    GT_MEMBER(u32, f538, 0x538);
    GT_MEMBER(u32, f53C, 0x53c);
    GT_MEMBER(Object_08961310, ring_list, 0x540);
};

GT_STRUCT(Object_088FC794_object, 0xf0) {
    GT_STRUCT_BEGIN(Object_088FC794_object, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088FCCCC_callback_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088FCCCC_callback_slot, 0x8)
    GT_MEMBER(Ptr<Object_08BBD210>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088FCCCC_deleter>, deleter, 0x4);
};

GT_STRUCT(Object_088FCCCC_deleter, 0x4) {
    GT_STRUCT_BEGIN(Object_088FCCCC_deleter, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_088FCCCC_queue, 0xf0) {
    GT_STRUCT_BEGIN(Object_088FCCCC_queue, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088FCCCC_self, 0x4) {
    GT_STRUCT_BEGIN(Object_088FCCCC_self, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_088FD0F0_owner, 0xf0) {
    GT_STRUCT_BEGIN(Object_088FD0F0_owner, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088FD0F0_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_088FD0F0_receiver, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_088FD0F0_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088FD0F0_slot, 0x8)
    GT_MEMBER(Ptr<Object_08BBD154>, node, 0x0);
    GT_MEMBER(u32, previous, 0x4);
};

GT_STRUCT(Object_088FD508, 0x18) {
    GT_STRUCT_BEGIN(Object_088FD508, 0x18)
    GT_MEMBER(Ptr<Object_088FBC1C_result>, f10, 0x10);
    GT_MEMBER(Ptr<Object_088FC630_counted>, previous, 0x14);
};

GT_STRUCT(Object_088FD508_argument, 0x4) {
    GT_STRUCT_BEGIN(Object_088FD508_argument, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_088FD508_old_node, 0x4) {
    GT_STRUCT_BEGIN(Object_088FD508_old_node, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_088FD508_owner, 0xf0) {
    GT_STRUCT_BEGIN(Object_088FD508_owner, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088FD508_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088FD508_slot, 0x8)
    GT_MEMBER(Ptr<Object_08BBD154>, node, 0x0);
    GT_MEMBER(Ptr<Object_088FD508_old_node>, old_node, 0x4);
};

GT_STRUCT(Object_088FD980, 0x2c) {
    GT_STRUCT_BEGIN(Object_088FD980, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, biased_byte, 0x28);
};

GT_STRUCT(Object_088FD9AC, 0x18) {
    GT_STRUCT_BEGIN(Object_088FD9AC, 0x18)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, table_offset, 0x14);
};

GT_STRUCT(Object_088FD9D0_object, 0x11) {
    GT_STRUCT_BEGIN(Object_088FD9D0_object, 0x11)
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_088FD9F0, 0x8) {
    GT_STRUCT_BEGIN(Object_088FD9F0, 0x8)
    GT_MEMBER(u32, count_word, 0x0);
    GT_MEMBER(u32, offset, 0x4);
};

GT_STRUCT(Object_088FDA54, 0x28) {
    GT_STRUCT_BEGIN(Object_088FDA54, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088FDA84_header, 0x8) {
    GT_STRUCT_BEGIN(Object_088FDA84_header, 0x8)
    GT_MEMBER(u32, table, 0x4);
};

GT_STRUCT(Object_088FDB00, 0x1c) {
    GT_STRUCT_BEGIN(Object_088FDB00, 0x1c)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088FDB2C, 0x24) {
    GT_STRUCT_BEGIN(Object_088FDB2C, 0x24)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088FDB58, 0x28) {
    GT_STRUCT_BEGIN(Object_088FDB58, 0x28)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, second_table, 0x24);
};

GT_STRUCT(Object_088FDD40_result, 0x10) {
    GT_STRUCT_BEGIN(Object_088FDD40_result, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088FDD68_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088FDD68_object, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088FDD90, 0x20) {
    GT_STRUCT_BEGIN(Object_088FDD90, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, first_table, 0x1c);
};

GT_STRUCT(Object_088FDDD4, 0x18) {
    GT_STRUCT_BEGIN(Object_088FDDD4, 0x18)
    GT_MEMBER(u32, table_base, 0x14);
};

GT_STRUCT(Object_088FDF80, 0x8) {
    GT_STRUCT_BEGIN(Object_088FDF80, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FDF8C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FDF8C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FDF98, 0x8) {
    GT_STRUCT_BEGIN(Object_088FDF98, 0x8)
    GT_MEMBER(u32, block, 0x4);
};

GT_STRUCT(Object_088FDFE0, 0x18) {
    GT_STRUCT_BEGIN(Object_088FDFE0, 0x18)
    GT_MEMBER(Ptr<Object_088FDFE0>, f0, 0x0);
    GT_MEMBER(u32, forward, 0x4);
    GT_MEMBER(u32, a0_value, 0x8);
    GT_MEMBER(u32, a1_value, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, last_pointer, 0x14);
};

GT_STRUCT(Object_088FE03C, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE03C, 0x4)
    GT_MEMBER(Ptr<Object_088FDFE0>, held_block, 0x0);
};

GT_STRUCT(Object_088FE08C, 0x8) {
    GT_STRUCT_BEGIN(Object_088FE08C, 0x8)
    GT_MEMBER(Ptr<Object_088FDFE0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FE2A4, 0x9) {
    GT_STRUCT_BEGIN(Object_088FE2A4, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_088FE2B4, 0xd) {
    GT_STRUCT_BEGIN(Object_088FE2B4, 0xd)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_088FE2E0, 0xa) {
    GT_STRUCT_BEGIN(Object_088FE2E0, 0xa)
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_088FE364, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE364, 0x4)
    GT_MEMBER(Ptr<Object_088FE364_0>, f0, 0x0);
};

GT_STRUCT(Object_088FE364_0, 0x0) {
    GT_STRUCT_BEGIN(Object_088FE364_0, 0x0)
};

GT_STRUCT(Object_088FE370, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE370, 0x4)
    GT_MEMBER(Ptr<Object_088FE370_result>, f0, 0x0);
};

GT_STRUCT(Object_088FE370_result, 0x34) {
    GT_STRUCT_BEGIN(Object_088FE370_result, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088FE37C, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE37C, 0x4)
    GT_MEMBER(Ptr<Object_088FE37C_0>, f0, 0x0);
};

GT_STRUCT(Object_088FE37C_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088FE37C_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088FE390, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE390, 0x4)
    GT_MEMBER(Ptr<Object_08898918_1>, second_table, 0x0);
};

GT_STRUCT(Object_088FE3A4_inner, 0x6c) {
    GT_STRUCT_BEGIN(Object_088FE3A4_inner, 0x6c)
    GT_MEMBER(Ptr<Object_08899AB0_1>, f18, 0x18);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_088FE3A4_owner, 0x4c) {
    GT_STRUCT_BEGIN(Object_088FE3A4_owner, 0x4c)
    GT_MEMBER(Ptr<Object_088FE3A4_inner>, inner, 0x48);
};

GT_STRUCT(Object_088FE470_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088FE470_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088FE470_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_088FE470_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088FE518, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE518, 0x4)
    GT_MEMBER(Ptr<Object_088FE518_object>, f0, 0x0);
};

GT_STRUCT(Object_088FE518_object, 0x24) {
    GT_STRUCT_BEGIN(Object_088FE518_object, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088FE99C_helper, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE99C_helper, 0x4)
    GT_MEMBER(Ptr<Object_088FE99C_table>, f0, 0x0);
};

GT_STRUCT(Object_088FE99C_table, 0x4) {
    GT_STRUCT_BEGIN(Object_088FE99C_table, 0x4)
    GT_MEMBER(u32, function_pointer, 0x0);
};

GT_STRUCT(Object_088FEA94, 0x128) {
    GT_STRUCT_BEGIN(Object_088FEA94, 0x128)
    GT_MEMBER(Ptr<Object_088FEA94_state>, state, 0x0);
    GT_MEMBER(Ptr<u32>, shared, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x10);
};

GT_STRUCT(Object_088FEA94_state, 0x48) {
    GT_STRUCT_BEGIN(Object_088FEA94_state, 0x48)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_088FED3C_source, 0x8) {
    GT_STRUCT_BEGIN(Object_088FED3C_source, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FEFC0, 0x8) {
    GT_STRUCT_BEGIN(Object_088FEFC0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088FEFC0_result>, f4, 0x4);
};

GT_STRUCT(Object_088FEFC0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088FEFC0_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088FEFC0_result>, control, 0x4);
};

GT_STRUCT(Object_088FEFC0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_088FEFC0_result, 0x4)
    GT_MEMBER(Ptr<Object_088FEFC0_table>, table, 0x0);
};

GT_STRUCT(Object_088FEFC0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088FEFC0_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088FF120, 0x128) {
    GT_STRUCT_BEGIN(Object_088FF120, 0x128)
    GT_MEMBER(Ptr<Object_088FF120_node>, node, 0x0);
    GT_MEMBER(Ptr<u32>, obj, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x10);
};

GT_STRUCT(Object_088FF120_node, 0x48) {
    GT_STRUCT_BEGIN(Object_088FF120_node, 0x48)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_088FF228_callback, 0x4) {
    GT_STRUCT_BEGIN(Object_088FF228_callback, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_088FF228_callback_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_088FF228_callback_pair, 0x8)
    GT_MEMBER(Ptr<Object_088FF228_callback>, callback, 0x4);
};

GT_STRUCT(Object_088FF228_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088FF228_object, 0x4)
    GT_MEMBER(Ptr<Object_088FF228_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088FF228_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088FF228_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088FF228_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_088FF228_owner, 0x4)
    GT_MEMBER(Ptr<u32>, function_pointer, 0x0);
};

GT_STRUCT(Object_088FF228_pending, 0xf0) {
    GT_STRUCT_BEGIN(Object_088FF228_pending, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088FF228_request, 0xf0) {
    GT_STRUCT_BEGIN(Object_088FF228_request, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088FF228_submitted, 0xf0) {
    GT_STRUCT_BEGIN(Object_088FF228_submitted, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088FFFF8, 0x20) {
    GT_STRUCT_BEGIN(Object_088FFFF8, 0x20)
    GT_MEMBER(u32[4], f0, 0x0);
    GT_MEMBER(Object_08BD2A58, f10, 0x10);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088FFFF8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088FFFF8_1, 0xc)
    GT_MEMBER(u16, answer, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

}  // namespace gt::game
