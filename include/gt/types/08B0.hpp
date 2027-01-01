// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B00484_1, 0x280) {
    GT_STRUCT_BEGIN(Object_08B00484_1, 0x280)
    GT_MEMBER(Object_08AFD67C_vector, f24, 0x24);
    GT_MEMBER(float, probe, 0x60);
    GT_MEMBER(u16, index, 0x7e);
    GT_MEMBER(Object_08AFFCF4_block, block, 0x80);
};

GT_STRUCT(Object_08B00484_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B00484_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B00484_5, 0xc) {
    GT_STRUCT_BEGIN(Object_08B00484_5, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B0066C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0066C_1, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08B00770_listed, 0x6) {
    GT_STRUCT_BEGIN(Object_08B00770_listed, 0x6)
    GT_MEMBER(u16, flags, 0x0);
    GT_MEMBER(s16, index, 0x4);
};

GT_STRUCT(Object_08B00770_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B00770_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B00770_listed>, f0, 0x0);
};

GT_STRUCT(Object_08B00DF0, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B00DF0, 0xf0)
    GT_MEMBER(u16, flags, 0xe2);
    GT_MEMBER(s16, next_index, 0xe8);
    GT_MEMBER(s16, entry_index, 0xea);
    GT_MEMBER(s16, index, 0xec);
};

GT_STRUCT(Object_08B05B1C_neighbour, 0x70) {
    GT_STRUCT_BEGIN(Object_08B05B1C_neighbour, 0x70)
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_08B00E90_base, 0x70) {
    GT_STRUCT_BEGIN(Object_08B00E90_base, 0x70)
    GT_MEMBER(Object_08B05B1C_neighbour[1], neighbours, 0x0);
};

GT_STRUCT(Object_08B00E90_base_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B00E90_base_0, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08B01070, 0x8) {
    GT_STRUCT_BEGIN(Object_08B01070, 0x8)
    GT_MEMBER(u16, keep_flag, 0x0);
    GT_MEMBER(s16, index, 0x2);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(s16, next, 0x6);
};

GT_STRUCT(Object_08B01154, 0x6) {
    GT_STRUCT_BEGIN(Object_08B01154, 0x6)
    GT_MEMBER(u16, index, 0x4);
};

GT_STRUCT(Object_08B011F0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B011F0, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, index, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08B011F0_result, 0x54) {
    GT_STRUCT_BEGIN(Object_08B011F0_result, 0x54)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(float, span, 0xc);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, angle, 0x30);
    GT_MEMBER(u8, outer, 0x4c);
    GT_MEMBER(u8, part, 0x4d);
    GT_MEMBER(u8, key3, 0x4e);
    GT_MEMBER(u8, key4, 0x4f);
    GT_MEMBER(u8, key0, 0x50);
    GT_MEMBER(u8, f51, 0x51);
    GT_MEMBER(s16, f52, 0x52);
};

GT_STRUCT(Object_08B012D8, 0x6) {
    GT_STRUCT_BEGIN(Object_08B012D8, 0x6)
    GT_MEMBER(s16, head_index, 0x4);
};

GT_STRUCT(Object_08B014BC_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B014BC_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B0151C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0151C_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0151C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0151C_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0151C_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B015D4, 0x40) {
    GT_STRUCT_BEGIN(Object_08B015D4, 0x40)
    GT_MEMBER(Object_08C471AC, f38, 0x38);
};

GT_STRUCT(Object_08B01680, 0x100) {
    GT_STRUCT_BEGIN(Object_08B01680, 0x100)
    GT_MEMBER(Object_089AFA10_2, vector, 0xa8);
};

GT_STRUCT(Object_08B01680_1, 0x13c) {
    GT_STRUCT_BEGIN(Object_08B01680_1, 0x13c)
    GT_MEMBER(u32, flags, 0x138);
};

GT_STRUCT(Object_08B018A4, 0x84) {
    GT_STRUCT_BEGIN(Object_08B018A4, 0x84)
    GT_MEMBER(Ptr<Object_08B018A4_record>, records, 0x0);
    GT_MEMBER(Object_089AFA10_2, container, 0x2c);
};

GT_STRUCT(Object_08B018A4_record, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B018A4_record, 0xf0)
    GT_MEMBER(u16, fE2, 0xe2);
};

GT_STRUCT(Object_08B01A9C_base, 0xee) {
    GT_STRUCT_BEGIN(Object_08B01A9C_base, 0xee)
    GT_MEMBER(s16, fEC, 0xec);
};

GT_STRUCT(Object_08B01A9C_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B01A9C_result, 0x8)
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08B01B2C_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B01B2C_table, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B01D1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B01D1C_1, 0x4)
    GT_MEMBER(Ptr<Object_08B011F0>, f0, 0x0);
};

GT_STRUCT(Object_08B02018_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08B02018_1, 0x6)
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08B02018_result, 0x54) {
    GT_STRUCT_BEGIN(Object_08B02018_result, 0x54)
    GT_MEMBER(u16, f52, 0x52);
};

GT_STRUCT(Object_08B0208C_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0208C_list, 0x8)
    GT_MEMBER(u16, head_index, 0x0);
    GT_MEMBER(u16, tail_index, 0x2);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B0208C, 0x94) {
    GT_STRUCT_BEGIN(Object_08B0208C, 0x94)
    GT_MEMBER(Object_08B0208C_list, f88, 0x88);
    GT_MEMBER(Ptr<Object_08B0208C_90>, base_holder, 0x90);
};

GT_STRUCT(Object_08B0208C_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08B0208C_1, 0x6)
    GT_MEMBER(u16, next_index, 0x4);
};

GT_STRUCT(Object_08B0208C_90, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0208C_90, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B020EC_base, 0x6) {
    GT_STRUCT_BEGIN(Object_08B020EC_base, 0x6)
    GT_MEMBER(u16, flags, 0x2);
    GT_MEMBER(s16, next_index, 0x4);
};

GT_STRUCT(Object_08B020EC_base_pointer, 0x4) {
    GT_STRUCT_BEGIN(Object_08B020EC_base_pointer, 0x4)
    GT_MEMBER(Ptr<Object_08B020EC_base>, f0, 0x0);
};

GT_STRUCT(Object_08B020EC_table_pointer, 0x4) {
    GT_STRUCT_BEGIN(Object_08B020EC_table_pointer, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B0225C_result, 0x6) {
    GT_STRUCT_BEGIN(Object_08B0225C_result, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08B024DC_pool, 0x8) {
    GT_STRUCT_BEGIN(Object_08B024DC_pool, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, tail_index, 0x2);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B024DC_list, 0xc) {
    GT_STRUCT_BEGIN(Object_08B024DC_list, 0xc)
    GT_MEMBER(s16, head_index, 0x0);
    GT_MEMBER(u16, tail_index, 0x2);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08B024DC_table>, table, 0x8);
};

GT_STRUCT(Object_08B024DC, 0xa4) {
    GT_STRUCT_BEGIN(Object_08B024DC, 0xa4)
    GT_MEMBER(Object_08B024DC_pool, f88, 0x88);
    GT_MEMBER(Ptr<Object_08B024DC_90>, base_holder, 0x90);
    GT_MEMBER(Object_08B024DC_list, list, 0x98);
};

GT_STRUCT(Object_08B024DC_90, 0x4) {
    GT_STRUCT_BEGIN(Object_08B024DC_90, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B024DC_A0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B024DC_A0, 0x4)
    GT_MEMBER(Ptr<Object_08B024DC_following>, f0, 0x0);
};

GT_STRUCT(Object_08B024DC_following, 0x6) {
    GT_STRUCT_BEGIN(Object_08B024DC_following, 0x6)
    GT_MEMBER(s16, next_index, 0x4);
};

GT_STRUCT(Object_08B024DC_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B024DC_table, 0x4)
    GT_MEMBER(Ptr<Object_08B024DC_following>, nodes, 0x0);
};

GT_STRUCT(Object_08B025D4_current, 0xea) {
    GT_STRUCT_BEGIN(Object_08B025D4_current, 0xea)
    GT_MEMBER(u16, fE8, 0xe8);
};

GT_STRUCT(Object_08B025D4_links, 0x4) {
    GT_STRUCT_BEGIN(Object_08B025D4_links, 0x4)
    GT_MEMBER(Ptr<Object_08B00DF0>, elements, 0x0);
};

GT_STRUCT(Object_08B025D4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B025D4_slot, 0x4)
    GT_MEMBER(u16, entry_index, 0x0);
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B02938_1, 0xe4) {
    GT_STRUCT_BEGIN(Object_08B02938_1, 0xe4)
    GT_MEMBER(u16, fE2, 0xe2);
};

GT_STRUCT(Object_08B02938_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B02938_table, 0x4)
    GT_MEMBER(u32, record_base, 0x0);
};

GT_STRUCT(Object_08B02D8C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B02D8C_1, 0x4)
    GT_MEMBER(s16, index, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B02D8C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B02D8C_2, 0x4)
    GT_MEMBER(s16, index, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B02F64_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B02F64_2, 0x4)
    GT_MEMBER(u16, key, 0x2);
};

GT_STRUCT(Object_08B02F64_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B02F64_4, 0x4)
    GT_MEMBER(u16, link_index, 0x0);
    GT_MEMBER(u16, count, 0x2);
};

GT_STRUCT(Object_08B03124, 0x200) {
    GT_STRUCT_BEGIN(Object_08B03124, 0x200)
    GT_MEMBER(float, distance, 0x4);
    GT_MEMBER(u32, packed_counts, 0x1fc);
};

GT_STRUCT(Object_08B03170, 0x200) {
    GT_STRUCT_BEGIN(Object_08B03170, 0x200)
    GT_MEMBER(Object_08AFDCD8_entries, f1C0, 0x1c0);
    GT_MEMBER(u32, packed_counts, 0x1fc);
};

GT_STRUCT(Object_08B03170_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B03170_1, 0xc)
    GT_MEMBER(Object_08BAE2B0, point, 0x0);
};

GT_STRUCT(Object_08B03170_second, 0xc) {
    GT_STRUCT_BEGIN(Object_08B03170_second, 0xc)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
};

GT_STRUCT(Object_08B032A8, 0x200) {
    GT_STRUCT_BEGIN(Object_08B032A8, 0x200)
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_08B032A8_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B032A8_2, 0xc)
    GT_MEMBER(Object_08BAE2B0, direction, 0x0);
};

GT_STRUCT(Object_08B032A8_normal, 0xc) {
    GT_STRUCT_BEGIN(Object_08B032A8_normal, 0xc)
    GT_MEMBER(Object_08BAE2B0, normal, 0x0);
};

GT_STRUCT(Object_08B03408_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B03408_1, 0xc)
    GT_MEMBER(Object_08B03170_1, f0, 0x0);
};

GT_STRUCT(Object_08B03408_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B03408_2, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08B03448_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B03448_1, 0xc)
    GT_MEMBER(Object_08BAE2B0, first_vector, 0x0);
};

GT_STRUCT(Object_08B03448_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B03448_3, 0xc)
    GT_MEMBER(Object_08BAE2B0, second_vector, 0x0);
};

GT_STRUCT(Object_08B036F8_entry, 0x2) {
    GT_STRUCT_BEGIN(Object_08B036F8_entry, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B036F8, 0x200) {
    GT_STRUCT_BEGIN(Object_08B036F8, 0x200)
    GT_MEMBER(Object_08B036F8_entry, f1C0, 0x1c0);
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_08B036F8_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B036F8_3, 0xc)
    GT_MEMBER(Object_08B03448_3, f0, 0x0);
};

GT_STRUCT(Object_08B039F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B039F0, 0x4)
    GT_MEMBER(Ptr<Object_08B05500>, element_chain, 0x0);
};

GT_STRUCT(Object_08B039F8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B039F8, 0x4)
    GT_MEMBER(Ptr<Object_08B039F8_0>, f0, 0x0);
};

GT_STRUCT(Object_08B05DC4, 0x7c) {
    GT_STRUCT_BEGIN(Object_08B05DC4, 0x7c)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
    GT_MEMBER(Object_08C4B43C, fC, 0xc);
    GT_MEMBER(Object_089E8408_current, f18, 0x18);
    GT_MEMBER(Object_089AFA10_2, f24, 0x24);
};

GT_STRUCT(Object_08B039F8_0, 0x144) {
    GT_STRUCT_BEGIN(Object_08B039F8_0, 0x144)
    GT_MEMBER(Object_08B05DC4, fC8, 0xc8);
};

GT_STRUCT(Object_08B039F8_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B039F8_1, 0x0)
};

GT_STRUCT(Object_08B039F8_2, 0x0) {
    GT_STRUCT_BEGIN(Object_08B039F8_2, 0x0)
};

GT_STRUCT(Object_08B03A0C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03A0C, 0x4)
    GT_MEMBER(Ptr<Object_08B018A4>, entry_list, 0x0);
};

GT_STRUCT(Object_08B03A14, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03A14, 0x4)
    GT_MEMBER(Ptr<Object_08AFD994_1>, entry_list, 0x0);
};

GT_STRUCT(Object_08B03A24, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03A24, 0x4)
    GT_MEMBER(Ptr<Object_08B015D4>, queue, 0x0);
};

GT_STRUCT(Object_08B03A38, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03A38, 0x4)
    GT_MEMBER(Ptr<Object_08B01680>, object_list, 0x0);
};

GT_STRUCT(Object_08B03B98, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03B98, 0x4)
    GT_MEMBER(Ptr<Object_08B03B98_holder>, holder, 0x0);
};

GT_STRUCT(Object_08B03B98_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03B98_holder, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B03BB4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03BB4, 0x4)
    GT_MEMBER(Ptr<Object_08B03BB4_0>, f0, 0x0);
};

GT_STRUCT(Object_08B03BB4_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03BB4_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B03BD0_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03BD0_first, 0x4)
    GT_MEMBER(Ptr<Object_08AFD748_1>, f0, 0x0);
};

GT_STRUCT(Object_08B03C78_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03C78_entry, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B03C78_object, 0xec) {
    GT_STRUCT_BEGIN(Object_08B03C78_object, 0xec)
    GT_MEMBER(u16, fE2, 0xe2);
    GT_MEMBER(s16, index, 0xea);
};

GT_STRUCT(Object_08B04A40_links, 0x4) {
    GT_STRUCT_BEGIN(Object_08B04A40_links, 0x4)
    GT_MEMBER(Ptr<Object_08B047D0_3>, records, 0x0);
};

GT_STRUCT(Object_08B03CE4, 0x80) {
    GT_STRUCT_BEGIN(Object_08B03CE4, 0x80)
    GT_MEMBER(u32, element_base, 0x0);
    GT_MEMBER(Object_08B04A40_links, links, 0x44);
    GT_MEMBER(Ptr<Object_08B046C0_result>, results, 0x60);
    GT_MEMBER(Ptr<Object_08B04B40_table>, table, 0x7c);
};

GT_STRUCT(Object_08B03CE4_2, 0xee) {
    GT_STRUCT_BEGIN(Object_08B03CE4_2, 0xee)
    GT_MEMBER(s16, fEC, 0xec);
};

GT_STRUCT(Object_08B03CE4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B03CE4_3, 0x8)
    GT_MEMBER(s16, key, 0x2);
    GT_MEMBER(s16, index, 0x4);
    GT_MEMBER(s16, next, 0x6);
};

GT_STRUCT(Object_08B03F10_list, 0x4) {
    GT_STRUCT_BEGIN(Object_08B03F10_list, 0x4)
    GT_MEMBER(Ptr<Object_08B020EC_base>, records, 0x0);
};

GT_STRUCT(Object_08B04000_found, 0x4) {
    GT_STRUCT_BEGIN(Object_08B04000_found, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B046C0_2, 0x6) {
    GT_STRUCT_BEGIN(Object_08B046C0_2, 0x6)
    GT_MEMBER(s16, first_index, 0x4);
};

GT_STRUCT(Object_08B046C0_result, 0x54) {
    GT_STRUCT_BEGIN(Object_08B046C0_result, 0x54)
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(s16, next, 0x52);
};

GT_STRUCT(Object_08B047D0_1, 0xee) {
    GT_STRUCT_BEGIN(Object_08B047D0_1, 0xee)
    GT_MEMBER(u16, flags, 0xe2);
    GT_MEMBER(s16, fEA, 0xea);
    GT_MEMBER(s16, first_index, 0xec);
};

GT_STRUCT(Object_08B047D0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B047D0_3, 0x8)
    GT_MEMBER(s16, link, 0x2);
    GT_MEMBER(s16, first_index, 0x4);
    GT_MEMBER(s16, next_index, 0x6);
};

GT_STRUCT(Object_08B04908, 0x4) {
    GT_STRUCT_BEGIN(Object_08B04908, 0x4)
    GT_MEMBER(Ptr<Object_08AFD994_1>, tagged_list, 0x0);
};

GT_STRUCT(Object_08B04B40, 0x4) {
    GT_STRUCT_BEGIN(Object_08B04B40, 0x4)
    GT_MEMBER(Ptr<Object_08B03CE4>, f0, 0x0);
};

GT_STRUCT(Object_08B04B40_table, 0x6) {
    GT_STRUCT_BEGIN(Object_08B04B40_table, 0x6)
    GT_MEMBER(s16, f0, 0x0);
};

GT_STRUCT(Object_08B04C78_1, 0xee) {
    GT_STRUCT_BEGIN(Object_08B04C78_1, 0xee)
    GT_MEMBER(s16, index, 0xec);
};

GT_STRUCT(Object_08B04D5C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B04D5C, 0x4)
    GT_MEMBER(Ptr<Object_08B03CE4>, inner_chain, 0x0);
};

GT_STRUCT(Object_08B05500, 0x28) {
    GT_STRUCT_BEGIN(Object_08B05500, 0x28)
    GT_MEMBER(s16, first_index, 0x1c);
    GT_MEMBER(Ptr<Object_08B05500_table>, table, 0x24);
};

GT_STRUCT(Object_08B05500_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B05500_table, 0x4)
    GT_MEMBER(Ptr<Object_08AFD524>, elements, 0x0);
};

GT_STRUCT(Object_08B05618, 0x4c) {
    GT_STRUCT_BEGIN(Object_08B05618, 0x4c)
    GT_MEMBER(float, first_squared, 0x44);
    GT_MEMBER(float, second_squared, 0x48);
};

GT_STRUCT(Object_08B0562C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0562C, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B0562C_2, 0x0) {
    GT_STRUCT_BEGIN(Object_08B0562C_2, 0x0)
};

GT_STRUCT(Object_08B057F0_1, 0x70) {
    GT_STRUCT_BEGIN(Object_08B057F0_1, 0x70)
    GT_MEMBER(Object_08BAE2B0, first_vector, 0x0);
    GT_MEMBER(Object_08BAE2B0, second_vector, 0xc);
    GT_MEMBER(Object_08BAE2B0[6], vector_array, 0x18);
    GT_MEMBER(float, length, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(u32, index, 0x6c);
};

GT_STRUCT(Object_08B058A0_row, 0x4) {
    GT_STRUCT_BEGIN(Object_08B058A0_row, 0x4)
    GT_MEMBER(s16, weight, 0x0);
    GT_MEMBER(s16, f2, 0x2);
};

GT_STRUCT(Object_08B059D0_2, 0x6) {
    GT_STRUCT_BEGIN(Object_08B059D0_2, 0x6)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u16, flags, 0x2);
    GT_MEMBER(s16, next_index, 0x4);
};

GT_STRUCT(Object_08B059D0_first_point, 0xc) {
    GT_STRUCT_BEGIN(Object_08B059D0_first_point, 0xc)
    GT_MEMBER(Object_08BAE2B0, point, 0x0);
};

GT_STRUCT(Object_08B059D0_node, 0xe4) {
    GT_STRUCT_BEGIN(Object_08B059D0_node, 0xe4)
    GT_MEMBER(u16, flags, 0xe2);
};

GT_STRUCT(Object_08B059D0_second_point, 0xc) {
    GT_STRUCT_BEGIN(Object_08B059D0_second_point, 0xc)
    GT_MEMBER(Object_08BAE2B0, point, 0x0);
};

GT_STRUCT(Object_08B060E8, 0x150) {
    GT_STRUCT_BEGIN(Object_08B060E8, 0x150)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
    GT_MEMBER(Object_08BAE2B0, fC, 0xc);
    GT_MEMBER(Object_08BAE2B0, f18, 0x18);
    GT_MEMBER(Object_08BAE2B0, f24, 0x24);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Object_08B057F0_1, f70, 0x70);
    GT_MEMBER(Object_08B057F0_1, fE0, 0xe0);
};

GT_STRUCT(Object_08B060E8_3, 0x5c) {
    GT_STRUCT_BEGIN(Object_08B060E8_3, 0x5c)
    GT_MEMBER(Object_08BAE2B0, f38, 0x38);
    GT_MEMBER(Object_08BAE2B0, f50, 0x50);
};

GT_STRUCT(Object_08B063FC_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08B063FC_pair, 0x8)
    GT_MEMBER(Ptr<float>, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08B06C10, 0x150) {
    GT_STRUCT_BEGIN(Object_08B06C10, 0x150)
    GT_MEMBER(Object_08B057F0_1[3], f0, 0x0);
};

GT_STRUCT(Object_08B06C10_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_08B06C10_holder, 0x8)
    GT_MEMBER(Ptr<Object_08B06C10_pair>, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08B06C10_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08B06C10_pair, 0x8)
    GT_MEMBER(Ptr<float>, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08B06C10_scaled, 0x8) {
    GT_STRUCT_BEGIN(Object_08B06C10_scaled, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_08B07048_behind, 0x8) {
    GT_STRUCT_BEGIN(Object_08B07048_behind, 0x8)
    GT_MEMBER(Ptr<float>, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08B07048_boxed_low, 0x8) {
    GT_STRUCT_BEGIN(Object_08B07048_boxed_low, 0x8)
    GT_MEMBER(Ptr<Object_08B07048_behind>, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08B07630_fourth_argument, 0xc) {
    GT_STRUCT_BEGIN(Object_08B07630_fourth_argument, 0xc)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
};

GT_STRUCT(Object_08B07630_fourth_part, 0xc) {
    GT_STRUCT_BEGIN(Object_08B07630_fourth_part, 0xc)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
};

GT_STRUCT(Object_08B07630_pointer_build_last, 0x8) {
    GT_STRUCT_BEGIN(Object_08B07630_pointer_build_last, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_08B07630_third_argument, 0xc) {
    GT_STRUCT_BEGIN(Object_08B07630_third_argument, 0xc)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
};

GT_STRUCT(Object_08B07630_third_part, 0xc) {
    GT_STRUCT_BEGIN(Object_08B07630_third_part, 0xc)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
};

GT_STRUCT(Object_08B07FB4_carried, 0x70) {
    GT_STRUCT_BEGIN(Object_08B07FB4_carried, 0x70)
    GT_MEMBER(u32, other_index, 0x6c);
};

GT_STRUCT(Object_08B07FB4_record, 0x70) {
    GT_STRUCT_BEGIN(Object_08B07FB4_record, 0x70)
    GT_MEMBER(float, f64, 0x64);
};

GT_STRUCT(Object_08B07FB4_row, 0x70) {
    GT_STRUCT_BEGIN(Object_08B07FB4_row, 0x70)
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_08B081F0, 0x70) {
    GT_STRUCT_BEGIN(Object_08B081F0, 0x70)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
    GT_MEMBER(Object_08BAE2B0, fC, 0xc);
    GT_MEMBER(Object_08BAE2B0, f18, 0x18);
    GT_MEMBER(Object_08BAE2B0, f24, 0x24);
    GT_MEMBER(Object_08BAE2B0, f30, 0x30);
    GT_MEMBER(Object_08BAE2B0, f3C, 0x3c);
    GT_MEMBER(Object_08BAE2B0, f48, 0x48);
    GT_MEMBER(Object_08BAE2B0, f54, 0x54);
    GT_MEMBER(u32, match_key, 0x6c);
};

GT_STRUCT(Object_08B08420_2C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B08420_2C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B08420, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B08420, 0xb0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B08420_2C[16], f2C, 0x2c);
    GT_MEMBER(u8, fAC, 0xac);
};

GT_STRUCT(Object_08B08450_2C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B08450_2C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B087C0_examined, 0x8) {
    GT_STRUCT_BEGIN(Object_08B087C0_examined, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088EB964>, f4, 0x4);
};

GT_STRUCT(Object_08B08544, 0xac) {
    GT_STRUCT_BEGIN(Object_08B08544, 0xac)
    GT_MEMBER(Ptr<Object_08B08544_vtable>, method_table, 0x0);
    GT_MEMBER(u32, first_callback_id, 0x4);
    GT_MEMBER(Ptr<Object_088EB964>, first_callback, 0x8);
    GT_MEMBER(u32, second_callback_id, 0xc);
    GT_MEMBER(Ptr<Object_088EB964>, second_callback, 0x10);
    GT_MEMBER(u32, third_callback_id, 0x14);
    GT_MEMBER(Ptr<Object_088EB964>, third_callback, 0x18);
    GT_MEMBER(u32, fifth_callback_id, 0x24);
    GT_MEMBER(Ptr<Object_088EB964>, fifth_callback, 0x28);
    GT_MEMBER(Object_08B087C0_examined[16], handlers, 0x2c);
};

GT_STRUCT(Object_08B08544_vtable, 0xfc) {
    GT_STRUCT_BEGIN(Object_08B08544_vtable, 0xfc)
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, callback, 0xd8);
    GT_MEMBER(u32, fF8, 0xf8);
};

GT_STRUCT(Object_08B0864C, 0x24) {
    GT_STRUCT_BEGIN(Object_08B0864C, 0x24)
    GT_MEMBER(Ptr<Object_08B0864C_vtable>, method_table, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, second_arg, 0x20);
};

GT_STRUCT(Object_08B0864C_vtable, 0xdc) {
    GT_STRUCT_BEGIN(Object_08B0864C_vtable, 0xdc)
    GT_MEMBER(u32, fourth_callback, 0xd8);
};

GT_STRUCT(Object_08B08754_2C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B08754_2C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B08754, 0xac) {
    GT_STRUCT_BEGIN(Object_08B08754, 0xac)
    GT_MEMBER(Ptr<Object_08B08754_0>, f0, 0x0);
    GT_MEMBER(Object_08B08754_2C[16], f2C, 0x2c);
};

GT_STRUCT(Object_08B08754_0, 0xd8) {
    GT_STRUCT_BEGIN(Object_08B08754_0, 0xd8)
    GT_MEMBER(u32, fD4, 0xd4);
};

GT_STRUCT(Object_08B08898, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08898, 0x4)
    GT_MEMBER(Ptr<Object_08B08898_kept_v1>, f0, 0x0);
};

GT_STRUCT(Object_08B08898_kept_v1, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08B08898_kept_v1, 0x1ac)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_08B088F0_destination, 0x10) {
    GT_STRUCT_BEGIN(Object_08B088F0_destination, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B088F0, 0xf4) {
    GT_STRUCT_BEGIN(Object_08B088F0, 0xf4)
    GT_MEMBER(Object_08B088F0_destination, destination, 0xe4);
};

GT_STRUCT(Object_08B088F0_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B088F0_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B088F0_1, 0xc0) {
    GT_STRUCT_BEGIN(Object_08B088F0_1, 0xc0)
    GT_MEMBER(Object_08B088F0_1_0[12], f0, 0x0);
};

GT_STRUCT(Object_08B089A8, 0x44) {
    GT_STRUCT_BEGIN(Object_08B089A8, 0x44)
    GT_MEMBER(Object_088D4768_1, f10, 0x10);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08B089BC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B089BC, 0x4)
    GT_MEMBER(Ptr<Object_08B088F0>, destination, 0x0);
};

GT_STRUCT(Object_08B089DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B089DC, 0x4)
    GT_MEMBER(Ptr<Object_08B089DC_inner>, inner, 0x0);
};

GT_STRUCT(Object_08B08D54_flag, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08D54_flag, 0x4)
    GT_MEMBER(u32, state, 0x0);
};

GT_STRUCT(Object_08B089DC_inner, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08B089DC_inner, 0x1ac)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(s8, f39, 0x39);
    GT_MEMBER(u16, f3C, 0x3c);
    GT_MEMBER(Object_08B08D54_flag, lock, 0x1a8);
};

GT_STRUCT(Object_08B089EC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B089EC, 0x4)
    GT_MEMBER(Ptr<Object_08B089EC_kept_v1>, inner, 0x0);
};

GT_STRUCT(Object_08B089EC_kept_v1, 0x9) {
    GT_STRUCT_BEGIN(Object_08B089EC_kept_v1, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B089F8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B089F8, 0x4)
    GT_MEMBER(Ptr<u32>, inner, 0x0);
};

GT_STRUCT(Object_08B08A0C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08A0C, 0x4)
    GT_MEMBER(Ptr<Object_08B08A0C_answer>, answer, 0x0);
};

GT_STRUCT(Object_08B08A0C_answer, 0x3e) {
    GT_STRUCT_BEGIN(Object_08B08A0C_answer, 0x3e)
    GT_MEMBER(u16, f3C, 0x3c);
};

GT_STRUCT(Object_08B08A24, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08A24, 0x4)
    GT_MEMBER(Ptr<Object_08B08A24_inner>, inner, 0x0);
};

GT_STRUCT(Object_08B08A24_inner, 0xb) {
    GT_STRUCT_BEGIN(Object_08B08A24_inner, 0xb)
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_08B08A30, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08A30, 0x4)
    GT_MEMBER(Ptr<Object_08B08A30_0>, f0, 0x0);
};

GT_STRUCT(Object_08B08A30_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B08A30_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B08A3C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08A3C, 0x4)
    GT_MEMBER(Ptr<Object_08B08A3C_0>, table, 0x0);
};

GT_STRUCT(Object_08B08A3C_0, 0x44) {
    GT_STRUCT_BEGIN(Object_08B08A3C_0, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08B08A58, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08A58, 0x4)
    GT_MEMBER(Ptr<Object_08B08A58_kept_v1>, inner, 0x0);
};

GT_STRUCT(Object_08B08A58_kept_v1, 0xa) {
    GT_STRUCT_BEGIN(Object_08B08A58_kept_v1, 0xa)
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_08B08A64, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08A64, 0x4)
    GT_MEMBER(Ptr<Object_08B08A64_kept_v1>, inner, 0x0);
};

GT_STRUCT(Object_08B08A64_kept_v1, 0x39) {
    GT_STRUCT_BEGIN(Object_08B08A64_kept_v1, 0x39)
    GT_MEMBER(s8, f38, 0x38);
};

GT_STRUCT(Object_08B08A7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08A7C, 0x4)
    GT_MEMBER(Ptr<Object_08B08A7C_kept_v1>, inner, 0x0);
};

GT_STRUCT(Object_08B08A7C_kept_v1, 0x3b) {
    GT_STRUCT_BEGIN(Object_08B08A7C_kept_v1, 0x3b)
    GT_MEMBER(s8, f3A, 0x3a);
};

GT_STRUCT(Object_08B08ACC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08ACC, 0x4)
    GT_MEMBER(Ptr<Object_08B08ACC_kept_v1>, f0, 0x0);
};

GT_STRUCT(Object_08B08ACC_kept_v1, 0x1a6) {
    GT_STRUCT_BEGIN(Object_08B08ACC_kept_v1, 0x1a6)
    GT_MEMBER(u16, f1A4, 0x1a4);
};

GT_STRUCT(Object_08B08AE0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08AE0, 0x4)
    GT_MEMBER(Ptr<Object_08B08AE0_object>, block, 0x0);
};

GT_STRUCT(Object_08B08AE0_object, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08B08AE0_object, 0x1ac)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_088D4768_1, f10, 0x10);
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_08B08B60, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08B08B60, 0x1ac)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_088D4768_1, f10, 0x10);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u16, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u16, f1A4, 0x1a4);
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_08B08D30, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08D30, 0x4)
    GT_MEMBER(Ptr<Object_08B08B60>, game_information, 0x0);
};

GT_STRUCT(Object_08B08D48, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08D48, 0x4)
    GT_MEMBER(Ptr<Object_08B08B60>, game_information, 0x0);
};

GT_STRUCT(Object_08B08D48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08D48_1, 0x4)
    GT_MEMBER(Ptr<Object_0885E194_2>, game_information, 0x0);
};

GT_STRUCT(Object_08B08E50, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08E50, 0x4)
    GT_MEMBER(Ptr<Object_08B08E50_0>, f0, 0x0);
};

GT_STRUCT(Object_08B08E50_0, 0x3b) {
    GT_STRUCT_BEGIN(Object_08B08E50_0, 0x3b)
    GT_MEMBER(u8, f3A, 0x3a);
};

GT_STRUCT(Object_08B08F80, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08F80, 0x4)
    GT_MEMBER(Ptr<Object_08B08F80_0>, f0, 0x0);
};

GT_STRUCT(Object_08B08F80_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08F80_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B08FE4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B08FE4, 0x4)
    GT_MEMBER(Ptr<Object_08B08FE4_0>, f0, 0x0);
};

GT_STRUCT(Object_08B08FE4_0, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08B08FE4_0, 0x1ac)
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_08B09110, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09110, 0x4)
    GT_MEMBER(Ptr<Object_08B09110_object>, f0, 0x0);
};

GT_STRUCT(Object_08B09110_object, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08B09110_object, 0x1ac)
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u32, lock, 0x1a8);
};

GT_STRUCT(Object_08B09178, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09178, 0x4)
    GT_MEMBER(Ptr<Object_08B09178_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09178_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B09178_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B091DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B091DC, 0x4)
    GT_MEMBER(u32, held_object, 0x0);
};

GT_STRUCT(Object_08B09360, 0x19760) {
    GT_STRUCT_BEGIN(Object_08B09360, 0x19760)
    GT_MEMBER(Ptr<Object_08B09824_obj>, f110, 0x110);
    GT_MEMBER(u8, f11C, 0x11c);
    GT_MEMBER(u8, is_network_up, 0x11d);
    GT_MEMBER(Object_08B2F44C, f120, 0x120);
};

GT_STRUCT(Object_08B093D4_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B093D4_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B093D4_node>, next, 0x8);
};

GT_STRUCT(Object_08B09538, 0x20) {
    GT_STRUCT_BEGIN(Object_08B09538, 0x20)
    GT_MEMBER(u32, global_handler, 0x1c);
};

GT_STRUCT(Object_08B096A4, 0x28) {
    GT_STRUCT_BEGIN(Object_08B096A4, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B09738, 0x160) {
    GT_STRUCT_BEGIN(Object_08B09738, 0x160)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACD7F4_1, subobject, 0x48);
};

GT_STRUCT(Object_08B0974C, 0x160) {
    GT_STRUCT_BEGIN(Object_08B0974C, 0x160)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACD7F4_1, subobject, 0x48);
};

GT_STRUCT(Object_08B097AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B097AC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B097AC_member>, member, 0x4);
};

GT_STRUCT(Object_08B097AC_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08B097AC_member, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08B09804, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09804, 0x4)
    GT_MEMBER(u32, block, 0x0);
};

GT_STRUCT(Object_08B0980C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0980C, 0x4)
    GT_MEMBER(Ptr<Object_08B0A458_owner>, owner, 0x0);
};

GT_STRUCT(Object_08B09818, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09818, 0x4)
    GT_MEMBER(Ptr<Object_08B09818_kept_v1>, inner, 0x0);
};

GT_STRUCT(Object_08B09818_kept_v1, 0x11e) {
    GT_STRUCT_BEGIN(Object_08B09818_kept_v1, 0x11e)
    GT_MEMBER(u8, f11D, 0x11d);
};

GT_STRUCT(Object_08B09824, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09824, 0x4)
    GT_MEMBER(Ptr<Object_08B09360>, session, 0x0);
};

GT_STRUCT(Object_08B09824_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09824_obj, 0x4)
    GT_MEMBER(Ptr<Object_08B09824_obj_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09824_obj_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B09824_obj_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B09908, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09908, 0x4)
    GT_MEMBER(Ptr<Object_08B09908_inner>, f0, 0x0);
};

GT_STRUCT(Object_08B09908_inner, 0x11d) {
    GT_STRUCT_BEGIN(Object_08B09908_inner, 0x11d)
    GT_MEMBER(u8, f11C, 0x11c);
};

GT_STRUCT(Object_08B09918, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09918, 0x4)
    GT_MEMBER(Ptr<Object_08B09918_answer>, f0, 0x0);
};

GT_STRUCT(Object_08B09918_answer, 0x11d) {
    GT_STRUCT_BEGIN(Object_08B09918_answer, 0x11d)
    GT_MEMBER(u8, f11C, 0x11c);
};

GT_STRUCT(Object_08B09924, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09924, 0x4)
    GT_MEMBER(Ptr<Object_08B09924_object>, f0, 0x0);
};

GT_STRUCT(Object_08B09924_object, 0x5) {
    GT_STRUCT_BEGIN(Object_08B09924_object, 0x5)
    GT_MEMBER(u8, string_buffer, 0x4);
};

GT_STRUCT(Object_08B09934, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09934, 0x4)
    GT_MEMBER(Ptr<Object_08B09934_object>, f0, 0x0);
};

GT_STRUCT(Object_08B09934_object, 0xf) {
    GT_STRUCT_BEGIN(Object_08B09934_object, 0xf)
    GT_MEMBER(u8, string_buffer, 0xe);
};

GT_STRUCT(Object_08B09944, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09944, 0x4)
    GT_MEMBER(Ptr<Object_08B09944_object>, f0, 0x0);
};

GT_STRUCT(Object_08B09944_object, 0x19) {
    GT_STRUCT_BEGIN(Object_08B09944_object, 0x19)
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08B09954, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09954, 0x4)
    GT_MEMBER(Ptr<Object_08B09954_object>, f0, 0x0);
};

GT_STRUCT(Object_08B09954_object, 0x31) {
    GT_STRUCT_BEGIN(Object_08B09954_object, 0x31)
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B09964, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09964, 0x4)
    GT_MEMBER(Ptr<Object_08B09964_object>, f0, 0x0);
};

GT_STRUCT(Object_08B09964_object, 0xb1) {
    GT_STRUCT_BEGIN(Object_08B09964_object, 0xb1)
    GT_MEMBER(u8, string_buffer, 0xb0);
};

GT_STRUCT(Object_08B0997C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0997C, 0x4)
    GT_MEMBER(Ptr<Object_08B0997C_0>, timeouts, 0x0);
};

GT_STRUCT(Object_08B0997C_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08B0997C_0, 0xc8)
    GT_MEMBER(u32[1], fC4, 0xc4);
};

GT_STRUCT(Object_08B099A4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B099A4, 0x4)
    GT_MEMBER(Ptr<Object_08B099A4_0>, f0, 0x0);
};

GT_STRUCT(Object_08B099A4_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08B099A4_0, 0xc8)
    GT_MEMBER(u32[1], fC4, 0xc4);
};

GT_STRUCT(Object_08B099C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B099C8, 0x4)
    GT_MEMBER(Ptr<Object_08B099C8_0>, f0, 0x0);
};

GT_STRUCT(Object_08B099C8_0, 0xb8) {
    GT_STRUCT_BEGIN(Object_08B099C8_0, 0xb8)
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_08B099D4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B099D4, 0x4)
    GT_MEMBER(Ptr<Object_08B099D4_0>, f0, 0x0);
};

GT_STRUCT(Object_08B099D4_0, 0xb8) {
    GT_STRUCT_BEGIN(Object_08B099D4_0, 0xb8)
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_08B099E0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B099E0, 0x4)
    GT_MEMBER(Ptr<Object_08B099E0_0>, f0, 0x0);
};

GT_STRUCT(Object_08B099E0_0, 0xbc) {
    GT_STRUCT_BEGIN(Object_08B099E0_0, 0xbc)
    GT_MEMBER(u32, fB8, 0xb8);
};

GT_STRUCT(Object_08B099EC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B099EC, 0x4)
    GT_MEMBER(Ptr<Object_08B099EC_0>, f0, 0x0);
};

GT_STRUCT(Object_08B099EC_0, 0xc0) {
    GT_STRUCT_BEGIN(Object_08B099EC_0, 0xc0)
    GT_MEMBER(u32, fBC, 0xbc);
};

GT_STRUCT(Object_08B099F8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B099F8, 0x4)
    GT_MEMBER(Ptr<Object_08B099F8_0>, f0, 0x0);
};

GT_STRUCT(Object_08B099F8_0, 0xc4) {
    GT_STRUCT_BEGIN(Object_08B099F8_0, 0xc4)
    GT_MEMBER(u32, fC0, 0xc0);
};

GT_STRUCT(Object_08B09A10, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09A10, 0x4)
    GT_MEMBER(Ptr<Object_08B09A10_block>, block, 0x0);
};

GT_STRUCT(Object_08B09A10_block, 0xd8) {
    GT_STRUCT_BEGIN(Object_08B09A10_block, 0xd8)
    GT_MEMBER(u32, fD4, 0xd4);
};

GT_STRUCT(Object_08B09A7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09A7C, 0x4)
    GT_MEMBER(Ptr<Object_08B09A7C_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09A7C_sub, 0x2a) {
    GT_STRUCT_BEGIN(Object_08B09A7C_sub, 0x2a)
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
};

GT_STRUCT(Object_08B09A7C_0, 0xfe) {
    GT_STRUCT_BEGIN(Object_08B09A7C_0, 0xfe)
    GT_MEMBER(Object_08B09A7C_sub, fD4, 0xd4);
};

GT_STRUCT(Object_08B09AD0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09AD0, 0x4)
    GT_MEMBER(Ptr<Object_08B09AD0_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09AD0_p, 0x2a) {
    GT_STRUCT_BEGIN(Object_08B09AD0_p, 0x2a)
    GT_MEMBER(u8, is_taken, 0x28);
    GT_MEMBER(u8, is_pending, 0x29);
};

GT_STRUCT(Object_08B09AD0_0, 0xfe) {
    GT_STRUCT_BEGIN(Object_08B09AD0_0, 0xfe)
    GT_MEMBER(Object_08B09AD0_p, fD4, 0xd4);
};

GT_STRUCT(Object_08B09B5C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09B5C, 0x4)
    GT_MEMBER(Ptr<Object_08B09B5C_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09B5C_record, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B09B5C_record, 0x2c)
    GT_MEMBER(Object_088D4768_1, f0, 0x0);
    GT_MEMBER(u8, is_pending, 0x29);
};

GT_STRUCT(Object_08B09B5C_0, 0x100) {
    GT_STRUCT_BEGIN(Object_08B09B5C_0, 0x100)
    GT_MEMBER(Object_08B09B5C_record, fD4, 0xd4);
};

GT_STRUCT(Object_08B09BF4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09BF4, 0x4)
    GT_MEMBER(Ptr<Object_08B09BF4_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09BF4_0, 0x11c) {
    GT_STRUCT_BEGIN(Object_08B09BF4_0, 0x11c)
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_08B09C78, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09C78, 0x4)
    GT_MEMBER(Ptr<Object_08B09C78_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09C78_record, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B09C78_record, 0x2c)
    GT_MEMBER(Object_088D4768_1, f0, 0x0);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, is_active, 0x29);
};

GT_STRUCT(Object_08B09C78_0, 0x100) {
    GT_STRUCT_BEGIN(Object_08B09C78_0, 0x100)
    GT_MEMBER(Object_08B09C78_record, fD4, 0xd4);
};

GT_STRUCT(Object_08B09D50, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09D50, 0x4)
    GT_MEMBER(Ptr<Object_08B09D50_0>, f0, 0x0);
};

GT_STRUCT(Object_08B09D50_record, 0x2a) {
    GT_STRUCT_BEGIN(Object_08B09D50_record, 0x2a)
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
};

GT_STRUCT(Object_08B09D50_0, 0xfe) {
    GT_STRUCT_BEGIN(Object_08B09D50_0, 0xfe)
    GT_MEMBER(Object_08B09D50_record, fD4, 0xd4);
};

GT_STRUCT(Object_08B09DE4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09DE4, 0x4)
    GT_MEMBER(Ptr<Object_08B09DE4_0>, owner, 0x0);
};

GT_STRUCT(Object_08B09DE4_record, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B09DE4_record, 0x2c)
    GT_MEMBER(Object_088D4768_1, f0, 0x0);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
};

GT_STRUCT(Object_08B09DE4_0, 0x100) {
    GT_STRUCT_BEGIN(Object_08B09DE4_0, 0x100)
    GT_MEMBER(Object_08B09DE4_record, fD4, 0xd4);
};

GT_STRUCT(Object_08B09E70, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09E70, 0x4)
    GT_MEMBER(Ptr<Object_08B09E70_0>, owner, 0x0);
};

GT_STRUCT(Object_08B09E70_obj, 0x2a) {
    GT_STRUCT_BEGIN(Object_08B09E70_obj, 0x2a)
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
};

GT_STRUCT(Object_08B09E70_0, 0xfe) {
    GT_STRUCT_BEGIN(Object_08B09E70_0, 0xfe)
    GT_MEMBER(Object_08B09E70_obj, fD4, 0xd4);
};

GT_STRUCT(Object_08B09EF4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B09EF4, 0x4)
    GT_MEMBER(Ptr<Object_08B09EF4_0>, owner, 0x0);
};

GT_STRUCT(Object_08B09EF4_obj, 0x2a) {
    GT_STRUCT_BEGIN(Object_08B09EF4_obj, 0x2a)
    GT_MEMBER(u8, is_active, 0x29);
};

GT_STRUCT(Object_08B09EF4_0, 0xfe) {
    GT_STRUCT_BEGIN(Object_08B09EF4_0, 0xfe)
    GT_MEMBER(Object_08B09EF4_obj, fD4, 0xd4);
};

GT_STRUCT(Object_08B0A13C_8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0A13C_8, 0x4)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B0A13C, 0x48) {
    GT_STRUCT_BEGIN(Object_08B0A13C, 0x48)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B0A13C_8[16], f8, 0x8);
};

GT_STRUCT(Object_08B0A1F0, 0x18) {
    GT_STRUCT_BEGIN(Object_08B0A1F0, 0x18)
    GT_MEMBER(u32, kind, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, expected_value, 0x10);
    GT_MEMBER(Ptr<Object_0885E194_2>, text, 0x14);
};

GT_STRUCT(Object_08B0A400, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0A400, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0A400_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0A400_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0A400_object, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08B0A458_owner, 0x114) {
    GT_STRUCT_BEGIN(Object_08B0A458_owner, 0x114)
    GT_MEMBER(Ptr<Object_08B08450>, f110, 0x110);
};

GT_STRUCT(Object_08B0A52C_1, 0x80) {
    GT_STRUCT_BEGIN(Object_08B0A52C_1, 0x80)
    GT_MEMBER(u8, f56, 0x56);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08B0A5F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0A5F0, 0x4)
    GT_MEMBER(Ptr<Object_08B0A5F0_0>, owner, 0x0);
};

GT_STRUCT(Object_08B0A5F0_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08B0A5F0_0, 0x114)
    GT_MEMBER(Ptr<Object_08B0A5F0_result>, f110, 0x110);
};

GT_STRUCT(Object_08B0A5F0_result, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B0A5F0_result, 0xb0)
    GT_MEMBER(Ptr<Object_08B0A5F0_result_0>, f0, 0x0);
    GT_MEMBER(u8, is_flagged, 0xac);
};

GT_STRUCT(Object_08B0A5F0_result_0, 0xf4) {
    GT_STRUCT_BEGIN(Object_08B0A5F0_result_0, 0xf4)
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fF0, 0xf0);
};

GT_STRUCT(Object_08B0A79C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0A79C, 0x4)
    GT_MEMBER(Ptr<Object_08B0A79C_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0A79C_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08B0A79C_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08B0A83C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0A83C, 0x4)
    GT_MEMBER(Ptr<Object_08B0A83C_0>, owner, 0x0);
};

GT_STRUCT(Object_08B0A83C_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08B0A83C_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08B0A910, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0A910, 0xc)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32[1], items, 0x8);
};

GT_STRUCT(Object_08B0A9A0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0A9A0, 0x8)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, tail, 0x4);
};

GT_STRUCT(Object_08B0A9F4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0A9F4, 0xc)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, tail, 0x4);
    GT_MEMBER(u32[1], items, 0x8);
};

GT_STRUCT(Object_08B0AA7C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0AA7C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, tail, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08B0AB24_8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0AB24_8, 0x4)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B0AB24, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0AB24, 0xc)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, tail, 0x4);
    GT_MEMBER(Object_08B0AB24_8[1], f8, 0x8);
};

GT_STRUCT(Object_08B0ACDC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0ACDC, 0x8)
    GT_MEMBER(Ptr<Object_08B0ACDC_manager>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, instance, 0x4);
};

GT_STRUCT(Object_08B0ACDC_manager, 0xa448) {
    GT_STRUCT_BEGIN(Object_08B0ACDC_manager, 0xa448)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8[10], f4, 0x4);
    GT_MEMBER(u8[10], fE, 0xe);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u8, fB1, 0xb1);
    GT_MEMBER(u8, fB2, 0xb2);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(Object_088D4768_1, fD4, 0xd4);
    GT_MEMBER(Object_08B08AE0, f100, 0x100);
    GT_MEMBER(u32, f104, 0x104);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(Ptr<Object_08B08450>, subobject, 0x110);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(u8, f11C, 0x11c);
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(Object_08B2F1EC, f120, 0x120);
    GT_MEMBER(Object_08B08450, embedded_subobject, 0x9770);
};

GT_STRUCT(Object_08B0AE94, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0AE94, 0x8)
    GT_MEMBER(Ptr<Object_08B0AE94_obj>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, slot, 0x4);
};

GT_STRUCT(Object_08B0AE94_obj, 0xa448) {
    GT_STRUCT_BEGIN(Object_08B0AE94_obj, 0xa448)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u8, fB1, 0xb1);
    GT_MEMBER(u8, fB2, 0xb2);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(Object_088D4768_1, fD4, 0xd4);
    GT_MEMBER(Object_08B08AE0, f100, 0x100);
    GT_MEMBER(u32, f104, 0x104);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(Ptr<Object_08B08450>, f110, 0x110);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(u8, f11C, 0x11c);
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(Object_08B2F1EC, f120, 0x120);
    GT_MEMBER(Object_08B08450, embedded_subobject, 0x9770);
};

GT_STRUCT(Object_08B0B04C, 0x9) {
    GT_STRUCT_BEGIN(Object_08B0B04C, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B0B08C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B0B08C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B0B08C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B08C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0B0B4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B0B0B4, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B0B0B4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B0B4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0B0DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B0DC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0B0DC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B0DC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0B120, 0x14) {
    GT_STRUCT_BEGIN(Object_08B0B120, 0x14)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, block, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B0B154, 0x14) {
    GT_STRUCT_BEGIN(Object_08B0B154, 0x14)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Ptr<Object_0880D054_2>, block, 0xc);
    GT_MEMBER(u32, size, 0x10);
};

GT_STRUCT(Object_08B0B1B8, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0B1B8, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B0B1D8, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0B1D8, 0x10)
    GT_MEMBER(u32, offset, 0x0);
    GT_MEMBER(u32, key, 0x4);
    GT_MEMBER(u32, size, 0x8);
    GT_MEMBER(u32, is_allocated, 0xc);
};

GT_STRUCT(Object_08B0B1F8, 0x30) {
    GT_STRUCT_BEGIN(Object_08B0B1F8, 0x30)
    GT_MEMBER(u32[8], header, 0x0);
    GT_MEMBER(Object_08B0B1D8, entry, 0x20);
};

GT_STRUCT(Object_08B0B294, 0x14) {
    GT_STRUCT_BEGIN(Object_08B0B294, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0B1F8>, table, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, length, 0x10);
};

GT_STRUCT(Object_08B0B2E0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0B2E0, 0x10)
    GT_MEMBER(u32, count, 0xc);
};

GT_STRUCT(Object_08B0B2E0_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0B2E0_record, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B0B34C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B34C, 0x8)
    GT_MEMBER(Ptr<Object_08B0B2E0>, member, 0x4);
};

GT_STRUCT(Object_08B0B448, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0B448, 0x10)
    GT_MEMBER(u32, count, 0xc);
};

GT_STRUCT(Object_08B0B448_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0B448_entry, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B0B4CC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B4CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0B448>, inner, 0x4);
};

GT_STRUCT(Object_08B0B630_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0B630_table, 0x10)
    GT_MEMBER(u32, count, 0xc);
};

GT_STRUCT(Object_08B0B6E8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B6E8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0B1F8>, record, 0x4);
};

GT_STRUCT(Object_08B0B748_24, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0B748_24, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B0B748, 0x34) {
    GT_STRUCT_BEGIN(Object_08B0B748, 0x34)
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Object_08B0B748_24[1], entries, 0x24);
};

GT_STRUCT(Object_08B0B7B8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B7B8, 0x8)
    GT_MEMBER(Ptr<Object_08B0B748>, f4, 0x4);
};

GT_STRUCT(Object_08B0B7DC_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0B7DC_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B0B7DC, 0x34) {
    GT_STRUCT_BEGIN(Object_08B0B7DC, 0x34)
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Object_08B0B7DC_entry, entries, 0x24);
};

GT_STRUCT(Object_08B0B84C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0B84C, 0x8)
    GT_MEMBER(Ptr<Object_08B0B7DC>, f4, 0x4);
};

GT_STRUCT(Object_08B0BCBC_name, 0x2) {
    GT_STRUCT_BEGIN(Object_08B0BCBC_name, 0x2)
    GT_MEMBER(s8, first_char, 0x0);
    GT_MEMBER(s8, f1, 0x1);
};

GT_STRUCT(Object_08B0C1D8, 0x20) {
    GT_STRUCT_BEGIN(Object_08B0C1D8, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B0C290, 0x34) {
    GT_STRUCT_BEGIN(Object_08B0C290, 0x34)
    GT_MEMBER(u32, pending_pointer, 0x28);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B0C3DC, 0x20) {
    GT_STRUCT_BEGIN(Object_08B0C3DC, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B0C3DC_1>, output, 0x8);
    GT_MEMBER(u32, callback, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B0C3DC_1, 0xc0) {
    GT_STRUCT_BEGIN(Object_08B0C3DC_1, 0xc0)
    GT_MEMBER(Ptr<Object_08B0C3DC>, f54, 0x54);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, result_high, 0xbc);
};

GT_STRUCT(Object_08B0C43C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0C43C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B0C454_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0C454_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0C454_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0C454_object_0, 0x9c) {
    GT_STRUCT_BEGIN(Object_08B0C454_object_0, 0x9c)
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08B0C4B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0C4B8_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0C4B8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0C4B8_object_0, 0x98) {
    GT_STRUCT_BEGIN(Object_08B0C4B8_object_0, 0x98)
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_08B0C508_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0C508_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0C508_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0C508_object_0, 0x94) {
    GT_STRUCT_BEGIN(Object_08B0C508_object_0, 0x94)
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_08B0C650_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0C650_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0C650_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0C650_object_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08B0C650_object_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08B0C6B8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0C6B8, 0xc)
    GT_MEMBER(Ptr<Object_08B0C6B8_8>, f8, 0x8);
};

GT_STRUCT(Object_08B0C6B8_8, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B0C6B8_8, 0xf0)
    GT_MEMBER(u32, fEC, 0xec);
};

GT_STRUCT(Object_08B0C6B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0C6B8_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0C6B8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0C6B8_object_0, 0x84) {
    GT_STRUCT_BEGIN(Object_08B0C6B8_object_0, 0x84)
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_08B0C71C_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0C71C_member, 0x4)
    GT_MEMBER(Ptr<Object_08B0C71C_member_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0C71C_member_0, 0x7c) {
    GT_STRUCT_BEGIN(Object_08B0C71C_member_0, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08B0C880_device, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0C880_device, 0x4)
    GT_MEMBER(Ptr<Object_08B0C880_device_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0C880_device_0, 0x80) {
    GT_STRUCT_BEGIN(Object_08B0C880_device_0, 0x80)
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08B0C9B8_buffer, 0x50) {
    GT_STRUCT_BEGIN(Object_08B0C9B8_buffer, 0x50)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, table_count, 0x3c);
    GT_MEMBER(Object_08B15FC0_entry[1], entries, 0x40);
};

GT_STRUCT(Object_08B0CB94, 0x20) {
    GT_STRUCT_BEGIN(Object_08B0CB94, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B0CBCC, 0x20) {
    GT_STRUCT_BEGIN(Object_08B0CBCC, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B0CE24_2DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0CE24_2DC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0CE24, 0x4f8) {
    GT_STRUCT_BEGIN(Object_08B0CE24, 0x4f8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08ACD404_1, lock, 0x14);
    GT_MEMBER(u8, path_buffer, 0x12c);
    GT_MEMBER(Ptr<u8>, base_path, 0x1ac);
    GT_MEMBER(u32, f1B0, 0x1b0);
    GT_MEMBER(u32, file_handle, 0x1b4);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x1b8);
    GT_MEMBER(Object_08B137E0_current[1], block_cache, 0x2d4);
    GT_MEMBER(Object_08B0CE24_2DC[62], f2DC, 0x2dc);
    GT_MEMBER(u32, oldest_index, 0x4cc);
    GT_MEMBER(u32, block_count, 0x4d4);
    GT_MEMBER(Object_08B2EDD4, module, 0x4d8);
    GT_MEMBER(Object_08B125F0_result, f4F0, 0x4f0);
};

GT_STRUCT(Object_08B0CE58, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B0CE58, 0x2c)
    GT_MEMBER(Object_08B17E84, records, 0x24);
};

GT_STRUCT(Object_08B0CE8C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0CE8C, 0xc)
    GT_MEMBER(Ptr<Object_08B0D01C_table>, method_table, 0x0);
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(Ptr<Object_08B0CE8C>, self_ref, 0x8);
};

GT_STRUCT(Object_08B0CEFC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0CEFC, 0x4)
    GT_MEMBER(Ptr<Object_08B0CEFC_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0CEFC_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08B0CEFC_0, 0x58)
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08B0CF4C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0CF4C, 0x4)
    GT_MEMBER(Ptr<Object_08B0CF4C_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0CF4C_0, 0x5c) {
    GT_STRUCT_BEGIN(Object_08B0CF4C_0, 0x5c)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_08B0CF9C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0CF9C, 0x4)
    GT_MEMBER(Ptr<Object_08B0CF9C_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0CF9C_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08B0CF9C_0, 0x60)
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08B0D01C_table, 0x64) {
    GT_STRUCT_BEGIN(Object_08B0D01C_table, 0x64)
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08B0D120_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D120_item, 0x4)
    GT_MEMBER(Ptr<Object_08B0D120_item_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D120_item_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08B0D120_item_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08B0D120_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D120_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D120_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D120_item>, item, 0x4);
};

GT_STRUCT(Object_08B0D210_head, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D210_head, 0x8)
    GT_MEMBER(Ptr<Object_08B0D210_head>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0D210_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D210_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D210_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D210_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D210_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B0D210_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B0D414_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D414_item, 0x4)
    GT_MEMBER(Ptr<Object_08B0D414_item_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D414_item_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08B0D414_item_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B0D414_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D414_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D414_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D414_item>, item, 0x4);
};

GT_STRUCT(Object_08B0D46C_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D46C_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D46C_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D46C_obj>, f4, 0x4);
};

GT_STRUCT(Object_08B0D46C_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D46C_obj, 0x4)
    GT_MEMBER(Ptr<Object_08B0D46C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D46C_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08B0D46C_vtable, 0x24)
    GT_MEMBER(u32, method, 0x20);
};

GT_STRUCT(Object_08B0D4B8_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D4B8_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D4B8_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D4B8_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D4B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D4B8_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D4B8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D4B8_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08B0D4B8_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B0D828_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D828_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D828_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D828_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D828_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D828_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D828_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D828_object_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B0D828_object_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B0D874_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D874_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D874_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D874_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D874_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D874_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D874_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D874_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B0D874_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B0D8C0_next, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D8C0_next, 0x8)
    GT_MEMBER(Ptr<Object_08B0D8C0_next>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D8C0_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D8C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D8C0_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D8C0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D8C0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0D8C0_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08B0D90C_next, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D90C_next, 0x8)
    GT_MEMBER(Ptr<Object_08B0D90C_next>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D90C_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D90C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D90C_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D90C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D90C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0D90C_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B0D958_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D958_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D958_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D958_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D958_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D958_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D958_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0D958_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08B0D958_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08B0D9B0_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0D9B0_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0D9B0_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0D9B0_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0D9B0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0D9B0_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0D9B0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0D9B0_object_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08B0D9B0_object_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B0DA08_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0DA08_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0DA08_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B0DA08_object>, f4, 0x4);
};

GT_STRUCT(Object_08B0DA08_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0DA08_object, 0x4)
    GT_MEMBER(Ptr<Object_08B0DA08_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B0DA08_object_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B0DA08_object_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B0DA60_head, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0DA60_head, 0x8)
    GT_MEMBER(Ptr<Object_08B0DA60_head>, next, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0DAB8_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0DAB8_node, 0x8)
    GT_MEMBER(Ptr<Object_08B0DAB8_node>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0DAB8_node_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0DAB8_node_v2, 0x8)
    GT_MEMBER(Ptr<Object_08B0DAB8_node_v2>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0DAB8_node_v3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0DAB8_node_v3, 0x8)
    GT_MEMBER(Ptr<Object_08B0DAB8_node_v3>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0DAB8_node_v4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0DAB8_node_v4, 0x8)
    GT_MEMBER(Ptr<Object_08B0DAB8_node_v4>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0DBCC, 0x7c) {
    GT_STRUCT_BEGIN(Object_08B0DBCC, 0x7c)
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, first_callback, 0x6c);
    GT_MEMBER(u32, first_callback_arg, 0x70);
    GT_MEMBER(u32, second_callback, 0x74);
    GT_MEMBER(u32, second_callback_arg, 0x78);
};

GT_STRUCT(Object_08B0DBF8, 0x12c) {
    GT_STRUCT_BEGIN(Object_08B0DBF8, 0x12c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B0C23C, fF8, 0xf8);
};

GT_STRUCT(Object_08B0DD20, 0x12c) {
    GT_STRUCT_BEGIN(Object_08B0DD20, 0x12c)
    GT_MEMBER(Object_08B0C23C, request_member, 0xf8);
};

GT_STRUCT(Object_08B0DF18, 0x7c) {
    GT_STRUCT_BEGIN(Object_08B0DF18, 0x7c)
    GT_MEMBER(u32, second_callback, 0x74);
    GT_MEMBER(u32, second_callback_arg, 0x78);
};

GT_STRUCT(Object_08B0DF38, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B0DF38, 0xf8)
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u8, fE8, 0xe8);
    GT_MEMBER(u8, fE9, 0xe9);
    GT_MEMBER(u32, fEC, 0xec);
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B0E190, 0xf4) {
    GT_STRUCT_BEGIN(Object_08B0E190, 0xf4)
    GT_MEMBER(Object_08ACD404_1, lock, 0x4);
};

GT_STRUCT(Object_08B0E234, 0xf4) {
    GT_STRUCT_BEGIN(Object_08B0E234, 0xf4)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x4);
};

GT_STRUCT(Object_08B0E358_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08B0E358_table, 0x28)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, callback, 0x20);
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08B0E498, 0x74) {
    GT_STRUCT_BEGIN(Object_08B0E498, 0x74)
    GT_MEMBER(u32, first_callback, 0x6c);
    GT_MEMBER(u32, first_callback_arg, 0x70);
};

GT_STRUCT(Object_08B0E4B8, 0x10c) {
    GT_STRUCT_BEGIN(Object_08B0E4B8, 0x10c)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x4);
    GT_MEMBER(s32, count, 0x104);
    GT_MEMBER(float, raw_value, 0x108);
};

GT_STRUCT(Object_08B0E4B8_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0E4B8_item, 0x4)
    GT_MEMBER(Ptr<Object_08B0E4B8_table>, table, 0x0);
};

GT_STRUCT(Object_08B0E4B8_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0E4B8_node, 0xc)
    GT_MEMBER(Ptr<Object_08B0E4B8_item>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B0E4B8_node>, next, 0x8);
};

GT_STRUCT(Object_08B0E4B8_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08B0E4B8_table, 0x18)
    GT_MEMBER(u32, value_getter, 0x14);
};

GT_STRUCT(Object_08B0E6B0_list, 0xc) {
    GT_STRUCT_BEGIN(Object_08B0E6B0_list, 0xc)
    GT_MEMBER(Ptr<Object_08B0E6B0_list_0>, child, 0x0);
    GT_MEMBER(Ptr<Object_08B0E6B0_list>, next, 0x8);
};

GT_STRUCT(Object_08B0E6B0_list_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B0E6B0_list_0, 0x4)
    GT_MEMBER(Ptr<Object_08B0E6B0_list_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08B0E6B0_list_0_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0E6B0_list_0_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B0E85C, 0x10c) {
    GT_STRUCT_BEGIN(Object_08B0E85C, 0x10c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B1F928, fF8, 0xf8);
    GT_MEMBER(u32, f104, 0x104);
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08B0EE34, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B0EE34, 0x3c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, tail_middle, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B0EE34_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0EE34_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0EF1C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0EF1C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B0F264_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0F264_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B0F264_4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0F264_4, 0x10)
    GT_MEMBER(u32, first_start, 0x0);
    GT_MEMBER(u32, first_end, 0x4);
    GT_MEMBER(u32, second_start, 0x8);
    GT_MEMBER(u32, second_end, 0xc);
};

GT_STRUCT(Object_08B0F3A4_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0F3A4_4, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B0F608, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B0F608, 0x3c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, tail_middle, 0x34);
    GT_MEMBER(u32, tail_end, 0x38);
};

GT_STRUCT(Object_08B0F608_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0F608_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0F840_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0F840_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0F840_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0F840_3, 0x10)
    GT_MEMBER(u32, first_low, 0x0);
    GT_MEMBER(u32, first_high, 0x4);
    GT_MEMBER(u32, second_low, 0x8);
    GT_MEMBER(u32, second_high, 0xc);
};

GT_STRUCT(Object_08B0F840_item, 0x34) {
    GT_STRUCT_BEGIN(Object_08B0F840_item, 0x34)
    GT_MEMBER(u8, mode, 0x14);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B0FAEC, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B0FAEC, 0x3c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B0FAEC_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FAEC_4, 0x8)
    GT_MEMBER(u32, first_start, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0FB90_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FB90_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B0FBC8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FBC8_3, 0x8)
    GT_MEMBER(u32, second_low, 0x0);
    GT_MEMBER(u32, second_high, 0x4);
};

GT_STRUCT(Object_08B0FC00_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FC00_2, 0x8)
    GT_MEMBER(u32, second_start, 0x0);
    GT_MEMBER(u32, second_end, 0x4);
};

GT_STRUCT(Object_08B0FCA4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FCA4_3, 0x8)
    GT_MEMBER(u32, second_start, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0FD48_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FD48_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B0FDEC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FDEC_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B0FE24_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FE24_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, first_high, 0x4);
};

GT_STRUCT(Object_08B0FE5C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0FE5C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B0FE5C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FE5C_2, 0x8)
    GT_MEMBER(u32, first_record, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0FE5C_src, 0x10) {
    GT_STRUCT_BEGIN(Object_08B0FE5C_src, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B0FF00_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FF00_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B0FFA4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B0FFA4_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

}  // namespace gt::game
