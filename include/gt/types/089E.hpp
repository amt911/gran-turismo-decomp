// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089E008C, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E008C, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E008C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E008C_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_089E02C4_2, 0x20) {
    GT_STRUCT_BEGIN(Object_089E02C4_2, 0x20)
    GT_MEMBER(Ptr<Object_089A8C40_answer>, f0, 0x0);
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(s16, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089E0478, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E0478, 0x1b4)
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E04EC, 0x22c) {
    GT_STRUCT_BEGIN(Object_089E04EC, 0x22c)
    GT_MEMBER(u32, f228, 0x228);
};

GT_STRUCT(Object_089E0550_2, 0x8) {
    GT_STRUCT_BEGIN(Object_089E0550_2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089E0550_record, 0x10) {
    GT_STRUCT_BEGIN(Object_089E0550_record, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089E0570_1, 0xa70) {
    GT_STRUCT_BEGIN(Object_089E0570_1, 0xa70)
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f22C, 0x22c);
    GT_MEMBER(u32, f230, 0x230);
    GT_MEMBER(float, f234, 0x234);
    GT_MEMBER(u32, f240, 0x240);
    GT_MEMBER(u32, f244, 0x244);
    GT_MEMBER(float, f248, 0x248);
    GT_MEMBER(float, f24C, 0x24c);
    GT_MEMBER(float, f250, 0x250);
    GT_MEMBER(float, f254, 0x254);
    GT_MEMBER(float, f258, 0x258);
    GT_MEMBER(u8, f262, 0x262);
    GT_MEMBER(u32, f264, 0x264);
    GT_MEMBER(Object_089A90B4_1, f268, 0x268);
    GT_MEMBER(u8, fA68, 0xa68);
    GT_MEMBER(float[1], fA6C, 0xa6c);
};

GT_STRUCT(Object_089E0620_current, 0x16) {
    GT_STRUCT_BEGIN(Object_089E0620_current, 0x16)
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_089E0B3C_result, 0x10) {
    GT_STRUCT_BEGIN(Object_089E0B3C_result, 0x10)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089E0F48_reference, 0x16) {
    GT_STRUCT_BEGIN(Object_089E0F48_reference, 0x16)
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_089E0FEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E0FEC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E1058_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E1058_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E11A4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E11A4_3, 0x4)
    GT_MEMBER(Ptr<Object_089E11A4_object>, f0, 0x0);
};

GT_STRUCT(Object_089E11A4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089E11A4_object, 0x4)
    GT_MEMBER(Ptr<Object_089E11A4_table>, f0, 0x0);
};

GT_STRUCT(Object_089E11A4_table, 0x58) {
    GT_STRUCT_BEGIN(Object_089E11A4_table, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089E126C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E126C_3, 0x4)
    GT_MEMBER(Ptr<Object_089E126C_object>, f0, 0x0);
};

GT_STRUCT(Object_089E126C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089E126C_object, 0x4)
    GT_MEMBER(Ptr<Object_089E126C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_089E126C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089E126C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089E1674_1, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E1674_1, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E16E0_1, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E16E0_1, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E174C_1, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E174C_1, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E17B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E17B8_3, 0x4)
    GT_MEMBER(Ptr<Object_089E17B8_source>, f0, 0x0);
};

GT_STRUCT(Object_089E17B8_object, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E17B8_object, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E17B8_object_v2, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E17B8_object_v2, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E17B8_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089E17B8_source, 0x4)
    GT_MEMBER(Ptr<Object_089E17B8_source_0>, f0, 0x0);
};

GT_STRUCT(Object_089E17B8_source_0, 0x34) {
    GT_STRUCT_BEGIN(Object_089E17B8_source_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_089E1ABC, 0x22c) {
    GT_STRUCT_BEGIN(Object_089E1ABC, 0x22c)
    GT_MEMBER(u32, f224, 0x224);
    GT_MEMBER(u32, f228, 0x228);
};

GT_STRUCT(Object_089E1C08, 0x228) {
    GT_STRUCT_BEGIN(Object_089E1C08, 0x228)
    GT_MEMBER(u32, f224, 0x224);
};

GT_STRUCT(Object_089E1C90, 0x26c) {
    GT_STRUCT_BEGIN(Object_089E1C90, 0x26c)
    GT_MEMBER(Ptr<Object_089F177C_table>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(u32, f1A8, 0x1a8);
    GT_MEMBER(u32, f1AC, 0x1ac);
    GT_MEMBER(u32, f1B0, 0x1b0);
    GT_MEMBER(u32, f224, 0x224);
    GT_MEMBER(u32[8], f22C, 0x22c);
    GT_MEMBER(Object_089F3108_slot[8], f24C, 0x24c);
};

GT_STRUCT(Object_089E1F4C, 0x1d4) {
    GT_STRUCT_BEGIN(Object_089E1F4C, 0x1d4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Object_089ACCA0_1, fE8, 0xe8);
    GT_MEMBER(Object_089ACCA0_1, fF4, 0xf4);
    GT_MEMBER(Object_089ACCA0_3, f100, 0x100);
    GT_MEMBER(Object_089F9B34, f10C, 0x10c);
    GT_MEMBER(u32, f150, 0x150);
    GT_MEMBER(u32, f154, 0x154);
    GT_MEMBER(u32, f158, 0x158);
    GT_MEMBER(float, f160, 0x160);
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(float, f168, 0x168);
    GT_MEMBER(float, f16C, 0x16c);
    GT_MEMBER(u32, f170, 0x170);
    GT_MEMBER(u32, f180, 0x180);
    GT_MEMBER(u32, f184, 0x184);
    GT_MEMBER(u32, f188, 0x188);
    GT_MEMBER(u32, f18C, 0x18c);
    GT_MEMBER(u32, f190, 0x190);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1B0, 0x1b0);
    GT_MEMBER(u32, f1D0, 0x1d0);
};

GT_STRUCT(Object_089E2788_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E2788_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E2860_source_a_copy_pairs, 0x8) {
    GT_STRUCT_BEGIN(Object_089E2860_source_a_copy_pairs, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089E2860_source_b_copy_pairs, 0x8) {
    GT_STRUCT_BEGIN(Object_089E2860_source_b_copy_pairs, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089E2EE4_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089E2EE4_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089E30BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E30BC_3, 0x4)
    GT_MEMBER(Ptr<Object_089E30BC_entry>, f0, 0x0);
};

GT_STRUCT(Object_089E30BC_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_089E30BC_entry, 0x4)
    GT_MEMBER(Ptr<Object_089E30BC_table>, f0, 0x0);
};

GT_STRUCT(Object_089E30BC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_089E30BC_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089E3200, 0x4) {
    GT_STRUCT_BEGIN(Object_089E3200, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E3334_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E3334_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E35AC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E35AC_3, 0x4)
    GT_MEMBER(Ptr<Object_089E35AC_entry>, f0, 0x0);
};

GT_STRUCT(Object_089E35AC_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_089E35AC_entry, 0x4)
    GT_MEMBER(Ptr<Object_089E35AC_table>, f0, 0x0);
};

GT_STRUCT(Object_089E35AC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_089E35AC_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089E3AC0, 0x1bc) {
    GT_STRUCT_BEGIN(Object_089E3AC0, 0x1bc)
    GT_MEMBER(u32, f1AC, 0x1ac);
};

GT_STRUCT(Object_089E3AC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E3AC0_1, 0x4)
    GT_MEMBER(Ptr<Object_089E3AC0_table>, f0, 0x0);
};

GT_STRUCT(Object_089E3AC0_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089E3AC0_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E3C0C, 0x1b8) {
    GT_STRUCT_BEGIN(Object_089E3C0C, 0x1b8)
    GT_MEMBER(u32, f1A8, 0x1a8);
};

GT_STRUCT(Object_089E3C0C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E3C0C_1, 0x4)
    GT_MEMBER(Ptr<Object_089E3C0C_table>, f0, 0x0);
};

GT_STRUCT(Object_089E3C0C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089E3C0C_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E3D58, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E3D58, 0x1b4)
    GT_MEMBER(u32, f1A4, 0x1a4);
};

GT_STRUCT(Object_089E403C, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E403C, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E403C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E403C_1, 0x4)
    GT_MEMBER(Ptr<Object_089E403C_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089E403C_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089E403C_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E40F8, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E40F8, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E40F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E40F8_1, 0x4)
    GT_MEMBER(Ptr<Object_089E40F8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089E40F8_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089E40F8_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E41B4, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E41B4, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E41B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E41B4_1, 0x4)
    GT_MEMBER(Ptr<Object_089E41B4_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089E41B4_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089E41B4_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E44A4, 0x1e4) {
    GT_STRUCT_BEGIN(Object_089E44A4, 0x1e4)
    GT_MEMBER(u32, f1E0, 0x1e0);
};

GT_STRUCT(Object_089E4558, 0x1e8) {
    GT_STRUCT_BEGIN(Object_089E4558, 0x1e8)
    GT_MEMBER(u32, f1E4, 0x1e4);
};

GT_STRUCT(Object_089E4908, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089E4908, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_089E4908_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E4908_1, 0x4)
    GT_MEMBER(Ptr<Object_089E4908_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089E4908_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089E4908_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E4AEC, 0x28) {
    GT_STRUCT_BEGIN(Object_089E4AEC, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_089E4B34, 0x20) {
    GT_STRUCT_BEGIN(Object_089E4B34, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089E4BC4, 0x20) {
    GT_STRUCT_BEGIN(Object_089E4BC4, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089E4BC4_1, 0x20) {
    GT_STRUCT_BEGIN(Object_089E4BC4_1, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089E4D5C_1, 0x194) {
    GT_STRUCT_BEGIN(Object_089E4D5C_1, 0x194)
    GT_MEMBER(u32, f184, 0x184);
};

GT_STRUCT(Object_089E4D88_1, 0x198) {
    GT_STRUCT_BEGIN(Object_089E4D88_1, 0x198)
    GT_MEMBER(u32, f188, 0x188);
};

GT_STRUCT(Object_089E4DB4_1, 0x19c) {
    GT_STRUCT_BEGIN(Object_089E4DB4_1, 0x19c)
    GT_MEMBER(u32, f18C, 0x18c);
};

GT_STRUCT(Object_089E4E14, 0x164) {
    GT_STRUCT_BEGIN(Object_089E4E14, 0x164)
    GT_MEMBER(float, f154, 0x154);
    GT_MEMBER(float, f160, 0x160);
};

GT_STRUCT(Object_089E4E3C, 0x128) {
    GT_STRUCT_BEGIN(Object_089E4E3C, 0x128)
    GT_MEMBER(s16, f124, 0x124);
    GT_MEMBER(s16, f126, 0x126);
};

GT_STRUCT(Object_089E4E8C, 0x15c) {
    GT_STRUCT_BEGIN(Object_089E4E8C, 0x15c)
    GT_MEMBER(u32, f154, 0x154);
    GT_MEMBER(u32, f158, 0x158);
};

GT_STRUCT(Object_089E4EA0, 0x1a0) {
    GT_STRUCT_BEGIN(Object_089E4EA0, 0x1a0)
    GT_MEMBER(s32, f158, 0x158);
    GT_MEMBER(s32, f19C, 0x19c);
};

GT_STRUCT(Object_089E4EC8, 0x1a0) {
    GT_STRUCT_BEGIN(Object_089E4EC8, 0x1a0)
    GT_MEMBER(s32, f158, 0x158);
    GT_MEMBER(s32, f19C, 0x19c);
};

GT_STRUCT(Object_089E4EF0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089E4EF0_2, 0x4)
    GT_MEMBER(Ptr<Object_089E4EF0_2_0>, f0, 0x0);
};

GT_STRUCT(Object_089E4EF0_2_0, 0x11c) {
    GT_STRUCT_BEGIN(Object_089E4EF0_2_0, 0x11c)
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_089E4F44_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_089E4F44_2, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_089E5084_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089E5084_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E5084_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089E5084_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E5084_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089E5084_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E5190, 0x1dd) {
    GT_STRUCT_BEGIN(Object_089E5190, 0x1dd)
    GT_MEMBER(u8, f1DC, 0x1dc);
};

GT_STRUCT(Object_089E583C_given, 0x24) {
    GT_STRUCT_BEGIN(Object_089E583C_given, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089E583C_given_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_089E583C_given_v2, 0x10)
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
};

GT_STRUCT(Object_089E583C_record, 0x20) {
    GT_STRUCT_BEGIN(Object_089E583C_record, 0x20)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089E583C_record_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_089E583C_record_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089E583C_record_v3, 0x24) {
    GT_STRUCT_BEGIN(Object_089E583C_record_v3, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089E5AB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089E5AB0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E5D98_1, 0x16c) {
    GT_STRUCT_BEGIN(Object_089E5D98_1, 0x16c)
    GT_MEMBER(u32, f15C, 0x15c);
};

GT_STRUCT(Object_089E6218_flagged, 0xe4) {
    GT_STRUCT_BEGIN(Object_089E6218_flagged, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089E6460_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089E6460_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089E6520_source, 0x138) {
    GT_STRUCT_BEGIN(Object_089E6520_source, 0x138)
    GT_MEMBER(u32, f128, 0x128);
};

GT_STRUCT(Object_089E6758_record, 0x18) {
    GT_STRUCT_BEGIN(Object_089E6758_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089E7020_entry, 0x22) {
    GT_STRUCT_BEGIN(Object_089E7020_entry, 0x22)
    GT_MEMBER(u16, f20, 0x20);
};

GT_STRUCT(Object_089E716C_record, 0x22) {
    GT_STRUCT_BEGIN(Object_089E716C_record, 0x22)
    GT_MEMBER(s16, f20, 0x20);
};

GT_STRUCT(Object_089E778C_current, 0x10) {
    GT_STRUCT_BEGIN(Object_089E778C_current, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089E778C_current_v2, 0x0) {
    GT_STRUCT_BEGIN(Object_089E778C_current_v2, 0x0)
};

GT_STRUCT(Object_089E778C_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_089E778C_slot, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089E7A00_3, 0xc) {
    GT_STRUCT_BEGIN(Object_089E7A00_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089E7AF4_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_089E7AF4_entry, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089E8238_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_089E8238_record, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_089E8238_record_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_089E8238_record_v2, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089E82BC_record, 0x14) {
    GT_STRUCT_BEGIN(Object_089E82BC_record, 0x14)
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089E82BC_record_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_089E82BC_record_v2, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089E8340_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_089E8340_entry, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089E83A4_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_089E83A4_entry, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_089E8408_element, 0x1c) {
    GT_STRUCT_BEGIN(Object_089E8408_element, 0x1c)
    GT_MEMBER(u32[1], fC, 0xc);
};

GT_STRUCT(Object_089E8408_record, 0x14) {
    GT_STRUCT_BEGIN(Object_089E8408_record, 0x14)
    GT_MEMBER(Object_089E8408_current, f8, 0x8);
};

GT_STRUCT(Object_089E8408_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089E8408_source, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089E8894_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089E8894_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089E9620_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E9620_3, 0x4)
    GT_MEMBER(Ptr<Object_089E9620_object>, f0, 0x0);
};

GT_STRUCT(Object_089E9620_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089E9620_object, 0x4)
    GT_MEMBER(Ptr<Object_089E9620_table>, f0, 0x0);
};

GT_STRUCT(Object_089E9620_table, 0x40) {
    GT_STRUCT_BEGIN(Object_089E9620_table, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089E9AC8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089E9AC8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EA1C0_second_slot, 0x20) {
    GT_STRUCT_BEGIN(Object_089EA1C0_second_slot, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_089EA1C0_value, 0x1c) {
    GT_STRUCT_BEGIN(Object_089EA1C0_value, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089EA1C0_value_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_089EA1C0_value_v2, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089EB580_2, 0x40) {
    GT_STRUCT_BEGIN(Object_089EB580_2, 0x40)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(Object_089EBB00, 0x0) {
    GT_STRUCT_BEGIN(Object_089EBB00, 0x0)
};

GT_STRUCT(Object_089EBB00_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089EBB00_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EBC08, 0x0) {
    GT_STRUCT_BEGIN(Object_089EBC08, 0x0)
};

GT_STRUCT(Object_089EBC08_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089EBC08_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EBD10, 0x0) {
    GT_STRUCT_BEGIN(Object_089EBD10, 0x0)
};

GT_STRUCT(Object_089EBD10_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089EBD10_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EBE18, 0x154) {
    GT_STRUCT_BEGIN(Object_089EBE18, 0x154)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_089EBF78, 0x154) {
    GT_STRUCT_BEGIN(Object_089EBF78, 0x154)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_089EC038, 0x154) {
    GT_STRUCT_BEGIN(Object_089EC038, 0x154)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_089EC0F8, 0x154) {
    GT_STRUCT_BEGIN(Object_089EC0F8, 0x154)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_089EC1B8, 0x154) {
    GT_STRUCT_BEGIN(Object_089EC1B8, 0x154)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_089EC778, 0x24) {
    GT_STRUCT_BEGIN(Object_089EC778, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089EC788, 0x24) {
    GT_STRUCT_BEGIN(Object_089EC788, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089EC798, 0x20) {
    GT_STRUCT_BEGIN(Object_089EC798, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_089EC798_answer, 0x120) {
    GT_STRUCT_BEGIN(Object_089EC798_answer, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_089EC798_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089EC798_object, 0x4)
    GT_MEMBER(Ptr<Object_089EC798_answer>, f0, 0x0);
};

GT_STRUCT(Object_089ECAE0_source, 0x4) {
    GT_STRUCT_BEGIN(Object_089ECAE0_source, 0x4)
    GT_MEMBER(Ptr<Object_089ECAE0_source_0>, f0, 0x0);
};

GT_STRUCT(Object_089ECAE0_source_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_089ECAE0_source_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_089ECBAC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089ECBAC_1, 0x4)
    GT_MEMBER(Ptr<Object_089ECBAC_first>, f0, 0x0);
};

GT_STRUCT(Object_089ECBAC_first, 0x4) {
    GT_STRUCT_BEGIN(Object_089ECBAC_first, 0x4)
    GT_MEMBER(Ptr<Object_089ECBAC_first_0>, f0, 0x0);
};

GT_STRUCT(Object_089ECBAC_first_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_089ECBAC_first_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_089ECBAC_result, 0xc) {
    GT_STRUCT_BEGIN(Object_089ECBAC_result, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089ECD64_header, 0xc) {
    GT_STRUCT_BEGIN(Object_089ECD64_header, 0xc)
    GT_MEMBER(Object_08B60804, f8, 0x8);
};

GT_STRUCT(Object_089ECD64_header_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_089ECD64_header_v2, 0xc)
    GT_MEMBER(Object_08B60804, f8, 0x8);
};

GT_STRUCT(Object_089ECFE0, 0x3c) {
    GT_STRUCT_BEGIN(Object_089ECFE0, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_089ED0BC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089ED0BC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089ED504, 0x3c) {
    GT_STRUCT_BEGIN(Object_089ED504, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_089ED5E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089ED5E0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EDA28, 0x268) {
    GT_STRUCT_BEGIN(Object_089EDA28, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089EDA30_to, 0x10) {
    GT_STRUCT_BEGIN(Object_089EDA30_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089EDA30, 0xe70) {
    GT_STRUCT_BEGIN(Object_089EDA30, 0xe70)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f22C, 0x22c);
    GT_MEMBER(u32, f230, 0x230);
    GT_MEMBER(float, f234, 0x234);
    GT_MEMBER(u32[1], f238, 0x238);
    GT_MEMBER(u32, f23C, 0x23c);
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(Object_089EDA30_to, f264, 0x264);
    GT_MEMBER(u8, fA68, 0xa68);
    GT_MEMBER(u32, fE68, 0xe68);
    GT_MEMBER(u32, fE6C, 0xe6c);
};

GT_STRUCT(Object_089EDABC, 0x0) {
    GT_STRUCT_BEGIN(Object_089EDABC, 0x0)
};

GT_STRUCT(Object_089EDAC4, 0x0) {
    GT_STRUCT_BEGIN(Object_089EDAC4, 0x0)
};

GT_STRUCT(Object_089EDBD4, 0x260) {
    GT_STRUCT_BEGIN(Object_089EDBD4, 0x260)
    GT_MEMBER(float, f25C, 0x25c);
};

GT_STRUCT(Object_089EDBE8, 0x260) {
    GT_STRUCT_BEGIN(Object_089EDBE8, 0x260)
    GT_MEMBER(float, f25C, 0x25c);
};

GT_STRUCT(Object_089EDBFC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089EDBFC_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089EDBFC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089EDBFC_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EDBFC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089EDBFC_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EDC38_pair_value_add, 0x8) {
    GT_STRUCT_BEGIN(Object_089EDC38_pair_value_add, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089EDEDC_next, 0x8) {
    GT_STRUCT_BEGIN(Object_089EDEDC_next, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089EDEDC, 0xa70) {
    GT_STRUCT_BEGIN(Object_089EDEDC, 0xa70)
    GT_MEMBER(u32, f264, 0x264);
    GT_MEMBER(Object_089EDEDC_next, f268, 0x268);
    GT_MEMBER(u8, fA68, 0xa68);
    GT_MEMBER(float, fA6C, 0xa6c);
};

GT_STRUCT(Object_089EE028_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089EE028_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EE1E0_entry, 0x268) {
    GT_STRUCT_BEGIN(Object_089EE1E0_entry, 0x268)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_089EDA30_1, f8, 0x8);
};

GT_STRUCT(Object_089EE2E4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089EE2E4_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EE874_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089EE874_3, 0x4)
    GT_MEMBER(Ptr<Object_089EE874_held>, f0, 0x0);
};

GT_STRUCT(Object_089EE874_held, 0x4) {
    GT_STRUCT_BEGIN(Object_089EE874_held, 0x4)
    GT_MEMBER(Ptr<Object_089EE874_held_0>, f0, 0x0);
};

GT_STRUCT(Object_089EE874_held_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089EE874_held_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089EE874_target, 0x238) {
    GT_STRUCT_BEGIN(Object_089EE874_target, 0x238)
    GT_MEMBER(float, f234, 0x234);
};

GT_STRUCT(Object_089EE874_target_v2, 0x238) {
    GT_STRUCT_BEGIN(Object_089EE874_target_v2, 0x238)
    GT_MEMBER(float, f234, 0x234);
};

GT_STRUCT(Object_089EE95C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089EE95C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EE95C_record, 0x25c) {
    GT_STRUCT_BEGIN(Object_089EE95C_record, 0x25c)
    GT_MEMBER(float, f258, 0x258);
};

GT_STRUCT(Object_089EE95C_record_v2, 0x25c) {
    GT_STRUCT_BEGIN(Object_089EE95C_record_v2, 0x25c)
    GT_MEMBER(float, f258, 0x258);
};

GT_STRUCT(Object_089EEA4C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089EEA4C_3, 0x8)
    GT_MEMBER(Object_0881E0AC_3, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089EEA4C_array, 0x1c) {
    GT_STRUCT_BEGIN(Object_089EEA4C_array, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089EEA4C_current, 0x268) {
    GT_STRUCT_BEGIN(Object_089EEA4C_current, 0x268)
    GT_MEMBER(u32, f264, 0x264);
};

GT_STRUCT(Object_089EEA4C_out, 0x8) {
    GT_STRUCT_BEGIN(Object_089EEA4C_out, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089EEA4C_widget, 0x270) {
    GT_STRUCT_BEGIN(Object_089EEA4C_widget, 0x270)
    GT_MEMBER(Object_089EEA4C_out, f268, 0x268);
};

GT_STRUCT(Object_089EEA4C_x_number, 0x4) {
    GT_STRUCT_BEGIN(Object_089EEA4C_x_number, 0x4)
    GT_MEMBER(Ptr<Object_089EEA4C_x_number_0>, f0, 0x0);
};

GT_STRUCT(Object_089EEA4C_x_number_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089EEA4C_x_number_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089EEA4C_y_number, 0x4) {
    GT_STRUCT_BEGIN(Object_089EEA4C_y_number, 0x4)
    GT_MEMBER(Ptr<Object_089EEA4C_y_number_0>, f0, 0x0);
};

GT_STRUCT(Object_089EEA4C_y_number_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089EEA4C_y_number_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089EED04_array, 0x1c) {
    GT_STRUCT_BEGIN(Object_089EED04_array, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089EED04_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_089EED04_holder, 0x18)
    GT_MEMBER(Ptr<Object_089EDA30_1>, f14, 0x14);
};

GT_STRUCT(Object_089EED04_in, 0x8) {
    GT_STRUCT_BEGIN(Object_089EED04_in, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089EED04_object, 0x14) {
    GT_STRUCT_BEGIN(Object_089EED04_object, 0x14)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EED04_original, 0x270) {
    GT_STRUCT_BEGIN(Object_089EED04_original, 0x270)
    GT_MEMBER(u32, f264, 0x264);
    GT_MEMBER(Object_089EED04_in, f268, 0x268);
};

GT_STRUCT(Object_089EED04_out, 0x8) {
    GT_STRUCT_BEGIN(Object_089EED04_out, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089EED04_target, 0x270) {
    GT_STRUCT_BEGIN(Object_089EED04_target, 0x270)
    GT_MEMBER(Object_089EED04_out, f268, 0x268);
};

GT_STRUCT(Object_089EF1F4_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089EF1F4_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089EF570_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089EF570_3, 0x4)
    GT_MEMBER(Ptr<Object_089EF570_object>, f0, 0x0);
};

GT_STRUCT(Object_089EF570_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089EF570_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EF570_record, 0x234) {
    GT_STRUCT_BEGIN(Object_089EF570_record, 0x234)
    GT_MEMBER(u32, f230, 0x230);
};

GT_STRUCT(Object_089EF570_record_v2, 0x234) {
    GT_STRUCT_BEGIN(Object_089EF570_record_v2, 0x234)
    GT_MEMBER(u32, f230, 0x230);
};

GT_STRUCT(Object_089EF70C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089EF70C_3, 0x4)
    GT_MEMBER(Ptr<Object_089EF70C_object>, f0, 0x0);
};

GT_STRUCT(Object_089EF70C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089EF70C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089EF70C_record, 0x230) {
    GT_STRUCT_BEGIN(Object_089EF70C_record, 0x230)
    GT_MEMBER(u32, f22C, 0x22c);
};

GT_STRUCT(Object_089EF70C_record_v2, 0x230) {
    GT_STRUCT_BEGIN(Object_089EF70C_record_v2, 0x230)
    GT_MEMBER(u32, f22C, 0x22c);
};

GT_STRUCT(Object_089EFEB4, 0x248) {
    GT_STRUCT_BEGIN(Object_089EFEB4, 0x248)
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f238, 0x238);
};

}  // namespace gt::game
