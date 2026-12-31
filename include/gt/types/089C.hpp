// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089C0094_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0094_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C0270_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0270_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C0270_target, 0x244) {
    GT_STRUCT_BEGIN(Object_089C0270_target, 0x244)
    GT_MEMBER(u8, f243, 0x243);
};

GT_STRUCT(Object_089C0270_target_v2, 0x244) {
    GT_STRUCT_BEGIN(Object_089C0270_target_v2, 0x244)
    GT_MEMBER(u8, f243, 0x243);
};

GT_STRUCT(Object_089C0360_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0360_3, 0x4)
    GT_MEMBER(Ptr<Object_089C0360_source>, f0, 0x0);
};

GT_STRUCT(Object_089C0360_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0360_source, 0x4)
    GT_MEMBER(Ptr<Object_089C0360_source_0>, f0, 0x0);
};

GT_STRUCT(Object_089C0360_source_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089C0360_source_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089C0360_source_v2, 0x248) {
    GT_STRUCT_BEGIN(Object_089C0360_source_v2, 0x248)
    GT_MEMBER(float, f244, 0x244);
};

GT_STRUCT(Object_089C0450_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0450_3, 0x4)
    GT_MEMBER(Ptr<Object_089C0450_node>, track_node, 0x0);
};

GT_STRUCT(Object_089C0450_node, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0450_node, 0x4)
    GT_MEMBER(Ptr<Object_089C0450_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089C0450_object, 0x24c) {
    GT_STRUCT_BEGIN(Object_089C0450_object, 0x24c)
    GT_MEMBER(u32, f248, 0x248);
};

GT_STRUCT(Object_089C0450_object_v2, 0x24c) {
    GT_STRUCT_BEGIN(Object_089C0450_object_v2, 0x24c)
    GT_MEMBER(u32, f248, 0x248);
};

GT_STRUCT(Object_089C0450_vtable, 0x40) {
    GT_STRUCT_BEGIN(Object_089C0450_vtable, 0x40)
    GT_MEMBER(u32, track_method, 0x3c);
};

GT_STRUCT(Object_089C0538_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0538_3, 0x4)
    GT_MEMBER(Ptr<Object_089C0538_object>, f0, 0x0);
};

GT_STRUCT(Object_089C0538_looked_up, 0x261) {
    GT_STRUCT_BEGIN(Object_089C0538_looked_up, 0x261)
    GT_MEMBER(u8, f260, 0x260);
};

GT_STRUCT(Object_089C0538_looked_up_v2, 0x261) {
    GT_STRUCT_BEGIN(Object_089C0538_looked_up_v2, 0x261)
    GT_MEMBER(u8, f260, 0x260);
};

GT_STRUCT(Object_089C0538_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0538_object, 0x4)
    GT_MEMBER(Ptr<Object_089C0538_object_0>, f0, 0x0);
};

GT_STRUCT(Object_089C0538_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089C0538_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089C063C_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089C063C_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089C0DA8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089C0DA8_3, 0x8)
    GT_MEMBER(Ptr<Object_089C0DA8_number>, number, 0x0);
    GT_MEMBER(Ptr<Object_089C0DA8_source>, source, 0x4);
};

GT_STRUCT(Object_089C0DA8_number, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0DA8_number, 0x4)
    GT_MEMBER(Ptr<Object_089C0DA8_table_v2>, table, 0x0);
};

GT_STRUCT(Object_089C0DA8_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089C0DA8_source, 0x4)
    GT_MEMBER(Ptr<Object_089C0DA8_table>, table, 0x0);
};

GT_STRUCT(Object_089C0DA8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_089C0DA8_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089C0DA8_table_v2, 0x40) {
    GT_STRUCT_BEGIN(Object_089C0DA8_table_v2, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089C121C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C121C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C121C_target, 0x240) {
    GT_STRUCT_BEGIN(Object_089C121C_target, 0x240)
    GT_MEMBER(u32, name, 0x230);
};

GT_STRUCT(Object_089C12F4, 0x268) {
    GT_STRUCT_BEGIN(Object_089C12F4, 0x268)
    GT_MEMBER(u32, movie_name, 0x230);
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089C1368_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C1368_3, 0x4)
    GT_MEMBER(Ptr<Object_089C1368_object>, f0, 0x0);
};

GT_STRUCT(Object_089C1368_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089C1368_object, 0x4)
    GT_MEMBER(Ptr<Object_089C1368_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089C1368_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_089C1368_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089C1440, 0x240) {
    GT_STRUCT_BEGIN(Object_089C1440, 0x240)
    GT_MEMBER(u32, source_name, 0x230);
};

GT_STRUCT(Object_089C151C_3, 0x14) {
    GT_STRUCT_BEGIN(Object_089C151C_3, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089C1778_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089C1778_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089C1778_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089C1778_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C1778_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089C1778_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089C17B4_source_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_089C17B4_source_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089C1A1C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089C1A1C_1, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, w, 0xc);
};

GT_STRUCT(Object_089C1B68_from, 0x10) {
    GT_STRUCT_BEGIN(Object_089C1B68_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089C1B68_to, 0x10) {
    GT_STRUCT_BEGIN(Object_089C1B68_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089C2024_2, 0x10) {
    GT_STRUCT_BEGIN(Object_089C2024_2, 0x10)
    GT_MEMBER(float, factor, 0xc);
};

GT_STRUCT(Object_089C2370_3, 0x10) {
    GT_STRUCT_BEGIN(Object_089C2370_3, 0x10)
    GT_MEMBER(Object_0880B184_2, widget_holder, 0x0);
    GT_MEMBER(Ptr<Object_089C2370_object_v2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_089C2370_object_v3>, f8, 0x8);
    GT_MEMBER(Ptr<Object_089C2370_object>, fC, 0xc);
};

GT_STRUCT(Object_089C2370_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089C2370_object, 0x4)
    GT_MEMBER(Ptr<Object_089C2370_table>, f0, 0x0);
};

GT_STRUCT(Object_089C2370_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089C2370_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_089C2370_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_089C2370_object_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C2370_object_v3, 0x4)
    GT_MEMBER(Ptr<Object_089C2370_table_v3>, f0, 0x0);
};

GT_STRUCT(Object_089C2370_table, 0x58) {
    GT_STRUCT_BEGIN(Object_089C2370_table, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089C2370_table_v2, 0x58) {
    GT_STRUCT_BEGIN(Object_089C2370_table_v2, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089C2370_table_v3, 0x58) {
    GT_STRUCT_BEGIN(Object_089C2370_table_v3, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089C2370_table_v4, 0x1ac) {
    GT_STRUCT_BEGIN(Object_089C2370_table_v4, 0x1ac)
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_089C2370_widget, 0x4) {
    GT_STRUCT_BEGIN(Object_089C2370_widget, 0x4)
    GT_MEMBER(Ptr<Object_089C2370_table_v4>, f0, 0x0);
};

GT_STRUCT(Object_089C2AC8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C2AC8_3, 0x4)
    GT_MEMBER(Ptr<Object_089C2AC8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_089C2AC8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_089C2AC8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_089C2AC8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_089C2AC8_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089C2AC8_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089C2CA8_record, 0x18) {
    GT_STRUCT_BEGIN(Object_089C2CA8_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089C38BC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C38BC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C3928_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C3928_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C3E4C, 0x14) {
    GT_STRUCT_BEGIN(Object_089C3E4C, 0x14)
    GT_MEMBER(u32, matrix_name, 0x4);
    GT_MEMBER(u32, matrix_data, 0xc);
};

GT_STRUCT(Object_089C4180_1, 0x0) {
    GT_STRUCT_BEGIN(Object_089C4180_1, 0x0)
};

GT_STRUCT(Object_089C44B0_object, 0x70) {
    GT_STRUCT_BEGIN(Object_089C44B0_object, 0x70)
    GT_MEMBER(Ptr<Object_089C44B0_object_0>, f0, 0x0);
    GT_MEMBER(u8, active_flag, 0x6e);
};

GT_STRUCT(Object_089C44B0_object_0, 0x170) {
    GT_STRUCT_BEGIN(Object_089C44B0_object_0, 0x170)
    GT_MEMBER(u32, f160, 0x160);
    GT_MEMBER(u32, f164, 0x164);
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_089C44B0_other, 0x4) {
    GT_STRUCT_BEGIN(Object_089C44B0_other, 0x4)
    GT_MEMBER(Ptr<Object_089C44B0_other_0>, method_table, 0x0);
};

GT_STRUCT(Object_089C44B0_other_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_089C44B0_other_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089C4590_target, 0x10) {
    GT_STRUCT_BEGIN(Object_089C4590_target, 0x10)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089C460C, 0x18) {
    GT_STRUCT_BEGIN(Object_089C460C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089C4990_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089C4990_1, 0x10)
    GT_MEMBER(u32, left, 0x0);
    GT_MEMBER(u32, top, 0x4);
    GT_MEMBER(u32, width, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089C4AA0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C4AA0_1, 0x4)
    GT_MEMBER(u32, first_size, 0x0);
};

GT_STRUCT(Object_089C4AA0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089C4AA0_2, 0x4)
    GT_MEMBER(u32, second_size, 0x0);
};

GT_STRUCT(Object_089C4BB0_group, 0x1c) {
    GT_STRUCT_BEGIN(Object_089C4BB0_group, 0x1c)
    GT_MEMBER(Ptr<Object_089675A0>, first_item, 0xc);
    GT_MEMBER(Ptr<Object_089C4BB0_group>, next_group, 0x18);
};

GT_STRUCT(Object_089C4CC4, 0x61) {
    GT_STRUCT_BEGIN(Object_089C4CC4, 0x61)
    GT_MEMBER(u8, string_buffer, 0x60);
};

GT_STRUCT(Object_089C4DD8, 0x3c) {
    GT_STRUCT_BEGIN(Object_089C4DD8, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_089C4DE0, 0x4) {
    GT_STRUCT_BEGIN(Object_089C4DE0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C4FD4, 0x48) {
    GT_STRUCT_BEGIN(Object_089C4FD4, 0x48)
    GT_MEMBER(Ptr<Object_0896BF44>, node, 0x2c);
    GT_MEMBER(Object_089613A8, f30, 0x30);
};

GT_STRUCT(Object_089C5000_target, 0x10) {
    GT_STRUCT_BEGIN(Object_089C5000_target, 0x10)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089C5148_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089C5148_3, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_089C5148_4, 0x8) {
    GT_STRUCT_BEGIN(Object_089C5148_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089C5148_block, 0x1c) {
    GT_STRUCT_BEGIN(Object_089C5148_block, 0x1c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089C5148_offset_source, 0x20) {
    GT_STRUCT_BEGIN(Object_089C5148_offset_source, 0x20)
    GT_MEMBER(float, offset_x, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089C5148_transform, 0x24) {
    GT_STRUCT_BEGIN(Object_089C5148_transform, 0x24)
    GT_MEMBER(float, matrix_00, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, matrix_11, 0x10);
    GT_MEMBER(float, matrix_12, 0x14);
    GT_MEMBER(float, matrix_22, 0x20);
};

GT_STRUCT(Object_089C54B8_object, 0x20) {
    GT_STRUCT_BEGIN(Object_089C54B8_object, 0x20)
    GT_MEMBER(Ptr<Object_089C54B8_object_0>, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, width, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089C54B8_object_0, 0x28) {
    GT_STRUCT_BEGIN(Object_089C54B8_object_0, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_089C54B8_q, 0x10) {
    GT_STRUCT_BEGIN(Object_089C54B8_q, 0x10)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089C5700, 0x4) {
    GT_STRUCT_BEGIN(Object_089C5700, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C5738_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C5738_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C57A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C57A4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C5A28_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C5A28_1, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_089C5AD8, 0x58) {
    GT_STRUCT_BEGIN(Object_089C5AD8, 0x58)
    GT_MEMBER(Ptr<Object_089C5AD8_cursor>, f54, 0x54);
};

GT_STRUCT(Object_089C5AD8_cursor, 0x18) {
    GT_STRUCT_BEGIN(Object_089C5AD8_cursor, 0x18)
    GT_MEMBER(Ptr<Object_089F0B04>, f14, 0x14);
};

GT_STRUCT(Object_089C5D04_1, 0x40) {
    GT_STRUCT_BEGIN(Object_089C5D04_1, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089C5D80_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089C5D80_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089C5E4C, 0x0) {
    GT_STRUCT_BEGIN(Object_089C5E4C, 0x0)
};

GT_STRUCT(Object_089C5FE0_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_089C5FE0_entry, 0x10)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089C5FE0_record, 0x10) {
    GT_STRUCT_BEGIN(Object_089C5FE0_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089C649C_made, 0x4) {
    GT_STRUCT_BEGIN(Object_089C649C_made, 0x4)
    GT_MEMBER(Ptr<Object_089C649C_made_table>, method_table, 0x0);
};

GT_STRUCT(Object_089C649C_made_table, 0x160) {
    GT_STRUCT_BEGIN(Object_089C649C_made_table, 0x160)
    GT_MEMBER(u32, f15C, 0x15c);
};

GT_STRUCT(Object_089C649C_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089C649C_node, 0x18)
    GT_MEMBER(Ptr<Object_089C649C_value>, f14, 0x14);
};

GT_STRUCT(Object_089C649C_value, 0x4) {
    GT_STRUCT_BEGIN(Object_089C649C_value, 0x4)
    GT_MEMBER(Ptr<Object_089C649C_value_0>, method_table, 0x0);
};

GT_STRUCT(Object_089C649C_value_0, 0x20) {
    GT_STRUCT_BEGIN(Object_089C649C_value_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089C6610, 0x58) {
    GT_STRUCT_BEGIN(Object_089C6610, 0x58)
    GT_MEMBER(Ptr<Object_089C6610_node>, root, 0x54);
};

GT_STRUCT(Object_089C6610_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C6610_1, 0x4)
    GT_MEMBER(u32, key_value, 0x0);
};

GT_STRUCT(Object_089C6610_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089C6610_node, 0x18)
    GT_MEMBER(Ptr<Object_089F0B04>, item, 0x14);
};

GT_STRUCT(Object_089C677C, 0x58) {
    GT_STRUCT_BEGIN(Object_089C677C, 0x58)
    GT_MEMBER(Ptr<Object_089C677C_node>, f54, 0x54);
};

GT_STRUCT(Object_089C677C_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089C677C_node, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089C688C_made, 0x4) {
    GT_STRUCT_BEGIN(Object_089C688C_made, 0x4)
    GT_MEMBER(Ptr<Object_089C688C_made_table>, f0, 0x0);
};

GT_STRUCT(Object_089C688C_made_table, 0x15c) {
    GT_STRUCT_BEGIN(Object_089C688C_made_table, 0x15c)
    GT_MEMBER(u32, f158, 0x158);
};

GT_STRUCT(Object_089C688C_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089C688C_node, 0x18)
    GT_MEMBER(Ptr<Object_089C688C_value>, f14, 0x14);
};

GT_STRUCT(Object_089C688C_value, 0x4) {
    GT_STRUCT_BEGIN(Object_089C688C_value, 0x4)
    GT_MEMBER(Ptr<Object_089C688C_value_0>, method_table, 0x0);
};

GT_STRUCT(Object_089C688C_value_0, 0x20) {
    GT_STRUCT_BEGIN(Object_089C688C_value_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089C69FC_table, 0x4) {
    GT_STRUCT_BEGIN(Object_089C69FC_table, 0x4)
    GT_MEMBER(u32, callback, 0x0);
};

GT_STRUCT(Object_089C7128, 0x40) {
    GT_STRUCT_BEGIN(Object_089C7128, 0x40)
    GT_MEMBER(u32, cached_record, 0x2c);
    GT_MEMBER(Ptr<Object_08808D54>, f3C, 0x3c);
};

GT_STRUCT(Object_089C7128_next, 0x0) {
    GT_STRUCT_BEGIN(Object_089C7128_next, 0x0)
};

GT_STRUCT(Object_089C719C_record, 0x8) {
    GT_STRUCT_BEGIN(Object_089C719C_record, 0x8)
    GT_MEMBER(Ptr<Object_089BA9E4_1>, f4, 0x4);
};

GT_STRUCT(Object_089C7274_found, 0x4) {
    GT_STRUCT_BEGIN(Object_089C7274_found, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C72A0_found, 0x0) {
    GT_STRUCT_BEGIN(Object_089C72A0_found, 0x0)
};

GT_STRUCT(Object_089C7418_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C7418_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_089C7418_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_089C7418_table, 0x10c)
    GT_MEMBER(u32, setter, 0x108);
};

GT_STRUCT(Object_089C7418_target, 0x4) {
    GT_STRUCT_BEGIN(Object_089C7418_target, 0x4)
    GT_MEMBER(Ptr<Object_089C7418_table>, table, 0x0);
};

GT_STRUCT(Object_089C7508_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C7508_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_089C79F0_object, 0x64) {
    GT_STRUCT_BEGIN(Object_089C79F0_object, 0x64)
    GT_MEMBER(u32, flags, 0x60);
};

GT_STRUCT(Object_089C7CD4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C7CD4_1, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_089C7F40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C7F40_1, 0x4)
    GT_MEMBER(Ptr<Object_089C7F40_holder>, holder, 0x0);
};

GT_STRUCT(Object_089C7F40_child, 0x58) {
    GT_STRUCT_BEGIN(Object_089C7F40_child, 0x58)
    GT_MEMBER(Ptr<Object_089C7F40_child>, f54, 0x54);
};

GT_STRUCT(Object_089C7F40_holder, 0x48) {
    GT_STRUCT_BEGIN(Object_089C7F40_holder, 0x48)
    GT_MEMBER(Ptr<Object_089C7F40_node>, first_node, 0x44);
};

GT_STRUCT(Object_089C7F40_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_089C7F40_node, 0x1c)
    GT_MEMBER(Ptr<Object_089C7F40_child>, first_child, 0xc);
    GT_MEMBER(Ptr<Object_089C7F40_node>, next, 0x18);
};

GT_STRUCT(Object_089C80DC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089C80DC_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_089C80DC_next, 0x58) {
    GT_STRUCT_BEGIN(Object_089C80DC_next, 0x58)
    GT_MEMBER(Ptr<Object_089C80DC_next>, next, 0x54);
};

GT_STRUCT(Object_089C80DC_result_v2, 0xa0) {
    GT_STRUCT_BEGIN(Object_089C80DC_result_v2, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_089C80DC_result_v3, 0x104) {
    GT_STRUCT_BEGIN(Object_089C80DC_result_v3, 0x104)
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
};

GT_STRUCT(Object_089C80DC_tree, 0x74) {
    GT_STRUCT_BEGIN(Object_089C80DC_tree, 0x74)
    GT_MEMBER(Ptr<Object_089C80DC_next>, root, 0x70);
};

GT_STRUCT(Object_089C8294_node, 0xf8) {
    GT_STRUCT_BEGIN(Object_089C8294_node, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, fF4, 0xf4);
};

GT_STRUCT(Object_089C83A4_next, 0xc) {
    GT_STRUCT_BEGIN(Object_089C83A4_next, 0xc)
    GT_MEMBER(Ptr<Object_0896BF44>, node, 0x8);
};

GT_STRUCT(Object_089C843C_record, 0xc) {
    GT_STRUCT_BEGIN(Object_089C843C_record, 0xc)
    GT_MEMBER(Ptr<Object_0896BF44>, old_node, 0x8);
};

GT_STRUCT(Object_089C8680, 0x30) {
    GT_STRUCT_BEGIN(Object_089C8680, 0x30)
    GT_MEMBER(Ptr<Object_089C8680_block>, block, 0x2c);
};

GT_STRUCT(Object_089C8680_block, 0x34) {
    GT_STRUCT_BEGIN(Object_089C8680_block, 0x34)
    GT_MEMBER(Object_089BA6E8_2, f18, 0x18);
};

GT_STRUCT(Object_089C87A8_1, 0x30) {
    GT_STRUCT_BEGIN(Object_089C87A8_1, 0x30)
    GT_MEMBER(Ptr<Object_089C87A8_1_2C>, block, 0x2c);
};

GT_STRUCT(Object_089C87A8_1_2C, 0x0) {
    GT_STRUCT_BEGIN(Object_089C87A8_1_2C, 0x0)
};

GT_STRUCT(Object_089C8818_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089C8818_2, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, second_string, 0x0);
};

GT_STRUCT(Object_089C8818_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_089C8818_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_089C8A00_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089C8A00_object, 0x4)
    GT_MEMBER(Ptr<Object_089C8A00_object_0>, f0, 0x0);
};

GT_STRUCT(Object_089C8A00_object_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_089C8A00_object_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_089C8B14, 0x4) {
    GT_STRUCT_BEGIN(Object_089C8B14, 0x4)
    GT_MEMBER(u32, text, 0x0);
};

GT_STRUCT(Object_089C8B14_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089C8B14_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C8C70, 0x6c) {
    GT_STRUCT_BEGIN(Object_089C8C70, 0x6c)
    GT_MEMBER(Object_0896BF44, f48, 0x48);
};

GT_STRUCT(Object_089C8EE0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089C8EE0_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089C9024_removed, 0x24) {
    GT_STRUCT_BEGIN(Object_089C9024_removed, 0x24)
    GT_MEMBER(Object_08B8634C, f10, 0x10);
    GT_MEMBER(u32, holder, 0x14);
};

GT_STRUCT(Object_089C9024_tree, 0x18) {
    GT_STRUCT_BEGIN(Object_089C9024_tree, 0x18)
    GT_MEMBER(Ptr<Object_08B5F174>, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089C946C_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089C946C_node, 0x18)
    GT_MEMBER(Ptr<Object_089F0AF4>, item, 0x14);
};

GT_STRUCT(Object_089C970C, 0x64) {
    GT_STRUCT_BEGIN(Object_089C970C, 0x64)
    GT_MEMBER(Object_08C00EB8, string_map, 0x48);
};

GT_STRUCT(Object_089C9834_g, 0x20) {
    GT_STRUCT_BEGIN(Object_089C9834_g, 0x20)
    GT_MEMBER(u32, word0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, word2, 0x8);
    GT_MEMBER(u32, word3, 0xc);
    GT_MEMBER(u32, word4, 0x10);
    GT_MEMBER(u32, word5, 0x14);
    GT_MEMBER(u32, word6, 0x18);
    GT_MEMBER(u32, word7, 0x1c);
};

GT_STRUCT(Object_089C9834_result, 0x10) {
    GT_STRUCT_BEGIN(Object_089C9834_result, 0x10)
    GT_MEMBER(u32, callback, 0x4);
    GT_MEMBER(Ptr<Object_089C9834_result>, fC, 0xc);
};

GT_STRUCT(Object_089C99DC_defaults, 0x20) {
    GT_STRUCT_BEGIN(Object_089C99DC_defaults, 0x20)
    GT_MEMBER(u32[7], default_values, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089C99DC_node, 0x10) {
    GT_STRUCT_BEGIN(Object_089C99DC_node, 0x10)
    GT_MEMBER(u32, callback, 0x4);
    GT_MEMBER(Ptr<Object_089C99DC_node>, next, 0xc);
};

GT_STRUCT(Object_089C9CE4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C9CE4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089C9CE4_lock, 0x4) {
    GT_STRUCT_BEGIN(Object_089C9CE4_lock, 0x4)
    GT_MEMBER(Ptr<Object_089C9CE4_lock_0>, method_table, 0x0);
};

GT_STRUCT(Object_089C9CE4_lock_0, 0x120) {
    GT_STRUCT_BEGIN(Object_089C9CE4_lock_0, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_089C9CE4_object, 0xc) {
    GT_STRUCT_BEGIN(Object_089C9CE4_object, 0xc)
    GT_MEMBER(u32, callback, 0x8);
};

GT_STRUCT(Object_089C9F24_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089C9F24_1, 0x4)
    GT_MEMBER(u32, object_handle, 0x0);
};

GT_STRUCT(Object_089CA118_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089CA118_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_089CA288_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089CA288_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089CA474_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089CA474_3, 0x8)
    GT_MEMBER(Ptr<Object_089CA474_inner_v2>, f0, 0x0);
    GT_MEMBER(Ptr<Object_089CA474_inner>, f4, 0x4);
};

GT_STRUCT(Object_089CA474_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_089CA474_inner, 0x4)
    GT_MEMBER(Ptr<Object_089CA474_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089CA474_inner_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089CA474_inner_v2, 0x4)
    GT_MEMBER(Ptr<Object_089CA474_vtable_v2>, f0, 0x0);
};

GT_STRUCT(Object_089CA474_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_089CA474_vtable, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089CA474_vtable_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_089CA474_vtable_v2, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089CA704, 0x124) {
    GT_STRUCT_BEGIN(Object_089CA704, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_089CA70C, 0x124) {
    GT_STRUCT_BEGIN(Object_089CA70C, 0x124)
    GT_MEMBER(u32, count, 0x120);
};

GT_STRUCT(Object_089CA724_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089CA724_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089CA724_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089CA724_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089CA724_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089CA724_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089CB0C0_found, 0x18) {
    GT_STRUCT_BEGIN(Object_089CB0C0_found, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089CBF68, 0x0) {
    GT_STRUCT_BEGIN(Object_089CBF68, 0x0)
};

GT_STRUCT(Object_089CBF70, 0x1c) {
    GT_STRUCT_BEGIN(Object_089CBF70, 0x1c)
    GT_MEMBER(Ptr<Object_08989264_table>, method_table, 0x0);
    GT_MEMBER(u32, string, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, text, 0x14);
};

GT_STRUCT(Object_089CBFD4, 0x1c) {
    GT_STRUCT_BEGIN(Object_089CBFD4, 0x1c)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089CC7A8, 0x24) {
    GT_STRUCT_BEGIN(Object_089CC7A8, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089CC8DC_1, 0x18c) {
    GT_STRUCT_BEGIN(Object_089CC8DC_1, 0x18c)
    GT_MEMBER(u32, update_notify, 0x17c);
};

GT_STRUCT(Object_089CC908_1, 0x190) {
    GT_STRUCT_BEGIN(Object_089CC908_1, 0x190)
    GT_MEMBER(u32, visible_notify, 0x180);
};

GT_STRUCT(Object_089CC934_1, 0x194) {
    GT_STRUCT_BEGIN(Object_089CC934_1, 0x194)
    GT_MEMBER(u32, focus_notify, 0x184);
};

GT_STRUCT(Object_089CCA00_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089CCA00_2, 0x4)
    GT_MEMBER(Ptr<Object_089CCA00_2_0>, method_table, 0x0);
};

GT_STRUCT(Object_089CCA00_2_0, 0x11c) {
    GT_STRUCT_BEGIN(Object_089CCA00_2_0, 0x11c)
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_089CCA5C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089CCA5C_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089CCA5C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089CCA5C_object, 0x4)
    GT_MEMBER(u32, slot_table, 0x0);
};

GT_STRUCT(Object_089CCA5C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089CCA5C_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089CCA98, 0x1c5) {
    GT_STRUCT_BEGIN(Object_089CCA98, 0x1c5)
    GT_MEMBER(u8, f1C4, 0x1c4);
};

GT_STRUCT(Object_089CD060_present, 0x4) {
    GT_STRUCT_BEGIN(Object_089CD060_present, 0x4)
    GT_MEMBER(Ptr<Object_089D291C_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_089CD1B8, 0x124) {
    GT_STRUCT_BEGIN(Object_089CD1B8, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_089CD1D4, 0x124) {
    GT_STRUCT_BEGIN(Object_089CD1D4, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_089CD2C8_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_089CD2C8_2, 0x2c)
    GT_MEMBER(u32, key, 0x28);
};

GT_STRUCT(Object_089CD580_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089CD580_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089CD884_1, 0x150) {
    GT_STRUCT_BEGIN(Object_089CD884_1, 0x150)
    GT_MEMBER(u32, flags, 0x14c);
};

GT_STRUCT(Object_089CDFC4_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089CDFC4_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089CE1F4_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_089CE1F4_entry, 0x4)
    GT_MEMBER(Ptr<Object_089CE1F4_table>, table, 0x0);
};

GT_STRUCT(Object_089CE1F4_table, 0x4) {
    GT_STRUCT_BEGIN(Object_089CE1F4_table, 0x4)
    GT_MEMBER(u32, active_element, 0x0);
};

GT_STRUCT(Object_089CE508_node, 0x24) {
    GT_STRUCT_BEGIN(Object_089CE508_node, 0x24)
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_089CE694_node, 0x24) {
    GT_STRUCT_BEGIN(Object_089CE694_node, 0x24)
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_089CE964_given, 0x22) {
    GT_STRUCT_BEGIN(Object_089CE964_given, 0x22)
    GT_MEMBER(u16, f20, 0x20);
};

GT_STRUCT(Object_089CEAE8_node, 0x24) {
    GT_STRUCT_BEGIN(Object_089CEAE8_node, 0x24)
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_089CEC74_node, 0x24) {
    GT_STRUCT_BEGIN(Object_089CEC74_node, 0x24)
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_089CEE00_node, 0x24) {
    GT_STRUCT_BEGIN(Object_089CEE00_node, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089CEF8C_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089CEF8C_node, 0x18)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089CEFE8_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_089CEFE8_entry, 0x4)
    GT_MEMBER(Ptr<Object_089CEFE8_table>, table, 0x0);
};

GT_STRUCT(Object_089CEFE8_table, 0x4) {
    GT_STRUCT_BEGIN(Object_089CEFE8_table, 0x4)
    GT_MEMBER(u32, active_element, 0x0);
};

GT_STRUCT(Object_089CF330_element, 0x4) {
    GT_STRUCT_BEGIN(Object_089CF330_element, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089CF330_found, 0x10) {
    GT_STRUCT_BEGIN(Object_089CF330_found, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089CF330_given, 0x10) {
    GT_STRUCT_BEGIN(Object_089CF330_given, 0x10)
    GT_MEMBER(Object_089CF330_element, fC, 0xc);
};

GT_STRUCT(Object_089CF584_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_089CF584_entry, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089CF6D4_3, 0xc) {
    GT_STRUCT_BEGIN(Object_089CF6D4_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089CF7C8_found, 0x22) {
    GT_STRUCT_BEGIN(Object_089CF7C8_found, 0x22)
    GT_MEMBER(s16, flags, 0x20);
};

GT_STRUCT(Object_089CFDA0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089CFDA0_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089CFE68_current, 0x8) {
    GT_STRUCT_BEGIN(Object_089CFE68_current, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089CFE68_element, 0x1c) {
    GT_STRUCT_BEGIN(Object_089CFE68_element, 0x1c)
    GT_MEMBER(u32[1], fC, 0xc);
};

GT_STRUCT(Object_089CFE68_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089CFE68_source, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089CFE68_surplus, 0x8) {
    GT_STRUCT_BEGIN(Object_089CFE68_surplus, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(mManager, 0x80) {
    GT_STRUCT_BEGIN(mManager, 0x80)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0896BF44, map, 0x14);
    GT_MEMBER(u32, holder, 0x38);
    GT_MEMBER(u32, class_list, 0x40);
    GT_MEMBER(u8, f44, 0x44);
    GT_MEMBER(u8, f45, 0x45);
    GT_MEMBER(u8, f46, 0x46);
    GT_MEMBER(u8, f47, 0x47);
    GT_MEMBER(Object_08C01C34, ring, 0x48);
};

GT_STRUCT(mMotionEvent, 0x2c) {
    GT_STRUCT_BEGIN(mMotionEvent, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mMoveActor, 0xe0) {
    GT_STRUCT_BEGIN(mMoveActor, 0xe0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, target_object, 0x78);
    GT_MEMBER(Object_089C1A1C_1, base_box, 0x80);
    GT_MEMBER(Object_089C1A1C_1, scaled_box, 0x90);
    GT_MEMBER(float, factor, 0xa0);
    GT_MEMBER(Vector4, rectangle, 0xb0);
    GT_MEMBER(float, current_amount, 0xc0);
    GT_MEMBER(float, ratio, 0xc4);
    GT_MEMBER(u8, use_offset, 0xc8);
    GT_MEMBER(u8, repeat, 0xc9);
    GT_MEMBER(u8, linear, 0xca);
    GT_MEMBER(u8, flip, 0xcb);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(Vector4, fD0, 0xd0);
};

}  // namespace gt::game
