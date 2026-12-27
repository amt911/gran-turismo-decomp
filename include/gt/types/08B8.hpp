// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B802B4_x, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B802B4_x, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B80324_pending, 0x0) {
    GT_STRUCT_BEGIN(Object_08B80324_pending, 0x0)
};

GT_STRUCT(Object_08B80324_reent, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B80324_reent, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B80438, 0x4) {
    GT_STRUCT_BEGIN(Object_08B80438, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B805F8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B805F8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B80668_text, 0x2) {
    GT_STRUCT_BEGIN(Object_08B80668_text, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B807FC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B807FC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B80990_rule_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B80990_rule_0, 0x1c)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(s32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B80990_rule, 0x34) {
    GT_STRUCT_BEGIN(Object_08B80990_rule, 0x34)
    GT_MEMBER(Object_08B80990_rule_0[1], f0, 0x0);
    GT_MEMBER(s32, f30, 0x30);
};

GT_STRUCT(Object_08B80C58_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B80C58_1, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B81378_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B81378_1, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0880D054_2, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32[1], f14, 0x14);
};

GT_STRUCT(Object_08B81488_1, 0xb) {
    GT_STRUCT_BEGIN(Object_08B81488_1, 0xb)
    GT_MEMBER(s8, f9, 0x9);
    GT_MEMBER(s8, fA, 0xa);
};

GT_STRUCT(Object_08B815E4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B815E4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B81630_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B81630_1, 0x18)
    GT_MEMBER(Ptr<Object_08B81630_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0880D054_2, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32[1], f14, 0x14);
};

GT_STRUCT(Object_08B81630_out_end, 0x4) {
    GT_STRUCT_BEGIN(Object_08B81630_out_end, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B81630_at_, 0x8) {
    GT_STRUCT_BEGIN(Object_08B81630_at_, 0x8)
    GT_MEMBER(Object_08B81630_out_end[1], f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B81B70_to, 0x4) {
    GT_STRUCT_BEGIN(Object_08B81B70_to, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B81B70_result_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08B81B70_result_v2, 0x18)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08B81B70_to, f14, 0x14);
};

GT_STRUCT(Object_08B81B70_zero, 0x18) {
    GT_STRUCT_BEGIN(Object_08B81B70_zero, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B81D9C_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08B81D9C_at_, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B81F40_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08B81F40_given, 0x0)
};

GT_STRUCT(Object_08B821A4_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B821A4_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B82318_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B82318_1, 0x14)
    GT_MEMBER(Ptr<Object_08B82318_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B82344, 0x4) {
    GT_STRUCT_BEGIN(Object_08B82344, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B82764_record, 0x40) {
    GT_STRUCT_BEGIN(Object_08B82764_record, 0x40)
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
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08B828AC_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B828AC_entry, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B82940_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B82940_entry, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B82A1C_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B82A1C_entry, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B82A70_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B82A70_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B82A70_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B82A70_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B82A70_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B82A70_entry, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B82AC4_entry, 0x24) {
    GT_STRUCT_BEGIN(Object_08B82AC4_entry, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B82B54_cell, 0x34) {
    GT_STRUCT_BEGIN(Object_08B82B54_cell, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
};

GT_STRUCT(Object_08B82B54_twin, 0x34) {
    GT_STRUCT_BEGIN(Object_08B82B54_twin, 0x34)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
};

GT_STRUCT(Object_08B82CCC_entry, 0x34) {
    GT_STRUCT_BEGIN(Object_08B82CCC_entry, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
};

GT_STRUCT(Object_08B82CCC_request, 0x34) {
    GT_STRUCT_BEGIN(Object_08B82CCC_request, 0x34)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
};

GT_STRUCT(Object_08B82DD4_channel, 0x34) {
    GT_STRUCT_BEGIN(Object_08B82DD4_channel, 0x34)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
};

GT_STRUCT(Object_08B82DD4_shadow, 0x34) {
    GT_STRUCT_BEGIN(Object_08B82DD4_shadow, 0x34)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u16, f30, 0x30);
    GT_MEMBER(u16, f32, 0x32);
};

GT_STRUCT(Object_08B82FFC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08B82FFC_table, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B83080_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B83080_entry, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B830D0_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08B830D0_record, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B83124_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08B83124_entry, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B83234_channel, 0x24) {
    GT_STRUCT_BEGIN(Object_08B83234_channel, 0x24)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B83234_row, 0x4) {
    GT_STRUCT_BEGIN(Object_08B83234_row, 0x4)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(s16, f2, 0x2);
};

GT_STRUCT(Object_08B83B50_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B83B50_2, 0x4)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(s16, f2, 0x2);
};

GT_STRUCT(Object_08B846C0_biased, 0x0) {
    GT_STRUCT_BEGIN(Object_08B846C0_biased, 0x0)
};

GT_STRUCT(Object_08B847A8_base, 0x0) {
    GT_STRUCT_BEGIN(Object_08B847A8_base, 0x0)
};

GT_STRUCT(Object_08B84B5C_2, 0x12e8) {
    GT_STRUCT_BEGIN(Object_08B84B5C_2, 0x12e8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
    GT_MEMBER(u32, f138, 0x138);
    GT_MEMBER(float, f13C, 0x13c);
    GT_MEMBER(u8, f255, 0x255);
    GT_MEMBER(u8, f25D, 0x25d);
    GT_MEMBER(u32, f278, 0x278);
    GT_MEMBER(u32, f27C, 0x27c);
    GT_MEMBER(u32, f12E0, 0x12e0);
    GT_MEMBER(u32, f12E4, 0x12e4);
};

GT_STRUCT(Object_08B84C34, 0x14) {
    GT_STRUCT_BEGIN(Object_08B84C34, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B84D4C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B84D4C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B84F9C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B84F9C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B84FAC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B84FAC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B85200, 0x4) {
    GT_STRUCT_BEGIN(Object_08B85200, 0x4)
    GT_MEMBER(Ptr<Object_08B85200_0>, f0, 0x0);
};

GT_STRUCT(Object_08B85200_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08B85200_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08B8522C, 0x24) {
    GT_STRUCT_BEGIN(Object_08B8522C, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08808608, f14, 0x14);
};

GT_STRUCT(Object_08B853DC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B853DC_object, 0x4)
    GT_MEMBER(Ptr<Object_08B853DC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B853DC_object_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B853DC_object_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B854DC, 0x10) {
    GT_STRUCT_BEGIN(Object_08B854DC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B85860_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B85860_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B858C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B858C8_1, 0x4)
    GT_MEMBER(Ptr<Object_08B858C8_table>, f0, 0x0);
};

GT_STRUCT(Object_08B858C8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B858C8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B858C8_table, 0x88) {
    GT_STRUCT_BEGIN(Object_08B858C8_table, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08B859C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B859C4_1, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08B85B5C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B85B5C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B85E00_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08B85E00_block, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0880D054_2, fC, 0xc);
};

GT_STRUCT(Object_08B85EB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B85EB8, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08B8634C_rep, 0xd) {
    GT_STRUCT_BEGIN(Object_08B8634C_rep, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B86708_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B86708_1, 0x4)
    GT_MEMBER(Ptr<Object_08B86708_held>, f0, 0x0);
};

GT_STRUCT(Object_08B86708_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08B86708_held, 0x4)
    GT_MEMBER(Ptr<Object_08B86708_held_0>, f0, 0x0);
};

GT_STRUCT(Object_08B86708_held_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B86708_held_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B867C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B867C8, 0x4)
    GT_MEMBER(Ptr<Object_08B867C8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B867C8_vtable, 0x124) {
    GT_STRUCT_BEGIN(Object_08B867C8_vtable, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08B86DFC_table, 0x160) {
    GT_STRUCT_BEGIN(Object_08B86DFC_table, 0x160)
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(u32, f15C, 0x15c);
};

GT_STRUCT(Object_08B87654, 0x24) {
    GT_STRUCT_BEGIN(Object_08B87654, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08808608, f14, 0x14);
};

GT_STRUCT(Object_08B87684, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B87684, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B87B60, 0x18) {
    GT_STRUCT_BEGIN(Object_08B87B60, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B87B60_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B87B60_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B87B60_1, 0x24)
    GT_MEMBER(Ptr<Object_08B87B60_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B87B60_1>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08808608, f14, 0x14);
};

GT_STRUCT(Object_08B87E9C, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B87E9C, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_08B87EA4, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B87EA4, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_08B87EAC, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B87EAC, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_08B87EB4, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B87EB4, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_08B87EBC, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B87EBC, 0xa0)
    GT_MEMBER(Object_089B8804, f84, 0x84);
};

GT_STRUCT(Object_08B87F7C, 0x114) {
    GT_STRUCT_BEGIN(Object_08B87F7C, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08B87F88, 0x104) {
    GT_STRUCT_BEGIN(Object_08B87F88, 0x104)
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
};

GT_STRUCT(Object_08B87F90, 0x104) {
    GT_STRUCT_BEGIN(Object_08B87F90, 0x104)
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
};

GT_STRUCT(Object_08B87F98, 0x104) {
    GT_STRUCT_BEGIN(Object_08B87F98, 0x104)
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
};

GT_STRUCT(Object_08B87FA0, 0x104) {
    GT_STRUCT_BEGIN(Object_08B87FA0, 0x104)
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
};

GT_STRUCT(Object_08B87FA8, 0x104) {
    GT_STRUCT_BEGIN(Object_08B87FA8, 0x104)
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
};

GT_STRUCT(Object_08B886C4_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B886C4_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B886C4_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08B886C4_member, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B887E4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B887E4, 0x4)
    GT_MEMBER(Ptr<Object_08B887E4_0>, f0, 0x0);
};

GT_STRUCT(Object_08B887E4_0, 0x118) {
    GT_STRUCT_BEGIN(Object_08B887E4_0, 0x118)
    GT_MEMBER(u32, f114, 0x114);
};

GT_STRUCT(Object_08B88858_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B88858_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B889D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B889D4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B88AB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B88AB0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B88B54, 0x18) {
    GT_STRUCT_BEGIN(Object_08B88B54, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B88BA0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B88BA0, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B88C8C, 0x18) {
    GT_STRUCT_BEGIN(Object_08B88C8C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B88DAC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B88DAC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B88F44, 0x4) {
    GT_STRUCT_BEGIN(Object_08B88F44, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08B89054, 0x4) {
    GT_STRUCT_BEGIN(Object_08B89054, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08B89188, 0x8d) {
    GT_STRUCT_BEGIN(Object_08B89188, 0x8d)
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_08B891EC, 0x10) {
    GT_STRUCT_BEGIN(Object_08B891EC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B891EC_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B891EC_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B89238, 0x20) {
    GT_STRUCT_BEGIN(Object_08B89238, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B89238_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08B89238_2, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B892A0, 0x20) {
    GT_STRUCT_BEGIN(Object_08B892A0, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B892A0_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08B892A0_1, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B896E4_narrow_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08B896E4_narrow_vector, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B896E4_wide_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08B896E4_wide_vector, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B896E4_1, 0x2e8) {
    GT_STRUCT_BEGIN(Object_08B896E4_1, 0x2e8)
    GT_MEMBER(Object_08B896E4_narrow_vector, f230, 0x230);
    GT_MEMBER(Object_08B896E4_wide_vector, f23C, 0x23c);
    GT_MEMBER(Object_08808608, f2D8, 0x2d8);
};

GT_STRUCT(Object_08B89D30_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B89D30_1, 0x14)
    GT_MEMBER(Object_08B89CD4, f4, 0x4);
};

GT_STRUCT(Object_08B89E7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B89E7C_1, 0x4)
    GT_MEMBER(Ptr<Object_08B89E7C_callee>, f0, 0x0);
};

GT_STRUCT(Object_08B89E7C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B89E7C_2, 0x4)
    GT_MEMBER(Ptr<Object_08B89E7C_object>, f0, 0x0);
};

GT_STRUCT(Object_08B89E7C_callee, 0x88) {
    GT_STRUCT_BEGIN(Object_08B89E7C_callee, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08B89E7C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B89E7C_object, 0x4)
    GT_MEMBER(Ptr<Object_08B89E7C_table>, f0, 0x0);
};

GT_STRUCT(Object_08B89E7C_table, 0x50) {
    GT_STRUCT_BEGIN(Object_08B89E7C_table, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08B8A03C_middle, 0x14) {
    GT_STRUCT_BEGIN(Object_08B8A03C_middle, 0x14)
    GT_MEMBER(Object_08808608, f4, 0x4);
};

GT_STRUCT(Object_08B8A284, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8A284, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8A600, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8A600, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8A624, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8A624, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8A8A8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8A8A8_1, 0x8)
    GT_MEMBER(Ptr<Object_08B8A8A8_element>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8A8A8_element, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8A8A8_element, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8A9E0, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8A9E0, 0x18)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8AA60, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8AA60, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8AA60_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8AA60_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8AF08, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8AF08, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8AF08_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8AF08_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8AFE8, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8AFE8, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8AFE8_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B8AFE8_1, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B0BC, 0x198) {
    GT_STRUCT_BEGIN(Object_08B8B0BC, 0x198)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
    GT_MEMBER(Object_08B8AFE8, f18, 0x18);
    GT_MEMBER(Object_08B8AFE8, f180, 0x180);
};

GT_STRUCT(Object_08B8B0BC_source, 0x14) {
    GT_STRUCT_BEGIN(Object_08B8B0BC_source, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B33C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8B33C_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B4A4, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8B4A4, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B4A4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8B4A4_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B4A4_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8B4A4_2, 0x10)
    GT_MEMBER(Ptr<u16>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8B630, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8B630, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B630_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08B8B630_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B7B4_source_tail, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8B7B4_source_tail, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8B7B4_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8B7B4_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B8B7B4_source_tail, f8, 0x8);
};

GT_STRUCT(Object_08B8B9E8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8B9E8_1, 0x18)
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8B9E8_s3, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8B9E8_s3, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8BC08_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8BC08_record, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088219F8, f8, 0x8);
};

GT_STRUCT(Object_08B8C42C, 0x88) {
    GT_STRUCT_BEGIN(Object_08B8C42C, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08B8C434, 0x88) {
    GT_STRUCT_BEGIN(Object_08B8C434, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_08B8C43C, 0x81) {
    GT_STRUCT_BEGIN(Object_08B8C43C, 0x81)
    GT_MEMBER(u8, f80, 0x80);
};

GT_STRUCT(Object_08B8C444, 0x81) {
    GT_STRUCT_BEGIN(Object_08B8C444, 0x81)
    GT_MEMBER(u8, f80, 0x80);
};

GT_STRUCT(Object_08B8C4A8, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B8C4A8, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B8C5DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8C5DC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8C838_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8C838_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8C838_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8C838_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8C838_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8C838_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8CA4C, 0x24) {
    GT_STRUCT_BEGIN(Object_08B8CA4C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B8CA4C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CA4C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CA4C_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CA4C_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CB18, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B8CB18, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B8CBD4, 0x24) {
    GT_STRUCT_BEGIN(Object_08B8CBD4, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B8CBD4_first_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CBD4_first_self, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CBD4_pending, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CBD4_pending, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CBD4_second_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CBD4_second_self, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CCF8, 0x24) {
    GT_STRUCT_BEGIN(Object_08B8CCF8, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B8CDC4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B8CDC4, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B8CDC4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CDC4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CE80, 0x24) {
    GT_STRUCT_BEGIN(Object_08B8CE80, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(s32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(s32, f20, 0x20);
};

GT_STRUCT(Object_08B8CE80_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CE80_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CE80_first_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CE80_first_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CE80_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8CE80_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8CF98, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8CF98, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8CF98_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8CF98_1, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8CFA8, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8CFA8, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8CFF0, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8CFF0, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8CFF0_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8CFF0_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8D028, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8D028, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8D028_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8D028_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8D028_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8D028_2, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8D1C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8D1C8, 0xc)
    GT_MEMBER(Ptr<Object_08B8CF98>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8CF98_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8D1C8_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8D1C8_1, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8D1C8_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8D1C8_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8D1C8_to, 0x2) {
    GT_STRUCT_BEGIN(Object_08B8D1C8_to, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8D388, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8D388, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B8D5D8_2, 0x0) {
    GT_STRUCT_BEGIN(Object_08B8D5D8_2, 0x0)
};

GT_STRUCT(Object_08B8D8B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8D8B4_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08B8D96C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8D96C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8DA64_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8DA64_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8DDF4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8DDF4, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08B8E338, 0x18) {
    GT_STRUCT_BEGIN(Object_08B8E338, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8E338_10>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08B8E338_14>, f14, 0x14);
};

GT_STRUCT(Object_08B8E338_10, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B8E338_10, 0xf0)
    GT_MEMBER(Object_08ACD404_1, f0, 0x0);
};

GT_STRUCT(Object_08B8E338_10_34, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8E338_10_34, 0x4)
    GT_MEMBER(Ptr<Object_08B8E338_10_34_0>, f0, 0x0);
};

GT_STRUCT(Object_08B8E338_10_34_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8E338_10_34_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8E338_10_38, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8E338_10_38, 0x4)
    GT_MEMBER(Ptr<Object_08B8E338_10_38_0>, f0, 0x0);
};

GT_STRUCT(Object_08B8E338_10_38_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8E338_10_38_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8E338_14, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8E338_14, 0xc)
    GT_MEMBER(Ptr<Object_08B8E338_14_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8E338_14_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8E338_14_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8E360, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8E360, 0x4)
    GT_MEMBER(Ptr<Object_08B8E360_table>, f0, 0x0);
};

GT_STRUCT(Object_08B8E360_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8E360_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8E500, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8E500, 0x4)
    GT_MEMBER(Ptr<Object_08B8E500_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B8E500_vtable, 0x34) {
    GT_STRUCT_BEGIN(Object_08B8E500_vtable, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08B8E65C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8E65C_1, 0x4)
    GT_MEMBER(Ptr<Object_08B8E65C_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B8E65C_vtable, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B8E65C_vtable, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B8E6C0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8E6C0, 0x4)
    GT_MEMBER(Ptr<Object_08B8E6C0_0>, f0, 0x0);
};

GT_STRUCT(Object_08B8E6C0_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8E6C0_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8E770, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8E770, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8E770_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8E770_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8E770_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8E770_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8E7A4_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8E7A4_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8EB80, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8EB80, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_0889DB2C>, fC, 0xc);
};

GT_STRUCT(Object_08B8EB80_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08B8EB80_table, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B8EBA4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8EBA4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8EBC4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8EBC4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8EBE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8EBE4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8ED98_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8ED98_block, 0x4)
    GT_MEMBER(Ptr<Object_08B8ED98_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B8ED98_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8ED98_vtable, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8F080_at_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8F080_at_record, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8F680_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08B8F680_4, 0x0)
};

GT_STRUCT(Object_08B8F81C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8F81C, 0xc)
    GT_MEMBER(Ptr<Object_08B8F680>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8F81C_end>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8F81C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F81C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8F81C_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F81C_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8F81C_destination, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F81C_destination, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8F81C_end, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F81C_end, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8F81C_first, 0x20) {
    GT_STRUCT_BEGIN(Object_08B8F81C_first, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B8F680, f10, 0x10);
};

GT_STRUCT(Object_08B8F81C_last, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F81C_last, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8F81C_shared_a_v3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8F81C_shared_a_v3, 0xc)
    GT_MEMBER(Ptr<Object_08B8F81C_shared_a_v3_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B8F81C_shared_a_v3_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F81C_shared_a_v3_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B8F81C_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F81C_source, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8F81C_shared_a_v3>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B8F81C_shared_a_v3>, fC, 0xc);
};

GT_STRUCT(Object_08B8FF64, 0x8) {
    GT_STRUCT_BEGIN(Object_08B8FF64, 0x8)
    GT_MEMBER(Ptr<Object_088E884C_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

}  // namespace gt::game
