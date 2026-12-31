// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A7004C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7004C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A7004C_held>, f0, 0x0);
};

GT_STRUCT(Object_08A7004C_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7004C_held, 0x4)
    GT_MEMBER(Ptr<Object_08A7004C_held_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7004C_held_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A7004C_held_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A700F0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A700F0_2, 0x4)
    GT_MEMBER(Ptr<Object_08A700F0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A700F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A700F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A700F0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A700F0_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A700F0_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A70258, 0x18) {
    GT_STRUCT_BEGIN(Object_08A70258, 0x18)
    GT_MEMBER(Ptr<Object_08A70258_result>, f14, 0x14);
};

GT_STRUCT(Object_08A70258_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08A70258_result, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A7028C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7028C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A703B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A703B8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A70424, 0x18) {
    GT_STRUCT_BEGIN(Object_08A70424, 0x18)
    GT_MEMBER(Ptr<Object_08A70424_object>, owner, 0x14);
};

GT_STRUCT(Object_08A70424_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A70424_object, 0x18)
    GT_MEMBER(Ptr<Object_08A70424_object_0>, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A70424_object_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A70424_object_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A704C8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A704C8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A704C8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A704C8_object_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A704C8_object_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A7051C_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_08A7051C_holder, 0x18)
    GT_MEMBER(u32, stream, 0x14);
};

GT_STRUCT(Object_08A705F8_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A705F8_3, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A705F8_first_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A705F8_first_object, 0x4)
    GT_MEMBER(Ptr<Object_08A705F8_first_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A705F8_first_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A705F8_first_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A705F8_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08A705F8_holder, 0x4)
    GT_MEMBER(Ptr<Object_08A705F8_holder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A705F8_holder_0, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A705F8_holder_0, 0xe0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A705F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A705F8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A705F8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A705F8_object_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A705F8_object_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A705F8_second_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A705F8_second_object, 0x4)
    GT_MEMBER(Ptr<Object_08A705F8_second_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A705F8_second_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A705F8_second_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A707F4_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A707F4_1, 0x28)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A70B74, 0x28) {
    GT_STRUCT_BEGIN(Object_08A70B74, 0x28)
    GT_MEMBER(u32, text, 0x18);
};

GT_STRUCT(Object_08A70B7C, 0x28) {
    GT_STRUCT_BEGIN(Object_08A70B7C, 0x28)
    GT_MEMBER(Ptr<Object_08A70B7C_old>, target, 0x14);
    GT_MEMBER(u32, text, 0x18);
};

GT_STRUCT(Object_08A70B7C_old, 0x4) {
    GT_STRUCT_BEGIN(Object_08A70B7C_old, 0x4)
    GT_MEMBER(Ptr<Object_08A70B7C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A70B7C_table, 0x120) {
    GT_STRUCT_BEGIN(Object_08A70B7C_table, 0x120)
    GT_MEMBER(u32, method, 0x11c);
};

GT_STRUCT(Object_08A70CE4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A70CE4_1, 0x18)
    GT_MEMBER(Ptr<Object_08A70CE4_source>, source, 0x14);
};

GT_STRUCT(Object_08A70CE4_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A70CE4_source, 0x4)
    GT_MEMBER(Ptr<Object_08A70CE4_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A70CE4_source_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A70CE4_source_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A70D40, 0x28) {
    GT_STRUCT_BEGIN(Object_08A70D40, 0x28)
    GT_MEMBER(Ptr<Object_08A70D40_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A71064_object>, node, 0x14);
    GT_MEMBER(Object_08C24AEC, buffer, 0x18);
    GT_MEMBER(u32, line_count, 0x24);
};

GT_STRUCT(Object_08A70D40_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A70D40_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A70D40_begin, 0x1) {
    GT_STRUCT_BEGIN(Object_08A70D40_begin, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08A70D9C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A70D9C, 0x18)
    GT_MEMBER(Ptr<Object_08A70D9C_result>, f14, 0x14);
};

GT_STRUCT(Object_08A70D9C_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08A70D9C_result, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A70E1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A70E1C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A70F80_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A70F80_object, 0x4)
    GT_MEMBER(Ptr<Object_08A70F80_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A70F80_object_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A70F80_object_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A71064_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A71064_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A71214_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A71214_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A71214, 0x20) {
    GT_STRUCT_BEGIN(Object_08A71214, 0x20)
    GT_MEMBER(Object_08A71214_slot, f14, 0x14);
    GT_MEMBER(Object_08C24A70, buffer, 0x18);
};

GT_STRUCT(Object_08A71294_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_08A71294_holder, 0x18)
    GT_MEMBER(u32, stream, 0x14);
};

GT_STRUCT(Object_08A71370_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A71370_3, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A71794_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08A71794_result, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A719F0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A719F0, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A71A68, 0x18) {
    GT_STRUCT_BEGIN(Object_08A71A68, 0x18)
    GT_MEMBER(Ptr<Object_08A71A68_0>, method_table, 0x0);
    GT_MEMBER(u32, status, 0x14);
};

GT_STRUCT(Object_08A71A68_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08A71A68_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08A71AB8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A71AB8, 0x18)
    GT_MEMBER(Ptr<Object_08A71AB8_0>, method_table, 0x0);
    GT_MEMBER(u32, status, 0x14);
};

GT_STRUCT(Object_08A71AB8_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A71AB8_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A71B00, 0x4) {
    GT_STRUCT_BEGIN(Object_08A71B00, 0x4)
    GT_MEMBER(Ptr<Object_08AA19C8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A71CF8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A71CF8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A71D64_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A71D64_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A71EC8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A71EC8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A71EC8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A71EC8_object_0, 0x120) {
    GT_STRUCT_BEGIN(Object_08A71EC8_object_0, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_08A71F1C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A71F1C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A71F1C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A71F1C_object_0, 0x124) {
    GT_STRUCT_BEGIN(Object_08A71F1C_object_0, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_08A7210C_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A7210C_3, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A7210C_builder, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7210C_builder, 0x4)
    GT_MEMBER(Ptr<Object_08A7210C_builder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7210C_builder_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A7210C_builder_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A724B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A724B4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A724B4_table>, f0, 0x0);
};

GT_STRUCT(Object_08A724B4_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A724B4_table, 0x10c)
    GT_MEMBER(u32, source_method, 0x108);
};

GT_STRUCT(Object_08A726B0, 0x24) {
    GT_STRUCT_BEGIN(Object_08A726B0, 0x24)
    GT_MEMBER(u32, items, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, frame_base, 0xc);
    GT_MEMBER(u32, index_top, 0x10);
    GT_MEMBER(u32, floor_base, 0x14);
    GT_MEMBER(u32, value_top, 0x18);
    GT_MEMBER(u32, count, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08A72758, 0x18) {
    GT_STRUCT_BEGIN(Object_08A72758, 0x18)
    GT_MEMBER(u32, start, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A72768, 0x10) {
    GT_STRUCT_BEGIN(Object_08A72768, 0x10)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(u32, start_index, 0xc);
};

GT_STRUCT(Object_08A72780, 0x4) {
    GT_STRUCT_BEGIN(Object_08A72780, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08A72790, 0xc) {
    GT_STRUCT_BEGIN(Object_08A72790, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A72798, 0xc) {
    GT_STRUCT_BEGIN(Object_08A72798, 0xc)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(u32, start_index, 0x8);
};

GT_STRUCT(Object_08A727B0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A727B0, 0x10)
    GT_MEMBER(u32, start, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A729A4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A729A4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A729F8_old, 0x4) {
    GT_STRUCT_BEGIN(Object_08A729F8_old, 0x4)
    GT_MEMBER(Ptr<Object_08A729F8_old_0>, f0, 0x0);
};

GT_STRUCT(Object_08A729F8_old_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08A729F8_old_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A72BD8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A72BD8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A72CF8_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A72CF8_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A72E44, 0x16) {
    GT_STRUCT_BEGIN(Object_08A72E44, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A72E54, 0x16) {
    GT_STRUCT_BEGIN(Object_08A72E54, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A7306C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7306C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A73298_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73298_1, 0x4)
    GT_MEMBER(Ptr<Object_08A73298_object>, f0, 0x0);
};

GT_STRUCT(Object_08A73298_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73298_object, 0x4)
    GT_MEMBER(Ptr<Object_08A73298_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A73298_object_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A73298_object_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A733AC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A733AC_2, 0x4)
    GT_MEMBER(Ptr<Object_08A733AC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A733AC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A733AC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A733AC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A733AC_object_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A733AC_object_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A73420_1, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73420_1, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A735A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A735A8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A735A8_box>, boxed_value, 0x0);
};

GT_STRUCT(Object_08A735A8_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A735A8_box, 0x4)
    GT_MEMBER(Ptr<Object_08A735A8_box_0>, f0, 0x0);
};

GT_STRUCT(Object_08A735A8_box_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A735A8_box_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A73628, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73628, 0x16)
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_08A736A8, 0x16) {
    GT_STRUCT_BEGIN(Object_08A736A8, 0x16)
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_08A736A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A736A8_3, 0x4)
    GT_MEMBER(u32, list, 0x0);
};

GT_STRUCT(Object_08A7372C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7372C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A737EC, 0x16) {
    GT_STRUCT_BEGIN(Object_08A737EC, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A738A8, 0x16) {
    GT_STRUCT_BEGIN(Object_08A738A8, 0x16)
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_08A738A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A738A8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A73A4C, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73A4C, 0x16)
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_08A73B50_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73B50_3, 0x4)
    GT_MEMBER(Ptr<Object_08A73B50_box>, boxed_value, 0x0);
};

GT_STRUCT(Object_08A73B50_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73B50_box, 0x4)
    GT_MEMBER(Ptr<Object_08A73B50_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A73B50_box_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A73B50_box_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A73BD0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73BD0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A73BD0_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A73BD0_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73BD0_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A73C54, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73C54, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A73C9C, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73C9C, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A73CE4, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73CE4, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A73D2C, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73D2C, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A73D84, 0x16) {
    GT_STRUCT_BEGIN(Object_08A73D84, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A73DDC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A73DDC, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A73E30, 0x18) {
    GT_STRUCT_BEGIN(Object_08A73E30, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A73E84_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73E84_3, 0x4)
    GT_MEMBER(Ptr<Object_08A73E84_box>, boxed_value, 0x0);
};

GT_STRUCT(Object_08A73E84_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73E84_box, 0x4)
    GT_MEMBER(Ptr<Object_08A73E84_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A73E84_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A73E84_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A73F04_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73F04_3, 0x4)
    GT_MEMBER(Ptr<Object_08A73F04_box>, boxed_value, 0x0);
};

GT_STRUCT(Object_08A73F04_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73F04_box, 0x4)
    GT_MEMBER(Ptr<Object_08A73F04_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A73F04_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A73F04_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A73F84_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73F84_3, 0x4)
    GT_MEMBER(Ptr<Object_08A73F84_box>, boxed_value, 0x0);
};

GT_STRUCT(Object_08A73F84_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A73F84_box, 0x4)
    GT_MEMBER(Ptr<Object_08A73F84_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A73F84_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A73F84_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A74004_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A74004_3, 0x4)
    GT_MEMBER(Ptr<Object_08A74004_box>, boxed_value, 0x0);
};

GT_STRUCT(Object_08A74004_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A74004_box, 0x4)
    GT_MEMBER(Ptr<Object_08A74004_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A74004_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A74004_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A74084, 0x16) {
    GT_STRUCT_BEGIN(Object_08A74084, 0x16)
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_08A74104, 0x16) {
    GT_STRUCT_BEGIN(Object_08A74104, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A742F8_1, 0x16) {
    GT_STRUCT_BEGIN(Object_08A742F8_1, 0x16)
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_08A74394_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A74394_1, 0x4)
    GT_MEMBER(Ptr<Object_08A74394_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08A74394_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A74394_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A74418, 0x24) {
    GT_STRUCT_BEGIN(Object_08A74418, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, held_value, 0x14);
};

GT_STRUCT(Object_08A746A8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A746A8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A746A8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A746A8_object_0, 0x64) {
    GT_STRUCT_BEGIN(Object_08A746A8_object_0, 0x64)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08A74758_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A74758_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7481C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A7481C_1, 0x18)
    GT_MEMBER(u32, member, 0x14);
};

GT_STRUCT(Object_08A74974, 0x24) {
    GT_STRUCT_BEGIN(Object_08A74974, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, script_function, 0x14);
};

GT_STRUCT(Object_08A74ABC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A74ABC_1, 0x4)
    GT_MEMBER(Ptr<Object_08A61584>, f0, 0x0);
};

GT_STRUCT(Object_08A74B34_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A74B34_1, 0x18)
    GT_MEMBER(Ptr<Object_08A74B34_holder>, holder, 0x14);
};

GT_STRUCT(Object_08A74B34_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_08A74B34_holder, 0x18)
    GT_MEMBER(Ptr<Object_08A74B34_item>, item, 0x14);
};

GT_STRUCT(Object_08A74B34_item, 0x8) {
    GT_STRUCT_BEGIN(Object_08A74B34_item, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A74E6C, 0x24) {
    GT_STRUCT_BEGIN(Object_08A74E6C, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, script_function, 0x14);
};

GT_STRUCT(Object_08A750A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A750A4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A61584>, f0, 0x0);
};

GT_STRUCT(Object_08A7531C, 0x24) {
    GT_STRUCT_BEGIN(Object_08A7531C, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, symbol, 0x14);
};

GT_STRUCT(Object_08A7531C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A7531C_1, 0x18)
    GT_MEMBER(Ptr<Object_08A7531C_1_14>, f14, 0x14);
};

GT_STRUCT(Object_08A7531C_1_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08A7531C_1_14, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A75410_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A75410_1, 0x4)
    GT_MEMBER(u32, cached_value, 0x0);
};

GT_STRUCT(Object_08A75410_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A75410_2, 0x4)
    GT_MEMBER(Ptr<Object_08A79DD4>, f0, 0x0);
};

GT_STRUCT(Object_08A7546C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7546C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A7A0D8>, f0, 0x0);
};

GT_STRUCT(Object_08A7546C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7546C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A755B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A755B4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A755B4_inner>, inner, 0x0);
};

GT_STRUCT(Object_08A755B4_inner, 0x8) {
    GT_STRUCT_BEGIN(Object_08A755B4_inner, 0x8)
    GT_MEMBER(Ptr<u8>, suffix, 0x4);
};

GT_STRUCT(Object_08A755B4_t3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A755B4_t3, 0x4)
    GT_MEMBER(u32, owned_block, 0x0);
};

GT_STRUCT(Object_08A75738_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A75738_1, 0x4)
    GT_MEMBER(Ptr<Object_08A75738_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08A75738_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75738_1_0, 0x8)
    GT_MEMBER(Ptr<u8>, f4, 0x4);
};

GT_STRUCT(Object_08A759BC, 0x8) {
    GT_STRUCT_BEGIN(Object_08A759BC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A759E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A759E0_1, 0x4)
    GT_MEMBER(Ptr<u32>, symbols, 0x0);
};

GT_STRUCT(Object_08A75A14_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75A14_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A75A44, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75A44, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A75A44_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75A44_second, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A75A54_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75A54_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A75AE0, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75AE0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A75B38, 0xc) {
    GT_STRUCT_BEGIN(Object_08A75B38, 0xc)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_08A75BDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08A75BDC, 0xc)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_08A75C80, 0xc) {
    GT_STRUCT_BEGIN(Object_08A75C80, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A75C80_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75C80_1, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A75D04_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75D04_1, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A75D88_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75D88_1, 0x8)
    GT_MEMBER(Ptr<Object_08A6A23C_1>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A75DB8_element, 0x8) {
    GT_STRUCT_BEGIN(Object_08A75DB8_element, 0x8)
    GT_MEMBER(Object_08B89054_1, name_string, 0x4);
};

GT_STRUCT(Object_08A75ED8, 0xc) {
    GT_STRUCT_BEGIN(Object_08A75ED8, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(Ptr<u32>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08A760B4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A760B4_1, 0x8)
    GT_MEMBER(Ptr<Object_08A6A23C_1>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A76330_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A76330_1, 0x4)
    GT_MEMBER(Ptr<s8>, text, 0x0);
};

GT_STRUCT(Object_08A76330_length, 0x0) {
    GT_STRUCT_BEGIN(Object_08A76330_length, 0x0)
};

GT_STRUCT(Object_08A76330_length_v2, 0x0) {
    GT_STRUCT_BEGIN(Object_08A76330_length_v2, 0x0)
};

GT_STRUCT(Object_08A76330_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_08A76330_rep, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A76330_rep_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_08A76330_rep_v2, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A76764, 0x8) {
    GT_STRUCT_BEGIN(Object_08A76764, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08A7677C_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7677C_owner, 0x4)
    GT_MEMBER(Ptr<Object_08A7677C_table>, table, 0x0);
};

GT_STRUCT(Object_08A7677C_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A7677C_table, 0x10c)
    GT_MEMBER(u32, target, 0x108);
};

GT_STRUCT(Object_08A76A3C, 0x8) {
    GT_STRUCT_BEGIN(Object_08A76A3C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08A76A54, 0x8) {
    GT_STRUCT_BEGIN(Object_08A76A54, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08A76A74, 0x8) {
    GT_STRUCT_BEGIN(Object_08A76A74, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08A76ACC, 0x14) {
    GT_STRUCT_BEGIN(Object_08A76ACC, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A76B04, 0x14) {
    GT_STRUCT_BEGIN(Object_08A76B04, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A76E3C_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08A76E3C_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A76E3C_10, 0xc) {
    GT_STRUCT_BEGIN(Object_08A76E3C_10, 0xc)
    GT_MEMBER(Ptr<Object_08B5F174>, f8, 0x8);
};

GT_STRUCT(Object_08A76E3C_cls, 0x4) {
    GT_STRUCT_BEGIN(Object_08A76E3C_cls, 0x4)
    GT_MEMBER(Ptr<Object_08A76E3C_cls_0>, f0, 0x0);
};

GT_STRUCT(Object_08A76E3C_cls_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A76E3C_cls_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A76E88, 0x14) {
    GT_STRUCT_BEGIN(Object_08A76E88, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A76E94_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A76E94_3, 0x4)
    GT_MEMBER(Ptr<Object_08A7F3D0_next>, f0, 0x0);
};

GT_STRUCT(Object_08A76E94_result_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A76E94_result_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A76E94_result_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A76E94_result_v2_0, 0x120) {
    GT_STRUCT_BEGIN(Object_08A76E94_result_v2_0, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_08A76EF0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A76EF0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A76EF0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A76EF0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A76EF0_table, 0x10)
    GT_MEMBER(u32, target, 0xc);
};

GT_STRUCT(Object_08A76F20_current, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A76F20_current, 0x3c)
    GT_MEMBER(Ptr<Object_08A76F20_parent>, parent, 0x38);
};

GT_STRUCT(Object_08A76F20_parent, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A76F20_parent, 0x3c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A76F20_parent>, f38, 0x38);
};

GT_STRUCT(Object_08A77020_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77020_1, 0x4)
    GT_MEMBER(Ptr<Object_08A77020_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A77020_vtable, 0xb4) {
    GT_STRUCT_BEGIN(Object_08A77020_vtable, 0xb4)
    GT_MEMBER(u32, method, 0x78);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
};

GT_STRUCT(Object_08A77148, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77148, 0x4)
    GT_MEMBER(Ptr<Object_08A77148_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A77148_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A77148_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A77148_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77148_1, 0x4)
    GT_MEMBER(Ptr<Object_08A77148_object>, f0, 0x0);
};

GT_STRUCT(Object_08A77148_found, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77148_found, 0x4)
    GT_MEMBER(Ptr<Object_08A77148_found_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A77148_found_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A77148_found_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A77148_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77148_object, 0x4)
    GT_MEMBER(Ptr<Object_08A77148_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A77148_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A77148_object_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A77444, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77444, 0x4)
    GT_MEMBER(Ptr<Object_08A77444_object>, f0, 0x0);
};

GT_STRUCT(Object_08A77444_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77444_1, 0x4)
    GT_MEMBER(Ptr<Object_08A77444_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08A77444_1_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08A77444_1_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A77444_object, 0x10) {
    GT_STRUCT_BEGIN(Object_08A77444_object, 0x10)
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
};

GT_STRUCT(Object_08A774B0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A774B0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A774B0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A774B0_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A774B0_object_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A7758C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7758C_1, 0x4)
    GT_MEMBER(u32, self, 0x0);
};

GT_STRUCT(Object_08A7758C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7758C_3, 0x4)
    GT_MEMBER(u32, name, 0x0);
};

GT_STRUCT(Object_08A7761C_handle, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7761C_handle, 0x4)
    GT_MEMBER(Ptr<Object_08A7761C_handle_0>, f0, 0x0);
};

GT_STRUCT(Object_08A7761C_handle_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08A7761C_handle_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A777CC_object, 0x30) {
    GT_STRUCT_BEGIN(Object_08A777CC_object, 0x30)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A7788C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7788C_3, 0x4)
    GT_MEMBER(u32, name, 0x0);
};

GT_STRUCT(Object_08A77940_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A77940_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A77940_table, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A77940_table, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A77940_table_v2, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A77940_table_v2, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A77940_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77940_target, 0x4)
    GT_MEMBER(Ptr<Object_08A77940_table>, f0, 0x0);
};

GT_STRUCT(Object_08A77940_target_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77940_target_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A77940_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_08A77940_target_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77940_target_v3, 0x4)
    GT_MEMBER(Ptr<Object_08A77940_target_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A77940_target_v3_0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A77940_target_v3_0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A77CEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77CEC_1, 0x4)
    GT_MEMBER(Ptr<Object_08A61584>, f0, 0x0);
};

GT_STRUCT(Object_08A77D80, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77D80, 0x4)
    GT_MEMBER(Ptr<Object_08A77D80_0>, f0, 0x0);
};

GT_STRUCT(Object_08A77D80_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08A77D80_0, 0xa4)
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08A77D80_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A77D80_1, 0x4)
    GT_MEMBER(u32, item, 0x0);
};

GT_STRUCT(Object_08A77D80_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08A77D80_member, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A77D80_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08A77D80_record, 0x18)
    GT_MEMBER(Ptr<Object_08A77D80_member>, member, 0x14);
};

GT_STRUCT(Object_08A7805C_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08A7805C_block, 0xc)
    GT_MEMBER(Ptr<Object_08B5F174>, f8, 0x8);
};

GT_STRUCT(Object_08A781D4_src_block, 0x18) {
    GT_STRUCT_BEGIN(Object_08A781D4_src_block, 0x18)
    GT_MEMBER(u32, subtree, 0x8);
    GT_MEMBER(Ptr<Object_089BA6E8_2>, key, 0x14);
};

GT_STRUCT(Object_08A782D8_header, 0x18) {
    GT_STRUCT_BEGIN(Object_08A782D8_header, 0x18)
    GT_MEMBER(u32, subtree, 0x8);
    GT_MEMBER(Ptr<Object_089BA6E8_2>, f14, 0x14);
};

GT_STRUCT(Object_08A783B4_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A783B4_1, 0x14)
    GT_MEMBER(Ptr<Object_089BA6E8_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A783B4_first>, f10, 0x10);
};

GT_STRUCT(Object_08A783B4_first, 0x18) {
    GT_STRUCT_BEGIN(Object_08A783B4_first, 0x18)
    GT_MEMBER(u32, link, 0x8);
    GT_MEMBER(Ptr<Object_089BA6E8_2>, f14, 0x14);
};

GT_STRUCT(Object_08A7858C_second_operand, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7858C_second_operand, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7858C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A7858C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08A7858C_second_operand, f4, 0x4);
};

GT_STRUCT(Object_08A7858C_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08A7858C_table, 0x40)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A7858C_table>, f38, 0x38);
    GT_MEMBER(u32[1], f3C, 0x3c);
};

GT_STRUCT(Object_08A78A4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78A4C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A78A4C_source>, source, 0x0);
};

GT_STRUCT(Object_08A78A4C_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78A4C_source, 0x4)
    GT_MEMBER(Ptr<Object_08A78A4C_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A78A4C_source_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08A78A4C_source_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A78B20_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78B20_1, 0x4)
    GT_MEMBER(Ptr<Object_08A78B20_owner>, f0, 0x0);
};

GT_STRUCT(Object_08A78B20_owner, 0x8) {
    GT_STRUCT_BEGIN(Object_08A78B20_owner, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A78B84_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78B84_1, 0x4)
    GT_MEMBER(Ptr<Object_08A78B84_owner>, owner, 0x0);
};

GT_STRUCT(Object_08A78B84_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08A78B84_owner, 0xc)
    GT_MEMBER(u32, weak_count, 0x8);
};

GT_STRUCT(Object_08A78BE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78BE8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A78BE8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A78BE8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78BE8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A78BE8_table>, f0, 0x0);
};

GT_STRUCT(Object_08A78BE8_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08A78BE8_table, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A78C6C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78C6C_1, 0x4)
    GT_MEMBER(u32, self, 0x0);
};

GT_STRUCT(Object_08A78D20_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78D20_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A78D84_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78D84_1, 0x4)
    GT_MEMBER(u32, self, 0x0);
};

GT_STRUCT(Object_08A78E6C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78E6C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A78E6C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A78E6C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78E6C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A78E6C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A78E6C_object_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A78E6C_object_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A78EE0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78EE0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A78F54_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78F54_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A78FCC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78FCC_1, 0x4)
    GT_MEMBER(Ptr<Object_08A78FCC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A78FCC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A78FCC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A78FCC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A78FCC_object_0, 0x48) {
    GT_STRUCT_BEGIN(Object_08A78FCC_object_0, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A79040_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79040_1, 0x4)
    GT_MEMBER(Ptr<Object_08A79040_object>, f0, 0x0);
};

GT_STRUCT(Object_08A79040_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79040_object, 0x4)
    GT_MEMBER(Ptr<Object_08A79040_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A79040_object_0, 0x4c) {
    GT_STRUCT_BEGIN(Object_08A79040_object_0, 0x4c)
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08A790B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A790B4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A790B4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A790B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A790B4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A790B4_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A790B4_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A790B4_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A79128_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79128_1, 0x4)
    GT_MEMBER(Ptr<u32>, self, 0x0);
};

GT_STRUCT(Object_08A791A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A791A0_1, 0x4)
    GT_MEMBER(u32, self, 0x0);
};

GT_STRUCT(Object_08A79214_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79214_1, 0x4)
    GT_MEMBER(Ptr<Object_08A79214_object>, f0, 0x0);
};

GT_STRUCT(Object_08A79214_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79214_object, 0x4)
    GT_MEMBER(Ptr<Object_08A79214_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A79214_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A79214_table, 0x5c)
    GT_MEMBER(u32, to_double_method, 0x58);
};

GT_STRUCT(Object_08A7928C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7928C_1, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08A79354_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79354_1, 0x4)
    GT_MEMBER(Ptr<Object_08A79354_object>, f0, 0x0);
};

GT_STRUCT(Object_08A79354_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79354_object, 0x4)
    GT_MEMBER(Ptr<Object_08A79354_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A79354_table, 0x60) {
    GT_STRUCT_BEGIN(Object_08A79354_table, 0x60)
    GT_MEMBER(u32, to_symbol_method, 0x5c);
};

GT_STRUCT(Object_08A79420_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79420_1, 0x4)
    GT_MEMBER(Ptr<Object_08A79420_object>, f0, 0x0);
};

GT_STRUCT(Object_08A79420_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79420_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A794AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A794AC_1, 0x4)
    GT_MEMBER(Ptr<Object_08A794AC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A794AC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A794AC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A794AC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A794AC_object_0, 0xbc) {
    GT_STRUCT_BEGIN(Object_08A794AC_object_0, 0xbc)
    GT_MEMBER(u32, fB8, 0xb8);
};

GT_STRUCT(Object_08A7951C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7951C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7951C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7951C_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08A7972C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7972C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A7972C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A7972C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7972C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A7972C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A7972C_object_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A7972C_object_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A797A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A797A0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A797A0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A797A0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A79980_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79980_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A79AEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79AEC_1, 0x4)
    GT_MEMBER(Ptr<Object_08A79AEC_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A79AEC_1_0, 0xac) {
    GT_STRUCT_BEGIN(Object_08A79AEC_1_0, 0xac)
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08A79AEC_dictionary, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79AEC_dictionary, 0x4)
    GT_MEMBER(Ptr<Object_08A79AEC_dictionary_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A79AEC_dictionary_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08A79AEC_dictionary_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08A79AEC_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_08A79AEC_holder, 0x18)
    GT_MEMBER(Ptr<Object_08A79AEC_inner>, inner, 0x14);
};

GT_STRUCT(Object_08A79AEC_inner, 0x14) {
    GT_STRUCT_BEGIN(Object_08A79AEC_inner, 0x14)
    GT_MEMBER(Ptr<Object_08A79AEC_inner_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A79AEC_inner_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A79AEC_inner_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A79AEC_pair_value, 0x4) {
    GT_STRUCT_BEGIN(Object_08A79AEC_pair_value, 0x4)
    GT_MEMBER(Ptr<Object_08A79AEC_pair_value_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A79AEC_pair_value_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08A79AEC_pair_value_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08A79DD4, 0x14) {
    GT_STRUCT_BEGIN(Object_08A79DD4, 0x14)
    GT_MEMBER(Ptr<Object_089BA6E8_2>, map, 0x10);
};

GT_STRUCT(Object_08A7A0D8, 0x14) {
    GT_STRUCT_BEGIN(Object_08A7A0D8, 0x14)
    GT_MEMBER(Ptr<Object_089BA6E8_2>, f10, 0x10);
};

GT_STRUCT(Object_08A7A0D8_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A7A0D8_object, 0x1c)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A7A0D8_removed, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7A0D8_removed, 0x20)
    GT_MEMBER(u32, symbol, 0x10);
};

GT_STRUCT(Object_08A7A3D4, 0x14) {
    GT_STRUCT_BEGIN(Object_08A7A3D4, 0x14)
    GT_MEMBER(Ptr<Object_089BA6E8_2>, tree, 0x10);
};

GT_STRUCT(Object_08A7A3D4_answer, 0x10) {
    GT_STRUCT_BEGIN(Object_08A7A3D4_answer, 0x10)
    GT_MEMBER(Ptr<Object_08A7A3D4_node>, node, 0xc);
};

GT_STRUCT(Object_08A7A3D4_key, 0x10) {
    GT_STRUCT_BEGIN(Object_08A7A3D4_key, 0x10)
    GT_MEMBER(u32, symbol, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A7A3D4_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7A3D4_node, 0x20)
    GT_MEMBER(Object_08A7A3D4_key, key, 0x10);
};

GT_STRUCT(Object_08A7A614_address_register_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08A7A614_address_register_pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A7AE48_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7AE48_member, 0x4)
    GT_MEMBER(Ptr<Object_08A7AE48_table>, f0, 0x0);
};

GT_STRUCT(Object_08A7AE48_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08A7AE48_table, 0x24)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A7AF18_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7AF18_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7B0E8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7B0E8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7B42C, 0x24) {
    GT_STRUCT_BEGIN(Object_08A7B42C, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, held_object, 0x14);
};

GT_STRUCT(Object_08A7B770_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A7B770_1, 0x18)
    GT_MEMBER(u32, member, 0x14);
};

GT_STRUCT(Object_08A7BDB0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A7BDB0, 0x1c)
    GT_MEMBER(Ptr<Object_08A7BDB0_inner>, f18, 0x18);
};

GT_STRUCT(Object_08A7BDB0_inner, 0x8) {
    GT_STRUCT_BEGIN(Object_08A7BDB0_inner, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A7BDBC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7BDBC, 0x20)
    GT_MEMBER(Ptr<Object_08A7BDBC_result>, attached_object, 0x1c);
};

GT_STRUCT(Object_08A7BDBC_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08A7BDBC_result, 0x8)
    GT_MEMBER(u32, is_alive, 0x4);
};

GT_STRUCT(Object_08A7BE18, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7BE18, 0x20)
    GT_MEMBER(u32, attached_object, 0x1c);
};

GT_STRUCT(Object_08A7BFD0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7BFD0, 0x4)
    GT_MEMBER(Ptr<Object_08A7BFD0_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7BFD0_0, 0x118) {
    GT_STRUCT_BEGIN(Object_08A7BFD0_0, 0x118)
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(u32, f114, 0x114);
};

GT_STRUCT(Object_08A7C054, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C054, 0x4)
    GT_MEMBER(Ptr<Object_08A7C054_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7C054_0, 0x11c) {
    GT_STRUCT_BEGIN(Object_08A7C054_0, 0x11c)
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_08A7C28C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C28C_1, 0x4)
    GT_MEMBER(u32, core_holder, 0x0);
};

GT_STRUCT(Object_08A7C2F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C2F8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7C424, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C424, 0x4)
    GT_MEMBER(Ptr<Object_08A7C424_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7C424_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A7C424_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A7C424_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C424_1, 0x4)
    GT_MEMBER(Ptr<Object_08A7C424_object>, f0, 0x0);
};

GT_STRUCT(Object_08A7C424_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C424_object, 0x4)
    GT_MEMBER(Ptr<Object_08A7C424_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7C424_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A7C424_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A7C4CC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C4CC_2, 0x4)
    GT_MEMBER(Ptr<Object_08A7C4CC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A7C4CC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C4CC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A7C4CC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A7C4CC_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A7C4CC_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A7C550_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C550_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7C5C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C5C8_1, 0x4)
    GT_MEMBER(u32, value_holder, 0x0);
};

GT_STRUCT(Object_08A7C63C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C63C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A7C63C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A7C63C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7C63C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A7C63C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A7C63C_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A7C63C_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A7C6D4_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08A7C6D4_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A7CCB8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7CCB8_1, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08A7CD30_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7CD30_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7CEC8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7CEC8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7CFE8_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08A7CFE8_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A7D140_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7D140_target, 0x4)
    GT_MEMBER(Ptr<Object_08A7D140_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7D140_target_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A7D140_target_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A7D710_next, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7D710_next, 0x4)
    GT_MEMBER(Ptr<Object_08A7D710_next_table>, next_table, 0x0);
};

GT_STRUCT(Object_08A7D710_next_table, 0x110) {
    GT_STRUCT_BEGIN(Object_08A7D710_next_table, 0x110)
    GT_MEMBER(u32, append, 0x10c);
};

GT_STRUCT(Object_08A7D710_table, 0x110) {
    GT_STRUCT_BEGIN(Object_08A7D710_table, 0x110)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_08A7DD6C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7DD6C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A7DD6C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A7DD6C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7DD6C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A7DD6C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7DD6C_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7DD6C_object_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A7DE18_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7DE18_node, 0x20)
    GT_MEMBER(u32, symbol, 0x10);
};

GT_STRUCT(Object_08A7E2B0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7E2B0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7E360_item, 0x14) {
    GT_STRUCT_BEGIN(Object_08A7E360_item, 0x14)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08A7E450, 0x28) {
    GT_STRUCT_BEGIN(Object_08A7E450, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, self_link, 0x1c);
};

GT_STRUCT(Object_08A7E450_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A7E450_1, 0x24)
    GT_MEMBER(Object_08A6A23C_1, reference, 0x18);
};

GT_STRUCT(Object_08A7E5E8_counter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7E5E8_counter, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_08A7E5E8_s2b, 0x18) {
    GT_STRUCT_BEGIN(Object_08A7E5E8_s2b, 0x18)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A7E6E0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7E6E0_2, 0x4)
    GT_MEMBER(u32, reference, 0x0);
};

GT_STRUCT(Object_08A7E6E0_found, 0x14) {
    GT_STRUCT_BEGIN(Object_08A7E6E0_found, 0x14)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08A7E7E8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7E7E8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A7E7E8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7E7E8_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A7E7E8_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A7E99C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7E99C_1, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08A7E99C_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7E99C_node, 0x20)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08A7EB58_address_object_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7EB58_address_object_at_, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7EB58_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A7EB58_3, 0xc)
    GT_MEMBER(Object_08A7EB58_address_object_at_, source, 0x4);
    GT_MEMBER(Object_08A7EB58_address_object_at_, f8, 0x8);
};

GT_STRUCT(Object_08A7ED20_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7ED20_3, 0x4)
    GT_MEMBER(Ptr<Object_089613A8>, node, 0x0);
};

GT_STRUCT(Object_08A7ED20_inserted, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7ED20_inserted, 0x4)
    GT_MEMBER(Ptr<Object_08A7ED20_inserted_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7ED20_inserted_0, 0x104) {
    GT_STRUCT_BEGIN(Object_08A7ED20_inserted_0, 0x104)
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_08A7ED20_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7ED20_object, 0x4)
    GT_MEMBER(Ptr<Object_08A7ED20_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A7ED20_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7ED20_object_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A7F140_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7F140_3, 0x4)
    GT_MEMBER(Ptr<Object_08A7F140_source>, f0, 0x0);
};

GT_STRUCT(Object_08A7F140_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7F140_source, 0x4)
    GT_MEMBER(Ptr<Object_08A7F140_table>, table, 0x0);
};

GT_STRUCT(Object_08A7F140_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A7F140_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08A7F258_node_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7F258_node_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A7F258_node_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A7F258_node_v2_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A7F258_node_v2_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A7F3D0_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08A7F3D0_next, 0x18)
    GT_MEMBER(Object_089613A8, name_entry, 0x0);
};

GT_STRUCT(Object_08A7F8E8_name, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7F8E8_name, 0x4)
    GT_MEMBER(u32, identifier, 0x0);
};

GT_STRUCT(Object_08A7FD4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7FD4C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A7FD4C_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7FD4C_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A7FD4C_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A7FD4C_object_v2_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A7FD4C_object_v2_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A7FD4C_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7FD4C_target, 0x4)
    GT_MEMBER(Ptr<Object_08A7FD4C_target_0>, f0, 0x0);
};

GT_STRUCT(Object_08A7FD4C_target_0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A7FD4C_target_0, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(hModule, 0x38) {
    GT_STRUCT_BEGIN(hModule, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, id, 0x14);
    GT_MEMBER(u32, interned_member_name, 0x18);
    GT_MEMBER(u32, weak_reference, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(hModuleVariable, 0x20) {
    GT_STRUCT_BEGIN(hModuleVariable, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, value_holder, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(hObject, 0x14) {
    GT_STRUCT_BEGIN(hObject, 0x14)
    GT_MEMBER(Ptr<Object_08A76E3C_0>, class_object, 0x0);
    GT_MEMBER(Ptr<Object_08A76E3C_10>, f10, 0x10);
};

GT_STRUCT(hShort, 0x18) {
    GT_STRUCT_BEGIN(hShort, 0x18)
    GT_MEMBER(Ptr<Object_08A72CF8_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(hStream, 0x1c) {
    GT_STRUCT_BEGIN(hStream, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(hStreamReader, 0x24) {
    GT_STRUCT_BEGIN(hStreamReader, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, byte_range_begin, 0x18);
    GT_MEMBER(u32, byte_range_end, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(hStreamWriter, 0x1c) {
    GT_STRUCT_BEGIN(hStreamWriter, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

}  // namespace gt::game
