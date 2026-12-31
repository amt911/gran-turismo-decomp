// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089101F0, 0x4) {
    GT_STRUCT_BEGIN(Object_089101F0, 0x4)
    GT_MEMBER(Ptr<Object_08AB8990_object>, f0, 0x0);
};

GT_STRUCT(Object_089101F0_ranked, 0x12) {
    GT_STRUCT_BEGIN(Object_089101F0_ranked, 0x12)
    GT_MEMBER(u8, rank, 0x10);
    GT_MEMBER(u8, f11, 0x11);
};

GT_STRUCT(Object_089101F0_record, 0x14) {
    GT_STRUCT_BEGIN(Object_089101F0_record, 0x14)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(float, weight, 0xc);
};

GT_STRUCT(Object_089104C8_s1, 0x4) {
    GT_STRUCT_BEGIN(Object_089104C8_s1, 0x4)
    GT_MEMBER(Ptr<Object_089104C8_s1_0>, method_table, 0x0);
};

GT_STRUCT(Object_089104C8_s1_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_089104C8_s1_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08910864, 0x48) {
    GT_STRUCT_BEGIN(Object_08910864, 0x48)
    GT_MEMBER(Ptr<Object_08910864_40>, segments, 0x40);
    GT_MEMBER(s8, segment_count, 0x44);
    GT_MEMBER(u8, flags, 0x46);
};

GT_STRUCT(Object_08910864_40_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08910864_40_0, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08910864_40_10, 0x10) {
    GT_STRUCT_BEGIN(Object_08910864_40_10, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08910864_40, 0x20) {
    GT_STRUCT_BEGIN(Object_08910864_40, 0x20)
    GT_MEMBER(Object_08910864_40_0[1], f0, 0x0);
    GT_MEMBER(Object_08910864_40_10[1], f10, 0x10);
};

GT_STRUCT(Object_08910B8C, 0xc) {
    GT_STRUCT_BEGIN(Object_08910B8C, 0xc)
    GT_MEMBER(u8, is_attached, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08910B8C_1>, attached_object, 0x8);
};

GT_STRUCT(Object_08915DEC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08915DEC_slot, 0x4)
    GT_MEMBER(Ptr<u32>, address, 0x0);
};

GT_STRUCT(Object_08910B8C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08910B8C_1, 0x18)
    GT_MEMBER(Ptr<Object_08910B8C_1>, previous, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08915DEC_slot[1], f14, 0x14);
};

GT_STRUCT(Object_08910C84, 0x18) {
    GT_STRUCT_BEGIN(Object_08910C84, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08910C84_holder>, holder, 0x14);
};

GT_STRUCT(Object_08910C84_holder, 0xc) {
    GT_STRUCT_BEGIN(Object_08910C84_holder, 0xc)
    GT_MEMBER(Ptr<Object_08910C84_second_vtable>, method_table, 0x0);
    GT_MEMBER(u32, use_count, 0x4);
    GT_MEMBER(u32, second_use_count, 0x8);
};

GT_STRUCT(Object_08910C84_second_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08910C84_second_vtable, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08910D24, 0x4) {
    GT_STRUCT_BEGIN(Object_08910D24, 0x4)
    GT_MEMBER(Ptr<Object_08910C84>, f0, 0x0);
};

GT_STRUCT(Object_08910EBC, 0x18) {
    GT_STRUCT_BEGIN(Object_08910EBC, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08910EE0, 0x18) {
    GT_STRUCT_BEGIN(Object_08910EE0, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08910F04, 0x8) {
    GT_STRUCT_BEGIN(Object_08910F04, 0x8)
    GT_MEMBER(Ptr<Object_08910EE0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08910F04_slot>, f4, 0x4);
};

GT_STRUCT(Object_08910F04_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08910F04_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08911044, 0x18) {
    GT_STRUCT_BEGIN(Object_08911044, 0x18)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, last_value, 0x4);
    GT_MEMBER(float, level, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, factor, 0x10);
    GT_MEMBER(u8, steps, 0x14);
};

GT_STRUCT(Object_08911044_steps, 0x0) {
    GT_STRUCT_BEGIN(Object_08911044_steps, 0x0)
};

GT_STRUCT(Object_089110C0, 0x8) {
    GT_STRUCT_BEGIN(Object_089110C0, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08911130_destination, 0x10) {
    GT_STRUCT_BEGIN(Object_08911130_destination, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08911130, 0x9c) {
    GT_STRUCT_BEGIN(Object_08911130, 0x9c)
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u32, head, 0x34);
    GT_MEMBER(u32, tail, 0x3c);
    GT_MEMBER(Object_08AB91D8, f44, 0x44);
    GT_MEMBER(Object_08AB91D8, f68, 0x68);
    GT_MEMBER(Object_08911130_destination, destination, 0x8c);
};

GT_STRUCT(Object_08911130_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08911130_source, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08911214, 0x1c) {
    GT_STRUCT_BEGIN(Object_08911214, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08911244, 0x8) {
    GT_STRUCT_BEGIN(Object_08911244, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08911250, 0x8) {
    GT_STRUCT_BEGIN(Object_08911250, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0891125C, 0x4) {
    GT_STRUCT_BEGIN(Object_0891125C, 0x4)
    GT_MEMBER(Ptr<Object_0891125C_0>, f0, 0x0);
};

GT_STRUCT(Object_0891125C_0, 0x2b) {
    GT_STRUCT_BEGIN(Object_0891125C_0, 0x2b)
    GT_MEMBER(u8, f2A, 0x2a);
};

GT_STRUCT(Object_089112C8_sub, 0x4c) {
    GT_STRUCT_BEGIN(Object_089112C8_sub, 0x4c)
    GT_MEMBER(Ptr<Object_089112C8_sub>, self_pointer, 0x40);
    GT_MEMBER(u8, f44, 0x44);
    GT_MEMBER(u8, f45, 0x45);
    GT_MEMBER(u8, f46, 0x46);
    GT_MEMBER(u8, f47, 0x47);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(u8, f49, 0x49);
};

GT_STRUCT(Object_089112C8_base, 0x288) {
    GT_STRUCT_BEGIN(Object_089112C8_base, 0x288)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Object_089112C8_sub[8], sub_entries, 0x20);
    GT_MEMBER(u8, f280, 0x280);
    GT_MEMBER(u8, f281, 0x281);
};

GT_STRUCT(Object_08911544, 0x18) {
    GT_STRUCT_BEGIN(Object_08911544, 0x18)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08911594, 0xc) {
    GT_STRUCT_BEGIN(Object_08911594, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08911594_1_1B0, 0xc) {
    GT_STRUCT_BEGIN(Object_08911594_1_1B0, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08911594_1_1BC, 0xc) {
    GT_STRUCT_BEGIN(Object_08911594_1_1BC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08911D88_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08911D88_1, 0x40)
    GT_MEMBER(Ptr<Object_08911D88_answer>, answer, 0x0);
    GT_MEMBER(Ptr<Object_08911D88_control>, control, 0x4);
};

GT_STRUCT(Object_08911FAC_middle, 0x48) {
    GT_STRUCT_BEGIN(Object_08911FAC_middle, 0x48)
    GT_MEMBER(Object_08911D88_1, f8, 0x8);
};

GT_STRUCT(Object_08913570_element, 0x40) {
    GT_STRUCT_BEGIN(Object_08913570_element, 0x40)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08911594_1, 0x940) {
    GT_STRUCT_BEGIN(Object_08911594_1, 0x940)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
    GT_MEMBER(Object_08911044, high_smoother, 0x120);
    GT_MEMBER(Object_08911044, f138, 0x138);
    GT_MEMBER(Object_08911044, f150, 0x150);
    GT_MEMBER(Object_08911044, wave_a, 0x168);
    GT_MEMBER(Object_08911044, wave_b, 0x180);
    GT_MEMBER(float, rate_factor, 0x198);
    GT_MEMBER(float, f19C, 0x19c);
    GT_MEMBER(float, depth, 0x1a0);
    GT_MEMBER(float, f1A4, 0x1a4);
    GT_MEMBER(float, f1A8, 0x1a8);
    GT_MEMBER(u8, sample_count, 0x1ac);
    GT_MEMBER(Object_08911594_1_1B0[1], sample_vector, 0x1b0);
    GT_MEMBER(Object_08911594_1_1BC[127], sample_history, 0x1bc);
    GT_MEMBER(float, blend_factor, 0x7b0);
    GT_MEMBER(u32, f7B4, 0x7b4);
    GT_MEMBER(float, f7B8, 0x7b8);
    GT_MEMBER(float, f7BC, 0x7bc);
    GT_MEMBER(float, x, 0x7c0);
    GT_MEMBER(float, y, 0x7c4);
    GT_MEMBER(float, z, 0x7c8);
    GT_MEMBER(float, f7CC, 0x7cc);
    GT_MEMBER(float, f7D0, 0x7d0);
    GT_MEMBER(float, f7D4, 0x7d4);
    GT_MEMBER(float, f7D8, 0x7d8);
    GT_MEMBER(float, f7DC, 0x7dc);
    GT_MEMBER(float, f7E0, 0x7e0);
    GT_MEMBER(Vector3, head, 0x7e4);
    GT_MEMBER(Vector3, tail, 0x7f0);
    GT_MEMBER(Object_08911FAC_middle, f810, 0x810);
    GT_MEMBER(Object_08913570_element, f900, 0x900);
};

GT_STRUCT(Object_08911594_1_DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08911594_1_DC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089116A0, 0x1c) {
    GT_STRUCT_BEGIN(Object_089116A0, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0891179C_entry_0, 0x288) {
    GT_STRUCT_BEGIN(Object_0891179C_entry_0, 0x288)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f281, 0x281);
};

GT_STRUCT(Object_0891179C_entry, 0x798) {
    GT_STRUCT_BEGIN(Object_0891179C_entry, 0x798)
    GT_MEMBER(Object_0891179C_entry_0[1], f0, 0x0);
};

GT_STRUCT(Object_0891179C_entry_69, 0x4c) {
    GT_STRUCT_BEGIN(Object_0891179C_entry_69, 0x4c)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0891179C_output, 0x8) {
    GT_STRUCT_BEGIN(Object_0891179C_output, 0x8)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_0891179C_pair, 0x4) {
    GT_STRUCT_BEGIN(Object_0891179C_pair, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08911A20, 0x8) {
    GT_STRUCT_BEGIN(Object_08911A20, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08911A20_s0>, block, 0x4);
};

GT_STRUCT(Object_08911A20_s2, 0x4) {
    GT_STRUCT_BEGIN(Object_08911A20_s2, 0x4)
    GT_MEMBER(Ptr<Object_08911A20_s0>, previous_block, 0x0);
};

GT_STRUCT(Object_08911A20_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08911A20_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08911A20_s2, f4, 0x4);
};

GT_STRUCT(Object_08911A20_s0, 0x4) {
    GT_STRUCT_BEGIN(Object_08911A20_s0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08911D88, 0x4) {
    GT_STRUCT_BEGIN(Object_08911D88, 0x4)
    GT_MEMBER(Ptr<Object_08AD230C_1>, f0, 0x0);
};

GT_STRUCT(Object_08911D88_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_08911D88_answer, 0x4)
    GT_MEMBER(Ptr<Object_08911ED8_table>, method_table, 0x0);
};

GT_STRUCT(Object_08911D88_control, 0xc) {
    GT_STRUCT_BEGIN(Object_08911D88_control, 0xc)
    GT_MEMBER(Ptr<Object_08911D88_control_0>, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08911D88_control_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08911D88_control_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08911ED8_table, 0x54) {
    GT_STRUCT_BEGIN(Object_08911ED8_table, 0x54)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08911FAC_group, 0x48) {
    GT_STRUCT_BEGIN(Object_08911FAC_group, 0x48)
    GT_MEMBER(Object_08911D88_1, f8, 0x8);
};

GT_STRUCT(Object_08912F40_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08912F40_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, link, 0xc);
};

GT_STRUCT(Object_08911FAC_low, 0x70) {
    GT_STRUCT_BEGIN(Object_08911FAC_low, 0x70)
    GT_MEMBER(Object_08912F40_entry[3], entries, 0x0);
    GT_MEMBER(Object_08911D88_1, f30, 0x30);
};

GT_STRUCT(Object_08911FAC_scale_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08911FAC_scale_entry, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08911FAC_slot, 0x0) {
    GT_STRUCT_BEGIN(Object_08911FAC_slot, 0x0)
};

GT_STRUCT(Object_089128E8, 0x1c) {
    GT_STRUCT_BEGIN(Object_089128E8, 0x1c)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(float[5], weights, 0x4);
    GT_MEMBER(float[1], f18, 0x18);
};

GT_STRUCT(Object_089128E8_4, 0x4) {
    GT_STRUCT_BEGIN(Object_089128E8_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08912A10, 0x7b4) {
    GT_STRUCT_BEGIN(Object_08912A10, 0x7b4)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
    GT_MEMBER(Object_08911044, smoother_1, 0x120);
    GT_MEMBER(Object_08911044, smoother_2, 0x138);
    GT_MEMBER(Object_08911044, smoother_3, 0x150);
    GT_MEMBER(Object_08911044, smoother_4, 0x168);
    GT_MEMBER(Object_08911044, smoother_5, 0x180);
    GT_MEMBER(u32, f198, 0x198);
    GT_MEMBER(u32, f19C, 0x19c);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(float, f1A8, 0x1a8);
    GT_MEMBER(u8, f1AC, 0x1ac);
    GT_MEMBER(float, f7B0, 0x7b0);
};

GT_STRUCT(Object_08912EA4, 0x8) {
    GT_STRUCT_BEGIN(Object_08912EA4, 0x8)
    GT_MEMBER(Ptr<Object_08911594_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08913568, 0x4) {
    GT_STRUCT_BEGIN(Object_08913568, 0x4)
    GT_MEMBER(Ptr<Object_08911594_1>, buffers, 0x0);
};

GT_STRUCT(Object_08913BEC_array_end, 0x8) {
    GT_STRUCT_BEGIN(Object_08913BEC_array_end, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08913BEC_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08913BEC_slot, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08914268_made, 0x8) {
    GT_STRUCT_BEGIN(Object_08914268_made, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08914268_refer, 0x48) {
    GT_STRUCT_BEGIN(Object_08914268_refer, 0x48)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08911D88_1, child, 0x8);
};

GT_STRUCT(Object_08914268_row, 0x8) {
    GT_STRUCT_BEGIN(Object_08914268_row, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08914268_row_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_08914268_row_v2, 0x24)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08914268_row_v3, 0x44) {
    GT_STRUCT_BEGIN(Object_08914268_row_v3, 0x44)
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
};

GT_STRUCT(Object_08915714_row_fill, 0x3) {
    GT_STRUCT_BEGIN(Object_08915714_row_fill, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08915970_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08915970_entry, 0x4)
    GT_MEMBER(u32, allowed, 0x0);
};

GT_STRUCT(Object_08915970_row_a, 0x84) {
    GT_STRUCT_BEGIN(Object_08915970_row_a, 0x84)
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
};

GT_STRUCT(Object_08915970_row_b, 0x84) {
    GT_STRUCT_BEGIN(Object_08915970_row_b, 0x84)
    GT_MEMBER(float, constant, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
};

GT_STRUCT(Object_08915CF4, 0xc) {
    GT_STRUCT_BEGIN(Object_08915CF4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08915E94, 0x30) {
    GT_STRUCT_BEGIN(Object_08915E94, 0x30)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(Object_08915E94_10[2], f10, 0x10);
};

GT_STRUCT(Object_08916124, 0x8) {
    GT_STRUCT_BEGIN(Object_08916124, 0x8)
    GT_MEMBER(Ptr<Object_088C9544_1>, f4, 0x4);
};

GT_STRUCT(Object_0891612C, 0x8) {
    GT_STRUCT_BEGIN(Object_0891612C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08916138, 0x10) {
    GT_STRUCT_BEGIN(Object_08916138, 0x10)
    GT_MEMBER(Ptr<Object_088C7844_1>, f0, 0x0);
    GT_MEMBER(u32, index, 0xc);
};

GT_STRUCT(Object_089161B4_entry, 0x9) {
    GT_STRUCT_BEGIN(Object_089161B4_entry, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_089161F0_record, 0x38) {
    GT_STRUCT_BEGIN(Object_089161F0_record, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_089162F0, 0x28) {
    GT_STRUCT_BEGIN(Object_089162F0, 0x28)
    GT_MEMBER(u32, x, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, z, 0x24);
};

GT_STRUCT(Object_089162F0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089162F0_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_0891635C, 0x2c) {
    GT_STRUCT_BEGIN(Object_0891635C, 0x2c)
    GT_MEMBER(float, vector, 0x28);
};

GT_STRUCT(Object_08916408, 0x28) {
    GT_STRUCT_BEGIN(Object_08916408, 0x28)
    GT_MEMBER(Vector3, vector, 0x1c);
};

GT_STRUCT(Object_089164E8_second_quad, 0x10) {
    GT_STRUCT_BEGIN(Object_089164E8_second_quad, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_089164E8_third_quad, 0x10) {
    GT_STRUCT_BEGIN(Object_089164E8_third_quad, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_089164E8_fourth_quad, 0x10) {
    GT_STRUCT_BEGIN(Object_089164E8_fourth_quad, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_089164E8_1, 0x40) {
    GT_STRUCT_BEGIN(Object_089164E8_1, 0x40)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_089164E8_second_quad, second_quad, 0x10);
    GT_MEMBER(Object_089164E8_third_quad, third_quad, 0x20);
    GT_MEMBER(Object_089164E8_fourth_quad, fourth_quad, 0x30);
};

GT_STRUCT(Object_089164E8, 0xa4) {
    GT_STRUCT_BEGIN(Object_089164E8, 0xa4)
    GT_MEMBER(Ptr<Object_088C9544_1>, floor_node, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(float, current_value, 0x10);
    GT_MEMBER(float, previous_value, 0x18);
    GT_MEMBER(Object_089164E8_1, f60, 0x60);
    GT_MEMBER(float, fA0, 0xa0);
};

GT_STRUCT(Object_08916978_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08916978_1, 0x20)
    GT_MEMBER(Ptr<Object_08885F78_1>, handle, 0x4);
    GT_MEMBER(Ptr<Object_088C7844_1>, f1C, 0x1c);
};

GT_STRUCT(Object_08916A3C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08916A3C, 0x1c)
    GT_MEMBER(Ptr<Object_08917300_base_after>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08916A3C_4>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08916AC0>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08916AC0>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08916AC0>, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, status_flags, 0x19);
};

GT_STRUCT(Object_08916A3C_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08916A3C_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08916A50, 0x18) {
    GT_STRUCT_BEGIN(Object_08916A50, 0x18)
    GT_MEMBER(Object_0890AFC0, settings, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08916A80, 0x18) {
    GT_STRUCT_BEGIN(Object_08916A80, 0x18)
    GT_MEMBER(Object_0890AFC0, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08916AB0, 0xc) {
    GT_STRUCT_BEGIN(Object_08916AB0, 0xc)
    GT_MEMBER(Object_0890AFC0, holder, 0x4);
};

GT_STRUCT(Object_08916AC0, 0x18) {
    GT_STRUCT_BEGIN(Object_08916AC0, 0x18)
    GT_MEMBER(Ptr<Object_08916AC0>, next, 0x0);
    GT_MEMBER(Object_0890B014, state, 0x4);
    GT_MEMBER(u32, key, 0xc);
    GT_MEMBER(u32, cached_key, 0x10);
    GT_MEMBER(u8, is_valid, 0x14);
    GT_MEMBER(u8, is_dirty, 0x15);
};

GT_STRUCT(Object_08916AC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08916AC0_1, 0x4)
    GT_MEMBER(Ptr<Object_08916AC0_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08916AC0_1_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08916AC0_1_0, 0x60)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08916D48_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08916D48_1, 0x10)
    GT_MEMBER(u32, handle, 0xc);
};

GT_STRUCT(Object_08916D48_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08916D48_4, 0x4)
    GT_MEMBER(Ptr<Object_08916D48_4_0>, f0, 0x0);
};

GT_STRUCT(Object_08916D48_4_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08916D48_4_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089170E0_after, 0x4) {
    GT_STRUCT_BEGIN(Object_089170E0_after, 0x4)
    GT_MEMBER(Ptr<Object_08916AC0>, last, 0x0);
};

GT_STRUCT(Object_089170E0_element, 0x8) {
    GT_STRUCT_BEGIN(Object_089170E0_element, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08917300_base_after, 0x8) {
    GT_STRUCT_BEGIN(Object_08917300_base_after, 0x8)
    GT_MEMBER(u32, element, 0x0);
    GT_MEMBER(Ptr<Object_08917300_held_reference>, held_reference, 0x4);
};

GT_STRUCT(Object_08917300_held_reference, 0xc) {
    GT_STRUCT_BEGIN(Object_08917300_held_reference, 0xc)
    GT_MEMBER(Ptr<Object_08917300_held_reference_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08917300_held_reference_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08917300_held_reference_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08917300_temporary, 0xc) {
    GT_STRUCT_BEGIN(Object_08917300_temporary, 0xc)
    GT_MEMBER(Ptr<Object_08917300_temporary_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08917300_temporary_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08917300_temporary_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08917520_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08917520_1, 0x8)
    GT_MEMBER(Ptr<Object_08917520_again>, f4, 0x4);
};

GT_STRUCT(Object_08917520_again, 0x4) {
    GT_STRUCT_BEGIN(Object_08917520_again, 0x4)
    GT_MEMBER(Ptr<Object_08917520_again_0>, method_table, 0x0);
};

GT_STRUCT(Object_08917520_again_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08917520_again_0, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089175C0_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_089175C0_inner, 0x4)
    GT_MEMBER(Ptr<Object_089175C0_table>, method_table, 0x0);
};

GT_STRUCT(Object_089175C0_table, 0x58) {
    GT_STRUCT_BEGIN(Object_089175C0_table, 0x58)
    GT_MEMBER(u32, target, 0x3c);
    GT_MEMBER(u32, thousandth_method, 0x40);
    GT_MEMBER(u32, default_method, 0x44);
    GT_MEMBER(u32, method_5500, 0x4c);
    GT_MEMBER(u32, ten_thousand_method, 0x54);
};

GT_STRUCT(Object_089176EC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_089176EC_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08917758_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08917758_1, 0x8)
    GT_MEMBER(Ptr<Object_08917758_object>, f4, 0x4);
};

GT_STRUCT(Object_08917758_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08917758_object, 0x4)
    GT_MEMBER(Ptr<Object_08917758_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08917758_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08917758_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08917848_given, 0x74) {
    GT_STRUCT_BEGIN(Object_08917848_given, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08917870, 0xc) {
    GT_STRUCT_BEGIN(Object_08917870, 0xc)
    GT_MEMBER(u32[1], entries, 0x8);
};

GT_STRUCT(Object_089178AC_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_089178AC_object, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08917918_result_v2, 0x78) {
    GT_STRUCT_BEGIN(Object_08917918_result_v2, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_08917938, 0x18) {
    GT_STRUCT_BEGIN(Object_08917938, 0x18)
    GT_MEMBER(u32[3], entries, 0x8);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08917940_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08917940_result, 0x0)
};

GT_STRUCT(Object_08917980_found, 0x70) {
    GT_STRUCT_BEGIN(Object_08917980_found, 0x70)
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_089179A8_found, 0x7c) {
    GT_STRUCT_BEGIN(Object_089179A8_found, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_089179D0_found, 0x88) {
    GT_STRUCT_BEGIN(Object_089179D0_found, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_089179F8, 0xc) {
    GT_STRUCT_BEGIN(Object_089179F8, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_089179F8_found, 0x80) {
    GT_STRUCT_BEGIN(Object_089179F8_found, 0x80)
    GT_MEMBER(float, first_float, 0x7c);
};

GT_STRUCT(Object_08917A20, 0xc) {
    GT_STRUCT_BEGIN(Object_08917A20, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917A30, 0xc) {
    GT_STRUCT_BEGIN(Object_08917A30, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917A30_found, 0x84) {
    GT_STRUCT_BEGIN(Object_08917A30_found, 0x84)
    GT_MEMBER(float, second_float, 0x80);
};

GT_STRUCT(Object_08917A58, 0xc) {
    GT_STRUCT_BEGIN(Object_08917A58, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917A68_object, 0x1fc5) {
    GT_STRUCT_BEGIN(Object_08917A68_object, 0x1fc5)
    GT_MEMBER(u8, f1FC4, 0x1fc4);
};

GT_STRUCT(Object_08917A7C, 0xc) {
    GT_STRUCT_BEGIN(Object_08917A7C, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917A7C_object, 0x1fcf) {
    GT_STRUCT_BEGIN(Object_08917A7C_object, 0x1fcf)
    GT_MEMBER(u8, f1FCE, 0x1fce);
};

GT_STRUCT(Object_08917A90, 0x10) {
    GT_STRUCT_BEGIN(Object_08917A90, 0x10)
    GT_MEMBER(Ptr<Object_0891FC34_3>, fC, 0xc);
};

GT_STRUCT(Object_08917A98, 0x10) {
    GT_STRUCT_BEGIN(Object_08917A98, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08917AA4, 0x10) {
    GT_STRUCT_BEGIN(Object_08917AA4, 0x10)
    GT_MEMBER(Ptr<Object_08917AA4_C>, fC, 0xc);
};

GT_STRUCT(Object_08917AA4_C, 0x0) {
    GT_STRUCT_BEGIN(Object_08917AA4_C, 0x0)
};

GT_STRUCT(Object_08917AC0, 0x10) {
    GT_STRUCT_BEGIN(Object_08917AC0, 0x10)
    GT_MEMBER(Ptr<Object_08917AC0_C>, fC, 0xc);
};

GT_STRUCT(Object_0891A854, 0x204) {
    GT_STRUCT_BEGIN(Object_0891A854, 0x204)
    GT_MEMBER(u32, float_bits, 0x200);
};

GT_STRUCT(Object_08917AC0_C, 0x1d24) {
    GT_STRUCT_BEGIN(Object_08917AC0_C, 0x1d24)
    GT_MEMBER(Object_0891A854, f1B20, 0x1b20);
};

GT_STRUCT(Object_08917ACC, 0x10) {
    GT_STRUCT_BEGIN(Object_08917ACC, 0x10)
    GT_MEMBER(Ptr<Object_08917ACC_answer>, answer, 0xc);
};

GT_STRUCT(Object_08917ACC_answer, 0x1fc8) {
    GT_STRUCT_BEGIN(Object_08917ACC_answer, 0x1fc8)
    GT_MEMBER(u8, f1FC7, 0x1fc7);
};

GT_STRUCT(Object_08917AD8, 0x10) {
    GT_STRUCT_BEGIN(Object_08917AD8, 0x10)
    GT_MEMBER(Ptr<Object_08917AD8_target>, target, 0xc);
};

GT_STRUCT(Object_08917AD8_target, 0x2107) {
    GT_STRUCT_BEGIN(Object_08917AD8_target, 0x2107)
    GT_MEMBER(u8, f1FC5, 0x1fc5);
    GT_MEMBER(u8, f2106, 0x2106);
};

GT_STRUCT(Object_08917AF0, 0x10) {
    GT_STRUCT_BEGIN(Object_08917AF0, 0x10)
    GT_MEMBER(Ptr<Object_08917B08_result>, inner, 0xc);
};

GT_STRUCT(Object_08917AFC, 0x10) {
    GT_STRUCT_BEGIN(Object_08917AFC, 0x10)
    GT_MEMBER(Ptr<Object_08917AFC_inner>, inner, 0xc);
};

GT_STRUCT(Object_08917AFC_inner, 0x2108) {
    GT_STRUCT_BEGIN(Object_08917AFC_inner, 0x2108)
    GT_MEMBER(u8, f2107, 0x2107);
};

GT_STRUCT(Object_08917B08_result, 0x2108) {
    GT_STRUCT_BEGIN(Object_08917B08_result, 0x2108)
    GT_MEMBER(u8, f2107, 0x2107);
};

GT_STRUCT(Object_08917B60_found, 0xc) {
    GT_STRUCT_BEGIN(Object_08917B60_found, 0xc)
    GT_MEMBER(u8, found_flag, 0xb);
};

GT_STRUCT(Object_08917C2C, 0x10) {
    GT_STRUCT_BEGIN(Object_08917C2C, 0x10)
    GT_MEMBER(Ptr<Object_0891FC34_3>, fC, 0xc);
};

GT_STRUCT(Object_08917C2C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08917C2C_1, 0xc)
    GT_MEMBER(Ptr<Object_08917C2C_entry>, entries, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, fallback_index, 0x8);
};

GT_STRUCT(Object_08917C2C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08917C2C_entry, 0x8)
    GT_MEMBER(u32, key_low, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
};

GT_STRUCT(Object_08917C70, 0x10) {
    GT_STRUCT_BEGIN(Object_08917C70, 0x10)
    GT_MEMBER(Ptr<Object_0891FC34_3>, fC, 0xc);
};

GT_STRUCT(Object_08917D38_queued, 0xc1) {
    GT_STRUCT_BEGIN(Object_08917D38_queued, 0xc1)
    GT_MEMBER(u8, fC0, 0xc0);
};

GT_STRUCT(Object_08917E1C, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E1C, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917E1C_object, 0x2106) {
    GT_STRUCT_BEGIN(Object_08917E1C_object, 0x2106)
    GT_MEMBER(u8, f2105, 0x2105);
};

GT_STRUCT(Object_08917E30, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E30, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917E30_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E30_2, 0xc)
    GT_MEMBER(u32, scale_x, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08917E90, 0x10) {
    GT_STRUCT_BEGIN(Object_08917E90, 0x10)
    GT_MEMBER(Ptr<Object_0891FC34_3>, entries, 0x8);
    GT_MEMBER(Ptr<Object_0882A278_result>, fC, 0xc);
};

GT_STRUCT(Object_08917EC4, 0xc) {
    GT_STRUCT_BEGIN(Object_08917EC4, 0xc)
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
};

GT_STRUCT(Object_08917F54, 0x14) {
    GT_STRUCT_BEGIN(Object_08917F54, 0x14)
    GT_MEMBER(Ptr<Object_08917F54_8>, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08917F54_8, 0x2181) {
    GT_STRUCT_BEGIN(Object_08917F54_8, 0x2181)
    GT_MEMBER(u8, f2180, 0x2180);
};

GT_STRUCT(Object_08917F78, 0xc) {
    GT_STRUCT_BEGIN(Object_08917F78, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08917F78_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08917F78_1, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917FAC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08917FAC_1, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917FE0, 0xc) {
    GT_STRUCT_BEGIN(Object_08917FE0, 0xc)
    GT_MEMBER(Ptr<Object_08917FE0_8>, f8, 0x8);
};

GT_STRUCT(Object_08918EA8, 0x204) {
    GT_STRUCT_BEGIN(Object_08918EA8, 0x204)
    GT_MEMBER(Ptr<Object_08918EA8_attached>, attached, 0x200);
};

GT_STRUCT(Object_08917FE0_8, 0x6e4) {
    GT_STRUCT_BEGIN(Object_08917FE0_8, 0x6e4)
    GT_MEMBER(Object_08918EA8, f4E0, 0x4e0);
};

GT_STRUCT(Object_08917FEC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08917FEC_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08917FEC_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08917FEC_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08917FEC_given, 0x6c) {
    GT_STRUCT_BEGIN(Object_08917FEC_given, 0x6c)
    GT_MEMBER(Object_08917FEC_result, f5C, 0x5c);
};

GT_STRUCT(Object_08918040_result, 0xa0) {
    GT_STRUCT_BEGIN(Object_08918040_result, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08918040_result_v2, 0xb0) {
    GT_STRUCT_BEGIN(Object_08918040_result_v2, 0xb0)
    GT_MEMBER(Object_08918040_result, f10, 0x10);
};

GT_STRUCT(Object_08918148_entry, 0xc1) {
    GT_STRUCT_BEGIN(Object_08918148_entry, 0xc1)
    GT_MEMBER(u8, entry_flag, 0xc0);
};

GT_STRUCT(Object_08918498, 0xc) {
    GT_STRUCT_BEGIN(Object_08918498, 0xc)
    GT_MEMBER(u32[1], cameras, 0x8);
};

GT_STRUCT(Object_08918498_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08918498_3, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08918844, 0x20) {
    GT_STRUCT_BEGIN(Object_08918844, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, inner, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x1c);
};

GT_STRUCT(Object_08918AEC, 0x8) {
    GT_STRUCT_BEGIN(Object_08918AEC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08917938>, member, 0x4);
};

GT_STRUCT(Object_08918D88_1, 0xbc) {
    GT_STRUCT_BEGIN(Object_08918D88_1, 0xbc)
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(u32, flags, 0x9c);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fB8, 0xb8);
};

GT_STRUCT(Object_08918B40, 0x418) {
    GT_STRUCT_BEGIN(Object_08918B40, 0x418)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08918D88_1, f10, 0x10);
    GT_MEMBER(u8, fCC, 0xcc);
    GT_MEMBER(u32, f1F4, 0x1f4);
    GT_MEMBER(Ptr<Object_08907AA0>, first_table, 0x1f8);
    GT_MEMBER(Ptr<Object_08907AA0>, second_table, 0x1fc);
    GT_MEMBER(Ptr<Object_08918D88_2>, previous, 0x200);
    GT_MEMBER(Ptr<Object_0891A698>, block, 0x204);
    GT_MEMBER(float, timer, 0x208);
    GT_MEMBER(Object_08926514, f20C, 0x20c);
    GT_MEMBER(Object_08926514, f268, 0x268);
    GT_MEMBER(u32, f2C4, 0x2c4);
    GT_MEMBER(u32, f2F0, 0x2f0);
    GT_MEMBER(u32, f31C, 0x31c);
    GT_MEMBER(u32, f348, 0x348);
    GT_MEMBER(u32, f374, 0x374);
    GT_MEMBER(u32, f3A0, 0x3a0);
    GT_MEMBER(Object_08926398, f3CC, 0x3cc);
    GT_MEMBER(float, unit_value, 0x3f8);
    GT_MEMBER(u8, f3FC, 0x3fc);
    GT_MEMBER(Ptr<Object_08918D88_2>, list, 0x400);
    GT_MEMBER(u32, f404, 0x404);
    GT_MEMBER(u8, f408, 0x408);
    GT_MEMBER(float, elapsed_time, 0x40c);
    GT_MEMBER(u32, flags, 0x410);
    GT_MEMBER(float, near_limit, 0x414);
};

GT_STRUCT(Object_08918D88_2, 0x7c) {
    GT_STRUCT_BEGIN(Object_08918D88_2, 0x7c)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(float, start_time, 0x4);
    GT_MEMBER(float, end_time, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(Ptr<u32>, f34, 0x34);
    GT_MEMBER(Ptr<u32>, f38, 0x38);
    GT_MEMBER(Ptr<u32>, f3C, 0x3c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(float, fov_low, 0x5c);
    GT_MEMBER(float, fov_high, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_08918EA8_attached, 0xc) {
    GT_STRUCT_BEGIN(Object_08918EA8_attached, 0xc)
    GT_MEMBER(float, attached_float, 0x8);
};

GT_STRUCT(Object_08918EF4, 0x1fc) {
    GT_STRUCT_BEGIN(Object_08918EF4, 0x1fc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Vector4, f50, 0x50);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f1E0, 0x1e0);
    GT_MEMBER(Vector4, f1E4, 0x1e4);
    GT_MEMBER(u32, f1F8, 0x1f8);
};

GT_STRUCT(Object_08918F70, 0x410) {
    GT_STRUCT_BEGIN(Object_08918F70, 0x410)
    GT_MEMBER(Ptr<Object_08907AA0>, f1FC, 0x1fc);
    GT_MEMBER(float, f40C, 0x40c);
};

GT_STRUCT(Object_089190BC_found, 0x1c) {
    GT_STRUCT_BEGIN(Object_089190BC_found, 0x1c)
    GT_MEMBER(float, position, 0x0);
    GT_MEMBER(u32, step, 0x18);
};

GT_STRUCT(Object_08919114, 0x1fc) {
    GT_STRUCT_BEGIN(Object_08919114, 0x1fc)
    GT_MEMBER(Ptr<Object_08907AA0>, inner_steps, 0x1f8);
};

GT_STRUCT(Object_08919114_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08919114_given, 0x0)
};

GT_STRUCT(Object_0891A2C0_vt, 0x8) {
    GT_STRUCT_BEGIN(Object_0891A2C0_vt, 0x8)
    GT_MEMBER(u32, destroy_method, 0x4);
};

GT_STRUCT(Object_0891A454, 0x1f0) {
    GT_STRUCT_BEGIN(Object_0891A454, 0x1f0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Vector3, angles, 0x60);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(float, factor, 0xa4);
    GT_MEMBER(float, ten, 0xa8);
    GT_MEMBER(Vector3, position, 0x1e4);
};

GT_STRUCT(Object_0891A548, 0x84) {
    GT_STRUCT_BEGIN(Object_0891A548, 0x84)
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_0891A568, 0x1fc) {
    GT_STRUCT_BEGIN(Object_0891A568, 0x1fc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891A698>, child, 0x1f8);
};

GT_STRUCT(Object_0891A698, 0xf0) {
    GT_STRUCT_BEGIN(Object_0891A698, 0xf0)
    GT_MEMBER(Ptr<Object_0891A2C0_vt>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, angle, 0x1c);
    GT_MEMBER(float, previous_second, 0x20);
    GT_MEMBER(float, previous_first, 0x24);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, marker, 0x29);
    GT_MEMBER(Object_08926784, angle_x, 0x2c);
    GT_MEMBER(Object_08926784, f58, 0x58);
    GT_MEMBER(Object_08926784, angle_z, 0x84);
    GT_MEMBER(float, angles, 0xb0);
    GT_MEMBER(float, scale, 0xc0);
    GT_MEMBER(float, position_x, 0xc4);
    GT_MEMBER(float, position_y, 0xc8);
    GT_MEMBER(float, position_z, 0xcc);
    GT_MEMBER(float, position_w, 0xd0);
    GT_MEMBER(float, quaternion_x, 0xd4);
    GT_MEMBER(float, quaternion_y, 0xd8);
    GT_MEMBER(float, quaternion_z, 0xdc);
    GT_MEMBER(float, quaternion_w, 0xe0);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(float, fE8, 0xe8);
    GT_MEMBER(float, fEC, 0xec);
};

GT_STRUCT(Object_0891A6BC, 0x208) {
    GT_STRUCT_BEGIN(Object_0891A6BC, 0x208)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0892779C>, f1E0, 0x1e0);
    GT_MEMBER(Ptr<Object_0891A698>, child, 0x1f8);
    GT_MEMBER(u32, kind, 0x1fc);
    GT_MEMBER(float, f200, 0x200);
    GT_MEMBER(float, pull_factor, 0x204);
};

GT_STRUCT(Object_0891A86C, 0x1fc) {
    GT_STRUCT_BEGIN(Object_0891A86C, 0x1fc)
    GT_MEMBER(Ptr<Object_0891A698>, f1F8, 0x1f8);
};

GT_STRUCT(Object_0891A98C_result, 0x10) {
    GT_STRUCT_BEGIN(Object_0891A98C_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0891A98C, 0x70) {
    GT_STRUCT_BEGIN(Object_0891A98C, 0x70)
    GT_MEMBER(Object_0891A98C_result, f60, 0x60);
};

GT_STRUCT(Object_0891A98C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_0891A98C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0891AA0C_result, 0x10) {
    GT_STRUCT_BEGIN(Object_0891AA0C_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0891AA0C, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0891AA0C, 0x1f4)
    GT_MEMBER(Object_0891AA0C_result, f1E4, 0x1e4);
};

GT_STRUCT(Object_0891AA0C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_0891AA0C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0891B64C, 0xc) {
    GT_STRUCT_BEGIN(Object_0891B64C, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_0891B64C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0891B64C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0891B7D0_pair_pointer, 0x8) {
    GT_STRUCT_BEGIN(Object_0891B7D0_pair_pointer, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0891B7D0_pair_pointer_4>, f4, 0x4);
};

GT_STRUCT(Object_0891B7D0_pair_pointer_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0891B7D0_pair_pointer_4, 0x4)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
};

GT_STRUCT(Object_0891B7D0_with_low, 0x4) {
    GT_STRUCT_BEGIN(Object_0891B7D0_with_low, 0x4)
    GT_MEMBER(Ptr<Object_0891B7D0_pair_pointer>, f0, 0x0);
};

GT_STRUCT(Object_0891C578, 0x244) {
    GT_STRUCT_BEGIN(Object_0891C578, 0x244)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u8, fC0, 0xc0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, node, 0x1e0);
    GT_MEMBER(float, f1E4, 0x1e4);
    GT_MEMBER(float, f1E8, 0x1e8);
    GT_MEMBER(float, f1EC, 0x1ec);
    GT_MEMBER(float, f1F0, 0x1f0);
    GT_MEMBER(Vector3, row_a, 0x1f8);
    GT_MEMBER(Vector3, row_b, 0x204);
    GT_MEMBER(Vector3, row_c, 0x210);
    GT_MEMBER(float, f21C, 0x21c);
    GT_MEMBER(float, f220, 0x220);
    GT_MEMBER(float, f224, 0x224);
    GT_MEMBER(float, f228, 0x228);
    GT_MEMBER(float, f22C, 0x22c);
    GT_MEMBER(float, f230, 0x230);
    GT_MEMBER(float, f234, 0x234);
    GT_MEMBER(float, step_accumulator, 0x238);
    GT_MEMBER(u32, phase, 0x23c);
    GT_MEMBER(u32, f240, 0x240);
};

GT_STRUCT(Object_0891C920_copy, 0x10) {
    GT_STRUCT_BEGIN(Object_0891C920_copy, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0891C614, 0x200) {
    GT_STRUCT_BEGIN(Object_0891C614, 0x200)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_0891C920_copy, copy, 0x10);
    GT_MEMBER(Ptr<Object_0891FC34_3>, target_object, 0x1e0);
    GT_MEMBER(s32, elapsed_ticks, 0x1f4);
    GT_MEMBER(Ptr<Object_0891FC34_3>, member_list, 0x1fc);
};

GT_STRUCT(Object_0891C64C_table, 0x48) {
    GT_STRUCT_BEGIN(Object_0891C64C_table, 0x48)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, method, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, member_call_handler, 0x38);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_0891F6CC_view, 0x40) {
    GT_STRUCT_BEGIN(Object_0891F6CC_view, 0x40)
    GT_MEMBER(u32[4], f30, 0x30);
};

GT_STRUCT(Object_0891F6CC_eye, 0x18) {
    GT_STRUCT_BEGIN(Object_0891F6CC_eye, 0x18)
    GT_MEMBER(u32[6], f0, 0x0);
};

GT_STRUCT(Object_0891C6A0, 0x23c) {
    GT_STRUCT_BEGIN(Object_0891C6A0, 0x23c)
    GT_MEMBER(Ptr<Object_0891C6A0_0>, method_table, 0x0);
    GT_MEMBER(Object_0891F6CC_view, view, 0x10);
    GT_MEMBER(u32[4], f50, 0x50);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(float, roll, 0x80);
    GT_MEMBER(u8, fC0, 0xc0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, target, 0x1e0);
    GT_MEMBER(u32, f1E4, 0x1e4);
    GT_MEMBER(Object_0891F6CC_eye, eye, 0x1f8);
    GT_MEMBER(float, f210, 0x210);
    GT_MEMBER(float, f214, 0x214);
    GT_MEMBER(float, elapsed_time, 0x218);
    GT_MEMBER(u32, phase_index, 0x21c);
    GT_MEMBER(u32, f220, 0x220);
    GT_MEMBER(u32, mode_index, 0x224);
    GT_MEMBER(u32, scaled_value, 0x228);
    GT_MEMBER(u8, f22C, 0x22c);
    GT_MEMBER(u32, mode, 0x230);
    GT_MEMBER(float, weight, 0x234);
    GT_MEMBER(float, phase, 0x238);
};

GT_STRUCT(Object_0891C6A0_0, 0x48) {
    GT_STRUCT_BEGIN(Object_0891C6A0_0, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_0891C7C4, 0x1c) {
    GT_STRUCT_BEGIN(Object_0891C7C4, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0891C7C4_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_0891C7C4_2, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0891C920_record, 0x14) {
    GT_STRUCT_BEGIN(Object_0891C920_record, 0x14)
    GT_MEMBER(s32, f10, 0x10);
};

GT_STRUCT(Object_0891CA34_record, 0x8c) {
    GT_STRUCT_BEGIN(Object_0891CA34_record, 0x8c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
};

GT_STRUCT(Object_0891CA34_record_v10, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v10, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v11, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v11, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v12, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v12, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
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
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v13, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v13, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v14, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v14, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v15, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v15, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v16, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v16, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v17, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v17, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v18, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v18, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v19, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v19, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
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
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v2, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v2, 0x48)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v20, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v20, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v21, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v21, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v22, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v22, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v23, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v23, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v24, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v24, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v3, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v3, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v4, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v4, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v5, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v5, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v6, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v6, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v7, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v7, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v8, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v8, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891CA34_record_v9, 0x48) {
    GT_STRUCT_BEGIN(Object_0891CA34_record_v9, 0x48)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_0891E2A8_2, 0x44) {
    GT_STRUCT_BEGIN(Object_0891E2A8_2, 0x44)
    GT_MEMBER(u32[16], f0, 0x0);
    GT_MEMBER(u32, kind, 0x40);
};

GT_STRUCT(Object_0891E5BC_row, 0x48) {
    GT_STRUCT_BEGIN(Object_0891E5BC_row, 0x48)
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
};

GT_STRUCT(Object_0891F110_2, 0x10) {
    GT_STRUCT_BEGIN(Object_0891F110_2, 0x10)
    GT_MEMBER(float, blend, 0x0);
    GT_MEMBER(u32, steps, 0xc);
};

GT_STRUCT(Object_0891F6CC_2, 0x10) {
    GT_STRUCT_BEGIN(Object_0891F6CC_2, 0x10)
    GT_MEMBER(u32, time_delta, 0xc);
};

GT_STRUCT(Object_0891F6CC_delta, 0xc) {
    GT_STRUCT_BEGIN(Object_0891F6CC_delta, 0xc)
    GT_MEMBER(Vector3, f0, 0x0);
};

GT_STRUCT(Object_0891F6CC_pose, 0x20) {
    GT_STRUCT_BEGIN(Object_0891F6CC_pose, 0x20)
    GT_MEMBER(u32[6], f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0891FC34, 0x14) {
    GT_STRUCT_BEGIN(Object_0891FC34, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, scene, 0x8);
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Ptr<Object_0891FC34_2>, position, 0x10);
};

GT_STRUCT(Object_0891FC34_2, 0x20) {
    GT_STRUCT_BEGIN(Object_0891FC34_2, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0891FD68_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0891FD68_slot, 0x4)
    GT_MEMBER(Ptr<Object_0891FD68_object>, f0, 0x0);
};

GT_STRUCT(Object_0891FC34_3, 0x21a4) {
    GT_STRUCT_BEGIN(Object_0891FC34_3, 0x21a4)
    GT_MEMBER(Ptr<Object_0891C64C_table>, method_table, 0x0);
    GT_MEMBER(Object_08BDCDC4_result, area, 0x10);
    GT_MEMBER(u32[4], f50, 0x50);
    GT_MEMBER(u32[4], f60, 0x60);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u8, changed_flag, 0xc0);
    GT_MEMBER(u32, f1F4, 0x1f4);
    GT_MEMBER(float, f1F8, 0x1f8);
    GT_MEMBER(u32, state, 0x1fc);
    GT_MEMBER(Object_0891FC34_2, camera_state, 0x200);
    GT_MEMBER(Object_0891FC34_2, f220, 0x220);
    GT_MEMBER(Ptr<Object_08865F04_2>, key, 0x240);
    GT_MEMBER(Ptr<Object_08920064_result>, target_vehicle, 0x244);
    GT_MEMBER(u32, index, 0x248);
    GT_MEMBER(u8[4], f24C, 0x24c);
    GT_MEMBER(Object_0891FD68_slot[13], slots, 0x250);
    GT_MEMBER(u32, kind, 0x284);
    GT_MEMBER(Object_0891C578, f290, 0x290);
    GT_MEMBER(Object_08918B40, first_tables, 0x4e0);
    GT_MEMBER(Object_0891A454, f900, 0x900);
    GT_MEMBER(Object_0891A568, fB00, 0xb00);
    GT_MEMBER(Object_0891C614, fD00, 0xd00);
    GT_MEMBER(Object_08918B40, second_tables, 0xf00);
    GT_MEMBER(u32, f1320, 0x1320);
    GT_MEMBER(u32, f1520, 0x1520);
    GT_MEMBER(u32, f1720, 0x1720);
    GT_MEMBER(Object_08918EF4, f1920, 0x1920);
    GT_MEMBER(Object_0891A6BC, state_machine, 0x1b20);
    GT_MEMBER(Object_0891C6A0, f1D30, 0x1d30);
    GT_MEMBER(u32[13], entries, 0x1f70);
    GT_MEMBER(Ptr<Object_0891FC34_3>, current_entry, 0x1fa4);
    GT_MEMBER(Ptr<Object_08927148_1>, f1FA8, 0x1fa8);
    GT_MEMBER(u32, f1FAC, 0x1fac);
    GT_MEMBER(u32, f1FB0, 0x1fb0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, previous_entry, 0x1fb4);
    GT_MEMBER(Ptr<Object_08927148_1>, mode, 0x1fb8);
    GT_MEMBER(u8, flag_a, 0x1fbc);
    GT_MEMBER(u8, flag_b, 0x1fbd);
    GT_MEMBER(u8, flag_c, 0x1fbe);
    GT_MEMBER(u32, mask_index, 0x1fc0);
    GT_MEMBER(u8, update_flag, 0x1fc4);
    GT_MEMBER(u8, pending_flag, 0x1fc5);
    GT_MEMBER(u8, f1FC6, 0x1fc6);
    GT_MEMBER(u8, initialized_flag, 0x1fc7);
    GT_MEMBER(u32, counter, 0x1fc8);
    GT_MEMBER(u8, selector, 0x1fcc);
    GT_MEMBER(u8, f1FCD, 0x1fcd);
    GT_MEMBER(u8, enabled, 0x1fce);
    GT_MEMBER(u8, locked_flag, 0x1fcf);
    GT_MEMBER(Ptr<Object_08927148_1>, default_entry, 0x1fd0);
    GT_MEMBER(Object_08925A90, state_record, 0x1fd4);
    GT_MEMBER(Object_08925A90, alternate_record, 0x2010);
    GT_MEMBER(u8, record_selector, 0x204c);
    GT_MEMBER(u32, mode_counter, 0x2050);
    GT_MEMBER(u8, step, 0x2054);
    GT_MEMBER(Object_08928880_1, state_copy, 0x2058);
    GT_MEMBER(u32, first_x, 0x20e4);
    GT_MEMBER(u32, first_y, 0x20e8);
    GT_MEMBER(u32, first_z, 0x20ec);
    GT_MEMBER(u32, first_w, 0x20f0);
    GT_MEMBER(u32, second_x, 0x20f4);
    GT_MEMBER(u32, second_y, 0x20f8);
    GT_MEMBER(u32, second_z, 0x20fc);
    GT_MEMBER(float, second_w, 0x2100);
    GT_MEMBER(u8, f2104, 0x2104);
    GT_MEMBER(u8, f2105, 0x2105);
    GT_MEMBER(u8, f2106, 0x2106);
    GT_MEMBER(u8, projection_flag, 0x2107);
    GT_MEMBER(u32, scale_x, 0x2108);
    GT_MEMBER(u32, scale_y, 0x210c);
    GT_MEMBER(u32, scale_z, 0x2110);
    GT_MEMBER(u8, position_valid, 0x2114);
    GT_MEMBER(Object_08928E24_t2, cached_position, 0x2118);
    GT_MEMBER(Object_088D2D10_1, floor_result, 0x2124);
    GT_MEMBER(u32, cached_result, 0x215c);
    GT_MEMBER(Object_08928E24_a1, records, 0x2160);
    GT_MEMBER(u32, f216C, 0x216c);
    GT_MEMBER(Ptr<Object_0891FC34_3>, owner, 0x2170);
    GT_MEMBER(Object_08928E24_a3, secondary_records, 0x2174);
    GT_MEMBER(u8, answer_flag, 0x2180);
    GT_MEMBER(Object_08927148_1[2], modes, 0x2184);
};

GT_STRUCT(Object_0891FC94, 0x10) {
    GT_STRUCT_BEGIN(Object_0891FC94, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_0891FCD8, 0x10) {
    GT_STRUCT_BEGIN(Object_0891FCD8, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0891FC34_2>, fC, 0xc);
};

GT_STRUCT(Object_0891FD28, 0xc) {
    GT_STRUCT_BEGIN(Object_0891FD28, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
};

GT_STRUCT(Object_0891FD68_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0891FD68_object, 0x4)
    GT_MEMBER(Ptr<Object_0891FD68_table>, table_pointer, 0x0);
};

GT_STRUCT(Object_0891FD68_table, 0x8) {
    GT_STRUCT_BEGIN(Object_0891FD68_table, 0x8)
    GT_MEMBER(u32, call_target, 0x4);
};

GT_STRUCT(Object_0891FE68_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0891FE68_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0891FF94, 0x200) {
    GT_STRUCT_BEGIN(Object_0891FF94, 0x200)
    GT_MEMBER(u32, f1FC, 0x1fc);
};

}  // namespace gt::game
