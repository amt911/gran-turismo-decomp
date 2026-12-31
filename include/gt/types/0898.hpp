// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_0898037C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898037C_3, 0x4)
    GT_MEMBER(Ptr<Object_0898037C_entry>, entry, 0x0);
};

GT_STRUCT(Object_0898037C_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_0898037C_entry, 0x4)
    GT_MEMBER(Ptr<Object_0898037C_entry_0>, method_table, 0x0);
};

GT_STRUCT(Object_0898037C_entry_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0898037C_entry_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0898037C_handle, 0x204) {
    GT_STRUCT_BEGIN(Object_0898037C_handle, 0x204)
    GT_MEMBER(float, f200, 0x200);
};

GT_STRUCT(Object_0898037C_handle_v2, 0x204) {
    GT_STRUCT_BEGIN(Object_0898037C_handle_v2, 0x204)
    GT_MEMBER(float, f200, 0x200);
};

GT_STRUCT(Object_0898071C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898071C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898071C_handle, 0x130) {
    GT_STRUCT_BEGIN(Object_0898071C_handle, 0x130)
    GT_MEMBER(u32, font_name, 0x120);
};

GT_STRUCT(Object_0898071C_self, 0x1b8) {
    GT_STRUCT_BEGIN(Object_0898071C_self, 0x1b8)
    GT_MEMBER(u32, font_name, 0x120);
    GT_MEMBER(u8, mode, 0x1b4);
};

GT_STRUCT(Object_08980F94_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08980F94_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08980F94_record, 0x130) {
    GT_STRUCT_BEGIN(Object_08980F94_record, 0x130)
    GT_MEMBER(u8, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_08980F94_record_v2, 0x129) {
    GT_STRUCT_BEGIN(Object_08980F94_record_v2, 0x129)
    GT_MEMBER(u8, f128, 0x128);
};

GT_STRUCT(Object_08980F94_record_v3, 0x130) {
    GT_STRUCT_BEGIN(Object_08980F94_record_v3, 0x130)
    GT_MEMBER(u8, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_08981120_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08981120_3, 0x4)
    GT_MEMBER(Ptr<Object_08981120_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08981120_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08981120_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08981120_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08981120_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08981120_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08981438_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08981438_3, 0x4)
    GT_MEMBER(Ptr<Object_08981438_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08981438_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08981438_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08981438_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08981438_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08981438_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08981620_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08981620_3, 0x4)
    GT_MEMBER(Ptr<Object_08981620_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08981620_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08981620_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08981620_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08981620_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08981620_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08981718_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08981718_3, 0x4)
    GT_MEMBER(Ptr<Object_08981718_object>, f0, 0x0);
};

GT_STRUCT(Object_08981718_fields, 0xc8) {
    GT_STRUCT_BEGIN(Object_08981718_fields, 0xc8)
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_08981718_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08981718_object, 0x4)
    GT_MEMBER(Ptr<Object_08981718_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08981718_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08981718_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08981718_self, 0x1b4) {
    GT_STRUCT_BEGIN(Object_08981718_self, 0x1b4)
    GT_MEMBER(float, f1B0, 0x1b0);
};

GT_STRUCT(Object_08981718_self_v2, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08981718_self_v2, 0x1b8)
    GT_MEMBER(Object_08981718_fields, fF0, 0xf0);
};

GT_STRUCT(Object_08981E40_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08981E40_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_089833AC, 0xc4) {
    GT_STRUCT_BEGIN(Object_089833AC, 0xc4)
    GT_MEMBER(float, base, 0xa0);
    GT_MEMBER(float, scale, 0xc0);
};

GT_STRUCT(Object_08981E40_record, 0x1b4) {
    GT_STRUCT_BEGIN(Object_08981E40_record, 0x1b4)
    GT_MEMBER(Object_089833AC, fF0, 0xf0);
};

GT_STRUCT(Object_08982BE8_1, 0x74) {
    GT_STRUCT_BEGIN(Object_08982BE8_1, 0x74)
    GT_MEMBER(Ptr<Object_089771F4>, pad, 0x14);
    GT_MEMBER(u32, flags, 0x70);
};

GT_STRUCT(Object_08982BE8_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08982BE8_vtable, 0xc)
    GT_MEMBER(u32, next, 0x8);
};

GT_STRUCT(Object_08982D24_allocated, 0x0) {
    GT_STRUCT_BEGIN(Object_08982D24_allocated, 0x0)
};

GT_STRUCT(Object_08982D24_sentinel, 0x0) {
    GT_STRUCT_BEGIN(Object_08982D24_sentinel, 0x0)
};

GT_STRUCT(Object_08982EA8_empty_header, 0x0) {
    GT_STRUCT_BEGIN(Object_08982EA8_empty_header, 0x0)
};

GT_STRUCT(Object_089833C8, 0xcc) {
    GT_STRUCT_BEGIN(Object_089833C8, 0xcc)
    GT_MEMBER(u32, fC8, 0xc8);
};

GT_STRUCT(Object_089833D0, 0xe0) {
    GT_STRUCT_BEGIN(Object_089833D0, 0xe0)
    GT_MEMBER(u32, low_value, 0xd8);
    GT_MEMBER(u32, high_value, 0xdc);
};

GT_STRUCT(Object_089833FC, 0xe4) {
    GT_STRUCT_BEGIN(Object_089833FC, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08983404, 0x38) {
    GT_STRUCT_BEGIN(Object_08983404, 0x38)
    GT_MEMBER(u8, f37, 0x37);
};

GT_STRUCT(Object_08983440_renderer, 0x5c) {
    GT_STRUCT_BEGIN(Object_08983440_renderer, 0x5c)
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, flags, 0x58);
};

GT_STRUCT(Object_08983468_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08983468_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08983468_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08983468_object, 0x4)
    GT_MEMBER(u32, slots, 0x0);
};

GT_STRUCT(Object_08983468_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08983468_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089834A4_descriptor_add, 0x8) {
    GT_STRUCT_BEGIN(Object_089834A4_descriptor_add, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08983A18, 0xe8) {
    GT_STRUCT_BEGIN(Object_08983A18, 0xe8)
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Ptr<float>, fE4, 0xe4);
};

GT_STRUCT(Object_08983A18_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08983A18_2, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[4], sources, 0x4);
};

GT_STRUCT(Object_08983B2C, 0xc4) {
    GT_STRUCT_BEGIN(Object_08983B2C, 0xc4)
    GT_MEMBER(u8[48], f0, 0x0);
    GT_MEMBER(u32, scale, 0x30);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u32, table_index, 0x3c);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
};

GT_STRUCT(Object_08983B2C_1, 0x6c) {
    GT_STRUCT_BEGIN(Object_08983B2C_1, 0x6c)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, colour_16, 0x3c);
    GT_MEMBER(u32, colour_80, 0x40);
    GT_MEMBER(u32, colour_128, 0x44);
    GT_MEMBER(float, x, 0x48);
    GT_MEMBER(float, y, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u32, flags, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08983B2C_2, 0x204) {
    GT_STRUCT_BEGIN(Object_08983B2C_2, 0x204)
    GT_MEMBER(Ptr<Object_089CBF70>, f1E0, 0x1e0);
    GT_MEMBER(u8, f1E9, 0x1e9);
    GT_MEMBER(float, f1EC, 0x1ec);
    GT_MEMBER(float, f1F0, 0x1f0);
    GT_MEMBER(u32, f1F4, 0x1f4);
};

GT_STRUCT(Object_08983CE8, 0xc4) {
    GT_STRUCT_BEGIN(Object_08983CE8, 0xc4)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u8, flag_10, 0x34);
    GT_MEMBER(u8, flag_11, 0x35);
    GT_MEMBER(u8, flag_9, 0x36);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, line_height, 0xa0);
    GT_MEMBER(float, extra_width, 0xa4);
    GT_MEMBER(u8, flag_12, 0xa8);
    GT_MEMBER(u8, flag_16, 0xa9);
    GT_MEMBER(float, x_scale, 0xbc);
    GT_MEMBER(float, y_scale, 0xc0);
};

GT_STRUCT(Object_08984178, 0xd4) {
    GT_STRUCT_BEGIN(Object_08984178, 0xd4)
    GT_MEMBER(Ptr<float>, fCC, 0xcc);
    GT_MEMBER(u32, end, 0xd0);
};

GT_STRUCT(Object_089841A4, 0xec) {
    GT_STRUCT_BEGIN(Object_089841A4, 0xec)
    GT_MEMBER(Ptr<float>, begin, 0xe4);
    GT_MEMBER(u32, end, 0xe8);
};

GT_STRUCT(Object_089841D0, 0x10) {
    GT_STRUCT_BEGIN(Object_089841D0, 0x10)
    GT_MEMBER(Ptr<Object_089841D0_handler>, handler, 0xc);
};

GT_STRUCT(Object_089841D0_handler, 0x4) {
    GT_STRUCT_BEGIN(Object_089841D0_handler, 0x4)
    GT_MEMBER(Ptr<Object_089841D0_handler_0>, method_table, 0x0);
};

GT_STRUCT(Object_089841D0_handler_0, 0xc) {
    GT_STRUCT_BEGIN(Object_089841D0_handler_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08984608_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08984608_first, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08984608_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08984608_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08984824_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_08984824_answer, 0x4)
    GT_MEMBER(float[1], f0, 0x0);
};

GT_STRUCT(Object_08984824_first_sub, 0x14) {
    GT_STRUCT_BEGIN(Object_08984824_first_sub, 0x14)
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08984A40, 0xc5) {
    GT_STRUCT_BEGIN(Object_08984A40, 0xc5)
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_08984A40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08984A40_1, 0x4)
    GT_MEMBER(Ptr<Object_08984A40_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08984A40_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08984A40_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08984AFC, 0xc5) {
    GT_STRUCT_BEGIN(Object_08984AFC, 0xc5)
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, f35, 0x35);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_08984AFC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08984AFC_1, 0x4)
    GT_MEMBER(Ptr<Object_08984AFC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08984AFC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08984AFC_table, 0xc)
    GT_MEMBER(u32, load_method, 0x8);
};

GT_STRUCT(Object_08984BBC, 0xc5) {
    GT_STRUCT_BEGIN(Object_08984BBC, 0xc5)
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_08984BBC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08984BBC_1, 0x4)
    GT_MEMBER(Ptr<Object_08984BBC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08984BBC_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08984BBC_vtable, 0xc)
    GT_MEMBER(u32, load_method, 0x8);
};

GT_STRUCT(Object_08984DE0, 0xc5) {
    GT_STRUCT_BEGIN(Object_08984DE0, 0xc5)
    GT_MEMBER(u8, f37, 0x37);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_08984DE0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08984DE0_1, 0x4)
    GT_MEMBER(Ptr<Object_08984DE0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08984DE0_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08984DE0_vtable, 0xc)
    GT_MEMBER(u32, load_method, 0x8);
};

GT_STRUCT(Object_08985238, 0x4c) {
    GT_STRUCT_BEGIN(Object_08985238, 0x4c)
    GT_MEMBER(u32, shadow_value, 0x48);
};

GT_STRUCT(Object_0898564C, 0x74) {
    GT_STRUCT_BEGIN(Object_0898564C, 0x74)
    GT_MEMBER(float, clut_value, 0x70);
};

GT_STRUCT(Object_089859B8, 0xc8) {
    GT_STRUCT_BEGIN(Object_089859B8, 0xc8)
    GT_MEMBER(u32, font_name, 0x30);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_08985DD4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08985DD4, 0x2c)
    GT_MEMBER(Ptr<Object_08A71AB8>, stream, 0x10);
    GT_MEMBER(s32, f20, 0x20);
    GT_MEMBER(u8, line_start, 0x24);
    GT_MEMBER(u32, written_count, 0x28);
};

GT_STRUCT(Object_08985E1C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08985E1C, 0x2c)
    GT_MEMBER(Ptr<Object_08A71AB8>, stream, 0x10);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08985E1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08985E1C_1, 0x4)
    GT_MEMBER(Ptr<s8>, f0, 0x0);
};

GT_STRUCT(Object_08985EE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08985EE8_1, 0x4)
    GT_MEMBER(Ptr<Object_089ECAE0_source>, f0, 0x0);
};

GT_STRUCT(Object_089860D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089860D4_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, wanted_object, 0x0);
};

GT_STRUCT(Object_089860D4_shorter_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_089860D4_shorter_at_, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089861BC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089861BC_1, 0x4)
    GT_MEMBER(Ptr<s8>, cursor, 0x0);
};

GT_STRUCT(Object_089861BC_digits_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_089861BC_digits_rep, 0xc)
    GT_MEMBER(Object_08B60804, reference_count, 0x8);
};

GT_STRUCT(Object_089861BC_limit_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_089861BC_limit_at_, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_089861BC_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_089861BC_rep, 0xc)
    GT_MEMBER(Ptr<Object_089861BC_rep_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089861BC_rep_0, 0x0) {
    GT_STRUCT_BEGIN(Object_089861BC_rep_0, 0x0)
};

GT_STRUCT(Object_089861BC_rep_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_089861BC_rep_v2, 0xc)
    GT_MEMBER(Ptr<Object_089861BC_rep_v2_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089861BC_rep_v2_0, 0x0) {
    GT_STRUCT_BEGIN(Object_089861BC_rep_v2_0, 0x0)
};

GT_STRUCT(Object_089865DC_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_089865DC_rep, 0xc)
    GT_MEMBER(Object_08B60804, reference_count, 0x8);
};

GT_STRUCT(Object_089868A8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089868A8_1, 0x4)
    GT_MEMBER(Ptr<s8>, string_data, 0x0);
};

GT_STRUCT(Object_08987A9C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08987A9C_1, 0x14)
    GT_MEMBER(Ptr<Object_08987A9C_1_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08987A9C_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08987A9C_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08987BE0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08987BE0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08987F4C, 0x14) {
    GT_STRUCT_BEGIN(Object_08987F4C, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, destination, 0xc);
};

GT_STRUCT(Object_08987F4C_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08987F4C_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_089880D8, 0x14) {
    GT_STRUCT_BEGIN(Object_089880D8, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08988264, 0x14) {
    GT_STRUCT_BEGIN(Object_08988264, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, destination, 0xc);
};

GT_STRUCT(Object_08988264_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08988264_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_089883F0, 0x8) {
    GT_STRUCT_BEGIN(Object_089883F0, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
};

GT_STRUCT(Object_08988A28, 0x8) {
    GT_STRUCT_BEGIN(Object_08988A28, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
};

GT_STRUCT(Object_08988BB8, 0x14) {
    GT_STRUCT_BEGIN(Object_08988BB8, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u32, float_destination, 0xc);
};

GT_STRUCT(Object_08988BB8_shorter_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08988BB8_shorter_at_, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08988D50, 0x14) {
    GT_STRUCT_BEGIN(Object_08988D50, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08988F2C_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08988F2C_result, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08988F3C, 0x13c) {
    GT_STRUCT_BEGIN(Object_08988F3C, 0x13c)
    GT_MEMBER(u32, shadow_distance, 0x138);
};

GT_STRUCT(Object_08988F44_answer, 0x184) {
    GT_STRUCT_BEGIN(Object_08988F44_answer, 0x184)
    GT_MEMBER(u32, callback, 0x108);
    GT_MEMBER(u32, draw_method, 0x10c);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u32, draw_callback, 0x114);
    GT_MEMBER(u32, f148, 0x148);
    GT_MEMBER(u32, f150, 0x150);
    GT_MEMBER(u32, f154, 0x154);
    GT_MEMBER(u32, f180, 0x180);
};

GT_STRUCT(Object_08988FBC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08988FBC_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08988FBC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08988FBC_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08988FBC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08988FBC_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_08989264_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08989264_table, 0x1c)
    GT_MEMBER(u32, copy_method, 0x18);
};

GT_STRUCT(Object_089892EC, 0x1ea) {
    GT_STRUCT_BEGIN(Object_089892EC, 0x1ea)
    GT_MEMBER(u8, f1B4, 0x1b4);
    GT_MEMBER(u8, f1E9, 0x1e9);
};

GT_STRUCT(Object_089893A4, 0x1e4) {
    GT_STRUCT_BEGIN(Object_089893A4, 0x1e4)
    GT_MEMBER(Ptr<Object_089CBF70>, text_object, 0x1e0);
};

GT_STRUCT(Object_089893DC, 0x1e4) {
    GT_STRUCT_BEGIN(Object_089893DC, 0x1e4)
    GT_MEMBER(u32, text_page, 0x1e0);
};

GT_STRUCT(Object_08989414, 0x1e4) {
    GT_STRUCT_BEGIN(Object_08989414, 0x1e4)
    GT_MEMBER(Ptr<Object_089CBF70>, f1E0, 0x1e0);
};

GT_STRUCT(Object_089894E4, 0x1e4) {
    GT_STRUCT_BEGIN(Object_089894E4, 0x1e4)
    GT_MEMBER(Ptr<Object_089CC7A8>, text_object, 0x1e0);
};

GT_STRUCT(Object_0898952C_member, 0xc8) {
    GT_STRUCT_BEGIN(Object_0898952C_member, 0xc8)
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u8, is_text_set, 0xc4);
};

GT_STRUCT(Object_089895B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089895B4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08989620_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08989620_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089897D0_object, 0x1d0) {
    GT_STRUCT_BEGIN(Object_089897D0_object, 0x1d0)
    GT_MEMBER(Object_089833D0, fF0, 0xf0);
};

GT_STRUCT(Object_0898991C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898991C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089899A8_1, 0x14) {
    GT_STRUCT_BEGIN(Object_089899A8_1, 0x14)
    GT_MEMBER(u32, text_color, 0x10);
};

GT_STRUCT(Object_08989B34_first_source_bind_values, 0x8) {
    GT_STRUCT_BEGIN(Object_08989B34_first_source_bind_values, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08989B34_second_source_bind_values, 0x8) {
    GT_STRUCT_BEGIN(Object_08989B34_second_source_bind_values, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0898AA8C_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_0898AA8C_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0898AF30_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898AF30_3, 0x4)
    GT_MEMBER(Ptr<Object_0898AF30_held>, held_object, 0x0);
};

GT_STRUCT(Object_0898AF30_held, 0x4) {
    GT_STRUCT_BEGIN(Object_0898AF30_held, 0x4)
    GT_MEMBER(Ptr<Object_0898AF30_held_0>, method_table, 0x0);
};

GT_STRUCT(Object_0898AF30_held_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0898AF30_held_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0898B0E0, 0x4) {
    GT_STRUCT_BEGIN(Object_0898B0E0, 0x4)
    GT_MEMBER(Ptr<Object_0898B0E0_object>, f0, 0x0);
};

GT_STRUCT(Object_0898B0E0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0898B0E0_object, 0x4)
    GT_MEMBER(Ptr<Object_0898B0E0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0898B0E0_object_0, 0x8c) {
    GT_STRUCT_BEGIN(Object_0898B0E0_object_0, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_0898B0E0_record, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0898B0E0_record, 0x1f4)
    GT_MEMBER(float, first_size, 0x1ec);
    GT_MEMBER(float, second_size, 0x1f0);
};

GT_STRUCT(Object_0898B218_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898B218_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898B218_record, 0x1ea) {
    GT_STRUCT_BEGIN(Object_0898B218_record, 0x1ea)
    GT_MEMBER(u8, f1E9, 0x1e9);
};

GT_STRUCT(Object_0898B53C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898B53C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898B53C_object, 0x130) {
    GT_STRUCT_BEGIN(Object_0898B53C_object, 0x130)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_0898B53C_object_v2, 0x1b8) {
    GT_STRUCT_BEGIN(Object_0898B53C_object_v2, 0x1b8)
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u8, f1B4, 0x1b4);
};

GT_STRUCT(Object_0898BDB4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898BDB4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898BDB4_object, 0x130) {
    GT_STRUCT_BEGIN(Object_0898BDB4_object, 0x130)
    GT_MEMBER(u8, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_0898BDB4_object_v2, 0x130) {
    GT_STRUCT_BEGIN(Object_0898BDB4_object_v2, 0x130)
    GT_MEMBER(u8, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_0898BDB4_object_v3, 0x129) {
    GT_STRUCT_BEGIN(Object_0898BDB4_object_v3, 0x129)
    GT_MEMBER(u8, f128, 0x128);
};

GT_STRUCT(Object_0898BF40_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898BF40_3, 0x4)
    GT_MEMBER(Ptr<Object_0898BF40_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0898BF40_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0898BF40_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0898BF40_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0898BF40_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0898BF40_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0898C258_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898C258_3, 0x4)
    GT_MEMBER(Ptr<Object_0898C258_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0898C258_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0898C258_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0898C258_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0898C258_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0898C258_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0898C440_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898C440_3, 0x4)
    GT_MEMBER(Ptr<Object_0898C440_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0898C440_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0898C440_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0898C440_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0898C440_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0898C440_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0898C538_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898C538_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898C538_holder, 0x1b4) {
    GT_STRUCT_BEGIN(Object_0898C538_holder, 0x1b4)
    GT_MEMBER(float, f1B0, 0x1b0);
};

GT_STRUCT(Object_0898C538_member, 0xc8) {
    GT_STRUCT_BEGIN(Object_0898C538_member, 0xc8)
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_0898C538_holder_v2, 0x1b8) {
    GT_STRUCT_BEGIN(Object_0898C538_holder_v2, 0x1b8)
    GT_MEMBER(Object_0898C538_member, fF0, 0xf0);
};

GT_STRUCT(Object_0898CC60_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898CC60_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898CC60_object, 0x1b4) {
    GT_STRUCT_BEGIN(Object_0898CC60_object, 0x1b4)
    GT_MEMBER(Object_089833AC, line_height, 0xf0);
};

GT_STRUCT(Object_0898D910_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_0898D910_2, 0x2c)
    GT_MEMBER(u32, key_code, 0x28);
};

GT_STRUCT(Object_0898D9C0, 0x4bc) {
    GT_STRUCT_BEGIN(Object_0898D9C0, 0x4bc)
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(s32, f4A8, 0x4a8);
    GT_MEMBER(s32, f4AC, 0x4ac);
    GT_MEMBER(float, f4B8, 0x4b8);
};

GT_STRUCT(Object_0898D9E8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0898D9E8_1, 0x4)
    GT_MEMBER(u32, ring_index, 0x0);
};

GT_STRUCT(Object_0898DA18_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0898DA18_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0898DA18_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0898DA18_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_0898DA18_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0898DA18_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_0898DB58_global, 0x4) {
    GT_STRUCT_BEGIN(Object_0898DB58_global, 0x4)
    GT_MEMBER(Ptr<Object_08A4CDD8>, f0, 0x0);
};

GT_STRUCT(Object_0898DC1C_first, 0x0) {
    GT_STRUCT_BEGIN(Object_0898DC1C_first, 0x0)
};

GT_STRUCT(Object_0898DC1C_global, 0x6c) {
    GT_STRUCT_BEGIN(Object_0898DC1C_global, 0x6c)
    GT_MEMBER(float, scale, 0x24);
    GT_MEMBER(float, base, 0x68);
};

GT_STRUCT(Object_0898E0C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0898E0C4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898E210_base, 0xc4) {
    GT_STRUCT_BEGIN(Object_0898E210_base, 0xc4)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
};

GT_STRUCT(Object_0898E210_object, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0898E210_object, 0x1f4)
    GT_MEMBER(Object_0898E210_base, f130, 0x130);
};

GT_STRUCT(Object_0898E268, 0x0) {
    GT_STRUCT_BEGIN(Object_0898E268, 0x0)
};

GT_STRUCT(Object_0898E358_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898E358_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898E41C_object, 0x130) {
    GT_STRUCT_BEGIN(Object_0898E41C_object, 0x130)
    GT_MEMBER(u32, holder, 0x12c);
};

GT_STRUCT(Object_0898EDC8_record, 0x169) {
    GT_STRUCT_BEGIN(Object_0898EDC8_record, 0x169)
    GT_MEMBER(u8, f168, 0x168);
};

GT_STRUCT(Object_0898EDC8_record_v2, 0x169) {
    GT_STRUCT_BEGIN(Object_0898EDC8_record_v2, 0x169)
    GT_MEMBER(u8, f168, 0x168);
};

GT_STRUCT(Object_0898EDC8_target, 0x170) {
    GT_STRUCT_BEGIN(Object_0898EDC8_target, 0x170)
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_0898EDC8_target_v2, 0x170) {
    GT_STRUCT_BEGIN(Object_0898EDC8_target_v2, 0x170)
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_0898EF54_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898EF54_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898EF54_holder, 0x1a4) {
    GT_STRUCT_BEGIN(Object_0898EF54_holder, 0x1a4)
    GT_MEMBER(float, f1A0, 0x1a0);
};

GT_STRUCT(Object_0898EF54_holder_v2, 0x1a4) {
    GT_STRUCT_BEGIN(Object_0898EF54_holder_v2, 0x1a4)
    GT_MEMBER(float, f1A0, 0x1a0);
};

GT_STRUCT(Object_0898F26C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F26C_object, 0x4)
    GT_MEMBER(Ptr<Object_0898F26C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0898F26C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0898F26C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0898F26C_record, 0x1f0) {
    GT_STRUCT_BEGIN(Object_0898F26C_record, 0x1f0)
    GT_MEMBER(float, f1EC, 0x1ec);
};

GT_STRUCT(Object_0898F26C_record_v2, 0x1f0) {
    GT_STRUCT_BEGIN(Object_0898F26C_record_v2, 0x1f0)
    GT_MEMBER(float, f1EC, 0x1ec);
};

GT_STRUCT(Object_0898F360_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F360_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0898F360_holder, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0898F360_holder, 0x1f4)
    GT_MEMBER(float, f1F0, 0x1f0);
};

GT_STRUCT(Object_0898F360_holder_v2, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0898F360_holder_v2, 0x1f4)
    GT_MEMBER(float, f1F0, 0x1f0);
};

GT_STRUCT(Object_0898F454_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F454_3, 0x4)
    GT_MEMBER(Ptr<Object_0898F454_object>, f0, 0x0);
};

GT_STRUCT(Object_0898F454_fields, 0xc8) {
    GT_STRUCT_BEGIN(Object_0898F454_fields, 0xc8)
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(u8, fC4, 0xc4);
};

GT_STRUCT(Object_0898F454_holder, 0x1f8) {
    GT_STRUCT_BEGIN(Object_0898F454_holder, 0x1f8)
    GT_MEMBER(Object_0898F454_fields, f130, 0x130);
};

GT_STRUCT(Object_0898F454_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F454_object, 0x4)
    GT_MEMBER(Ptr<Object_0898F454_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0898F454_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0898F454_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0898F454_object_v2, 0x1f0) {
    GT_STRUCT_BEGIN(Object_0898F454_object_v2, 0x1f0)
    GT_MEMBER(float, f1EC, 0x1ec);
};

GT_STRUCT(Object_0898F54C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F54C_3, 0x4)
    GT_MEMBER(Ptr<Object_0898F54C_object>, f0, 0x0);
};

GT_STRUCT(Object_0898F54C_holder, 0x1f8) {
    GT_STRUCT_BEGIN(Object_0898F54C_holder, 0x1f8)
    GT_MEMBER(float, f174, 0x174);
    GT_MEMBER(float, f1F0, 0x1f0);
    GT_MEMBER(u8, f1F4, 0x1f4);
};

GT_STRUCT(Object_0898F54C_holder_v2, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0898F54C_holder_v2, 0x1f4)
    GT_MEMBER(float, f1F0, 0x1f0);
};

GT_STRUCT(Object_0898F54C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F54C_object, 0x4)
    GT_MEMBER(Ptr<Object_0898F54C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0898F54C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0898F54C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0898F644_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F644_3, 0x4)
    GT_MEMBER(Ptr<Object_0898F644_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0898F644_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0898F644_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0898F644_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0898F644_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0898F644_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0898FC74_record, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0898FC74_record, 0x1f4)
    GT_MEMBER(Object_089833AC, line_height, 0x130);
};

GT_STRUCT(Object_0898FF88_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_0898FF88_answer, 0x18)
    GT_MEMBER(u32, property_map, 0x14);
};

GT_STRUCT(mTextBoxFace, 0x4d0) {
    GT_STRUCT_BEGIN(mTextBoxFace, 0x4d0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0897D5D0, f38, 0x38);
    GT_MEMBER(u32, stream_holder, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(Object_08BE5CA4_member, member, 0x140);
    GT_MEMBER(Object_08991140_vector_v2, f1FC, 0x1fc);
    GT_MEMBER(Object_08991140_vector, f214, 0x214);
    GT_MEMBER(Object_0898D9E8_1, begin_index, 0x220);
    GT_MEMBER(Object_0898D9E8_1, end_index, 0x224);
    GT_MEMBER(s8[128], line_counts, 0x428);
    GT_MEMBER(u32, total_count, 0x4a8);
    GT_MEMBER(u32, content_count, 0x4ac);
    GT_MEMBER(float, y_position, 0x4b0);
    GT_MEMBER(u32, mode, 0x4b4);
    GT_MEMBER(float, scroll_position, 0x4b8);
    GT_MEMBER(u32, cursor_offset, 0x4bc);
    GT_MEMBER(u8, advance_flag, 0x4c0);
};

GT_STRUCT(mTextFace, 0x200) {
    GT_STRUCT_BEGIN(mTextFace, 0x200)
    GT_MEMBER(Object_08988F2C_result, text_color, 0x100);
    GT_MEMBER(float, shadow_distance, 0x138);
    GT_MEMBER(u32, f1E0, 0x1e0);
    GT_MEMBER(u32, blend, 0x1e4);
};

}  // namespace gt::game
