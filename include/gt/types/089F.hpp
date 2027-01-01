// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089F0054, 0x24c) {
    GT_STRUCT_BEGIN(Object_089F0054, 0x24c)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, string, 0x23c);
};

GT_STRUCT(Object_089F0450_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F0450_1, 0x4)
    GT_MEMBER(Ptr<Object_089F0450_table>, method_table, 0x0);
};

GT_STRUCT(Object_089F0450_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089F0450_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089F059C, 0x254) {
    GT_STRUCT_BEGIN(Object_089F059C, 0x254)
    GT_MEMBER(u32, tail_length, 0x250);
};

GT_STRUCT(Object_089F0650, 0x250) {
    GT_STRUCT_BEGIN(Object_089F0650, 0x250)
    GT_MEMBER(u32, head_ratio, 0x24c);
};

GT_STRUCT(Object_089F07B8, 0x238) {
    GT_STRUCT_BEGIN(Object_089F07B8, 0x238)
    GT_MEMBER(u32, line_width, 0x234);
};

GT_STRUCT(Object_089F0920, 0x258) {
    GT_STRUCT_BEGIN(Object_089F0920, 0x258)
    GT_MEMBER(u32, tail_ratio, 0x254);
};

GT_STRUCT(Object_089F09F4, 0x18) {
    GT_STRUCT_BEGIN(Object_089F09F4, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B0B06C, fC, 0xc);
};

GT_STRUCT(Object_089F0AF4, 0x28) {
    GT_STRUCT_BEGIN(Object_089F0AF4, 0x28)
    GT_MEMBER(Object_08A3D710, gpb_file, 0xc);
};

GT_STRUCT(Object_089F0B04, 0x0) {
    GT_STRUCT_BEGIN(Object_089F0B04, 0x0)
};

GT_STRUCT(Object_089F0B04_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089F0B04_3, 0x4)
    GT_MEMBER(u32, size, 0x0);
};

GT_STRUCT(Object_089F0B0C, 0x0) {
    GT_STRUCT_BEGIN(Object_089F0B0C, 0x0)
};

GT_STRUCT(Object_089F0C90_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_089F0C90_listener, 0x4)
    GT_MEMBER(Ptr<Object_089F0C90_table>, f0, 0x0);
};

GT_STRUCT(Object_089F0C90_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_089F0C90_table, 0xd0)
    GT_MEMBER(u32, notify_listener, 0xcc);
};

GT_STRUCT(Object_089F0D34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F0D34_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F1060, 0x0) {
    GT_STRUCT_BEGIN(Object_089F1060, 0x0)
};

GT_STRUCT(Object_089F1060_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F1060_1, 0x4)
    GT_MEMBER(u32, held_object, 0x0);
};

GT_STRUCT(Object_089F107C, 0x24) {
    GT_STRUCT_BEGIN(Object_089F107C, 0x24)
    GT_MEMBER(u32, slot_array, 0x20);
};

GT_STRUCT(Object_089F1120_range, 0xc) {
    GT_STRUCT_BEGIN(Object_089F1120_range, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089F1550_list, 0x8) {
    GT_STRUCT_BEGIN(Object_089F1550_list, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, end, 0x4);
};

GT_STRUCT(Object_089F1550, 0x28) {
    GT_STRUCT_BEGIN(Object_089F1550, 0x28)
    GT_MEMBER(Object_089F1550_list, holder_list, 0x20);
};

GT_STRUCT(Object_089F172C, 0x0) {
    GT_STRUCT_BEGIN(Object_089F172C, 0x0)
};

GT_STRUCT(Object_089F1734, 0x0) {
    GT_STRUCT_BEGIN(Object_089F1734, 0x0)
};

GT_STRUCT(Object_089F173C, 0x0) {
    GT_STRUCT_BEGIN(Object_089F173C, 0x0)
};

GT_STRUCT(Object_089F1744, 0x0) {
    GT_STRUCT_BEGIN(Object_089F1744, 0x0)
};

GT_STRUCT(Object_089F174C, 0x0) {
    GT_STRUCT_BEGIN(Object_089F174C, 0x0)
};

GT_STRUCT(Object_089F1754, 0x0) {
    GT_STRUCT_BEGIN(Object_089F1754, 0x0)
};

GT_STRUCT(Object_089F175C, 0x0) {
    GT_STRUCT_BEGIN(Object_089F175C, 0x0)
};

GT_STRUCT(Object_089F1764, 0x0) {
    GT_STRUCT_BEGIN(Object_089F1764, 0x0)
};

GT_STRUCT(Object_089F177C_table, 0x234) {
    GT_STRUCT_BEGIN(Object_089F177C_table, 0x234)
    GT_MEMBER(u32, refresh_method, 0x230);
};

GT_STRUCT(Object_089F17B0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089F17B0_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089F17B0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089F17B0_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F17B0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089F17B0_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089F1AEC_2, 0x20) {
    GT_STRUCT_BEGIN(Object_089F1AEC_2, 0x20)
    GT_MEMBER(Ptr<Object_089F1AEC_2_0>, query_source, 0x0);
    GT_MEMBER(u32, image_width, 0x18);
    GT_MEMBER(u32, image_height, 0x1c);
};

GT_STRUCT(Object_089F1AEC_2_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_089F1AEC_2_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_089F1AEC_3, 0x10) {
    GT_STRUCT_BEGIN(Object_089F1AEC_3, 0x10)
    GT_MEMBER(float, left, 0x0);
    GT_MEMBER(float, top, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089F2028_2, 0x20) {
    GT_STRUCT_BEGIN(Object_089F2028_2, 0x20)
    GT_MEMBER(u16, item_width, 0x12);
    GT_MEMBER(u16, item_height, 0x14);
    GT_MEMBER(float, scale_a, 0x18);
    GT_MEMBER(float, scale_b, 0x1c);
};

GT_STRUCT(Object_089F240C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F240C_1, 0x4)
    GT_MEMBER(u32, tree, 0x0);
};

GT_STRUCT(Object_089F2DC8, 0x23c) {
    GT_STRUCT_BEGIN(Object_089F2DC8, 0x23c)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f22C, 0x22c);
};

GT_STRUCT(Object_089F2E30, 0x240) {
    GT_STRUCT_BEGIN(Object_089F2E30, 0x240)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, path, 0x230);
};

GT_STRUCT(Object_089F2E98, 0x244) {
    GT_STRUCT_BEGIN(Object_089F2E98, 0x244)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f234, 0x234);
};

GT_STRUCT(Object_089F2F68, 0x24c) {
    GT_STRUCT_BEGIN(Object_089F2F68, 0x24c)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f23C, 0x23c);
};

GT_STRUCT(Object_089F2FD0, 0x250) {
    GT_STRUCT_BEGIN(Object_089F2FD0, 0x250)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, path, 0x240);
};

GT_STRUCT(Object_089F3038, 0x254) {
    GT_STRUCT_BEGIN(Object_089F3038, 0x254)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, path, 0x244);
};

GT_STRUCT(Object_089F30A0, 0x258) {
    GT_STRUCT_BEGIN(Object_089F30A0, 0x258)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f248, 0x248);
};

GT_STRUCT(Object_089F4640_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089F4640_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089F51E4, 0x24) {
    GT_STRUCT_BEGIN(Object_089F51E4, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u16, width, 0x12);
    GT_MEMBER(u16, height, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_089F528C_object>, held_object, 0x20);
};

GT_STRUCT(Object_089F5230_texture, 0x20) {
    GT_STRUCT_BEGIN(Object_089F5230_texture, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089F527C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F527C_1, 0x4)
    GT_MEMBER(Ptr<Object_089F527C_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089F527C_vtable, 0x180) {
    GT_STRUCT_BEGIN(Object_089F527C_vtable, 0x180)
    GT_MEMBER(u32, method, 0x17c);
};

GT_STRUCT(Object_089F528C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089F528C_object, 0x4)
    GT_MEMBER(Ptr<Object_089F528C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089F528C_object_0, 0x17c) {
    GT_STRUCT_BEGIN(Object_089F528C_object_0, 0x17c)
    GT_MEMBER(u32, f178, 0x178);
};

GT_STRUCT(Object_089F531C_1, 0x150) {
    GT_STRUCT_BEGIN(Object_089F531C_1, 0x150)
    GT_MEMBER(Ptr<Object_089F528C_object>, held_object, 0x14c);
};

GT_STRUCT(Object_089F5480_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089F5480_2, 0x4)
    GT_MEMBER(Ptr<Object_089F5480_table>, target_table, 0x0);
};

GT_STRUCT(Object_089F5480_table, 0x204) {
    GT_STRUCT_BEGIN(Object_089F5480_table, 0x204)
    GT_MEMBER(u32, target, 0x200);
};

GT_STRUCT(Object_089F5508_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F5508_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F5660_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089F5660_3, 0x8)
    GT_MEMBER(Object_0880B184_2, widget_holder, 0x4);
};

GT_STRUCT(Object_089F5660_target, 0x20) {
    GT_STRUCT_BEGIN(Object_089F5660_target, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089F5660_target_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_089F5660_target_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089F5948_2, 0x8) {
    GT_STRUCT_BEGIN(Object_089F5948_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089F5AD4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089F5AD4_2, 0x4)
    GT_MEMBER(Ptr<Object_089F5AD4_table>, target_table, 0x0);
};

GT_STRUCT(Object_089F5AD4_table, 0x200) {
    GT_STRUCT_BEGIN(Object_089F5AD4_table, 0x200)
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_089F5B5C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F5B5C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F5BC8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F5BC8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F5CB4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089F5CB4_3, 0x8)
    GT_MEMBER(Object_0880B184_2, widget_holder, 0x4);
};

GT_STRUCT(Object_089F5CB4_object, 0x20) {
    GT_STRUCT_BEGIN(Object_089F5CB4_object, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089F5CB4_object_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_089F5CB4_object_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089F6270_table, 0x1ac) {
    GT_STRUCT_BEGIN(Object_089F6270_table, 0x1ac)
    GT_MEMBER(u32, refresh_item, 0x1a0);
    GT_MEMBER(u32, refresh_item_arg, 0x1a8);
};

GT_STRUCT(Object_089F6300_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089F6300_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089F6300_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6300_object, 0x4)
    GT_MEMBER(u32, slot_table, 0x0);
};

GT_STRUCT(Object_089F6300_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6300_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089F633C_1, 0x9c) {
    GT_STRUCT_BEGIN(Object_089F633C_1, 0x9c)
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(Ptr<Object_089F633C_f1>, first_child, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u8, f98, 0x98);
    GT_MEMBER(u8, f99, 0x99);
};

GT_STRUCT(Object_089F633C_f1, 0x58) {
    GT_STRUCT_BEGIN(Object_089F633C_f1, 0x58)
    GT_MEMBER(Ptr<Object_089F633C_f1>, next_child, 0x54);
};

GT_STRUCT(Object_089F6624, 0x8c) {
    GT_STRUCT_BEGIN(Object_089F6624, 0x8c)
    GT_MEMBER(float, f88, 0x88);
};

GT_STRUCT(Object_089F663C, 0x8c) {
    GT_STRUCT_BEGIN(Object_089F663C, 0x8c)
    GT_MEMBER(float, reference_value, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, ratio, 0x88);
};

GT_STRUCT(Object_089F6AE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6AE8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F6C34_3, 0xc) {
    GT_STRUCT_BEGIN(Object_089F6C34_3, 0xc)
    GT_MEMBER(Object_0880B184_2, widget_holder, 0x0);
    GT_MEMBER(Ptr<Object_089F6C34_object>, f4, 0x4);
    GT_MEMBER(Ptr<Object_089F6C34_object_v2>, f8, 0x8);
};

GT_STRUCT(Object_089F6C34_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6C34_object, 0x4)
    GT_MEMBER(Ptr<Object_089F6C34_table>, f0, 0x0);
};

GT_STRUCT(Object_089F6C34_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6C34_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_089F6C34_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_089F6C34_table, 0x58) {
    GT_STRUCT_BEGIN(Object_089F6C34_table, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089F6C34_table_v2, 0x58) {
    GT_STRUCT_BEGIN(Object_089F6C34_table_v2, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089F6C34_table_v3, 0x1ac) {
    GT_STRUCT_BEGIN(Object_089F6C34_table_v3, 0x1ac)
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_089F6C34_table_v4, 0x1a4) {
    GT_STRUCT_BEGIN(Object_089F6C34_table_v4, 0x1a4)
    GT_MEMBER(u32, f1A0, 0x1a0);
};

GT_STRUCT(Object_089F6C34_table_v5, 0x1ac) {
    GT_STRUCT_BEGIN(Object_089F6C34_table_v5, 0x1ac)
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_089F6C34_widget, 0x84) {
    GT_STRUCT_BEGIN(Object_089F6C34_widget, 0x84)
    GT_MEMBER(float, f80, 0x80);
};

GT_STRUCT(Object_089F6C34_widget_v2, 0x88) {
    GT_STRUCT_BEGIN(Object_089F6C34_widget_v2, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_089F6C34_widget_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6C34_widget_v3, 0x4)
    GT_MEMBER(Ptr<Object_089F6C34_table_v3>, f0, 0x0);
};

GT_STRUCT(Object_089F6C34_widget_v4, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6C34_widget_v4, 0x4)
    GT_MEMBER(Ptr<Object_089F6C34_table_v4>, f0, 0x0);
};

GT_STRUCT(Object_089F6C34_widget_v5, 0x4) {
    GT_STRUCT_BEGIN(Object_089F6C34_widget_v5, 0x4)
    GT_MEMBER(Ptr<Object_089F6C34_table_v5>, f0, 0x0);
};

GT_STRUCT(Object_089F6EF0_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089F6EF0_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089F7540_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F7540_1, 0x4)
    GT_MEMBER(Ptr<Object_089F7540_table>, f0, 0x0);
};

GT_STRUCT(Object_089F7540_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089F7540_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089F78A4_0, 0x1cc) {
    GT_STRUCT_BEGIN(Object_089F78A4_0, 0x1cc)
    GT_MEMBER(u32, f1C8, 0x1c8);
};

GT_STRUCT(Object_089F78CC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089F78CC_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089F78CC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089F78CC_object, 0x4)
    GT_MEMBER(u32, slot_table, 0x0);
};

GT_STRUCT(Object_089F78CC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089F78CC_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089F7908, 0x40) {
    GT_STRUCT_BEGIN(Object_089F7908, 0x40)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089F7908_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089F7908_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089F7908_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089F7908_object, 0x4)
    GT_MEMBER(u32, slot_table, 0x0);
};

GT_STRUCT(Object_089F7908_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089F7908_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089F7B14_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089F7B14_object, 0x4)
    GT_MEMBER(Ptr<Object_089F7B14_table>, method_table, 0x0);
};

GT_STRUCT(Object_089F7B14_result, 0x4) {
    GT_STRUCT_BEGIN(Object_089F7B14_result, 0x4)
    GT_MEMBER(Ptr<Object_089F7B14_resultTable>, f0, 0x0);
};

GT_STRUCT(Object_089F7B14_resultTable, 0x28) {
    GT_STRUCT_BEGIN(Object_089F7B14_resultTable, 0x28)
    GT_MEMBER(u32, answer_method, 0x24);
};

GT_STRUCT(Object_089F7B14_table, 0x28) {
    GT_STRUCT_BEGIN(Object_089F7B14_table, 0x28)
    GT_MEMBER(u32, make_method, 0x24);
};

GT_STRUCT(Object_089F7BD4, 0xac) {
    GT_STRUCT_BEGIN(Object_089F7BD4, 0xac)
    GT_MEMBER(Ptr<Object_089F7BD4_A8>, fA8, 0xa8);
};

GT_STRUCT(Object_089F7BD4_A8, 0x60) {
    GT_STRUCT_BEGIN(Object_089F7BD4_A8, 0x60)
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_089F7C44, 0xac) {
    GT_STRUCT_BEGIN(Object_089F7C44, 0xac)
    GT_MEMBER(Ptr<Object_089F7C44_A8>, fA8, 0xa8);
};

GT_STRUCT(Object_089F7C44_A8, 0x70) {
    GT_STRUCT_BEGIN(Object_089F7C44_A8, 0x70)
    GT_MEMBER(Object_089F9B34, f30, 0x30);
};

GT_STRUCT(Object_089F7D1C, 0xac) {
    GT_STRUCT_BEGIN(Object_089F7D1C, 0xac)
    GT_MEMBER(Ptr<Object_089F7D1C_A8>, fA8, 0xa8);
};

GT_STRUCT(Object_089F7D1C_A8, 0x60) {
    GT_STRUCT_BEGIN(Object_089F7D1C_A8, 0x60)
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_089F7D30, 0xac) {
    GT_STRUCT_BEGIN(Object_089F7D30, 0xac)
    GT_MEMBER(Ptr<Object_089F7D30_A8>, fA8, 0xa8);
};

GT_STRUCT(Object_089F7D30_A8, 0x70) {
    GT_STRUCT_BEGIN(Object_089F7D30_A8, 0x70)
    GT_MEMBER(Object_089F9B34, f30, 0x30);
};

GT_STRUCT(Object_089F7E5C, 0x4) {
    GT_STRUCT_BEGIN(Object_089F7E5C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F7F64_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_089F7F64_answer, 0x4)
    GT_MEMBER(Ptr<Object_089F7F64_answer_0>, slot_source, 0x0);
};

GT_STRUCT(Object_089F7F64_answer_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089F7F64_answer_0, 0x40)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089F7F64_k, 0x0) {
    GT_STRUCT_BEGIN(Object_089F7F64_k, 0x0)
};

GT_STRUCT(Object_089F7F64_r, 0x14) {
    GT_STRUCT_BEGIN(Object_089F7F64_r, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089F7F64_r_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_089F7F64_r_v2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089F89E4_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089F89E4_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089F8A88_record, 0x18) {
    GT_STRUCT_BEGIN(Object_089F8A88_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089F8D94, 0xb0) {
    GT_STRUCT_BEGIN(Object_089F8D94, 0xb0)
    GT_MEMBER(Ptr<Object_089F8D94_base>, fA8, 0xa8);
    GT_MEMBER(u32, end, 0xac);
};

GT_STRUCT(Object_089F8D94_base, 0x60) {
    GT_STRUCT_BEGIN(Object_089F8D94_base, 0x60)
    GT_MEMBER(u32, is_start, 0x8);
    GT_MEMBER(Object_089F9B34, start_value, 0x20);
};

GT_STRUCT(Object_089F8E98, 0xb0) {
    GT_STRUCT_BEGIN(Object_089F8E98, 0xb0)
    GT_MEMBER(Ptr<Object_089F8E98_base>, fA8, 0xa8);
    GT_MEMBER(u32, end, 0xac);
};

GT_STRUCT(Object_089F8E98_base, 0x70) {
    GT_STRUCT_BEGIN(Object_089F8E98_base, 0x70)
    GT_MEMBER(u32, is_start, 0x8);
    GT_MEMBER(Object_089F9B34, end_value, 0x30);
};

GT_STRUCT(Object_089F9234_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F9234_1, 0x4)
    GT_MEMBER(Ptr<Object_089F9234_table>, method_table, 0x0);
};

GT_STRUCT(Object_089F9234_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089F9234_table, 0xc)
    GT_MEMBER(u32, set_end_values, 0x8);
};

GT_STRUCT(Object_089F9308_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089F9308_1, 0x4)
    GT_MEMBER(Ptr<Object_089F9308_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089F9308_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089F9308_vtable, 0xc)
    GT_MEMBER(u32, set_start_values, 0x8);
};

GT_STRUCT(Object_089F9B24, 0x10) {
    GT_STRUCT_BEGIN(Object_089F9B24, 0x10)
    GT_MEMBER(Ptr<Object_089FAEC0_first>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, cached_value, 0xc);
};

GT_STRUCT(Object_089F9B44, 0x4) {
    GT_STRUCT_BEGIN(Object_089F9B44, 0x4)
    GT_MEMBER(u32, record_base, 0x0);
};

GT_STRUCT(Object_089F9B64, 0x4) {
    GT_STRUCT_BEGIN(Object_089F9B64, 0x4)
    GT_MEMBER(u32, record_base, 0x0);
};

GT_STRUCT(Object_089F9BB8, 0x8) {
    GT_STRUCT_BEGIN(Object_089F9BB8, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_089F9D1C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_089F9D1C_table, 0x8)
    GT_MEMBER(Ptr<Object_08C0DC90>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089F9D80, 0x10) {
    GT_STRUCT_BEGIN(Object_089F9D80, 0x10)
    GT_MEMBER(Ptr<Object_08BE6028>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BE6028>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089F9D80_1, 0x14) {
    GT_STRUCT_BEGIN(Object_089F9D80_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089F9F7C_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089F9F7C_node, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089FA008, 0x10) {
    GT_STRUCT_BEGIN(Object_089FA008, 0x10)
    GT_MEMBER(Ptr<Object_08BE6028>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BE6028>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089FA130, 0x10) {
    GT_STRUCT_BEGIN(Object_089FA130, 0x10)
    GT_MEMBER(Ptr<Object_08BE6028>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BE6028>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089FA130_1, 0x14) {
    GT_STRUCT_BEGIN(Object_089FA130_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FA1F4, 0x10) {
    GT_STRUCT_BEGIN(Object_089FA1F4, 0x10)
    GT_MEMBER(Ptr<Object_08BE6028>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089FA1F4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_089FA1F4_1, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_089FA30C, 0x10) {
    GT_STRUCT_BEGIN(Object_089FA30C, 0x10)
    GT_MEMBER(Ptr<Object_08BE6028>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, extra, 0xc);
};

GT_STRUCT(Object_089FA30C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089FA30C_1, 0x10)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089FA398_1, 0x8) {
    GT_STRUCT_BEGIN(Object_089FA398_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_089FA424_record, 0x14) {
    GT_STRUCT_BEGIN(Object_089FA424_record, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FA424_slot_element_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_089FA424_slot_element_at_, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FA8B4_given, 0x14) {
    GT_STRUCT_BEGIN(Object_089FA8B4_given, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FAE20, 0x10) {
    GT_STRUCT_BEGIN(Object_089FAE20, 0x10)
    GT_MEMBER(Ptr<Object_089FAE20_begin>, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089FAE20_2, 0x14) {
    GT_STRUCT_BEGIN(Object_089FAE20_2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FAE20_begin, 0x14) {
    GT_STRUCT_BEGIN(Object_089FAE20_begin, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FAE20_target, 0x14) {
    GT_STRUCT_BEGIN(Object_089FAE20_target, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FAEC0_first, 0x14) {
    GT_STRUCT_BEGIN(Object_089FAEC0_first, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FAFD4_2, 0x14) {
    GT_STRUCT_BEGIN(Object_089FAFD4_2, 0x14)
    GT_MEMBER(u32, extra, 0x10);
};

GT_STRUCT(Object_089FAFD4_element, 0x14) {
    GT_STRUCT_BEGIN(Object_089FAFD4_element, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089FB25C, 0x10) {
    GT_STRUCT_BEGIN(Object_089FB25C, 0x10)
    GT_MEMBER(Ptr<Object_08A0B050>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, entry_index, 0xc);
};

GT_STRUCT(Object_089FB5B4, 0x14) {
    GT_STRUCT_BEGIN(Object_089FB5B4, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(u32, elements, 0xc);
};

GT_STRUCT(Object_089FB5B4_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089FB5B4_vtable, 0xc)
    GT_MEMBER(u32, read_method, 0x8);
};

GT_STRUCT(Object_089FB990_at_whole, 0x8) {
    GT_STRUCT_BEGIN(Object_089FB990_at_whole, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089FC4B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FC4B8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FC900, 0x0) {
    GT_STRUCT_BEGIN(Object_089FC900, 0x0)
};

GT_STRUCT(Object_089FC908_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089FC908_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089FC908_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089FC908_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_089FC908_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089FC908_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089FCA10, 0x68) {
    GT_STRUCT_BEGIN(Object_089FCA10, 0x68)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_089FCA78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FCA78_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FCAE4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FCAE4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FD0D8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089FD0D8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FD3F4_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089FD3F4_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089FD58C, 0x4) {
    GT_STRUCT_BEGIN(Object_089FD58C, 0x4)
    GT_MEMBER(Ptr<Object_089FD58C_result>, next, 0x0);
};

GT_STRUCT(Object_089FD58C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_089FD58C_result, 0x4)
    GT_MEMBER(Ptr<Object_089FD58C_result>, f0, 0x0);
};

GT_STRUCT(Object_089FD5AC_item, 0x1c) {
    GT_STRUCT_BEGIN(Object_089FD5AC_item, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089FD5AC_other, 0x1c) {
    GT_STRUCT_BEGIN(Object_089FD5AC_other, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089FD6E0, 0x0) {
    GT_STRUCT_BEGIN(Object_089FD6E0, 0x0)
};

GT_STRUCT(Object_089FD6E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FD6E0_1, 0x4)
    GT_MEMBER(Ptr<Object_089FD6E0_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_089FD6E0_1_0, 0x28) {
    GT_STRUCT_BEGIN(Object_089FD6E0_1_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_089FD6E0_type, 0x8) {
    GT_STRUCT_BEGIN(Object_089FD6E0_type, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089FD794, 0x14) {
    GT_STRUCT_BEGIN(Object_089FD794, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08BF913C, list, 0x4);
};

GT_STRUCT(Object_089FD794_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089FD794_node, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089FD8B0_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_089FD8B0_inner, 0x4)
    GT_MEMBER(Ptr<Object_089FD8B0_table>, method_table, 0x0);
};

GT_STRUCT(Object_089FD8B0_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089FD8B0_node, 0x18)
    GT_MEMBER(Ptr<Object_089FD8B0_inner>, f14, 0x14);
};

GT_STRUCT(Object_089FD8B0_table, 0x8) {
    GT_STRUCT_BEGIN(Object_089FD8B0_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_089FD978, 0x1c) {
    GT_STRUCT_BEGIN(Object_089FD978, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089FDA44_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FDA44_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FDAD0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FDAD0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FDFC4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089FDFC4_2, 0x4)
    GT_MEMBER(Ptr<Object_089FDFC4_table>, table, 0x0);
};

GT_STRUCT(Object_089FDFC4_table, 0x1e8) {
    GT_STRUCT_BEGIN(Object_089FDFC4_table, 0x1e8)
    GT_MEMBER(u32, target, 0x1e4);
};

GT_STRUCT(Object_089FE120_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FE120_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FE4F8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089FE4F8_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089FE4F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089FE4F8_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_089FE4F8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089FE4F8_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FE534, 0x12c) {
    GT_STRUCT_BEGIN(Object_089FE534, 0x12c)
    GT_MEMBER(u8, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
};

GT_STRUCT(Object_089FE534_1, 0x12c) {
    GT_STRUCT_BEGIN(Object_089FE534_1, 0x12c)
    GT_MEMBER(u8, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
};

GT_STRUCT(Object_089FE71C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FE71C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FE788_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FE788_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FEC18_state, 0x18) {
    GT_STRUCT_BEGIN(Object_089FEC18_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089FEF70_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FEF70_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FF214_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089FF214_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089FF214_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089FF214_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FF214_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089FF214_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089FF250, 0x8c) {
    GT_STRUCT_BEGIN(Object_089FF250, 0x8c)
    GT_MEMBER(Object_089B8F38, reference, 0x78);
};

GT_STRUCT(Object_089FF394_child, 0x58) {
    GT_STRUCT_BEGIN(Object_089FF394_child, 0x58)
    GT_MEMBER(Ptr<Object_089FF394_child_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_089FF394_child>, next_sibling, 0x54);
};

GT_STRUCT(Object_089FF394_child_0, 0x130) {
    GT_STRUCT_BEGIN(Object_089FF394_child_0, 0x130)
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_089FF3E0, 0x9c) {
    GT_STRUCT_BEGIN(Object_089FF3E0, 0x9c)
    GT_MEMBER(Ptr<Object_089FF3E0_child>, f84, 0x84);
    GT_MEMBER(u8, f98, 0x98);
};

GT_STRUCT(Object_089FF3E0_child, 0x58) {
    GT_STRUCT_BEGIN(Object_089FF3E0_child, 0x58)
    GT_MEMBER(Ptr<Object_089FF3E0_child>, next_sibling, 0x54);
};

GT_STRUCT(Object_089FF4A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FF4A0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FF7F4_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089FF7F4_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_089FF7F4_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089FF7F4_object_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_089FF7F4_object_v3, 0x4)
    GT_MEMBER(Ptr<Object_089FF7F4_vtable_v2>, f0, 0x0);
};

GT_STRUCT(Object_089FF7F4_vtable, 0x1cc) {
    GT_STRUCT_BEGIN(Object_089FF7F4_vtable, 0x1cc)
    GT_MEMBER(u32, f1C8, 0x1c8);
};

GT_STRUCT(Object_089FF7F4_vtable_v2, 0x1cc) {
    GT_STRUCT_BEGIN(Object_089FF7F4_vtable_v2, 0x1cc)
    GT_MEMBER(u32, f1C8, 0x1c8);
};

GT_STRUCT(Object_089FF904_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089FF904_3, 0x8)
    GT_MEMBER(Object_08969500_3, f0, 0x0);
    GT_MEMBER(Object_08969500_3, second_holder, 0x4);
};

GT_STRUCT(Object_089FFB74_object, 0x94) {
    GT_STRUCT_BEGIN(Object_089FFB74_object, 0x94)
    GT_MEMBER(Object_089B8804, child, 0x78);
};

GT_STRUCT(Object_089FFF6C_state, 0x18) {
    GT_STRUCT_BEGIN(Object_089FFF6C_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(mActor, 0x78) {
    GT_STRUCT_BEGIN(mActor, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, core_holder, 0x64);
};

GT_STRUCT(mCompositeActor, 0x9c) {
    GT_STRUCT_BEGIN(mCompositeActor, 0x9c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, type_id, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Object_089B8804, child_list, 0x78);
    GT_MEMBER(u32, loop_count, 0x94);
    GT_MEMBER(u8, f98, 0x98);
};

GT_STRUCT(mCrossingEvent, 0x24) {
    GT_STRUCT_BEGIN(mCrossingEvent, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mDBox, 0x140) {
    GT_STRUCT_BEGIN(mDBox, 0x140)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(Object_08A17B10, f120, 0x120);
};

GT_STRUCT(mEnterEvent, 0x24) {
    GT_STRUCT_BEGIN(mEnterEvent, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mEvent, 0x1c) {
    GT_STRUCT_BEGIN(mEvent, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mFBox, 0x120) {
    GT_STRUCT_BEGIN(mFBox, 0x120)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
    GT_MEMBER(Ptr<Object_08808D54>, fF8, 0xf8);
};

GT_STRUCT(mFaceColorInterpolator, 0xb8) {
    GT_STRUCT_BEGIN(mFaceColorInterpolator, 0xb8)
    GT_MEMBER(Ptr<Object_089F78A4_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, mode, 0x7c);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(Object_08BE5A78, records, 0xa8);
    GT_MEMBER(Ptr<Object_089F7F64_answer>, answer, 0xb4);
};

GT_STRUCT(mFadeActor, 0xa0) {
    GT_STRUCT_BEGIN(mFadeActor, 0xa0)
    GT_MEMBER(Ptr<Object_089F6270_table>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(Ptr<Object_08808D54>, widget, 0x78);
    GT_MEMBER(float, opacity, 0x7c);
    GT_MEMBER(float, start, 0x80);
    GT_MEMBER(float, end, 0x84);
    GT_MEMBER(float, scale, 0x88);
    GT_MEMBER(float, slope, 0x8c);
    GT_MEMBER(float, src_over, 0x90);
    GT_MEMBER(float, dest_over, 0x94);
    GT_MEMBER(u8, reversing, 0x98);
    GT_MEMBER(u8, repeat, 0x99);
    GT_MEMBER(Ptr<Object_08808D54>, stored_item, 0x9c);
};

GT_STRUCT(mFocusEnterEvent, 0x24) {
    GT_STRUCT_BEGIN(mFocusEnterEvent, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mFocusLeaveEvent, 0x24) {
    GT_STRUCT_BEGIN(mFocusLeaveEvent, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mFrameImageFace, 0x280) {
    GT_STRUCT_BEGIN(mFrameImageFace, 0x280)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f238, 0x238);
};

GT_STRUCT(mFunctionEvent, 0x2c) {
    GT_STRUCT_BEGIN(mFunctionEvent, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, holder, 0x1c);
    GT_MEMBER(u32, begin, 0x20);
    GT_MEMBER(u32, end, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

}  // namespace gt::game
