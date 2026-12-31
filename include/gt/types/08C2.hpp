// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C20060_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08C20060_holder, 0x4)
    GT_MEMBER(Ptr<Object_08C20060_object>, f0, 0x0);
};

GT_STRUCT(Object_08C20060_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C20060_object, 0x4)
    GT_MEMBER(Ptr<Object_08C20060_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08C20060_vtable, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C20060_vtable, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08C200C8_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C200C8_entry, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08C200C8_manager, 0x4) {
    GT_STRUCT_BEGIN(Object_08C200C8_manager, 0x4)
    GT_MEMBER(Ptr<Object_08C200C8_manager_0>, f0, 0x0);
};

GT_STRUCT(Object_08C200C8_manager_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08C200C8_manager_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C2016C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2016C_object, 0x4)
    GT_MEMBER(Ptr<Object_08C2016C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C2016C_object_0, 0xc4) {
    GT_STRUCT_BEGIN(Object_08C2016C_object_0, 0xc4)
    GT_MEMBER(u32, fC0, 0xc0);
};

GT_STRUCT(Object_08C2016C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2016C_result, 0x4)
    GT_MEMBER(Ptr<Object_08C2016C_object>, f0, 0x0);
};

GT_STRUCT(Object_08C201AC_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08C201AC_holder, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C20540_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08C20540_cell, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C206DC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C206DC, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C206DC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C206DC_object, 0x4)
    GT_MEMBER(Ptr<Object_08C206DC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C206DC_object_0, 0x8c) {
    GT_STRUCT_BEGIN(Object_08C206DC_object_0, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08C20910_buffer, 0x8) {
    GT_STRUCT_BEGIN(Object_08C20910_buffer, 0x8)
};

GT_STRUCT(Object_08C20910_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08C20910_element, 0x4)
    GT_MEMBER(Ptr<Object_08C20910_element_0>, f0, 0x0);
};

GT_STRUCT(Object_08C20910_element_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08C20910_element_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08C209F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C209F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08C209F0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08C209F0_object_0, 0xd4) {
    GT_STRUCT_BEGIN(Object_08C209F0_object_0, 0xd4)
    GT_MEMBER(u32, fD0, 0xd0);
};

GT_STRUCT(Object_08C209F0_slot_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08C209F0_slot_address, 0x4)
    GT_MEMBER(Ptr<Object_08C209F0_object>, f0, 0x0);
};

GT_STRUCT(Object_08C20A90, 0xc) {
    GT_STRUCT_BEGIN(Object_08C20A90, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08C20B4C_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08C20B4C_node, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C20F98_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08C20F98_first, 0x4)
    GT_MEMBER(Ptr<Object_08C20F98_pointer>, f0, 0x0);
};

GT_STRUCT(Object_08C20F98_pointer, 0x4) {
    GT_STRUCT_BEGIN(Object_08C20F98_pointer, 0x4)
    GT_MEMBER(Ptr<Object_08C20F98_table>, table, 0x0);
};

GT_STRUCT(Object_08C20F98_table, 0xd4) {
    GT_STRUCT_BEGIN(Object_08C20F98_table, 0xd4)
    GT_MEMBER(u32, target, 0xd0);
};

GT_STRUCT(Object_08C212FC, 0x9) {
    GT_STRUCT_BEGIN(Object_08C212FC, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C21340_1, 0x4c) {
    GT_STRUCT_BEGIN(Object_08C21340_1, 0x4c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Ptr<Object_08A905B4>, holder, 0x34);
    GT_MEMBER(Ptr<Object_08A61DD4_result>, f38, 0x38);
    GT_MEMBER(Ptr<Object_08A726B0>, entries, 0x3c);
    GT_MEMBER(u32, remaining_count, 0x40);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08C213F0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C213F0_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A905B4>, owner, 0x4);
    GT_MEMBER(Ptr<Object_08A726B0>, output, 0x8);
};

GT_STRUCT(Object_08C214B4_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08C214B4_holder, 0x4)
    GT_MEMBER(Ptr<Object_08C214B4_object>, f0, 0x0);
};

GT_STRUCT(Object_08C214B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C214B4_object, 0x4)
    GT_MEMBER(Ptr<Object_08C214B4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C214B4_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08C214B4_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08C21548_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21548_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2176C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2176C_object, 0x4)
    GT_MEMBER(Ptr<Object_08C2176C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C2176C_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08C2176C_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08C2176C_slot_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2176C_slot_address, 0x4)
    GT_MEMBER(Ptr<Object_08C2176C_object>, f0, 0x0);
};

GT_STRUCT(Object_08C217F4_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08C217F4_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C219C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C219C4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C21AC0_object, 0x20) {
    GT_STRUCT_BEGIN(Object_08C21AC0_object, 0x20)
    GT_MEMBER(Object_08C219C4, f14, 0x14);
};

GT_STRUCT(Object_08C21B34_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_08C21B34_holder, 0x8)
    GT_MEMBER(Ptr<Object_08C21B34_object>, f4, 0x4);
};

GT_STRUCT(Object_08C21B34_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21B34_object, 0x4)
    GT_MEMBER(Ptr<Object_08C21B34_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C21B34_object_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C21B34_object_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08C21C68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21C68_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C21C84_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21C84_table, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C21D48_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21D48_element, 0x4)
    GT_MEMBER(Ptr<Object_08C21D48_element_0>, f0, 0x0);
};

GT_STRUCT(Object_08C21D48_element_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C21D48_element_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08C21D48_element_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21D48_element_v2, 0x4)
    GT_MEMBER(Ptr<Object_08C21D48_element_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C21D48_element_v2_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C21D48_element_v2_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08C21D48_element_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21D48_element_v3, 0x4)
    GT_MEMBER(Ptr<Object_08C21D48_element_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_08C21D48_element_v3_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C21D48_element_v3_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08C21D48_element_v4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21D48_element_v4, 0x4)
    GT_MEMBER(Ptr<Object_08C21D48_element_v4_0>, f0, 0x0);
};

GT_STRUCT(Object_08C21D48_element_v4_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C21D48_element_v4_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08C21D48_last, 0x4) {
    GT_STRUCT_BEGIN(Object_08C21D48_last, 0x4)
    GT_MEMBER(Ptr<Object_08C21D48_last_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C21D48_last_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08C21D48_last_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08C21D48_rebuilt, 0x18) {
    GT_STRUCT_BEGIN(Object_08C21D48_rebuilt, 0x18)
    GT_MEMBER(u32, slot_base, 0x14);
};

GT_STRUCT(Object_08C221B0_last_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C221B0_last_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C221B0_object_method, 0x4) {
    GT_STRUCT_BEGIN(Object_08C221B0_object_method, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C225FC_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08C225FC_holder, 0x4)
    GT_MEMBER(Ptr<Object_08C225FC_holder_0>, f0, 0x0);
};

GT_STRUCT(Object_08C225FC_holder_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08C225FC_holder_0, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_08C227FC_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C227FC_list, 0x1c)
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08C22B54_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08C22B54_cell, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C22ED8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C22ED8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C22ED8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C22ED8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C22ED8_middle, 0x4) {
    GT_STRUCT_BEGIN(Object_08C22ED8_middle, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C23080_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C23080_object, 0x4)
    GT_MEMBER(Ptr<Object_08C23080_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C23080_vtable, 0x20) {
    GT_STRUCT_BEGIN(Object_08C23080_vtable, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08C23158_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C23158_target, 0x4)
    GT_MEMBER(Ptr<Object_08C23158_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C23158_vtable, 0x20) {
    GT_STRUCT_BEGIN(Object_08C23158_vtable, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C238F0_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08C238F0_list, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08C23B9C_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08C23B9C_list, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C23B9C_holder, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C23B9C_holder, 0x2c)
    GT_MEMBER(Object_08C23B9C_list, f24, 0x24);
};

GT_STRUCT(Object_08C23B9C_list_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C23B9C_list_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C23B9C_holder_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_08C23B9C_holder_v2, 0x20)
    GT_MEMBER(Object_08C23B9C_list_v2, f18, 0x18);
};

GT_STRUCT(Object_08C24358_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C24358_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C24358_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C24358_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C2441C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2441C_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C24530, 0x4) {
    GT_STRUCT_BEGIN(Object_08C24530, 0x4)
    GT_MEMBER(u32, characters, 0x0);
};

GT_STRUCT(Object_08C246E4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C246E4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C24790_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C24790_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C247E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C247E4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C24838, 0x4) {
    GT_STRUCT_BEGIN(Object_08C24838, 0x4)
    GT_MEMBER(u32, string_object, 0x0);
};

GT_STRUCT(Object_08C2486C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2486C, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08C248EC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C248EC_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C248EC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C248EC_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C249B0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C249B0_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C24AEC_gap, 0x2) {
    GT_STRUCT_BEGIN(Object_08C24AEC_gap, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08C24E6C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C24E6C_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C24FDC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C24FDC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C25A28, 0x18) {
    GT_STRUCT_BEGIN(Object_08C25A28, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, callback, 0x14);
};

GT_STRUCT(Object_08C25A3C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C25A3C, 0x24)
    GT_MEMBER(u32, getter, 0x14);
    GT_MEMBER(s32, getter_delta, 0x18);
    GT_MEMBER(u32, table_offset, 0x1c);
    GT_MEMBER(s32, setter_delta, 0x20);
};

GT_STRUCT(Object_08C25A3C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C25A3C_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C25A3C_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C25A3C_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C25A3C_entry_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C25A3C_entry_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C25A3C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C25A3C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C25A3C_target_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C25A3C_target_object, 0x4)
    GT_MEMBER(u32, entry_base, 0x0);
};

GT_STRUCT(Object_08C25CCC_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08C25CCC_3, 0x14)
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08C26014, 0x8) {
    GT_STRUCT_BEGIN(Object_08C26014, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2626C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2626C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C2626C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2626C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2626C_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2626C_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2626C_target2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2626C_target2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C26328_4, 0x14) {
    GT_STRUCT_BEGIN(Object_08C26328_4, 0x14)
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08C26414_4, 0x14) {
    GT_STRUCT_BEGIN(Object_08C26414_4, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C265FC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C265FC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C2671C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2671C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, adjust2, 0x20);
};

GT_STRUCT(Object_08C2671C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2671C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2671C_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2671C_receiver, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C267E8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C267E8, 0x24)
    GT_MEMBER(u32, function, 0x14);
    GT_MEMBER(u32, encoded, 0x18);
    GT_MEMBER(u32, next_function, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C267E8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C267E8_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C268C0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C268C0, 0x24)
    GT_MEMBER(u32, function, 0x14);
    GT_MEMBER(u32, encoded, 0x18);
    GT_MEMBER(u32, next_function, 0x1c);
    GT_MEMBER(u32, next_encoded, 0x20);
};

GT_STRUCT(Object_08C268C0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C268C0_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C269C8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C269C8, 0x24)
    GT_MEMBER(u32, function, 0x14);
    GT_MEMBER(u32, encoded, 0x18);
    GT_MEMBER(u32, next_function, 0x1c);
    GT_MEMBER(u32, next_encoded, 0x20);
};

GT_STRUCT(Object_08C269C8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C269C8_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C26DDC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C26DDC_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C26F78_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C26F78_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C27114_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C27114_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C272B0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C272B0_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2744C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2744C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C275E8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C275E8_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C27784_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C27784_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C27920_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C27920_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C27ABC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C27ABC_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C27C58_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C27C58_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C27D08, 0x14) {
    GT_STRUCT_BEGIN(Object_08C27D08, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, child_holder, 0x4);
};

GT_STRUCT(Object_08C27DC8_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08C27DC8_1, 0x0)
};

GT_STRUCT(Object_08C27E30_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08C27E30_table, 0x20)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08C27E30_value, 0x18) {
    GT_STRUCT_BEGIN(Object_08C27E30_value, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C27E30_value_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C27E30_value_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C280A0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C280A0_1, 0x18)
    GT_MEMBER(u32, root, 0x8);
    GT_MEMBER(u32, tree_entry, 0x14);
};

GT_STRUCT(Object_08C28218, 0x24) {
    GT_STRUCT_BEGIN(Object_08C28218, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, range_first, 0x14);
    GT_MEMBER(u32, range_second, 0x18);
    GT_MEMBER(u32, pair_first, 0x1c);
    GT_MEMBER(u32, pair_second, 0x20);
};

GT_STRUCT(Object_08C2822C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2822C, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, holder, 0x4);
    GT_MEMBER(u32, member, 0x8);
};

GT_STRUCT(Object_08C2822C_record, 0x54) {
    GT_STRUCT_BEGIN(Object_08C2822C_record, 0x54)
    GT_MEMBER(u32, record_word, 0x50);
};

GT_STRUCT(Object_08C28268, 0x8) {
    GT_STRUCT_BEGIN(Object_08C28268, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C28418_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C28418_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, range_second, 0x4);
};

GT_STRUCT(Object_08C28418_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C28418_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C28510_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C28510_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C28634, 0x14) {
    GT_STRUCT_BEGIN(Object_08C28634, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, core_holder, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C286C4_erased, 0x20) {
    GT_STRUCT_BEGIN(Object_08C286C4_erased, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C287AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C287AC_1, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08C28918, 0x24) {
    GT_STRUCT_BEGIN(Object_08C28918, 0x24)
    GT_MEMBER(Ptr<Object_08C28918_comparator>, comparator, 0x0);
    GT_MEMBER(Object_08B5F174, tree_header, 0x4);
};

GT_STRUCT(Object_08C28918_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08C28918_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08C28918_10, 0x24) {
    GT_STRUCT_BEGIN(Object_08C28918_10, 0x24)
    GT_MEMBER(Object_08C28918_3, f10, 0x10);
};

GT_STRUCT(Object_08C28918_comparator, 0x30) {
    GT_STRUCT_BEGIN(Object_08C28918_comparator, 0x30)
    GT_MEMBER(Ptr<Object_08C28D70_comparator>, comparator, 0x2c);
};

GT_STRUCT(Object_08C28AC0_argv, 0x10) {
    GT_STRUCT_BEGIN(Object_08C28AC0_argv, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C28AC0_flag_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C28AC0_flag_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C28D70_after, 0x24) {
    GT_STRUCT_BEGIN(Object_08C28D70_after, 0x24)
    GT_MEMBER(Object_08C28918_3, script_value, 0x10);
};

GT_STRUCT(Object_08C28D70_before, 0x24) {
    GT_STRUCT_BEGIN(Object_08C28D70_before, 0x24)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08C28918_3, script_value, 0x10);
};

GT_STRUCT(Object_08C28D70_comparator, 0x4) {
    GT_STRUCT_BEGIN(Object_08C28D70_comparator, 0x4)
    GT_MEMBER(Ptr<Object_08C28D70_comparator_0>, f0, 0x0);
};

GT_STRUCT(Object_08C28D70_comparator_0, 0xd0) {
    GT_STRUCT_BEGIN(Object_08C28D70_comparator_0, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_08C295D0_member_class, 0xd0) {
    GT_STRUCT_BEGIN(Object_08C295D0_member_class, 0xd0)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, method_address, 0xcc);
};

GT_STRUCT(Object_08C295D0_produced, 0x4) {
    GT_STRUCT_BEGIN(Object_08C295D0_produced, 0x4)
    GT_MEMBER(Ptr<Object_08C295D0_produced_class>, object_type, 0x0);
};

GT_STRUCT(Object_08C295D0_produced_class, 0x34) {
    GT_STRUCT_BEGIN(Object_08C295D0_produced_class, 0x34)
    GT_MEMBER(u32, method, 0x30);
};

GT_STRUCT(Object_08C297C8_outer, 0x18) {
    GT_STRUCT_BEGIN(Object_08C297C8_outer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C29904, 0x24) {
    GT_STRUCT_BEGIN(Object_08C29904, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C29904_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29904_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C29AD8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C29AD8_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C29B20_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08C29B20_1, 0x28)
    GT_MEMBER(u32, holder, 0x18);
};

GT_STRUCT(Object_08C29B4C_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C29B4C_1, 0x2c)
    GT_MEMBER(u32, holder, 0x1c);
};

GT_STRUCT(Object_08C29C24, 0x8) {
    GT_STRUCT_BEGIN(Object_08C29C24, 0x8)
    GT_MEMBER(u32, first_function, 0x0);
    GT_MEMBER(u32, second_function, 0x4);
};

GT_STRUCT(Object_08C29C6C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29C6C_1, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08C29C88_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29C88_1, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08C29CA4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C29CA4, 0x24)
    GT_MEMBER(u32, first_member, 0x14);
    GT_MEMBER(u32, first_adjust, 0x18);
    GT_MEMBER(u32, second_member, 0x1c);
    GT_MEMBER(u32, second_adjust, 0x20);
};

GT_STRUCT(Object_08C29CA4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29CA4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C29CA4_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29CA4_target, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C29CA4_target2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29CA4_target2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C29D7C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C29D7C, 0x2c)
    GT_MEMBER(u32, getter, 0x14);
    GT_MEMBER(u32, getter_flags, 0x18);
    GT_MEMBER(u32, offset, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C29D7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29D7C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C29D7C_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29D7C_adjusted, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C29D7C_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29D7C_base, 0x4)
    GT_MEMBER(u32, entry_base, 0x0);
};

GT_STRUCT(Object_08C29D7C_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C29D7C_entry, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_08C29EE4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C29EE4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C29EE4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C29EE4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C29EE4_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C29EE4_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2A294_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2A294_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C2A2F0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2A2F0, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, first_offset, 0x14);
    GT_MEMBER(u32, first_member, 0x18);
    GT_MEMBER(u32, second_offset, 0x1c);
    GT_MEMBER(u32, second_member, 0x20);
};

GT_STRUCT(Object_08C2A304_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2A304_2, 0x4)
    GT_MEMBER(u32, receiver, 0x0);
};

GT_STRUCT(Object_08C2A304_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2A304_entry, 0x4)
    GT_MEMBER(u32, target1, 0x0);
};

GT_STRUCT(Object_08C2A304_this1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2A304_this1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2A304_this2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2A304_this2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C2A3FC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2A3FC, 0x8)
    GT_MEMBER(u32, first_function, 0x0);
    GT_MEMBER(u32, second_function, 0x4);
};

GT_STRUCT(Object_08C2A444_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2A444_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2A444_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2A444_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2A53C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2A53C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2A6F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2A6F4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2A7B8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2A7B8_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2A9E8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2A9E8_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C2AB98_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2AB98_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2ADCC, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2ADCC, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2AE10_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C2AE10_1, 0x20)
    GT_MEMBER(Ptr<Object_08C2AE10_1>, next, 0x8);
    GT_MEMBER(Ptr<Object_08C2AE10_1>, child, 0xc);
    GT_MEMBER(u32, symbol, 0x10);
};

GT_STRUCT(Object_08C2AF5C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2AF5C, 0x4)
    GT_MEMBER(Ptr<Object_08C2AF5C_next>, next, 0x0);
};

GT_STRUCT(Object_08C2AF5C_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2AF5C_next, 0x18)
    GT_MEMBER(Ptr<Object_08C2AF5C_next>, f0, 0x0);
    GT_MEMBER(u32, holder, 0x8);
};

GT_STRUCT(Object_08C2AFBC_best, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2AFBC_best, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C2AFBC_best>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C2AFBC_best>, fC, 0xc);
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08C2AFBC, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2AFBC, 0x18)
    GT_MEMBER(Object_08C2AFBC_best, end_node, 0x4);
};

GT_STRUCT(Object_08C2B010_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2B010_1, 0x4)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_08C2B064, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2B064, 0x24)
    GT_MEMBER(Object_08B5F174, tree_header, 0x4);
};

GT_STRUCT(Object_08C2B0D4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2B0D4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C2B0D4_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2B0D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2B0D4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2B0D4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2B0D4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2B458, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2B458, 0x4)
    GT_MEMBER(Ptr<Object_08C2B458_next>, next, 0x0);
};

GT_STRUCT(Object_08C2B458_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2B458_next, 0x18)
    GT_MEMBER(Ptr<Object_08C2B458_next>, next, 0x0);
    GT_MEMBER(u32, symbol, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C2B76C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2B76C_2, 0xc)
    GT_MEMBER(u32, tail, 0x4);
};

GT_STRUCT(Object_08C2B7F0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2B7F0_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2B7F0_finish, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2B7F0_finish, 0x10)
    GT_MEMBER(u32, symbol, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2B7F0_head_end, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2B7F0_head_end, 0x10)
    GT_MEMBER(u32, symbol, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2BB2C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2BB2C, 0x10)
    GT_MEMBER(u32, symbol, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2BB2C_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2BB2C_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, string_value, 0x8);
    GT_MEMBER(u32, tail_word, 0xc);
};

GT_STRUCT(Object_08C2BB8C_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2BB8C_3, 0x10)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2BB8C_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08C2BB8C_result, 0x20)
    GT_MEMBER(u32, contents, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C2BC8C_previous, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2BC8C_previous, 0x14)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08C2BD64_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08C2BD64_node, 0x20)
    GT_MEMBER(u32, symbol, 0x10);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C2C09C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2C09C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A8E0E8_record>, record, 0x0);
};

GT_STRUCT(Object_08C2C2F0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2C2F0_2, 0x10)
    GT_MEMBER(u32, symbol, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2C3F0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2C3F0_2, 0x10)
    GT_MEMBER(u32, symbol, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2C4E0_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2C4E0_2, 0xc)
    GT_MEMBER(Object_08A6A23C_1, reference, 0x0);
};

GT_STRUCT(Object_08C2C8EC, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2C8EC, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, first_adjust, 0x14);
    GT_MEMBER(u32, first_step, 0x18);
    GT_MEMBER(u32, second_adjust, 0x1c);
    GT_MEMBER(u32, second_step, 0x20);
};

GT_STRUCT(Object_08C2CA00, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2CA00, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2CBC4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2CBC4, 0x24)
    GT_MEMBER(u32, getter, 0x14);
    GT_MEMBER(s32, getter_delta, 0x18);
    GT_MEMBER(u32, offset, 0x1c);
    GT_MEMBER(s32, f20, 0x20);
};

GT_STRUCT(Object_08C2CBC4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2CBC4_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C2CBC4_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2CBC4_entry, 0x4)
    GT_MEMBER(u32, setter, 0x0);
};

GT_STRUCT(Object_08C2CBC4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2CBC4_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2CBC4_target_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2CBC4_target_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2CC88_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2CC88_2, 0x4)
    GT_MEMBER(u32, block, 0x0);
};

GT_STRUCT(Object_08C2CC88_first_index, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2CC88_first_index, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2CC88_second_index, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2CC88_second_index, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2CDC4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2CDC4, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C2D1E8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D1E8_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C2D27C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D27C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2D27C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D27C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2D384_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D384_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C2D520_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D520_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2D68C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D68C_2, 0x8)
    GT_MEMBER(u32, static_lo, 0x0);
    GT_MEMBER(u32, static_hi, 0x4);
};

GT_STRUCT(Object_08C2D68C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D68C_3, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2D750_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2D750_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C2DCB0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2DCB0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2DE50, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2DE50, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, core_holder, 0x4);
};

GT_STRUCT(Object_08C2DEF4, 0x20) {
    GT_STRUCT_BEGIN(Object_08C2DEF4, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, end, 0x18);
    GT_MEMBER(u32, capacity, 0x1c);
};

GT_STRUCT(Object_08C2DF68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2DF68_1, 0x4)
    GT_MEMBER(Ptr<Object_08C2DF68_object>, f0, 0x0);
};

GT_STRUCT(Object_08C2DF68_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2DF68_2, 0x4)
    GT_MEMBER(Ptr<Object_08C2DF68_object_v2>, f0, 0x0);
};

GT_STRUCT(Object_08C2DF68_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2DF68_object, 0x4)
    GT_MEMBER(Ptr<Object_08C2DF68_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08C2DF68_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2DF68_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C2DF68_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2DF68_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08C2DF68_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C2DF68_object_v2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2DF68_object_v2_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C2DF68_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2DF68_shorter, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2E0AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2E0AC, 0x8)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08C2E0AC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2E0AC_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2E1DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2E1DC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2E1DC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2E1DC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2E3D8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C2E3D8, 0x24)
    GT_MEMBER(u32, first_adjust, 0x14);
    GT_MEMBER(u32, first_step, 0x18);
    GT_MEMBER(u32, second_adjust, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C2E3D8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2E3D8_2, 0x4)
    GT_MEMBER(u32, block, 0x0);
};

GT_STRUCT(Object_08C2E724_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2E724_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2E724_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2E724_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08C2E7C4, 0x50) {
    GT_STRUCT_BEGIN(Object_08C2E7C4, 0x50)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08C2EA68_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2EA68_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C2F4B8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F4B8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2F610_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F610_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2F6A4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F6A4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2F6A4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F6A4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2F7AC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F7AC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2F948_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F948_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2F9F0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F9F0, 0x8)
    GT_MEMBER(Ptr<Object_08C2F9F0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C2F9F0>, f4, 0x4);
};

GT_STRUCT(Object_08C2FC7C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2FC7C, 0x18)
    GT_MEMBER(u32, node_count, 0x14);
};

GT_STRUCT(Object_08C2FC7C_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2FC7C_2, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
};

GT_STRUCT(Object_08C2FC7C_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C2FC7C_3, 0x10)
    GT_MEMBER(u32, text, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2FC7C_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2FC7C_value, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2FC7C_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2FC7C_result, 0x18)
    GT_MEMBER(Object_08C2FC7C_value, f10, 0x10);
};

}  // namespace gt::game
