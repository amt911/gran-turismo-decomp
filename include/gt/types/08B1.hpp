// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B10170, 0x10) {
    GT_STRUCT_BEGIN(Object_08B10170, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B102D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B102D0, 0x4)
    GT_MEMBER(Ptr<Object_08B102D0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08B102D0_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08B102D0_table, 0x40)
    GT_MEMBER(u32, method_pointer, 0x3c);
};

GT_STRUCT(Object_08B1039C, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B1039C, 0xa0)
    GT_MEMBER(Ptr<Object_08B1BA0C>, f90, 0x90);
    GT_MEMBER(u8, f9C, 0x9c);
};

GT_STRUCT(Object_08B103EC, 0x154) {
    GT_STRUCT_BEGIN(Object_08B103EC, 0x154)
    GT_MEMBER(Object_08ACD404_1, f64, 0x64);
};

GT_STRUCT(Object_08B104B0_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B104B0_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B104C4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B104C4, 0x4)
    GT_MEMBER(Ptr<Object_08B104C4_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B104C4_0, 0x8c) {
    GT_STRUCT_BEGIN(Object_08B104C4_0, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08B104E8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B104E8_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B104F8_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B104F8_1, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B18088>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B12CA8_handle>, handle, 0x10);
};

GT_STRUCT(Object_08B10598, 0x4) {
    GT_STRUCT_BEGIN(Object_08B10598, 0x4)
    GT_MEMBER(Ptr<Object_08B10598_table>, f0, 0x0);
};

GT_STRUCT(Object_08B10598_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08B10598_table, 0x18)
    GT_MEMBER(u32, target_method, 0x14);
};

GT_STRUCT(Object_08B10608_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10608_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B10618_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10618_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B10628_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10628_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B10638_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10638_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1064C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1064C_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1065C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1065C_1, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B1065C_object>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B14864_cell>, cell, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_08B1065C_object, 0xe4) {
    GT_STRUCT_BEGIN(Object_08B1065C_object, 0xe4)
    GT_MEMBER(u32, link_owner, 0x50);
    GT_MEMBER(u32, kind, 0x7c);
    GT_MEMBER(u32, flags, 0x94);
    GT_MEMBER(u32[15], args, 0xa8);
};

GT_STRUCT(Object_08B106F0_next, 0xc) {
    GT_STRUCT_BEGIN(Object_08B106F0_next, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B106F0_next>, next, 0x8);
};

GT_STRUCT(Object_08B10754_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B10754_node, 0xc)
    GT_MEMBER(Ptr<Object_08B10754_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B10754_node>, f8, 0x8);
};

GT_STRUCT(Object_08B10754_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B10754_object, 0x4)
    GT_MEMBER(Ptr<Object_08B10754_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B10754_object_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B10754_object_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B10808, 0x54) {
    GT_STRUCT_BEGIN(Object_08B10808, 0x54)
    GT_MEMBER(Ptr<Object_08B10808_table>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, value_holder, 0x50);
};

GT_STRUCT(Object_08B10808_table, 0x48) {
    GT_STRUCT_BEGIN(Object_08B10808_table, 0x48)
    GT_MEMBER(u32, method_pointer, 0x44);
};

GT_STRUCT(Object_08B1081C_first, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1081C_first, 0x8)
    GT_MEMBER(u32, is_running, 0x4);
};

GT_STRUCT(Object_08B1081C_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1081C_second, 0x8)
    GT_MEMBER(u32, is_running, 0x4);
};

GT_STRUCT(Object_08B1081C, 0x154) {
    GT_STRUCT_BEGIN(Object_08B1081C, 0x154)
    GT_MEMBER(Ptr<Object_08B1081C_0>, method_table, 0x0);
    GT_MEMBER(Object_08B1081C_first, first_queue, 0x4c);
    GT_MEMBER(Object_08B1081C_second, second_queue, 0x58);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x64);
};

GT_STRUCT(Object_08B1081C_0, 0x6c) {
    GT_STRUCT_BEGIN(Object_08B1081C_0, 0x6c)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08B108E8_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B108E8_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B108F4_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B108F4_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B10900_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B10900_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B1090C_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B1090C_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B10918_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B10918_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B10924_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B10924_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B10930_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B10930_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B1093C_1, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B1093C_1, 0xf8)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, error, 0xa8);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B1094C_1, 0xbc) {
    GT_STRUCT_BEGIN(Object_08B1094C_1, 0xbc)
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, pending, 0x7c);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, source, 0xb8);
};

GT_STRUCT(Object_08B1094C_handle, 0x34) {
    GT_STRUCT_BEGIN(Object_08B1094C_handle, 0x34)
    GT_MEMBER(u32, existing, 0x28);
    GT_MEMBER(u32, source, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B109F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B109F0, 0x4)
    GT_MEMBER(Ptr<Object_08B109F0_table_v2>, method_table, 0x0);
};

GT_STRUCT(Object_08B109F0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B109F0_1, 0x10)
    GT_MEMBER(Ptr<Object_08B109F0_child>, child, 0xc);
};

GT_STRUCT(Object_08B109F0_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08B109F0_child, 0x4)
    GT_MEMBER(Ptr<Object_08B109F0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08B109F0_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08B109F0_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B109F0_table_v2, 0x84) {
    GT_STRUCT_BEGIN(Object_08B109F0_table_v2, 0x84)
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_08B10A7C, 0x104) {
    GT_STRUCT_BEGIN(Object_08B10A7C, 0x104)
    GT_MEMBER(Ptr<Object_08B10D34_methods>, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, f14, 0x14);
};

GT_STRUCT(Object_08B10A7C_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10A7C_list, 0x8)
    GT_MEMBER(Ptr<Object_08B10A7C_node>, f4, 0x4);
};

GT_STRUCT(Object_08B10A7C_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B10A7C_node, 0xc)
    GT_MEMBER(Ptr<Object_08B10A7C_range>, range, 0x0);
    GT_MEMBER(Ptr<Object_08B10A7C_node>, f8, 0x8);
};

GT_STRUCT(Object_08B10A7C_range, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B10A7C_range, 0xf8)
    GT_MEMBER(u32, low, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B10BB4_1, 0xf4) {
    GT_STRUCT_BEGIN(Object_08B10BB4_1, 0xf4)
    GT_MEMBER(Ptr<Object_08B17A20_answer>, f0, 0x0);
    GT_MEMBER(Object_08ACD404_1, request, 0x4);
};

GT_STRUCT(Object_08B10C74, 0x104) {
    GT_STRUCT_BEGIN(Object_08B10C74, 0x104)
    GT_MEMBER(Ptr<Object_08B10C74_0>, f0, 0x0);
    GT_MEMBER(Object_08ACD404_1, lock, 0x14);
};

GT_STRUCT(Object_08B10C74_0, 0x78) {
    GT_STRUCT_BEGIN(Object_08B10C74_0, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_08B10D34_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08B10D34_holder, 0x4)
    GT_MEMBER(Ptr<Object_08AC0248_1>, f0, 0x0);
};

GT_STRUCT(Object_08B10D34_methods, 0x70) {
    GT_STRUCT_BEGIN(Object_08B10D34_methods, 0x70)
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_08B10DC4, 0x104) {
    GT_STRUCT_BEGIN(Object_08B10DC4, 0x104)
    GT_MEMBER(Object_08ACD404_1, f14, 0x14);
};

GT_STRUCT(Object_08B10E58, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B10E58, 0x1c)
    GT_MEMBER(Object_0886B5A4, f4, 0x4);
};

GT_STRUCT(Object_08B10E58_compared, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10E58_compared, 0x8)
    GT_MEMBER(Ptr<Object_08B10E58_node>, head, 0x4);
};

GT_STRUCT(Object_08B10E58_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B10E58_node, 0xc)
    GT_MEMBER(Ptr<Object_08B10E58_node_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B10E58_node>, next, 0x8);
};

GT_STRUCT(Object_08B10E58_node_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B10E58_node_0, 0x14)
    GT_MEMBER(s32, f10, 0x10);
};

GT_STRUCT(Object_08B10EF0_next, 0xc) {
    GT_STRUCT_BEGIN(Object_08B10EF0_next, 0xc)
    GT_MEMBER(Ptr<Object_08B10598>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B10EF0_next>, f8, 0x8);
};

GT_STRUCT(Object_08B10EF0_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10EF0_node, 0x8)
    GT_MEMBER(Ptr<Object_08B10EF0_node>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B10E58>, f4, 0x4);
};

GT_STRUCT(Object_08B10F7C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B10F7C, 0x1c)
    GT_MEMBER(Object_0886B5A4, f4, 0x4);
};

GT_STRUCT(Object_08B10FE8_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B10FE8_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B10FE8_node>, f8, 0x8);
};

GT_STRUCT(Object_08B10FE8_node_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B10FE8_node_v2, 0x8)
    GT_MEMBER(Ptr<Object_08B10FE8_node_v2>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B11080_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B11080_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B11080_node>, f8, 0x8);
};

GT_STRUCT(Object_08B11148_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B11148_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B11148_node>, f8, 0x8);
};

GT_STRUCT(Object_08B11258_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B11258_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B11258_node>, next, 0x8);
};

GT_STRUCT(Object_08B112FC_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B112FC_entry, 0xc)
    GT_MEMBER(Ptr<Object_08B112FC_obj>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B112FC_entry>, next, 0x8);
};

GT_STRUCT(Object_08B112FC_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_08B112FC_obj, 0x4)
    GT_MEMBER(Ptr<Object_08B112FC_obj_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B112FC_obj_0, 0x30) {
    GT_STRUCT_BEGIN(Object_08B112FC_obj_0, 0x30)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B113B4_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B113B4_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B113B4_node>, next, 0x8);
};

GT_STRUCT(Object_08B117B4, 0x104) {
    GT_STRUCT_BEGIN(Object_08B117B4, 0x104)
    GT_MEMBER(Object_08ACD404_1, lock, 0x14);
};

GT_STRUCT(Object_08B117B4_1, 0xf4) {
    GT_STRUCT_BEGIN(Object_08B117B4_1, 0xf4)
    GT_MEMBER(Object_08ACD404_1, lock, 0x4);
};

GT_STRUCT(Object_08B11830, 0x154) {
    GT_STRUCT_BEGIN(Object_08B11830, 0x154)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_0886B5A4, f4, 0x4);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x64);
};

GT_STRUCT(Object_08B11FF8_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B11FF8_1, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B11FF8_1_10>, f10, 0x10);
};

GT_STRUCT(Object_08B11FF8_1_10, 0xc) {
    GT_STRUCT_BEGIN(Object_08B11FF8_1_10, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B121BC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B121BC_1, 0x4)
    GT_MEMBER(Ptr<Object_08B121BC_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08B121BC_1_0, 0xa8) {
    GT_STRUCT_BEGIN(Object_08B121BC_1_0, 0xa8)
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08B121BC_2, 0x54) {
    GT_STRUCT_BEGIN(Object_08B121BC_2, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08B12268, 0x4) {
    GT_STRUCT_BEGIN(Object_08B12268, 0x4)
    GT_MEMBER(Ptr<u8>, cursor, 0x0);
};

GT_STRUCT(Object_08B122C4_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B122C4_entry, 0xc)
    GT_MEMBER(u32, mode, 0x0);
    GT_MEMBER(u32, size, 0x8);
};

GT_STRUCT(Object_08B1257C, 0x2) {
    GT_STRUCT_BEGIN(Object_08B1257C, 0x2)
    GT_MEMBER(u8, offset_low, 0x0);
    GT_MEMBER(u8, offset_high, 0x1);
};

GT_STRUCT(Object_08B1262C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1262C, 0xc)
    GT_MEMBER(Ptr<u8>, buffer, 0x0);
    GT_MEMBER(u32, capacity, 0x4);
    GT_MEMBER(u32, length, 0x8);
};

GT_STRUCT(Object_08B1284C_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08B1284C_1, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08B1297C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B1297C_1, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B1297C_state>, state, 0x10);
};

GT_STRUCT(Object_08B1297C_state, 0x14) {
    GT_STRUCT_BEGIN(Object_08B1297C_state, 0x14)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, current_offset, 0x8);
    GT_MEMBER(u32, length, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B12CA8_handle, 0x4) {
    GT_STRUCT_BEGIN(Object_08B12CA8_handle, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B12D50_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08B12D50_record, 0x10)
    GT_MEMBER(u32, third_checksum, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, first_checksum, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B13038_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B13038_1, 0x0)
};

GT_STRUCT(Object_08B13038_pointer, 0x2) {
    GT_STRUCT_BEGIN(Object_08B13038_pointer, 0x2)
    GT_MEMBER(u8, low_byte, 0x0);
    GT_MEMBER(u8, high_byte, 0x1);
};

GT_STRUCT(Object_08B13278_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08B13278_given, 0x0)
};

GT_STRUCT(Object_08B13388_loaded, 0x2) {
    GT_STRUCT_BEGIN(Object_08B13388_loaded, 0x2)
    GT_MEMBER(u16[1], f0, 0x0);
};

GT_STRUCT(Object_08B136A8, 0x40) {
    GT_STRUCT_BEGIN(Object_08B136A8, 0x40)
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
    GT_MEMBER(u32, first_extra, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, hash, 0x3c);
};

GT_STRUCT(Object_08B147E0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B147E0_2, 0x4)
    GT_MEMBER(u32, index, 0x0);
};

GT_STRUCT(Object_08B14864_cell, 0x14) {
    GT_STRUCT_BEGIN(Object_08B14864_cell, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B14A18_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B14A18_2, 0x8)
    GT_MEMBER(u32, destination, 0x0);
    GT_MEMBER(u32, wanted, 0x4);
};

GT_STRUCT(Object_08B14CBC_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B14CBC_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B14CBC>, owner, 0x4);
};

GT_STRUCT(Object_08B14CBC, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B14CBC, 0xb0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B14CBC_result, node, 0xa8);
};

GT_STRUCT(Object_08B14E34_3, 0x40) {
    GT_STRUCT_BEGIN(Object_08B14E34_3, 0x40)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, size, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, name, 0xc);
};

GT_STRUCT(Object_08B14F98_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B14F98_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B14FE4_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B14FE4_result, 0x8)
    GT_MEMBER(u32, old_head, 0x0);
    GT_MEMBER(Ptr<Object_08B14FE4>, owner, 0x4);
};

GT_STRUCT(Object_08B14FE4, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B14FE4, 0xb0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B14FE4_result, node, 0xa8);
};

GT_STRUCT(Object_08B15020_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B15020_1, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, handle, 0x10);
};

GT_STRUCT(Object_08B15020_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15020_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_08B15268, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B15268, 0x3c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, tail4, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B15268_2, 0x54) {
    GT_STRUCT_BEGIN(Object_08B15268_2, 0x54)
    GT_MEMBER(u32, handle, 0x50);
};

GT_STRUCT(Object_08B153B0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B153B0_1, 0x14)
    GT_MEMBER(u32, status_code, 0x4);
    GT_MEMBER(u32, target, 0x10);
};

GT_STRUCT(Object_08B153B0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B153B0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_08B15408_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B15408_1, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, file_handle, 0x10);
};

GT_STRUCT(Object_08B15530, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15530, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_08B15934, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B15934, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B159BC, 0x134) {
    GT_STRUCT_BEGIN(Object_08B159BC, 0x134)
    GT_MEMBER(Ptr<Object_08B159BC_0>, method_table, 0x0);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(Ptr<Object_08B15934>, f54, 0x54);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, busy_flag, 0xa8);
    GT_MEMBER(u32, request, 0xb8);
    GT_MEMBER(Object_08B15934, fF8, 0xf8);
};

GT_STRUCT(Object_08B159BC_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B159BC_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B15B20_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15B20_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B15B98, 0x58) {
    GT_STRUCT_BEGIN(Object_08B15B98, 0x58)
    GT_MEMBER(Ptr<Object_08B15B98_result>, child, 0x54);
};

GT_STRUCT(Object_08B15B98_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15B98_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B15B98_result, 0x34) {
    GT_STRUCT_BEGIN(Object_08B15B98_result, 0x34)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B15CB8, 0x10) {
    GT_STRUCT_BEGIN(Object_08B15CB8, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B15CB8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15CB8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B15CB8_from_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B15CB8_from_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B15CB8_from, 0x14) {
    GT_STRUCT_BEGIN(Object_08B15CB8_from, 0x14)
    GT_MEMBER(Object_08B15CB8_from_0[1], f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B15D9C, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B15D9C, 0x3c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B15F40_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15F40_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B15FC0_handler, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15FC0_handler, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B15FC0_handler_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B15FC0_handler_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B15FC0_table_size, 0x0) {
    GT_STRUCT_BEGIN(Object_08B15FC0_table_size, 0x0)
};

GT_STRUCT(Object_08B165AC, 0xa8) {
    GT_STRUCT_BEGIN(Object_08B165AC, 0xa8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08B166C0, 0xa8) {
    GT_STRUCT_BEGIN(Object_08B166C0, 0xa8)
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08B166DC, 0xa8) {
    GT_STRUCT_BEGIN(Object_08B166DC, 0xa8)
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08B1681C_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08B1681C_1, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08B16824_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B16824_1, 0xac)
    GT_MEMBER(u32, kind, 0x7c);
    GT_MEMBER(u32, answer, 0xa8);
};

GT_STRUCT(Object_08B169FC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B169FC, 0x4)
    GT_MEMBER(Ptr<Object_08B169FC_0>, f0, 0x0);
};

GT_STRUCT(Object_08B169FC_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08B169FC_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08B16B1C_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B16B1C_1, 0xac)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, answer, 0xa8);
};

GT_STRUCT(Object_08B16BB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B16BB0, 0x4)
    GT_MEMBER(Ptr<Object_08B16BB0_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B16BB0_0, 0xb8) {
    GT_STRUCT_BEGIN(Object_08B16BB0_0, 0xb8)
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_08B16BB0_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B16BB0_1, 0xac)
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, answer, 0xa8);
};

GT_STRUCT(Object_08B16C5C_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08B16C5C_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B16CC4_1, 0xe4) {
    GT_STRUCT_BEGIN(Object_08B16CC4_1, 0xe4)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08B16DA4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B16DA4, 0x4)
    GT_MEMBER(Ptr<Object_08B16DA4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08B16DA4_1, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B16DA4_1, 0xa0)
    GT_MEMBER(u32, kind, 0x7c);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08B16DA4_vtable, 0xac) {
    GT_STRUCT_BEGIN(Object_08B16DA4_vtable, 0xac)
    GT_MEMBER(u32, method, 0xa8);
};

GT_STRUCT(Object_08B16ECC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B16ECC, 0x4)
    GT_MEMBER(Ptr<Object_08B16ECC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08B16ECC_to_copy_record, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B16ECC_to_copy_record, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B16ECC_1, 0xe4) {
    GT_STRUCT_BEGIN(Object_08B16ECC_1, 0xe4)
    GT_MEMBER(u32, kind, 0x7c);
    GT_MEMBER(Object_08B16ECC_to_copy_record, result_record, 0xa8);
};

GT_STRUCT(Object_08B16ECC_from_copy_record, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B16ECC_from_copy_record, 0x3c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B16ECC_vtable, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B16ECC_vtable, 0xb0)
    GT_MEMBER(u32, method, 0xac);
};

GT_STRUCT(Object_08B17118_1864, 0x8) {
    GT_STRUCT_BEGIN(Object_08B17118_1864, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B17118, 0x19c4) {
    GT_STRUCT_BEGIN(Object_08B17118, 0x19c4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, end, 0x1c);
    GT_MEMBER(Object_08B17118_1864[2], f1864, 0x1864);
    GT_MEMBER(u32, f1874, 0x1874);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x18d4);
};

GT_STRUCT(Object_08B17240, 0x19c4) {
    GT_STRUCT_BEGIN(Object_08B17240, 0x19c4)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08ACD404_1, signal, 0x18d4);
};

GT_STRUCT(Object_08B1728C, 0x19c4) {
    GT_STRUCT_BEGIN(Object_08B1728C, 0x19c4)
    GT_MEMBER(Object_08ACD404_1, f18D4, 0x18d4);
};

GT_STRUCT(Object_08B17450, 0x1a1c) {
    GT_STRUCT_BEGIN(Object_08B17450, 0x1a1c)
    GT_MEMBER(Object_08ACD404_1, lock, 0x192c);
};

GT_STRUCT(Object_08B17744_1, 0x16) {
    GT_STRUCT_BEGIN(Object_08B17744_1, 0x16)
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_08B17744_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B17744_2, 0x8)
    GT_MEMBER(u32, start, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_08B179F0, 0xac) {
    GT_STRUCT_BEGIN(Object_08B179F0, 0xac)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B1F928, fA0, 0xa0);
};

GT_STRUCT(Object_08B17A20_answer, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B17A20_answer, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_08B17A38, 0x54) {
    GT_STRUCT_BEGIN(Object_08B17A38, 0x54)
    GT_MEMBER(Object_0886B5A4, f3C, 0x3c);
};

GT_STRUCT(Object_08B17AC8_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08B17AC8_1, 0x54)
    GT_MEMBER(u32, child, 0x50);
};

GT_STRUCT(Object_08B17AFC_record, 0x130) {
    GT_STRUCT_BEGIN(Object_08B17AFC_record, 0x130)
    GT_MEMBER(u32, owner, 0x38);
    GT_MEMBER(Object_0886B5A4, f3C, 0x3c);
};

GT_STRUCT(Object_08B17B84_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08B17B84_node, 0x4)
    GT_MEMBER(Ptr<Object_08B10BB4_1>, request, 0x0);
};

GT_STRUCT(Object_08B17E18, 0x8) {
    GT_STRUCT_BEGIN(Object_08B17E18, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08B17F30, 0x191c) {
    GT_STRUCT_BEGIN(Object_08B17F30, 0x191c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(Object_08ACD404_1, lock, 0x182c);
};

GT_STRUCT(Object_08B17F30_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B17F30_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B17F30_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08B17F30_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B18088, 0x191c) {
    GT_STRUCT_BEGIN(Object_08B18088, 0x191c)
    GT_MEMBER(Object_08ACD404_1, f182C, 0x182c);
};

GT_STRUCT(Object_08B180F4_1864, 0x8) {
    GT_STRUCT_BEGIN(Object_08B180F4_1864, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B180F4, 0x1878) {
    GT_STRUCT_BEGIN(Object_08B180F4, 0x1878)
    GT_MEMBER(Ptr<Object_08B180F4_vtable>, method_table, 0x0);
    GT_MEMBER(u32, start, 0x8);
    GT_MEMBER(u32, end, 0xc);
    GT_MEMBER(Object_08B180F4_1864[2], f1864, 0x1864);
    GT_MEMBER(u32, record_index, 0x1874);
};

GT_STRUCT(Object_08B180F4_vtable, 0x20) {
    GT_STRUCT_BEGIN(Object_08B180F4_vtable, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B1815C, 0x191c) {
    GT_STRUCT_BEGIN(Object_08B1815C, 0x191c)
    GT_MEMBER(Object_08ACD404_1, f182C, 0x182c);
};

GT_STRUCT(Object_08B18264_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18264_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1837C, 0x20) {
    GT_STRUCT_BEGIN(Object_08B1837C, 0x20)
    GT_MEMBER(u32, error, 0x0);
    GT_MEMBER(u32, kind, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, size_low, 0x18);
    GT_MEMBER(u32, size_high, 0x1c);
};

GT_STRUCT(Object_08B18534, 0x18) {
    GT_STRUCT_BEGIN(Object_08B18534, 0x18)
    GT_MEMBER(u32, status_code, 0x0);
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B18A58, 0xc) {
    GT_STRUCT_BEGIN(Object_08B18A58, 0xc)
    GT_MEMBER(Ptr<Object_08B18A58_object>, target_object, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B18A58_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B18A58_object, 0x4)
    GT_MEMBER(Ptr<Object_08B18A58_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08B18A58_vtable, 0x20) {
    GT_STRUCT_BEGIN(Object_08B18A58_vtable, 0x20)
    GT_MEMBER(u32, method, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B18B98_1, 0x3) {
    GT_STRUCT_BEGIN(Object_08B18B98_1, 0x3)
    GT_MEMBER(s8, character, 0x1);
    GT_MEMBER(s8, f2, 0x2);
};

GT_STRUCT(Object_08B18BCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18BCC, 0x8)
    GT_MEMBER(u32, stored_value, 0x4);
};

GT_STRUCT(Object_08B18BF0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18BF0, 0x8)
    GT_MEMBER(Ptr<Object_08B18BF0_left_value>, left_value, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B18BF0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18BF0_1, 0x8)
    GT_MEMBER(u32, right_value, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B18BF0_left_value, 0x4) {
    GT_STRUCT_BEGIN(Object_08B18BF0_left_value, 0x4)
    GT_MEMBER(Ptr<Object_08B18BF0_left_value_0>, f0, 0x0);
};

GT_STRUCT(Object_08B18BF0_left_value_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B18BF0_left_value_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B18C3C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18C3C, 0x8)
    GT_MEMBER(Ptr<Object_08B18C3C_object>, held_object, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B18C3C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B18C3C_object, 0x4)
    GT_MEMBER(Ptr<Object_08B18C3C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B18C3C_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B18C3C_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B18C78, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18C78, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B18C78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B18C78_1, 0x4)
    GT_MEMBER(Ptr<Object_08B18C78_table>, f0, 0x0);
};

GT_STRUCT(Object_08B18C78_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B18C78_table, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_08B18CA4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B18CA4, 0xc)
    GT_MEMBER(Ptr<u8>, f8, 0x8);
};

GT_STRUCT(Object_08B18CAC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18CAC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B18CEC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B18CEC, 0x1c)
    GT_MEMBER(Ptr<Object_08B18CEC_following>, head, 0x0);
    GT_MEMBER(Ptr<Object_08B18CEC_following>, tail, 0x8);
    GT_MEMBER(Ptr<Object_08B18CEC_following>, cursor, 0xc);
    GT_MEMBER(Ptr<Object_08B18CEC_following>, f10, 0x10);
    GT_MEMBER(u32, limit, 0x14);
    GT_MEMBER(Ptr<Object_08B18CEC_following>, f18, 0x18);
};

GT_STRUCT(Object_08B18CEC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B18CEC_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B18CEC_following>, item, 0x0);
};

GT_STRUCT(Object_08B18CEC_following, 0x34) {
    GT_STRUCT_BEGIN(Object_08B18CEC_following, 0x34)
    GT_MEMBER(Object_08B18CEC_slot, slot, 0x4);
    GT_MEMBER(Ptr<Object_08B18CEC_following>, following, 0xc);
    GT_MEMBER(Ptr<Object_08B18CEC_following>, cursor, 0x10);
    GT_MEMBER(Ptr<Object_08B18CEC_following>, next, 0x30);
};

GT_STRUCT(Object_08B18D64, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B18D64, 0x1c)
    GT_MEMBER(Ptr<Object_08B1913C_1>, head, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08B1913C_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B18D64_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08B18D64_block, 0xc)
    GT_MEMBER(u32, first_size, 0x0);
    GT_MEMBER(u32, second_size, 0x4);
    GT_MEMBER(u32, third_size, 0x8);
};

GT_STRUCT(Object_08B18DC4, 0x18) {
    GT_STRUCT_BEGIN(Object_08B18DC4, 0x18)
    GT_MEMBER(Ptr<Object_08B18DC4_1>, head, 0xc);
    GT_MEMBER(Ptr<Object_08B18DC4_1>, tail, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B18DC4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18DC4_1, 0x8)
    GT_MEMBER(Ptr<Object_08B18DC4_1>, next, 0x4);
};

GT_STRUCT(Object_08B18DFC_tail, 0x8) {
    GT_STRUCT_BEGIN(Object_08B18DFC_tail, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B18E40, 0x4) {
    GT_STRUCT_BEGIN(Object_08B18E40, 0x4)
    GT_MEMBER(Ptr<Object_08B18E40>, next, 0x0);
};

GT_STRUCT(Object_08B18E40_list, 0xc) {
    GT_STRUCT_BEGIN(Object_08B18E40_list, 0xc)
    GT_MEMBER(Ptr<Object_08B18E40>, head, 0x0);
    GT_MEMBER(Ptr<Object_08B18E40>, tail, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B18E78_list, 0xc) {
    GT_STRUCT_BEGIN(Object_08B18E78_list, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B18E78_1>, tail, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B18E78, 0x28) {
    GT_STRUCT_BEGIN(Object_08B18E78, 0x28)
    GT_MEMBER(Object_08B18E78_list, embedded_list, 0x1c);
};

GT_STRUCT(Object_08B18E78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B18E78_1, 0x4)
    GT_MEMBER(Ptr<Object_08B18E78_1>, next, 0x0);
};

GT_STRUCT(Object_08B18EA8, 0x20) {
    GT_STRUCT_BEGIN(Object_08B18EA8, 0x20)
    GT_MEMBER(Ptr<Object_08B18EA8_node>, head, 0x1c);
};

GT_STRUCT(Object_08B18EA8_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B18EA8_node, 0xc)
    GT_MEMBER(Ptr<Object_08B18EA8_node>, next, 0x0);
    GT_MEMBER(Ptr<u8>, key, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B18FA8_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B18FA8_result, 0xc)
    GT_MEMBER(Ptr<Object_08B18FA8_result>, next, 0x4);
    GT_MEMBER(Ptr<u8>, name, 0x8);
};

GT_STRUCT(Object_08B19030_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B19030_node, 0xc)
    GT_MEMBER(Ptr<Object_08B19030_node>, next, 0x4);
    GT_MEMBER(Ptr<u8>, name, 0x8);
};

GT_STRUCT(Object_08B1913C_1, 0x34) {
    GT_STRUCT_BEGIN(Object_08B1913C_1, 0x34)
    GT_MEMBER(Object_08B18D64_block, block, 0xc);
    GT_MEMBER(Ptr<Object_08B1913C_1>, next, 0x30);
};

GT_STRUCT(Object_08B1916C_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08B1916C_2, 0x2)
    GT_MEMBER(s8, first_char, 0x0);
    GT_MEMBER(s8, inside, 0x1);
};

GT_STRUCT(Object_08B1916C_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1916C_result, 0xc)
    GT_MEMBER(Ptr<u8>, name, 0x8);
};

GT_STRUCT(Object_08B19244_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19244_1, 0x8)
    GT_MEMBER(Ptr<Object_08B19244_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B19244_1>, next, 0x4);
};

GT_STRUCT(Object_08B19244_object, 0x10) {
    GT_STRUCT_BEGIN(Object_08B19244_object, 0x10)
    GT_MEMBER(u32, handler, 0xc);
};

GT_STRUCT(Object_08B1928C, 0x34) {
    GT_STRUCT_BEGIN(Object_08B1928C, 0x34)
    GT_MEMBER(Ptr<Object_08B1928C_result>, head, 0xc);
    GT_MEMBER(Ptr<Object_08B1928C>, parent_scope, 0x30);
};

GT_STRUCT(Object_08B1928C_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1928C_result, 0xc)
    GT_MEMBER(Ptr<Object_08B1928C_result>, next, 0x4);
    GT_MEMBER(Ptr<u8>, name, 0x8);
};

GT_STRUCT(Object_08B1935C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1935C, 0x4)
    GT_MEMBER(Ptr<Object_08B1928C>, f0, 0x0);
};

GT_STRUCT(Object_08B193F8_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08B193F8_1, 0x30)
    GT_MEMBER(Ptr<u8>, tail, 0x8);
    GT_MEMBER(Ptr<Object_08B193F8_source>, f2C, 0x2c);
};

GT_STRUCT(Object_08B193F8_source, 0xc) {
    GT_STRUCT_BEGIN(Object_08B193F8_source, 0xc)
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B194E0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B194E0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B194E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08B194E0_3, 0x4)
    GT_MEMBER(Ptr<Object_08B194E0_table>, table, 0x0);
};

GT_STRUCT(Object_08B194E0_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08B194E0_table, 0x18)
    GT_MEMBER(u32, handler, 0x14);
};

GT_STRUCT(Object_08B19538_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19538_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B195EC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B195EC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B19948, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19948, 0x8)
    GT_MEMBER(u32, type_id, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B19A8C_object, 0x34) {
    GT_STRUCT_BEGIN(Object_08B19A8C_object, 0x34)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B19A8C_object_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B19A8C_object_v2, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B19A8C_object_v3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B19A8C_object_v3, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B19A8C_table_a, 0xc) {
    GT_STRUCT_BEGIN(Object_08B19A8C_table_a, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B19A8C_table_b, 0xc) {
    GT_STRUCT_BEGIN(Object_08B19A8C_table_b, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B19DC8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19DC8, 0x8)
    GT_MEMBER(u32, owner, 0x0);
    GT_MEMBER(u32, held_count, 0x4);
};

GT_STRUCT(Object_08B19E30, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19E30, 0x8)
    GT_MEMBER(u32, tag, 0x0);
    GT_MEMBER(Ptr<Object_08C4D2E4_data>, f4, 0x4);
};

GT_STRUCT(Object_08B19E4C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19E4C, 0x8)
    GT_MEMBER(u32, id, 0x0);
    GT_MEMBER(Ptr<Object_08C4D4EC_slot>, slot, 0x4);
};

GT_STRUCT(Object_08B19EA0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19EA0, 0x8)
    GT_MEMBER(u32, tag, 0x0);
    GT_MEMBER(Ptr<Object_08C4DC48_value>, f4, 0x4);
};

GT_STRUCT(Object_08B19EBC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19EBC, 0x8)
    GT_MEMBER(u32, token, 0x0);
    GT_MEMBER(Ptr<Object_08C4DF20_payload>, f4, 0x4);
};

GT_STRUCT(Object_08B19EBC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19EBC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08B19ED8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B19ED8_1, 0x4)
    GT_MEMBER(u32, truncated_value, 0x0);
};

GT_STRUCT(Object_08B19EF4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19EF4, 0x8)
    GT_MEMBER(u32, token, 0x0);
    GT_MEMBER(Ptr<Object_08C4E448_payload>, f4, 0x4);
};

GT_STRUCT(Object_08B19F60, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B19F60, 0xf0)
    GT_MEMBER(Object_08ACD404_1, f0, 0x0);
};

GT_STRUCT(Object_08B19FB0, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B19FB0, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_08B19FEC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B19FEC, 0x4)
    GT_MEMBER(Ptr<Object_08B19FB0>, f0, 0x0);
};

GT_STRUCT(Object_08B19FF4_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08B19FF4_slot, 0x8)
    GT_MEMBER(u32, handler, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B19FF4, 0x20) {
    GT_STRUCT_BEGIN(Object_08B19FF4, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B2C2C8, member, 0x8);
    GT_MEMBER(Object_08B19FEC, f10, 0x10);
    GT_MEMBER(Ptr<Object_08C4E810>, shared_ref, 0x14);
    GT_MEMBER(Object_08B19FF4_slot, slot, 0x18);
};

GT_STRUCT(Object_08B1A02C, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B1A02C, 0xf0)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x0);
};

GT_STRUCT(Object_08B1A06C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1A06C, 0x4)
    GT_MEMBER(Ptr<Object_08B1A02C>, f0, 0x0);
};

GT_STRUCT(Object_08B1A088, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B1A088, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_08B1A0B4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1A0B4, 0x8)
    GT_MEMBER(Ptr<Object_08B1A088>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C4E810>, shared, 0x4);
};

GT_STRUCT(Object_08B1A0BC, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B1A0BC, 0xf0)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x0);
};

GT_STRUCT(Object_08B1A128, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1A128, 0x4)
    GT_MEMBER(Ptr<Object_08B1A0BC>, waiter, 0x0);
};

GT_STRUCT(Object_08B1A17C, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B1A17C, 0xf0)
    GT_MEMBER(Object_08ACD404_1, f0, 0x0);
};

GT_STRUCT(Object_08B1A17C_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1A17C_table, 0x10)
    GT_MEMBER(u32, callback, 0x8);
    GT_MEMBER(u32, weak_callback, 0xc);
};

GT_STRUCT(Object_08B1A338_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1A338_2, 0x8)
    GT_MEMBER(u32, callback, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1A4F4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1A4F4, 0x8)
    GT_MEMBER(Ptr<Object_08B1A088>, block, 0x0);
    GT_MEMBER(Ptr<Object_08C4E810>, f4, 0x4);
};

GT_STRUCT(Object_08B1A580, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B1A580, 0xf0)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x0);
};

GT_STRUCT(Object_08B1A7A4_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1A7A4_node, 0x8)
    GT_MEMBER(Ptr<Object_08B1A7A4_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1A7A4_object>, f4, 0x4);
};

GT_STRUCT(Object_08B1A7A4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1A7A4_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1A7A4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B1A7A4_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1A7A4_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1A8E4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1A8E4, 0x10)
    GT_MEMBER(Ptr<Object_08B1A8E4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B1A8E4>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1A9C4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1A9C4, 0x10)
    GT_MEMBER(u32, callback, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1A9E4_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1A9E4_entry, 0x10)
    GT_MEMBER(u32, callback, 0x8);
    GT_MEMBER(u32, callback_argument, 0xc);
};

GT_STRUCT(Object_08B1A9E4_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1A9E4_node, 0x8)
    GT_MEMBER(Ptr<Object_08B1A9E4_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1A9E4_entry>, entry, 0x4);
};

GT_STRUCT(Object_08B1AC90, 0x3) {
    GT_STRUCT_BEGIN(Object_08B1AC90, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08B1AD88_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1AD88_1, 0x4)
    GT_MEMBER(u16, first_code_unit, 0x0);
    GT_MEMBER(u16, next_code_unit, 0x2);
};

GT_STRUCT(Object_08B1AE1C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1AE1C, 0x4)
    GT_MEMBER(Ptr<Object_08B1AE1C_text>, text, 0x0);
};

GT_STRUCT(Object_08B1AE1C_text, 0x3) {
    GT_STRUCT_BEGIN(Object_08B1AE1C_text, 0x3)
    GT_MEMBER(u8, lead_byte, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08B1AF7C, 0x118) {
    GT_STRUCT_BEGIN(Object_08B1AF7C, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
};

GT_STRUCT(Object_08B1B000, 0x38) {
    GT_STRUCT_BEGIN(Object_08B1B000, 0x38)
    GT_MEMBER(u32, start_low, 0x28);
    GT_MEMBER(u32, start_high, 0x2c);
    GT_MEMBER(u32, total_low, 0x30);
    GT_MEMBER(u32, total_high, 0x34);
};

GT_STRUCT(Object_08B1B420_year_in_group, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1B420_year_in_group, 0x4)
};

GT_STRUCT(Object_08B1B858, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1B858, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1B87C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1B87C_entry, 0x8)
    GT_MEMBER(u32, callback, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1B87C_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1B87C_node, 0x8)
    GT_MEMBER(Ptr<Object_08B1B87C_node>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B1B87C_entry>, entry, 0x4);
};

GT_STRUCT(Object_08B1B8CC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1B8CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1B9C4, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1B9C4, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B1BA0C, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1BA0C, 0x18)
    GT_MEMBER(u32, thread, 0x0);
    GT_MEMBER(u32, entry_point, 0x4);
    GT_MEMBER(Ptr<Object_08B1039C>, f8, 0x8);
    GT_MEMBER(u8, tag, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, low, 0x10);
    GT_MEMBER(u32, high, 0x14);
};

GT_STRUCT(Object_08B1BABC, 0x50) {
    GT_STRUCT_BEGIN(Object_08B1BABC, 0x50)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08B1BB00, 0x50) {
    GT_STRUCT_BEGIN(Object_08B1BB00, 0x50)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08B1BB44, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1BB44, 0x18)
    GT_MEMBER(Ptr<Object_08B1BB44_cursor>, f0, 0x0);
    GT_MEMBER(u32, skip_a, 0x4);
    GT_MEMBER(u32, skip_b, 0x8);
    GT_MEMBER(Ptr<Object_08B1BB44_cursor>, remembered_cursor, 0xc);
    GT_MEMBER(Ptr<Object_08B1BB44_cursor>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B1BB44_cursor, 0x0) {
    GT_STRUCT_BEGIN(Object_08B1BB44_cursor, 0x0)
};

GT_STRUCT(Object_08B1BBEC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B1BBEC, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B1BC00, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1BC00, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1BC10, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1BC10, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1BC20, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1BC20, 0xc)
    GT_MEMBER(u32, current_index, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1BC8C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1BC8C, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1BCFC, 0x1b0) {
    GT_STRUCT_BEGIN(Object_08B1BCFC, 0x1b0)
    GT_MEMBER(Object_08B1BB44, five_slot_cursor, 0x28);
    GT_MEMBER(Object_08B1BC20, three_slot_index, 0x78);
    GT_MEMBER(float, sample_counter, 0x90);
    GT_MEMBER(Object_08ACD7F4_1, interval, 0x98);
};

GT_STRUCT(Object_08B1BD50, 0xd0) {
    GT_STRUCT_BEGIN(Object_08B1BD50, 0xd0)
    GT_MEMBER(Object_08B1BBEC, f28, 0x28);
    GT_MEMBER(Object_08B1BC8C, f78, 0x78);
    GT_MEMBER(float, previous_elapsed, 0x84);
    GT_MEMBER(float, clamped_elapsed, 0x88);
    GT_MEMBER(float, elapsed_delta, 0x8c);
    GT_MEMBER(float, pending_elapsed, 0x90);
    GT_MEMBER(Object_08B1B000, elapsed_timer, 0x98);
};

GT_STRUCT(Object_08B1BE28, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B1BE28, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B1BE38, 0x34) {
    GT_STRUCT_BEGIN(Object_08B1BE38, 0x34)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B1BE48, 0x7c) {
    GT_STRUCT_BEGIN(Object_08B1BE48, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08B1BE58, 0x80) {
    GT_STRUCT_BEGIN(Object_08B1BE58, 0x80)
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08B1BEAC, 0x8c) {
    GT_STRUCT_BEGIN(Object_08B1BEAC, 0x8c)
    GT_MEMBER(float, f88, 0x88);
};

GT_STRUCT(Object_08B1BEB4, 0x90) {
    GT_STRUCT_BEGIN(Object_08B1BEB4, 0x90)
    GT_MEMBER(float, f8C, 0x8c);
};

GT_STRUCT(Object_08B1BF4C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1BF4C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B1BF4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1BF4C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B1BFD8, 0x118) {
    GT_STRUCT_BEGIN(Object_08B1BFD8, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
};

GT_STRUCT(Object_08B1C03C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1C03C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B1C094, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1C094, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1C0C8, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1C0C8, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1C264, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1C264, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B1C2EC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1C2EC, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1C500, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B1C500, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B2C2C8, critical_section, 0x4);
    GT_MEMBER(u32, counter_low, 0x10);
    GT_MEMBER(u32, counter_high, 0x14);
    GT_MEMBER(Ptr<Object_08B1C68C_following>, following_head, 0x18);
};

GT_STRUCT(Object_08B1C590, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B1C590, 0x1c)
    GT_MEMBER(Object_08B2C2C8, critical_section, 0x4);
    GT_MEMBER(u32, base_low, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, handle, 0x18);
};

GT_STRUCT(Object_08B1C68C_following, 0x38) {
    GT_STRUCT_BEGIN(Object_08B1C68C_following, 0x38)
    GT_MEMBER(Ptr<Object_08B1C68C_following>, next, 0x2c);
    GT_MEMBER(u32, key_b, 0x30);
    GT_MEMBER(u32, key, 0x34);
};

GT_STRUCT(Object_08B1C90C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1C90C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1C934, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1C934, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1CB6C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1CB6C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1CBC0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1CBC0, 0xc)
    GT_MEMBER(Ptr<Object_08B1CBC0_text>, f0, 0x0);
    GT_MEMBER(u32, state, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1CBC0_text, 0x2) {
    GT_STRUCT_BEGIN(Object_08B1CBC0_text, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B1CC2C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1CC2C, 0xc)
    GT_MEMBER(Ptr<u8>, buffer, 0x0);
    GT_MEMBER(u32, capacity, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1CEF0, 0x11c) {
    GT_STRUCT_BEGIN(Object_08B1CEF0, 0x11c)
    GT_MEMBER(Ptr<Object_08AD3638_vtable>, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x4);
};

GT_STRUCT(Object_08B1D080_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D080_entry, 0x10)
    GT_MEMBER(u32, entry_low, 0x0);
    GT_MEMBER(u32, entry_high, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, arg1, 0xc);
};

GT_STRUCT(Object_08B1CF70_1_10, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1CF70_1_10, 0x10)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B1CF70_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08B1CF70_1, 0x20)
    GT_MEMBER(Object_08B1D080_entry[1], entries, 0x0);
    GT_MEMBER(Object_08B1CF70_1_10[1], f10, 0x10);
};

GT_STRUCT(Object_08B1D4D0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D4D0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1D4DC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D4DC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1D4E8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D4E8, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1D4F8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D4F8, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1D508, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D508, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1D51C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D51C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1D530, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D530, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1D544, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D544, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1D558, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D558, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08B1D568, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D568, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08B1D578, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D578, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1D58C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D58C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1D5A0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D5A0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1D5C0_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D5C0_node, 0x10)
    GT_MEMBER(u32, type, 0x0);
    GT_MEMBER(float, value_low, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1D5C0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1D5C0_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B1D5C0_node>, f0, 0x0);
};

GT_STRUCT(Object_08B1D7BC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1D7BC_slot, 0x4)
    GT_MEMBER(u32, node, 0x0);
};

GT_STRUCT(Object_08B1D7F0_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1D7F0_entry, 0x4)
    GT_MEMBER(Ptr<Object_08B1D7F0_value>, f0, 0x0);
};

GT_STRUCT(Object_08B1D7F0_value, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1D7F0_value, 0xc)
    GT_MEMBER(u32, type, 0x0);
    GT_MEMBER(u32, string_value, 0x8);
};

GT_STRUCT(Object_08B1D860_outer, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1D860_outer, 0x4)
    GT_MEMBER(Ptr<Object_08B1D860_record>, record, 0x0);
};

GT_STRUCT(Object_08B1D860_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D860_record, 0x10)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, value_high, 0xc);
};

GT_STRUCT(Object_08B1D900_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D900_entry, 0x10)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(float, value_low, 0x8);
    GT_MEMBER(u32, value_high, 0xc);
};

GT_STRUCT(Object_08B1D900_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1D900_holder, 0x4)
    GT_MEMBER(Ptr<Object_08B1D900_entry>, entry, 0x0);
};

GT_STRUCT(Object_08B1D9C8_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1D9C8_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, high_word, 0xc);
};

GT_STRUCT(Object_08B1D9C8_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1D9C8_holder, 0x4)
    GT_MEMBER(Ptr<Object_08B1D9C8_entry>, entry, 0x0);
};

GT_STRUCT(Object_08B1DA9C_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1DA9C_entry, 0x10)
    GT_MEMBER(u32, type, 0x0);
    GT_MEMBER(float, value_low, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1DA9C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1DA9C_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B1DA9C_entry>, f0, 0x0);
};

GT_STRUCT(Object_08B1DD2C, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DD2C, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B1DD50, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DD50, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B1DD74, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DD74, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, next, 0x14);
};

GT_STRUCT(Object_08B1DD9C, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DD9C, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, next, 0x14);
};

GT_STRUCT(Object_08B1DDC4, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DDC4, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, next, 0x14);
};

GT_STRUCT(Object_08B1DE24, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DE24, 0x18)
    GT_MEMBER(Ptr<u8>, name, 0x4);
    GT_MEMBER(Ptr<Object_08B1DE24_list>, list, 0x8);
    GT_MEMBER(Ptr<Object_08B1DE24>, prev, 0x10);
    GT_MEMBER(Ptr<Object_08B1DE24>, next, 0x14);
};

GT_STRUCT(Object_08B1DE24_list, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1DE24_list, 0x10)
    GT_MEMBER(Ptr<Object_08B1DE24>, fC, 0xc);
};

GT_STRUCT(Object_08B1DEB4, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DEB4, 0x18)
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B1DEB4>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B1DEB4>, next_entry, 0x14);
};

GT_STRUCT(Object_08B1E048_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1E048_node, 0x8)
    GT_MEMBER(Ptr<Object_08B1E048_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1E048_result>, f4, 0x4);
};

GT_STRUCT(Object_08B1E048_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1E048_result, 0x10)
    GT_MEMBER(Ptr<u8>, fC, 0xc);
};

GT_STRUCT(Object_08B1E0C0_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1E0C0_node, 0x8)
    GT_MEMBER(u32, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1E0C0>, owner, 0x4);
};

GT_STRUCT(Object_08B1E0C0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1E0C0, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B1E0C0_node, node, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1E1E0_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1E1E0_node, 0x8)
    GT_MEMBER(u32, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1E11C>, f4, 0x4);
};

GT_STRUCT(Object_08B1E11C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B1E11C, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B1E1E0_node, node, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08B1E14C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1E14C, 0x10)
    GT_MEMBER(Ptr<Object_08B1E14C_table>, table, 0x0);
    GT_MEMBER(Ptr<u8>, item_name, 0xc);
};

GT_STRUCT(Object_08B1E14C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1E14C_table, 0xc)
    GT_MEMBER(u32, callback, 0x8);
};

GT_STRUCT(Object_08B1E220_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1E220_node, 0x8)
    GT_MEMBER(Ptr<Object_08B1E220_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1E220_object>, f4, 0x4);
};

GT_STRUCT(Object_08B1E220_object, 0x11) {
    GT_STRUCT_BEGIN(Object_08B1E220_object, 0x11)
    GT_MEMBER(u8, kind, 0x10);
};

GT_STRUCT(Object_08B1E618_node, 0x0) {
    GT_STRUCT_BEGIN(Object_08B1E618_node, 0x0)
};

GT_STRUCT(Object_08B1E960, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1E960, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B1E998, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1E998, 0xc)
    GT_MEMBER(Ptr<Object_08B1E998_object>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1E998_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1E998_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1E998_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B1E998_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1E998_vtable, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1E9F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1E9F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1E9F0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B1E9F0_object_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1E9F0_object_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1EA48_entries, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1EA48_entries, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1EB40, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1EB40, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B1EB50_old_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1EB50_old_table, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1EC58, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1EC58, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B1EC74, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1EC74, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B1EC90, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1EC90, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B1ECAC, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1ECAC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B1F0A0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F0A0_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1F0A0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B1F0A0_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1F0A0_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1F0C8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F0C8_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1F0C8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B1F0C8_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1F0C8_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1F0F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F0F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1F0F0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B1F0F0_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B1F0F0_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B1F12C_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1F12C_node, 0x8)
    GT_MEMBER(Ptr<Object_08B1F12C_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1F12C_object>, f4, 0x4);
};

GT_STRUCT(Object_08B1F12C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F12C_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1F12C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B1F12C_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1F12C_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B1F178_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1F178_node, 0x8)
    GT_MEMBER(Ptr<Object_08B1F178_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B1F178_object>, f4, 0x4);
};

GT_STRUCT(Object_08B1F178_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F178_object, 0x4)
    GT_MEMBER(Ptr<Object_08B1F178_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B1F178_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1F178_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1F414, 0x30) {
    GT_STRUCT_BEGIN(Object_08B1F414, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B2C2C8, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08B2C2C8, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Object_08B2C2C8, f28, 0x28);
};

GT_STRUCT(Object_08B1F478_end, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1F478_end, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1F478, 0x30) {
    GT_STRUCT_BEGIN(Object_08B1F478, 0x30)
    GT_MEMBER(Ptr<Object_08B1F478_end>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B2C2C8, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B1F478_end>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08B2C2C8, f18, 0x18);
    GT_MEMBER(Object_08B1F478_end, f20, 0x20);
    GT_MEMBER(Object_08B2C2C8, f28, 0x28);
};

GT_STRUCT(Object_08B1F4DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F4DC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B1F56C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1F56C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B2C2C8, critical_section, 0x8);
};

GT_STRUCT(Object_08B1F67C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F67C_1, 0x4)
    GT_MEMBER(u32, slot, 0x0);
};

GT_STRUCT(Object_08B1F730, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1F730, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1F730_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1F730_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B1F810, 0x124) {
    GT_STRUCT_BEGIN(Object_08B1F810, 0x124)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0xc);
};

GT_STRUCT(Object_08B1F844, 0x124) {
    GT_STRUCT_BEGIN(Object_08B1F844, 0x124)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0xc);
};

GT_STRUCT(Object_08B1F968, 0x0) {
    GT_STRUCT_BEGIN(Object_08B1F968, 0x0)
};

GT_STRUCT(Object_08B1FA04_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B1FA04_1, 0x14)
    GT_MEMBER(Ptr<Object_08B1FA04_1>, next, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B1FAB4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FAB4, 0xc)
    GT_MEMBER(Ptr<Object_08B1FC78_second_successor>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B1FC78_first_successor>, f8, 0x8);
};

GT_STRUCT(Object_08B1FAB4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FAB4_1, 0x8)
    GT_MEMBER(Ptr<Object_08B1FC78_first_link>, f4, 0x4);
};

GT_STRUCT(Object_08B1FAB4_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FAB4_2, 0xc)
    GT_MEMBER(Ptr<Object_08B1FC78_second_link>, f8, 0x8);
};

GT_STRUCT(Object_08B1FB14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FB14, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1FB60, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FB60, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1FBAC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FBAC, 0x8)
    GT_MEMBER(Ptr<Object_08B1FBAC_node>, f4, 0x4);
};

GT_STRUCT(Object_08B1FBAC_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FBAC_node, 0xc)
    GT_MEMBER(Ptr<Object_08B1FBAC_node>, next, 0x8);
};

GT_STRUCT(Object_08B1FC10, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FC10, 0x8)
    GT_MEMBER(Ptr<Object_0886B5A4>, head, 0x4);
};

GT_STRUCT(Object_08B1FC48, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FC48, 0xc)
    GT_MEMBER(Ptr<Object_08B1FC48_next>, head, 0x4);
    GT_MEMBER(Ptr<Object_08B1FC48_prev>, f8, 0x8);
};

GT_STRUCT(Object_08B1FC48_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FC48_1, 0xc)
    GT_MEMBER(Ptr<Object_08B1FC48_prev>, prev, 0x4);
    GT_MEMBER(Ptr<Object_08B1FC48_next>, next, 0x8);
};

GT_STRUCT(Object_08B1FC48_next, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FC48_next, 0x8)
    GT_MEMBER(Ptr<Object_08B1FC48_prev>, prev, 0x4);
};

GT_STRUCT(Object_08B1FC48_prev, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FC48_prev, 0xc)
    GT_MEMBER(Ptr<Object_08B1FC48_next>, next, 0x8);
};

GT_STRUCT(Object_08B1FC78_first_link, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FC78_first_link, 0x8)
    GT_MEMBER(Ptr<Object_08B1FC78_first_successor>, next, 0x4);
};

GT_STRUCT(Object_08B1FC78_first_successor, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FC78_first_successor, 0xc)
    GT_MEMBER(Ptr<Object_08B1FC78_second_successor>, prev, 0x8);
};

GT_STRUCT(Object_08B1FC78_second_link, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FC78_second_link, 0xc)
    GT_MEMBER(Ptr<Object_08B1FC78_second_successor>, prev, 0x8);
};

GT_STRUCT(Object_08B1FC78_second_successor, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FC78_second_successor, 0x8)
    GT_MEMBER(Ptr<Object_08B1FC78_first_successor>, next, 0x4);
};

GT_STRUCT(Object_08B1FD24_1, 0x34) {
    GT_STRUCT_BEGIN(Object_08B1FD24_1, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B1FD34, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FD34, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1FD44, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FD44, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1FDB0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FDB0, 0x8)
    GT_MEMBER(Ptr<Object_08B1FDB0_node>, head, 0x4);
};

GT_STRUCT(Object_08B1FDB0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FDB0_node, 0xc)
    GT_MEMBER(Ptr<Object_08B1FDB0_node>, next, 0x8);
};

GT_STRUCT(Object_08B1FE38, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FE38, 0x8)
    GT_MEMBER(Ptr<Object_08B1FE38_result>, f4, 0x4);
};

GT_STRUCT(Object_08B1FE38_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FE38_result, 0xc)
    GT_MEMBER(Ptr<Object_08B1FE38_result>, f8, 0x8);
};

GT_STRUCT(Object_08B1FE78, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1FE78, 0x8)
    GT_MEMBER(Ptr<Object_08B1FE78_result>, head, 0x4);
};

GT_STRUCT(Object_08B1FE78_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1FE78_result, 0xc)
    GT_MEMBER(Ptr<Object_08B1FE78_result>, next, 0x8);
};

GT_STRUCT(Object_08B1FEB8, 0x21c) {
    GT_STRUCT_BEGIN(Object_08B1FEB8, 0x21c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, bits, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, wait, 0x10);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f218, 0x218);
};

}  // namespace gt::game
