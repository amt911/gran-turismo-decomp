// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B50424, 0x40) {
    GT_STRUCT_BEGIN(Object_08B50424, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_08B504B4, 0x24) {
    GT_STRUCT_BEGIN(Object_08B504B4, 0x24)
    GT_MEMBER(float, first_element, 0x0);
    GT_MEMBER(float, second_element, 0x4);
    GT_MEMBER(float, third_element, 0x8);
    GT_MEMBER(float, fourth_element, 0xc);
    GT_MEMBER(float, fifth_element, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, seventh_element, 0x18);
    GT_MEMBER(float, eighth_element, 0x1c);
    GT_MEMBER(float, ninth_element, 0x20);
};

GT_STRUCT(Object_08B50710, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B50710, 0x3c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_08B507D8, 0x24) {
    GT_STRUCT_BEGIN(Object_08B507D8, 0x24)
    GT_MEMBER(float, first_element, 0x0);
    GT_MEMBER(float, second_element, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fourth_element, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, sixth_element, 0x14);
    GT_MEMBER(float, seventh_element, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, ninth_element, 0x20);
};

GT_STRUCT(Object_08B50938, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B50938, 0x2c)
    GT_MEMBER(float, row0_col0, 0x0);
    GT_MEMBER(float, row1_col0, 0x10);
    GT_MEMBER(float, row1_col1, 0x14);
    GT_MEMBER(float, row1_col2, 0x18);
    GT_MEMBER(float, row2_col0, 0x20);
    GT_MEMBER(float, row2_col1, 0x24);
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08B50978_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B50978_2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, second_rhs, 0x4);
};

GT_STRUCT(Object_08B509A4, 0x24) {
    GT_STRUCT_BEGIN(Object_08B509A4, 0x24)
    GT_MEMBER(float, row0_col0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, row0_col2, 0x8);
    GT_MEMBER(float, row1_col0, 0xc);
    GT_MEMBER(float, row1_col1, 0x10);
    GT_MEMBER(float, row1_col2, 0x14);
    GT_MEMBER(float, row2_col2, 0x20);
};

GT_STRUCT(Object_08B509AC, 0x24) {
    GT_STRUCT_BEGIN(Object_08B509AC, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, row1_col0, 0xc);
    GT_MEMBER(float, row1_col1, 0x10);
    GT_MEMBER(float, row1_col2, 0x14);
    GT_MEMBER(float, row2_col0, 0x18);
    GT_MEMBER(float, row2_col1, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08B509B4, 0x24) {
    GT_STRUCT_BEGIN(Object_08B509B4, 0x24)
    GT_MEMBER(float, row0_col0, 0x0);
    GT_MEMBER(float, row0_col1, 0x4);
    GT_MEMBER(float, row0_col2, 0x8);
    GT_MEMBER(float, row1_col1, 0x10);
    GT_MEMBER(float, row2_col0, 0x18);
    GT_MEMBER(float, row2_col1, 0x1c);
    GT_MEMBER(float, row2_col2, 0x20);
};

GT_STRUCT(Object_08B509BC, 0x24) {
    GT_STRUCT_BEGIN(Object_08B509BC, 0x24)
    GT_MEMBER(float, row0_col0, 0x0);
    GT_MEMBER(float, row1_col0, 0xc);
    GT_MEMBER(float, row1_col1, 0x10);
    GT_MEMBER(float, row1_col2, 0x14);
    GT_MEMBER(float, row2_col0, 0x18);
    GT_MEMBER(float, row2_col1, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08B509D4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B509D4, 0x2c)
    GT_MEMBER(float, row0_col0, 0x0);
    GT_MEMBER(float, row0_col1, 0x4);
    GT_MEMBER(float, row0_col2, 0x8);
    GT_MEMBER(float, row1_col0, 0x10);
    GT_MEMBER(float, row1_col1, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, row2_col2, 0x28);
};

GT_STRUCT(Object_08B509DC, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B509DC, 0x2c)
    GT_MEMBER(float, row0_col0, 0x0);
    GT_MEMBER(float, row1_col0, 0x10);
    GT_MEMBER(float, row1_col1, 0x14);
    GT_MEMBER(float, row1_col2, 0x18);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, row2_col1, 0x24);
    GT_MEMBER(float, row2_col2, 0x28);
};

GT_STRUCT(Object_08B509E4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B509E4, 0x2c)
    GT_MEMBER(float, row0_col0, 0x0);
    GT_MEMBER(float, row0_col1, 0x4);
    GT_MEMBER(float, row0_col2, 0x8);
    GT_MEMBER(float, row1_col1, 0x14);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, row2_col2, 0x28);
};

GT_STRUCT(Object_08B50B50, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B50B50, 0x3c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_08B51508, 0xc24) {
    GT_STRUCT_BEGIN(Object_08B51508, 0xc24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, first_callback, 0x4);
    GT_MEMBER(u32, second_callback, 0x8);
    GT_MEMBER(u32, third_callback, 0xc);
    GT_MEMBER(u32, context, 0x10);
    GT_MEMBER(u32, mode, 0x14);
    GT_MEMBER(u32, tag_type, 0x18);
    GT_MEMBER(u32, tag_length, 0x1c);
    GT_MEMBER(Object_0880D054_2, buffer, 0x20);
    GT_MEMBER(Ptr<Object_08B51EE8>, node, 0xc20);
};

GT_STRUCT(Object_08B5168C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5168C_table, 0x8)
    GT_MEMBER(u32, destroy_method, 0x4);
};

GT_STRUCT(Object_08B51774_token, 0xd) {
    GT_STRUCT_BEGIN(Object_08B51774_token, 0xd)
    GT_MEMBER(u8, character, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B518F4_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08B518F4_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B518F4_record_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08B518F4_record_cursor, 0x8)
    GT_MEMBER(u32, end, 0x0);
};

GT_STRUCT(Object_08B518F4_source, 0x1) {
    GT_STRUCT_BEGIN(Object_08B518F4_source, 0x1)
    GT_MEMBER(u8, first_character, 0x0);
};

GT_STRUCT(Object_08B518F4_token, 0xd) {
    GT_STRUCT_BEGIN(Object_08B518F4_token, 0xd)
    GT_MEMBER(s8, first_character, 0x4);
    GT_MEMBER(u8, is_valid, 0xc);
};

GT_STRUCT(Object_08B51BF8_current, 0xd) {
    GT_STRUCT_BEGIN(Object_08B51BF8_current, 0xd)
    GT_MEMBER(s8, f4, 0x4);
    GT_MEMBER(u8, is_valid, 0xc);
};

GT_STRUCT(Object_08B51D60_next, 0xd) {
    GT_STRUCT_BEGIN(Object_08B51D60_next, 0xd)
    GT_MEMBER(s8, kind, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B51D60_token, 0xd) {
    GT_STRUCT_BEGIN(Object_08B51D60_token, 0xd)
    GT_MEMBER(s8, kind, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B51EE8, 0x838) {
    GT_STRUCT_BEGIN(Object_08B51EE8, 0x838)
    GT_MEMBER(Ptr<Object_08B5168C_table>, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x4);
    GT_MEMBER(u8, buffer, 0x8);
    GT_MEMBER(u32, segment_length, 0xc);
    GT_MEMBER(u8, has_first_character, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B52208_1>, base, 0x18);
    GT_MEMBER(u32, length, 0x1c);
    GT_MEMBER(Ptr<Object_08B52208_1>, cursor, 0x20);
    GT_MEMBER(u8, at_end, 0x24);
    GT_MEMBER(Object_08B518F4_cursor, parse_cursor, 0x28);
    GT_MEMBER(u32, is_type_2, 0x830);
    GT_MEMBER(Ptr<Object_0880D054_2>, command_data, 0x834);
};

GT_STRUCT(Object_08B51EE8_2C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B51EE8_2C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B51F7C_form, 0xd) {
    GT_STRUCT_BEGIN(Object_08B51F7C_form, 0xd)
    GT_MEMBER(s8, fill, 0x4);
    GT_MEMBER(u8, is_valid, 0xc);
};

GT_STRUCT(Object_08B51F7C_offset, 0x1) {
    GT_STRUCT_BEGIN(Object_08B51F7C_offset, 0x1)
};

GT_STRUCT(Object_08B520F8_record, 0xd) {
    GT_STRUCT_BEGIN(Object_08B520F8_record, 0xd)
    GT_MEMBER(s8, current_character, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B521A8_entry, 0xd) {
    GT_STRUCT_BEGIN(Object_08B521A8_entry, 0xd)
    GT_MEMBER(s8, character, 0x4);
    GT_MEMBER(u8, is_valid, 0xc);
};

GT_STRUCT(Object_08B52208_1, 0x1) {
    GT_STRUCT_BEGIN(Object_08B52208_1, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B52268, 0x8) {
    GT_STRUCT_BEGIN(Object_08B52268, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, method_table, 0x4);
};

GT_STRUCT(Object_08B52308_48, 0x8) {
    GT_STRUCT_BEGIN(Object_08B52308_48, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08B52308, 0x50) {
    GT_STRUCT_BEGIN(Object_08B52308, 0x50)
    GT_MEMBER(u8, format, 0x24);
    GT_MEMBER(Object_08B52308_48[1], buffers, 0x48);
};

GT_STRUCT(Object_08B5240C_group_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5240C_group_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08B5240C_group, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5240C_group, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B5240C_group_8[1], f8, 0x8);
};

GT_STRUCT(Object_08B52578_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08B52578_list, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B52578_list_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B52578_list_v2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B52730, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B52730, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B52870_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B52870_1, 0x0)
};

GT_STRUCT(Object_08B52910, 0x4) {
    GT_STRUCT_BEGIN(Object_08B52910, 0x4)
    GT_MEMBER(u32, video_memory, 0x0);
};

GT_STRUCT(Object_08B52D58, 0x10) {
    GT_STRUCT_BEGIN(Object_08B52D58, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B52F58, 0x20) {
    GT_STRUCT_BEGIN(Object_08B52F58, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B5314C, 0x40) {
    GT_STRUCT_BEGIN(Object_08B5314C, 0x40)
    GT_MEMBER(u16, count, 0x4);
    GT_MEMBER(Ptr<Object_08B5314C>, base, 0x1c);
    GT_MEMBER(Object_08B52F58, entry, 0x20);
};

GT_STRUCT(Object_08B5314C_30, 0x20) {
    GT_STRUCT_BEGIN(Object_08B5314C_30, 0x20)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B531B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B531B4, 0x4)
    GT_MEMBER(Ptr<Object_08B5314C>, head, 0x0);
};

GT_STRUCT(Object_08B53258, 0x20) {
    GT_STRUCT_BEGIN(Object_08B53258, 0x20)
    GT_MEMBER(u32, command_block, 0x0);
    GT_MEMBER(Object_08C53CDC_1, f4, 0x4);
    GT_MEMBER(u32, size, 0x8);
    GT_MEMBER(u16, entry_count, 0xc);
    GT_MEMBER(Ptr<Object_08B54858_1>, f10, 0x10);
    GT_MEMBER(u16, f16, 0x16);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B53258_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B53258_entry, 0x8)
    GT_MEMBER(u32, command_address, 0x0);
    GT_MEMBER(u32, target_address, 0x4);
};

GT_STRUCT(Object_08B53258_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B53258_record, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B5371C_kLow, 0xc) {
    GT_STRUCT_BEGIN(Object_08B5371C_kLow, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, green, 0x4);
    GT_MEMBER(u32, blue, 0x8);
};

GT_STRUCT(Object_08B5371C_r, 0x0) {
    GT_STRUCT_BEGIN(Object_08B5371C_r, 0x0)
};

GT_STRUCT(Object_08B53978_vertices, 0x0) {
    GT_STRUCT_BEGIN(Object_08B53978_vertices, 0x0)
};

GT_STRUCT(Object_08B53D2C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B53D2C_1, 0x10)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08B544B0_at__8, 0x10) {
    GT_STRUCT_BEGIN(Object_08B544B0_at__8, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B544B0_at_, 0x18) {
    GT_STRUCT_BEGIN(Object_08B544B0_at_, 0x18)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(Object_08B544B0_at__8[1], f8, 0x8);
};

GT_STRUCT(Object_08B54E98_record_C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B54E98_record_C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B54E98_record, 0x28) {
    GT_STRUCT_BEGIN(Object_08B54E98_record, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B54E98_record_C[1], fC, 0xc);
};

GT_STRUCT(Object_08B54810, 0x38) {
    GT_STRUCT_BEGIN(Object_08B54810, 0x38)
    GT_MEMBER(u32, pool_start, 0x0);
    GT_MEMBER(u32, pool_size, 0x4);
    GT_MEMBER(u32, age, 0x8);
    GT_MEMBER(Object_08B54E98_record, f10, 0x10);
};

GT_STRUCT(Object_08B548E4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B548E4_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B54858_1>, next, 0x0);
};

GT_STRUCT(Object_08B54858_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B54858_1, 0x1c)
    GT_MEMBER(Ptr<Object_08B53258>, user, 0x0);
    GT_MEMBER(u32, address, 0x4);
    GT_MEMBER(u32, size, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B548E4_slot, next, 0x10);
    GT_MEMBER(Object_08B548E4_slot, prev, 0x14);
    GT_MEMBER(Ptr<Object_08B548E4_slot>, f18, 0x18);
};

GT_STRUCT(Object_08B54A64_after, 0xc) {
    GT_STRUCT_BEGIN(Object_08B54A64_after, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, size, 0x8);
};

GT_STRUCT(Object_08B54A64_before, 0xc) {
    GT_STRUCT_BEGIN(Object_08B54A64_before, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, size, 0x8);
};

GT_STRUCT(Object_08B54A64_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_08B54A64_entry, 0x28)
    GT_MEMBER(Object_08B54858_1, block, 0xc);
};

GT_STRUCT(Object_08B54A64_nearest, 0x8) {
    GT_STRUCT_BEGIN(Object_08B54A64_nearest, 0x8)
    GT_MEMBER(u32, address, 0x4);
};

GT_STRUCT(Object_08B54A64_probe, 0x8) {
    GT_STRUCT_BEGIN(Object_08B54A64_probe, 0x8)
    GT_MEMBER(u32, address, 0x4);
};

GT_STRUCT(Object_08B54C80_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B54C80_entry, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, is_used, 0xc);
    GT_MEMBER(u32, timestamp, 0x18);
};

GT_STRUCT(Object_08B54C80, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B54C80, 0x2c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B54C80_entry, f10, 0x10);
};

GT_STRUCT(Object_08B54C80_14, 0xc) {
    GT_STRUCT_BEGIN(Object_08B54C80_14, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B54D28_command, 0x8) {
    GT_STRUCT_BEGIN(Object_08B54D28_command, 0x8)
    GT_MEMBER(u32, base_address, 0x0);
    GT_MEMBER(u32, vertex_command, 0x4);
};

GT_STRUCT(Object_08B55140_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B55140_2, 0x10)
    GT_MEMBER(u32, given_x, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, given_z, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B55140_record, 0x34) {
    GT_STRUCT_BEGIN(Object_08B55140_record, 0x34)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B552EC_end, 0x10) {
    GT_STRUCT_BEGIN(Object_08B552EC_end, 0x10)
    GT_MEMBER(u32, color, 0x0);
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(float, z, 0xc);
};

GT_STRUCT(Object_08B556C0_second, 0x10) {
    GT_STRUCT_BEGIN(Object_08B556C0_second, 0x10)
    GT_MEMBER(u32, color, 0x0);
    GT_MEMBER(float, to_x, 0x4);
    GT_MEMBER(float, to_y, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08B55E30, 0x40) {
    GT_STRUCT_BEGIN(Object_08B55E30, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, x_translation, 0x30);
    GT_MEMBER(float, y_translation, 0x34);
    GT_MEMBER(float, z_translation, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_08B56468_entry, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B56468_entry, 0x3c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B56804, 0xd28) {
    GT_STRUCT_BEGIN(Object_08B56804, 0xd28)
    GT_MEMBER(u32[4], targets, 0xd00);
    GT_MEMBER(u32, depth, 0xd10);
    GT_MEMBER(u32, low, 0xd18);
    GT_MEMBER(u32, high, 0xd1c);
    GT_MEMBER(u32, extra_low, 0xd20);
    GT_MEMBER(u32, fD24, 0xd24);
};

GT_STRUCT(Object_08B56960_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B56960_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B569AC_word_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B569AC_word_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B56A10, 0x14) {
    GT_STRUCT_BEGIN(Object_08B56A10, 0x14)
    GT_MEMBER(u32, first_float, 0x0);
    GT_MEMBER(u32, second_float, 0x4);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B56FD8, 0x30) {
    GT_STRUCT_BEGIN(Object_08B56FD8, 0x30)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, m04, 0x4);
    GT_MEMBER(float, m08, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, m10, 0x10);
    GT_MEMBER(float, m14, 0x14);
    GT_MEMBER(float, m18, 0x18);
    GT_MEMBER(float, m1c, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, m24, 0x24);
    GT_MEMBER(float, m28, 0x28);
    GT_MEMBER(float, m2c, 0x2c);
};

GT_STRUCT(Object_08B571F4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B571F4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, second_nibble, 0x4);
    GT_MEMBER(u32, third_nibble, 0x8);
    GT_MEMBER(u32, fourth_nibble, 0xc);
};

GT_STRUCT(Object_08B5730C_list, 0xc) {
    GT_STRUCT_BEGIN(Object_08B5730C_list, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B5730C_list_pointer, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5730C_list_pointer, 0x4)
    GT_MEMBER(Ptr<Object_08B5730C_list>, f0, 0x0);
};

GT_STRUCT(Object_08B57420_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B57420_2, 0x4)
    GT_MEMBER(u32, raw_value, 0x0);
};

GT_STRUCT(Object_08B57598_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B57598_2, 0x10)
    GT_MEMBER(u32, red, 0x0);
    GT_MEMBER(u32, green, 0x4);
    GT_MEMBER(u32, blue, 0x8);
    GT_MEMBER(u32, alpha, 0xc);
};

GT_STRUCT(Object_08B57860_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_08B57860_entry, 0x28)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f26, 0x26);
    GT_MEMBER(u8, f27, 0x27);
};

GT_STRUCT(Object_08B57860_slot, 0x34) {
    GT_STRUCT_BEGIN(Object_08B57860_slot, 0x34)
    GT_MEMBER(Object_08B57860_entry, fC, 0xc);
};

GT_STRUCT(Object_08B578E8_slot, 0x28) {
    GT_STRUCT_BEGIN(Object_08B578E8_slot, 0x28)
    GT_MEMBER(u8, f26, 0x26);
    GT_MEMBER(u8, f27, 0x27);
};

GT_STRUCT(Object_08B58218_a0, 0xa) {
    GT_STRUCT_BEGIN(Object_08B58218_a0, 0xa)
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, depth_value, 0x8);
};

GT_STRUCT(Object_08B58218_a2, 0xa) {
    GT_STRUCT_BEGIN(Object_08B58218_a2, 0xa)
    GT_MEMBER(u16, first_half, 0x4);
    GT_MEMBER(u16, second_half, 0x6);
    GT_MEMBER(u16, f8, 0x8);
};

GT_STRUCT(Object_08B584B4_kept_v1, 0x104) {
    GT_STRUCT_BEGIN(Object_08B584B4_kept_v1, 0x104)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_08B58F84_words, 0x34) {
    GT_STRUCT_BEGIN(Object_08B58F84_words, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B58F84_block, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B58F84_block, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B58F84_words, f8, 0x8);
};

GT_STRUCT(Object_08B5985C_1A8, 0x28) {
    GT_STRUCT_BEGIN(Object_08B5985C_1A8, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
};

GT_STRUCT(Object_08B5985C_next, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5985C_next, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5985C_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B5985C_list, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B5985C_next, fC, 0xc);
    GT_MEMBER(Object_08B5985C_next, f18, 0x18);
};

GT_STRUCT(Object_08B59C14_10, 0x10) {
    GT_STRUCT_BEGIN(Object_08B59C14_10, 0x10)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08B5A2F8_1, 0x12e4) {
    GT_STRUCT_BEGIN(Object_08B5A2F8_1, 0x12e4)
    GT_MEMBER(u32, first_callback, 0x12e0);
};

GT_STRUCT(Object_08B5A314_1, 0x12e8) {
    GT_STRUCT_BEGIN(Object_08B5A314_1, 0x12e8)
    GT_MEMBER(u32, f12E4, 0x12e4);
};

GT_STRUCT(Object_08B5A330_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B5A330_1, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B5A878, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5A878, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B5A878_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5A878_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B5A878_second, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5A878_second, 0x10)
    GT_MEMBER(u32, color, 0x0);
    GT_MEMBER(float, to_x, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B5B3DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5B3DC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, message, 0x4);
};

GT_STRUCT(Object_08B5B78C_table_a, 0xc) {
    GT_STRUCT_BEGIN(Object_08B5B78C_table_a, 0xc)
    GT_MEMBER(Ptr<Object_08B6197C_1>, f8, 0x8);
};

GT_STRUCT(Object_08B5B78C_table_b, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5B78C_table_b, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, f4, 0x4);
};

GT_STRUCT(Object_08B5B78C_table_c, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5B78C_table_c, 0x10)
    GT_MEMBER(Ptr<Object_08B6197C_1>, fC, 0xc);
};

GT_STRUCT(Object_08B5BB0C_g0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B5BB0C_g0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B5BB0C_given, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5BB0C_given, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B5BB0C_given_v3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5BB0C_given_v3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B5BB0C_s0, 0x28) {
    GT_STRUCT_BEGIN(Object_08B5BB0C_s0, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B5BB0C_s1, 0x28) {
    GT_STRUCT_BEGIN(Object_08B5BB0C_s1, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, minus_one, 0x24);
};

GT_STRUCT(Object_08B5BB0C_s7, 0x28) {
    GT_STRUCT_BEGIN(Object_08B5BB0C_s7, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B5BE8C_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08B5BE8C_object, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B5BE8C_object_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5BE8C_object_v2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B5BE8C_object_v3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5BE8C_object_v3, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B5C054, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5C054, 0x8)
    GT_MEMBER(Ptr<Object_08B5C054>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B5C054>, previous, 0x4);
};

GT_STRUCT(Object_08B5C094, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5C094, 0x8)
    GT_MEMBER(Ptr<Object_08B5C094_next>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B5C094_previous>, f4, 0x4);
};

GT_STRUCT(Object_08B5C094_next, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5C094_next, 0x8)
    GT_MEMBER(Ptr<Object_08B5C094_previous>, f4, 0x4);
};

GT_STRUCT(Object_08B5C094_previous, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C094_previous, 0x4)
    GT_MEMBER(Ptr<Object_08B5C094_next>, next, 0x0);
};

GT_STRUCT(Object_08B5C0A8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5C0A8, 0x8)
    GT_MEMBER(Ptr<Object_08B5C0A8>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B5C0A8>, previous, 0x4);
};

GT_STRUCT(Object_08B5C144, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C144, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5C14C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C14C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5C2B0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C2B0, 0x4)
    GT_MEMBER(u32, locale_id, 0x0);
};

GT_STRUCT(Object_08B5C2B0_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08B5C2B0_given, 0x0)
};

GT_STRUCT(Object_08B5C2F8, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5C2F8, 0x10)
    GT_MEMBER(u32, slot_array, 0xc);
};

GT_STRUCT(Object_08B5C2F8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5C2F8_1, 0x8)
    GT_MEMBER(Object_08B60804, f4, 0x4);
};

GT_STRUCT(Object_08B5C2F8_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C2F8_target, 0x4)
    GT_MEMBER(Ptr<Object_08B5C2F8_1>, handle, 0x0);
};

GT_STRUCT(Object_08B5C3F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C3F0, 0x4)
    GT_MEMBER(u32, shared_pointer, 0x0);
};

GT_STRUCT(Object_08B5C3F0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C3F0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5C4B0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C4B0, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08B5C4B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C4B0_1, 0x4)
    GT_MEMBER(Ptr<Object_08B5C4B0_descriptor>, f0, 0x0);
};

GT_STRUCT(Object_08B5C4B0_descriptor, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5C4B0_descriptor, 0x14)
    GT_MEMBER(Ptr<Object_08B5C4B0_entry>, names, 0x10);
};

GT_STRUCT(Object_08B5C4B0_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C4B0_entry, 0x4)
    GT_MEMBER(u32[1], first_name, 0x0);
};

GT_STRUCT(Object_08B5C4B0_static_names, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C4B0_static_names, 0x4)
    GT_MEMBER(u32, name, 0x0);
};

GT_STRUCT(Object_08B5C7D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C7D0, 0x4)
    GT_MEMBER(Ptr<Object_08B5C7D0_left_data>, f0, 0x0);
};

GT_STRUCT(Object_08B5C7D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C7D0_1, 0x4)
    GT_MEMBER(Ptr<Object_08B5C7D0_right_data>, right_data, 0x0);
};

GT_STRUCT(Object_08B5C7D0_left_data, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5C7D0_left_data, 0x14)
    GT_MEMBER(Ptr<Object_08B5C7D0_left_rep>, f10, 0x10);
};

GT_STRUCT(Object_08B5C7D0_left_rep, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5C7D0_left_rep, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B5C7D0_right_data, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5C7D0_right_data, 0x14)
    GT_MEMBER(Ptr<Object_08B5C7D0_right_rep>, right_rep, 0x10);
};

GT_STRUCT(Object_08B5C7D0_right_rep, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5C7D0_right_rep, 0x8)
    GT_MEMBER(Ptr<u8>, right_string, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B5C7D0_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C7D0_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08B5CA20, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5CA20, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, table_count, 0x8);
    GT_MEMBER(u32, second_table, 0xc);
    GT_MEMBER(u32, member_count, 0x10);
};

GT_STRUCT(Object_08B5CA20_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5CA20_entry, 0x8)
    GT_MEMBER(Object_08B60804, reference_count, 0x4);
};

GT_STRUCT(Object_08B5CC1C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5CC1C, 0x14)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<u32>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B5CE18, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5CE18, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, slots, 0x10);
};

GT_STRUCT(Object_08B5CE18_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5CE18_1, 0x14)
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B5CE18_destination, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5CE18_destination, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5CE18_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5CE18_entry, 0x8)
    GT_MEMBER(Object_08B60804, reference_count, 0x4);
};

GT_STRUCT(Object_08B5CE18_length, 0x0) {
    GT_STRUCT_BEGIN(Object_08B5CE18_length, 0x0)
};

GT_STRUCT(Object_08B5CE18_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5CE18_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5CE18_to_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5CE18_to_slot, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, destination, 0x0);
};

GT_STRUCT(Object_08B5CFFC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5CFFC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, elements, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(Ptr<u32>, second_elements, 0xc);
    GT_MEMBER(u32, entries, 0x10);
};

GT_STRUCT(Object_08B5CFFC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5CFFC_1, 0x14)
    GT_MEMBER(Ptr<u32>, elements, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(Ptr<u32>, fC, 0xc);
    GT_MEMBER(u32, entries, 0x10);
};

GT_STRUCT(Object_08B5CFFC_element, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5CFFC_element, 0x8)
    GT_MEMBER(Object_08B60804, f4, 0x4);
};

GT_STRUCT(Object_08B5CFFC_element_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5CFFC_element_v2, 0x8)
    GT_MEMBER(Object_08B60804, f4, 0x4);
};

GT_STRUCT(Object_08B5CFFC_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5CFFC_entry, 0x4)
    GT_MEMBER(u32, text, 0x0);
};

GT_STRUCT(Object_08B5CFFC_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08B5CFFC_given, 0x0)
};

GT_STRUCT(Object_08B5CFFC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5CFFC_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5D1E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5D1E0_1, 0x4)
    GT_MEMBER(Ptr<Object_08B5CC1C>, f0, 0x0);
};

GT_STRUCT(Object_08B5D2BC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5D2BC, 0x4)
    GT_MEMBER(Ptr<Object_08B5CC1C>, f0, 0x0);
};

GT_STRUCT(Object_08B5D3DC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B5D3DC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B5D3DC_first>, first_table, 0x4);
    GT_MEMBER(u32, facet_count, 0x8);
    GT_MEMBER(Ptr<Object_08B5D788_result>, second_table, 0xc);
    GT_MEMBER(Ptr<Object_08B5E2CC_table_object>, f10, 0x10);
};

GT_STRUCT(Object_08B5D3DC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5D3DC_2, 0x8)
    GT_MEMBER(Object_08B60804, reference_count, 0x4);
};

GT_STRUCT(Object_08B5D3DC_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5D3DC_first, 0x4)
    GT_MEMBER(Ptr<Object_08B5D3DC_2>, previous, 0x0);
};

GT_STRUCT(Object_08B5D3DC_index, 0x0) {
    GT_STRUCT_BEGIN(Object_08B5D3DC_index, 0x0)
};

GT_STRUCT(Object_08B5D3DC_item, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5D3DC_item, 0x8)
    GT_MEMBER(Object_08B60804, f4, 0x4);
};

GT_STRUCT(Object_08B5D6B0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B5D6B0_1, 0xc)
    GT_MEMBER(Ptr<u32>, entries, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08B5D72C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5D72C_2, 0x8)
    GT_MEMBER(u32, element, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B5D788_defaults, 0x2) {
    GT_STRUCT_BEGIN(Object_08B5D788_defaults, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B5D788_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5D788_result, 0x4)
    GT_MEMBER(Ptr<Object_08C5A260>, f0, 0x0);
};

GT_STRUCT(Object_08B5DF40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5DF40_1, 0x4)
    GT_MEMBER(u32, locale_object, 0x0);
};

GT_STRUCT(Object_08B5E1DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5E1DC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5E2CC_table_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5E2CC_table_object, 0x4)
    GT_MEMBER(Ptr<Object_08B5E2CC_table_text>, table_text, 0x0);
};

GT_STRUCT(Object_08B5E2CC_table_text, 0x2) {
    GT_STRUCT_BEGIN(Object_08B5E2CC_table_text, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B5E2CC_text, 0x2) {
    GT_STRUCT_BEGIN(Object_08B5E2CC_text, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B5E940, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5E940, 0x8)
    GT_MEMBER(u32, message, 0x4);
};

GT_STRUCT(Object_08B5E948, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5E948, 0x8)
    GT_MEMBER(u32, message, 0x4);
};

GT_STRUCT(Object_08B5E950, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5E950, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, characters, 0x4);
};

GT_STRUCT(Object_08B5E9F8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5E9F8, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, characters, 0x4);
};

GT_STRUCT(Object_08B5F100, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5F100, 0x10)
    GT_MEMBER(Ptr<Object_08B5F100_child>, parent, 0x4);
    GT_MEMBER(Ptr<Object_08B5F100_result>, right, 0xc);
};

GT_STRUCT(Object_08B5F100_child, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5F100_child, 0x10)
    GT_MEMBER(Ptr<Object_08B5F100_child>, parent, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B5F100_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B5F100_result, 0xc)
    GT_MEMBER(Ptr<Object_08B5F100_result>, left, 0x8);
};

GT_STRUCT(Object_08B5F2B8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B5F2B8_1, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B5F2B8_1>, parent, 0x4);
    GT_MEMBER(Ptr<Object_08B5F2B8_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B5F2B8_1>, fC, 0xc);
    GT_MEMBER(u32, key, 0x14);
};

GT_STRUCT(Object_08B5F7BC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5F7BC, 0x8)
    GT_MEMBER(u32, mark, 0x0);
    GT_MEMBER(Ptr<Object_08B5F7BC>, next, 0x4);
};

GT_STRUCT(Object_08B5F7EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5F7EC_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08B5F7EC_at_, 0x1) {
    GT_STRUCT_BEGIN(Object_08B5F7EC_at_, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B5F7EC_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08B5F7EC_base, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B5F7EC_base_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_08B5F7EC_base_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B5F7EC_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5F7EC_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08B5F7EC_buffer_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B5F7EC_at_>, current, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08B5F7EC_buffer_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B5F7EC_buffer_0, 0x2c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B5F7EC_size, 0x0) {
    GT_STRUCT_BEGIN(Object_08B5F7EC_size, 0x0)
};

GT_STRUCT(Object_08B5FB4C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5FB4C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B5FB4C_char_ptr, 0x1) {
    GT_STRUCT_BEGIN(Object_08B5FB4C_char_ptr, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B5FB4C_streambuf, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5FB4C_streambuf, 0x10)
    GT_MEMBER(Ptr<Object_08B5FB4C_char_ptr>, current, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08B5FE68, 0x8) {
    GT_STRUCT_BEGIN(Object_08B5FE68, 0x8)
    GT_MEMBER(u32, base_pointer, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B5FE68_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08B5FE68_base, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08B5FE68_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08B5FE68_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08B5FE68_next>, current, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08B5FE68_next, 0x1) {
    GT_STRUCT_BEGIN(Object_08B5FE68_next, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

}  // namespace gt::game
