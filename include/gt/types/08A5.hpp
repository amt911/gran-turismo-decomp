// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A50038_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A50038_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A500D4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A500D4_1, 0xc)
    GT_MEMBER(u32, position, 0x4);
    GT_MEMBER(u32, size, 0x8);
};

GT_STRUCT(Object_08A50288, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A50288, 0x2c)
    GT_MEMBER(Ptr<Object_08A4F73C>, default_font, 0x8);
    GT_MEMBER(Ptr<Object_08A50F48>, child, 0xc);
    GT_MEMBER(Ptr<Object_08A4F73C>, current_font, 0x10);
    GT_MEMBER(Ptr<Object_08A506B8_node>, node, 0x20);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08A503C8, 0x10) {
    GT_STRUCT_BEGIN(Object_08A503C8, 0x10)
    GT_MEMBER(Ptr<Object_08A50FCC>, member, 0xc);
};

GT_STRUCT(Object_08A503E4, 0x10) {
    GT_STRUCT_BEGIN(Object_08A503E4, 0x10)
    GT_MEMBER(Ptr<Object_08A50F50>, member, 0xc);
};

GT_STRUCT(Object_08A50400, 0x38) {
    GT_STRUCT_BEGIN(Object_08A50400, 0x38)
    GT_MEMBER(u32, first_handle, 0x0);
    GT_MEMBER(u32, second_handle, 0x4);
    GT_MEMBER(Ptr<Object_08A4FC60>, second_font, 0x8);
    GT_MEMBER(Ptr<Object_08A50EC0>, first_font, 0xc);
    GT_MEMBER(Object_08C1CC2C, resource_tree, 0x14);
};

GT_STRUCT(Object_08A50634_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08A50634_1, 0x6)
    GT_MEMBER(u16, is_wide, 0x4);
};

GT_STRUCT(Object_08A50634_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A50634_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A50634_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A50634_slot, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08A5069C, 0x14) {
    GT_STRUCT_BEGIN(Object_08A5069C, 0x14)
    GT_MEMBER(Ptr<Object_08A5069C_object>, fallback_object, 0x8);
    GT_MEMBER(Ptr<Object_08A5069C_object>, active_object, 0x10);
};

GT_STRUCT(Object_08A5069C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5069C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A506B8_node, 0x14) {
    GT_STRUCT_BEGIN(Object_08A506B8_node, 0x14)
    GT_MEMBER(Ptr<Object_08A4F73C>, item, 0x10);
};

GT_STRUCT(Object_08A50758, 0x38) {
    GT_STRUCT_BEGIN(Object_08A50758, 0x38)
    GT_MEMBER(u32, source, 0x0);
    GT_MEMBER(Object_08C1CF0C, tree, 0x14);
};

GT_STRUCT(Object_08A508E0, 0x38) {
    GT_STRUCT_BEGIN(Object_08A508E0, 0x38)
    GT_MEMBER(Object_08C1CC2C, map, 0x14);
};

GT_STRUCT(Object_08A50A48_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08A50A48_result, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, next_link, 0xc);
    GT_MEMBER(u32, prev_link, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A50A48, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A50A48, 0x2c)
    GT_MEMBER(Object_08A50A48_result, node, 0x14);
};

GT_STRUCT(Object_08A50B8C_current, 0x10) {
    GT_STRUCT_BEGIN(Object_08A50B8C_current, 0x10)
    GT_MEMBER(float, scale, 0xc);
};

GT_STRUCT(Object_08A50B8C_table, 0x70) {
    GT_STRUCT_BEGIN(Object_08A50B8C_table, 0x70)
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_08A50CB0_global, 0x70) {
    GT_STRUCT_BEGIN(Object_08A50CB0_global, 0x70)
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_08A50CF4_renderer, 0x70) {
    GT_STRUCT_BEGIN(Object_08A50CF4_renderer, 0x70)
    GT_MEMBER(float, scale_x, 0x48);
    GT_MEMBER(float, scale_y, 0x4c);
    GT_MEMBER(Ptr<Object_08B53D2C_1>, texture, 0x6c);
};

GT_STRUCT(Object_08A50EC0, 0x120) {
    GT_STRUCT_BEGIN(Object_08A50EC0, 0x120)
    GT_MEMBER(u32, made_font, 0x0);
    GT_MEMBER(u32, opened_font, 0x4);
    GT_MEMBER(u8, width, 0x8);
    GT_MEMBER(u8, height, 0x9);
    GT_MEMBER(u8, right, 0xa);
    GT_MEMBER(u8, below, 0xb);
    GT_MEMBER(u32, strip, 0xc);
    GT_MEMBER(Ptr<u8>, table, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, inner_height, 0x15);
    GT_MEMBER(u8, width_byte, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u16, f18, 0x18);
    GT_MEMBER(u16, f1A, 0x1a);
    GT_MEMBER(u16, line_count, 0x1c);
    GT_MEMBER(u16, row_bytes, 0x1e);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, last_index, 0x24);
    GT_MEMBER(Ptr<u8>, flags, 0x28);
    GT_MEMBER(Ptr<Object_08B1BA0C>, worker, 0x2c);
    GT_MEMBER(Object_08ACD404_1, lock, 0x30);
};

GT_STRUCT(Object_08A50F48, 0x60) {
    GT_STRUCT_BEGIN(Object_08A50F48, 0x60)
    GT_MEMBER(u32, record_base, 0xc);
    GT_MEMBER(Ptr<u16>, keys, 0x10);
    GT_MEMBER(u16, capacity, 0x1c);
    GT_MEMBER(u16, record_size, 0x1e);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u8, f5D, 0x5d);
};

GT_STRUCT(Object_08A50F50, 0x120) {
    GT_STRUCT_BEGIN(Object_08A50F50, 0x120)
    GT_MEMBER(Object_08ACD404_1, lock, 0x30);
};

GT_STRUCT(Object_08A50FCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08A50FCC, 0x8)
    GT_MEMBER(u32, first_font, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A5102C_flags, 0x8) {
    GT_STRUCT_BEGIN(Object_08A5102C_flags, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08A5102C, 0x120) {
    GT_STRUCT_BEGIN(Object_08A5102C, 0x120)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08A5102C_flags, flags, 0x14);
    GT_MEMBER(u16, f1C, 0x1c);
    GT_MEMBER(u16, f1E, 0x1e);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_08ACD404_1, f30, 0x30);
};

GT_STRUCT(Object_08A510B4_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08A510B4_1, 0x6)
    GT_MEMBER(u16, key, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08A511E0_left_word, 0x0) {
    GT_STRUCT_BEGIN(Object_08A511E0_left_word, 0x0)
};

GT_STRUCT(Object_08A511E0_top_word, 0x0) {
    GT_STRUCT_BEGIN(Object_08A511E0_top_word, 0x0)
};

GT_STRUCT(Object_08A5159C, 0x120) {
    GT_STRUCT_BEGIN(Object_08A5159C, 0x120)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, middle, 0x9);
    GT_MEMBER(u8, last, 0xb);
    GT_MEMBER(u32, record_base, 0xc);
    GT_MEMBER(Ptr<u16>, entries, 0x10);
    GT_MEMBER(u16, count, 0x1c);
    GT_MEMBER(u16, record_size, 0x1e);
    GT_MEMBER(Ptr<Object_08A5159C_current>, f24, 0x24);
    GT_MEMBER(Ptr<u8>, flags, 0x28);
    GT_MEMBER(Object_08ACD404_1, lock, 0x30);
};

GT_STRUCT(Object_08A5159C_current, 0x0) {
    GT_STRUCT_BEGIN(Object_08A5159C_current, 0x0)
};

GT_STRUCT(Object_08A517B4_field, 0x3) {
    GT_STRUCT_BEGIN(Object_08A517B4_field, 0x3)
    GT_MEMBER(u8, angle_index, 0x0);
    GT_MEMBER(u8, kept_index, 0x1);
    GT_MEMBER(u8, polar_index, 0x2);
};

GT_STRUCT(Object_08A51D28_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A51D28_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A51EE0_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A51EE0_2, 0x20)
    GT_MEMBER(Ptr<Object_08A51EE0_node>, node, 0x18);
    GT_MEMBER(Ptr<Object_08A51EE0_value>, f1C, 0x1c);
};

GT_STRUCT(Object_08A51EE0_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A51EE0_node, 0x10)
    GT_MEMBER(Ptr<Object_08A51EE0_value>, fC, 0xc);
};

GT_STRUCT(Object_08A51EE0_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08A51EE0_value, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A51F5C_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A51F5C_1, 0x20)
    GT_MEMBER(Ptr<Object_08A51F5C_owner>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08A51F5C_storage>, storage, 0x1c);
};

GT_STRUCT(Object_08A51F5C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A51F5C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A51F5C_held>, held, 0x0);
};

GT_STRUCT(Object_08A51F5C_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A51F5C_held, 0x4)
    GT_MEMBER(Ptr<Object_08A51F5C_held_0>, f0, 0x0);
};

GT_STRUCT(Object_08A51F5C_held_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A51F5C_held_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A51F5C_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A51F5C_owner, 0x10)
    GT_MEMBER(Ptr<Object_08A51F5C_storage>, storage, 0xc);
};

GT_STRUCT(Object_08A51F5C_storage, 0x8) {
    GT_STRUCT_BEGIN(Object_08A51F5C_storage, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A521F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A521F8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A523B0_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A523B0_2, 0x20)
    GT_MEMBER(Ptr<Object_08A523B0_owner>, owner, 0x18);
    GT_MEMBER(Ptr<Object_08A523B0_text>, text, 0x1c);
};

GT_STRUCT(Object_08A523B0_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A523B0_owner, 0x10)
    GT_MEMBER(Ptr<Object_08A523B0_text>, fC, 0xc);
};

GT_STRUCT(Object_08A523B0_text, 0x4) {
    GT_STRUCT_BEGIN(Object_08A523B0_text, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A52424_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A52424_1, 0x20)
    GT_MEMBER(Ptr<Object_08A52424_scope>, scope, 0x18);
    GT_MEMBER(Ptr<Object_08A52424_slot>, slot, 0x1c);
};

GT_STRUCT(Object_08A52424_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52424_2, 0x4)
    GT_MEMBER(Ptr<Object_08A52424_object>, f0, 0x0);
};

GT_STRUCT(Object_08A52424_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52424_object, 0x4)
    GT_MEMBER(Ptr<Object_08A52424_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A52424_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A52424_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A52424_scope, 0x10) {
    GT_STRUCT_BEGIN(Object_08A52424_scope, 0x10)
    GT_MEMBER(Ptr<Object_08A52424_slot>, slot, 0xc);
};

GT_STRUCT(Object_08A52424_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52424_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A52660, 0x44) {
    GT_STRUCT_BEGIN(Object_08A52660, 0x44)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_08C1D728_1>, f40, 0x40);
};

GT_STRUCT(Object_08A527A8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A527A8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A527A8_table>, table, 0x0);
};

GT_STRUCT(Object_08A527A8_table, 0x12c) {
    GT_STRUCT_BEGIN(Object_08A527A8_table, 0x12c)
    GT_MEMBER(u32, target, 0x128);
};

GT_STRUCT(Object_08A527D8_table, 0x130) {
    GT_STRUCT_BEGIN(Object_08A527D8_table, 0x130)
    GT_MEMBER(u32, function_address, 0x12c);
};

GT_STRUCT(Object_08A52824, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52824, 0x4)
    GT_MEMBER(Ptr<Object_08A52824_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A52824_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A52824_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A528C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A528C4_1, 0x4)
    GT_MEMBER(u32, current_crc, 0x0);
};

GT_STRUCT(Object_08A528C4_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_08A528C4_holder, 0x8)
    GT_MEMBER(Ptr<u8>, text, 0x4);
};

GT_STRUCT(Object_08A528C4_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A528C4_source, 0x4)
    GT_MEMBER(Ptr<Object_08A528C4_holder>, holder, 0x0);
};

GT_STRUCT(Object_08A52900_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52900_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A5296C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5296C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A52EC4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52EC4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A52EC4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A52EC4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52EC4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A52EC4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A52EC4_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A52EC4_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A52F9C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A52F9C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A53234_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A53234_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A532A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A532A0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5345C_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5345C_item, 0x4)
    GT_MEMBER(Ptr<Object_08A5345C_item_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5345C_item_0, 0x128) {
    GT_STRUCT_BEGIN(Object_08A5345C_item_0, 0x128)
    GT_MEMBER(u32, f124, 0x124);
};

GT_STRUCT(Object_08A535A4_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_08A535A4_holder, 0x18)
    GT_MEMBER(Ptr<Object_089BA6E8_2>, payload, 0x14);
};

GT_STRUCT(Object_08A535A4_source, 0x18) {
    GT_STRUCT_BEGIN(Object_08A535A4_source, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A535A4_target, 0x18) {
    GT_STRUCT_BEGIN(Object_08A535A4_target, 0x18)
    GT_MEMBER(u32, payload, 0x14);
};

GT_STRUCT(Object_08A53814_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A53814_3, 0xc)
    GT_MEMBER(u32, name, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A539AC_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08A539AC_holder, 0x4)
    GT_MEMBER(Ptr<Object_08A539AC_holder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A539AC_holder_0, 0x160) {
    GT_STRUCT_BEGIN(Object_08A539AC_holder_0, 0x160)
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(u32, f15C, 0x15c);
};

GT_STRUCT(Object_08A539AC_slot_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A539AC_slot_object, 0x1c)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A539AC_target, 0x14) {
    GT_STRUCT_BEGIN(Object_08A539AC_target, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A53C58_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A53C58_3, 0x4)
    GT_MEMBER(Ptr<Object_08A53C58_held>, held, 0x0);
};

GT_STRUCT(Object_08A53C58_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A53C58_held, 0x4)
    GT_MEMBER(Ptr<Object_08A53C58_held_0>, f0, 0x0);
};

GT_STRUCT(Object_08A53C58_held_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A53C58_held_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A53C58_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A53C58_object, 0x4)
    GT_MEMBER(Ptr<Object_08A53C58_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A53C58_object_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A53C58_object_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A53EB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A53EB0_1, 0x4)
    GT_MEMBER(u32, sink, 0x0);
};

GT_STRUCT(Object_08A53EB0_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A53EB0_target, 0x4)
    GT_MEMBER(Ptr<Object_08A53EB0_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A53EB0_target_0, 0x15c) {
    GT_STRUCT_BEGIN(Object_08A53EB0_target_0, 0x15c)
    GT_MEMBER(u32, f158, 0x158);
};

GT_STRUCT(Object_08A54104_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A54104_1, 0x24)
    GT_MEMBER(Ptr<Object_08A56CD8_table>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, object_ref, 0x14);
    GT_MEMBER(u32, data_buffer, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A54104_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A54104_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A54104_current, 0x18) {
    GT_STRUCT_BEGIN(Object_08A54104_current, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A54104_height, 0x8) {
    GT_STRUCT_BEGIN(Object_08A54104_height, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A54104_item, 0x18) {
    GT_STRUCT_BEGIN(Object_08A54104_item, 0x18)
    GT_MEMBER(Ptr<Object_08A54104_member>, member, 0x14);
};

GT_STRUCT(Object_08A54104_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08A54104_member, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A54104_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A54104_owner, 0x10)
    GT_MEMBER(u32, base_address, 0xc);
};

GT_STRUCT(Object_08A543C8_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A543C8_1, 0x28)
    GT_MEMBER(Ptr<Object_08A543C8_1_0>, method_table, 0x0);
    GT_MEMBER(u32, base, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A543C8_1_0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A543C8_1_0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A543C8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A543C8_2, 0x4)
    GT_MEMBER(Ptr<Object_08A543C8_walked>, f0, 0x0);
};

GT_STRUCT(Object_08A543C8_advanced, 0x14) {
    GT_STRUCT_BEGIN(Object_08A543C8_advanced, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A543C8_base, 0x10) {
    GT_STRUCT_BEGIN(Object_08A543C8_base, 0x10)
    GT_MEMBER(u32, base_address, 0xc);
};

GT_STRUCT(Object_08A543C8_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08A543C8_entry, 0x14)
    GT_MEMBER(u32, offset, 0x10);
};

GT_STRUCT(Object_08A543C8_found, 0x18) {
    GT_STRUCT_BEGIN(Object_08A543C8_found, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A543C8_iterator, 0x18) {
    GT_STRUCT_BEGIN(Object_08A543C8_iterator, 0x18)
    GT_MEMBER(Ptr<Object_08A543C8_advanced>, cursor, 0x14);
};

GT_STRUCT(Object_08A543C8_key, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A543C8_key, 0x1c)
    GT_MEMBER(u32, key, 0xc);
};

GT_STRUCT(Object_08A543C8_walked, 0x4) {
    GT_STRUCT_BEGIN(Object_08A543C8_walked, 0x4)
    GT_MEMBER(Ptr<Object_08A543C8_walked_table>, f0, 0x0);
};

GT_STRUCT(Object_08A543C8_walked_table, 0xac) {
    GT_STRUCT_BEGIN(Object_08A543C8_walked_table, 0xac)
    GT_MEMBER(u32, begin, 0xa8);
};

GT_STRUCT(Object_08A54718_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A54718_1, 0x28)
    GT_MEMBER(u32, table, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A54718_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A54718_table, 0x10)
    GT_MEMBER(u32, key_offset, 0xc);
};

GT_STRUCT(Object_08A54830_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08A54830_1, 0x54)
    GT_MEMBER(Object_089BA6E8_2, member_tree, 0x38);
};

GT_STRUCT(Object_08A54830_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08A54830_2, 0x28)
    GT_MEMBER(u32, string_table, 0x18);
};

GT_STRUCT(Object_08A54830_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08A54830_cell, 0x4)
    GT_MEMBER(Ptr<Object_08A54830_entry>, f0, 0x0);
};

GT_STRUCT(Object_08A54830_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A54830_entry, 0x1c)
    GT_MEMBER(u32, key, 0xc);
};

GT_STRUCT(Object_08A54830_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A54830_node, 0x18)
    GT_MEMBER(Object_08A54830_cell, cell, 0x14);
};

GT_STRUCT(Object_08A54958_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A54958_1, 0x28)
    GT_MEMBER(u32, string_table, 0x18);
};

GT_STRUCT(Object_08A54958_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08A54958_cell, 0x4)
    GT_MEMBER(Ptr<Object_08A54958_entry>, f0, 0x0);
};

GT_STRUCT(Object_08A54958_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A54958_entry, 0x1c)
    GT_MEMBER(u32, key, 0xc);
};

GT_STRUCT(Object_08A54958_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A54958_node, 0x18)
    GT_MEMBER(Object_08A54958_cell, cell, 0x14);
};

GT_STRUCT(Object_08A54A58_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08A54A58_1, 0x54)
    GT_MEMBER(Object_089BA6E8_2, f38, 0x38);
};

GT_STRUCT(Object_08A54A58_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08A54A58_2, 0x28)
    GT_MEMBER(u32, holder, 0x18);
    GT_MEMBER(u32, base, 0x1c);
};

GT_STRUCT(Object_08A54A58_slot_object_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08A54A58_slot_object_at_, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A54A58_found, 0x18) {
    GT_STRUCT_BEGIN(Object_08A54A58_found, 0x18)
    GT_MEMBER(Object_08A54A58_slot_object_at_, slot_object, 0x14);
};

GT_STRUCT(Object_08A54A58_holder, 0x10) {
    GT_STRUCT_BEGIN(Object_08A54A58_holder, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A54A58_object_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A54A58_object_v2, 0x1c)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A54B50_1, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A54B50_1, 0x5c)
    GT_MEMBER(Ptr<Object_08A54B50_node>, node, 0x44);
    GT_MEMBER(u8, f58, 0x58);
};

GT_STRUCT(Object_08A54B50_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A54B50_2, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08A54B50_source>, source, 0x18);
    GT_MEMBER(Ptr<u8>, f1C, 0x1c);
};

GT_STRUCT(Object_08A54B50_member, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A54B50_member, 0x1c)
    GT_MEMBER(u32, key, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A54B50_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A54B50_node, 0x20)
    GT_MEMBER(u32, symbol, 0x10);
    GT_MEMBER(u32, member, 0x14);
};

GT_STRUCT(Object_08A54B50_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08A54B50_source, 0x10)
    GT_MEMBER(Ptr<u8>, fC, 0xc);
};

GT_STRUCT(Object_08A551E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A551E0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5524C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5524C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A55398_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A55398_3, 0x4)
    GT_MEMBER(Ptr<Object_08A55398_object>, f0, 0x0);
};

GT_STRUCT(Object_08A55398_current, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A55398_current, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A55398_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A55398_object, 0x4)
    GT_MEMBER(Ptr<Object_08A55398_table>, table, 0x0);
};

GT_STRUCT(Object_08A55398_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08A55398_table, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A55420_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A55420_1, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A55420_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A55420_2, 0x20)
    GT_MEMBER(Ptr<Object_08A55420_handle>, handle, 0x18);
    GT_MEMBER(Ptr<u8>, f1C, 0x1c);
};

GT_STRUCT(Object_08A55420_handle, 0x10) {
    GT_STRUCT_BEGIN(Object_08A55420_handle, 0x10)
    GT_MEMBER(Ptr<u8>, fC, 0xc);
};

GT_STRUCT(Object_08A554BC_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A554BC_1, 0x20)
    GT_MEMBER(Ptr<Object_08A554BC_node>, f18, 0x18);
    GT_MEMBER(Ptr<Object_0880D054_2>, f1C, 0x1c);
};

GT_STRUCT(Object_08A554BC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A554BC_2, 0x4)
    GT_MEMBER(u32, item, 0x0);
};

GT_STRUCT(Object_08A554BC_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A554BC_node, 0x10)
    GT_MEMBER(Ptr<Object_0880D054_2>, fC, 0xc);
};

GT_STRUCT(Object_08A55918_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A55918_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A55AD0_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A55AD0_2, 0x20)
    GT_MEMBER(Ptr<Object_08A55AD0_node>, f18, 0x18);
    GT_MEMBER(Ptr<s16>, f1C, 0x1c);
};

GT_STRUCT(Object_08A55AD0_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A55AD0_node, 0x10)
    GT_MEMBER(Ptr<s16>, fC, 0xc);
};

GT_STRUCT(Object_08A55B48_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A55B48_1, 0x20)
    GT_MEMBER(Ptr<Object_08A55B48_block>, block, 0x18);
    GT_MEMBER(Ptr<u16>, f1C, 0x1c);
};

GT_STRUCT(Object_08A55B48_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A55B48_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A55B48_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08A55B48_block, 0x10)
    GT_MEMBER(Ptr<u16>, destination, 0xc);
};

GT_STRUCT(Object_08A56018, 0x18) {
    GT_STRUCT_BEGIN(Object_08A56018, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<u8>, fC, 0xc);
    GT_MEMBER(u32, size, 0x10);
    GT_MEMBER(u32, handler, 0x14);
};

GT_STRUCT(Object_08A5623C_table, 0x16c) {
    GT_STRUCT_BEGIN(Object_08A5623C_table, 0x16c)
    GT_MEMBER(u32, fEC, 0xec);
    GT_MEMBER(u32, fallback_method, 0x10c);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, assign_method, 0x12c);
    GT_MEMBER(u32, set_member_method, 0x144);
    GT_MEMBER(u32, f150, 0x150);
    GT_MEMBER(u32, f168, 0x168);
};

GT_STRUCT(Object_08A5629C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5629C, 0x18)
    GT_MEMBER(Ptr<Object_08A5629C_object>, f14, 0x14);
};

GT_STRUCT(Object_08A5629C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5629C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5629C_table>, f0, 0x0);
};

GT_STRUCT(Object_08A5629C_table, 0x15c) {
    GT_STRUCT_BEGIN(Object_08A5629C_table, 0x15c)
    GT_MEMBER(u32, target, 0x158);
};

GT_STRUCT(Object_08A562F0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A562F0_1, 0x18)
    GT_MEMBER(Ptr<Object_08A562F0_object>, f14, 0x14);
};

GT_STRUCT(Object_08A562F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A562F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A562F0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A562F0_object_0, 0x12c) {
    GT_STRUCT_BEGIN(Object_08A562F0_object_0, 0x12c)
    GT_MEMBER(u32, f128, 0x128);
};

GT_STRUCT(Object_08A56358_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56358_object, 0x4)
    GT_MEMBER(Ptr<Object_08A56358_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A56358_object_0, 0x164) {
    GT_STRUCT_BEGIN(Object_08A56358_object_0, 0x164)
    GT_MEMBER(u32, f160, 0x160);
};

GT_STRUCT(Object_08A56358_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56358_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A56358_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A56358_object_v2_0, 0x168) {
    GT_STRUCT_BEGIN(Object_08A56358_object_v2_0, 0x168)
    GT_MEMBER(u32, f164, 0x164);
};

GT_STRUCT(Object_08A56358_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56358_result, 0x4)
    GT_MEMBER(Ptr<Object_08A5623C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A563E8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A563E8_1, 0x18)
    GT_MEMBER(Ptr<Object_08A563E8_object>, f14, 0x14);
};

GT_STRUCT(Object_08A563E8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A563E8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A563E8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A563E8_object_0, 0x150) {
    GT_STRUCT_BEGIN(Object_08A563E8_object_0, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08A56450_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A56450_1, 0x18)
    GT_MEMBER(Ptr<Object_08A56450_object>, f14, 0x14);
};

GT_STRUCT(Object_08A56450_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56450_object, 0x4)
    GT_MEMBER(Ptr<Object_08A56450_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A56450_object_0, 0x170) {
    GT_STRUCT_BEGIN(Object_08A56450_object_0, 0x170)
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_08A56504_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A56504_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A56630_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A56630_1, 0x18)
    GT_MEMBER(u32, handler, 0x14);
};

GT_STRUCT(Object_08A568EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A568EC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A56974, 0x18) {
    GT_STRUCT_BEGIN(Object_08A56974, 0x18)
    GT_MEMBER(Ptr<Object_08A56974_object>, f14, 0x14);
};

GT_STRUCT(Object_08A56974_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56974_object, 0x4)
    GT_MEMBER(Ptr<Object_08A56974_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A56974_table, 0x158) {
    GT_STRUCT_BEGIN(Object_08A56974_table, 0x158)
    GT_MEMBER(u32, target, 0x154);
};

GT_STRUCT(Object_08A56B28_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56B28_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A56BD4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56BD4_2, 0x4)
    GT_MEMBER(Ptr<Object_08A56BD4_held>, held_object, 0x0);
};

GT_STRUCT(Object_08A56BD4_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56BD4_held, 0x4)
    GT_MEMBER(Ptr<Object_08A56BD4_held_0>, f0, 0x0);
};

GT_STRUCT(Object_08A56BD4_held_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A56BD4_held_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A56BD4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56BD4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A56BD4_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A56BD4_object_0, 0x168) {
    GT_STRUCT_BEGIN(Object_08A56BD4_object_0, 0x168)
    GT_MEMBER(u32, f160, 0x160);
    GT_MEMBER(u32, f164, 0x164);
};

GT_STRUCT(Object_08A56CD8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56CD8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A56CD8_table, 0xa4) {
    GT_STRUCT_BEGIN(Object_08A56CD8_table, 0xa4)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, target, 0xa0);
};

GT_STRUCT(Object_08A56DDC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56DDC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A56E8C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56E8C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A56E8C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A56E8C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56E8C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A56E8C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A56E8C_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A56E8C_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A56F08_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56F08_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A56F80_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A56F80_1, 0x18)
    GT_MEMBER(Ptr<Object_08A56F80_target>, target, 0x14);
};

GT_STRUCT(Object_08A56F80_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56F80_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A56F80_table, 0x14c) {
    GT_STRUCT_BEGIN(Object_08A56F80_table, 0x14c)
    GT_MEMBER(u32, method, 0x148);
};

GT_STRUCT(Object_08A56F80_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A56F80_target, 0x4)
    GT_MEMBER(Ptr<Object_08A56F80_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A57548_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08A57548_record, 0x4)
    GT_MEMBER(Ptr<Object_08A57548_record_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A57548_record_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A57548_record_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A575DC_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A575DC_item, 0x4)
    GT_MEMBER(Ptr<Object_08A575DC_item_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A575DC_item_vtable, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A575DC_item_vtable, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08A57894_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A57894_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A57930_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A57930_3, 0x4)
    GT_MEMBER(Ptr<Object_08A57930_object>, f0, 0x0);
};

GT_STRUCT(Object_08A57930_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A57930_object, 0x4)
    GT_MEMBER(Ptr<Object_08A57930_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A57930_table, 0x60) {
    GT_STRUCT_BEGIN(Object_08A57930_table, 0x60)
    GT_MEMBER(u32, method, 0x5c);
};

GT_STRUCT(Object_08A57BD4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A57BD4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A57CB0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A57CB0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A58518, 0x18) {
    GT_STRUCT_BEGIN(Object_08A58518, 0x18)
    GT_MEMBER(Ptr<Object_08A58518_object>, f14, 0x14);
};

GT_STRUCT(Object_08A58518_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58518_object, 0x4)
    GT_MEMBER(Ptr<Object_08A58518_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A58518_object_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A58518_object_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A58564, 0x20) {
    GT_STRUCT_BEGIN(Object_08A58564, 0x20)
    GT_MEMBER(Ptr<Object_08A58564_object>, f14, 0x14);
    GT_MEMBER(Ptr<Object_08A58564_holder>, holder, 0x18);
    GT_MEMBER(Ptr<u8>, size, 0x1c);
};

GT_STRUCT(Object_08A58564_holder, 0x10) {
    GT_STRUCT_BEGIN(Object_08A58564_holder, 0x10)
    GT_MEMBER(Ptr<u8>, size, 0xc);
};

GT_STRUCT(Object_08A58564_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58564_object, 0x4)
    GT_MEMBER(Ptr<Object_08A58564_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A58564_object_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A58564_object_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A58634, 0x20) {
    GT_STRUCT_BEGIN(Object_08A58634, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08A58634_node>, node, 0x18);
    GT_MEMBER(Ptr<Object_0880D054_2>, target, 0x1c);
};

GT_STRUCT(Object_08A58634_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A58634_node, 0x10)
    GT_MEMBER(Ptr<Object_0880D054_2>, target, 0xc);
};

GT_STRUCT(Object_08A58910, 0x8) {
    GT_STRUCT_BEGIN(Object_08A58910, 0x8)
    GT_MEMBER(Ptr<Object_08A58928_table>, method_table, 0x0);
    GT_MEMBER(u32, attribute, 0x4);
};

GT_STRUCT(Object_08A58928, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A58928, 0x3c)
    GT_MEMBER(Ptr<Object_08A58910>, attached_object, 0x38);
};

GT_STRUCT(Object_08A58928_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08A58928_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08A58A20_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58A20_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A58A8C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58A8C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A58DEC_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A58DEC_1, 0x3c)
    GT_MEMBER(Ptr<Object_08A58DEC_formatter>, formatter, 0x38);
};

GT_STRUCT(Object_08A58DEC_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A58DEC_2, 0x20)
    GT_MEMBER(Ptr<Object_08A58DEC_node>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08A58DEC_value>, f1C, 0x1c);
};

GT_STRUCT(Object_08A58DEC_formatter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58DEC_formatter, 0x4)
    GT_MEMBER(Ptr<Object_08A58DEC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A58DEC_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A58DEC_node, 0x10)
    GT_MEMBER(Ptr<Object_08A58DEC_value>, fC, 0xc);
};

GT_STRUCT(Object_08A58DEC_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08A58DEC_table, 0x14)
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_08A58DEC_value, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58DEC_value, 0x4)
    GT_MEMBER(u32, content, 0x0);
};

GT_STRUCT(Object_08A58E68_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A58E68_1, 0x20)
    GT_MEMBER(Ptr<Object_08A58E68_holder>, holder, 0x18);
    GT_MEMBER(Ptr<Object_08A58E68_object>, f1C, 0x1c);
};

GT_STRUCT(Object_08A58E68_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58E68_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A58E68_holder, 0x10) {
    GT_STRUCT_BEGIN(Object_08A58E68_holder, 0x10)
    GT_MEMBER(Ptr<Object_08A58E68_object>, fC, 0xc);
};

GT_STRUCT(Object_08A58E68_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58E68_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A58EF0_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A58EF0_1, 0x20)
    GT_MEMBER(Ptr<Object_08A58EF0_t>, owner, 0x18);
    GT_MEMBER(Ptr<Object_08A58EF0_s0>, node, 0x1c);
};

GT_STRUCT(Object_08A58EF0_s0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A58EF0_s0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A58EF0_t, 0x10) {
    GT_STRUCT_BEGIN(Object_08A58EF0_t, 0x10)
    GT_MEMBER(Ptr<Object_08A58EF0_s0>, node, 0xc);
};

GT_STRUCT(Object_08A590D4, 0x14) {
    GT_STRUCT_BEGIN(Object_08A590D4, 0x14)
    GT_MEMBER(Ptr<Object_08A590D4_child>, child, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A590D4_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08A590D4_child, 0x4)
    GT_MEMBER(Ptr<Object_08A590D4_child_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A590D4_child_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A590D4_child_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A59200_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A59200_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A593B8_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A593B8_2, 0x20)
    GT_MEMBER(Ptr<Object_08A593B8_node>, node, 0x18);
    GT_MEMBER(Ptr<Object_08A593B8_value>, f1C, 0x1c);
};

GT_STRUCT(Object_08A593B8_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A593B8_node, 0x10)
    GT_MEMBER(Ptr<Object_08A593B8_value>, fC, 0xc);
};

GT_STRUCT(Object_08A593B8_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08A593B8_value, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A59434_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A59434_1, 0x20)
    GT_MEMBER(Ptr<Object_08A59434_node>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08A59434_destination>, destination, 0x1c);
};

GT_STRUCT(Object_08A59434_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A59434_2, 0x4)
    GT_MEMBER(Ptr<Object_08A59434_object>, f0, 0x0);
};

GT_STRUCT(Object_08A59434_destination, 0x8) {
    GT_STRUCT_BEGIN(Object_08A59434_destination, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08A59434_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A59434_node, 0x10)
    GT_MEMBER(Ptr<Object_08A59434_destination>, destination, 0xc);
};

GT_STRUCT(Object_08A59434_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A59434_object, 0x4)
    GT_MEMBER(Ptr<Object_08A59434_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A59434_table, 0x44) {
    GT_STRUCT_BEGIN(Object_08A59434_table, 0x44)
    GT_MEMBER(u32, method, 0x40);
};

GT_STRUCT(Object_08A596D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A596D0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A59888_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A59888_2, 0x20)
    GT_MEMBER(Ptr<Object_08A59888_owner>, owner, 0x18);
    GT_MEMBER(Ptr<Object_08A59888_text>, text, 0x1c);
};

GT_STRUCT(Object_08A59888_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A59888_owner, 0x10)
    GT_MEMBER(Ptr<Object_08A59888_text>, text, 0xc);
};

GT_STRUCT(Object_08A59888_text, 0x4) {
    GT_STRUCT_BEGIN(Object_08A59888_text, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A598FC_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A598FC_1, 0x20)
    GT_MEMBER(Ptr<Object_08A598FC_object>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08A598FC_target>, f1C, 0x1c);
};

GT_STRUCT(Object_08A598FC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A598FC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A598FC_object, 0x10) {
    GT_STRUCT_BEGIN(Object_08A598FC_object, 0x10)
    GT_MEMBER(Ptr<Object_08A598FC_target>, target, 0xc);
};

GT_STRUCT(Object_08A598FC_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A598FC_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A59B94_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A59B94_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A59D4C_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A59D4C_2, 0x20)
    GT_MEMBER(Ptr<Object_08A59D4C_node>, node, 0x18);
    GT_MEMBER(Ptr<float>, f1C, 0x1c);
};

GT_STRUCT(Object_08A59D4C_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A59D4C_node, 0x10)
    GT_MEMBER(Ptr<float>, fC, 0xc);
};

GT_STRUCT(Object_08A59DC4_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A59DC4_1, 0x20)
    GT_MEMBER(Ptr<Object_08A59DC4_source>, source, 0x18);
    GT_MEMBER(Ptr<float>, f1C, 0x1c);
};

GT_STRUCT(Object_08A59DC4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A59DC4_2, 0x4)
    GT_MEMBER(Ptr<Object_08A59DC4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A59DC4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A59DC4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A59DC4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A59DC4_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08A59DC4_source, 0x10)
    GT_MEMBER(Ptr<float>, fC, 0xc);
};

GT_STRUCT(Object_08A59DC4_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A59DC4_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A5A05C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5A05C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5A214_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5A214_2, 0x20)
    GT_MEMBER(Ptr<Object_08A5A214_node>, f18, 0x18);
    GT_MEMBER(Ptr<s8>, f1C, 0x1c);
};

GT_STRUCT(Object_08A5A214_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5A214_node, 0x10)
    GT_MEMBER(Ptr<s8>, fC, 0xc);
};

GT_STRUCT(Object_08A5A28C_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5A28C_1, 0x20)
    GT_MEMBER(Ptr<Object_08A5A28C_owner>, owner, 0x18);
    GT_MEMBER(Ptr<u8>, target, 0x1c);
};

GT_STRUCT(Object_08A5A28C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5A28C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5A28C_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5A28C_owner, 0x10)
    GT_MEMBER(Ptr<u8>, target, 0xc);
};

GT_STRUCT(Object_08A5A5AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5A5AC_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A5A638_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5A638_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5A828_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A5A828_3, 0x8)
    GT_MEMBER(Ptr<Object_08A5A828_held>, held, 0x4);
};

GT_STRUCT(Object_08A5A828_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5A828_held, 0x4)
    GT_MEMBER(Ptr<Object_08A5A828_held_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5A828_held_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A5A828_held_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A5A828_object_v2, 0x40) {
    GT_STRUCT_BEGIN(Object_08A5A828_object_v2, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A5A924_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5A924_1, 0x4)
    GT_MEMBER(u32, crc, 0x0);
};

GT_STRUCT(Object_08A5AB64_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5AB64_2, 0x4)
    GT_MEMBER(u32, held, 0x0);
};

GT_STRUCT(Object_08A5AD68_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08A5AD68_1, 0x48)
    GT_MEMBER(u32, element, 0x38);
    GT_MEMBER(u32, count, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
};

GT_STRUCT(Object_08A5AD68_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08A5AD68_2, 0x28)
    GT_MEMBER(u32, element, 0x14);
    GT_MEMBER(u32, owner, 0x18);
    GT_MEMBER(u32, stride, 0x1c);
};

GT_STRUCT(Object_08A5AD68_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5AD68_owner, 0x10)
    GT_MEMBER(Ptr<u8>, stride, 0xc);
};

GT_STRUCT(Object_08A5B070_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A5B070_1, 0x28)
    GT_MEMBER(Ptr<Object_08A5B070_1_0>, method_table, 0x0);
    GT_MEMBER(u32, reference, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5B070_1_0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A5B070_1_0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A5B070_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B070_holder, 0x4)
    GT_MEMBER(Ptr<Object_08A5B070_holder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5B070_holder_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A5B070_holder_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A5B070_made, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B070_made, 0x4)
    GT_MEMBER(Ptr<Object_08A5B070_made_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5B070_made_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A5B070_made_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08A5B070_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B070_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5B070_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5B070_object_0, 0x80) {
    GT_STRUCT_BEGIN(Object_08A5B070_object_0, 0x80)
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08A5B070_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B070_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A5B070_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5B070_object_v2_0, 0xd8) {
    GT_STRUCT_BEGIN(Object_08A5B070_object_v2_0, 0xd8)
    GT_MEMBER(u32, fD4, 0xd4);
};

GT_STRUCT(Object_08A5B070_object_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B070_object_v3, 0x4)
    GT_MEMBER(Ptr<Object_08A5B070_object_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5B070_object_v3_0, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A5B070_object_v3_0, 0xe0)
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A5B070_object_v4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B070_object_v4, 0x4)
    GT_MEMBER(Ptr<Object_08A5B070_object_v4_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5B070_object_v4_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A5B070_object_v4_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A5B070_reference, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5B070_reference, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A5B2D0_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A5B2D0_1, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, key, 0x1c);
};

GT_STRUCT(Object_08A5B2D0_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5B2D0_owner, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08A5B3F0_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08A5B3F0_1, 0x48)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A5B3F0_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08A5B3F0_2, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5B3F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B3F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5B3F0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5B3F0_object_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A5B3F0_object_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A5B3F0_parent, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5B3F0_parent, 0x10)
    GT_MEMBER(u32, base, 0xc);
};

GT_STRUCT(Object_08A5B4D8_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A5B4D8_1, 0x28)
    GT_MEMBER(u32, node, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5B4D8_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5B4D8_node, 0x10)
    GT_MEMBER(u32, extent, 0xc);
};

GT_STRUCT(Object_08A5B5C0_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08A5B5C0_1, 0x48)
    GT_MEMBER(u32, typed_object, 0x38);
};

GT_STRUCT(Object_08A5B5C0_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08A5B5C0_2, 0x28)
    GT_MEMBER(u32, owner, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5B5C0_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5B5C0_owner, 0x10)
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08A5B5C0_typed, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B5C0_typed, 0x4)
    GT_MEMBER(Ptr<Object_08A5B5C0_typed_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5B5C0_typed_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A5B5C0_typed_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A5B828, 0xc) {
    GT_STRUCT_BEGIN(Object_08A5B828, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A5B844, 0xc) {
    GT_STRUCT_BEGIN(Object_08A5B844, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A5B87C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A5B87C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A5B8B0, 0x30) {
    GT_STRUCT_BEGIN(Object_08A5B8B0, 0x30)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_089BA6E8_2>, f10, 0x10);
    GT_MEMBER(Object_08C2F130, string_vector, 0x14);
    GT_MEMBER(Object_08C2B54C, element_vector, 0x24);
};

GT_STRUCT(Object_08A5B8EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B8EC_1, 0x4)
    GT_MEMBER(Ptr<Object_08A5B8EC_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5B8EC_1_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08A5B8EC_1_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A5B970, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B970, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08A5B9D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5B9D0, 0x4)
    GT_MEMBER(u32, control_block, 0x0);
};

GT_STRUCT(Object_08A5BA58, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BA58, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BA58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BA58_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BA78, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BA78, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BA78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BA78_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BA98, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BA98, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BA98_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BA98_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BAB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BAB8, 0x4)
    GT_MEMBER(u32, core_holder, 0x0);
};

GT_STRUCT(Object_08A5BAB8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BAB8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BAD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BAD8, 0x4)
    GT_MEMBER(u32, core, 0x0);
};

GT_STRUCT(Object_08A5BB2C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BB2C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BB8C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BB8C, 0x4)
    GT_MEMBER(u32, next, 0x0);
};

GT_STRUCT(Object_08A5BBA0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BBA0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BBB4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BBB4, 0x4)
    GT_MEMBER(u32, next, 0x0);
};

GT_STRUCT(Object_08A5BBC4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5BBC4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5BD60, 0x8) {
    GT_STRUCT_BEGIN(Object_08A5BD60, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A5BD6C, 0x8) {
    GT_STRUCT_BEGIN(Object_08A5BD6C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A5BD90_kMap, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5BD90_kMap, 0x18)
    GT_MEMBER(u32, entry_count, 0x14);
};

GT_STRUCT(Object_08A5CC14, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5CC14, 0x4)
    GT_MEMBER(Ptr<Object_08AA3F44_begin>, begin, 0x0);
};

GT_STRUCT(Object_08A5CC40_given, 0x14) {
    GT_STRUCT_BEGIN(Object_08A5CC40_given, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A5CC60_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5CC60_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5CC88_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5CC88_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5CD48_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5CD48_given, 0x4)
    GT_MEMBER(Ptr<Object_08A62908>, f0, 0x0);
};

GT_STRUCT(Object_08A5D04C, 0x0) {
    GT_STRUCT_BEGIN(Object_08A5D04C, 0x0)
};

GT_STRUCT(Object_08A5D054, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5D054, 0x18)
    GT_MEMBER(Ptr<Object_08A5D054_object>, f14, 0x14);
};

GT_STRUCT(Object_08A5D054_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08A5D054_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A5D1BC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5D1BC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5D228_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5D228_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5D444, 0x0) {
    GT_STRUCT_BEGIN(Object_08A5D444, 0x0)
};

GT_STRUCT(Object_08A5D454, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5D454, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A5D460, 0x14) {
    GT_STRUCT_BEGIN(Object_08A5D460, 0x14)
    GT_MEMBER(Ptr<Object_08C27E30_table>, method_table, 0x0);
    GT_MEMBER(u32, function, 0x4);
    GT_MEMBER(u32, adjustment, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A5D4A0, 0x14) {
    GT_STRUCT_BEGIN(Object_08A5D4A0, 0x14)
    GT_MEMBER(u32, weak_object, 0x10);
};

GT_STRUCT(Object_08A5D544, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A5D544, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, symbol, 0xc);
    GT_MEMBER(u32, block, 0x10);
};

GT_STRUCT(Object_08A5D638, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A5D638, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, symbol, 0xc);
    GT_MEMBER(u32, held, 0x10);
};

GT_STRUCT(Object_08A5D6D0, 0x14) {
    GT_STRUCT_BEGIN(Object_08A5D6D0, 0x14)
    GT_MEMBER(u32, weak_object, 0x10);
};

GT_STRUCT(Object_08A5D750_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A5D750_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A5D7A0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5D7A0, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5D7F0_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A5D7F0_1, 0x2c)
    GT_MEMBER(Ptr<Object_089BA6E8_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A782D8_header>, header, 0x10);
    GT_MEMBER(Ptr<u8>, begin, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A5D888_1, 0x34) {
    GT_STRUCT_BEGIN(Object_08A5D888_1, 0x34)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A781D4_src_block>, source_block, 0x10);
    GT_MEMBER(Object_08C2F130_1, string_vector, 0x14);
    GT_MEMBER(u32, alignment, 0x20);
    GT_MEMBER(Object_08C2B54C_1, element_vector, 0x24);
    GT_MEMBER(u32, core_holder, 0x30);
};

GT_STRUCT(Object_08A5D8D4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5D8D4, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5D8E8, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5D8E8, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5DC48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5DC48_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5DD38_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5DD38_3, 0x4)
    GT_MEMBER(u32, inner, 0x0);
};

GT_STRUCT(Object_08A5DF58_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5DF58_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5DFD0_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5DFD0_1, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A5E164, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E164, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5E294, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E294, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A5E294_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E294_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5E294_object>, f0, 0x0);
};

GT_STRUCT(Object_08A5E294_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E294_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5E294_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A5E294_table, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5E294_table, 0x54)
    GT_MEMBER(u32, method, 0x50);
};

GT_STRUCT(Object_08A5E338, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E338, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A5E338_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E338_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5E40C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E40C, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5E4E0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E4E0, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A5E4E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E4E0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5E680, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E680, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A5E680_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E680_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5E680_object>, f0, 0x0);
};

GT_STRUCT(Object_08A5E680_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E680_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5E680_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5E680_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5E680_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A5E71C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E71C, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5E71C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E71C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5E71C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A5E71C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E71C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5E71C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5E71C_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5E71C_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A5E7BC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E7BC, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5E7BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E7BC_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5E7BC_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5E7BC_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E7BC_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5E86C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E86C, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5E86C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E86C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5E86C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5E86C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E86C_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5E91C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E91C, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5E91C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E91C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5E91C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A5E91C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E91C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5E91C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5E91C_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5E91C_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A5E9CC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5E9CC, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5E9CC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E9CC_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5E9CC_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5E9CC_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5E9CC_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5EA7C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EA7C, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EACC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EACC, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EB24, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EB24, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EB6C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EB6C, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EBCC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EBCC, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EC30, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EC30, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EC90, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EC90, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5ECF4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5ECF4, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5ECF4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5ECF4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5ECF4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A5ECF4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5ECF4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5ECF4_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5ECF4_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5ECF4_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A5ED84, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5ED84, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A5ED84_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5ED84_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5EE14, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EE14, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EE14_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5EE14_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5EE14_object>, f0, 0x0);
};

GT_STRUCT(Object_08A5EE14_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5EE14_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5EE14_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5EE14_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5EE14_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A5EEA4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EEA4, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EEA4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5EEA4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5EEA4_source>, source, 0x0);
};

GT_STRUCT(Object_08A5EEA4_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5EEA4_source, 0x4)
    GT_MEMBER(Ptr<Object_08A5EEA4_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5EEA4_source_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5EEA4_source_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A5EF7C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5EF7C, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5EF7C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5EF7C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5EF7C_shift_object>, shift_object, 0x0);
};

GT_STRUCT(Object_08A5EF7C_shift_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5EF7C_shift_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5EF7C_shift_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5EF7C_shift_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A5EF7C_shift_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A5F054, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5F054, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5F250_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A5F250_1, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A5F2F0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5F2F0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A5F2F0_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5F2F0_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A5F2F0_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A5F3B8_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A5F3B8_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A5F504, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5F504, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A5F514, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5F514, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A5F800_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5F800_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5FAEC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FAEC_2, 0x4)
    GT_MEMBER(Ptr<Object_08A5FAEC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A5FAEC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FAEC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5FAEC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A5FAEC_table, 0x50) {
    GT_STRUCT_BEGIN(Object_08A5FAEC_table, 0x50)
    GT_MEMBER(u32, method_offset, 0x4c);
};

GT_STRUCT(Object_08A5FB60_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5FB60_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A5FCE8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FCE8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5FCE8_box>, box, 0x0);
};

GT_STRUCT(Object_08A5FCE8_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FCE8_box, 0x4)
    GT_MEMBER(Ptr<Object_08A5FCE8_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5FCE8_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A5FCE8_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A5FD68_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FD68_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5FD68_box>, box, 0x0);
};

GT_STRUCT(Object_08A5FD68_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FD68_box, 0x4)
    GT_MEMBER(Ptr<Object_08A5FD68_box_0>, f0, 0x0);
};

GT_STRUCT(Object_08A5FD68_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A5FD68_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A5FDE8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5FDE8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A5FDE8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FDE8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5FDE8_object>, factor, 0x0);
};

GT_STRUCT(Object_08A5FDE8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FDE8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A5FDE8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A5FDE8_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A5FDE8_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A5FE6C, 0x16) {
    GT_STRUCT_BEGIN(Object_08A5FE6C, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A5FE6C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FE6C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A5FF2C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5FF2C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A5FF2C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FF2C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A5FF2C_first>, first_operand, 0x0);
};

GT_STRUCT(Object_08A5FF2C_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FF2C_first, 0x4)
    GT_MEMBER(Ptr<Object_08A5FF2C_first_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A5FF2C_first_table, 0x50) {
    GT_STRUCT_BEGIN(Object_08A5FF2C_first_table, 0x50)
    GT_MEMBER(u32, method_offset, 0x4c);
};

GT_STRUCT(Object_08A5FFE8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A5FFE8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A5FFE8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A5FFE8_3, 0x4)
    GT_MEMBER(u32, object_ref, 0x0);
};

GT_STRUCT(hUInt, 0x18) {
    GT_STRUCT_BEGIN(hUInt, 0x18)
    GT_MEMBER(Ptr<Object_08A5F3B8_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<u8>, f14, 0x14);
};

GT_STRUCT(hULong, 0x20) {
    GT_STRUCT_BEGIN(hULong, 0x20)
    GT_MEMBER(Ptr<Object_08A5D750_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<u32>, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(hVariable, 0x18) {
    GT_STRUCT_BEGIN(hVariable, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, symbol, 0x14);
};

GT_STRUCT(stArray, 0x44) {
    GT_STRUCT_BEGIN(stArray, 0x44)
    GT_MEMBER(Ptr<Object_08B86DFC_table>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, holder, 0x38);
    GT_MEMBER(u32, count, 0x3c);
    GT_MEMBER(u8, archive_byte_data, 0x40);
};

GT_STRUCT(stByte, 0x38) {
    GT_STRUCT_BEGIN(stByte, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stFloat, 0x38) {
    GT_STRUCT_BEGIN(stFloat, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stInt, 0x38) {
    GT_STRUCT_BEGIN(stInt, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stLong, 0x38) {
    GT_STRUCT_BEGIN(stLong, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stObject, 0x3c) {
    GT_STRUCT_BEGIN(stObject, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, child, 0x38);
};

GT_STRUCT(stShort, 0x38) {
    GT_STRUCT_BEGIN(stShort, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stString, 0x3c) {
    GT_STRUCT_BEGIN(stString, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, value_size, 0x38);
};

GT_STRUCT(stStructure, 0x5c) {
    GT_STRUCT_BEGIN(stStructure, 0x5c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_089BA6E8_2, member_tree, 0x38);
};

GT_STRUCT(stType, 0x38) {
    GT_STRUCT_BEGIN(stType, 0x38)
    GT_MEMBER(Ptr<Object_08A527D8_table>, f0, 0x0);
};

GT_STRUCT(stUInt, 0x38) {
    GT_STRUCT_BEGIN(stUInt, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stULong, 0x38) {
    GT_STRUCT_BEGIN(stULong, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

}  // namespace gt::game
