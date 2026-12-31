// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08960A48, 0x10) {
    GT_STRUCT_BEGIN(Object_08960A48, 0x10)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(float, b, 0x4);
    GT_MEMBER(float, negative_gain_root, 0x8);
    GT_MEMBER(float, gain, 0xc);
};

GT_STRUCT(Object_08960D4C_a, 0x100) {
    GT_STRUCT_BEGIN(Object_08960D4C_a, 0x100)
    GT_MEMBER(float, magnitude, 0x30);
    GT_MEMBER(float, position, 0xf8);
    GT_MEMBER(float, speed, 0xfc);
};

GT_STRUCT(Object_08960EF0_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_08960EF0_entry, 0x50)
    GT_MEMBER(float, x, 0x2c);
    GT_MEMBER(float, y, 0x30);
    GT_MEMBER(u32, length, 0x4c);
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
    GT_MEMBER(Ptr<Object_088A7F1C_table>, next, 0x0);
};

GT_STRUCT(Object_089612E4, 0x10) {
    GT_STRUCT_BEGIN(Object_089612E4, 0x10)
    GT_MEMBER(Ptr<u32>, items, 0x0);
    GT_MEMBER(u32, count, 0xc);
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
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, extra_block, 0x44);
    GT_MEMBER(u8, f48, 0x48);
};

GT_STRUCT(Object_089614D8, 0x18) {
    GT_STRUCT_BEGIN(Object_089614D8, 0x18)
    GT_MEMBER(Ptr<Object_089614D8_0>, f0, 0x0);
    GT_MEMBER(u32, committed_value, 0x4);
    GT_MEMBER(Ptr<Object_089614D8_dropped>, published, 0x8);
    GT_MEMBER(u32, current, 0xc);
    GT_MEMBER(Ptr<Object_089614D8_dropped>, next, 0x10);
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
    GT_MEMBER(Ptr<Object_0896167C_0>, method_table, 0x0);
    GT_MEMBER(u32, pending_value, 0xc);
    GT_MEMBER(Ptr<Object_0896167C_cur>, f10, 0x10);
};

GT_STRUCT(Object_0896167C_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0896167C_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0896167C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0896167C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0896167C_cur>, new_reference, 0x4);
};

GT_STRUCT(Object_0896167C_cur, 0xc) {
    GT_STRUCT_BEGIN(Object_0896167C_cur, 0xc)
    GT_MEMBER(Ptr<Object_0896167C_cur_0>, f0, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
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
    GT_MEMBER(u32, pending_value, 0xc);
    GT_MEMBER(u32, next, 0x10);
    GT_MEMBER(u32, applied_value, 0x40);
    GT_MEMBER(Object_08961784_slot, f44, 0x44);
    GT_MEMBER(u8, f48, 0x48);
};

GT_STRUCT(Object_08961928_6, 0x8) {
    GT_STRUCT_BEGIN(Object_08961928_6, 0x8)
    GT_MEMBER(u32, block, 0x0);
    GT_MEMBER(u32, body, 0x4);
};

GT_STRUCT(Object_08961EF0_owner, 0xf0) {
    GT_STRUCT_BEGIN(Object_08961EF0_owner, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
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
    GT_MEMBER(Object_08B2C2E0, heap, 0x8);
    GT_MEMBER(u32, expected_free_size, 0x68);
    GT_MEMBER(Object_08ACD404_1, lock, 0x6c);
};

GT_STRUCT(Object_08962520_second, 0x130) {
    GT_STRUCT_BEGIN(Object_08962520_second, 0x130)
    GT_MEMBER(Object_08BE3B38, f8, 0x8);
    GT_MEMBER(u32, expected_free_size, 0x3c);
    GT_MEMBER(Object_08ACD404_1, lock, 0x40);
};

GT_STRUCT(Object_089625E0, 0x130) {
    GT_STRUCT_BEGIN(Object_089625E0, 0x130)
    GT_MEMBER(Object_08BE3BD0, block, 0x8);
    GT_MEMBER(u32, expected, 0x3c);
    GT_MEMBER(Object_08ACD404_1, lock, 0x40);
};

GT_STRUCT(Object_089626C8_first_content, 0x68) {
    GT_STRUCT_BEGIN(Object_089626C8_first_content, 0x68)
    GT_MEMBER(Object_08B2C2E0, heap, 0x8);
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
    GT_MEMBER(Object_08BE3B38, heap, 0x8);
};

GT_STRUCT(Object_0896275C_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0896275C_table, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, destroy, 0xc);
};

GT_STRUCT(Object_089628B0, 0x12c) {
    GT_STRUCT_BEGIN(Object_089628B0, 0x12c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BE3F0C, block_list, 0x8);
};

GT_STRUCT(Object_08962918, 0x12c) {
    GT_STRUCT_BEGIN(Object_08962918, 0x12c)
    GT_MEMBER(u32, block_lists, 0x0);
    GT_MEMBER(Ptr<Object_08962A20_block>, block, 0x4);
    GT_MEMBER(Object_08BE3F0C, block_nodes, 0x8);
};

GT_STRUCT(Object_08962980, 0x12c) {
    GT_STRUCT_BEGIN(Object_08962980, 0x12c)
    GT_MEMBER(Ptr<Object_08962980_block>, block, 0x4);
    GT_MEMBER(Object_08BE3F0C, f8, 0x8);
};

GT_STRUCT(Object_08962980_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08962980_block, 0x4)
    GT_MEMBER(Ptr<Object_08962980_table>, table, 0x0);
};

GT_STRUCT(Object_08962980_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08962980_table, 0x10)
    GT_MEMBER(u32, destroy, 0xc);
};

GT_STRUCT(Object_08962A20_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08962A20_block, 0x4)
    GT_MEMBER(Ptr<Object_08962A20_table>, table, 0x0);
};

GT_STRUCT(Object_08962A20_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08962A20_table, 0x10)
    GT_MEMBER(u32, destroy, 0xc);
};

GT_STRUCT(Object_08962AC0, 0x10) {
    GT_STRUCT_BEGIN(Object_08962AC0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, first_block, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, second_block, 0xc);
};

GT_STRUCT(Object_08962AC0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08962AC0_2, 0x8)
    GT_MEMBER(u32, size, 0x0);
    GT_MEMBER(u32, name, 0x4);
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
    GT_MEMBER(Object_08963418_slot, first_slot, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08963418_slot_v2, fC, 0xc);
};

GT_STRUCT(Object_08963418_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08963418_1, 0x8)
    GT_MEMBER(u32, first_id, 0x0);
    GT_MEMBER(u32, second_id, 0x4);
};

GT_STRUCT(Object_08963418_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08963418_address, 0x4)
    GT_MEMBER(u32, reference_count, 0x0);
};

GT_STRUCT(Object_08963418_local_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08963418_local_block, 0xc)
    GT_MEMBER(Ptr<Object_08963418_local_block_0>, f0, 0x0);
    GT_MEMBER(Object_08963418_address, address, 0x4);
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
    GT_MEMBER(u32, size, 0x0);
    GT_MEMBER(u32, name, 0x4);
};

GT_STRUCT(Object_08963814_block, 0x18) {
    GT_STRUCT_BEGIN(Object_08963814_block, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
    GT_MEMBER(u32, weak_reference_count, 0x8);
    GT_MEMBER(u32, text, 0xc);
    GT_MEMBER(Ptr<Object_089625E0>, base, 0x10);
    GT_MEMBER(u32, weak, 0x14);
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

GT_STRUCT(Object_08965544_vtable, 0x11c) {
    GT_STRUCT_BEGIN(Object_08965544_vtable, 0x11c)
    GT_MEMBER(u32, method, 0x118);
};

GT_STRUCT(Object_089656A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089656A4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08965710_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08965710_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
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
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, member, 0x20);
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
    GT_MEMBER(float, timer, 0x20);
    GT_MEMBER(u32, handler, 0x24);
    GT_MEMBER(u32, flags, 0x28);
};

GT_STRUCT(Object_08965BE0, 0x13c) {
    GT_STRUCT_BEGIN(Object_08965BE0, 0x13c)
    GT_MEMBER(Ptr<Object_08965BE0_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(float, x, 0x70);
    GT_MEMBER(float, y, 0x74);
    GT_MEMBER(float, width, 0x78);
    GT_MEMBER(float, height, 0x7c);
    GT_MEMBER(Ptr<Object_08966CF0_block>, packing, 0x80);
    GT_MEMBER(u32, state_flags, 0xe0);
    GT_MEMBER(u32, pack_flags, 0xe4);
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
    GT_MEMBER(Ptr<Object_08808D54>, current_child, 0x120);
    GT_MEMBER(Ptr<Object_08808D54>, anchor_a, 0x124);
    GT_MEMBER(Ptr<Object_08808D54>, anchor_b, 0x128);
    GT_MEMBER(u32, second_weak_ref, 0x12c);
    GT_MEMBER(u32, first_weak_ref, 0x130);
    GT_MEMBER(float, gap_x, 0x134);
    GT_MEMBER(float, gap_y, 0x138);
};

GT_STRUCT(Object_08965BE0_0, 0x198) {
    GT_STRUCT_BEGIN(Object_08965BE0_0, 0x198)
    GT_MEMBER(u32, f194, 0x194);
};

GT_STRUCT(Object_08965BE8, 0xe8) {
    GT_STRUCT_BEGIN(Object_08965BE8, 0xe8)
    GT_MEMBER(float, x, 0x70);
    GT_MEMBER(u32, flags, 0xe4);
};

GT_STRUCT(Object_08965D88, 0x98) {
    GT_STRUCT_BEGIN(Object_08965D88, 0x98)
    GT_MEMBER(Object_089B8F38, f84, 0x84);
};

GT_STRUCT(Object_08965D98, 0xe4) {
    GT_STRUCT_BEGIN(Object_08965D98, 0xe4)
    GT_MEMBER(Ptr<Object_08965D98>, f50, 0x50);
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_08965DA0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08965DA0_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08965DA0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08965DA0_object, 0x4)
    GT_MEMBER(u32, slot_base, 0x0);
};

GT_STRUCT(Object_08965DA0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08965DA0_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_08966040, 0xe4) {
    GT_STRUCT_BEGIN(Object_08966040, 0xe4)
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_089660A0, 0x10c) {
    GT_STRUCT_BEGIN(Object_089660A0, 0x10c)
    GT_MEMBER(Ptr<Object_089660A0_table>, method_table, 0x0);
    GT_MEMBER(u32, flags, 0xe4);
    GT_MEMBER(u32, flag_state, 0x108);
};

GT_STRUCT(Object_089660A0_table, 0x248) {
    GT_STRUCT_BEGIN(Object_089660A0_table, 0x248)
    GT_MEMBER(u32, method, 0x20c);
    GT_MEMBER(u32, f244, 0x244);
};

GT_STRUCT(Object_089660C0, 0x4) {
    GT_STRUCT_BEGIN(Object_089660C0, 0x4)
    GT_MEMBER(Ptr<Object_089660C0_table>, method_table, 0x0);
};

GT_STRUCT(Object_089660C0_table, 0x218) {
    GT_STRUCT_BEGIN(Object_089660C0_table, 0x218)
    GT_MEMBER(u32, method, 0x214);
};

GT_STRUCT(Object_089660F4_owner, 0x13c) {
    GT_STRUCT_BEGIN(Object_089660F4_owner, 0x13c)
    GT_MEMBER(u32, flags, 0x138);
};

GT_STRUCT(Object_08966878_0, 0x234) {
    GT_STRUCT_BEGIN(Object_08966878_0, 0x234)
    GT_MEMBER(u32, f230, 0x230);
};

GT_STRUCT(Object_08966878_object, 0x34) {
    GT_STRUCT_BEGIN(Object_08966878_object, 0x34)
    GT_MEMBER(u32, x, 0x30);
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
    GT_MEMBER(float, width, 0x0);
    GT_MEMBER(float, height, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, y, 0xc);
    GT_MEMBER(float, block_width, 0x18);
    GT_MEMBER(float, block_height, 0x1c);
    GT_MEMBER(float, pack_alignment_x, 0x20);
    GT_MEMBER(float, pack_alignment_y, 0x24);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u16, f2C, 0x2c);
    GT_MEMBER(u16, f2E, 0x2e);
    GT_MEMBER(u32, flags, 0x30);
};

GT_STRUCT(Object_08966DA4, 0x164) {
    GT_STRUCT_BEGIN(Object_08966DA4, 0x164)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(Ptr<Object_08966DA4_80>, f80, 0x80);
    GT_MEMBER(u32, item_count, 0xf0);
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
    GT_MEMBER(u32, items_per_row, 0x120);
    GT_MEMBER(float, column_gap, 0x124);
    GT_MEMBER(float, row_gap, 0x128);
    GT_MEMBER(Object_088219F8, column_widths, 0x12c);
    GT_MEMBER(Object_088219F8, row_heights, 0x138);
    GT_MEMBER(Object_088219F8, column_flags, 0x144);
    GT_MEMBER(Object_088219F8, row_flags, 0x150);
    GT_MEMBER(u32, column_count, 0x15c);
    GT_MEMBER(u32, row_count, 0x160);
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
    GT_MEMBER(u32, flags, 0xe4);
};

GT_STRUCT(Object_0896740C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896740C, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08967420, 0xe4) {
    GT_STRUCT_BEGIN(Object_08967420, 0xe4)
    GT_MEMBER(u32, flags, 0xe0);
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
    GT_MEMBER(Ptr<Object_089674BC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_089674BC_vtable, 0x1b0) {
    GT_STRUCT_BEGIN(Object_089674BC_vtable, 0x1b0)
    GT_MEMBER(u32, method, 0x1ac);
};

GT_STRUCT(Object_089674D8, 0x4) {
    GT_STRUCT_BEGIN(Object_089674D8, 0x4)
    GT_MEMBER(Ptr<Object_089674D8_table>, method_table, 0x0);
};

GT_STRUCT(Object_089674D8_table, 0x1b8) {
    GT_STRUCT_BEGIN(Object_089674D8_table, 0x1b8)
    GT_MEMBER(u32, f1B4, 0x1b4);
};

GT_STRUCT(Object_08967508, 0xc8) {
    GT_STRUCT_BEGIN(Object_08967508, 0xc8)
    GT_MEMBER(float, rotate, 0xc4);
};

GT_STRUCT(Object_08967574, 0xd4) {
    GT_STRUCT_BEGIN(Object_08967574, 0xd4)
    GT_MEMBER(Ptr<Object_08967574_object>, fD0, 0xd0);
};

GT_STRUCT(Object_08967574_object, 0x24) {
    GT_STRUCT_BEGIN(Object_08967574_object, 0x24)
    GT_MEMBER(float, time_out, 0x20);
};

GT_STRUCT(Object_0896758C, 0xd4) {
    GT_STRUCT_BEGIN(Object_0896758C, 0xd4)
    GT_MEMBER(Ptr<Object_0896758C_result>, fD0, 0xd0);
};

GT_STRUCT(Object_0896758C_result, 0x24) {
    GT_STRUCT_BEGIN(Object_0896758C_result, 0x24)
    GT_MEMBER(float, time_out, 0x20);
};

GT_STRUCT(Object_089675A0, 0x94) {
    GT_STRUCT_BEGIN(Object_089675A0, 0x94)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, state, 0x18);
    GT_MEMBER(Object_089B8804, f78, 0x78);
};

GT_STRUCT(Object_089675C8_source, 0x8) {
    GT_STRUCT_BEGIN(Object_089675C8_source, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968544, 0xe4) {
    GT_STRUCT_BEGIN(Object_08968544, 0xe4)
    GT_MEMBER(u32, center_x, 0xa4);
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_0896855C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896855C, 0xe4)
    GT_MEMBER(u32, center_y, 0xa8);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089685A4, 0xe4) {
    GT_STRUCT_BEGIN(Object_089685A4, 0xe4)
    GT_MEMBER(u32, scale_x, 0xb4);
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_08968614, 0xb0) {
    GT_STRUCT_BEGIN(Object_08968614, 0xb0)
    GT_MEMBER(float, skew_x, 0xac);
};

GT_STRUCT(Object_0896861C, 0xb4) {
    GT_STRUCT_BEGIN(Object_0896861C, 0xb4)
    GT_MEMBER(float, skew_y, 0xb0);
};

GT_STRUCT(Object_08968634_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968634_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968658, 0xc0) {
    GT_STRUCT_BEGIN(Object_08968658, 0xc0)
    GT_MEMBER(float, translate_x, 0xbc);
};

GT_STRUCT(Object_08968660, 0xc4) {
    GT_STRUCT_BEGIN(Object_08968660, 0xc4)
    GT_MEMBER(float, fC0, 0xc0);
};

GT_STRUCT(Object_08968668, 0x184) {
    GT_STRUCT_BEGIN(Object_08968668, 0x184)
    GT_MEMBER(Ptr<Object_089BC2CC_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Ptr<Object_089BD330_group>, group_list, 0x44);
    GT_MEMBER(u32, table, 0x5c);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, state_flags, 0x110);
    GT_MEMBER(u32, mode, 0x120);
    GT_MEMBER(u32, focus_flags, 0x124);
    GT_MEMBER(u32, string_handle, 0x128);
    GT_MEMBER(u32, playback_name, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(u32, f134, 0x134);
    GT_MEMBER(Object_08BF5ADC, focus_list, 0x13c);
    GT_MEMBER(Ptr<Object_08808D54>, focused_widget, 0x144);
    GT_MEMBER(Ptr<mToolTipFace>, tooltip_face, 0x148);
    GT_MEMBER(u32, f14C, 0x14c);
    GT_MEMBER(u32, held_handle, 0x150);
    GT_MEMBER(u32, f15C, 0x15c);
    GT_MEMBER(Object_08BF7980, tree, 0x16c);
};

GT_STRUCT(Object_089688BC, 0x10) {
    GT_STRUCT_BEGIN(Object_089688BC, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, w, 0xc);
};

GT_STRUCT(Object_089688BC_1, 0xd4) {
    GT_STRUCT_BEGIN(Object_089688BC_1, 0xd4)
    GT_MEMBER(Ptr<Object_089688BC_source>, fD0, 0xd0);
};

GT_STRUCT(Object_089688BC_source, 0x20) {
    GT_STRUCT_BEGIN(Object_089688BC_source, 0x20)
    GT_MEMBER(u32, x, 0x10);
    GT_MEMBER(u32, y, 0x14);
    GT_MEMBER(u32, z, 0x18);
    GT_MEMBER(u32, w, 0x1c);
};

GT_STRUCT(Object_08968DE4, 0xe8) {
    GT_STRUCT_BEGIN(Object_08968DE4, 0xe8)
    GT_MEMBER(u32, flags, 0xe4);
};

GT_STRUCT(Object_08968ED8, 0x23c) {
    GT_STRUCT_BEGIN(Object_08968ED8, 0x23c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, center_x, 0xa4);
    GT_MEMBER(u32, center_y, 0xa8);
    GT_MEMBER(u32, scale_x, 0xb4);
    GT_MEMBER(u32, scale_y, 0xb8);
    GT_MEMBER(u32, flags, 0xe0);
    GT_MEMBER(Ptr<Object_089E0620_current>, texture, 0x210);
    GT_MEMBER(u32, texture_update_pending, 0x224);
    GT_MEMBER(u32, f228, 0x228);
    GT_MEMBER(u32, core_handle, 0x22c);
    GT_MEMBER(u8, f230, 0x230);
    GT_MEMBER(float, f234, 0x234);
};

GT_STRUCT(Object_08968ED8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968ED8_1, 0x8)
    GT_MEMBER(u32, center_x, 0x0);
    GT_MEMBER(u32, center_y, 0x4);
};

GT_STRUCT(Object_08968EFC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968EFC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968F20_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08968F20_1, 0x8)
    GT_MEMBER(u32, scale_x, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08968F44, 0x10) {
    GT_STRUCT_BEGIN(Object_08968F44, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, w, 0xc);
};

GT_STRUCT(Object_08968F44_1, 0xd4) {
    GT_STRUCT_BEGIN(Object_08968F44_1, 0xd4)
    GT_MEMBER(Ptr<Object_08968F44_source>, source, 0xd0);
};

GT_STRUCT(Object_08968F44_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08968F44_source, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08968F98, 0x34) {
    GT_STRUCT_BEGIN(Object_08968F98, 0x34)
    GT_MEMBER(u32, holder, 0x24);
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

GT_STRUCT(Object_089693E8, 0xe4) {
    GT_STRUCT_BEGIN(Object_089693E8, 0xe4)
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_08969438_object, 0xa0) {
    GT_STRUCT_BEGIN(Object_08969438_object, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_089699D8, 0x1e0) {
    GT_STRUCT_BEGIN(Object_089699D8, 0x1e0)
    GT_MEMBER(Ptr<Object_089699D8_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(Ptr<Object_08998838_entry>, entry, 0x90);
    GT_MEMBER(u32, widget_flags, 0xe0);
    GT_MEMBER(Object_089B8F38, item_widget, 0xe8);
    GT_MEMBER(u32, clip_flags, 0x110);
    GT_MEMBER(Ptr<Object_08A0E918>, f118, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
    GT_MEMBER(u32, mode, 0x120);
    GT_MEMBER(float, ease_factor, 0x124);
    GT_MEMBER(float, speed, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(Ptr<Object_08997D38_answer>, scrollbar, 0x130);
    GT_MEMBER(float, scale, 0x134);
    GT_MEMBER(float, horizontal_scroll, 0x138);
    GT_MEMBER(float, vertical_scroll, 0x13c);
    GT_MEMBER(float, horizontal_scale, 0x140);
    GT_MEMBER(float, offset_x, 0x144);
    GT_MEMBER(float, offset_y, 0x148);
    GT_MEMBER(float, vertical_scale, 0x14c);
    GT_MEMBER(Object_08998838_source, source, 0x150);
    GT_MEMBER(u32, f174, 0x174);
    GT_MEMBER(float, follow_path_position, 0x178);
    GT_MEMBER(u32, f17C, 0x17c);
    GT_MEMBER(u32, current_array_element, 0x180);
    GT_MEMBER(u32, animation, 0x184);
    GT_MEMBER(float, f188, 0x188);
    GT_MEMBER(u32, f18C, 0x18c);
    GT_MEMBER(u32, focus_index, 0x19c);
    GT_MEMBER(u32, previous_index, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(u32, state_word, 0x1a8);
    GT_MEMBER(u32, column_start, 0x1b8);
    GT_MEMBER(u32, column_end, 0x1bc);
    GT_MEMBER(u32, row_start, 0x1c0);
    GT_MEMBER(u32, row_end, 0x1c4);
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
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_08A7805C_block>, block, 0x10);
    GT_MEMBER(Object_0897D5D0, f38, 0x38);
    GT_MEMBER(Object_0898D5A0_vec_b, vec_b, 0x1bc);
    GT_MEMBER(u32, timestamp_low, 0x1c8);
    GT_MEMBER(u32, timestamp_high, 0x1cc);
    GT_MEMBER(Object_0898D5A0_vec_a, vec_a, 0x1d4);
    GT_MEMBER(u32, name_string, 0x1e0);
    GT_MEMBER(u32, f1E4, 0x1e4);
    GT_MEMBER(u8, f1E8, 0x1e8);
    GT_MEMBER(u8, f1E9, 0x1e9);
    GT_MEMBER(u8, f1EA, 0x1ea);
    GT_MEMBER(u8, f1EB, 0x1eb);
    GT_MEMBER(float, f1EC, 0x1ec);
    GT_MEMBER(float, timer, 0x1f0);
    GT_MEMBER(u32, text, 0x1f4);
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
    GT_MEMBER(u32, owner_value, 0x14c);
};

GT_STRUCT(Object_0896B0E4_result, 0x34) {
    GT_STRUCT_BEGIN(Object_0896B0E4_result, 0x34)
    GT_MEMBER(float, width, 0x0);
    GT_MEMBER(float, height, 0x4);
    GT_MEMBER(u32, third_pair_first, 0x10);
    GT_MEMBER(u32, third_pair_second, 0x14);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(s16[4], padding, 0x28);
    GT_MEMBER(u32, flags, 0x30);
};

GT_STRUCT(Object_0896B164, 0x8) {
    GT_STRUCT_BEGIN(Object_0896B164, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0896B164_1, 0xc4) {
    GT_STRUCT_BEGIN(Object_0896B164_1, 0xc4)
    GT_MEMBER(float, offset_x, 0xbc);
    GT_MEMBER(float, offset_y, 0xc0);
};

GT_STRUCT(Object_0896B1F0, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896B1F0, 0xe4)
    GT_MEMBER(float, translate_x, 0xbc);
    GT_MEMBER(float, offset_y, 0xc0);
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_0896B1F0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0896B1F0_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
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
    GT_MEMBER(float, offset_y, 0xc0);
};

GT_STRUCT(Object_0896B750, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896B750, 0xe4)
    GT_MEMBER(float, offset_y, 0xc0);
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_0896B7AC_c, 0x34) {
    GT_STRUCT_BEGIN(Object_0896B7AC_c, 0x34)
    GT_MEMBER(u32, flags, 0x30);
};

GT_STRUCT(Object_0896B97C, 0xc0) {
    GT_STRUCT_BEGIN(Object_0896B97C, 0xc0)
    GT_MEMBER(float, translate_x, 0xbc);
};

GT_STRUCT(Object_0896BA38_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_0896BA38_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_0896BA38_object, 0x18) {
    GT_STRUCT_BEGIN(Object_0896BA38_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0896D65C, 0x0) {
    GT_STRUCT_BEGIN(Object_0896D65C, 0x0)
};

GT_STRUCT(Object_0896D850_owner, 0xe4) {
    GT_STRUCT_BEGIN(Object_0896D850_owner, 0xe4)
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_0896DBC4_object, 0x94) {
    GT_STRUCT_BEGIN(Object_0896DBC4_object, 0x94)
    GT_MEMBER(u32, first_actor, 0x90);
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
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_0896E9F4_1, 0x4c4) {
    GT_STRUCT_BEGIN(Object_0896E9F4_1, 0x4c4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_08A7A3D4_answer>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_089BBB3C_second>, next_node, 0x3c);
    GT_MEMBER(Object_08A6A23C_1, alias_name, 0x58);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(Ptr<Object_0896E9F4_source_block>, source_block, 0x80);
    GT_MEMBER(Ptr<Object_0896E9F4_node>, node, 0x90);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, flags, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(Object_08A0A12C_1, color, 0xe8);
    GT_MEMBER(Object_0898449C_1, style, 0xf0);
    GT_MEMBER(u32, text, 0x1e0);
    GT_MEMBER(u32, f1E4, 0x1e4);
    GT_MEMBER(u8, f1E9, 0x1e9);
    GT_MEMBER(Ptr<Object_0898DC1C_first>, begin, 0x220);
    GT_MEMBER(u32, end, 0x224);
    GT_MEMBER(Object_08A13784_1, movie_data, 0x22c);
    GT_MEMBER(Object_089EDA30_1, point_data, 0x264);
};

GT_STRUCT(Object_0896E9F4_b, 0x58) {
    GT_STRUCT_BEGIN(Object_0896E9F4_b, 0x58)
    GT_MEMBER(Ptr<Object_0896E9F4_b>, next, 0x54);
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
    GT_MEMBER(u32, timer, 0x20);
    GT_MEMBER(u32, holder, 0x24);
    GT_MEMBER(u32, flags, 0x28);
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
    GT_MEMBER(u16, last, 0x30);
};

GT_STRUCT(Object_0896E9F4_target_block, 0x32) {
    GT_STRUCT_BEGIN(Object_0896E9F4_target_block, 0x32)
    GT_MEMBER(u16, f30, 0x30);
};

GT_STRUCT(Object_0896F1BC_2, 0x28) {
    GT_STRUCT_BEGIN(Object_0896F1BC_2, 0x28)
    GT_MEMBER(u32, kind, 0x24);
};

GT_STRUCT(Object_0896F9DC, 0x178) {
    GT_STRUCT_BEGIN(Object_0896F9DC, 0x178)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, style_flags, 0xe0);
    GT_MEMBER(u32, mode_flags, 0x110);
    GT_MEMBER(Ptr<Object_08808D54>, fader, 0x120);
    GT_MEMBER(Ptr<Object_08808D54>, child_list, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, holder, 0x12c);
    GT_MEMBER(u32, answer, 0x130);
    GT_MEMBER(u32, presenter, 0x134);
    GT_MEMBER(u32, f138, 0x138);
    GT_MEMBER(float, upper_bound, 0x164);
    GT_MEMBER(Object_08B29034, motion, 0x168);
    GT_MEMBER(float, target_level, 0x174);
};

GT_STRUCT(mImageFace_1E8, 0x8) {
    GT_STRUCT_BEGIN(mImageFace_1E8, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(mImageFace, 0x230) {
    GT_STRUCT_BEGIN(mImageFace, 0x230)
    GT_MEMBER(Ptr<Object_08966878_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(Ptr<Object_08966878_object>, widget_object, 0x80);
    GT_MEMBER(u32, pack_flags, 0xe4);
    GT_MEMBER(u32, grid_min_x, 0xe8);
    GT_MEMBER(u32, grid_max_x, 0xec);
    GT_MEMBER(u32, grid_min_y, 0xf4);
    GT_MEMBER(u32, grid_max_y, 0xf8);
    GT_MEMBER(Object_08A75DB8, f100, 0x100);
    GT_MEMBER(Object_089F7BD4_1, face_color, 0x10c);
    GT_MEMBER(u32, grid_flags, 0x1a0);
    GT_MEMBER(u32, image_path, 0x1a4);
    GT_MEMBER(u32, emission_path, 0x1a8);
    GT_MEMBER(u32, shadow_path, 0x1ac);
    GT_MEMBER(u32, flags, 0x1b0);
    GT_MEMBER(u32, tex_env_color, 0x1c0);
    GT_MEMBER(u32, f1C4, 0x1c4);
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(float, f1CC, 0x1cc);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u32, tex_blur_x, 0x1e0);
    GT_MEMBER(u32, tex_blur_y, 0x1e4);
    GT_MEMBER(mImageFace_1E8[1], texture_rect, 0x1e8);
    GT_MEMBER(float, texture_right_1, 0x1f0);
    GT_MEMBER(float, texture_top_1, 0x1f4);
    GT_MEMBER(float, f1F8, 0x1f8);
    GT_MEMBER(float, texture_bottom_1, 0x1fc);
    GT_MEMBER(float, texture_left_2, 0x200);
    GT_MEMBER(float, texture_bottom_2, 0x204);
    GT_MEMBER(u8, column_count, 0x208);
    GT_MEMBER(u8, row_count, 0x209);
    GT_MEMBER(u8, current_column, 0x20a);
    GT_MEMBER(u8, current_row, 0x20b);
    GT_MEMBER(u32, f224, 0x224);
    GT_MEMBER(u32, f228, 0x228);
};

GT_STRUCT(mNode, 0x64) {
    GT_STRUCT_BEGIN(mNode, 0x64)
    GT_MEMBER(Ptr<Object_0896BA38_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(Ptr<Object_089BBB3C_second>, second_weak_ref, 0x3c);
    GT_MEMBER(u32, first_weak_ref, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, alias_name, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, flags, 0x60);
};

GT_STRUCT(mWidget, 0xf0) {
    GT_STRUCT_BEGIN(mWidget, 0xf0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, event_flags, 0x60);
    GT_MEMBER(u32, x, 0x70);
    GT_MEMBER(u32, y, 0x74);
    GT_MEMBER(float, width, 0x78);
    GT_MEMBER(float, height, 0x7c);
    GT_MEMBER(u32, allocated_buffer, 0x80);
    GT_MEMBER(Object_089B8804, child, 0x84);
    GT_MEMBER(u32, core_holder, 0xa0);
    GT_MEMBER(float, center_x, 0xa4);
    GT_MEMBER(float, center_y, 0xa8);
    GT_MEMBER(u32, skew_x, 0xac);
    GT_MEMBER(u32, skew_y, 0xb0);
    GT_MEMBER(float, scale_x, 0xb4);
    GT_MEMBER(float, scale_y, 0xb8);
    GT_MEMBER(u32, translate_x, 0xbc);
    GT_MEMBER(u32, translate_y, 0xc0);
    GT_MEMBER(u32, rotate, 0xc4);
    GT_MEMBER(float, opacity, 0xc8);
    GT_MEMBER(u32, tooltip_key, 0xcc);
    GT_MEMBER(Ptr<Object_08968F98>, fD0, 0xd0);
    GT_MEMBER(float, cursor_align_x, 0xd4);
    GT_MEMBER(float, cursor_align_y, 0xd8);
    GT_MEMBER(float, cursor_angle, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, control_flags, 0xe4);
};

GT_STRUCT(mWidgetEvent, 0x24) {
    GT_STRUCT_BEGIN(mWidgetEvent, 0x24)
    GT_MEMBER(Ptr<Object_08965544_vtable>, vtable, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_089658F0_result>, live_object, 0x20);
};

}  // namespace gt::game
