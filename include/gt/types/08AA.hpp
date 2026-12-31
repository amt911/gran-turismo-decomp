// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08AA0134_found, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0134_found, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA03E8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA03E8_slot, 0x4)
    GT_MEMBER(u32, loader, 0x0);
};

GT_STRUCT(Object_08AA0528, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0528, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA0528_entry_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0528_entry_slot, 0x4)
    GT_MEMBER(u32, entry, 0x0);
};

GT_STRUCT(Object_08AA0690_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0690_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA0984, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0984, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA0CAC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0CAC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA0D0C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0D0C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA0D94_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA0D94_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA15C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA15C0_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA15C0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08AA15C0_object_0, 0xe0) {
    GT_STRUCT_BEGIN(Object_08AA15C0_object_0, 0xe0)
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08AA15C0_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA15C0_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08AA15C0_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08AA15C0_object_v2_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08AA15C0_object_v2_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08AA17F8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA17F8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA18F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA18F0, 0x4)
    GT_MEMBER(Ptr<Object_08AA18F0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08AA18F0_vtable, 0x110) {
    GT_STRUCT_BEGIN(Object_08AA18F0_vtable, 0x110)
    GT_MEMBER(u32, write_byte_method, 0x10c);
};

GT_STRUCT(Object_08AA195C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA195C, 0x4)
    GT_MEMBER(Ptr<Object_08AA195C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA195C_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08AA195C_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08AA1988, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1988, 0x4)
    GT_MEMBER(Ptr<Object_08AA1988_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AA1988_table, 0x114) {
    GT_STRUCT_BEGIN(Object_08AA1988_table, 0x114)
    GT_MEMBER(u32, target, 0x110);
};

GT_STRUCT(Object_08AA199C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA199C, 0x4)
    GT_MEMBER(Ptr<Object_08AA199C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08AA199C_vtable, 0x110) {
    GT_STRUCT_BEGIN(Object_08AA199C_vtable, 0x110)
    GT_MEMBER(u32, write_byte_method, 0x10c);
};

GT_STRUCT(Object_08AA19C8_object, 0x114) {
    GT_STRUCT_BEGIN(Object_08AA19C8_object, 0x114)
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(u32, method, 0x110);
};

GT_STRUCT(Object_08AA1A28, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1A28, 0x4)
    GT_MEMBER(Ptr<Object_08AA1A28_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA1A28_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08AA1A28_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08AA1A8C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1A8C, 0x4)
    GT_MEMBER(Ptr<Object_08AA1A8C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA1A8C_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08AA1A8C_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08AA1AD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1AD8, 0x4)
    GT_MEMBER(Ptr<Object_08AA1AD8_0>, f0, 0x0);
};

GT_STRUCT(Object_08AA1AD8_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08AA1AD8_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08AA1B3C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1B3C, 0x4)
    GT_MEMBER(Ptr<Object_08AA1B3C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA1B3C_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08AA1B3C_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08AA1B84_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1B84_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA1C2C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1C2C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA1C8C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1C8C, 0x4)
    GT_MEMBER(Ptr<Object_08AA1C8C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA1C8C_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08AA1C8C_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08AA1C8C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA1C8C_1, 0x8)
    GT_MEMBER(Ptr<Object_08AA1C8C>, member, 0x4);
};

GT_STRUCT(Object_08AA1CF8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA1CF8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA1DE8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1DE8, 0x4)
    GT_MEMBER(Ptr<Object_08AA1DE8_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA1DE8_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08AA1DE8_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08AA1DE8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA1DE8_1, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08AA1EA4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA1EA4_1, 0x8)
    GT_MEMBER(u32, target, 0x4);
};

GT_STRUCT(Object_08AA1EAC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA1EAC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA1F40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA1F40_1, 0x4)
    GT_MEMBER(u32, string, 0x0);
};

GT_STRUCT(Object_08AA2244_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AA2244_table, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08AA2508_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2508_1, 0x4)
    GT_MEMBER(Ptr<Object_08AA2508_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA2508_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2508_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA2508_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA2508_object_0, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AA2508_object_0, 0x4c)
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08AA257C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA257C_1, 0x4)
    GT_MEMBER(Ptr<Object_08AA257C_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA257C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA257C_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA257C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA257C_object_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AA257C_object_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08AA25F0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA25F0_1, 0x4)
    GT_MEMBER(Ptr<Object_08AA25F0_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA25F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA25F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA25F0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA25F0_object_0, 0x48) {
    GT_STRUCT_BEGIN(Object_08AA25F0_object_0, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08AA274C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA274C_1, 0x4)
    GT_MEMBER(Ptr<Object_08AA274C_obj>, f0, 0x0);
};

GT_STRUCT(Object_08AA274C_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA274C_obj, 0x4)
    GT_MEMBER(Ptr<Object_08AA274C_obj_0>, f0, 0x0);
};

GT_STRUCT(Object_08AA274C_obj_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08AA274C_obj_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08AA27A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA27A4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA27FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA27FC_1, 0x4)
    GT_MEMBER(Ptr<Object_08AA27FC_obj>, f0, 0x0);
};

GT_STRUCT(Object_08AA27FC_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA27FC_obj, 0x4)
    GT_MEMBER(Ptr<Object_08AA27FC_obj_0>, f0, 0x0);
};

GT_STRUCT(Object_08AA27FC_obj_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AA27FC_obj_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AA2854, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2854, 0x4)
    GT_MEMBER(Ptr<Object_08AA2854_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA2854_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2854_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA2854_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AA2854_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AA2854_table, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08AA2898_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2898_object, 0x4)
    GT_MEMBER(u32, float_value, 0x0);
};

GT_STRUCT(Object_08AA28DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA28DC, 0x4)
    GT_MEMBER(Ptr<Object_08AA28DC_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA28DC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA28DC_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA28DC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AA28DC_table, 0x54) {
    GT_STRUCT_BEGIN(Object_08AA28DC_table, 0x54)
    GT_MEMBER(u32, method, 0x50);
};

GT_STRUCT(Object_08AA2920_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2920_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA2920_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA2920_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08AA2920_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08AA2964, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2964, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA29A8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA29A8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA29EC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA29EC, 0x4)
    GT_MEMBER(Ptr<Object_08AA29EC_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA29EC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA29EC_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA29EC_table>, f0, 0x0);
};

GT_STRUCT(Object_08AA29EC_table, 0x44) {
    GT_STRUCT_BEGIN(Object_08AA29EC_table, 0x44)
    GT_MEMBER(u32, method, 0x40);
};

GT_STRUCT(Object_08AA2A30_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2A30_object, 0x4)
    GT_MEMBER(u32, integer_value, 0x0);
};

GT_STRUCT(Object_08AA2A74, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2A74, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA2A74_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2A74_holder, 0x4)
    GT_MEMBER(Ptr<Object_08AA2A74_holder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA2A74_holder_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AA2A74_holder_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08AA2AB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2AB8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA2AB8_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2AB8_holder, 0x4)
    GT_MEMBER(Ptr<Object_08AA2AB8_holder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA2AB8_holder_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08AA2AB8_holder_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AA2AFC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2AFC_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA2AFC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA2AFC_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08AA2AFC_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08AA2B40, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2B40, 0x4)
    GT_MEMBER(Ptr<Object_08AA2B40_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA2B40_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA2B40_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA2B40_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08AA2B40_vtable, 0x40) {
    GT_STRUCT_BEGIN(Object_08AA2B40_vtable, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08AA2FE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA2FE4, 0x8)
    GT_MEMBER(Ptr<Object_08AA2FE4_1>, head, 0x0);
    GT_MEMBER(Ptr<Object_08AA2FE4_1>, last, 0x4);
};

GT_STRUCT(Object_08AA2FE4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA2FE4_1, 0x8)
    GT_MEMBER(Ptr<Object_08AA2FE4_1>, f4, 0x4);
};

GT_STRUCT(Object_08AA3010, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA3010, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA3028, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA3028, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA3034, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA3034, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA3040, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3040, 0x4)
    GT_MEMBER(Ptr<Object_08AA3040_node>, head, 0x0);
};

GT_STRUCT(Object_08AA3040_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA3040_node, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AA3040_node>, f4, 0x4);
};

GT_STRUCT(Object_08AA3088, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA3088, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA34F0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA34F0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA3568_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3568_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08AA3758_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3758_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08AA37D4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA37D4_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08AA3850_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3850_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA3850_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA3850_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08AA3850_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08AA3928_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3928_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA3928_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA3928_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08AA3928_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08AA39FC_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08AA39FC_2, 0xc)
    GT_MEMBER(Object_08AA34F0_2, f0, 0x0);
    GT_MEMBER(Object_08AA34F0_2, f4, 0x4);
    GT_MEMBER(Object_08AA34F0_2, f8, 0x8);
};

GT_STRUCT(Object_08AA3CD8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3CD8_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08AA3DD0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3DD0_2, 0x4)
    GT_MEMBER(Ptr<Object_08AA3DD0_object>, f0, 0x0);
};

GT_STRUCT(Object_08AA3DD0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3DD0_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA3DD0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA3DD0_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08AA3DD0_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08AA3E4C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3E4C_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08AA3F44_destination, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA3F44_destination, 0x4)
    GT_MEMBER(Ptr<u8>, text, 0x0);
};

GT_STRUCT(Object_08AA3F44, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA3F44, 0x8)
    GT_MEMBER(Object_08AA3F44_destination, f4, 0x4);
};

GT_STRUCT(Object_08AA3F44_begin, 0x2) {
    GT_STRUCT_BEGIN(Object_08AA3F44_begin, 0x2)
    GT_MEMBER(u8, character, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AA3F44_size, 0x0) {
    GT_STRUCT_BEGIN(Object_08AA3F44_size, 0x0)
};

GT_STRUCT(Object_08AA4330, 0x14) {
    GT_STRUCT_BEGIN(Object_08AA4330, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA4330_empty_rep, 0x0) {
    GT_STRUCT_BEGIN(Object_08AA4330_empty_rep, 0x0)
};

GT_STRUCT(Object_08AA4748_start, 0x2) {
    GT_STRUCT_BEGIN(Object_08AA4748_start, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AA48E0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA48E0_2, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08AA4C64, 0x2) {
    GT_STRUCT_BEGIN(Object_08AA4C64, 0x2)
    GT_MEMBER(u8, first_character, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AA4C64_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08AA4C64_1, 0x2)
    GT_MEMBER(s8, first_character, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AA4C64_current, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA4C64_current, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08AA4C64_cursor, 0x2) {
    GT_STRUCT_BEGIN(Object_08AA4C64_cursor, 0x2)
    GT_MEMBER(s8[1], f0, 0x0);
    GT_MEMBER(u8, next_char, 0x1);
};

GT_STRUCT(Object_08AA4C64_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA4C64_element, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08AA51E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA51E0_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08AA553C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA553C_1, 0x4)
    GT_MEMBER(u32, string, 0x0);
};

GT_STRUCT(Object_08AA5D2C, 0x28) {
    GT_STRUCT_BEGIN(Object_08AA5D2C, 0x28)
    GT_MEMBER(Ptr<Object_08AA5D2C_object>, held_object, 0x0);
    GT_MEMBER(Object_0896BF44, string_table, 0x4);
};

GT_STRUCT(Object_08AA5D2C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA5D2C_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA5D2C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA5D2C_object_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08AA5D2C_object_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08AA6178_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6178_1, 0x4)
    GT_MEMBER(u32, string, 0x0);
};

GT_STRUCT(Object_08AA61D8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA61D8, 0x4)
    GT_MEMBER(Ptr<Object_08AA61D8_object>, held_object, 0x0);
};

GT_STRUCT(Object_08AA61D8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA61D8_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA6664_found, 0x18) {
    GT_STRUCT_BEGIN(Object_08AA6664_found, 0x18)
    GT_MEMBER(Ptr<Object_08A5D460>, f14, 0x14);
};

GT_STRUCT(Object_08AA6740, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AA6740, 0x2c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AA6824, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AA6824, 0x2c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AA6908, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6908, 0x4)
    GT_MEMBER(u32, string, 0x0);
};

GT_STRUCT(Object_08AA6908_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08AA6908_1, 0x28)
    GT_MEMBER(Object_08C30F28, string_vector, 0x1c);
};

GT_STRUCT(Object_08AA6A4C_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08AA6A4C_node, 0x20)
    GT_MEMBER(u32, string_value, 0x10);
    GT_MEMBER(u32, string_index, 0x14);
};

GT_STRUCT(Object_08AA6CBC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6CBC_2, 0x4)
    GT_MEMBER(Ptr<u8>, write_cursor, 0x0);
};

GT_STRUCT(Object_08AA6E38_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6E38_2, 0x4)
    GT_MEMBER(Ptr<u8>, cursor, 0x0);
};

GT_STRUCT(Object_08AA71CC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA71CC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA7464_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA7464_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08AA8168_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA8168_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08AA8F1C, 0x0) {
    GT_STRUCT_BEGIN(Object_08AA8F1C, 0x0)
};

GT_STRUCT(Object_08AA8F1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA8F1C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA8F38, 0x44) {
    GT_STRUCT_BEGIN(Object_08AA8F38, 0x44)
    GT_MEMBER(Ptr<Object_08A71B00>, stream, 0x4);
    GT_MEMBER(Object_0896BF44, map, 0x8);
    GT_MEMBER(Object_08C30F28, vector, 0x38);
};

GT_STRUCT(Object_08AA8F88, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA8F88, 0x8)
    GT_MEMBER(Ptr<Object_08AA1DE8>, f4, 0x4);
};

GT_STRUCT(Object_08AA9028, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9028, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA9070, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9070, 0x8)
    GT_MEMBER(Ptr<Object_08A71B00>, held_object, 0x4);
};

GT_STRUCT(Object_08AA90B8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA90B8, 0x8)
    GT_MEMBER(Ptr<Object_08AA1DE8>, f4, 0x4);
};

GT_STRUCT(Object_08AA9100, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9100, 0x8)
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08AA9158, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9158, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA91F8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA91F8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA9288, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9288, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA92D0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA92D0, 0x8)
    GT_MEMBER(Ptr<Object_08AA1B3C>, f4, 0x4);
};

GT_STRUCT(Object_08AA9318, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9318, 0x8)
    GT_MEMBER(Ptr<Object_08AA1AD8>, f4, 0x4);
};

GT_STRUCT(Object_08AA9360, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9360, 0x8)
    GT_MEMBER(Ptr<Object_08AA1A8C>, held_object, 0x4);
};

GT_STRUCT(Object_08AA93A8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA93A8, 0x8)
    GT_MEMBER(Ptr<Object_08AA1A28>, f4, 0x4);
};

GT_STRUCT(Object_08AA93F0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA93F0, 0x8)
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08AA9438, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9438, 0x8)
    GT_MEMBER(Ptr<Object_08A71B00>, f4, 0x4);
};

GT_STRUCT(Object_08AA94C8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA94C8, 0x8)
    GT_MEMBER(Ptr<Object_08AA1988>, f4, 0x4);
};

GT_STRUCT(Object_08AA9510, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9510, 0x8)
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08AA9558, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9558, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA95A0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA95A0, 0x8)
    GT_MEMBER(Ptr<Object_08AA18F0>, held_object, 0x4);
};

GT_STRUCT(Object_08AA95E8_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08AA95E8_1, 0x48)
    GT_MEMBER(Ptr<Object_08A71B00>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, strings, 0x38);
    GT_MEMBER(u32, version, 0x44);
};

GT_STRUCT(Object_08AA961C, 0x44) {
    GT_STRUCT_BEGIN(Object_08AA961C, 0x44)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, source_holder, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_0896BF44, f20, 0x20);
};

GT_STRUCT(Object_08AA961C_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA961C_list, 0x8)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08AA97D4_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08AA97D4_node, 0x18)
    GT_MEMBER(Ptr<Object_08AA97D4_object>, f14, 0x14);
};

GT_STRUCT(Object_08AA97D4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA97D4_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA97D4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AA97D4_object_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA97D4_object_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA9B68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA9B68_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA9BEC, 0x44) {
    GT_STRUCT_BEGIN(Object_08AA9BEC, 0x44)
    GT_MEMBER(Ptr<Object_08A71B00>, key_stamp, 0x4);
    GT_MEMBER(Object_0896BF44, key_stamp_map, 0x20);
};

GT_STRUCT(Object_08AA9BEC_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA9BEC_shorter, 0x4)
    GT_MEMBER(u32, key_stamp, 0x0);
};

GT_STRUCT(Object_08AA9D84_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA9D84_node, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA9D84_value_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA9D84_value_slot, 0x4)
    GT_MEMBER(Ptr<Object_08AA9D84_node>, node, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell, 0x4)
    GT_MEMBER(Ptr<Object_08C312CC>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v10, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v10, 0x4)
    GT_MEMBER(Ptr<Object_08AAA2C0_cell_v10_0>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v10_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v10_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AAA2C0_cell_v11, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v11, 0x4)
    GT_MEMBER(Ptr<Object_08C3140C>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v12, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v12, 0x4)
    GT_MEMBER(Ptr<Object_08C31404>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v13, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v13, 0x4)
    GT_MEMBER(Ptr<Object_08C313FC>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v14, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v14, 0x4)
    GT_MEMBER(Ptr<Object_08C313F4>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v15, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v15, 0x4)
    GT_MEMBER(Ptr<Object_08C313DC>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v16, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v16, 0x4)
    GT_MEMBER(Ptr<Object_08C313D4>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v17, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v17, 0x4)
    GT_MEMBER(Ptr<Object_08C313CC>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v18, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v18, 0x4)
    GT_MEMBER(Ptr<Object_08C313C4>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v2, 0x4)
    GT_MEMBER(Ptr<Object_08C313E4>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v3, 0x4)
    GT_MEMBER(Ptr<Object_08C313EC>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v4, 0x4)
    GT_MEMBER(Ptr<Object_08C313BC>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v5, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v5, 0x4)
    GT_MEMBER(Ptr<Object_08C31FB4>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v6, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v6, 0x4)
    GT_MEMBER(Ptr<Object_08C33268>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v7, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v7, 0x4)
    GT_MEMBER(Ptr<Object_08C32AFC>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v8, 0x4)
    GT_MEMBER(Ptr<Object_08C32D1C>, f0, 0x0);
};

GT_STRUCT(Object_08AAA2C0_cell_v9, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAA2C0_cell_v9, 0x4)
    GT_MEMBER(Ptr<Object_08C32FCC>, f0, 0x0);
};

GT_STRUCT(Object_08AAACF4_handler, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAACF4_handler, 0x4)
    GT_MEMBER(Ptr<Object_08AAACF4_table>, f0, 0x0);
};

GT_STRUCT(Object_08AAACF4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08AAACF4_table, 0xc)
    GT_MEMBER(u32, type_handler, 0x8);
};

GT_STRUCT(Object_08AAADC8_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08AAADC8_node, 0x20)
    GT_MEMBER(u32, string_value, 0x10);
    GT_MEMBER(u32, string_index, 0x14);
};

GT_STRUCT(Object_08AAB548, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAB548, 0x8)
    GT_MEMBER(u32, table, 0x0);
    GT_MEMBER(u32, index, 0x4);
};

GT_STRUCT(Object_08AAB5B4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAB5B4, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AAB67C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAB67C, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08AAB67C_size0, 0x0) {
    GT_STRUCT_BEGIN(Object_08AAB67C_size0, 0x0)
};

GT_STRUCT(Object_08AAB738, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAB738, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AABB74_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AABB74_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AABD2C_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08AABD2C_2, 0x20)
    GT_MEMBER(Ptr<Object_08AABD2C_node>, node, 0x18);
    GT_MEMBER(Ptr<u16>, f1C, 0x1c);
};

GT_STRUCT(Object_08AABD2C_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08AABD2C_node, 0x10)
    GT_MEMBER(Ptr<u16>, fC, 0xc);
};

GT_STRUCT(Object_08AABDA4_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08AABDA4_1, 0x20)
    GT_MEMBER(Ptr<Object_08AABDA4_owner>, owner, 0x18);
    GT_MEMBER(Ptr<u16>, f1C, 0x1c);
};

GT_STRUCT(Object_08AABDA4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AABDA4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AABDA4_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_08AABDA4_owner, 0x10)
    GT_MEMBER(Ptr<u16>, destination, 0xc);
};

GT_STRUCT(Object_08AAC03C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAC03C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AAC1F4_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08AAC1F4_2, 0x20)
    GT_MEMBER(Ptr<Object_08AAC1F4_node>, node, 0x18);
    GT_MEMBER(Ptr<u8>, f1C, 0x1c);
};

GT_STRUCT(Object_08AAC1F4_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08AAC1F4_node, 0x10)
    GT_MEMBER(Ptr<u8>, fC, 0xc);
};

GT_STRUCT(Object_08AAC26C_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08AAC26C_1, 0x20)
    GT_MEMBER(Ptr<Object_08AAC26C_holder>, f18, 0x18);
    GT_MEMBER(Ptr<u8>, target, 0x1c);
};

GT_STRUCT(Object_08AAC26C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAC26C_2, 0x4)
    GT_MEMBER(Ptr<Object_08AAC26C_object>, f0, 0x0);
};

GT_STRUCT(Object_08AAC26C_holder, 0x10) {
    GT_STRUCT_BEGIN(Object_08AAC26C_holder, 0x10)
    GT_MEMBER(Ptr<u8>, fC, 0xc);
};

GT_STRUCT(Object_08AAC26C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAC26C_object, 0x4)
    GT_MEMBER(Ptr<Object_08AAC26C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08AAC26C_object_0, 0x48) {
    GT_STRUCT_BEGIN(Object_08AAC26C_object_0, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08AAC504_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAC504_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AAC570_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAC570_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AAC6BC_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08AAC6BC_2, 0x20)
    GT_MEMBER(Ptr<Object_08AAC6BC_fallback>, fallback, 0x18);
    GT_MEMBER(Ptr<s8>, source, 0x1c);
};

GT_STRUCT(Object_08AAC6BC_fallback, 0x10) {
    GT_STRUCT_BEGIN(Object_08AAC6BC_fallback, 0x10)
    GT_MEMBER(Ptr<s8>, source, 0xc);
};

GT_STRUCT(Object_08AAC738_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08AAC738_1, 0x20)
    GT_MEMBER(Ptr<Object_08AAC738_target>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08AAC738_target>, f1C, 0x1c);
};

GT_STRUCT(Object_08AAC738_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAC738_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AAC738_target, 0x10) {
    GT_STRUCT_BEGIN(Object_08AAC738_target, 0x10)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AAC738_target>, fC, 0xc);
};

GT_STRUCT(Object_08AAC958_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAC958_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AAC96C, 0x8c) {
    GT_STRUCT_BEGIN(Object_08AAC96C, 0x8c)
    GT_MEMBER(Object_08C345A8, f68, 0x68);
};

GT_STRUCT(Object_08AACAF8, 0x8c) {
    GT_STRUCT_BEGIN(Object_08AACAF8, 0x8c)
    GT_MEMBER(Object_08C345A8, name_table, 0x68);
};

GT_STRUCT(Object_08AACAF8_found, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AACAF8_found, 0x1c)
    GT_MEMBER(Ptr<Object_088AFB3C_next>, f18, 0x18);
};

GT_STRUCT(Object_08AACAF8_other_rep, 0x4) {
    GT_STRUCT_BEGIN(Object_08AACAF8_other_rep, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08AACAF8_pick, 0x4) {
    GT_STRUCT_BEGIN(Object_08AACAF8_pick, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08AACD84, 0x8c) {
    GT_STRUCT_BEGIN(Object_08AACD84, 0x8c)
    GT_MEMBER(Object_08C345A8, f68, 0x68);
};

GT_STRUCT(Object_08AACE40, 0x8c) {
    GT_STRUCT_BEGIN(Object_08AACE40, 0x8c)
    GT_MEMBER(Object_08C345A8, f68, 0x68);
};

GT_STRUCT(Object_08AACE40_extra, 0xc) {
    GT_STRUCT_BEGIN(Object_08AACE40_extra, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AACE40_extra_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AACE40_extra_node, 0x1c)
    GT_MEMBER(Ptr<Object_08AACE40_extra>, extra_record, 0x18);
};

GT_STRUCT(Object_08AACE40_first_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AACE40_first_node, 0x1c)
    GT_MEMBER(Ptr<Object_08A69798_1>, f18, 0x18);
};

GT_STRUCT(Object_08AACE40_record_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AACE40_record_0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AACE40_record_10, 0xc) {
    GT_STRUCT_BEGIN(Object_08AACE40_record_10, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AACE40_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AACE40_record, 0x1c)
    GT_MEMBER(Object_08AACE40_record_0[1], f0, 0x0);
    GT_MEMBER(Object_08AACE40_record_10[1], f10, 0x10);
};

GT_STRUCT(Object_08AACE40_record_v2_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AACE40_record_v2_0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AACE40_record_v2_10, 0xc) {
    GT_STRUCT_BEGIN(Object_08AACE40_record_v2_10, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AACE40_record_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AACE40_record_v2, 0x1c)
    GT_MEMBER(Object_08AACE40_record_v2_0[1], f0, 0x0);
    GT_MEMBER(Object_08AACE40_record_v2_10[1], f10, 0x10);
};

GT_STRUCT(Object_08AACE40_second_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AACE40_second_node, 0x1c)
    GT_MEMBER(Ptr<Object_08A69798_1>, f18, 0x18);
};

GT_STRUCT(Object_08AAD700_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAD700_1, 0x18)
    GT_MEMBER(u32, check, 0x14);
};

GT_STRUCT(Object_08AAD700_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAD700_2, 0x4)
    GT_MEMBER(u32, owner, 0x0);
};

GT_STRUCT(Object_08AAD700_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAD700_entry, 0x18)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, check, 0x4);
    GT_MEMBER(u32, owner, 0x8);
};

GT_STRUCT(Object_08AAD7A0, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAD7A0, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AAD860_element, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAD860_element, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AAD860, 0x8018) {
    GT_STRUCT_BEGIN(Object_08AAD860, 0x8018)
    GT_MEMBER(Object_08AAD860_element, f8000, 0x8000);
};

GT_STRUCT(Object_08AAD8BC_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_08AAD8BC_slot, 0x10)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, cache_key, 0x4);
    GT_MEMBER(u32, stamp, 0x8);
    GT_MEMBER(u32, holder, 0xc);
};

GT_STRUCT(Object_08AAD93C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAD93C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AAD93C_slot, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAD93C_slot, 0x18)
    GT_MEMBER(Ptr<Object_08808D54>, key, 0x0);
    GT_MEMBER(u32, cache_key, 0x4);
    GT_MEMBER(u32, stamp, 0x8);
};

GT_STRUCT(Object_08AAD9C4_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AAD9C4_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AAD9C4, 0x8000) {
    GT_STRUCT_BEGIN(Object_08AAD9C4, 0x8000)
    GT_MEMBER(Object_08AAD9C4_0[2048], entries, 0x0);
};

GT_STRUCT(Object_08AADA3C_p, 0x18) {
    GT_STRUCT_BEGIN(Object_08AADA3C_p, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AADA98_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AADA98_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AADA98, 0x8004) {
    GT_STRUCT_BEGIN(Object_08AADA98, 0x8004)
    GT_MEMBER(Object_08AADA98_0[2048], f0, 0x0);
    GT_MEMBER(u32, f8000, 0x8000);
};

GT_STRUCT(Object_08AAE224_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08AAE224_1, 0x28)
    GT_MEMBER(u32, member_identifier, 0x10);
    GT_MEMBER(u32, key_code, 0x14);
    GT_MEMBER(u32, key_string, 0x18);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08AAE250, 0x20) {
    GT_STRUCT_BEGIN(Object_08AAE250, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08AAE5F0>, weak_reference, 0xc);
    GT_MEMBER(u32, symbol, 0x10);
    GT_MEMBER(u32, slot, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AAEA28_elements, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAEA28_elements, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08AAE288, 0x48) {
    GT_STRUCT_BEGIN(Object_08AAE288, 0x48)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08C2AE10, tree, 0x24);
    GT_MEMBER(Object_08AAEA28_elements, elements, 0x3c);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08AAE2D4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAE2D4_1, 0x18)
    GT_MEMBER(u32, type, 0x14);
};

GT_STRUCT(Object_08AAE358_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AAE358_1, 0x10)
    GT_MEMBER(Ptr<Object_08AAE358_object>, fC, 0xc);
};

GT_STRUCT(Object_08AAE358_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAE358_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AAE3E0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AAE3E0_node, 0xc)
    GT_MEMBER(Ptr<Object_08AAE3E0_node>, next, 0x0);
    GT_MEMBER(u32, entry, 0x8);
};

GT_STRUCT(Object_08AAE4B4_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAE4B4_at_, 0x4)
    GT_MEMBER(u32, name, 0x0);
};

GT_STRUCT(Object_08AAE4B4_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAE4B4_record, 0x8)
    GT_MEMBER(u32, number, 0x4);
};

GT_STRUCT(Object_08AAE5F0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AAE5F0, 0x3c)
    GT_MEMBER(Object_08C2B010, child_map, 0x24);
};

GT_STRUCT(Object_08AAE5F0_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08AAE5F0_record, 0x20)
    GT_MEMBER(u32, symbol, 0x10);
};

GT_STRUCT(Object_08AAE678, 0x0) {
    GT_STRUCT_BEGIN(Object_08AAE678, 0x0)
};

GT_STRUCT(Object_08AAE700_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAE700_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AAEE04_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08AAEE04_1, 0x48)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08AAEE04_next>, link, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Object_08C356C8, list, 0x3c);
};

GT_STRUCT(Object_08AAEE04_element, 0x9) {
    GT_STRUCT_BEGIN(Object_08AAEE04_element, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08AAEE04_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08AAEE04_entry, 0x18)
    GT_MEMBER(u32, slot, 0x8);
};

GT_STRUCT(Object_08AAEE04_key, 0x14) {
    GT_STRUCT_BEGIN(Object_08AAEE04_key, 0x14)
    GT_MEMBER(u32, text, 0x0);
    GT_MEMBER(u32, next, 0x4);
};

GT_STRUCT(Object_08AAEE04_made, 0x0) {
    GT_STRUCT_BEGIN(Object_08AAEE04_made, 0x0)
};

GT_STRUCT(Object_08AAEE04_made_v2, 0x0) {
    GT_STRUCT_BEGIN(Object_08AAEE04_made_v2, 0x0)
};

GT_STRUCT(Object_08AAEE04_next, 0x24) {
    GT_STRUCT_BEGIN(Object_08AAEE04_next, 0x24)
    GT_MEMBER(Ptr<Object_08AAEE04_table>, table, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AAEE04_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08AAEE04_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AAF720_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AAF720_1, 0x1c)
    GT_MEMBER(u32, sixth_value, 0x18);
};

GT_STRUCT(Object_08AAFBB8_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08AAFBB8_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08AAFD04, 0x16) {
    GT_STRUCT_BEGIN(Object_08AAFD04, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08AAFD14, 0x16) {
    GT_STRUCT_BEGIN(Object_08AAFD14, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08AAFF4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AAFF4C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(hUShort, 0x18) {
    GT_STRUCT_BEGIN(hUShort, 0x18)
    GT_MEMBER(Ptr<Object_08AAFBB8_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(hVoid, 0x1c) {
    GT_STRUCT_BEGIN(hVoid, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, file_name, 0x14);
    GT_MEMBER(u32, line, 0x18);
};

GT_STRUCT(stBool, 0x38) {
    GT_STRUCT_BEGIN(stBool, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stUByte, 0x38) {
    GT_STRUCT_BEGIN(stUByte, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(stUShort, 0x38) {
    GT_STRUCT_BEGIN(stUShort, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

}  // namespace gt::game
