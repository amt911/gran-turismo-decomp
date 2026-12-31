// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08AD0028, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD0028, 0x4)
    GT_MEMBER(Ptr<Object_08AD0028_table>, table, 0x0);
};

GT_STRUCT(Object_08AD0028_table, 0x50) {
    GT_STRUCT_BEGIN(Object_08AD0028_table, 0x50)
    GT_MEMBER(u32, function_pointer, 0x4c);
};

GT_STRUCT(Object_08AD0038, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD0038, 0x4)
    GT_MEMBER(Ptr<Object_08AD0038_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08AD0038_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD0038_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD0038_vtable, 0x58) {
    GT_STRUCT_BEGIN(Object_08AD0038_vtable, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08AD0280, 0xf4) {
    GT_STRUCT_BEGIN(Object_08AD0280, 0xf4)
    GT_MEMBER(Object_08ACD404_1, lock, 0x4);
};

GT_STRUCT(Object_08AD02C8, 0xf4) {
    GT_STRUCT_BEGIN(Object_08AD02C8, 0xf4)
    GT_MEMBER(Ptr<Object_08AD02C8_0>, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, lock, 0x4);
};

GT_STRUCT(Object_08AD02C8_0, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AD02C8_0, 0x4c)
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08AD039C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD039C, 0x4)
    GT_MEMBER(Ptr<Object_08AD039C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AD039C_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08AD039C_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08AD03EC, 0x434) {
    GT_STRUCT_BEGIN(Object_08AD03EC, 0x434)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8[4], default_settings, 0x211);
    GT_MEMBER(u8, f215, 0x215);
    GT_MEMBER(u32, f414, 0x414);
    GT_MEMBER(u32, f418, 0x418);
    GT_MEMBER(u32, f41C, 0x41c);
    GT_MEMBER(u32, f420, 0x420);
    GT_MEMBER(u32, f424, 0x424);
    GT_MEMBER(u32, f428, 0x428);
    GT_MEMBER(u32, f42C, 0x42c);
    GT_MEMBER(u32, f430, 0x430);
};

GT_STRUCT(Object_08AD058C, 0x428) {
    GT_STRUCT_BEGIN(Object_08AD058C, 0x428)
    GT_MEMBER(u32, tick_count, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, wait_ticks, 0x8);
    GT_MEMBER(u32, column, 0x418);
    GT_MEMBER(u32, row, 0x41c);
    GT_MEMBER(u32, columns, 0x420);
    GT_MEMBER(u32, rows, 0x424);
};

GT_STRUCT(Object_08AD0608, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD0608, 0x10)
    GT_MEMBER(u32, progress_count, 0x0);
    GT_MEMBER(u32, total_count, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08AD067C, 0x428) {
    GT_STRUCT_BEGIN(Object_08AD067C, 0x428)
    GT_MEMBER(u32, f420, 0x420);
    GT_MEMBER(u32, f424, 0x424);
};

GT_STRUCT(Object_08AD075C, 0x398) {
    GT_STRUCT_BEGIN(Object_08AD075C, 0x398)
    GT_MEMBER(Object_08AC0290_1, f248, 0x248);
};

GT_STRUCT(Object_08AD07EC, 0x398) {
    GT_STRUCT_BEGIN(Object_08AD07EC, 0x398)
    GT_MEMBER(Object_08AC0290_1, f248, 0x248);
};

GT_STRUCT(Object_08AD0878_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD0878_object, 0x4)
    GT_MEMBER(Ptr<Object_08AD0878_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AD0878_object_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08AD0878_object_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08AD08A4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD08A4_object, 0x4)
    GT_MEMBER(Ptr<Object_08AD08A4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AD08A4_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08AD08A4_table, 0x24)
    GT_MEMBER(u32, create_thread, 0x20);
};

GT_STRUCT(Object_08AD097C, 0xf4) {
    GT_STRUCT_BEGIN(Object_08AD097C, 0xf4)
    GT_MEMBER(Ptr<Object_08AD0C9C_vtable>, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, lock, 0x4);
};

GT_STRUCT(Object_08AD0A30_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AD0A30_entry, 0x1c)
    GT_MEMBER(Ptr<Object_08AF6CE0>, f18, 0x18);
};

GT_STRUCT(Object_08AD0C10_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD0C10_slot, 0x4)
    GT_MEMBER(Ptr<Object_0890153C>, f0, 0x0);
};

GT_STRUCT(Object_08AD0C9C_vtable, 0x70) {
    GT_STRUCT_BEGIN(Object_08AD0C9C_vtable, 0x70)
    GT_MEMBER(u32, load_named_resources, 0x6c);
};

GT_STRUCT(Object_08AD0F80, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD0F80, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AD0FAC, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD0FAC, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AD0FD8_1, 0x3) {
    GT_STRUCT_BEGIN(Object_08AD0FD8_1, 0x3)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(s8, y, 0x1);
    GT_MEMBER(s8, z, 0x2);
};

GT_STRUCT(Object_08AD1098, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD1098, 0x7c)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f79, 0x79);
};

GT_STRUCT(Object_08AD1168, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD1168, 0x7c)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f79, 0x79);
};

GT_STRUCT(Object_08AD12B4, 0x3) {
    GT_STRUCT_BEGIN(Object_08AD12B4, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08AD1374, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD1374, 0x20)
    GT_MEMBER(float, input, 0x0);
    GT_MEMBER(float, current_level, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, fall_speed, 0x10);
    GT_MEMBER(float, rise_speed, 0x14);
    GT_MEMBER(float, cap_value, 0x1c);
};

GT_STRUCT(Object_08AD1660_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_08AD1660_entry, 0x50)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08AD31E0_member, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD31E0_member, 0x8)
    GT_MEMBER(Ptr<Object_08AD6AB8>, allocation, 0x0);
    GT_MEMBER(u32, table, 0x4);
};

GT_STRUCT(Object_08AD1528, 0x41c8) {
    GT_STRUCT_BEGIN(Object_08AD1528, 0x41c8)
    GT_MEMBER(Object_08AD1660_entry[4], entries, 0x80);
    GT_MEMBER(u32, entry_index, 0x1c0);
    GT_MEMBER(Object_08AD1098, f1D0, 0x1d0);
    GT_MEMBER(float, f250, 0x250);
    GT_MEMBER(float, f254, 0x254);
    GT_MEMBER(float, f258, 0x258);
    GT_MEMBER(float, f25C, 0x25c);
    GT_MEMBER(float, f260, 0x260);
    GT_MEMBER(float, f264, 0x264);
    GT_MEMBER(float, f268, 0x268);
    GT_MEMBER(u32, f26C, 0x26c);
    GT_MEMBER(u16, f270, 0x270);
    GT_MEMBER(u16, f272, 0x272);
    GT_MEMBER(u16, f274, 0x274);
    GT_MEMBER(u16, f276, 0x276);
    GT_MEMBER(u8, f278, 0x278);
    GT_MEMBER(u8, f279, 0x279);
    GT_MEMBER(u8, f27A, 0x27a);
    GT_MEMBER(Object_08AD0FAC, f27C, 0x27c);
    GT_MEMBER(Object_08AD31E0_member, member, 0x29c);
    GT_MEMBER(Object_08C3DAA0, f2A4, 0x2a4);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x40b0);
};

GT_STRUCT(Object_08AD156C_previous, 0x50) {
    GT_STRUCT_BEGIN(Object_08AD156C_previous, 0x50)
    GT_MEMBER(Vector3, source_fields, 0x40);
};

GT_STRUCT(Object_08AD156C, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD156C, 0x1c4)
    GT_MEMBER(Object_08AD156C_previous[4], previous_matrices, 0x80);
    GT_MEMBER(u32, count, 0x1c0);
};

GT_STRUCT(Object_08AD156C_next, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AD156C_next, 0x4c)
    GT_MEMBER(Vector3, f40, 0x40);
};

GT_STRUCT(Object_08AD1740_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_08AD1740_entry, 0x50)
    GT_MEMBER(float, position, 0x40);
};

GT_STRUCT(Object_08AD1740, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD1740, 0x1c4)
    GT_MEMBER(Object_08AD1740_entry[4], entries, 0x80);
    GT_MEMBER(u32, index, 0x1c0);
};

GT_STRUCT(Object_08AD17C4_matrix, 0x40) {
    GT_STRUCT_BEGIN(Object_08AD17C4_matrix, 0x40)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, m11, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, m21, 0x24);
    GT_MEMBER(float, m22, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, m30, 0x30);
    GT_MEMBER(float, m31, 0x34);
    GT_MEMBER(float, m32, 0x38);
    GT_MEMBER(float, m33, 0x3c);
};

GT_STRUCT(Object_08AD17C4, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD17C4, 0x1c4)
    GT_MEMBER(Object_08AD17C4_matrix, f40, 0x40);
    GT_MEMBER(u32, index, 0x1c0);
};

GT_STRUCT(Object_08AD1960, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD1960, 0x1c4)
    GT_MEMBER(u32, f1C0, 0x1c0);
};

GT_STRUCT(Object_08AD1990, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD1990, 0x1c4)
    GT_MEMBER(u32, matrix_index, 0x1c0);
};

GT_STRUCT(Object_08AD1A3C, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD1A3C, 0x1c4)
    GT_MEMBER(u32, matrix_index, 0x1c0);
};

GT_STRUCT(Object_08AD1AB8, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD1AB8, 0x1c4)
    GT_MEMBER(u32, matrix_index, 0x1c0);
};

GT_STRUCT(Object_08AD1B14, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD1B14, 0x1c4)
    GT_MEMBER(u32, f1C0, 0x1c0);
};

GT_STRUCT(Object_08AD1B70, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08AD1B70, 0x1c4)
    GT_MEMBER(u32, f1C0, 0x1c0);
};

GT_STRUCT(Object_08AD1F9C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD1F9C_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, flags, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08AD20C8_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD20C8_result, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AD20E8_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD20E8_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AD20A8_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD20A8_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AD1BE4, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD1BE4, 0x7c)
    GT_MEMBER(Ptr<Object_08AD1BE4_0>, method_table, 0x0);
    GT_MEMBER(u16, prev_index, 0x4);
    GT_MEMBER(u16, next_index, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(s16, reference_count, 0xa);
    GT_MEMBER(s16, fC, 0xc);
    GT_MEMBER(s16, fE, 0xe);
    GT_MEMBER(Object_08AD1F9C_2, voice_data, 0x14);
    GT_MEMBER(Object_08AD20C8_result, first_vector, 0x20);
    GT_MEMBER(Object_08AD20E8_result, second_vector, 0x2c);
    GT_MEMBER(Object_08AD20A8_result, third_vector, 0x38);
    GT_MEMBER(Object_08AD1F9C_2, f44, 0x44);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u8, flag_low, 0x58);
    GT_MEMBER(u8, flag_high, 0x59);
    GT_MEMBER(u8, state, 0x5a);
    GT_MEMBER(u8, f5B, 0x5b);
    GT_MEMBER(u8, active_flag, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(float, first_clamped_angle, 0x68);
    GT_MEMBER(float, second_clamped_angle, 0x6c);
    GT_MEMBER(float, limit, 0x70);
    GT_MEMBER(float, magnitude, 0x74);
    GT_MEMBER(Ptr<Object_08AD1518>, matrix, 0x78);
};

GT_STRUCT(Object_08AD1BE4_0, 0x44) {
    GT_STRUCT_BEGIN(Object_08AD1BE4_0, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08AD1CE0, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD1CE0, 0x20)
    GT_MEMBER(Ptr<Object_08AD1CE0_inner>, f1C, 0x1c);
};

GT_STRUCT(Object_08AD1CE0_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD1CE0_inner, 0x4)
    GT_MEMBER(Ptr<Object_08AD1CE0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08AD1CE0_vtable, 0x28) {
    GT_STRUCT_BEGIN(Object_08AD1CE0_vtable, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08AD1D20, 0x2a0) {
    GT_STRUCT_BEGIN(Object_08AD1D20, 0x2a0)
    GT_MEMBER(Ptr<float>, f29C, 0x29c);
};

GT_STRUCT(Object_08AD1D2C, 0x2a0) {
    GT_STRUCT_BEGIN(Object_08AD1D2C, 0x2a0)
    GT_MEMBER(Ptr<float>, f29C, 0x29c);
};

GT_STRUCT(Object_08AD6334, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD6334, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, pool_start, 0x4);
    GT_MEMBER(u32, size, 0x8);
    GT_MEMBER(u32, slot_size, 0xc);
    GT_MEMBER(Ptr<Object_08B2B800_1>, free_head, 0x10);
    GT_MEMBER(u32, used_count, 0x14);
    GT_MEMBER(u32, free_count, 0x18);
    GT_MEMBER(Object_08B2A908, allocation_bitmap, 0x1c);
};

GT_STRUCT(Object_08AD1D38_1, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD1D38_1, 0x7c)
    GT_MEMBER(float, volume_scale, 0x0);
    GT_MEMBER(u16, voice_count, 0x6);
    GT_MEMBER(Object_08AD6334, pool, 0x8);
    GT_MEMBER(Ptr<Object_08AD6A00>, voices, 0x34);
    GT_MEMBER(Object_08B2A908, active_voices, 0x40);
    GT_MEMBER(Object_08B2A908, keep_voices, 0x50);
    GT_MEMBER(Object_08B2ABE4_1, found_voices, 0x70);
};

GT_STRUCT(Object_08AD20A8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD20A8_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AD20C8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD20C8_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AD20E8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD20E8_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08AD2204_head_base, 0x88) {
    GT_STRUCT_BEGIN(Object_08AD2204_head_base, 0x88)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(Object_08AD1BE4, node, 0xc);
};

GT_STRUCT(Object_08AD2204_link, 0x24) {
    GT_STRUCT_BEGIN(Object_08AD2204_link, 0x24)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u8, low_bit, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, active_flag, 0x21);
};

GT_STRUCT(Object_08AD230C_1, 0x32c) {
    GT_STRUCT_BEGIN(Object_08AD230C_1, 0x32c)
    GT_MEMBER(Object_08C3DB68, pool, 0x2a4);
};

GT_STRUCT(Object_08AD272C_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD272C_listener, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_08AD28A8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08AD28A8_1, 0x24)
    GT_MEMBER(Ptr<Object_08AD28A8_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_08AD28A8_field>, f4, 0x4);
    GT_MEMBER(float, direct_value, 0x10);
    GT_MEMBER(float, geometry_value, 0x14);
    GT_MEMBER(float, scaled_ratio, 0x18);
    GT_MEMBER(u8, f21, 0x21);
};

GT_STRUCT(Object_08AD28A8_base, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD28A8_base, 0x38)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, direct, 0x30);
    GT_MEMBER(float, amount, 0x34);
};

GT_STRUCT(Object_08AD28A8_field, 0x74) {
    GT_STRUCT_BEGIN(Object_08AD28A8_field, 0x74)
    GT_MEMBER(Object_08AD28A8_base, base, 0x20);
    GT_MEMBER(float, gain, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, lower, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_08AD28A8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD28A8_table, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, slot, 0xc);
};

GT_STRUCT(Object_08AD2B50_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD2B50_record, 0x10)
    GT_MEMBER(Ptr<Object_08AD2B50_record_0>, method_table, 0x0);
    GT_MEMBER(u16, index, 0xe);
};

GT_STRUCT(Object_08AD2B50_record_0, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AD2B50_record_0, 0x5c)
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_08AD3310, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD3310, 0x8)
    GT_MEMBER(Ptr<Object_08AD3310_result>, entries, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08AD3310_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD3310_result, 0x20)
    GT_MEMBER(u8[15], name, 0x10);
    GT_MEMBER(u8[1], f1F, 0x1f);
};

GT_STRUCT(Object_08AD337C_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD337C_result, 0x10)
    GT_MEMBER(Ptr<Object_08AD35C8>, sound_bank, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08AD343C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD343C, 0x8)
    GT_MEMBER(Ptr<Object_08AB93B4>, entry, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08AD34E0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD34E0, 0x8)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(Ptr<Object_08AC8CF0_result>, f4, 0x4);
};

GT_STRUCT(Object_08AD35C8_C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD35C8_C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD35C8, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD35C8, 0x14)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(Ptr<Object_08AD35C8>, base_address, 0x4);
    GT_MEMBER(Object_08AD35C8_C[1], fC, 0xc);
};

GT_STRUCT(Object_08AD35C8_entries, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD35C8_entries, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD3638_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD3638_vtable, 0x8)
    GT_MEMBER(u32, release_method, 0x4);
};

GT_STRUCT(Object_08AD3798, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD3798, 0x20)
    GT_MEMBER(Ptr<Object_08B1CEF0>, target, 0x1c);
};

GT_STRUCT(Object_08AD37F8, 0x34) {
    GT_STRUCT_BEGIN(Object_08AD37F8, 0x34)
    GT_MEMBER(u32, count, 0x18);
    GT_MEMBER(Ptr<u32>, f24, 0x24);
    GT_MEMBER(Ptr<u32>, table, 0x30);
};

GT_STRUCT(Object_08AD388C, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AD388C, 0x3c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08AD393C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD393C, 0x20)
    GT_MEMBER(u32, record_count, 0x10);
    GT_MEMBER(Ptr<Object_08AD3970_record>, records, 0x14);
    GT_MEMBER(u32, table_count, 0x18);
    GT_MEMBER(Ptr<u32>, table, 0x1c);
};

GT_STRUCT(Object_08AD3970_record, 0x30) {
    GT_STRUCT_BEGIN(Object_08AD3970_record, 0x30)
    GT_MEMBER(u32, key_string, 0x0);
};

GT_STRUCT(Object_08AD3A14_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD3A14_entry, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08AD3A8C_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD3A8C_table, 0x18)
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(u32[1], entries, 0x14);
};

GT_STRUCT(Object_08AD3B40_object, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD3B40_object, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AD3BF8_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AD3BF8_object, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AD3C14_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD3C14_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AD3CDC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD3CDC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AD3D7C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD3D7C, 0x20)
    GT_MEMBER(Ptr<Object_08AD3D7C>, old_table, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08AD3D7C_relocated>, table, 0x1c);
};

GT_STRUCT(Object_08AD3D7C_relocated, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD3D7C_relocated, 0x4)
    GT_MEMBER(Ptr<Object_08AD3CDC>, f0, 0x0);
};

GT_STRUCT(Object_08AD3F94, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD3F94, 0x8)
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08AD3FA4, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD3FA4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD3FAC, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD3FAC, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AD3FB4, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD3FB4, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD3FBC, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD3FBC, 0x18)
    GT_MEMBER(Ptr<Object_08AD3FBC_object>, f14, 0x14);
};

GT_STRUCT(Object_08AD3FBC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD3FBC_object, 0x4)
    GT_MEMBER(Ptr<Object_08AD3FBC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AD3FBC_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD3FBC_table, 0x2c)
    GT_MEMBER(u32, method, 0x28);
};

GT_STRUCT(Object_08AD3FD0, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD3FD0, 0x18)
    GT_MEMBER(Ptr<Object_08AD3FD0_object>, f14, 0x14);
};

GT_STRUCT(Object_08AD3FD0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD3FD0_object, 0x4)
    GT_MEMBER(Ptr<Object_08AD3FD0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AD3FD0_table, 0x30) {
    GT_STRUCT_BEGIN(Object_08AD3FD0_table, 0x30)
    GT_MEMBER(u32, method, 0x2c);
};

GT_STRUCT(Object_08AD3FE4, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD3FE4, 0x18)
    GT_MEMBER(Ptr<Object_08AD3FE4_object>, f14, 0x14);
};

GT_STRUCT(Object_08AD3FE4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD3FE4_object, 0x4)
    GT_MEMBER(Ptr<Object_08AD3FE4_table>, f0, 0x0);
};

GT_STRUCT(Object_08AD3FE4_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD3FE4_table, 0x38)
    GT_MEMBER(u32, method, 0x34);
};

GT_STRUCT(Object_08AD4004, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD4004, 0x8)
    GT_MEMBER(u32, flags, 0x4);
};

GT_STRUCT(Object_08AD401C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD401C, 0x20)
    GT_MEMBER(u32, head, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08869CCC_1>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AD4050, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD4050, 0x14)
    GT_MEMBER(u32, flags, 0x4);
    GT_MEMBER(u32, function, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AD406C, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD406C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AD40BC, 0x74) {
    GT_STRUCT_BEGIN(Object_08AD40BC, 0x74)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08AD41A0, 0x74) {
    GT_STRUCT_BEGIN(Object_08AD41A0, 0x74)
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08AD41B4, 0x74) {
    GT_STRUCT_BEGIN(Object_08AD41B4, 0x74)
    GT_MEMBER(Ptr<Object_08AD41B4_result>, record, 0x64);
    GT_MEMBER(u32, raw_length, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, elapsed_time, 0x70);
};

GT_STRUCT(Object_08AD41B4_result, 0x6) {
    GT_STRUCT_BEGIN(Object_08AD41B4_result, 0x6)
    GT_MEMBER(u16, type, 0x0);
    GT_MEMBER(u16, raw_length, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08AD4344, 0x68) {
    GT_STRUCT_BEGIN(Object_08AD4344, 0x68)
    GT_MEMBER(Ptr<Object_08AD4344_table>, f0, 0x0);
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_08AD4344_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD4344_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD4344_table, 0x6c) {
    GT_STRUCT_BEGIN(Object_08AD4344_table, 0x6c)
    GT_MEMBER(u32, last, 0x58);
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08AD44B4, 0xe8) {
    GT_STRUCT_BEGIN(Object_08AD44B4, 0xe8)
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u8, f84, 0x84);
    GT_MEMBER(u8, record_index, 0x85);
    GT_MEMBER(float, cached_wanted, 0xdc);
    GT_MEMBER(float, cached_record_float, 0xe0);
    GT_MEMBER(u8, fE4, 0xe4);
    GT_MEMBER(u8, cached_flag, 0xe5);
};

GT_STRUCT(Object_08AD454C, 0xe8) {
    GT_STRUCT_BEGIN(Object_08AD454C, 0xe8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u8, f84, 0x84);
    GT_MEMBER(u8, f85, 0x85);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_08AD45C4_pair_value, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD45C4_pair_value, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, level, 0x4);
    GT_MEMBER(float, scale, 0xc);
};

GT_STRUCT(Object_08AD45C4_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AD45C4_entry, 0x1c)
    GT_MEMBER(Object_08AD45C4_pair_value, pair_value, 0xc);
};

GT_STRUCT(Object_08AD45F4_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD45F4_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, steps, 0x4);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08AD45F4, 0xac) {
    GT_STRUCT_BEGIN(Object_08AD45F4, 0xac)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, target, 0x80);
    GT_MEMBER(u8, flags, 0x84);
    GT_MEMBER(u8, record_index, 0x85);
    GT_MEMBER(Object_08AD45F4_record[1], records, 0x9c);
};

GT_STRUCT(Object_08AD47E4, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AD47E4, 0x9c)
    GT_MEMBER(u32, sample_count, 0x30);
    GT_MEMBER(float, first_peak, 0x88);
    GT_MEMBER(float, second_peak, 0x8c);
    GT_MEMBER(float, first_sum, 0x90);
    GT_MEMBER(float, second_sum, 0x94);
    GT_MEMBER(u8, f98, 0x98);
    GT_MEMBER(u8, f99, 0x99);
};

GT_STRUCT(Object_08AD49E8_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08AD49E8_1, 0x0)
};

GT_STRUCT(Object_08AD4EA4_p, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD4EA4_p, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD4EA4, 0xe8) {
    GT_STRUCT_BEGIN(Object_08AD4EA4, 0xe8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u8, f84, 0x84);
    GT_MEMBER(u8, f85, 0x85);
    GT_MEMBER(Object_08AD4EA4_p, f9C, 0x9c);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_08AD4FE8_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD4FE8_result, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AD5098_to, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD5098_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD5358, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD5358, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08ADB33C>, buffer, 0x4);
    GT_MEMBER(u32, length, 0x8);
    GT_MEMBER(u8, is_owned, 0xc);
    GT_MEMBER(u32, bank_handle, 0x10);
};

GT_STRUCT(Object_08AD55B4, 0x28) {
    GT_STRUCT_BEGIN(Object_08AD55B4, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08AD5624, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD5624, 0x14)
    GT_MEMBER(u32, handle, 0x10);
};

GT_STRUCT(Object_08AD5658, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD5658, 0x38)
    GT_MEMBER(u32, handle, 0x10);
    GT_MEMBER(u8, f34, 0x34);
};

GT_STRUCT(Object_08AD56AC, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD56AC, 0x38)
    GT_MEMBER(u32, request_type, 0x0);
    GT_MEMBER(u32, slot_id, 0x4);
    GT_MEMBER(u32, data_index, 0x8);
    GT_MEMBER(u32, descriptor_index, 0xc);
    GT_MEMBER(u32, target, 0x10);
    GT_MEMBER(float, amount, 0x14);
    GT_MEMBER(float, last_value, 0x18);
    GT_MEMBER(float, scale, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, gain, 0x24);
    GT_MEMBER(u32, packed_value, 0x30);
    GT_MEMBER(u8, is_marked, 0x34);
    GT_MEMBER(u8, f35, 0x35);
};

GT_STRUCT(Object_08AD57F8, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD57F8, 0x38)
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(s8, f35, 0x35);
};

GT_STRUCT(Object_08AD5834_10, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD5834_10, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08AD5834_54, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD5834_54, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD59E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD59E4_1, 0x4)
    GT_MEMBER(Ptr<Object_08AD59E4_destination>, destination, 0x0);
};

GT_STRUCT(Object_08AD59E4_destination, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD59E4_destination, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AD5A04_voice, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD5A04_voice, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD5AC4_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD5AC4_record, 0x8)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(u32, request_result, 0x4);
};

GT_STRUCT(Object_08AD5B4C_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD5B4C_holder, 0x8)
    GT_MEMBER(u32, id, 0x4);
};

GT_STRUCT(Object_08AD5CE8_1_C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD5CE8_1_C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD5CE8_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD5CE8_1, 0x14)
    GT_MEMBER(Object_08AD5CE8_1_C[1], entries, 0xc);
};

GT_STRUCT(Object_08AD5CE8_records, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD5CE8_records, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD5EB0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD5EB0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD5ED8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08AD5ED8_1, 0x24)
    GT_MEMBER(Ptr<Object_08AD5ED8_1_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08AD1BE4>, f4, 0x4);
    GT_MEMBER(u8, f23, 0x23);
};

GT_STRUCT(Object_08AD5ED8_1_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08AD5ED8_1_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08AD5F18, 0x34) {
    GT_STRUCT_BEGIN(Object_08AD5F18, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, gain, 0xc);
    GT_MEMBER(float, pitch, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(s8, pan_scale, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, pending, 0x21);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u16, sample_number, 0x24);
    GT_MEMBER(Ptr<Object_08ABBEF8>, voice, 0x28);
    GT_MEMBER(Ptr<Object_08ABBE00>, key, 0x2c);
    GT_MEMBER(float, factor, 0x30);
};

GT_STRUCT(Object_08AD60C8, 0x28) {
    GT_STRUCT_BEGIN(Object_08AD60C8, 0x28)
    GT_MEMBER(Ptr<Object_08ABB5F0>, answer, 0x24);
};

GT_STRUCT(Object_08AD610C, 0x30) {
    GT_STRUCT_BEGIN(Object_08AD610C, 0x30)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, key_first, 0x28);
    GT_MEMBER(u32, key_second, 0x2c);
};

GT_STRUCT(Object_08AD610C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD610C_1, 0x8)
    GT_MEMBER(u32, key_first, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD6144, 0x36) {
    GT_STRUCT_BEGIN(Object_08AD6144, 0x36)
    GT_MEMBER(u16, number, 0x34);
};

GT_STRUCT(Object_08AD6180, 0x34) {
    GT_STRUCT_BEGIN(Object_08AD6180, 0x34)
    GT_MEMBER(Ptr<Object_08ABB788>, f24, 0x24);
    GT_MEMBER(float, f30, 0x30);
};

GT_STRUCT(Object_08AD6190, 0x34) {
    GT_STRUCT_BEGIN(Object_08AD6190, 0x34)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, factor, 0x30);
};

GT_STRUCT(Object_08AD61A0, 0x34) {
    GT_STRUCT_BEGIN(Object_08AD61A0, 0x34)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, factor, 0x30);
};

GT_STRUCT(Object_08AD61B0, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD61B0, 0x38)
    GT_MEMBER(float, volume_scale, 0xc);
    GT_MEMBER(float, pitch_scale, 0x10);
    GT_MEMBER(float, pitch_factor, 0x14);
    GT_MEMBER(float, pan, 0x18);
    GT_MEMBER(s8, pan_raw, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(Ptr<Object_08ABB57C>, voice, 0x24);
    GT_MEMBER(u16, loops, 0x34);
};

GT_STRUCT(Object_08AD6294, 0x28) {
    GT_STRUCT_BEGIN(Object_08AD6294, 0x28)
    GT_MEMBER(u8, answer, 0x1d);
    GT_MEMBER(Ptr<Object_08ABB678>, f24, 0x24);
};

GT_STRUCT(Object_08AD62DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD62DC, 0x4)
    GT_MEMBER(Ptr<Object_08AD62DC_table>, table, 0x0);
};

GT_STRUCT(Object_08AD62DC_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD62DC_table, 0x20)
    GT_MEMBER(u32, callback, 0x1c);
};

GT_STRUCT(Object_08AD62EC, 0x1e) {
    GT_STRUCT_BEGIN(Object_08AD62EC, 0x1e)
    GT_MEMBER(u8, f1D, 0x1d);
};

GT_STRUCT(Object_08AD62F8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD62F8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08AD6334_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD6334_1, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08AD63FC_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD63FC_result, 0x4)
    GT_MEMBER(Ptr<Object_08AD63FC_result_0>, f0, 0x0);
};

GT_STRUCT(Object_08AD63FC_result_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD63FC_result_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AD6458, 0x30) {
    GT_STRUCT_BEGIN(Object_08AD6458, 0x30)
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08AD6458_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD6458_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, flags, 0x4);
};

GT_STRUCT(Object_08AD6570_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD6570_1, 0x8)
    GT_MEMBER(Ptr<Object_08ABBE00>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD665C_voice, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD665C_voice, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08AD68C8, 0x24) {
    GT_STRUCT_BEGIN(Object_08AD68C8, 0x24)
    GT_MEMBER(Ptr<Object_08AD68C8_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08AD68C8_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD68C8_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD6950, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD6950, 0x2c)
    GT_MEMBER(Object_08AD68C8, f8, 0x8);
};

GT_STRUCT(Object_08AD6A00, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD6A00, 0x8)
    GT_MEMBER(u32, key_low, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
};

GT_STRUCT(Object_08AD6A00_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD6A00_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD6A08, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD6A08, 0x2c)
    GT_MEMBER(Object_08AD68C8, f8, 0x8);
};

GT_STRUCT(Object_08AD6AB8, 0x50) {
    GT_STRUCT_BEGIN(Object_08AD6AB8, 0x50)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u16, count, 0x4);
    GT_MEMBER(u16, half, 0x6);
    GT_MEMBER(Object_08AD6334, element_pool, 0x8);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Object_08B2A908, f40, 0x40);
};

GT_STRUCT(Object_08AD6EBC_o, 0x24) {
    GT_STRUCT_BEGIN(Object_08AD6EBC_o, 0x24)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
};

GT_STRUCT(Object_08AD6EBC_o_v2, 0x23) {
    GT_STRUCT_BEGIN(Object_08AD6EBC_o_v2, 0x23)
    GT_MEMBER(u8, f22, 0x22);
};

GT_STRUCT(Object_08AD6EBC_set_bit_address, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD6EBC_set_bit_address, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD71F8, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AD71F8, 0xa0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, count, 0x4);
    GT_MEMBER(u16, kind, 0x6);
    GT_MEMBER(Object_08AD6334, element_pool, 0x8);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Object_08B2A908, bitset_1, 0x40);
    GT_MEMBER(Object_08B2A908, bitset_2, 0x50);
    GT_MEMBER(Object_08B2A908, bitset_3, 0x60);
    GT_MEMBER(Object_08B2A908, bitset_4, 0x70);
    GT_MEMBER(Object_08B2A908, bitset_5, 0x80);
    GT_MEMBER(Object_08B2A908, bitset_6, 0x90);
};

GT_STRUCT(Object_08AD7314, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD7314, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AD733C, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD733C, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AD735C, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD735C, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, angle_scale, 0x14);
};

GT_STRUCT(Object_08AD746C, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD746C, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, factor, 0x14);
};

GT_STRUCT(Object_08AD7504, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD7504, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, factor, 0x14);
};

GT_STRUCT(Object_08AD75A8, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD75A8, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, factor, 0x14);
};

GT_STRUCT(Object_08AD7664, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD7664, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, factor, 0x14);
};

GT_STRUCT(Object_08AD7730, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD7730, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, factor, 0x14);
};

GT_STRUCT(Object_08AD77F0, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD77F0, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, middle_coefficient, 0xc);
    GT_MEMBER(float, feedback_coefficient, 0x10);
    GT_MEMBER(float, scale_factor, 0x14);
};

GT_STRUCT(Object_08AD7938, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD7938, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, factor, 0x14);
};

GT_STRUCT(Object_08AD79E8, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD79E8, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, factor, 0x14);
};

GT_STRUCT(Object_08AD7AA0, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD7AA0, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, second_coefficient, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, angle_scale, 0x14);
};

GT_STRUCT(Object_08AD7B90, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD7B90, 0x18)
    GT_MEMBER(float, first_coefficient, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, third_coefficient, 0x8);
    GT_MEMBER(float, fourth_coefficient, 0xc);
    GT_MEMBER(float, fifth_coefficient, 0x10);
    GT_MEMBER(float, angle_scale, 0x14);
};

GT_STRUCT(Object_08AD7CA0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD7CA0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD7CC0, 0x48) {
    GT_STRUCT_BEGIN(Object_08AD7CC0, 0x48)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08AD7CA0[2], records, 0x4);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_08AD7E28, 0x48) {
    GT_STRUCT_BEGIN(Object_08AD7E28, 0x48)
    GT_MEMBER(s8, active_index, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(Ptr<Object_08AD7E28_record>, record_table, 0x24);
    GT_MEMBER(s32, record_count, 0x28);
    GT_MEMBER(s32, level, 0x2c);
    GT_MEMBER(float, scale, 0x3c);
    GT_MEMBER(s8, skip_ratio, 0x44);
};

GT_STRUCT(Object_08AD7E28_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD7E28_entry, 0x10)
    GT_MEMBER(s8, old_index, 0x4);
    GT_MEMBER(s8, next_index, 0x5);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08AD7E28_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD7E28_record, 0x10)
    GT_MEMBER(s16, divisor, 0x0);
    GT_MEMBER(u16, start_level, 0x2);
    GT_MEMBER(u16, end_level, 0x4);
    GT_MEMBER(u16, level, 0x6);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD7EB0_other_side, 0x14) {
    GT_STRUCT_BEGIN(Object_08AD7EB0_other_side, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08AD7E28_entry, entry, 0x4);
};

GT_STRUCT(Object_08AD8094_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD8094_table, 0x2c)
    GT_MEMBER(u32, callback, 0x28);
};

GT_STRUCT(Object_08AD8308, 0x48) {
    GT_STRUCT_BEGIN(Object_08AD8308, 0x48)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_08AD83B8_slash, 0x2) {
    GT_STRUCT_BEGIN(Object_08AD83B8_slash, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AD8C18_previous, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD8C18_previous, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AD8C5C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD8C5C, 0x8)
    GT_MEMBER(Ptr<Object_08AD8C5C_node>, head, 0x4);
};

GT_STRUCT(Object_08AD8C5C_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD8C5C_node, 0xc)
    GT_MEMBER(Ptr<Object_08AD8C5C_node>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD8F54, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD8F54, 0xc)
    GT_MEMBER(u32, start, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD8F78, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD8F78, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD8F88, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD8F88, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD8F88_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD8F88_1, 0x4)
    GT_MEMBER(Ptr<u8>, string_buffer, 0x0);
};

GT_STRUCT(Object_08AD8FF8_length, 0x0) {
    GT_STRUCT_BEGIN(Object_08AD8FF8_length, 0x0)
};

GT_STRUCT(Object_08AD9074, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD9074, 0x8)
    GT_MEMBER(u32, position, 0x4);
};

GT_STRUCT(Object_08AD90AC_header, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD90AC_header, 0x10)
    GT_MEMBER(u32, elements, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD90AC_block, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD90AC_block, 0x20)
    GT_MEMBER(Object_08AD90AC_header[2], f0, 0x0);
};

GT_STRUCT(Object_08AD90AC_log_flags, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD90AC_log_flags, 0x4)
    GT_MEMBER(u32, flags, 0x0);
};

GT_STRUCT(Object_08AD90AC_logger, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD90AC_logger, 0x4)
    GT_MEMBER(u32, log_handle, 0x0);
};

GT_STRUCT(Object_08AD90AC_state, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD90AC_state, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08AD8960_2, text_1, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08AD90AC_block>, f18, 0x18);
    GT_MEMBER(Object_08AD8960_2, text_2, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, second_handle, 0x28);
};

GT_STRUCT(Object_08AD9404_log_flags, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD9404_log_flags, 0x4)
    GT_MEMBER(u32, flags, 0x0);
};

GT_STRUCT(Object_08AD9404_state, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD9404_state, 0x2c)
    GT_MEMBER(u32, running, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AD95EC_state, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD95EC_state, 0x2c)
    GT_MEMBER(Ptr<u32>, semaphore, 0x28);
};

GT_STRUCT(Object_08AD97D8_state, 0x18) {
    GT_STRUCT_BEGIN(Object_08AD97D8_state, 0x18)
    GT_MEMBER(u32, current_index, 0x14);
};

GT_STRUCT(Object_08AD9958_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD9958_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD9958_manager, 0x20) {
    GT_STRUCT_BEGIN(Object_08AD9958_manager, 0x20)
    GT_MEMBER(Ptr<Object_08AD9958_queue>, queue_array, 0x18);
    GT_MEMBER(s32, capacity, 0x1c);
};

GT_STRUCT(Object_08AD9958_queue, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD9958_queue, 0x10)
    GT_MEMBER(Ptr<Object_08AD9958_entry>, entries, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, head, 0xc);
};

GT_STRUCT(Object_08AD9A04_ring, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD9A04_ring, 0xc)
    GT_MEMBER(Ptr<Object_08AD9A04_slot>, slots, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, index, 0x8);
};

GT_STRUCT(Object_08AD9A04_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD9A04_slot, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD9D5C, 0x30) {
    GT_STRUCT_BEGIN(Object_08AD9D5C, 0x30)
    GT_MEMBER(s8, f8, 0x8);
    GT_MEMBER(s8, sub, 0x9);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08AD9DE8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD9DE8_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AD9E08, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD9E08, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AD9E64_kept_v1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD9E64_kept_v1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD9E74_result, 0x58) {
    GT_STRUCT_BEGIN(Object_08AD9E74_result, 0x58)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AD9E74_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD9E74_table, 0x2c)
    GT_MEMBER(Ptr<Object_08AD9E74_result>, entries, 0x24);
    GT_MEMBER(u32, count, 0x28);
};

GT_STRUCT(Object_08AD9FF0_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD9FF0_list, 0x8)
    GT_MEMBER(Ptr<Object_08AD9FF0_node>, head, 0x4);
};

GT_STRUCT(Object_08AD9FF0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AD9FF0_node, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD9FF0_state, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AD9FF0_state, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, hook, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08ADA094_candidate, 0x58) {
    GT_STRUCT_BEGIN(Object_08ADA094_candidate, 0x58)
    GT_MEMBER(Ptr<Object_08ADA094_candidate>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08ADA094_candidate>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, owner, 0x12);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, spare_1, 0x1c);
    GT_MEMBER(u32, bytes_1, 0x20);
    GT_MEMBER(u32, bytes_2, 0x24);
    GT_MEMBER(u32, spare_2, 0x28);
    GT_MEMBER(u32, bytes_3, 0x2c);
    GT_MEMBER(u32, range_start, 0x30);
    GT_MEMBER(u32, range_end, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, tag, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08ADA094_source, 0x38) {
    GT_STRUCT_BEGIN(Object_08ADA094_source, 0x38)
    GT_MEMBER(u32, offset, 0x1c);
    GT_MEMBER(u32, available, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, length, 0x2c);
    GT_MEMBER(u32, hook, 0x30);
    GT_MEMBER(u32, rounding, 0x34);
};

GT_STRUCT(Object_08ADA4D8_object, 0x12) {
    GT_STRUCT_BEGIN(Object_08ADA4D8_object, 0x12)
    GT_MEMBER(u16, f10, 0x10);
};

GT_STRUCT(Object_08ADA528_node, 0x48) {
    GT_STRUCT_BEGIN(Object_08ADA528_node, 0x48)
    GT_MEMBER(u16, reference_count, 0x10);
    GT_MEMBER(s16, parent, 0x12);
    GT_MEMBER(u32, block, 0x18);
    GT_MEMBER(u32, first_callback, 0x1c);
    GT_MEMBER(u32, second_callback, 0x24);
    GT_MEMBER(u32, callback, 0x44);
};

GT_STRUCT(Object_08ADA6E8_found, 0x2c) {
    GT_STRUCT_BEGIN(Object_08ADA6E8_found, 0x2c)
    GT_MEMBER(u32, buffer_base, 0x28);
};

GT_STRUCT(Object_08ADA718_found, 0x30) {
    GT_STRUCT_BEGIN(Object_08ADA718_found, 0x30)
    GT_MEMBER(u32, buffer_size, 0x2c);
};

GT_STRUCT(Object_08ADA778_1, 0x44) {
    GT_STRUCT_BEGIN(Object_08ADA778_1, 0x44)
    GT_MEMBER(u32, period, 0x2c);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, total, 0x40);
};

GT_STRUCT(Object_08ADA968_entry, 0x3c) {
    GT_STRUCT_BEGIN(Object_08ADA968_entry, 0x3c)
    GT_MEMBER(u32, base, 0x28);
    GT_MEMBER(u32, offset, 0x38);
};

GT_STRUCT(Object_08ADA9A0_entry, 0x40) {
    GT_STRUCT_BEGIN(Object_08ADA9A0_entry, 0x40)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, offset, 0x3c);
};

GT_STRUCT(Object_08ADA9D8_p, 0x3c) {
    GT_STRUCT_BEGIN(Object_08ADA9D8_p, 0x3c)
    GT_MEMBER(u32, base, 0x28);
    GT_MEMBER(u32, divisor, 0x2c);
    GT_MEMBER(u32, numerator, 0x38);
};

GT_STRUCT(Object_08ADAA34_object, 0x40) {
    GT_STRUCT_BEGIN(Object_08ADAA34_object, 0x40)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, size, 0x2c);
    GT_MEMBER(u32, position, 0x3c);
};

GT_STRUCT(Object_08ADAA90_entry, 0x44) {
    GT_STRUCT_BEGIN(Object_08ADAA90_entry, 0x44)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08ADAB0C_found, 0x44) {
    GT_STRUCT_BEGIN(Object_08ADAB0C_found, 0x44)
    GT_MEMBER(u32, filled_size, 0x40);
};

GT_STRUCT(Object_08ADABE0_buffer, 0x16) {
    GT_STRUCT_BEGIN(Object_08ADABE0_buffer, 0x16)
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_08ADAEBC_result, 0x15) {
    GT_STRUCT_BEGIN(Object_08ADAEBC_result, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08ADAEEC_entry, 0x15) {
    GT_STRUCT_BEGIN(Object_08ADAEEC_entry, 0x15)
    GT_MEMBER(s8, enabled, 0x14);
};

GT_STRUCT(Object_08ADB03C, 0x58) {
    GT_STRUCT_BEGIN(Object_08ADB03C, 0x58)
    GT_MEMBER(u8, depth, 0x16);
    GT_MEMBER(u32, size, 0x2c);
    GT_MEMBER(u32, position, 0x3c);
    GT_MEMBER(u32, limit, 0x40);
    GT_MEMBER(u32, key, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, context, 0x50);
    GT_MEMBER(u32, count, 0x54);
};

GT_STRUCT(Object_08ADB138_next, 0x24) {
    GT_STRUCT_BEGIN(Object_08ADB138_next, 0x24)
    GT_MEMBER(Ptr<Object_08ADB138_next>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(s8, f17, 0x17);
    GT_MEMBER(s32, f1C, 0x1c);
    GT_MEMBER(u32, size, 0x20);
};

GT_STRUCT(Object_08ADB138_record, 0x24) {
    GT_STRUCT_BEGIN(Object_08ADB138_record, 0x24)
    GT_MEMBER(s16, node_id, 0x12);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(s32, begin, 0x1c);
    GT_MEMBER(u32, size, 0x20);
};

GT_STRUCT(Object_08ADB278_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADB278_result, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ADB33C, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADB33C, 0xc)
    GT_MEMBER(u32, sgxd_tag, 0x0);
    GT_MEMBER(u32, base_address, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08ADB33C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08ADB33C_2, 0x4)
    GT_MEMBER(u32, offset, 0x0);
};

GT_STRUCT(Object_08ADB33C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADB33C_entry, 0x8)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADB3E8_second, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADB3E8_second, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08ADB3E8_second>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ADB3E8_header, 0x2c) {
    GT_STRUCT_BEGIN(Object_08ADB3E8_header, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AD8960_2, string_buffer, 0x8);
    GT_MEMBER(Object_08ADB3E8_second, fC, 0xc);
    GT_MEMBER(Object_08AD8C18, f1C, 0x1c);
};

GT_STRUCT(Object_08ADB508_adsr, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADB508_adsr, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADB508_found_name, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADB508_found_name, 0x8)
    GT_MEMBER(u32, name_flag, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADB508_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADB508_record, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADB508_wave, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADB508_wave, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADB938_object, 0x9c) {
    GT_STRUCT_BEGIN(Object_08ADB938_object, 0x9c)
    GT_MEMBER(u32, state, 0x8c);
    GT_MEMBER(u32, length, 0x90);
    GT_MEMBER(Ptr<u8>, buffer_pointer, 0x94);
    GT_MEMBER(u8, string_buffer, 0x98);
};

GT_STRUCT(Object_08ADBAD0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADBAD0_node, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08ADBB4C_found, 0x98) {
    GT_STRUCT_BEGIN(Object_08ADBB4C_found, 0x98)
    GT_MEMBER(u32, type, 0x8c);
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_08ADBBA0_found, 0x1c) {
    GT_STRUCT_BEGIN(Object_08ADBBA0_found, 0x1c)
    GT_MEMBER(u32, record_table, 0x18);
};

GT_STRUCT(Object_08ADBC64_object, 0x19e) {
    GT_STRUCT_BEGIN(Object_08ADBC64_object, 0x19e)
    GT_MEMBER(u16[1], slot_values, 0x19c);
};

GT_STRUCT(Object_08ADBCF4_result, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08ADBCF4_result, 0x1a8)
    GT_MEMBER(u32, f1A4, 0x1a4);
};

GT_STRUCT(Object_08ADBD84_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08ADBD84_entry, 0x1c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<u8>, name, 0x18);
};

GT_STRUCT(Object_08ADBE98_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08ADBE98_2, 0x4)
    GT_MEMBER(u32, slot_descriptor, 0x0);
};

GT_STRUCT(Object_08ADBE98_record, 0x34) {
    GT_STRUCT_BEGIN(Object_08ADBE98_record, 0x34)
    GT_MEMBER(Ptr<Object_08ADBE98_table>, f24, 0x24);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08ADBE98_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08ADBE98_table, 0x38)
};

GT_STRUCT(Object_08ADBF4C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08ADBF4C_2, 0x4)
    GT_MEMBER(u32, size, 0x0);
};

GT_STRUCT(Object_08ADBF4C_record, 0x24) {
    GT_STRUCT_BEGIN(Object_08ADBF4C_record, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08ADBF4C_table>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08ADBF4C_table_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADBF4C_table_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADBF4C_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADBF4C_table, 0x10)
    GT_MEMBER(Object_08ADBF4C_table_8[1], slots, 0x8);
};

GT_STRUCT(Object_08ADBFE0_object, 0x3c) {
    GT_STRUCT_BEGIN(Object_08ADBFE0_object, 0x3c)
    GT_MEMBER(u32, base_offset, 0x14);
    GT_MEMBER(Ptr<Object_08ADBFE0_table>, table, 0x34);
    GT_MEMBER(u32, entry_count, 0x38);
};

GT_STRUCT(Object_08ADBFE0_second, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADBFE0_second, 0xc)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08ADBFE0_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADBFE0_table, 0xc)
    GT_MEMBER(u32[1], offsets, 0x8);
};

GT_STRUCT(Object_08ADC094_object, 0x58) {
    GT_STRUCT_BEGIN(Object_08ADC094_object, 0x58)
    GT_MEMBER(Ptr<Object_08ADC094_table>, f50, 0x50);
    GT_MEMBER(u32, count, 0x54);
};

GT_STRUCT(Object_08ADC094_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADC094_table, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08ADC0F8_record, 0x70) {
    GT_STRUCT_BEGIN(Object_08ADC0F8_record, 0x70)
    GT_MEMBER(u32, string_base, 0x14);
    GT_MEMBER(Ptr<Object_08ADC0F8_table>, table, 0x68);
    GT_MEMBER(u32, count, 0x6c);
};

GT_STRUCT(Object_08ADC0F8_table_10, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADC0F8_table_10, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ADC0F8_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08ADC0F8_table, 0x1c)
    GT_MEMBER(Object_08ADC0F8_table_10[1], entries, 0x10);
};

GT_STRUCT(Object_08ADC17C_found, 0x18) {
    GT_STRUCT_BEGIN(Object_08ADC17C_found, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08ADC1CC_record, 0x19c) {
    GT_STRUCT_BEGIN(Object_08ADC1CC_record, 0x19c)
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u32, f198, 0x198);
};

GT_STRUCT(Object_08ADC230_record, 0x19c) {
    GT_STRUCT_BEGIN(Object_08ADC230_record, 0x19c)
    GT_MEMBER(u32, reference_count, 0x198);
};

GT_STRUCT(Object_08ADC27C_found, 0x19c) {
    GT_STRUCT_BEGIN(Object_08ADC27C_found, 0x19c)
    GT_MEMBER(u32, reference_count, 0x198);
};

GT_STRUCT(Object_08ADC348_cursor, 0x19) {
    GT_STRUCT_BEGIN(Object_08ADC348_cursor, 0x19)
    GT_MEMBER(s8[1], f18, 0x18);
};

GT_STRUCT(Object_08ADC348_named, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADC348_named, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADC348_named_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADC348_named_v2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADC348_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08ADC348_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08ADC4E0_block, 0x50) {
    GT_STRUCT_BEGIN(Object_08ADC4E0_block, 0x50)
    GT_MEMBER(u32, string_base, 0x14);
    GT_MEMBER(Ptr<Object_08ADC8DC_entries>, entries, 0x3c);
    GT_MEMBER(u32, entry_count, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(Ptr<u8>, f48, 0x48);
    GT_MEMBER(s32, name_number_limit, 0x4c);
};

GT_STRUCT(Object_08ADC4E0_entry_field, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADC4E0_entry_field, 0x8)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, name_offset, 0x4);
};

GT_STRUCT(Object_08ADC764_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADC764_record, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08ADC764_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08ADC764_slot, 0x4)
    GT_MEMBER(Ptr<Object_08ADC764_record>, f0, 0x0);
};

GT_STRUCT(Object_08ADC764_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08ADC764_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ADC868_found, 0x3c) {
    GT_STRUCT_BEGIN(Object_08ADC868_found, 0x3c)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08ADC8DC_entries, 0x18) {
    GT_STRUCT_BEGIN(Object_08ADC8DC_entries, 0x18)
    GT_MEMBER(Object_08ADC4E0_entry_field[3], entries, 0x0);
};

GT_STRUCT(Object_08ADC8DC_entries_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADC8DC_entries_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADCA00_entry, 0x38) {
    GT_STRUCT_BEGIN(Object_08ADCA00_entry, 0x38)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08ADCA00_r, 0x34) {
    GT_STRUCT_BEGIN(Object_08ADCA00_r, 0x34)
    GT_MEMBER(Ptr<Object_08ADCA00_entry>, table, 0x24);
    GT_MEMBER(u32, count, 0x30);
};

GT_STRUCT(Object_08ADCA78_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08ADCA78_2, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, length, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08ADCA78_at_, 0x34) {
    GT_STRUCT_BEGIN(Object_08ADCA78_at_, 0x34)
    GT_MEMBER(s8, kind, 0x8);
    GT_MEMBER(s8, f9, 0x9);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, start, 0x1c);
    GT_MEMBER(u32, end, 0x20);
    GT_MEMBER(u32, span, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08ADCA78_entry, 0x3c) {
    GT_STRUCT_BEGIN(Object_08ADCA78_entry, 0x3c)
    GT_MEMBER(Object_08ADCA78_at_, slot_parameters, 0x8);
};

GT_STRUCT(Object_08ADCA78_found, 0x34) {
    GT_STRUCT_BEGIN(Object_08ADCA78_found, 0x34)
    GT_MEMBER(Ptr<Object_08ADCA78_entry>, table, 0x24);
    GT_MEMBER(u32, count, 0x30);
};

GT_STRUCT(Object_08ADCC14_cell, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADCC14_cell, 0xc)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32[1], entries, 0x8);
};

GT_STRUCT(Object_08ADCCD4_object, 0x14) {
    GT_STRUCT_BEGIN(Object_08ADCCD4_object, 0x14)
    GT_MEMBER(u16, record_halfword, 0x12);
};

GT_STRUCT(Object_08ADCD54_found, 0x14) {
    GT_STRUCT_BEGIN(Object_08ADCD54_found, 0x14)
    GT_MEMBER(u16, record_halfword, 0x12);
};

GT_STRUCT(Object_08ADCD84_entries_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADCD84_entries_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ADCD84_entries, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADCD84_entries, 0x10)
    GT_MEMBER(Object_08ADCD84_entries_8[1], rows, 0x8);
};

GT_STRUCT(Object_08ADCD84_table, 0x34) {
    GT_STRUCT_BEGIN(Object_08ADCD84_table, 0x34)
    GT_MEMBER(Ptr<Object_08ADCD84_entries>, entries, 0x28);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08ADCDE8_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADCDE8_3, 0xc)
    GT_MEMBER(u32, address, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08ADCDE8_cell, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADCDE8_cell, 0xc)
    GT_MEMBER(u32, offset, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08ADCDE8_found, 0x34) {
    GT_STRUCT_BEGIN(Object_08ADCDE8_found, 0x34)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08ADCDE8_table>, table, 0x28);
    GT_MEMBER(u32, row_count, 0x30);
};

GT_STRUCT(Object_08ADCDE8_table_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADCDE8_table_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ADCDE8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADCDE8_table, 0x10)
    GT_MEMBER(Object_08ADCDE8_table_8[1], rows, 0x8);
};

GT_STRUCT(Object_08ADCF48, 0x34) {
    GT_STRUCT_BEGIN(Object_08ADCF48, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(s8, f8, 0x8);
    GT_MEMBER(s8, f9, 0x9);
    GT_MEMBER(s8, steps, 0xa);
    GT_MEMBER(u32, slot_value, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u16, f18, 0x18);
    GT_MEMBER(u16, f1A, 0x1a);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, ceiling, 0x20);
    GT_MEMBER(u32, base, 0x24);
    GT_MEMBER(u32, limit, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[1], f30, 0x30);
};

GT_STRUCT(Object_08ADD2AC, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADD2AC, 0x10)
    GT_MEMBER(Ptr<Object_08ADB33C>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ADD2C4_1, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08ADD2C4_1, 0x1a8)
    GT_MEMBER(Ptr<Object_08ADD2C4_1>, next, 0x0);
    GT_MEMBER(Ptr<Object_08ADD2C4_1>, prev, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(Ptr<Object_08ADB33C>, bank, 0x14);
    GT_MEMBER(Ptr<u8>, name, 0x18);
    GT_MEMBER(Ptr<Object_08ADB508_wave>, wave, 0x24);
    GT_MEMBER(u32, marker, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Ptr<Object_08ADB508_found_name>, found_name, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, name_flag, 0x44);
    GT_MEMBER(u32, name_table, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(Ptr<Object_08ADB508_adsr>, adsr, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(Ptr<Object_08ADD41C_answer_2>, answer, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Object_08ADD2AC, lock, 0x78);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, f198, 0x198);
    GT_MEMBER(u16[4], f19C, 0x19c);
    GT_MEMBER(u32, f1A4, 0x1a4);
};

GT_STRUCT(Object_08ADD41C_answer_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08ADD41C_answer_2, 0x20)
};

GT_STRUCT(Object_08ADD674, 0x7c) {
    GT_STRUCT_BEGIN(Object_08ADD674, 0x7c)
    GT_MEMBER(Ptr<Object_08ADD674>, next, 0x0);
    GT_MEMBER(Ptr<Object_08ADD674>, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, released, 0x10);
    GT_MEMBER(u32, child, 0x70);
    GT_MEMBER(u32, pending_count, 0x78);
};

GT_STRUCT(Object_08ADD6FC, 0x14) {
    GT_STRUCT_BEGIN(Object_08ADD6FC, 0x14)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(s32, fallback, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(Ptr<u32>, offsets, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08ADD800_record, 0x8c) {
    GT_STRUCT_BEGIN(Object_08ADD800_record, 0x8c)
    GT_MEMBER(Object_08ADD6FC, name_table, 0x78);
};

GT_STRUCT(Object_08ADD800_table, 0x48) {
    GT_STRUCT_BEGIN(Object_08ADD800_table, 0x48)
    GT_MEMBER(Object_08ADD6FC, name_table, 0x2c);
    GT_MEMBER(u32, name_count, 0x40);
    GT_MEMBER(u32, fallback_count, 0x44);
};

GT_STRUCT(Object_08ADDABC_found, 0xc) {
    GT_STRUCT_BEGIN(Object_08ADDABC_found, 0xc)
    GT_MEMBER(u32, sgxd_data_offset, 0x8);
};

GT_STRUCT(Object_08ADDAE8_found, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADDAE8_found, 0x10)
    GT_MEMBER(u32, sgxd_data_size, 0xc);
};

GT_STRUCT(Object_08ADDB18_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADDB18_record, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ADDBE8_record, 0x2) {
    GT_STRUCT_BEGIN(Object_08ADDBE8_record, 0x2)
    GT_MEMBER(s8, destination, 0x0);
    GT_MEMBER(s8, count, 0x1);
};

GT_STRUCT(Object_08ADDCD4_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08ADDCD4_table, 0x2c)
    GT_MEMBER(Ptr<Object_08ADDF88>, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08ADDE30_head_a, 0x10) {
    GT_STRUCT_BEGIN(Object_08ADDE30_head_a, 0x10)
    GT_MEMBER(Ptr<Object_08ADDE30_head_a>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08ADDE30_head_a>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ADDF88_3C, 0x1a) {
    GT_STRUCT_BEGIN(Object_08ADDF88_3C, 0x1a)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08ADDF88_8A, 0x2) {
    GT_STRUCT_BEGIN(Object_08ADDF88_8A, 0x2)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08ADDF88, 0x100) {
    GT_STRUCT_BEGIN(Object_08ADDF88, 0x100)
    GT_MEMBER(Ptr<Object_08ADDF88>, next, 0x0);
    GT_MEMBER(Ptr<Object_08ADDF88>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(s8, kind, 0x10);
    GT_MEMBER(u8, entry_flags, 0x11);
    GT_MEMBER(s16, id, 0x12);
    GT_MEMBER(u32, key, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, selector, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(s16, mode, 0x20);
    GT_MEMBER(s16, named_entry_id, 0x22);
    GT_MEMBER(u16, x, 0x24);
    GT_MEMBER(u16, y, 0x26);
    GT_MEMBER(u16, name_value, 0x28);
    GT_MEMBER(u16, current_level, 0x2a);
    GT_MEMBER(s16, target_level, 0x2c);
    GT_MEMBER(u16, start_level, 0x2e);
    GT_MEMBER(float, elapsed, 0x30);
    GT_MEMBER(float, duration, 0x34);
    GT_MEMBER(float, phase, 0x38);
    GT_MEMBER(Object_08ADDF88_3C[3], sound_parameters, 0x3c);
    GT_MEMBER(Object_08ADDF88_8A[3], node_flags, 0x8a);
    GT_MEMBER(Ptr<Object_08ADDF88_90>, callback_table, 0x90);
    GT_MEMBER(Ptr<u8>, name, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u16[4], slot_ids, 0xa8);
    GT_MEMBER(u32[8], entry_words, 0xb0);
    GT_MEMBER(u32, entry_word, 0xd0);
    GT_MEMBER(u8[16], slot_levels, 0xd4);
    GT_MEMBER(u8, low_byte, 0xe4);
    GT_MEMBER(u8, high_byte, 0xe5);
    GT_MEMBER(u8, first_signed_byte, 0xe6);
    GT_MEMBER(u8, fE7, 0xe7);
    GT_MEMBER(s8, armed, 0xe8);
    GT_MEMBER(s8, stage, 0xe9);
    GT_MEMBER(s16, entry_kind, 0xea);
    GT_MEMBER(u32, tick_count, 0xec);
    GT_MEMBER(float, fF0, 0xf0);
    GT_MEMBER(float, accumulator, 0xfc);
};

GT_STRUCT(Object_08ADDF88_90, 0x20) {
    GT_STRUCT_BEGIN(Object_08ADDF88_90, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08ADDF88>, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08ADE1C8_next, 0xfc) {
    GT_STRUCT_BEGIN(Object_08ADE1C8_next, 0xfc)
    GT_MEMBER(Ptr<Object_08ADE1C8_next>, next, 0x4);
    GT_MEMBER(u32, is_valid, 0x8);
    GT_MEMBER(s16, f3C, 0x3c);
    GT_MEMBER(s16, f56, 0x56);
    GT_MEMBER(u8, pending_flags, 0x8a);
    GT_MEMBER(u8, f8B, 0x8b);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u8, f8D, 0x8d);
    GT_MEMBER(float, fF4, 0xf4);
    GT_MEMBER(float, fF8, 0xf8);
};

GT_STRUCT(Object_08ADE2B4_link, 0xec) {
    GT_STRUCT_BEGIN(Object_08ADE2B4_link, 0xec)
    GT_MEMBER(Ptr<Object_08ADE2B4_link>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, flags, 0x8b);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_08ADE3A8_head, 0xec) {
    GT_STRUCT_BEGIN(Object_08ADE3A8_head, 0xec)
    GT_MEMBER(Ptr<Object_08ADE3A8_head>, f4, 0x4);
    GT_MEMBER(u32, is_valid, 0x8);
    GT_MEMBER(u8, flags, 0x8b);
    GT_MEMBER(u32, hook, 0x94);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_08ADE5A4_entry, 0x100) {
    GT_STRUCT_BEGIN(Object_08ADE5A4_entry, 0x100)
    GT_MEMBER(s16, f56, 0x56);
    GT_MEMBER(s16, f70, 0x70);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u8, f8D, 0x8d);
    GT_MEMBER(u8, f8E, 0x8e);
    GT_MEMBER(u8, f8F, 0x8f);
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
};

GT_STRUCT(Object_08ADE8C4_kinds, 0x100) {
    GT_STRUCT_BEGIN(Object_08ADE8C4_kinds, 0x100)
    GT_MEMBER(s32, fEC, 0xec);
};

GT_STRUCT(Object_08ADE8C4_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08ADE8C4_table, 0x2c)
    GT_MEMBER(Ptr<Object_08ADE8C4_kinds>, f24, 0x24);
    GT_MEMBER(u32, count, 0x28);
};

GT_STRUCT(Object_08ADEA5C_slot, 0x238) {
    GT_STRUCT_BEGIN(Object_08ADEA5C_slot, 0x238)
    GT_MEMBER(u32, table_word, 0x234);
};

GT_STRUCT(Object_08ADEB40_object, 0x2b8) {
    GT_STRUCT_BEGIN(Object_08ADEB40_object, 0x2b8)
    GT_MEMBER(u32, state, 0x2b4);
};

GT_STRUCT(Object_08ADEBA0_limits, 0x8) {
    GT_STRUCT_BEGIN(Object_08ADEBA0_limits, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08ADEBA0_walk, 0x20) {
    GT_STRUCT_BEGIN(Object_08ADEBA0_walk, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_08ADEBA0_walk_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_08ADEBA0_walk_v2, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_08ADEBA0_walk_v3, 0x1c) {
    GT_STRUCT_BEGIN(Object_08ADEBA0_walk_v3, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08ADF670_bits, 0x2) {
    GT_STRUCT_BEGIN(Object_08ADF670_bits, 0x2)
    GT_MEMBER(u8, record_flags, 0x0);
    GT_MEMBER(u8, node_flags, 0x1);
};

}  // namespace gt::game
