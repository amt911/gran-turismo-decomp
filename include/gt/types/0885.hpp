// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08850080_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08850080_buffer, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08850080_from, 0x10) {
    GT_STRUCT_BEGIN(Object_08850080_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08850080_object, 0x1f8) {
    GT_STRUCT_BEGIN(Object_08850080_object, 0x1f8)
    GT_MEMBER(Object_08850080_from, racing_modify_settings, 0x1e8);
};

GT_STRUCT(Object_0885017C_block, 0x10) {
    GT_STRUCT_BEGIN(Object_0885017C_block, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0885017C_second, 0x258) {
    GT_STRUCT_BEGIN(Object_0885017C_second, 0x258)
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(u32, f24C, 0x24c);
    GT_MEMBER(u32, f250, 0x250);
    GT_MEMBER(u32, f254, 0x254);
};

GT_STRUCT(Object_08850370_data, 0x0) {
    GT_STRUCT_BEGIN(Object_08850370_data, 0x0)
};

GT_STRUCT(Object_0885046C_address, 0x18) {
    GT_STRUCT_BEGIN(Object_0885046C_address, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0885046C_block, 0x18) {
    GT_STRUCT_BEGIN(Object_0885046C_block, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0885046C_data, 0x318) {
    GT_STRUCT_BEGIN(Object_0885046C_data, 0x318)
    GT_MEMBER(Object_0885046C_address, wing_settings, 0x300);
};

GT_STRUCT(Object_08850574_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08850574_3, 0x4)
    GT_MEMBER(u32, slot, 0x0);
};

GT_STRUCT(Object_08850750_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08850750_3, 0x4)
    GT_MEMBER(u32, setting_data, 0x0);
};

GT_STRUCT(Object_08850854_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08850854_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08850958_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08850958_3, 0x8)
    GT_MEMBER(Ptr<Object_08850958_object>, f0, 0x0);
    GT_MEMBER(Object_0881E0AC_3, array, 0x4);
};

GT_STRUCT(Object_08850958_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08850958_object, 0x4)
    GT_MEMBER(Ptr<Object_08850958_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08850958_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08850958_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08850B84_buffer_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08850B84_buffer_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08850B84_buffer, 0xc) {
    GT_STRUCT_BEGIN(Object_08850B84_buffer, 0xc)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_08850B84_buffer_4[1], f4, 0x4);
};

GT_STRUCT(Object_08850C74_buffer_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08850C74_buffer_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08850C74_buffer, 0xc) {
    GT_STRUCT_BEGIN(Object_08850C74_buffer, 0xc)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_08850C74_buffer_4[1], entries, 0x4);
};

GT_STRUCT(Object_08850C74_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08850C74_object, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08851420_array, 0x18) {
    GT_STRUCT_BEGIN(Object_08851420_array, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08851420_array_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08851420_array_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08851420_array_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_08851420_array_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08851420_array_v4, 0x18) {
    GT_STRUCT_BEGIN(Object_08851420_array_v4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08851968_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08851968_3, 0x4)
    GT_MEMBER(Ptr<Object_08851968_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08851968_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08851968_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08851968_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08851968_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08851968_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08851A6C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08851A6C_3, 0x4)
    GT_MEMBER(u32, rear_ride_height, 0x0);
};

GT_STRUCT(Object_08851A6C_object, 0x138) {
    GT_STRUCT_BEGIN(Object_08851A6C_object, 0x138)
    GT_MEMBER(u16, f136, 0x136);
};

GT_STRUCT(Object_08851A6C_object_v2, 0x138) {
    GT_STRUCT_BEGIN(Object_08851A6C_object_v2, 0x138)
    GT_MEMBER(u16, f136, 0x136);
};

GT_STRUCT(Object_08851B70_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08851B70_3, 0x4)
    GT_MEMBER(u32, front_spring_rate, 0x0);
};

GT_STRUCT(Object_08851B70_object, 0x13b) {
    GT_STRUCT_BEGIN(Object_08851B70_object, 0x13b)
    GT_MEMBER(u8, f13A, 0x13a);
};

GT_STRUCT(Object_08851B70_object_v2, 0x13b) {
    GT_STRUCT_BEGIN(Object_08851B70_object_v2, 0x13b)
    GT_MEMBER(u8, f13A, 0x13a);
};

GT_STRUCT(Object_08851C74_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08851C74_3, 0x4)
    GT_MEMBER(u32, rear_spring_rate, 0x0);
};

GT_STRUCT(Object_08851C74_object, 0x13c) {
    GT_STRUCT_BEGIN(Object_08851C74_object, 0x13c)
    GT_MEMBER(u8, f13B, 0x13b);
};

GT_STRUCT(Object_08851C74_object_v2, 0x13c) {
    GT_STRUCT_BEGIN(Object_08851C74_object_v2, 0x13c)
    GT_MEMBER(u8, f13B, 0x13b);
};

GT_STRUCT(Object_08851D78_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08851D78_3, 0x4)
    GT_MEMBER(Ptr<Object_08851D78_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08851D78_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08851D78_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08851D78_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08851D78_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08851D78_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08851E7C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08851E7C_3, 0x4)
    GT_MEMBER(Ptr<Object_08851E7C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08851E7C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08851E7C_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08851E7C_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08851E7C_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08851E7C_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08851F80_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08851F80_3, 0x4)
    GT_MEMBER(u32, front_damper_f1r, 0x0);
};

GT_STRUCT(Object_08851F80_object, 0x141) {
    GT_STRUCT_BEGIN(Object_08851F80_object, 0x141)
    GT_MEMBER(u8, f140, 0x140);
};

GT_STRUCT(Object_08851F80_object_v2, 0x141) {
    GT_STRUCT_BEGIN(Object_08851F80_object_v2, 0x141)
    GT_MEMBER(u8, f140, 0x140);
};

GT_STRUCT(Object_08852084_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852084_3, 0x4)
    GT_MEMBER(Ptr<Object_08852084_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08852084_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08852084_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08852084_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08852084_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08852084_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0885228C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0885228C_3, 0x4)
    GT_MEMBER(u32, rear_damper_f2b, 0x0);
};

GT_STRUCT(Object_0885228C_object, 0x144) {
    GT_STRUCT_BEGIN(Object_0885228C_object, 0x144)
    GT_MEMBER(u8, f143, 0x143);
};

GT_STRUCT(Object_0885228C_object_v2, 0x144) {
    GT_STRUCT_BEGIN(Object_0885228C_object_v2, 0x144)
    GT_MEMBER(u8, f143, 0x143);
};

GT_STRUCT(Object_08852390_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852390_3, 0x4)
    GT_MEMBER(u32, rear_damper_f1r, 0x0);
};

GT_STRUCT(Object_08852390_object, 0x145) {
    GT_STRUCT_BEGIN(Object_08852390_object, 0x145)
    GT_MEMBER(u8, f144, 0x144);
};

GT_STRUCT(Object_08852390_object_v2, 0x145) {
    GT_STRUCT_BEGIN(Object_08852390_object_v2, 0x145)
    GT_MEMBER(u8, f144, 0x144);
};

GT_STRUCT(Object_08852494_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852494_3, 0x4)
    GT_MEMBER(u32, rear_damper_f2r, 0x0);
};

GT_STRUCT(Object_08852494_object, 0x146) {
    GT_STRUCT_BEGIN(Object_08852494_object, 0x146)
    GT_MEMBER(u8, f145, 0x145);
};

GT_STRUCT(Object_08852494_object_v2, 0x146) {
    GT_STRUCT_BEGIN(Object_08852494_object_v2, 0x146)
    GT_MEMBER(u8, f145, 0x145);
};

GT_STRUCT(Object_08852598_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852598_3, 0x4)
    GT_MEMBER(Ptr<Object_08852598_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08852598_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08852598_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0885269C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0885269C_3, 0x4)
    GT_MEMBER(Ptr<Object_0885269C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0885269C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885269C_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088527A0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088527A0_3, 0x4)
    GT_MEMBER(u32, front_camber, 0x0);
};

GT_STRUCT(Object_088527A0_object, 0x132) {
    GT_STRUCT_BEGIN(Object_088527A0_object, 0x132)
    GT_MEMBER(u8, f131, 0x131);
};

GT_STRUCT(Object_088527A0_object_v2, 0x132) {
    GT_STRUCT_BEGIN(Object_088527A0_object_v2, 0x132)
    GT_MEMBER(u8, f131, 0x131);
};

GT_STRUCT(Object_088528A4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088528A4_3, 0x4)
    GT_MEMBER(u32, rear_camber, 0x0);
};

GT_STRUCT(Object_088528A4_object, 0x133) {
    GT_STRUCT_BEGIN(Object_088528A4_object, 0x133)
    GT_MEMBER(u8, f132, 0x132);
};

GT_STRUCT(Object_088528A4_object_v2, 0x133) {
    GT_STRUCT_BEGIN(Object_088528A4_object_v2, 0x133)
    GT_MEMBER(u8, f132, 0x132);
};

GT_STRUCT(Object_088529A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088529A8_3, 0x4)
    GT_MEMBER(u32, param_4wd, 0x0);
};

GT_STRUCT(Object_088529A8_object, 0x127) {
    GT_STRUCT_BEGIN(Object_088529A8_object, 0x127)
    GT_MEMBER(u8, f126, 0x126);
};

GT_STRUCT(Object_088529A8_object_v2, 0x127) {
    GT_STRUCT_BEGIN(Object_088529A8_object_v2, 0x127)
    GT_MEMBER(u8, f126, 0x126);
};

GT_STRUCT(Object_08852AAC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852AAC_3, 0x4)
    GT_MEMBER(Ptr<Object_08852AAC_subject>, subject, 0x0);
};

GT_STRUCT(Object_08852AAC_object, 0x128) {
    GT_STRUCT_BEGIN(Object_08852AAC_object, 0x128)
    GT_MEMBER(u8, f127, 0x127);
};

GT_STRUCT(Object_08852AAC_object_v2, 0x128) {
    GT_STRUCT_BEGIN(Object_08852AAC_object_v2, 0x128)
    GT_MEMBER(u8, f127, 0x127);
};

GT_STRUCT(Object_08852AAC_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_08852AAC_subject, 0x4)
    GT_MEMBER(Ptr<Object_08852AAC_subject_0>, method_table, 0x0);
};

GT_STRUCT(Object_08852AAC_subject_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08852AAC_subject_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08852BB0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852BB0_3, 0x4)
    GT_MEMBER(Ptr<Object_08852BB0_subject>, subject, 0x0);
};

GT_STRUCT(Object_08852BB0_object, 0x129) {
    GT_STRUCT_BEGIN(Object_08852BB0_object, 0x129)
    GT_MEMBER(u8, f128, 0x128);
};

GT_STRUCT(Object_08852BB0_object_v2, 0x129) {
    GT_STRUCT_BEGIN(Object_08852BB0_object_v2, 0x129)
    GT_MEMBER(u8, f128, 0x128);
};

GT_STRUCT(Object_08852BB0_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_08852BB0_subject, 0x4)
    GT_MEMBER(Ptr<Object_08852BB0_subject_0>, method_table, 0x0);
};

GT_STRUCT(Object_08852BB0_subject_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08852BB0_subject_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08852CB4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852CB4_3, 0x4)
    GT_MEMBER(Ptr<Object_08852CB4_subject>, subject, 0x0);
};

GT_STRUCT(Object_08852CB4_object, 0x12a) {
    GT_STRUCT_BEGIN(Object_08852CB4_object, 0x12a)
    GT_MEMBER(u8, f129, 0x129);
};

GT_STRUCT(Object_08852CB4_object_v2, 0x12a) {
    GT_STRUCT_BEGIN(Object_08852CB4_object_v2, 0x12a)
    GT_MEMBER(u8, f129, 0x129);
};

GT_STRUCT(Object_08852CB4_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_08852CB4_subject, 0x4)
    GT_MEMBER(Ptr<Object_08852CB4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08852CB4_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08852CB4_table, 0x40)
    GT_MEMBER(u32, target, 0x3c);
};

GT_STRUCT(Object_08852EBC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852EBC_3, 0x4)
    GT_MEMBER(Ptr<Object_08852EBC_subject>, subject, 0x0);
};

GT_STRUCT(Object_08852EBC_object, 0x10a) {
    GT_STRUCT_BEGIN(Object_08852EBC_object, 0x10a)
    GT_MEMBER(u16, f108, 0x108);
};

GT_STRUCT(Object_08852EBC_object_v2, 0x10a) {
    GT_STRUCT_BEGIN(Object_08852EBC_object_v2, 0x10a)
    GT_MEMBER(u16, f108, 0x108);
};

GT_STRUCT(Object_08852EBC_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_08852EBC_subject, 0x4)
    GT_MEMBER(Ptr<Object_08852EBC_subject_0>, method_table, 0x0);
};

GT_STRUCT(Object_08852EBC_subject_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08852EBC_subject_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08852FC0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08852FC0_3, 0x4)
    GT_MEMBER(u32, gear_1st, 0x0);
};

GT_STRUCT(Object_08852FC0_block, 0x10c) {
    GT_STRUCT_BEGIN(Object_08852FC0_block, 0x10c)
    GT_MEMBER(u16, gear_1st, 0x10a);
};

GT_STRUCT(Object_08852FC0_given_v2, 0x10c) {
    GT_STRUCT_BEGIN(Object_08852FC0_given_v2, 0x10c)
    GT_MEMBER(u16, f10A, 0x10a);
};

GT_STRUCT(Object_088530C4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088530C4_3, 0x4)
    GT_MEMBER(Ptr<Object_088530C4_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088530C4_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088530C4_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088530C4_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088530C4_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088530C4_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088534D4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088534D4_3, 0x4)
    GT_MEMBER(Ptr<Object_088534D4_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088534D4_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088534D4_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088534D4_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088534D4_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088534D4_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088535D8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088535D8_3, 0x4)
    GT_MEMBER(Ptr<Object_088535D8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088535D8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088535D8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088535D8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088535D8_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088535D8_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088536DC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088536DC_3, 0x4)
    GT_MEMBER(u32, gear_8th, 0x0);
};

GT_STRUCT(Object_088536DC_storage, 0x11a) {
    GT_STRUCT_BEGIN(Object_088536DC_storage, 0x11a)
    GT_MEMBER(u16, f118, 0x118);
};

GT_STRUCT(Object_088536DC_storage_v2, 0x11a) {
    GT_STRUCT_BEGIN(Object_088536DC_storage_v2, 0x11a)
    GT_MEMBER(u16, f118, 0x118);
};

GT_STRUCT(Object_088537E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088537E0_3, 0x4)
    GT_MEMBER(Ptr<Object_088537E0_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088537E0_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088537E0_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088537E0_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088537E0_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088537E0_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088538E4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088538E4_3, 0x4)
    GT_MEMBER(u32, gear_10th, 0x0);
};

GT_STRUCT(Object_088538E4_storage, 0x11e) {
    GT_STRUCT_BEGIN(Object_088538E4_storage, 0x11e)
    GT_MEMBER(u16, f11C, 0x11c);
};

GT_STRUCT(Object_088538E4_storage_v2, 0x11e) {
    GT_STRUCT_BEGIN(Object_088538E4_storage_v2, 0x11e)
    GT_MEMBER(u16, f11C, 0x11c);
};

GT_STRUCT(Object_08853AEC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08853AEC_3, 0x4)
    GT_MEMBER(Ptr<Object_08853AEC_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08853AEC_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08853AEC_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08853AEC_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08853AEC_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08853AEC_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08853DF8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08853DF8_3, 0x4)
    GT_MEMBER(u32, rear_brake_balance_level, 0x0);
};

GT_STRUCT(Object_08853DF8_block, 0x163) {
    GT_STRUCT_BEGIN(Object_08853DF8_block, 0x163)
    GT_MEMBER(u8, f162, 0x162);
};

GT_STRUCT(Object_08853DF8_block_v2, 0x163) {
    GT_STRUCT_BEGIN(Object_08853DF8_block_v2, 0x163)
    GT_MEMBER(u8, f162, 0x162);
};

GT_STRUCT(Object_08853EFC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08853EFC_3, 0x4)
    GT_MEMBER(u32, abs_cornering_level, 0x0);
};

GT_STRUCT(Object_08853EFC_block, 0x164) {
    GT_STRUCT_BEGIN(Object_08853EFC_block, 0x164)
    GT_MEMBER(u8, f163, 0x163);
};

GT_STRUCT(Object_08853EFC_block_v2, 0x164) {
    GT_STRUCT_BEGIN(Object_08853EFC_block_v2, 0x164)
    GT_MEMBER(u8, f163, 0x163);
};

GT_STRUCT(Object_08854000, 0x4) {
    GT_STRUCT_BEGIN(Object_08854000, 0x4)
    GT_MEMBER(Ptr<Object_0881B068>, owner, 0x0);
};

GT_STRUCT(Object_08854000_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08854000_1, 0xc)
    GT_MEMBER(u32, type, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088541F0, 0x4) {
    GT_STRUCT_BEGIN(Object_088541F0, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, owner, 0x0);
};

GT_STRUCT(Object_088546F0, 0x18) {
    GT_STRUCT_BEGIN(Object_088546F0, 0x18)
    GT_MEMBER(Ptr<Object_088A6F74>, f14, 0x14);
};

GT_STRUCT(Object_08854718_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08854718_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08854CAC, 0x70) {
    GT_STRUCT_BEGIN(Object_08854CAC, 0x70)
    GT_MEMBER(Ptr<Object_0887C5AC_vtable>, method_table, 0x0);
    GT_MEMBER(Object_0886B5A4, f4, 0x4);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u32[8], f24, 0x24);
    GT_MEMBER(u8, name, 0x44);
    GT_MEMBER(u8, f63, 0x63);
    GT_MEMBER(Object_0887C4B4, f64, 0x64);
};

GT_STRUCT(Object_088554D8_3, 0xc) {
    GT_STRUCT_BEGIN(Object_088554D8_3, 0xc)
    GT_MEMBER(Ptr<Object_088554D8_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088554D8_object_v2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088554D8_object_v3>, f8, 0x8);
};

GT_STRUCT(Object_088554D8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088554D8_object, 0x4)
    GT_MEMBER(Ptr<Object_088554D8_table>, f0, 0x0);
};

GT_STRUCT(Object_088554D8_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_088554D8_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_088554D8_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_088554D8_object_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_088554D8_object_v3, 0x4)
    GT_MEMBER(Ptr<Object_088554D8_table_v3>, f0, 0x0);
};

GT_STRUCT(Object_088554D8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088554D8_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_088554D8_table_v2, 0x40) {
    GT_STRUCT_BEGIN(Object_088554D8_table_v2, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088554D8_table_v3, 0x40) {
    GT_STRUCT_BEGIN(Object_088554D8_table_v3, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08855990_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08855990_3, 0x8)
    GT_MEMBER(u32, car_code, 0x0);
    GT_MEMBER(Ptr<Object_08858090_object>, f4, 0x4);
};

GT_STRUCT(Object_08855C68_elements, 0x0) {
    GT_STRUCT_BEGIN(Object_08855C68_elements, 0x0)
};

GT_STRUCT(Object_088560B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088560B8_3, 0x4)
    GT_MEMBER(Ptr<Object_088560B8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088560B8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088560B8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088560B8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088560B8_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088560B8_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088561B0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088561B0_3, 0x4)
    GT_MEMBER(Ptr<Object_088561B0_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088561B0_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088561B0_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088561B0_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088561B0_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088561B0_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088562A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088562A8_3, 0x4)
    GT_MEMBER(Ptr<Object_088562A8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088562A8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088562A8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088562A8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088562A8_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088562A8_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088563A0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088563A0_3, 0x4)
    GT_MEMBER(Ptr<Object_088563A0_object>, f0, 0x0);
};

GT_STRUCT(Object_088563A0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088563A0_object, 0x4)
    GT_MEMBER(Ptr<Object_088563A0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088563A0_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088563A0_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088565D8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088565D8_3, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_088567F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088567F4_3, 0x4)
    GT_MEMBER(u32, option, 0x0);
};

GT_STRUCT(Object_08856AD8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08856AD8_3, 0x4)
    GT_MEMBER(Ptr<Object_08856AD8_object>, f0, 0x0);
};

GT_STRUCT(Object_08856AD8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08856AD8_object, 0x4)
    GT_MEMBER(Ptr<Object_08856AD8_table>, method_table, 0x0);
};

GT_STRUCT(Object_08856AD8_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08856AD8_table, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_088571F8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088571F8_3, 0x4)
    GT_MEMBER(Ptr<Object_088571F8_held>, held_object, 0x0);
};

GT_STRUCT(Object_088571F8_held, 0x4) {
    GT_STRUCT_BEGIN(Object_088571F8_held, 0x4)
    GT_MEMBER(Ptr<Object_088571F8_held_0>, method_table, 0x0);
};

GT_STRUCT(Object_088571F8_held_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088571F8_held_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088572F8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088572F8_3, 0x4)
    GT_MEMBER(Ptr<Object_088572F8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088572F8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088572F8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088572F8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088572F8_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088572F8_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088573F8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088573F8_3, 0x4)
    GT_MEMBER(Ptr<Object_088573F8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_088573F8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_088573F8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_088573F8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_088573F8_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088573F8_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08857FC4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08857FC4, 0x1c)
    GT_MEMBER(Ptr<Object_0881AFA0_1>, current, 0x14);
    GT_MEMBER(Ptr<Object_08B859C4_1>, helper, 0x18);
};

GT_STRUCT(Object_08858090_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08858090_object, 0x4)
    GT_MEMBER(Ptr<Object_08858090_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08858090_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08858090_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08858090_source, 0x20) {
    GT_STRUCT_BEGIN(Object_08858090_source, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08858090_source_v2, 0x22) {
    GT_STRUCT_BEGIN(Object_08858090_source_v2, 0x22)
    GT_MEMBER(u16, f20, 0x20);
};

GT_STRUCT(Object_08858298_block, 0x24) {
    GT_STRUCT_BEGIN(Object_08858298_block, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08858298_block_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_08858298_block_v2, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08858298_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08858298_target, 0x4)
    GT_MEMBER(Ptr<Object_08858298_target_0>, f0, 0x0);
};

GT_STRUCT(Object_08858298_target_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08858298_target_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08858298_target_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08858298_target_v2, 0x4)
    GT_MEMBER(Ptr<Object_08858298_target_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08858298_target_v2_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08858298_target_v2_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_088584A0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088584A0_object, 0x4)
    GT_MEMBER(Ptr<Object_088584A0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088584A0_object_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_088584A0_object_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_088584A0_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_088584A0_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_088584A0_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_088584A0_object_v2_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_088584A0_object_v2_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_088584A0_other, 0x4) {
    GT_STRUCT_BEGIN(Object_088584A0_other, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088584A0_value, 0x4) {
    GT_STRUCT_BEGIN(Object_088584A0_value, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08858784_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08858784_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08858C90_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08858C90_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08858E20, 0x4) {
    GT_STRUCT_BEGIN(Object_08858E20, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_0885A6BC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885A6BC, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, owned_object, 0x0);
};

GT_STRUCT(Object_0885A6BC_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_0885A6BC_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885AEF0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885AEF0, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, owned_object, 0x0);
};

GT_STRUCT(Object_0885AEF0_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_0885AEF0_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885B97C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885B97C, 0x4)
    GT_MEMBER(Ptr<Object_0885B97C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885B97C_0, 0x8c) {
    GT_STRUCT_BEGIN(Object_0885B97C_0, 0x8c)
    GT_MEMBER(Ptr<Object_0885D3A0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08861CB0_1>, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_0885BB9C, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BB9C, 0x8)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, organizer, 0x4);
};

GT_STRUCT(Object_0885BBB0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BBB0, 0x4)
    GT_MEMBER(Ptr<Object_0885BBB0_result>, f0, 0x0);
};

GT_STRUCT(Object_0885BBB0_result, 0x10) {
    GT_STRUCT_BEGIN(Object_0885BBB0_result, 0x10)
    GT_MEMBER(u32, window_max, 0xc);
};

GT_STRUCT(Object_0885BBC8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BBC8, 0x4)
    GT_MEMBER(Ptr<Object_0885BBC8_result>, holder, 0x0);
};

GT_STRUCT(Object_0885BBC8_result, 0x30) {
    GT_STRUCT_BEGIN(Object_0885BBC8_result, 0x30)
    GT_MEMBER(u32, id_low, 0x28);
    GT_MEMBER(u32, id_high, 0x2c);
};

GT_STRUCT(Object_0885BBD8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BBD8, 0x4)
    GT_MEMBER(Ptr<Object_0885BBD8_data>, f0, 0x0);
};

GT_STRUCT(Object_0885BBD8_data, 0x30) {
    GT_STRUCT_BEGIN(Object_0885BBD8_data, 0x30)
    GT_MEMBER(u32, id_low, 0x28);
    GT_MEMBER(u32, id_high, 0x2c);
};

GT_STRUCT(Object_0885BBE8, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BBE8, 0x8)
    GT_MEMBER(Ptr<Object_0885E414>, f4, 0x4);
};

GT_STRUCT(Object_0885BBF0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BBF0, 0x4)
    GT_MEMBER(Ptr<Object_0885BBF0_0>, target_slots, 0x0);
};

GT_STRUCT(Object_0885BBF0_0, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BBF0_0, 0x8)
    GT_MEMBER(s32, f4, 0x4);
};

GT_STRUCT(Object_0885BC90, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BC90, 0x4)
    GT_MEMBER(Ptr<Object_0885BC90_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BC90_0, 0x19) {
    GT_STRUCT_BEGIN(Object_0885BC90_0, 0x19)
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_0885BC9C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BC9C, 0x4)
    GT_MEMBER(u32, with_ghost, 0x0);
};

GT_STRUCT(Object_0885BCA8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BCA8, 0x4)
    GT_MEMBER(Ptr<Object_0885BCA8_0>, entries, 0x0);
};

GT_STRUCT(Object_0885BCA8_0_38, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BCA8_0_38, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885BCA8_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0885BCA8_0, 0x40)
    GT_MEMBER(Object_0885BCA8_0_38[1], f38, 0x38);
};

GT_STRUCT(Object_0885BCC0, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BCC0, 0x8)
    GT_MEMBER(Ptr<Object_0885BCC0_base>, base, 0x0);
    GT_MEMBER(Ptr<Object_0885EBC4>, f4, 0x4);
};

GT_STRUCT(Object_0885BCC0_base_38, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BCC0_base_38, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885BCC0_base, 0x40) {
    GT_STRUCT_BEGIN(Object_0885BCC0_base, 0x40)
    GT_MEMBER(u32, count, 0x30);
    GT_MEMBER(u32, current, 0x34);
    GT_MEMBER(Object_0885BCC0_base_38[1], f38, 0x38);
};

GT_STRUCT(Object_0885BD24, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BD24, 0x4)
    GT_MEMBER(Ptr<Object_0885BD24_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BD24_0, 0x38) {
    GT_STRUCT_BEGIN(Object_0885BD24_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0885BD30, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BD30, 0x4)
    GT_MEMBER(Ptr<Object_0885BD30_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BD30_0, 0x34) {
    GT_STRUCT_BEGIN(Object_0885BD30_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0885BD3C, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BD3C, 0x8)
    GT_MEMBER(Ptr<Object_0885BD3C_data>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0885E430>, organizer, 0x4);
};

GT_STRUCT(Object_0885BD3C_data, 0x8c) {
    GT_STRUCT_BEGIN(Object_0885BD3C_data, 0x8c)
    GT_MEMBER(u8, has_extra, 0x19);
    GT_MEMBER(Ptr<Object_0885BE70_1>, race_parameter, 0x7c);
    GT_MEMBER(u32, game_condition, 0x80);
    GT_MEMBER(u32, gadget_condition, 0x84);
    GT_MEMBER(u32, extra, 0x88);
};

GT_STRUCT(Object_0885BDA8, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BDA8, 0x8)
    GT_MEMBER(Ptr<Object_0885BDA8_vtable>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088619A8>, organizer, 0x4);
};

GT_STRUCT(Object_0885BDA8_vtable, 0x8c) {
    GT_STRUCT_BEGIN(Object_0885BDA8_vtable, 0x8c)
    GT_MEMBER(u8, has_extra, 0x19);
    GT_MEMBER(Ptr<Object_0885BE70_1>, race_parameter, 0x7c);
    GT_MEMBER(u32, game_condition, 0x80);
    GT_MEMBER(u32, gadget_condition, 0x84);
    GT_MEMBER(Ptr<Object_08844478_1>, extra, 0x88);
};

GT_STRUCT(Object_0885BE14, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BE14, 0x4)
    GT_MEMBER(Ptr<Object_0885BE14_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BE14_0, 0x80) {
    GT_STRUCT_BEGIN(Object_0885BE14_0, 0x80)
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_0885BE34, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BE34, 0x4)
    GT_MEMBER(Ptr<Object_0885BE34_object>, f0, 0x0);
};

GT_STRUCT(Object_0885BE34_object, 0x7c) {
    GT_STRUCT_BEGIN(Object_0885BE34_object, 0x7c)
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, replay_mode, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_0885BE70, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BE70, 0x4)
    GT_MEMBER(Ptr<Object_0885BE70_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BE70_0, 0x80) {
    GT_STRUCT_BEGIN(Object_0885BE70_0, 0x80)
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_0885BE70_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BE70_1, 0x4)
    GT_MEMBER(Ptr<Object_088D4824_from_copy_words>, source, 0x0);
};

GT_STRUCT(Object_0885BE98, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BE98, 0x4)
    GT_MEMBER(Ptr<Object_0885BE98_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BE98_0, 0x84) {
    GT_STRUCT_BEGIN(Object_0885BE98_0, 0x84)
    GT_MEMBER(Ptr<Object_08894098>, f80, 0x80);
};

GT_STRUCT(Object_0885BEA4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BEA4, 0x4)
    GT_MEMBER(Ptr<Object_0885BEA4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BEA4_0, 0x84) {
    GT_STRUCT_BEGIN(Object_0885BEA4_0, 0x84)
    GT_MEMBER(Ptr<Object_08846374_1>, f80, 0x80);
};

GT_STRUCT(Object_0885BEB0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BEB0, 0x4)
    GT_MEMBER(Ptr<Object_0885BEB0_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BEB0_0, 0x84) {
    GT_STRUCT_BEGIN(Object_0885BEB0_0, 0x84)
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_0885BEBC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BEBC, 0x4)
    GT_MEMBER(Ptr<Object_0885BEBC_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BEBC_0, 0x88) {
    GT_STRUCT_BEGIN(Object_0885BEBC_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_0885BEC8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BEC8, 0x4)
    GT_MEMBER(Ptr<Object_0885BEC8_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BEC8_0, 0x88) {
    GT_STRUCT_BEGIN(Object_0885BEC8_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_0885BED4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BED4, 0x4)
    GT_MEMBER(Ptr<Object_0885BED4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885BED4_0, 0x88) {
    GT_STRUCT_BEGIN(Object_0885BED4_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_0885BEE0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885BEE0, 0x4)
    GT_MEMBER(Ptr<Object_0885BEE0_result>, f0, 0x0);
};

GT_STRUCT(Object_0885BEE0_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0885BEE0_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0885BEE0_end, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BEE0_end, 0x8)
    GT_MEMBER(u32, last_lo, 0x0);
    GT_MEMBER(u32, last_hi, 0x4);
};

GT_STRUCT(Object_0885BEE0_1, 0x88) {
    GT_STRUCT_BEGIN(Object_0885BEE0_1, 0x88)
    GT_MEMBER(Object_0885BEE0_1_0[8], f0, 0x0);
    GT_MEMBER(Object_0885BEE0_end, end, 0x80);
};

GT_STRUCT(Object_0885BEE0_result, 0x8c) {
    GT_STRUCT_BEGIN(Object_0885BEE0_result, 0x8c)
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(Ptr<Object_08844478_1>, extra, 0x88);
};

GT_STRUCT(Object_0885BF5C, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BF5C, 0x8)
    GT_MEMBER(Ptr<Object_0885CF00_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_0885E430>, f4, 0x4);
};

GT_STRUCT(Object_0885BFE0, 0x8) {
    GT_STRUCT_BEGIN(Object_0885BFE0, 0x8)
    GT_MEMBER(Ptr<Object_0885BFE0_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0885E498>, replay_menu, 0x4);
};

GT_STRUCT(Object_0885BFE0_selected, 0x1c) {
    GT_STRUCT_BEGIN(Object_0885BFE0_selected, 0x1c)
    GT_MEMBER(u32, structure_limit, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, limit, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0885BFE0_object, 0x11c) {
    GT_STRUCT_BEGIN(Object_0885BFE0_object, 0x11c)
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u32, race_parameter, 0x7c);
    GT_MEMBER(Object_0885BFE0_selected, f90, 0x90);
    GT_MEMBER(Object_0885BFE0_selected, fAC, 0xac);
    GT_MEMBER(Object_0885BFE0_selected, fC8, 0xc8);
    GT_MEMBER(Object_0885BFE0_selected, fE4, 0xe4);
    GT_MEMBER(Object_0885BFE0_selected, f100, 0x100);
};

GT_STRUCT(Object_0885C0D4, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C0D4, 0x8)
    GT_MEMBER(Ptr<Object_0885E4AC>, state, 0x4);
};

GT_STRUCT(Object_0885C0DC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C0DC, 0x4)
    GT_MEMBER(Ptr<Object_0885C0DC_0>, f0, 0x0);
};

GT_STRUCT(Object_0885C0DC_0, 0x14) {
    GT_STRUCT_BEGIN(Object_0885C0DC_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0885C0E8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C0E8, 0x4)
    GT_MEMBER(Ptr<Object_0885C0E8_table>, account_point_table, 0x0);
};

GT_STRUCT(Object_0885C0E8_record, 0x188) {
    GT_STRUCT_BEGIN(Object_0885C0E8_record, 0x188)
    GT_MEMBER(u32, account_point, 0x18);
};

GT_STRUCT(Object_0885C0E8_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C0E8_table, 0x4)
    GT_MEMBER(Ptr<Object_0885C0E8_record>, records, 0x0);
};

GT_STRUCT(Object_0885C110, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C110, 0x4)
    GT_MEMBER(Ptr<Object_0885C110_table>, account_point_table, 0x0);
};

GT_STRUCT(Object_0885C110_record, 0x188) {
    GT_STRUCT_BEGIN(Object_0885C110_record, 0x188)
    GT_MEMBER(u32, account_point, 0x18);
};

GT_STRUCT(Object_0885C110_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C110_table, 0x4)
    GT_MEMBER(Ptr<Object_0885C110_record>, records, 0x0);
};

GT_STRUCT(Object_0885C138_element, 0x40) {
    GT_STRUCT_BEGIN(Object_0885C138_element, 0x40)
    GT_MEMBER(u32, personal_id_first, 0x38);
    GT_MEMBER(u32, personal_id_second, 0x3c);
};

GT_STRUCT(Object_0885C164, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C164, 0x4)
    GT_MEMBER(Ptr<Object_0885C164_owner>, owner, 0x0);
};

GT_STRUCT(Object_0885C164_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C164_owner, 0x4)
    GT_MEMBER(Ptr<Object_0885D52C>, records, 0x0);
};

GT_STRUCT(Object_0885C1D0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C1D0, 0x4)
    GT_MEMBER(Ptr<Object_0885C1D0_holder>, holder, 0x0);
};

GT_STRUCT(Object_0885C1D0_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C1D0_holder, 0x4)
    GT_MEMBER(Ptr<Object_0885D868>, driver_parameter_table, 0x0);
};

GT_STRUCT(Object_0885C1FC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C1FC, 0x4)
    GT_MEMBER(Ptr<Object_0885C1FC_table>, driver_table, 0x0);
};

GT_STRUCT(Object_0885C1FC_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C1FC_table, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0885C250, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C250, 0x4)
    GT_MEMBER(Ptr<Object_0885C250_table>, driver_parameter_table, 0x0);
};

GT_STRUCT(Object_0885C250_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C250_table, 0x4)
    GT_MEMBER(Ptr<Object_0885D950>, records, 0x0);
};

GT_STRUCT(Object_0885C290, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C290, 0x4)
    GT_MEMBER(Ptr<Object_0885C290_owner>, owner, 0x0);
};

GT_STRUCT(Object_0885C290_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C290_owner, 0x4)
    GT_MEMBER(Ptr<Object_0885D9E4>, records, 0x0);
};

GT_STRUCT(Object_0885C2B4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C2B4, 0x4)
    GT_MEMBER(Ptr<Object_0885C2B4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885C2B4_0, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C2B4_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885C2C0, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C2C0, 0x8)
    GT_MEMBER(Ptr<Object_0885C978_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_0885E4D0>, f4, 0x4);
};

GT_STRUCT(Object_0885C2C8, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C2C8, 0x8)
    GT_MEMBER(Ptr<Object_0885C2C8_table>, allowed_action_table, 0x0);
    GT_MEMBER(Ptr<Object_0885EC98>, f4, 0x4);
};

GT_STRUCT(Object_0885C2C8_record, 0x20) {
    GT_STRUCT_BEGIN(Object_0885C2C8_record, 0x20)
    GT_MEMBER(u8, is_enabled, 0x16);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0885C2C8_table, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C2C8_table, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_0885C35C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C35C, 0x4)
    GT_MEMBER(Ptr<Object_0885C35C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885C35C_0, 0x18) {
    GT_STRUCT_BEGIN(Object_0885C35C_0, 0x18)
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_0885C368, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C368, 0x4)
    GT_MEMBER(Ptr<Object_0885C368_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885C368_answer, 0x15) {
    GT_STRUCT_BEGIN(Object_0885C368_answer, 0x15)
    GT_MEMBER(u8, expand_memory, 0x14);
};

GT_STRUCT(Object_0885C374, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C374, 0x4)
    GT_MEMBER(Ptr<Object_0885C374_kept_v1>, inner, 0x0);
};

GT_STRUCT(Object_0885C374_kept_v1, 0x15) {
    GT_STRUCT_BEGIN(Object_0885C374_kept_v1, 0x15)
    GT_MEMBER(u8, expand_memory, 0x14);
};

GT_STRUCT(Object_0885C398, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C398, 0x4)
    GT_MEMBER(Ptr<Object_0885C398_0>, memory_assign_base, 0x0);
};

GT_STRUCT(Object_0885C398_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885C398_0, 0x0)
};

GT_STRUCT(Object_0885C3A4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C3A4, 0x4)
    GT_MEMBER(Ptr<Object_0885C3A4_0>, memory_assign_base, 0x0);
};

GT_STRUCT(Object_0885C3A4_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885C3A4_0, 0x0)
};

GT_STRUCT(Object_0885C3B0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C3B0, 0x4)
    GT_MEMBER(Ptr<Object_0885C3B0_0>, memory_assign_base, 0x0);
};

GT_STRUCT(Object_0885C3B0_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885C3B0_0, 0x0)
};

GT_STRUCT(Object_0885C3BC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C3BC, 0x4)
    GT_MEMBER(Ptr<Object_0885C3BC_0>, memory_assign_base, 0x0);
};

GT_STRUCT(Object_0885C3BC_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885C3BC_0, 0x0)
};

GT_STRUCT(Object_0885C3C8, 0x120) {
    GT_STRUCT_BEGIN(Object_0885C3C8, 0x120)
    GT_MEMBER(Ptr<Object_0885C3C8_first_owner>, first_owner, 0x0);
    GT_MEMBER(Ptr<Object_0885E430>, f4, 0x4);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x8);
};

GT_STRUCT(Object_0885C3C8_first_owner_38, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C3C8_first_owner_38, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885C3C8_first_owner, 0x90) {
    GT_STRUCT_BEGIN(Object_0885C3C8_first_owner, 0x90)
    GT_MEMBER(Ptr<Object_0885D720>, entries, 0x0);
    GT_MEMBER(u32, entry_count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u32[2], f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(Object_0885C3C8_first_owner_38[8], f38, 0x38);
    GT_MEMBER(Ptr<Object_0885C3C8_helper>, helper, 0x78);
    GT_MEMBER(Ptr<Object_08861CB0_1>, handler, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(Ptr<Object_08893D08>, f84, 0x84);
    GT_MEMBER(Ptr<Object_088D43A8>, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
};

GT_STRUCT(Object_0885C3C8_helper, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C3C8_helper, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, held, 0x4);
};

GT_STRUCT(Object_0885D720, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D720, 0x188)
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(Object_0881AFA0_1, first_car_parameter, 0x50);
    GT_MEMBER(Object_0881AFA0_1, second_car_parameter, 0x120);
};

GT_STRUCT(Object_0885C5C0_array, 0x190) {
    GT_STRUCT_BEGIN(Object_0885C5C0_array, 0x190)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Object_0885D720, entries, 0x8);
};

GT_STRUCT(Object_0885C704_table, 0x190) {
    GT_STRUCT_BEGIN(Object_0885C704_table, 0x190)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Object_0885D720, slots, 0x8);
};

GT_STRUCT(Object_0885C848, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C848, 0x4)
    GT_MEMBER(Ptr<Object_0885C848_again>, series_course_code_table, 0x0);
};

GT_STRUCT(Object_0885C848_again_38, 0x8) {
    GT_STRUCT_BEGIN(Object_0885C848_again_38, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885C848_again, 0x40) {
    GT_STRUCT_BEGIN(Object_0885C848_again, 0x40)
    GT_MEMBER(u32, count, 0x30);
    GT_MEMBER(Object_0885C848_again_38[1], course_codes, 0x38);
};

GT_STRUCT(Object_0885C88C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C88C, 0x4)
    GT_MEMBER(Ptr<Object_0885C88C_object>, f0, 0x0);
};

GT_STRUCT(Object_0885C88C_object, 0x34) {
    GT_STRUCT_BEGIN(Object_0885C88C_object, 0x34)
    GT_MEMBER(u32, course_code, 0x30);
};

GT_STRUCT(Object_0885C978_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0885C978_table, 0x4)
    GT_MEMBER(Ptr<Object_0885DD1C>, records, 0x0);
};

GT_STRUCT(Object_0885CA48, 0x8) {
    GT_STRUCT_BEGIN(Object_0885CA48, 0x8)
    GT_MEMBER(Ptr<Object_0885CA48_table>, account_driver_parameter_table, 0x0);
    GT_MEMBER(Ptr<Object_08860FF8>, f4, 0x4);
};

GT_STRUCT(Object_0885CA48_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0885CA48_table, 0x4)
    GT_MEMBER(Ptr<Object_0885D4CC>, records, 0x0);
};

GT_STRUCT(Object_0885CB60, 0x4) {
    GT_STRUCT_BEGIN(Object_0885CB60, 0x4)
    GT_MEMBER(Ptr<Object_0885CB60_list>, account_slot_list, 0x0);
};

GT_STRUCT(Object_0885CB60_list, 0x8) {
    GT_STRUCT_BEGIN(Object_0885CB60_list, 0x8)
    GT_MEMBER(Ptr<Object_0885CB60_list_0>, entries, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_0885CB60_list_0, 0x188) {
    GT_STRUCT_BEGIN(Object_0885CB60_list_0, 0x188)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0885CBA4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885CBA4, 0x4)
    GT_MEMBER(Ptr<Object_0885CBA4_self>, self, 0x0);
};

GT_STRUCT(Object_0885CBA4_self, 0x18) {
    GT_STRUCT_BEGIN(Object_0885CBA4_self, 0x18)
    GT_MEMBER(u8, replay_disabled, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_0885CBCC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885CBCC, 0x4)
    GT_MEMBER(Ptr<Object_0885CBCC_table>, reservation_table, 0x0);
};

GT_STRUCT(Object_0885CBCC_table, 0x8) {
    GT_STRUCT_BEGIN(Object_0885CBCC_table, 0x8)
    GT_MEMBER(Ptr<Object_0885D480>, records, 0x0);
    GT_MEMBER(u32, used_count, 0x4);
};

GT_STRUCT(Object_0885CBCC_used, 0x0) {
    GT_STRUCT_BEGIN(Object_0885CBCC_used, 0x0)
};

GT_STRUCT(Object_0885CCDC, 0x8) {
    GT_STRUCT_BEGIN(Object_0885CCDC, 0x8)
    GT_MEMBER(Ptr<Object_0885CCDC_table>, reservation_table, 0x0);
    GT_MEMBER(Ptr<Object_0885E430>, f4, 0x4);
};

GT_STRUCT(Object_0885CCDC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0885CCDC_2, 0x4)
    GT_MEMBER(Ptr<Object_0888EBE0_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885CCDC_table, 0x8) {
    GT_STRUCT_BEGIN(Object_0885CCDC_table, 0x8)
    GT_MEMBER(Ptr<Object_0885D480>, records, 0x0);
    GT_MEMBER(u32, used_count, 0x4);
};

GT_STRUCT(Object_0885CF00_table, 0x18) {
    GT_STRUCT_BEGIN(Object_0885CF00_table, 0x18)
    GT_MEMBER(Ptr<Object_0885D480>, records, 0x0);
    GT_MEMBER(s32, record_count, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, use_replay_race, 0x17);
};

GT_STRUCT(Object_0885D07C, 0x8) {
    GT_STRUCT_BEGIN(Object_0885D07C, 0x8)
    GT_MEMBER(Ptr<Object_0885D07C_container>, container, 0x0);
    GT_MEMBER(Ptr<Object_0885EA04>, f4, 0x4);
};

GT_STRUCT(Object_0885D07C_container, 0x8) {
    GT_STRUCT_BEGIN(Object_0885D07C_container, 0x8)
    GT_MEMBER(u32, records, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_0885D07C_record, 0x24) {
    GT_STRUCT_BEGIN(Object_0885D07C_record, 0x24)
    GT_MEMBER(u8, is_enabled, 0x16);
    GT_MEMBER(u32, identifier, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0885D110, 0x8) {
    GT_STRUCT_BEGIN(Object_0885D110, 0x8)
    GT_MEMBER(Ptr<Object_0885D110_list>, parameter_list, 0x0);
    GT_MEMBER(Ptr<Object_0885E4D0>, target, 0x4);
};

GT_STRUCT(Object_0885D110_list, 0x8) {
    GT_STRUCT_BEGIN(Object_0885D110_list, 0x8)
    GT_MEMBER(u32, records, 0x0);
    GT_MEMBER(s32, count, 0x4);
};

GT_STRUCT(Object_0885D210, 0x4) {
    GT_STRUCT_BEGIN(Object_0885D210, 0x4)
    GT_MEMBER(Ptr<Object_0885D210_table>, checked_in_car_table, 0x0);
};

GT_STRUCT(Object_0885D210_entry, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D210_entry, 0x188)
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_0885D210_table, 0x8) {
    GT_STRUCT_BEGIN(Object_0885D210_table, 0x8)
    GT_MEMBER(Ptr<Object_0885D210_entry>, entries, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_0885D248, 0x4) {
    GT_STRUCT_BEGIN(Object_0885D248, 0x4)
    GT_MEMBER(Ptr<Object_0885D248_list>, spectator_list, 0x0);
};

GT_STRUCT(Object_0885D248_base, 0x325) {
    GT_STRUCT_BEGIN(Object_0885D248_base, 0x325)
    GT_MEMBER(u8, has_spectator, 0x15);
};

GT_STRUCT(Object_0885D248_cursor, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D248_cursor, 0x188)
    GT_MEMBER(u8, has_spectator, 0x0);
};

GT_STRUCT(Object_0885D248_list, 0x8) {
    GT_STRUCT_BEGIN(Object_0885D248_list, 0x8)
    GT_MEMBER(Ptr<Object_0885D248_base>, base, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_0885D29C_element, 0x40) {
    GT_STRUCT_BEGIN(Object_0885D29C_element, 0x40)
    GT_MEMBER(u32, personal_id_first, 0x38);
    GT_MEMBER(u32, personal_id_second, 0x3c);
};

GT_STRUCT(Object_0885D2C8, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D2C8, 0x188)
    GT_MEMBER(Object_0881AFA0_1, first_car_parameter, 0x50);
    GT_MEMBER(Object_08866510_4, f88, 0x88);
    GT_MEMBER(Object_08866510_4, fE8, 0xe8);
    GT_MEMBER(Object_0881AFA0_1, second_car_parameter, 0x120);
    GT_MEMBER(Object_08866510_4, f158, 0x158);
};

GT_STRUCT(Object_0885D3A0, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D3A0, 0x188)
    GT_MEMBER(Object_0881AFA0_1, first_car_parameter, 0x50);
    GT_MEMBER(Object_08866510_4, middle_end, 0xb8);
    GT_MEMBER(Object_0881AFA0_1, second_car_parameter, 0x120);
    GT_MEMBER(Object_08866510_4, held_object, 0x128);
};

GT_STRUCT(Object_0885D478, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D478, 0x188)
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u32, entry_value, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[2], slot_ids, 0x44);
    GT_MEMBER(u32[2], f118, 0x118);
};

GT_STRUCT(Object_0885D480, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D480, 0x188)
    GT_MEMBER(u8, parameter_text, 0x0);
    GT_MEMBER(u8, text, 0x4);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u32, pending, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, id_low, 0x38);
    GT_MEMBER(u32, id_high, 0x3c);
    GT_MEMBER(u8[2], f40, 0x40);
    GT_MEMBER(u32[2], f44, 0x44);
    GT_MEMBER(Object_0881AFA0_1, parameters, 0x50);
    GT_MEMBER(Object_088661B8_5[2], items, 0x58);
    GT_MEMBER(Object_0881AFA0_1, parameter_copy, 0x120);
};

GT_STRUCT(Object_0885D4CC, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D4CC, 0x188)
    GT_MEMBER(u8, four_char_code, 0x0);
    GT_MEMBER(u8, name, 0x4);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, is_enabled, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, id, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, key_low, 0x38);
    GT_MEMBER(u32, key_high, 0x3c);
    GT_MEMBER(u8[2], flags, 0x40);
    GT_MEMBER(u32[2], row_keys, 0x44);
    GT_MEMBER(u32, state, 0x4c);
    GT_MEMBER(Object_088A5928, target_parameter, 0x50);
    GT_MEMBER(Object_088661B8_5[1], row_parameters, 0x58);
    GT_MEMBER(Object_0885C1D0_3[2], column_parameters, 0xb8);
    GT_MEMBER(u32[1], column_states, 0x118);
};

GT_STRUCT(Object_0885D508, 0x50) {
    GT_STRUCT_BEGIN(Object_0885D508, 0x50)
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u32, slot, 0x1c);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_0885D52C, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D52C, 0x188)
    GT_MEMBER(u8, parameter_present, 0x16);
    GT_MEMBER(Object_0881AFA0_1, first_car_parameter, 0x50);
    GT_MEMBER(Object_0881AFA0_1, second_car_parameter, 0x120);
};

GT_STRUCT(Object_0885D55C, 0x17) {
    GT_STRUCT_BEGIN(Object_0885D55C, 0x17)
    GT_MEMBER(u8, f16, 0x16);
};

GT_STRUCT(Object_0885D5E0, 0x158) {
    GT_STRUCT_BEGIN(Object_0885D5E0, 0x158)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u8[4], f40, 0x40);
    GT_MEMBER(u32[2], f44, 0x44);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(Object_0881AFA0_1, first_car_parameter, 0x50);
    GT_MEMBER(Object_0889793C, entry_a, 0x58);
    GT_MEMBER(Object_0889793C, entry_c, 0xb8);
    GT_MEMBER(u32[2], f118, 0x118);
    GT_MEMBER(Object_0881AFA0_1, second_car_parameter, 0x120);
    GT_MEMBER(Object_0889793C, entry_b, 0x128);
};

GT_STRUCT(Object_0885D7C4, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D7C4, 0x188)
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(Object_0881AFA0_1, first_car_parameter, 0x50);
    GT_MEMBER(Object_08866510_4[4], f58, 0x58);
    GT_MEMBER(Object_0881AFA0_1, second_car_parameter, 0x120);
    GT_MEMBER(Object_08866510_4[2], f128, 0x128);
};

GT_STRUCT(Object_0885D868, 0x88) {
    GT_STRUCT_BEGIN(Object_0885D868, 0x88)
    GT_MEMBER(u8[4], row_flags, 0x40);
    GT_MEMBER(u32[5], row_values, 0x44);
    GT_MEMBER(Object_088661B8_5[1], row_data, 0x58);
};

GT_STRUCT(Object_0885D950_slot_address, 0x4) {
    GT_STRUCT_BEGIN(Object_0885D950_slot_address, 0x4)
    GT_MEMBER(u32, slot_index, 0x0);
};

GT_STRUCT(Object_0885D950, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D950, 0x188)
    GT_MEMBER(Object_088661B8_5[2], slot_values, 0xb8);
    GT_MEMBER(Object_0885D950_slot_address[2], slot_addresses, 0x118);
};

GT_STRUCT(Object_0885D9C8_next_a1, 0x41) {
    GT_STRUCT_BEGIN(Object_0885D9C8_next_a1, 0x41)
    GT_MEMBER(u8, f40, 0x40);
};

GT_STRUCT(Object_0885D9E4, 0x188) {
    GT_STRUCT_BEGIN(Object_0885D9E4, 0x188)
    GT_MEMBER(u32[2], spare_entry_indices, 0x118);
};

GT_STRUCT(Object_0885DD1C_44, 0x4) {
    GT_STRUCT_BEGIN(Object_0885DD1C_44, 0x4)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0885DD1C, 0x188) {
    GT_STRUCT_BEGIN(Object_0885DD1C, 0x188)
    GT_MEMBER(u8, busy, 0x15);
    GT_MEMBER(u8, answer, 0x16);
    GT_MEMBER(u32, key, 0x1c);
    GT_MEMBER(Object_0885DD1C_44[2], f44, 0x44);
    GT_MEMBER(Object_0881AFA0_1, car_parameter, 0x50);
    GT_MEMBER(Object_0881AFA0_1, source_car_parameter, 0x120);
};

GT_STRUCT(Object_0885DD70_base, 0x18) {
    GT_STRUCT_BEGIN(Object_0885DD70_base, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u16, fA, 0xa);
};

GT_STRUCT(Object_0885DD70_3FEC, 0x8) {
    GT_STRUCT_BEGIN(Object_0885DD70_3FEC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0885DD70, 0x4788) {
    GT_STRUCT_BEGIN(Object_0885DD70, 0x4788)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x64);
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
    GT_MEMBER(Ptr<Object_08866FBC_again>, view, 0x90);
    GT_MEMBER(Ptr<Object_08866B40_listener>, listener, 0x94);
    GT_MEMBER(Ptr<Object_08869D04_1>, current_view, 0x98);
    GT_MEMBER(u8, f9C, 0x9c);
    GT_MEMBER(Object_08B21AAC, fA0, 0xa0);
    GT_MEMBER(Object_08B21A98, f340, 0x340);
    GT_MEMBER(u8, f5A8, 0x5a8);
    GT_MEMBER(u8, f5A9, 0x5a9);
    GT_MEMBER(u8, f5AA, 0x5aa);
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
    GT_MEMBER(u32, f5B0, 0x5b0);
    GT_MEMBER(u32, f5B4, 0x5b4);
    GT_MEMBER(u32, f5B8, 0x5b8);
    GT_MEMBER(Object_0888E77C_2, f5CC, 0x5cc);
    GT_MEMBER(u32, f5F0, 0x5f0);
    GT_MEMBER(u32, f5F4, 0x5f4);
    GT_MEMBER(u32, f5F8, 0x5f8);
    GT_MEMBER(u32, f5FC, 0x5fc);
    GT_MEMBER(Object_08889BB4, session, 0x600);
    GT_MEMBER(Object_0888A9B8[2], areas, 0x608);
    GT_MEMBER(u32, area_index, 0x3e78);
    GT_MEMBER(u16[4], f3E7C, 0x3e7c);
    GT_MEMBER(s16[4], pending_counts, 0x3e84);
    GT_MEMBER(u8[4], slot_flags, 0x3e8c);
    GT_MEMBER(Object_0885DD70_base, record_table, 0x3e90);
    GT_MEMBER(Ptr<Object_08860890_table>, table, 0x3f50);
    GT_MEMBER(u32, f3F54, 0x3f54);
    GT_MEMBER(Object_08865E54, f3F58, 0x3f58);
    GT_MEMBER(Object_08889BB4, f3F80, 0x3f80);
    GT_MEMBER(Object_08890448_1, section, 0x3f88);
    GT_MEMBER(Object_08890418_1, f3F90, 0x3f90);
    GT_MEMBER(Ptr<Object_0890F664_1>, request, 0x3f98);
    GT_MEMBER(Ptr<Object_0890F90C>, f3F9C, 0x3f9c);
    GT_MEMBER(u32, f3FA0, 0x3fa0);
    GT_MEMBER(u32, f3FA4, 0x3fa4);
    GT_MEMBER(u8, f3FA8, 0x3fa8);
    GT_MEMBER(float, f3FAC, 0x3fac);
    GT_MEMBER(float, f3FB0, 0x3fb0);
    GT_MEMBER(u32, f3FB4, 0x3fb4);
    GT_MEMBER(u8, f3FB8, 0x3fb8);
    GT_MEMBER(u8, speed_sign, 0x3fb9);
    GT_MEMBER(float, speed, 0x3fbc);
    GT_MEMBER(float, fade, 0x3fc0);
    GT_MEMBER(float, fade_accumulator, 0x3fc4);
    GT_MEMBER(u32, f3FC8, 0x3fc8);
    GT_MEMBER(u8, extra, 0x3fcc);
    GT_MEMBER(u32, f3FD0, 0x3fd0);
    GT_MEMBER(u8, f3FD8, 0x3fd8);
    GT_MEMBER(u8, f3FD9, 0x3fd9);
    GT_MEMBER(u8, f3FDA, 0x3fda);
    GT_MEMBER(u8, f3FDB, 0x3fdb);
    GT_MEMBER(Object_08889BB4, f3FDC, 0x3fdc);
    GT_MEMBER(Object_08889BB4, f3FE4, 0x3fe4);
    GT_MEMBER(Object_0885DD70_3FEC[4], f3FEC, 0x3fec);
    GT_MEMBER(Object_08889BB4, counter, 0x400c);
    GT_MEMBER(u8, f4014, 0x4014);
    GT_MEMBER(u8, f4018, 0x4018);
    GT_MEMBER(u8, f4019, 0x4019);
    GT_MEMBER(u32, f401C, 0x401c);
    GT_MEMBER(Object_08860740_entry[4], session_entry_slots, 0x4120);
    GT_MEMBER(float[4], voice_weights, 0x4260);
    GT_MEMBER(Object_088676F0_2, behind, 0x4270);
    GT_MEMBER(u32, f4278, 0x4278);
    GT_MEMBER(Object_088676F0_2, ahead, 0x427c);
    GT_MEMBER(u32, f4284, 0x4284);
    GT_MEMBER(Object_088D8B20_1, f4490, 0x4490);
    GT_MEMBER(Object_08B90E50_member_44a0, shared_entry_range, 0x44a0);
    GT_MEMBER(u32, f44A8, 0x44a8);
    GT_MEMBER(Object_088D8B20_1, f44AC, 0x44ac);
    GT_MEMBER(Object_088D8B20_1, f44BC, 0x44bc);
    GT_MEMBER(Object_088D8B20_1, f44CC, 0x44cc);
    GT_MEMBER(Object_08B907C4, f44DC, 0x44dc);
    GT_MEMBER(Object_08B90E50_member_44ec, f44EC, 0x44ec);
    GT_MEMBER(Ptr<Object_08B90E50_holder_4578>, block, 0x44f8);
    GT_MEMBER(Ptr<Object_088E884C_1>, shared_entry_begin, 0x44fc);
    GT_MEMBER(u32, shared_entry_count, 0x4500);
    GT_MEMBER(Object_088D8B20_1, f4508, 0x4508);
    GT_MEMBER(Object_0890F10C, held_shared_block, 0x4518);
    GT_MEMBER(Object_08AF1274_1, name, 0x4524);
    GT_MEMBER(Object_08B8EA8C, f4528, 0x4528);
    GT_MEMBER(u32, method_table, 0x4534);
    GT_MEMBER(Object_088884F0, f4538, 0x4538);
    GT_MEMBER(Object_0888832C_1, f4554, 0x4554);
    GT_MEMBER(Object_0888832C_2, f4558, 0x4558);
    GT_MEMBER(Object_088870B8, f455C, 0x455c);
    GT_MEMBER(Object_08889BB4, node_list, 0x4584);
    GT_MEMBER(Object_088FBB70, player, 0x458c);
    GT_MEMBER(u32, f459C, 0x459c);
    GT_MEMBER(Ptr<Object_08B90E50_holder_4578>, f45A0, 0x45a0);
    GT_MEMBER(Object_088F27F0, f45A4, 0x45a4);
    GT_MEMBER(Object_088F95A8, f45B4, 0x45b4);
    GT_MEMBER(Object_088F1C40, f45C4, 0x45c4);
    GT_MEMBER(Object_08867D0C_1, area, 0x45d4);
    GT_MEMBER(u8, f45F8, 0x45f8);
    GT_MEMBER(u8, f45F9, 0x45f9);
    GT_MEMBER(u8, f45FA, 0x45fa);
    GT_MEMBER(u8, f45FB, 0x45fb);
    GT_MEMBER(u32, f460C, 0x460c);
    GT_MEMBER(u32, f4610, 0x4610);
    GT_MEMBER(u32, f4614, 0x4614);
    GT_MEMBER(u8, f4618, 0x4618);
    GT_MEMBER(u32, f461C, 0x461c);
    GT_MEMBER(u8, f4620, 0x4620);
    GT_MEMBER(float, f4624, 0x4624);
    GT_MEMBER(u8, f4628, 0x4628);
    GT_MEMBER(float, f462C, 0x462c);
    GT_MEMBER(u32, f4630, 0x4630);
    GT_MEMBER(u32, f4634, 0x4634);
    GT_MEMBER(u32, f4638, 0x4638);
    GT_MEMBER(u8, f463C, 0x463c);
    GT_MEMBER(u32, f4640, 0x4640);
    GT_MEMBER(u32, f4644, 0x4644);
    GT_MEMBER(u32, f4648, 0x4648);
    GT_MEMBER(u32, f464C, 0x464c);
    GT_MEMBER(u8, f4650, 0x4650);
    GT_MEMBER(u8, f4651, 0x4651);
    GT_MEMBER(u8, f4652, 0x4652);
    GT_MEMBER(u8, f4653, 0x4653);
    GT_MEMBER(u8, f4654, 0x4654);
    GT_MEMBER(Object_08B90E50_member_4658, f4658, 0x4658);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x4670);
};

GT_STRUCT(Object_0885DD70_4010, 0x0) {
    GT_STRUCT_BEGIN(Object_0885DD70_4010, 0x0)
};

GT_STRUCT(Object_0885DDD8_3E98, 0x18) {
    GT_STRUCT_BEGIN(Object_0885DDD8_3E98, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0885F938_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_0885F938_entry, 0x50)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(s8[1], f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, name, 0x6);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, is_active, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, is_usable, 0x1b);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(s16, number, 0x1e);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u32, limit, 0x24);
    GT_MEMBER(u32, extra, 0x28);
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, key_high, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Ptr<Object_08866510>, parameters, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_0885DDD8, 0x4260) {
    GT_STRUCT_BEGIN(Object_0885DDD8, 0x4260)
    GT_MEMBER(u8, f5A9, 0x5a9);
    GT_MEMBER(u8, f5AA, 0x5aa);
    GT_MEMBER(Ptr<Object_08865F04_2>, race_parameters, 0x5ac);
    GT_MEMBER(Ptr<Object_08891080_2>, car_pool, 0x5b0);
    GT_MEMBER(Ptr<Object_08865F04_2>, slot_objects, 0x5b4);
    GT_MEMBER(Ptr<Object_08861CB0_table>, table, 0x5b8);
    GT_MEMBER(u32, f5BC, 0x5bc);
    GT_MEMBER(Object_0888E77C_2, f5CC, 0x5cc);
    GT_MEMBER(u32, f5F0, 0x5f0);
    GT_MEMBER(u32, f5F4, 0x5f4);
    GT_MEMBER(u32, bank, 0x3e78);
    GT_MEMBER(Object_0885DDD8_3E98[8], slot_tables, 0x3e98);
    GT_MEMBER(Ptr<Object_0890F878>, hook, 0x3f9c);
    GT_MEMBER(Object_08861CB0_lock, lock, 0x3fd4);
    GT_MEMBER(u8, f3FD8, 0x3fd8);
    GT_MEMBER(u8, f3FD9, 0x3fd9);
    GT_MEMBER(u8, f3FDA, 0x3fda);
    GT_MEMBER(u8, f3FDB, 0x3fdb);
    GT_MEMBER(Object_0885F938_entry[4], entries, 0x4120);
};

GT_STRUCT(Object_0885DDD8_result, 0x14) {
    GT_STRUCT_BEGIN(Object_0885DDD8_result, 0x14)
    GT_MEMBER(u32, key_low, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
    GT_MEMBER(s16, age, 0xa);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, f12, 0x12);
};

GT_STRUCT(Object_0885DE94, 0x5f8) {
    GT_STRUCT_BEGIN(Object_0885DE94, 0x5f8)
    GT_MEMBER(Ptr<Object_088947F8_1>, f5F4, 0x5f4);
};

GT_STRUCT(Object_0885E570_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E570_entry, 0x50)
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(s16, record_link_index, 0x1e);
};

GT_STRUCT(Object_0885DFF4, 0x4170) {
    GT_STRUCT_BEGIN(Object_0885DFF4, 0x4170)
    GT_MEMBER(Ptr<Object_08865F04_2>, slot_mode_table, 0x5ac);
    GT_MEMBER(Ptr<Object_088A1A3C>, f5B0, 0x5b0);
    GT_MEMBER(Ptr<Object_0885DFF4_3F50>, car_parameter_records, 0x3f50);
    GT_MEMBER(Object_0885E570_entry[1], f4120, 0x4120);
};

GT_STRUCT(Object_0885DFF4_3F50, 0x4) {
    GT_STRUCT_BEGIN(Object_0885DFF4_3F50, 0x4)
    GT_MEMBER(Ptr<Object_0885DD1C>, f0, 0x0);
};

GT_STRUCT(Object_0885DFF4_entry, 0x4c) {
    GT_STRUCT_BEGIN(Object_0885DFF4_entry, 0x4c)
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(s16, record_index, 0x1e);
    GT_MEMBER(Ptr<Object_08866510>, record_data, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_0885E164_1, 0xf4) {
    GT_STRUCT_BEGIN(Object_0885E164_1, 0xf4)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, entry_count, 0xd8);
    GT_MEMBER(u32, entry_pointer, 0xdc);
    GT_MEMBER(u32, tail, 0xe8);
    GT_MEMBER(u32, last, 0xf0);
};

GT_STRUCT(Object_0885E170, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E170, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E194_2, 0x1ac) {
    GT_STRUCT_BEGIN(Object_0885E194_2, 0x1ac)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_088D45D8_1, f10, 0x10);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u16, f1A4, 0x1a4);
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_0885E2C8, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E2C8, 0x5b0)
    GT_MEMBER(Ptr<Object_088DB7F8>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E2D4, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E2D4, 0x5b0)
    GT_MEMBER(Ptr<Object_088DB800>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E2F0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E2F0, 0x5b0)
    GT_MEMBER(Ptr<Object_088DB808>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E31C, 0x18) {
    GT_STRUCT_BEGIN(Object_0885E31C, 0x18)
    GT_MEMBER(u32, holder, 0x8);
};

GT_STRUCT(Object_0885E3FC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E3FC, 0x4)
    GT_MEMBER(Ptr<Object_0885E3FC_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E3FC_0, 0x94) {
    GT_STRUCT_BEGIN(Object_0885E3FC_0, 0x94)
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_0885E408, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E408, 0x4)
    GT_MEMBER(Ptr<Object_0885E408_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E408_0, 0x98) {
    GT_STRUCT_BEGIN(Object_0885E408_0, 0x98)
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_0885E414, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E414, 0x4)
    GT_MEMBER(Ptr<Object_0885DD70>, record_table, 0x0);
};

GT_STRUCT(Object_0885E41C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E41C, 0x4)
    GT_MEMBER(Ptr<Object_0885DDD8>, owner, 0x0);
};

GT_STRUCT(Object_0885E430, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E430, 0x4)
    GT_MEMBER(Ptr<Object_088618E8>, owner, 0x0);
};

GT_STRUCT(Object_0885E498, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E498, 0x4)
    GT_MEMBER(Ptr<Object_08863348>, shared_objects, 0x0);
};

GT_STRUCT(Object_0885E4AC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E4AC, 0x4)
    GT_MEMBER(Ptr<Object_0885F3C0>, state, 0x0);
};

GT_STRUCT(Object_0885E4D0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E4D0, 0x4)
    GT_MEMBER(Ptr<Object_0885DFF4>, entry_table, 0x0);
};

GT_STRUCT(Object_0885E524, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E524, 0x4)
    GT_MEMBER(Ptr<Object_0885E524_0>, record_table, 0x0);
};

GT_STRUCT(Object_0885E524_record, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E524_record, 0x50)
    GT_MEMBER(u8, is_flagged, 0x17);
};

GT_STRUCT(Object_0885E524_0, 0x4170) {
    GT_STRUCT_BEGIN(Object_0885E524_0, 0x4170)
    GT_MEMBER(Object_0885E524_record[1], f4120, 0x4120);
};

GT_STRUCT(Object_0885E54C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E54C, 0x4)
    GT_MEMBER(Ptr<Object_0885E54C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E54C_record, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E54C_record, 0x50)
    GT_MEMBER(u8, is_present, 0x17);
};

GT_STRUCT(Object_0885E54C_0, 0x4170) {
    GT_STRUCT_BEGIN(Object_0885E54C_0, 0x4170)
    GT_MEMBER(Object_0885E54C_record[1], f4120, 0x4120);
};

GT_STRUCT(Object_0885E5A0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E5A0, 0x4)
    GT_MEMBER(Ptr<Object_0885E5A0_0>, record_table, 0x0);
};

GT_STRUCT(Object_0885E5A0_record, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E5A0_record, 0x50)
    GT_MEMBER(u32, record_word, 0x24);
};

GT_STRUCT(Object_0885E5A0_0, 0x4170) {
    GT_STRUCT_BEGIN(Object_0885E5A0_0, 0x4170)
    GT_MEMBER(Object_0885E5A0_record[1], f4120, 0x4120);
};

GT_STRUCT(Object_0885E5BC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E5BC, 0x4)
    GT_MEMBER(Ptr<Object_0885E5BC_table>, table, 0x0);
};

GT_STRUCT(Object_0885E5BC_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E5BC_entry, 0x50)
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u16, record_index, 0x1e);
};

GT_STRUCT(Object_0885E5BC_record, 0x188) {
    GT_STRUCT_BEGIN(Object_0885E5BC_record, 0x188)
    GT_MEMBER(u32, fallback_value, 0x1c);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_0885E5BC_records, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E5BC_records, 0x4)
    GT_MEMBER(Ptr<Object_0885E5BC_record>, record_array, 0x0);
};

GT_STRUCT(Object_0885E5BC_table, 0x4170) {
    GT_STRUCT_BEGIN(Object_0885E5BC_table, 0x4170)
    GT_MEMBER(Ptr<Object_0885E5BC_records>, records, 0x3f50);
    GT_MEMBER(Object_0885E5BC_entry[1], entries, 0x4120);
};

GT_STRUCT(Object_0885E61C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E61C, 0x4)
    GT_MEMBER(Ptr<Object_0885E61C_0>, record_table, 0x0);
};

GT_STRUCT(Object_0885E61C_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E61C_entry, 0x50)
    GT_MEMBER(u32, data_offset, 0x24);
};

GT_STRUCT(Object_0885E61C_0, 0x4170) {
    GT_STRUCT_BEGIN(Object_0885E61C_0, 0x4170)
    GT_MEMBER(Object_0885E61C_entry[1], f4120, 0x4120);
};

GT_STRUCT(Object_0885E61C_data, 0x5) {
    GT_STRUCT_BEGIN(Object_0885E61C_data, 0x5)
    GT_MEMBER(s8, mapped_index, 0x4);
};

GT_STRUCT(Object_0885E64C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E64C, 0x4)
    GT_MEMBER(Ptr<Object_0885E64C_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885E64C_inner, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E64C_inner, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, listener, 0x5ac);
};

GT_STRUCT(Object_0885E65C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E65C, 0x4)
    GT_MEMBER(Ptr<Object_0885E65C_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885E65C_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E65C_answer, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, entry, 0x5ac);
};

GT_STRUCT(Object_0885E668, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E668, 0x4)
    GT_MEMBER(Ptr<Object_0885E668_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885E668_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0885E668_2, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_0885E668_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E668_answer, 0x5b0)
    GT_MEMBER(Ptr<Object_088D6AA0>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E674, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E674, 0x4)
    GT_MEMBER(Ptr<Object_0885E674_result>, f0, 0x0);
};

GT_STRUCT(Object_0885E674_result, 0x3fd4) {
    GT_STRUCT_BEGIN(Object_0885E674_result, 0x3fd4)
    GT_MEMBER(u32, f3FD0, 0x3fd0);
};

GT_STRUCT(Object_0885E680, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E680, 0x4)
    GT_MEMBER(Ptr<Object_0885E680_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E680_0, 0x3fd4) {
    GT_STRUCT_BEGIN(Object_0885E680_0, 0x3fd4)
    GT_MEMBER(u32, f3FD0, 0x3fd0);
};

GT_STRUCT(Object_0885E6D0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E6D0, 0x4)
    GT_MEMBER(Ptr<Object_0885E6D0_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E6D0_0, 0x5f0) {
    GT_STRUCT_BEGIN(Object_0885E6D0_0, 0x5f0)
    GT_MEMBER(Object_0888E77C_2, f5CC, 0x5cc);
};

GT_STRUCT(Object_0885E6F8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E6F8, 0x4)
    GT_MEMBER(Ptr<Object_0885E6F8_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E6F8_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885E6F8_0, 0x0)
};

GT_STRUCT(Object_0885E710, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E710, 0x4)
    GT_MEMBER(Ptr<Object_0885E710_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E710_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885E710_0, 0x0)
};

GT_STRUCT(Object_0885E71C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E71C, 0x4)
    GT_MEMBER(Ptr<Object_0885E71C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E71C_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885E71C_0, 0x0)
};

GT_STRUCT(Object_0885E728, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E728, 0x4)
    GT_MEMBER(Ptr<Object_0885E728_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E728_0, 0x5e0) {
    GT_STRUCT_BEGIN(Object_0885E728_0, 0x5e0)
    GT_MEMBER(Object_08917840, f5CC, 0x5cc);
};

GT_STRUCT(Object_0885E740, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E740, 0x4)
    GT_MEMBER(Ptr<Object_0885E740_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E740_0, 0x5d8) {
    GT_STRUCT_BEGIN(Object_0885E740_0, 0x5d8)
    GT_MEMBER(Object_08917E5C, f5CC, 0x5cc);
};

GT_STRUCT(Object_0885E74C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E74C, 0x4)
    GT_MEMBER(Ptr<Object_0885E74C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E74C_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885E74C_0, 0x0)
};

GT_STRUCT(Object_0885E764, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E764, 0x4)
    GT_MEMBER(Ptr<Object_0885E764_object>, f0, 0x0);
};

GT_STRUCT(Object_0885E764_answer, 0x28) {
    GT_STRUCT_BEGIN(Object_0885E764_answer, 0x28)
    GT_MEMBER(u32, callback, 0x24);
};

GT_STRUCT(Object_0885E764_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E764_object, 0x4)
    GT_MEMBER(Ptr<Object_0885E764_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885E778, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E778, 0x4)
    GT_MEMBER(Ptr<Object_0885E778_block>, block, 0x0);
};

GT_STRUCT(Object_0885E778_block, 0x9d) {
    GT_STRUCT_BEGIN(Object_0885E778_block, 0x9d)
    GT_MEMBER(u8, rendering_enabled, 0x9c);
};

GT_STRUCT(Object_0885E788, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E788, 0x4)
    GT_MEMBER(Ptr<Object_0885E788_object>, f0, 0x0);
};

GT_STRUCT(Object_0885E788_object, 0x9d) {
    GT_STRUCT_BEGIN(Object_0885E788_object, 0x9d)
    GT_MEMBER(u8, rendering_enabled, 0x9c);
};

GT_STRUCT(Object_0885E794, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E794, 0x4)
    GT_MEMBER(Ptr<Object_0885E794_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E794_0, 0x3f9c) {
    GT_STRUCT_BEGIN(Object_0885E794_0, 0x3f9c)
    GT_MEMBER(Ptr<Object_08AB8858>, f3F98, 0x3f98);
};

GT_STRUCT(Object_0885E7B8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E7B8, 0x4)
    GT_MEMBER(Ptr<Object_0885E7B8_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E7B8_0, 0x3f9c) {
    GT_STRUCT_BEGIN(Object_0885E7B8_0, 0x3f9c)
    GT_MEMBER(Ptr<Object_08AB8858>, f3F98, 0x3f98);
};

GT_STRUCT(Object_0885E7DC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E7DC, 0x4)
    GT_MEMBER(Ptr<Object_0885E7DC_0>, organizer, 0x0);
};

GT_STRUCT(Object_0885E7DC_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E7DC_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E81C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E81C, 0x4)
    GT_MEMBER(Ptr<Object_0885E81C_object>, f0, 0x0);
};

GT_STRUCT(Object_0885E81C_object, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E81C_object, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E83C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E83C, 0x4)
    GT_MEMBER(Ptr<Object_0885E83C_object>, f0, 0x0);
};

GT_STRUCT(Object_0885E83C_object, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E83C_object, 0x5b0)
    GT_MEMBER(Ptr<Object_088D80D4>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E878, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E878, 0x4)
    GT_MEMBER(Ptr<Object_0885E878_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E878_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E878_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E8DC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E8DC, 0x4)
    GT_MEMBER(Ptr<Object_0885E8DC_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E8DC_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E8DC_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E91C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E91C, 0x4)
    GT_MEMBER(Ptr<Object_0885E91C_block>, block, 0x0);
};

GT_STRUCT(Object_0885E91C_block, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E91C_block, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E940, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E940, 0x4)
    GT_MEMBER(Ptr<Object_0885E940_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E940_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E940_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E9B8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E9B8, 0x4)
    GT_MEMBER(Ptr<Object_0885E9B8_answer>, owner, 0x0);
};

GT_STRUCT(Object_0885E9B8_answer, 0x3fdc) {
    GT_STRUCT_BEGIN(Object_0885E9B8_answer, 0x3fdc)
    GT_MEMBER(Ptr<Object_08865F04_2>, handle, 0x5ac);
    GT_MEMBER(u8, f3FDB, 0x3fdb);
};

GT_STRUCT(Object_0885E9D8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E9D8, 0x4)
    GT_MEMBER(Ptr<Object_0885E9D8_0>, f0, 0x0);
};

GT_STRUCT(Object_0885E9D8_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E9D8_0, 0x5b0)
    GT_MEMBER(Ptr<Object_0885E9D8_member>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E9D8_member, 0x6c8) {
    GT_STRUCT_BEGIN(Object_0885E9D8_member, 0x6c8)
    GT_MEMBER(u32, low_value, 0x6c0);
    GT_MEMBER(u32, high_value, 0x6c4);
};

GT_STRUCT(Object_0885E9EC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E9EC, 0x4)
    GT_MEMBER(Ptr<Object_0885E9EC_block>, block, 0x0);
};

GT_STRUCT(Object_0885E9EC_block, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E9EC_block, 0x5b0)
    GT_MEMBER(Ptr<Object_088DAD14>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885E9F8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885E9F8, 0x4)
    GT_MEMBER(Ptr<Object_0885E9F8_block>, block, 0x0);
};

GT_STRUCT(Object_0885E9F8_block, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885E9F8_block, 0x5b0)
    GT_MEMBER(Ptr<Object_088DAD54>, no_input_limit, 0x5ac);
};

GT_STRUCT(Object_0885EA04, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EA04, 0x4)
    GT_MEMBER(Ptr<Object_0885EA04_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EA04_0, 0x3e86) {
    GT_STRUCT_BEGIN(Object_0885EA04_0, 0x3e86)
    GT_MEMBER(s16[1], f3E84, 0x3e84);
};

GT_STRUCT(Object_0885EA28, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EA28, 0x4)
    GT_MEMBER(Ptr<Object_0885EA28_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885EA28_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EA28_answer, 0x5b0)
    GT_MEMBER(Ptr<Object_088DEC58>, counter, 0x5ac);
};

GT_STRUCT(Object_0885EA48, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EA48, 0x4)
    GT_MEMBER(Ptr<Object_0885EA48_object>, f0, 0x0);
};

GT_STRUCT(Object_0885EA48_object, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EA48_object, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, timeout_handle, 0x5ac);
};

GT_STRUCT(Object_0885EA5C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EA5C, 0x4)
    GT_MEMBER(Ptr<Object_0885EA5C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EA5C_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EA5C_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885EAFC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EAFC, 0x4)
    GT_MEMBER(Ptr<Object_0885EAFC_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EAFC_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EAFC_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885EBB0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EBB0, 0x4)
    GT_MEMBER(Ptr<Object_08829EB0_result>, f0, 0x0);
};

GT_STRUCT(Object_0885EBC4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EBC4, 0x4)
    GT_MEMBER(Ptr<Object_0885EBC4_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885EBC4_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EBC4_answer, 0x5b0)
    GT_MEMBER(Ptr<Object_088D6FB8>, slot_set, 0x5ac);
};

GT_STRUCT(Object_0885EBD0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EBD0, 0x4)
    GT_MEMBER(Ptr<Object_0885EBD0_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885EBD0_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EBD0_answer, 0x5b0)
    GT_MEMBER(Ptr<Object_088DA4B8>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885EBFC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EBFC, 0x4)
    GT_MEMBER(Ptr<Object_0885EBFC_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885EBFC_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EBFC_answer, 0x5b0)
    GT_MEMBER(u32, race_unlimited, 0x5ac);
};

GT_STRUCT(Object_0885EC28, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EC28, 0x4)
    GT_MEMBER(Ptr<Object_0885EC28_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EC28_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EC28_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885EC28_found, 0x0) {
    GT_STRUCT_BEGIN(Object_0885EC28_found, 0x0)
};

GT_STRUCT(Object_0885EC98, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EC98, 0x4)
    GT_MEMBER(Ptr<Object_0885EC98_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EC98_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EC98_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885ECF4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885ECF4, 0x4)
    GT_MEMBER(Ptr<Object_0885ECF4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885ECF4_0, 0x5b8) {
    GT_STRUCT_BEGIN(Object_0885ECF4_0, 0x5b8)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5B4, 0x5b4);
};

GT_STRUCT(Object_0885ED58_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0885ED58_3, 0x4)
    GT_MEMBER(Ptr<Object_08896EFC_source>, source, 0x0);
};

GT_STRUCT(Object_0885ED58_record, 0x24) {
    GT_STRUCT_BEGIN(Object_0885ED58_record, 0x24)
    GT_MEMBER(Object_08896EFC, record_data, 0x20);
};

GT_STRUCT(Object_0885EDC8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EDC8, 0x4)
    GT_MEMBER(Ptr<Object_0885EDC8_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EDC8_0, 0x5f8) {
    GT_STRUCT_BEGIN(Object_0885EDC8_0, 0x5f8)
    GT_MEMBER(u32, f5F4, 0x5f4);
};

GT_STRUCT(Object_0885EDE0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EDE0, 0x4)
    GT_MEMBER(Ptr<Object_0885EDE0_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EDE0_0, 0x5fc) {
    GT_STRUCT_BEGIN(Object_0885EDE0_0, 0x5fc)
    GT_MEMBER(u32, f5F8, 0x5f8);
};

GT_STRUCT(Object_0885EDEC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EDEC, 0x4)
    GT_MEMBER(Ptr<Object_0885EDEC_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EDEC_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885EDEC_0, 0x5b0)
    GT_MEMBER(u32, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885EE04, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE04, 0x4)
    GT_MEMBER(Ptr<Object_0885EE04_0>, game, 0x0);
};

GT_STRUCT(Object_0885EE04_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885EE04_0, 0x0)
};

GT_STRUCT(Object_0885EE10, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE10, 0x4)
    GT_MEMBER(Ptr<Object_0885EE10_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE10_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885EE10_0, 0x0)
};

GT_STRUCT(Object_0885EE1C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE1C, 0x4)
    GT_MEMBER(Ptr<Object_0885EE1C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE1C_0, 0x3f8c) {
    GT_STRUCT_BEGIN(Object_0885EE1C_0, 0x3f8c)
    GT_MEMBER(Object_08894098, f3F88, 0x3f88);
};

GT_STRUCT(Object_0885EE28, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE28, 0x4)
    GT_MEMBER(Ptr<Object_0885EE28_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE28_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885EE28_0, 0x0)
};

GT_STRUCT(Object_0885EE34, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE34, 0x4)
    GT_MEMBER(Ptr<Object_0885EE34_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE34_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885EE34_0, 0x0)
};

GT_STRUCT(Object_0885EE40, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE40, 0x4)
    GT_MEMBER(Ptr<Object_0885EE40_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE40_0, 0x3f94) {
    GT_STRUCT_BEGIN(Object_0885EE40_0, 0x3f94)
    GT_MEMBER(Object_08893C40, f3F90, 0x3f90);
};

GT_STRUCT(Object_0885EE4C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE4C, 0x4)
    GT_MEMBER(Ptr<Object_0885EE4C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE4C_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885EE4C_0, 0x0)
};

GT_STRUCT(Object_0885EE64, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE64, 0x4)
    GT_MEMBER(Ptr<Object_0885EE64_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE64_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885EE64_0, 0x0)
};

GT_STRUCT(Object_0885EE7C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE7C, 0x4)
    GT_MEMBER(Ptr<Object_0885EE7C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EE7C_0, 0x3f84) {
    GT_STRUCT_BEGIN(Object_0885EE7C_0, 0x3f84)
    GT_MEMBER(Object_088915E0, f3F80, 0x3f80);
};

GT_STRUCT(Object_0885EE7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EE7C_1, 0x4)
    GT_MEMBER(u32, prepared_replay_buffer, 0x0);
};

GT_STRUCT(Object_0885EEC0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EEC0, 0x4)
    GT_MEMBER(Ptr<Object_0885EEC0_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EEC0_0, 0x3f84) {
    GT_STRUCT_BEGIN(Object_0885EEC0_0, 0x3f84)
    GT_MEMBER(Object_08891838, f3F80, 0x3f80);
};

GT_STRUCT(Object_0885EEE0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EEE0, 0x4)
    GT_MEMBER(Ptr<Object_0885EEE0_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EEE0_0, 0x3f84) {
    GT_STRUCT_BEGIN(Object_0885EEE0_0, 0x3f84)
    GT_MEMBER(Object_088915E8, f3F80, 0x3f80);
};

GT_STRUCT(Object_0885EEEC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EEEC, 0x4)
    GT_MEMBER(Ptr<Object_0885EEEC_0>, owner, 0x0);
};

GT_STRUCT(Object_0885EEEC_0, 0x3f71) {
    GT_STRUCT_BEGIN(Object_0885EEEC_0, 0x3f71)
    GT_MEMBER(Object_08865F44, f3F58, 0x3f58);
};

GT_STRUCT(Object_0885EF24, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EF24, 0x4)
    GT_MEMBER(Ptr<Object_0885EF24_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EF24_0, 0x3f72) {
    GT_STRUCT_BEGIN(Object_0885EF24_0, 0x3f72)
    GT_MEMBER(Object_08865F60, f3F58, 0x3f58);
};

GT_STRUCT(Object_0885EF5C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EF5C, 0x4)
    GT_MEMBER(Ptr<Object_0885E170>, target, 0x0);
};

GT_STRUCT(Object_0885EFE0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EFE0, 0x4)
    GT_MEMBER(Ptr<Object_0885EFE0_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885EFE0_inner, 0x3f9c) {
    GT_STRUCT_BEGIN(Object_0885EFE0_inner, 0x3f9c)
    GT_MEMBER(u32, f3F98, 0x3f98);
};

GT_STRUCT(Object_0885EFEC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EFEC, 0x4)
    GT_MEMBER(Ptr<Object_0885EFEC_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885EFEC_inner, 0x3fa0) {
    GT_STRUCT_BEGIN(Object_0885EFEC_inner, 0x3fa0)
    GT_MEMBER(u32, f3F9C, 0x3f9c);
};

GT_STRUCT(Object_0885EFF8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885EFF8, 0x4)
    GT_MEMBER(Ptr<Object_0885EFF8_0>, f0, 0x0);
};

GT_STRUCT(Object_0885EFF8_0, 0x3fa0) {
    GT_STRUCT_BEGIN(Object_0885EFF8_0, 0x3fa0)
    GT_MEMBER(u32, f3F9C, 0x3f9c);
};

GT_STRUCT(Object_0885F004, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F004, 0x4)
    GT_MEMBER(Ptr<Object_0885F004_object>, f0, 0x0);
};

GT_STRUCT(Object_0885F004_object, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885F004_object, 0x5b0)
    GT_MEMBER(u32, member, 0x5ac);
};

GT_STRUCT(Object_0885F028, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F028, 0x4)
    GT_MEMBER(Ptr<Object_0885F028_object>, f0, 0x0);
};

GT_STRUCT(Object_0885F028_object, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885F028_object, 0x5b0)
    GT_MEMBER(u32, member, 0x5ac);
};

GT_STRUCT(Object_0885F048, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F048, 0x4)
    GT_MEMBER(Ptr<Object_0885F048_object>, f0, 0x0);
};

GT_STRUCT(Object_0885F048_object, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885F048_object, 0x5b0)
    GT_MEMBER(u32, member, 0x5ac);
};

GT_STRUCT(Object_0885F068, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F068, 0x4)
    GT_MEMBER(Ptr<Object_0885F068_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885F068_answer, 0x3fc4) {
    GT_STRUCT_BEGIN(Object_0885F068_answer, 0x3fc4)
    GT_MEMBER(u8, mode, 0x3fb9);
    GT_MEMBER(u32, time_bits, 0x3fbc);
    GT_MEMBER(float, f3FC0, 0x3fc0);
};

GT_STRUCT(Object_0885F088, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F088, 0x4)
    GT_MEMBER(Ptr<Object_0885E2C8>, f0, 0x0);
};

GT_STRUCT(Object_0885F094, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F094, 0x4)
    GT_MEMBER(Ptr<Object_0885E2D4>, f0, 0x0);
};

GT_STRUCT(Object_0885F0B0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F0B0, 0x4)
    GT_MEMBER(Ptr<Object_0885E2F0>, f0, 0x0);
};

GT_STRUCT(Object_0885F0C0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F0C0, 0x4)
    GT_MEMBER(Ptr<Object_0885F0C0_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F0C0_inner, 0x45f9) {
    GT_STRUCT_BEGIN(Object_0885F0C0_inner, 0x45f9)
    GT_MEMBER(u8, f45F8, 0x45f8);
};

GT_STRUCT(Object_0885F0CC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F0CC, 0x4)
    GT_MEMBER(Ptr<Object_0885F0CC_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F0CC_result, 0x45f9) {
    GT_STRUCT_BEGIN(Object_0885F0CC_result, 0x45f9)
    GT_MEMBER(u8, f45F8, 0x45f8);
};

GT_STRUCT(Object_0885F0D8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F0D8, 0x4)
    GT_MEMBER(Ptr<Object_0885F0D8_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F0D8_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885F0D8_0, 0x0)
};

GT_STRUCT(Object_0885F0E4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F0E4, 0x4)
    GT_MEMBER(Ptr<Object_0885F0E4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F0E4_0, 0x45fc) {
    GT_STRUCT_BEGIN(Object_0885F0E4_0, 0x45fc)
    GT_MEMBER(u8, f45FB, 0x45fb);
};

GT_STRUCT(Object_0885F0F4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F0F4, 0x4)
    GT_MEMBER(Ptr<Object_0885F0F4_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F0F4_inner, 0x45fb) {
    GT_STRUCT_BEGIN(Object_0885F0F4_inner, 0x45fb)
    GT_MEMBER(u8, f45FA, 0x45fa);
};

GT_STRUCT(Object_0885F100, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F100, 0x4)
    GT_MEMBER(Ptr<Object_0885F100_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F100_result, 0x45fb) {
    GT_STRUCT_BEGIN(Object_0885F100_result, 0x45fb)
    GT_MEMBER(u8, f45FA, 0x45fa);
};

GT_STRUCT(Object_0885F10C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F10C, 0x4)
    GT_MEMBER(Ptr<Object_0885F10C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F10C_0, 0x4610) {
    GT_STRUCT_BEGIN(Object_0885F10C_0, 0x4610)
    GT_MEMBER(u32, f460C, 0x460c);
};

GT_STRUCT(Object_0885F118, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F118, 0x4)
    GT_MEMBER(Ptr<Object_0885F118_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F118_result, 0x4610) {
    GT_STRUCT_BEGIN(Object_0885F118_result, 0x4610)
    GT_MEMBER(u32, f460C, 0x460c);
};

GT_STRUCT(Object_0885F124, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F124, 0x4)
    GT_MEMBER(Ptr<Object_0885F124_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F124_0, 0x4614) {
    GT_STRUCT_BEGIN(Object_0885F124_0, 0x4614)
    GT_MEMBER(u32, f4610, 0x4610);
};

GT_STRUCT(Object_0885F130, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F130, 0x4)
    GT_MEMBER(Ptr<Object_0885F130_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F130_result, 0x4614) {
    GT_STRUCT_BEGIN(Object_0885F130_result, 0x4614)
    GT_MEMBER(u32, f4610, 0x4610);
};

GT_STRUCT(Object_0885F13C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F13C, 0x4)
    GT_MEMBER(Ptr<Object_0885F13C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F13C_0, 0x4618) {
    GT_STRUCT_BEGIN(Object_0885F13C_0, 0x4618)
    GT_MEMBER(u32, f4614, 0x4614);
};

GT_STRUCT(Object_0885F148, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F148, 0x4)
    GT_MEMBER(Ptr<Object_0885F148_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F148_result, 0x4618) {
    GT_STRUCT_BEGIN(Object_0885F148_result, 0x4618)
    GT_MEMBER(u32, f4614, 0x4614);
};

GT_STRUCT(Object_0885F154, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F154, 0x4)
    GT_MEMBER(Ptr<Object_0885F154_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F154_inner, 0x4619) {
    GT_STRUCT_BEGIN(Object_0885F154_inner, 0x4619)
    GT_MEMBER(u8, f4618, 0x4618);
};

GT_STRUCT(Object_0885F160, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F160, 0x4)
    GT_MEMBER(Ptr<Object_0885F160_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F160_result, 0x4619) {
    GT_STRUCT_BEGIN(Object_0885F160_result, 0x4619)
    GT_MEMBER(u8, f4618, 0x4618);
};

GT_STRUCT(Object_0885F16C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F16C, 0x4)
    GT_MEMBER(Ptr<Object_0885F16C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F16C_0, 0x4620) {
    GT_STRUCT_BEGIN(Object_0885F16C_0, 0x4620)
    GT_MEMBER(float, f461C, 0x461c);
};

GT_STRUCT(Object_0885F178, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F178, 0x4)
    GT_MEMBER(Ptr<Object_0885F178_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F178_result, 0x4620) {
    GT_STRUCT_BEGIN(Object_0885F178_result, 0x4620)
    GT_MEMBER(float, f461C, 0x461c);
};

GT_STRUCT(Object_0885F184, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F184, 0x4)
    GT_MEMBER(Ptr<Object_0885F184_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F184_inner, 0x4621) {
    GT_STRUCT_BEGIN(Object_0885F184_inner, 0x4621)
    GT_MEMBER(u8, f4620, 0x4620);
};

GT_STRUCT(Object_0885F190, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F190, 0x4)
    GT_MEMBER(Ptr<Object_0885F190_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F190_result, 0x4621) {
    GT_STRUCT_BEGIN(Object_0885F190_result, 0x4621)
    GT_MEMBER(u8, f4620, 0x4620);
};

GT_STRUCT(Object_0885F19C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F19C, 0x4)
    GT_MEMBER(Ptr<Object_0885F19C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F19C_0, 0x4628) {
    GT_STRUCT_BEGIN(Object_0885F19C_0, 0x4628)
    GT_MEMBER(float, f4624, 0x4624);
};

GT_STRUCT(Object_0885F1A8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F1A8, 0x4)
    GT_MEMBER(Ptr<Object_0885F1A8_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F1A8_result, 0x4628) {
    GT_STRUCT_BEGIN(Object_0885F1A8_result, 0x4628)
    GT_MEMBER(float, f4624, 0x4624);
};

GT_STRUCT(Object_0885F1B4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F1B4, 0x4)
    GT_MEMBER(Ptr<Object_0885F1B4_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F1B4_inner, 0x4629) {
    GT_STRUCT_BEGIN(Object_0885F1B4_inner, 0x4629)
    GT_MEMBER(u8, f4628, 0x4628);
};

GT_STRUCT(Object_0885F1C0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F1C0, 0x4)
    GT_MEMBER(Ptr<Object_0885F1C0_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F1C0_result, 0x4629) {
    GT_STRUCT_BEGIN(Object_0885F1C0_result, 0x4629)
    GT_MEMBER(u8, f4628, 0x4628);
};

GT_STRUCT(Object_0885F1CC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F1CC, 0x4)
    GT_MEMBER(Ptr<Object_0885F1CC_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F1CC_0, 0x4630) {
    GT_STRUCT_BEGIN(Object_0885F1CC_0, 0x4630)
    GT_MEMBER(float, f462C, 0x462c);
};

GT_STRUCT(Object_0885F1D8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F1D8, 0x4)
    GT_MEMBER(Ptr<Object_0885F1D8_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F1D8_result, 0x4630) {
    GT_STRUCT_BEGIN(Object_0885F1D8_result, 0x4630)
    GT_MEMBER(float, f462C, 0x462c);
};

GT_STRUCT(Object_0885F1E4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F1E4, 0x4)
    GT_MEMBER(Ptr<Object_0885F1E4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F1E4_0, 0x4634) {
    GT_STRUCT_BEGIN(Object_0885F1E4_0, 0x4634)
    GT_MEMBER(float, f4630, 0x4630);
};

GT_STRUCT(Object_0885F1F0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F1F0, 0x4)
    GT_MEMBER(Ptr<Object_0885F1F0_object>, f0, 0x0);
};

GT_STRUCT(Object_0885F1F0_object, 0x4634) {
    GT_STRUCT_BEGIN(Object_0885F1F0_object, 0x4634)
    GT_MEMBER(float, f4630, 0x4630);
};

GT_STRUCT(Object_0885F1F0_result, 0xc) {
    GT_STRUCT_BEGIN(Object_0885F1F0_result, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_0885F220, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F220, 0x4)
    GT_MEMBER(Ptr<Object_0885F220_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F220_0, 0x4638) {
    GT_STRUCT_BEGIN(Object_0885F220_0, 0x4638)
    GT_MEMBER(float, f4634, 0x4634);
};

GT_STRUCT(Object_0885F22C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F22C, 0x4)
    GT_MEMBER(Ptr<Object_0885F22C_object>, f0, 0x0);
};

GT_STRUCT(Object_0885F22C_object, 0x4638) {
    GT_STRUCT_BEGIN(Object_0885F22C_object, 0x4638)
    GT_MEMBER(float, f4634, 0x4634);
};

GT_STRUCT(Object_0885F22C_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_0885F22C_result, 0x1c)
    GT_MEMBER(float, offset_scale, 0x18);
};

GT_STRUCT(Object_0885F294, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F294, 0x4)
    GT_MEMBER(Ptr<Object_0885F294_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F294_0, 0x463c) {
    GT_STRUCT_BEGIN(Object_0885F294_0, 0x463c)
    GT_MEMBER(float, f4638, 0x4638);
};

GT_STRUCT(Object_0885F2A0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F2A0, 0x4)
    GT_MEMBER(Ptr<Object_0885F2A0_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F2A0_result, 0x463c) {
    GT_STRUCT_BEGIN(Object_0885F2A0_result, 0x463c)
    GT_MEMBER(float, f4638, 0x4638);
};

GT_STRUCT(Object_0885F2AC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F2AC, 0x4)
    GT_MEMBER(Ptr<Object_0885F2AC_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F2AC_inner, 0x463d) {
    GT_STRUCT_BEGIN(Object_0885F2AC_inner, 0x463d)
    GT_MEMBER(u8, f463C, 0x463c);
};

GT_STRUCT(Object_0885F2B8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F2B8, 0x4)
    GT_MEMBER(Ptr<Object_0885F2B8_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F2B8_result, 0x463d) {
    GT_STRUCT_BEGIN(Object_0885F2B8_result, 0x463d)
    GT_MEMBER(u8, f463C, 0x463c);
};

GT_STRUCT(Object_0885F2C4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F2C4, 0x4)
    GT_MEMBER(Ptr<Object_0885F2C4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F2C4_0, 0x4644) {
    GT_STRUCT_BEGIN(Object_0885F2C4_0, 0x4644)
    GT_MEMBER(float, f4640, 0x4640);
};

GT_STRUCT(Object_0885F2D0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F2D0, 0x4)
    GT_MEMBER(Ptr<Object_0885F2D0_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F2D0_0, 0x4648) {
    GT_STRUCT_BEGIN(Object_0885F2D0_0, 0x4648)
    GT_MEMBER(float, f4644, 0x4644);
};

GT_STRUCT(Object_0885F2DC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F2DC, 0x4)
    GT_MEMBER(Ptr<Object_0885F2DC_first>, f0, 0x0);
};

GT_STRUCT(Object_0885F2DC_first, 0x4648) {
    GT_STRUCT_BEGIN(Object_0885F2DC_first, 0x4648)
    GT_MEMBER(float, f4640, 0x4640);
    GT_MEMBER(float, f4644, 0x4644);
};

GT_STRUCT(Object_0885F2F0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F2F0, 0x4)
    GT_MEMBER(Ptr<Object_0885F2F0_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F2F0_0, 0x4651) {
    GT_STRUCT_BEGIN(Object_0885F2F0_0, 0x4651)
    GT_MEMBER(u8, f4650, 0x4650);
};

GT_STRUCT(Object_0885F300, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F300, 0x4)
    GT_MEMBER(Ptr<Object_0885F300_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F300_result, 0x4651) {
    GT_STRUCT_BEGIN(Object_0885F300_result, 0x4651)
    GT_MEMBER(u8, f4650, 0x4650);
};

GT_STRUCT(Object_0885F30C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F30C, 0x4)
    GT_MEMBER(Ptr<Object_0885F30C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F30C_0, 0x4652) {
    GT_STRUCT_BEGIN(Object_0885F30C_0, 0x4652)
    GT_MEMBER(u8, f4651, 0x4651);
};

GT_STRUCT(Object_0885F31C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F31C, 0x4)
    GT_MEMBER(Ptr<Object_0885F31C_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F31C_result, 0x4652) {
    GT_STRUCT_BEGIN(Object_0885F31C_result, 0x4652)
    GT_MEMBER(u8, f4651, 0x4651);
};

GT_STRUCT(Object_0885F328, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F328, 0x4)
    GT_MEMBER(Ptr<Object_0885F328_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F328_inner, 0x4653) {
    GT_STRUCT_BEGIN(Object_0885F328_inner, 0x4653)
    GT_MEMBER(u8, f4652, 0x4652);
};

GT_STRUCT(Object_0885F334, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F334, 0x4)
    GT_MEMBER(Ptr<Object_0885F334_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F334_result, 0x4653) {
    GT_STRUCT_BEGIN(Object_0885F334_result, 0x4653)
    GT_MEMBER(u8, f4652, 0x4652);
};

GT_STRUCT(Object_0885F340, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F340, 0x4)
    GT_MEMBER(Ptr<Object_0885F340_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F340_inner, 0x4654) {
    GT_STRUCT_BEGIN(Object_0885F340_inner, 0x4654)
    GT_MEMBER(u8, f4653, 0x4653);
};

GT_STRUCT(Object_0885F34C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F34C, 0x4)
    GT_MEMBER(Ptr<Object_0885F34C_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F34C_result, 0x4654) {
    GT_STRUCT_BEGIN(Object_0885F34C_result, 0x4654)
    GT_MEMBER(u8, f4653, 0x4653);
};

GT_STRUCT(Object_0885F358, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F358, 0x4)
    GT_MEMBER(Ptr<Object_0885F358_inner>, inner, 0x0);
};

GT_STRUCT(Object_0885F358_inner, 0x4655) {
    GT_STRUCT_BEGIN(Object_0885F358_inner, 0x4655)
    GT_MEMBER(u8, f4654, 0x4654);
};

GT_STRUCT(Object_0885F364, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F364, 0x4)
    GT_MEMBER(Ptr<Object_0885F364_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F364_result, 0x4655) {
    GT_STRUCT_BEGIN(Object_0885F364_result, 0x4655)
    GT_MEMBER(u8, f4654, 0x4654);
};

GT_STRUCT(Object_0885F378, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F378, 0x4)
    GT_MEMBER(Ptr<Object_0885F378_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F378_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885F378_0, 0x0)
};

GT_STRUCT(Object_0885F384, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F384, 0x4)
    GT_MEMBER(Ptr<Object_0885F384_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F384_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0885F384_0, 0x0)
};

GT_STRUCT(Object_0885F390, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F390, 0x4)
    GT_MEMBER(Ptr<Object_08866970>, held_object, 0x0);
};

GT_STRUCT(Object_0885F3AC, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F3AC, 0x4)
    GT_MEMBER(Ptr<Object_08866978>, f0, 0x0);
};

GT_STRUCT(Object_0885F3B8, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F3B8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0885F3C0, 0x4524) {
    GT_STRUCT_BEGIN(Object_0885F3C0, 0x4524)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
    GT_MEMBER(Object_088916C0, f3F80, 0x3f80);
    GT_MEMBER(Object_088D8B20_1, f4490, 0x4490);
    GT_MEMBER(Object_088D8F8C_1, holder, 0x44a0);
    GT_MEMBER(Object_088D8B20_1, four_fields, 0x44bc);
    GT_MEMBER(Object_088D8B20_1, held_members, 0x44cc);
    GT_MEMBER(Object_088D8CA8_1, shared_members, 0x44dc);
    GT_MEMBER(Object_0890EFC0, f4518, 0x4518);
};

GT_STRUCT(Object_0885F3C0_44E0, 0xc) {
    GT_STRUCT_BEGIN(Object_0885F3C0_44E0, 0xc)
    GT_MEMBER(Ptr<Object_0885F3C0_44E0_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0885F3C0_44E0_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0885F3C0_44E0_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0885F430, 0x4520) {
    GT_STRUCT_BEGIN(Object_0885F430, 0x4520)
    GT_MEMBER(Object_0890F1C0, shared_buffer, 0x4518);
};

GT_STRUCT(Object_0885F43C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F43C, 0x4)
    GT_MEMBER(Ptr<Object_0885F430>, f0, 0x0);
};

GT_STRUCT(Object_0885F444, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F444, 0x4)
    GT_MEMBER(Ptr<Object_08829FB8_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F460, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F460, 0x4)
    GT_MEMBER(Ptr<Object_08829F60_result>, f0, 0x0);
};

GT_STRUCT(Object_0885F46C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F46C, 0x4)
    GT_MEMBER(Ptr<Object_0885F46C_object>, owner, 0x0);
};

GT_STRUCT(Object_0885F550_slot, 0x18) {
    GT_STRUCT_BEGIN(Object_0885F550_slot, 0x18)
    GT_MEMBER(u8, kind, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, f12, 0x12);
};

GT_STRUCT(Object_0885F46C_object, 0x4588) {
    GT_STRUCT_BEGIN(Object_0885F46C_object, 0x4588)
    GT_MEMBER(u8, f5AA, 0x5aa);
    GT_MEMBER(Ptr<Object_08865F04_2>, worker, 0x5ac);
    GT_MEMBER(Ptr<Object_0885F46C_object_5B8>, f5B8, 0x5b8);
    GT_MEMBER(Object_0888E77C_2, f5CC, 0x5cc);
    GT_MEMBER(Object_08893664, f600, 0x600);
    GT_MEMBER(Object_0885F550_slot[8], f3E90, 0x3e90);
    GT_MEMBER(Ptr<Object_0885F46C_object_3F50>, f3F50, 0x3f50);
    GT_MEMBER(u32, f3FD4, 0x3fd4);
    GT_MEMBER(u8, f3FDB, 0x3fdb);
    GT_MEMBER(Object_08889CF0, f4584, 0x4584);
};

GT_STRUCT(Object_0885F46C_object_3F50, 0x80) {
    GT_STRUCT_BEGIN(Object_0885F46C_object_3F50, 0x80)
    GT_MEMBER(Ptr<Object_08861CB0_1>, f7C, 0x7c);
};

GT_STRUCT(Object_0885F46C_object_5B8, 0x38) {
    GT_STRUCT_BEGIN(Object_0885F46C_object_5B8, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0885F66C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F66C, 0x4)
    GT_MEMBER(Ptr<Object_0885F6EC_data>, f0, 0x0);
};

GT_STRUCT(Object_0885F66C_found, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F66C_found, 0x4)
    GT_MEMBER(Ptr<Object_0885F66C_found_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F66C_found_0, 0x38) {
    GT_STRUCT_BEGIN(Object_0885F66C_found_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0885F6EC_data, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885F6EC_data, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, handle, 0x5ac);
};

GT_STRUCT(Object_0885F6EC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F6EC_object, 0x4)
    GT_MEMBER(Ptr<Object_0885F6EC_table>, table, 0x0);
};

GT_STRUCT(Object_0885F6EC_table, 0x20) {
    GT_STRUCT_BEGIN(Object_0885F6EC_table, 0x20)
    GT_MEMBER(u32, target, 0x1c);
};

GT_STRUCT(Object_0885F77C_cursor, 0x19) {
    GT_STRUCT_BEGIN(Object_0885F77C_cursor, 0x19)
    GT_MEMBER(u8[20], children, 0x4);
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_0885F77C_node, 0x4139) {
    GT_STRUCT_BEGIN(Object_0885F77C_node, 0x4139)
    GT_MEMBER(u8, f4138, 0x4138);
};

GT_STRUCT(Object_0885F7F0, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F7F0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0885F80C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F80C, 0x4)
    GT_MEMBER(Ptr<Object_0885F80C_answer>, answer, 0x0);
};

GT_STRUCT(Object_0885F80C_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885F80C_answer, 0x5b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, handle, 0x5ac);
};

GT_STRUCT(Object_0885F82C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F82C, 0x4)
    GT_MEMBER(Ptr<Object_0885F82C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F82C_0, 0x5d8) {
    GT_STRUCT_BEGIN(Object_0885F82C_0, 0x5d8)
    GT_MEMBER(Object_08917E70, f5CC, 0x5cc);
};

GT_STRUCT(Object_0885F838, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F838, 0x4)
    GT_MEMBER(Ptr<Object_0885F838_0>, f0, 0x0);
};

GT_STRUCT(Object_0885F838_0, 0x5d8) {
    GT_STRUCT_BEGIN(Object_0885F838_0, 0x5d8)
    GT_MEMBER(Object_08917E80, f5CC, 0x5cc);
};

GT_STRUCT(Object_0885F844_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0885F844_1, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_0885F844_entry, 0x4160) {
    GT_STRUCT_BEGIN(Object_0885F844_entry, 0x4160)
    GT_MEMBER(u32, f4158, 0x4158);
    GT_MEMBER(u32, f415C, 0x415c);
};

GT_STRUCT(Object_0885FAA4_object, 0xc) {
    GT_STRUCT_BEGIN(Object_0885FAA4_object, 0xc)
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_0885FC2C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885FC2C, 0x4)
    GT_MEMBER(Ptr<Object_0885DDD8>, record, 0x0);
};

GT_STRUCT(Object_0885FC4C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885FC4C, 0x4)
    GT_MEMBER(Ptr<Object_0885FC4C_again>, f0, 0x0);
};

GT_STRUCT(Object_0885FC4C_again, 0x45b0) {
    GT_STRUCT_BEGIN(Object_0885FC4C_again, 0x45b0)
    GT_MEMBER(Ptr<Object_08865F04_2>, handle, 0x5ac);
    GT_MEMBER(Object_088F27F8, member, 0x45a4);
};

GT_STRUCT(Object_0885FCA4, 0x4) {
    GT_STRUCT_BEGIN(Object_0885FCA4, 0x4)
    GT_MEMBER(Ptr<Object_0885FCA4_0>, f0, 0x0);
};

GT_STRUCT(Object_0885FCA4_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0885FCA4_0, 0x5b0)
    GT_MEMBER(Ptr<Object_088D6AD0>, f5AC, 0x5ac);
};

GT_STRUCT(Object_0885FF1C, 0x4) {
    GT_STRUCT_BEGIN(Object_0885FF1C, 0x4)
    GT_MEMBER(Ptr<Object_0885FF1C_0>, f0, 0x0);
};

GT_STRUCT(Object_0885FF1C_record, 0x50) {
    GT_STRUCT_BEGIN(Object_0885FF1C_record, 0x50)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Ptr<Object_08866510>, f44, 0x44);
    GT_MEMBER(u32, key_high, 0x48);
};

GT_STRUCT(Object_0885FF1C_0, 0x4170) {
    GT_STRUCT_BEGIN(Object_0885FF1C_0, 0x4170)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
    GT_MEMBER(Object_0885FF1C_record[1], f4120, 0x4120);
};

GT_STRUCT(Object_0885FF1C_found, 0x10) {
    GT_STRUCT_BEGIN(Object_0885FF1C_found, 0x10)
    GT_MEMBER(Object_0881AFA0_1, car_parameter, 0x8);
};

GT_STRUCT(mCarObject, 0x1c) {
    GT_STRUCT_BEGIN(mCarObject, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08858C90_handle, member, 0x14);
};

}  // namespace gt::game
