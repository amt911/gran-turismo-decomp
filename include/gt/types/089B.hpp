// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089B0284_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089B0284_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B05F8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089B05F8_slot, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_089B06B0_object_alive, 0x8) {
    GT_STRUCT_BEGIN(Object_089B06B0_object_alive, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B08E4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089B08E4_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B09CC_reference, 0x138) {
    GT_STRUCT_BEGIN(Object_089B09CC_reference, 0x138)
    GT_MEMBER(u32, f134, 0x134);
};

GT_STRUCT(Object_089B09CC_source, 0xe4) {
    GT_STRUCT_BEGIN(Object_089B09CC_source, 0xe4)
    GT_MEMBER(u32, bits, 0xe0);
};

GT_STRUCT(Object_089B14F0_cursor_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089B14F0_cursor_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B14F0_entry, 0x13c) {
    GT_STRUCT_BEGIN(Object_089B14F0_entry, 0x13c)
    GT_MEMBER(u32, flags, 0x138);
};

GT_STRUCT(Object_089B1874_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089B1874_3, 0x8)
    GT_MEMBER(Ptr<Object_08BFB9D8_2>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B1874_element, 0x64) {
    GT_STRUCT_BEGIN(Object_089B1874_element, 0x64)
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_089B1874_element_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089B1874_element_v2, 0x4)
    GT_MEMBER(Ptr<Object_089B1874_element_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_089B1874_element_v2_0, 0x164) {
    GT_STRUCT_BEGIN(Object_089B1874_element_v2_0, 0x164)
    GT_MEMBER(u32, f160, 0x160);
};

GT_STRUCT(Object_089B1874_end, 0x4) {
    GT_STRUCT_BEGIN(Object_089B1874_end, 0x4)
    GT_MEMBER(Ptr<Object_089B1874_element>, element, 0x0);
};

GT_STRUCT(Object_089B1874_pair_base, 0x8) {
    GT_STRUCT_BEGIN(Object_089B1874_pair_base, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B1874_pair_base_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_089B1874_pair_base_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B1D10_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089B1D10_3, 0x8)
    GT_MEMBER(Object_0880B184_2, f0, 0x0);
    GT_MEMBER(Object_0880B184_2, f4, 0x4);
};

GT_STRUCT(Object_089B2324_current, 0x4) {
    GT_STRUCT_BEGIN(Object_089B2324_current, 0x4)
    GT_MEMBER(Ptr<Object_089B2324_current_0>, f0, 0x0);
};

GT_STRUCT(Object_089B2324_current_0, 0x88) {
    GT_STRUCT_BEGIN(Object_089B2324_current_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_089B25B4_first_source_property_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_089B25B4_first_source_property_pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B25B4_second_source_property_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_089B25B4_second_source_property_pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B25B4_source_property, 0x8) {
    GT_STRUCT_BEGIN(Object_089B25B4_source_property, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B2E94, 0x8) {
    GT_STRUCT_BEGIN(Object_089B2E94, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
};

GT_STRUCT(Object_089B3448, 0x128) {
    GT_STRUCT_BEGIN(Object_089B3448, 0x128)
    GT_MEMBER(Ptr<Object_089B3448_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, key_count, 0x34);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(Ptr<Object_089B3448>, link, 0x3c);
    GT_MEMBER(Ptr<Object_089BCB40_group>, group_list, 0x44);
    GT_MEMBER(Ptr<Object_089B3448>, next_item, 0x54);
    GT_MEMBER(u32, hook, 0x5c);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
    GT_MEMBER(u32, string, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_089B3448_0, 0x134) {
    GT_STRUCT_BEGIN(Object_089B3448_0, 0x134)
    GT_MEMBER(u32, f130, 0x130);
};

GT_STRUCT(Object_089B3448_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089B3448_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089B3448_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3448_object, 0x4)
    GT_MEMBER(u32, slots, 0x0);
};

GT_STRUCT(Object_089B3448_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3448_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089B34B0, 0xf8) {
    GT_STRUCT_BEGIN(Object_089B34B0, 0xf8)
    GT_MEMBER(Ptr<Object_08BFD1D0>, fF4, 0xf4);
};

GT_STRUCT(Object_089B34F8, 0xf8) {
    GT_STRUCT_BEGIN(Object_089B34F8, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, first_node, 0xf4);
};

GT_STRUCT(Object_089B3560_1, 0x128) {
    GT_STRUCT_BEGIN(Object_089B3560_1, 0x128)
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_089B3688_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3688_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B3698_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3698_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B3744_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3744_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B3880_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3880_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B396C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B396C_1, 0x4)
    GT_MEMBER(u32, held_object, 0x0);
};

GT_STRUCT(Object_089B3A18_state, 0x18) {
    GT_STRUCT_BEGIN(Object_089B3A18_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089B3A9C, 0xf8) {
    GT_STRUCT_BEGIN(Object_089B3A9C, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
};

GT_STRUCT(Object_089B3A9C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3A9C_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, head, 0x0);
};

GT_STRUCT(Object_089B3A9C_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3A9C_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_089B3DC0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089B3DC0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B439C_first, 0x4) {
    GT_STRUCT_BEGIN(Object_089B439C_first, 0x4)
    GT_MEMBER(Ptr<Object_089B439C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089B439C_vtable, 0x130) {
    GT_STRUCT_BEGIN(Object_089B439C_vtable, 0x130)
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_089B4614_entry, 0x140) {
    GT_STRUCT_BEGIN(Object_089B4614_entry, 0x140)
    GT_MEMBER(u32, path, 0x130);
};

GT_STRUCT(Object_089B47EC, 0x128) {
    GT_STRUCT_BEGIN(Object_089B47EC, 0x128)
    GT_MEMBER(u32, string, 0x118);
};

GT_STRUCT(Object_089B49AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B49AC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B5008, 0xa0) {
    GT_STRUCT_BEGIN(Object_089B5008, 0xa0)
    GT_MEMBER(Ptr<Object_089B5088_vtable>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(Ptr<Object_08809BB0_1>, f74, 0x74);
    GT_MEMBER(Ptr<Object_089B5098_child>, first_child, 0x84);
    GT_MEMBER(u32, limit, 0x94);
    GT_MEMBER(u32, try_count, 0x9c);
};

GT_STRUCT(Object_089B5088_vtable, 0x1a0) {
    GT_STRUCT_BEGIN(Object_089B5088_vtable, 0x1a0)
    GT_MEMBER(u32, f19C, 0x19c);
};

GT_STRUCT(Object_089B5098_child, 0x58) {
    GT_STRUCT_BEGIN(Object_089B5098_child, 0x58)
    GT_MEMBER(Ptr<Object_089B5098_child_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_089B5098_child>, next, 0x54);
};

GT_STRUCT(Object_089B5098_child_0, 0x1b0) {
    GT_STRUCT_BEGIN(Object_089B5098_child_0, 0x1b0)
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1AC, 0x1ac);
};

GT_STRUCT(Object_089B5828, 0x144) {
    GT_STRUCT_BEGIN(Object_089B5828, 0x144)
    GT_MEMBER(Object_08B2080C, f138, 0x138);
};

GT_STRUCT(Object_089B5994_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089B5994_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089B5994_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089B5994_object, 0x4)
    GT_MEMBER(u32, slots, 0x0);
};

GT_STRUCT(Object_089B5994_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089B5994_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089B59D0_from, 0x10) {
    GT_STRUCT_BEGIN(Object_089B59D0_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, flag_a, 0xc);
    GT_MEMBER(u8, flag_b, 0xd);
};

GT_STRUCT(Object_089B59D0_1, 0x15c) {
    GT_STRUCT_BEGIN(Object_089B59D0_1, 0x15c)
    GT_MEMBER(Object_089B59D0_from, f138, 0x138);
    GT_MEMBER(u8, last, 0x15a);
};

GT_STRUCT(Object_089B60F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B60F8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B6408_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_089B6408_2, 0x2c)
    GT_MEMBER(u32, key, 0x28);
};

GT_STRUCT(Object_089B6B6C_object, 0x13c) {
    GT_STRUCT_BEGIN(Object_089B6B6C_object, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

GT_STRUCT(Object_089B6BEC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089B6BEC_3, 0x4)
    GT_MEMBER(Ptr<Object_089B6BEC_source>, source, 0x0);
};

GT_STRUCT(Object_089B6BEC_object, 0x15b) {
    GT_STRUCT_BEGIN(Object_089B6BEC_object, 0x15b)
    GT_MEMBER(u8, f15A, 0x15a);
};

GT_STRUCT(Object_089B6BEC_object_v2, 0x15b) {
    GT_STRUCT_BEGIN(Object_089B6BEC_object_v2, 0x15b)
    GT_MEMBER(u8, f15A, 0x15a);
};

GT_STRUCT(Object_089B6BEC_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089B6BEC_source, 0x4)
    GT_MEMBER(Ptr<Object_089B6BEC_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_089B6BEC_source_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089B6BEC_source_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089B6CE8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089B6CE8_3, 0x4)
    GT_MEMBER(u32, index, 0x0);
};

GT_STRUCT(Object_089B6E88_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089B6E88_object, 0x4)
    GT_MEMBER(Ptr<Object_089B6E88_table>, table, 0x0);
};

GT_STRUCT(Object_089B6E88_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_089B6E88_table, 0xd0)
    GT_MEMBER(u32, method, 0xcc);
};

GT_STRUCT(Object_089B7230, 0x15b) {
    GT_STRUCT_BEGIN(Object_089B7230, 0x15b)
    GT_MEMBER(u8, f15A, 0x15a);
};

GT_STRUCT(Object_089B7230_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B7230_1, 0x4)
    GT_MEMBER(Ptr<Object_089B7230_table>, table, 0x0);
};

GT_STRUCT(Object_089B7230_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089B7230_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089B72F4_state, 0x18) {
    GT_STRUCT_BEGIN(Object_089B72F4_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089B7574_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_089B7574_listener, 0x4)
    GT_MEMBER(Ptr<Object_089B7574_methods>, method_table, 0x0);
};

GT_STRUCT(Object_089B7574_methods, 0xd0) {
    GT_STRUCT_BEGIN(Object_089B7574_methods, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_089B7A08_label_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_089B7A08_label_table, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_089B7A08_labelled, 0x4) {
    GT_STRUCT_BEGIN(Object_089B7A08_labelled, 0x4)
    GT_MEMBER(Ptr<Object_089B7A08_label_table>, f0, 0x0);
};

GT_STRUCT(Object_089B7CF8, 0x144) {
    GT_STRUCT_BEGIN(Object_089B7CF8, 0x144)
    GT_MEMBER(Ptr<Object_089B7CF8_124>, f124, 0x124);
    GT_MEMBER(Object_08B2080C, f138, 0x138);
};

GT_STRUCT(Object_089B7CF8_124, 0xf8) {
    GT_STRUCT_BEGIN(Object_089B7CF8_124, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, fF4, 0xf4);
};

GT_STRUCT(Object_089B7E40_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089B7E40_3, 0x8)
    GT_MEMBER(Object_0881E0AC_3, f4, 0x4);
};

GT_STRUCT(Object_089B7FD8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089B7FD8_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089B8778, 0x10) {
    GT_STRUCT_BEGIN(Object_089B8778, 0x10)
    GT_MEMBER(Ptr<Object_089B8778_result>, node, 0xc);
};

GT_STRUCT(Object_089B8778_result, 0x58) {
    GT_STRUCT_BEGIN(Object_089B8778_result, 0x58)
    GT_MEMBER(Ptr<Object_089B8778_result>, next, 0x54);
};

GT_STRUCT(Object_089B8900, 0x10) {
    GT_STRUCT_BEGIN(Object_089B8900, 0x10)
    GT_MEMBER(Ptr<Object_089B8900_result>, node, 0xc);
};

GT_STRUCT(Object_089B8900_result, 0x58) {
    GT_STRUCT_BEGIN(Object_089B8900_result, 0x58)
    GT_MEMBER(Ptr<Object_089B8900_result>, next, 0x54);
};

GT_STRUCT(Object_089B8940, 0x10) {
    GT_STRUCT_BEGIN(Object_089B8940, 0x10)
    GT_MEMBER(Ptr<Object_089B8940_node>, node, 0xc);
};

GT_STRUCT(Object_089B8940_node, 0x58) {
    GT_STRUCT_BEGIN(Object_089B8940_node, 0x58)
    GT_MEMBER(Ptr<Object_089B8940_node>, next, 0x54);
};

GT_STRUCT(Object_089B89B4, 0x10) {
    GT_STRUCT_BEGIN(Object_089B89B4, 0x10)
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
};

GT_STRUCT(Object_089B8A10, 0x10) {
    GT_STRUCT_BEGIN(Object_089B8A10, 0x10)
    GT_MEMBER(Ptr<Object_08808D54>, node, 0xc);
};

GT_STRUCT(Object_089B8EE4, 0x10) {
    GT_STRUCT_BEGIN(Object_089B8EE4, 0x10)
    GT_MEMBER(Ptr<Object_08808D54>, node, 0xc);
};

GT_STRUCT(Object_089B90B4, 0x10) {
    GT_STRUCT_BEGIN(Object_089B90B4, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089B90B4_C>, fC, 0xc);
};

GT_STRUCT(Object_089B90B4_C, 0x10) {
    GT_STRUCT_BEGIN(Object_089B90B4_C, 0x10)
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
};

GT_STRUCT(Object_089B9370_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089B9370_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089B9370_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089B9370_object, 0x4)
    GT_MEMBER(u32, slot_table, 0x0);
};

GT_STRUCT(Object_089B9370_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089B9370_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089B95B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089B95B4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089B9700_object, 0x78) {
    GT_STRUCT_BEGIN(Object_089B9700_object, 0x78)
    GT_MEMBER(u32, second_group_field, 0x74);
};

GT_STRUCT(Object_089B9794_object, 0x74) {
    GT_STRUCT_BEGIN(Object_089B9794_object, 0x74)
    GT_MEMBER(u32, first_group_field, 0x70);
};

GT_STRUCT(Object_089B9C7C_state, 0x18) {
    GT_STRUCT_BEGIN(Object_089B9C7C_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089B9EA4, 0x20) {
    GT_STRUCT_BEGIN(Object_089B9EA4, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089BA0AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BA0AC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BA420, 0x4) {
    GT_STRUCT_BEGIN(Object_089BA420, 0x4)
    GT_MEMBER(Ptr<Object_089BA420_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BA420_0, 0x17c) {
    GT_STRUCT_BEGIN(Object_089BA420_0, 0x17c)
    GT_MEMBER(u32, f16C, 0x16c);
    GT_MEMBER(u32, f178, 0x178);
};

GT_STRUCT(Object_089BA420_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BA420_1, 0x4)
    GT_MEMBER(Ptr<Object_089BA420_other_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089BA420_other_vtable, 0x180) {
    GT_STRUCT_BEGIN(Object_089BA420_other_vtable, 0x180)
    GT_MEMBER(u32, f170, 0x170);
    GT_MEMBER(u32, f17C, 0x17c);
};

GT_STRUCT(Object_089BA54C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089BA54C_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089BA54C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BA54C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BA54C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089BA54C_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089BA708, 0x58) {
    GT_STRUCT_BEGIN(Object_089BA708, 0x58)
    GT_MEMBER(u32, weak_reference, 0x3c);
    GT_MEMBER(Ptr<Object_089BA9E4_list>, list, 0x44);
    GT_MEMBER(Ptr<Object_089BA708>, next_child, 0x54);
};

GT_STRUCT(Object_089BA928, 0x48) {
    GT_STRUCT_BEGIN(Object_089BA928, 0x48)
    GT_MEMBER(Ptr<Object_089BA928_group>, group, 0x44);
};

GT_STRUCT(Object_089BA928_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BA928_1, 0x4)
    GT_MEMBER(Ptr<Object_089BA928_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089BA928_child, 0x58) {
    GT_STRUCT_BEGIN(Object_089BA928_child, 0x58)
    GT_MEMBER(Ptr<Object_089BA928_child_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_089BA928_child>, next, 0x54);
};

GT_STRUCT(Object_089BA928_child_0, 0x138) {
    GT_STRUCT_BEGIN(Object_089BA928_child_0, 0x138)
    GT_MEMBER(u32, f134, 0x134);
};

GT_STRUCT(Object_089BA928_group, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BA928_group, 0x1c)
    GT_MEMBER(Ptr<Object_089BA928_child>, child, 0xc);
    GT_MEMBER(Ptr<Object_089BA928_group>, next, 0x18);
};

GT_STRUCT(Object_089BA928_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089BA928_vtable, 0xc)
    GT_MEMBER(u32, notify, 0x8);
};

GT_STRUCT(Object_089BA9E4_1, 0x58) {
    GT_STRUCT_BEGIN(Object_089BA9E4_1, 0x58)
    GT_MEMBER(Ptr<Object_089BA9E4_other_list>, f44, 0x44);
    GT_MEMBER(Ptr<Object_089BA9E4_1>, next, 0x54);
};

GT_STRUCT(Object_089BA9E4_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BA9E4_list, 0x1c)
    GT_MEMBER(Ptr<Object_089BA708>, first_child, 0xc);
    GT_MEMBER(Ptr<Object_089BA9E4_list>, next, 0x18);
};

GT_STRUCT(Object_089BA9E4_other_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BA9E4_other_list, 0x1c)
    GT_MEMBER(Ptr<Object_089BA9E4_1>, other_child, 0xc);
    GT_MEMBER(Ptr<Object_089BA9E4_other_list>, next, 0x18);
};

GT_STRUCT(Object_089BAADC, 0x50) {
    GT_STRUCT_BEGIN(Object_089BAADC, 0x50)
    GT_MEMBER(Ptr<Object_089BAADC_result>, parent, 0x4c);
};

GT_STRUCT(Object_089BAADC_result, 0x64) {
    GT_STRUCT_BEGIN(Object_089BAADC_result, 0x64)
    GT_MEMBER(Ptr<Object_089BAADC_result>, parent, 0x4c);
    GT_MEMBER(u32, flags, 0x60);
};

GT_STRUCT(Object_089BAB48, 0x40) {
    GT_STRUCT_BEGIN(Object_089BAB48, 0x40)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_089BAB48>, f3C, 0x3c);
};

GT_STRUCT(Object_089BAB88_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BAB88_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BACA0, 0x5c) {
    GT_STRUCT_BEGIN(Object_089BACA0, 0x5c)
    GT_MEMBER(Ptr<Object_089BACA0_58>, alias_name, 0x58);
};

GT_STRUCT(Object_089BACA0_58, 0x0) {
    GT_STRUCT_BEGIN(Object_089BACA0_58, 0x0)
};

GT_STRUCT(Object_089BACAC_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_089BACAC_entry, 0x4)
    GT_MEMBER(Ptr<Object_089BACAC_entry_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BACAC_entry_0, 0x20) {
    GT_STRUCT_BEGIN(Object_089BACAC_entry_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089BAF28_field, 0x8) {
    GT_STRUCT_BEGIN(Object_089BAF28_field, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089BB2FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB2FC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BB3E8, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB3E8, 0x4)
    GT_MEMBER(Ptr<Object_089BA708>, f0, 0x0);
};

GT_STRUCT(Object_089BB504_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB504_2, 0x4)
    GT_MEMBER(Ptr<Object_089BB504_object>, f0, 0x0);
};

GT_STRUCT(Object_089BB504_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB504_object, 0x4)
    GT_MEMBER(Ptr<Object_089BB504_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BB504_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089BB504_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089BB55C_1, 0x58) {
    GT_STRUCT_BEGIN(Object_089BB55C_1, 0x58)
    GT_MEMBER(Ptr<Object_089BB55C_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_089BB55C_other_list>, other_list, 0x44);
    GT_MEMBER(Ptr<Object_089BB55C_1>, next, 0x54);
};

GT_STRUCT(Object_089BB55C_found, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB55C_found, 0x4)
    GT_MEMBER(Ptr<Object_089BB55C_found_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BB55C_found_0, 0x20) {
    GT_STRUCT_BEGIN(Object_089BB55C_found_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089BB55C_other_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BB55C_other_list, 0x1c)
    GT_MEMBER(Ptr<Object_089BB55C_1>, other_child, 0xc);
    GT_MEMBER(Ptr<Object_089BB55C_other_list>, next, 0x18);
};

GT_STRUCT(Object_089BB55C_table, 0x110) {
    GT_STRUCT_BEGIN(Object_089BB55C_table, 0x110)
    GT_MEMBER(u32, method, 0x10c);
};

GT_STRUCT(Object_089BB55C_target, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB55C_target, 0x4)
    GT_MEMBER(Ptr<Object_089BB55C_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BB55C_target_0, 0xd0) {
    GT_STRUCT_BEGIN(Object_089BB55C_target_0, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_089BB6C0, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB6C0, 0x4)
    GT_MEMBER(Ptr<Object_089BA708>, f0, 0x0);
};

GT_STRUCT(Object_089BB9DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BB9DC_1, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_089BBB3C_second, 0x8) {
    GT_STRUCT_BEGIN(Object_089BBB3C_second, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089BBC34_owner, 0x50) {
    GT_STRUCT_BEGIN(Object_089BBC34_owner, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_089BBED8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089BBED8_2, 0x4)
    GT_MEMBER(Ptr<Object_089BBED8_object>, f0, 0x0);
};

GT_STRUCT(Object_089BBED8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BBED8_object, 0x4)
    GT_MEMBER(Ptr<Object_089BBED8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_089BBED8_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_089BBED8_object_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089BBF8C, 0x64) {
    GT_STRUCT_BEGIN(Object_089BBF8C, 0x64)
    GT_MEMBER(Ptr<Object_089BBF8C_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_089BBF8C_node>, node, 0x44);
    GT_MEMBER(u32, flags, 0x60);
};

GT_STRUCT(Object_089BBF8C_child, 0x58) {
    GT_STRUCT_BEGIN(Object_089BBF8C_child, 0x58)
    GT_MEMBER(Ptr<Object_089BBF8C_child>, f54, 0x54);
};

GT_STRUCT(Object_089BBF8C_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BBF8C_node, 0x1c)
    GT_MEMBER(Ptr<Object_089BBF8C_child>, child, 0xc);
    GT_MEMBER(Ptr<Object_089BBF8C_node>, next, 0x18);
};

GT_STRUCT(Object_089BBF8C_table, 0x13c) {
    GT_STRUCT_BEGIN(Object_089BBF8C_table, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

GT_STRUCT(Object_089BBF8C_table_v2, 0xd0) {
    GT_STRUCT_BEGIN(Object_089BBF8C_table_v2, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_089BBF8C_target, 0x4) {
    GT_STRUCT_BEGIN(Object_089BBF8C_target, 0x4)
    GT_MEMBER(Ptr<Object_089BBF8C_table_v2>, table, 0x0);
};

GT_STRUCT(Object_089BC2CC_table, 0x188) {
    GT_STRUCT_BEGIN(Object_089BC2CC_table, 0x188)
    GT_MEMBER(u32, f140, 0x140);
    GT_MEMBER(u32, f184, 0x184);
};

GT_STRUCT(Object_089BC7E4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089BC7E4_3, 0x4)
    GT_MEMBER(Ptr<Object_089BC7E4_first>, f0, 0x0);
};

GT_STRUCT(Object_089BC7E4_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_089BC7E4_entry, 0x14)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_089BC7E4_first, 0x18) {
    GT_STRUCT_BEGIN(Object_089BC7E4_first, 0x18)
    GT_MEMBER(Object_089613A8, f0, 0x0);
};

GT_STRUCT(Object_089BC7E4_model, 0x8) {
    GT_STRUCT_BEGIN(Object_089BC7E4_model, 0x8)
    GT_MEMBER(Ptr<Object_089BC7E4_table>, table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089BC7E4_shortest, 0x4) {
    GT_STRUCT_BEGIN(Object_089BC7E4_shortest, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_089BC7E4_table, 0x104) {
    GT_STRUCT_BEGIN(Object_089BC7E4_table, 0x104)
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_089BCB40_group, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BCB40_group, 0x1c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089B3448>, item, 0xc);
    GT_MEMBER(Ptr<Object_089BCB40_group>, f18, 0x18);
};

GT_STRUCT(Object_089BCC58_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089BCC58_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089BCFF0_1, 0x40) {
    GT_STRUCT_BEGIN(Object_089BCFF0_1, 0x40)
    GT_MEMBER(Ptr<Object_08808D54>, f3C, 0x3c);
};

GT_STRUCT(Object_089BD330_group, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BD330_group, 0x1c)
    GT_MEMBER(Ptr<Object_089BD330_item>, item, 0xc);
    GT_MEMBER(Ptr<Object_089BD330_group>, next, 0x18);
};

GT_STRUCT(Object_089BD330_item, 0x58) {
    GT_STRUCT_BEGIN(Object_089BD330_item, 0x58)
    GT_MEMBER(Ptr<Object_089BD330_item>, next, 0x54);
};

GT_STRUCT(Object_089BD330_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BD330_object, 0x4)
    GT_MEMBER(Ptr<Object_089BD330_table>, table, 0x0);
};

GT_STRUCT(Object_089BD330_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_089BD330_table, 0xd0)
    GT_MEMBER(u32, method, 0xcc);
};

GT_STRUCT(Object_089BD4DC, 0x50) {
    GT_STRUCT_BEGIN(Object_089BD4DC, 0x50)
    GT_MEMBER(Ptr<Object_089BD4DC_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_089BD4DC_cached>, cached_target, 0x40);
    GT_MEMBER(u32, parent, 0x4c);
};

GT_STRUCT(Object_089BD4DC_0, 0x188) {
    GT_STRUCT_BEGIN(Object_089BD4DC_0, 0x188)
    GT_MEMBER(u32, f180, 0x180);
    GT_MEMBER(u32, f184, 0x184);
};

GT_STRUCT(Object_089BD4DC_cached, 0x8) {
    GT_STRUCT_BEGIN(Object_089BD4DC_cached, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089BD5DC_found, 0x150) {
    GT_STRUCT_BEGIN(Object_089BD5DC_found, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_089BD668_found, 0x150) {
    GT_STRUCT_BEGIN(Object_089BD668_found, 0x150)
    GT_MEMBER(u32, target_word, 0x14c);
};

GT_STRUCT(Object_089BD694, 0x60) {
    GT_STRUCT_BEGIN(Object_089BD694, 0x60)
    GT_MEMBER(u32, list, 0x5c);
};

GT_STRUCT(Object_089BD694_first, 0x0) {
    GT_STRUCT_BEGIN(Object_089BD694_first, 0x0)
};

GT_STRUCT(Object_089BD694_lookup, 0x18) {
    GT_STRUCT_BEGIN(Object_089BD694_lookup, 0x18)
    GT_MEMBER(Object_089BB9DC_1, f14, 0x14);
};

GT_STRUCT(Object_089BD694_target, 0x4) {
    GT_STRUCT_BEGIN(Object_089BD694_target, 0x4)
    GT_MEMBER(Ptr<Object_089BD694_target_0>, f0, 0x0);
};

GT_STRUCT(Object_089BD694_target_0, 0x20) {
    GT_STRUCT_BEGIN(Object_089BD694_target_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089BD844_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089BD844_3, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_089BD8EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BD8EC_1, 0x4)
    GT_MEMBER(u32, found, 0x0);
};

GT_STRUCT(Object_089BD8EC_entry, 0x6c) {
    GT_STRUCT_BEGIN(Object_089BD8EC_entry, 0x6c)
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_089BD8EC_entry_v2, 0x4c) {
    GT_STRUCT_BEGIN(Object_089BD8EC_entry_v2, 0x4c)
    GT_MEMBER(Ptr<Object_089B8F38>, f48, 0x48);
};

GT_STRUCT(Object_089BD8EC_found, 0x18) {
    GT_STRUCT_BEGIN(Object_089BD8EC_found, 0x18)
    GT_MEMBER(Object_089BB9DC_1, f14, 0x14);
};

GT_STRUCT(Object_089BD8EC_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_089BD8EC_receiver, 0x4)
    GT_MEMBER(Ptr<Object_089BD8EC_receiver_0>, f0, 0x0);
};

GT_STRUCT(Object_089BD8EC_receiver_0, 0x154) {
    GT_STRUCT_BEGIN(Object_089BD8EC_receiver_0, 0x154)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_089BD8EC_receiver_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089BD8EC_receiver_v2, 0x4)
    GT_MEMBER(Ptr<Object_089BD8EC_receiver_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_089BD8EC_receiver_v2_0, 0x164) {
    GT_STRUCT_BEGIN(Object_089BD8EC_receiver_v2_0, 0x164)
    GT_MEMBER(u32, f160, 0x160);
};

GT_STRUCT(Object_089BDE34_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089BDE34_3, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_089BDF98, 0x68) {
    GT_STRUCT_BEGIN(Object_089BDF98, 0x68)
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_089BE0AC, 0x4) {
    GT_STRUCT_BEGIN(Object_089BE0AC, 0x4)
    GT_MEMBER(Ptr<Object_089BE0AC_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BE0AC_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_089BE0AC_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_089BE0AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BE0AC_1, 0x4)
    GT_MEMBER(Ptr<Object_089BE0AC_table>, table, 0x0);
};

GT_STRUCT(Object_089BE0AC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089BE0AC_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089BE400_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BE400_1, 0x4)
    GT_MEMBER(Ptr<Object_089BE400_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089BE400_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089BE400_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089BE4BC_source_local, 0x8) {
    GT_STRUCT_BEGIN(Object_089BE4BC_source_local, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089BE874, 0x2ac) {
    GT_STRUCT_BEGIN(Object_089BE874, 0x2ac)
    GT_MEMBER(u32, f2A8, 0x2a8);
};

GT_STRUCT(Object_089BE884_1E8, 0x8) {
    GT_STRUCT_BEGIN(Object_089BE884_1E8, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089BE884, 0x31c) {
    GT_STRUCT_BEGIN(Object_089BE884, 0x31c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0897D5D0, f38, 0x38);
    GT_MEMBER(float, f150, 0x150);
    GT_MEMBER(float, f154, 0x154);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, flags, 0x1b0);
    GT_MEMBER(float, tex_blur_x, 0x1e0);
    GT_MEMBER(float, tex_blur_y, 0x1e4);
    GT_MEMBER(Object_089BE884_1E8[4], f1E8, 0x1e8);
    GT_MEMBER(Ptr<Object_089E02C4_2>, f210, 0x210);
    GT_MEMBER(Ptr<Object_089E02C4_2>, f218, 0x218);
    GT_MEMBER(Ptr<Object_089E02C4_2>, f220, 0x220);
    GT_MEMBER(Object_0897D5D0, movie_data, 0x22c);
};

GT_STRUCT(Object_089BE884_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089BE884_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089BE884_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BE884_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BE884_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089BE884_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BEA14, 0x268) {
    GT_STRUCT_BEGIN(Object_089BEA14, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089BEDA0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BEDA0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BEE8C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089BEE8C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BEE8C_record, 0x2ad) {
    GT_STRUCT_BEGIN(Object_089BEE8C_record, 0x2ad)
    GT_MEMBER(u8, unupdate_flag, 0x2ac);
};

GT_STRUCT(Object_089BFC50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BFC50_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BF170, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF170, 0x268)
    GT_MEMBER(Object_089BFC50_1, f264, 0x264);
};

GT_STRUCT(Object_089BF1B0, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF1B0, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089BF318, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF318, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089BF39C, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF39C, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089BF400_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF400_3, 0x4)
    GT_MEMBER(Ptr<Object_089BF400_source>, source_object, 0x0);
};

GT_STRUCT(Object_089BF400_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF400_source, 0x4)
    GT_MEMBER(Ptr<Object_089BF400_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BF400_source_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089BF400_source_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089BF490, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF490, 0x268)
    GT_MEMBER(Ptr<Object_089BF490_object>, target_object, 0x264);
};

GT_STRUCT(Object_089BF490_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF490_object, 0x4)
    GT_MEMBER(Ptr<Object_089BF490_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BF490_object_0, 0x68) {
    GT_STRUCT_BEGIN(Object_089BF490_object_0, 0x68)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_089BF4FC, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF4FC, 0x268)
    GT_MEMBER(Ptr<Object_089BF4FC_object>, target_object, 0x264);
};

GT_STRUCT(Object_089BF4FC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF4FC_object, 0x4)
    GT_MEMBER(Ptr<Object_089BF4FC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BF4FC_object_0, 0x6c) {
    GT_STRUCT_BEGIN(Object_089BF4FC_object_0, 0x6c)
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_089BF568, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF568, 0x268)
    GT_MEMBER(float, audio_level, 0x244);
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089BF5D0, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF5D0, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089BF634_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF634_3, 0x4)
    GT_MEMBER(Ptr<Object_089BF634_object>, f0, 0x0);
};

GT_STRUCT(Object_089BF634_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF634_object, 0x4)
    GT_MEMBER(Ptr<Object_089BF634_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_089BF634_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089BF634_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089BF6C0_block, 0x10) {
    GT_STRUCT_BEGIN(Object_089BF6C0_block, 0x10)
    GT_MEMBER(u32, first_size, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089BF6C0, 0x23c) {
    GT_STRUCT_BEGIN(Object_089BF6C0, 0x23c)
    GT_MEMBER(Object_089BF6C0_block, video_size_block, 0x22c);
};

GT_STRUCT(Object_089BF71C, 0x268) {
    GT_STRUCT_BEGIN(Object_089BF71C, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089BF78C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF78C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089BF818, 0x260) {
    GT_STRUCT_BEGIN(Object_089BF818, 0x260)
    GT_MEMBER(Object_08A19BA0, key_lock_cache, 0x22c);
};

GT_STRUCT(Object_089BF818_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089BF818_1, 0x4)
    GT_MEMBER(Ptr<Object_08A19BA0_first>, f0, 0x0);
};

GT_STRUCT(Object_089BF8EC, 0x260) {
    GT_STRUCT_BEGIN(Object_089BF8EC, 0x260)
    GT_MEMBER(Object_08A19688, key_cache, 0x22c);
};

GT_STRUCT(Object_089BF978_3, 0x0) {
    GT_STRUCT_BEGIN(Object_089BF978_3, 0x0)
};

GT_STRUCT(Object_089BFC50, 0x0) {
    GT_STRUCT_BEGIN(Object_089BFC50, 0x0)
};

GT_STRUCT(Object_089BFE58_1, 0x240) {
    GT_STRUCT_BEGIN(Object_089BFE58_1, 0x240)
    GT_MEMBER(u32, movie_name, 0x230);
};

GT_STRUCT(mNodeEvent, 0x20) {
    GT_STRUCT_BEGIN(mNodeEvent, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, name, 0x1c);
};

GT_STRUCT(mNodeGroup, 0x80) {
    GT_STRUCT_BEGIN(mNodeGroup, 0x80)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, type_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(Object_089B8804, child_list, 0x64);
};

GT_STRUCT(mOptionMenu, 0x180) {
    GT_STRUCT_BEGIN(mOptionMenu, 0x180)
    GT_MEMBER(u8, repeat, 0x144);
};

GT_STRUCT(mProgressFace, 0x240) {
    GT_STRUCT_BEGIN(mProgressFace, 0x240)
    GT_MEMBER(u8, raw_mode, 0x230);
};

}  // namespace gt::game
