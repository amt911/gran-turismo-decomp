// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089D02B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089D02B8_3, 0x4)
    GT_MEMBER(Ptr<Object_089D02B8_record>, f0, 0x0);
};

GT_STRUCT(Object_089D02B8_record, 0x4) {
    GT_STRUCT_BEGIN(Object_089D02B8_record, 0x4)
    GT_MEMBER(Ptr<Object_089D02B8_record_0>, method_table, 0x0);
};

GT_STRUCT(Object_089D02B8_record_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089D02B8_record_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089D0358_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089D0358_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089D05FC_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_089D05FC_cursor, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089D0BE0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089D0BE0_3, 0x4)
    GT_MEMBER(u32, writer, 0x0);
};

GT_STRUCT(Object_089D0D4C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089D0D4C_3, 0x4)
    GT_MEMBER(Ptr<Object_089D0D4C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_089D0D4C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_089D0D4C_3_0, 0x4)
    GT_MEMBER(Ptr<Object_089D0D4C_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_089D0D4C_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089D0D4C_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089D1118_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089D1118_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D15E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089D15E0_3, 0x4)
    GT_MEMBER(Ptr<Object_089D15E0_object_v2>, f0, 0x0);
};

GT_STRUCT(Object_089D15E0_object, 0x13c) {
    GT_STRUCT_BEGIN(Object_089D15E0_object, 0x13c)
    GT_MEMBER(float, f138, 0x138);
};

GT_STRUCT(Object_089D15E0_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089D15E0_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_089D15E0_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_089D15E0_object_v2_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089D15E0_object_v2_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089D1720_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089D1720_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089D1908_coefficient_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089D1908_coefficient_table, 0xc)
    GT_MEMBER(u32, first_coefficient, 0x0);
    GT_MEMBER(u32, second_coefficient, 0x4);
    GT_MEMBER(u32, third_coefficient, 0x8);
};

GT_STRUCT(Object_089D1908_node, 0x24) {
    GT_STRUCT_BEGIN(Object_089D1908_node, 0x24)
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, width, 0x18);
    GT_MEMBER(float, height, 0x1c);
    GT_MEMBER(u32, bits, 0x20);
};

GT_STRUCT(Object_089D1908_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_089D1908_object, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089D1908_object_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_089D1908_object_v2, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089D291C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089D291C_object, 0x4)
    GT_MEMBER(Ptr<Object_089D291C_table>, f0, 0x0);
};

GT_STRUCT(Object_089D291C_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_089D291C_table, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_089D291C_table_v2, 0xd0) {
    GT_STRUCT_BEGIN(Object_089D291C_table_v2, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_089D2C68_2, 0x40) {
    GT_STRUCT_BEGIN(Object_089D2C68_2, 0x40)
    GT_MEMBER(u32, key, 0x28);
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(Object_089D2C68_source, 0x138) {
    GT_STRUCT_BEGIN(Object_089D2C68_source, 0x138)
    GT_MEMBER(u32, text, 0x128);
};

GT_STRUCT(Object_089D2EA8, 0x0) {
    GT_STRUCT_BEGIN(Object_089D2EA8, 0x0)
};

GT_STRUCT(Object_089D2EA8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D2EA8_1, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_089D2FB0, 0x0) {
    GT_STRUCT_BEGIN(Object_089D2FB0, 0x0)
};

GT_STRUCT(Object_089D2FB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D2FB0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D30B8, 0x0) {
    GT_STRUCT_BEGIN(Object_089D30B8, 0x0)
};

GT_STRUCT(Object_089D30B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D30B8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D3CBC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D3CBC_1, 0x4)
    GT_MEMBER(Ptr<Object_089D3CBC_table>, table, 0x0);
};

GT_STRUCT(Object_089D3CBC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089D3CBC_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089D3EF0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D3EF0_1, 0x4)
    GT_MEMBER(Ptr<Object_089D3EF0_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089D3EF0_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089D3EF0_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089D3FAC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D3FAC_1, 0x4)
    GT_MEMBER(Ptr<Object_089D3FAC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089D3FAC_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089D3FAC_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089D41E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D41E0_1, 0x4)
    GT_MEMBER(Ptr<Object_089D41E0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089D41E0_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089D41E0_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089D43F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D43F8_1, 0x4)
    GT_MEMBER(Ptr<Object_089D43F8_table>, table, 0x0);
};

GT_STRUCT(Object_089D43F8_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089D43F8_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089D44EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D44EC_1, 0x4)
    GT_MEMBER(Ptr<Object_089D44EC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089D44EC_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089D44EC_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089D4968_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D4968_1, 0x4)
    GT_MEMBER(Ptr<Object_089D4968_1_0>, f0, 0x0);
};

GT_STRUCT(Object_089D4968_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_089D4968_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089D4CE4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089D4CE4_2, 0x4)
    GT_MEMBER(Ptr<Object_089D4CE4_table>, table, 0x0);
};

GT_STRUCT(Object_089D4CE4_table, 0x1ec) {
    GT_STRUCT_BEGIN(Object_089D4CE4_table, 0x1ec)
    GT_MEMBER(u32, target, 0x1e8);
};

GT_STRUCT(Object_089D4E40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D4E40_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D5118_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D5118_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D5578_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D5578_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D55E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D55E4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D5690_1, 0x34) {
    GT_STRUCT_BEGIN(Object_089D5690_1, 0x34)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, counted_pointer, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_089D5690_pointer_counted, 0x8) {
    GT_STRUCT_BEGIN(Object_089D5690_pointer_counted, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089D57EC_found, 0x3d) {
    GT_STRUCT_BEGIN(Object_089D57EC_found, 0x3d)
    GT_MEMBER(u8, repeat_flag, 0x3c);
};

GT_STRUCT(Object_089D58D0_3, 0x1c) {
    GT_STRUCT_BEGIN(Object_089D58D0_3, 0x1c)
    GT_MEMBER(Object_0880B184_2, root_window, 0x4);
    GT_MEMBER(Ptr<Object_089D58D0_object>, f18, 0x18);
};

GT_STRUCT(Object_089D58D0_made, 0x3d) {
    GT_STRUCT_BEGIN(Object_089D58D0_made, 0x3d)
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(Object_089D58D0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089D58D0_object, 0x4)
    GT_MEMBER(Ptr<Object_089D58D0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089D58D0_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089D58D0_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089D5B7C, 0x28) {
    GT_STRUCT_BEGIN(Object_089D5B7C, 0x28)
    GT_MEMBER(u32, weak_reference, 0x24);
};

GT_STRUCT(Object_089D5BD0, 0x28) {
    GT_STRUCT_BEGIN(Object_089D5BD0, 0x28)
    GT_MEMBER(Ptr<Object_08968668>, focused_widget, 0x24);
};

GT_STRUCT(Object_089D5D48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D5D48_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D5E94_owner, 0x20) {
    GT_STRUCT_BEGIN(Object_089D5E94_owner, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089D6070_s0, 0x30) {
    GT_STRUCT_BEGIN(Object_089D6070_s0, 0x30)
    GT_MEMBER(u32, port_mask, 0x2c);
};

GT_STRUCT(Object_089D60F4_node, 0x8) {
    GT_STRUCT_BEGIN(Object_089D60F4_node, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089D60F4_value, 0x28) {
    GT_STRUCT_BEGIN(Object_089D60F4_value, 0x28)
    GT_MEMBER(Ptr<Object_089D60F4_node>, node, 0x24);
};

GT_STRUCT(Object_089D6284_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089D6284_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D6284_record, 0x30) {
    GT_STRUCT_BEGIN(Object_089D6284_record, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_089D6284_record_v2, 0x30) {
    GT_STRUCT_BEGIN(Object_089D6284_record_v2, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_089D6614_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089D6614_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089D6614_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089D6614_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D6614_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089D6614_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089D6650, 0x18) {
    GT_STRUCT_BEGIN(Object_089D6650, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089D7294, 0x20) {
    GT_STRUCT_BEGIN(Object_089D7294, 0x20)
    GT_MEMBER(u32, easing_index, 0x4);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089D7294_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_089D7294_entry, 0xc)
    GT_MEMBER(u32, handler, 0x0);
};

GT_STRUCT(Object_089D72D0, 0x20) {
    GT_STRUCT_BEGIN(Object_089D72D0, 0x20)
    GT_MEMBER(u32, easing_index, 0x4);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089D72D0_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_089D72D0_entry, 0xc)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_089D7530, 0xc) {
    GT_STRUCT_BEGIN(Object_089D7530, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089D7530_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D7530_1, 0x4)
    GT_MEMBER(Ptr<u8>, default_value, 0x0);
};

GT_STRUCT(Object_089D7580_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D7580_1, 0x4)
    GT_MEMBER(Ptr<u8>, default_value, 0x0);
};

GT_STRUCT(Object_089D76A8, 0x60) {
    GT_STRUCT_BEGIN(Object_089D76A8, 0x60)
    GT_MEMBER(Object_08BE7BDC_result[1], element, 0x0);
};

GT_STRUCT(Object_089D7D14_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089D7D14_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089D82C0, 0xc) {
    GT_STRUCT_BEGIN(Object_089D82C0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089D83B8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089D83B8_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089D83B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089D83B8_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089D83B8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089D83B8_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089D83F4, 0xa8) {
    GT_STRUCT_BEGIN(Object_089D83F4, 0xa8)
    GT_MEMBER(Ptr<Object_089D842C_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_089D83F4>, next, 0x54);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, step_count, 0x80);
    GT_MEMBER(u8, delay_flag, 0x8c);
    GT_MEMBER(u8, f8D, 0x8d);
    GT_MEMBER(float, current_time, 0x90);
    GT_MEMBER(float, start_time, 0x94);
    GT_MEMBER(float, end_time, 0x98);
    GT_MEMBER(float, total_time, 0x9c);
    GT_MEMBER(u32, step_index, 0xa0);
    GT_MEMBER(Ptr<Object_089DA370_1>, index, 0xa4);
};

GT_STRUCT(Object_089D842C_table, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089D842C_table, 0x1d8)
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, delay_setter, 0x198);
    GT_MEMBER(u32, f19C, 0x19c);
    GT_MEMBER(u32, flip_method, 0x1a4);
    GT_MEMBER(u32, flip_tail, 0x1a8);
    GT_MEMBER(u32, part_lookup_method, 0x1c8);
    GT_MEMBER(u32, lookup_method, 0x1d0);
    GT_MEMBER(u32, object_slot, 0x1d4);
};

GT_STRUCT(Object_089D846C, 0x8e) {
    GT_STRUCT_BEGIN(Object_089D846C, 0x8e)
    GT_MEMBER(u8, use_sync_timer, 0x8d);
};

GT_STRUCT(Object_089D8474, 0x90) {
    GT_STRUCT_BEGIN(Object_089D8474, 0x90)
    GT_MEMBER(Ptr<Object_089D8474_vtable>, method_table, 0x0);
    GT_MEMBER(u8, reverse_flag, 0x8c);
};

GT_STRUCT(Object_089D8474_result, 0x20) {
    GT_STRUCT_BEGIN(Object_089D8474_result, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089D8474_vtable, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089D8474_vtable, 0x1d8)
    GT_MEMBER(u32, count_method, 0x1c8);
    GT_MEMBER(u32, entry_at_method, 0x1d4);
};

GT_STRUCT(Object_089D86E8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D86E8_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_089D8738, 0xa0) {
    GT_STRUCT_BEGIN(Object_089D8738, 0xa0)
    GT_MEMBER(Ptr<Object_089D8738_0>, method_table, 0x0);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, total_time, 0x9c);
};

GT_STRUCT(Object_089D8738_0, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089D8738_0, 0x1d8)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1D4, 0x1d4);
};

GT_STRUCT(Object_089D8738_part, 0x18) {
    GT_STRUCT_BEGIN(Object_089D8738_part, 0x18)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089D87E0_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_089D87E0_entry, 0x18)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089D87E0_entry_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_089D87E0_entry_v2, 0x18)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089D8EB8_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089D8EB8_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089D9080_source_copy_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_089D9080_source_copy_pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089D95D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D95D0_1, 0x4)
    GT_MEMBER(Ptr<Object_089D95D0_table>, method_table, 0x0);
};

GT_STRUCT(Object_089D95D0_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089D95D0_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089D9850_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089D9850_1, 0x4)
    GT_MEMBER(Ptr<Object_089D9850_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089D9850_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089D9850_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089D9E8C, 0x90) {
    GT_STRUCT_BEGIN(Object_089D9E8C, 0x90)
    GT_MEMBER(Ptr<Object_089D9E8C_0>, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089D9E8C_0, 0x1cc) {
    GT_STRUCT_BEGIN(Object_089D9E8C_0, 0x1cc)
    GT_MEMBER(u32, f1C8, 0x1c8);
};

GT_STRUCT(Object_089D9F04, 0x90) {
    GT_STRUCT_BEGIN(Object_089D9F04, 0x90)
    GT_MEMBER(Ptr<Object_089D9F04_table>, method_table, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089D9F04_table, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089D9F04_table, 0x1d8)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, method, 0x1d4);
};

GT_STRUCT(Object_089D9F7C, 0x90) {
    GT_STRUCT_BEGIN(Object_089D9F7C, 0x90)
    GT_MEMBER(Ptr<Object_089D9F7C_vt>, method_table, 0x0);
    GT_MEMBER(u8, reverse_flag, 0x8c);
};

GT_STRUCT(Object_089D9F7C_result, 0xc) {
    GT_STRUCT_BEGIN(Object_089D9F7C_result, 0xc)
    GT_MEMBER(u32, side, 0x8);
};

GT_STRUCT(Object_089D9F7C_vt, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089D9F7C_vt, 0x1d8)
    GT_MEMBER(u32, count_method, 0x1c8);
    GT_MEMBER(u32, lookup_method, 0x1d4);
};

GT_STRUCT(Object_089DA070, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA070, 0x90)
    GT_MEMBER(Ptr<Object_089DA070_0>, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA070_0, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089DA070_0, 0x1d8)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1D4, 0x1d4);
};

GT_STRUCT(Object_089DA100, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA100, 0x90)
    GT_MEMBER(Ptr<Object_089DA100_answer>, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA100_answer, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089DA100_answer, 0x1d8)
    GT_MEMBER(u32, method, 0x198);
    GT_MEMBER(u32, counter, 0x1c8);
    GT_MEMBER(u32, picker, 0x1d4);
};

GT_STRUCT(Object_089DA100_child, 0x10) {
    GT_STRUCT_BEGIN(Object_089DA100_child, 0x10)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089DA100_child_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_089DA100_child_v2, 0x14)
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089DA190, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA190, 0x90)
    GT_MEMBER(Ptr<Object_089DA190_current>, method_table, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA190_current, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089DA190_current, 0x1d8)
    GT_MEMBER(u32, count_method, 0x1c8);
    GT_MEMBER(u32, f1D4, 0x1d4);
};

GT_STRUCT(Object_089DA190_item, 0x18) {
    GT_STRUCT_BEGIN(Object_089DA190_item, 0x18)
    GT_MEMBER(float, interpolation_period, 0x14);
};

GT_STRUCT(Object_089DA210, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA210, 0x90)
    GT_MEMBER(Ptr<Object_089DA210_vtable>, f0, 0x0);
    GT_MEMBER(u8, reverse_flag, 0x8c);
};

GT_STRUCT(Object_089DA210_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_089DA210_result, 0x1c)
    GT_MEMBER(float, tension, 0x18);
};

GT_STRUCT(Object_089DA210_vtable, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089DA210_vtable, 0x1d8)
    GT_MEMBER(u32, count_method, 0x1c8);
    GT_MEMBER(u32, entry_at_method, 0x1d4);
};

GT_STRUCT(Object_089DA284, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA284, 0x90)
    GT_MEMBER(Ptr<Object_089DA284_table>, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA284_result_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_089DA284_result_v2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DA284_table, 0x1d4) {
    GT_STRUCT_BEGIN(Object_089DA284_table, 0x1d4)
    GT_MEMBER(u32, pre_method, 0x1c8);
    GT_MEMBER(u32, final_method, 0x1d0);
};

GT_STRUCT(Object_089DA2EC_1, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA2EC_1, 0x90)
    GT_MEMBER(Ptr<Object_089DA2EC_vtable>, method_table, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA2EC_vtable, 0x1d4) {
    GT_STRUCT_BEGIN(Object_089DA2EC_vtable, 0x1d4)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, slot, 0x1d0);
};

GT_STRUCT(Object_089DA370_1, 0x18) {
    GT_STRUCT_BEGIN(Object_089DA370_1, 0x18)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089DA370_item, 0xc) {
    GT_STRUCT_BEGIN(Object_089DA370_item, 0xc)
    GT_MEMBER(u32, side, 0x8);
};

GT_STRUCT(Object_089DA3E4_1, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA3E4_1, 0x90)
    GT_MEMBER(Ptr<Object_089DA3E4_vtable>, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA3E4_vtable, 0x1d4) {
    GT_STRUCT_BEGIN(Object_089DA3E4_vtable, 0x1d4)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1D0, 0x1d0);
};

GT_STRUCT(Object_089DA4E0_record, 0x10) {
    GT_STRUCT_BEGIN(Object_089DA4E0_record, 0x10)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089DA4E0_record_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_089DA4E0_record_v2, 0x14)
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089DA768, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA768, 0x90)
    GT_MEMBER(Ptr<Object_089DA768_0>, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA768_0, 0x1d4) {
    GT_STRUCT_BEGIN(Object_089DA768_0, 0x1d4)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1D0, 0x1d0);
};

GT_STRUCT(Object_089DA7D0, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA7D0, 0x90)
    GT_MEMBER(Ptr<Object_089DA7D0_0>, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089DA7D0_0, 0x1d4) {
    GT_STRUCT_BEGIN(Object_089DA7D0_0, 0x1d4)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1D0, 0x1d0);
};

GT_STRUCT(Object_089DA838, 0x90) {
    GT_STRUCT_BEGIN(Object_089DA838, 0x90)
    GT_MEMBER(Ptr<Object_089DA838_table>, method_table, 0x0);
    GT_MEMBER(u8, reverse_flag, 0x8c);
};

GT_STRUCT(Object_089DA838_item, 0x18) {
    GT_STRUCT_BEGIN(Object_089DA838_item, 0x18)
    GT_MEMBER(float, x, 0xc);
    GT_MEMBER(float, y, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089DA838_table, 0x1d4) {
    GT_STRUCT_BEGIN(Object_089DA838_table, 0x1d4)
    GT_MEMBER(u32, count_method, 0x1c8);
    GT_MEMBER(u32, item_at_method, 0x1d0);
};

GT_STRUCT(Object_089DA8F4, 0x194) {
    GT_STRUCT_BEGIN(Object_089DA8F4, 0x194)
    GT_MEMBER(float, f190, 0x190);
};

GT_STRUCT(Object_089DA8FC, 0x154) {
    GT_STRUCT_BEGIN(Object_089DA8FC, 0x154)
    GT_MEMBER(float, f150, 0x150);
};

GT_STRUCT(Object_089DA904, 0x174) {
    GT_STRUCT_BEGIN(Object_089DA904, 0x174)
    GT_MEMBER(float, f170, 0x170);
};

GT_STRUCT(Object_089DA90C_member, 0x14) {
    GT_STRUCT_BEGIN(Object_089DA90C_member, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089DA90C, 0x184) {
    GT_STRUCT_BEGIN(Object_089DA90C, 0x184)
    GT_MEMBER(Ptr<Object_089DA90C_0>, f0, 0x0);
    GT_MEMBER(Object_089DA90C_member, member, 0x170);
};

GT_STRUCT(Object_089DA90C_0, 0x88) {
    GT_STRUCT_BEGIN(Object_089DA90C_0, 0x88)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_089DA90C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_089DA90C_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089DA950_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089DA950_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089DA950_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089DA950_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089DA950_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089DA950_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089DAD9C_point, 0x8) {
    GT_STRUCT_BEGIN(Object_089DAD9C_point, 0x8)
    GT_MEMBER(u32, first_coord, 0x0);
    GT_MEMBER(u32, second_coord, 0x4);
};

GT_STRUCT(Object_089DADCC, 0x144) {
    GT_STRUCT_BEGIN(Object_089DADCC, 0x144)
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(u32, f140, 0x140);
};

GT_STRUCT(Object_089DAEA0_at_, 0x8) {
    GT_STRUCT_BEGIN(Object_089DAEA0_at_, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DAEA0_at__v2, 0x8) {
    GT_STRUCT_BEGIN(Object_089DAEA0_at__v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DAF14_first, 0x8) {
    GT_STRUCT_BEGIN(Object_089DAF14_first, 0x8)
    GT_MEMBER(u32, first_coord, 0x0);
    GT_MEMBER(u32, second_coord, 0x4);
};

GT_STRUCT(Object_089DAF14_second, 0x8) {
    GT_STRUCT_BEGIN(Object_089DAF14_second, 0x8)
    GT_MEMBER(u32, first_coord, 0x0);
    GT_MEMBER(u32, second_coord, 0x4);
};

GT_STRUCT(Object_089DAF74_point, 0x8) {
    GT_STRUCT_BEGIN(Object_089DAF74_point, 0x8)
    GT_MEMBER(u32, first_coord, 0x0);
    GT_MEMBER(u32, second_coord, 0x4);
};

GT_STRUCT(Object_089DB078_first, 0x8) {
    GT_STRUCT_BEGIN(Object_089DB078_first, 0x8)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
};

GT_STRUCT(Object_089DB078_second, 0x8) {
    GT_STRUCT_BEGIN(Object_089DB078_second, 0x8)
    GT_MEMBER(u32, right, 0x0);
    GT_MEMBER(u32, bottom, 0x4);
};

GT_STRUCT(Object_089DB0EC_first, 0x8) {
    GT_STRUCT_BEGIN(Object_089DB0EC_first, 0x8)
    GT_MEMBER(u32, first_coord, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DB0EC_second, 0x8) {
    GT_STRUCT_BEGIN(Object_089DB0EC_second, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, second_coord, 0x4);
};

GT_STRUCT(Object_089DB14C, 0x1c0) {
    GT_STRUCT_BEGIN(Object_089DB14C, 0x1c0)
    GT_MEMBER(u32, flags, 0x140);
    GT_MEMBER(u32, f1BC, 0x1bc);
};

GT_STRUCT(Object_089DB230, 0x140) {
    GT_STRUCT_BEGIN(Object_089DB230, 0x140)
    GT_MEMBER(Ptr<Object_089DB230_again>, size_info, 0x13c);
};

GT_STRUCT(Object_089DB230_again, 0x16) {
    GT_STRUCT_BEGIN(Object_089DB230_again, 0x16)
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(s16, second_size, 0x14);
};

GT_STRUCT(Object_089DB308_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DB308_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089DB588_member, 0x14) {
    GT_STRUCT_BEGIN(Object_089DB588_member, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089DB588, 0x1a4) {
    GT_STRUCT_BEGIN(Object_089DB588, 0x1a4)
    GT_MEMBER(Object_089DB588_member, f190, 0x190);
};

GT_STRUCT(Object_089DB588_1, 0x14) {
    GT_STRUCT_BEGIN(Object_089DB588_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089DB610_smaller, 0x4) {
    GT_STRUCT_BEGIN(Object_089DB610_smaller, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089DB74C_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089DB74C_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089DC10C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089DC10C_3, 0x4)
    GT_MEMBER(u32, prim_mode, 0x0);
};

GT_STRUCT(Object_089DC10C_object, 0xec) {
    GT_STRUCT_BEGIN(Object_089DC10C_object, 0xec)
    GT_MEMBER(u32, fE8, 0xe8);
};

GT_STRUCT(Object_089DC10C_object_v2, 0xec) {
    GT_STRUCT_BEGIN(Object_089DC10C_object_v2, 0xec)
    GT_MEMBER(u32, fE8, 0xe8);
};

GT_STRUCT(Object_089DC2C0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089DC2C0_3, 0x4)
    GT_MEMBER(Ptr<Object_089DC2C0_object>, f0, 0x0);
};

GT_STRUCT(Object_089DC2C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089DC2C0_object, 0x4)
    GT_MEMBER(Ptr<Object_089DC2C0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089DC2C0_object_0, 0x88) {
    GT_STRUCT_BEGIN(Object_089DC2C0_object_0, 0x88)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_089DC2C0_text, 0x4) {
    GT_STRUCT_BEGIN(Object_089DC2C0_text, 0x4)
    GT_MEMBER(Ptr<Object_089DC2C0_text_0>, f0, 0x0);
};

GT_STRUCT(Object_089DC2C0_text_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089DC2C0_text_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089DC564_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089DC564_3, 0x4)
    GT_MEMBER(Ptr<Object_089DC564_current>, f0, 0x0);
};

GT_STRUCT(Object_089DC564_base, 0x18) {
    GT_STRUCT_BEGIN(Object_089DC564_base, 0x18)
    GT_MEMBER(u32, base_offset, 0x14);
};

GT_STRUCT(Object_089DC564_current, 0x4) {
    GT_STRUCT_BEGIN(Object_089DC564_current, 0x4)
    GT_MEMBER(Ptr<Object_089DC564_current_0>, method_table, 0x0);
};

GT_STRUCT(Object_089DC564_current_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089DC564_current_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089DC808_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089DC808_3, 0x4)
    GT_MEMBER(Ptr<Object_089DA90C>, f0, 0x0);
};

GT_STRUCT(Object_089DCAAC_11C, 0xc) {
    GT_STRUCT_BEGIN(Object_089DCAAC_11C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DCAAC, 0x144) {
    GT_STRUCT_BEGIN(Object_089DCAAC, 0x144)
    GT_MEMBER(Object_089DCAAC_11C[3], color_lists, 0x11c);
    GT_MEMBER(u32, color_list_index, 0x140);
};

GT_STRUCT(Object_089DCADC_1_11C, 0xc) {
    GT_STRUCT_BEGIN(Object_089DCADC_1_11C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DCADC_1, 0x144) {
    GT_STRUCT_BEGIN(Object_089DCADC_1, 0x144)
    GT_MEMBER(Object_089DCADC_1_11C[3], color_lists, 0x11c);
    GT_MEMBER(u32, color_list_index, 0x140);
};

GT_STRUCT(Object_089DCCD0_begin, 0x40) {
    GT_STRUCT_BEGIN(Object_089DCCD0_begin, 0x40)
    GT_MEMBER(Object_08BF1070[2], float_pairs, 0x0);
    GT_MEMBER(Object_08C0DBBC_1, f20, 0x20);
};

GT_STRUCT(Object_089DCD6C, 0x144) {
    GT_STRUCT_BEGIN(Object_089DCD6C, 0x144)
    GT_MEMBER(Object_089E8408_current[3], vector_lists, 0x11c);
    GT_MEMBER(u32, vector_list_index, 0x140);
};

GT_STRUCT(Object_089DCE68, 0x144) {
    GT_STRUCT_BEGIN(Object_089DCE68, 0x144)
    GT_MEMBER(Object_089E8408_current[5], vectors, 0xec);
    GT_MEMBER(u32, flags, 0x140);
};

GT_STRUCT(Object_089DE324_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DE324_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089DCE68_1, 0x8) {
    GT_STRUCT_BEGIN(Object_089DCE68_1, 0x8)
    GT_MEMBER(Ptr<Object_089DCE68_object>, list, 0x0);
    GT_MEMBER(Object_089DE324_1, texture_coords, 0x4);
};

GT_STRUCT(Object_089DCE68_11C, 0xc) {
    GT_STRUCT_BEGIN(Object_089DCE68_11C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089DCE68_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089DCE68_object, 0x4)
    GT_MEMBER(Ptr<Object_089DEBD4_table>, method_table, 0x0);
};

GT_STRUCT(Object_089DD648_range, 0xc) {
    GT_STRUCT_BEGIN(Object_089DD648_range, 0xc)
    GT_MEMBER(u32, begin_index, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089DDA80_member_other, 0x14) {
    GT_STRUCT_BEGIN(Object_089DDA80_member_other, 0x14)
    GT_MEMBER(u32, color_index, 0x10);
};

GT_STRUCT(Object_089DDCC4_1_EC, 0xc) {
    GT_STRUCT_BEGIN(Object_089DDCC4_1_EC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DDCC4_1, 0x144) {
    GT_STRUCT_BEGIN(Object_089DDCC4_1, 0x144)
    GT_MEMBER(Object_089DDCC4_1_EC[7], fEC, 0xec);
    GT_MEMBER(u32, descriptor_index, 0x140);
};

GT_STRUCT(Object_089DDCC4_floats_b, 0x8) {
    GT_STRUCT_BEGIN(Object_089DDCC4_floats_b, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089DDCC4_pair_value, 0x18) {
    GT_STRUCT_BEGIN(Object_089DDCC4_pair_value, 0x18)
    GT_MEMBER(Ptr<Object_089DDCC4_pair_value_14>, f14, 0x14);
};

GT_STRUCT(Object_089DDCC4_pair_value_14, 0x0) {
    GT_STRUCT_BEGIN(Object_089DDCC4_pair_value_14, 0x0)
};

GT_STRUCT(Object_089DDE74_list, 0xc) {
    GT_STRUCT_BEGIN(Object_089DDE74_list, 0xc)
    GT_MEMBER(u32, begin_index, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089DDE74, 0x144) {
    GT_STRUCT_BEGIN(Object_089DDE74, 0x144)
    GT_MEMBER(Object_089DDE74_list[5], f100, 0x100);
    GT_MEMBER(u32, texcoord_list_index, 0x140);
};

GT_STRUCT(Object_089DDEA4_1_104, 0xc) {
    GT_STRUCT_BEGIN(Object_089DDEA4_1_104, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089DDEA4_1, 0x144) {
    GT_STRUCT_BEGIN(Object_089DDEA4_1, 0x144)
    GT_MEMBER(Object_089DDEA4_1_104[5], f104, 0x104);
    GT_MEMBER(u32, descriptor_index, 0x140);
};

GT_STRUCT(Object_089DDEA4_floats_b, 0x8) {
    GT_STRUCT_BEGIN(Object_089DDEA4_floats_b, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089DDEA4_pair_value, 0x18) {
    GT_STRUCT_BEGIN(Object_089DDEA4_pair_value, 0x18)
    GT_MEMBER(Ptr<Object_089DDEA4_pair_value_14>, f14, 0x14);
};

GT_STRUCT(Object_089DDEA4_pair_value_14, 0x0) {
    GT_STRUCT_BEGIN(Object_089DDEA4_pair_value_14, 0x0)
};

GT_STRUCT(Object_089DE0D8, 0x144) {
    GT_STRUCT_BEGIN(Object_089DE0D8, 0x144)
    GT_MEMBER(u32, f140, 0x140);
};

GT_STRUCT(Object_089DE324, 0x144) {
    GT_STRUCT_BEGIN(Object_089DE324, 0x144)
    GT_MEMBER(Object_089E8408_current[5], texture_coord_lists, 0x104);
    GT_MEMBER(u32, texture_coord_list_index, 0x140);
};

GT_STRUCT(Object_089DE7D4_second, 0x14) {
    GT_STRUCT_BEGIN(Object_089DE7D4_second, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089DEBD4_again, 0x8) {
    GT_STRUCT_BEGIN(Object_089DEBD4_again, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089DEBD4_field, 0x4) {
    GT_STRUCT_BEGIN(Object_089DEBD4_field, 0x4)
    GT_MEMBER(Ptr<Object_089DEBD4_table>, method_table, 0x0);
};

GT_STRUCT(Object_089DEBD4_table, 0x88) {
    GT_STRUCT_BEGIN(Object_089DEBD4_table, 0x88)
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_089DF454_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DF454_1, 0x4)
    GT_MEMBER(Ptr<Object_089DF454_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089DF454_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089DF454_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089DF510_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DF510_1, 0x4)
    GT_MEMBER(Ptr<Object_089DF510_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089DF510_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089DF510_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089DF5CC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DF5CC_1, 0x4)
    GT_MEMBER(Ptr<Object_089DF5CC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089DF5CC_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089DF5CC_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089DF7D4, 0x148) {
    GT_STRUCT_BEGIN(Object_089DF7D4, 0x148)
    GT_MEMBER(u32, blend_func, 0x144);
};

GT_STRUCT(Object_089DF928_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DF928_1, 0x4)
    GT_MEMBER(Ptr<Object_089DF928_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089DF928_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089DF928_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089DFA28, 0x0) {
    GT_STRUCT_BEGIN(Object_089DFA28, 0x0)
};

GT_STRUCT(Object_089DFA30, 0x0) {
    GT_STRUCT_BEGIN(Object_089DFA30, 0x0)
};

GT_STRUCT(Object_089DFA38, 0x0) {
    GT_STRUCT_BEGIN(Object_089DFA38, 0x0)
};

GT_STRUCT(Object_089DFA40_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089DFA40_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed_data, 0x8);
};

GT_STRUCT(Object_089DFA40_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089DFA40_object, 0x4)
    GT_MEMBER(u32, slot_base, 0x0);
};

GT_STRUCT(Object_089DFA40_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089DFA40_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089DFA7C, 0x0) {
    GT_STRUCT_BEGIN(Object_089DFA7C, 0x0)
};

GT_STRUCT(Object_089DFAAC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DFAAC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089DFAC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089DFAC0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(mInterpolator, 0xa8) {
    GT_STRUCT_BEGIN(mInterpolator, 0xa8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, method_table_2, 0x38);
    GT_MEMBER(u32, attribute_name, 0x78);
    GT_MEMBER(u32, operation_type_name, 0x7c);
    GT_MEMBER(u32, loop_count, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(mKeyEvent, 0x3c) {
    GT_STRUCT_BEGIN(mKeyEvent, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_089A930C>, target, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(mKeyPressEvent, 0x40) {
    GT_STRUCT_BEGIN(mKeyPressEvent, 0x40)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(mKeyReleaseEvent, 0x3c) {
    GT_STRUCT_BEGIN(mKeyReleaseEvent, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(mLeaveEvent, 0x24) {
    GT_STRUCT_BEGIN(mLeaveEvent, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mListBox, 0x1d0) {
    GT_STRUCT_BEGIN(mListBox, 0x1d0)
    GT_MEMBER(u32, step_min, 0x12c);
    GT_MEMBER(u32, step_max, 0x130);
    GT_MEMBER(float, interpolate_ratio, 0x134);
    GT_MEMBER(float, h_magnify, 0x138);
    GT_MEMBER(float, v_magnify, 0x13c);
    GT_MEMBER(float, scroll_point, 0x140);
    GT_MEMBER(float, x_alignment, 0x144);
    GT_MEMBER(float, y_alignment, 0x148);
    GT_MEMBER(u32, flags, 0x14c);
    GT_MEMBER(u32, navigate_sound, 0x150);
    GT_MEMBER(u32, drag_index, 0x1a0);
};

}  // namespace gt::game
