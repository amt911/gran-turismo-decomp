// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08960A48, 0x10) {
    GT_STRUCT_BEGIN(Object_08960A48, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08960D4C_a, 0x100) {
    GT_STRUCT_BEGIN(Object_08960D4C_a, 0x100)
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, fF8, 0xf8);
    GT_MEMBER(float, fFC, 0xfc);
};

GT_STRUCT(Object_08960EF0_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_08960EF0_entry, 0x50)
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08960FFC, 0x10) {
    GT_STRUCT_BEGIN(Object_08960FFC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08961010, 0x10) {
    GT_STRUCT_BEGIN(Object_08961010, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08961024, 0x10) {
    GT_STRUCT_BEGIN(Object_08961024, 0x10)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0896108C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_0896108C_1, 0x10)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0896108C_last, 0x4) {
    GT_STRUCT_BEGIN(Object_0896108C_last, 0x4)
    GT_MEMBER(Ptr<Object_088A7F1C_table>, f0, 0x0);
};

GT_STRUCT(Object_089612E4, 0x10) {
    GT_STRUCT_BEGIN(Object_089612E4, 0x10)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089613A8_entry, 0x5) {
    GT_STRUCT_BEGIN(Object_089613A8_entry, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_089613A8_node, 0x10) {
    GT_STRUCT_BEGIN(Object_089613A8_node, 0x10)
    GT_MEMBER(Ptr<Object_089613A8_node>, f0, 0x0);
    GT_MEMBER(Object_089613A8_entry, f8, 0x8);
};

GT_STRUCT(Object_089613A8_node_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_089613A8_node_v2, 0x10)
    GT_MEMBER(Ptr<Object_088FC214_1>, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_0896147C, 0x4c) {
    GT_STRUCT_BEGIN(Object_0896147C, 0x4c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u8, f48, 0x48);
};

GT_STRUCT(Object_089614D8, 0x18) {
    GT_STRUCT_BEGIN(Object_089614D8, 0x18)
    GT_MEMBER(Ptr<Object_089614D8_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_089614D8_dropped>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_089614D8_dropped>, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_089614D8_0, 0xc) {
    GT_STRUCT_BEGIN(Object_089614D8_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089614D8_dropped, 0xc) {
    GT_STRUCT_BEGIN(Object_089614D8_dropped, 0xc)
    GT_MEMBER(Ptr<Object_089614D8_dropped_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089614D8_dropped_0, 0x10) {
    GT_STRUCT_BEGIN(Object_089614D8_dropped_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0896167C, 0x14) {
    GT_STRUCT_BEGIN(Object_0896167C, 0x14)
    GT_MEMBER(Ptr<Object_0896167C_0>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_0896167C_cur>, f10, 0x10);
};

GT_STRUCT(Object_0896167C_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0896167C_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0896167C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0896167C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0896167C_cur>, f4, 0x4);
};

GT_STRUCT(Object_0896167C_cur, 0xc) {
    GT_STRUCT_BEGIN(Object_0896167C_cur, 0xc)
    GT_MEMBER(Ptr<Object_0896167C_cur_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0896167C_cur_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0896167C_cur_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08961784_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08961784_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08961784, 0x4c) {
    GT_STRUCT_BEGIN(Object_08961784, 0x4c)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Object_08961784_slot, f44, 0x44);
    GT_MEMBER(u8, f48, 0x48);
};

GT_STRUCT(Object_08961928_6, 0x8) {
    GT_STRUCT_BEGIN(Object_08961928_6, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08961EF0_owner, 0xf0) {
    GT_STRUCT_BEGIN(Object_08961EF0_owner, 0xf0)
    GT_MEMBER(Object_08ACD404_1, f0, 0x0);
};

GT_STRUCT(Object_08961EF0_pair_argument, 0x8) {
    GT_STRUCT_BEGIN(Object_08961EF0_pair_argument, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08962520, 0xc) {
    GT_STRUCT_BEGIN(Object_08962520, 0xc)
    GT_MEMBER(Ptr<Object_08962520_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08962520_second>, f8, 0x8);
};

GT_STRUCT(Object_08962520_first, 0x15c) {
    GT_STRUCT_BEGIN(Object_08962520_first, 0x15c)
    GT_MEMBER(Object_08B2C2E0, f8, 0x8);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(Object_08ACD404_1, f6C, 0x6c);
};

GT_STRUCT(Object_08962520_second, 0x130) {
    GT_STRUCT_BEGIN(Object_08962520_second, 0x130)
    GT_MEMBER(Object_08BE3B38, f8, 0x8);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Object_08ACD404_1, f40, 0x40);
};

GT_STRUCT(Object_089625E0, 0x130) {
    GT_STRUCT_BEGIN(Object_089625E0, 0x130)
    GT_MEMBER(Object_08BE3BD0, f8, 0x8);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Object_08ACD404_1, f40, 0x40);
};

GT_STRUCT(Object_089626C8_first_content, 0x68) {
    GT_STRUCT_BEGIN(Object_089626C8_first_content, 0x68)
    GT_MEMBER(Object_08B2C2E0, f8, 0x8);
};

GT_STRUCT(Object_089626C8_given, 0x4) {
    GT_STRUCT_BEGIN(Object_089626C8_given, 0x4)
    GT_MEMBER(Ptr<Object_089626C8_second_content>, f0, 0x0);
};

GT_STRUCT(Object_089626C8_given_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_089626C8_given_v2, 0x4)
    GT_MEMBER(Ptr<Object_089626C8_first_content>, f0, 0x0);
};

GT_STRUCT(Object_089626C8_second_content, 0x10) {
    GT_STRUCT_BEGIN(Object_089626C8_second_content, 0x10)
    GT_MEMBER(Object_08BE3B38, f8, 0x8);
};

GT_STRUCT(Object_0896275C_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0896275C_table, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089628B0, 0x12c) {
    GT_STRUCT_BEGIN(Object_089628B0, 0x12c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BE3F0C, f8, 0x8);
};

GT_STRUCT(Object_08962918, 0x12c) {
    GT_STRUCT_BEGIN(Object_08962918, 0x12c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08962A20_block>, f4, 0x4);
    GT_MEMBER(Object_08BE3F0C, f8, 0x8);
};

GT_STRUCT(Object_08962980, 0x12c) {
    GT_STRUCT_BEGIN(Object_08962980, 0x12c)
    GT_MEMBER(Ptr<Object_08962980_block>, f4, 0x4);
    GT_MEMBER(Object_08BE3F0C, f8, 0x8);
};

GT_STRUCT(Object_08962980_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08962980_block, 0x4)
    GT_MEMBER(Ptr<Object_08962980_table>, f0, 0x0);
};

GT_STRUCT(Object_08962980_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08962980_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08962A20_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08962A20_block, 0x4)
    GT_MEMBER(Ptr<Object_08962A20_table>, f0, 0x0);
};

GT_STRUCT(Object_08962A20_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08962A20_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08962AC0, 0x10) {
    GT_STRUCT_BEGIN(Object_08962AC0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08962AC0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08962AC0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08962AC0_answer_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08962AC0_answer_2, 0x8)
    GT_MEMBER(Ptr<Object_089625E0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0896301C, 0x10) {
    GT_STRUCT_BEGIN(Object_0896301C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0896301C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0896301C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0896301C_temporary_assign, 0x8) {
    GT_STRUCT_BEGIN(Object_0896301C_temporary_assign, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08963418_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08963418_slot, 0x4)
    GT_MEMBER(Ptr<Object_08963418_local_block>, f0, 0x0);
};

GT_STRUCT(Object_08963418_slot_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08963418_slot_v2, 0x4)
    GT_MEMBER(Ptr<Object_08963418_local_block>, f0, 0x0);
};

GT_STRUCT(Object_08963418, 0x10) {
    GT_STRUCT_BEGIN(Object_08963418, 0x10)
    GT_MEMBER(u32[1], f0, 0x0);
    GT_MEMBER(Object_08963418_slot, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08963418_slot_v2, fC, 0xc);
};

GT_STRUCT(Object_08963418_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08963418_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08963418_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08963418_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08963418_local_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08963418_local_block, 0xc)
    GT_MEMBER(Ptr<Object_08963418_local_block_0>, f0, 0x0);
    GT_MEMBER(Object_08963418_address, f4, 0x4);
    GT_MEMBER(Object_08963418_address, f8, 0x8);
};

GT_STRUCT(Object_08963418_local_block_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08963418_local_block_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08963814, 0x10) {
    GT_STRUCT_BEGIN(Object_08963814, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08963814_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08963814_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08963814_block, 0x18) {
    GT_STRUCT_BEGIN(Object_08963814_block, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_089625E0>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08963814_holder_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08963814_holder_v2, 0x8)
    GT_MEMBER(Ptr<Object_089625E0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08963D84_D8, 0xc) {
    GT_STRUCT_BEGIN(Object_08963D84_D8, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08963D84, 0x280) {
    GT_STRUCT_BEGIN(Object_08963D84, 0x280)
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
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(Object_08963D84_D8[32], fD8, 0xd8);
    GT_MEMBER(u32, f258, 0x258);
    GT_MEMBER(u32, f25C, 0x25c);
    GT_MEMBER(u8, f260, 0x260);
    GT_MEMBER(u32, f264, 0x264);
    GT_MEMBER(u32, f268, 0x268);
    GT_MEMBER(u32, f26C, 0x26c);
    GT_MEMBER(u8, f270, 0x270);
    GT_MEMBER(u32, f274, 0x274);
    GT_MEMBER(u32, f278, 0x278);
    GT_MEMBER(u32, f27C, 0x27c);
};

GT_STRUCT(Object_0896429C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0896429C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0896432C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0896432C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089643BC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089643BC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0896444C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0896444C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0896444C_manager, 0x1c) {
    GT_STRUCT_BEGIN(Object_0896444C_manager, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089644E4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089644E4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089645C4, 0x4) {
    GT_STRUCT_BEGIN(Object_089645C4, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08964B48_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08964B48_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0896545C, 0x20) {
    GT_STRUCT_BEGIN(Object_0896545C, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08965544, 0x4) {
    GT_STRUCT_BEGIN(Object_08965544, 0x4)
    GT_MEMBER(Ptr<Object_08965544_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08965544_vtable, 0x11c) {
    GT_STRUCT_BEGIN(Object_08965544_vtable, 0x11c)
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_089656A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089656A4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08965710_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08965710_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089658F0, 0x24) {
    GT_STRUCT_BEGIN(Object_089658F0, 0x24)
    GT_MEMBER(Ptr<Object_089658F0_result>, f20, 0x20);
};

GT_STRUCT(Object_089658F0_record, 0x13c) {
    GT_STRUCT_BEGIN(Object_089658F0_record, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

GT_STRUCT(Object_089658F0_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089658F0_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08965984, 0x2c) {
    GT_STRUCT_BEGIN(Object_08965984, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08965B24, 0x34) {
    GT_STRUCT_BEGIN(Object_08965B24, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08965BE0, 0x13c) {
    GT_STRUCT_BEGIN(Object_08965BE0, 0x13c)
    GT_MEMBER(Ptr<Object_08965BE0_0>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(Ptr<Object_08966CF0_block>, f80, 0x80);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(Ptr<Object_08808D54>, fF4, 0xf4);
    GT_MEMBER(Ptr<Object_08808D54>, f120, 0x120);
    GT_MEMBER(Ptr<Object_08808D54>, f124, 0x124);
    GT_MEMBER(Ptr<Object_08808D54>, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, f138, 0x138);
};

GT_STRUCT(Object_08965BE0_0, 0x198) {
    GT_STRUCT_BEGIN(Object_08965BE0_0, 0x198)
    GT_MEMBER(u32, f194, 0x194);
};

GT_STRUCT(Object_08965BE8, 0xe8) {
    GT_STRUCT_BEGIN(Object_08965BE8, 0xe8)
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_08965D88, 0x98) {
    GT_STRUCT_BEGIN(Object_08965D88, 0x98)
    GT_MEMBER(Object_089B8F38, f84, 0x84);
};

GT_STRUCT(Object_08965D98, 0xe4) {
    GT_STRUCT_BEGIN(Object_08965D98, 0xe4)
    GT_MEMBER(Ptr<Object_08965D98>, f50, 0x50);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08965DA0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08965DA0_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08965DA0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08965DA0_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08965DA0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08965DA0_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08965DF8, 0xe8) {
    GT_STRUCT_BEGIN(Object_08965DF8, 0xe8)
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_08965ED4, 0xe0) {
    GT_STRUCT_BEGIN(Object_08965ED4, 0xe0)
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, fDC, 0xdc);
};

GT_STRUCT(Object_08966040, 0xe4) {
    GT_STRUCT_BEGIN(Object_08966040, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089660A0, 0x10c) {
    GT_STRUCT_BEGIN(Object_089660A0, 0x10c)
    GT_MEMBER(Ptr<Object_089660A0_table>, f0, 0x0);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_089660A0_table, 0x248) {
    GT_STRUCT_BEGIN(Object_089660A0_table, 0x248)
    GT_MEMBER(u32, f20C, 0x20c);
    GT_MEMBER(u32, f244, 0x244);
};

GT_STRUCT(Object_089660C0, 0x4) {
    GT_STRUCT_BEGIN(Object_089660C0, 0x4)
    GT_MEMBER(Ptr<Object_089660C0_table>, f0, 0x0);
};

GT_STRUCT(Object_089660C0_table, 0x218) {
    GT_STRUCT_BEGIN(Object_089660C0_table, 0x218)
    GT_MEMBER(u32, f214, 0x214);
};

GT_STRUCT(Object_089660F4_owner, 0x13c) {
    GT_STRUCT_BEGIN(Object_089660F4_owner, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

GT_STRUCT(Object_0896615C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896615C, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08966878_1E8, 0x8) {
    GT_STRUCT_BEGIN(Object_08966878_1E8, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08966878, 0x22c) {
    GT_STRUCT_BEGIN(Object_08966878, 0x22c)
    GT_MEMBER(Ptr<Object_08966878_0>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_08966878_object>, f80, 0x80);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(Object_08A75DB8, f100, 0x100);
    GT_MEMBER(Object_089F7BD4_1, f10C, 0x10c);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(u32, f1A8, 0x1a8);
    GT_MEMBER(u32, f1AC, 0x1ac);
    GT_MEMBER(u32, f1B0, 0x1b0);
    GT_MEMBER(u32, f1C0, 0x1c0);
    GT_MEMBER(u32, f1C4, 0x1c4);
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(float, f1CC, 0x1cc);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u32, f1E0, 0x1e0);
    GT_MEMBER(u32, f1E4, 0x1e4);
    GT_MEMBER(Object_08966878_1E8[1], f1E8, 0x1e8);
    GT_MEMBER(float, f1F0, 0x1f0);
    GT_MEMBER(float, f1F4, 0x1f4);
    GT_MEMBER(float, f1F8, 0x1f8);
    GT_MEMBER(float, f1FC, 0x1fc);
    GT_MEMBER(float, f200, 0x200);
    GT_MEMBER(float, f204, 0x204);
    GT_MEMBER(u8, f208, 0x208);
    GT_MEMBER(u8, f209, 0x209);
    GT_MEMBER(u8, f20A, 0x20a);
    GT_MEMBER(u8, f20B, 0x20b);
    GT_MEMBER(u32, f224, 0x224);
    GT_MEMBER(u32, f228, 0x228);
};

GT_STRUCT(Object_08966878_0, 0x234) {
    GT_STRUCT_BEGIN(Object_08966878_0, 0x234)
    GT_MEMBER(u32, f230, 0x230);
};

GT_STRUCT(Object_08966878_object, 0x34) {
    GT_STRUCT_BEGIN(Object_08966878_object, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08966BF0_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_08966BF0_answer, 0x18)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08966C70_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08966C70_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08966C70_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08966C70_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08966CF0_block, 0x34) {
    GT_STRUCT_BEGIN(Object_08966CF0_block, 0x34)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u16, f2C, 0x2c);
    GT_MEMBER(u16, f2E, 0x2e);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08966DA4, 0x164) {
    GT_STRUCT_BEGIN(Object_08966DA4, 0x164)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_08966DA4_80>, f80, 0x80);
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(Ptr<Object_08808D54>, fF4, 0xf4);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(float, f124, 0x124);
    GT_MEMBER(float, f128, 0x128);
    GT_MEMBER(Object_088219F8, f12C, 0x12c);
    GT_MEMBER(Object_088219F8, f138, 0x138);
    GT_MEMBER(Object_088219F8, f144, 0x144);
    GT_MEMBER(Object_088219F8, f150, 0x150);
    GT_MEMBER(u32, f15C, 0x15c);
    GT_MEMBER(u32, f160, 0x160);
};

GT_STRUCT(Object_08966DA4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08966DA4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08966DA4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08966DA4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08966DA4_80, 0x10) {
    GT_STRUCT_BEGIN(Object_08966DA4_80, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089673F4, 0xe8) {
    GT_STRUCT_BEGIN(Object_089673F4, 0xe8)
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_0896740C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896740C, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08967420, 0xe4) {
    GT_STRUCT_BEGIN(Object_08967420, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896745C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896745C, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08967470, 0xe4) {
    GT_STRUCT_BEGIN(Object_08967470, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089674BC, 0x4) {
    GT_STRUCT_BEGIN(Object_089674BC, 0x4)
    GT_MEMBER(Ptr<Object_089674BC_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089674BC_vtable, 0x1b0) {
    GT_STRUCT_BEGIN(Object_089674BC_vtable, 0x1b0)
    GT_MEMBER(u32, f1AC, 0x1ac);
};

GT_STRUCT(Object_089674D8, 0x4) {
    GT_STRUCT_BEGIN(Object_089674D8, 0x4)
    GT_MEMBER(Ptr<Object_089674D8_table>, f0, 0x0);
};

GT_STRUCT(Object_089674D8_table, 0x1b8) {
    GT_STRUCT_BEGIN(Object_089674D8_table, 0x1b8)
    GT_MEMBER(u32, f1B4, 0x1b4);
};

GT_STRUCT(Object_089674F0, 0x0) {
    GT_STRUCT_BEGIN(Object_089674F0, 0x0)
};

GT_STRUCT(Object_089674F8, 0x0) {
    GT_STRUCT_BEGIN(Object_089674F8, 0x0)
};

GT_STRUCT(Object_08967500, 0x0) {
    GT_STRUCT_BEGIN(Object_08967500, 0x0)
};

GT_STRUCT(Object_08967508, 0xc8) {
    GT_STRUCT_BEGIN(Object_08967508, 0xc8)
    GT_MEMBER(float, fC4, 0xc4);
};

GT_STRUCT(Object_08967510, 0xe4) {
    GT_STRUCT_BEGIN(Object_08967510, 0xe4)
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08967528, 0x0) {
    GT_STRUCT_BEGIN(Object_08967528, 0x0)
};

GT_STRUCT(Object_08967574, 0xd4) {
    GT_STRUCT_BEGIN(Object_08967574, 0xd4)
    GT_MEMBER(Ptr<Object_08967574_object>, fD0, 0xd0);
};

GT_STRUCT(Object_08967574_object, 0x24) {
    GT_STRUCT_BEGIN(Object_08967574_object, 0x24)
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_0896758C, 0xd4) {
    GT_STRUCT_BEGIN(Object_0896758C, 0xd4)
    GT_MEMBER(Ptr<Object_0896758C_result>, fD0, 0xd0);
};

GT_STRUCT(Object_0896758C_result, 0x24) {
    GT_STRUCT_BEGIN(Object_0896758C_result, 0x24)
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_089675A0, 0x94) {
    GT_STRUCT_BEGIN(Object_089675A0, 0x94)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_089B8804, f78, 0x78);
};

GT_STRUCT(Object_089675C8_source, 0x8) {
    GT_STRUCT_BEGIN(Object_089675C8_source, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968544, 0xe4) {
    GT_STRUCT_BEGIN(Object_08968544, 0xe4)
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896855C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896855C, 0xe4)
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08968574, 0xe4) {
    GT_STRUCT_BEGIN(Object_08968574, 0xe4)
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896858C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896858C, 0xe4)
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089685A4, 0xe4) {
    GT_STRUCT_BEGIN(Object_089685A4, 0xe4)
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089685D4, 0xe4) {
    GT_STRUCT_BEGIN(Object_089685D4, 0xe4)
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089685EC, 0xe4) {
    GT_STRUCT_BEGIN(Object_089685EC, 0xe4)
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08968604, 0xa8) {
    GT_STRUCT_BEGIN(Object_08968604, 0xa8)
    GT_MEMBER(float, fA4, 0xa4);
};

GT_STRUCT(Object_0896860C, 0xac) {
    GT_STRUCT_BEGIN(Object_0896860C, 0xac)
    GT_MEMBER(float, fA8, 0xa8);
};

GT_STRUCT(Object_08968614, 0xb0) {
    GT_STRUCT_BEGIN(Object_08968614, 0xb0)
    GT_MEMBER(float, fAC, 0xac);
};

GT_STRUCT(Object_0896861C, 0xb4) {
    GT_STRUCT_BEGIN(Object_0896861C, 0xb4)
    GT_MEMBER(float, fB0, 0xb0);
};

GT_STRUCT(Object_08968624, 0xb8) {
    GT_STRUCT_BEGIN(Object_08968624, 0xb8)
    GT_MEMBER(float, fB4, 0xb4);
};

GT_STRUCT(Object_08968634, 0xe4) {
    GT_STRUCT_BEGIN(Object_08968634, 0xe4)
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08968634_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968634_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968658, 0xc0) {
    GT_STRUCT_BEGIN(Object_08968658, 0xc0)
    GT_MEMBER(float, fBC, 0xbc);
};

GT_STRUCT(Object_08968660, 0xc4) {
    GT_STRUCT_BEGIN(Object_08968660, 0xc4)
    GT_MEMBER(float, fC0, 0xc0);
};

GT_STRUCT(Object_08968668, 0x184) {
    GT_STRUCT_BEGIN(Object_08968668, 0x184)
    GT_MEMBER(Ptr<Object_089BC2CC_table>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Ptr<Object_089BD330_group>, f44, 0x44);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(u32, f134, 0x134);
    GT_MEMBER(Object_08BF5ADC, f13C, 0x13c);
    GT_MEMBER(Ptr<Object_08808D54>, f144, 0x144);
    GT_MEMBER(Ptr<Object_0897E2E0>, f148, 0x148);
    GT_MEMBER(u32, f14C, 0x14c);
    GT_MEMBER(u32, f150, 0x150);
    GT_MEMBER(u32, f15C, 0x15c);
    GT_MEMBER(Object_08BF7980, f16C, 0x16c);
};

GT_STRUCT(Object_089688BC, 0x10) {
    GT_STRUCT_BEGIN(Object_089688BC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089688BC_1, 0xd4) {
    GT_STRUCT_BEGIN(Object_089688BC_1, 0xd4)
    GT_MEMBER(Ptr<Object_089688BC_source>, fD0, 0xd0);
};

GT_STRUCT(Object_089688BC_source, 0x20) {
    GT_STRUCT_BEGIN(Object_089688BC_source, 0x20)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08968C38, 0xe4) {
    GT_STRUCT_BEGIN(Object_08968C38, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08968DE4, 0xe8) {
    GT_STRUCT_BEGIN(Object_08968DE4, 0xe8)
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_08968ED8, 0x23c) {
    GT_STRUCT_BEGIN(Object_08968ED8, 0x23c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Ptr<Object_089E0620_current>, f210, 0x210);
    GT_MEMBER(u32, f224, 0x224);
    GT_MEMBER(u32, f228, 0x228);
    GT_MEMBER(u32, f22C, 0x22c);
    GT_MEMBER(u8, f230, 0x230);
    GT_MEMBER(float, f234, 0x234);
};

GT_STRUCT(Object_08968ED8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968ED8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968EFC, 0xe4) {
    GT_STRUCT_BEGIN(Object_08968EFC, 0xe4)
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08968EFC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968EFC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968F20_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968F20_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968F44, 0x10) {
    GT_STRUCT_BEGIN(Object_08968F44, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08968F44_1, 0xd4) {
    GT_STRUCT_BEGIN(Object_08968F44_1, 0xd4)
    GT_MEMBER(Ptr<Object_08968F44_source>, fD0, 0xd0);
};

GT_STRUCT(Object_08968F44_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08968F44_source, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08968F98, 0x34) {
    GT_STRUCT_BEGIN(Object_08968F98, 0x34)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08969064, 0xd4) {
    GT_STRUCT_BEGIN(Object_08969064, 0xd4)
    GT_MEMBER(Ptr<Object_08965B24>, fD0, 0xd0);
};

GT_STRUCT(Object_08969064_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08969064_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089690E4, 0xd4) {
    GT_STRUCT_BEGIN(Object_089690E4, 0xd4)
    GT_MEMBER(Ptr<Object_08965B24>, fD0, 0xd0);
};

GT_STRUCT(Object_089690E4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089690E4_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08969198_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08969198_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08969330, 0xe4) {
    GT_STRUCT_BEGIN(Object_08969330, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089693E8, 0xe4) {
    GT_STRUCT_BEGIN(Object_089693E8, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08969438_object, 0xa0) {
    GT_STRUCT_BEGIN(Object_08969438_object, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_089699D8, 0x1e0) {
    GT_STRUCT_BEGIN(Object_089699D8, 0x1e0)
    GT_MEMBER(Ptr<Object_089699D8_0>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_08998838_entry>, f90, 0x90);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Object_089B8F38, fE8, 0xe8);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(Ptr<Object_08A0E918>, f118, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(float, f124, 0x124);
    GT_MEMBER(float, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(Ptr<Object_08997D38_answer>, f130, 0x130);
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, f138, 0x138);
    GT_MEMBER(float, f13C, 0x13c);
    GT_MEMBER(float, f140, 0x140);
    GT_MEMBER(float, f144, 0x144);
    GT_MEMBER(float, f148, 0x148);
    GT_MEMBER(float, f14C, 0x14c);
    GT_MEMBER(Object_08998838_source, f150, 0x150);
    GT_MEMBER(u32, f174, 0x174);
    GT_MEMBER(float, f178, 0x178);
    GT_MEMBER(u32, f17C, 0x17c);
    GT_MEMBER(u32, f180, 0x180);
    GT_MEMBER(u32, f184, 0x184);
    GT_MEMBER(float, f188, 0x188);
    GT_MEMBER(u32, f18C, 0x18c);
    GT_MEMBER(u32, f19C, 0x19c);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(u32, f1A8, 0x1a8);
    GT_MEMBER(u32, f1B8, 0x1b8);
    GT_MEMBER(u32, f1BC, 0x1bc);
    GT_MEMBER(u32, f1C0, 0x1c0);
    GT_MEMBER(u32, f1C4, 0x1c4);
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1CC, 0x1cc);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u32, f1D4, 0x1d4);
    GT_MEMBER(u32, f1D8, 0x1d8);
    GT_MEMBER(u8, f1DC, 0x1dc);
};

GT_STRUCT(Object_089699D8_0, 0x24c) {
    GT_STRUCT_BEGIN(Object_089699D8_0, 0x24c)
    GT_MEMBER(u32, f248, 0x248);
};

GT_STRUCT(Object_089699D8_168, 0x10) {
    GT_STRUCT_BEGIN(Object_089699D8_168, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float[2], f8, 0x8);
};

GT_STRUCT(Object_08969B48, 0x204) {
    GT_STRUCT_BEGIN(Object_08969B48, 0x204)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A7805C_block>, f10, 0x10);
    GT_MEMBER(Object_0897D5D0, f38, 0x38);
    GT_MEMBER(Object_0898D5A0_vec_b, f1BC, 0x1bc);
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1CC, 0x1cc);
    GT_MEMBER(Object_0898D5A0_vec_a, f1D4, 0x1d4);
    GT_MEMBER(u32, f1E0, 0x1e0);
    GT_MEMBER(u32, f1E4, 0x1e4);
    GT_MEMBER(u8, f1E8, 0x1e8);
    GT_MEMBER(u8, f1E9, 0x1e9);
    GT_MEMBER(u8, f1EA, 0x1ea);
    GT_MEMBER(u8, f1EB, 0x1eb);
    GT_MEMBER(float, f1EC, 0x1ec);
    GT_MEMBER(float, f1F0, 0x1f0);
    GT_MEMBER(u32, f1F4, 0x1f4);
};

GT_STRUCT(Object_0896A040, 0xf8) {
    GT_STRUCT_BEGIN(Object_0896A040, 0xf8)
    GT_MEMBER(Ptr<Object_0896A040_0>, f0, 0x0);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_0896A040_0, 0x1a0) {
    GT_STRUCT_BEGIN(Object_0896A040_0, 0x1a0)
    GT_MEMBER(u32, f19C, 0x19c);
};

GT_STRUCT(Object_0896B0A8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_0896B0A8_result, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_0896B0E4_owner, 0x150) {
    GT_STRUCT_BEGIN(Object_0896B0E4_owner, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_0896B0E4_result, 0x34) {
    GT_STRUCT_BEGIN(Object_0896B0E4_result, 0x34)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(s16[4], f28, 0x28);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0896B164, 0x8) {
    GT_STRUCT_BEGIN(Object_0896B164, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0896B164_1, 0xc4) {
    GT_STRUCT_BEGIN(Object_0896B164_1, 0xc4)
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC0, 0xc0);
};

GT_STRUCT(Object_0896B1F0, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896B1F0, 0xe4)
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896B1F0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0896B1F0_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0896B260, 0x10) {
    GT_STRUCT_BEGIN(Object_0896B260, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0896B324, 0xd4) {
    GT_STRUCT_BEGIN(Object_0896B324, 0xd4)
    GT_MEMBER(u32, fD0, 0xd0);
};

GT_STRUCT(Object_0896B4D4, 0xd4) {
    GT_STRUCT_BEGIN(Object_0896B4D4, 0xd4)
    GT_MEMBER(u32, fD0, 0xd0);
};

GT_STRUCT(Object_0896B700, 0xc4) {
    GT_STRUCT_BEGIN(Object_0896B700, 0xc4)
    GT_MEMBER(float, fC0, 0xc0);
};

GT_STRUCT(Object_0896B750, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896B750, 0xe4)
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896B7AC_c, 0x34) {
    GT_STRUCT_BEGIN(Object_0896B7AC_c, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0896B97C, 0xc0) {
    GT_STRUCT_BEGIN(Object_0896B97C, 0xc0)
    GT_MEMBER(float, fBC, 0xbc);
};

GT_STRUCT(Object_0896B9CC, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896B9CC, 0xe4)
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896BA38, 0x68) {
    GT_STRUCT_BEGIN(Object_0896BA38, 0x68)
    GT_MEMBER(Ptr<Object_0896BA38_0>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_089BBB3C_second>, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_0896BA38_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_0896BA38_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_0896BA38_object, 0x18) {
    GT_STRUCT_BEGIN(Object_0896BA38_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0896BABC, 0xe8) {
    GT_STRUCT_BEGIN(Object_0896BABC, 0xe8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(Object_089B8804, f84, 0x84);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(Ptr<Object_08968F98>, fD0, 0xd0);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_0896D65C, 0x0) {
    GT_STRUCT_BEGIN(Object_0896D65C, 0x0)
};

GT_STRUCT(Object_0896D850_owner, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896D850_owner, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896DBC4_object, 0x94) {
    GT_STRUCT_BEGIN(Object_0896DBC4_object, 0x94)
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_0896DC4C_object, 0x98) {
    GT_STRUCT_BEGIN(Object_0896DC4C_object, 0x98)
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_0896DFCC_object, 0x94) {
    GT_STRUCT_BEGIN(Object_0896DFCC_object, 0x94)
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_0896DFCC_object_v2, 0xa0) {
    GT_STRUCT_BEGIN(Object_0896DFCC_object_v2, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_0896E614_vector, 0x1c) {
    GT_STRUCT_BEGIN(Object_0896E614_vector, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0896E9F4_1, 0x4c4) {
    GT_STRUCT_BEGIN(Object_0896E9F4_1, 0x4c4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A7A3D4_answer>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_089BBB3C_second>, f3C, 0x3c);
    GT_MEMBER(Object_08A6A23C_1, f58, 0x58);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(Ptr<Object_0896E9F4_source_block>, f80, 0x80);
    GT_MEMBER(Ptr<Object_0896E9F4_node>, f90, 0x90);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(Object_08A0A12C_1, fE8, 0xe8);
    GT_MEMBER(Object_0898449C_1, fF0, 0xf0);
    GT_MEMBER(u32, f1E0, 0x1e0);
    GT_MEMBER(u32, f1E4, 0x1e4);
    GT_MEMBER(u8, f1E9, 0x1e9);
    GT_MEMBER(Ptr<Object_0898DC1C_first>, f220, 0x220);
    GT_MEMBER(u32, f224, 0x224);
    GT_MEMBER(Object_08A13784_1, f22C, 0x22c);
    GT_MEMBER(Object_089EDA30_1, f264, 0x264);
};

GT_STRUCT(Object_0896E9F4_b, 0x58) {
    GT_STRUCT_BEGIN(Object_0896E9F4_b, 0x58)
    GT_MEMBER(Ptr<Object_0896E9F4_b>, f54, 0x54);
};

GT_STRUCT(Object_0896E9F4_current, 0x2c) {
    GT_STRUCT_BEGIN(Object_0896E9F4_current, 0x2c)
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
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_0896E9F4_node, 0x58) {
    GT_STRUCT_BEGIN(Object_0896E9F4_node, 0x58)
    GT_MEMBER(Ptr<Object_0896E9F4_node>, f54, 0x54);
};

GT_STRUCT(Object_0896E9F4_other_inner, 0x10) {
    GT_STRUCT_BEGIN(Object_0896E9F4_other_inner, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0896E9F4_source_block, 0x32) {
    GT_STRUCT_BEGIN(Object_0896E9F4_source_block, 0x32)
    GT_MEMBER(u16, f30, 0x30);
};

GT_STRUCT(Object_0896E9F4_target_block, 0x32) {
    GT_STRUCT_BEGIN(Object_0896E9F4_target_block, 0x32)
    GT_MEMBER(u16, f30, 0x30);
};

GT_STRUCT(Object_0896ED94, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896ED94, 0xe4)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896F1BC_2, 0x28) {
    GT_STRUCT_BEGIN(Object_0896F1BC_2, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0896F5AC, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896F5AC, 0xe4)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896F7C4, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896F7C4, 0xe4)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0896F9DC, 0x178) {
    GT_STRUCT_BEGIN(Object_0896F9DC, 0x178)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(Ptr<Object_08808D54>, f120, 0x120);
    GT_MEMBER(Ptr<Object_08808D54>, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(u32, f134, 0x134);
    GT_MEMBER(u32, f138, 0x138);
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(Object_08B29034, f168, 0x168);
    GT_MEMBER(float, f174, 0x174);
};

GT_STRUCT(Object_0896FC0C, 0x64) {
    GT_STRUCT_BEGIN(Object_0896FC0C, 0x64)
    GT_MEMBER(u32, f60, 0x60);
};

}  // namespace gt::game
