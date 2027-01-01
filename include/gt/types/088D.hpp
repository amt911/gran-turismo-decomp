// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_088D0590, 0xa0) {
    GT_STRUCT_BEGIN(Object_088D0590, 0xa0)
    GT_MEMBER(float[16], f0, 0x0);
    GT_MEMBER(float[16], f40, 0x40);
    GT_MEMBER(Object_088D04F0, source_record, 0x88);
    GT_MEMBER(Object_088D04FC, copy_record, 0x90);
    GT_MEMBER(Object_088D04FC, transfer_record, 0x98);
};

GT_STRUCT(Object_088D05BC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088D05BC_object, 0x4)
    GT_MEMBER(Ptr<Object_088D05BC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088D05BC_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088D05BC_object_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088D089C, 0x24) {
    GT_STRUCT_BEGIN(Object_088D089C, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088D0924, 0x48) {
    GT_STRUCT_BEGIN(Object_088D0924, 0x48)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_088D09E8, 0x80) {
    GT_STRUCT_BEGIN(Object_088D09E8, 0x80)
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_088D0CCC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088D0CCC_object, 0x4)
    GT_MEMBER(Ptr<Object_088D0CCC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088D0CCC_object_0, 0x94) {
    GT_STRUCT_BEGIN(Object_088D0CCC_object_0, 0x94)
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_088D0D78_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088D0D78_object, 0x4)
    GT_MEMBER(Ptr<Object_088D0D78_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088D0D78_object_0, 0x24) {
    GT_STRUCT_BEGIN(Object_088D0D78_object_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088D0F38_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_088D0F38_inner, 0x4)
    GT_MEMBER(Ptr<Object_088D0F38_inner_0>, method_table, 0x0);
};

GT_STRUCT(Object_088D0F38_inner_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_088D0F38_inner_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088D0F98, 0x8) {
    GT_STRUCT_BEGIN(Object_088D0F98, 0x8)
    GT_MEMBER(u32, wrapped_steps, 0x0);
    GT_MEMBER(float, fraction, 0x4);
};

GT_STRUCT(Object_088D0F98_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088D0F98_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, fraction, 0x4);
};

GT_STRUCT(Object_088D1010, 0x80) {
    GT_STRUCT_BEGIN(Object_088D1010, 0x80)
    GT_MEMBER(u32[1], f7C, 0x7c);
};

GT_STRUCT(Object_088D13E0_bounds, 0x8) {
    GT_STRUCT_BEGIN(Object_088D13E0_bounds, 0x8)
    GT_MEMBER(float, bound, 0x4);
};

GT_STRUCT(Object_088D13E0_scene, 0x4) {
    GT_STRUCT_BEGIN(Object_088D13E0_scene, 0x4)
    GT_MEMBER(Ptr<Object_088D13E0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_088D13E0_vtable, 0x40) {
    GT_STRUCT_BEGIN(Object_088D13E0_vtable, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_088D176C, 0x1cc) {
    GT_STRUCT_BEGIN(Object_088D176C, 0x1cc)
    GT_MEMBER(u32, f1C0, 0x1c0);
    GT_MEMBER(u32, tail_second, 0x1c4);
    GT_MEMBER(u32, tail_third, 0x1c8);
};

GT_STRUCT(Object_088D1858_2_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088D1858_2_0, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D1D90, 0xc) {
    GT_STRUCT_BEGIN(Object_088D1D90, 0xc)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D1858_2, 0x314) {
    GT_STRUCT_BEGIN(Object_088D1858_2, 0x314)
    GT_MEMBER(Object_088D1858_2_0[1], entries, 0x0);
    GT_MEMBER(Object_088D1D90[16], button_entries, 0xc);
    GT_MEMBER(u32[16], fCC, 0xcc);
    GT_MEMBER(u32[16], f10C, 0x10c);
    GT_MEMBER(Object_088D1D90[17], extra_time_entries, 0x14c);
    GT_MEMBER(u32, f218, 0x218);
    GT_MEMBER(u32, f21C, 0x21c);
    GT_MEMBER(Object_088D1D90, extra_entry, 0x220);
    GT_MEMBER(Object_088D1D90, threshold_entry, 0x22c);
    GT_MEMBER(Object_088D1D90[17], f238, 0x238);
    GT_MEMBER(u32, f310, 0x310);
};

GT_STRUCT(Object_088D1F88, 0xc) {
    GT_STRUCT_BEGIN(Object_088D1F88, 0xc)
    GT_MEMBER(u32[1], mask, 0x8);
};

GT_STRUCT(Object_088D201C, 0x8) {
    GT_STRUCT_BEGIN(Object_088D201C, 0x8)
    GT_MEMBER(u32, hundredths_of_second, 0x4);
};

GT_STRUCT(Object_088D2098_1, 0xc9) {
    GT_STRUCT_BEGIN(Object_088D2098_1, 0xc9)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_088D2098_middle, 0x0) {
    GT_STRUCT_BEGIN(Object_088D2098_middle, 0x0)
};

GT_STRUCT(Object_088D2098_head, 0xc0) {
    GT_STRUCT_BEGIN(Object_088D2098_head, 0xc0)
    GT_MEMBER(Object_088D2098_middle, fC0, 0xc0);
};

GT_STRUCT(Object_088D2320_t0b, 0xc) {
    GT_STRUCT_BEGIN(Object_088D2320_t0b, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D2320_t2, 0xc) {
    GT_STRUCT_BEGIN(Object_088D2320_t2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D2320_t0c, 0x10) {
    GT_STRUCT_BEGIN(Object_088D2320_t0c, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D2320, 0x314) {
    GT_STRUCT_BEGIN(Object_088D2320, 0x314)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_088D2320_t0b, f20C, 0x20c);
    GT_MEMBER(u32, f218, 0x218);
    GT_MEMBER(Object_088D2320_t2, f220, 0x220);
    GT_MEMBER(Object_088D2320_t0c, f304, 0x304);
};

GT_STRUCT(Object_088D2320_1, 0x109) {
    GT_STRUCT_BEGIN(Object_088D2320_1, 0x109)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_088D2320_t3, 0x0) {
    GT_STRUCT_BEGIN(Object_088D2320_t3, 0x0)
};

GT_STRUCT(Object_088D2320_a3, 0x40) {
    GT_STRUCT_BEGIN(Object_088D2320_a3, 0x40)
    GT_MEMBER(Object_088D2320_t3, f40, 0x40);
};

GT_STRUCT(Object_088D2320_t1, 0x100) {
    GT_STRUCT_BEGIN(Object_088D2320_t1, 0x100)
    GT_MEMBER(Object_088D2320_a3, fC0, 0xc0);
};

GT_STRUCT(Object_088D2594_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2594_2, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_088D2674_entries, 0xc) {
    GT_STRUCT_BEGIN(Object_088D2674_entries, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D2808, 0x304) {
    GT_STRUCT_BEGIN(Object_088D2808, 0x304)
    GT_MEMBER(Object_088D1D90, slots, 0x22c);
    GT_MEMBER(Object_088D1D90, record, 0x238);
    GT_MEMBER(Object_088D1D90, f2F8, 0x2f8);
};

GT_STRUCT(Object_088D2808_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088D2808_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D2808_table, 0x84) {
    GT_STRUCT_BEGIN(Object_088D2808_table, 0x84)
    GT_MEMBER(u32[1], f80, 0x80);
};

GT_STRUCT(Object_088D2A5C, 0x8) {
    GT_STRUCT_BEGIN(Object_088D2A5C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088D2A68, 0x8) {
    GT_STRUCT_BEGIN(Object_088D2A68, 0x8)
    GT_MEMBER(Ptr<Object_08865F04_2>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088D2A74, 0x8) {
    GT_STRUCT_BEGIN(Object_088D2A74, 0x8)
    GT_MEMBER(Ptr<Object_08865F04_2>, header, 0x0);
    GT_MEMBER(Ptr<Object_088D2A74_4>, f4, 0x4);
};

GT_STRUCT(Object_088D2A74_4, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2A74_4, 0x4)
    GT_MEMBER(Ptr<Object_088D2A74_4_0>, f0, 0x0);
};

GT_STRUCT(Object_088D2A74_4_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088D2A74_4_0, 0xc)
    GT_MEMBER(Ptr<Object_088D2B34_result>, f8, 0x8);
};

GT_STRUCT(Object_088D2B34_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2B34_object, 0x4)
    GT_MEMBER(Ptr<Object_088D2B34_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088D2B34_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088D2B34_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D2B34_result, 0x26) {
    GT_STRUCT_BEGIN(Object_088D2B34_result, 0x26)
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
};

GT_STRUCT(Object_088D2BB8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2BB8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D2BC0, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2BC0, 0x4)
    GT_MEMBER(Ptr<Object_08865F04_2>, f0, 0x0);
};

GT_STRUCT(Object_088D2C8C, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2C8C, 0x4)
    GT_MEMBER(Ptr<Object_08865F04_2>, track, 0x0);
};

GT_STRUCT(Object_088D2D10, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2D10, 0x4)
    GT_MEMBER(Ptr<Object_08865F04_2>, course, 0x0);
};

GT_STRUCT(Object_088D2D2C, 0xc) {
    GT_STRUCT_BEGIN(Object_088D2D2C, 0xc)
    GT_MEMBER(Vector3, point, 0x0);
};

GT_STRUCT(Object_088D2D2C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088D2D2C_1, 0x4)
    GT_MEMBER(Ptr<Object_08865F04_2>, course, 0x0);
};

GT_STRUCT(Object_088D2E78_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_088D2E78_entry, 0x14)
    GT_MEMBER(u32, mode, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088D2E78_object, 0x14) {
    GT_STRUCT_BEGIN(Object_088D2E78_object, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088D2F70, 0x24) {
    GT_STRUCT_BEGIN(Object_088D2F70, 0x24)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_088D2F9C, 0x24) {
    GT_STRUCT_BEGIN(Object_088D2F9C, 0x24)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(Vector3, fC, 0xc);
    GT_MEMBER(float, distance, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_088D2FC8, 0x24) {
    GT_STRUCT_BEGIN(Object_088D2FC8, 0x24)
    GT_MEMBER(Vector3, position, 0x0);
    GT_MEMBER(Object_088FE3C0_3, second_table_pose, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, pose_kind, 0x20);
};

GT_STRUCT(Object_088D3020_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_088D3020_entry, 0x14)
    GT_MEMBER(u32, event_type, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088D3020_given, 0x50) {
    GT_STRUCT_BEGIN(Object_088D3020_given, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_088D31B0_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_088D31B0_entry, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D31B0_object, 0x14) {
    GT_STRUCT_BEGIN(Object_088D31B0_object, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088D32E0, 0xc) {
    GT_STRUCT_BEGIN(Object_088D32E0, 0xc)
    GT_MEMBER(Vector3, position, 0x0);
};

GT_STRUCT(Object_088D351C, 0x30) {
    GT_STRUCT_BEGIN(Object_088D351C, 0x30)
    GT_MEMBER(Vector3, f0, 0x0);
    GT_MEMBER(Vector3, fC, 0xc);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_088D351C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088D351C_2, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088D351C_3, 0xc) {
    GT_STRUCT_BEGIN(Object_088D351C_3, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088D351C_direction, 0xc) {
    GT_STRUCT_BEGIN(Object_088D351C_direction, 0xc)
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088D351C_vertices_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088D351C_vertices_0, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(s16, fC, 0xc);
};

GT_STRUCT(Object_088D351C_vertices, 0x10) {
    GT_STRUCT_BEGIN(Object_088D351C_vertices, 0x10)
    GT_MEMBER(Object_088D351C_vertices_0[1], vertex_entries, 0x0);
};

GT_STRUCT(Object_088D4014, 0x24) {
    GT_STRUCT_BEGIN(Object_088D4014, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_088D4310, 0x0) {
    GT_STRUCT_BEGIN(Object_088D4310, 0x0)
};

GT_STRUCT(Object_088D43A8, 0x88) {
    GT_STRUCT_BEGIN(Object_088D43A8, 0x88)
    GT_MEMBER(Object_088D4768_1[3], records, 0x0);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f79, 0x79);
    GT_MEMBER(u8, f7A, 0x7a);
    GT_MEMBER(u32, session_id, 0x7c);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_088D43A8_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088D43A8_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D45D8, 0x7c) {
    GT_STRUCT_BEGIN(Object_088D45D8, 0x7c)
    GT_MEMBER(Object_088D4768_1[3], f0, 0x0);
    GT_MEMBER(s8, count, 0x78);
    GT_MEMBER(u8, f79, 0x79);
};

GT_STRUCT(Object_088D46B8, 0x88) {
    GT_STRUCT_BEGIN(Object_088D46B8, 0x88)
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, code, 0x7a);
    GT_MEMBER(u32, race_key, 0x7c);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_088D46C0, 0x7c) {
    GT_STRUCT_BEGIN(Object_088D46C0, 0x7c)
    GT_MEMBER(Object_088D4768_1[3], slot_entries, 0x0);
    GT_MEMBER(u8, f7A, 0x7a);
};

GT_STRUCT(Object_088D46C0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088D46C0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D46C0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088D46C0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D47F4, 0x4) {
    GT_STRUCT_BEGIN(Object_088D47F4, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_088D4810, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4810, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_088D4824_from_copy_words, 0x118) {
    GT_STRUCT_BEGIN(Object_088D4824_from_copy_words, 0x118)
    GT_MEMBER(u16, race_parameter_word, 0x80);
};

GT_STRUCT(Object_088D4C0C, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4C0C, 0x4)
    GT_MEMBER(Ptr<Object_088D4C0C_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4C0C_result, 0x4a) {
    GT_STRUCT_BEGIN(Object_088D4C0C_result, 0x4a)
    GT_MEMBER(u8, auto_start_with_session, 0x49);
};

GT_STRUCT(Object_088D4C28, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4C28, 0x4)
    GT_MEMBER(Ptr<Object_088D4C28_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4C28_result, 0x4b) {
    GT_STRUCT_BEGIN(Object_088D4C28_result, 0x4b)
    GT_MEMBER(u8, auto_end_session_with_finish, 0x4a);
};

GT_STRUCT(Object_088D4C44, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4C44, 0x4)
    GT_MEMBER(Ptr<Object_088D4C44_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4C44_result, 0x4c) {
    GT_STRUCT_BEGIN(Object_088D4C44_result, 0x4c)
    GT_MEMBER(u8, f4B, 0x4b);
};

GT_STRUCT(Object_088D4C60, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4C60, 0x4)
    GT_MEMBER(Ptr<Object_088D4C60_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4C60_result, 0x4e) {
    GT_STRUCT_BEGIN(Object_088D4C60_result, 0x4e)
    GT_MEMBER(u8, endless, 0x4d);
};

GT_STRUCT(Object_088D4C78, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4C78, 0x4)
    GT_MEMBER(Ptr<Object_088D4C78_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4C78_result, 0x25) {
    GT_STRUCT_BEGIN(Object_088D4C78_result, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_088D4C90, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4C90, 0x4)
    GT_MEMBER(Ptr<Object_088D4C90_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4C90_result, 0x26) {
    GT_STRUCT_BEGIN(Object_088D4C90_result, 0x26)
    GT_MEMBER(u8, lucky_slot_id, 0x25);
};

GT_STRUCT(Object_088D4CAC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4CAC, 0x4)
    GT_MEMBER(Ptr<Object_088D4CAC_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4CAC_result, 0x4d) {
    GT_STRUCT_BEGIN(Object_088D4CAC_result, 0x4d)
    GT_MEMBER(u8, f4C, 0x4c);
};

GT_STRUCT(Object_088D4CD0, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4CD0, 0x4)
    GT_MEMBER(Ptr<Object_088D4CD0_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4CD0_result, 0x51) {
    GT_STRUCT_BEGIN(Object_088D4CD0_result, 0x51)
    GT_MEMBER(u8, grid_sort_type, 0x50);
};

GT_STRUCT(Object_088D4CE8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4CE8, 0x4)
    GT_MEMBER(u32, accumulation, 0x0);
};

GT_STRUCT(Object_088D4CF8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4CF8, 0x4)
    GT_MEMBER(Ptr<Object_088D4CF8_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4CF8_result, 0x52) {
    GT_STRUCT_BEGIN(Object_088D4CF8_result, 0x52)
    GT_MEMBER(u8, f51, 0x51);
};

GT_STRUCT(Object_088D4DAC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4DAC, 0x4)
    GT_MEMBER(Ptr<Object_088D4DAC_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4DAC_result, 0x50) {
    GT_STRUCT_BEGIN(Object_088D4DAC_result, 0x50)
    GT_MEMBER(u8, with_ghost, 0x4f);
};

GT_STRUCT(Object_088D4DB8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4DB8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D4DC8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4DC8, 0x4)
    GT_MEMBER(Ptr<Object_088D4DC8_answer>, answer, 0x0);
};

GT_STRUCT(Object_088D4DC8_answer, 0x55) {
    GT_STRUCT_BEGIN(Object_088D4DC8_answer, 0x55)
    GT_MEMBER(u8, f54, 0x54);
};

GT_STRUCT(Object_088D4DE4, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4DE4, 0x4)
    GT_MEMBER(Ptr<Object_088D4DE4_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4DE4_result, 0x56) {
    GT_STRUCT_BEGIN(Object_088D4DE4_result, 0x56)
    GT_MEMBER(u8, disable_collision, 0x55);
};

GT_STRUCT(Object_088D4DFC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4DFC, 0x4)
    GT_MEMBER(Ptr<Object_088D4DFC_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4DFC_result, 0x57) {
    GT_STRUCT_BEGIN(Object_088D4DFC_result, 0x57)
    GT_MEMBER(u8, penalty_condition, 0x56);
};

GT_STRUCT(Object_088D4E4C, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4E4C, 0x4)
    GT_MEMBER(u32, boost_record, 0x0);
};

GT_STRUCT(Object_088D4EC8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4EC8, 0x4)
    GT_MEMBER(u32, boost_record, 0x0);
};

GT_STRUCT(Object_088D4F2C, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4F2C, 0x4)
    GT_MEMBER(u32, boost_record, 0x0);
};

GT_STRUCT(Object_088D4FB4, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4FB4, 0x4)
    GT_MEMBER(Ptr<Object_088D4FB4_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4FB4_result, 0x72) {
    GT_STRUCT_BEGIN(Object_088D4FB4_result, 0x72)
    GT_MEMBER(u8, rolling_player_grid, 0x71);
};

GT_STRUCT(Object_088D4FCC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4FCC, 0x4)
    GT_MEMBER(Ptr<Object_088D4FCC_result>, f0, 0x0);
};

GT_STRUCT(Object_088D4FCC_result, 0x76) {
    GT_STRUCT_BEGIN(Object_088D4FCC_result, 0x76)
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_088D4FD8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4FD8, 0x4)
    GT_MEMBER(Ptr<Object_088D4FD8_0>, record, 0x0);
};

GT_STRUCT(Object_088D4FD8_0, 0x115) {
    GT_STRUCT_BEGIN(Object_088D4FD8_0, 0x115)
    GT_MEMBER(Object_088EF554, f82, 0x82);
};

GT_STRUCT(Object_088D4FE4, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4FE4, 0x4)
    GT_MEMBER(Ptr<Object_088D4FE4_0>, f0, 0x0);
};

GT_STRUCT(Object_088D4FE4_0, 0x115) {
    GT_STRUCT_BEGIN(Object_088D4FE4_0, 0x115)
    GT_MEMBER(Object_088EF470, f82, 0x82);
};

GT_STRUCT(Object_088D4FFC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D4FFC, 0x4)
    GT_MEMBER(u32, academy_event, 0x0);
};

GT_STRUCT(Object_088D500C, 0x4) {
    GT_STRUCT_BEGIN(Object_088D500C, 0x4)
    GT_MEMBER(Ptr<Object_088D500C_result>, f0, 0x0);
};

GT_STRUCT(Object_088D500C_result, 0x58) {
    GT_STRUCT_BEGIN(Object_088D500C_result, 0x58)
    GT_MEMBER(u8, academy_event, 0x57);
};

GT_STRUCT(Object_088D5018, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5018, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D5108_address_unaligned, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5108_address_unaligned, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_088D51BC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D51BC, 0x4)
    GT_MEMBER(Ptr<u8>, source, 0x0);
};

GT_STRUCT(Object_088D53FC_1, 0x82) {
    GT_STRUCT_BEGIN(Object_088D53FC_1, 0x82)
    GT_MEMBER(u8, buffer, 0x0);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
};

GT_STRUCT(Object_088D53FC_source, 0x82) {
    GT_STRUCT_BEGIN(Object_088D53FC_source, 0x82)
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
};

GT_STRUCT(Object_088D5588, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5588, 0x4)
    GT_MEMBER(Ptr<Object_088D5588_destination>, f0, 0x0);
};

GT_STRUCT(Object_088D5588_1, 0x118) {
    GT_STRUCT_BEGIN(Object_088D5588_1, 0x118)
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
};

GT_STRUCT(Object_088D5588_destination, 0x118) {
    GT_STRUCT_BEGIN(Object_088D5588_destination, 0x118)
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
};

GT_STRUCT(Object_088D57A0_1, 0x82) {
    GT_STRUCT_BEGIN(Object_088D57A0_1, 0x82)
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
};

GT_STRUCT(Object_088D57A0_destination, 0x115) {
    GT_STRUCT_BEGIN(Object_088D57A0_destination, 0x115)
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(Object_088EF448, f82, 0x82);
};

GT_STRUCT(Object_088D5938_kept_v1, 0xc) {
    GT_STRUCT_BEGIN(Object_088D5938_kept_v1, 0xc)
    GT_MEMBER(u16, finish_type, 0xa);
};

GT_STRUCT(Object_088D5948, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5948, 0x4)
    GT_MEMBER(Ptr<Object_088D5948_result>, f0, 0x0);
};

GT_STRUCT(Object_088D5948_result, 0x18) {
    GT_STRUCT_BEGIN(Object_088D5948_result, 0x18)
    GT_MEMBER(u32, time_to_finish, 0x14);
};

GT_STRUCT(Object_088D5958, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5958, 0x4)
    GT_MEMBER(Ptr<Object_088D5958_answer>, answer, 0x0);
};

GT_STRUCT(Object_088D5958_answer, 0x14) {
    GT_STRUCT_BEGIN(Object_088D5958_answer, 0x14)
    GT_MEMBER(u32, time_to_start, 0x10);
};

GT_STRUCT(Object_088D5968, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5968, 0x4)
    GT_MEMBER(Ptr<Object_088D5968_result>, f0, 0x0);
};

GT_STRUCT(Object_088D5968_result, 0x20) {
    GT_STRUCT_BEGIN(Object_088D5968_result, 0x20)
    GT_MEMBER(u32, class_id, 0x1c);
};

GT_STRUCT(Object_088D5978, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5978, 0x4)
    GT_MEMBER(Ptr<Object_088D5978_result>, f0, 0x0);
};

GT_STRUCT(Object_088D5978_result, 0x24) {
    GT_STRUCT_BEGIN(Object_088D5978_result, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088D59B8, 0x4) {
    GT_STRUCT_BEGIN(Object_088D59B8, 0x4)
    GT_MEMBER(Ptr<Object_088D59B8_0>, grid_list, 0x0);
};

GT_STRUCT(Object_088D59B8_0, 0x50) {
    GT_STRUCT_BEGIN(Object_088D59B8_0, 0x50)
    GT_MEMBER(u16[4], f40, 0x40);
    GT_MEMBER(u8, f4E, 0x4e);
};

GT_STRUCT(Object_088D5A34, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5A34, 0x4)
    GT_MEMBER(Ptr<Object_088D5A34_result>, f0, 0x0);
};

GT_STRUCT(Object_088D5A34_result, 0xe) {
    GT_STRUCT_BEGIN(Object_088D5A34_result, 0xe)
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, complete_laps, 0xc);
};

GT_STRUCT(Object_088D5A8C, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5A8C, 0x4)
    GT_MEMBER(Ptr<Object_088D5A8C_object>, f0, 0x0);
};

GT_STRUCT(Object_088D5A8C_object, 0x1a) {
    GT_STRUCT_BEGIN(Object_088D5A8C_object, 0x1a)
    GT_MEMBER(u16, f18, 0x18);
};

GT_STRUCT(Object_088D5AA8_result, 0x118) {
    GT_STRUCT_BEGIN(Object_088D5AA8_result, 0x118)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, race_limit_minutes, 0xe);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u16, f18, 0x18);
    GT_MEMBER(u16, course_code_flag, 0x1a);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, big_endian_word, 0x20);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u32, course_code_high, 0x28);
    GT_MEMBER(u32, course_code_low, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
    GT_MEMBER(u16, packet_timeout_high, 0x34);
    GT_MEMBER(u16, f36, 0x36);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u16[4], grid_list, 0x40);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(u8, f49, 0x49);
    GT_MEMBER(u8, f4B, 0x4b);
    GT_MEMBER(s8, course_byte, 0x4c);
    GT_MEMBER(u8, f4E, 0x4e);
    GT_MEMBER(u8[4], f58, 0x58);
    GT_MEMBER(u8[4], f61, 0x61);
    GT_MEMBER(u16[4], big_endian_table, 0x66);
    GT_MEMBER(u8, negative_boost_percent, 0x6e);
    GT_MEMBER(u8, f71, 0x71);
    GT_MEMBER(u8, positive_boost_percent, 0x72);
    GT_MEMBER(u16[4], race_parameter_words, 0x7a);
    GT_MEMBER(Object_088EF448, f82, 0x82);
};

GT_STRUCT(Object_088D5D44, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5D44, 0x4)
    GT_MEMBER(u32, class_id, 0x0);
};

GT_STRUCT(Object_088D5FDC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D5FDC, 0x4)
    GT_MEMBER(Ptr<Object_088D5FDC_record>, record, 0x0);
};

GT_STRUCT(Object_088D5FDC_record, 0x30) {
    GT_STRUCT_BEGIN(Object_088D5FDC_record, 0x30)
    GT_MEMBER(u32, high_word, 0x28);
    GT_MEMBER(u32, low_word, 0x2c);
};

GT_STRUCT(Object_088D6114_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088D6114_1, 0x4)
    GT_MEMBER(Ptr<Object_088D6114_right>, right, 0x0);
};

GT_STRUCT(Object_088D6114_right, 0x50) {
    GT_STRUCT_BEGIN(Object_088D6114_right, 0x50)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(s8, f4C, 0x4c);
};

GT_STRUCT(Object_088D6234, 0x4) {
    GT_STRUCT_BEGIN(Object_088D6234, 0x4)
    GT_MEMBER(Ptr<Object_088D6234_record>, record, 0x0);
};

GT_STRUCT(Object_088D6234_record, 0x68) {
    GT_STRUCT_BEGIN(Object_088D6234_record, 0x68)
    GT_MEMBER(u8, divisor, 0x61);
    GT_MEMBER(u16, f66, 0x66);
};

GT_STRUCT(Object_088D63E8, 0x8) {
    GT_STRUCT_BEGIN(Object_088D63E8, 0x8)
    GT_MEMBER(Ptr<Object_088D63E8_record>, record, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088D63E8_record, 0x115) {
    GT_STRUCT_BEGIN(Object_088D63E8_record, 0x115)
    GT_MEMBER(Object_088EF448, f82, 0x82);
};

GT_STRUCT(Object_088D6928, 0x150) {
    GT_STRUCT_BEGIN(Object_088D6928, 0x150)
    GT_MEMBER(Ptr<Object_08865F04_2>, slot_list, 0x14c);
};

GT_STRUCT(Object_088D6928_found, 0xd) {
    GT_STRUCT_BEGIN(Object_088D6928_found, 0xd)
    GT_MEMBER(u8, getting_pilot_flag, 0xc);
};

GT_STRUCT(Object_088D6958, 0x150) {
    GT_STRUCT_BEGIN(Object_088D6958, 0x150)
    GT_MEMBER(Ptr<Object_08865F04_2>, slot_list, 0x14c);
};

GT_STRUCT(Object_088D6958_found, 0xd) {
    GT_STRUCT_BEGIN(Object_088D6958_found, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_088D69B4, 0x644) {
    GT_STRUCT_BEGIN(Object_088D69B4, 0x644)
    GT_MEMBER(Ptr<Object_088E4694>, child, 0x640);
};

GT_STRUCT(Object_088D6AA0, 0x59c) {
    GT_STRUCT_BEGIN(Object_088D6AA0, 0x59c)
    GT_MEMBER(Ptr<Object_088D6AA0_entry>, f598, 0x598);
};

GT_STRUCT(Object_088D6AA0_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088D6AA0_entry, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_088D6AD0, 0x644) {
    GT_STRUCT_BEGIN(Object_088D6AD0, 0x644)
    GT_MEMBER(Ptr<Object_088D6AD0_counter>, counter, 0x130);
    GT_MEMBER(u8, f5BC, 0x5bc);
    GT_MEMBER(Ptr<Object_088E49D8>, child, 0x640);
};

GT_STRUCT(Object_088D6AD0_counter, 0x1c) {
    GT_STRUCT_BEGIN(Object_088D6AD0_counter, 0x1c)
    GT_MEMBER(u8, confirmation_code_count, 0x1b);
};

GT_STRUCT(Object_088D6C00_slot_address, 0x51) {
    GT_STRUCT_BEGIN(Object_088D6C00_slot_address, 0x51)
    GT_MEMBER(s8, f50, 0x50);
};

GT_STRUCT(Object_088D6C00_slot_address_v2, 0x51) {
    GT_STRUCT_BEGIN(Object_088D6C00_slot_address_v2, 0x51)
    GT_MEMBER(u8, f50, 0x50);
};

GT_STRUCT(Object_088D6FB8, 0x644) {
    GT_STRUCT_BEGIN(Object_088D6FB8, 0x644)
    GT_MEMBER(Ptr<Object_088DE24C_2>, f640, 0x640);
};

GT_STRUCT(Object_088D74DC_record, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088D74DC_record, 0x2e8)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, event_detail, 0x2e4);
};

GT_STRUCT(Object_088D7658_record, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088D7658_record, 0x2e8)
    GT_MEMBER(u32, call_kind, 0x1c);
    GT_MEMBER(u32, f2E4, 0x2e4);
};

GT_STRUCT(Object_088D76EC_record, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088D76EC_record, 0x2e8)
    GT_MEMBER(u32, request_kind, 0x1c);
    GT_MEMBER(u32, tail_argument, 0x2e4);
};

GT_STRUCT(Object_088D7D04_record, 0x2cc) {
    GT_STRUCT_BEGIN(Object_088D7D04_record, 0x2cc)
    GT_MEMBER(u32, entry_kind, 0x1c);
    GT_MEMBER(s32, selector, 0x1fc);
    GT_MEMBER(u8, f2B4, 0x2b4);
    GT_MEMBER(u32, f2C8, 0x2c8);
};

GT_STRUCT(Object_088D7F9C, 0x654) {
    GT_STRUCT_BEGIN(Object_088D7F9C, 0x654)
    GT_MEMBER(u32, f650, 0x650);
};

GT_STRUCT(Object_088D7FA4, 0x658) {
    GT_STRUCT_BEGIN(Object_088D7FA4, 0x658)
    GT_MEMBER(u32, f654, 0x654);
};

GT_STRUCT(Object_088D7FAC, 0x65c) {
    GT_STRUCT_BEGIN(Object_088D7FAC, 0x65c)
    GT_MEMBER(u32, f658, 0x658);
};

GT_STRUCT(Object_088D80D4, 0x7bc) {
    GT_STRUCT_BEGIN(Object_088D80D4, 0x7bc)
    GT_MEMBER(Object_08861CB0_1, course_code, 0x4);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_088D8B20_1, f6A4, 0x6a4);
    GT_MEMBER(u32, f6C0, 0x6c0);
    GT_MEMBER(u32, f6C4, 0x6c4);
    GT_MEMBER(Object_08ACD404_1, f6CC, 0x6cc);
};

GT_STRUCT(Object_088D81C4_pair_member, 0x8) {
    GT_STRUCT_BEGIN(Object_088D81C4_pair_member, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, control, 0x4);
};

GT_STRUCT(Object_088D81C4, 0x7bc) {
    GT_STRUCT_BEGIN(Object_088D81C4, 0x7bc)
    GT_MEMBER(Object_088D5FDC, f4, 0x4);
    GT_MEMBER(Ptr<Object_088CEF14_4>, f14, 0x14);
    GT_MEMBER(Ptr<Object_088FE08C>, f18, 0x18);
    GT_MEMBER(Ptr<Object_088D81C4_screen>, screen, 0x130);
    GT_MEMBER(Ptr<Object_088DE24C_2>, extra, 0x640);
    GT_MEMBER(Object_088D81C4_pair_member, pair_member, 0x6b4);
    GT_MEMBER(u32, record_word_1, 0x6c0);
    GT_MEMBER(u32, record_word_2, 0x6c4);
    GT_MEMBER(Object_08ACD404_1, f6CC, 0x6cc);
};

GT_STRUCT(Object_088D81C4_screen, 0x28) {
    GT_STRUCT_BEGIN(Object_088D81C4_screen, 0x28)
    GT_MEMBER(u32, low_word, 0x20);
    GT_MEMBER(u32, high_word, 0x24);
};

GT_STRUCT(Object_088D81C4_source, 0x8) {
    GT_STRUCT_BEGIN(Object_088D81C4_source, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, holder, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, control, 0x4);
};

GT_STRUCT(Object_088D8918_holder, 0xc) {
    GT_STRUCT_BEGIN(Object_088D8918_holder, 0xc)
    GT_MEMBER(Ptr<Object_088D8918_holder_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D8918_holder_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088D8918_holder_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D8B20_middle, 0x130) {
    GT_STRUCT_BEGIN(Object_088D8B20_middle, 0x130)
    GT_MEMBER(Object_08ACD404_1, f40, 0x40);
};

GT_STRUCT(Object_088D8B20_previous, 0xc) {
    GT_STRUCT_BEGIN(Object_088D8B20_previous, 0xc)
    GT_MEMBER(Ptr<Object_0896275C_table>, table, 0x0);
    GT_MEMBER(u32, strong_reference_count, 0x4);
    GT_MEMBER(u32, weak_reference_count, 0x8);
};

GT_STRUCT(Object_088D8CA8_target_assign_ref, 0x8) {
    GT_STRUCT_BEGIN(Object_088D8CA8_target_assign_ref, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D9178_cell, 0x11) {
    GT_STRUCT_BEGIN(Object_088D9178_cell, 0x11)
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_088D9588_members, 0x3c) {
    GT_STRUCT_BEGIN(Object_088D9588_members, 0x3c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_088D8F8C_1, f20, 0x20);
};

GT_STRUCT(Object_088D9B9C_table, 0x2f8) {
    GT_STRUCT_BEGIN(Object_088D9B9C_table, 0x2f8)
    GT_MEMBER(Object_088E7E94[1], entries, 0x0);
};

GT_STRUCT(Object_088D9C24_2, 0x0) {
    GT_STRUCT_BEGIN(Object_088D9C24_2, 0x0)
};

GT_STRUCT(Object_088D9D50, 0x0) {
    GT_STRUCT_BEGIN(Object_088D9D50, 0x0)
};

GT_STRUCT(Object_088D9DD0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088D9DD0_1, 0x10)
    GT_MEMBER(float, time_step, 0x0);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D9EF8, 0x644) {
    GT_STRUCT_BEGIN(Object_088D9EF8, 0x644)
    GT_MEMBER(Ptr<u32>, member, 0x640);
};

GT_STRUCT(Object_088D9F2C, 0x644) {
    GT_STRUCT_BEGIN(Object_088D9F2C, 0x644)
    GT_MEMBER(Ptr<Object_088E7004>, f640, 0x640);
};

GT_STRUCT(Object_088D9F60, 0x644) {
    GT_STRUCT_BEGIN(Object_088D9F60, 0x644)
    GT_MEMBER(Ptr<Object_088E50E8>, child, 0x640);
};

GT_STRUCT(Object_088D9F88, 0x644) {
    GT_STRUCT_BEGIN(Object_088D9F88, 0x644)
    GT_MEMBER(u32, third_record_word, 0x80);
    GT_MEMBER(u32, fourth_record_word, 0x84);
    GT_MEMBER(Ptr<Object_088E642C>, f640, 0x640);
};

GT_STRUCT(Object_088D9FFC, 0x61c) {
    GT_STRUCT_BEGIN(Object_088D9FFC, 0x61c)
    GT_MEMBER(Ptr<Object_088D2320>, record_buffer, 0x618);
};

GT_STRUCT(Object_088DA030, 0x61c) {
    GT_STRUCT_BEGIN(Object_088DA030, 0x61c)
    GT_MEMBER(Ptr<u8>, record_buffer, 0x618);
};

GT_STRUCT(Object_088DA064, 0x5d0) {
    GT_STRUCT_BEGIN(Object_088DA064, 0x5d0)
    GT_MEMBER(u32, f5CC, 0x5cc);
};

GT_STRUCT(Object_088DA088, 0x5d0) {
    GT_STRUCT_BEGIN(Object_088DA088, 0x5d0)
    GT_MEMBER(u32, inner, 0x5cc);
};

GT_STRUCT(Object_088DA0AC_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088DA0AC_1, 0x0)
};

GT_STRUCT(Object_088DA1C8_list, 0x2) {
    GT_STRUCT_BEGIN(Object_088DA1C8_list, 0x2)
    GT_MEMBER(u16, slot_index, 0x0);
};

GT_STRUCT(Object_088DA260, 0xa8) {
    GT_STRUCT_BEGIN(Object_088DA260, 0xa8)
    GT_MEMBER(u32, low_word, 0xa0);
    GT_MEMBER(u32, high_word, 0xa4);
};

GT_STRUCT(Object_088DA4B8, 0x134) {
    GT_STRUCT_BEGIN(Object_088DA4B8, 0x134)
    GT_MEMBER(Ptr<Object_088DA4B8_inner>, inner, 0x130);
};

GT_STRUCT(Object_088DA4B8_inner, 0x28) {
    GT_STRUCT_BEGIN(Object_088DA4B8_inner, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088DA6E0, 0xc4) {
    GT_STRUCT_BEGIN(Object_088DA6E0, 0xc4)
    GT_MEMBER(Ptr<Object_088E7E94>, slot_array, 0xc0);
};

GT_STRUCT(Object_088DA728, 0xc4) {
    GT_STRUCT_BEGIN(Object_088DA728, 0xc4)
    GT_MEMBER(Ptr<Object_088E7E94>, slot_array, 0xc0);
};

GT_STRUCT(Object_088DA7E8, 0x61c) {
    GT_STRUCT_BEGIN(Object_088DA7E8, 0x61c)
    GT_MEMBER(Ptr<Object_088D1858_2>, time_entries, 0x618);
};

GT_STRUCT(Object_088DA814, 0x61c) {
    GT_STRUCT_BEGIN(Object_088DA814, 0x61c)
    GT_MEMBER(Ptr<Object_088DA814_object>, f618, 0x618);
};

GT_STRUCT(Object_088DA814_object, 0x8) {
    GT_STRUCT_BEGIN(Object_088DA814_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088DA820, 0x5cc) {
    GT_STRUCT_BEGIN(Object_088DA820, 0x5cc)
    GT_MEMBER(Ptr<Object_088DA820_member>, member, 0x5c8);
};

GT_STRUCT(Object_088DA820_member, 0x4) {
    GT_STRUCT_BEGIN(Object_088DA820_member, 0x4)
    GT_MEMBER(Ptr<Object_088DA820_table>, table, 0x0);
};

GT_STRUCT(Object_088DA820_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_088DA820_table, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_088DA850, 0x5cc) {
    GT_STRUCT_BEGIN(Object_088DA850, 0x5cc)
    GT_MEMBER(Ptr<Object_088DA850_member>, member, 0x5c8);
};

GT_STRUCT(Object_088DA850_member, 0x4) {
    GT_STRUCT_BEGIN(Object_088DA850_member, 0x4)
    GT_MEMBER(Ptr<Object_088DA850_table>, f0, 0x0);
};

GT_STRUCT(Object_088DA850_table, 0x40) {
    GT_STRUCT_BEGIN(Object_088DA850_table, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_088DA880_given, 0x0) {
    GT_STRUCT_BEGIN(Object_088DA880_given, 0x0)
};

GT_STRUCT(Object_088DA8DC, 0x150) {
    GT_STRUCT_BEGIN(Object_088DA8DC, 0x150)
    GT_MEMBER(Ptr<Object_088E89CC>, slot_array, 0xc0);
    GT_MEMBER(Ptr<Object_08865F04_2>, slot_list, 0x14c);
};

GT_STRUCT(Object_088DA9E0_entry, 0x200) {
    GT_STRUCT_BEGIN(Object_088DA9E0_entry, 0x200)
    GT_MEMBER(u32, slot_value, 0x1fc);
};

GT_STRUCT(Object_088DAA94, 0x5ac) {
    GT_STRUCT_BEGIN(Object_088DAA94, 0x5ac)
    GT_MEMBER(u32, f5A8, 0x5a8);
};

GT_STRUCT(Object_088DAA9C, 0x5b0) {
    GT_STRUCT_BEGIN(Object_088DAA9C, 0x5b0)
    GT_MEMBER(u32, f5AC, 0x5ac);
};

GT_STRUCT(Object_088DACF8, 0x40) {
    GT_STRUCT_BEGIN(Object_088DACF8, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088DAD14, 0x44) {
    GT_STRUCT_BEGIN(Object_088DAD14, 0x44)
    GT_MEMBER(u32, end_session_frames, 0x40);
};

GT_STRUCT(Object_088DAD54, 0x50) {
    GT_STRUCT_BEGIN(Object_088DAD54, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_088DAD94, 0x45) {
    GT_STRUCT_BEGIN(Object_088DAD94, 0x45)
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_088DAD9C, 0x45) {
    GT_STRUCT_BEGIN(Object_088DAD9C, 0x45)
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_088DADA4, 0x44) {
    GT_STRUCT_BEGIN(Object_088DADA4, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_088DAFEC_1, 0x138) {
    GT_STRUCT_BEGIN(Object_088DAFEC_1, 0x138)
    GT_MEMBER(Ptr<Object_088DAFEC_object>, bound_object, 0x134);
};

GT_STRUCT(Object_088DAFEC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088DAFEC_object, 0x4)
    GT_MEMBER(Ptr<Object_088DAFEC_table>, f0, 0x0);
};

GT_STRUCT(Object_088DAFEC_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_088DAFEC_table, 0x5c)
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_088DB09C, 0x134) {
    GT_STRUCT_BEGIN(Object_088DB09C, 0x134)
    GT_MEMBER(Ptr<Object_088DB09C_inner>, inner, 0x130);
};

GT_STRUCT(Object_088DB09C_inner, 0x48) {
    GT_STRUCT_BEGIN(Object_088DB09C_inner, 0x48)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_088DB0AC_table, 0x94) {
    GT_STRUCT_BEGIN(Object_088DB0AC_table, 0x94)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, observer_callback, 0x18);
    GT_MEMBER(u32, event_callback, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, ready_callback, 0x6c);
    GT_MEMBER(u32, delta_callback, 0x78);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_088DB208_entry, 0x79) {
    GT_STRUCT_BEGIN(Object_088DB208_entry, 0x79)
    GT_MEMBER(s8, time_factor, 0x78);
};

GT_STRUCT(Object_088DB3CC_flags, 0x51) {
    GT_STRUCT_BEGIN(Object_088DB3CC_flags, 0x51)
    GT_MEMBER(u8, f50, 0x50);
};

GT_STRUCT(Object_088DB5CC_1, 0xec) {
    GT_STRUCT_BEGIN(Object_088DB5CC_1, 0xec)
    GT_MEMBER(Ptr<Object_088EF8FC_vtable>, method_table, 0x0);
    GT_MEMBER(Object_088F024C_1, record_list, 0x4);
    GT_MEMBER(Ptr<Object_088EF814_1>, f20, 0x20);
    GT_MEMBER(Object_08BB8758_result, list, 0x24);
    GT_MEMBER(Object_088EF814, state, 0xb6);
    GT_MEMBER(Object_088AF0B0, fBC, 0xbc);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u8, fC8, 0xc8);
    GT_MEMBER(u8, fC9, 0xc9);
    GT_MEMBER(u8, fCA, 0xca);
    GT_MEMBER(Ptr<u16>, begin, 0xdc);
    GT_MEMBER(u32, count, 0xe0);
    GT_MEMBER(Ptr<u16>, end, 0xe4);
    GT_MEMBER(u32, flags, 0xe8);
};

GT_STRUCT(Object_088DB7F8, 0x58d) {
    GT_STRUCT_BEGIN(Object_088DB7F8, 0x58d)
    GT_MEMBER(u8, f58C, 0x58c);
};

GT_STRUCT(Object_088DB800, 0x58d) {
    GT_STRUCT_BEGIN(Object_088DB800, 0x58d)
    GT_MEMBER(u8, f58C, 0x58c);
};

GT_STRUCT(Object_088DB808, 0x594) {
    GT_STRUCT_BEGIN(Object_088DB808, 0x594)
    GT_MEMBER(u32, f590, 0x590);
};

GT_STRUCT(Object_088DB958, 0x644) {
    GT_STRUCT_BEGIN(Object_088DB958, 0x644)
    GT_MEMBER(Ptr<Object_088DE24C_2>, inner, 0x640);
};

GT_STRUCT(Object_088DB990, 0x40) {
    GT_STRUCT_BEGIN(Object_088DB990, 0x40)
    GT_MEMBER(s8, driver_index, 0x0);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(float[3], vector, 0x20);
    GT_MEMBER(float, component, 0x2c);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, f35, 0x35);
    GT_MEMBER(s8, index, 0x3c);
};

GT_STRUCT(Object_088DB990_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088DB990_1, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088DB990_2, 0x780) {
    GT_STRUCT_BEGIN(Object_088DB990_2, 0x780)
    GT_MEMBER(u32, car_array, 0xc0);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(Ptr<Object_088DB990_slot>, f77C, 0x77c);
};

GT_STRUCT(Object_088DB990_slot, 0x38) {
    GT_STRUCT_BEGIN(Object_088DB990_slot, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, car_record, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Ptr<Object_088DB990_2>, owner, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088DBF0C_low, 0x0) {
    GT_STRUCT_BEGIN(Object_088DBF0C_low, 0x0)
};

GT_STRUCT(Object_088DC128_2, 0x59c) {
    GT_STRUCT_BEGIN(Object_088DC128_2, 0x59c)
    GT_MEMBER(Ptr<u8>, slot_buffer, 0x598);
};

GT_STRUCT(Object_088DC180_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088DC180_0, 0x10)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088DC180, 0x60) {
    GT_STRUCT_BEGIN(Object_088DC180, 0x60)
    GT_MEMBER(Object_088DC180_0[1], state_records, 0x0);
    GT_MEMBER(u16, target_count, 0x10);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, finish_flag, 0x13);
    GT_MEMBER(u32, counter, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, match_confirmed_flag, 0x19);
    GT_MEMBER(u8, session_result, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(u32, course_code_low, 0x20);
    GT_MEMBER(u32, course_code_high, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, timeout_deadline_low, 0x30);
    GT_MEMBER(u32, timeout_deadline_high, 0x34);
    GT_MEMBER(u32, start_deadline_low, 0x38);
    GT_MEMBER(u32, start_deadline_high, 0x3c);
    GT_MEMBER(u32, delayed_deadline_low, 0x40);
    GT_MEMBER(u32, delayed_deadline_high, 0x44);
    GT_MEMBER(u32, done_time_low, 0x48);
    GT_MEMBER(u32, done_time_high, 0x4c);
    GT_MEMBER(u8[4], pending_indices, 0x50);
    GT_MEMBER(s8[4], other_slots, 0x54);
    GT_MEMBER(s8[4], f58, 0x58);
    GT_MEMBER(u8, f5C, 0x5c);
};

GT_STRUCT(Object_088DC180_other, 0x59) {
    GT_STRUCT_BEGIN(Object_088DC180_other, 0x59)
    GT_MEMBER(u8, occupant, 0x54);
    GT_MEMBER(u8, f58, 0x58);
};

GT_STRUCT(Object_088DC180_row, 0x59) {
    GT_STRUCT_BEGIN(Object_088DC180_row, 0x59)
    GT_MEMBER(s8, occupant, 0x54);
    GT_MEMBER(s8, current, 0x58);
};

GT_STRUCT(Object_088DC48C_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_088DC48C_holder, 0x4)
    GT_MEMBER(Ptr<Object_088DC48C_holder_0>, f0, 0x0);
};

GT_STRUCT(Object_088DC48C_holder_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088DC48C_holder_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088DCDF8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088DCDF8_object, 0x4)
    GT_MEMBER(Ptr<Object_088DCDF8_object_0>, vtable, 0x0);
};

GT_STRUCT(Object_088DCDF8_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_088DCDF8_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_088DCDF8_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_088DCDF8_slot, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_088DCDF8_object>, fC, 0xc);
};

GT_STRUCT(Object_088DCEAC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088DCEAC_object, 0x4)
    GT_MEMBER(Ptr<Object_088DCEAC_object_0>, vtable, 0x0);
};

GT_STRUCT(Object_088DCEAC_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_088DCEAC_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_088DCEF4, 0x61c) {
    GT_STRUCT_BEGIN(Object_088DCEF4, 0x61c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_088E7E94>, fC0, 0xc0);
    GT_MEMBER(u32, f618, 0x618);
};

GT_STRUCT(Object_088DCFD0, 0x38) {
    GT_STRUCT_BEGIN(Object_088DCFD0, 0x38)
    GT_MEMBER(Ptr<Object_088E7E94>, holder, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Ptr<Object_08865F04_2>, f28, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088DD144_found, 0x14) {
    GT_STRUCT_BEGIN(Object_088DD144_found, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088DD984_entry, 0x3) {
    GT_STRUCT_BEGIN(Object_088DD984_entry, 0x3)
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_088DDA18_entry, 0xd0) {
    GT_STRUCT_BEGIN(Object_088DDA18_entry, 0xd0)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(s32, f10, 0x10);
    GT_MEMBER(float, time_seconds, 0x34);
    GT_MEMBER(u32, lap_progress, 0x38);
    GT_MEMBER(u32, covered_distance, 0x3c);
    GT_MEMBER(u32, extra_distance, 0x40);
};

GT_STRUCT(Object_088DE24C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088DE24C_2, 0x8)
    GT_MEMBER(Ptr<Object_088EB410>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088E43D0_helper>, partner, 0x4);
};

GT_STRUCT(Object_088DEA1C_3, 0x14) {
    GT_STRUCT_BEGIN(Object_088DEA1C_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088DEA1C_entry, 0x200) {
    GT_STRUCT_BEGIN(Object_088DEA1C_entry, 0x200)
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u32, previous, 0x1fc);
};

GT_STRUCT(Object_088DEA1C_mark, 0x200) {
    GT_STRUCT_BEGIN(Object_088DEA1C_mark, 0x200)
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_088DEC58, 0x5c0) {
    GT_STRUCT_BEGIN(Object_088DEC58, 0x5c0)
    GT_MEMBER(Ptr<Object_088DEC58_130>, counter, 0x130);
    GT_MEMBER(u8, f5BC, 0x5bc);
};

GT_STRUCT(Object_088DEC58_130, 0x6) {
    GT_STRUCT_BEGIN(Object_088DEC58_130, 0x6)
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_088DECFC_object, 0x14) {
    GT_STRUCT_BEGIN(Object_088DECFC_object, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088DF160_given_v2, 0x7c) {
    GT_STRUCT_BEGIN(Object_088DF160_given_v2, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_088DF180_entry, 0x80) {
    GT_STRUCT_BEGIN(Object_088DF180_entry, 0x80)
    GT_MEMBER(u32, masked_value, 0x7c);
};

GT_STRUCT(Object_088DF324_given_v2, 0x80) {
    GT_STRUCT_BEGIN(Object_088DF324_given_v2, 0x80)
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_088DF4F8, 0x8) {
    GT_STRUCT_BEGIN(Object_088DF4F8, 0x8)
    GT_MEMBER(u32, index, 0x0);
    GT_MEMBER(Ptr<Object_08865F04_2>, f4, 0x4);
};

GT_STRUCT(Object_088DF63C_tracker, 0xa) {
    GT_STRUCT_BEGIN(Object_088DF63C_tracker, 0xa)
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_088DF790_slot_50, 0x8) {
    GT_STRUCT_BEGIN(Object_088DF790_slot_50, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088DF790_slot, 0x58) {
    GT_STRUCT_BEGIN(Object_088DF790_slot, 0x58)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(u8[2], f1C, 0x1c);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u32[2], f24, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u8, f3D, 0x3d);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(Object_088DF790_slot_50[1], f50, 0x50);
};

}  // namespace gt::game
