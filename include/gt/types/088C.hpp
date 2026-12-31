// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_088C0738_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088C0738_1, 0x1c)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, is_facing, 0x18);
};

GT_STRUCT(Object_088C10B0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088C10B0_1, 0x14)
    GT_MEMBER(float, input, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, answer, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088C12B0_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088C12B0_1, 0x20)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, ratio, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088C12B0_engine, 0x10) {
    GT_STRUCT_BEGIN(Object_088C12B0_engine, 0x10)
    GT_MEMBER(Ptr<Object_088C12B0_engine_C>, fC, 0xc);
};

GT_STRUCT(Object_088C12B0_engine_C, 0x6c8) {
    GT_STRUCT_BEGIN(Object_088C12B0_engine_C, 0x6c8)
    GT_MEMBER(float, f6C4, 0x6c4);
};

GT_STRUCT(Object_088C12B0_engine_v2, 0x3fd) {
    GT_STRUCT_BEGIN(Object_088C12B0_engine_v2, 0x3fd)
    GT_MEMBER(u8, f3FC, 0x3fc);
};

GT_STRUCT(Object_088C12B0_entry_v2, 0x58) {
    GT_STRUCT_BEGIN(Object_088C12B0_entry_v2, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_088C12B0_first_slot, 0x18) {
    GT_STRUCT_BEGIN(Object_088C12B0_first_slot, 0x18)
    GT_MEMBER(float, end, 0x14);
};

GT_STRUCT(Object_088C12B0_found, 0x2) {
    GT_STRUCT_BEGIN(Object_088C12B0_found, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(s8, following, 0x1);
};

GT_STRUCT(Object_088C12B0_node, 0xea) {
    GT_STRUCT_BEGIN(Object_088C12B0_node, 0xea)
    GT_MEMBER(u8, column, 0xe9);
};

GT_STRUCT(Object_088C12B0_second_slot, 0x18) {
    GT_STRUCT_BEGIN(Object_088C12B0_second_slot, 0x18)
    GT_MEMBER(float, start, 0x14);
};

GT_STRUCT(Object_088C22C8_entry, 0x26) {
    GT_STRUCT_BEGIN(Object_088C22C8_entry, 0x26)
    GT_MEMBER(u8, f25, 0x25);
};

GT_STRUCT(Object_088C22C8_found, 0x3fd) {
    GT_STRUCT_BEGIN(Object_088C22C8_found, 0x3fd)
    GT_MEMBER(u8, toggle, 0x3fc);
};

GT_STRUCT(Object_088C2724_step, 0x1c) {
    GT_STRUCT_BEGIN(Object_088C2724_step, 0x1c)
    GT_MEMBER(float, span, 0x18);
};

GT_STRUCT(Object_088C2A9C_second_point, 0x8) {
    GT_STRUCT_BEGIN(Object_088C2A9C_second_point, 0x8)
    GT_MEMBER(float, second_coord, 0x4);
};

GT_STRUCT(Object_088C2E20_found, 0x26) {
    GT_STRUCT_BEGIN(Object_088C2E20_found, 0x26)
    GT_MEMBER(u8, is_early_slot, 0x25);
};

GT_STRUCT(Object_088C2E20_table_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_088C2E20_table_v2, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088C3118_1, 0x28) {
    GT_STRUCT_BEGIN(Object_088C3118_1, 0x28)
    GT_MEMBER(Ptr<Object_088984E4>, owner, 0x0);
    GT_MEMBER(Object_088BC9A8, params, 0x4);
    GT_MEMBER(Ptr<Object_088BB4B8_1>, density_record, 0x14);
    GT_MEMBER(Ptr<Object_088BB664_1>, geometry, 0x18);
    GT_MEMBER(u32, list, 0x1c);
    GT_MEMBER(Ptr<Object_088C3118_path>, path, 0x24);
};

GT_STRUCT(Object_088C3118_again, 0xc) {
    GT_STRUCT_BEGIN(Object_088C3118_again, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088C3118_first, 0x8) {
    GT_STRUCT_BEGIN(Object_088C3118_first, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088C3118_first_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_088C3118_first_v2, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088C3118_last, 0x18) {
    GT_STRUCT_BEGIN(Object_088C3118_last, 0x18)
    GT_MEMBER(float, lower, 0x14);
};

GT_STRUCT(Object_088C3118_path, 0xa8) {
    GT_STRUCT_BEGIN(Object_088C3118_path, 0xa8)
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, selector, 0x11);
    GT_MEMBER(u8, kind, 0x12);
    GT_MEMBER(float, reached, 0x18);
    GT_MEMBER(float, end, 0x1c);
    GT_MEMBER(u8, f6D, 0x6d);
    GT_MEMBER(u8, fA5, 0xa5);
};

GT_STRUCT(Object_088C3118_world, 0x1364) {
    GT_STRUCT_BEGIN(Object_088C3118_world, 0x1364)
    GT_MEMBER(float, reached, 0x1360);
};

GT_STRUCT(Object_088C35F0_old_low, 0x0) {
    GT_STRUCT_BEGIN(Object_088C35F0_old_low, 0x0)
};

GT_STRUCT(Object_088C35F0_record, 0x28) {
    GT_STRUCT_BEGIN(Object_088C35F0_record, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088C36E4_found, 0x2c) {
    GT_STRUCT_BEGIN(Object_088C36E4_found, 0x2c)
    GT_MEMBER(Ptr<Object_088C36E4_found_28>, f28, 0x28);
};

GT_STRUCT(Object_088C36E4_found_28, 0x52) {
    GT_STRUCT_BEGIN(Object_088C36E4_found_28, 0x52)
    GT_MEMBER(u8, f51, 0x51);
};

GT_STRUCT(Object_088C37C0_q, 0xa4) {
    GT_STRUCT_BEGIN(Object_088C37C0_q, 0xa4)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u16, f48, 0x48);
    GT_MEMBER(u8, f4A, 0x4a);
    GT_MEMBER(u8, f4B, 0x4b);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(u8, f51, 0x51);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u8, fA0, 0xa0);
    GT_MEMBER(u8, fA1, 0xa1);
};

GT_STRUCT(Object_088C38AC_2, 0xa4) {
    GT_STRUCT_BEGIN(Object_088C38AC_2, 0xa4)
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(u16, sector_flags, 0x48);
    GT_MEMBER(u8, cars_ahead_count, 0x50);
    GT_MEMBER(u8, tag, 0x51);
    GT_MEMBER(float, side_gap, 0x60);
    GT_MEMBER(u8, f6E, 0x6e);
    GT_MEMBER(float, distance, 0x98);
    GT_MEMBER(float, distance_along_direction, 0x9c);
    GT_MEMBER(u8, nearest_car_id, 0xa0);
    GT_MEMBER(s8, other_car_id, 0xa1);
    GT_MEMBER(u8, fA2, 0xa2);
};

GT_STRUCT(Object_088C4A90_base, 0x4) {
    GT_STRUCT_BEGIN(Object_088C4A90_base, 0x4)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_088C4AE0_base, 0x4) {
    GT_STRUCT_BEGIN(Object_088C4AE0_base, 0x4)
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_088C4D5C, 0x14) {
    GT_STRUCT_BEGIN(Object_088C4D5C, 0x14)
    GT_MEMBER(Ptr<Object_088983DC_table_v2>, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x4);
    GT_MEMBER(u32, third_method_table, 0x8);
    GT_MEMBER(u32, fourth_method_table, 0xc);
    GT_MEMBER(Ptr<Object_08898918_1>, track, 0x10);
};

GT_STRUCT(Object_088C4D5C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088C4D5C_1, 0x14)
    GT_MEMBER(u32, member_result, 0x0);
    GT_MEMBER(Ptr<Object_088C4D5C>, self, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088C4DBC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088C4DBC_1, 0x14)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(Vector3, f8, 0x8);
};

GT_STRUCT(Object_088C4EB8_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088C4EB8_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088C4EB8_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_088C4EB8_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088C4FFC_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088C4FFC_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088C4FFC_record, 0xc) {
    GT_STRUCT_BEGIN(Object_088C4FFC_record, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088C50AC, 0x8) {
    GT_STRUCT_BEGIN(Object_088C50AC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088C50B8, 0x8) {
    GT_STRUCT_BEGIN(Object_088C50B8, 0x8)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088C50C4, 0x8) {
    GT_STRUCT_BEGIN(Object_088C50C4, 0x8)
    GT_MEMBER(u32, base_offset, 0x4);
};

GT_STRUCT(Object_088C50D4_given, 0x18) {
    GT_STRUCT_BEGIN(Object_088C50D4_given, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088C52A0_given, 0x3) {
    GT_STRUCT_BEGIN(Object_088C52A0_given, 0x3)
    GT_MEMBER(s8, f2, 0x2);
};

GT_STRUCT(Object_088C52A0_given_v2, 0x3) {
    GT_STRUCT_BEGIN(Object_088C52A0_given_v2, 0x3)
    GT_MEMBER(s8, f2, 0x2);
};

GT_STRUCT(Object_088C5324_entry, 0x3) {
    GT_STRUCT_BEGIN(Object_088C5324_entry, 0x3)
    GT_MEMBER(s8, skip_count, 0x2);
};

GT_STRUCT(Object_088C53FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088C53FC_1, 0x4)
    GT_MEMBER(Ptr<Object_088C53FC_1_0>, f0, 0x0);
};

GT_STRUCT(Object_088C53FC_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_088C53FC_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088C541C, 0x18) {
    GT_STRUCT_BEGIN(Object_088C541C, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Ptr<u32>, array, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_088C544C, 0x18) {
    GT_STRUCT_BEGIN(Object_088C544C, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, lane_object, 0x4);
    GT_MEMBER(float, frame_time, 0x8);
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Ptr<u32>, array, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_088C5BF0_entry, 0x40) {
    GT_STRUCT_BEGIN(Object_088C5BF0_entry, 0x40)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(float, angle, 0x24);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
    GT_MEMBER(u8, f2B, 0x2b);
    GT_MEMBER(float, length, 0x2c);
    GT_MEMBER(float, rise, 0x30);
    GT_MEMBER(float, slope_angle, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088C544C_result, 0x80) {
    GT_STRUCT_BEGIN(Object_088C544C_result, 0x80)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_088C5BF0_entry[1], entries, 0x40);
};

GT_STRUCT(Object_088C547C_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_088C547C_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088C54AC_entry_54, 0x40) {
    GT_STRUCT_BEGIN(Object_088C54AC_entry_54, 0x40)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_088C54AC_entry, 0x94) {
    GT_STRUCT_BEGIN(Object_088C54AC_entry, 0x94)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(Object_088C54AC_entry_54[1], f54, 0x54);
};

GT_STRUCT(Object_088C55C4_result_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_088C55C4_result_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088C55FC_rows, 0x40) {
    GT_STRUCT_BEGIN(Object_088C55FC_rows, 0x40)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088C55FC_table, 0x80) {
    GT_STRUCT_BEGIN(Object_088C55FC_table, 0x80)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_088C55FC_rows, rows, 0x40);
};

GT_STRUCT(Object_088C5658_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088C5658_2, 0x8)
    GT_MEMBER(u32, first_element, 0x0);
    GT_MEMBER(u32, second_element, 0x4);
};

GT_STRUCT(Object_088C574C, 0x8) {
    GT_STRUCT_BEGIN(Object_088C574C, 0x8)
    GT_MEMBER(Ptr<Object_088C541C>, f4, 0x4);
};

GT_STRUCT(Object_088C5754, 0x8) {
    GT_STRUCT_BEGIN(Object_088C5754, 0x8)
    GT_MEMBER(Ptr<Object_088C541C>, f4, 0x4);
};

GT_STRUCT(Object_088C5834, 0x4) {
    GT_STRUCT_BEGIN(Object_088C5834, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_088C5834_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088C5834_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088C5834_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088C5834_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088C58F0_4, 0x4) {
    GT_STRUCT_BEGIN(Object_088C58F0_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088C58F0_5, 0x4) {
    GT_STRUCT_BEGIN(Object_088C58F0_5, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088C58F0_6, 0x4) {
    GT_STRUCT_BEGIN(Object_088C58F0_6, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088C5BF0_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088C5BF0_1, 0x1c)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(Ptr<Object_088C5BF0_1>, f4, 0x4);
    GT_MEMBER(u32, count, 0x14);
    GT_MEMBER(Ptr<u32>, array, 0x18);
};

GT_STRUCT(Object_088C5BF0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088C5BF0_3, 0x4)
    GT_MEMBER(Ptr<Object_088C5BF0_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088C5BF0_3_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088C5BF0_3_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088C6304_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088C6304_1, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<Object_088C5BF0_1>, f4, 0x4);
    GT_MEMBER(u32, lane_object, 0x8);
    GT_MEMBER(Ptr<Object_088C5834>, fC, 0xc);
    GT_MEMBER(Ptr<Object_088C5BF0_3>, f10, 0x10);
};

GT_STRUCT(Object_088C63A8, 0x8) {
    GT_STRUCT_BEGIN(Object_088C63A8, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088C541C>, child, 0x4);
};

GT_STRUCT(Object_088C64AC, 0x40) {
    GT_STRUCT_BEGIN(Object_088C64AC, 0x40)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(float, z, 0xc);
    GT_MEMBER(float, distance, 0x14);
    GT_MEMBER(float, radius, 0x18);
    GT_MEMBER(float, heading, 0x24);
    GT_MEMBER(float, turn, 0x2c);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088C66E4, 0x4) {
    GT_STRUCT_BEGIN(Object_088C66E4, 0x4)
    GT_MEMBER(Ptr<Object_088C66E4_table>, f0, 0x0);
};

GT_STRUCT(Object_088C66E4_node, 0x4) {
    GT_STRUCT_BEGIN(Object_088C66E4_node, 0x4)
    GT_MEMBER(Ptr<Object_088C66E4_node_0>, f0, 0x0);
};

GT_STRUCT(Object_088C66E4_node_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088C66E4_node_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088C66E4_table, 0x18) {
    GT_STRUCT_BEGIN(Object_088C66E4_table, 0x18)
    GT_MEMBER(u32, step_method, 0x14);
};

GT_STRUCT(Object_088C686C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088C686C_1, 0x4)
    GT_MEMBER(Ptr<Object_088C686C_table>, f0, 0x0);
};

GT_STRUCT(Object_088C686C_2, 0x40) {
    GT_STRUCT_BEGIN(Object_088C686C_2, 0x40)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, position, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, position_x, 0x28);
    GT_MEMBER(u32, position_y, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, negative_sine, 0x34);
    GT_MEMBER(u32, cosine, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088C686C_first_point, 0x18) {
    GT_STRUCT_BEGIN(Object_088C686C_first_point, 0x18)
    GT_MEMBER(u32, key, 0x14);
};

GT_STRUCT(Object_088C686C_here, 0x18) {
    GT_STRUCT_BEGIN(Object_088C686C_here, 0x18)
    GT_MEMBER(u32, key, 0x14);
};

GT_STRUCT(Object_088C686C_last_point, 0x18) {
    GT_STRUCT_BEGIN(Object_088C686C_last_point, 0x18)
    GT_MEMBER(u32, key, 0x14);
};

GT_STRUCT(Object_088C686C_table, 0x18) {
    GT_STRUCT_BEGIN(Object_088C686C_table, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088C686C_there, 0x18) {
    GT_STRUCT_BEGIN(Object_088C686C_there, 0x18)
    GT_MEMBER(u32, key, 0x14);
};

GT_STRUCT(Object_088C6B34, 0x4) {
    GT_STRUCT_BEGIN(Object_088C6B34, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_088C6B34_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088C6B34_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088C6B34_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088C6B34_3, 0x4)
    GT_MEMBER(u32, index, 0x0);
};

GT_STRUCT(Object_088C6B34_final_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6B34_final_record, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6B34_first_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6B34_first_record, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6B34_lower_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6B34_lower_record, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6B34_upper_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6B34_upper_record, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6CB8_before, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6CB8_before, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6CB8_current, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6CB8_current, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6CB8_first, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6CB8_first, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088C6CB8_last, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6CB8_last, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6CB8_second_last, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6CB8_second_last, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088C6CB8_wrap_element, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6CB8_wrap_element, 0x18)
    GT_MEMBER(float, key, 0x14);
};

GT_STRUCT(Object_088C6EB4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088C6EB4_1, 0x4)
    GT_MEMBER(Ptr<Object_088C6EB4_table>, method_table, 0x0);
};

GT_STRUCT(Object_088C6EB4_2, 0x40) {
    GT_STRUCT_BEGIN(Object_088C6EB4_2, 0x40)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Vector3, f28, 0x28);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, cosine, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088C6EB4_table, 0x18) {
    GT_STRUCT_BEGIN(Object_088C6EB4_table, 0x18)
    GT_MEMBER(u32, length_method, 0x14);
};

GT_STRUCT(Object_088C711C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088C711C_1, 0x4)
    GT_MEMBER(Ptr<Object_088C711C_table>, method_table, 0x0);
};

GT_STRUCT(Object_088C711C_2, 0x40) {
    GT_STRUCT_BEGIN(Object_088C711C_2, 0x40)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, remaining_distance, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Vector3, out_position, 0x28);
    GT_MEMBER(u32, negative_sine, 0x34);
    GT_MEMBER(u32, cosine, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088C711C_table, 0x18) {
    GT_STRUCT_BEGIN(Object_088C711C_table, 0x18)
    GT_MEMBER(u32, length_method, 0x14);
};

GT_STRUCT(Object_088C7474_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088C7474_1, 0x4)
    GT_MEMBER(Ptr<Object_088C7474_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_088C7474_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088C7474_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088C7474_2, 0x54) {
    GT_STRUCT_BEGIN(Object_088C7474_2, 0x54)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, kind, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_088C75C4_record, 0x40) {
    GT_STRUCT_BEGIN(Object_088C75C4_record, 0x40)
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_088C75C4_block, 0x80) {
    GT_STRUCT_BEGIN(Object_088C75C4_block, 0x80)
    GT_MEMBER(u32, record_count, 0x0);
    GT_MEMBER(Object_088C75C4_record, first_record, 0x40);
};

GT_STRUCT(Object_088C7834, 0xc) {
    GT_STRUCT_BEGIN(Object_088C7834, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_088C7844, 0x14) {
    GT_STRUCT_BEGIN(Object_088C7844, 0x14)
    GT_MEMBER(Ptr<Object_088C7844_1>, source, 0x0);
    GT_MEMBER(u32, first_entry_index, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088C7844_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088C7844_1, 0x1c)
    GT_MEMBER(u16, entry_count, 0x14);
    GT_MEMBER(Ptr<Object_08AF6CE0>, entries, 0x18);
};

GT_STRUCT(Object_088C7920_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088C7920_1, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w_component, 0xc);
};

GT_STRUCT(Object_088C7948_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088C7948_1, 0x10)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088C7948, 0xad0) {
    GT_STRUCT_BEGIN(Object_088C7948, 0xad0)
    GT_MEMBER(Ptr<Object_088C8330_table>, table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, index, 0xc);
    GT_MEMBER(Object_088C7948_1, quad_one, 0x44);
    GT_MEMBER(Object_088C7948_1, quad_zero, 0x84);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, f148, 0x148);
    GT_MEMBER(Vector3, f254, 0x254);
    GT_MEMBER(Object_088C7948_8E4[20], f8E4, 0x8e4);
    GT_MEMBER(u32, stride, 0xac4);
    GT_MEMBER(u32, count, 0xacc);
};

GT_STRUCT(Object_088C7948_out, 0x60) {
    GT_STRUCT_BEGIN(Object_088C7948_out, 0x60)
    GT_MEMBER(float, first_u, 0x0);
    GT_MEMBER(float, first_v, 0x4);
    GT_MEMBER(u32, first_colour, 0x8);
    GT_MEMBER(u32, first_x, 0xc);
    GT_MEMBER(u32, first_y, 0x10);
    GT_MEMBER(u32, first_z, 0x14);
    GT_MEMBER(float, second_u, 0x18);
    GT_MEMBER(float, second_v, 0x1c);
    GT_MEMBER(u32, second_colour, 0x20);
    GT_MEMBER(u32, second_x, 0x24);
    GT_MEMBER(u32, second_y, 0x28);
    GT_MEMBER(u32, second_z, 0x2c);
    GT_MEMBER(float, third_u, 0x30);
    GT_MEMBER(float, third_v, 0x34);
    GT_MEMBER(u32, third_colour, 0x38);
    GT_MEMBER(u32, third_x, 0x3c);
    GT_MEMBER(u32, third_y, 0x40);
    GT_MEMBER(u32, third_z, 0x44);
    GT_MEMBER(float, fourth_u, 0x48);
    GT_MEMBER(float, fourth_v, 0x4c);
    GT_MEMBER(u32, fourth_colour, 0x50);
    GT_MEMBER(u32, fourth_x, 0x54);
    GT_MEMBER(u32, fourth_y, 0x58);
    GT_MEMBER(u32, fourth_z, 0x5c);
};

GT_STRUCT(Object_088C7C40_table, 0xad0) {
    GT_STRUCT_BEGIN(Object_088C7C40_table, 0xad0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, fAC4, 0xac4);
    GT_MEMBER(u32, fAC8, 0xac8);
    GT_MEMBER(u32, fACC, 0xacc);
};

GT_STRUCT(Object_088C7D50_cursor, 0x10) {
    GT_STRUCT_BEGIN(Object_088C7D50_cursor, 0x10)
    GT_MEMBER(u32, colour, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088C7FD8_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088C7FD8_1, 0x20)
    GT_MEMBER(Ptr<Object_08885F78_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088C7844_1>, f1C, 0x1c);
};

GT_STRUCT(Object_088C8330_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_088C8330_table, 0x1c)
    GT_MEMBER(u32, entry_count, 0x18);
};

GT_STRUCT(Object_088C85E4_1, 0x40) {
    GT_STRUCT_BEGIN(Object_088C85E4_1, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, first_vertex_z, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, second_vertex_x, 0x10);
    GT_MEMBER(float, second_vertex_y, 0x14);
    GT_MEMBER(float, second_vertex_z, 0x18);
    GT_MEMBER(float, second_vertex_w, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, third_vertex_y, 0x24);
    GT_MEMBER(float, third_vertex_z, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, fourth_vertex_x, 0x30);
    GT_MEMBER(float, fourth_vertex_y, 0x34);
    GT_MEMBER(float, fourth_vertex_z, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_088C85E4_C4, 0x84) {
    GT_STRUCT_BEGIN(Object_088C85E4_C4, 0x84)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_088C85E4, 0x2d4) {
    GT_STRUCT_BEGIN(Object_088C85E4, 0x2d4)
    GT_MEMBER(Ptr<Object_088C9544_1>, handle, 0x4);
    GT_MEMBER(u8, ready, 0x8);
    GT_MEMBER(Object_088C85E4_1, level_track_quad, 0x44);
    GT_MEMBER(Object_088C85E4_1, table_track_quad, 0x84);
    GT_MEMBER(Object_088C85E4_C4[4], table_values, 0xc4);
};

GT_STRUCT(Object_088C896C, 0x8) {
    GT_STRUCT_BEGIN(Object_088C896C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088C8AE8, 0xad0) {
    GT_STRUCT_BEGIN(Object_088C8AE8, 0xad0)
    GT_MEMBER(Ptr<Object_088C9544_1>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, row_count, 0xac4);
    GT_MEMBER(u32, fAC8, 0xac8);
    GT_MEMBER(u32, fACC, 0xacc);
};

GT_STRUCT(Object_088C9088_out, 0x18) {
    GT_STRUCT_BEGIN(Object_088C9088_out, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088C9088, 0xac4) {
    GT_STRUCT_BEGIN(Object_088C9088, 0xac4)
    GT_MEMBER(Ptr<Object_088C9544_1>, f4, 0x4);
    GT_MEMBER(Object_088C9088_out[20], f8E4, 0x8e4);
};

GT_STRUCT(Object_088C9088_from_copy_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_088C9088_from_copy_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088C9544_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088C9544_1, 0x4)
    GT_MEMBER(Ptr<Object_08865F04_2>, course, 0x0);
};

GT_STRUCT(Object_088C95D0, 0x38) {
    GT_STRUCT_BEGIN(Object_088C95D0, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088C9600, 0x2c) {
    GT_STRUCT_BEGIN(Object_088C9600, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088C9630, 0x28) {
    GT_STRUCT_BEGIN(Object_088C9630, 0x28)
    GT_MEMBER(Ptr<Object_088C7844_1>, source, 0x18);
    GT_MEMBER(u32, first_entry_index, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088C969C, 0x38) {
    GT_STRUCT_BEGIN(Object_088C969C, 0x38)
    GT_MEMBER(u8, is_dirty, 0x8);
    GT_MEMBER(u32, world, 0xc);
    GT_MEMBER(Ptr<Object_088FD9AC>, tagged_float_table, 0x10);
    GT_MEMBER(u32, target, 0x14);
    GT_MEMBER(u32, count, 0x28);
    GT_MEMBER(u32, low, 0x30);
    GT_MEMBER(u32, high, 0x34);
};

GT_STRUCT(Object_088C97DC_state, 0x38) {
    GT_STRUCT_BEGIN(Object_088C97DC_state, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088C98F0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088C98F0_1, 0x10)
    GT_MEMBER(u32, x_component, 0x0);
    GT_MEMBER(u32, y_component, 0x4);
    GT_MEMBER(u32, z_component, 0x8);
    GT_MEMBER(u32, w_component, 0xc);
};

GT_STRUCT(Object_088C9918_1, 0x108) {
    GT_STRUCT_BEGIN(Object_088C9918_1, 0x108)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088C9918, 0x168) {
    GT_STRUCT_BEGIN(Object_088C9918, 0x168)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, ready_count, 0x14);
    GT_MEMBER(Ptr<Object_088C9F48_first_owner>, resources, 0x18);
    GT_MEMBER(u32, first_image, 0x1c);
    GT_MEMBER(u32, second_image, 0x20);
    GT_MEMBER(s32, extra_index, 0x24);
    GT_MEMBER(u32, row_count, 0x28);
    GT_MEMBER(Object_088C9918_1[1], sprite_quads, 0x60);
};

GT_STRUCT(Object_088C9C08_next_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088C9C08_next_record, 0x18)
    GT_MEMBER(Vector3, f0, 0x0);
    GT_MEMBER(Vector3, fC, 0xc);
};

GT_STRUCT(Object_088C9C08_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088C9C08_record, 0x18)
    GT_MEMBER(Vector3, f0, 0x0);
    GT_MEMBER(Vector3, fC, 0xc);
};

GT_STRUCT(Object_088C9F48_first_owner, 0x1c) {
    GT_STRUCT_BEGIN(Object_088C9F48_first_owner, 0x1c)
    GT_MEMBER(Ptr<Object_08AF6CE0>, first_array, 0x18);
};

GT_STRUCT(Object_088CA2BC_4, 0xc) {
    GT_STRUCT_BEGIN(Object_088CA2BC_4, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, reflected_y, 0x4);
    GT_MEMBER(float, y, 0x8);
};

GT_STRUCT(Object_088CA5BC_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088CA5BC_1, 0x20)
    GT_MEMBER(Ptr<Object_08885F78_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088C7844_1>, f1C, 0x1c);
};

GT_STRUCT(Object_088CA740_1, 0x40) {
    GT_STRUCT_BEGIN(Object_088CA740_1, 0x40)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(Vector4, f10, 0x10);
    GT_MEMBER(Vector4, f20, 0x20);
    GT_MEMBER(Vector4, f30, 0x30);
};

GT_STRUCT(Object_088CAC4C_samples, 0x18) {
    GT_STRUCT_BEGIN(Object_088CAC4C_samples, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088CB34C, 0x640) {
    GT_STRUCT_BEGIN(Object_088CB34C, 0x640)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f63C, 0x63c);
};

GT_STRUCT(Object_088CB3F0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088CB3F0_slot, 0x4)
    GT_MEMBER(u32, entry_flag, 0x0);
};

GT_STRUCT(Object_088CB414, 0x18) {
    GT_STRUCT_BEGIN(Object_088CB414, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088C4D5C>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088CB474_result, 0x604) {
    GT_STRUCT_BEGIN(Object_088CB474_result, 0x604)
    GT_MEMBER(u32, f600, 0x600);
};

GT_STRUCT(Object_088CB4FC_record, 0x610) {
    GT_STRUCT_BEGIN(Object_088CB4FC_record, 0x610)
    GT_MEMBER(float, f60C, 0x60c);
};

GT_STRUCT(Object_088CB668_3C, 0x28) {
    GT_STRUCT_BEGIN(Object_088CB668_3C, 0x28)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088CCBCC_cursor, 0x28) {
    GT_STRUCT_BEGIN(Object_088CCBCC_cursor, 0x28)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_088CB668, 0x640) {
    GT_STRUCT_BEGIN(Object_088CB668, 0x640)
    GT_MEMBER(u32, id, 0x2c);
    GT_MEMBER(u32, mode, 0x30);
    GT_MEMBER(Object_088CB668_3C[1], f3C, 0x3c);
    GT_MEMBER(Object_088CCBCC_cursor, cursor, 0x64);
    GT_MEMBER(u32, index, 0x5d8);
    GT_MEMBER(u32, count, 0x5dc);
    GT_MEMBER(float, f5E0, 0x5e0);
    GT_MEMBER(float, f5E4, 0x5e4);
    GT_MEMBER(float, f5E8, 0x5e8);
    GT_MEMBER(u32, f5F0, 0x5f0);
    GT_MEMBER(u32, f5F4, 0x5f4);
    GT_MEMBER(u32, f5F8, 0x5f8);
    GT_MEMBER(u32, f5FC, 0x5fc);
    GT_MEMBER(float, f608, 0x608);
    GT_MEMBER(float, f60C, 0x60c);
    GT_MEMBER(float, f610, 0x610);
    GT_MEMBER(float, f614, 0x614);
    GT_MEMBER(u8, f634, 0x634);
    GT_MEMBER(u8, f635, 0x635);
    GT_MEMBER(Ptr<Object_088CB668_state>, state, 0x63c);
};

GT_STRUCT(Object_088CB668_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088CB668_1, 0x4)
    GT_MEMBER(Ptr<Object_088CB668_holder_table>, holder_table, 0x0);
};

GT_STRUCT(Object_088CB668_holder_table, 0x20) {
    GT_STRUCT_BEGIN(Object_088CB668_holder_table, 0x20)
    GT_MEMBER(u32, lookup, 0x1c);
};

GT_STRUCT(Object_088CB668_state, 0x4) {
    GT_STRUCT_BEGIN(Object_088CB668_state, 0x4)
    GT_MEMBER(Ptr<Object_088CB668_state_0>, method_table, 0x0);
};

GT_STRUCT(Object_088CB668_state_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088CB668_state_0, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088CC114_current, 0x24) {
    GT_STRUCT_BEGIN(Object_088CC114_current, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, midpoint, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_088CC114_head, 0x4) {
    GT_STRUCT_BEGIN(Object_088CC114_head, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088CB910, 0xb54) {
    GT_STRUCT_BEGIN(Object_088CB910, 0xb54)
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Object_088CC114_current[36], current_array, 0x640);
    GT_MEMBER(Object_088CC114_head, head, 0xb50);
};

GT_STRUCT(Object_088CB910_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088CB910_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_088CB910_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088CB910_2, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088CD2FC_next, 0x28) {
    GT_STRUCT_BEGIN(Object_088CD2FC_next, 0x28)
    GT_MEMBER(float, x, 0x8);
    GT_MEMBER(float, y, 0xc);
    GT_MEMBER(float, z, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_088CB9B0_58, 0x28) {
    GT_STRUCT_BEGIN(Object_088CB9B0_58, 0x28)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_088CB9B0_ri, 0x24) {
    GT_STRUCT_BEGIN(Object_088CB9B0_ri, 0x24)
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, weight, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_088CB9B0_window, 0xc) {
    GT_STRUCT_BEGIN(Object_088CB9B0_window, 0xc)
    GT_MEMBER(u32, start_index, 0x0);
    GT_MEMBER(float, high, 0x4);
    GT_MEMBER(float, low, 0x8);
};

GT_STRUCT(Object_088CB9B0, 0xb5c) {
    GT_STRUCT_BEGIN(Object_088CB9B0, 0xb5c)
    GT_MEMBER(s32, state, 0x2c);
    GT_MEMBER(Object_088CD2FC_next[1], next, 0x30);
    GT_MEMBER(Object_088CB9B0_58[35], edge_values, 0x58);
    GT_MEMBER(u32, latched_value, 0x5dc);
    GT_MEMBER(u32, divisor, 0x600);
    GT_MEMBER(float, scale, 0x604);
    GT_MEMBER(float, f610, 0x610);
    GT_MEMBER(float, f614, 0x614);
    GT_MEMBER(u8, pending, 0x635);
    GT_MEMBER(Object_088CB9B0_ri[36], f640, 0x640);
    GT_MEMBER(Object_088CB9B0_window, window, 0xb50);
};

GT_STRUCT(Object_088CBBC8_slot2, 0x24) {
    GT_STRUCT_BEGIN(Object_088CBBC8_slot2, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088CBBC8, 0x670) {
    GT_STRUCT_BEGIN(Object_088CBBC8, 0x670)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f63C, 0x63c);
    GT_MEMBER(Object_088CBBC8_slot2, f64C, 0x64c);
};

GT_STRUCT(Object_088CBC70_base_640, 0x24) {
    GT_STRUCT_BEGIN(Object_088CBC70_base_640, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088CBC70_base, 0xb50) {
    GT_STRUCT_BEGIN(Object_088CBC70_base, 0xb50)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
    GT_MEMBER(Object_088CBC70_base_640[36], f640, 0x640);
};

GT_STRUCT(Object_088CBC70_base_38, 0x28) {
    GT_STRUCT_BEGIN(Object_088CBC70_base_38, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088CBC70_words, 0x618) {
    GT_STRUCT_BEGIN(Object_088CBC70_words, 0x618)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f5C8, 0x5c8);
    GT_MEMBER(u32, f5CC, 0x5cc);
    GT_MEMBER(u32, f5D0, 0x5d0);
    GT_MEMBER(u32, f5D4, 0x5d4);
    GT_MEMBER(u32, f5D8, 0x5d8);
    GT_MEMBER(float, f5DC, 0x5dc);
    GT_MEMBER(float, f5E0, 0x5e0);
    GT_MEMBER(u32, f5E4, 0x5e4);
    GT_MEMBER(u32, f5E8, 0x5e8);
    GT_MEMBER(u8, f60C, 0x60c);
    GT_MEMBER(u8, f60D, 0x60d);
    GT_MEMBER(u32, f610, 0x610);
    GT_MEMBER(u32, f614, 0x614);
};

GT_STRUCT(Object_088CC114_base, 0x0) {
    GT_STRUCT_BEGIN(Object_088CC114_base, 0x0)
};

GT_STRUCT(Object_088CC114_destination_copy_vec3, 0xc) {
    GT_STRUCT_BEGIN(Object_088CC114_destination_copy_vec3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088CC828_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088CC828_1, 0x20)
    GT_MEMBER(Ptr<Object_08885F78_1>, f4, 0x4);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088CC828_light, 0x30) {
    GT_STRUCT_BEGIN(Object_088CC828_light, 0x30)
    GT_MEMBER(u8, enabled, 0x28);
    GT_MEMBER(u32, light_id, 0x2c);
};

GT_STRUCT(Object_088CC828_object_method, 0x4) {
    GT_STRUCT_BEGIN(Object_088CC828_object_method, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088CC988_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_088CC988_entry, 0x20)
    GT_MEMBER(Vector3, position, 0x8);
    GT_MEMBER(Vector3, direction, 0x14);
};

GT_STRUCT(Object_088CC988_record, 0x5c) {
    GT_STRUCT_BEGIN(Object_088CC988_record, 0x5c)
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(float, scale, 0x58);
};

GT_STRUCT(Object_088CD2FC_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088CD2FC_1, 0x0)
};

GT_STRUCT(Object_088CD2FC_element, 0x14) {
    GT_STRUCT_BEGIN(Object_088CD2FC_element, 0x14)
    GT_MEMBER(float, x, 0x8);
    GT_MEMBER(float, y, 0xc);
    GT_MEMBER(float, z, 0x10);
};

GT_STRUCT(Object_088CD73C_table, 0x8c) {
    GT_STRUCT_BEGIN(Object_088CD73C_table, 0x8c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, remaining_time_method, 0x44);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, fill_settings_callback, 0x88);
};

GT_STRUCT(Object_088CD9C8, 0xa4) {
    GT_STRUCT_BEGIN(Object_088CD9C8, 0xa4)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32[16], f1C, 0x1c);
    GT_MEMBER(u32[16], f5C, 0x5c);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(u8, fA1, 0xa1);
};

GT_STRUCT(Object_088CD9C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088CD9C8_1, 0x4)
    GT_MEMBER(Ptr<Object_088CD9C8_1_0>, f0, 0x0);
};

GT_STRUCT(Object_088CD9C8_1_0, 0x54) {
    GT_STRUCT_BEGIN(Object_088CD9C8_1_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_088CDC48_vtable, 0x4c) {
    GT_STRUCT_BEGIN(Object_088CDC48_vtable, 0x4c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_088CDD7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088CDD7C_1, 0x4)
    GT_MEMBER(Ptr<Object_088CDD7C_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_088CDD7C_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_088CDD7C_vtable, 0x24)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, method, 0x20);
};

GT_STRUCT(Object_088CDE3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088CDE3C_1, 0x4)
    GT_MEMBER(Ptr<Object_088CDE3C_table>, table, 0x0);
};

GT_STRUCT(Object_088CDE3C_table, 0x24) {
    GT_STRUCT_BEGIN(Object_088CDE3C_table, 0x24)
    GT_MEMBER(u32, method, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088CDEF0, 0x44) {
    GT_STRUCT_BEGIN(Object_088CDEF0, 0x44)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_088CDF50, 0x8) {
    GT_STRUCT_BEGIN(Object_088CDF50, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088CDF50_object>, record, 0x4);
};

GT_STRUCT(Object_088CDF50_object, 0xa4) {
    GT_STRUCT_BEGIN(Object_088CDF50_object, 0xa4)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32[16], first_table, 0x1c);
    GT_MEMBER(u32[16], second_table, 0x5c);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(u32, state_flags, 0xa0);
};

GT_STRUCT(Object_088CE240, 0x150) {
    GT_STRUCT_BEGIN(Object_088CE240, 0x150)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088CE240_object>, record, 0x4);
    GT_MEMBER(Object_08889BB4, f8, 0x8);
    GT_MEMBER(Object_08BAB554_first[3], f10, 0x10);
    GT_MEMBER(Object_08B1C2BC, f100, 0x100);
};

GT_STRUCT(Object_088CE240_object, 0x40) {
    GT_STRUCT_BEGIN(Object_088CE240_object, 0x40)
    GT_MEMBER(u32, first_value_low, 0x0);
    GT_MEMBER(u32, first_value_high, 0x4);
    GT_MEMBER(u32, second_value_low, 0x8);
    GT_MEMBER(u32, second_value_high, 0xc);
    GT_MEMBER(u32, third_value_low, 0x10);
    GT_MEMBER(u32, third_value_high, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8, f26, 0x26);
    GT_MEMBER(u8, f27, 0x27);
    GT_MEMBER(s16, f28, 0x28);
    GT_MEMBER(s16, f2A, 0x2a);
    GT_MEMBER(s16, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, flags, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088CE56C, 0x14) {
    GT_STRUCT_BEGIN(Object_088CE56C, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088CE56C_record>, left_record, 0x4);
    GT_MEMBER(Ptr<Object_088CE598_right>, right_record, 0x8);
    GT_MEMBER(float, left_weight, 0xc);
    GT_MEMBER(float, right_weight, 0x10);
};

GT_STRUCT(Object_088CE56C_record, 0x14) {
    GT_STRUCT_BEGIN(Object_088CE56C_record, 0x14)
    GT_MEMBER(float, base_value, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, decay_rate, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_088CE598_right, 0x24) {
    GT_STRUCT_BEGIN(Object_088CE598_right, 0x24)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_088CE734_found, 0x4) {
    GT_STRUCT_BEGIN(Object_088CE734_found, 0x4)
    GT_MEMBER(Ptr<Object_088CE734_table>, table, 0x0);
};

GT_STRUCT(Object_088CE734_table, 0xc) {
    GT_STRUCT_BEGIN(Object_088CE734_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_088CE770_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088CE770_object, 0x4)
    GT_MEMBER(Ptr<Object_088CE770_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088CE770_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088CE770_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088CE7B0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088CE7B0_object, 0x4)
    GT_MEMBER(Ptr<Object_088CE7B0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088CE7B0_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088CE7B0_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088CE7F0_result, 0x20) {
    GT_STRUCT_BEGIN(Object_088CE7F0_result, 0x20)
    GT_MEMBER(Object_08BBB6F8, item_list, 0x4);
    GT_MEMBER(Object_08BBB908, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_088A386C_1>, f1C, 0x1c);
};

GT_STRUCT(Object_088CE7F8_result, 0x828) {
    GT_STRUCT_BEGIN(Object_088CE7F8_result, 0x828)
    GT_MEMBER(u32, f404, 0x404);
    GT_MEMBER(u32, f80C, 0x80c);
    GT_MEMBER(u32, f820, 0x820);
    GT_MEMBER(u8, f824, 0x824);
};

GT_STRUCT(Object_088CEA34, 0x15c) {
    GT_STRUCT_BEGIN(Object_088CEA34, 0x15c)
    GT_MEMBER(Ptr<Object_08865F04_2>, context_object, 0x0);
    GT_MEMBER(Ptr<Object_08861CB0_1>, second_context, 0x4);
    GT_MEMBER(Ptr<Object_0888B208>, owner_object, 0x8);
    GT_MEMBER(Ptr<Object_088CEF14_4>, fourth_context, 0xc);
    GT_MEMBER(u32, slot_key, 0x10);
    GT_MEMBER(float, trapezoid_low, 0x14);
    GT_MEMBER(float, trapezoid_base, 0x18);
    GT_MEMBER(float, trapezoid_end, 0x1c);
    GT_MEMBER(float, trapezoid_start, 0x20);
    GT_MEMBER(float, trapezoid_high, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, ramp_low, 0x2c);
    GT_MEMBER(float, ramp_high, 0x30);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(u8, first_level_threshold, 0x44);
    GT_MEMBER(u8, first_level_increment, 0x45);
    GT_MEMBER(u8, second_level_threshold, 0x46);
    GT_MEMBER(u8, second_level_increment, 0x47);
    GT_MEMBER(u8, third_level_threshold, 0x48);
    GT_MEMBER(u8, third_level_increment, 0x49);
    GT_MEMBER(s16, minimum_value, 0x4a);
    GT_MEMBER(s16, low_value, 0x4c);
    GT_MEMBER(s16, high_value, 0x4e);
    GT_MEMBER(float, first_base_value, 0x50);
    GT_MEMBER(float, second_base_value, 0x54);
    GT_MEMBER(float, interpolated_result, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, index_threshold, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(float, difference_span, 0x7c);
    GT_MEMBER(float, distance_factor, 0x80);
    GT_MEMBER(float, first_knot, 0x84);
    GT_MEMBER(float, first_high_value, 0x88);
    GT_MEMBER(float, second_knot, 0x8c);
    GT_MEMBER(float, second_high_value, 0x90);
    GT_MEMBER(u8, quiet_flag, 0x94);
    GT_MEMBER(u8, active_flag, 0x95);
    GT_MEMBER(u32, state, 0x98);
    GT_MEMBER(u32, phase, 0x9c);
    GT_MEMBER(u32, measure_threshold, 0xa0);
    GT_MEMBER(u8, expected_result, 0xa4);
    GT_MEMBER(u8, previous_active_flag, 0xa5);
    GT_MEMBER(u32, previous_value, 0xa8);
    GT_MEMBER(u32, held_count, 0xac);
    GT_MEMBER(u32, stored_total, 0xb0);
    GT_MEMBER(u32, excess_value, 0xb4);
    GT_MEMBER(u32, scale_value, 0xb8);
    GT_MEMBER(u32, rate_level, 0xbc);
    GT_MEMBER(u32, current_index, 0xc0);
    GT_MEMBER(float, rate_total, 0xc4);
    GT_MEMBER(float, weighted_total, 0xcc);
    GT_MEMBER(float, accumulated_value, 0xd0);
    GT_MEMBER(float, increment_value, 0xd4);
    GT_MEMBER(float, count_ratio, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(float, current_value, 0xe4);
    GT_MEMBER(float, default_divisor, 0xe8);
    GT_MEMBER(float[10], value_history, 0xec);
    GT_MEMBER(float, ramp_value, 0x114);
    GT_MEMBER(float, scaled_value, 0x118);
    GT_MEMBER(float, last_value, 0x11c);
    GT_MEMBER(float, shaped_value, 0x120);
    GT_MEMBER(u32, entry_threshold, 0x124);
    GT_MEMBER(u32, counter, 0x128);
    GT_MEMBER(u32, ratio_mode, 0x12c);
    GT_MEMBER(u32, countdown_timer, 0x130);
    GT_MEMBER(u32, f134, 0x134);
    GT_MEMBER(float, f138, 0x138);
    GT_MEMBER(float, short_divisor, 0x13c);
    GT_MEMBER(float, progress_measure, 0x140);
    GT_MEMBER(float, rate_seed, 0x144);
    GT_MEMBER(float, start_value, 0x148);
    GT_MEMBER(float, progress, 0x14c);
    GT_MEMBER(float, scale, 0x150);
    GT_MEMBER(float, increment, 0x154);
    GT_MEMBER(float, reference_progress, 0x158);
};

GT_STRUCT(Object_088CEA7C_1, 0x26) {
    GT_STRUCT_BEGIN(Object_088CEA7C_1, 0x26)
    GT_MEMBER(u8, f0, 0x0);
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
    GT_MEMBER(u8, f25, 0x25);
};

GT_STRUCT(Object_088CEF14_4, 0x10) {
    GT_STRUCT_BEGIN(Object_088CEF14_4, 0x10)
    GT_MEMBER(Ptr<Object_08898918_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088FE99C_helper>, helper, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, shared_sources_ready, 0xb);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_088CEF60, 0xc0) {
    GT_STRUCT_BEGIN(Object_088CEF60, 0xc0)
    GT_MEMBER(u32, fBC, 0xbc);
};

GT_STRUCT(Object_088CEF78, 0xa4) {
    GT_STRUCT_BEGIN(Object_088CEF78, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_088CEF80, 0xe4) {
    GT_STRUCT_BEGIN(Object_088CEF80, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_088CEFE8, 0x130) {
    GT_STRUCT_BEGIN(Object_088CEFE8, 0x130)
    GT_MEMBER(u32, mode, 0x12c);
};

GT_STRUCT(Object_088CF00C, 0x128) {
    GT_STRUCT_BEGIN(Object_088CF00C, 0x128)
    GT_MEMBER(float[14], fEC, 0xec);
    GT_MEMBER(u32, grade_count, 0x124);
};

GT_STRUCT(Object_088CF0B8, 0x118) {
    GT_STRUCT_BEGIN(Object_088CF0B8, 0x118)
    GT_MEMBER(float, f114, 0x114);
};

GT_STRUCT(Object_088CF0C0, 0x11c) {
    GT_STRUCT_BEGIN(Object_088CF0C0, 0x11c)
    GT_MEMBER(float, f118, 0x118);
};

GT_STRUCT(Object_088CF0C8, 0x124) {
    GT_STRUCT_BEGIN(Object_088CF0C8, 0x124)
    GT_MEMBER(float, f11C, 0x11c);
    GT_MEMBER(float, factor, 0x120);
};

GT_STRUCT(Object_088CF0D8, 0xc4) {
    GT_STRUCT_BEGIN(Object_088CF0D8, 0xc4)
    GT_MEMBER(u32, fC0, 0xc0);
};

GT_STRUCT(Object_088CF168_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088CF168_1, 0x4)
    GT_MEMBER(Ptr<Object_088CFEB0_table>, table, 0x0);
};

GT_STRUCT(Object_088CFA8C, 0x128) {
    GT_STRUCT_BEGIN(Object_088CFA8C, 0x128)
    GT_MEMBER(u32, f124, 0x124);
};

GT_STRUCT(Object_088CFA94, 0x130) {
    GT_STRUCT_BEGIN(Object_088CFA94, 0x130)
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_088CFDC8_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_088CFDC8_entry, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088CFEB0_first, 0x10) {
    GT_STRUCT_BEGIN(Object_088CFEB0_first, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, progress, 0xc);
};

GT_STRUCT(Object_088CFEB0_previous_object, 0x8) {
    GT_STRUCT_BEGIN(Object_088CFEB0_previous_object, 0x8)
    GT_MEMBER(float, previous_value, 0x4);
};

GT_STRUCT(Object_088CFEB0_table, 0x40) {
    GT_STRUCT_BEGIN(Object_088CFEB0_table, 0x40)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

}  // namespace gt::game
