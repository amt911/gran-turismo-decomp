// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08810010_record, 0x310) {
    GT_STRUCT_BEGIN(Object_08810010_record, 0x310)
    GT_MEMBER(float, width, 0x0);
    GT_MEMBER(float, quarter, 0x4);
    GT_MEMBER(float, index, 0x8);
    GT_MEMBER(Vector4[1], digit_entries, 0x300);
};

GT_STRUCT(Object_088102A8, 0x218) {
    GT_STRUCT_BEGIN(Object_088102A8, 0x218)
    GT_MEMBER(Ptr<mImageShape>, effect, 0x94);
    GT_MEMBER(Ptr<Object_088102A8_table>, table, 0x214);
};

GT_STRUCT(Object_088102A8_table, 0x310) {
    GT_STRUCT_BEGIN(Object_088102A8_table, 0x310)
    GT_MEMBER(float, x_scale, 0x0);
    GT_MEMBER(float, y_scale, 0x4);
    GT_MEMBER(float, count, 0x8);
    GT_MEMBER(Vector4[1], entries, 0x300);
};

GT_STRUCT(Object_088107A4, 0x240) {
    GT_STRUCT_BEGIN(Object_088107A4, 0x240)
    GT_MEMBER(Object_0880E0F8, text, 0x224);
    GT_MEMBER(Ptr<Object_08811684_3>, color, 0x23c);
};

GT_STRUCT(Object_08810FAC_table, 0x310) {
    GT_STRUCT_BEGIN(Object_08810FAC_table, 0x310)
    GT_MEMBER(Vector4[48], width_table, 0x0);
    GT_MEMBER(Vector4[1], glyph_records, 0x300);
};

GT_STRUCT(Object_08811684_font, 0x4) {
    GT_STRUCT_BEGIN(Object_08811684_font, 0x4)
    GT_MEMBER(Ptr<Object_08811684_font_0>, f0, 0x0);
};

GT_STRUCT(Object_08811684, 0x240) {
    GT_STRUCT_BEGIN(Object_08811684, 0x240)
    GT_MEMBER(Ptr<mImageShape>, first_shape, 0x54);
    GT_MEMBER(Ptr<mImageShape>, second_shape, 0x58);
    GT_MEMBER(Object_08811684_font, font, 0x224);
    GT_MEMBER(Ptr<Object_08811684_3>, table, 0x23c);
};

GT_STRUCT(Object_08811684_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08811684_3, 0x14)
    GT_MEMBER(u32, color_index, 0x10);
};

GT_STRUCT(Object_08811684_font_0, 0x310) {
    GT_STRUCT_BEGIN(Object_08811684_font_0, 0x310)
    GT_MEMBER(Vector4[49], f0, 0x0);
};

GT_STRUCT(Object_08811D30_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08811D30_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08811D30_owner, 0xec) {
    GT_STRUCT_BEGIN(Object_08811D30_owner, 0xec)
    GT_MEMBER(Ptr<Object_08811684>, record, 0xe8);
};

GT_STRUCT(Object_08811E30, 0x298) {
    GT_STRUCT_BEGIN(Object_08811E30, 0x298)
    GT_MEMBER(Ptr<Object_08811E30_overlay>, overlay, 0x178);
    GT_MEMBER(u32, list, 0x224);
    GT_MEMBER(u32, limit, 0x290);
    GT_MEMBER(u32, last_seconds, 0x294);
};

GT_STRUCT(Object_08811E30_overlay, 0xe4) {
    GT_STRUCT_BEGIN(Object_08811E30_overlay, 0xe4)
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_08812198_zero, 0x310) {
    GT_STRUCT_BEGIN(Object_08812198_zero, 0x310)
    GT_MEMBER(float, f30C, 0x30c);
};

GT_STRUCT(Object_08812720, 0x240) {
    GT_STRUCT_BEGIN(Object_08812720, 0x240)
    GT_MEMBER(Ptr<mImageShape>, window, 0x28);
    GT_MEMBER(u32, list, 0x210);
    GT_MEMBER(u32, base_color, 0x23c);
};

GT_STRUCT(Object_08812A8C_list, 0x4) {
    GT_STRUCT_BEGIN(Object_08812A8C_list, 0x4)
    GT_MEMBER(Ptr<Object_08812A8C_table_glyph>, glyph_table, 0x0);
};

GT_STRUCT(Object_08812A8C, 0x240) {
    GT_STRUCT_BEGIN(Object_08812A8C, 0x240)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<mImageShape>, window, 0x48);
    GT_MEMBER(Object_08812A8C_list, list, 0x21c);
    GT_MEMBER(u32, base_color, 0x23c);
};

GT_STRUCT(Object_08812A8C_table_glyph, 0x310) {
    GT_STRUCT_BEGIN(Object_08812A8C_table_glyph, 0x310)
    GT_MEMBER(float, row_count, 0x8);
    GT_MEMBER(Vector4[1], records, 0x300);
};

GT_STRUCT(Object_08812CEC_list, 0x4) {
    GT_STRUCT_BEGIN(Object_08812CEC_list, 0x4)
    GT_MEMBER(Ptr<Object_08812CEC_table>, table, 0x0);
};

GT_STRUCT(Object_08812CEC, 0x224) {
    GT_STRUCT_BEGIN(Object_08812CEC, 0x224)
    GT_MEMBER(Ptr<mImageShape>, window, 0x40);
    GT_MEMBER(Object_08812CEC_list, list, 0x220);
};

GT_STRUCT(Object_08812CEC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08812CEC_table, 0xc)
    GT_MEMBER(float, first_code, 0x8);
};

GT_STRUCT(Object_08813044_list, 0x4) {
    GT_STRUCT_BEGIN(Object_08813044_list, 0x4)
    GT_MEMBER(Ptr<Object_08813044_table>, table, 0x0);
};

GT_STRUCT(Object_08813044, 0x290) {
    GT_STRUCT_BEGIN(Object_08813044, 0x290)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<mImageShape>, window, 0xa8);
    GT_MEMBER(Object_08813044_list, list, 0x220);
    GT_MEMBER(u32, last_n, 0x27c);
    GT_MEMBER(u32[4], f280, 0x280);
};

GT_STRUCT(Object_08813044_1, 0x560) {
    GT_STRUCT_BEGIN(Object_08813044_1, 0x560)
    GT_MEMBER(u16[4], candidate_values, 0x558);
};

GT_STRUCT(Object_08813044_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08813044_table, 0xc)
    GT_MEMBER(float, row_count, 0x8);
};

GT_STRUCT(Object_08813284_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08813284_2, 0x10)
    GT_MEMBER(Object_0880B184_2, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08813284_child, 0x94) {
    GT_STRUCT_BEGIN(Object_08813284_child, 0x94)
    GT_MEMBER(Ptr<Object_089D83F4>, actor, 0x90);
};

GT_STRUCT(Object_08813284_root, 0xe4) {
    GT_STRUCT_BEGIN(Object_08813284_root, 0xe4)
    GT_MEMBER(Ptr<Object_0880DE48_18C>, f90, 0x90);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_088152F8_object, 0xec) {
    GT_STRUCT_BEGIN(Object_088152F8_object, 0xec)
    GT_MEMBER(Ptr<Object_0880DE48>, screen_widgets, 0xe8);
};

GT_STRUCT(Object_08815364_2A8, 0x8) {
    GT_STRUCT_BEGIN(Object_08815364_2A8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08815364, 0x2e8) {
    GT_STRUCT_BEGIN(Object_08815364, 0x2e8)
    GT_MEMBER(Ptr<Object_0885EC28>, car_parameters, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s8, fE, 0xe);
    GT_MEMBER(u32, start_time_low, 0x18);
    GT_MEMBER(u32, start_time_high, 0x1c);
    GT_MEMBER(Ptr<Object_08808D54>, holder, 0xac);
    GT_MEMBER(u32[2], fB0, 0xb0);
    GT_MEMBER(Ptr<Object_08808D54>, fB8, 0xb8);
    GT_MEMBER(Ptr<Object_08808D54>, fBC, 0xbc);
    GT_MEMBER(Ptr<Object_08808D54>, fC0, 0xc0);
    GT_MEMBER(Ptr<Object_08808D54>, fC4, 0xc4);
    GT_MEMBER(Ptr<Object_08808D54>, fC8, 0xc8);
    GT_MEMBER(Ptr<Object_08808D54>, fCC, 0xcc);
    GT_MEMBER(u32, script_event_id, 0x17c);
    GT_MEMBER(Object_08815364_2A8[4], f2A8, 0x2a8);
    GT_MEMBER(u16, position, 0x2c8);
    GT_MEMBER(u16, f2CA, 0x2ca);
    GT_MEMBER(float, f2CC, 0x2cc);
    GT_MEMBER(float, f2D0, 0x2d0);
    GT_MEMBER(float, f2D4, 0x2d4);
    GT_MEMBER(u32, script_event_handle, 0x2d8);
};

GT_STRUCT(Object_08815364_2, 0x22b2) {
    GT_STRUCT_BEGIN(Object_08815364_2, 0x22b2)
    GT_MEMBER(s16, count, 0x4);
    GT_MEMBER(s8, fE, 0xe);
    GT_MEMBER(s8, fF, 0xf);
    GT_MEMBER(s8, f12, 0x12);
    GT_MEMBER(s16[3756], indices, 0x558);
    GT_MEMBER(u8, f22B0, 0x22b0);
};

GT_STRUCT(Object_08815364_shown_v2, 0x94) {
    GT_STRUCT_BEGIN(Object_08815364_shown_v2, 0x94)
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_08815DBC_layer_b, 0xd4) {
    GT_STRUCT_BEGIN(Object_08815DBC_layer_b, 0xd4)
    GT_MEMBER(Object_08811684_3, f60, 0x60);
    GT_MEMBER(Object_08811684_3, fC0, 0xc0);
};

GT_STRUCT(Object_088173AC_1_2288, 0x8) {
    GT_STRUCT_BEGIN(Object_088173AC_1_2288, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088173AC_1, 0x2290) {
    GT_STRUCT_BEGIN(Object_088173AC_1, 0x2290)
    GT_MEMBER(s8[4], kinds, 0x0);
    GT_MEMBER(s16, count, 0x4);
    GT_MEMBER(s16[3736], f558, 0x558);
    GT_MEMBER(Object_088173AC_1_2288[1], points, 0x2288);
};

GT_STRUCT(Object_088173AC_flag_owner, 0xe4) {
    GT_STRUCT_BEGIN(Object_088173AC_flag_owner, 0xe4)
    GT_MEMBER(u32, flags, 0xe0);
};

GT_STRUCT(Object_088175B8, 0x4) {
    GT_STRUCT_BEGIN(Object_088175B8, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, owner, 0x0);
};

GT_STRUCT(Object_08817934, 0x20) {
    GT_STRUCT_BEGIN(Object_08817934, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, kind, 0x4);
    GT_MEMBER(u8, label_key, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, integer_value, 0x1c);
};

GT_STRUCT(Object_08817988_next_a0, 0x10) {
    GT_STRUCT_BEGIN(Object_08817988_next_a0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08817988, 0x14) {
    GT_STRUCT_BEGIN(Object_08817988, 0x14)
    GT_MEMBER(Object_08817988_next_a0, next, 0x4);
};

GT_STRUCT(Object_0881799C, 0x4) {
    GT_STRUCT_BEGIN(Object_0881799C, 0x4)
    GT_MEMBER(u32, days, 0x0);
};

GT_STRUCT(Object_0881799C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0881799C_1, 0x4)
    GT_MEMBER(u32, half, 0x0);
};

GT_STRUCT(Object_0881799C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0881799C_2, 0x4)
    GT_MEMBER(u32, byte1, 0x0);
};

GT_STRUCT(Object_0881799C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881799C_3, 0x4)
    GT_MEMBER(u32, byte2, 0x0);
};

GT_STRUCT(Object_08817A0C, 0x4) {
    GT_STRUCT_BEGIN(Object_08817A0C, 0x4)
    GT_MEMBER(u32, date_counter, 0x0);
};

GT_STRUCT(Object_08817A54, 0x18) {
    GT_STRUCT_BEGIN(Object_08817A54, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08817B10_record, 0x94) {
    GT_STRUCT_BEGIN(Object_08817B10_record, 0x94)
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_08817B10, 0xa8) {
    GT_STRUCT_BEGIN(Object_08817B10, 0xa8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, base_index, 0xc);
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(Object_08817B10_record, f14, 0x14);
};

GT_STRUCT(Object_08817B10_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08817B10_1, 0x0)
};

GT_STRUCT(Object_08817C2C, 0xa8) {
    GT_STRUCT_BEGIN(Object_08817C2C, 0xa8)
    GT_MEMBER(u32, queried_value, 0x0);
    GT_MEMBER(Object_08B89DAC, record_ring, 0x4);
};

GT_STRUCT(Object_08817C2C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08817C2C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08817DC8, 0x18) {
    GT_STRUCT_BEGIN(Object_08817DC8, 0x18)
    GT_MEMBER(Ptr<Object_08817B10>, f14, 0x14);
};

GT_STRUCT(Object_08817DD0_base, 0x94) {
    GT_STRUCT_BEGIN(Object_08817DD0_base, 0x94)
    GT_MEMBER(u32, base_slot, 0x8);
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Object_08817934, f10, 0x10);
};

GT_STRUCT(Object_08817DD0, 0x98) {
    GT_STRUCT_BEGIN(Object_08817DD0, 0x98)
    GT_MEMBER(Object_08817DD0_base, base, 0x4);
};

GT_STRUCT(Object_08817EBC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08817EBC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08817F20_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08817F20_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08818168, 0xa8) {
    GT_STRUCT_BEGIN(Object_08818168, 0xa8)
    GT_MEMBER(Object_08B89DAC, container, 0x4);
};

GT_STRUCT(Object_08818168_1, 0x94) {
    GT_STRUCT_BEGIN(Object_08818168_1, 0x94)
    GT_MEMBER(u32, final_word, 0x90);
};

GT_STRUCT(Object_08818210, 0x4) {
    GT_STRUCT_BEGIN(Object_08818210, 0x4)
    GT_MEMBER(u32, id_value, 0x0);
};

GT_STRUCT(Object_08818264, 0x4) {
    GT_STRUCT_BEGIN(Object_08818264, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881829C_3, 0x10) {
    GT_STRUCT_BEGIN(Object_0881829C_3, 0x10)
    GT_MEMBER(u32, first_part, 0x0);
    GT_MEMBER(u32, second_part, 0x4);
    GT_MEMBER(u32, optional_part, 0x8);
    GT_MEMBER(u32, last_part, 0xc);
};

GT_STRUCT(Object_088183D4, 0x4) {
    GT_STRUCT_BEGIN(Object_088183D4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088183D4_3, 0x14) {
    GT_STRUCT_BEGIN(Object_088183D4_3, 0x14)
    GT_MEMBER(u32[3], object_ids, 0x0);
    GT_MEMBER(Ptr<Object_08819170_object_v3>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08819170_object_v3>, f10, 0x10);
};

GT_STRUCT(Object_088183D4_source, 0x4) {
    GT_STRUCT_BEGIN(Object_088183D4_source, 0x4)
    GT_MEMBER(Ptr<u8>, string, 0x0);
};

GT_STRUCT(Object_088185F4_record, 0x14) {
    GT_STRUCT_BEGIN(Object_088185F4_record, 0x14)
    GT_MEMBER(u32, integer_value, 0x10);
};

GT_STRUCT(Object_088187AC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088187AC_2, 0x4)
    GT_MEMBER(Ptr<Object_088187AC_object>, f0, 0x0);
};

GT_STRUCT(Object_088187AC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088187AC_object, 0x4)
    GT_MEMBER(Ptr<Object_088187AC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088187AC_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088187AC_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0881888C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0881888C_2, 0x4)
    GT_MEMBER(Ptr<Object_0881888C_2_0>, f0, 0x0);
};

GT_STRUCT(Object_0881888C_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0881888C_2_0, 0x4)
    GT_MEMBER(Ptr<Object_0881888C_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0881888C_2_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0881888C_2_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08818948_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08818948_2, 0x4)
    GT_MEMBER(Ptr<Object_08818948_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08818948_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08818948_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08818948_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08818948_2_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08818948_2_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08818C38_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08818C38_2, 0x4)
    GT_MEMBER(Ptr<Object_08818C38_source>, source, 0x0);
};

GT_STRUCT(Object_08818C38_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08818C38_source, 0x4)
    GT_MEMBER(Ptr<Object_08818C38_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_08818C38_source_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08818C38_source_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08818C38_table, 0xa4) {
    GT_STRUCT_BEGIN(Object_08818C38_table, 0xa4)
    GT_MEMBER(u32, method, 0xa0);
};

GT_STRUCT(Object_08818C38_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08818C38_target, 0x4)
    GT_MEMBER(Ptr<Object_08818C38_table>, table, 0x0);
};

GT_STRUCT(Object_08818F28_3, 0x1c) {
    GT_STRUCT_BEGIN(Object_08818F28_3, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, text_holder, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, sixth_value, 0x18);
};

GT_STRUCT(Object_08819170_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08819170_object, 0x4)
    GT_MEMBER(Ptr<Object_08819170_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08819170_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08819170_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08819170_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08819170_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08819170_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08819170_object_v2_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08819170_object_v2_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08819170_object_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08819170_object_v3, 0x4)
    GT_MEMBER(Ptr<Object_08819170_object_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_08819170_object_v3_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08819170_object_v3_0, 0x50)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_088193E8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088193E8_3, 0x4)
    GT_MEMBER(Ptr<Object_088193E8_object_v2>, f0, 0x0);
};

GT_STRUCT(Object_088193E8_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_088193E8_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_088193E8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_088193E8_vtable, 0x40) {
    GT_STRUCT_BEGIN(Object_088193E8_vtable, 0x40)
    GT_MEMBER(u32, key_method, 0x3c);
};

GT_STRUCT(Object_0881A208_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0881A208_object, 0x4)
    GT_MEMBER(Ptr<Object_0881A208_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881A208_object_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_0881A208_object_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_0881A5B4_member, 0x14) {
    GT_STRUCT_BEGIN(Object_0881A5B4_member, 0x14)
    GT_MEMBER(Object_08B89CD4, f4, 0x4);
};

GT_STRUCT(Object_0881A5B4_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_0881A5B4_slot, 0x8)
    GT_MEMBER(Ptr<Object_0881A5B4_member>, member, 0x0);
    GT_MEMBER(u32, method_table, 0x4);
};

GT_STRUCT(Object_0881A774_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0881A774_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0881AA94_1_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0881AA94_1_4, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0881AA94_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0881AA94_1, 0x8)
    GT_MEMBER(u16, key, 0x0);
    GT_MEMBER(u8, tag, 0x2);
    GT_MEMBER(Object_0881AA94_1_4[1], f4, 0x4);
};

GT_STRUCT(Object_0881A774, 0x444) {
    GT_STRUCT_BEGIN(Object_0881A774, 0x444)
    GT_MEMBER(Object_0881A774_0[1], f0, 0x0);
    GT_MEMBER(u32, id_low, 0x10);
    GT_MEMBER(u32, id_high, 0x14);
    GT_MEMBER(Ptr<Object_0880D054_2>, entries, 0x30);
    GT_MEMBER(Object_0881AA94_1, keyed_entries, 0x34);
    GT_MEMBER(u8, f1C4, 0x1c4);
    GT_MEMBER(Object_0881AFA0_1[30], slots, 0x354);
};

GT_STRUCT(Object_0881AB64_cleared, 0x4) {
    GT_STRUCT_BEGIN(Object_0881AB64_cleared, 0x4)
    GT_MEMBER(u16, next_key, 0x0);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_0881AB64_1_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0881AB64_1_4, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0881AB64_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0881AB64_1, 0x8)
    GT_MEMBER(Object_0881AB64_cleared[1], cleared_entries, 0x0);
    GT_MEMBER(Object_0881AB64_1_4[1], f4, 0x4);
};

GT_STRUCT(Object_0881A880, 0x35c) {
    GT_STRUCT_BEGIN(Object_0881A880, 0x35c)
    GT_MEMBER(s32, row_count, 0x0);
    GT_MEMBER(u32, unique_owned_count, 0x4);
    GT_MEMBER(u32, owned_count, 0x8);
    GT_MEMBER(u32, entry_base, 0x30);
    GT_MEMBER(Object_0881AB64_1, ridden_car_map, 0x34);
    GT_MEMBER(Object_0881AB64_1, added_car_map, 0x1c4);
    GT_MEMBER(Object_0881AFA0_1[1], favorite_entries, 0x354);
};

GT_STRUCT(Object_0881A8C0_record, 0x3) {
    GT_STRUCT_BEGIN(Object_0881A8C0_record, 0x3)
    GT_MEMBER(u8[1], color_counts, 0x2);
};

GT_STRUCT(Object_0881A8F0_record, 0x3) {
    GT_STRUCT_BEGIN(Object_0881A8F0_record, 0x3)
    GT_MEMBER(u8[1], color_counts, 0x2);
};

GT_STRUCT(Object_0881AA44, 0x34) {
    GT_STRUCT_BEGIN(Object_0881AA44, 0x34)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Ptr<u8>, entries, 0x30);
};

GT_STRUCT(Object_0881AA7C, 0x34) {
    GT_STRUCT_BEGIN(Object_0881AA7C, 0x34)
    GT_MEMBER(u32, entry_count, 0x0);
    GT_MEMBER(Ptr<u8>, entries, 0x30);
};

GT_STRUCT(Object_0881AB64_last, 0x0) {
    GT_STRUCT_BEGIN(Object_0881AB64_last, 0x0)
};

GT_STRUCT(Object_0881ACA0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0881ACA0_result, 0x4)
    GT_MEMBER(u16, id, 0x0);
    GT_MEMBER(u8, color_code, 0x2);
};

GT_STRUCT(Object_0881ACA0, 0x38) {
    GT_STRUCT_BEGIN(Object_0881ACA0, 0x38)
    GT_MEMBER(Object_0881ACA0_result[1], f34, 0x34);
};

GT_STRUCT(Object_0881ACB0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0881ACB0_result, 0x4)
    GT_MEMBER(u16, id, 0x0);
    GT_MEMBER(u8, color_code, 0x2);
};

GT_STRUCT(Object_0881ACB0, 0x1c8) {
    GT_STRUCT_BEGIN(Object_0881ACB0, 0x1c8)
    GT_MEMBER(Object_0881ACB0_result[1], f1C4, 0x1c4);
};

GT_STRUCT(Object_0881AF04, 0x35c) {
    GT_STRUCT_BEGIN(Object_0881AF04, 0x35c)
    GT_MEMBER(Object_08857B24_1[1], f354, 0x354);
};

GT_STRUCT(Object_0881AF30, 0x0) {
    GT_STRUCT_BEGIN(Object_0881AF30, 0x0)
};

GT_STRUCT(Object_0881B068, 0xa0) {
    GT_STRUCT_BEGIN(Object_0881B068, 0xa0)
    GT_MEMBER(Object_08B8A03C[2], interface_objects, 0x0);
    GT_MEMBER(Object_089BA6E8_2, member_map, 0x38);
    GT_MEMBER(float, f9C, 0x9c);
};

GT_STRUCT(Object_0881B0D8_1, 0x34) {
    GT_STRUCT_BEGIN(Object_0881B0D8_1, 0x34)
    GT_MEMBER(Object_0880D054_2, entries, 0x30);
};

GT_STRUCT(Object_0881B324_1, 0x34) {
    GT_STRUCT_BEGIN(Object_0881B324_1, 0x34)
    GT_MEMBER(Object_0880D054_2, entries, 0x30);
};

GT_STRUCT(Object_0881B40C_first, 0x1) {
    GT_STRUCT_BEGIN(Object_0881B40C_first, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0881B40C_1, 0x34) {
    GT_STRUCT_BEGIN(Object_0881B40C_1, 0x34)
    GT_MEMBER(u32, entry_count, 0x0);
    GT_MEMBER(Object_0881B40C_first, first_entry, 0x30);
};

GT_STRUCT(Object_0881B660_1_0_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_0881B660_1_0_v2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0881B660_1, 0x34) {
    GT_STRUCT_BEGIN(Object_0881B660_1, 0x34)
    GT_MEMBER(Object_0881B660_1_0_v2[3], entries, 0x0);
    GT_MEMBER(u8, end, 0x30);
};

GT_STRUCT(Object_0881B758_slot, 0x3) {
    GT_STRUCT_BEGIN(Object_0881B758_slot, 0x3)
    GT_MEMBER(u8, amount, 0x2);
};

GT_STRUCT(Object_0881B950_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0881B950_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881B950_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881B950_3, 0x4)
    GT_MEMBER(u32, unowned_color_count, 0x0);
};

GT_STRUCT(Object_0881B9B4_slot, 0x3) {
    GT_STRUCT_BEGIN(Object_0881B9B4_slot, 0x3)
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_0881BBF4, 0x18) {
    GT_STRUCT_BEGIN(Object_0881BBF4, 0x18)
    GT_MEMBER(Ptr<Object_0881AA44>, f14, 0x14);
};

GT_STRUCT(Object_0881BC1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BC1C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881BCEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BCEC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881BDD8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BDD8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881BE7C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BE7C_3, 0x4)
    GT_MEMBER(Ptr<Object_0881BE7C_object>, f0, 0x0);
};

GT_STRUCT(Object_0881BE7C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BE7C_object, 0x4)
    GT_MEMBER(Ptr<Object_0881BE7C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881BE7C_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_0881BE7C_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_0881BF5C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0881BF5C_3, 0x8)
    GT_MEMBER(u32, code_low, 0x0);
    GT_MEMBER(u32, code_high, 0x4);
};

GT_STRUCT(Object_0881BF5C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BF5C_4, 0x4)
    GT_MEMBER(u32, index, 0x0);
};

GT_STRUCT(Object_0881C378, 0x1c) {
    GT_STRUCT_BEGIN(Object_0881C378, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089BA6E8_2>, class_object, 0xc);
    GT_MEMBER(Ptr<Object_089BA6E8_2>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0881C89C, 0x4) {
    GT_STRUCT_BEGIN(Object_0881C89C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881C89C_1, 0x34) {
    GT_STRUCT_BEGIN(Object_0881C89C_1, 0x34)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Ptr<Object_0881C89C_record>, records, 0x30);
};

GT_STRUCT(Object_0881C89C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0881C89C_object, 0x4)
    GT_MEMBER(Ptr<Object_0881C89C_table_of>, table, 0x0);
};

GT_STRUCT(Object_0881C89C_record, 0x22) {
    GT_STRUCT_BEGIN(Object_0881C89C_record, 0x22)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8[32], nibbles, 0x2);
};

GT_STRUCT(Object_0881C89C_table_of, 0xa4) {
    GT_STRUCT_BEGIN(Object_0881C89C_table_of, 0xa4)
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_0881C89C_value, 0x4) {
    GT_STRUCT_BEGIN(Object_0881C89C_value, 0x4)
    GT_MEMBER(Ptr<Object_0881C89C_value_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881C89C_value_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0881C89C_value_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0881CAEC, 0x1c) {
    GT_STRUCT_BEGIN(Object_0881CAEC, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0881CAEC_14>, f14, 0x14);
    GT_MEMBER(Ptr<u32>, f18, 0x18);
};

GT_STRUCT(Object_0881CAEC_14, 0x35c) {
    GT_STRUCT_BEGIN(Object_0881CAEC_14, 0x35c)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Object_0881AFA0_1, f354, 0x354);
};

GT_STRUCT(Object_0881D2EC_first, 0x4) {
    GT_STRUCT_BEGIN(Object_0881D2EC_first, 0x4)
    GT_MEMBER(Ptr<Object_0881D2EC_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881D2EC_first_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0881D2EC_first_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0881D2EC_second, 0x4) {
    GT_STRUCT_BEGIN(Object_0881D2EC_second, 0x4)
    GT_MEMBER(Ptr<Object_0881D2EC_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881D2EC_second_0, 0x34) {
    GT_STRUCT_BEGIN(Object_0881D2EC_second_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0881D87C_record, 0x8) {
    GT_STRUCT_BEGIN(Object_0881D87C_record, 0x8)
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_0881D908_record, 0x4) {
    GT_STRUCT_BEGIN(Object_0881D908_record, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_0881DF14_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881DF14_3, 0x4)
    GT_MEMBER(u32, name_object, 0x0);
};

GT_STRUCT(Object_0881DF14_entries, 0x3) {
    GT_STRUCT_BEGIN(Object_0881DF14_entries, 0x3)
    GT_MEMBER(u8[1], nibbles, 0x2);
};

GT_STRUCT(Object_0881E0AC_entries, 0x3) {
    GT_STRUCT_BEGIN(Object_0881E0AC_entries, 0x3)
    GT_MEMBER(u8[1], flags, 0x2);
};

GT_STRUCT(Object_0881E0AC_list, 0x28) {
    GT_STRUCT_BEGIN(Object_0881E0AC_list, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_0881E0AC_list_v2, 0x28) {
    GT_STRUCT_BEGIN(Object_0881E0AC_list_v2, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_0881E0AC_names, 0x1c) {
    GT_STRUCT_BEGIN(Object_0881E0AC_names, 0x1c)
    GT_MEMBER(Ptr<u32>, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_0881E8E4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881E8E4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881EBE0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881EBE0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881EF0C_inner, 0x18) {
    GT_STRUCT_BEGIN(Object_0881EF0C_inner, 0x18)
    GT_MEMBER(Ptr<Object_0881B324_1>, f14, 0x14);
};

GT_STRUCT(Object_0881F0D8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881F0D8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881F0D8_object, 0x20) {
    GT_STRUCT_BEGIN(Object_0881F0D8_object, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0881F0D8_object_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_0881F0D8_object_v2, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0881F1DC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881F1DC_3, 0x4)
    GT_MEMBER(Ptr<Object_0881F1DC_subject>, f0, 0x0);
};

GT_STRUCT(Object_0881F1DC_object, 0x24) {
    GT_STRUCT_BEGIN(Object_0881F1DC_object, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0881F1DC_object_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_0881F1DC_object_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0881F1DC_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_0881F1DC_subject, 0x4)
    GT_MEMBER(u32, days, 0x0);
};

GT_STRUCT(Object_0881F2D8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881F2D8_3, 0x4)
    GT_MEMBER(Ptr<Object_0881F2D8_subject>, f0, 0x0);
};

GT_STRUCT(Object_0881F2D8_object, 0x28) {
    GT_STRUCT_BEGIN(Object_0881F2D8_object, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0881F2D8_object_v2, 0x28) {
    GT_STRUCT_BEGIN(Object_0881F2D8_object_v2, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0881F2D8_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_0881F2D8_subject, 0x4)
    GT_MEMBER(u32, car_num, 0x0);
};

GT_STRUCT(Object_0881F5CC, 0x34) {
    GT_STRUCT_BEGIN(Object_0881F5CC, 0x34)
    GT_MEMBER(u32, row_count, 0x0);
    GT_MEMBER(u32, capacity, 0x8);
    GT_MEMBER(u32, row_array, 0x30);
};

GT_STRUCT(Object_0881F5CC_entries, 0x8) {
    GT_STRUCT_BEGIN(Object_0881F5CC_entries, 0x8)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_0881F5CC_holder, 0x28) {
    GT_STRUCT_BEGIN(Object_0881F5CC_holder, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_0881F5CC_holder_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_0881F5CC_holder_v2, 0x1c)
    GT_MEMBER(Object_0881F5CC_entries, f14, 0x14);
};

GT_STRUCT(Object_0881F5CC_row_at_, 0x22) {
    GT_STRUCT_BEGIN(Object_0881F5CC_row_at_, 0x22)
    GT_MEMBER(u16, id, 0x0);
    GT_MEMBER(u8[32], kinds, 0x2);
};

GT_STRUCT(Object_0881F8A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881F8A8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881F9E4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0881F9E4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0881FB28_1, 0x10) {
    GT_STRUCT_BEGIN(Object_0881FB28_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0881FB28_dest, 0x10) {
    GT_STRUCT_BEGIN(Object_0881FB28_dest, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0881FB5C, 0xc) {
    GT_STRUCT_BEGIN(Object_0881FB5C, 0xc)
    GT_MEMBER(float, float_field, 0x8);
};

GT_STRUCT(Object_0881FB5C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0881FB5C_1, 0xc)
    GT_MEMBER(float, float_field, 0x8);
};

GT_STRUCT(Object_0881FCC0_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0881FCC0_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_0881FCC0_object_v3>, f8, 0x8);
};

GT_STRUCT(Object_0881FCC0_object_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FCC0_object_v3, 0x4)
    GT_MEMBER(Ptr<Object_0881FCC0_object_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_0881FCC0_object_v3_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0881FCC0_object_v3_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0881FD90_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FD90_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881FDEC_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_0881FDEC_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, method_pointer, 0x4);
};

GT_STRUCT(Object_0881FEF4_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_0881FEF4_2, 0x1c)
    GT_MEMBER(Ptr<Object_0881FEF4_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0881FEF4_again, 0x24) {
    GT_STRUCT_BEGIN(Object_0881FEF4_again, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0881FEF4_first, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FEF4_first, 0x4)
    GT_MEMBER(Ptr<Object_0881FEF4_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881FEF4_first_0, 0x74) {
    GT_STRUCT_BEGIN(Object_0881FEF4_first_0, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_0881FEF4_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FEF4_inner, 0x4)
    GT_MEMBER(Ptr<Object_0881FEF4_inner_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881FEF4_inner_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0881FEF4_inner_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0881FEF4_number, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FEF4_number, 0x4)
    GT_MEMBER(Ptr<Object_0881FEF4_number_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881FEF4_number_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0881FEF4_number_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0881FEF4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FEF4_object, 0x4)
    GT_MEMBER(Ptr<Object_0881FEF4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881FEF4_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0881FEF4_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0881FEF4_record, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FEF4_record, 0x4)
    GT_MEMBER(Ptr<Object_0881FEF4_record_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881FEF4_record_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_0881FEF4_record_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_0881FEF4_second, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FEF4_second, 0x4)
    GT_MEMBER(Ptr<Object_0881FEF4_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881FEF4_second_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_0881FEF4_second_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_0881FEF4_third, 0x4) {
    GT_STRUCT_BEGIN(Object_0881FEF4_third, 0x4)
    GT_MEMBER(Ptr<Object_0881FEF4_third_0>, method_table, 0x0);
};

GT_STRUCT(Object_0881FEF4_third_0, 0x74) {
    GT_STRUCT_BEGIN(Object_0881FEF4_third_0, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(mCalendar, 0x1c) {
    GT_STRUCT_BEGIN(mCalendar, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0881A5B4_slot, slot, 0x14);
};

}  // namespace gt::game
