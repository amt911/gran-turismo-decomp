// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Car, 0x18) {
    GT_STRUCT_BEGIN(Car, 0x18)
    GT_MEMBER(Ptr<World>, world, 0x0);
    GT_MEMBER(Ptr<CarState>, body, 0x4);
    GT_MEMBER(Ptr<CarState>, state, 0x8);
    GT_MEMBER(Ptr<CarRecord>, record, 0xc);
    GT_MEMBER(Ptr<WheelContact>, contacts, 0x10);
    GT_MEMBER(Ptr<Object_0894CFD8_result>, telemetry, 0x14);
};

GT_STRUCT(Object_088A00D0_first, 0xcc) {
    GT_STRUCT_BEGIN(Object_088A00D0_first, 0xcc)
    GT_MEMBER(float, fC8, 0xc8);
};

GT_STRUCT(Object_088A00D0_second, 0xcc) {
    GT_STRUCT_BEGIN(Object_088A00D0_second, 0xcc)
    GT_MEMBER(float, fC8, 0xc8);
};

GT_STRUCT(Object_088A0114_first, 0x4ec) {
    GT_STRUCT_BEGIN(Object_088A0114_first, 0x4ec)
    GT_MEMBER(float, f4E8, 0x4e8);
};

GT_STRUCT(Object_088A0114_second, 0x4ec) {
    GT_STRUCT_BEGIN(Object_088A0114_second, 0x4ec)
    GT_MEMBER(float, f4E8, 0x4e8);
};

GT_STRUCT(Object_088A0148_track_a, 0x14) {
    GT_STRUCT_BEGIN(Object_088A0148_track_a, 0x14)
    GT_MEMBER(float, x, 0x8);
    GT_MEMBER(float, y, 0xc);
    GT_MEMBER(float, z, 0x10);
};

GT_STRUCT(Object_088A0148_track_b, 0x14) {
    GT_STRUCT_BEGIN(Object_088A0148_track_b, 0x14)
    GT_MEMBER(float, x, 0x8);
    GT_MEMBER(float, y, 0xc);
    GT_MEMBER(float, z, 0x10);
};

GT_STRUCT(Object_088A01F0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_088A01F0_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088A01F0_record, 0xf0) {
    GT_STRUCT_BEGIN(Object_088A01F0_record, 0xf0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
};

GT_STRUCT(Object_088A0404_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088A0404_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A0404_source, 0x10) {
    GT_STRUCT_BEGIN(Object_088A0404_source, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A045C_key_a, 0x20) {
    GT_STRUCT_BEGIN(Object_088A045C_key_a, 0x20)
    GT_MEMBER(u32[4], f0, 0x0);
    GT_MEMBER(float[3], f10, 0x10);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_088A045C_entry_a, 0x28) {
    GT_STRUCT_BEGIN(Object_088A045C_entry_a, 0x28)
    GT_MEMBER(Object_088A045C_key_a, key, 0x8);
};

GT_STRUCT(Object_088A045C_key_b, 0x20) {
    GT_STRUCT_BEGIN(Object_088A045C_key_b, 0x20)
    GT_MEMBER(u32[4], f0, 0x0);
    GT_MEMBER(float[3], f10, 0x10);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_088A045C_entry_b, 0x28) {
    GT_STRUCT_BEGIN(Object_088A045C_entry_b, 0x28)
    GT_MEMBER(Object_088A045C_key_b, key, 0x8);
};

GT_STRUCT(Object_088A05D4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088A05D4_1, 0x10)
    GT_MEMBER(u32, quaternion_x, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, quaternion_z, 0x8);
    GT_MEMBER(u32, quaternion_w, 0xc);
};

GT_STRUCT(Object_088A09DC_1, 0xac8) {
    GT_STRUCT_BEGIN(Object_088A09DC_1, 0xac8)
    GT_MEMBER(Vector4, quaternion, 0x0);
    GT_MEMBER(u32[4], vector, 0x34);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, low_word, 0x50);
    GT_MEMBER(u32, high_word, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, view_z, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(float, fAC, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(Object_088A0404_source, source, 0xa78);
    GT_MEMBER(u32, packed_flags, 0xab8);
    GT_MEMBER(u32, fABC, 0xabc);
    GT_MEMBER(u32, fAC0, 0xac0);
    GT_MEMBER(s8, fAC4, 0xac4);
};

GT_STRUCT(Object_088A0EB4, 0x7c) {
    GT_STRUCT_BEGIN(Object_088A0EB4, 0x7c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088A10B4>, heap, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u8, alternate_block_active, 0x78);
};

GT_STRUCT(Object_088A1004, 0x7c) {
    GT_STRUCT_BEGIN(Object_088A1004, 0x7c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f78, 0x78);
};

GT_STRUCT(Object_088A10B4, 0x11c) {
    GT_STRUCT_BEGIN(Object_088A10B4, 0x11c)
    GT_MEMBER(Ptr<Object_088A0EB4>, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x4);
};

GT_STRUCT(Object_088A1128, 0x40) {
    GT_STRUCT_BEGIN(Object_088A1128, 0x40)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, count, 0x38);
    GT_MEMBER(Ptr<Object_088A2198_2>, owner, 0x3c);
};

GT_STRUCT(Object_088A11F8, 0x10) {
    GT_STRUCT_BEGIN(Object_088A11F8, 0x10)
    GT_MEMBER(Ptr<Object_089590A4_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088A0EB4>, records, 0x4);
    GT_MEMBER(Ptr<Object_088A10B4>, table, 0x8);
    GT_MEMBER(Ptr<s8>, links, 0xc);
};

GT_STRUCT(Object_088A3710, 0x430) {
    GT_STRUCT_BEGIN(Object_088A3710, 0x430)
    GT_MEMBER(Ptr<Object_088A26E0_table>, table, 0x0);
    GT_MEMBER(Object_0881AFA0_1, car_parameters, 0x8);
};

GT_STRUCT(Object_088A1324_array, 0x430) {
    GT_STRUCT_BEGIN(Object_088A1324_array, 0x430)
    GT_MEMBER(Object_088A3710[1], car_slots, 0x0);
};

GT_STRUCT(Object_088A13F4, 0x24) {
    GT_STRUCT_BEGIN(Object_088A13F4, 0x24)
    GT_MEMBER(Ptr<u32>, f20, 0x20);
};

GT_STRUCT(Object_088A1444_2, 0x34) {
    GT_STRUCT_BEGIN(Object_088A1444_2, 0x34)
    GT_MEMBER(u32, base, 0x8);
    GT_MEMBER(Ptr<s16>, ids, 0x10);
    GT_MEMBER(u32, before, 0x24);
    GT_MEMBER(u32, user, 0x28);
    GT_MEMBER(u32, hook, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088A155C_2, 0x18) {
    GT_STRUCT_BEGIN(Object_088A155C_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088A15B0_2, 0x44) {
    GT_STRUCT_BEGIN(Object_088A15B0_2, 0x44)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Object_089592BC_3, f3C, 0x3c);
    GT_MEMBER(Object_089592BC_4, f40, 0x40);
};

GT_STRUCT(Object_088A16C0_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_088A16C0_entry, 0x10)
    GT_MEMBER(Ptr<Object_088A16C0_entry_0>, vtable, 0x0);
};

GT_STRUCT(Object_088A16C0_entry_0, 0x80) {
    GT_STRUCT_BEGIN(Object_088A16C0_entry_0, 0x80)
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_088A1854_element, 0x4) {
    GT_STRUCT_BEGIN(Object_088A1854_element, 0x4)
    GT_MEMBER(Ptr<Object_088A1854_element_0>, f0, 0x0);
};

GT_STRUCT(Object_088A1854_element_0, 0x34) {
    GT_STRUCT_BEGIN(Object_088A1854_element_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088A1A3C, 0x50) {
    GT_STRUCT_BEGIN(Object_088A1A3C, 0x50)
    GT_MEMBER(Ptr<Object_088A1A3C_records>, records, 0x8);
    GT_MEMBER(Ptr<s16>, indices, 0x10);
    GT_MEMBER(Ptr<Object_088A6068_1>, entry_parameters, 0x4c);
};

GT_STRUCT(Object_088A1A3C_records, 0x430) {
    GT_STRUCT_BEGIN(Object_088A1A3C_records, 0x430)
    GT_MEMBER(Object_0881AFA0_1, f8, 0x8);
};

GT_STRUCT(Object_088A1CB8_2, 0x3) {
    GT_STRUCT_BEGIN(Object_088A1CB8_2, 0x3)
    GT_MEMBER(s8, first_tyre_code, 0x1);
    GT_MEMBER(s8, second_tyre_code, 0x2);
};

GT_STRUCT(Object_088A1D84_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088A1D84_3, 0x8)
    GT_MEMBER(float, heading, 0x4);
};

GT_STRUCT(Object_088A1D84_6, 0x24) {
    GT_STRUCT_BEGIN(Object_088A1D84_6, 0x24)
    GT_MEMBER(Object_088970D4, f20, 0x20);
};

GT_STRUCT(Object_088A2198_2, 0x7c) {
    GT_STRUCT_BEGIN(Object_088A2198_2, 0x7c)
    GT_MEMBER(Ptr<Object_088A1128>, f4, 0x4);
};

GT_STRUCT(Object_088A220C, 0x58) {
    GT_STRUCT_BEGIN(Object_088A220C, 0x58)
    GT_MEMBER(Ptr<World>, world, 0x54);
};

GT_STRUCT(Object_088A220C_2, 0x1cc) {
    GT_STRUCT_BEGIN(Object_088A220C_2, 0x1cc)
    GT_MEMBER(Object_088D176C_address_store, tail_first, 0x1c0);
    GT_MEMBER(Object_088D176C_address_store, f1C4, 0x1c4);
    GT_MEMBER(Object_088D176C_address_store, tail_third, 0x1c8);
};

GT_STRUCT(Object_088A2240, 0x58) {
    GT_STRUCT_BEGIN(Object_088A2240, 0x58)
    GT_MEMBER(Ptr<World>, world, 0x54);
};

GT_STRUCT(Object_088A2544, 0x10) {
    GT_STRUCT_BEGIN(Object_088A2544, 0x10)
    GT_MEMBER(Ptr<Object_088A2544_4>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A2544_4, 0x0) {
    GT_STRUCT_BEGIN(Object_088A2544_4, 0x0)
};

GT_STRUCT(Object_088A25A8_3, 0x24) {
    GT_STRUCT_BEGIN(Object_088A25A8_3, 0x24)
    GT_MEMBER(Object_088970D4, f20, 0x20);
};

GT_STRUCT(Object_088A26E0_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088A26E0_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0881AFA0_1>, f4, 0x4);
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_088A26E0_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_088A26E0_table, 0xd0)
    GT_MEMBER(u32, method, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_088A2934, 0x7c) {
    GT_STRUCT_BEGIN(Object_088A2934, 0x7c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, f78, 0x78);
};

GT_STRUCT(Object_088A2A64_1, 0x34) {
    GT_STRUCT_BEGIN(Object_088A2A64_1, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088A2B1C_block, 0x80) {
    GT_STRUCT_BEGIN(Object_088A2B1C_block, 0x80)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_088A0EB4, items, 0x4);
};

GT_STRUCT(Object_088A2BF8_block, 0x80) {
    GT_STRUCT_BEGIN(Object_088A2BF8_block, 0x80)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_088A0EB4, items, 0x4);
};

GT_STRUCT(Object_088A2CD4_header, 0x440) {
    GT_STRUCT_BEGIN(Object_088A2CD4_header, 0x440)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_088A1324_array, f10, 0x10);
};

GT_STRUCT(Object_088A3710_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088A3710_1, 0x14)
    GT_MEMBER(s8, count, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<u8>, fC, 0xc);
    GT_MEMBER(Ptr<u8>, f10, 0x10);
};

GT_STRUCT(Object_088A2CD4_header_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_088A2CD4_header_v2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_088A3710_1, f4, 0x4);
};

GT_STRUCT(Object_088A2FA4, 0x10) {
    GT_STRUCT_BEGIN(Object_088A2FA4, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, head, 0x4);
    GT_MEMBER(u32, member, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A3070_table, 0x4) {
    GT_STRUCT_BEGIN(Object_088A3070_table, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_088A322C, 0x64) {
    GT_STRUCT_BEGIN(Object_088A322C, 0x64)
    GT_MEMBER(Ptr<Object_088A322C_array>, f8, 0x8);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
    GT_MEMBER(Ptr<u32>, f44, 0x44);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(Ptr<u32>, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_088A322C_array_v2>, f60, 0x60);
};

GT_STRUCT(Object_088A322C_array, 0x430) {
    GT_STRUCT_BEGIN(Object_088A322C_array, 0x430)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A322C_array_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_088A322C_array_v2, 0x14)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_088A322C_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_088A322C_vtable, 0x4)
    GT_MEMBER(u32, function, 0x0);
};

GT_STRUCT(Object_088A35C8_member_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088A35C8_member_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088A35C8_member>, member, 0x4);
};

GT_STRUCT(Object_088A35C8, 0x60) {
    GT_STRUCT_BEGIN(Object_088A35C8, 0x60)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x4);
    GT_MEMBER(Object_088A35C8_member_slot, member_slot, 0x58);
};

GT_STRUCT(Object_088A35C8_member, 0x4) {
    GT_STRUCT_BEGIN(Object_088A35C8_member, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_088A3654, 0xc88) {
    GT_STRUCT_BEGIN(Object_088A3654, 0xc88)
    GT_MEMBER(u32[2], method_table, 0x0);
    GT_MEMBER(Object_0881AFA0_1, car_parameter, 0x8);
    GT_MEMBER(u32, secondary_method_table, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(Ptr<Car>, car, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Object_08899D84, sub_object, 0x20);
};

GT_STRUCT(Object_088A36C0, 0x1e8) {
    GT_STRUCT_BEGIN(Object_088A36C0, 0x1e8)
    GT_MEMBER(Ptr<Object_088AB4A4>, pair_object, 0x1e4);
};

GT_STRUCT(Object_088A36C0_1, 0x1e8) {
    GT_STRUCT_BEGIN(Object_088A36C0_1, 0x1e8)
    GT_MEMBER(Ptr<Object_088AB4A4_1>, pair_object, 0x1e4);
};

GT_STRUCT(Object_088A37B0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088A37B0_2, 0x10)
    GT_MEMBER(Ptr<Object_088737EC_result>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, middle, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A37B0_4, 0x10) {
    GT_STRUCT_BEGIN(Object_088A37B0_4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, middle, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A386C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088A386C_1, 0x4)
    GT_MEMBER(Ptr<Object_08AFD994_1>, list, 0x0);
};

GT_STRUCT(Object_088A3988_handler, 0x4) {
    GT_STRUCT_BEGIN(Object_088A3988_handler, 0x4)
    GT_MEMBER(Ptr<Object_088A3988_handler_0>, method_table, 0x0);
};

GT_STRUCT(Object_088A3988_handler_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088A3988_handler_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088A3988_vtable, 0xe4) {
    GT_STRUCT_BEGIN(Object_088A3988_vtable, 0xe4)
    GT_MEMBER(u32, method, 0x30);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_088A3B84, 0x40) {
    GT_STRUCT_BEGIN(Object_088A3B84, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088A3B8C, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A3B8C, 0x1c)
    GT_MEMBER(Ptr<Car>, car, 0x18);
};

GT_STRUCT(Object_088A3BD0, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A3BD0, 0x1c)
    GT_MEMBER(Ptr<Car>, car, 0x18);
};

GT_STRUCT(Object_088A3BD0_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088A3BD0_1, 0x30)
    GT_MEMBER(float, head, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, input_value, 0x20);
    GT_MEMBER(float, progress_value, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_088A3BD0_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_088A3BD0_2, 0x2c)
    GT_MEMBER(u32[10], f0, 0x0);
    GT_MEMBER(u32, head, 0x28);
};

GT_STRUCT(Object_088A3D88, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A3D88, 0x1c)
    GT_MEMBER(Ptr<Object_0893AD80>, f18, 0x18);
};

GT_STRUCT(Object_088A3DB8_result, 0x135c) {
    GT_STRUCT_BEGIN(Object_088A3DB8_result, 0x135c)
    GT_MEMBER(float, f1358, 0x1358);
};

GT_STRUCT(Object_088A3E48_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_088A3E48_entry, 0x30)
    GT_MEMBER(u8, flags, 0x2f);
};

GT_STRUCT(Object_088A3E80_object, 0x30) {
    GT_STRUCT_BEGIN(Object_088A3E80_object, 0x30)
    GT_MEMBER(s8, flags, 0x2f);
};

GT_STRUCT(Object_088A3EB8_given, 0x10d) {
    GT_STRUCT_BEGIN(Object_088A3EB8_given, 0x10d)
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_088A3EF0_result, 0xc0) {
    GT_STRUCT_BEGIN(Object_088A3EF0_result, 0xc0)
    GT_MEMBER(float, y, 0xbc);
};

GT_STRUCT(Object_088A3F10_given, 0x28) {
    GT_STRUCT_BEGIN(Object_088A3F10_given, 0x28)
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_088A3F40_given, 0x40) {
    GT_STRUCT_BEGIN(Object_088A3F40_given, 0x40)
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_088A3F90, 0x314) {
    GT_STRUCT_BEGIN(Object_088A3F90, 0x314)
    GT_MEMBER(u32, f310, 0x310);
};

GT_STRUCT(Object_088A3FD0_result, 0x10) {
    GT_STRUCT_BEGIN(Object_088A3FD0_result, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A3FD8_result, 0x10) {
    GT_STRUCT_BEGIN(Object_088A3FD8_result, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A4068_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088A4068_1, 0x4)
    GT_MEMBER(Ptr<Object_088A5F60_from>, f0, 0x0);
};

GT_STRUCT(Object_088A40B0, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A40B0, 0x1c)
    GT_MEMBER(Ptr<Car>, car, 0x18);
};

GT_STRUCT(Object_088A41CC, 0x10) {
    GT_STRUCT_BEGIN(Object_088A41CC, 0x10)
    GT_MEMBER(Object_0881AFA0_1, car_code, 0x8);
};

GT_STRUCT(Object_088A41E8, 0x300) {
    GT_STRUCT_BEGIN(Object_088A41E8, 0x300)
    GT_MEMBER(u32, color, 0x2fc);
};

GT_STRUCT(Object_088A41F4, 0x300) {
    GT_STRUCT_BEGIN(Object_088A41F4, 0x300)
    GT_MEMBER(u32, f2FC, 0x2fc);
};

GT_STRUCT(Object_088A4218, 0x2fc) {
    GT_STRUCT_BEGIN(Object_088A4218, 0x2fc)
    GT_MEMBER(Ptr<Object_088A4218_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088A4218_1E4>, member_data, 0x1e4);
    GT_MEMBER(u8, enabled_flag, 0x2f8);
};

GT_STRUCT(Object_088A4218_0, 0x68) {
    GT_STRUCT_BEGIN(Object_088A4218_0, 0x68)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_088A4218_1E4, 0x440) {
    GT_STRUCT_BEGIN(Object_088A4218_1E4, 0x440)
    GT_MEMBER(Vector3, f40C, 0x40c);
    GT_MEMBER(float, f418, 0x418);
    GT_MEMBER(u8, f43F, 0x43f);
};

GT_STRUCT(Object_088A42BC_1, 0x40) {
    GT_STRUCT_BEGIN(Object_088A42BC_1, 0x40)
    GT_MEMBER(u32[16], matrix, 0x0);
};

GT_STRUCT(Object_088A444C, 0xc) {
    GT_STRUCT_BEGIN(Object_088A444C, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, z, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088A444C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A444C_1, 0x1c)
    GT_MEMBER(Ptr<Car>, owner, 0x18);
};

GT_STRUCT(Object_088A4570_1, 0x1e8) {
    GT_STRUCT_BEGIN(Object_088A4570_1, 0x1e8)
    GT_MEMBER(u32, f1E4, 0x1e4);
};

GT_STRUCT(Object_088A4684_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A4684_1, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088AA698, 0x4) {
    GT_STRUCT_BEGIN(Object_088AA698, 0x4)
    GT_MEMBER(Ptr<Object_0889C2C0_2>, owner, 0x0);
};

GT_STRUCT(Object_088A4710_1, 0x274) {
    GT_STRUCT_BEGIN(Object_088A4710_1, 0x274)
    GT_MEMBER(Object_088AA698, f270, 0x270);
};

GT_STRUCT(Object_088A4710_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_088A4710_entry, 0x20)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, yaw, 0xc);
    GT_MEMBER(float, pitch, 0x10);
    GT_MEMBER(float, roll, 0x14);
    GT_MEMBER(Ptr<Car>, car, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088A4710_member, 0x48) {
    GT_STRUCT_BEGIN(Object_088A4710_member, 0x48)
    GT_MEMBER(Ptr<Object_088A4710_entry>, f44, 0x44);
};

GT_STRUCT(Object_088A4830_path, 0x48) {
    GT_STRUCT_BEGIN(Object_088A4830_path, 0x48)
    GT_MEMBER(u32, point_count, 0x40);
    GT_MEMBER(Ptr<Vector3>, points, 0x44);
};

GT_STRUCT(Object_088A48C8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088A48C8_object, 0x4)
    GT_MEMBER(Ptr<Object_088A48C8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088A48C8_object_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088A48C8_object_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A48C8_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_088A48C8_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_088A48C8_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_088A48C8_object_v2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088A48C8_object_v2_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A48C8_owned, 0x4) {
    GT_STRUCT_BEGIN(Object_088A48C8_owned, 0x4)
    GT_MEMBER(Ptr<Object_088A48C8_owned_0>, f0, 0x0);
};

GT_STRUCT(Object_088A48C8_owned_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088A48C8_owned_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A4A9C_element, 0x18) {
    GT_STRUCT_BEGIN(Object_088A4A9C_element, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8[1], fC, 0xc);
};

GT_STRUCT(Object_088A4D18_t0, 0xc) {
    GT_STRUCT_BEGIN(Object_088A4D18_t0, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088A4D18_t1, 0xc) {
    GT_STRUCT_BEGIN(Object_088A4D18_t1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088A4D18_v0, 0x10) {
    GT_STRUCT_BEGIN(Object_088A4D18_v0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A4D18_v1, 0xc) {
    GT_STRUCT_BEGIN(Object_088A4D18_v1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08899D84>, f8, 0x8);
};

GT_STRUCT(Object_088A7C14_4, 0xc) {
    GT_STRUCT_BEGIN(Object_088A7C14_4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s16, f8, 0x8);
};

GT_STRUCT(Object_088A7C14_10, 0xc) {
    GT_STRUCT_BEGIN(Object_088A7C14_10, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A7C14_2C, 0xc) {
    GT_STRUCT_BEGIN(Object_088A7C14_2C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088A7C14, 0x38) {
    GT_STRUCT_BEGIN(Object_088A7C14, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_088A7C14_4[1], bodies, 0x4);
    GT_MEMBER(Object_088A7C14_10[2], f10, 0x10);
    GT_MEMBER(Object_088A7C14_2C[1], f2C, 0x2c);
};

GT_STRUCT(Object_088A4F94, 0x350) {
    GT_STRUCT_BEGIN(Object_088A4F94, 0x350)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0881AFA0_1, info_and_object, 0x8);
    GT_MEMBER(u32, secondary_method_table, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Object_0886FA90, base, 0x20);
    GT_MEMBER(u32, f270, 0x270);
    GT_MEMBER(Ptr<Object_088A4F94_owned>, owned_object, 0x274);
    GT_MEMBER(Object_088A7C14, member, 0x318);
};

GT_STRUCT(Object_088A4F94_owned, 0x4) {
    GT_STRUCT_BEGIN(Object_088A4F94_owned, 0x4)
    GT_MEMBER(Ptr<Object_088A4F94_owned_0>, f0, 0x0);
};

GT_STRUCT(Object_088A4F94_owned_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088A4F94_owned_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A532C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A532C, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_088A5450, 0x4d4) {
    GT_STRUCT_BEGIN(Object_088A5450, 0x4d4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_088A6C80_to, level_records, 0x4);
    GT_MEMBER(u16, f4B8, 0x4b8);
    GT_MEMBER(u16, f4BA, 0x4ba);
    GT_MEMBER(u16, f4BC, 0x4bc);
    GT_MEMBER(u16, f4BE, 0x4be);
    GT_MEMBER(Ptr<Object_0892C4B8_1>, level_record, 0x4c0);
    GT_MEMBER(u8, f4CC, 0x4cc);
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_088A5450_1, 0x4d4) {
    GT_STRUCT_BEGIN(Object_088A5450_1, 0x4d4)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8[4], f8, 0x8);
    GT_MEMBER(u32[8], fC, 0xc);
    GT_MEMBER(u8[4], f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u16, f4B8, 0x4b8);
    GT_MEMBER(u16, f4BA, 0x4ba);
    GT_MEMBER(u16, f4BC, 0x4bc);
    GT_MEMBER(u16, f4BE, 0x4be);
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_088A5748_table, 0x8) {
    GT_STRUCT_BEGIN(Object_088A5748_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_088A5804, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5804, 0x4)
    GT_MEMBER(Ptr<Object_088A5804_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5804_0, 0x4c0) {
    GT_STRUCT_BEGIN(Object_088A5804_0, 0x4c0)
    GT_MEMBER(u16, f4BE, 0x4be);
};

GT_STRUCT(Object_088A5928_0, 0x4d4) {
    GT_STRUCT_BEGIN(Object_088A5928_0, 0x4d4)
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_088A5944, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5944, 0x4)
    GT_MEMBER(u32, team_id, 0x0);
};

GT_STRUCT(Object_088A5950, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5950, 0x4)
    GT_MEMBER(Ptr<Object_088A5950_result>, f0, 0x0);
};

GT_STRUCT(Object_088A5950_result, 0x2e) {
    GT_STRUCT_BEGIN(Object_088A5950_result, 0x2e)
    GT_MEMBER(u8, team_id, 0x2d);
};

GT_STRUCT(Object_088A5990, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5990, 0x4)
    GT_MEMBER(Ptr<Object_088A5990_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5990_0, 0x4d4) {
    GT_STRUCT_BEGIN(Object_088A5990_0, 0x4d4)
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_088A5A6C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5A6C, 0x4)
    GT_MEMBER(Ptr<Object_088A5A6C_root>, root, 0x0);
};

GT_STRUCT(Object_088A5A6C_float_block, 0x1b3c) {
    GT_STRUCT_BEGIN(Object_088A5A6C_float_block, 0x1b3c)
    GT_MEMBER(float, torque, 0x1b34);
    GT_MEMBER(u16, f1B3A, 0x1b3a);
};

GT_STRUCT(Object_088A5A6C_root, 0x4cc) {
    GT_STRUCT_BEGIN(Object_088A5A6C_root, 0x4cc)
    GT_MEMBER(Ptr<Object_088A5A6C_float_block>, float_block, 0x4c8);
};

GT_STRUCT(Object_088A5A90, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5A90, 0x4)
    GT_MEMBER(Ptr<Object_088A5A90_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5A90_0, 0x4cc) {
    GT_STRUCT_BEGIN(Object_088A5A90_0, 0x4cc)
    GT_MEMBER(Ptr<Object_088A5A90_inner>, f4C8, 0x4c8);
};

GT_STRUCT(Object_088A5A90_inner, 0x1a72) {
    GT_STRUCT_BEGIN(Object_088A5A90_inner, 0x1a72)
    GT_MEMBER(s16, weight, 0x1a70);
};

GT_STRUCT(Object_088A5AF4, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5AF4, 0x4)
    GT_MEMBER(Ptr<Object_088A5AF4_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5AF4_0, 0x4cc) {
    GT_STRUCT_BEGIN(Object_088A5AF4_0, 0x4cc)
    GT_MEMBER(Ptr<Object_088A5AF4_base>, f4C8, 0x4c8);
};

GT_STRUCT(Object_088A5AF4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088A5AF4_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A5AF4_source, 0x10) {
    GT_STRUCT_BEGIN(Object_088A5AF4_source, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A5AF4_base, 0x1b40) {
    GT_STRUCT_BEGIN(Object_088A5AF4_base, 0x1b40)
    GT_MEMBER(Object_088A5AF4_source, engine_curve, 0x1b30);
};

GT_STRUCT(Object_088A5B3C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5B3C, 0x4)
    GT_MEMBER(Ptr<Object_088A5B3C_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5B3C_0, 0x4cc) {
    GT_STRUCT_BEGIN(Object_088A5B3C_0, 0x4cc)
    GT_MEMBER(Ptr<Object_088A5B3C_0_4C8>, f4C8, 0x4c8);
};

GT_STRUCT(Object_088A5B3C_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_088A5B3C_table, 0x5c)
    GT_MEMBER(s32, count, 0x0);
    GT_MEMBER(u16[10], f6, 0x6);
    GT_MEMBER(u16[11], gear_ratios, 0x1a);
    GT_MEMBER(float[10], f30, 0x30);
    GT_MEMBER(float[1], f58, 0x58);
};

GT_STRUCT(Object_088A5B3C_0_4C8, 0x1c8c) {
    GT_STRUCT_BEGIN(Object_088A5B3C_0_4C8, 0x1c8c)
    GT_MEMBER(Object_088A5B3C_table, f1C30, 0x1c30);
};

GT_STRUCT(Object_088A5B3C_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088A5B3C_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088A5B3C_1_10, 0x10) {
    GT_STRUCT_BEGIN(Object_088A5B3C_1_10, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_088A5B3C_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088A5B3C_1, 0x20)
    GT_MEMBER(Object_088A5B3C_1_0[1], f0, 0x0);
    GT_MEMBER(Object_088A5B3C_1_10[1], f10, 0x10);
};

GT_STRUCT(Object_088A5C18, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5C18, 0x4)
    GT_MEMBER(Ptr<Object_088A5C18_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5C18_0, 0x4cc) {
    GT_STRUCT_BEGIN(Object_088A5C18_0, 0x4cc)
    GT_MEMBER(Ptr<Object_088A5C18_0_4C8>, f4C8, 0x4c8);
};

GT_STRUCT(Object_088A5C18_data, 0x58) {
    GT_STRUCT_BEGIN(Object_088A5C18_data, 0x58)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16[10], f4, 0x4);
    GT_MEMBER(u16[30], f18, 0x18);
    GT_MEMBER(float[1], speed, 0x54);
};

GT_STRUCT(Object_088A5C18_0_4C8, 0x1c88) {
    GT_STRUCT_BEGIN(Object_088A5C18_0_4C8, 0x1c88)
    GT_MEMBER(Object_088A5C18_data, f1C30, 0x1c30);
};

GT_STRUCT(Object_088A5C18_1, 0x4c) {
    GT_STRUCT_BEGIN(Object_088A5C18_1, 0x4c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16[12], f4, 0x4);
    GT_MEMBER(u16[12], f1C, 0x1c);
    GT_MEMBER(u16[12], f34, 0x34);
};

GT_STRUCT(Object_088A5CC0, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5CC0, 0x4)
    GT_MEMBER(Ptr<Object_088A5CC0_holder>, holder, 0x0);
};

GT_STRUCT(Object_088A5CC0_holder, 0x4cc) {
    GT_STRUCT_BEGIN(Object_088A5CC0_holder, 0x4cc)
    GT_MEMBER(Ptr<Object_088A5CC0_holder_4C8>, f4C8, 0x4c8);
};

GT_STRUCT(Object_088A5CC0_holder_4C8, 0x1b30) {
    GT_STRUCT_BEGIN(Object_088A5CC0_holder_4C8, 0x1b30)
    GT_MEMBER(CarRecord, f690, 0x690);
};

GT_STRUCT(Object_088A5CD8, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5CD8, 0x4)
    GT_MEMBER(Ptr<Object_088A5CD8_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5CD8_0, 0x4c8) {
    GT_STRUCT_BEGIN(Object_088A5CD8_0, 0x4c8)
    GT_MEMBER(u32, f4C4, 0x4c4);
};

GT_STRUCT(Object_088A5D0C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5D0C, 0x4)
    GT_MEMBER(Ptr<Object_088A5D0C_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5D0C_0, 0x4c8) {
    GT_STRUCT_BEGIN(Object_088A5D0C_0, 0x4c8)
    GT_MEMBER(u32, f4C4, 0x4c4);
};

GT_STRUCT(Object_088A5D18, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5D18, 0x4)
    GT_MEMBER(Ptr<Object_088A5D18_0>, f0, 0x0);
};

GT_STRUCT(Object_088A5D18_0, 0x4c8) {
    GT_STRUCT_BEGIN(Object_088A5D18_0, 0x4c8)
    GT_MEMBER(u32, f4C4, 0x4c4);
};

GT_STRUCT(Object_088A5D24, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5D24, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A5D30, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5D30, 0x4)
    GT_MEMBER(Ptr<Object_088A5D30_result>, f0, 0x0);
};

GT_STRUCT(Object_088A5D30_result, 0x9) {
    GT_STRUCT_BEGIN(Object_088A5D30_result, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_088A5D3C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5D3C, 0x4)
    GT_MEMBER(Ptr<Object_088A5D3C_result>, f0, 0x0);
};

GT_STRUCT(Object_088A5D3C_result, 0x4ba) {
    GT_STRUCT_BEGIN(Object_088A5D3C_result, 0x4ba)
    GT_MEMBER(u16, obtain_id, 0x4b8);
};

GT_STRUCT(Object_088A5DB8, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5DB8, 0x4)
    GT_MEMBER(Ptr<Object_088A5450>, record, 0x0);
};

GT_STRUCT(Object_088A5E54, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5E54, 0x4)
    GT_MEMBER(Ptr<Object_088A5450>, record, 0x0);
};

GT_STRUCT(Object_088A5F60_from, 0x34) {
    GT_STRUCT_BEGIN(Object_088A5F60_from, 0x34)
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
    GT_MEMBER(u8, f2E, 0x2e);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088A6028, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6028, 0x4)
    GT_MEMBER(Ptr<Object_088A6028_holder>, holder, 0x0);
};

GT_STRUCT(Object_088A6028_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088A6028_record, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A6028_holder, 0x180) {
    GT_STRUCT_BEGIN(Object_088A6028_holder, 0x180)
    GT_MEMBER(s8, record_index, 0x8);
    GT_MEMBER(Object_088A6028_record, f30, 0x30);
};

GT_STRUCT(Object_088A6068_1, 0x690) {
    GT_STRUCT_BEGIN(Object_088A6068_1, 0x690)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, level, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u16, f16, 0x16);
    GT_MEMBER(u16, f18, 0x18);
    GT_MEMBER(u16, f1A, 0x1a);
    GT_MEMBER(u16, f1C, 0x1c);
    GT_MEMBER(u16, f1E, 0x1e);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8, f26, 0x26);
    GT_MEMBER(u8, f27, 0x27);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
    GT_MEMBER(u8, f2B, 0x2b);
    GT_MEMBER(u16, f34, 0x34);
    GT_MEMBER(u16, f36, 0x36);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(u16, f3A, 0x3a);
    GT_MEMBER(u16, f40, 0x40);
    GT_MEMBER(u8, f42, 0x42);
    GT_MEMBER(u8, f43, 0x43);
    GT_MEMBER(u8, f44, 0x44);
    GT_MEMBER(u8[5], f4C, 0x4c);
    GT_MEMBER(u8, f5A, 0x5a);
    GT_MEMBER(u8, f5B, 0x5b);
    GT_MEMBER(u8, f5C, 0x5c);
    GT_MEMBER(u8, f5E, 0x5e);
    GT_MEMBER(u8, f60, 0x60);
    GT_MEMBER(u8, f62, 0x62);
    GT_MEMBER(u8, f65, 0x65);
    GT_MEMBER(u16, f66, 0x66);
    GT_MEMBER(u16, f68, 0x68);
    GT_MEMBER(u16, f6A, 0x6a);
    GT_MEMBER(u8, f72, 0x72);
    GT_MEMBER(u8, f73, 0x73);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f76, 0x76);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f7A, 0x7a);
    GT_MEMBER(u8, f7D, 0x7d);
    GT_MEMBER(u16, f7E, 0x7e);
    GT_MEMBER(u16, f80, 0x80);
    GT_MEMBER(u16, f82, 0x82);
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(u8, f89, 0x89);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u8, f8D, 0x8d);
    GT_MEMBER(u8, f8E, 0x8e);
    GT_MEMBER(u8, f8F, 0x8f);
    GT_MEMBER(u8, f90, 0x90);
    GT_MEMBER(u8, f91, 0x91);
    GT_MEMBER(u8, f92, 0x92);
    GT_MEMBER(u8, f93, 0x93);
    GT_MEMBER(u8, f94, 0x94);
    GT_MEMBER(u8, f95, 0x95);
    GT_MEMBER(u8[4], f96, 0x96);
    GT_MEMBER(u16, f9A, 0x9a);
    GT_MEMBER(u16, f9C, 0x9c);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u16, handling_a, 0xb8);
    GT_MEMBER(u16, handling_b, 0xba);
    GT_MEMBER(u8, bonus_a, 0xbd);
    GT_MEMBER(u8, bonus_b, 0xbe);
    GT_MEMBER(u8, level_count, 0xbf);
    GT_MEMBER(u8[24], fC0, 0xc0);
    GT_MEMBER(u16[24], fD8, 0xd8);
    GT_MEMBER(u16, f108, 0x108);
    GT_MEMBER(u16, f10A, 0x10a);
    GT_MEMBER(u16, f10C, 0x10c);
    GT_MEMBER(u8, f110, 0x110);
    GT_MEMBER(u8, f111, 0x111);
    GT_MEMBER(u8, f113, 0x113);
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(u16, f11E, 0x11e);
    GT_MEMBER(u16, f120, 0x120);
    GT_MEMBER(u8, record_kind_level, 0x122);
    GT_MEMBER(u16, f128, 0x128);
    GT_MEMBER(u8, f12A, 0x12a);
    GT_MEMBER(u8, f12C, 0x12c);
    GT_MEMBER(u8, f12D, 0x12d);
    GT_MEMBER(u16[12], source_halves, 0x138);
    GT_MEMBER(u16, f150, 0x150);
    GT_MEMBER(u16, f152, 0x152);
    GT_MEMBER(u8, f154, 0x154);
    GT_MEMBER(u8, last_valid_index, 0x155);
    GT_MEMBER(u8, f156, 0x156);
    GT_MEMBER(u8, f157, 0x157);
    GT_MEMBER(u8, f158, 0x158);
    GT_MEMBER(u8, f15A, 0x15a);
    GT_MEMBER(u8, f160, 0x160);
    GT_MEMBER(u8, f161, 0x161);
    GT_MEMBER(s16, f164, 0x164);
    GT_MEMBER(s16, f166, 0x166);
    GT_MEMBER(u8, f168, 0x168);
    GT_MEMBER(u8, f169, 0x169);
    GT_MEMBER(u8, f16A, 0x16a);
    GT_MEMBER(u8, f16B, 0x16b);
    GT_MEMBER(u8, f16C, 0x16c);
    GT_MEMBER(u8, f16D, 0x16d);
    GT_MEMBER(u8, f16E, 0x16e);
    GT_MEMBER(u8, f16F, 0x16f);
    GT_MEMBER(u16, f174, 0x174);
    GT_MEMBER(u16, f176, 0x176);
    GT_MEMBER(u8, f178, 0x178);
    GT_MEMBER(u8, f179, 0x179);
    GT_MEMBER(u8, f17A, 0x17a);
    GT_MEMBER(u8, f180, 0x180);
    GT_MEMBER(u8, f181, 0x181);
    GT_MEMBER(u8, f182, 0x182);
    GT_MEMBER(u8, f184, 0x184);
    GT_MEMBER(u8, f185, 0x185);
    GT_MEMBER(u8, f186, 0x186);
    GT_MEMBER(u8, f187, 0x187);
    GT_MEMBER(u8, f188, 0x188);
    GT_MEMBER(u8, f189, 0x189);
    GT_MEMBER(u8, f18A, 0x18a);
    GT_MEMBER(u8, f18B, 0x18b);
    GT_MEMBER(u8, f18C, 0x18c);
    GT_MEMBER(u8, f18D, 0x18d);
    GT_MEMBER(u8, f18E, 0x18e);
    GT_MEMBER(u8, f18F, 0x18f);
    GT_MEMBER(u8, f190, 0x190);
    GT_MEMBER(u8, f191, 0x191);
    GT_MEMBER(u8, f192, 0x192);
    GT_MEMBER(u8, f193, 0x193);
    GT_MEMBER(u8, f194, 0x194);
    GT_MEMBER(u8, f195, 0x195);
    GT_MEMBER(u8, f196, 0x196);
    GT_MEMBER(u8, f197, 0x197);
    GT_MEMBER(u8, f198, 0x198);
    GT_MEMBER(u8, f199, 0x199);
    GT_MEMBER(u8, f19A, 0x19a);
    GT_MEMBER(u8, f19B, 0x19b);
    GT_MEMBER(u8, f19C, 0x19c);
    GT_MEMBER(u8, f19D, 0x19d);
    GT_MEMBER(u8, f19E, 0x19e);
    GT_MEMBER(u8, f19F, 0x19f);
    GT_MEMBER(u8, f1A0, 0x1a0);
    GT_MEMBER(u8, f1A1, 0x1a1);
    GT_MEMBER(u8, f1A2, 0x1a2);
    GT_MEMBER(u8, f1A3, 0x1a3);
    GT_MEMBER(u8, f1A4, 0x1a4);
    GT_MEMBER(u8, f1A5, 0x1a5);
    GT_MEMBER(u8, f1A6, 0x1a6);
    GT_MEMBER(u8, f1A7, 0x1a7);
    GT_MEMBER(u8, f1A8, 0x1a8);
    GT_MEMBER(u8, f1A9, 0x1a9);
    GT_MEMBER(s8, balance_value_5, 0x1ac);
    GT_MEMBER(s8, balance_value_6, 0x1ad);
    GT_MEMBER(s8, balance_value_4, 0x1ae);
    GT_MEMBER(u8, packed_settings, 0x1b8);
    GT_MEMBER(u8, f1BA, 0x1ba);
    GT_MEMBER(u8, f1BB, 0x1bb);
    GT_MEMBER(u8, f1BC, 0x1bc);
    GT_MEMBER(u8, f1BD, 0x1bd);
    GT_MEMBER(u8, f1BE, 0x1be);
    GT_MEMBER(u8, f1BF, 0x1bf);
    GT_MEMBER(u8, f1C0, 0x1c0);
    GT_MEMBER(u8, f1C1, 0x1c1);
    GT_MEMBER(u8, f1C2, 0x1c2);
    GT_MEMBER(u8, f1C3, 0x1c3);
    GT_MEMBER(s8, balance_value_1, 0x1c4);
    GT_MEMBER(u8, f1D0, 0x1d0);
    GT_MEMBER(u8, f1D1, 0x1d1);
    GT_MEMBER(u8, f1D2, 0x1d2);
    GT_MEMBER(u8, f1D3, 0x1d3);
    GT_MEMBER(u8, f1D4, 0x1d4);
    GT_MEMBER(u8, f1D5, 0x1d5);
    GT_MEMBER(u8, f1D6, 0x1d6);
    GT_MEMBER(u8, f1D7, 0x1d7);
    GT_MEMBER(u8, f1D8, 0x1d8);
    GT_MEMBER(u8, f1D9, 0x1d9);
    GT_MEMBER(u8, f1DA, 0x1da);
    GT_MEMBER(u8, f1DB, 0x1db);
    GT_MEMBER(u8, f1DC, 0x1dc);
    GT_MEMBER(u8, f1DD, 0x1dd);
    GT_MEMBER(u8, f1DE, 0x1de);
    GT_MEMBER(u8, f1DF, 0x1df);
    GT_MEMBER(u8, f1E2, 0x1e2);
    GT_MEMBER(u8, f1E3, 0x1e3);
    GT_MEMBER(u8, f1E4, 0x1e4);
    GT_MEMBER(u8, f1E5, 0x1e5);
};

GT_STRUCT(Object_088A61A4, 0x4) {
    GT_STRUCT_BEGIN(Object_088A61A4, 0x4)
    GT_MEMBER(Ptr<Object_088A61A4_base>, f0, 0x0);
};

GT_STRUCT(Object_088A61A4_base, 0x4d0) {
    GT_STRUCT_BEGIN(Object_088A61A4_base, 0x4d0)
    GT_MEMBER(s8, selected_index, 0x8);
    GT_MEMBER(Object_0892C9F0[3], parameters, 0x38);
    GT_MEMBER(u16, f4BA, 0x4ba);
    GT_MEMBER(u16, f4BC, 0x4bc);
    GT_MEMBER(u16, f4BE, 0x4be);
    GT_MEMBER(Ptr<Object_0893C2C0>, f4C8, 0x4c8);
    GT_MEMBER(u8, is_initialized, 0x4cc);
};

GT_STRUCT(Object_088A62C4_given, 0x194) {
    GT_STRUCT_BEGIN(Object_088A62C4_given, 0x194)
    GT_MEMBER(s16, f192, 0x192);
};

GT_STRUCT(Object_088A6304_given, 0x192) {
    GT_STRUCT_BEGIN(Object_088A6304_given, 0x192)
    GT_MEMBER(u16, f190, 0x190);
};

GT_STRUCT(Object_088A6344_given, 0x15b) {
    GT_STRUCT_BEGIN(Object_088A6344_given, 0x15b)
    GT_MEMBER(u8, f15A, 0x15a);
};

GT_STRUCT(Object_088A6364, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6364, 0x4)
    GT_MEMBER(Ptr<Object_088A6364_holder>, holder, 0x0);
};

GT_STRUCT(Object_088A6364_holder, 0x1b8) {
    GT_STRUCT_BEGIN(Object_088A6364_holder, 0x1b8)
    GT_MEMBER(s8, record_index, 0x8);
    GT_MEMBER(Object_0892C9F0, f38, 0x38);
};

GT_STRUCT(Object_088A63D4_given, 0x199) {
    GT_STRUCT_BEGIN(Object_088A63D4_given, 0x199)
    GT_MEMBER(u8, f198, 0x198);
};

GT_STRUCT(Object_088A63F4, 0x4) {
    GT_STRUCT_BEGIN(Object_088A63F4, 0x4)
    GT_MEMBER(Ptr<Object_088A63F4_table>, table, 0x0);
};

GT_STRUCT(Object_088A63F4_record, 0x199) {
    GT_STRUCT_BEGIN(Object_088A63F4_record, 0x199)
    GT_MEMBER(u8, chassis_performance, 0x198);
};

GT_STRUCT(Object_088A63F4_table, 0x9) {
    GT_STRUCT_BEGIN(Object_088A63F4_table, 0x9)
    GT_MEMBER(s8, index, 0x8);
};

GT_STRUCT(Object_088A6414_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6414_1, 0x4)
    GT_MEMBER(u32, front_tire_category, 0x0);
};

GT_STRUCT(Object_088A6414_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6414_2, 0x4)
    GT_MEMBER(u32, rear_tire_category, 0x0);
};

GT_STRUCT(Object_088A6494, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6494, 0x4)
    GT_MEMBER(Ptr<Object_088A6494_0>, f0, 0x0);
};

GT_STRUCT(Object_088A6494_0, 0x4c4) {
    GT_STRUCT_BEGIN(Object_088A6494_0, 0x4c4)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Ptr<Object_0892C4B8_1>, f4C0, 0x4c0);
};

GT_STRUCT(Object_088A657C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A657C, 0x4)
    GT_MEMBER(Ptr<Object_088A657C_current>, current, 0x0);
};

GT_STRUCT(Object_088A657C_current, 0x4c8) {
    GT_STRUCT_BEGIN(Object_088A657C_current, 0x4c8)
    GT_MEMBER(s8, level, 0x8);
    GT_MEMBER(Object_0892F0A8_1[3], records, 0x38);
    GT_MEMBER(Ptr<Object_0892EFB4>, created_object, 0x4c4);
};

GT_STRUCT(Object_088A65E8, 0x4) {
    GT_STRUCT_BEGIN(Object_088A65E8, 0x4)
    GT_MEMBER(Ptr<Object_088A65E8_table>, table, 0x0);
};

GT_STRUCT(Object_088A65E8_table, 0x180) {
    GT_STRUCT_BEGIN(Object_088A65E8_table, 0x180)
    GT_MEMBER(s8, index, 0x8);
};

GT_STRUCT(Object_088A6628_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088A6628_1, 0x14)
    GT_MEMBER(s32, f0, 0x0);
    GT_MEMBER(s32, f4, 0x4);
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(s32, count, 0xc);
    GT_MEMBER(s32, extra, 0x10);
};

GT_STRUCT(Object_088A66A4_owner, 0x4c4) {
    GT_STRUCT_BEGIN(Object_088A66A4_owner, 0x4c4)
    GT_MEMBER(Ptr<Object_0892C4B8_1>, tire_table, 0x4c0);
};

GT_STRUCT(Object_088A693C, 0x180) {
    GT_STRUCT_BEGIN(Object_088A693C, 0x180)
    GT_MEMBER(s8, level, 0x8);
};

GT_STRUCT(Object_088A6ABC, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6ABC, 0x4)
    GT_MEMBER(Ptr<Object_088A6ABC_parameter>, f0, 0x0);
};

GT_STRUCT(Object_088A6ABC_parameter, 0x1b8) {
    GT_STRUCT_BEGIN(Object_088A6ABC_parameter, 0x1b8)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s8, selected, 0x8);
    GT_MEMBER(Object_0892C9F0, f38, 0x38);
};

GT_STRUCT(Object_088A6C54, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6C54, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A6C80_from, 0x0) {
    GT_STRUCT_BEGIN(Object_088A6C80_from, 0x0)
};

GT_STRUCT(Object_088A6C80_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088A6C80_1, 0x30)
    GT_MEMBER(Object_088A6C80_from, f30, 0x30);
};

GT_STRUCT(Object_088A6DEC_from_copy, 0x10) {
    GT_STRUCT_BEGIN(Object_088A6DEC_from_copy, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A6DEC, 0x4c0) {
    GT_STRUCT_BEGIN(Object_088A6DEC, 0x4c0)
    GT_MEMBER(Object_088A6DEC_from_copy, f4, 0x4);
    GT_MEMBER(Object_088A6DEC_from_copy, f38, 0x38);
    GT_MEMBER(u8, f4B8, 0x4b8);
    GT_MEMBER(u8, f4BC, 0x4bc);
};

GT_STRUCT(Object_088A6DEC_address_store, 0x10) {
    GT_STRUCT_BEGIN(Object_088A6DEC_address_store, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A6DEC_1, 0x4c0) {
    GT_STRUCT_BEGIN(Object_088A6DEC_1, 0x4c0)
    GT_MEMBER(Object_088A6DEC_address_store[76], f0, 0x0);
};

GT_STRUCT(Object_088A70CC_entry, 0x188) {
    GT_STRUCT_BEGIN(Object_088A70CC_entry, 0x188)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_0892C9F0, f8, 0x8);
};

GT_STRUCT(Object_088A746C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A746C, 0x4)
    GT_MEMBER(u32, quality_flag, 0x0);
};

GT_STRUCT(Object_088A748C, 0x4) {
    GT_STRUCT_BEGIN(Object_088A748C, 0x4)
    GT_MEMBER(Ptr<Object_088A748C_record>, setting_record, 0x0);
};

GT_STRUCT(Object_088A748C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088A748C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A748C_block, 0x0) {
    GT_STRUCT_BEGIN(Object_088A748C_block, 0x0)
};

GT_STRUCT(Object_088A748C_record, 0x180) {
    GT_STRUCT_BEGIN(Object_088A748C_record, 0x180)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s8, level, 0x8);
    GT_MEMBER(Object_088A748C_block, f30, 0x30);
};

GT_STRUCT(Object_088A75A0, 0x8) {
    GT_STRUCT_BEGIN(Object_088A75A0, 0x8)
    GT_MEMBER(Ptr<Object_088A75A0_arg>, info, 0x0);
    GT_MEMBER(Ptr<Object_088A75A0_child>, child, 0x4);
};

GT_STRUCT(Object_088A75A0_arg, 0x4cd) {
    GT_STRUCT_BEGIN(Object_088A75A0_arg, 0x4cd)
    GT_MEMBER(u8, f4CC, 0x4cc);
};

GT_STRUCT(Object_088A75A0_child, 0x4) {
    GT_STRUCT_BEGIN(Object_088A75A0_child, 0x4)
    GT_MEMBER(Ptr<Object_088A75A0_child_0>, method_table, 0x0);
};

GT_STRUCT(Object_088A75A0_child_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088A75A0_child_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A75F8, 0x4) {
    GT_STRUCT_BEGIN(Object_088A75F8, 0x4)
    GT_MEMBER(Ptr<Object_088A75F8_0>, car_parameter, 0x0);
};

GT_STRUCT(Object_088A75F8_0, 0x4ba) {
    GT_STRUCT_BEGIN(Object_088A75F8_0, 0x4ba)
    GT_MEMBER(u16, f4B8, 0x4b8);
};

GT_STRUCT(Object_088A7618, 0x4) {
    GT_STRUCT_BEGIN(Object_088A7618, 0x4)
    GT_MEMBER(Ptr<Object_088A7618_0>, car_parameter, 0x0);
};

GT_STRUCT(Object_088A7618_0, 0x4be) {
    GT_STRUCT_BEGIN(Object_088A7618_0, 0x4be)
    GT_MEMBER(u16, f4BC, 0x4bc);
};

GT_STRUCT(Object_088A7628, 0x4) {
    GT_STRUCT_BEGIN(Object_088A7628, 0x4)
    GT_MEMBER(Ptr<Object_088A7628_object>, setting_object, 0x0);
};

GT_STRUCT(Object_088A7628_address_read, 0x10) {
    GT_STRUCT_BEGIN(Object_088A7628_address_read, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A7628_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088A7628_1, 0x14)
    GT_MEMBER(u32, tag, 0x0);
    GT_MEMBER(Object_088A7628_address_read, data_begin, 0x4);
};

GT_STRUCT(Object_088A7628_dst, 0x10) {
    GT_STRUCT_BEGIN(Object_088A7628_dst, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A7628_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088A7628_object, 0xc)
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(u8, scale, 0x8);
};

GT_STRUCT(Object_088A76F8, 0x4d4) {
    GT_STRUCT_BEGIN(Object_088A76F8, 0x4d4)
    GT_MEMBER(s8[4], f0, 0x0);
    GT_MEMBER(u32, id, 0x4);
    GT_MEMBER(Object_08838DA8_1, block, 0xc);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_088A76F8_1, 0x4d4) {
    GT_STRUCT_BEGIN(Object_088A76F8_1, 0x4d4)
    GT_MEMBER(s8[4], f0, 0x0);
    GT_MEMBER(u32, id, 0x4);
    GT_MEMBER(Object_08838DA8_1, block, 0xc);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_088A78B4, 0x4) {
    GT_STRUCT_BEGIN(Object_088A78B4, 0x4)
    GT_MEMBER(Ptr<Object_088A76F8>, left_record, 0x0);
};

GT_STRUCT(Object_088A78B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088A78B4_1, 0x4)
    GT_MEMBER(Ptr<Object_088A76F8_1>, right_record, 0x0);
};

GT_STRUCT(Object_088A78D4, 0x8) {
    GT_STRUCT_BEGIN(Object_088A78D4, 0x8)
    GT_MEMBER(Ptr<Object_088A5450>, allocated_object, 0x0);
    GT_MEMBER(u32, car_parameter, 0x4);
};

GT_STRUCT(Object_088A78D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088A78D4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A7C20, 0xa4) {
    GT_STRUCT_BEGIN(Object_088A7C20, 0xa4)
    GT_MEMBER(u16, entry_count, 0x9a);
    GT_MEMBER(u32, entries_base, 0x9c);
    GT_MEMBER(u32, lookup_table, 0xa0);
};

GT_STRUCT(Object_088A7C78, 0x114) {
    GT_STRUCT_BEGIN(Object_088A7C78, 0x114)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x4);
    GT_MEMBER(u32, elements, 0x8);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Ptr<Object_088A7C78_object>, f30, 0x30);
    GT_MEMBER(Object_0896108C, f104, 0x104);
};

GT_STRUCT(Object_088A7C78_entry, 0xe2) {
    GT_STRUCT_BEGIN(Object_088A7C78_entry, 0xe2)
    GT_MEMBER(s16, type, 0xe0);
};

GT_STRUCT(Object_088A7C78_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088A7C78_object, 0x4)
    GT_MEMBER(Ptr<Object_088A7C78_table>, table, 0x0);
};

GT_STRUCT(Object_088A7C78_table, 0xc) {
    GT_STRUCT_BEGIN(Object_088A7C78_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_088A7CE8_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_088A7CE8_answer, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A7CE8_matrix, 0x10) {
    GT_STRUCT_BEGIN(Object_088A7CE8_matrix, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A7CE8_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_088A7CE8_pair_value, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_088A7F1C_first_record, 0x8) {
    GT_STRUCT_BEGIN(Object_088A7F1C_first_record, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_088A7F1C_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_088A7F1C_holder, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_088A7F1C_second_record, 0x8) {
    GT_STRUCT_BEGIN(Object_088A7F1C_second_record, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_088A7F1C_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088A7F1C_table, 0x10)
    GT_MEMBER(float, sort_key, 0xc);
};

GT_STRUCT(Object_088A82F8_2, 0x280) {
    GT_STRUCT_BEGIN(Object_088A82F8_2, 0x280)
    GT_MEMBER(float, reach, 0x20);
    GT_MEMBER(Vector3, f24, 0x24);
    GT_MEMBER(float, scale, 0x60);
    GT_MEMBER(float, x_coordinate, 0x64);
    GT_MEMBER(float, y_coordinate, 0x68);
    GT_MEMBER(float, z_coordinate, 0x6c);
    GT_MEMBER(u16, element_count, 0x7e);
    GT_MEMBER(Object_08B05370, element, 0x80);
};

GT_STRUCT(Object_088A82F8_body, 0xe4) {
    GT_STRUCT_BEGIN(Object_088A82F8_body, 0xe4)
    GT_MEMBER(Ptr<Object_088A7C14>, source_pose, 0xdc);
    GT_MEMBER(u16, flags, 0xe2);
};

GT_STRUCT(Object_088A8420, 0x20) {
    GT_STRUCT_BEGIN(Object_088A8420, 0x20)
    GT_MEMBER(Ptr<Object_088A386C_1>, loaded_model, 0x8);
    GT_MEMBER(s16, slot, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088A84B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088A84B0_1, 0x4)
    GT_MEMBER(Ptr<Object_088A84B0_1_0>, vtable, 0x0);
};

GT_STRUCT(Object_088A84B0_1_0, 0x48) {
    GT_STRUCT_BEGIN(Object_088A84B0_1_0, 0x48)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_088A8644_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088A8644_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A866C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088A866C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A866C_from, 0x10) {
    GT_STRUCT_BEGIN(Object_088A866C_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A8AC4_1, 0xb8) {
    GT_STRUCT_BEGIN(Object_088A8AC4_1, 0xb8)
    GT_MEMBER(u8, f44, 0x44);
    GT_MEMBER(float, first_blended_value, 0x48);
    GT_MEMBER(float, second_blended_value, 0x4c);
    GT_MEMBER(float, third_blended_value, 0x50);
    GT_MEMBER(Object_088A866C_from, second_source_block, 0x54);
    GT_MEMBER(u32, quad_first, 0x9c);
    GT_MEMBER(u32, quad_second, 0xa0);
    GT_MEMBER(u32, quad_third, 0xa4);
    GT_MEMBER(u32, quad_fourth, 0xa8);
    GT_MEMBER(float, fourth_blended_value, 0xb0);
    GT_MEMBER(float, fifth_blended_value, 0xb4);
};

GT_STRUCT(Object_088A8D34, 0x39) {
    GT_STRUCT_BEGIN(Object_088A8D34, 0x39)
    GT_MEMBER(u8, f38, 0x38);
};

GT_STRUCT(Object_088A8D4C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088A8D4C_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_088A8D4C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088A8D4C_2, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_088A908C_entry, 0x15) {
    GT_STRUCT_BEGIN(Object_088A908C_entry, 0x15)
    GT_MEMBER(s8, id, 0x14);
};

GT_STRUCT(Object_088A90B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088A90B4_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_088A90B4_body, 0x10) {
    GT_STRUCT_BEGIN(Object_088A90B4_body, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_088A90B4_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A90B4_record, 0x1c)
    GT_MEMBER(Object_088A90B4_body, body, 0xc);
};

GT_STRUCT(Object_088A9104_record, 0x40) {
    GT_STRUCT_BEGIN(Object_088A9104_record, 0x40)
    GT_MEMBER(u32, entry_array, 0x3c);
};

GT_STRUCT(Object_088A95A4, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A95A4, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, index, 0x4);
    GT_MEMBER(Ptr<Object_088A95A4_result>, child, 0x8);
    GT_MEMBER(u32, secondary_method_table, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088A95A4_result, 0x4190) {
    GT_STRUCT_BEGIN(Object_088A95A4_result, 0x4190)
    GT_MEMBER(Ptr<Object_088A95A4_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Car>, car, 0xc);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(Object_08AD1518, f150, 0x150);
};

GT_STRUCT(Object_088A95A4_table, 0x24) {
    GT_STRUCT_BEGIN(Object_088A95A4_table, 0x24)
    GT_MEMBER(u32, method, 0x18);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088A95C8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088A95C8_1, 0xc)
    GT_MEMBER(float, span, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088A96FC_given, 0x58) {
    GT_STRUCT_BEGIN(Object_088A96FC_given, 0x58)
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_088A9730_answer, 0x58) {
    GT_STRUCT_BEGIN(Object_088A9730_answer, 0x58)
    GT_MEMBER(float, interpolation_value, 0x54);
};

GT_STRUCT(Object_088A97A0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088A97A0_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A97A0_e, 0x10c) {
    GT_STRUCT_BEGIN(Object_088A97A0_e, 0x10c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f100, 0x100);
    GT_MEMBER(u32, f104, 0x104);
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_088A97F8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088A97F8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088A9858, 0xc) {
    GT_STRUCT_BEGIN(Object_088A9858, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, index, 0x4);
    GT_MEMBER(Ptr<Object_088A9858_source>, source, 0x8);
};

GT_STRUCT(Object_088A9858_source, 0x38) {
    GT_STRUCT_BEGIN(Object_088A9858_source, 0x38)
    GT_MEMBER(Ptr<Car>, car, 0xc);
    GT_MEMBER(float, source_value, 0x34);
};

GT_STRUCT(Object_088A9A0C, 0x10) {
    GT_STRUCT_BEGIN(Object_088A9A0C, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, cache_key, 0x4);
    GT_MEMBER(Ptr<Object_088A9A0C_owner>, owner, 0x8);
    GT_MEMBER(u32, cached_object, 0xc);
};

GT_STRUCT(Object_088A9A0C_owner, 0x10) {
    GT_STRUCT_BEGIN(Object_088A9A0C_owner, 0x10)
    GT_MEMBER(Ptr<Car>, car, 0xc);
};

GT_STRUCT(Object_088A9A50_object, 0x2d) {
    GT_STRUCT_BEGIN(Object_088A9A50_object, 0x2d)
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_088A9A88_object, 0x2e) {
    GT_STRUCT_BEGIN(Object_088A9A88_object, 0x2e)
    GT_MEMBER(u8, f2D, 0x2d);
};

GT_STRUCT(Object_088A9B54_answer_2, 0x1470) {
    GT_STRUCT_BEGIN(Object_088A9B54_answer_2, 0x1470)
    GT_MEMBER(Object_0894BFA0, f170, 0x170);
    GT_MEMBER(Object_0893EB08, gears, 0x270);
    GT_MEMBER(float, car_record_float, 0x1360);
    GT_MEMBER(u32, f13FC, 0x13fc);
    GT_MEMBER(u8, f146D, 0x146d);
};

GT_STRUCT(Object_088A9B70_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_088A9B70_1, 0x3c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, slip_factor, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, rpm_display, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(float, second_curve_limit, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, first_curve_limit, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, scaled_value, 0x38);
};

GT_STRUCT(Object_088A9DF8_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_088A9DF8_entry, 0x20)
    GT_MEMBER(Vector3, f10, 0x10);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_088A9F98_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088A9F98_1, 0xc)
    GT_MEMBER(u32, direction_x, 0x0);
    GT_MEMBER(u32, direction_y, 0x4);
    GT_MEMBER(u32, direction_z, 0x8);
};

GT_STRUCT(Object_088AA074_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088AA074_1, 0x10)
    GT_MEMBER(u32, quaternion_x, 0x0);
    GT_MEMBER(u32, quaternion_y, 0x4);
    GT_MEMBER(u32, quaternion_z, 0x8);
    GT_MEMBER(u32, quaternion_w, 0xc);
};

GT_STRUCT(Object_088AA15C_member, 0x3c) {
    GT_STRUCT_BEGIN(Object_088AA15C_member, 0x3c)
    GT_MEMBER(u32, record_word, 0x38);
};

GT_STRUCT(Object_088AA6D8_member, 0x18) {
    GT_STRUCT_BEGIN(Object_088AA6D8_member, 0x18)
    GT_MEMBER(u32, member_word, 0x10);
    GT_MEMBER(Ptr<Object_088AA774_data>, f14, 0x14);
};

GT_STRUCT(Object_088AA6F4, 0x4) {
    GT_STRUCT_BEGIN(Object_088AA6F4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088AA6F4_answer, 0x6c) {
    GT_STRUCT_BEGIN(Object_088AA6F4_answer, 0x6c)
    GT_MEMBER(Object_08B2C2E0, largest_free_block, 0x8);
    GT_MEMBER(u32, previous_block_size, 0x68);
};

GT_STRUCT(Object_088AA6F4_found, 0x4) {
    GT_STRUCT_BEGIN(Object_088AA6F4_found, 0x4)
    GT_MEMBER(Ptr<Object_088AA6F4_answer>, answer, 0x0);
};

GT_STRUCT(Object_088AA758_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088AA758_object, 0xc)
    GT_MEMBER(u32, nested_word, 0x8);
};

GT_STRUCT(Object_088AA774_source, 0x18) {
    GT_STRUCT_BEGIN(Object_088AA774_source, 0x18)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088AA774_data_184, 0x10) {
    GT_STRUCT_BEGIN(Object_088AA774_data_184, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088AA774_data, 0x298) {
    GT_STRUCT_BEGIN(Object_088AA774_data, 0x298)
    GT_MEMBER(Object_088AA774_source[16], f0, 0x0);
    GT_MEMBER(Object_088AA774_data_184[12], f184, 0x184);
    GT_MEMBER(u8[56], f244, 0x244);
    GT_MEMBER(float, f27C, 0x27c);
    GT_MEMBER(float, f280, 0x280);
    GT_MEMBER(float, f284, 0x284);
    GT_MEMBER(float, f288, 0x288);
    GT_MEMBER(float, f28C, 0x28c);
    GT_MEMBER(float, f290, 0x290);
    GT_MEMBER(u32, f294, 0x294);
};

GT_STRUCT(Object_088AA774_vectors, 0xc) {
    GT_STRUCT_BEGIN(Object_088AA774_vectors, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088AAE08_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088AAE08_object, 0xc)
    GT_MEMBER(Ptr<Object_088AAE08_object_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088AAE08_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088AAE08_object_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088AB02C, 0x8) {
    GT_STRUCT_BEGIN(Object_088AB02C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control_block, 0x4);
};

GT_STRUCT(Object_088AB02C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088AB02C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control_block, 0x4);
};

GT_STRUCT(Object_088AB18C, 0x2e0) {
    GT_STRUCT_BEGIN(Object_088AB18C, 0x2e0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x20);
    GT_MEMBER(u8, f2DC, 0x2dc);
};

GT_STRUCT(Object_088AB1F0, 0x2e0) {
    GT_STRUCT_BEGIN(Object_088AB1F0, 0x2e0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x20);
    GT_MEMBER(u8, f2DC, 0x2dc);
};

GT_STRUCT(Object_088AB2F0, 0x8) {
    GT_STRUCT_BEGIN(Object_088AB2F0, 0x8)
    GT_MEMBER(Ptr<Object_088AB1F0>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, slot, 0x4);
};

GT_STRUCT(Object_088AB798_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088AB798_1, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, x, 0x4);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, angle, 0x10);
};

GT_STRUCT(Object_088AC5AC_member, 0x8) {
    GT_STRUCT_BEGIN(Object_088AC5AC_member, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088AB868_2, 0x28) {
    GT_STRUCT_BEGIN(Object_088AB868_2, 0x28)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, offer, 0x20);
};

GT_STRUCT(Object_088AB884_point, 0x8) {
    GT_STRUCT_BEGIN(Object_088AB884_point, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088AC1D4_neighbour, 0x8) {
    GT_STRUCT_BEGIN(Object_088AC1D4_neighbour, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088AB6C4_entry, 0x44) {
    GT_STRUCT_BEGIN(Object_088AB6C4_entry, 0x44)
    GT_MEMBER(Object_088AB884_point, point, 0x10);
    GT_MEMBER(Object_088AC1D4_neighbour, neighbour, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, direction_x, 0x2c);
    GT_MEMBER(float, direction_y, 0x30);
    GT_MEMBER(Ptr<Object_088AC1D4>, probe, 0x34);
};

GT_STRUCT(Object_088AB42C_2A8, 0x28) {
    GT_STRUCT_BEGIN(Object_088AB42C_2A8, 0x28)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088AB42C, 0x440) {
    GT_STRUCT_BEGIN(Object_088AB42C, 0x440)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_088AB798_1, pose, 0x4);
    GT_MEMBER(Object_088AB798_1, wheel_pose, 0x18);
    GT_MEMBER(Object_088AC5AC_member, f2C, 0x2c);
    GT_MEMBER(float, extent_x, 0x34);
    GT_MEMBER(float, extent_y, 0x38);
    GT_MEMBER(Object_088AB868_2, motion, 0x3c);
    GT_MEMBER(Object_088AB6C4_entry, outline, 0x64);
    GT_MEMBER(Object_088AB6C4_entry, f240, 0x240);
    GT_MEMBER(Object_088AB42C_2A8[7], f2A8, 0x2a8);
    GT_MEMBER(float, radius, 0x3c4);
    GT_MEMBER(float, hit_distance, 0x3c8);
    GT_MEMBER(u32, inner_index, 0x3cc);
    GT_MEMBER(u32, outer_index, 0x3d0);
    GT_MEMBER(Ptr<Object_088AB42C>, other_body, 0x3d4);
    GT_MEMBER(u32, f3D8, 0x3d8);
    GT_MEMBER(u32, other_index, 0x3dc);
    GT_MEMBER(Object_088AB868_2, contact_result, 0x3e0);
    GT_MEMBER(float, normal_y, 0x414);
    GT_MEMBER(float, impulse_strength, 0x418);
    GT_MEMBER(float, mass, 0x42c);
    GT_MEMBER(float, inertia, 0x430);
    GT_MEMBER(float, scale, 0x434);
    GT_MEMBER(u8, f438, 0x438);
    GT_MEMBER(u8, f439, 0x439);
    GT_MEMBER(u8, f43A, 0x43a);
    GT_MEMBER(u8, f43B, 0x43b);
    GT_MEMBER(u8, f43C, 0x43c);
    GT_MEMBER(u8, f43D, 0x43d);
    GT_MEMBER(u8, f43E, 0x43e);
    GT_MEMBER(u8, f43F, 0x43f);
};

GT_STRUCT(Object_088AD76C_next, 0x44) {
    GT_STRUCT_BEGIN(Object_088AD76C_next, 0x44)
    GT_MEMBER(Object_088AB868_2, position, 0x4);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_088AB45C, 0x440) {
    GT_STRUCT_BEGIN(Object_088AB45C, 0x440)
    GT_MEMBER(u8[96], contact_flags, 0x0);
    GT_MEMBER(Object_088AD76C_next[8], corners, 0x60);
    GT_MEMBER(float, radius, 0x3c4);
    GT_MEMBER(u32, f3C8, 0x3c8);
    GT_MEMBER(u32, f3CC, 0x3cc);
    GT_MEMBER(u32, f3D0, 0x3d0);
    GT_MEMBER(float, first_extent, 0x41c);
    GT_MEMBER(float, second_extent, 0x420);
    GT_MEMBER(float, third_extent, 0x424);
    GT_MEMBER(float, fourth_extent, 0x428);
    GT_MEMBER(u32, f42C, 0x42c);
    GT_MEMBER(u32, f430, 0x430);
    GT_MEMBER(u8, f438, 0x438);
    GT_MEMBER(u8, f43E, 0x43e);
};

GT_STRUCT(Object_088AB45C_A4, 0x44) {
    GT_STRUCT_BEGIN(Object_088AB45C_A4, 0x44)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088AB4A4, 0x43c) {
    GT_STRUCT_BEGIN(Object_088AB4A4, 0x43c)
    GT_MEMBER(u32, f3CC, 0x3cc);
    GT_MEMBER(u32, partner, 0x3d4);
    GT_MEMBER(u32, f3DC, 0x3dc);
    GT_MEMBER(u32, f3E8, 0x3e8);
    GT_MEMBER(u8, has_partner, 0x439);
    GT_MEMBER(u8, f43A, 0x43a);
    GT_MEMBER(u8, f43B, 0x43b);
};

GT_STRUCT(Object_088AB4A4_1, 0x43c) {
    GT_STRUCT_BEGIN(Object_088AB4A4_1, 0x43c)
    GT_MEMBER(u32, f3D0, 0x3d0);
    GT_MEMBER(u32, partner, 0x3d4);
    GT_MEMBER(u8, has_partner, 0x439);
};

GT_STRUCT(Object_088AB5D0, 0x20) {
    GT_STRUCT_BEGIN(Object_088AB5D0, 0x20)
    GT_MEMBER(float, first_x, 0x0);
    GT_MEMBER(float, first_y, 0x4);
    GT_MEMBER(float, second_x, 0x8);
    GT_MEMBER(float, second_y, 0xc);
    GT_MEMBER(u32, pair_first, 0x10);
    GT_MEMBER(u32, pair_second, 0x14);
    GT_MEMBER(float, height, 0x18);
    GT_MEMBER(Ptr<Object_08898918_1>, f1C, 0x1c);
};

GT_STRUCT(Object_088AB798_entry_4, 0x44) {
    GT_STRUCT_BEGIN(Object_088AB798_entry_4, 0x44)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_088AB798_entry, 0x48) {
    GT_STRUCT_BEGIN(Object_088AB798_entry, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Object_088AB798_entry_4[1], f4, 0x4);
};

GT_STRUCT(Object_088AB868, 0x8) {
    GT_STRUCT_BEGIN(Object_088AB868, 0x8)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
};

GT_STRUCT(Object_088ABCA8_1, 0x40) {
    GT_STRUCT_BEGIN(Object_088ABCA8_1, 0x40)
    GT_MEMBER(float[1], positions, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float[1], rates, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, angle, 0x20);
    GT_MEMBER(float, angular_rate, 0x2c);
    GT_MEMBER(u32, shape_first, 0x30);
    GT_MEMBER(u32, shape_second, 0x34);
    GT_MEMBER(float, step, 0x38);
};

GT_STRUCT(Object_088AD9E0_forward, 0x8) {
    GT_STRUCT_BEGIN(Object_088AD9E0_forward, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088AD9E0_flags, 0x4) {
    GT_STRUCT_BEGIN(Object_088AD9E0_flags, 0x4)
    GT_MEMBER(u32, live_flags, 0x0);
};

GT_STRUCT(Object_088ABCA8_entry, 0x44) {
    GT_STRUCT_BEGIN(Object_088ABCA8_entry, 0x44)
    GT_MEMBER(Object_088AD9E0_forward, forward, 0x4);
    GT_MEMBER(u32, x, 0xc);
    GT_MEMBER(u32, y, 0x10);
    GT_MEMBER(Object_088AD9E0_flags, f14, 0x14);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088ABD7C, 0x10) {
    GT_STRUCT_BEGIN(Object_088ABD7C, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(s16, link, 0xc);
    GT_MEMBER(u16, flags, 0xe);
};

GT_STRUCT(Object_088ABD7C_corner, 0x44) {
    GT_STRUCT_BEGIN(Object_088ABD7C_corner, 0x44)
    GT_MEMBER(float, ax, 0x10);
    GT_MEMBER(float, ay, 0x14);
    GT_MEMBER(float, bx, 0x18);
    GT_MEMBER(float, by, 0x1c);
    GT_MEMBER(u32, skip_flag, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(float, fraction_threshold, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, body, 0x34);
};

GT_STRUCT(Object_088ABD7C_slot, 0x28) {
    GT_STRUCT_BEGIN(Object_088ABD7C_slot, 0x28)
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(float, fraction_threshold, 0x20);
    GT_MEMBER(Ptr<Object_088ABD7C>, body, 0x24);
};

GT_STRUCT(Object_088ABD7C_1, 0x2ac) {
    GT_STRUCT_BEGIN(Object_088ABD7C_1, 0x2ac)
    GT_MEMBER(Object_088ABD7C_corner, first_corner, 0x64);
    GT_MEMBER(Object_088ABD7C_corner, last_corner, 0x240);
    GT_MEMBER(Object_088ABD7C_slot[1], slots, 0x284);
};

GT_STRUCT(Object_088AC10C, 0x4c) {
    GT_STRUCT_BEGIN(Object_088AC10C, 0x4c)
    GT_MEMBER(u32, position_x, 0x1c);
    GT_MEMBER(u32, position_y, 0x20);
    GT_MEMBER(u32, position_z, 0x24);
    GT_MEMBER(float, angle, 0x28);
    GT_MEMBER(u32, rate_x, 0x3c);
    GT_MEMBER(u32, rate_y, 0x40);
    GT_MEMBER(u32, rate_z, 0x44);
    GT_MEMBER(float, f48, 0x48);
};

GT_STRUCT(Object_088AC1D4, 0x10) {
    GT_STRUCT_BEGIN(Object_088AC1D4, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(s16, shift, 0xc);
};

GT_STRUCT(Object_088AC1D4_total, 0x8) {
    GT_STRUCT_BEGIN(Object_088AC1D4_total, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_088AC66C_entry, 0x44) {
    GT_STRUCT_BEGIN(Object_088AC66C_entry, 0x44)
    GT_MEMBER(float, position, 0x0);
};

GT_STRUCT(Object_088ACA78_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088ACA78_2, 0x8)
    GT_MEMBER(float, position_x, 0x0);
    GT_MEMBER(float, position_y, 0x4);
};

GT_STRUCT(Object_088ACD24_sample, 0x44) {
    GT_STRUCT_BEGIN(Object_088ACD24_sample, 0x44)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088ACD24_table, 0xb4) {
    GT_STRUCT_BEGIN(Object_088ACD24_table, 0xb4)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(Object_088ACD24_sample[1], samples, 0x70);
};

GT_STRUCT(Object_088ACFD8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088ACFD8_1, 0x8)
    GT_MEMBER(float, impulse_x, 0x0);
    GT_MEMBER(float, impulse_y, 0x4);
};

GT_STRUCT(Object_088AD340_point, 0xc) {
    GT_STRUCT_BEGIN(Object_088AD340_point, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x8);
};

GT_STRUCT(Object_088AD4C4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088AD4C4_1, 0x8)
    GT_MEMBER(float, impulse_x, 0x0);
    GT_MEMBER(float, impulse_y, 0x4);
};

GT_STRUCT(Object_088AD680_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088AD680_1, 0x8)
    GT_MEMBER(float, x_component, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088AD76C_record, 0x3c) {
    GT_STRUCT_BEGIN(Object_088AD76C_record, 0x3c)
    GT_MEMBER(u32, first_x, 0x4);
    GT_MEMBER(u32, first_y, 0x8);
    GT_MEMBER(u32, second_x, 0xc);
    GT_MEMBER(u32, second_y, 0x10);
    GT_MEMBER(Object_088AB868_2, delta, 0x14);
};

GT_STRUCT(Object_088AD9E0_chain, 0x44) {
    GT_STRUCT_BEGIN(Object_088AD9E0_chain, 0x44)
    GT_MEMBER(Object_088AB868_2, direction, 0x10);
};

GT_STRUCT(Object_088AD9E0_link, 0xe) {
    GT_STRUCT_BEGIN(Object_088AD9E0_link, 0xe)
    GT_MEMBER(u16, link_offset, 0xc);
};

GT_STRUCT(Object_088AD9E0_node, 0x10) {
    GT_STRUCT_BEGIN(Object_088AD9E0_node, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x8);
    GT_MEMBER(u16, offset, 0xc);
};

GT_STRUCT(Object_088ADD60_element, 0x2c) {
    GT_STRUCT_BEGIN(Object_088ADD60_element, 0x2c)
    GT_MEMBER(Object_088AB868_2, f4, 0x4);
};

GT_STRUCT(Object_088AE41C_contact, 0x44) {
    GT_STRUCT_BEGIN(Object_088AE41C_contact, 0x44)
    GT_MEMBER(Object_088AB868_2, flags, 0x0);
    GT_MEMBER(Ptr<Object_088AB42C>, f3C, 0x3c);
    GT_MEMBER(u32, inner_index, 0x40);
};

GT_STRUCT(Object_088AE41C_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_088AE41C_entry, 0x14)
    GT_MEMBER(float, normal_x, 0xc);
    GT_MEMBER(float, normal_y, 0x10);
};

GT_STRUCT(Object_088AE77C_record_40, 0x2ac) {
    GT_STRUCT_BEGIN(Object_088AE77C_record_40, 0x2ac)
    GT_MEMBER(Object_088AB868_2, f284, 0x284);
};

GT_STRUCT(Object_088AE77C_record_68, 0x9c) {
    GT_STRUCT_BEGIN(Object_088AE77C_record_68, 0x9c)
    GT_MEMBER(u32, flags, 0x84);
    GT_MEMBER(float, contact_result_x, 0x90);
    GT_MEMBER(float, contact_result_y, 0x94);
    GT_MEMBER(Ptr<Object_088AD340_point>, point, 0x98);
};

GT_STRUCT(Object_088AE77C_record_advance, 0x2ac) {
    GT_STRUCT_BEGIN(Object_088AE77C_record_advance, 0x2ac)
    GT_MEMBER(Object_088AB868_2, f284, 0x284);
};

GT_STRUCT(Object_088AE77C_record_entry, 0x6c) {
    GT_STRUCT_BEGIN(Object_088AE77C_record_entry, 0x6c)
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
};

GT_STRUCT(Object_088AECC8_link, 0xc) {
    GT_STRUCT_BEGIN(Object_088AECC8_link, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088AEFD4_1, 0x38) {
    GT_STRUCT_BEGIN(Object_088AEFD4_1, 0x38)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32[6], f10, 0x10);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088AF0B0_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088AF0B0_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088AF0B0_1, 0x38) {
    GT_STRUCT_BEGIN(Object_088AF0B0_1, 0x38)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088AF0F8, 0x24) {
    GT_STRUCT_BEGIN(Object_088AF0F8, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, element_count, 0x4);
    GT_MEMBER(Ptr<u32>, element_pointers, 0x8);
    GT_MEMBER(Ptr<Object_088ABCA8_1>, pose_array, 0xc);
    GT_MEMBER(Ptr<Object_088AB42C>, record_array, 0x10);
    GT_MEMBER(u32, source_object, 0x14);
    GT_MEMBER(u32, callback, 0x18);
    GT_MEMBER(Ptr<Object_08891080_2>, user_data, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_088AF108_block, 0x444) {
    GT_STRUCT_BEGIN(Object_088AF108_block, 0x444)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_088AB42C, elements, 0x4);
};

GT_STRUCT(Object_088AF28C_result, 0x440) {
    GT_STRUCT_BEGIN(Object_088AF28C_result, 0x440)
    GT_MEMBER(u32, f3F8, 0x3f8);
    GT_MEMBER(Ptr<Car>, f3FC, 0x3fc);
    GT_MEMBER(u8, f439, 0x439);
    GT_MEMBER(u8, f43A, 0x43a);
    GT_MEMBER(u8, f43E, 0x43e);
};

GT_STRUCT(Object_088AF334, 0x14) {
    GT_STRUCT_BEGIN(Object_088AF334, 0x14)
    GT_MEMBER(u32, entries, 0x10);
};

GT_STRUCT(Object_088AF334_entry, 0x43f) {
    GT_STRUCT_BEGIN(Object_088AF334_entry, 0x43f)
    GT_MEMBER(u8, f43E, 0x43e);
};

GT_STRUCT(Object_088AFB34, 0x2c) {
    GT_STRUCT_BEGIN(Object_088AFB34, 0x2c)
    GT_MEMBER(Ptr<Object_08BA3C50_answer>, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088AFB3C_next, 0xc) {
    GT_STRUCT_BEGIN(Object_088AFB3C_next, 0xc)
    GT_MEMBER(Ptr<Object_088AFB3C_next_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088AFB3C_next_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088AFB3C_next_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088AFBA4, 0x16c) {
    GT_STRUCT_BEGIN(Object_088AFBA4, 0x16c)
    GT_MEMBER(u32, state, 0x4);
    GT_MEMBER(Ptr<Object_08AC0248_1>, child, 0x8);
    GT_MEMBER(u8, shutdown_flag, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, voice_active, 0xe);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, weak_object, 0x20);
    GT_MEMBER(Ptr<Object_08BAF680_control>, control, 0x24);
    GT_MEMBER(u32, base, 0x28);
    GT_MEMBER(Ptr<Object_08BAF064_block>, block, 0x2c);
    GT_MEMBER(u32, method_offset, 0x30);
    GT_MEMBER(u32, selector, 0x34);
    GT_MEMBER(u32, handler, 0x38);
    GT_MEMBER(Ptr<Object_08909FC8>, program, 0x40);
    GT_MEMBER(u32, stack, 0x44);
    GT_MEMBER(Object_088B0818_2, pending_entry, 0x48);
    GT_MEMBER(u32, handle, 0x50);
    GT_MEMBER(u32, block_id, 0x54);
    GT_MEMBER(Object_088B0AA0, voice_data, 0x58);
    GT_MEMBER(Object_08BD8780_from, source, 0x7c);
    GT_MEMBER(u32, body_size, 0xe4);
    GT_MEMBER(u32, reserve, 0xe8);
    GT_MEMBER(Object_08909FC8_1, body, 0x13c);
    GT_MEMBER(Object_08909FC8_1, f144, 0x144);
    GT_MEMBER(Object_08909FC8_1, f14C, 0x14c);
    GT_MEMBER(Object_08909FC8_1, f154, 0x154);
    GT_MEMBER(Object_08909FC8_1, f15C, 0x15c);
    GT_MEMBER(Object_08BAEF98, f168, 0x168);
};

GT_STRUCT(Object_088AFBA4_150, 0x4) {
    GT_STRUCT_BEGIN(Object_088AFBA4_150, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088AFBA4_owner_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_088AFBA4_owner_v2, 0xc)
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2_0>, f0, 0x0);
    GT_MEMBER(Object_0890F1C0_address, use_count, 0x4);
    GT_MEMBER(Object_0890F1C0_address, f8, 0x8);
};

GT_STRUCT(Object_088AFBA4_owner_v2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088AFBA4_owner_v2_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088AFBA4_resolved, 0x8) {
    GT_STRUCT_BEGIN(Object_088AFBA4_resolved, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, payload, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, owner, 0x4);
};

GT_STRUCT(Object_088AFBA4_resolved2, 0x8) {
    GT_STRUCT_BEGIN(Object_088AFBA4_resolved2, 0x8)
    GT_MEMBER(Ptr<Object_089625E0>, payload, 0x0);
    GT_MEMBER(u32, owner, 0x4);
};

GT_STRUCT(Object_088AFBA4_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088AFBA4_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BAEF98, shared_pointer, 0x4);
};

GT_STRUCT(Object_088AFBA4_slot2, 0x8) {
    GT_STRUCT_BEGIN(Object_088AFBA4_slot2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BAEF98, shared_pointer, 0x4);
};

}  // namespace gt::game
