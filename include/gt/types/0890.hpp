// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08900058, 0x18) {
    GT_STRUCT_BEGIN(Object_08900058, 0x18)
    GT_MEMBER(Ptr<Object_08900058>, link, 0x4);
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(Ptr<Object_088E0A58_record>, record_table, 0x14);
};

GT_STRUCT(Object_08900158_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08900158_2, 0x10)
    GT_MEMBER(float, u, 0x4);
    GT_MEMBER(float, v, 0x8);
    GT_MEMBER(Ptr<Object_08900158_out>, out, 0xc);
};

GT_STRUCT(Object_08900158_out, 0x28) {
    GT_STRUCT_BEGIN(Object_08900158_out, 0x28)
    GT_MEMBER(u32[3], f0, 0x0);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32[4], f18, 0x18);
};

GT_STRUCT(Object_089005B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089005B0_1, 0x4)
    GT_MEMBER(u32, handler, 0x0);
};

GT_STRUCT(Object_089006DC_vector, 0x10) {
    GT_STRUCT_BEGIN(Object_089006DC_vector, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08900D94, 0xc) {
    GT_STRUCT_BEGIN(Object_08900D94, 0xc)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, cursor, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08900D94_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08900D94_1, 0xac)
    GT_MEMBER(Ptr<Object_08900D94_record>, records, 0x88);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, begin_offset, 0xa8);
};

GT_STRUCT(Object_08900D94_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08900D94_record, 0x14)
    GT_MEMBER(u32, packed, 0x10);
};

GT_STRUCT(Object_08900DE8, 0xb4) {
    GT_STRUCT_BEGIN(Object_08900DE8, 0xb4)
    GT_MEMBER(float, wrap_period, 0x14);
    GT_MEMBER(float, second_header_value, 0x18);
    GT_MEMBER(float, third_header_value, 0x1c);
    GT_MEMBER(float, bounds, 0x20);
    GT_MEMBER(float, floor, 0x24);
    GT_MEMBER(float, ceiling, 0x30);
    GT_MEMBER(u32, count, 0x44);
    GT_MEMBER(Ptr<Object_08900E14_entry>, entries, 0x48);
    GT_MEMBER(u32, point_count, 0x4c);
    GT_MEMBER(u32, point_address, 0x50);
    GT_MEMBER(u32, row_count, 0x54);
    GT_MEMBER(Ptr<Object_08900F94_table>, table, 0x58);
    GT_MEMBER(u32, position_data, 0x60);
    GT_MEMBER(Ptr<Object_0890171C_a>, vertices, 0x80);
    GT_MEMBER(Ptr<Object_089012D4_node>, triangles, 0x88);
    GT_MEMBER(u32, first_list, 0x8c);
    GT_MEMBER(Ptr<Object_0890171C_grid>, grid, 0x90);
    GT_MEMBER(u32, level_count, 0x94);
    GT_MEMBER(Ptr<Object_08908A14_far_node>, far_nodes, 0x98);
    GT_MEMBER(Ptr<Object_089012D4_entries>, fA0, 0xa0);
    GT_MEMBER(Ptr<s16>, fA8, 0xa8);
    GT_MEMBER(u32, second_table_count, 0xac);
    GT_MEMBER(u32, second_table_entries, 0xb0);
};

GT_STRUCT(Object_08900E14_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08900E14_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08900E48, 0x4c) {
    GT_STRUCT_BEGIN(Object_08900E48, 0x4c)
    GT_MEMBER(u32, count, 0x44);
    GT_MEMBER(u32, element_base, 0x48);
};

GT_STRUCT(Object_08900EF4, 0x18) {
    GT_STRUCT_BEGIN(Object_08900EF4, 0x18)
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(Ptr<Object_08900EF4_14>, elements, 0x14);
};

GT_STRUCT(Object_08900EF4_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08900EF4_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08900F20, 0x18) {
    GT_STRUCT_BEGIN(Object_08900F20, 0x18)
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(Ptr<Object_08900F20_entry>, f14, 0x14);
};

GT_STRUCT(Object_08900F20_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08900F20_entry, 0x8)
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08900F54, 0x18) {
    GT_STRUCT_BEGIN(Object_08900F54, 0x18)
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08900F7C, 0xc) {
    GT_STRUCT_BEGIN(Object_08900F7C, 0xc)
    GT_MEMBER(u32, answer, 0x4);
};

GT_STRUCT(Object_08900F94_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08900F94_table, 0x28)
    GT_MEMBER(float, first_key, 0x24);
};

GT_STRUCT(Object_089012D4_entries_0, 0x10) {
    GT_STRUCT_BEGIN(Object_089012D4_entries_0, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(s16, fC, 0xc);
};

GT_STRUCT(Object_089012D4_entries, 0x10) {
    GT_STRUCT_BEGIN(Object_089012D4_entries, 0x10)
    GT_MEMBER(Object_089012D4_entries_0[1], f0, 0x0);
};

GT_STRUCT(Object_089012D4_node, 0x14) {
    GT_STRUCT_BEGIN(Object_089012D4_node, 0x14)
    GT_MEMBER(u32, vertex_index_a, 0x0);
    GT_MEMBER(u32, vertex_index_b, 0x4);
    GT_MEMBER(u32, vertex_index_c, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08901498, 0x28) {
    GT_STRUCT_BEGIN(Object_08901498, 0x28)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(s32, f10, 0x10);
    GT_MEMBER(Ptr<Object_088FB578>, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08905D18_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08905D18_holder, 0x4)
    GT_MEMBER(Ptr<Object_08905BE0>, f0, 0x0);
};

GT_STRUCT(Object_0890153C_58, 0x10) {
    GT_STRUCT_BEGIN(Object_0890153C_58, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(s32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890153C, 0x124) {
    GT_STRUCT_BEGIN(Object_0890153C, 0x124)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(Ptr<Object_0890153C>, old_address, 0x4);
    GT_MEMBER(Ptr<Object_0890153C>, old_self, 0x8);
    GT_MEMBER(u16, texture_count, 0x14);
    GT_MEMBER(u16, row_count, 0x16);
    GT_MEMBER(Object_08C40364_1, texture_entries, 0x18);
    GT_MEMBER(Object_08C402FC_1, texture_rows, 0x1c);
    GT_MEMBER(u32, old_base, 0x20);
    GT_MEMBER(u16, f24, 0x24);
    GT_MEMBER(u16, flag_record_count, 0x26);
    GT_MEMBER(Object_08C4022C_1, flag_records, 0x2c);
    GT_MEMBER(Ptr<s16>, f30, 0x30);
    GT_MEMBER(u16, entry_count, 0x34);
    GT_MEMBER(Object_08C4015C_1, entries, 0x38);
    GT_MEMBER(s32, f44, 0x44);
    GT_MEMBER(Object_08905D18_holder, resource_holder, 0x48);
    GT_MEMBER(Object_0890153C_58[5], parts, 0x58);
    GT_MEMBER(Ptr<Object_08905D18_image>, image, 0xa8);
    GT_MEMBER(s32, count, 0xb4);
    GT_MEMBER(Ptr<Object_08901498>, fB8, 0xb8);
    GT_MEMBER(Ptr<u32>, f110, 0x110);
    GT_MEMBER(Object_08BC09EC, f118, 0x118);
};

GT_STRUCT(Object_0890171C_a, 0x14) {
    GT_STRUCT_BEGIN(Object_0890171C_a, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_0890171C_grid, 0xc) {
    GT_STRUCT_BEGIN(Object_0890171C_grid, 0xc)
    GT_MEMBER(s32, count, 0x0);
    GT_MEMBER(Ptr<u32>, list, 0x4);
};

GT_STRUCT(Object_08901DB8_5, 0x0) {
    GT_STRUCT_BEGIN(Object_08901DB8_5, 0x0)
};

GT_STRUCT(Object_08901DB8_child_low, 0x10) {
    GT_STRUCT_BEGIN(Object_08901DB8_child_low, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08902120_3, 0x18) {
    GT_STRUCT_BEGIN(Object_08902120_3, 0x18)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, dx, 0xc);
    GT_MEMBER(float, dy, 0x10);
    GT_MEMBER(float, dz, 0x14);
};

GT_STRUCT(Object_08902120_record, 0x2c) {
    GT_STRUCT_BEGIN(Object_08902120_record, 0x2c)
    GT_MEMBER(float, t_min, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, level, 0x10);
    GT_MEMBER(u32[6], lower_bounds, 0x14);
};

GT_STRUCT(Object_0890265C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0890265C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, requested, 0x4);
};

GT_STRUCT(Object_0890265C_first, 0x0) {
    GT_STRUCT_BEGIN(Object_0890265C_first, 0x0)
};

GT_STRUCT(Object_08905594_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08905594_2, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_0890265C_following, 0x28) {
    GT_STRUCT_BEGIN(Object_0890265C_following, 0x28)
    GT_MEMBER(Object_08905594_2, f0, 0x0);
    GT_MEMBER(Object_08905594_2, fC, 0xc);
    GT_MEMBER(Vector3, f18, 0x18);
    GT_MEMBER(float, high, 0x24);
};

GT_STRUCT(Object_0890265C_record, 0xc) {
    GT_STRUCT_BEGIN(Object_0890265C_record, 0xc)
    GT_MEMBER(s16, f8, 0x8);
    GT_MEMBER(s16, fA, 0xa);
};

GT_STRUCT(Object_08902884_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08902884_2, 0x8)
    GT_MEMBER(float, lateral, 0x0);
    GT_MEMBER(float, position, 0x4);
};

GT_STRUCT(Object_08902C00, 0x8) {
    GT_STRUCT_BEGIN(Object_08902C00, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08902C00_3, 0x28) {
    GT_STRUCT_BEGIN(Object_08902C00_3, 0x28)
    GT_MEMBER(Object_08905594_2, first_point, 0x0);
    GT_MEMBER(Object_08905594_2, fC, 0xc);
    GT_MEMBER(Vector3, third_point, 0x18);
    GT_MEMBER(float, angle, 0x24);
};

GT_STRUCT(Object_08902C00_row_a, 0x18) {
    GT_STRUCT_BEGIN(Object_08902C00_row_a, 0x18)
    GT_MEMBER(float, first_x, 0x0);
    GT_MEMBER(float, first_z, 0x8);
    GT_MEMBER(float, second_x, 0xc);
    GT_MEMBER(float, second_z, 0x14);
};

GT_STRUCT(Object_08902C00_row_b, 0x18) {
    GT_STRUCT_BEGIN(Object_08902C00_row_b, 0x18)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089032FC, 0xc) {
    GT_STRUCT_BEGIN(Object_089032FC, 0xc)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, cursor, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_089032FC_1, 0x90) {
    GT_STRUCT_BEGIN(Object_089032FC_1, 0x90)
    GT_MEMBER(Ptr<Object_089032FC_entry>, entries, 0x78);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, index_base, 0x8c);
};

GT_STRUCT(Object_089032FC_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_089032FC_entry, 0xc)
    GT_MEMBER(u32, packed_value, 0x8);
};

GT_STRUCT(Object_08903350, 0x94) {
    GT_STRUCT_BEGIN(Object_08903350, 0x94)
    GT_MEMBER(float, period, 0x14);
    GT_MEMBER(float, second_header_float, 0x18);
    GT_MEMBER(float, third_header_float, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, limit, 0x24);
    GT_MEMBER(float, upper, 0x30);
    GT_MEMBER(u16, row_count, 0x38);
    GT_MEMBER(u16, point_count, 0x3a);
    GT_MEMBER(u16, record_count, 0x3c);
    GT_MEMBER(u16, level_count, 0x4c);
    GT_MEMBER(u16, second_table_count, 0x52);
    GT_MEMBER(Ptr<Object_0890337C_row>, rows, 0x58);
    GT_MEMBER(u32, point_data, 0x5c);
    GT_MEMBER(Ptr<Object_08905000_3>, points, 0x60);
    GT_MEMBER(u32, index_table_offset, 0x64);
    GT_MEMBER(Ptr<Vector3>, vertices, 0x74);
    GT_MEMBER(Ptr<Object_08903B30_record>, triangles, 0x78);
    GT_MEMBER(Ptr<Object_08903B30_cell>, cells, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(Ptr<Object_0890379C_next>, f84, 0x84);
    GT_MEMBER(Ptr<u16>, f8C, 0x8c);
    GT_MEMBER(u32, second_table_data, 0x90);
};

GT_STRUCT(Object_0890337C_row, 0x8) {
    GT_STRUCT_BEGIN(Object_0890337C_row, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<float>, column_values, 0x4);
};

GT_STRUCT(Object_089033B0, 0x5c) {
    GT_STRUCT_BEGIN(Object_089033B0, 0x5c)
    GT_MEMBER(u16, row_count, 0x38);
    GT_MEMBER(u32, rows, 0x58);
};

GT_STRUCT(Object_0890379C_next, 0x10) {
    GT_STRUCT_BEGIN(Object_0890379C_next, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(s16, fC, 0xc);
};

GT_STRUCT(Object_08903958, 0xa0) {
    GT_STRUCT_BEGIN(Object_08903958, 0xa0)
    GT_MEMBER(Ptr<Object_08903958>, f4, 0x4);
    GT_MEMBER(u16, first_count, 0x38);
    GT_MEMBER(u16, f4A, 0x4a);
    GT_MEMBER(u16, third_count, 0x54);
    GT_MEMBER(Ptr<Object_088FB578>, first_table, 0x58);
    GT_MEMBER(Ptr<Object_088FB560>, second_table, 0x7c);
    GT_MEMBER(Ptr<Object_088FB970>, third_table, 0x9c);
};

GT_STRUCT(Object_08903B30_cell, 0x10) {
    GT_STRUCT_BEGIN(Object_08903B30_cell, 0x10)
    GT_MEMBER(s16, count, 0x0);
    GT_MEMBER(u16, length, 0x2);
    GT_MEMBER(u16, start, 0x4);
    GT_MEMBER(Ptr<u16>, list, 0x8);
};

GT_STRUCT(Object_08903B30_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08903B30_record, 0xc)
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08903B30_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08903B30_result, 0xc)
    GT_MEMBER(Vector3, f0, 0x0);
};

GT_STRUCT(Object_089041C8_5, 0x0) {
    GT_STRUCT_BEGIN(Object_089041C8_5, 0x0)
};

GT_STRUCT(Object_089041C8_child_low, 0x10) {
    GT_STRUCT_BEGIN(Object_089041C8_child_low, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08904530, 0x84) {
    GT_STRUCT_BEGIN(Object_08904530, 0x84)
    GT_MEMBER(u16, level_count, 0x4c);
    GT_MEMBER(u32, node_offset, 0x80);
};

GT_STRUCT(Object_08904530_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08904530_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, bound1, 0x4);
    GT_MEMBER(u32, bound2, 0x8);
    GT_MEMBER(u32, bound3, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, bound5, 0x14);
};

GT_STRUCT(Object_08904530_3, 0x18) {
    GT_STRUCT_BEGIN(Object_08904530_3, 0x18)
    GT_MEMBER(float, origin_x, 0x0);
    GT_MEMBER(float, origin_y, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, direction_x, 0xc);
    GT_MEMBER(float, direction_y, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08904530_entry, 0x4c) {
    GT_STRUCT_BEGIN(Object_08904530_entry, 0x4c)
    GT_MEMBER(float, t_min, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08904530_popped, 0x64) {
    GT_STRUCT_BEGIN(Object_08904530_popped, 0x64)
    GT_MEMBER(float, t_min, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, node, 0x40);
    GT_MEMBER(u32, leaf, 0x44);
    GT_MEMBER(u32, level, 0x48);
    GT_MEMBER(u32, low0, 0x4c);
    GT_MEMBER(u32, low1, 0x50);
    GT_MEMBER(u32, low2, 0x54);
    GT_MEMBER(u32, high0, 0x58);
    GT_MEMBER(u32, high1, 0x5c);
    GT_MEMBER(u32, high2, 0x60);
};

GT_STRUCT(Object_08904530_saved_box, 0x18) {
    GT_STRUCT_BEGIN(Object_08904530_saved_box, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08904A8C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08904A8C_2, 0x8)
    GT_MEMBER(float, lateral, 0x0);
    GT_MEMBER(float, position, 0x4);
};

GT_STRUCT(Object_08904A8C_following, 0x28) {
    GT_STRUCT_BEGIN(Object_08904A8C_following, 0x28)
    GT_MEMBER(float, track_position, 0x24);
};

GT_STRUCT(Object_08904E08_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08904E08_2, 0x8)
    GT_MEMBER(u32, found, 0x0);
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08904E08_b_c, 0xc) {
    GT_STRUCT_BEGIN(Object_08904E08_b_c, 0xc)
    GT_MEMBER(Object_08905594_2, point, 0x0);
};

GT_STRUCT(Object_08904E08_b, 0x28) {
    GT_STRUCT_BEGIN(Object_08904E08_b, 0x28)
    GT_MEMBER(Object_08905594_2, first_point, 0x0);
    GT_MEMBER(Object_08904E08_b_c, middle_point, 0xc);
    GT_MEMBER(Vector3, f18, 0x18);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08904E08_index, 0x0) {
    GT_STRUCT_BEGIN(Object_08904E08_index, 0x0)
};

GT_STRUCT(Object_08905000, 0x8) {
    GT_STRUCT_BEGIN(Object_08905000, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08905000_3, 0x28) {
    GT_STRUCT_BEGIN(Object_08905000_3, 0x28)
    GT_MEMBER(Object_08905594_2, f0, 0x0);
    GT_MEMBER(Object_08905594_2, fC, 0xc);
    GT_MEMBER(Vector3, f18, 0x18);
    GT_MEMBER(float, track_position, 0x24);
};

GT_STRUCT(Object_08905000_4, 0x28) {
    GT_STRUCT_BEGIN(Object_08905000_4, 0x28)
    GT_MEMBER(Object_08905594_2, first_point, 0x0);
    GT_MEMBER(Object_08905594_2, middle_point, 0xc);
    GT_MEMBER(Vector3, third_point, 0x18);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_089057C8, 0x30) {
    GT_STRUCT_BEGIN(Object_089057C8, 0x30)
    GT_MEMBER(float, first_cosine_y, 0x4);
    GT_MEMBER(float, first_sine_y, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, negative_sine_y, 0x10);
    GT_MEMBER(float, second_cosine_y, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, position_x, 0x1c);
    GT_MEMBER(float, position_y, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, extent_x, 0x28);
    GT_MEMBER(u32, extent_y, 0x2c);
};

GT_STRUCT(Object_089057C8_1, 0x28) {
    GT_STRUCT_BEGIN(Object_089057C8_1, 0x28)
    GT_MEMBER(u32, extent_x, 0x10);
    GT_MEMBER(u32, extent_y, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, scale_z, 0x1c);
    GT_MEMBER(float, scale_y, 0x20);
    GT_MEMBER(float, angle, 0x24);
};

GT_STRUCT(Object_089058D8, 0x30) {
    GT_STRUCT_BEGIN(Object_089058D8, 0x30)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, translation_x, 0x1c);
    GT_MEMBER(float, translation_y, 0x20);
    GT_MEMBER(u32, width_bits, 0x28);
    GT_MEMBER(u32, height_bits, 0x2c);
};

GT_STRUCT(Object_089058D8_2, 0x24) {
    GT_STRUCT_BEGIN(Object_089058D8_2, 0x24)
    GT_MEMBER(float, matrix_00, 0x0);
    GT_MEMBER(float, matrix_01, 0x4);
    GT_MEMBER(float, matrix_02, 0x8);
    GT_MEMBER(float, matrix_10, 0xc);
    GT_MEMBER(float, matrix_11, 0x10);
    GT_MEMBER(float, matrix_12, 0x14);
    GT_MEMBER(float, translation_x, 0x18);
    GT_MEMBER(float, translation_y, 0x1c);
    GT_MEMBER(float, matrix_22, 0x20);
};

GT_STRUCT(Object_0890599C, 0x4) {
    GT_STRUCT_BEGIN(Object_0890599C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089059D4_C8, 0x10) {
    GT_STRUCT_BEGIN(Object_089059D4_C8, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089059D4, 0x124) {
    GT_STRUCT_BEGIN(Object_089059D4, 0x124)
    GT_MEMBER(Ptr<Object_08905A18>, members, 0x48);
    GT_MEMBER(Object_0890599C, video_memory, 0x98);
    GT_MEMBER(Object_089059D4_C8[5], fC8, 0xc8);
    GT_MEMBER(u32, handle_start, 0x118);
    GT_MEMBER(u32, handle_end, 0x11c);
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08905A18, 0x88) {
    GT_STRUCT_BEGIN(Object_08905A18, 0x88)
    GT_MEMBER(Ptr<Object_0890153C>, f50, 0x50);
    GT_MEMBER(Ptr<Object_0890153C>, f54, 0x54);
    GT_MEMBER(Ptr<Object_0890153C>, component, 0x84);
};

GT_STRUCT(Object_08905AE4, 0xac) {
    GT_STRUCT_BEGIN(Object_08905AE4, 0xac)
    GT_MEMBER(Ptr<Object_08905AE4_holder>, holder, 0x48);
    GT_MEMBER(Ptr<Object_08905AE4_block>, block, 0xa8);
};

GT_STRUCT(Object_08905AE4_block, 0x14) {
    GT_STRUCT_BEGIN(Object_08905AE4_block, 0x14)
    GT_MEMBER(u32, total, 0xc);
    GT_MEMBER(u32, per_slot, 0x10);
};

GT_STRUCT(Object_08905AE4_holder, 0x88) {
    GT_STRUCT_BEGIN(Object_08905AE4_holder, 0x88)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, component, 0x84);
};

GT_STRUCT(Object_08905AE4_slot, 0x0) {
    GT_STRUCT_BEGIN(Object_08905AE4_slot, 0x0)
};

GT_STRUCT(Object_08905BE0, 0x88) {
    GT_STRUCT_BEGIN(Object_08905BE0, 0x88)
    GT_MEMBER(Ptr<Object_08905BE0>, old_address, 0x0);
    GT_MEMBER(Object_08BD2BD8[30], parts, 0x4);
    GT_MEMBER(Object_08BD2C20, f7C, 0x7c);
    GT_MEMBER(Object_08BD2D24, table, 0x80);
    GT_MEMBER(Object_08BD2C38, extra, 0x84);
};

GT_STRUCT(Object_08905D18_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08905D18_cursor, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08905D18_image, 0x88) {
    GT_STRUCT_BEGIN(Object_08905D18_image, 0x88)
    GT_MEMBER(s8, tag, 0x0);
    GT_MEMBER(u32, first_dimension, 0xc);
    GT_MEMBER(u32, second_dimension, 0x10);
    GT_MEMBER(s8, format_tag, 0x54);
    GT_MEMBER(s8, x_char, 0x55);
    GT_MEMBER(s8, t_char, 0x56);
    GT_MEMBER(s8, one_char, 0x57);
    GT_MEMBER(Object_08905D18_cursor, cursor, 0x80);
};

GT_STRUCT(Object_08905E90, 0x4c) {
    GT_STRUCT_BEGIN(Object_08905E90, 0x4c)
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08905EB4, 0x18) {
    GT_STRUCT_BEGIN(Object_08905EB4, 0x18)
    GT_MEMBER(Ptr<Object_08905E90>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08905E90>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08905E90>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08905E90>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08905E90>, child_records, 0x14);
};

GT_STRUCT(Object_089060C8, 0x18) {
    GT_STRUCT_BEGIN(Object_089060C8, 0x18)
    GT_MEMBER(Ptr<Object_08905E90>, inner_keyframes, 0x14);
};

GT_STRUCT(Object_08906160, 0x88) {
    GT_STRUCT_BEGIN(Object_08906160, 0x88)
    GT_MEMBER(Object_088FB578[9], f0, 0x0);
    GT_MEMBER(Ptr<Object_08910B8C_1>, f4C, 0x4c);
    GT_MEMBER(Ptr<Object_0890153C>, f74, 0x74);
    GT_MEMBER(Ptr<Object_0890153C>, handle, 0x84);
};

GT_STRUCT(Object_089061D8, 0x6c) {
    GT_STRUCT_BEGIN(Object_089061D8, 0x6c)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, record, 0x68);
};

GT_STRUCT(Object_08906304_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08906304_1, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_0890638C_object, 0x15c) {
    GT_STRUCT_BEGIN(Object_0890638C_object, 0x15c)
    GT_MEMBER(Ptr<Object_08906498_inner>, inner, 0x14);
    GT_MEMBER(u32, f154, 0x154);
    GT_MEMBER(u8, f158, 0x158);
};

GT_STRUCT(Object_089063A8_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_089063A8_entry, 0x30)
    GT_MEMBER(u16, kind_flags, 0x2e);
};

GT_STRUCT(Object_0890640C_0, 0x158) {
    GT_STRUCT_BEGIN(Object_0890640C_0, 0x158)
    GT_MEMBER(Ptr<Object_0890640C_0_14>, f14, 0x14);
    GT_MEMBER(float, f154, 0x154);
};

GT_STRUCT(Object_0890640C_0_14, 0x4c) {
    GT_STRUCT_BEGIN(Object_0890640C_0_14, 0x4c)
    GT_MEMBER(Ptr<Object_08905EB4>, f48, 0x48);
};

GT_STRUCT(Object_08906498_inner, 0x4c) {
    GT_STRUCT_BEGIN(Object_08906498_inner, 0x4c)
    GT_MEMBER(Ptr<Object_089060C8>, child_keyframes, 0x48);
};

GT_STRUCT(Object_089099B8, 0x14) {
    GT_STRUCT_BEGIN(Object_089099B8, 0x14)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089064D8_base, 0x150) {
    GT_STRUCT_BEGIN(Object_089064D8_base, 0x150)
    GT_MEMBER(Ptr<Object_08905AE4>, sprites, 0x14);
    GT_MEMBER(Object_089099B8, record, 0x28);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(u32, f13C, 0x13c);
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_0890673C, 0x4) {
    GT_STRUCT_BEGIN(Object_0890673C, 0x4)
    GT_MEMBER(Ptr<Object_0890673C_base>, f0, 0x0);
};

GT_STRUCT(Object_0890673C_base, 0x138) {
    GT_STRUCT_BEGIN(Object_0890673C_base, 0x138)
    GT_MEMBER(Ptr<Object_0890673C_object>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08BD31AC, f1C, 0x1c);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(Object_08BD31C0, f48, 0x48);
    GT_MEMBER(Object_08BD31C0, f64, 0x64);
    GT_MEMBER(Object_08BD31C0, f80, 0x80);
    GT_MEMBER(Object_08BD31AC, f9C, 0x9c);
    GT_MEMBER(Object_08BD31C0, fC8, 0xc8);
    GT_MEMBER(Object_08BD31AC, fE4, 0xe4);
    GT_MEMBER(Object_08BD31AC, f110, 0x110);
};

GT_STRUCT(Object_0890673C_object, 0x4c) {
    GT_STRUCT_BEGIN(Object_0890673C_object, 0x4c)
    GT_MEMBER(Ptr<Object_0890673C_t>, f48, 0x48);
};

GT_STRUCT(Object_0890673C_t, 0x40) {
    GT_STRUCT_BEGIN(Object_0890673C_t, 0x40)
    GT_MEMBER(Ptr<Object_08BD31AC_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BD31AC_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BD31AC_1>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BD31AC_1>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BD31AC_1>, f14, 0x14);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089069AC, 0x4) {
    GT_STRUCT_BEGIN(Object_089069AC, 0x4)
    GT_MEMBER(Ptr<Object_089069AC_result>, f0, 0x0);
};

GT_STRUCT(Object_089069AC_block, 0x4) {
    GT_STRUCT_BEGIN(Object_089069AC_block, 0x4)
    GT_MEMBER(Ptr<Object_089069AC_table>, table, 0x0);
};

GT_STRUCT(Object_089069AC_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_089069AC_result, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_089069AC_block>, block, 0x18);
};

GT_STRUCT(Object_089069AC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_089069AC_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08907634, 0x8) {
    GT_STRUCT_BEGIN(Object_08907634, 0x8)
    GT_MEMBER(u32, offset, 0x4);
};

GT_STRUCT(Object_08907654, 0x18) {
    GT_STRUCT_BEGIN(Object_08907654, 0x18)
    GT_MEMBER(u32, self_reference, 0x4);
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(u32, entries, 0x14);
};

GT_STRUCT(Object_08907654_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08907654_entry, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08907694, 0x20) {
    GT_STRUCT_BEGIN(Object_08907694, 0x20)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, header_offset, 0x4);
    GT_MEMBER(u32, first_list_count, 0x10);
    GT_MEMBER(u32, first_list_pointer, 0x14);
    GT_MEMBER(u32, second_list_count, 0x18);
    GT_MEMBER(u32, second_list_pointer, 0x1c);
};

GT_STRUCT(Object_08907694_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08907694_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089076F0_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_089076F0_entry, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08907730, 0x20) {
    GT_STRUCT_BEGIN(Object_08907730, 0x20)
    GT_MEMBER(u32, self_reference, 0x4);
    GT_MEMBER(u32, count, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08907730_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08907730_entry, 0x8)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08907874_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08907874_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08907874_C, 0x8) {
    GT_STRUCT_BEGIN(Object_08907874_C, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08907874, 0x14) {
    GT_STRUCT_BEGIN(Object_08907874, 0x14)
    GT_MEMBER(s32, count, 0x0);
    GT_MEMBER(Object_08907874_4[1], entries, 0x4);
    GT_MEMBER(Object_08907874_C[1], fC, 0xc);
};

GT_STRUCT(Object_08907910_4_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08907910_4_v2, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08907910_cursor, 0x10) {
    GT_STRUCT_BEGIN(Object_08907910_cursor, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08907910, 0x24) {
    GT_STRUCT_BEGIN(Object_08907910, 0x24)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_08907910_4_v2[1], f4, 0x4);
    GT_MEMBER(Object_08907910_cursor, f14, 0x14);
};

GT_STRUCT(Object_08907910_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08907910_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08907910_C, 0x8) {
    GT_STRUCT_BEGIN(Object_08907910_C, 0x8)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08907A60, 0x28) {
    GT_STRUCT_BEGIN(Object_08907A60, 0x28)
    GT_MEMBER(float, step_span, 0x14);
    GT_MEMBER(float, period, 0x18);
    GT_MEMBER(u32, record_count, 0x20);
    GT_MEMBER(Ptr<Object_08907A60_origin>, records, 0x24);
};

GT_STRUCT(Object_08907A60_origin, 0x7c) {
    GT_STRUCT_BEGIN(Object_08907A60_origin, 0x7c)
    GT_MEMBER(float, begin, 0x4);
    GT_MEMBER(float, upper_bound, 0x8);
};

GT_STRUCT(Object_08907AA0, 0x28) {
    GT_STRUCT_BEGIN(Object_08907AA0, 0x28)
    GT_MEMBER(float, row_size, 0x14);
    GT_MEMBER(float, end, 0x18);
    GT_MEMBER(s32, count, 0x20);
    GT_MEMBER(Ptr<Object_08918D88_2>, entries, 0x24);
};

GT_STRUCT(Object_08907B3C_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08907B3C_record, 0x8)
    GT_MEMBER(float, key, 0x4);
};

GT_STRUCT(Object_08907CB4, 0x3c) {
    GT_STRUCT_BEGIN(Object_08907CB4, 0x3c)
    GT_MEMBER(float, step_scale, 0x14);
    GT_MEMBER(u32, count, 0x34);
    GT_MEMBER(Ptr<float>, keys, 0x38);
};

GT_STRUCT(Object_08907D30, 0x44) {
    GT_STRUCT_BEGIN(Object_08907D30, 0x44)
    GT_MEMBER(u32, count, 0x3c);
    GT_MEMBER(Ptr<u32>, items, 0x40);
};

GT_STRUCT(Object_08907D5C, 0x34) {
    GT_STRUCT_BEGIN(Object_08907D5C, 0x34)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Ptr<Object_08907D6C_table>, table, 0x30);
};

GT_STRUCT(Object_08907D6C_table, 0x30) {
    GT_STRUCT_BEGIN(Object_08907D6C_table, 0x30)
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08907E44_cell, 0x14) {
    GT_STRUCT_BEGIN(Object_08907E44_cell, 0x14)
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08907E44_cell2, 0x18) {
    GT_STRUCT_BEGIN(Object_08907E44_cell2, 0x18)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, end_key, 0x14);
};

GT_STRUCT(Object_08907E44_cell_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08907E44_cell_v2, 0x18)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_0890804C, 0x34) {
    GT_STRUCT_BEGIN(Object_0890804C, 0x34)
    GT_MEMBER(u32, entry_base, 0x30);
};

GT_STRUCT(Object_08908098, 0x70) {
    GT_STRUCT_BEGIN(Object_08908098, 0x70)
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_0890815C, 0x44) {
    GT_STRUCT_BEGIN(Object_0890815C, 0x44)
    GT_MEMBER(u32, tag, 0x0);
    GT_MEMBER(Ptr<Object_0890815C>, old_address, 0x4);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, count, 0x20);
    GT_MEMBER(Ptr<Object_0890815C_entries>, entries, 0x24);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_0890815C_entries, 0x7c) {
    GT_STRUCT_BEGIN(Object_0890815C_entries, 0x7c)
    GT_MEMBER(float, sample, 0x8);
};

GT_STRUCT(Object_0890835C_at0, 0x10) {
    GT_STRUCT_BEGIN(Object_0890835C_at0, 0x10)
    GT_MEMBER(float[3], f0, 0x0);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
};

GT_STRUCT(Object_08908A14_count, 0x0) {
    GT_STRUCT_BEGIN(Object_08908A14_count, 0x0)
};

GT_STRUCT(Object_08908A14_far_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08908A14_far_node, 0xc)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08908A14_target, 0x18) {
    GT_STRUCT_BEGIN(Object_08908A14_target, 0x18)
    GT_MEMBER(Ptr<Object_08908A14_far_node>, resume, 0x8);
    GT_MEMBER(u32, level, 0xc);
    GT_MEMBER(float, normalized_delta, 0x10);
    GT_MEMBER(float[1], node_values, 0x14);
};

GT_STRUCT(Object_08908A14_top, 0x10) {
    GT_STRUCT_BEGIN(Object_08908A14_top, 0x10)
    GT_MEMBER(Ptr<Object_08908A14_far_node>, node, 0x8);
    GT_MEMBER(u32, level, 0xc);
};

GT_STRUCT(Object_08908DB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08908DB8, 0x4)
    GT_MEMBER(u32, tag, 0x0);
};

GT_STRUCT(Object_08908DD0, 0x10) {
    GT_STRUCT_BEGIN(Object_08908DD0, 0x10)
    GT_MEMBER(u16, count, 0x2);
    GT_MEMBER(Ptr<Vector3>, points, 0xc);
};

GT_STRUCT(Object_08908E4C, 0x28) {
    GT_STRUCT_BEGIN(Object_08908E4C, 0x28)
    GT_MEMBER(u16, count, 0x4);
    GT_MEMBER(Ptr<Vector3>, vertices, 0x1c);
    GT_MEMBER(Ptr<Object_08908E4C_element>, f24, 0x24);
};

GT_STRUCT(Object_08908E4C_element, 0x10) {
    GT_STRUCT_BEGIN(Object_08908E4C_element, 0x10)
    GT_MEMBER(u16, vertex_index, 0x0);
};

GT_STRUCT(Object_08908EF0, 0x10) {
    GT_STRUCT_BEGIN(Object_08908EF0, 0x10)
    GT_MEMBER(Object_08BD5B0C_1, fC, 0xc);
};

GT_STRUCT(Object_08908F00, 0x40) {
    GT_STRUCT_BEGIN(Object_08908F00, 0x40)
    GT_MEMBER(u16, word_count, 0x2);
    GT_MEMBER(u16, entry_count, 0x4);
    GT_MEMBER(Object_08BD5AF4_1, f1C, 0x1c);
    GT_MEMBER(Object_08BD5B3C_1, f20, 0x20);
    GT_MEMBER(Object_08BD5BEC_1, f24, 0x24);
};

GT_STRUCT(Object_08908F54, 0x18) {
    GT_STRUCT_BEGIN(Object_08908F54, 0x18)
    GT_MEMBER(Ptr<Object_08908F54>, old_address, 0x8);
    GT_MEMBER(u32, entry_count, 0x10);
    GT_MEMBER(Object_08BD5B24_1, entries, 0x14);
};

GT_STRUCT(Object_08908F70, 0x40) {
    GT_STRUCT_BEGIN(Object_08908F70, 0x40)
    GT_MEMBER(u16, plane_count, 0x2);
    GT_MEMBER(u16, entry_count, 0x4);
    GT_MEMBER(Ptr<Vector4>, plane_list, 0x1c);
    GT_MEMBER(Ptr<u32>, items, 0x20);
    GT_MEMBER(u32, entry_base, 0x24);
    GT_MEMBER(float, min_x, 0x28);
    GT_MEMBER(float, min_y, 0x2c);
    GT_MEMBER(float, min_z, 0x30);
    GT_MEMBER(float, max_x, 0x34);
    GT_MEMBER(float, max_y, 0x38);
    GT_MEMBER(float, max_z, 0x3c);
};

GT_STRUCT(Object_08909038, 0x28) {
    GT_STRUCT_BEGIN(Object_08909038, 0x28)
    GT_MEMBER(u16, count, 0x4);
    GT_MEMBER(Ptr<Vector4>, planes, 0x1c);
    GT_MEMBER(Ptr<Object_08909038_face>, f24, 0x24);
};

GT_STRUCT(Object_08909038_face, 0x10) {
    GT_STRUCT_BEGIN(Object_08909038_face, 0x10)
    GT_MEMBER(u16, f0, 0x0);
};

GT_STRUCT(Object_08909468, 0x18) {
    GT_STRUCT_BEGIN(Object_08909468, 0x18)
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(Ptr<Object_08908F70>, entries, 0x14);
};

GT_STRUCT(Object_08909628, 0x30) {
    GT_STRUCT_BEGIN(Object_08909628, 0x30)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, kind, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, width, 0x1c);
    GT_MEMBER(u32, height, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_089097C0, 0x18) {
    GT_STRUCT_BEGIN(Object_089097C0, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_089097F0, 0x18) {
    GT_STRUCT_BEGIN(Object_089097F0, 0x18)
    GT_MEMBER(u8, state_byte, 0x1);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08909818, 0x10) {
    GT_STRUCT_BEGIN(Object_08909818, 0x10)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, busy, 0xc);
};

GT_STRUCT(Object_0890983C, 0x18) {
    GT_STRUCT_BEGIN(Object_0890983C, 0x18)
    GT_MEMBER(u8, answer, 0x0);
    GT_MEMBER(u8, rising, 0x1);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(float, amplitude, 0x8);
    GT_MEMBER(u8, forward, 0x14);
};

GT_STRUCT(Object_089098B8, 0x10) {
    GT_STRUCT_BEGIN(Object_089098B8, 0x10)
    GT_MEMBER(Ptr<Object_08AF128C>, first_child, 0x4);
    GT_MEMBER(Ptr<Object_08AF128C>, second_child, 0x8);
    GT_MEMBER(Ptr<Object_08AF128C>, fC, 0xc);
};

GT_STRUCT(Object_08909B30_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08909B30_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF1068_1>, f0, 0x0);
};

GT_STRUCT(Object_08909B60, 0x38) {
    GT_STRUCT_BEGIN(Object_08909B60, 0x38)
    GT_MEMBER(u16, rows, 0x10);
    GT_MEMBER(u16, columns, 0x12);
    GT_MEMBER(Ptr<u32>, slots, 0x14);
    GT_MEMBER(float, origin_x, 0x18);
    GT_MEMBER(float, origin_z, 0x1c);
    GT_MEMBER(float, row_scale, 0x28);
    GT_MEMBER(float, column_scale, 0x2c);
    GT_MEMBER(u32, base_address, 0x34);
};

GT_STRUCT(Object_08909B60_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08909B60_result, 0x10)
    GT_MEMBER(Ptr<u16>, f0, 0x0);
    GT_MEMBER(float, x_coord, 0x4);
    GT_MEMBER(float, y_coord, 0x8);
    GT_MEMBER(float, z_coord, 0xc);
};

GT_STRUCT(Object_08909C74, 0x38) {
    GT_STRUCT_BEGIN(Object_08909C74, 0x38)
    GT_MEMBER(u32, answer, 0x34);
};

GT_STRUCT(Object_08909CB4, 0x38) {
    GT_STRUCT_BEGIN(Object_08909CB4, 0x38)
    GT_MEMBER(Ptr<Object_08909CB4>, old_base, 0x4);
    GT_MEMBER(u16, first_count, 0x10);
    GT_MEMBER(u16, second_count, 0x12);
    GT_MEMBER(Ptr<Object_08909CB4_entry>, old_table, 0x14);
    GT_MEMBER(u32, blocks, 0x30);
    GT_MEMBER(Ptr<Object_08909CB4_cursor>, old_blocks, 0x34);
};

GT_STRUCT(Object_08909CB4_cursor, 0x10) {
    GT_STRUCT_BEGIN(Object_08909CB4_cursor, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08909CB4_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08909CB4_entry, 0x4)
    GT_MEMBER(Ptr<u32>, head, 0x0);
};

GT_STRUCT(Object_08909D98_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08909D98_block, 0x4)
    GT_MEMBER(Ptr<Object_08909D98_block_0>, f0, 0x0);
};

GT_STRUCT(Object_08909D98_block_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08909D98_block_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08909EB0, 0x10) {
    GT_STRUCT_BEGIN(Object_08909EB0, 0x10)
    GT_MEMBER(Ptr<Object_08909EB0_second>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088853F0_1>, extra, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08909EB0_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08909EB0_second, 0x4)
    GT_MEMBER(Ptr<Object_08909EB0_table>, f0, 0x0);
};

GT_STRUCT(Object_08909EB0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08909EB0_table, 0x10)
    GT_MEMBER(u32, destroy, 0xc);
};

GT_STRUCT(Object_08909FC8, 0xc) {
    GT_STRUCT_BEGIN(Object_08909FC8, 0xc)
    GT_MEMBER(Ptr<Object_08909FC8>, new_base, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088853F0_1>, f8, 0x8);
};

GT_STRUCT(Object_0890A188_6, 0x8) {
    GT_STRUCT_BEGIN(Object_0890A188_6, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f4, 0x4);
};

GT_STRUCT(Object_0890A188_user, 0xf0) {
    GT_STRUCT_BEGIN(Object_0890A188_user, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_0890A78C_5, 0x8) {
    GT_STRUCT_BEGIN(Object_0890A78C_5, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, body, 0x4);
};

GT_STRUCT(Object_0890AE00, 0x4) {
    GT_STRUCT_BEGIN(Object_0890AE00, 0x4)
    GT_MEMBER(u32, stored_checksum, 0x0);
};

GT_STRUCT(Object_0890AE68, 0x4) {
    GT_STRUCT_BEGIN(Object_0890AE68, 0x4)
    GT_MEMBER(u32, stored_checksum, 0x0);
};

GT_STRUCT(Object_0890AECC, 0x4) {
    GT_STRUCT_BEGIN(Object_0890AECC, 0x4)
    GT_MEMBER(Ptr<Object_0890AECC_result>, f0, 0x0);
};

GT_STRUCT(Object_0890AECC_result, 0x5) {
    GT_STRUCT_BEGIN(Object_0890AECC_result, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_0890AF08_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0890AF08_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890AF20_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0890AF20_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890B014_word_address, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B014_word_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0890B0B8, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B0B8, 0x4)
    GT_MEMBER(Ptr<Object_0890B0B8_object>, f0, 0x0);
};

GT_STRUCT(Object_0890B0B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B0B8_object, 0x4)
    GT_MEMBER(u32, bits, 0x0);
};

GT_STRUCT(Object_0890B0F4, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B0F4, 0x4)
    GT_MEMBER(Ptr<Object_0890B0F4_object>, f0, 0x0);
};

GT_STRUCT(Object_0890B0F4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B0F4_object, 0x4)
    GT_MEMBER(u32, bits, 0x0);
};

GT_STRUCT(Object_0890B428, 0x60) {
    GT_STRUCT_BEGIN(Object_0890B428, 0x60)
    GT_MEMBER(u32, entry_count, 0x5c);
};

GT_STRUCT(Object_0890B454_found, 0x9) {
    GT_STRUCT_BEGIN(Object_0890B454_found, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0890B480_4C, 0xc) {
    GT_STRUCT_BEGIN(Object_0890B480_4C, 0xc)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0890B480, 0x60) {
    GT_STRUCT_BEGIN(Object_0890B480, 0x60)
    GT_MEMBER(Object_0890B480_4C[1], entries, 0x4c);
    GT_MEMBER(u32, count, 0x5c);
};

GT_STRUCT(Object_0890B5C8, 0x2c) {
    GT_STRUCT_BEGIN(Object_0890B5C8, 0x2c)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_0890B62C_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_0890B62C_pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, owner, 0x4);
};

GT_STRUCT(Object_0890B92C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_0890B92C_1, 0x10)
    GT_MEMBER(Ptr<Object_0890B92C_size>, size, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0890B92C_owner, 0xf4) {
    GT_STRUCT_BEGIN(Object_0890B92C_owner, 0xf4)
    GT_MEMBER(u32, fF0, 0xf0);
};

GT_STRUCT(Object_0890B92C_size, 0x20) {
    GT_STRUCT_BEGIN(Object_0890B92C_size, 0x20)
    GT_MEMBER(u32, width, 0x18);
    GT_MEMBER(u32, height, 0x1c);
};

GT_STRUCT(Object_0890E764_first, 0xc) {
    GT_STRUCT_BEGIN(Object_0890E764_first, 0xc)
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890E764_second, 0xc) {
    GT_STRUCT_BEGIN(Object_0890E764_second, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890E900_block_ptr, 0x10) {
    GT_STRUCT_BEGIN(Object_0890E900_block_ptr, 0x10)
    GT_MEMBER(float, base, 0x8);
    GT_MEMBER(float, depth, 0xc);
};

GT_STRUCT(Object_0890E900_drawn, 0xc) {
    GT_STRUCT_BEGIN(Object_0890E900_drawn, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890E900_source, 0x20) {
    GT_STRUCT_BEGIN(Object_0890E900_source, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, count, 0x1c);
};

GT_STRUCT(Object_0890E900_step_block, 0xc) {
    GT_STRUCT_BEGIN(Object_0890E900_step_block, 0xc)
    GT_MEMBER(float, depth_word, 0x4);
    GT_MEMBER(float, margin, 0x8);
};

GT_STRUCT(Object_0890EF6C, 0xc) {
    GT_STRUCT_BEGIN(Object_0890EF6C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890EF6C_1, 0xcc) {
    GT_STRUCT_BEGIN(Object_0890EF6C_1, 0xcc)
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC8, 0xc8);
};

GT_STRUCT(Object_0890EFC0_block, 0x4) {
    GT_STRUCT_BEGIN(Object_0890EFC0_block, 0x4)
    GT_MEMBER(Ptr<Object_0890EFC0_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_0890EFC0_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_0890EFC0_vtable, 0x10)
    GT_MEMBER(u32, release_method, 0xc);
};

GT_STRUCT(Object_0890F078, 0x8) {
    GT_STRUCT_BEGIN(Object_0890F078, 0x8)
    GT_MEMBER(Ptr<Object_0890F078_object>, f4, 0x4);
};

GT_STRUCT(Object_0890F078_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0890F078_object, 0x4)
    GT_MEMBER(Ptr<Object_0890F078_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0890F078_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0890F078_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0890F10C_block, 0x4) {
    GT_STRUCT_BEGIN(Object_0890F10C_block, 0x4)
    GT_MEMBER(Ptr<Object_0890F10C_table>, table, 0x0);
};

GT_STRUCT(Object_0890F10C_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0890F10C_table, 0x10)
    GT_MEMBER(u32, release_method, 0xc);
};

GT_STRUCT(Object_0890F1A0, 0xc) {
    GT_STRUCT_BEGIN(Object_0890F1A0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890F1C0_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_0890F1C0_pair_value, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, shared, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, block, 0x4);
};

GT_STRUCT(Object_0890F664, 0x84) {
    GT_STRUCT_BEGIN(Object_0890F664, 0x84)
    GT_MEMBER(u32[1], previous, 0x80);
};

GT_STRUCT(Object_0890F90C, 0x88) {
    GT_STRUCT_BEGIN(Object_0890F90C, 0x88)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(Vector4, target, 0x8);
    GT_MEMBER(Vector4, f18, 0x18);
    GT_MEMBER(s8, state, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
    GT_MEMBER(u32, previous, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_0890FEB0, 0x84) {
    GT_STRUCT_BEGIN(Object_0890FEB0, 0x84)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, interval, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(s8, st, 0x28);
    GT_MEMBER(s8, f29, 0x29);
    GT_MEMBER(s8, ramp_flag, 0x2a);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(Vector4, f48, 0x48);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_0890FEB0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0890FEB0_2, 0x4)
    GT_MEMBER(Ptr<Object_0890FEB0_2_0>, f0, 0x0);
};

GT_STRUCT(Object_0890FEB0_2_0, 0x64) {
    GT_STRUCT_BEGIN(Object_0890FEB0_2_0, 0x64)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f60, 0x60);
};

}  // namespace gt::game
