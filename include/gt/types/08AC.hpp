// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08AC0248_1, 0x138) {
    GT_STRUCT_BEGIN(Object_08AC0248_1, 0x138)
    GT_MEMBER(Ptr<Object_08B0E358_table>, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, lock, 0x4);
    GT_MEMBER(Object_08C3C65C, child_list, 0xf8);
    GT_MEMBER(u32, callback, 0x130);
    GT_MEMBER(Ptr<Object_088AFBA4>, callback_context, 0x134);
};

GT_STRUCT(Object_08AC02F8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC02F8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC032C, 0xa4) {
    GT_STRUCT_BEGIN(Object_08AC032C, 0xa4)
    GT_MEMBER(Ptr<Object_08AC0448_vtable>, method_table, 0x0);
    GT_MEMBER(u32, state, 0x4);
    GT_MEMBER(Ptr<Object_08AC0248_1>, request, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(Ptr<Object_08AC0584_object>, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, weak_object, 0x20);
    GT_MEMBER(Ptr<Object_08BC0DA8_block>, control, 0x24);
    GT_MEMBER(Ptr<Object_08BD4A8C_manager>, manager, 0x38);
    GT_MEMBER(u32, key, 0x50);
    GT_MEMBER(Object_088B0AA0, f54, 0x54);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u8, f7C, 0x7c);
    GT_MEMBER(Ptr<Object_0890153C>, f80, 0x80);
    GT_MEMBER(Object_08BAEF98, f84, 0x84);
    GT_MEMBER(Object_0890673C_1, f88, 0x88);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(Ptr<Object_0890153C>, f94, 0x94);
    GT_MEMBER(Object_08BAEF98, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(Object_08BAEF98, fA0, 0xa0);
};

GT_STRUCT(Object_08AC0448_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC0448_vtable, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08AC04B4_4, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC04B4_4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AC0584_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08AC0584_object, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC0584_object_14>, f14, 0x14);
};

GT_STRUCT(Object_08AC0584_object_14, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC0584_object_14, 0x10)
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AC0640, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC0640, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08AC0880_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC0880_2, 0x10)
    GT_MEMBER(u32, lower_first, 0x0);
    GT_MEMBER(u32, lower_second, 0x4);
    GT_MEMBER(u32, upper_first, 0x8);
    GT_MEMBER(u32, upper_second, 0xc);
};

GT_STRUCT(Object_08AC08A0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC08A0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC08FC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC08FC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC093C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC093C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC09A8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC09A8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC0A44_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC0A44_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC0BB8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC0BB8_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC0C38_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC0C38_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC0D00_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC0D00_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC0EE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC0EE8_1, 0x4)
    GT_MEMBER(Ptr<Object_08AC0EE8_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AC0EE8_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC0EE8_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC0F08_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC0F08_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08AC1028_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC1028_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC1078_result, 0x6c) {
    GT_STRUCT_BEGIN(Object_08AC1078_result, 0x6c)
    GT_MEMBER(u32, base_object, 0x0);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u8, f68, 0x68);
};

GT_STRUCT(Object_08AC1164_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC1164_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC11E4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC11E4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC121C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC121C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC1264_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC1264_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC12AC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC12AC_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08AC12E4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC12E4_3, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC14E8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC14E8_1, 0x4)
    GT_MEMBER(Ptr<Object_08AC14E8_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AC14E8_1_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC14E8_1_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AC1654_record, 0x24) {
    GT_STRUCT_BEGIN(Object_08AC1654_record, 0x24)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_08AC1788_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC1788_1, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, count, 0x2);
};

GT_STRUCT(Object_08AC1788_cursor, 0x7) {
    GT_STRUCT_BEGIN(Object_08AC1788_cursor, 0x7)
    GT_MEMBER(u8[1], f6, 0x6);
};

GT_STRUCT(Object_08AC1934_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC1934_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC1934_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC1934_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, count, 0x2);
};

GT_STRUCT(Object_08AC1934_record, 0x7) {
    GT_STRUCT_BEGIN(Object_08AC1934_record, 0x7)
    GT_MEMBER(u8[1], f6, 0x6);
};

GT_STRUCT(Object_08AC1B48_storage, 0x30) {
    GT_STRUCT_BEGIN(Object_08AC1B48_storage, 0x30)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_08AC2204, entries, 0x4);
};

GT_STRUCT(Object_08AC1E18_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08AC1E18_1, 0x14)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u32, entries_offset, 0xc);
    GT_MEMBER(u16, entry_count, 0x10);
};

GT_STRUCT(Object_08AC1F40, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC1F40, 0x8)
    GT_MEMBER(Ptr<Object_0887D38C>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C3C850>, f4, 0x4);
};

GT_STRUCT(Object_08AC1FE0, 0x40) {
    GT_STRUCT_BEGIN(Object_08AC1FE0, 0x40)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u16, f3C, 0x3c);
};

GT_STRUCT(Object_08AC2168, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2168, 0x8)
    GT_MEMBER(Ptr<Object_0887D38C>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C3C874>, block, 0x4);
};

GT_STRUCT(Object_08AC2230, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AC2230, 0x2c)
    GT_MEMBER(Ptr<Object_08AC2324_listener>, listener, 0x8);
    GT_MEMBER(Ptr<Object_08AC2324_head>, head, 0xc);
    GT_MEMBER(Ptr<Object_08AC2324_chunk>, chunk, 0x10);
    GT_MEMBER(u32, frame, 0x14);
    GT_MEMBER(u32, flags, 0x20);
    GT_MEMBER(u32, offset, 0x24);
    GT_MEMBER(u32, position, 0x28);
};

GT_STRUCT(Object_08AC223C_entry, 0x7) {
    GT_STRUCT_BEGIN(Object_08AC223C_entry, 0x7)
    GT_MEMBER(u8[1], f6, 0x6);
};

GT_STRUCT(Object_08AC22F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC22F4_1, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, count, 0x2);
};

GT_STRUCT(Object_08AC2324_chunk, 0x7) {
    GT_STRUCT_BEGIN(Object_08AC2324_chunk, 0x7)
    GT_MEMBER(u8[1], f6, 0x6);
};

GT_STRUCT(Object_08AC2324_head, 0x6) {
    GT_STRUCT_BEGIN(Object_08AC2324_head, 0x6)
    GT_MEMBER(u16, size, 0x4);
};

GT_STRUCT(Object_08AC2324_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2324_listener, 0x4)
    GT_MEMBER(Ptr<Object_08AC2324_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC2324_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08AC2324_table, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08AC242C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC242C, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AC2434, 0x20) {
    GT_STRUCT_BEGIN(Object_08AC2434, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AC243C, 0x28) {
    GT_STRUCT_BEGIN(Object_08AC243C, 0x28)
    GT_MEMBER(u32, base_offset, 0x24);
};

GT_STRUCT(Object_08AC2460, 0x18) {
    GT_STRUCT_BEGIN(Object_08AC2460, 0x18)
    GT_MEMBER(Ptr<Object_08AC2460_table>, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AC2460_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC2460_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08AC24A4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AC24A4, 0x2c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, stream, 0x14);
    GT_MEMBER(u32, position, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AC2508, 0x18) {
    GT_STRUCT_BEGIN(Object_08AC2508, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AC2520, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2520, 0x4)
    GT_MEMBER(Ptr<Object_08AC2520_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC2520_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08AC2520_table, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08AC2554, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2554, 0x4)
    GT_MEMBER(Ptr<Object_08AC2554_0>, f0, 0x0);
};

GT_STRUCT(Object_08AC2554_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08AC2554_0, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08AC2608, 0x24) {
    GT_STRUCT_BEGIN(Object_08AC2608, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08AC2690, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2690, 0x4)
    GT_MEMBER(Ptr<Object_08AC2690_0>, f0, 0x0);
};

GT_STRUCT(Object_08AC2690_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2690_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC269C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC269C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC26BC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC26BC, 0x4)
    GT_MEMBER(Ptr<Object_08AC26BC_kept_v1>, inner_object, 0x0);
};

GT_STRUCT(Object_08AC26BC_kept_v1, 0x6) {
    GT_STRUCT_BEGIN(Object_08AC26BC_kept_v1, 0x6)
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08AC26C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC26C8, 0x4)
    GT_MEMBER(Ptr<Object_08AC26C8_kept_v1>, inner_object, 0x0);
};

GT_STRUCT(Object_08AC26C8_kept_v1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC26C8_kept_v1, 0x8)
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08AC26D4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC26D4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC26E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC26E4_1, 0x4)
    GT_MEMBER(Ptr<Object_08AC26E4_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08AC26E4_cursor, 0x3) {
    GT_STRUCT_BEGIN(Object_08AC26E4_cursor, 0x3)
    GT_MEMBER(u8[1], f2, 0x2);
};

GT_STRUCT(Object_08AC26E4_1_0, 0xb) {
    GT_STRUCT_BEGIN(Object_08AC26E4_1_0, 0xb)
    GT_MEMBER(Object_08AC26E4_cursor, f8, 0x8);
};

GT_STRUCT(Object_08AC2730_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2730_1, 0x4)
    GT_MEMBER(Ptr<Object_08AC2730_header>, header, 0x0);
};

GT_STRUCT(Object_08AC2730_header, 0x9) {
    GT_STRUCT_BEGIN(Object_08AC2730_header, 0x9)
    GT_MEMBER(u8, entries, 0x8);
};

GT_STRUCT(Object_08AC27D8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC27D8, 0x4)
    GT_MEMBER(Ptr<Object_08AC27D8_obj>, f0, 0x0);
};

GT_STRUCT(Object_08AC27D8_obj, 0x9) {
    GT_STRUCT_BEGIN(Object_08AC27D8_obj, 0x9)
    GT_MEMBER(u8, type, 0x8);
};

GT_STRUCT(Object_08AC2854, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2854, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC2864, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2864, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08AC287C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC287C, 0x4)
    GT_MEMBER(Ptr<Object_08AC287C_object>, f0, 0x0);
};

GT_STRUCT(Object_08AC287C_object, 0x2) {
    GT_STRUCT_BEGIN(Object_08AC287C_object, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AC2894, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2894, 0x4)
    GT_MEMBER(Ptr<Object_08AC2894_object>, f0, 0x0);
};

GT_STRUCT(Object_08AC2894_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2894_object, 0x8)
    GT_MEMBER(u32, target_word, 0x4);
};

GT_STRUCT(Object_08AC28B8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC28B8, 0x4)
    GT_MEMBER(Ptr<Object_08AC28B8_object>, f0, 0x0);
};

GT_STRUCT(Object_08AC28B8_object, 0x6) {
    GT_STRUCT_BEGIN(Object_08AC28B8_object, 0x6)
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08AC28D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC28D0, 0x4)
    GT_MEMBER(Ptr<Object_08AC28D0_object>, f0, 0x0);
};

GT_STRUCT(Object_08AC28D0_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC28D0_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC28E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC28E8, 0x4)
    GT_MEMBER(Ptr<Object_08AC28E8_object>, f0, 0x0);
};

GT_STRUCT(Object_08AC28E8_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC28E8_object, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08AC2900, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2900, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC2964_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2964_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC2A8C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2A8C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC2B64, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2B64, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC2B90_object, 0x5d) {
    GT_STRUCT_BEGIN(Object_08AC2B90_object, 0x5d)
    GT_MEMBER(u8, f5C, 0x5c);
};

GT_STRUCT(Object_08AC2BAC_instance, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2BAC_instance, 0x4)
    GT_MEMBER(Ptr<Object_08AC2BAC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC2BAC_table, 0x60) {
    GT_STRUCT_BEGIN(Object_08AC2BAC_table, 0x60)
    GT_MEMBER(u32, callback, 0x5c);
};

GT_STRUCT(Object_08AC2BD8_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2BD8_record, 0x8)
    GT_MEMBER(u32, callback, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC2BD8_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AC2BD8_table, 0x5c)
    GT_MEMBER(u32, callback, 0x58);
};

GT_STRUCT(Object_08AC2BD8_third, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2BD8_third, 0x4)
    GT_MEMBER(Ptr<Object_08AC2BD8_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC2C78, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2C78, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC2C94, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC2C94, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08AC2CB8, 0x2a4) {
    GT_STRUCT_BEGIN(Object_08AC2CB8, 0x2a4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, body, 0xc);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x18c);
};

GT_STRUCT(Object_08AC2CDC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2CDC, 0x4)
    GT_MEMBER(u32, directory_handle, 0x0);
};

GT_STRUCT(Object_08AC2D10, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08AC2D10, 0x1b8)
    GT_MEMBER(u32, stream, 0x0);
    GT_MEMBER(u32, entry_count, 0x4);
    GT_MEMBER(u32, cursor, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, is_open, 0x1b4);
    GT_MEMBER(u8, f1B5, 0x1b5);
};

GT_STRUCT(Object_08AC2ECC, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC2ECC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08AC2EDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC2EDC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08AC2EEC, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC2EEC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08AC2F5C, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC2F5C, 0xc)
    GT_MEMBER(Ptr<Object_08AC2F5C_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, is_marked, 0x8);
};

GT_STRUCT(Object_08AC2F5C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2F5C_object, 0x4)
    GT_MEMBER(Ptr<Object_08AC2F5C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC2F5C_table, 0x34) {
    GT_STRUCT_BEGIN(Object_08AC2F5C_table, 0x34)
    GT_MEMBER(u32, callback, 0x30);
};

GT_STRUCT(Object_08AC2F90, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2F90, 0x8)
    GT_MEMBER(Ptr<Object_08AC2F90_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC2F90_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2F90_object, 0x4)
    GT_MEMBER(Ptr<Object_08AC2F90_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC2F90_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08AC2F90_table, 0x38)
    GT_MEMBER(u32, callback, 0x34);
};

GT_STRUCT(Object_08AC2FB8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2FB8, 0x8)
    GT_MEMBER(Ptr<Object_08AC2FB8_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC2FB8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2FB8_object, 0x4)
    GT_MEMBER(Ptr<Object_08AC2FB8_table>, f0, 0x0);
};

GT_STRUCT(Object_08AC2FB8_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08AC2FB8_table, 0x40)
    GT_MEMBER(u32, callback, 0x3c);
};

GT_STRUCT(Object_08AC2FE0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC2FE0, 0x8)
    GT_MEMBER(Ptr<Object_08AC2FE0_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC2FE0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC2FE0_object, 0x4)
    GT_MEMBER(Ptr<Object_08AC2FE0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AC2FE0_object_0, 0x44) {
    GT_STRUCT_BEGIN(Object_08AC2FE0_object_0, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08AC3030, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AC3030, 0x9c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f98, 0x98);
};

GT_STRUCT(Object_08AC30B4, 0xd30) {
    GT_STRUCT_BEGIN(Object_08AC30B4, 0xd30)
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, command, 0x8);
    GT_MEMBER(float, speed, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(Object_08B1EDE8, random_state, 0x14);
    GT_MEMBER(Object_08AC2D10, directory, 0x9dc);
    GT_MEMBER(u32, entry_index, 0xc98);
    GT_MEMBER(u32, session_id, 0xc9c);
    GT_MEMBER(u32, start_index, 0xca0);
    GT_MEMBER(u32, count, 0xca4);
    GT_MEMBER(u8, fCA8, 0xca8);
    GT_MEMBER(u16[1], entries, 0xd2c);
};

GT_STRUCT(Object_08AC31B4, 0xd30) {
    GT_STRUCT_BEGIN(Object_08AC31B4, 0xd30)
    GT_MEMBER(u32, thread_handle, 0x0);
    GT_MEMBER(u8, thread_started, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(Object_08AC3030, record, 0xc94);
};

GT_STRUCT(Object_08AC322C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC322C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, is_flagged, 0x4);
    GT_MEMBER(u8, is_released, 0x5);
};

GT_STRUCT(Object_08AC3270, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC3270, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AC3280, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC3280, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AC328C, 0x14) {
    GT_STRUCT_BEGIN(Object_08AC328C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AC3294, 0xca9) {
    GT_STRUCT_BEGIN(Object_08AC3294, 0xca9)
    GT_MEMBER(u8, fCA8, 0xca8);
};

GT_STRUCT(Object_08AC32B0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC32B0, 0x4)
    GT_MEMBER(Ptr<Object_08AC3294>, f0, 0x0);
};

GT_STRUCT(Object_08AC3308, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3308, 0x4)
    GT_MEMBER(Ptr<Object_08AC31B4>, thread, 0x0);
};

GT_STRUCT(Object_08AC3324, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3324, 0x4)
    GT_MEMBER(Ptr<Object_08AC322C>, f0, 0x0);
};

GT_STRUCT(Object_08AC3340_global, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3340_global, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC3360, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3360, 0x4)
    GT_MEMBER(Ptr<Object_08AC3270>, f0, 0x0);
};

GT_STRUCT(Object_08AC337C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC337C, 0x4)
    GT_MEMBER(Ptr<Object_08AC3280>, f0, 0x0);
};

GT_STRUCT(Object_08AC3384, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3384, 0x4)
    GT_MEMBER(Ptr<Object_08AC328C>, f0, 0x0);
};

GT_STRUCT(Object_08AC338C, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC338C, 0xc)
    GT_MEMBER(u32, owner, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u8, is_accepting, 0x8);
};

GT_STRUCT(Object_08AC3490_in, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC3490_in, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AC3490_end, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC3490_end, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC3490, 0xdac) {
    GT_STRUCT_BEGIN(Object_08AC3490, 0xdac)
    GT_MEMBER(Object_08AC3490_in, block_start, 0xc94);
    GT_MEMBER(Object_08AC3490_end, block_end, 0xda4);
};

GT_STRUCT(Object_08AC3490_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC3490_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AC3554, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3554, 0x4)
    GT_MEMBER(Ptr<Object_08AC3490>, base, 0x0);
};

GT_STRUCT(Object_08AC35F0_1, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AC35F0_1, 0x5c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f58, 0x58);
};

GT_STRUCT(Object_08AC3784, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC3784, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC3784_4>, f4, 0x4);
};

GT_STRUCT(Object_08AC3784_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3784_4, 0x4)
    GT_MEMBER(Ptr<Object_08AC3784_4_0>, f0, 0x0);
};

GT_STRUCT(Object_08AC3784_4_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC3784_4_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC3DDC, 0x2b6) {
    GT_STRUCT_BEGIN(Object_08AC3DDC, 0x2b6)
    GT_MEMBER(u8, f1B4, 0x1b4);
    GT_MEMBER(u8, f1B5, 0x1b5);
    GT_MEMBER(u8, string_buffer, 0x1b6);
    GT_MEMBER(u8, f235, 0x235);
    GT_MEMBER(u8[127], f236, 0x236);
    GT_MEMBER(u8, f2B5, 0x2b5);
};

GT_STRUCT(Object_08AC3FD4, 0xd30) {
    GT_STRUCT_BEGIN(Object_08AC3FD4, 0xd30)
    GT_MEMBER(Object_08AC3DDC, directory, 0x9dc);
    GT_MEMBER(Object_08AC3030, record, 0xc94);
};

GT_STRUCT(Object_08AC4050, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC4050, 0x4)
    GT_MEMBER(Ptr<Object_08AC3FD4>, f0, 0x0);
};

GT_STRUCT(Object_08AC406C_destination, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC406C_destination, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC406C, 0xd2c) {
    GT_STRUCT_BEGIN(Object_08AC406C, 0xd2c)
    GT_MEMBER(Object_08AC3DDC, directory, 0x9dc);
    GT_MEMBER(Object_08AC406C_destination, fC94, 0xc94);
    GT_MEMBER(u8, fD2B, 0xd2b);
};

GT_STRUCT(Object_08AC406C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC406C_1, 0x10)
    GT_MEMBER(u32, magic, 0x0);
};

GT_STRUCT(Object_08AC416C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC416C, 0x4)
    GT_MEMBER(Ptr<Object_08AC406C>, f0, 0x0);
};

GT_STRUCT(Object_08AC4188, 0xc80) {
    GT_STRUCT_BEGIN(Object_08AC4188, 0xc80)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08AC2CB8, f9DC, 0x9dc);
};

GT_STRUCT(Object_08AC41F4, 0xc80) {
    GT_STRUCT_BEGIN(Object_08AC41F4, 0xc80)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(Object_08AC2CB8, mutex_buffers, 0x9dc);
};

GT_STRUCT(Object_08AC4260, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC4260, 0x8)
    GT_MEMBER(Ptr<Object_08AC41F4>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC43FC, 0x158) {
    GT_STRUCT_BEGIN(Object_08AC43FC, 0x158)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08AC0290_1, stream, 0x8);
};

GT_STRUCT(Object_08AC4784_1, 0x259c) {
    GT_STRUCT_BEGIN(Object_08AC4784_1, 0x259c)
    GT_MEMBER(float, f2598, 0x2598);
};

GT_STRUCT(Object_08AC524C_stream, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC524C_stream, 0x4)
    GT_MEMBER(Ptr<Object_08AC524C_seek_table>, seek_table, 0x0);
};

GT_STRUCT(Object_08AC4850, 0x26f4) {
    GT_STRUCT_BEGIN(Object_08AC4850, 0x26f4)
    GT_MEMBER(Object_08ACD404_1, lock, 0x30);
    GT_MEMBER(Object_08AC524C_stream, stream, 0x460);
    GT_MEMBER(float, volume, 0x25a4);
    GT_MEMBER(u8, repeat, 0x25b0);
    GT_MEMBER(u8, is_playing, 0x25b2);
    GT_MEMBER(u8, f25B3, 0x25b3);
    GT_MEMBER(u8, f25B4, 0x25b4);
    GT_MEMBER(u32, thread_record, 0x25bc);
    GT_MEMBER(Object_08B242AC, ring, 0x25c0);
};

GT_STRUCT(Object_08AC4B78, 0x26f4) {
    GT_STRUCT_BEGIN(Object_08AC4B78, 0x26f4)
    GT_MEMBER(Object_08ACD404_1, stream_lock, 0x30);
    GT_MEMBER(float, f2598, 0x2598);
    GT_MEMBER(float, f259C, 0x259c);
    GT_MEMBER(float, fade_level, 0x25a0);
    GT_MEMBER(float, last_value, 0x25a4);
    GT_MEMBER(float, up_rate, 0x25a8);
    GT_MEMBER(float, down_rate, 0x25ac);
    GT_MEMBER(u8, f25B1, 0x25b1);
    GT_MEMBER(u8, f25B2, 0x25b2);
    GT_MEMBER(u8, f25B3, 0x25b3);
    GT_MEMBER(Object_08B242AC, counter, 0x25c0);
};

GT_STRUCT(Object_08AC4E60, 0x25e8) {
    GT_STRUCT_BEGIN(Object_08AC4E60, 0x25e8)
    GT_MEMBER(Ptr<u32>, owner, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACD7F4_1, lock, 0x8);
    GT_MEMBER(Object_08AC43FC, f460, 0x460);
    GT_MEMBER(float, f2598, 0x2598);
    GT_MEMBER(float, f259C, 0x259c);
    GT_MEMBER(u32, f25A0, 0x25a0);
    GT_MEMBER(float, f25A4, 0x25a4);
    GT_MEMBER(float, fade_scale, 0x25a8);
    GT_MEMBER(u32, f25AC, 0x25ac);
    GT_MEMBER(u8, f25B0, 0x25b0);
    GT_MEMBER(u8, f25B1, 0x25b1);
    GT_MEMBER(u8, thread_started, 0x25b2);
    GT_MEMBER(u8, f25B3, 0x25b3);
    GT_MEMBER(u8, f25B4, 0x25b4);
    GT_MEMBER(u32, thread_handle, 0x25b8);
    GT_MEMBER(u32, f25BC, 0x25bc);
    GT_MEMBER(u32, f25C0, 0x25c0);
    GT_MEMBER(u8, f25DC, 0x25dc);
    GT_MEMBER(u32, f25E0, 0x25e0);
    GT_MEMBER(u32, f25E4, 0x25e4);
};

GT_STRUCT(Object_08AC4ED4, 0x25c4) {
    GT_STRUCT_BEGIN(Object_08AC4ED4, 0x25c4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AC43FC, f460, 0x460);
    GT_MEMBER(float, fade_alpha, 0x25a0);
    GT_MEMBER(float, f25A8, 0x25a8);
    GT_MEMBER(float, fade_rate, 0x25ac);
    GT_MEMBER(u8, is_stopping, 0x25b1);
    GT_MEMBER(u8, f25B2, 0x25b2);
    GT_MEMBER(u32, pending_thread, 0x25b8);
    GT_MEMBER(u32, f25C0, 0x25c0);
};

GT_STRUCT(Object_08AC4F98, 0x25b4) {
    GT_STRUCT_BEGIN(Object_08AC4F98, 0x25b4)
    GT_MEMBER(float, fade_alpha, 0x25ac);
    GT_MEMBER(u8, f25B1, 0x25b1);
};

GT_STRUCT(Object_08AC524C_address_big32, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC524C_address_big32, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08AC524C_address_little32, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC524C_address_little32, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08AC524C_buffer, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC524C_buffer, 0x8)
    GT_MEMBER(u8, riff_magic_0, 0x0);
    GT_MEMBER(u8, riff_magic_1, 0x1);
    GT_MEMBER(u8, riff_magic_2, 0x2);
    GT_MEMBER(u8, riff_magic_3, 0x3);
    GT_MEMBER(Object_08AC524C_address_big32, right_change, 0x4);
};

GT_STRUCT(Object_08AC524C_entry_linear_gain, 0x3) {
    GT_STRUCT_BEGIN(Object_08AC524C_entry_linear_gain, 0x3)
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08AC524C_extra, 0x2) {
    GT_STRUCT_BEGIN(Object_08AC524C_extra, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AC524C_extra_v2, 0x2) {
    GT_STRUCT_BEGIN(Object_08AC524C_extra_v2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AC524C_form, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC524C_form, 0x4)
    GT_MEMBER(u8, rmp3_magic_0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, rmp3_magic_2, 0x2);
    GT_MEMBER(u8, rmp3_magic_3, 0x3);
};

GT_STRUCT(Object_08AC524C_info, 0xbc) {
    GT_STRUCT_BEGIN(Object_08AC524C_info, 0xbc)
    GT_MEMBER(u32, data_end, 0xb8);
};

GT_STRUCT(Object_08AC524C_kind, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC524C_kind, 0x8)
    GT_MEMBER(u8, type_magic_0, 0x5);
    GT_MEMBER(u8, type_magic_1, 0x6);
    GT_MEMBER(u8, type_magic_2, 0x7);
};

GT_STRUCT(Object_08AC524C_middle, 0x2) {
    GT_STRUCT_BEGIN(Object_08AC524C_middle, 0x2)
    GT_MEMBER(u8, left_change_high, 0x0);
    GT_MEMBER(u8, left_change_low, 0x1);
};

GT_STRUCT(Object_08AC524C_position, 0x0) {
    GT_STRUCT_BEGIN(Object_08AC524C_position, 0x0)
};

GT_STRUCT(Object_08AC524C_queue, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC524C_queue, 0x1c)
    GT_MEMBER(u32, index, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, base, 0x10);
    GT_MEMBER(u32, stride, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AC524C_seek_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08AC524C_seek_table, 0x18)
    GT_MEMBER(u32, read_callback, 0x10);
    GT_MEMBER(u32, seek_callback, 0x14);
};

GT_STRUCT(Object_08AC524C_start_of_data, 0x3) {
    GT_STRUCT_BEGIN(Object_08AC524C_start_of_data, 0x3)
    GT_MEMBER(u8, data_magic_0, 0x0);
    GT_MEMBER(u8, data_magic_1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08AC524C_tag_size, 0x0) {
    GT_STRUCT_BEGIN(Object_08AC524C_tag_size, 0x0)
};

GT_STRUCT(Object_08AC524C_tail, 0x3) {
    GT_STRUCT_BEGIN(Object_08AC524C_tail, 0x3)
    GT_MEMBER(u8, tag_magic_0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, tag_magic_2, 0x2);
};

GT_STRUCT(Object_08AC64BC, 0x158) {
    GT_STRUCT_BEGIN(Object_08AC64BC, 0x158)
    GT_MEMBER(Object_08AC0290_1, f8, 0x8);
};

GT_STRUCT(Object_08AC6704, 0x25e8) {
    GT_STRUCT_BEGIN(Object_08AC6704, 0x25e8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACD7F4_1, f8, 0x8);
    GT_MEMBER(Object_08AC43FC, f460, 0x460);
    GT_MEMBER(u32, f2598, 0x2598);
    GT_MEMBER(float, f259C, 0x259c);
    GT_MEMBER(u32, f25A0, 0x25a0);
    GT_MEMBER(float, f25A4, 0x25a4);
    GT_MEMBER(u32, f25A8, 0x25a8);
    GT_MEMBER(u32, f25AC, 0x25ac);
    GT_MEMBER(u8, f25B0, 0x25b0);
    GT_MEMBER(u8, f25B1, 0x25b1);
    GT_MEMBER(u8, f25B2, 0x25b2);
    GT_MEMBER(u8, f25B3, 0x25b3);
    GT_MEMBER(u8, f25B4, 0x25b4);
    GT_MEMBER(u32, f25B8, 0x25b8);
    GT_MEMBER(u32, f25BC, 0x25bc);
    GT_MEMBER(u32, f25C0, 0x25c0);
    GT_MEMBER(u8, f25DC, 0x25dc);
    GT_MEMBER(u32, f25E0, 0x25e0);
    GT_MEMBER(u32, f25E4, 0x25e4);
};

GT_STRUCT(Object_08AC6928, 0x118) {
    GT_STRUCT_BEGIN(Object_08AC6928, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
};

GT_STRUCT(Object_08AC6974, 0x118) {
    GT_STRUCT_BEGIN(Object_08AC6974, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
};

GT_STRUCT(Object_08AC69C0_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC69C0_entry, 0x1c)
    GT_MEMBER(u32, id, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AC69F4, 0x6d4) {
    GT_STRUCT_BEGIN(Object_08AC69F4, 0x6d4)
    GT_MEMBER(Ptr<Object_08AC6A10>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACD404_1, lock, 0x8);
    GT_MEMBER(Object_08AC0290_1, f438, 0x438);
    GT_MEMBER(u8, f594, 0x594);
    GT_MEMBER(u32, f598, 0x598);
    GT_MEMBER(u32, f59C, 0x59c);
    GT_MEMBER(u32, f5A0, 0x5a0);
    GT_MEMBER(u32, scaled_value, 0x5a4);
    GT_MEMBER(u32, f5A8, 0x5a8);
    GT_MEMBER(u32, f5AC, 0x5ac);
    GT_MEMBER(u32, f5B0, 0x5b0);
    GT_MEMBER(u32, f5B4, 0x5b4);
    GT_MEMBER(u32, f5B8, 0x5b8);
    GT_MEMBER(Object_08AC6974, f5BC, 0x5bc);
};

GT_STRUCT(Object_08AC6A10, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC6A10, 0x4)
    GT_MEMBER(Ptr<Object_08AC6C48_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC6B24_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC6B24_record, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08AC6C48_table, 0x30) {
    GT_STRUCT_BEGIN(Object_08AC6C48_table, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08AC6C60_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC6C60_entry, 0x1c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AC6D38_slot, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC6D38_slot, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AC6E68_1, 0x554) {
    GT_STRUCT_BEGIN(Object_08AC6E68_1, 0x554)
    GT_MEMBER(float, f550, 0x550);
};

GT_STRUCT(Object_08AC6E78_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC6E78_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC6F3C, 0x6ac) {
    GT_STRUCT_BEGIN(Object_08AC6F3C, 0x6ac)
    GT_MEMBER(Object_08ACD404_1, queue_lock, 0x8);
    GT_MEMBER(float, volume, 0x550);
    GT_MEMBER(float, base, 0x554);
    GT_MEMBER(float, fade_level, 0x558);
    GT_MEMBER(float, rise_rate, 0x55c);
    GT_MEMBER(float, fall_rate, 0x560);
    GT_MEMBER(u8, f565, 0x565);
    GT_MEMBER(u8, f566, 0x566);
    GT_MEMBER(u8, f568, 0x568);
    GT_MEMBER(Object_08B242AC, stream, 0x578);
};

GT_STRUCT(Object_08AC6FE0, 0x48) {
    GT_STRUCT_BEGIN(Object_08AC6FE0, 0x48)
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, is_decode_finished, 0x29);
    GT_MEMBER(u32, stream_handle, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, frame_limit, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08AC7288, 0x6d4) {
    GT_STRUCT_BEGIN(Object_08AC7288, 0x6d4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x8);
    GT_MEMBER(Object_08AC0290_1, f438, 0x438);
    GT_MEMBER(u8, f594, 0x594);
    GT_MEMBER(u32, f598, 0x598);
    GT_MEMBER(u32, f59C, 0x59c);
    GT_MEMBER(u32, f5A0, 0x5a0);
    GT_MEMBER(u32, f5A4, 0x5a4);
    GT_MEMBER(u32, f5A8, 0x5a8);
    GT_MEMBER(u32, f5AC, 0x5ac);
    GT_MEMBER(u32, f5B0, 0x5b0);
    GT_MEMBER(u32, f5B4, 0x5b4);
    GT_MEMBER(u32, f5B8, 0x5b8);
    GT_MEMBER(Object_08AC6974, mutex_holder, 0x5bc);
};

GT_STRUCT(Object_08AC7384_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC7384_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC7384_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC7384_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC7384_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC7384_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC766C, 0x604) {
    GT_STRUCT_BEGIN(Object_08AC766C, 0x604)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACD404_1, mutex, 0x8);
    GT_MEMBER(Object_08AC0290_1, worker, 0x438);
    GT_MEMBER(u32, f5A4, 0x5a4);
    GT_MEMBER(Object_08AC6FE0, f5BC, 0x5bc);
};

GT_STRUCT(Object_08AC79B0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC79B0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC7E5C>, f4, 0x4);
};

GT_STRUCT(Object_08AC79B0_slot, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC79B0_slot, 0x1c)
    GT_MEMBER(u32, answer, 0x0);
    GT_MEMBER(u32, target, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, extra, 0x18);
};

GT_STRUCT(Object_08AC7A98, 0x20684) {
    GT_STRUCT_BEGIN(Object_08AC7A98, 0x20684)
    GT_MEMBER(Object_08ACD404_1, lock, 0x8);
    GT_MEMBER(u8, running, 0x567);
    GT_MEMBER(Object_08B242AC, state, 0x578);
    GT_MEMBER(u8, samples, 0x20680);
};

GT_STRUCT(Object_08AC7E5C, 0x604) {
    GT_STRUCT_BEGIN(Object_08AC7E5C, 0x604)
    GT_MEMBER(Object_08ACD404_1, lock, 0x8);
    GT_MEMBER(u8, loop_flag, 0x564);
    GT_MEMBER(u8, is_running, 0x566);
    GT_MEMBER(u8, f567, 0x567);
    GT_MEMBER(u8, f568, 0x568);
    GT_MEMBER(u8, f569, 0x569);
    GT_MEMBER(u32, first_thread, 0x570);
    GT_MEMBER(u32, second_thread, 0x574);
    GT_MEMBER(u32, f584, 0x584);
    GT_MEMBER(u8, f594, 0x594);
    GT_MEMBER(u32, position, 0x598);
    GT_MEMBER(u32, block_bytes, 0x5a0);
    GT_MEMBER(u32, f5A8, 0x5a8);
    GT_MEMBER(u32, a, 0x5ac);
    GT_MEMBER(u32, b, 0x5b0);
    GT_MEMBER(u32, c, 0x5b4);
    GT_MEMBER(u32, f5B8, 0x5b8);
    GT_MEMBER(Object_08AC6FE0, decoder, 0x5bc);
};

GT_STRUCT(Object_08AC7EDC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC7EDC, 0x1c)
    GT_MEMBER(Ptr<Object_08ACD404_1>, lock, 0x4);
    GT_MEMBER(Ptr<Object_08ACD404_1>, worker, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, callback, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, reporter, 0x18);
};

GT_STRUCT(Object_08AC84E4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC84E4, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AC8964_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08AC8964_1, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AC8B7C, 0x118) {
    GT_STRUCT_BEGIN(Object_08AC8B7C, 0x118)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC8B7C>, self_pointer, 0x4);
    GT_MEMBER(Object_08AD5834, f8, 0x8);
};

GT_STRUCT(Object_08AC8BAC, 0x118) {
    GT_STRUCT_BEGIN(Object_08AC8BAC, 0x118)
    GT_MEMBER(Ptr<Object_08AC8BDC>, owner, 0x0);
    GT_MEMBER(Ptr<Object_08AC8BAC>, self_pointer, 0x4);
    GT_MEMBER(Object_08AD5834, f8, 0x8);
};

GT_STRUCT(Object_08AC8BDC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC8BDC, 0x4)
    GT_MEMBER(Ptr<Object_08AC8BDC_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AC8BDC_0, 0x48) {
    GT_STRUCT_BEGIN(Object_08AC8BDC_0, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08AC8CF0_result, 0x11) {
    GT_STRUCT_BEGIN(Object_08AC8CF0_result, 0x11)
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08AC8D20_kListHeadC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC8D20_kListHeadC, 0x4)
    GT_MEMBER(Ptr<Object_08AC8D20_node>, f0, 0x0);
};

GT_STRUCT(Object_08AC8D20_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC8D20_node, 0xc)
    GT_MEMBER(Ptr<Object_08AC8D20_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC8D20_node>, next, 0x8);
};

GT_STRUCT(Object_08AC8D20_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC8D20_object, 0x4)
    GT_MEMBER(Ptr<Object_08AC8D20_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AC8D20_object_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08AC8D20_object_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AC8DC8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC8DC8_1, 0x8)
    GT_MEMBER(Ptr<Object_08AD35C8>, block, 0x4);
};

GT_STRUCT(Object_08AC8E20_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC8E20_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC8E20_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC8E20_result, 0x4d) {
    GT_STRUCT_BEGIN(Object_08AC8E20_result, 0x4d)
    GT_MEMBER(u8, f4C, 0x4c);
};

GT_STRUCT(Object_08AC8F74_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC8F74_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC8F74_payload>, payload, 0x4);
};

GT_STRUCT(Object_08AC8F74_payload, 0x118) {
    GT_STRUCT_BEGIN(Object_08AC8F74_payload, 0x118)
    GT_MEMBER(Object_08AD5834, f8, 0x8);
};

GT_STRUCT(Object_08AC90BC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC90BC_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC90BC_object>, f4, 0x4);
};

GT_STRUCT(Object_08AC90BC_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC90BC_object, 0xc)
    GT_MEMBER(Ptr<Object_08AC90BC_table>, table, 0x8);
};

GT_STRUCT(Object_08AC90BC_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08AC90BC_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AC90D0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC90D0_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC90D0_object>, f4, 0x4);
};

GT_STRUCT(Object_08AC90D0_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC90D0_object, 0xc)
    GT_MEMBER(Ptr<Object_08AC90D0_table>, table, 0x8);
};

GT_STRUCT(Object_08AC90D0_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC90D0_table, 0xc)
    GT_MEMBER(u32, target, 0x8);
};

GT_STRUCT(Object_08AC90F0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC90F0_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC90F0_object>, f4, 0x4);
};

GT_STRUCT(Object_08AC90F0_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC90F0_object, 0xc)
    GT_MEMBER(Ptr<Object_08AC90F0_table>, table, 0x8);
};

GT_STRUCT(Object_08AC90F0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08AC90F0_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08AC9104_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9104_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC9104_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC9104_result, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AC9104_result, 0x4c)
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08AC9110_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9110_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC9110_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC9110_result, 0x38) {
    GT_STRUCT_BEGIN(Object_08AC9110_result, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AC911C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC911C_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC911C_1_4>, f4, 0x4);
};

GT_STRUCT(Object_08AC911C_result, 0x38) {
    GT_STRUCT_BEGIN(Object_08AC911C_result, 0x38)
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08AC911C_1_4, 0x40) {
    GT_STRUCT_BEGIN(Object_08AC911C_1_4, 0x40)
    GT_MEMBER(Object_08AC911C_result, f8, 0x8);
};

GT_STRUCT(Object_08AC9130_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9130_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC9130_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC9130_result, 0x44) {
    GT_STRUCT_BEGIN(Object_08AC9130_result, 0x44)
    GT_MEMBER(float, f40, 0x40);
};

GT_STRUCT(Object_08AC913C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC913C_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC913C_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC913C_result, 0x48) {
    GT_STRUCT_BEGIN(Object_08AC913C_result, 0x48)
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_08AC9148_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9148_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC9148_member>, f4, 0x4);
};

GT_STRUCT(Object_08AC9148_member, 0x110) {
    GT_STRUCT_BEGIN(Object_08AC9148_member, 0x110)
    GT_MEMBER(Object_08AD5990, float_array, 0x8);
};

GT_STRUCT(Object_08AC91D0, 0x38) {
    GT_STRUCT_BEGIN(Object_08AC91D0, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Ptr<Object_08AC9294>, owner, 0x28);
    GT_MEMBER(Ptr<Object_08AC91D0>, self_pointer, 0x2c);
    GT_MEMBER(u32, key, 0x30);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, f35, 0x35);
};

GT_STRUCT(Object_08AC9240, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AC9240, 0x3c)
    GT_MEMBER(u32, capacity, 0x18);
    GT_MEMBER(Ptr<Object_08B1CEF0>, table, 0x1c);
    GT_MEMBER(Ptr<Object_08B1CF70_1>, f20, 0x20);
    GT_MEMBER(Ptr<u32>, slot_values, 0x24);
    GT_MEMBER(Ptr<Object_08AC9294>, f28, 0x28);
    GT_MEMBER(Ptr<Object_08AC9240>, f2C, 0x2c);
    GT_MEMBER(Object_08C3D0C8, record_list, 0x30);
};

GT_STRUCT(Object_08AC9294, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC9294, 0x4)
    GT_MEMBER(Ptr<Object_08AC960C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AC93D0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC93D0_2, 0x4)
    GT_MEMBER(u32, owner, 0x0);
};

GT_STRUCT(Object_08AC93D0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC93D0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AC93D0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC93D0_node, 0xc)
    GT_MEMBER(Ptr<Object_08AD3798>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC93D0_node>, next, 0x8);
};

GT_STRUCT(Object_08AC9470_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9470_1, 0x8)
    GT_MEMBER(Ptr<Object_08AD5624>, f4, 0x4);
};

GT_STRUCT(Object_08AC9490_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9490_result, 0x8)
    GT_MEMBER(Ptr<Object_08AC9294>, f0, 0x0);
    GT_MEMBER(u32, index, 0x4);
};

GT_STRUCT(Object_08AC9498_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9498_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC94B8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC94B8_1, 0x8)
    GT_MEMBER(u32, state, 0x4);
};

GT_STRUCT(Object_08AC94B8_2, 0x44) {
    GT_STRUCT_BEGIN(Object_08AC94B8_2, 0x44)
    GT_MEMBER(Object_08AD5098_from[1], source, 0x0);
};

GT_STRUCT(Object_08AC94DC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC94DC_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC94DC_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC94DC_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08AC94DC_result, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08AC94E8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC94E8_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC94E8_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC94E8_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AC94E8_result, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08AC94F4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC94F4_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC94F4_result>, f4, 0x4);
};

GT_STRUCT(Object_08AC94F4_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08AC94F4_result, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08AC9500_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9500_1, 0x8)
    GT_MEMBER(u32, entry, 0x4);
};

GT_STRUCT(Object_08AC9528_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9528_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC9528_object>, f4, 0x4);
};

GT_STRUCT(Object_08AC9528_object, 0x35) {
    GT_STRUCT_BEGIN(Object_08AC9528_object, 0x35)
    GT_MEMBER(u8, f34, 0x34);
};

GT_STRUCT(Object_08AC9540_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9540_1, 0x8)
    GT_MEMBER(Ptr<Object_08AD56AC>, item, 0x4);
};

GT_STRUCT(Object_08AC960C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC960C_1, 0x8)
    GT_MEMBER(Ptr<Object_08AD57F8>, f4, 0x4);
};

GT_STRUCT(Object_08AC960C_table, 0x74) {
    GT_STRUCT_BEGIN(Object_08AC960C_table, 0x74)
    GT_MEMBER(u32, function_pointer, 0x70);
};

GT_STRUCT(Object_08AC9630_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9630_1, 0x8)
    GT_MEMBER(Ptr<Object_08AD5658>, f4, 0x4);
};

GT_STRUCT(Object_08AC972C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC972C_3, 0x8)
    GT_MEMBER(Ptr<Object_08AC972C_3_4>, f4, 0x4);
};

GT_STRUCT(Object_08AC972C_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC972C_begin, 0x8)
    GT_MEMBER(Ptr<u32>, cursor, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08AC972C_3_4, 0x38) {
    GT_STRUCT_BEGIN(Object_08AC972C_3_4, 0x38)
    GT_MEMBER(Object_08AC972C_begin, f30, 0x30);
};

GT_STRUCT(Object_08AC972C_element, 0x14) {
    GT_STRUCT_BEGIN(Object_08AC972C_element, 0x14)
    GT_MEMBER(u32, inner, 0x10);
};

GT_STRUCT(Object_08AC9854_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9854_1, 0x8)
    GT_MEMBER(Ptr<Object_08AD5658>, item, 0x4);
};

GT_STRUCT(Object_08AC98C0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC98C0_1, 0x8)
    GT_MEMBER(Ptr<Object_08AC9240>, block, 0x4);
};

GT_STRUCT(Object_08AC99A4_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08AC99A4_entry, 0xc)
    GT_MEMBER(Ptr<Object_08AC99A4_result>, node, 0x0);
    GT_MEMBER(Ptr<Object_08AC99A4_entry>, next, 0x8);
};

GT_STRUCT(Object_08AC99A4_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08AC99A4_result, 0x18)
    GT_MEMBER(u32, first_key, 0x10);
    GT_MEMBER(u32, second_key, 0x14);
};

GT_STRUCT(Object_08AC9A8C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9A8C_1, 0x8)
    GT_MEMBER(Ptr<Object_08AD37F8>, item, 0x4);
};

GT_STRUCT(Object_08AC9B54_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AC9B54_1, 0x8)
    GT_MEMBER(Ptr<Object_08ADB33C>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AC9CC8_begin, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC9CC8_begin, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08AC9CC8_object, 0x14) {
    GT_STRUCT_BEGIN(Object_08AC9CC8_object, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08ACAA20_record, 0x44) {
    GT_STRUCT_BEGIN(Object_08ACAA20_record, 0x44)
    GT_MEMBER(u8, name, 0x0);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08ACAA20_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACAA20_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACA300, 0x224) {
    GT_STRUCT_BEGIN(Object_08ACA300, 0x224)
    GT_MEMBER(Object_08ACAA20_record[8], records, 0x0);
    GT_MEMBER(Object_08ACAA20_4, f220, 0x220);
};

GT_STRUCT(Object_08ACA378, 0x224) {
    GT_STRUCT_BEGIN(Object_08ACA378, 0x224)
    GT_MEMBER(u32, f220, 0x220);
};

GT_STRUCT(Object_08ACA378_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACA378_2, 0x4)
    GT_MEMBER(u32, entry, 0x0);
};

GT_STRUCT(Object_08ACA3B0, 0x224) {
    GT_STRUCT_BEGIN(Object_08ACA3B0, 0x224)
    GT_MEMBER(u32, f220, 0x220);
};

GT_STRUCT(Object_08ACA3B8, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACA3B8, 0x8)
    GT_MEMBER(Ptr<Object_08ACA300>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ACA3D4, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACA3D4, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ACA3E0, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACA3E0, 0x8)
    GT_MEMBER(Ptr<Object_08ACA3E0_4>, f4, 0x4);
};

GT_STRUCT(Object_08ACA3E0_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08ACA3E0_4, 0x0)
};

GT_STRUCT(Object_08ACA3F4, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACA3F4, 0x8)
    GT_MEMBER(Ptr<Object_08ACA3B0>, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08ACA438, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACA438, 0x8)
    GT_MEMBER(Ptr<Object_08ACA378>, f0, 0x0);
    GT_MEMBER(u32, extra, 0x4);
};

GT_STRUCT(Object_08ACA460, 0x234) {
    GT_STRUCT_BEGIN(Object_08ACA460, 0x234)
    GT_MEMBER(u32, tag, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACA300, f8, 0x8);
    GT_MEMBER(Object_08ACA3B8, f22C, 0x22c);
};

GT_STRUCT(Object_08ACA584_1, 0x234) {
    GT_STRUCT_BEGIN(Object_08ACA584_1, 0x234)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACA3D4, f22C, 0x22c);
};

GT_STRUCT(Object_08ACA5D4_1, 0x234) {
    GT_STRUCT_BEGIN(Object_08ACA5D4_1, 0x234)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACA3E0, f22C, 0x22c);
};

GT_STRUCT(Object_08ACA624_1, 0x234) {
    GT_STRUCT_BEGIN(Object_08ACA624_1, 0x234)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACA3F4, f22C, 0x22c);
};

GT_STRUCT(Object_08ACA674_1, 0x234) {
    GT_STRUCT_BEGIN(Object_08ACA674_1, 0x234)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACA300, value_string, 0x8);
    GT_MEMBER(Object_08ACA438, held_entries, 0x22c);
};

GT_STRUCT(Object_08ACA754_1, 0x3) {
    GT_STRUCT_BEGIN(Object_08ACA754_1, 0x3)
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08ACA970, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACA970, 0x8)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(Ptr<Object_08ACA970_object>, f4, 0x4);
};

GT_STRUCT(Object_08ACA970_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACA970_object, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08ACAD3C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACAD3C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, generation, 0x4);
};

GT_STRUCT(Object_08ACADA8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACADA8_2, 0x4)
    GT_MEMBER(u32, handle, 0x0);
};

GT_STRUCT(Object_08ACB048, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACB048, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, slot, 0x4);
};

GT_STRUCT(Object_08ACB0D8, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACB0D8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08ACB168, 0x150) {
    GT_STRUCT_BEGIN(Object_08ACB168, 0x150)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x60);
};

GT_STRUCT(Object_08ACB30C, 0x150) {
    GT_STRUCT_BEGIN(Object_08ACB30C, 0x150)
    GT_MEMBER(Ptr<Object_08ACB30C_0>, f0, 0x0);
    GT_MEMBER(Object_08ACD404_1, lock, 0x60);
};

GT_STRUCT(Object_08ACB30C_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08ACB30C_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08ACB358, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACB358, 0x4)
    GT_MEMBER(Ptr<Object_08ACB30C>, f0, 0x0);
};

GT_STRUCT(Object_08ACB484, 0x150) {
    GT_STRUCT_BEGIN(Object_08ACB484, 0x150)
    GT_MEMBER(Ptr<Object_08ACB484_0>, f0, 0x0);
    GT_MEMBER(Object_08ACD404_1, f60, 0x60);
};

GT_STRUCT(Object_08ACB484_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08ACB484_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08ACB500_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACB500_object, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08ACB604, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACB604, 0x8)
    GT_MEMBER(Ptr<Object_08ACB168>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08ACB6A0, 0x60c) {
    GT_STRUCT_BEGIN(Object_08ACB6A0, 0x60c)
    GT_MEMBER(Ptr<Object_08ACB168>, created_object, 0x0);
    GT_MEMBER(u32, table_object, 0x4);
    GT_MEMBER(u32, f608, 0x608);
};

GT_STRUCT(Object_08ACB73C, 0x198) {
    GT_STRUCT_BEGIN(Object_08ACB73C, 0x198)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u8, answer_received, 0xa4);
    GT_MEMBER(u8, fA5, 0xa5);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0xa8);
};

GT_STRUCT(Object_08ACB788_destination, 0x10) {
    GT_STRUCT_BEGIN(Object_08ACB788_destination, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACB788, 0x198) {
    GT_STRUCT_BEGIN(Object_08ACB788, 0x198)
    GT_MEMBER(Ptr<Object_08ACBC78_vtable>, vtable, 0x0);
    GT_MEMBER(Object_08ACB788_destination, destination, 0x60);
    GT_MEMBER(u8, is_busy, 0xa4);
    GT_MEMBER(u8, fA5, 0xa5);
    GT_MEMBER(Object_08ACD404_1, lock, 0xa8);
};

GT_STRUCT(Object_08ACB788_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08ACB788_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ACB788_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08ACB788_1, 0x40)
    GT_MEMBER(Object_08ACB788_1_0[4], requests, 0x0);
};

GT_STRUCT(Object_08ACB910, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACB910, 0x4)
    GT_MEMBER(Ptr<Object_08ACB788>, f0, 0x0);
};

GT_STRUCT(Object_08ACB910_1, 0x44) {
    GT_STRUCT_BEGIN(Object_08ACB910_1, 0x44)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, id, 0x4);
    GT_MEMBER(u32, priority_1_1, 0xc);
    GT_MEMBER(u32, priority_1_3, 0x10);
    GT_MEMBER(u32, priority_1_2, 0x14);
    GT_MEMBER(u32, priority_1_0, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08ACBA4C, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACBA4C, 0x4)
    GT_MEMBER(Ptr<Object_08ACBA4C_inner>, f0, 0x0);
};

GT_STRUCT(Object_08ACBA4C_inner, 0xa5) {
    GT_STRUCT_BEGIN(Object_08ACBA4C_inner, 0xa5)
    GT_MEMBER(u8, fA4, 0xa4);
};

GT_STRUCT(Object_08ACBBA8, 0x198) {
    GT_STRUCT_BEGIN(Object_08ACBBA8, 0x198)
    GT_MEMBER(u8, fA4, 0xa4);
    GT_MEMBER(u8, fA5, 0xa5);
    GT_MEMBER(Object_08ACD404_1, shutdown_lock, 0xa8);
};

GT_STRUCT(Object_08ACBC78_vtable, 0x20) {
    GT_STRUCT_BEGIN(Object_08ACBC78_vtable, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08ACC0EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACC0EC, 0x8)
    GT_MEMBER(Ptr<Object_08ACB788>, busy_object, 0x0);
    GT_MEMBER(Ptr<Object_08ACC0F4_object>, f4, 0x4);
};

GT_STRUCT(Object_08ACC0F4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACC0F4_object, 0x4)
    GT_MEMBER(Ptr<Object_08ACC0F4_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08ACC0F4_object_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACC0F4_object_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACC2BC, 0x2dc) {
    GT_STRUCT_BEGIN(Object_08ACC2BC, 0x2dc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x60);
    GT_MEMBER(u32, f2D8, 0x2d8);
};

GT_STRUCT(Object_08ACC4A4, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACC4A4, 0x4)
    GT_MEMBER(Ptr<Object_08ACB30C>, f0, 0x0);
};

GT_STRUCT(Object_08ACC5DC, 0x150) {
    GT_STRUCT_BEGIN(Object_08ACC5DC, 0x150)
    GT_MEMBER(Object_08ACD404_1, handle, 0x60);
};

GT_STRUCT(Object_08ACC624, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACC624, 0x4)
    GT_MEMBER(Ptr<Object_08ACC5DC>, message_dialog, 0x0);
};

GT_STRUCT(Object_08ACC6B4, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACC6B4, 0x8)
    GT_MEMBER(Ptr<Object_08ACB30C>, dialog, 0x0);
    GT_MEMBER(Ptr<Object_08ACC6BC_object>, f4, 0x4);
};

GT_STRUCT(Object_08ACC6BC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACC6BC_object, 0x4)
    GT_MEMBER(Ptr<Object_08ACC6BC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08ACC6BC_object_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACC6BC_object_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACC704_block, 0x288) {
    GT_STRUCT_BEGIN(Object_08ACC704_block, 0x288)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, priority_5_1, 0xc);
    GT_MEMBER(u32, priority_1_2, 0x10);
    GT_MEMBER(u32, priority_1_1, 0x14);
    GT_MEMBER(u32, priority_6_0, 0x18);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u8, message_text, 0x3c);
    GT_MEMBER(u8, f23B, 0x23b);
    GT_MEMBER(u32, f23C, 0x23c);
    GT_MEMBER(u32, f240, 0x240);
    GT_MEMBER(u8, f244, 0x244);
    GT_MEMBER(u8, f284, 0x284);
};

GT_STRUCT(Object_08ACCD34, 0x51c) {
    GT_STRUCT_BEGIN(Object_08ACCD34, 0x51c)
    GT_MEMBER(u8, hurry, 0x304);
    GT_MEMBER(u32, f518, 0x518);
};

GT_STRUCT(Object_08ACCD34_1, 0xf0) {
    GT_STRUCT_BEGIN(Object_08ACCD34_1, 0xf0)
    GT_MEMBER(Object_08ACD404_1, f0, 0x0);
};

GT_STRUCT(Object_08ACCD34_argument1, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACCD34_argument1, 0x8)
    GT_MEMBER(u32, record, 0x4);
};

GT_STRUCT(Object_08ACCD54, 0x305) {
    GT_STRUCT_BEGIN(Object_08ACCD54, 0x305)
    GT_MEMBER(u8, f304, 0x304);
};

GT_STRUCT(Object_08ACCD54_1, 0x144) {
    GT_STRUCT_BEGIN(Object_08ACCD54_1, 0x144)
    GT_MEMBER(Object_08ACD404_1, signal, 0x54);
};

GT_STRUCT(Object_08ACCD54_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACCD54_3, 0x4)
    GT_MEMBER(u32, init_flag, 0x0);
};

GT_STRUCT(Object_08ACCD54_second, 0x18) {
    GT_STRUCT_BEGIN(Object_08ACCD54_second, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<u8>, source, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08ACCF00, 0x14) {
    GT_STRUCT_BEGIN(Object_08ACCF00, 0x14)
    GT_MEMBER(u32, memory, 0x0);
    GT_MEMBER(u32, index, 0x4);
};

GT_STRUCT(Object_08ACCF90, 0x2008) {
    GT_STRUCT_BEGIN(Object_08ACCF90, 0x2008)
    GT_MEMBER(u32, f2004, 0x2004);
};

GT_STRUCT(Object_08ACCFF8_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08ACCFF8_entry, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08ACCFF8_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08ACCFF8_result, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08ACD55C_slot, 0x424) {
    GT_STRUCT_BEGIN(Object_08ACD55C_slot, 0x424)
    GT_MEMBER(Object_08ACD404_1, f334, 0x334);
};

GT_STRUCT(Object_08ACD5D4_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_08ACD5D4_slot, 0x10)
    GT_MEMBER(Ptr<Object_0880D054_2>, destination, 0x0);
    GT_MEMBER(u32, record, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ACE5CC_1, 0x118) {
    GT_STRUCT_BEGIN(Object_08ACE5CC_1, 0x118)
    GT_MEMBER(Object_08ACD404_1, f28, 0x28);
};

GT_STRUCT(Object_08ACE9DC_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08ACE9DC_2, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ACEA1C_1, 0xf0) {
    GT_STRUCT_BEGIN(Object_08ACEA1C_1, 0xf0)
    GT_MEMBER(u32, worker_handle, 0xd0);
    GT_MEMBER(u8, fD4, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(Ptr<u8>, buffer, 0xe4);
    GT_MEMBER(u32, answer, 0xe8);
    GT_MEMBER(u8, fED, 0xed);
};

GT_STRUCT(Object_08ACEB40_2, 0x134) {
    GT_STRUCT_BEGIN(Object_08ACEB40_2, 0x134)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08ACD404_1, flags, 0x44);
};

GT_STRUCT(Object_08ACEB40_element, 0x4f8) {
    GT_STRUCT_BEGIN(Object_08ACEB40_element, 0x4f8)
    GT_MEMBER(Ptr<Object_08ACEB40_2>, f4C8, 0x4c8);
    GT_MEMBER(u8, f4F5, 0x4f5);
};

GT_STRUCT(Object_08ACEFD4, 0x640) {
    GT_STRUCT_BEGIN(Object_08ACEFD4, 0x640)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, vblank_count, 0x18);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(Object_08ACD7F4_1, lock, 0xb8);
    GT_MEMBER(Object_08B1BC98, f528, 0x528);
};

GT_STRUCT(Object_08ACF010_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08ACF010_table, 0x10)
    GT_MEMBER(u32[2], step_values, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, previous_value, 0xc);
};

GT_STRUCT(Object_08ACF134, 0x0) {
    GT_STRUCT_BEGIN(Object_08ACF134, 0x0)
};

GT_STRUCT(Object_08ACF13C, 0x0) {
    GT_STRUCT_BEGIN(Object_08ACF13C, 0x0)
};

GT_STRUCT(Object_08ACF184, 0x524) {
    GT_STRUCT_BEGIN(Object_08ACF184, 0x524)
    GT_MEMBER(Object_08AF5164, subobjects, 0xfc);
};

GT_STRUCT(Object_08ACF390_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACF390_slot, 0x4)
    GT_MEMBER(u32, timer, 0x0);
};

GT_STRUCT(Object_08ACF49C_at_, 0x88) {
    GT_STRUCT_BEGIN(Object_08ACF49C_at_, 0x88)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control, 0x4);
    GT_MEMBER(Ptr<Object_08ACF49C_at_>, previous, 0x80);
    GT_MEMBER(Ptr<Object_08ACF49C_at_>, f84, 0x84);
};

GT_STRUCT(Object_08ACF49C_chunk, 0x18) {
    GT_STRUCT_BEGIN(Object_08ACF49C_chunk, 0x18)
    GT_MEMBER(Ptr<Object_08ACF49C_at_>, head, 0x0);
    GT_MEMBER(Ptr<Object_08ACF49C_at_>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08ACF49C_cursor, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACF49C_cursor, 0x4)
    GT_MEMBER(Ptr<Object_08ACF49C_at_>, current, 0x0);
};

GT_STRUCT(Object_08ACF7EC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08ACF7EC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control, 0x4);
};

GT_STRUCT(Object_08ACFAF0_element, 0xd4) {
    GT_STRUCT_BEGIN(Object_08ACFAF0_element, 0xd4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACFAF0_element_v2, 0xd4) {
    GT_STRUCT_BEGIN(Object_08ACFAF0_element_v2, 0xd4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACFAF0_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACFAF0_vtable, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACFAF0_vtable_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACFAF0_vtable_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACFCF8_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACFCF8_vtable, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACFCF8_vtable_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACFCF8_vtable_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACFF00, 0x10) {
    GT_STRUCT_BEGIN(Object_08ACFF00, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, buffer_end, 0x4);
    GT_MEMBER(u32, buffer_size, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ACFF28, 0x10) {
    GT_STRUCT_BEGIN(Object_08ACFF28, 0x10)
    GT_MEMBER(u32, buffer_start, 0x0);
    GT_MEMBER(u32, buffer_end, 0x4);
    GT_MEMBER(u32, buffer_size, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08ACFF80, 0x64) {
    GT_STRUCT_BEGIN(Object_08ACFF80, 0x64)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f60, 0x60);
};

}  // namespace gt::game
