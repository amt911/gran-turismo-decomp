// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_088B0418, 0x60) {
    GT_STRUCT_BEGIN(Object_088B0418, 0x60)
    GT_MEMBER(Ptr<Object_08B97770_answer>, method_table, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, weak_count, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, block, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_088B0418_first_block>, first_block, 0x3c);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(Ptr<Object_088B0418_second_block>, second_block, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, additional_block, 0x54);
    GT_MEMBER(u32, text, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_088B0418_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0418_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0418_first_block>, first_block, 0x4);
};

GT_STRUCT(Object_088B0418_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0418_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0418_second_block>, second_block, 0x4);
};

GT_STRUCT(Object_088B0418_first_block, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0418_first_block, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_088B0418_second_block, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0418_second_block, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_088B0520_holder, 0xc) {
    GT_STRUCT_BEGIN(Object_088B0520_holder, 0xc)
    GT_MEMBER(Ptr<Object_088B0520_table>, table, 0x0);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_088B0520_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_088B0520_node, 0x1c)
    GT_MEMBER(u32, characters, 0x10);
    GT_MEMBER(Ptr<Object_088B0520_holder>, holder, 0x18);
};

GT_STRUCT(Object_088B0520_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088B0520_table, 0x10)
    GT_MEMBER(u32, callback, 0xc);
};

GT_STRUCT(Object_088B0638, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0638, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0638_counted>, counted, 0x4);
};

GT_STRUCT(Object_088B0638_1, 0x28) {
    GT_STRUCT_BEGIN(Object_088B0638_1, 0x28)
    GT_MEMBER(Object_08BAED18, f8, 0x8);
};

GT_STRUCT(Object_088B0638_counted, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0638_counted, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B0754, 0x110) {
    GT_STRUCT_BEGIN(Object_088B0754, 0x110)
    GT_MEMBER(Object_08B9355C, base, 0x8);
    GT_MEMBER(Object_08ACD404_1, lock, 0x20);
};

GT_STRUCT(Object_088B07B8, 0x110) {
    GT_STRUCT_BEGIN(Object_088B07B8, 0x110)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Object_08ACD404_1, lock, 0x20);
};

GT_STRUCT(Object_088B0818, 0x2c) {
    GT_STRUCT_BEGIN(Object_088B0818, 0x2c)
    GT_MEMBER(Object_0896BF44, f8, 0x8);
};

GT_STRUCT(Object_088B1254_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088B1254_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0418_first_block>, first_ref, 0x4);
};

GT_STRUCT(Object_088B1254_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088B1254_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0418_second_block>, second_ref, 0x4);
};

GT_STRUCT(Object_088B13A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088B13A4_1, 0x4)
    GT_MEMBER(Ptr<Object_088B13A4_1_0>, handler_table, 0x0);
};

GT_STRUCT(Object_088B13A4_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_088B13A4_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B13CC, 0x8) {
    GT_STRUCT_BEGIN(Object_088B13CC, 0x8)
    GT_MEMBER(Ptr<Object_088B13CC_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B13CC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088B13CC_object, 0x4)
    GT_MEMBER(Ptr<Object_088B13CC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B13CC_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088B13CC_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088B1418, 0x8) {
    GT_STRUCT_BEGIN(Object_088B1418, 0x8)
    GT_MEMBER(Ptr<Object_088B1418_inner>, inner, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B1418_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1418_inner, 0x4)
    GT_MEMBER(Ptr<Object_088B1418_self>, self, 0x0);
};

GT_STRUCT(Object_088B1418_self, 0x34) {
    GT_STRUCT_BEGIN(Object_088B1418_self, 0x34)
    GT_MEMBER(u32, method, 0x30);
};

GT_STRUCT(Object_088B1468, 0x8) {
    GT_STRUCT_BEGIN(Object_088B1468, 0x8)
    GT_MEMBER(Ptr<Object_088B1468_target>, target, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B1468_target, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1468_target, 0x4)
    GT_MEMBER(Ptr<Object_088B1468_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B1468_target_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088B1468_target_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088B14B4, 0x8) {
    GT_STRUCT_BEGIN(Object_088B14B4, 0x8)
    GT_MEMBER(Ptr<Object_088B14B4_target>, target, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B14B4_target, 0x4) {
    GT_STRUCT_BEGIN(Object_088B14B4_target, 0x4)
    GT_MEMBER(Ptr<Object_088B14B4_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B14B4_target_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088B14B4_target_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088B1500, 0x8) {
    GT_STRUCT_BEGIN(Object_088B1500, 0x8)
    GT_MEMBER(Ptr<Object_088B1500_target>, target, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B1500_target, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1500_target, 0x4)
    GT_MEMBER(Ptr<Object_088B1500_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B1500_target_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088B1500_target_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088B1550, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1550, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_088B1550_1, 0x18) {
    GT_STRUCT_BEGIN(Object_088B1550_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, flags, 0x14);
    GT_MEMBER(u8, second_flags, 0x15);
};

GT_STRUCT(Object_088B160C, 0x8) {
    GT_STRUCT_BEGIN(Object_088B160C, 0x8)
    GT_MEMBER(Ptr<Object_088B160C_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B160C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088B160C_object, 0x4)
    GT_MEMBER(Ptr<Object_088B160C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B160C_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088B160C_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088B1658, 0x8) {
    GT_STRUCT_BEGIN(Object_088B1658, 0x8)
    GT_MEMBER(Ptr<Object_088B1658_object>, f0, 0x0);
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_088B1658_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1658_object, 0x4)
    GT_MEMBER(Ptr<Object_088B1658_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B1658_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088B1658_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088BA628, 0x2bc) {
    GT_STRUCT_BEGIN(Object_088BA628, 0x2bc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, spread, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, gate, 0xf);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(float, fAC, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(Object_0894161C, fB4, 0xb4);
    GT_MEMBER(Object_0894161C, fC0, 0xc0);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fD0, 0xd0);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE0, 0xe0);
    GT_MEMBER(Object_0894161C, fE4, 0xe4);
    GT_MEMBER(Object_0894161C, fF0, 0xf0);
    GT_MEMBER(float, scale, 0xfc);
    GT_MEMBER(float[12], f100, 0x100);
    GT_MEMBER(float[12], f130, 0x130);
    GT_MEMBER(Object_0894161C, f160, 0x160);
    GT_MEMBER(float, f198, 0x198);
    GT_MEMBER(float, f19C, 0x19c);
    GT_MEMBER(float, f1A0, 0x1a0);
    GT_MEMBER(float, f1A4, 0x1a4);
    GT_MEMBER(float, f1A8, 0x1a8);
    GT_MEMBER(float, f1AC, 0x1ac);
    GT_MEMBER(float[6], f1B0, 0x1b0);
    GT_MEMBER(float[6], f1C8, 0x1c8);
    GT_MEMBER(float[6], f1E0, 0x1e0);
    GT_MEMBER(float[6], f1F8, 0x1f8);
    GT_MEMBER(float[6], f210, 0x210);
    GT_MEMBER(Object_0894161C, first_curve, 0x228);
    GT_MEMBER(Object_0894161C, second_curve, 0x234);
    GT_MEMBER(Object_0894161C, f240, 0x240);
    GT_MEMBER(Object_0894161C, f24C, 0x24c);
    GT_MEMBER(float, f258, 0x258);
    GT_MEMBER(float[4], f25C, 0x25c);
    GT_MEMBER(float[4], f26C, 0x26c);
    GT_MEMBER(Object_0894161C, f27C, 0x27c);
    GT_MEMBER(float, f288, 0x288);
    GT_MEMBER(float, f28C, 0x28c);
    GT_MEMBER(float[4], f290, 0x290);
    GT_MEMBER(float[4], f2A0, 0x2a0);
    GT_MEMBER(Object_0894161C, f2B0, 0x2b0);
};

GT_STRUCT(Object_088B2C48_list, 0x8) {
    GT_STRUCT_BEGIN(Object_088B2C48_list, 0x8)
    GT_MEMBER(Ptr<Object_08BB0C98_1>, f0, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_088B2A04_bitmap, 0x8) {
    GT_STRUCT_BEGIN(Object_088B2A04_bitmap, 0x8)
    GT_MEMBER(Ptr<Object_088B2A04_slot>, slots, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B3FC4_bits, 0x8) {
    GT_STRUCT_BEGIN(Object_088B3FC4_bits, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B3D38, 0x20) {
    GT_STRUCT_BEGIN(Object_088B3D38, 0x20)
    GT_MEMBER(Ptr<s8>, f0, 0x0);
    GT_MEMBER(u32, size, 0x4);
    GT_MEMBER(Object_088B3FC4_bits, bits, 0x8);
    GT_MEMBER(u16, length, 0x10);
};

GT_STRUCT(Object_088B16E0, 0x330) {
    GT_STRUCT_BEGIN(Object_088B16E0, 0x330)
    GT_MEMBER(Ptr<Object_088B3DE8_table>, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x4);
    GT_MEMBER(Ptr<Object_088B1C94>, element, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_088BA628, matrix, 0x10);
    GT_MEMBER(u32[4], entry_indices, 0x2cc);
    GT_MEMBER(Object_08BB0C58_1, element_pool, 0x2dc);
    GT_MEMBER(Object_088B2C48_list, pointer_list, 0x2e4);
    GT_MEMBER(Ptr<Object_08BB0C98_1>, list_head, 0x2ec);
    GT_MEMBER(Object_088B2A04_bitmap, bitmap, 0x2f0);
    GT_MEMBER(u32, f2F8, 0x2f8);
    GT_MEMBER(u32, seed, 0x2fc);
    GT_MEMBER(u32, factor_low, 0x300);
    GT_MEMBER(u32, factor_high, 0x304);
    GT_MEMBER(u32, seed_low, 0x308);
    GT_MEMBER(u32, seed_high, 0x30c);
    GT_MEMBER(Object_088B3D38, settings_buffer, 0x310);
};

GT_STRUCT(Object_088B16E0_2, 0xf) {
    GT_STRUCT_BEGIN(Object_088B16E0_2, 0xf)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
};

GT_STRUCT(Object_088B16E0_entry, 0x19) {
    GT_STRUCT_BEGIN(Object_088B16E0_entry, 0x19)
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_088B1888, 0x6) {
    GT_STRUCT_BEGIN(Object_088B1888, 0x6)
};

GT_STRUCT(Object_088B18D8_record, 0x24) {
    GT_STRUCT_BEGIN(Object_088B18D8_record, 0x24)
    GT_MEMBER(Ptr<Object_08AF1DE0>, f20, 0x20);
};

GT_STRUCT(Object_088B199C, 0x8) {
    GT_STRUCT_BEGIN(Object_088B199C, 0x8)
    GT_MEMBER(Ptr<Object_088B199C_0>, interface, 0x0);
    GT_MEMBER(Ptr<Object_088B19F4_kept_v1>, f4, 0x4);
};

GT_STRUCT(Object_088B199C_0, 0x60) {
    GT_STRUCT_BEGIN(Object_088B199C_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_088B19BC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088B19BC_1, 0x4)
    GT_MEMBER(Ptr<Object_088B19BC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_088B19BC_vtable, 0x38) {
    GT_STRUCT_BEGIN(Object_088B19BC_vtable, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088B19D4, 0x8) {
    GT_STRUCT_BEGIN(Object_088B19D4, 0x8)
    GT_MEMBER(Ptr<Object_088B19D4_object>, f4, 0x4);
};

GT_STRUCT(Object_088B19D4_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088B19D4_object, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088B19F4_kept_v1, 0x328) {
    GT_STRUCT_BEGIN(Object_088B19F4_kept_v1, 0x328)
    GT_MEMBER(Object_088BA628, f10, 0x10);
    GT_MEMBER(u32, f324, 0x324);
};

GT_STRUCT(Object_088B1A00, 0x8) {
    GT_STRUCT_BEGIN(Object_088B1A00, 0x8)
    GT_MEMBER(Ptr<Object_088B1A00_inner>, f4, 0x4);
};

GT_STRUCT(Object_088B1A00_inner, 0x32a) {
    GT_STRUCT_BEGIN(Object_088B1A00_inner, 0x32a)
    GT_MEMBER(u8, f329, 0x329);
};

GT_STRUCT(Object_088B1A90_child, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1A90_child, 0x4)
    GT_MEMBER(Ptr<Object_088B1A90_table>, method_table, 0x0);
};

GT_STRUCT(Object_088B1A90_map, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1A90_map, 0x4)
    GT_MEMBER(u32, bitmask, 0x0);
};

GT_STRUCT(Object_088B1A90_table, 0x30) {
    GT_STRUCT_BEGIN(Object_088B1A90_table, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088B1B64_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088B1B64_1, 0xc)
    GT_MEMBER(Ptr<u8>, byte_array, 0x0);
    GT_MEMBER(Ptr<u32>, bit_words, 0x8);
};

GT_STRUCT(Object_088B1C94, 0x4) {
    GT_STRUCT_BEGIN(Object_088B1C94, 0x4)
    GT_MEMBER(Ptr<Object_088B1C94_table>, method_table, 0x0);
};

GT_STRUCT(Object_088B1C94_table, 0x18) {
    GT_STRUCT_BEGIN(Object_088B1C94_table, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088B1F60_2, 0x24) {
    GT_STRUCT_BEGIN(Object_088B1F60_2, 0x24)
    GT_MEMBER(Ptr<Object_088B1C94>, source_entry, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32[4], entry_indices, 0x14);
};

GT_STRUCT(Object_088B26BC, 0x8) {
    GT_STRUCT_BEGIN(Object_088B26BC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088B26BC_member>, f4, 0x4);
};

GT_STRUCT(Object_088B26BC_member, 0x4) {
    GT_STRUCT_BEGIN(Object_088B26BC_member, 0x4)
    GT_MEMBER(Ptr<Object_088B26BC_member_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B26BC_member_0, 0x8) {
    GT_STRUCT_BEGIN(Object_088B26BC_member_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B2898, 0x318) {
    GT_STRUCT_BEGIN(Object_088B2898, 0x318)
    GT_MEMBER(u32, address, 0x2f0);
    GT_MEMBER(Ptr<u8>, byte_array, 0x310);
    GT_MEMBER(u32, count, 0x314);
};

GT_STRUCT(Object_088B2924, 0x8) {
    GT_STRUCT_BEGIN(Object_088B2924, 0x8)
    GT_MEMBER(Ptr<Object_088B2898>, flagged_index_lookup, 0x4);
};

GT_STRUCT(Object_088B292C, 0x2f4) {
    GT_STRUCT_BEGIN(Object_088B292C, 0x2f4)
    GT_MEMBER(u32, element_base, 0x2dc);
    GT_MEMBER(u32, f2F0, 0x2f0);
};

GT_STRUCT(Object_088B2A04_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088B2A04_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088B2A04_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088B2A04_slot, 0x4)
    GT_MEMBER(u32, allocation_bitmask, 0x0);
};

GT_STRUCT(Object_088B2B4C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088B2B4C_2, 0xc)
    GT_MEMBER(u8, kind, 0x8);
    GT_MEMBER(u8, percent, 0x9);
    GT_MEMBER(u8, low, 0xa);
    GT_MEMBER(u8, high, 0xb);
};

GT_STRUCT(Object_088B2DB0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088B2DB0_2, 0x10)
    GT_MEMBER(u32, kind, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, high, 0xc);
};

GT_STRUCT(Object_088B43E8_first, 0x30) {
    GT_STRUCT_BEGIN(Object_088B43E8_first, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088B4CF4_record, 0x19c) {
    GT_STRUCT_BEGIN(Object_088B4CF4_record, 0x19c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f188, 0x188);
    GT_MEMBER(u32, f18C, 0x18c);
    GT_MEMBER(u32, f198, 0x198);
};

GT_STRUCT(Object_088B4398, 0x408) {
    GT_STRUCT_BEGIN(Object_088B4398, 0x408)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_088B43E8_first, state, 0x4);
    GT_MEMBER(Ptr<Object_088B43A8_member>, member, 0x38);
    GT_MEMBER(Object_088BA534_1, f3C, 0x3c);
    GT_MEMBER(Object_088BA534_1, fF0, 0xf0);
    GT_MEMBER(Object_088BA534_1, f1B8, 0x1b8);
    GT_MEMBER(Object_088B4CF4_record, record, 0x260);
    GT_MEMBER(Object_088BA534_1, f3FC, 0x3fc);
};

GT_STRUCT(Object_088B2E68_storage, 0x40c) {
    GT_STRUCT_BEGIN(Object_088B2E68_storage, 0x40c)
    GT_MEMBER(u32, capacity, 0x0);
    GT_MEMBER(Object_088B4398, items, 0x4);
};

GT_STRUCT(Object_088B301C_block, 0x40c) {
    GT_STRUCT_BEGIN(Object_088B301C_block, 0x40c)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_088B4398, elements, 0x4);
};

GT_STRUCT(Object_088B31D0, 0x320) {
    GT_STRUCT_BEGIN(Object_088B31D0, 0x320)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x4);
    GT_MEMBER(Ptr<Object_088B31D0_block>, start_block, 0x2dc);
    GT_MEMBER(u32, f2E0, 0x2e0);
    GT_MEMBER(u32, f2E4, 0x2e4);
    GT_MEMBER(u32, f2E8, 0x2e8);
    GT_MEMBER(u32, f2F0, 0x2f0);
    GT_MEMBER(u32, f2F4, 0x2f4);
    GT_MEMBER(u32, f310, 0x310);
    GT_MEMBER(u32, f314, 0x314);
    GT_MEMBER(u32, f318, 0x318);
    GT_MEMBER(u32, f31C, 0x31c);
};

GT_STRUCT(Object_088B31D0_block, 0x400) {
    GT_STRUCT_BEGIN(Object_088B31D0_block, 0x400)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088B3428_begin, 0x4) {
    GT_STRUCT_BEGIN(Object_088B3428_begin, 0x4)
    GT_MEMBER(u32, chunk, 0x0);
};

GT_STRUCT(Object_088B3428_chunk_again, 0x8) {
    GT_STRUCT_BEGIN(Object_088B3428_chunk_again, 0x8)
    GT_MEMBER(u32, units, 0x4);
};

GT_STRUCT(Object_088B3428_rover, 0x4) {
    GT_STRUCT_BEGIN(Object_088B3428_rover, 0x4)
    GT_MEMBER(u32, block, 0x0);
};

GT_STRUCT(Object_088B3834_begin, 0x4) {
    GT_STRUCT_BEGIN(Object_088B3834_begin, 0x4)
    GT_MEMBER(Ptr<Object_088B3834_chunk>, chunk, 0x0);
};

GT_STRUCT(Object_088B3834_chunk, 0x8) {
    GT_STRUCT_BEGIN(Object_088B3834_chunk, 0x8)
    GT_MEMBER(Ptr<Object_088B3834_chunk>, next, 0x0);
    GT_MEMBER(u32, units, 0x4);
};

GT_STRUCT(Object_088B3834_following, 0x8) {
    GT_STRUCT_BEGIN(Object_088B3834_following, 0x8)
    GT_MEMBER(Ptr<Object_088B3834_following>, next, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_088B3834_prev, 0x4) {
    GT_STRUCT_BEGIN(Object_088B3834_prev, 0x4)
    GT_MEMBER(u32, node, 0x0);
};

GT_STRUCT(Object_088B3D20_result, 0x0) {
    GT_STRUCT_BEGIN(Object_088B3D20_result, 0x0)
};

GT_STRUCT(Object_088B3DE8_table, 0xc) {
    GT_STRUCT_BEGIN(Object_088B3DE8_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_088B42C8, 0x14) {
    GT_STRUCT_BEGIN(Object_088B42C8, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
};

GT_STRUCT(Object_088B4384_result, 0x4) {
    GT_STRUCT_BEGIN(Object_088B4384_result, 0x4)
    GT_MEMBER(Ptr<Object_088B4384_result_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B4384_result_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088B4384_result_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088B4398_344, 0x48) {
    GT_STRUCT_BEGIN(Object_088B4398_344, 0x48)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f28, 0x28);
};

GT_STRUCT(Object_088B43A8_member, 0x4) {
    GT_STRUCT_BEGIN(Object_088B43A8_member, 0x4)
    GT_MEMBER(Ptr<Object_088B43A8_table>, method_table, 0x0);
};

GT_STRUCT(Object_088B43A8_table, 0x34) {
    GT_STRUCT_BEGIN(Object_088B43A8_table, 0x34)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, alternate_target, 0x1c);
    GT_MEMBER(u32, target, 0x20);
    GT_MEMBER(u32, member_value_method, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, handler_method, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088B43E8_second, 0xc) {
    GT_STRUCT_BEGIN(Object_088B43E8_second, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088B448C, 0x8) {
    GT_STRUCT_BEGIN(Object_088B448C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B4494, 0x24) {
    GT_STRUCT_BEGIN(Object_088B4494, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088B449C, 0x28) {
    GT_STRUCT_BEGIN(Object_088B449C, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088B44A4, 0x18) {
    GT_STRUCT_BEGIN(Object_088B44A4, 0x18)
    GT_MEMBER(Ptr<Object_088B44A4_C>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08865F04_2>, entry_data, 0x10);
    GT_MEMBER(u32, owner, 0x14);
};

GT_STRUCT(Object_088B44A4_C, 0x69f) {
    GT_STRUCT_BEGIN(Object_088B44A4_C, 0x69f)
    GT_MEMBER(u8, f69E, 0x69e);
};

GT_STRUCT(Object_088B44EC_result, 0xac) {
    GT_STRUCT_BEGIN(Object_088B44EC_result, 0xac)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(s16, f38, 0x38);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(u16, flag_bits, 0x48);
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_088B44F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088B44F4_1, 0x4)
    GT_MEMBER(Ptr<Object_088B44F4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_088B44F4_vtable, 0x3c) {
    GT_STRUCT_BEGIN(Object_088B44F4_vtable, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_088BBA00_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088BBA00_1, 0x30)
    GT_MEMBER(Ptr<Object_088984E4>, f0, 0x0);
    GT_MEMBER(Object_088BC9A8, f4, 0x4);
    GT_MEMBER(Ptr<Object_088BB4B8_1>, settings, 0x14);
    GT_MEMBER(Ptr<Object_088BB664_1>, point, 0x18);
    GT_MEMBER(Ptr<Object_088BBED4>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Ptr<Object_088BB57C>, state, 0x24);
    GT_MEMBER(Ptr<Object_088B5DA4>, tracked, 0x28);
    GT_MEMBER(Ptr<Object_088B8F38_1>, f2C, 0x2c);
};

GT_STRUCT(Object_088B450C, 0x34) {
    GT_STRUCT_BEGIN(Object_088B450C, 0x34)
    GT_MEMBER(Object_088BBA00_1, f4, 0x4);
};

GT_STRUCT(Object_088BBB98, 0x30) {
    GT_STRUCT_BEGIN(Object_088BBB98, 0x30)
    GT_MEMBER(Ptr<Object_088984E4>, race, 0x0);
    GT_MEMBER(Ptr<Object_088B476C_pointer>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08865F04_2>, fC, 0xc);
    GT_MEMBER(u32, car_id, 0x10);
    GT_MEMBER(Ptr<Object_088C38AC_2>, car, 0x24);
    GT_MEMBER(Ptr<Object_088B723C>, target, 0x28);
    GT_MEMBER(Ptr<Object_088B7F74_1>, f2C, 0x2c);
};

GT_STRUCT(Object_088B45BC, 0x400) {
    GT_STRUCT_BEGIN(Object_088B45BC, 0x400)
    GT_MEMBER(Object_088BBB98, first_car, 0x4);
};

GT_STRUCT(Object_088B45BC_C, 0x4) {
    GT_STRUCT_BEGIN(Object_088B45BC_C, 0x4)
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_088B460C_object, 0xf) {
    GT_STRUCT_BEGIN(Object_088B460C_object, 0xf)
    GT_MEMBER(s8, type, 0x3);
    GT_MEMBER(u8, is_flagged, 0xe);
};

GT_STRUCT(Object_088B4640, 0x3c) {
    GT_STRUCT_BEGIN(Object_088B4640, 0x3c)
    GT_MEMBER(Ptr<Object_088B4640_counter>, counter, 0x28);
    GT_MEMBER(Ptr<Object_088B4640_object>, f38, 0x38);
};

GT_STRUCT(Object_088B4640_counter, 0x98) {
    GT_STRUCT_BEGIN(Object_088B4640_counter, 0x98)
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(u8, f97, 0x97);
};

GT_STRUCT(Object_088B4640_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088B4640_object, 0x4)
    GT_MEMBER(Ptr<Object_088B4640_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088B4640_object_0, 0x18) {
    GT_STRUCT_BEGIN(Object_088B4640_object_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088B46A8, 0x34) {
    GT_STRUCT_BEGIN(Object_088B46A8, 0x34)
    GT_MEMBER(Object_088C37C0, block, 0x4);
};

GT_STRUCT(Object_088B46A8_pointer, 0x6d8) {
    GT_STRUCT_BEGIN(Object_088B46A8_pointer, 0x6d8)
    GT_MEMBER(u8, kind, 0x3);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f6CC, 0x6cc);
    GT_MEMBER(float, f6D0, 0x6d0);
    GT_MEMBER(float, f6D4, 0x6d4);
};

GT_STRUCT(Object_088B4740, 0x400) {
    GT_STRUCT_BEGIN(Object_088B4740, 0x400)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B4740_C>, fC, 0xc);
    GT_MEMBER(Ptr<Object_088B6758>, f2C, 0x2c);
    GT_MEMBER(Ptr<Object_088B73D0_1>, f30, 0x30);
};

GT_STRUCT(Object_088B4740_C, 0x4) {
    GT_STRUCT_BEGIN(Object_088B4740_C, 0x4)
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_088B476C_pointer, 0x24) {
    GT_STRUCT_BEGIN(Object_088B476C_pointer, 0x24)
    GT_MEMBER(u8, kind, 0x3);
    GT_MEMBER(float, position_x, 0x10);
    GT_MEMBER(float, position_y, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_088B480C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088B480C_1, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088B4860_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088B4860_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088BB178, 0x9c) {
    GT_STRUCT_BEGIN(Object_088BB178, 0x9c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, height, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(u8, kind, 0x96);
    GT_MEMBER(u8, percent, 0x97);
    GT_MEMBER(u8, low, 0x98);
    GT_MEMBER(u8, high, 0x99);
};

GT_STRUCT(Object_088B4F3C_state, 0xa8) {
    GT_STRUCT_BEGIN(Object_088B4F3C_state, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16, flags, 0x2);
    GT_MEMBER(u32, negative_amount, 0x8);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u8, f94, 0x94);
    GT_MEMBER(u8, accumulated_flags, 0x97);
    GT_MEMBER(u8, amount, 0xa6);
    GT_MEMBER(u8, capped_amount, 0xa7);
};

GT_STRUCT(Object_088B5670_fp, 0xc) {
    GT_STRUCT_BEGIN(Object_088B5670_fp, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088B5534, 0x78) {
    GT_STRUCT_BEGIN(Object_088B5534, 0x78)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(Object_088B5670_fp, fp, 0x4);
    GT_MEMBER(float, heading, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, half_width, 0x4c);
    GT_MEMBER(float, height_90_percent, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, height_10_percent, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(s16, mode, 0x70);
    GT_MEMBER(u16, f72, 0x72);
    GT_MEMBER(u16, f74, 0x74);
};

GT_STRUCT(Object_088B4894, 0x400) {
    GT_STRUCT_BEGIN(Object_088B4894, 0x400)
    GT_MEMBER(Object_088C37C0, tracking_state, 0x4);
    GT_MEMBER(Ptr<Object_088B4384_result>, listener, 0x38);
    GT_MEMBER(Object_088BB178, lists, 0x3c);
    GT_MEMBER(Object_088B4F3C_state, state, 0xf0);
    GT_MEMBER(Object_088B5534, tail, 0x1b8);
    GT_MEMBER(u8, sink, 0x260);
    GT_MEMBER(u8, f3FC, 0x3fc);
};

GT_STRUCT(Object_088B4894_value, 0x6c8) {
    GT_STRUCT_BEGIN(Object_088B4894_value, 0x6c8)
    GT_MEMBER(s8, mode, 0x3);
    GT_MEMBER(float, f6C4, 0x6c4);
};

GT_STRUCT(Object_088B4CF4_row, 0x48) {
    GT_STRUCT_BEGIN(Object_088B4CF4_row, 0x48)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_088B4F3C_found, 0x1c) {
    GT_STRUCT_BEGIN(Object_088B4F3C_found, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088B5414_low, 0x0) {
    GT_STRUCT_BEGIN(Object_088B5414_low, 0x0)
};

GT_STRUCT(Object_088B5414_object, 0x28) {
    GT_STRUCT_BEGIN(Object_088B5414_object, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088B5534_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088B5534_1, 0x10)
    GT_MEMBER(Ptr<CarRecord>, car_record, 0x0);
    GT_MEMBER(Ptr<Object_088B46A8_pointer>, kind_record, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, lookup_object, 0x8);
    GT_MEMBER(u32, lookup_index, 0xc);
};

GT_STRUCT(Object_088B5670_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088B5670_1, 0x4)
    GT_MEMBER(Ptr<Object_088B5670_1_0>, f0, 0x0);
};

GT_STRUCT(Object_088B5670_1_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088B5670_1_0, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088B5670_chosen_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_088B5670_chosen_entry, 0x18)
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088B5670_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_088B5670_entry, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088B5670_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_088B5670_holder, 0x4)
    GT_MEMBER(Ptr<Object_088B5670_holder_0>, f0, 0x0);
};

GT_STRUCT(Object_088B5670_holder_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088B5670_holder_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088B5D30, 0x18c) {
    GT_STRUCT_BEGIN(Object_088B5D30, 0x18c)
    GT_MEMBER(u32, f188, 0x188);
};

GT_STRUCT(Object_088B5D38, 0x48) {
    GT_STRUCT_BEGIN(Object_088B5D38, 0x48)
    GT_MEMBER(float, key, 0x44);
};

GT_STRUCT(Object_088B5D38_1, 0x48) {
    GT_STRUCT_BEGIN(Object_088B5D38_1, 0x48)
    GT_MEMBER(float, key, 0x44);
};

GT_STRUCT(Object_088B5DE0, 0xc) {
    GT_STRUCT_BEGIN(Object_088B5DE0, 0xc)
    GT_MEMBER(float, x_component, 0x0);
    GT_MEMBER(float, z_component, 0x8);
};

GT_STRUCT(Object_088B5E24, 0x8) {
    GT_STRUCT_BEGIN(Object_088B5E24, 0x8)
    GT_MEMBER(float, x_component, 0x0);
    GT_MEMBER(float, z_component, 0x4);
};

GT_STRUCT(Object_088B5E68, 0x8) {
    GT_STRUCT_BEGIN(Object_088B5E68, 0x8)
    GT_MEMBER(u32, x_coordinate, 0x0);
    GT_MEMBER(u32, y_coordinate, 0x4);
};

GT_STRUCT(Object_088B7F74_from, 0x8) {
    GT_STRUCT_BEGIN(Object_088B7F74_from, 0x8)
    GT_MEMBER(float, head, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088B5ED4, 0x48) {
    GT_STRUCT_BEGIN(Object_088B5ED4, 0x48)
    GT_MEMBER(Object_088B7F74_from[1], first_corner, 0x0);
    GT_MEMBER(float, x1, 0x8);
    GT_MEMBER(float, y1, 0xc);
    GT_MEMBER(float, x2, 0x10);
    GT_MEMBER(float, y2, 0x14);
    GT_MEMBER(float, x3, 0x18);
    GT_MEMBER(float, y3, 0x1c);
    GT_MEMBER(Ptr<Object_088B5ED4>, count, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_088B5ED4_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_088B5ED4_1, 0x2c)
    GT_MEMBER(float, shift_x, 0x0);
    GT_MEMBER(float, shift_y, 0x8);
    GT_MEMBER(float, basis_x, 0x20);
    GT_MEMBER(float, basis_y, 0x28);
};

GT_STRUCT(Object_088B6600_1, 0x2) {
    GT_STRUCT_BEGIN(Object_088B6600_1, 0x2)
    GT_MEMBER(u16, flags, 0x0);
};

GT_STRUCT(Object_088B6600_next, 0x0) {
    GT_STRUCT_BEGIN(Object_088B6600_next, 0x0)
};

GT_STRUCT(Object_088B6600_row, 0x44) {
    GT_STRUCT_BEGIN(Object_088B6600_row, 0x44)
    GT_MEMBER(Object_088B6600_result[8], f0, 0x0);
    GT_MEMBER(u32, limit, 0x40);
};

GT_STRUCT(Object_088B6698_1, 0x2) {
    GT_STRUCT_BEGIN(Object_088B6698_1, 0x2)
    GT_MEMBER(u16, key, 0x0);
};

GT_STRUCT(Object_088B66E8_1, 0x2) {
    GT_STRUCT_BEGIN(Object_088B66E8_1, 0x2)
    GT_MEMBER(u16, key, 0x0);
};

GT_STRUCT(Object_088B6758_m, 0x40) {
    GT_STRUCT_BEGIN(Object_088B6758_m, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, matrix_01, 0x4);
    GT_MEMBER(float, matrix_02, 0x8);
    GT_MEMBER(u32, matrix_03, 0xc);
    GT_MEMBER(float, matrix_10, 0x10);
    GT_MEMBER(float, matrix_11, 0x14);
    GT_MEMBER(float, matrix_12, 0x18);
    GT_MEMBER(u32, matrix_13, 0x1c);
    GT_MEMBER(float, matrix_20, 0x20);
    GT_MEMBER(float, matrix_21, 0x24);
    GT_MEMBER(float, matrix_22, 0x28);
    GT_MEMBER(u32, matrix_23, 0x2c);
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, translation_y, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
    GT_MEMBER(float, matrix_33, 0x3c);
};

GT_STRUCT(Object_088B6758, 0x18c) {
    GT_STRUCT_BEGIN(Object_088B6758, 0x18c)
    GT_MEMBER(float, matrix_00, 0x0);
    GT_MEMBER(float, matrix_01, 0x4);
    GT_MEMBER(float, matrix_02, 0x8);
    GT_MEMBER(float, matrix_03, 0xc);
    GT_MEMBER(float, matrix_10, 0x10);
    GT_MEMBER(float, matrix_11, 0x14);
    GT_MEMBER(float, matrix_12, 0x18);
    GT_MEMBER(float, matrix_13, 0x1c);
    GT_MEMBER(float, matrix_20, 0x20);
    GT_MEMBER(float, matrix_21, 0x24);
    GT_MEMBER(float, matrix_22, 0x28);
    GT_MEMBER(float, matrix_23, 0x2c);
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, translation_y, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
    GT_MEMBER(float, matrix_33, 0x3c);
    GT_MEMBER(Object_088B6758_m, matrix, 0x40);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, row0, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float, row2, 0xa0);
    GT_MEMBER(u32, f188, 0x188);
};

GT_STRUCT(Object_088B67DC, 0x8) {
    GT_STRUCT_BEGIN(Object_088B67DC, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B67DC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088B67DC_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6A3C, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6A3C, 0x8)
    GT_MEMBER(float, x_coordinate, 0x0);
    GT_MEMBER(float, y_coordinate, 0x4);
};

GT_STRUCT(Object_088B6B48, 0x4) {
    GT_STRUCT_BEGIN(Object_088B6B48, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B6B48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088B6B48_1, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B6B48_p, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6B48_p, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6B48_q, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6B48_q, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6C1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088B6C1C_1, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B6C1C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088B6C1C_2, 0x4)
    GT_MEMBER(u8, group, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B6C1C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6C1C_3, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6C1C_fifth, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6C1C_fifth, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6C1C_first, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6C1C_first, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6C1C_fourth, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6C1C_fourth, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6C1C_sixth, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6C1C_sixth, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6E08, 0x4) {
    GT_STRUCT_BEGIN(Object_088B6E08, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B6E08_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088B6E08_1, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B6E08_from, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6E08_from, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088B6E08_to, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6E08_to, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B6F80_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6F80_2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088B75D8_3, 0x40) {
    GT_STRUCT_BEGIN(Object_088B75D8_3, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088B723C, 0x18c) {
    GT_STRUCT_BEGIN(Object_088B723C, 0x18c)
    GT_MEMBER(float, normal_x, 0x0);
    GT_MEMBER(float, normal_y, 0x4);
    GT_MEMBER(float, normal_z, 0x8);
    GT_MEMBER(float, plane_x, 0x20);
    GT_MEMBER(float, plane_y, 0x24);
    GT_MEMBER(float, plane_z, 0x28);
    GT_MEMBER(Object_088B75D8_3, f40, 0x40);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(Object_088B5ED4[3], fA4, 0xa4);
    GT_MEMBER(u32, f184, 0x184);
    GT_MEMBER(u32, f188, 0x188);
};

GT_STRUCT(Object_088B73D0_1, 0x70) {
    GT_STRUCT_BEGIN(Object_088B73D0_1, 0x70)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, angle, 0x10);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
};

GT_STRUCT(Object_088B75D8_1, 0x54) {
    GT_STRUCT_BEGIN(Object_088B75D8_1, 0x54)
    GT_MEMBER(float, x_coordinate, 0x0);
    GT_MEMBER(float, y_coordinate, 0x4);
    GT_MEMBER(float, z_coordinate, 0x8);
    GT_MEMBER(Object_088B5ED4, fC, 0xc);
};

GT_STRUCT(Object_088B75D8_x10, 0x4) {
    GT_STRUCT_BEGIN(Object_088B75D8_x10, 0x4)
    GT_MEMBER(Ptr<Object_088B5ED4>, f0, 0x0);
};

GT_STRUCT(Object_088B75D8_x13_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_088B75D8_x13_v2, 0x10)
    GT_MEMBER(Ptr<Object_088B5ED4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B5ED4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088B5ED4>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088B75D8_1>, fC, 0xc);
};

GT_STRUCT(Object_088B75D8_x14, 0x10) {
    GT_STRUCT_BEGIN(Object_088B75D8_x14, 0x10)
    GT_MEMBER(Ptr<Object_088B5ED4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B5ED4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088B5ED4>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088B75D8_1>, fC, 0xc);
};

GT_STRUCT(Object_088B75D8_x6, 0x10) {
    GT_STRUCT_BEGIN(Object_088B75D8_x6, 0x10)
    GT_MEMBER(Ptr<Object_088B5ED4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B5ED4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088B5ED4>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088B75D8_1>, fC, 0xc);
};

GT_STRUCT(Object_088B75D8_x8, 0x4) {
    GT_STRUCT_BEGIN(Object_088B75D8_x8, 0x4)
    GT_MEMBER(Ptr<Object_088B5ED4>, f0, 0x0);
};

GT_STRUCT(Object_088B7F74_1, 0x7c) {
    GT_STRUCT_BEGIN(Object_088B7F74_1, 0x7c)
    GT_MEMBER(Object_088B75D8_1, position, 0x28);
};

GT_STRUCT(Object_088B859C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088B859C_2, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B859C_group, 0x44) {
    GT_STRUCT_BEGIN(Object_088B859C_group, 0x44)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(u32, count, 0x40);
};

GT_STRUCT(Object_088B859C_node_y, 0x8) {
    GT_STRUCT_BEGIN(Object_088B859C_node_y, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088B8F38_1, 0x4c) {
    GT_STRUCT_BEGIN(Object_088B8F38_1, 0x4c)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, start_x, 0x14);
    GT_MEMBER(float, start_y, 0x18);
    GT_MEMBER(float, start_z, 0x1c);
    GT_MEMBER(float, limit_low, 0x20);
    GT_MEMBER(float, limit_high, 0x24);
    GT_MEMBER(float, end_x, 0x28);
    GT_MEMBER(float, end_y, 0x2c);
    GT_MEMBER(float, end_z, 0x30);
    GT_MEMBER(float, dir_x, 0x40);
    GT_MEMBER(float, dir_y, 0x44);
    GT_MEMBER(float, dir_z, 0x48);
};

GT_STRUCT(Object_088B8F38_first, 0x4) {
    GT_STRUCT_BEGIN(Object_088B8F38_first, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, angle, 0x2);
};

GT_STRUCT(Object_088B8F38_first_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088B8F38_first_record, 0x10)
    GT_MEMBER(float, distance, 0x8);
    GT_MEMBER(Ptr<Object_088B6B48>, course_point, 0xc);
};

GT_STRUCT(Object_088B8F38_head, 0x14) {
    GT_STRUCT_BEGIN(Object_088B8F38_head, 0x14)
    GT_MEMBER(u32, counter, 0x10);
};

GT_STRUCT(Object_088B8F38_node, 0x10) {
    GT_STRUCT_BEGIN(Object_088B8F38_node, 0x10)
    GT_MEMBER(Ptr<Object_088B8F38_payload>, payload, 0xc);
};

GT_STRUCT(Object_088B8F38_payload, 0x4) {
    GT_STRUCT_BEGIN(Object_088B8F38_payload, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B8F38_point, 0x8) {
    GT_STRUCT_BEGIN(Object_088B8F38_point, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088B8F38_second, 0x4) {
    GT_STRUCT_BEGIN(Object_088B8F38_second, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_088B8F38_second_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088B8F38_second_record, 0x10)
    GT_MEMBER(Ptr<Object_088B6B48_1>, course_point, 0xc);
};

GT_STRUCT(Object_088B8F38_tail, 0x14) {
    GT_STRUCT_BEGIN(Object_088B8F38_tail, 0x14)
    GT_MEMBER(Ptr<u16>, fC, 0xc);
    GT_MEMBER(u32, count, 0x10);
};

GT_STRUCT(Object_088BA30C_block, 0x28) {
    GT_STRUCT_BEGIN(Object_088BA30C_block, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088BA30C_low, 0x0) {
    GT_STRUCT_BEGIN(Object_088BA30C_low, 0x0)
};

GT_STRUCT(Object_088BA30C_low_again, 0x0) {
    GT_STRUCT_BEGIN(Object_088BA30C_low_again, 0x0)
};

GT_STRUCT(Object_088BA424, 0x4) {
    GT_STRUCT_BEGIN(Object_088BA424, 0x4)
    GT_MEMBER(Ptr<Object_088BA424_at_>, write_position, 0x0);
};

GT_STRUCT(Object_088BA424_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088BA424_1, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_088BA424_at_, 0x5) {
    GT_STRUCT_BEGIN(Object_088BA424_at_, 0x5)
    GT_MEMBER(u8, low_byte, 0x0);
    GT_MEMBER(u8, high_byte, 0x1);
    GT_MEMBER(u8, high_word, 0x4);
};

GT_STRUCT(Object_088BADB4_1, 0x39) {
    GT_STRUCT_BEGIN(Object_088BADB4_1, 0x39)
    GT_MEMBER(u8, parameters, 0x0);
    GT_MEMBER(u8, f38, 0x38);
};

GT_STRUCT(Object_088BAE08, 0x9c) {
    GT_STRUCT_BEGIN(Object_088BAE08, 0x9c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, angle_offset, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, inverse_step, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, angle_radians, 0x34);
    GT_MEMBER(float, angle_range, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float[3], f7C, 0x7c);
    GT_MEMBER(float[3], value_vector, 0x88);
    GT_MEMBER(u8, f94, 0x94);
    GT_MEMBER(u8, f95, 0x95);
    GT_MEMBER(u8, f96, 0x96);
    GT_MEMBER(u8, f97, 0x97);
    GT_MEMBER(u8, f98, 0x98);
    GT_MEMBER(u8, f99, 0x99);
};

GT_STRUCT(Object_088BAE08_table, 0x21) {
    GT_STRUCT_BEGIN(Object_088BAE08_table, 0x21)
    GT_MEMBER(u8[1], mode_percent, 0x20);
};

GT_STRUCT(Object_088BB15C, 0x80) {
    GT_STRUCT_BEGIN(Object_088BB15C, 0x80)
    GT_MEMBER(float[1], slot_values, 0x7c);
};

GT_STRUCT(Object_088BB15C_record, 0x1319) {
    GT_STRUCT_BEGIN(Object_088BB15C_record, 0x1319)
    GT_MEMBER(u8, slot_index, 0x1318);
};

GT_STRUCT(Object_088BB178_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088BB178_2, 0x4)
    GT_MEMBER(u8, level, 0x2);
    GT_MEMBER(u8, letter_source, 0x3);
};

GT_STRUCT(Object_088BB178_pair, 0x5) {
    GT_STRUCT_BEGIN(Object_088BB178_pair, 0x5)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_088BB4B8_1, 0x2bc) {
    GT_STRUCT_BEGIN(Object_088BB4B8_1, 0x2bc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, flags, 0x9);
    GT_MEMBER(u8, enabled, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(float, range, 0x78);
    GT_MEMBER(float, gain, 0x7c);
    GT_MEMBER(float, alternate_gain, 0x84);
    GT_MEMBER(float, step, 0x88);
    GT_MEMBER(float, weight, 0x98);
    GT_MEMBER(Object_0894161C, grip_curve, 0xb4);
    GT_MEMBER(Object_0894161C, curve, 0xc0);
    GT_MEMBER(Object_0894161C, first_curve, 0xe4);
    GT_MEMBER(Object_0894161C, second_curve, 0xf0);
    GT_MEMBER(Object_0894161C, shared_curve, 0x160);
    GT_MEMBER(float, low_factor, 0x1a0);
    GT_MEMBER(float, high_factor, 0x1a4);
    GT_MEMBER(float, f1A8, 0x1a8);
    GT_MEMBER(float, object_scale, 0x1ac);
    GT_MEMBER(Object_0894161C, f240, 0x240);
    GT_MEMBER(Object_0894161C, f24C, 0x24c);
    GT_MEMBER(float, f258, 0x258);
    GT_MEMBER(Object_0894161C, lap_curve, 0x27c);
    GT_MEMBER(float, f288, 0x288);
    GT_MEMBER(float, f28C, 0x28c);
    GT_MEMBER(Object_0894161C, percent_curve, 0x2b0);
};

GT_STRUCT(Object_088BB57C, 0xac) {
    GT_STRUCT_BEGIN(Object_088BB57C, 0xac)
    GT_MEMBER(u16, state_flags, 0x2);
    GT_MEMBER(float, current_value, 0x4);
    GT_MEMBER(u32, distance, 0x8);
    GT_MEMBER(u16, level_count, 0xc);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, mode, 0xf);
    GT_MEMBER(u8, phase, 0x10);
    GT_MEMBER(u8, index, 0x11);
    GT_MEMBER(u8, action, 0x12);
    GT_MEMBER(u8, kind, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, selected_index, 0x15);
    GT_MEMBER(u16, f16, 0x16);
    GT_MEMBER(float, base_value, 0x18);
    GT_MEMBER(float, target_value, 0x1c);
    GT_MEMBER(float, blend, 0x20);
    GT_MEMBER(float, direction, 0x24);
    GT_MEMBER(float, level, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, approach_target, 0x34);
    GT_MEMBER(s16, timer, 0x38);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u8, f3B, 0x3b);
    GT_MEMBER(float, point_x, 0x3c);
    GT_MEMBER(float, point_y, 0x40);
    GT_MEMBER(float, level_threshold, 0x44);
    GT_MEMBER(u16, behavior_flags, 0x48);
    GT_MEMBER(u8, f4A, 0x4a);
    GT_MEMBER(u8, f4B, 0x4b);
    GT_MEMBER(u8, boost_count, 0x50);
    GT_MEMBER(s8, entry_index, 0x51);
    GT_MEMBER(u8, countdown, 0x52);
    GT_MEMBER(float, current_offset, 0x54);
    GT_MEMBER(float, margin_a, 0x58);
    GT_MEMBER(float, margin_b, 0x5c);
    GT_MEMBER(float, second_level, 0x60);
    GT_MEMBER(u16, random_seed, 0x68);
    GT_MEMBER(u16, second_random_seed, 0x6a);
    GT_MEMBER(u8, counter, 0x6c);
    GT_MEMBER(u8, f6D, 0x6d);
    GT_MEMBER(u8, distance_count, 0x6e);
    GT_MEMBER(u8, f6F, 0x6f);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, amount, 0x78);
    GT_MEMBER(float, turn_back, 0x7c);
    GT_MEMBER(float, aim_x, 0x80);
    GT_MEMBER(float, aim_y, 0x84);
    GT_MEMBER(float, accumulator, 0x90);
    GT_MEMBER(u8, f94, 0x94);
    GT_MEMBER(u8, follow_count, 0x95);
    GT_MEMBER(s8, state_kind, 0x96);
    GT_MEMBER(u8, f97, 0x97);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(s8, fA0, 0xa0);
    GT_MEMBER(s8, fA1, 0xa1);
    GT_MEMBER(u8, entry_count, 0xa2);
    GT_MEMBER(u8, fA3, 0xa3);
    GT_MEMBER(u8, fA4, 0xa4);
    GT_MEMBER(u8, fA5, 0xa5);
    GT_MEMBER(s8, fA6, 0xa6);
    GT_MEMBER(u8, fA7, 0xa7);
    GT_MEMBER(float, curve_value, 0xa8);
};

GT_STRUCT(Object_088BB664, 0x2c) {
    GT_STRUCT_BEGIN(Object_088BB664, 0x2c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, angle, 0x2);
    GT_MEMBER(s8, slot, 0x12);
    GT_MEMBER(float, tilt, 0x18);
    GT_MEMBER(float, bound, 0x20);
    GT_MEMBER(u8, f28, 0x28);
};

GT_STRUCT(Object_088BB664_1, 0x9c) {
    GT_STRUCT_BEGIN(Object_088BB664_1, 0x9c)
    GT_MEMBER(u32, record_scale, 0x0);
    GT_MEMBER(u32, record_factor, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, grip, 0xc);
    GT_MEMBER(float, point_offset, 0x10);
    GT_MEMBER(float, gain, 0x14);
    GT_MEMBER(float, keep_factor, 0x18);
    GT_MEMBER(float, rise_factor, 0x1c);
    GT_MEMBER(float, ramp_scale, 0x20);
    GT_MEMBER(float, lower_clamp, 0x24);
    GT_MEMBER(float, upper_clamp, 0x28);
    GT_MEMBER(float, weight, 0x2c);
    GT_MEMBER(float, target_offset, 0x30);
    GT_MEMBER(float, step_factor, 0x34);
    GT_MEMBER(float, margin, 0x38);
    GT_MEMBER(u32, threshold, 0x3c);
    GT_MEMBER(u32, multiplier, 0x40);
    GT_MEMBER(float, quadratic_coefficient, 0x44);
    GT_MEMBER(float, sqrt_offset, 0x48);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(float, range, 0x50);
    GT_MEMBER(float, travel_gain, 0x54);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(s8, probe_flag, 0x94);
    GT_MEMBER(s8, state_flag, 0x95);
    GT_MEMBER(u8, table_index, 0x96);
    GT_MEMBER(u8, high_flag, 0x97);
    GT_MEMBER(u8, enabled, 0x98);
    GT_MEMBER(u8, level, 0x99);
};

GT_STRUCT(Object_088BBB68_1, 0x28) {
    GT_STRUCT_BEGIN(Object_088BBB68_1, 0x28)
    GT_MEMBER(Ptr<Object_088BBB68_object>, f24, 0x24);
};

GT_STRUCT(Object_088BBB68_object, 0xa6) {
    GT_STRUCT_BEGIN(Object_088BBB68_object, 0xa6)
    GT_MEMBER(u16, flags, 0x2);
    GT_MEMBER(u8, type, 0xa5);
};

GT_STRUCT(Object_088BBBAC_context, 0x8) {
    GT_STRUCT_BEGIN(Object_088BBBAC_context, 0x8)
    GT_MEMBER(Ptr<Object_088BBBAC_context_4>, clock_source, 0x4);
};

GT_STRUCT(Object_088BBBAC_1, 0x28) {
    GT_STRUCT_BEGIN(Object_088BBBAC_1, 0x28)
    GT_MEMBER(Object_088BBBAC_context, context, 0x4);
    GT_MEMBER(Ptr<Object_088BBBAC_entry>, entry, 0x24);
};

GT_STRUCT(Object_088BBBAC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088BBBAC_2, 0x4)
    GT_MEMBER(u32, reached, 0x0);
};

GT_STRUCT(Object_088BBBAC_context_4, 0x6c8) {
    GT_STRUCT_BEGIN(Object_088BBBAC_context_4, 0x6c8)
    GT_MEMBER(float, f6C4, 0x6c4);
};

GT_STRUCT(Object_088BBBAC_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_088BBBAC_entry, 0x20)
    GT_MEMBER(u8, kind, 0x12);
    GT_MEMBER(float, limit, 0x18);
    GT_MEMBER(float, time, 0x1c);
};

GT_STRUCT(Object_088BBC40, 0x28) {
    GT_STRUCT_BEGIN(Object_088BBC40, 0x28)
    GT_MEMBER(Ptr<Object_088984E4>, head, 0x0);
    GT_MEMBER(Object_088BC9A8, links, 0x4);
    GT_MEMBER(Ptr<Object_088BB4B8_1>, f14, 0x14);
    GT_MEMBER(Ptr<Object_088BB664_1>, f18, 0x18);
    GT_MEMBER(Ptr<Object_088BBC40_object>, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_088BBC70_inner>, inner, 0x24);
};

GT_STRUCT(Object_088BBC40_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088BBC40_object, 0x4)
    GT_MEMBER(Ptr<Object_088BBC40_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088BBC40_object_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_088BBC40_object_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088BBC70_answer, 0x0) {
    GT_STRUCT_BEGIN(Object_088BBC70_answer, 0x0)
};

GT_STRUCT(Object_088BBC70_inner, 0x20) {
    GT_STRUCT_BEGIN(Object_088BBC70_inner, 0x20)
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, enabled, 0x13);
    GT_MEMBER(float, limit, 0x1c);
};

GT_STRUCT(Object_088BBCF8_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_088BBCF8_entry, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_088BBE0C_object, 0x18) {
    GT_STRUCT_BEGIN(Object_088BBE0C_object, 0x18)
    GT_MEMBER(float, next_record_value, 0x14);
};

GT_STRUCT(Object_088BBED4, 0x4) {
    GT_STRUCT_BEGIN(Object_088BBED4, 0x4)
    GT_MEMBER(Ptr<Object_088BBED4_0>, method_table, 0x0);
};

GT_STRUCT(Object_088BBED4_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088BBED4_0, 0x40)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088BBED4_source, 0x4) {
    GT_STRUCT_BEGIN(Object_088BBED4_source, 0x4)
    GT_MEMBER(Ptr<Object_088BBED4_source_0>, f0, 0x0);
};

GT_STRUCT(Object_088BBED4_source_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088BBED4_source_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088BC000_result, 0x724) {
    GT_STRUCT_BEGIN(Object_088BC000_result, 0x724)
    GT_MEMBER(s8, mode, 0x3);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(float, x, 0x10);
    GT_MEMBER(float, y, 0x14);
    GT_MEMBER(float, z, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, lateral_x_factor, 0x28);
    GT_MEMBER(float, lateral_y_factor, 0x2c);
    GT_MEMBER(Object_088C12B0_wheel0[4], wheels, 0x70);
    GT_MEMBER(float, step, 0x4f4);
    GT_MEMBER(float, wheel_rate, 0x520);
    GT_MEMBER(float, cap, 0x530);
    GT_MEMBER(u32, base, 0x538);
    GT_MEMBER(s16, position, 0x58e);
    GT_MEMBER(u8, f5F8, 0x5f8);
    GT_MEMBER(u8, f5F9, 0x5f9);
    GT_MEMBER(u8, f69E, 0x69e);
    GT_MEMBER(u32, f6B4, 0x6b4);
    GT_MEMBER(float, speed, 0x6c4);
    GT_MEMBER(float, rig_x, 0x6cc);
    GT_MEMBER(float, rig_z, 0x6d0);
    GT_MEMBER(float, f6D8, 0x6d8);
    GT_MEMBER(float, push_factor, 0x6f8);
    GT_MEMBER(float, f704, 0x704);
    GT_MEMBER(float, f720, 0x720);
};

GT_STRUCT(Object_088BC31C_scale_object, 0x724) {
    GT_STRUCT_BEGIN(Object_088BC31C_scale_object, 0x724)
    GT_MEMBER(s8, category, 0x3);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(float, x_coordinate, 0x10);
    GT_MEMBER(float, z_coordinate, 0x14);
    GT_MEMBER(float, y_coordinate, 0x18);
    GT_MEMBER(Object_088C22C8_record[4], f70, 0x70);
    GT_MEMBER(s8, halve_flag, 0x578);
    GT_MEMBER(float, bias, 0x57c);
    GT_MEMBER(float, scale, 0x580);
    GT_MEMBER(u8, flags, 0x5f8);
    GT_MEMBER(u8, f69E, 0x69e);
    GT_MEMBER(float, base, 0x6ac);
    GT_MEMBER(float, steering_angle, 0x6b0);
    GT_MEMBER(float, f6B4, 0x6b4);
    GT_MEMBER(float, limit, 0x6c4);
    GT_MEMBER(float, second_x, 0x6cc);
    GT_MEMBER(float, second_y, 0x6d0);
    GT_MEMBER(float, second_z, 0x6d4);
    GT_MEMBER(float, vector_z, 0x6f0);
    GT_MEMBER(float, vector_x, 0x6f4);
    GT_MEMBER(float, vector_y, 0x6f8);
    GT_MEMBER(float, angle, 0x704);
    GT_MEMBER(float, f720, 0x720);
};

GT_STRUCT(Object_088BC31C_scale_object_271, 0x118) {
    GT_STRUCT_BEGIN(Object_088BC31C_scale_object_271, 0x118)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_088BC574_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088BC574_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088BC574_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088BC574_2, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088BC574_found, 0x10) {
    GT_STRUCT_BEGIN(Object_088BC574_found, 0x10)
    GT_MEMBER(Ptr<Object_088BC574_record>, record, 0xc);
};

GT_STRUCT(Object_088BC574_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088BC574_record, 0x18)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, y, 0x14);
};

GT_STRUCT(Object_088BCC9C_given, 0x0) {
    GT_STRUCT_BEGIN(Object_088BCC9C_given, 0x0)
};

GT_STRUCT(Object_088BCE94_point, 0xc) {
    GT_STRUCT_BEGIN(Object_088BCE94_point, 0xc)
    GT_MEMBER(u8, level, 0x1);
    GT_MEMBER(u32, x, 0x4);
    GT_MEMBER(u32, y, 0x8);
};

GT_STRUCT(Object_088BD23C, 0x2) {
    GT_STRUCT_BEGIN(Object_088BD23C, 0x2)
    GT_MEMBER(s8, percent_adjustment, 0x1);
};

GT_STRUCT(Object_088BD288, 0x2c) {
    GT_STRUCT_BEGIN(Object_088BD288, 0x2c)
    GT_MEMBER(s8, f12, 0x12);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u8, f28, 0x28);
};

GT_STRUCT(Object_088BD288_entry, 0x170) {
    GT_STRUCT_BEGIN(Object_088BD288_entry, 0x170)
    GT_MEMBER(float, f16C, 0x16c);
};

GT_STRUCT(Object_088BD288_object2, 0x58) {
    GT_STRUCT_BEGIN(Object_088BD288_object2, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_088BD288_owner, 0x230) {
    GT_STRUCT_BEGIN(Object_088BD288_owner, 0x230)
    GT_MEMBER(Object_0894161C, f224, 0x224);
};

GT_STRUCT(Object_088BD288_table, 0xc) {
    GT_STRUCT_BEGIN(Object_088BD288_table, 0xc)
    GT_MEMBER(float[1], f8, 0x8);
};

GT_STRUCT(Object_088BDA50_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088BDA50_3, 0x4)
    GT_MEMBER(Ptr<Object_088BDA50_holder_block>, holder_block, 0x0);
};

GT_STRUCT(Object_088BDA50_holder_block, 0x1364) {
    GT_STRUCT_BEGIN(Object_088BDA50_holder_block, 0x1364)
    GT_MEMBER(float, step, 0x1360);
};

GT_STRUCT(Object_088BDA50_key, 0x18) {
    GT_STRUCT_BEGIN(Object_088BDA50_key, 0x18)
    GT_MEMBER(float, phase_threshold, 0x14);
};

GT_STRUCT(Object_088BE160_entry, 0x3) {
    GT_STRUCT_BEGIN(Object_088BE160_entry, 0x3)
    GT_MEMBER(s8, f2, 0x2);
};

GT_STRUCT(Object_088BE248_r, 0xbc) {
    GT_STRUCT_BEGIN(Object_088BE248_r, 0xbc)
    GT_MEMBER(float, steering_angle, 0xb8);
};

GT_STRUCT(Object_088BE9C4_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_088BE9C4_record, 0x1c)
    GT_MEMBER(s32, needed, 0x18);
};

GT_STRUCT(Object_088BEC3C_holder, 0x2c) {
    GT_STRUCT_BEGIN(Object_088BEC3C_holder, 0x2c)
    GT_MEMBER(Ptr<Object_088BEC3C_inner>, inner, 0x28);
};

GT_STRUCT(Object_088BEC3C_inner, 0x48) {
    GT_STRUCT_BEGIN(Object_088BEC3C_inner, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_088BEC3C_p1, 0x8) {
    GT_STRUCT_BEGIN(Object_088BEC3C_p1, 0x8)
    GT_MEMBER(u32, x, 0x4);
};

GT_STRUCT(Object_088BEC3C_p2, 0xc) {
    GT_STRUCT_BEGIN(Object_088BEC3C_p2, 0xc)
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_088BEC3C_point, 0x18) {
    GT_STRUCT_BEGIN(Object_088BEC3C_point, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088BEC3C_point_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_088BEC3C_point_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088BF1FC_4, 0x8) {
    GT_STRUCT_BEGIN(Object_088BF1FC_4, 0x8)
    GT_MEMBER(float, x_component, 0x0);
    GT_MEMBER(float, y_component, 0x4);
};

GT_STRUCT(Object_088BF82C_candidate, 0x18) {
    GT_STRUCT_BEGIN(Object_088BF82C_candidate, 0x18)
    GT_MEMBER(float, scale, 0x14);
};

GT_STRUCT(Object_088BFA4C_found, 0x10) {
    GT_STRUCT_BEGIN(Object_088BFA4C_found, 0x10)
    GT_MEMBER(Ptr<Object_088BFA4C_inner>, inner, 0xc);
};

GT_STRUCT(Object_088BFA4C_inner, 0x6b8) {
    GT_STRUCT_BEGIN(Object_088BFA4C_inner, 0x6b8)
    GT_MEMBER(float, f6B4, 0x6b4);
};

}  // namespace gt::game
