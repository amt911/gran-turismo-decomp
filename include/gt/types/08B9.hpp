// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B905CC, 0x28) {
    GT_STRUCT_BEGIN(Object_08B905CC, 0x28)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_088E884C_1>, begin, 0x20);
    GT_MEMBER(u32, end, 0x24);
};

GT_STRUCT(Object_08B90DA0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B90DA0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08B90DB0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B90DB0_2, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08B90E50_holder_4578, 0xc) {
    GT_STRUCT_BEGIN(Object_08B90E50_holder_4578, 0xc)
    GT_MEMBER(Ptr<Object_08B90E50_holder_4578_0>, method_table, 0x0);
    GT_MEMBER(u32, strong_count, 0x4);
    GT_MEMBER(u32, weak_count, 0x8);
};

GT_STRUCT(Object_08B90E50_holder_4578_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B90E50_holder_4578_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B90E50_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_08B90E50_owner, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08B91AF0_deleter, 0x4) {
    GT_STRUCT_BEGIN(Object_08B91AF0_deleter, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08B92790, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92790, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B92790_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92790_3, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(s32, f4, 0x4);
};

GT_STRUCT(Object_08B92850_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92850_3, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B92B58_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92B58_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B92974, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92974, 0x8)
    GT_MEMBER(Object_08B92B58_result[1], pair_array, 0x0);
};

GT_STRUCT(Object_08B92974_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92974_2, 0x8)
    GT_MEMBER(u32, low_value, 0x0);
    GT_MEMBER(u32, high_value, 0x4);
};

GT_STRUCT(Object_08B929A0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B929A0, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B929A0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B929A0_1, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B92A3C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92A3C, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B92A3C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92A3C_1, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B92AA4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92AA4, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B92AA4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92AA4_2, 0x8)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(s32, tag, 0x4);
};

GT_STRUCT(Object_08B92B90, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92B90, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B92B90_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92B90_2, 0x8)
    GT_MEMBER(u32, low_value, 0x0);
    GT_MEMBER(u32, high_value, 0x4);
};

GT_STRUCT(Object_08B92BC0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92BC0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08B92BF8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92BF8, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B92BF8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92BF8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08B92C28_next_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B92C28_next_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B92C28_next, 0x10) {
    GT_STRUCT_BEGIN(Object_08B92C28_next, 0x10)
    GT_MEMBER(Object_08B92A3C[1], f0, 0x0);
    GT_MEMBER(Object_08B92C28_next_8[1], f8, 0x8);
};

GT_STRUCT(Object_08B92C28, 0x88) {
    GT_STRUCT_BEGIN(Object_08B92C28, 0x88)
    GT_MEMBER(float, key, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(Object_08B92C28_next, f8, 0x8);
    GT_MEMBER(Object_08B92A3C, middle_entry, 0x80);
};

GT_STRUCT(Object_08B931BC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B931BC, 0xc)
    GT_MEMBER(Ptr<Object_08B92974>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8E770_1>, finish, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08B931BC_from, 0x8) {
    GT_STRUCT_BEGIN(Object_08B931BC_from, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B93430_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B93430_1, 0xc)
    GT_MEMBER(Ptr<u32>, child, 0x4);
    GT_MEMBER(Ptr<u32>, child_offset, 0x8);
};

GT_STRUCT(Object_08B9355C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9355C_1, 0x1c)
    GT_MEMBER(Ptr<Object_08B9355C_1>, left_child, 0x8);
    GT_MEMBER(Ptr<Object_08B9355C_1>, right_child, 0xc);
    GT_MEMBER(u32, string, 0x10);
    GT_MEMBER(Ptr<Object_08B9355C_shared>, shared, 0x18);
};

GT_STRUCT(Object_08B9355C_shared, 0x0) {
    GT_STRUCT_BEGIN(Object_08B9355C_shared, 0x0)
};

GT_STRUCT(Object_08B93A2C, 0x338) {
    GT_STRUCT_BEGIN(Object_08B93A2C, 0x338)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886BF44_next>, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32[3], f10, 0x10);
    GT_MEMBER(u32[3], f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(Object_0887CA00, f38, 0x38);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32[2], f48, 0x48);
    GT_MEMBER(u32[2], f50, 0x50);
    GT_MEMBER(u32[2], f58, 0x58);
    GT_MEMBER(Object_0890AFC0, f60, 0x60);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(Object_0887D38C, f88, 0x88);
    GT_MEMBER(u32, fEC, 0xec);
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(Object_08961468, fF8, 0xf8);
    GT_MEMBER(Object_0886CE44_v1, f15C, 0x15c);
    GT_MEMBER(u32, f184, 0x184);
    GT_MEMBER(Object_0886CE44_list_b, list_b, 0x1c4);
    GT_MEMBER(Object_0886CE44_list_a, list_a, 0x1dc);
    GT_MEMBER(Object_0886CE44_list_c, list_c, 0x1f4);
    GT_MEMBER(u8, text, 0x30c);
    GT_MEMBER(u32, f32C, 0x32c);
    GT_MEMBER(Object_0886DB78_result, f330, 0x330);
};

GT_STRUCT(Object_08B93AB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B93AB0_1, 0x4)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_08B93BCC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B93BCC, 0x4)
    GT_MEMBER(u32, string_data, 0x0);
};

GT_STRUCT(Object_08B93D3C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B93D3C_1, 0x10)
    GT_MEMBER(Ptr<Object_08B93D3C_1>, next, 0x8);
    GT_MEMBER(u32, child, 0xc);
};

GT_STRUCT(Object_08B93D94_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B93D94_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x0);
};

GT_STRUCT(Object_08B93F38, 0x18) {
    GT_STRUCT_BEGIN(Object_08B93F38, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B93F38_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08B93F38_2, 0x14)
    GT_MEMBER(s32, key, 0x10);
};

GT_STRUCT(Object_08B93F38_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B93F38_3, 0x8)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u8, tag, 0x4);
};

GT_STRUCT(Object_08B93F38_entry, 0x5) {
    GT_STRUCT_BEGIN(Object_08B93F38_entry, 0x5)
    GT_MEMBER(u8, tag, 0x4);
};

GT_STRUCT(Object_08B93F38_result, 0x15) {
    GT_STRUCT_BEGIN(Object_08B93F38_result, 0x15)
    GT_MEMBER(Object_08B93F38_entry, entry, 0x10);
};

GT_STRUCT(Object_08B94000, 0x24) {
    GT_STRUCT_BEGIN(Object_08B94000, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08B943A0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B943A0, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08B943A0_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08B943A0_block, 0x10)
    GT_MEMBER(Object_0880D054_2, fC, 0xc);
};

GT_STRUCT(Object_08B94540, 0x4) {
    GT_STRUCT_BEGIN(Object_08B94540, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B947FC, 0x24) {
    GT_STRUCT_BEGIN(Object_08B947FC, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08B947FC_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08B947FC_result, 0x0)
};

GT_STRUCT(Object_08B948FC, 0x24) {
    GT_STRUCT_BEGIN(Object_08B948FC, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08B948FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B948FC_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08B94A58_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B94A58_2, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08B94D30_3, 0x28) {
    GT_STRUCT_BEGIN(Object_08B94D30_3, 0x28)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x0);
    GT_MEMBER(Object_088B0AA0, string, 0x4);
};

GT_STRUCT(Object_08B95080_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B95080_1, 0x18)
    GT_MEMBER(Ptr<Object_08B95080_1>, next, 0x8);
    GT_MEMBER(Ptr<Object_08B95080_1>, child, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B95120_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B95120_1, 0x18)
    GT_MEMBER(Ptr<Object_08B95120_1>, left, 0x8);
    GT_MEMBER(Ptr<Object_08B95120_1>, right, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B951FC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B951FC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B952A8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B952A8, 0x4)
    GT_MEMBER(u32, text, 0x0);
};

GT_STRUCT(Object_08B953B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B953B4_1, 0x4)
    GT_MEMBER(Ptr<u8>, text, 0x0);
};

GT_STRUCT(Object_08B95540, 0x4) {
    GT_STRUCT_BEGIN(Object_08B95540, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08B95784, 0x4) {
    GT_STRUCT_BEGIN(Object_08B95784, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08B958A8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B958A8, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08B958A8_first_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_08B958A8_first_rep, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B958A8_second_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_08B958A8_second_rep, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B95E40_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B95E40_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, name, 0x4);
    GT_MEMBER(u32, type_info_table, 0x8);
};

GT_STRUCT(Object_08B96584_element, 0xc) {
    GT_STRUCT_BEGIN(Object_08B96584_element, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B96584_1, 0xc8) {
    GT_STRUCT_BEGIN(Object_08B96584_1, 0xc8)
    GT_MEMBER(u32, name, 0x88);
    GT_MEMBER(Object_08B96584_element, fBC, 0xbc);
};

GT_STRUCT(Object_08B9679C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9679C_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9679C_object>, f0, 0x0);
};

GT_STRUCT(Object_08B9679C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9679C_object, 0x4)
    GT_MEMBER(Ptr<Object_08B9679C_table>, f0, 0x0);
};

GT_STRUCT(Object_08B9679C_table, 0x30) {
    GT_STRUCT_BEGIN(Object_08B9679C_table, 0x30)
    GT_MEMBER(u32, target, 0x2c);
};

GT_STRUCT(Object_08B96F90_1, 0x110) {
    GT_STRUCT_BEGIN(Object_08B96F90_1, 0x110)
    GT_MEMBER(Ptr<Object_08B96F90_child>, child, 0x0);
    GT_MEMBER(Ptr<Object_08B96F90_child_v2>, second_child, 0x4);
    GT_MEMBER(Object_0890AFC0, f8, 0x8);
    GT_MEMBER(u32, f104, 0x104);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08B96F90_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08B96F90_child, 0x4)
    GT_MEMBER(Ptr<Object_08B96F90_table>, f0, 0x0);
};

GT_STRUCT(Object_08B96F90_child_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B96F90_child_v2, 0x4)
    GT_MEMBER(Ptr<Object_08B96F90_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_08B96F90_table, 0x30) {
    GT_STRUCT_BEGIN(Object_08B96F90_table, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B96F90_table_v2, 0x30) {
    GT_STRUCT_BEGIN(Object_08B96F90_table_v2, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B97344, 0x34) {
    GT_STRUCT_BEGIN(Object_08B97344, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B97374_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97374_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B97374, 0x28) {
    GT_STRUCT_BEGIN(Object_08B97374, 0x28)
    GT_MEMBER(Ptr<Object_08B977B8_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08B97374_14[2], f14, 0x14);
    GT_MEMBER(u32, flags, 0x24);
};

GT_STRUCT(Object_08B973D0, 0x4c) {
    GT_STRUCT_BEGIN(Object_08B973D0, 0x4c)
    GT_MEMBER(Ptr<Object_08B973E0_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, flags, 0x24);
    GT_MEMBER(u32, cached_value, 0x48);
};

GT_STRUCT(Object_08B973E0_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08B973E0_table, 0x24)
    GT_MEMBER(u32, virtual_method, 0x4);
    GT_MEMBER(u32, cached_method, 0x20);
};

GT_STRUCT(Object_08B97478, 0xc) {
    GT_STRUCT_BEGIN(Object_08B97478, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B97480, 0x25) {
    GT_STRUCT_BEGIN(Object_08B97480, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08B97488, 0x10) {
    GT_STRUCT_BEGIN(Object_08B97488, 0x10)
    GT_MEMBER(u32[1], fC, 0xc);
};

GT_STRUCT(Object_08B97498, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97498, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B974A0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B974A0, 0x4)
    GT_MEMBER(Ptr<Object_08B974B0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08B974B0_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08B974B0_vtable, 0x24)
    GT_MEMBER(u32, method, 0x20);
};

GT_STRUCT(Object_08B974CC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B974CC, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B974D4, 0x25) {
    GT_STRUCT_BEGIN(Object_08B974D4, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08B974EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B974EC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B974F4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B974F4, 0x4)
    GT_MEMBER(Ptr<Object_08B974F4_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B974F4_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08B974F4_vtable, 0x24)
    GT_MEMBER(u32, method, 0x20);
};

GT_STRUCT(Object_08B97510_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97510_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B97510, 0x28) {
    GT_STRUCT_BEGIN(Object_08B97510, 0x28)
    GT_MEMBER(Object_08B97510_14[2], slots, 0x14);
    GT_MEMBER(u8, current_slot, 0x25);
};

GT_STRUCT(Object_08B97510_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97510_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B97538_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97538_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B97538, 0x28) {
    GT_STRUCT_BEGIN(Object_08B97538, 0x28)
    GT_MEMBER(Object_08B97538_14[2], slots, 0x14);
    GT_MEMBER(u8, current_slot, 0x25);
};

GT_STRUCT(Object_08B97538_buffer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97538_buffer, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B97564_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97564_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B97564, 0x28) {
    GT_STRUCT_BEGIN(Object_08B97564, 0x28)
    GT_MEMBER(Object_08B97564_14[2], slots, 0x14);
    GT_MEMBER(u8, current_slot, 0x25);
};

GT_STRUCT(Object_08B97564_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97564_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9758C_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9758C_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9758C, 0x28) {
    GT_STRUCT_BEGIN(Object_08B9758C, 0x28)
    GT_MEMBER(Object_08B9758C_14[2], slots, 0x14);
    GT_MEMBER(u8, current_slot, 0x25);
};

GT_STRUCT(Object_08B9758C_buffer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9758C_buffer, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B975B8, 0x14) {
    GT_STRUCT_BEGIN(Object_08B975B8, 0x14)
    GT_MEMBER(Ptr<Object_08B97794_answer>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0890153C>, target, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B97610, 0x30) {
    GT_STRUCT_BEGIN(Object_08B97610, 0x30)
    GT_MEMBER(Ptr<Object_08B9774C_answer>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B97610_header>, header, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B97610_data>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08B97610_data, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97610_data, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B97610_header, 0x14) {
    GT_STRUCT_BEGIN(Object_08B97610_header, 0x14)
    GT_MEMBER(s8[12], letters, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, height, 0x10);
};

GT_STRUCT(Object_08B9773C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9773C, 0x10)
    GT_MEMBER(u32[1], fC, 0xc);
};

GT_STRUCT(Object_08B9774C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9774C, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B97610>, child, 0xc);
};

GT_STRUCT(Object_08B9774C_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9774C_answer, 0x8)
    GT_MEMBER(u32, method_address, 0x4);
};

GT_STRUCT(Object_08B97770, 0x10) {
    GT_STRUCT_BEGIN(Object_08B97770, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088B0418>, child, 0xc);
};

GT_STRUCT(Object_08B97770_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97770_answer, 0x8)
    GT_MEMBER(u32, method_address, 0x4);
};

GT_STRUCT(Object_08B97794, 0x10) {
    GT_STRUCT_BEGIN(Object_08B97794, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B975B8>, child, 0xc);
};

GT_STRUCT(Object_08B97794_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97794_answer, 0x8)
    GT_MEMBER(u32, method_address, 0x4);
};

GT_STRUCT(Object_08B977B8, 0x10) {
    GT_STRUCT_BEGIN(Object_08B977B8, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B97374>, child, 0xc);
};

GT_STRUCT(Object_08B977B8_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08B977B8_table, 0x24)
    GT_MEMBER(u32, method, 0x4);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B977DC, 0x10) {
    GT_STRUCT_BEGIN(Object_08B977DC, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B973D0>, child, 0xc);
};

GT_STRUCT(Object_08B97820, 0x4) {
    GT_STRUCT_BEGIN(Object_08B97820, 0x4)
    GT_MEMBER(Ptr<Object_08B97820_old>, owner, 0x0);
};

GT_STRUCT(Object_08B97820_next, 0x4) {
    GT_STRUCT_BEGIN(Object_08B97820_next, 0x4)
    GT_MEMBER(Ptr<Object_08B97820_old>, old, 0x0);
};

GT_STRUCT(Object_08B97820_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B97820_1, 0x8)
    GT_MEMBER(Ptr<Object_088B0418>, f0, 0x0);
    GT_MEMBER(Object_08B97820_next, f4, 0x4);
};

GT_STRUCT(Object_08B97820_old, 0xc) {
    GT_STRUCT_BEGIN(Object_08B97820_old, 0xc)
    GT_MEMBER(Ptr<Object_08B97820_vtable>, method_table, 0x0);
    GT_MEMBER(u32, reference_count, 0x8);
};

GT_STRUCT(Object_08B97820_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08B97820_vtable, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08B97DE0, 0x26) {
    GT_STRUCT_BEGIN(Object_08B97DE0, 0x26)
    GT_MEMBER(u8, f25, 0x25);
};

GT_STRUCT(Object_08B994D4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B994D4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B994DC, 0x25) {
    GT_STRUCT_BEGIN(Object_08B994DC, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08B994E4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B994E4, 0x10)
    GT_MEMBER(u32[1], fC, 0xc);
};

GT_STRUCT(Object_08B994F4_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B994F4_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B994F4, 0x28) {
    GT_STRUCT_BEGIN(Object_08B994F4, 0x28)
    GT_MEMBER(Object_08B994F4_14[2], slots, 0x14);
    GT_MEMBER(u8, f25, 0x25);
};

GT_STRUCT(Object_08B994F4_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B994F4_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B99534, 0x8) {
    GT_STRUCT_BEGIN(Object_08B99534, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9953C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9953C, 0x4)
    GT_MEMBER(Ptr<Object_08B9953C_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B9953C_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08B9953C_vtable, 0x24)
    GT_MEMBER(u32, method, 0x20);
};

GT_STRUCT(Object_08B99550_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08B99550_result, 0x0)
};

GT_STRUCT(Object_08B995A4_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B995A4_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B995A4, 0x28) {
    GT_STRUCT_BEGIN(Object_08B995A4, 0x28)
    GT_MEMBER(Object_08B995A4_14[2], f14, 0x14);
    GT_MEMBER(u8, current_slot, 0x25);
};

GT_STRUCT(Object_08B995A4_buffer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B995A4_buffer, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B995D0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B995D0, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088759BC>, child, 0xc);
};

GT_STRUCT(Object_08B995D0_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B995D0_answer, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B995F4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B995F4, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088756C8>, child, 0xc);
};

GT_STRUCT(Object_08B99ED0_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08B99ED0_block, 0x4)
    GT_MEMBER(Ptr<Object_08B99ED0_table>, table, 0x0);
};

GT_STRUCT(Object_08B99ED0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08B99ED0_table, 0x10)
    GT_MEMBER(u32, destroy_method, 0xc);
};

GT_STRUCT(Object_08B9A5C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9A5C4, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08B9A5C4_cursor>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08B9A5C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9A5C4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9A5C4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9A5C4_2, 0x4)
    GT_MEMBER(u32, float_bits, 0x0);
};

GT_STRUCT(Object_08B9A5C4_cursor, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9A5C4_cursor, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9A5C4_middle, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9A5C4_middle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9AC68_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B9AC68_1, 0x0)
};

GT_STRUCT(Object_08B9AD48, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9AD48, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9ADA8_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9ADA8_result, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B9AF3C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF3C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF44, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF44, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF54, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF54, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF5C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF5C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF6C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF6C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF74, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF74, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF84, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF84, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF8C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF8C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AF9C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AF9C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AFA4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AFA4, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AFB4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AFB4, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AFBC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AFBC, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AFCC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AFCC, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9AFD4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9AFD4, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B02C_1, 0x400) {
    GT_STRUCT_BEGIN(Object_08B9B02C_1, 0x400)
    GT_MEMBER(u32, f3FC, 0x3fc);
};

GT_STRUCT(Object_08B9B064_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B064_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B064_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B064_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B064_2, 0x3f0) {
    GT_STRUCT_BEGIN(Object_08B9B064_2, 0x3f0)
    GT_MEMBER(Object_08B9B064_2_0[63], f0, 0x0);
};

GT_STRUCT(Object_08B9B0B4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9B0B4, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B9B1D4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9B1D4, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B1EC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9B1EC_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B224_1, 0xd) {
    GT_STRUCT_BEGIN(Object_08B9B224_1, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B9B224_2, 0xd) {
    GT_STRUCT_BEGIN(Object_08B9B224_2, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B9B260_1, 0x3f0) {
    GT_STRUCT_BEGIN(Object_08B9B260_1, 0x3f0)
    GT_MEMBER(u32, f3EC, 0x3ec);
};

GT_STRUCT(Object_08B9B298_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B298_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B298_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B298_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B298_2, 0x3e0) {
    GT_STRUCT_BEGIN(Object_08B9B298_2, 0x3e0)
    GT_MEMBER(Object_08B9B298_2_0[62], f0, 0x0);
};

GT_STRUCT(Object_08B9B2E8_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9B2E8_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B320_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B320_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B320_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B320_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B344_1, 0x78) {
    GT_STRUCT_BEGIN(Object_08B9B344_1, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_08B9B37C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B37C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B37C_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B37C_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B37C_2, 0x70) {
    GT_STRUCT_BEGIN(Object_08B9B37C_2, 0x70)
    GT_MEMBER(Object_08B9B37C_2_0[7], f0, 0x0);
};

GT_STRUCT(Object_08B9B3BC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9B3BC, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B3C4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9B3C4, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B3D4_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08B9B3D4_1, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B9B40C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9B40C_1, 0x1c)
    GT_MEMBER(u32[6], f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9B40C_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9B40C_2, 0x1c)
    GT_MEMBER(u32[6], f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9B448_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08B9B448_1, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B9B480_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9B480_1, 0x1c)
    GT_MEMBER(u32[6], f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9B480_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9B480_2, 0x1c)
    GT_MEMBER(u32[6], f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9B4BC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B4BC_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B4F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B4F4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B4F4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B4F4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B500_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B500_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B510_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B510_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B538_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B538_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B538_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B538_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B544, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9B544, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B54C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9B54C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9B55C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B55C_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B56C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9B56C_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9B594_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9B594_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B9B594_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9B594_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B9B614_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B614_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B624_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B624_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B658_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B658_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B668_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B668_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B69C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B69C_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B6AC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9B6AC_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9B6D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B6D4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B6D4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B6D4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B6E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B6E0_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9B6E0_pointer>, f0, 0x0);
};

GT_STRUCT(Object_08B9B6E0_pointer, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9B6E0_pointer, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B9B708_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B708_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B73C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B73C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9B770_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9B770_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9BD70, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9BD70, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B9C078_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9C078_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C770>, f0, 0x0);
};

GT_STRUCT(Object_08B9C078_2, 0x3fc) {
    GT_STRUCT_BEGIN(Object_08B9C078_2, 0x3fc)
    GT_MEMBER(u32, f3F0, 0x3f0);
    GT_MEMBER(u32, f3F4, 0x3f4);
    GT_MEMBER(u32, f3F8, 0x3f8);
};

GT_STRUCT(Object_08B9C078_copy_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9C078_copy_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9C078_copy, 0x3fc) {
    GT_STRUCT_BEGIN(Object_08B9C078_copy, 0x3fc)
    GT_MEMBER(Object_08B9C078_copy_0[63], f0, 0x0);
    GT_MEMBER(u32, f3F0, 0x3f0);
    GT_MEMBER(u32, f3F4, 0x3f4);
    GT_MEMBER(u32, f3F8, 0x3f8);
};

GT_STRUCT(Object_08B9C078_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9C078_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9C130, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9C130, 0x8)
    GT_MEMBER(Ptr<Object_08B9F6C8_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9C1F8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9C1F8, 0x8)
    GT_MEMBER(Ptr<Object_08B9F434_table>, method_table, 0x0);
    GT_MEMBER(u32, bits, 0x4);
};

GT_STRUCT(Object_08B9C2C0, 0x20) {
    GT_STRUCT_BEGIN(Object_08B9C2C0, 0x20)
    GT_MEMBER(Ptr<Object_08B9F370_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B9C388, 0x20) {
    GT_STRUCT_BEGIN(Object_08B9C388, 0x20)
    GT_MEMBER(Ptr<Object_08B9F2AC_table>, method_table, 0x0);
    GT_MEMBER(u32[6], f4, 0x4);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B9ECB4_from, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9ECB4_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9C450, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9C450, 0x14)
    GT_MEMBER(Ptr<Object_08B9F1E4_table>, method_table, 0x0);
    GT_MEMBER(Object_08B9ECB4_from, f4, 0x4);
};

GT_STRUCT(Object_08B9C518, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9C518, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9C5E0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9C5E0, 0x8)
    GT_MEMBER(Ptr<Object_08B9EF54_table>, method_table, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B9C6A8, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9C6A8, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08B9C770, 0x400) {
    GT_STRUCT_BEGIN(Object_08B9C770, 0x400)
    GT_MEMBER(Ptr<Object_08B9C078_table>, method_table, 0x0);
    GT_MEMBER(Object_08B9C078_copy, block_copy, 0x4);
};

GT_STRUCT(Object_08B9C938, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9C938, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9EB88_from, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9EB88_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9CA00, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9CA00, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B9EB88_from, f4, 0x4);
};

GT_STRUCT(Object_08B9CAC8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9CAC8, 0x8)
    GT_MEMBER(Ptr<Object_08B9F634_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9CB90, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9CB90, 0x8)
    GT_MEMBER(Ptr<Object_08B9F5A0_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9CC90_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9CC90_element, 0x4)
    GT_MEMBER(Ptr<Object_08B9CC90_element_0>, f0, 0x0);
};

GT_STRUCT(Object_08B9CC90_element_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9CC90_element_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9CC90_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9CC90_first, 0x4)
    GT_MEMBER(Ptr<Object_08B9CC90_first_0>, f0, 0x0);
};

GT_STRUCT(Object_08B9CC90_first_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9CC90_first_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9CC90_holder, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9CC90_holder, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B9CC90_value_release_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9CC90_value_release_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B9CC90_value_release_slot_0>, f0, 0x0);
};

GT_STRUCT(Object_08B9CC90_value_release_slot_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9CC90_value_release_slot_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9CC90_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9CC90_vtable, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9CFC0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9CFC0_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9D000_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9D000_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9D1B0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9D1B0_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9D3DC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9D3DC_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9D608_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9D608_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9D834_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9D834_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9DA78_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9DA78_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9DCA4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9DCA4_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9DEB4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9DEB4_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9DEF4_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9DEF4_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9E3B8_object, 0x34) {
    GT_STRUCT_BEGIN(Object_08B9E3B8_object, 0x34)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B9E59C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9E59C_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9E7C8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9E7C8_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9E9D8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9E9D8_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9EA18_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9EA18_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9EF54_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9EF54_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C5E0>, f0, 0x0);
};

GT_STRUCT(Object_08B9EF54_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9EF54_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9EFE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9EFE8_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C6A8>, f0, 0x0);
};

GT_STRUCT(Object_08B9EFE8_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9EFE8_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B9F094_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F094_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C938>, f0, 0x0);
};

GT_STRUCT(Object_08B9F094_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9F094_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B9F138_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F138_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C518>, f0, 0x0);
};

GT_STRUCT(Object_08B9F138_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9F138_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9F1E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F1E4_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C450>, f0, 0x0);
};

GT_STRUCT(Object_08B9F1E4_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9F1E4_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9F1E4_2, 0x70) {
    GT_STRUCT_BEGIN(Object_08B9F1E4_2, 0x70)
    GT_MEMBER(Object_08B9F1E4_2_0[7], f0, 0x0);
};

GT_STRUCT(Object_08B9F1E4_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9F1E4_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9F2AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F2AC_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C388>, f0, 0x0);
};

GT_STRUCT(Object_08B9F2AC_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9F2AC_2, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9F2AC_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9F2AC_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9F370_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F370_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C2C0>, f0, 0x0);
};

GT_STRUCT(Object_08B9F370_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9F370_2, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9F370_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9F370_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9F434_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F434_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C1F8>, f0, 0x0);
};

GT_STRUCT(Object_08B9F434_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F434_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9F434_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9F434_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9F4C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F4C8_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9CA00>, f0, 0x0);
};

GT_STRUCT(Object_08B9F4C8_end, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9F4C8_end, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B9F4C8_2, 0x3ec) {
    GT_STRUCT_BEGIN(Object_08B9F4C8_2, 0x3ec)
    GT_MEMBER(Object_08B9F4C8_end, f3E0, 0x3e0);
};

GT_STRUCT(Object_08B9F5A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F5A0_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9CB90>, f0, 0x0);
};

GT_STRUCT(Object_08B9F5A0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F5A0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9F5A0_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9F5A0_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9F634_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F634_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9CAC8>, f0, 0x0);
};

GT_STRUCT(Object_08B9F634_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F634_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9F634_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9F634_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9F6C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F6C8_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9C130>, f0, 0x0);
};

GT_STRUCT(Object_08B9F6C8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B9F6C8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B9F6C8_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9F6C8_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B9FCD0_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08B9FCD0_block, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B9FD44_node, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9FD44_node, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B9FEE4_item, 0x14) {
    GT_STRUCT_BEGIN(Object_08B9FEE4_item, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

}  // namespace gt::game
