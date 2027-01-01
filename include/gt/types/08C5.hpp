// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C501E0_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C501E0_4, 0x8)
    GT_MEMBER(u32, limit, 0x0);
    GT_MEMBER(u32, span, 0x4);
};

GT_STRUCT(Object_08C503AC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C503AC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C503DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C503DC, 0x8)
    GT_MEMBER(u32, entry_point, 0x0);
    GT_MEMBER(Ptr<Object_08B1039C>, f4, 0x4);
};

GT_STRUCT(Object_08C503DC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C503DC_1, 0x8)
    GT_MEMBER(u32, requested, 0x4);
};

GT_STRUCT(Object_08C5060C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C5060C, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B380C4_object>, f4, 0x4);
    GT_MEMBER(Object_08B37C24_1, bit_set, 0x8);
    GT_MEMBER(Ptr<Object_08C5060C>, next, 0x10);
};

GT_STRUCT(Object_08C5060C_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C5060C_table, 0x1c)
    GT_MEMBER(u32, destroy_function, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C5068C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5068C, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B379E0_owner>, owner, 0x4);
    GT_MEMBER(Ptr<Object_08C5068C>, next, 0xc);
};

GT_STRUCT(Object_08C50744, 0x10) {
    GT_STRUCT_BEGIN(Object_08C50744, 0x10)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, length, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C50744_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C50744_1, 0x10)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5086C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5086C_1, 0x10)
    GT_MEMBER(u32, old_text, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, spare_value, 0xc);
};

GT_STRUCT(Object_08C5086C_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5086C_2, 0x10)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C5086C_inserted, 0x20) {
    GT_STRUCT_BEGIN(Object_08C5086C_inserted, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08C50744, f10, 0x10);
};

GT_STRUCT(Object_08C5086C_target, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5086C_target, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C50E40, 0x18) {
    GT_STRUCT_BEGIN(Object_08C50E40, 0x18)
    GT_MEMBER(Ptr<Object_08C50E40_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08C4F48C, block, 0x8);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08C50E40_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C50E40_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C50F00, 0x24) {
    GT_STRUCT_BEGIN(Object_08C50F00, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08C50F00_key, 0x8) {
    GT_STRUCT_BEGIN(Object_08C50F00_key, 0x8)
    GT_MEMBER(Ptr<u8>, key_bytes, 0x0);
    GT_MEMBER(u32, key_length, 0x4);
};

GT_STRUCT(Object_08C50F00_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C50F00_1, 0xc)
    GT_MEMBER(u8, marker, 0x0);
    GT_MEMBER(Object_08C50F00_key, f4, 0x4);
};

GT_STRUCT(Object_08C51058_node_string, 0x8) {
    GT_STRUCT_BEGIN(Object_08C51058_node_string, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, node_length, 0x4);
};

GT_STRUCT(Object_08C51058_node_meta, 0xc) {
    GT_STRUCT_BEGIN(Object_08C51058_node_meta, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_08C51058_node_string, f4, 0x4);
};

GT_STRUCT(Object_08C51058_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08C51058_result, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C51058_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C51058_result>, fC, 0xc);
    GT_MEMBER(Object_08C51058_node_meta, node_meta, 0x10);
    GT_MEMBER(Ptr<Object_08C51058_result_1C>, listener_table, 0x1c);
};

GT_STRUCT(Object_08C51058, 0x24) {
    GT_STRUCT_BEGIN(Object_08C51058, 0x24)
    GT_MEMBER(Object_08C51058_result, header, 0x4);
};

GT_STRUCT(Object_08C51058_key_string, 0x8) {
    GT_STRUCT_BEGIN(Object_08C51058_key_string, 0x8)
    GT_MEMBER(u32, key_text, 0x0);
    GT_MEMBER(u32, key_length, 0x4);
};

GT_STRUCT(Object_08C51058_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C51058_1, 0xc)
    GT_MEMBER(u8, key_flag, 0x0);
    GT_MEMBER(Object_08C51058_key_string, key_string, 0x4);
};

GT_STRUCT(Object_08C51058_result_1C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C51058_result_1C, 0x14)
    GT_MEMBER(Object_08B38E74_vector, f8, 0x8);
};

GT_STRUCT(Object_08C512F4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C512F4_1, 0x18)
    GT_MEMBER(Ptr<Object_08C512F4_1>, next, 0x8);
    GT_MEMBER(Ptr<Object_08C512F4_1>, child, 0xc);
    GT_MEMBER(u32, owned, 0x14);
};

GT_STRUCT(Object_08C51360, 0x24) {
    GT_STRUCT_BEGIN(Object_08C51360, 0x24)
    GT_MEMBER(Object_08B5F174, tree_header, 0x4);
};

GT_STRUCT(Object_08C515B4_theirs, 0x8) {
    GT_STRUCT_BEGIN(Object_08C515B4_theirs, 0x8)
    GT_MEMBER(Ptr<u8>, key_data, 0x0);
    GT_MEMBER(u32, key_length, 0x4);
};

GT_STRUCT(Object_08C51360_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C51360_3, 0x10)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_08C515B4_theirs, string_data, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C515B4_mine, 0x8) {
    GT_STRUCT_BEGIN(Object_08C515B4_mine, 0x8)
    GT_MEMBER(Ptr<u8>, node_data, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C515B4_value, 0xc) {
    GT_STRUCT_BEGIN(Object_08C515B4_value, 0xc)
    GT_MEMBER(Object_08C515B4_mine, mine, 0x4);
};

GT_STRUCT(Object_08C5201C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C5201C_1, 0x1c)
    GT_MEMBER(Ptr<Object_08C5201C_1>, next, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B5F174>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, buffer, 0x14);
    GT_MEMBER(u32, length, 0x18);
};

GT_STRUCT(Object_08C52070_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C52070_1, 0x4)
    GT_MEMBER(Ptr<Object_08C52070_source>, source, 0x0);
};

GT_STRUCT(Object_08C52070_source, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C52070_source, 0x1c)
    GT_MEMBER(Ptr<Object_08C52070_source>, next, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B5F174>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, length, 0x18);
};

GT_STRUCT(Object_08C52288, 0x4) {
    GT_STRUCT_BEGIN(Object_08C52288, 0x4)
    GT_MEMBER(Ptr<Object_08C52288_next>, next, 0x0);
};

GT_STRUCT(Object_08C52288_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08C52288_next, 0x18)
    GT_MEMBER(Ptr<Object_08C52288_next>, next, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C5231C, 0x3d) {
    GT_STRUCT_BEGIN(Object_08C5231C, 0x3d)
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(Object_08C52324, 0x3d) {
    GT_STRUCT_BEGIN(Object_08C52324, 0x3d)
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(Object_08C5232C, 0x3e) {
    GT_STRUCT_BEGIN(Object_08C5232C, 0x3e)
    GT_MEMBER(u8, f3D, 0x3d);
};

GT_STRUCT(Object_08C52334, 0x3e) {
    GT_STRUCT_BEGIN(Object_08C52334, 0x3e)
    GT_MEMBER(u8, f3D, 0x3d);
};

GT_STRUCT(Object_08C524C4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C524C4_1, 0xc)
    GT_MEMBER(u32, word1, 0x0);
    GT_MEMBER(u32, word2, 0x4);
    GT_MEMBER(u32, word3, 0x8);
};

GT_STRUCT(Object_08C524EC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C524EC, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08C53264_index, 0x0) {
    GT_STRUCT_BEGIN(Object_08C53264_index, 0x0)
};

GT_STRUCT(Object_08C5355C_factors, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5355C_factors, 0x8)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08C53ED0, 0x20) {
    GT_STRUCT_BEGIN(Object_08C53ED0, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, direct, 0x10);
    GT_MEMBER(Ptr<Object_08C53ED0>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08C53ED0>, next, 0x1c);
};

GT_STRUCT(Object_08C53F84, 0x28) {
    GT_STRUCT_BEGIN(Object_08C53F84, 0x28)
    GT_MEMBER(Object_08B61664, f24, 0x24);
};

GT_STRUCT(Object_08C53F8C, 0x28) {
    GT_STRUCT_BEGIN(Object_08C53F8C, 0x28)
    GT_MEMBER(Object_08B6166C, f24, 0x24);
};

GT_STRUCT(Object_08C5457C, 0x94) {
    GT_STRUCT_BEGIN(Object_08C5457C, 0x94)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0880D054_2>, read_base, 0x4);
    GT_MEMBER(Ptr<Object_0880D054_2>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0880D054_2>, read_end, 0xc);
    GT_MEMBER(Ptr<Object_0880D054_2>, write_base, 0x10);
    GT_MEMBER(Ptr<Object_0880D054_2>, write_position, 0x14);
    GT_MEMBER(Ptr<Object_0880D054_2>, write_end, 0x18);
    GT_MEMBER(Object_08B5C450, locale, 0x1c);
    GT_MEMBER(Object_08B61528, file_handle, 0x24);
    GT_MEMBER(u32, flags, 0x2c);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer_base, 0x78);
    GT_MEMBER(u32, buffer_size, 0x7c);
    GT_MEMBER(u8, is_buffered, 0x81);
    GT_MEMBER(u8, f82, 0x82);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer_offset, 0x84);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer_end, 0x88);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(Ptr<Object_08C77D1C_filter>, filter, 0x90);
};

GT_STRUCT(Object_08C5465C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C5465C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C54664, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C54664, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C5466C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C5466C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C54674, 0x88) {
    GT_STRUCT_BEGIN(Object_08C54674, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08C546C8, 0x74) {
    GT_STRUCT_BEGIN(Object_08C546C8, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08C546D0, 0x74) {
    GT_STRUCT_BEGIN(Object_08C546D0, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08C54880, 0x76) {
    GT_STRUCT_BEGIN(Object_08C54880, 0x76)
    GT_MEMBER(u8, fill_char, 0x74);
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_08C54BEC, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54BEC, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C54BF8, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54BF8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C54C04, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54C04, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C54C10, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54C10, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C54C20_child, 0x20) {
    GT_STRUCT_BEGIN(Object_08C54C20_child, 0x20)
    GT_MEMBER(Ptr<Object_08C54C20_child_0>, method_table, 0x0);
    GT_MEMBER(Object_08B5C450, locale, 0x1c);
};

GT_STRUCT(Object_08C54C20_child_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C54C20_child_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C54CFC, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C54CFC, 0x7c)
    GT_MEMBER(u32, mask, 0x10);
    GT_MEMBER(u32, state, 0x14);
    GT_MEMBER(u32, stream_buffer, 0x78);
};

GT_STRUCT(Object_08C54D44, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C54D44, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C54D74, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54D74, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C54D80, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54D80, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C54D8C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54D8C, 0x18)
    GT_MEMBER(u32, mask, 0x10);
    GT_MEMBER(u32, state, 0x14);
};

GT_STRUCT(Object_08C54DC0, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54DC0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C54DD4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C54DD4, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C54E74_1, 0x78) {
    GT_STRUCT_BEGIN(Object_08C54E74_1, 0x78)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08B6534C_node>, f18, 0x18);
    GT_MEMBER(u32, count, 0x64);
    GT_MEMBER(Ptr<Object_08C54E74_from>, from, 0x68);
    GT_MEMBER(Object_08B5C450, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_08C54E74_from, 0x8) {
    GT_STRUCT_BEGIN(Object_08C54E74_from, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55090, 0x76) {
    GT_STRUCT_BEGIN(Object_08C55090, 0x76)
    GT_MEMBER(u8, fill_char, 0x74);
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_08C550E4, 0x94) {
    GT_STRUCT_BEGIN(Object_08C550E4, 0x94)
    GT_MEMBER(u32, main_method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, member_method_table, 0x8);
    GT_MEMBER(Object_08B6534C, part, 0xc);
};

GT_STRUCT(Object_08C550E4_first_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C550E4_first_base, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C550E4_layout, 0x14) {
    GT_STRUCT_BEGIN(Object_08C550E4_layout, 0x14)
    GT_MEMBER(u32, first_table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C550E4_second_base, 0xc) {
    GT_STRUCT_BEGIN(Object_08C550E4_second_base, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5518C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5518C, 0xc)
    GT_MEMBER(u32, first_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5518C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C5518C_1, 0x1c)
    GT_MEMBER(u32, first_table, 0x0);
    GT_MEMBER(u32, second_table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, third_table, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C55284_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08C55284_table, 0x14)
    GT_MEMBER(u32, first_base_vtable, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, second_base_vtable, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C553B0, 0x138) {
    GT_STRUCT_BEGIN(Object_08C553B0, 0x138)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, secondary_method_table, 0x8);
    GT_MEMBER(Object_08C7863C, file_buffer, 0xc);
    GT_MEMBER(Object_08C78724, stream_block, 0xb0);
};

GT_STRUCT(Object_08C553B0_place_04, 0x4) {
    GT_STRUCT_BEGIN(Object_08C553B0_place_04, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C553B0_place_0C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C553B0_place_0C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C553B0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08C553B0_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C5541C_a1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5541C_a1, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5541C_a2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5541C_a2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C5541C_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08C5541C_table, 0x14)
    GT_MEMBER(u32, second_link, 0x4);
    GT_MEMBER(u32, second_entry_value, 0x8);
    GT_MEMBER(u32, first_link, 0xc);
    GT_MEMBER(u32, first_entry_value, 0x10);
};

GT_STRUCT(Object_08C55490_layout, 0x14) {
    GT_STRUCT_BEGIN(Object_08C55490_layout, 0x14)
    GT_MEMBER(u32, main_table, 0x4);
    GT_MEMBER(u32, main_value, 0x8);
    GT_MEMBER(u32, member_table, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C55490_main_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55490_main_base, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C55490_member_base, 0xc) {
    GT_STRUCT_BEGIN(Object_08C55490_member_base, 0xc)
    GT_MEMBER(u32, member_value, 0x8);
};

GT_STRUCT(Object_08C55504, 0xc) {
    GT_STRUCT_BEGIN(Object_08C55504, 0xc)
    GT_MEMBER(u32, table0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, table6, 0x8);
};

GT_STRUCT(Object_08C55504_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C55504_1, 0x1c)
    GT_MEMBER(u32, table0, 0x0);
    GT_MEMBER(u32, table1, 0x4);
    GT_MEMBER(u32, table2, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, table5, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C55504_base0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55504_base0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C55504_base1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55504_base1, 0x4)
    GT_MEMBER(u32, table2, 0x0);
};

GT_STRUCT(Object_08C55504_base3, 0xc) {
    GT_STRUCT_BEGIN(Object_08C55504_base3, 0xc)
    GT_MEMBER(u32, method_table, 0x8);
};

GT_STRUCT(Object_08C55560, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55560, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C55594, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55594, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C555D0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C555D0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55634, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55634, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C5564C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5564C, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C5564C_base, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5564C_base, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C55D38, 0x88) {
    GT_STRUCT_BEGIN(Object_08C55D38, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08C55664, 0x90) {
    GT_STRUCT_BEGIN(Object_08C55664, 0x90)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08C55D38, sub, 0x8);
};

GT_STRUCT(Object_08C556D0_object, 0x76) {
    GT_STRUCT_BEGIN(Object_08C556D0_object, 0x76)
    GT_MEMBER(u8, fill_char, 0x74);
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_08C5573C_ios, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5573C_ios, 0x10)
    GT_MEMBER(u32, numeric_base, 0xc);
};

GT_STRUCT(Object_08C55788_base, 0x10) {
    GT_STRUCT_BEGIN(Object_08C55788_base, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C557A8_base, 0x10) {
    GT_STRUCT_BEGIN(Object_08C557A8_base, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C557CC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C557CC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C557CC_stream, 0x4) {
    GT_STRUCT_BEGIN(Object_08C557CC_stream, 0x4)
    GT_MEMBER(Ptr<Object_08C557CC_stream_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C557CC_stream_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08C557CC_stream_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C557CC_sub, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C557CC_sub, 0x7c)
    GT_MEMBER(u32, flags, 0x14);
    GT_MEMBER(Ptr<Object_08C557CC_stream>, stream, 0x78);
};

GT_STRUCT(Object_08C55C24, 0x8) {
    GT_STRUCT_BEGIN(Object_08C55C24, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55C24_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C55C24_1, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55D18, 0x8) {
    GT_STRUCT_BEGIN(Object_08C55D18, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55D18_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C55D18_1, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55DD0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C55DD0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55DD0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C55DD0_1, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C55DD0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55DD0_result, 0x4)
    GT_MEMBER(u32, base_method_table, 0x0);
};

GT_STRUCT(Object_08C55DF0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55DF0_1, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C55DF0_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C55DF0_buffer, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C55DF0_cursor>, cursor, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C55DF0_cursor, 0x1) {
    GT_STRUCT_BEGIN(Object_08C55DF0_cursor, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C55DF0_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08C55DF0_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C55FDC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C55FDC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C561C8_base, 0x70) {
    GT_STRUCT_BEGIN(Object_08C561C8_base, 0x70)
    GT_MEMBER(u32, width, 0x8);
    GT_MEMBER(Object_08B5C450, locale, 0x6c);
};

GT_STRUCT(Object_08C561C8_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C561C8_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08C561C8_buffer_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08C561C8_next>, position, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C561C8_buffer_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C561C8_buffer_0, 0x2c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C561C8_ctype, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C561C8_ctype, 0x1c)
    GT_MEMBER(u32, method_table, 0x18);
};

GT_STRUCT(Object_08C561C8_next, 0x1) {
    GT_STRUCT_BEGIN(Object_08C561C8_next, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C561C8_target, 0x18) {
    GT_STRUCT_BEGIN(Object_08C561C8_target, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C564B0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C564B0, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C564B0_base, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C564B0_base, 0x7c)
    GT_MEMBER(Ptr<Object_08C564B0_buffer>, f78, 0x78);
};

GT_STRUCT(Object_08C564B0_base2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C564B0_base2, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C564B0_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C564B0_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08C564B0_buffer_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08C564B0_position>, position, 0x8);
    GT_MEMBER(u32, limit, 0xc);
};

GT_STRUCT(Object_08C564B0_buffer_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C564B0_buffer_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C564B0_position, 0x1) {
    GT_STRUCT_BEGIN(Object_08C564B0_position, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08C565F4_base, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C565F4_base, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C565F4_state_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C565F4_state_base, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C566EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C566EC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C566EC_buffer, 0xc) {
    GT_STRUCT_BEGIN(Object_08C566EC_buffer, 0xc)
    GT_MEMBER(u32, start, 0x4);
    GT_MEMBER(u32, position, 0x8);
};

GT_STRUCT(Object_08C566EC_state, 0x18) {
    GT_STRUCT_BEGIN(Object_08C566EC_state, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C56804, 0x8) {
    GT_STRUCT_BEGIN(Object_08C56804, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C56804_mark, 0x18) {
    GT_STRUCT_BEGIN(Object_08C56804_mark, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C56804_stream, 0xc) {
    GT_STRUCT_BEGIN(Object_08C56804_stream, 0xc)
    GT_MEMBER(Ptr<Object_08C56804_stream_0>, method_table, 0x0);
    GT_MEMBER(u32, position, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08C56804_stream_0, 0x30) {
    GT_STRUCT_BEGIN(Object_08C56804_stream_0, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08C5693C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5693C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5693C_base, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C5693C_base, 0x7c)
    GT_MEMBER(Ptr<Object_08C5693C_source>, source, 0x78);
};

GT_STRUCT(Object_08C5693C_block, 0x18) {
    GT_STRUCT_BEGIN(Object_08C5693C_block, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C5693C_now, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C5693C_now, 0x7c)
    GT_MEMBER(Ptr<Object_08C5693C_stream>, stream, 0x78);
};

GT_STRUCT(Object_08C5693C_smaller, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5693C_smaller, 0x4)
    GT_MEMBER(u32, amount, 0x0);
};

GT_STRUCT(Object_08C5693C_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5693C_source, 0x10)
    GT_MEMBER(Ptr<Object_08C5693C_source_0>, f0, 0x0);
    GT_MEMBER(u32, position, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C5693C_source_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08C5693C_source_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C5693C_stream, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5693C_stream, 0x4)
    GT_MEMBER(Ptr<Object_08C5693C_stream_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C5693C_stream_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C5693C_stream_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C56A90, 0x8) {
    GT_STRUCT_BEGIN(Object_08C56A90, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C56A90_adjusted, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C56A90_adjusted, 0x7c)
    GT_MEMBER(Ptr<Object_08C56A90_object>, f78, 0x78);
};

GT_STRUCT(Object_08C56A90_again, 0x18) {
    GT_STRUCT_BEGIN(Object_08C56A90_again, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C56A90_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C56A90_object, 0x4)
    GT_MEMBER(Ptr<Object_08C56A90_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C56A90_object_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C56A90_object_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C56B9C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C56B9C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C56B9C_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C56B9C_buffer, 0x10)
    GT_MEMBER(Ptr<u8>, position, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C56B9C_state, 0x18) {
    GT_STRUCT_BEGIN(Object_08C56B9C_state, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C56CB4_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C56CB4_base, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C56CB4_current, 0x1) {
    GT_STRUCT_BEGIN(Object_08C56CB4_current, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C56CB4_stream, 0x10) {
    GT_STRUCT_BEGIN(Object_08C56CB4_stream, 0x10)
    GT_MEMBER(Ptr<Object_08C56CB4_stream_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08C56CB4_current>, current, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C56CB4_stream_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C56CB4_stream_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C56DDC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C56DDC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C56DDC_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C56DDC_1, 0x1c)
    GT_MEMBER(Ptr<Object_08C56DDC_current>, current, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08C56DDC_at_, 0x1) {
    GT_STRUCT_BEGIN(Object_08C56DDC_at_, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08C56DDC_current, 0x1) {
    GT_STRUCT_BEGIN(Object_08C56DDC_current, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C56DDC_reader, 0x10) {
    GT_STRUCT_BEGIN(Object_08C56DDC_reader, 0x10)
    GT_MEMBER(Ptr<Object_08C56DDC_at_>, position, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C56DDC_sub, 0x18) {
    GT_STRUCT_BEGIN(Object_08C56DDC_sub, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C56DDC_sub_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C56DDC_sub_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C56DDC_sub_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_08C56DDC_sub_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C57080, 0x8) {
    GT_STRUCT_BEGIN(Object_08C57080, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C57080_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C57080_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08C57080_buffer_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C57080_buffer_8>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C57080_buffer_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C57080_buffer_0, 0x2c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C57080_buffer_8, 0x1) {
    GT_STRUCT_BEGIN(Object_08C57080_buffer_8, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C57080_derived, 0x18) {
    GT_STRUCT_BEGIN(Object_08C57080_derived, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C57324, 0x8) {
    GT_STRUCT_BEGIN(Object_08C57324, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C57324_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C57324_base, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C57324_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C57324_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08C57324_position>, position, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C57324_position, 0x1) {
    GT_STRUCT_BEGIN(Object_08C57324_position, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08C57470, 0x8) {
    GT_STRUCT_BEGIN(Object_08C57470, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C57470_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C57470_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08C57470_position>, f8, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C57470_position, 0x1) {
    GT_STRUCT_BEGIN(Object_08C57470_position, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C57470_state, 0x18) {
    GT_STRUCT_BEGIN(Object_08C57470_state, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C575B8_base, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C575B8_base, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C575B8_state_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C575B8_state_base, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C57A68, 0x4) {
    GT_STRUCT_BEGIN(Object_08C57A68, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C57A68_adjusted, 0x18) {
    GT_STRUCT_BEGIN(Object_08C57A68_adjusted, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C57A68_adjusted_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C57A68_adjusted_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C57A68_base, 0x88) {
    GT_STRUCT_BEGIN(Object_08C57A68_base, 0x88)
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(Ptr<Object_08C57A68_object>, f84, 0x84);
};

GT_STRUCT(Object_08C57A68_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C57A68_object, 0x4)
    GT_MEMBER(Ptr<Object_08C57A68_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C57A68_object_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08C57A68_object_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C57A68_state, 0x18) {
    GT_STRUCT_BEGIN(Object_08C57A68_state, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C58450, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58450, 0x4)
    GT_MEMBER(u32, stream_table, 0x0);
};

GT_STRUCT(Object_08C58450_base, 0x88) {
    GT_STRUCT_BEGIN(Object_08C58450_base, 0x88)
    GT_MEMBER(u32, buffer, 0x78);
    GT_MEMBER(Ptr<Object_08C58450_parser>, parser, 0x84);
};

GT_STRUCT(Object_08C58450_ios, 0x18) {
    GT_STRUCT_BEGIN(Object_08C58450_ios, 0x18)
    GT_MEMBER(u32, rethrow_flag, 0x10);
    GT_MEMBER(u32, bad_flag, 0x14);
};

GT_STRUCT(Object_08C58450_parser, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58450_parser, 0x4)
    GT_MEMBER(Ptr<Object_08C58450_parser_table>, f0, 0x0);
};

GT_STRUCT(Object_08C58450_parser_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C58450_parser_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08C58450_state_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C58450_state_base, 0x18)
    GT_MEMBER(u32, error_flags, 0x14);
};

GT_STRUCT(Object_08C58700_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C58700_base, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C58700_classes, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C58700_classes, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C58700_position, 0x1) {
    GT_STRUCT_BEGIN(Object_08C58700_position, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C58700_reader, 0x10) {
    GT_STRUCT_BEGIN(Object_08C58700_reader, 0x10)
    GT_MEMBER(Ptr<Object_08C58700_position>, position, 0x8);
    GT_MEMBER(u32, end_position, 0xc);
};

GT_STRUCT(Object_08C58904, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58904, 0x4)
    GT_MEMBER(Ptr<Object_08C58904_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C58904_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58904_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08C58928, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58928, 0x4)
    GT_MEMBER(Ptr<Object_08C58928_table>, f0, 0x0);
};

GT_STRUCT(Object_08C58928_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C58928_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08C5894C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5894C_1, 0x4)
    GT_MEMBER(Ptr<Object_08C5894C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C5894C_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08C5894C_table, 0x14)
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_08C5897C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5897C_1, 0x4)
    GT_MEMBER(Ptr<Object_08C5897C_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5897C_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08C5897C_table, 0x18)
    GT_MEMBER(u32, method, 0x14);
};

GT_STRUCT(Object_08C589AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C589AC_1, 0x4)
    GT_MEMBER(Ptr<Object_08C589AC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C589AC_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C589AC_table, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_08C589DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C589DC_1, 0x4)
    GT_MEMBER(Ptr<Object_08C589DC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C589DC_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08C589DC_table, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08C58A0C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58A0C, 0x4)
    GT_MEMBER(Ptr<Object_08C58A0C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C58A0C_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08C58A0C_vtable, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C58A20, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58A20, 0x4)
    GT_MEMBER(Ptr<Object_08C58A20_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C58A20_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08C58A20_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C58A90, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58A90, 0x4)
    GT_MEMBER(Ptr<Object_08C58A90_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C58A90_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C58A90_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C58B00, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58B00, 0xc)
    GT_MEMBER(Ptr<Object_08C58B00_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C58B00_owner, 0x12) {
    GT_STRUCT_BEGIN(Object_08C58B00_owner, 0x12)
    GT_MEMBER(s8, decimal_point, 0x11);
};

GT_STRUCT(Object_08C58B0C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58B0C, 0xc)
    GT_MEMBER(Ptr<Object_08C58B0C_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C58B0C_owner, 0x13) {
    GT_STRUCT_BEGIN(Object_08C58B0C_owner, 0x13)
    GT_MEMBER(s8, thousands_sep, 0x12);
};

GT_STRUCT(Object_08C58B18, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58B18, 0xc)
    GT_MEMBER(Ptr<Object_08C58B18_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C58B18_owner, 0x30) {
    GT_STRUCT_BEGIN(Object_08C58B18_owner, 0x30)
    GT_MEMBER(u32, frac_digits, 0x2c);
};

GT_STRUCT(Object_08C58B24, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58B24, 0xc)
    GT_MEMBER(Ptr<Object_08C58B24_inner>, inner, 0x8);
};

GT_STRUCT(Object_08C58B24_inner, 0x34) {
    GT_STRUCT_BEGIN(Object_08C58B24_inner, 0x34)
    GT_MEMBER(u32, pos_format, 0x30);
};

GT_STRUCT(Object_08C58B60, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58B60, 0xc)
    GT_MEMBER(Ptr<Object_08C58B60_inner>, inner, 0x8);
};

GT_STRUCT(Object_08C58B60_inner, 0x38) {
    GT_STRUCT_BEGIN(Object_08C58B60_inner, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08C58B9C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58B9C, 0x4)
    GT_MEMBER(Ptr<Object_08C58B9C_table>, f0, 0x0);
};

GT_STRUCT(Object_08C58B9C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58B9C_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08C58BC0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58BC0, 0x4)
    GT_MEMBER(Ptr<Object_08C58BC0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C58BC0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C58BC0_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08C58BE4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58BE4_1, 0x4)
    GT_MEMBER(Ptr<Object_08C58BE4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C58BE4_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08C58BE4_table, 0x14)
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_08C58C14_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58C14_1, 0x4)
    GT_MEMBER(Ptr<Object_08C58C14_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C58C14_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08C58C14_table, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C58C44_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58C44_1, 0x4)
    GT_MEMBER(Ptr<Object_08C58C44_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C58C44_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C58C44_table, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_08C58C74_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58C74_1, 0x4)
    GT_MEMBER(Ptr<Object_08C58C74_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C58C74_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08C58C74_table, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08C58CA4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58CA4, 0x4)
    GT_MEMBER(Ptr<Object_08C58CA4_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08C58CA4_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08C58CA4_vtable, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C58CB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58CB8, 0x4)
    GT_MEMBER(Ptr<Object_08C58CB8_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C58CB8_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08C58CB8_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C58D28, 0x4) {
    GT_STRUCT_BEGIN(Object_08C58D28, 0x4)
    GT_MEMBER(Ptr<Object_08C58D28_0>, f0, 0x0);
};

GT_STRUCT(Object_08C58D28_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C58D28_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C58D98, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58D98, 0xc)
    GT_MEMBER(Ptr<Object_08C58D98_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C58D98_owner, 0x12) {
    GT_STRUCT_BEGIN(Object_08C58D98_owner, 0x12)
    GT_MEMBER(s8, f11, 0x11);
};

GT_STRUCT(Object_08C58DA4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58DA4, 0xc)
    GT_MEMBER(Ptr<Object_08C58DA4_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C58DA4_owner, 0x13) {
    GT_STRUCT_BEGIN(Object_08C58DA4_owner, 0x13)
    GT_MEMBER(s8, thousands_sep, 0x12);
};

GT_STRUCT(Object_08C58DB0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58DB0, 0xc)
    GT_MEMBER(Ptr<Object_08C58DB0_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C58DB0_owner, 0x30) {
    GT_STRUCT_BEGIN(Object_08C58DB0_owner, 0x30)
    GT_MEMBER(u32, frac_digits, 0x2c);
};

GT_STRUCT(Object_08C58DBC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58DBC, 0xc)
    GT_MEMBER(Ptr<Object_08C58DBC_inner>, inner, 0x8);
};

GT_STRUCT(Object_08C58DBC_inner, 0x34) {
    GT_STRUCT_BEGIN(Object_08C58DBC_inner, 0x34)
    GT_MEMBER(u32, pos_format, 0x30);
};

GT_STRUCT(Object_08C58DF8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C58DF8, 0xc)
    GT_MEMBER(Ptr<Object_08C58DF8_inner>, f8, 0x8);
};

GT_STRUCT(Object_08C58DF8_inner, 0x38) {
    GT_STRUCT_BEGIN(Object_08C58DF8_inner, 0x38)
    GT_MEMBER(u32, neg_format, 0x34);
};

GT_STRUCT(Object_08C58EBC, 0x44) {
    GT_STRUCT_BEGIN(Object_08C58EBC, 0x44)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(Object_0880D054_2, f38, 0x38);
    GT_MEMBER(u8, f43, 0x43);
};

GT_STRUCT(Object_08C5905C, 0x44) {
    GT_STRUCT_BEGIN(Object_08C5905C, 0x44)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u8[11], f38, 0x38);
    GT_MEMBER(u8, f43, 0x43);
};

GT_STRUCT(Object_08C5921C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5921C, 0x4)
    GT_MEMBER(Ptr<Object_08C5921C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C5921C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5921C_1, 0x8)
    GT_MEMBER(u32, low_part, 0x0);
    GT_MEMBER(u32, high_part, 0x4);
};

GT_STRUCT(Object_08C5921C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5921C_2, 0x8)
    GT_MEMBER(u32, low_part, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5921C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5921C_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08C59278, 0x4) {
    GT_STRUCT_BEGIN(Object_08C59278, 0x4)
    GT_MEMBER(Ptr<Object_08C59278_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C59278_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59278_1, 0x8)
    GT_MEMBER(u32, low_part, 0x0);
    GT_MEMBER(u32, high_part, 0x4);
};

GT_STRUCT(Object_08C59278_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59278_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high_part, 0x4);
};

GT_STRUCT(Object_08C59278_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C59278_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08C592D4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C592D4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C593D8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C593D8, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5942C_head_end, 0x2) {
    GT_STRUCT_BEGIN(Object_08C5942C_head_end, 0x2)
    GT_MEMBER(u8, separator, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08C594CC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C594CC, 0x4)
    GT_MEMBER(Ptr<Object_08C594CC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C594CC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C594CC_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C594F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C594F0, 0x4)
    GT_MEMBER(Ptr<Object_08C594F0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C594F0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C594F0_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08C59514_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C59514_1, 0x4)
    GT_MEMBER(Ptr<Object_08C59514_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C59514_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08C59514_table, 0x14)
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_08C59544_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C59544_1, 0x4)
    GT_MEMBER(Ptr<Object_08C59544_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C59544_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08C59544_table, 0x18)
    GT_MEMBER(u32, method, 0x14);
};

GT_STRUCT(Object_08C59574_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C59574_1, 0x4)
    GT_MEMBER(Ptr<Object_08C59574_table>, f0, 0x0);
};

GT_STRUCT(Object_08C59574_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C59574_table, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_08C595A4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C595A4, 0xc)
    GT_MEMBER(Ptr<Object_08C595A4_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C595A4_owner, 0x25) {
    GT_STRUCT_BEGIN(Object_08C595A4_owner, 0x25)
    GT_MEMBER(s8, f24, 0x24);
};

GT_STRUCT(Object_08C595B0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C595B0, 0xc)
    GT_MEMBER(Ptr<Object_08C595B0_owner>, owner, 0x8);
};

GT_STRUCT(Object_08C595B0_owner, 0x26) {
    GT_STRUCT_BEGIN(Object_08C595B0_owner, 0x26)
    GT_MEMBER(s8, thousands_sep, 0x25);
};

GT_STRUCT(Object_08C595BC, 0x68) {
    GT_STRUCT_BEGIN(Object_08C595BC, 0x68)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8[36], f26, 0x26);
    GT_MEMBER(u8[26], f4A, 0x4a);
    GT_MEMBER(u8, owns_buffers, 0x64);
};

GT_STRUCT(Object_08C59B3C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59B3C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C59BE8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C59BE8, 0x4)
    GT_MEMBER(Ptr<Object_08C59BE8_table>, f0, 0x0);
};

GT_STRUCT(Object_08C59BE8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59BE8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C59BE8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C59BE8_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08C59DE0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C59DE0, 0x4)
    GT_MEMBER(Ptr<Object_08C59DE0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08C59DE0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59DE0_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, tag, 0x4);
};

GT_STRUCT(Object_08C59DE0_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08C59DE0_table, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08C59E34_7, 0x4) {
    GT_STRUCT_BEGIN(Object_08C59E34_7, 0x4)
    GT_MEMBER(u32, source_length, 0x0);
};

GT_STRUCT(Object_08C59E90, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59E90, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C59EE4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C59EE4, 0xc)
    GT_MEMBER(Ptr<Object_08C59EE4_source>, f8, 0x8);
};

GT_STRUCT(Object_08C59EE4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59EE4_1, 0x8)
    GT_MEMBER(u32, answer, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C59EE4_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08C59EE4_source, 0x10)
    GT_MEMBER(u32, answer, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C59EFC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C59EFC, 0xc)
    GT_MEMBER(Ptr<Object_08C59EFC_obj>, f8, 0x8);
};

GT_STRUCT(Object_08C59EFC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59EFC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C59EFC_obj, 0x18) {
    GT_STRUCT_BEGIN(Object_08C59EFC_obj, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C59F14, 0xc) {
    GT_STRUCT_BEGIN(Object_08C59F14, 0xc)
    GT_MEMBER(Ptr<Object_08C59F14_obj>, f8, 0x8);
};

GT_STRUCT(Object_08C59F14_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59F14_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C59F14_obj, 0x20) {
    GT_STRUCT_BEGIN(Object_08C59F14_obj, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C59F34, 0xc) {
    GT_STRUCT_BEGIN(Object_08C59F34, 0xc)
    GT_MEMBER(Ptr<Object_08C59F34_obj>, f8, 0x8);
};

GT_STRUCT(Object_08C59F34_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C59F34_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C59F34_obj, 0x28) {
    GT_STRUCT_BEGIN(Object_08C59F34_obj, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C59F4C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C59F4C, 0xc)
    GT_MEMBER(Ptr<Object_08C59F4C_source>, source, 0x8);
};

GT_STRUCT(Object_08C59F4C_source, 0x48) {
    GT_STRUCT_BEGIN(Object_08C59F4C_source, 0x48)
    GT_MEMBER(u32[7], f2C, 0x2c);
};

GT_STRUCT(Object_08C59F8C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C59F8C, 0xc)
    GT_MEMBER(Ptr<Object_08C59F8C_source>, source, 0x8);
};

GT_STRUCT(Object_08C59F8C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C59F8C_1, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C59F8C_source, 0x64) {
    GT_STRUCT_BEGIN(Object_08C59F8C_source, 0x64)
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08C59FCC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C59FCC, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5A034, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A034, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5A260, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C5A260, 0xc8)
    GT_MEMBER(Ptr<Object_08C5A260_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_08C5A260_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5A260_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5A2B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A2B4, 0x4)
    GT_MEMBER(Ptr<Object_08C5A2B4_table>, table, 0x0);
};

GT_STRUCT(Object_08C5A2B4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5A2B4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, tag, 0x4);
};

GT_STRUCT(Object_08C5A2B4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A2B4_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5A310, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5A310, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5A364, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A364, 0x4)
    GT_MEMBER(Ptr<Object_08C5A364_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_08C5A364_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A364_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08C5A530, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5A530, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5A58C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A58C, 0x4)
    GT_MEMBER(Ptr<Object_08C5A58C_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_08C5A58C_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A58C_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08C5A5A0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A5A0, 0x4)
    GT_MEMBER(Ptr<Object_08C5A5A0_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_08C5A5A0_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A5A0_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08C5A5B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A5B4_1, 0x4)
    GT_MEMBER(Ptr<Object_08C5A5B4_table>, table, 0x0);
};

GT_STRUCT(Object_08C5A5B4_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5A5B4_table, 0x10)
    GT_MEMBER(u32, target, 0xc);
};

GT_STRUCT(Object_08C5A5E4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A5E4, 0x4)
    GT_MEMBER(Ptr<Object_08C5A5E4_table>, table, 0x0);
};

GT_STRUCT(Object_08C5A5E4_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08C5A5E4_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C5A5F4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A5F4, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, member, 0x8);
};

GT_STRUCT(Object_08C5A708, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A708, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5A7B0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A7B0, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5A97C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A97C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5A9DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A9DC, 0x4)
    GT_MEMBER(Ptr<Object_08C5A9DC_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_08C5A9DC_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5A9DC_vtable, 0xc)
    GT_MEMBER(u32, function, 0x8);
};

GT_STRUCT(Object_08C5A9F0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5A9F0_1, 0x4)
    GT_MEMBER(Ptr<Object_08C5A9F0_table>, table, 0x0);
};

GT_STRUCT(Object_08C5A9F0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5A9F0_table, 0x10)
    GT_MEMBER(u32, target, 0xc);
};

GT_STRUCT(Object_08C5AA20, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AA20, 0x4)
    GT_MEMBER(Ptr<Object_08C5AA20_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_08C5AA20_vtable, 0x14) {
    GT_STRUCT_BEGIN(Object_08C5AA20_vtable, 0x14)
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_08C5AB68, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AB68, 0x4)
    GT_MEMBER(Ptr<Object_08C5AB68_table>, table, 0x0);
};

GT_STRUCT(Object_08C5AB68_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AB68_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5ABC4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5ABC4, 0x4)
    GT_MEMBER(Ptr<Object_08C5ABC4_table>, table, 0x0);
};

GT_STRUCT(Object_08C5ABC4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5ABC4_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AC20, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AC20, 0x4)
    GT_MEMBER(Ptr<Object_08C5AC20_table>, table, 0x0);
};

GT_STRUCT(Object_08C5AC20_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AC20_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AC7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AC7C, 0x4)
    GT_MEMBER(Ptr<Object_08C5AC7C_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5AC7C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AC7C_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5ACD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5ACD8, 0x4)
    GT_MEMBER(Ptr<Object_08C5ACD8_table>, table, 0x0);
};

GT_STRUCT(Object_08C5ACD8_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5ACD8_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AD34, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AD34, 0x4)
    GT_MEMBER(Ptr<Object_08C5AD34_table>, table, 0x0);
};

GT_STRUCT(Object_08C5AD34_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AD34_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AD90, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AD90, 0x4)
    GT_MEMBER(Ptr<Object_08C5AD90_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5AD90_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AD90_table, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5ADEC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5ADEC, 0x4)
    GT_MEMBER(Ptr<Object_08C5ADEC_table>, table, 0x0);
};

GT_STRUCT(Object_08C5ADEC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5ADEC_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AE48, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AE48, 0x4)
    GT_MEMBER(Ptr<Object_08C5AE48_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5AE48_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AE48_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AEA4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AEA4, 0x4)
    GT_MEMBER(Ptr<Object_08C5AEA4_table>, table, 0x0);
};

GT_STRUCT(Object_08C5AEA4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AEA4_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AF00, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AF00, 0x4)
    GT_MEMBER(Ptr<Object_08C5AF00_table>, table, 0x0);
};

GT_STRUCT(Object_08C5AF00_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AF00_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5AF5C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AF5C, 0x4)
    GT_MEMBER(Ptr<Object_08C5AF5C_table>, table, 0x0);
};

GT_STRUCT(Object_08C5AF5C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AF5C_table, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5AFB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5AFB8, 0x4)
    GT_MEMBER(Ptr<Object_08C5AFB8_table>, table, 0x0);
};

GT_STRUCT(Object_08C5AFB8_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5AFB8_table, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B014, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B014, 0x4)
    GT_MEMBER(Ptr<Object_08C5B014_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5B014_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B014_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B09C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B09C, 0x4)
    GT_MEMBER(Ptr<Object_08C5B09C_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5B09C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B09C_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B124, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B124, 0x4)
    GT_MEMBER(Ptr<Object_08C5B124_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5B124_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B124_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B1AC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B1AC, 0x4)
    GT_MEMBER(Ptr<Object_08C5B1AC_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B1AC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B1AC_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B234, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B234, 0x4)
    GT_MEMBER(Ptr<Object_08C5B234_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B234_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B234_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5B2BC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B2BC, 0x4)
    GT_MEMBER(Ptr<Object_08C5B2BC_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B2BC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B2BC_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B344, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B344, 0x4)
    GT_MEMBER(Ptr<Object_08C5B344_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B344_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B344_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5B3CC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B3CC, 0x4)
    GT_MEMBER(Ptr<Object_08C5B3CC_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5B3CC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B3CC_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B454, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B454, 0x4)
    GT_MEMBER(Ptr<Object_08C5B454_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B454_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B454_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B4DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B4DC, 0x4)
    GT_MEMBER(Ptr<Object_08C5B4DC_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B4DC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B4DC_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B564, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B564, 0x4)
    GT_MEMBER(Ptr<Object_08C5B564_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B564_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B564_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B5EC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B5EC, 0x4)
    GT_MEMBER(Ptr<Object_08C5B5EC_table>, table, 0x0);
};

GT_STRUCT(Object_08C5B5EC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B5EC_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B674, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B674, 0x4)
    GT_MEMBER(Ptr<Object_08C5B674_table>, f0, 0x0);
};

GT_STRUCT(Object_08C5B674_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5B674_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5B784_2, 0x5) {
    GT_STRUCT_BEGIN(Object_08C5B784_2, 0x5)
    GT_MEMBER(u8[1], digit_characters, 0x4);
};

GT_STRUCT(Object_08C5B99C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B99C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C5B9A4_7, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5B9A4_7, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C5BA40_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5BA40_1, 0x8)
    GT_MEMBER(u32, first_stream, 0x0);
    GT_MEMBER(u8, failed, 0x4);
};

GT_STRUCT(Object_08C5BA40_2, 0x70) {
    GT_STRUCT_BEGIN(Object_08C5BA40_2, 0x70)
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
};

GT_STRUCT(Object_08C5BA40_position, 0x1) {
    GT_STRUCT_BEGIN(Object_08C5BA40_position, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08C5BA40_stream, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C5BA40_stream, 0x1c)
    GT_MEMBER(Ptr<Object_08C5BA40_position>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C5BCD4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5BCD4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5BD28, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5BD28, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5BD6C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5BD6C_1, 0x8)
    GT_MEMBER(Ptr<Object_08C5BD6C_stream>, stream, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5BD6C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5BD6C_2, 0x8)
    GT_MEMBER(u32, stream, 0x0);
    GT_MEMBER(u32, held, 0x4);
};

GT_STRUCT(Object_08C5BD6C_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C5BD6C_3, 0x70)
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
};

GT_STRUCT(Object_08C5BD6C_stream, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5BD6C_stream, 0x10)
    GT_MEMBER(u32, position, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C5C160_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5C160_1, 0x8)
    GT_MEMBER(Ptr<Object_08C5C160_buffer>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C5C160_cached>, f4, 0x4);
};

GT_STRUCT(Object_08C5C160_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5C160_2, 0x8)
    GT_MEMBER(Ptr<Object_08C5C160_cached>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5C160_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08C5C160_4, 0x0)
};

GT_STRUCT(Object_08C5C160_7, 0x70) {
    GT_STRUCT_BEGIN(Object_08C5C160_7, 0x70)
    GT_MEMBER(Object_08B64C80, f6C, 0x6c);
};

GT_STRUCT(Object_08C5C160_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5C160_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08C5C160_next_v2>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C5C160_cached, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5C160_cached, 0x10)
    GT_MEMBER(Ptr<u8>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C5C160_entry, 0x11e) {
    GT_STRUCT_BEGIN(Object_08C5C160_entry, 0x11e)
    GT_MEMBER(s8, f11D, 0x11d);
};

GT_STRUCT(Object_08C5C160_next_v2, 0x1) {
    GT_STRUCT_BEGIN(Object_08C5C160_next_v2, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C5C4B4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_1, 0x8)
    GT_MEMBER(Ptr<Object_08C5C4B4_buffer>, f0, 0x0);
    GT_MEMBER(u32, cached, 0x4);
};

GT_STRUCT(Object_08C5C4B4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_2, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C5C4B4_6, 0x70) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_6, 0x70)
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
};

GT_STRUCT(Object_08C5C4B4_6_6C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_6_6C, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5C4B4_7, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_7, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C5C4B4_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_buffer, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C5C4B4_final_candidates, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_final_candidates, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C5C4B4_position, 0x0) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_position, 0x0)
};

GT_STRUCT(Object_08C5C4B4_result_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5C4B4_result_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C5CC70, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5CC70, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5CD5C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5CD5C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5CE48, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5CE48, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5F1C8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5F1C8_1, 0x8)
    GT_MEMBER(u32, sink, 0x0);
    GT_MEMBER(u8, failed, 0x4);
};

GT_STRUCT(Object_08C5F1C8_2, 0x70) {
    GT_STRUCT_BEGIN(Object_08C5F1C8_2, 0x70)
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
};

GT_STRUCT(Object_08C5F1C8_container, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5F1C8_container, 0xc)
    GT_MEMBER(Ptr<u32>, items, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C5F1C8_facet, 0x44) {
    GT_STRUCT_BEGIN(Object_08C5F1C8_facet, 0x44)
    GT_MEMBER(s8, f1C, 0x1c);
    GT_MEMBER(u8, f42, 0x42);
};

GT_STRUCT(Object_08C5F1C8_identity, 0x10) {
    GT_STRUCT_BEGIN(Object_08C5F1C8_identity, 0x10)
    GT_MEMBER(Object_08838DA8_1, f0, 0x0);
};

GT_STRUCT(Object_08C5F1C8_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C5F1C8_table, 0x1c)
    GT_MEMBER(u32, callback, 0x18);
};

GT_STRUCT(Object_08C5F3E4_facet, 0x96) {
    GT_STRUCT_BEGIN(Object_08C5F3E4_facet, 0x96)
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(s8, plus_character, 0x48);
    GT_MEMBER(s8, minus_character, 0x4a);
    GT_MEMBER(s8, f4D, 0x4d);
    GT_MEMBER(s8, upper_character, 0x75);
    GT_MEMBER(s8, lower_character, 0x95);
};

GT_STRUCT(Object_08C5F858_6, 0x4) {
    GT_STRUCT_BEGIN(Object_08C5F858_6, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08C5F8A8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5F8A8, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C5FBAC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5FBAC_1, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u32, cached, 0x4);
};

GT_STRUCT(Object_08C5FBAC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C5FBAC_2, 0x8)
    GT_MEMBER(u32, last_buffer, 0x0);
    GT_MEMBER(u32, last_cached, 0x4);
};

GT_STRUCT(Object_08C5FBAC_3, 0x70) {
    GT_STRUCT_BEGIN(Object_08C5FBAC_3, 0x70)
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
};

GT_STRUCT(Object_08C5FBAC_locale, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5FBAC_locale, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

}  // namespace gt::game
