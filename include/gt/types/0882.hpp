// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08820404_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08820404_2, 0xc)
    GT_MEMBER(Ptr<Object_08820404_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08820404_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08820404_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08820404_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08820404_object, 0x4)
    GT_MEMBER(Ptr<Object_08820404_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08820404_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08820404_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08820404_row, 0x10) {
    GT_STRUCT_BEGIN(Object_08820404_row, 0x10)
    GT_MEMBER(u32, base, 0xc);
};

GT_STRUCT(Object_088205BC_2, 0xc) {
    GT_STRUCT_BEGIN(Object_088205BC_2, 0xc)
    GT_MEMBER(Ptr<Object_088205BC_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088205BC_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088205BC_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088205BC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088205BC_object, 0x4)
    GT_MEMBER(Ptr<Object_088205BC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088205BC_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_088205BC_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_088205BC_row, 0x10) {
    GT_STRUCT_BEGIN(Object_088205BC_row, 0x10)
    GT_MEMBER(u32, base, 0xc);
};

GT_STRUCT(Object_08820794_high, 0x10) {
    GT_STRUCT_BEGIN(Object_08820794_high, 0x10)
    GT_MEMBER(u32, upper_bound, 0xc);
};

GT_STRUCT(Object_08820794_low, 0x10) {
    GT_STRUCT_BEGIN(Object_08820794_low, 0x10)
    GT_MEMBER(u32, lower_bound, 0xc);
};

GT_STRUCT(Object_08820794_row, 0x8) {
    GT_STRUCT_BEGIN(Object_08820794_row, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08820C0C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08820C0C_2, 0x8)
    GT_MEMBER(Object_0880B184_2, widget_holder, 0x4);
};

GT_STRUCT(Object_08820DF8, 0x18) {
    GT_STRUCT_BEGIN(Object_08820DF8, 0x18)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_088D45D8_1>, member, 0x14);
};

GT_STRUCT(Object_08820DF8_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08820DF8_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08820DF8_object_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08820DF8_object_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08820DF8_object_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_08820DF8_object_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08820DF8_object_v4, 0x18) {
    GT_STRUCT_BEGIN(Object_08820DF8_object_v4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08820DF8_object_v5, 0x18) {
    GT_STRUCT_BEGIN(Object_08820DF8_object_v5, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08821558, 0x4) {
    GT_STRUCT_BEGIN(Object_08821558, 0x4)
    GT_MEMBER(Ptr<Object_08A997D0>, f0, 0x0);
};

GT_STRUCT(Object_0882160C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0882160C_2, 0x8)
    GT_MEMBER(Object_0881E0AC_3, array_holder, 0x0);
    GT_MEMBER(Ptr<Object_0882160C_object>, f4, 0x4);
};

GT_STRUCT(Object_0882160C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0882160C_object, 0x4)
    GT_MEMBER(Ptr<Object_0882160C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_0882160C_vtable, 0x40) {
    GT_STRUCT_BEGIN(Object_0882160C_vtable, 0x40)
    GT_MEMBER(u32, method_pointer, 0x3c);
};

GT_STRUCT(Object_088216C0_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_088216C0_list, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088216C0_list_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_088216C0_list_v2, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088216C0_owner, 0x18) {
    GT_STRUCT_BEGIN(Object_088216C0_owner, 0x18)
    GT_MEMBER(u32, destination_base, 0x14);
};

GT_STRUCT(Object_088219F8_1, 0x2) {
    GT_STRUCT_BEGIN(Object_088219F8_1, 0x2)
    GT_MEMBER(u16, wide_string, 0x0);
};

GT_STRUCT(Object_088219F8_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_088219F8_begin, 0x8)
    GT_MEMBER(float[1], f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_088219F8_begin_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088219F8_begin_0, 0x4)
    GT_MEMBER(float[1], f0, 0x0);
};

GT_STRUCT(Object_08821ADC_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08821ADC_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08821C4C_from_copy_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08821C4C_from_copy_vector, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08821C4C_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_08821C4C_list, 0x1c)
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08821C4C_slot_drop, 0x8) {
    GT_STRUCT_BEGIN(Object_08821C4C_slot_drop, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08821C4C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08821C4C_table, 0xc)
    GT_MEMBER(Ptr<Object_08B8B33C_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8B33C_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08821C4C_text, 0x2) {
    GT_STRUCT_BEGIN(Object_08821C4C_text, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08821C4C_to_copy_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08821C4C_to_copy_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0882222C, 0x4) {
    GT_STRUCT_BEGIN(Object_0882222C, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, owner, 0x0);
};

GT_STRUCT(Object_088223A4, 0x4) {
    GT_STRUCT_BEGIN(Object_088223A4, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, target, 0x0);
};

GT_STRUCT(Object_08823BBC, 0x4) {
    GT_STRUCT_BEGIN(Object_08823BBC, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, owner, 0x0);
};

GT_STRUCT(Object_08824838_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08824838_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08824924_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08824924_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08824924_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08824924_object, 0x18)
    GT_MEMBER(Ptr<Object_0885C0E8>, f14, 0x14);
};

GT_STRUCT(Object_088249F8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088249F8_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088249F8_object, 0x18) {
    GT_STRUCT_BEGIN(Object_088249F8_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08824AD0_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824AD0_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885C88C>, f14, 0x14);
};

GT_STRUCT(Object_08824B20_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824B20_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885C2C8>, f14, 0x14);
};

GT_STRUCT(Object_08824B70_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824B70_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885D110>, f14, 0x14);
};

GT_STRUCT(Object_08824BC0_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824BC0_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885BBE8>, f14, 0x14);
};

GT_STRUCT(Object_08824C10_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824C10_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885D07C>, f14, 0x14);
};

GT_STRUCT(Object_08824C60_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824C60_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885CBA4>, f14, 0x14);
};

GT_STRUCT(Object_08824D00_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824D00_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885C0D4>, f14, 0x14);
};

GT_STRUCT(Object_08824D50_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824D50_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885C3C8>, f14, 0x14);
};

GT_STRUCT(Object_08824DA0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08824DA0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08824DA0_held, 0x18) {
    GT_STRUCT_BEGIN(Object_08824DA0_held, 0x18)
    GT_MEMBER(Ptr<Object_0885BE34>, operator_object, 0x14);
};

GT_STRUCT(Object_08824E38_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08824E38_guard, 0x18)
    GT_MEMBER(Ptr<Object_0885C3C8>, f14, 0x14);
};

GT_STRUCT(Object_08825848_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08825848_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BD3C>, inner, 0x14);
};

GT_STRUCT(Object_088258D4_object, 0x18) {
    GT_STRUCT_BEGIN(Object_088258D4_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BDA8>, f14, 0x14);
};

GT_STRUCT(Object_08825960_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08825960_3, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08825AE8_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08825AE8_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BF5C>, f14, 0x14);
};

GT_STRUCT(Object_08825B74_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08825B74_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BFE0>, f14, 0x14);
};

GT_STRUCT(Object_08825C00_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08825C00_3, 0x8)
    GT_MEMBER(Object_0881BF5C_2[1], f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08825C00_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08825C00_record, 0x18)
    GT_MEMBER(Ptr<Object_0885CBCC>, owner, 0x14);
};

GT_STRUCT(Object_0882629C_object, 0x18) {
    GT_STRUCT_BEGIN(Object_0882629C_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BCC0>, f14, 0x14);
};

GT_STRUCT(Object_08826328_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08826328_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BD24>, f14, 0x14);
};

GT_STRUCT(Object_088263B4_object, 0x18) {
    GT_STRUCT_BEGIN(Object_088263B4_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BD30>, f14, 0x14);
};

GT_STRUCT(Object_0882650C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882650C_3, 0x8)
    GT_MEMBER(Object_0881BF5C_2, car_parameter, 0x4);
};

GT_STRUCT(Object_08826A4C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08826A4C_3, 0x8)
    GT_MEMBER(Object_0881BF5C_2, car_parameter, 0x4);
};

GT_STRUCT(Object_08826C50_array, 0x18) {
    GT_STRUCT_BEGIN(Object_08826C50_array, 0x18)
    GT_MEMBER(u32, destination, 0x14);
};

GT_STRUCT(Object_08826C50_unit, 0x18) {
    GT_STRUCT_BEGIN(Object_08826C50_unit, 0x18)
    GT_MEMBER(Ptr<Object_0885C2B4>, list, 0x14);
};

GT_STRUCT(Object_08826E68_3, 0x0) {
    GT_STRUCT_BEGIN(Object_08826E68_3, 0x0)
};

GT_STRUCT(Object_08826FB8_3, 0x0) {
    GT_STRUCT_BEGIN(Object_08826FB8_3, 0x0)
};

GT_STRUCT(Object_08827200_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08827200_3, 0x8)
    GT_MEMBER(Ptr<Object_08827200_stream>, stream, 0x0);
    GT_MEMBER(Ptr<Object_08827200_stream2>, stream2, 0x4);
};

GT_STRUCT(Object_08827200_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08827200_record, 0x18)
    GT_MEMBER(u32, length, 0x14);
};

GT_STRUCT(Object_08827200_stream, 0x4) {
    GT_STRUCT_BEGIN(Object_08827200_stream, 0x4)
    GT_MEMBER(Ptr<Object_08827200_stream_0>, method_table, 0x0);
};

GT_STRUCT(Object_08827200_stream2, 0x4) {
    GT_STRUCT_BEGIN(Object_08827200_stream2, 0x4)
    GT_MEMBER(Ptr<Object_08827200_stream2_0>, method_table, 0x0);
};

GT_STRUCT(Object_08827200_stream2_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08827200_stream2_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08827200_stream_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08827200_stream_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882736C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882736C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0882736C_record, 0x18) {
    GT_STRUCT_BEGIN(Object_0882736C_record, 0x18)
    GT_MEMBER(Ptr<Object_0885C250>, owner, 0x14);
};

GT_STRUCT(Object_08827658_3, 0x0) {
    GT_STRUCT_BEGIN(Object_08827658_3, 0x0)
};

GT_STRUCT(Object_08827758_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08827758_3, 0x8)
    GT_MEMBER(Object_0881BF5C_2, car_parameter, 0x4);
};

GT_STRUCT(Object_08827AB4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08827AB4_3, 0x4)
    GT_MEMBER(Ptr<Object_08827AB4_target>, target, 0x0);
};

GT_STRUCT(Object_08827AB4_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08827AB4_record, 0x18)
    GT_MEMBER(Ptr<Object_0885C2C0>, handle, 0x14);
};

GT_STRUCT(Object_08827AB4_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08827AB4_target, 0x4)
    GT_MEMBER(Ptr<Object_08827AB4_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_08827AB4_target_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08827AB4_target_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08827B98_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08827B98_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08827B98_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08827B98_record, 0x18)
    GT_MEMBER(Ptr<Object_0885C2C0>, owner, 0x14);
};

GT_STRUCT(Object_08827D0C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08827D0C_3, 0x8)
    GT_MEMBER(Ptr<Object_08827D0C_stream>, stream, 0x0);
    GT_MEMBER(Ptr<Object_08827D0C_stream2>, stream2, 0x4);
};

GT_STRUCT(Object_08827D0C_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08827D0C_record, 0x18)
    GT_MEMBER(Ptr<Object_0885C2C0>, owner, 0x14);
};

GT_STRUCT(Object_08827D0C_stream, 0x4) {
    GT_STRUCT_BEGIN(Object_08827D0C_stream, 0x4)
    GT_MEMBER(Ptr<Object_08827D0C_stream_0>, method_table, 0x0);
};

GT_STRUCT(Object_08827D0C_stream2, 0x4) {
    GT_STRUCT_BEGIN(Object_08827D0C_stream2, 0x4)
    GT_MEMBER(Ptr<Object_08827D0C_stream2_0>, method_table, 0x0);
};

GT_STRUCT(Object_08827D0C_stream2_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08827D0C_stream2_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08827D0C_stream_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08827D0C_stream_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08828494_owner, 0x18) {
    GT_STRUCT_BEGIN(Object_08828494_owner, 0x18)
    GT_MEMBER(Ptr<Object_0885BE70>, list, 0x14);
};

GT_STRUCT(Object_088287C4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088287C4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08828A1C_value, 0x18) {
    GT_STRUCT_BEGIN(Object_08828A1C_value, 0x18)
    GT_MEMBER(Ptr<Object_0885D248>, handle, 0x14);
};

GT_STRUCT(Object_08828ABC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08828ABC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08828ABC_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08828ABC_object, 0x18)
    GT_MEMBER(Ptr<Object_0885BBB0>, store, 0x14);
};

GT_STRUCT(Object_08828BA4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08828BA4_3, 0x4)
    GT_MEMBER(Ptr<Object_08828BA4_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08828BA4_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08828BA4_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08828BA4_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08828BA4_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08828BA4_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08828C8C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08828C8C_3, 0x4)
    GT_MEMBER(Ptr<Object_08828C8C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08828C8C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08828C8C_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08828C8C_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08828C8C_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08828C8C_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08829314, 0x1c) {
    GT_STRUCT_BEGIN(Object_08829314, 0x1c)
    GT_MEMBER(Ptr<Object_08829314_18>, f18, 0x18);
};

GT_STRUCT(Object_08829314_18, 0x0) {
    GT_STRUCT_BEGIN(Object_08829314_18, 0x0)
};

GT_STRUCT(Object_088294C8, 0x1c) {
    GT_STRUCT_BEGIN(Object_088294C8, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088294D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088294D8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08829538_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08829538_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08829690_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08829690_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08829A78_race, 0x14) {
    GT_STRUCT_BEGIN(Object_08829A78_race, 0x14)
    GT_MEMBER(Object_08861CB0_1, race_parameter, 0xc);
};

GT_STRUCT(Object_08829CC4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08829CC4_3, 0x8)
    GT_MEMBER(Object_0880B184_2, widget, 0x4);
};

GT_STRUCT(Object_08829EB0_result, 0x5b0) {
    GT_STRUCT_BEGIN(Object_08829EB0_result, 0x5b0)
    GT_MEMBER(Ptr<Object_08829EB0_result_5AC>, f5AC, 0x5ac);
};

GT_STRUCT(Object_08829EB0_result_5AC, 0x5be) {
    GT_STRUCT_BEGIN(Object_08829EB0_result_5AC, 0x5be)
    GT_MEMBER(u8, f5BD, 0x5bd);
};

GT_STRUCT(Object_08829F60_result, 0x5ab) {
    GT_STRUCT_BEGIN(Object_08829F60_result, 0x5ab)
    GT_MEMBER(u8, f5AA, 0x5aa);
};

GT_STRUCT(Object_08829FB8_result, 0x5b0) {
    GT_STRUCT_BEGIN(Object_08829FB8_result, 0x5b0)
    GT_MEMBER(u8, f5AA, 0x5aa);
    GT_MEMBER(Ptr<Object_08829FB8_result_5AC>, f5AC, 0x5ac);
};

GT_STRUCT(Object_08829FB8_result_5AC, 0x5c1) {
    GT_STRUCT_BEGIN(Object_08829FB8_result_5AC, 0x5c1)
    GT_MEMBER(u8, f5C0, 0x5c0);
};

GT_STRUCT(Object_0882A278_result, 0x1fd0) {
    GT_STRUCT_BEGIN(Object_0882A278_result, 0x1fd0)
    GT_MEMBER(u8, f1FCF, 0x1fcf);
};

GT_STRUCT(Object_0882A588_result, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0882A588_result, 0x5b0)
    GT_MEMBER(Ptr<Object_0882A588_result_5AC>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0882A588_result_5AC, 0x5c1) {
    GT_STRUCT_BEGIN(Object_0882A588_result_5AC, 0x5c1)
    GT_MEMBER(u8, f5C0, 0x5c0);
};

GT_STRUCT(Object_0882A954_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882A954_3, 0x8)
    GT_MEMBER(Ptr<Object_0882A954_target>, target, 0x0);
    GT_MEMBER(Ptr<Object_0882A954_first>, f4, 0x4);
};

GT_STRUCT(Object_0882A954_first, 0x4) {
    GT_STRUCT_BEGIN(Object_0882A954_first, 0x4)
    GT_MEMBER(Ptr<Object_0882A954_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882A954_first_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882A954_first_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882A954_target, 0x4) {
    GT_STRUCT_BEGIN(Object_0882A954_target, 0x4)
    GT_MEMBER(Ptr<Object_0882A954_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882A954_target_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882A954_target_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882AA38_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882AA38_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0882AB54_3, 0x0) {
    GT_STRUCT_BEGIN(Object_0882AB54_3, 0x0)
};

GT_STRUCT(Object_0882AF64_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882AF64_3, 0x4)
    GT_MEMBER(Ptr<Object_0882AF64_object>, f0, 0x0);
};

GT_STRUCT(Object_0882AF64_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0882AF64_object, 0x4)
    GT_MEMBER(Ptr<Object_0882AF64_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882AF64_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882AF64_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882AFB4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882AFB4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0882B3C0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882B3C0_3, 0x4)
    GT_MEMBER(u32, session_end_second, 0x0);
};

GT_STRUCT(Object_0882B50C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882B50C_3, 0x4)
    GT_MEMBER(u32, input_limit_second, 0x0);
};

GT_STRUCT(Object_0882B5AC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882B5AC_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, target, 0x4);
};

GT_STRUCT(Object_0882B698_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882B698_3, 0x4)
    GT_MEMBER(Ptr<Object_0882B698_target>, target, 0x0);
};

GT_STRUCT(Object_0882B698_target, 0x4) {
    GT_STRUCT_BEGIN(Object_0882B698_target, 0x4)
    GT_MEMBER(Ptr<Object_0882B698_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882B698_target_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882B698_target_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882B9C4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882B9C4_3, 0x8)
    GT_MEMBER(u32, entry, 0x0);
    GT_MEMBER(u32, slot_object, 0x4);
};

GT_STRUCT(Object_0882BAD4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882BAD4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0882BC68_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882BC68_3, 0x4)
    GT_MEMBER(Ptr<Object_0882BC68_object>, f0, 0x0);
};

GT_STRUCT(Object_0882BC68_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0882BC68_object, 0x4)
    GT_MEMBER(Ptr<Object_0882BC68_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882BC68_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882BC68_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882BC68_target, 0x63c) {
    GT_STRUCT_BEGIN(Object_0882BC68_target, 0x63c)
    GT_MEMBER(u32, scene_quality_bits, 0x638);
};

GT_STRUCT(Object_0882BD10_owner, 0x63c) {
    GT_STRUCT_BEGIN(Object_0882BD10_owner, 0x63c)
    GT_MEMBER(u32, scene_quality_bits, 0x638);
};

GT_STRUCT(Object_0882BDB8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882BDB8_3, 0x4)
    GT_MEMBER(Ptr<Object_0882BDB8_object>, f0, 0x0);
};

GT_STRUCT(Object_0882BDB8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0882BDB8_object, 0x4)
    GT_MEMBER(Ptr<Object_0882BDB8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882BDB8_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882BDB8_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882BDB8_target, 0x63c) {
    GT_STRUCT_BEGIN(Object_0882BDB8_target, 0x63c)
    GT_MEMBER(u32, scene_quality_bits, 0x638);
};

GT_STRUCT(Object_0882BFA0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882BFA0_3, 0x8)
    GT_MEMBER(u32, entry, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0882C07C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0882C07C_3, 0x8)
    GT_MEMBER(Ptr<Object_0882C07C_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0882C07C_object2>, object2, 0x4);
};

GT_STRUCT(Object_0882C07C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0882C07C_object, 0x4)
    GT_MEMBER(Ptr<Object_0882C07C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882C07C_object2, 0x4) {
    GT_STRUCT_BEGIN(Object_0882C07C_object2, 0x4)
    GT_MEMBER(Ptr<Object_0882C07C_object2_0>, method_table, 0x0);
};

GT_STRUCT(Object_0882C07C_object2_0, 0x34) {
    GT_STRUCT_BEGIN(Object_0882C07C_object2_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0882C07C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882C07C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882C234_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_0882C234_holder, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0882C234_holder_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_0882C234_holder_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0882C234_holder>, holder, 0x4);
};

GT_STRUCT(Object_0882D3E4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882D3E4_3, 0x4)
    GT_MEMBER(Ptr<Object_0882D3E4_object>, f0, 0x0);
};

GT_STRUCT(Object_0882D3E4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0882D3E4_object, 0x4)
    GT_MEMBER(Ptr<Object_0882D3E4_table>, f0, 0x0);
};

GT_STRUCT(Object_0882D3E4_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0882D3E4_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_0882E548_target, 0x5bf) {
    GT_STRUCT_BEGIN(Object_0882E548_target, 0x5bf)
    GT_MEMBER(u8, data_sync_start, 0x5be);
};

GT_STRUCT(Object_0882EE14_body, 0x18) {
    GT_STRUCT_BEGIN(Object_0882EE14_body, 0x18)
    GT_MEMBER(u32, camera_subject_positions, 0x14);
};

GT_STRUCT(Object_0882F04C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882F04C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0882F7A0_3, 0x10) {
    GT_STRUCT_BEGIN(Object_0882F7A0_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0882F7A0_member>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0882F7A0_member_v2>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0882F7A0_member_v3>, fC, 0xc);
};

GT_STRUCT(Object_0882F7A0_member, 0x4) {
    GT_STRUCT_BEGIN(Object_0882F7A0_member, 0x4)
    GT_MEMBER(Ptr<Object_0882F7A0_member_0>, f0, 0x0);
};

GT_STRUCT(Object_0882F7A0_member_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882F7A0_member_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882F7A0_member_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0882F7A0_member_v2, 0x4)
    GT_MEMBER(Ptr<Object_0882F7A0_member_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_0882F7A0_member_v2_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882F7A0_member_v2_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882F7A0_member_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882F7A0_member_v3, 0x4)
    GT_MEMBER(Ptr<Object_0882F7A0_member_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_0882F7A0_member_v3_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0882F7A0_member_v3_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0882FA68_target, 0x5bb) {
    GT_STRUCT_BEGIN(Object_0882FA68_target, 0x5bb)
    GT_MEMBER(u8, loop_session_mode, 0x5ba);
};

GT_STRUCT(Object_0882FB48_record, 0x5bb) {
    GT_STRUCT_BEGIN(Object_0882FB48_record, 0x5bb)
    GT_MEMBER(u8, loop_session_mode, 0x5ba);
};

GT_STRUCT(Object_0882FBDC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882FBDC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0882FEB0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0882FEB0_3, 0x4)
    GT_MEMBER(u32, entry, 0x0);
};

GT_STRUCT(mOrganizer, 0x20) {
    GT_STRUCT_BEGIN(mOrganizer, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_0885DD70>, f14, 0x14);
    GT_MEMBER(Object_0882C234_holder_slot, holder_slot, 0x18);
};

GT_STRUCT(mRaceOperator, 0x18) {
    GT_STRUCT_BEGIN(mRaceOperator, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_0885C3C8>, f14, 0x14);
};

}  // namespace gt::game
