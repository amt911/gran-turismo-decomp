// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08804628_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08804628_entry, 0x8)
    GT_MEMBER(Ptr<Object_08804628_entry>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08804628_handler>, f4, 0x4);
};

GT_STRUCT(Object_08804628_handler, 0xc) {
    GT_STRUCT_BEGIN(Object_08804628_handler, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08805238_code, 0x2) {
    GT_STRUCT_BEGIN(Object_08805238_code, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08805238_text, 0x15) {
    GT_STRUCT_BEGIN(Object_08805238_text, 0x15)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08805444_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08805444_holder, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088056F8, 0x4) {
    GT_STRUCT_BEGIN(Object_088056F8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08805D60, 0x4) {
    GT_STRUCT_BEGIN(Object_08805D60, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08805D9C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08805D9C_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08805D9C_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_08805D9C_cursor, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08805D9C, 0x1005c) {
    GT_STRUCT_BEGIN(Object_08805D9C, 0x1005c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_08805D9C_entry, fFD20, 0xfd20);
    GT_MEMBER(Object_08805D9C_cursor, f10050, 0x10050);
};

GT_STRUCT(Object_08805D9C_cell, 0x18) {
    GT_STRUCT_BEGIN(Object_08805D9C_cell, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08805D9C_row, 0x18) {
    GT_STRUCT_BEGIN(Object_08805D9C_row, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0880602C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880602C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880602C_made, 0x4) {
    GT_STRUCT_BEGIN(Object_0880602C_made, 0x4)
    GT_MEMBER(Ptr<Object_0880602C_made_table>, f0, 0x0);
};

GT_STRUCT(Object_0880602C_made_table, 0x88) {
    GT_STRUCT_BEGIN(Object_0880602C_made_table, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_0880602C_unit, 0x4) {
    GT_STRUCT_BEGIN(Object_0880602C_unit, 0x4)
    GT_MEMBER(Ptr<Object_0880602C_unit_table>, f0, 0x0);
};

GT_STRUCT(Object_0880602C_unit_table, 0xa0) {
    GT_STRUCT_BEGIN(Object_0880602C_unit_table, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_088061D8, 0x4) {
    GT_STRUCT_BEGIN(Object_088061D8, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_088062D0, 0x4) {
    GT_STRUCT_BEGIN(Object_088062D0, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08806384_holder, 0x10) {
    GT_STRUCT_BEGIN(Object_08806384_holder, 0x10)
    GT_MEMBER(Ptr<Object_08805D9C>, fC, 0xc);
};

GT_STRUCT(Object_08806384_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08806384_record, 0x20)
    GT_MEMBER(Ptr<Object_08806384_holder>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08805D9C>, f1C, 0x1c);
};

GT_STRUCT(Object_08806408_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08806408_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08806408_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08806408_record, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08806558_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08806558_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08806558_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08806558_entry, 0x20)
    GT_MEMBER(Ptr<Object_08806558_record>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08806558_entry>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08806558_record>, f1C, 0x1c);
};

GT_STRUCT(Object_08806558_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08806558_record, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08806558_table_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08806558_table_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08806628_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08806628_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08806628_block, 0x20) {
    GT_STRUCT_BEGIN(Object_08806628_block, 0x20)
    GT_MEMBER(Ptr<Object_08806628_inner>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08806628_record>, f1C, 0x1c);
};

GT_STRUCT(Object_08806628_inner, 0x10) {
    GT_STRUCT_BEGIN(Object_08806628_inner, 0x10)
    GT_MEMBER(Ptr<Object_08806628_record>, fC, 0xc);
};

GT_STRUCT(Object_08806628_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08806628_record, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08806730_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08806730_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08806730_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08806730_record, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088068B0_3, 0x20) {
    GT_STRUCT_BEGIN(Object_088068B0_3, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088068B0_holder, 0x20) {
    GT_STRUCT_BEGIN(Object_088068B0_holder, 0x20)
    GT_MEMBER(Ptr<Object_088068B0_table>, f18, 0x18);
    GT_MEMBER(Ptr<Object_088068B0_table>, f1C, 0x1c);
};

GT_STRUCT(Object_088068B0_record, 0x18) {
    GT_STRUCT_BEGIN(Object_088068B0_record, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088068B0_table, 0xf0) {
    GT_STRUCT_BEGIN(Object_088068B0_table, 0xf0)
    GT_MEMBER(Object_088068B0_record[10], f0, 0x0);
};

GT_STRUCT(Object_088068B0_table_C, 0xf0) {
    GT_STRUCT_BEGIN(Object_088068B0_table_C, 0xf0)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088068B0_target, 0x18) {
    GT_STRUCT_BEGIN(Object_088068B0_target, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8[4], fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08806C44_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08806C44_entry, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08806C44_object, 0x20) {
    GT_STRUCT_BEGIN(Object_08806C44_object, 0x20)
    GT_MEMBER(Ptr<Object_08806C44_entry>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08806C44_object>, f18, 0x18);
    GT_MEMBER(Ptr<Object_08806C44_entry>, f1C, 0x1c);
};

GT_STRUCT(Object_08806FA0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08806FA0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08806FA0_produced, 0x4) {
    GT_STRUCT_BEGIN(Object_08806FA0_produced, 0x4)
    GT_MEMBER(Ptr<Object_08806FA0_produced_0>, f0, 0x0);
};

GT_STRUCT(Object_08806FA0_produced_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08806FA0_produced_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08806FA0_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08806FA0_target, 0x4)
    GT_MEMBER(Ptr<Object_08806FA0_target_0>, f0, 0x0);
};

GT_STRUCT(Object_08806FA0_target_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_08806FA0_target_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_0880714C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880714C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880714C_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880714C_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_0880714C_table>, f0, 0x0);
};

GT_STRUCT(Object_0880714C_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_0880714C_owner, 0x4)
    GT_MEMBER(Ptr<Object_0880714C_owner_0>, f0, 0x0);
};

GT_STRUCT(Object_0880714C_owner_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_0880714C_owner_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_0880714C_table, 0x88) {
    GT_STRUCT_BEGIN(Object_0880714C_table, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_088085B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088085B8_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08808640_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08808640_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08808690_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08808690_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08808690_published, 0x24) {
    GT_STRUCT_BEGIN(Object_08808690_published, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0880881C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880881C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08808BC8_object, 0x0) {
    GT_STRUCT_BEGIN(Object_08808BC8_object, 0x0)
};

GT_STRUCT(Object_08808C48_object, 0x0) {
    GT_STRUCT_BEGIN(Object_08808C48_object, 0x0)
};

GT_STRUCT(Object_08808D54, 0x20c) {
    GT_STRUCT_BEGIN(Object_08808D54, 0x20c)
    GT_MEMBER(Ptr<Object_0880FA20_table>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_089BC7E4_model>, f3C, 0x3c);
    GT_MEMBER(Ptr<Object_089B8804>, f44, 0x44);
    GT_MEMBER(Ptr<Object_089B8F38>, f48, 0x48);
    GT_MEMBER(Ptr<Object_08808D54>, f4C, 0x4c);
    GT_MEMBER(Ptr<Object_08808D54>, f50, 0x50);
    GT_MEMBER(Ptr<Object_08808D54>, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(Object_0896E9F4_inner, f70, 0x70);
    GT_MEMBER(Ptr<Object_0896B0E4_result>, f80, 0x80);
    GT_MEMBER(Object_0896D850_children, f84, 0x84);
    GT_MEMBER(Object_0896AD58_slot, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(float, fAC, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fB8, 0xb8);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Ptr<Object_0896B0E4_result>, fE4, 0xe4);
    GT_MEMBER(Object_089B8F38, fE8, 0xe8);
    GT_MEMBER(Object_08A7CE50_1, f11C, 0x11c);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(s32, f128, 0x128);
    GT_MEMBER(u32, f134, 0x134);
    GT_MEMBER(Object_08993480_slot, f144, 0x144);
    GT_MEMBER(u8, f208, 0x208);
    GT_MEMBER(u8, f209, 0x209);
    GT_MEMBER(u8, f20A, 0x20a);
    GT_MEMBER(u8, f20B, 0x20b);
};

GT_STRUCT(Object_08808E60_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08808E60_2, 0x4)
    GT_MEMBER(Ptr<Object_08808E60_object>, f0, 0x0);
};

GT_STRUCT(Object_08808E60_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08808E60_object, 0x4)
    GT_MEMBER(Ptr<Object_08808E60_table>, f0, 0x0);
};

GT_STRUCT(Object_08808E60_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08808E60_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08808F2C_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08808F2C_2, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08808F2C_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08808F2C_vector, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08808F2C_sink, 0x1c) {
    GT_STRUCT_BEGIN(Object_08808F2C_sink, 0x1c)
    GT_MEMBER(Object_08808F2C_vector, f14, 0x14);
};

GT_STRUCT(Object_08809650, 0x4) {
    GT_STRUCT_BEGIN(Object_08809650, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08809650_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_08809650_cursor, 0xc)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088098AC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088098AC_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08809B8C, 0x11c) {
    GT_STRUCT_BEGIN(Object_08809B8C, 0x11c)
    GT_MEMBER(Ptr<Object_08809B8C_first>, f118, 0x118);
};

GT_STRUCT(Object_08809B8C_first, 0x18) {
    GT_STRUCT_BEGIN(Object_08809B8C_first, 0x18)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08809BB0, 0x120) {
    GT_STRUCT_BEGIN(Object_08809BB0, 0x120)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_08809BB0_record>, f118, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_08809BB0_1, 0x190) {
    GT_STRUCT_BEGIN(Object_08809BB0_1, 0x190)
    GT_MEMBER(Ptr<Object_08988F44_answer>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_089771F4>, f14, 0x14);
    GT_MEMBER(Object_089AFA10_2, f18, 0x18);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(Object_089B09CC_first_vector, f74, 0x74);
    GT_MEMBER(Object_089B09CC_second_vector, f80, 0x80);
    GT_MEMBER(Object_089B09CC_third_vector, f8C, 0x8c);
    GT_MEMBER(Ptr<Object_089AD0E0_entry>, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(Ptr<Object_08808D54>, fC0, 0xc0);
    GT_MEMBER(Ptr<Object_089AB114_1>, fC4, 0xc4);
    GT_MEMBER(Vector4, fC8, 0xc8);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(u8, fF8, 0xf8);
    GT_MEMBER(u8, fF9, 0xf9);
    GT_MEMBER(u8, fFA, 0xfa);
    GT_MEMBER(u8, fFB, 0xfb);
    GT_MEMBER(u8, fFC, 0xfc);
    GT_MEMBER(u8, fFD, 0xfd);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(float, f110, 0x110);
    GT_MEMBER(u8, f118, 0x118);
    GT_MEMBER(Ptr<Object_089E02C4_2>, f11C, 0x11c);
    GT_MEMBER(u8, f120, 0x120);
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(Object_08BFA998, f12C, 0x12c);
    GT_MEMBER(u8, f138, 0x138);
    GT_MEMBER(u32, f13C, 0x13c);
    GT_MEMBER(Object_08983F74_floats, f140, 0x140);
    GT_MEMBER(s8, f150, 0x150);
    GT_MEMBER(s8, f151, 0x151);
    GT_MEMBER(s8, f152, 0x152);
    GT_MEMBER(float, f170, 0x170);
    GT_MEMBER(float, f174, 0x174);
    GT_MEMBER(Object_089613A8, f178, 0x178);
};

GT_STRUCT(Object_08809BB0_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_08809BB0_record, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08809C08_1, 0x134) {
    GT_STRUCT_BEGIN(Object_08809C08_1, 0x134)
    GT_MEMBER(Object_08BF9054, f12C, 0x12c);
};

GT_STRUCT(Object_08809CA4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08809CA4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08809D10_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08809D10_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08809DFC_holder_object, 0x11c) {
    GT_STRUCT_BEGIN(Object_08809DFC_holder_object, 0x11c)
    GT_MEMBER(Ptr<Object_08809DFC_pair>, f118, 0x118);
};

GT_STRUCT(Object_08809DFC_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08809DFC_pair, 0x8)
    GT_MEMBER(Ptr<Object_0885F3AC>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08809E90_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08809E90_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08809E90_object, 0x11c) {
    GT_STRUCT_BEGIN(Object_08809E90_object, 0x11c)
    GT_MEMBER(Ptr<Object_08809E90_target>, f118, 0x118);
};

GT_STRUCT(Object_08809E90_target, 0x8) {
    GT_STRUCT_BEGIN(Object_08809E90_target, 0x8)
    GT_MEMBER(Ptr<Object_0885F3AC>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08809FDC, 0x3c) {
    GT_STRUCT_BEGIN(Object_08809FDC, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_0880A538, 0x3c) {
    GT_STRUCT_BEGIN(Object_0880A538, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_0880A62C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880A62C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880AA54, 0xc) {
    GT_STRUCT_BEGIN(Object_0880AA54, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0880AA94, 0x1c) {
    GT_STRUCT_BEGIN(Object_0880AA94, 0x1c)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32[4], fC, 0xc);
};

GT_STRUCT(Object_0880AB14, 0x1c) {
    GT_STRUCT_BEGIN(Object_0880AB14, 0x1c)
    GT_MEMBER(Ptr<Object_088936D4>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Ptr<Object_0880AB14_target>, f10, 0x10);
    GT_MEMBER(Object_088173AC, f14, 0x14);
};

GT_STRUCT(Object_0880AB14_target, 0xe4) {
    GT_STRUCT_BEGIN(Object_0880AB14_target, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0880ABAC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880ABAC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880AC18_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880AC18_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880AD64_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880AD64_object, 0xec)
    GT_MEMBER(Ptr<Object_0880AA54>, fE8, 0xe8);
};

GT_STRUCT(Object_0880AE0C_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880AE0C_object, 0xec)
    GT_MEMBER(Ptr<Object_0880AA94>, fE8, 0xe8);
};

GT_STRUCT(Object_0880B34C_inner, 0x8) {
    GT_STRUCT_BEGIN(Object_0880B34C_inner, 0x8)
    GT_MEMBER(Ptr<Object_0880B34C_allocated>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0880AE58, 0xf0) {
    GT_STRUCT_BEGIN(Object_0880AE58, 0xf0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Object_0880B34C_inner, fE8, 0xe8);
};

GT_STRUCT(Object_0880B0F8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B0F8_3, 0x4)
    GT_MEMBER(Ptr<Object_0880B0F8_object>, f0, 0x0);
};

GT_STRUCT(Object_0880B0F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B0F8_object, 0x4)
    GT_MEMBER(Ptr<Object_0880B0F8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0880B0F8_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0880B0F8_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0880B184, 0x1c) {
    GT_STRUCT_BEGIN(Object_0880B184, 0x1c)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32[4], fC, 0xc);
};

GT_STRUCT(Object_0880B2D8_holder, 0xec) {
    GT_STRUCT_BEGIN(Object_0880B2D8_holder, 0xec)
    GT_MEMBER(Ptr<Object_0880B184>, fE8, 0xe8);
};

GT_STRUCT(Object_0880B34C_allocated, 0x1c) {
    GT_STRUCT_BEGIN(Object_0880B34C_allocated, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32[4], fC, 0xc);
};

GT_STRUCT(Object_0880B41C_block, 0x1c) {
    GT_STRUCT_BEGIN(Object_0880B41C_block, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32[4], fC, 0xc);
};

GT_STRUCT(Object_0880B5D8, 0x8) {
    GT_STRUCT_BEGIN(Object_0880B5D8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0880BEB0_1>, f4, 0x4);
};

GT_STRUCT(Object_0880B5E8, 0x208) {
    GT_STRUCT_BEGIN(Object_0880B5E8, 0x208)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
    GT_MEMBER(u32, f200, 0x200);
    GT_MEMBER(u32, f204, 0x204);
};

GT_STRUCT(Object_0880B72C, 0x1e8) {
    GT_STRUCT_BEGIN(Object_0880B72C, 0x1e8)
    GT_MEMBER(Object_08869230, f30, 0x30);
};

GT_STRUCT(Object_0880B72C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B72C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880B750, 0x1e8) {
    GT_STRUCT_BEGIN(Object_0880B750, 0x1e8)
    GT_MEMBER(Object_08869220, f30, 0x30);
};

GT_STRUCT(Object_0880B750_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B750_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880B774, 0x1e8) {
    GT_STRUCT_BEGIN(Object_0880B774, 0x1e8)
    GT_MEMBER(Object_08869244, f30, 0x30);
};

GT_STRUCT(Object_0880B774_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B774_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_0880B780_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B780_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880B7EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B7EC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880B938_source, 0xf4) {
    GT_STRUCT_BEGIN(Object_0880B938_source, 0xf4)
    GT_MEMBER(s32, fF0, 0xf0);
};

GT_STRUCT(Object_0880D564_member, 0x8) {
    GT_STRUCT_BEGIN(Object_0880D564_member, 0x8)
    GT_MEMBER(Ptr<Object_0880C020>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_0880B9D0, 0xf0) {
    GT_STRUCT_BEGIN(Object_0880B9D0, 0xf0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Object_0880D564_member, fE8, 0xe8);
};

GT_STRUCT(Object_0880BA98, 0x1e8) {
    GT_STRUCT_BEGIN(Object_0880BA98, 0x1e8)
    GT_MEMBER(Object_0886978C, f30, 0x30);
};

GT_STRUCT(Object_0880BAD8, 0x1e8) {
    GT_STRUCT_BEGIN(Object_0880BAD8, 0x1e8)
    GT_MEMBER(Object_08869BB4, f30, 0x30);
};

GT_STRUCT(Object_0880BAD8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880BAD8_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_0880BAD8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880BAD8_2, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_0880BB38, 0x1e8) {
    GT_STRUCT_BEGIN(Object_0880BB38, 0x1e8)
    GT_MEMBER(Object_088693CC, f30, 0x30);
};

GT_STRUCT(Object_0880BB38_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880BB38_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_0880BB38_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880BB38_2, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_0880BB94, 0x1e8) {
    GT_STRUCT_BEGIN(Object_0880BB94, 0x1e8)
    GT_MEMBER(Object_08869B28, f30, 0x30);
};

GT_STRUCT(Object_0880BB94_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880BB94_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_0880BB94_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880BB94_2, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_0880BBF4, 0x1f5) {
    GT_STRUCT_BEGIN(Object_0880BBF4, 0x1f5)
    GT_MEMBER(Object_088693C4, f30, 0x30);
};

GT_STRUCT(Object_0880BD5C, 0x3c) {
    GT_STRUCT_BEGIN(Object_0880BD5C, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_0880BE34_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_0880BE34_owner, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_0880BEB0_1, 0x154) {
    GT_STRUCT_BEGIN(Object_0880BEB0_1, 0x154)
    GT_MEMBER(Ptr<Object_089F0B04>, f150, 0x150);
};

GT_STRUCT(Object_0880BEF8, 0x218) {
    GT_STRUCT_BEGIN(Object_0880BEF8, 0x218)
    GT_MEMBER(Object_0880B5D8, f28, 0x28);
    GT_MEMBER(Object_088697E8, f30, 0x30);
    GT_MEMBER(u32, f208, 0x208);
};

GT_STRUCT(Object_0880BF34, 0x218) {
    GT_STRUCT_BEGIN(Object_0880BF34, 0x218)
    GT_MEMBER(Object_0880B5D8, f28, 0x28);
    GT_MEMBER(Object_088697E8, f30, 0x30);
    GT_MEMBER(u32, f208, 0x208);
};

GT_STRUCT(Object_0880BFC8, 0x208) {
    GT_STRUCT_BEGIN(Object_0880BFC8, 0x208)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
    GT_MEMBER(u32, f200, 0x200);
    GT_MEMBER(u32, f204, 0x204);
};

GT_STRUCT(Object_0880C020, 0x204) {
    GT_STRUCT_BEGIN(Object_0880C020, 0x204)
    GT_MEMBER(Object_08869148, f30, 0x30);
    GT_MEMBER(u32, f200, 0x200);
};

GT_STRUCT(Object_0880C0AC, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0880C0AC, 0x1f4)
    GT_MEMBER(Object_08869148, f30, 0x30);
};

GT_STRUCT(Object_0880C0AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880C0AC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880C134_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880C134_object, 0xec)
    GT_MEMBER(Ptr<Object_0880C0AC>, fE8, 0xe8);
};

GT_STRUCT(Object_0880C1DC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880C1DC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880C1DC_target, 0xec) {
    GT_STRUCT_BEGIN(Object_0880C1DC_target, 0xec)
    GT_MEMBER(Ptr<Object_0880BA98>, fE8, 0xe8);
};

GT_STRUCT(Object_0880C2D4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880C2D4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880C2D4_scene_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880C2D4_scene_object, 0xec)
    GT_MEMBER(Ptr<Object_0880BBF4>, fE8, 0xe8);
};

GT_STRUCT(Object_0880C584, 0x20c) {
    GT_STRUCT_BEGIN(Object_0880C584, 0x20c)
    GT_MEMBER(Ptr<Object_08809BB0_1>, f200, 0x200);
    GT_MEMBER(u32, f204, 0x204);
    GT_MEMBER(u32, f208, 0x208);
};

GT_STRUCT(Object_0880C584_holder_release, 0x4) {
    GT_STRUCT_BEGIN(Object_0880C584_holder_release, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880C584_panel, 0x18) {
    GT_STRUCT_BEGIN(Object_0880C584_panel, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0880C584_view, 0x18) {
    GT_STRUCT_BEGIN(Object_0880C584_view, 0x18)
    GT_MEMBER(Ptr<Object_0880C584_view_14>, f14, 0x14);
};

GT_STRUCT(Object_0880C584_view_14, 0x0) {
    GT_STRUCT_BEGIN(Object_0880C584_view_14, 0x0)
};

GT_STRUCT(Object_0880C840_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0880C840_3, 0x8)
    GT_MEMBER(Ptr<Object_0880C840_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0880C840_object>, f4, 0x4);
};

GT_STRUCT(Object_0880C840_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0880C840_object, 0x4)
    GT_MEMBER(Ptr<Object_0880C840_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0880C840_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0880C840_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0880C840_owner, 0xec) {
    GT_STRUCT_BEGIN(Object_0880C840_owner, 0xec)
    GT_MEMBER(Ptr<Object_0880BB38>, fE8, 0xe8);
};

GT_STRUCT(Object_0880C9B8_3, 0xc) {
    GT_STRUCT_BEGIN(Object_0880C9B8_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_0880C9B8_third>, f8, 0x8);
};

GT_STRUCT(Object_0880C9B8_third, 0x4) {
    GT_STRUCT_BEGIN(Object_0880C9B8_third, 0x4)
    GT_MEMBER(Ptr<Object_0880C9B8_third_0>, f0, 0x0);
};

GT_STRUCT(Object_0880C9B8_third_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0880C9B8_third_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0880C9B8_unit, 0xec) {
    GT_STRUCT_BEGIN(Object_0880C9B8_unit, 0xec)
    GT_MEMBER(Ptr<Object_0880BB94>, fE8, 0xe8);
};

GT_STRUCT(Object_0880CB68_3, 0xc) {
    GT_STRUCT_BEGIN(Object_0880CB68_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_0880CB68_object2>, f8, 0x8);
};

GT_STRUCT(Object_0880CB68_buffer_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880CB68_buffer_object, 0xec)
    GT_MEMBER(Ptr<Object_0880BAD8>, fE8, 0xe8);
};

GT_STRUCT(Object_0880CB68_object2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880CB68_object2, 0x4)
    GT_MEMBER(Ptr<Object_0880CB68_object2_0>, f0, 0x0);
};

GT_STRUCT(Object_0880CB68_object2_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0880CB68_object2_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0880D278_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880D278_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880D278_holder, 0xec) {
    GT_STRUCT_BEGIN(Object_0880D278_holder, 0xec)
    GT_MEMBER(Ptr<Object_0880B774>, fE8, 0xe8);
};

GT_STRUCT(Object_0880D670, 0x3c) {
    GT_STRUCT_BEGIN(Object_0880D670, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_0880D744_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880D744_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880DB8C, 0xc) {
    GT_STRUCT_BEGIN(Object_0880DB8C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0880DBCC_first_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0880DBCC_first_slot, 0x4)
    GT_MEMBER(Ptr<Object_089D83F4>, f0, 0x0);
};

GT_STRUCT(Object_0880DBCC, 0x2d8) {
    GT_STRUCT_BEGIN(Object_0880DBCC, 0x2d8)
    GT_MEMBER(s8, fC, 0xc);
    GT_MEMBER(s8, fD, 0xd);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32[14], f24, 0x24);
    GT_MEMBER(Ptr<Object_0880E024_1>, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_0880E024_1>, f60, 0x60);
    GT_MEMBER(Ptr<Object_0880E024_1>, f64, 0x64);
    GT_MEMBER(Ptr<Object_0880E024_1>, f68, 0x68);
    GT_MEMBER(Ptr<Object_0880E024_1>, f6C, 0x6c);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(Ptr<Object_0880E024_1>, f8C, 0x8c);
    GT_MEMBER(Ptr<Object_0880E024_1>, f90, 0x90);
    GT_MEMBER(Ptr<Object_0880E024_1>, fD0, 0xd0);
    GT_MEMBER(Ptr<Object_0880E024_1>, fD4, 0xd4);
    GT_MEMBER(u32[10], fDC, 0xdc);
    GT_MEMBER(Ptr<Object_0880F6B0_flags>, f15C, 0x15c);
    GT_MEMBER(Object_0880DBCC_first_slot[5], f180, 0x180);
    GT_MEMBER(Object_08810010_entries, f218, 0x218);
    GT_MEMBER(Object_0880E0F8, f224, 0x224);
    GT_MEMBER(Ptr<Object_08811684_3>, f23C, 0x23c);
    GT_MEMBER(u32, f26C, 0x26c);
    GT_MEMBER(u32, f270, 0x270);
    GT_MEMBER(u32, f274, 0x274);
    GT_MEMBER(u32, f278, 0x278);
    GT_MEMBER(u32, f29C, 0x29c);
    GT_MEMBER(u32, f2A0, 0x2a0);
    GT_MEMBER(u32, f2A4, 0x2a4);
    GT_MEMBER(float, f2D4, 0x2d4);
};

GT_STRUCT(Object_0880DC94_flagged, 0xe4) {
    GT_STRUCT_BEGIN(Object_0880DC94_flagged, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0880DDC0_result, 0x10) {
    GT_STRUCT_BEGIN(Object_0880DDC0_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0880DE40, 0x9) {
    GT_STRUCT_BEGIN(Object_0880DE40, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0880DE48_194, 0xc) {
    GT_STRUCT_BEGIN(Object_0880DE48_194, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0880DE48_matrix, 0x24) {
    GT_STRUCT_BEGIN(Object_0880DE48_matrix, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0880DE48, 0x2a8) {
    GT_STRUCT_BEGIN(Object_0880DE48, 0x2a8)
    GT_MEMBER(Ptr<Object_08893730>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32[87], f24, 0x24);
    GT_MEMBER(u32[5], f180, 0x180);
    GT_MEMBER(Object_0880DE48_194[10], f194, 0x194);
    GT_MEMBER(u32, f210, 0x210);
    GT_MEMBER(Object_08B89338, f230, 0x230);
    GT_MEMBER(Object_08B893E8, f23C, 0x23c);
    GT_MEMBER(Object_0880DE48_matrix, f248, 0x248);
    GT_MEMBER(u32, f27C, 0x27c);
    GT_MEMBER(u32[4], f280, 0x280);
    GT_MEMBER(u32, f294, 0x294);
    GT_MEMBER(u32[4], f298, 0x298);
};

GT_STRUCT(Object_0880DE48_180, 0x58) {
    GT_STRUCT_BEGIN(Object_0880DE48_180, 0x58)
    GT_MEMBER(Ptr<Object_0880DE48_184>, f54, 0x54);
};

GT_STRUCT(Object_0880DE48_184, 0x58) {
    GT_STRUCT_BEGIN(Object_0880DE48_184, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0880DE48_18C, 0x58) {
    GT_STRUCT_BEGIN(Object_0880DE48_18C, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0880DE48_D4, 0x94) {
    GT_STRUCT_BEGIN(Object_0880DE48_D4, 0x94)
    GT_MEMBER(Ptr<Object_0880DE48_180>, f90, 0x90);
};

GT_STRUCT(Object_0880E024, 0x4) {
    GT_STRUCT_BEGIN(Object_0880E024, 0x4)
    GT_MEMBER(Ptr<Vector4>, f0, 0x0);
};

GT_STRUCT(Object_0880E024_1, 0x1c0) {
    GT_STRUCT_BEGIN(Object_0880E024_1, 0x1c0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(Object_08A75DB8[6], fEC, 0xec);
    GT_MEMBER(u32, f134, 0x134);
    GT_MEMBER(u32, f138, 0x138);
    GT_MEMBER(u32, f13C, 0x13c);
    GT_MEMBER(u32, f140, 0x140);
    GT_MEMBER(Object_08A0B050, f150, 0x150);
    GT_MEMBER(Object_089DE7D4_third, f190, 0x190);
    GT_MEMBER(float, f1B0, 0x1b0);
    GT_MEMBER(float, f1B4, 0x1b4);
    GT_MEMBER(u32, f1B8, 0x1b8);
    GT_MEMBER(u32, f1BC, 0x1bc);
};

GT_STRUCT(Object_0880E024_1_11C, 0xc) {
    GT_STRUCT_BEGIN(Object_0880E024_1_11C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0880E0F8_row, 0x310) {
    GT_STRUCT_BEGIN(Object_0880E0F8_row, 0x310)
    GT_MEMBER(Vector4[48], f0, 0x0);
    GT_MEMBER(Vector4[1], f300, 0x300);
};

GT_STRUCT(Object_0880E1E0, 0x268) {
    GT_STRUCT_BEGIN(Object_0880E1E0, 0x268)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_0880E024_1>, f9C, 0x9c);
    GT_MEMBER(Ptr<Object_0880E1E0_overlay>, fA0, 0xa0);
    GT_MEMBER(Object_08B4AD10_1, f248, 0x248);
};

GT_STRUCT(Object_0880E1E0_1_2288, 0x8) {
    GT_STRUCT_BEGIN(Object_0880E1E0_1_2288, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0880E1E0_1, 0x2290) {
    GT_STRUCT_BEGIN(Object_0880E1E0_1, 0x2290)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16[3736], f558, 0x558);
    GT_MEMBER(Object_0880E1E0_1_2288[1], f2288, 0x2288);
};

GT_STRUCT(Object_0880E1E0_overlay, 0xe4) {
    GT_STRUCT_BEGIN(Object_0880E1E0_overlay, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0880E400, 0x40) {
    GT_STRUCT_BEGIN(Object_0880E400, 0x40)
    GT_MEMBER(Ptr<Object_0880E024_1>, f3C, 0x3c);
};

GT_STRUCT(Object_0880E6EC, 0x240) {
    GT_STRUCT_BEGIN(Object_0880E6EC, 0x240)
    GT_MEMBER(Ptr<Object_0880E024_1>, f24, 0x24);
    GT_MEMBER(Ptr<Object_0880E024_1>, f38, 0x38);
    GT_MEMBER(u32, f23C, 0x23c);
};

GT_STRUCT(Object_0880E6EC_index, 0x2) {
    GT_STRUCT_BEGIN(Object_0880E6EC_index, 0x2)
};

GT_STRUCT(Object_0880EFB4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0880EFB4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880F0C0, 0x4) {
    GT_STRUCT_BEGIN(Object_0880F0C0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880F100_holder_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F100_holder_object, 0xec)
    GT_MEMBER(Ptr<Object_0880DB8C>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F1A8_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F1A8_object, 0xec)
    GT_MEMBER(Ptr<Object_0880DE40>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F1F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880F1F4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0880F1F4_owner, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F1F4_owner, 0xec)
    GT_MEMBER(Ptr<Object_0880F1F4_target>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F1F4_target, 0x294) {
    GT_STRUCT_BEGIN(Object_0880F1F4_target, 0x294)
    GT_MEMBER(u32, f290, 0x290);
};

GT_STRUCT(Object_0880F27C_answer, 0x9) {
    GT_STRUCT_BEGIN(Object_0880F27C_answer, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0880F27C_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F27C_object, 0xec)
    GT_MEMBER(Ptr<Object_0880F27C_answer>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F2C8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880F2C8_3, 0x4)
    GT_MEMBER(Ptr<Object_0880F2C8_object>, f0, 0x0);
};

GT_STRUCT(Object_0880F2C8_holder_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F2C8_holder_object, 0xec)
    GT_MEMBER(Ptr<Object_0880F2C8_member>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F2C8_member, 0x8) {
    GT_STRUCT_BEGIN(Object_0880F2C8_member, 0x8)
    GT_MEMBER(Ptr<Object_08893638>, f4, 0x4);
};

GT_STRUCT(Object_0880F2C8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0880F2C8_object, 0x4)
    GT_MEMBER(Ptr<Object_0880F2C8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0880F2C8_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0880F2C8_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0880F364_member, 0xd0) {
    GT_STRUCT_BEGIN(Object_0880F364_member, 0xd0)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_08808D54>, fC4, 0xc4);
    GT_MEMBER(Ptr<Object_08808D54>, fC8, 0xc8);
    GT_MEMBER(Ptr<Object_08808D54>, fCC, 0xcc);
};

GT_STRUCT(Object_0880F364_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F364_object, 0xec)
    GT_MEMBER(Ptr<Object_0880F364_member>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F470_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880F470_3, 0x4)
    GT_MEMBER(Ptr<Object_0880F470_value>, f0, 0x0);
};

GT_STRUCT(Object_0880F470_member, 0x2d8) {
    GT_STRUCT_BEGIN(Object_0880F470_member, 0x2d8)
    GT_MEMBER(float, f2D4, 0x2d4);
};

GT_STRUCT(Object_0880F470_member_v2, 0x2d8) {
    GT_STRUCT_BEGIN(Object_0880F470_member_v2, 0x2d8)
    GT_MEMBER(float, f2D4, 0x2d4);
};

GT_STRUCT(Object_0880F470_object, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F470_object, 0xec)
    GT_MEMBER(Ptr<Object_0880F470_member>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F470_object_v2, 0xec) {
    GT_STRUCT_BEGIN(Object_0880F470_object_v2, 0xec)
    GT_MEMBER(Ptr<Object_0880F470_member_v2>, fE8, 0xe8);
};

GT_STRUCT(Object_0880F470_value, 0x4) {
    GT_STRUCT_BEGIN(Object_0880F470_value, 0x4)
    GT_MEMBER(Ptr<Object_0880F470_value_0>, f0, 0x0);
};

GT_STRUCT(Object_0880F470_value_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0880F470_value_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0880F55C, 0xf0) {
    GT_STRUCT_BEGIN(Object_0880F55C, 0xf0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_0880FCD8_state>, fE8, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
};

GT_STRUCT(Object_0880F6B0_1, 0x114) {
    GT_STRUCT_BEGIN(Object_0880F6B0_1, 0x114)
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(u8, f108, 0x108);
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_0880F6B0_flags, 0xe4) {
    GT_STRUCT_BEGIN(Object_0880F6B0_flags, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0880F6B0_object, 0xe4) {
    GT_STRUCT_BEGIN(Object_0880F6B0_object, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0880FA20_table, 0x22c) {
    GT_STRUCT_BEGIN(Object_0880FA20_table, 0x22c)
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, f154, 0x154);
    GT_MEMBER(u32, f188, 0x188);
    GT_MEMBER(u32, f18C, 0x18c);
    GT_MEMBER(u32, f194, 0x194);
    GT_MEMBER(u32, f19C, 0x19c);
    GT_MEMBER(u32, f1A8, 0x1a8);
    GT_MEMBER(u32, f1AC, 0x1ac);
    GT_MEMBER(u32, f1B8, 0x1b8);
    GT_MEMBER(u32, f1D4, 0x1d4);
    GT_MEMBER(u32, f1D8, 0x1d8);
    GT_MEMBER(u32, f1F0, 0x1f0);
    GT_MEMBER(u32, f1F4, 0x1f4);
    GT_MEMBER(u32, f228, 0x228);
};

GT_STRUCT(Object_0880FC00_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0880FC00_3, 0x4)
    GT_MEMBER(Ptr<Object_0880FC00_object>, f0, 0x0);
};

GT_STRUCT(Object_0880FC00_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0880FC00_object, 0x4)
    GT_MEMBER(Ptr<Object_0880FC00_table>, f0, 0x0);
};

GT_STRUCT(Object_0880FC00_owner, 0xec) {
    GT_STRUCT_BEGIN(Object_0880FC00_owner, 0xec)
    GT_MEMBER(Ptr<Object_0880DE48>, fE8, 0xe8);
};

GT_STRUCT(Object_0880FC00_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0880FC00_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0880FCD8_state, 0x2d8) {
    GT_STRUCT_BEGIN(Object_0880FCD8_state, 0x2d8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f230, 0x230);
    GT_MEMBER(u32, f234, 0x234);
    GT_MEMBER(u32, f238, 0x238);
    GT_MEMBER(u32, f23C, 0x23c);
    GT_MEMBER(u32, f240, 0x240);
    GT_MEMBER(u32, f244, 0x244);
    GT_MEMBER(u32, f26C, 0x26c);
    GT_MEMBER(u32, f270, 0x270);
    GT_MEMBER(u32, f274, 0x274);
    GT_MEMBER(u32, f278, 0x278);
    GT_MEMBER(u32, f290, 0x290);
    GT_MEMBER(u32, f294, 0x294);
    GT_MEMBER(u16, f2C8, 0x2c8);
    GT_MEMBER(u16, f2CA, 0x2ca);
    GT_MEMBER(float, f2D4, 0x2d4);
};

}  // namespace gt::game
