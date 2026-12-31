// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08830350_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08830350_record, 0xc)
    GT_MEMBER(Object_08861CB0_1, table_owner, 0x4);
};

GT_STRUCT(Object_08830554_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08830554_3, 0x4)
    GT_MEMBER(Ptr<Object_08830554_first>, f0, 0x0);
};

GT_STRUCT(Object_08830554_array, 0x28) {
    GT_STRUCT_BEGIN(Object_08830554_array, 0x28)
    GT_MEMBER(Object_08B8A03C, items, 0x14);
};

GT_STRUCT(Object_08830554_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08830554_first, 0x4)
    GT_MEMBER(Ptr<Object_08830554_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08830554_first_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08830554_first_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0883074C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0883074C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08830874_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08830874_3, 0x8)
    GT_MEMBER(u32, entry, 0x0);
    GT_MEMBER(u32, slot, 0x4);
};

GT_STRUCT(Object_08830998_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08830998_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08830A78_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08830A78_record, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08830BFC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08830BFC_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08830BFC_second>, f4, 0x4);
};

GT_STRUCT(Object_08830BFC_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08830BFC_second, 0x4)
    GT_MEMBER(Ptr<Object_08830BFC_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_08830BFC_second_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08830BFC_second_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08830FCC_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08830FCC_3, 0xc)
    GT_MEMBER(u32, node, 0x0);
    GT_MEMBER(Object_0881E0AC_3, vec_a, 0x4);
    GT_MEMBER(Object_0881E0AC_3, vec_b, 0x8);
};

GT_STRUCT(Object_08830FCC_slot_component, 0x4) {
    GT_STRUCT_BEGIN(Object_08830FCC_slot_component, 0x4)
    GT_MEMBER(Ptr<Object_08830FCC_slot_component_0>, f0, 0x0);
};

GT_STRUCT(Object_08830FCC_slot_component_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08830FCC_slot_component_0, 0x18)
    GT_MEMBER(Ptr<u32>, f14, 0x14);
};

GT_STRUCT(Object_088313DC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088313DC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088313DC_entry, 0x80) {
    GT_STRUCT_BEGIN(Object_088313DC_entry, 0x80)
    GT_MEMBER(u32, fastest_lap_time, 0x7c);
};

GT_STRUCT(Object_088314BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088314BC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08831648_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08831648_1, 0x1c)
    GT_MEMBER(u8[20], event_data, 0x0);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08831648_global_live, 0x4) {
    GT_STRUCT_BEGIN(Object_08831648_global_live, 0x4)
    GT_MEMBER(Ptr<Object_08831648_object>, f0, 0x0);
};

GT_STRUCT(Object_08831648_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08831648_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08831648_slot_at_store, 0x4) {
    GT_STRUCT_BEGIN(Object_08831648_slot_at_store, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08832E2C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08832E2C_3, 0x4)
    GT_MEMBER(Ptr<Object_08832E2C_first>, f0, 0x0);
};

GT_STRUCT(Object_08832E2C_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08832E2C_first, 0x4)
    GT_MEMBER(Ptr<Object_08832E2C_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08832E2C_first_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08832E2C_first_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08832FC4_entry, 0x55a) {
    GT_STRUCT_BEGIN(Object_08832FC4_entry, 0x55a)
    GT_MEMBER(u16, count, 0x4);
    GT_MEMBER(u16[1], car_order_list, 0x558);
};

GT_STRUCT(Object_088330DC_array, 0x18) {
    GT_STRUCT_BEGIN(Object_088330DC_array, 0x18)
    GT_MEMBER(u32, best_order_list, 0x14);
};

GT_STRUCT(Object_088330DC_table, 0x562) {
    GT_STRUCT_BEGIN(Object_088330DC_table, 0x562)
    GT_MEMBER(s16, count, 0x6);
    GT_MEMBER(s16[1], best_order_list, 0x560);
};

GT_STRUCT(Object_088331F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088331F4_3, 0x4)
    GT_MEMBER(Ptr<Object_088331F4_object>, f0, 0x0);
};

GT_STRUCT(Object_088331F4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088331F4_object, 0x4)
    GT_MEMBER(Ptr<Object_088331F4_table>, f0, 0x0);
};

GT_STRUCT(Object_088331F4_record, 0x64c) {
    GT_STRUCT_BEGIN(Object_088331F4_record, 0x64c)
    GT_MEMBER(u32, f648, 0x648);
};

GT_STRUCT(Object_088331F4_record_v2, 0x64c) {
    GT_STRUCT_BEGIN(Object_088331F4_record_v2, 0x64c)
    GT_MEMBER(u32, f648, 0x648);
};

GT_STRUCT(Object_088331F4_table, 0x58) {
    GT_STRUCT_BEGIN(Object_088331F4_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_088333C0_converted, 0x0) {
    GT_STRUCT_BEGIN(Object_088333C0_converted, 0x0)
};

GT_STRUCT(Object_08833754_handle, 0x1c) {
    GT_STRUCT_BEGIN(Object_08833754_handle, 0x1c)
    GT_MEMBER(u32, next, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08833EB8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08833EB8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08833EB8_target, 0x625) {
    GT_STRUCT_BEGIN(Object_08833EB8_target, 0x625)
    GT_MEMBER(u8, f624, 0x624);
};

GT_STRUCT(Object_08833EB8_target_v2, 0x625) {
    GT_STRUCT_BEGIN(Object_08833EB8_target_v2, 0x625)
    GT_MEMBER(u8, f624, 0x624);
};

GT_STRUCT(Object_08834104_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08834104_3, 0x4)
    GT_MEMBER(Ptr<Object_08834104_node>, f0, 0x0);
};

GT_STRUCT(Object_08834104_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08834104_node, 0x4)
    GT_MEMBER(Ptr<Object_08834104_node_0>, method_table, 0x0);
};

GT_STRUCT(Object_08834104_node_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08834104_node_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088342F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088342F4_3, 0x4)
    GT_MEMBER(Ptr<Object_088342F4_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088342F4_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088342F4_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088342F4_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088342F4_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088342F4_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088344F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088344F4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08835168_1, 0xcc) {
    GT_STRUCT_BEGIN(Object_08835168_1, 0xcc)
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, attribute_name, 0x78);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u8, f8D, 0x8d);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(Object_08BE5A78, fA8, 0xa8);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u8, fC8, 0xc8);
    GT_MEMBER(u8, fC9, 0xc9);
    GT_MEMBER(u8, fCA, 0xca);
    GT_MEMBER(u8, fCB, 0xcb);
};

GT_STRUCT(Object_088355B4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088355B4_3, 0x8)
    GT_MEMBER(Object_0880B184_2, f0, 0x0);
    GT_MEMBER(Object_088296FC_1, f4, 0x4);
};

GT_STRUCT(Object_08835AC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08835AC0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08835C58_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08835C58_3, 0x4)
    GT_MEMBER(Ptr<Object_08835C58_object>, f0, 0x0);
};

GT_STRUCT(Object_08835C58_holder_object, 0x1a) {
    GT_STRUCT_BEGIN(Object_08835C58_holder_object, 0x1a)
    GT_MEMBER(u8, start_result, 0x19);
};

GT_STRUCT(Object_08835C58_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08835C58_object, 0x4)
    GT_MEMBER(Ptr<Object_08835C58_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08835C58_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08835C58_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08835E1C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08835E1C_3, 0x4)
    GT_MEMBER(Ptr<Object_08835E1C_value>, f0, 0x0);
};

GT_STRUCT(Object_08835E1C_object, 0x20) {
    GT_STRUCT_BEGIN(Object_08835E1C_object, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08835E1C_object_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_08835E1C_object_v2, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08835E1C_value, 0x4) {
    GT_STRUCT_BEGIN(Object_08835E1C_value, 0x4)
    GT_MEMBER(Ptr<Object_08835E1C_value_0>, f0, 0x0);
};

GT_STRUCT(Object_08835E1C_value_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08835E1C_value_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08835F04_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08835F04_3, 0x4)
    GT_MEMBER(Ptr<Object_08835F04_object>, f0, 0x0);
};

GT_STRUCT(Object_08835F04_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08835F04_object, 0x4)
    GT_MEMBER(Ptr<Object_08835F04_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08835F04_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08835F04_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08835F8C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08835F8C_3, 0x4)
    GT_MEMBER(Ptr<Object_08835F8C_object>, f0, 0x0);
};

GT_STRUCT(Object_08835F8C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08835F8C_object, 0x4)
    GT_MEMBER(Ptr<Object_08835F8C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08835F8C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08835F8C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08836014_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08836014_3, 0x4)
    GT_MEMBER(Ptr<Object_08836014_object>, f0, 0x0);
};

GT_STRUCT(Object_08836014_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08836014_object, 0x4)
    GT_MEMBER(Ptr<Object_08836014_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08836014_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08836014_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0883609C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0883609C_3, 0x4)
    GT_MEMBER(Ptr<Object_0883609C_object>, f0, 0x0);
};

GT_STRUCT(Object_0883609C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0883609C_object, 0x4)
    GT_MEMBER(Ptr<Object_0883609C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0883609C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0883609C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08836124_4, 0xc) {
    GT_STRUCT_BEGIN(Object_08836124_4, 0xc)
    GT_MEMBER(float[2], freq_pair, 0x4);
};

GT_STRUCT(Object_08836124_first_array, 0x18) {
    GT_STRUCT_BEGIN(Object_08836124_first_array, 0x18)
    GT_MEMBER(u32, first_slot, 0x14);
};

GT_STRUCT(Object_08836124_second_array, 0x18) {
    GT_STRUCT_BEGIN(Object_08836124_second_array, 0x18)
    GT_MEMBER(Ptr<Object_08836124_second_array_14>, second_slot, 0x14);
};

GT_STRUCT(Object_08836124_second_array_14, 0x0) {
    GT_STRUCT_BEGIN(Object_08836124_second_array_14, 0x0)
};

GT_STRUCT(Object_08836124_value, 0x4) {
    GT_STRUCT_BEGIN(Object_08836124_value, 0x4)
    GT_MEMBER(Ptr<Object_08836124_value_0>, f0, 0x0);
};

GT_STRUCT(Object_08836124_value_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08836124_value_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_088362AC_4, 0x1c) {
    GT_STRUCT_BEGIN(Object_088362AC_4, 0x1c)
    GT_MEMBER(float, first_gain, 0xc);
    GT_MEMBER(float, second_gain, 0x10);
    GT_MEMBER(float, third_gain, 0x14);
    GT_MEMBER(float, fourth_gain, 0x18);
};

GT_STRUCT(Object_088362AC_array, 0x18) {
    GT_STRUCT_BEGIN(Object_088362AC_array, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088362AC_array_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v2, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088362AC_array_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088362AC_array_v4, 0x18) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v4, 0x18)
    GT_MEMBER(Ptr<Object_088362AC_array_v4_14>, f14, 0x14);
};

GT_STRUCT(Object_088362AC_array_v4_14, 0x0) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v4_14, 0x0)
};

GT_STRUCT(Object_088362AC_array_v5, 0x18) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v5, 0x18)
    GT_MEMBER(Ptr<Object_088362AC_array_v5_14>, f14, 0x14);
};

GT_STRUCT(Object_088362AC_array_v5_14, 0x0) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v5_14, 0x0)
};

GT_STRUCT(Object_088362AC_array_v6, 0x18) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v6, 0x18)
    GT_MEMBER(Ptr<Object_088362AC_array_v6_14>, f14, 0x14);
};

GT_STRUCT(Object_088362AC_array_v6_14, 0x0) {
    GT_STRUCT_BEGIN(Object_088362AC_array_v6_14, 0x0)
};

GT_STRUCT(Object_088362AC_child, 0x4) {
    GT_STRUCT_BEGIN(Object_088362AC_child, 0x4)
    GT_MEMBER(Ptr<Object_088362AC_child_0>, method_table, 0x0);
};

GT_STRUCT(Object_088362AC_child_0, 0x58) {
    GT_STRUCT_BEGIN(Object_088362AC_child_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08836844_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08836844_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(u32, holder, 0x8);
};

GT_STRUCT(Object_08836844_current, 0x1c) {
    GT_STRUCT_BEGIN(Object_08836844_current, 0x1c)
    GT_MEMBER(u32, start, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08836844_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_08836844_list, 0x1c)
    GT_MEMBER(u32, start, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08836844_parent_find, 0x4) {
    GT_STRUCT_BEGIN(Object_08836844_parent_find, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08836844_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08836844_table, 0x1c)
    GT_MEMBER(u32, start, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08836FD4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08836FD4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08836FD4_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08836FD4_4, 0x4)
    GT_MEMBER(u32, parsed_value, 0x0);
};

GT_STRUCT(Object_0883712C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883712C_2, 0x8)
    GT_MEMBER(Ptr<Object_0883712C_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0883712C_object_v2>, f4, 0x4);
};

GT_STRUCT(Object_0883712C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0883712C_object, 0x4)
    GT_MEMBER(Ptr<Object_0883712C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0883712C_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0883712C_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0883712C_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883712C_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_0883712C_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_0883712C_object_v2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0883712C_object_v2_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0883728C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0883728C_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08837574_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08837574_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088377E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088377E4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08837A6C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08837A6C_2, 0x4)
    GT_MEMBER(Ptr<Object_08837A6C_object>, f0, 0x0);
};

GT_STRUCT(Object_08837A6C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08837A6C_object, 0x4)
    GT_MEMBER(Ptr<Object_08837A6C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08837A6C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08837A6C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08837AEC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08837AEC_2, 0x4)
    GT_MEMBER(Ptr<Object_08837AEC_object>, f0, 0x0);
};

GT_STRUCT(Object_08837AEC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08837AEC_object, 0x4)
    GT_MEMBER(Ptr<Object_08837AEC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08837AEC_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08837AEC_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08837B6C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08837B6C_2, 0x4)
    GT_MEMBER(Ptr<Object_08837B6C_object>, f0, 0x0);
};

GT_STRUCT(Object_08837B6C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08837B6C_object, 0x4)
    GT_MEMBER(Ptr<Object_08837B6C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08837B6C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08837B6C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08837DB0_again, 0x4) {
    GT_STRUCT_BEGIN(Object_08837DB0_again, 0x4)
    GT_MEMBER(Ptr<Object_08837DB0_again_table>, table, 0x0);
};

GT_STRUCT(Object_08837DB0_again_table, 0xa0) {
    GT_STRUCT_BEGIN(Object_08837DB0_again_table, 0xa0)
    GT_MEMBER(u32, again_slot, 0x9c);
};

GT_STRUCT(Object_08837DB0_container, 0x8) {
    GT_STRUCT_BEGIN(Object_08837DB0_container, 0x8)
    GT_MEMBER(Ptr<Object_08837DB0_element>, first_element, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08837DB0_cursor, 0x18) {
    GT_STRUCT_BEGIN(Object_08837DB0_cursor, 0x18)
    GT_MEMBER(u32, name, 0x0);
    GT_MEMBER(Ptr<Object_08837DB0_entry>, first_entry, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08837DB0_entry_v2>, f10, 0x10);
    GT_MEMBER(u32, second_end, 0x14);
};

GT_STRUCT(Object_08837DB0_sub_range, 0x4) {
    GT_STRUCT_BEGIN(Object_08837DB0_sub_range, 0x4)
    GT_MEMBER(Ptr<Object_08837DB0_cursor>, cursor, 0x0);
};

GT_STRUCT(Object_08837DB0_element, 0xc) {
    GT_STRUCT_BEGIN(Object_08837DB0_element, 0xc)
    GT_MEMBER(u16, selector, 0x0);
    GT_MEMBER(Object_08837DB0_sub_range, sub_range, 0x4);
    GT_MEMBER(u32, cursor, 0x8);
};

GT_STRUCT(Object_08837DB0_entry, 0x2) {
    GT_STRUCT_BEGIN(Object_08837DB0_entry, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08837DB0_entry_v2, 0x2) {
    GT_STRUCT_BEGIN(Object_08837DB0_entry_v2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08837DB0_first_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08837DB0_first_holder, 0x4)
    GT_MEMBER(Ptr<Object_08837DB0_first_table>, first_table, 0x0);
};

GT_STRUCT(Object_08837DB0_first_table, 0xa0) {
    GT_STRUCT_BEGIN(Object_08837DB0_first_table, 0xa0)
    GT_MEMBER(u32, first_slot, 0x9c);
};

GT_STRUCT(Object_08837DB0_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08837DB0_holder, 0x4)
    GT_MEMBER(Ptr<Object_08837DB0_holder_table>, holder_table, 0x0);
};

GT_STRUCT(Object_08837DB0_holder_table, 0xa0) {
    GT_STRUCT_BEGIN(Object_08837DB0_holder_table, 0xa0)
    GT_MEMBER(u32, holder_slot, 0x9c);
};

GT_STRUCT(Object_08837DB0_last_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08837DB0_last_holder, 0x4)
    GT_MEMBER(Ptr<Object_08837DB0_last_holder_0>, table, 0x0);
};

GT_STRUCT(Object_08837DB0_last_holder_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_08837DB0_last_holder_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08837DB0_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08837DB0_result, 0x8)
    GT_MEMBER(Ptr<Object_08837DB0_container>, f4, 0x4);
};

GT_STRUCT(Object_08837DB0_second_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08837DB0_second_holder, 0x4)
    GT_MEMBER(Ptr<Object_08837DB0_second_holder_0>, table, 0x0);
};

GT_STRUCT(Object_08837DB0_second_holder_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_08837DB0_second_holder_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08837DB0_sub_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08837DB0_sub_holder, 0x4)
    GT_MEMBER(Ptr<Object_08837DB0_sub_holder_0>, table, 0x0);
};

GT_STRUCT(Object_08837DB0_sub_holder_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_08837DB0_sub_holder_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_088381F8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088381F8_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088382DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088382DC_1, 0x4)
    GT_MEMBER(Ptr<Object_088382DC_object>, f0, 0x0);
};

GT_STRUCT(Object_088382DC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088382DC_object, 0x4)
    GT_MEMBER(Ptr<Object_088382DC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088382DC_object_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_088382DC_object_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08838380, 0x4) {
    GT_STRUCT_BEGIN(Object_08838380, 0x4)
    GT_MEMBER(Ptr<Object_08838380_holder>, holder, 0x0);
};

GT_STRUCT(Object_08838380_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08838380_1, 0x4)
    GT_MEMBER(Ptr<Object_08838380_table>, table, 0x0);
};

GT_STRUCT(Object_08838380_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08838380_answer, 0x8)
    GT_MEMBER(Ptr<Object_08838380_elements>, elements, 0x4);
};

GT_STRUCT(Object_08838380_element, 0x10) {
    GT_STRUCT_BEGIN(Object_08838380_element, 0x10)
    GT_MEMBER(u16, selector, 0x0);
    GT_MEMBER(u32, item, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08838380_elements, 0x8) {
    GT_STRUCT_BEGIN(Object_08838380_elements, 0x8)
    GT_MEMBER(Ptr<Object_08838380_element>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08838380_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08838380_holder, 0x4)
    GT_MEMBER(Ptr<Object_08838380_holder_0>, f0, 0x0);
};

GT_STRUCT(Object_08838380_holder_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08838380_holder_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08838380_item, 0x1c) {
    GT_STRUCT_BEGIN(Object_08838380_item, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08838380_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08838380_table, 0x18)
    GT_MEMBER(u32, method, 0x14);
};

GT_STRUCT(Object_088388BC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088388BC_object, 0x4)
    GT_MEMBER(Ptr<Object_088388BC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088388BC_object_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_088388BC_object_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08838990_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08838990_3, 0x14)
    GT_MEMBER(u32, object0, 0x0);
    GT_MEMBER(u32, object1, 0x4);
    GT_MEMBER(u32, object2, 0x8);
    GT_MEMBER(u32, object3, 0xc);
    GT_MEMBER(u32, object4, 0x10);
};

GT_STRUCT(Object_08838990_at_, 0x2) {
    GT_STRUCT_BEGIN(Object_08838990_at_, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08838990_bytes, 0xc) {
    GT_STRUCT_BEGIN(Object_08838990_bytes, 0xc)
    GT_MEMBER(Ptr<Object_08838990_at_>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08838990_cursor>, end, 0x4);
    GT_MEMBER(u32, cursor, 0x8);
};

GT_STRUCT(Object_08838990_cursor, 0x2) {
    GT_STRUCT_BEGIN(Object_08838990_cursor, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08838990_list, 0x4) {
    GT_STRUCT_BEGIN(Object_08838990_list, 0x4)
    GT_MEMBER(Ptr<Object_08838990_record>, begin, 0x0);
};

GT_STRUCT(Object_08838990_entries, 0x10) {
    GT_STRUCT_BEGIN(Object_08838990_entries, 0x10)
    GT_MEMBER(u16, selector, 0x0);
    GT_MEMBER(Object_08838990_list, list, 0x4);
    GT_MEMBER(u32, records_end, 0x8);
};

GT_STRUCT(Object_08838990_found, 0x8) {
    GT_STRUCT_BEGIN(Object_08838990_found, 0x8)
    GT_MEMBER(Ptr<Object_08838990_table>, table, 0x4);
};

GT_STRUCT(Object_08838990_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_08838990_record, 0x1c)
    GT_MEMBER(u32, selector, 0x0);
    GT_MEMBER(Object_08838990_bytes, default_bytes, 0x4);
    GT_MEMBER(Object_08838990_bytes, f10, 0x10);
};

GT_STRUCT(Object_08838990_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08838990_table, 0x8)
    GT_MEMBER(Ptr<Object_08838990_entries>, entries, 0x0);
    GT_MEMBER(u32, entries_end, 0x4);
};

GT_STRUCT(Object_08838DA8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08838DA8, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08931BB8_block>, block, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, second_id, 0x10);
    GT_MEMBER(u32, third_id, 0x14);
    GT_MEMBER(Ptr<Object_08936748_result>, entries, 0x18);
};

GT_STRUCT(Object_08838DC4, 0x18) {
    GT_STRUCT_BEGIN(Object_08838DC4, 0x18)
    GT_MEMBER(Ptr<Object_0884865C_vtable>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08838DA8>, f14, 0x14);
};

GT_STRUCT(Object_08838E44, 0x18) {
    GT_STRUCT_BEGIN(Object_08838E44, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08838E68, 0x18) {
    GT_STRUCT_BEGIN(Object_08838E68, 0x18)
    GT_MEMBER(Ptr<Object_08838DA8>, member_object, 0x14);
};

GT_STRUCT(Object_08838EA4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08838EA4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08838F10_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08838F10_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883909C_18, 0x4) {
    GT_STRUCT_BEGIN(Object_0883909C_18, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_0883976C_id, 0x8) {
    GT_STRUCT_BEGIN(Object_0883976C_id, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_0883976C_list, 0x28) {
    GT_STRUCT_BEGIN(Object_0883976C_list, 0x28)
    GT_MEMBER(Object_08B8A03C, elements, 0x14);
};

GT_STRUCT(Object_08839FDC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08839FDC_3, 0x4)
    GT_MEMBER(Ptr<Object_08839FDC_object>, f0, 0x0);
};

GT_STRUCT(Object_08839FDC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08839FDC_object, 0x4)
    GT_MEMBER(Ptr<Object_08839FDC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08839FDC_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08839FDC_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0883A244_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_0883A244_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_0883A3D4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0883A3D4_result, 0x4)
    GT_MEMBER(Ptr<Object_089363BC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_0883A4D8, 0x4) {
    GT_STRUCT_BEGIN(Object_0883A4D8, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_0883B600_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B600_2, 0x4)
    GT_MEMBER(Ptr<Object_0883B600_object>, f0, 0x0);
};

GT_STRUCT(Object_0883B600_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B600_object, 0x4)
    GT_MEMBER(Ptr<Object_0883B600_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0883B600_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0883B600_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0883B6D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B6D4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883B6D4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B6D4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883B6D4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B6D4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883B848, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B848, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883BBD8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883BBD8_2, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_0883BD4C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883BD4C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883BE74_object, 0x18) {
    GT_STRUCT_BEGIN(Object_0883BE74_object, 0x18)
    GT_MEMBER(u32, elements, 0x14);
};

GT_STRUCT(Object_0883BFE8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883BFE8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883C1C8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883C1C8_2, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_0883C4B4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883C4B4_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883C5BC_source, 0x4) {
    GT_STRUCT_BEGIN(Object_0883C5BC_source, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883C5BC_table, 0x14) {
    GT_STRUCT_BEGIN(Object_0883C5BC_table, 0x14)
    GT_MEMBER(u32, name0, 0x0);
    GT_MEMBER(u32, name1, 0x4);
    GT_MEMBER(u32, name2, 0x8);
    GT_MEMBER(u32, name3, 0xc);
    GT_MEMBER(u32, name4, 0x10);
};

GT_STRUCT(Object_0883C7EC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883C7EC_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883CB34_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883CB34_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883D494_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883D494_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883D73C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883D73C_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883DA48_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883DA48_2, 0x4)
    GT_MEMBER(Ptr<Object_0883DA48_object>, f0, 0x0);
};

GT_STRUCT(Object_0883DA48_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0883DA48_object, 0x4)
    GT_MEMBER(Ptr<Object_0883DA48_table>, table, 0x0);
};

GT_STRUCT(Object_0883DA48_table, 0x40) {
    GT_STRUCT_BEGIN(Object_0883DA48_table, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_0883DB94_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883DB94_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883E058_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883E058_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883E228_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883E228_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883E3E0_target, 0x18) {
    GT_STRUCT_BEGIN(Object_0883E3E0_target, 0x18)
    GT_MEMBER(u32, elements, 0x14);
};

GT_STRUCT(Object_0883E534_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883E534_2, 0x4)
    GT_MEMBER(Ptr<u32>, course, 0x0);
};

GT_STRUCT(Object_0883E6B0_entries, 0x18) {
    GT_STRUCT_BEGIN(Object_0883E6B0_entries, 0x18)
    GT_MEMBER(u32, elements, 0x14);
};

GT_STRUCT(Object_0883E7CC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883E7CC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883E924_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883E924_2, 0x4)
    GT_MEMBER(Ptr<Object_0883E924_object>, f0, 0x0);
};

GT_STRUCT(Object_0883E924_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0883E924_object, 0x4)
    GT_MEMBER(Ptr<Object_0883E924_table>, table, 0x0);
};

GT_STRUCT(Object_0883E924_table, 0x40) {
    GT_STRUCT_BEGIN(Object_0883E924_table, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_0883E9A8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883E9A8_2, 0x4)
    GT_MEMBER(u32, checked, 0x0);
};

GT_STRUCT(Object_0883EB00_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883EB00_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883EC3C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0883EC3C_2, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0883ED54_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883ED54_2, 0x8)
    GT_MEMBER(u32, source, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883ED54_array, 0x18) {
    GT_STRUCT_BEGIN(Object_0883ED54_array, 0x18)
    GT_MEMBER(u32, elements, 0x14);
};

GT_STRUCT(Object_0883ED54_chosen, 0x8) {
    GT_STRUCT_BEGIN(Object_0883ED54_chosen, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883ED54_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_0883ED54_cursor, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_0883F10C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883F10C_2, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_0883F1FC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883F1FC_2, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_0883F2E8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883F2E8_2, 0x8)
    GT_MEMBER(u32, source, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883F40C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0883F40C_2, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0883F654_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883F654_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0883F73C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883F73C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0883F9A8_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_0883F9A8_entry, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_0883FB1C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0883FB1C_2, 0x8)
    GT_MEMBER(Ptr<Object_0883FB1C_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0883FB1C_object>, f4, 0x4);
};

GT_STRUCT(Object_0883FB1C_listed_length, 0x28) {
    GT_STRUCT_BEGIN(Object_0883FB1C_listed_length, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_0883FB1C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0883FB1C_object, 0x4)
    GT_MEMBER(Ptr<Object_0883FB1C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_0883FB1C_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_0883FB1C_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_0883FB1C_vtable, 0x88) {
    GT_STRUCT_BEGIN(Object_0883FB1C_vtable, 0x88)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_0883FD7C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0883FD7C_2, 0x4)
    GT_MEMBER(u32, maker, 0x0);
};

GT_STRUCT(Object_0883FD7C_entries, 0x28) {
    GT_STRUCT_BEGIN(Object_0883FD7C_entries, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_0883FF50_entries, 0x18) {
    GT_STRUCT_BEGIN(Object_0883FF50_entries, 0x18)
    GT_MEMBER(u32, labels, 0x14);
};

GT_STRUCT(Object_0883FF50_records, 0x8) {
    GT_STRUCT_BEGIN(Object_0883FF50_records, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(mController, 0x14) {
    GT_STRUCT_BEGIN(mController, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mRaceFadeActor, 0x88) {
    GT_STRUCT_BEGIN(mRaceFadeActor, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(Ptr<Object_08808D54>, target, 0x78);
    GT_MEMBER(u32, source, 0x7c);
    GT_MEMBER(u8, continuous, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(float, speed, 0x84);
};

GT_STRUCT(mRaceSound, 0xc0) {
    GT_STRUCT_BEGIN(mRaceSound, 0xc0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0890F878, f18, 0x18);
};

GT_STRUCT(mRaceSpec, 0x1c) {
    GT_STRUCT_BEGIN(mRaceSpec, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0883A244_handle, handle, 0x14);
};

}  // namespace gt::game
