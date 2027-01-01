// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B601D0_address_bump, 0x8) {
    GT_STRUCT_BEGIN(Object_08B601D0_address_bump, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B60568_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B60568_2, 0x4)
    GT_MEMBER(Ptr<s8>, pattern, 0x0);
};

GT_STRUCT(Object_08B6065C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B6065C, 0x10)
    GT_MEMBER(Ptr<Object_08B6065C_following>, current, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08B6065C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B6065C_1, 0x1c)
    GT_MEMBER(Ptr<Object_08B6065C_position>, position, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08B6065C_following, 0x1) {
    GT_STRUCT_BEGIN(Object_08B6065C_following, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08B6065C_position, 0x1) {
    GT_STRUCT_BEGIN(Object_08B6065C_position, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08B60890_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08B60890_result, 0x0)
};

GT_STRUCT(Object_08B60910, 0xc) {
    GT_STRUCT_BEGIN(Object_08B60910, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C58EBC>, money_punctuation, 0x8);
};

GT_STRUCT(Object_08B60A94, 0xc) {
    GT_STRUCT_BEGIN(Object_08B60A94, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C5905C>, inner, 0x8);
};

GT_STRUCT(Object_08B60C98, 0xc) {
    GT_STRUCT_BEGIN(Object_08B60C98, 0xc)
    GT_MEMBER(Ptr<Object_08C5905C>, money_punctuation, 0x8);
};

GT_STRUCT(Object_08B60DB8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B60DB8, 0xc)
    GT_MEMBER(Ptr<Object_08C595BC>, number_punctuation, 0x8);
};

GT_STRUCT(Object_08B60EDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B60EDC, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B60F40, 0xc) {
    GT_STRUCT_BEGIN(Object_08B60F40, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C595BC>, inner, 0x8);
};

GT_STRUCT(Object_08B61010, 0x14) {
    GT_STRUCT_BEGIN(Object_08B61010, 0x14)
    GT_MEMBER(Ptr<u8>, name, 0x10);
};

GT_STRUCT(Object_08B61010_4, 0x24) {
    GT_STRUCT_BEGIN(Object_08B61010_4, 0x24)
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

GT_STRUCT(Object_08B610C0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B610C0, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C5A260>, string_table, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_0880D054_2>, f10, 0x10);
};

GT_STRUCT(Object_08B6151C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6151C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B61540, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61540, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, file, 0x0);
    GT_MEMBER(u8, is_open, 0x4);
};

GT_STRUCT(Object_08B61974, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61974, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, stream, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B6197C_1, 0x440) {
    GT_STRUCT_BEGIN(Object_08B6197C_1, 0x440)
    GT_MEMBER(Ptr<Object_08B7B3C0_1>, cursor, 0x0);
    GT_MEMBER(u32, unread_count, 0x4);
    GT_MEMBER(u32, free_space, 0x8);
    GT_MEMBER(u16, flags, 0xc);
    GT_MEMBER(s16, descriptor, 0xe);
    GT_MEMBER(Ptr<Object_08B7B3C0_1>, buffer_start, 0x10);
    GT_MEMBER(u32, capacity, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08B6197C_1>, handle, 0x1c);
    GT_MEMBER(u32, hook, 0x20);
    GT_MEMBER(u32, writer, 0x24);
    GT_MEMBER(u32, seek, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Ptr<Object_08B789A4_base_release_ungetc>, ungetc_pointer, 0x30);
    GT_MEMBER(u32, pushback_capacity, 0x34);
    GT_MEMBER(Ptr<Object_08B7B3C0_1>, saved_position, 0x38);
    GT_MEMBER(u32, saved_count, 0x3c);
    GT_MEMBER(Object_08B789A4_base_release_ungetc, ungetc_buffer, 0x40);
};

GT_STRUCT(Object_08B61A80_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61A80_1, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B61BD8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B61BD8_2, 0x4)
    GT_MEMBER(u32, flags, 0x0);
};

GT_STRUCT(Object_08B61CDC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61CDC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B61DF4_used_mask, 0x4) {
    GT_STRUCT_BEGIN(Object_08B61DF4_used_mask, 0x4)
    GT_MEMBER(u32, used_mask, 0x0);
};

GT_STRUCT(Object_08B61E98, 0x0) {
    GT_STRUCT_BEGIN(Object_08B61E98, 0x0)
};

GT_STRUCT(Object_08B61E98_block, 0x1) {
    GT_STRUCT_BEGIN(Object_08B61E98_block, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B61E98_counters, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61E98_counters, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B61FC8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B61FC8, 0x4)
    GT_MEMBER(Ptr<Object_08B61FC8_next>, f0, 0x0);
};

GT_STRUCT(Object_08B61FC8_next, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B61FC8_next, 0x3c)
    GT_MEMBER(Ptr<Object_08B61FC8_next>, next, 0x10);
    GT_MEMBER(Object_08B733F0, f30, 0x30);
};

GT_STRUCT(Object_08B62178_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62178_result, 0x4)
    GT_MEMBER(Ptr<Object_08B62260_header>, f0, 0x0);
};

GT_STRUCT(Object_08B62198_block, 0x38) {
    GT_STRUCT_BEGIN(Object_08B62198_block, 0x38)
    GT_MEMBER(Ptr<Object_08B62198_block>, f10, 0x10);
    GT_MEMBER(u32, count, 0x14);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, magic_0, 0x30);
    GT_MEMBER(u32, magic_1, 0x34);
};

GT_STRUCT(Object_08B62198_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62198_list, 0x8)
    GT_MEMBER(Ptr<Object_08B62198_block>, head, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B62260_header, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B62260_header, 0x3c)
    GT_MEMBER(Ptr<Object_08B62260_header>, f10, 0x10);
    GT_MEMBER(u32, handler_count, 0x14);
    GT_MEMBER(Object_08B733F0, exception, 0x30);
};

GT_STRUCT(Object_08B62318_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62318_answer, 0x8)
    GT_MEMBER(u32, uncaught_exception_count, 0x4);
};

GT_STRUCT(Object_08B62450_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B62450_1, 0x0)
};

GT_STRUCT(Object_08B6258C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6258C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6259C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6259C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08B626D0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B626D0, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B62804_inner>, inner_object, 0x8);
};

GT_STRUCT(Object_08B62724_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62724_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B62724, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B62724, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B62724_14[1], f14, 0x14);
};

GT_STRUCT(Object_08B6278C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6278C_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B627A0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B627A0, 0x8)
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08B627A0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B627A0_1, 0x8)
    GT_MEMBER(Ptr<Object_08B627A0_1_0>, vtable, 0x0);
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08B627A0_1_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08B627A0_1_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B62804_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62804_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B62804_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62804_inner, 0x4)
    GT_MEMBER(Ptr<Object_08B62804_inner_0>, vtable, 0x0);
};

GT_STRUCT(Object_08B62804_inner_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B62804_inner_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B6283C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6283C_3, 0x8)
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08B6283C_5, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6283C_5, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6283C_7, 0x10) {
    GT_STRUCT_BEGIN(Object_08B6283C_7, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B62884_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62884_1, 0x8)
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08B62884_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B62884_3, 0x10)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B62A04_merged_object>, previous, 0xc);
};

GT_STRUCT(Object_08B62934_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62934_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B62934_5, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62934_5, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B62934_7, 0x10) {
    GT_STRUCT_BEGIN(Object_08B62934_7, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B62A04_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62A04_2, 0x4)
    GT_MEMBER(u32, offset, 0x0);
};

GT_STRUCT(Object_08B62A04_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62A04_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B62A04_first_owner, 0x18) {
    GT_STRUCT_BEGIN(Object_08B62A04_first_owner, 0x18)
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Object_08B62A04_entry[1], entries, 0x10);
};

GT_STRUCT(Object_08B62A04_merged_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62A04_merged_object, 0x8)
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08B62A04_record_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62A04_record_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B62CD4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62CD4, 0x4)
    GT_MEMBER(u32, vtable, 0x0);
};

GT_STRUCT(Object_08B62CD4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62CD4_2, 0x4)
    GT_MEMBER(Ptr<Object_08B62CD4_2_0>, vtable, 0x0);
};

GT_STRUCT(Object_08B62CD4_2_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B62CD4_2_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B62CD4_info, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62CD4_info, 0x4)
    GT_MEMBER(Ptr<Object_08B62CD4_info_0>, f0, 0x0);
};

GT_STRUCT(Object_08B62CD4_info_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08B62CD4_info_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B62E34, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62E34, 0x4)
    GT_MEMBER(Ptr<Object_08B62E34_table>, table, 0x0);
};

GT_STRUCT(Object_08B62E34_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62E34_2, 0x4)
    GT_MEMBER(u32, current, 0x0);
};

GT_STRUCT(Object_08B62E34_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B62E34_table, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_08B62EA0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B62EA0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B62EA0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B62EA0_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6300C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6300C_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6300C_5, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6300C_5, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6300C_7, 0x14) {
    GT_STRUCT_BEGIN(Object_08B6300C_7, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B63574_1, 0x4e8) {
    GT_STRUCT_BEGIN(Object_08B63574_1, 0x4e8)
    GT_MEMBER(Object_08B7450C_output[307], outputs, 0x0);
    GT_MEMBER(Ptr<u8>, source, 0x4cc);
    GT_MEMBER(u32, index, 0x4d0);
    GT_MEMBER(u32, f4D4, 0x4d4);
    GT_MEMBER(Object_08B7721C_1, frame_record, 0x4d8);
    GT_MEMBER(u32, f4E0, 0x4e0);
    GT_MEMBER(u32, f4E4, 0x4e4);
};

GT_STRUCT(Object_08B63648_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B63648_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B636A0_result, 0x3) {
    GT_STRUCT_BEGIN(Object_08B636A0_result, 0x3)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B637DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B637DC_1, 0x4)
    GT_MEMBER(u8, lead_byte, 0x0);
    GT_MEMBER(Object_08B636A0_result, f1, 0x1);
};

GT_STRUCT(Object_08B637DC_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08B637DC_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, end, 0x10);
    GT_MEMBER(u8, count, 0x14);
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_08B637DC_cursor, 0x2) {
    GT_STRUCT_BEGIN(Object_08B637DC_cursor, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B63924, 0x18) {
    GT_STRUCT_BEGIN(Object_08B63924, 0x18)
    GT_MEMBER(u32, value_start, 0x8);
    GT_MEMBER(u32, value_end, 0xc);
    GT_MEMBER(u8, kind, 0x14);
};

GT_STRUCT(Object_08B639D8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B639D8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B64178, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64178, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B64178_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08B64178_second, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B64188_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B64188_node, 0x8)
    GT_MEMBER(u32, mutex, 0x0);
    GT_MEMBER(Ptr<Object_08B64188_node>, f4, 0x4);
};

GT_STRUCT(Object_08B64260_flag, 0x2) {
    GT_STRUCT_BEGIN(Object_08B64260_flag, 0x2)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(u8, lock_count, 0x1);
};

GT_STRUCT(Object_08B64494, 0x2) {
    GT_STRUCT_BEGIN(Object_08B64494, 0x2)
    GT_MEMBER(u8, is_initialized, 0x0);
    GT_MEMBER(u8, lock_count, 0x1);
};

GT_STRUCT(Object_08B644AC, 0x2) {
    GT_STRUCT_BEGIN(Object_08B644AC, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B6466C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6466C_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B6466C_7, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6466C_7, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B6467C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6467C_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B64688_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64688_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B64688_7, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64688_7, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B646D8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B646D8, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, global_word, 0x8);
};

GT_STRUCT(Object_08B648FC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B648FC, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B649D4_at_, 0x1) {
    GT_STRUCT_BEGIN(Object_08B649D4_at_, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08B649D4_base, 0x7c) {
    GT_STRUCT_BEGIN(Object_08B649D4_base, 0x7c)
    GT_MEMBER(u32, state_flags, 0x14);
    GT_MEMBER(Ptr<Object_08B649D4_buffer>, buffer, 0x78);
};

GT_STRUCT(Object_08B649D4_buffer, 0x10) {
    GT_STRUCT_BEGIN(Object_08B649D4_buffer, 0x10)
    GT_MEMBER(Ptr<Object_08B649D4_buffer_0>, vtable, 0x0);
    GT_MEMBER(Ptr<Object_08B649D4_at_>, f8, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08B649D4_buffer_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B649D4_buffer_0, 0x2c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B64C80_descriptor, 0x10) {
    GT_STRUCT_BEGIN(Object_08B64C80_descriptor, 0x10)
    GT_MEMBER(Ptr<u32>, table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B64C80_descriptor_C>, fC, 0xc);
};

GT_STRUCT(Object_08B64C80_descriptor_C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64C80_descriptor_C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B64CD0, 0x220) {
    GT_STRUCT_BEGIN(Object_08B64CD0, 0x220)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, enabled, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, buffer, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(u8, f21D, 0x21d);
};

GT_STRUCT(Object_08B64DB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64DB0, 0x4)
    GT_MEMBER(Ptr<Object_08B64DB0_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B64DB0_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B64DB0_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B64E44, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B64E44, 0x1c)
    GT_MEMBER(u32, table, 0x18);
};

GT_STRUCT(Object_08B64E74, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64E74, 0x4)
    GT_MEMBER(Ptr<Object_08B64E74_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B64E74_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B64E74_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B64F94, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B64F94, 0x1c)
    GT_MEMBER(u32, table, 0x18);
};

GT_STRUCT(Object_08B6534C_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08B6534C_node, 0x10)
    GT_MEMBER(Ptr<Object_08B6534C_node>, next, 0x0);
    GT_MEMBER(u32, callback, 0x4);
    GT_MEMBER(u32, callback_data, 0x8);
    GT_MEMBER(Object_08B60804, reference_count, 0xc);
};

GT_STRUCT(Object_08B655C4_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08B655C4_given, 0x0)
};

GT_STRUCT(Object_08B65608, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B65608, 0x1c)
    GT_MEMBER(Ptr<Object_08B65608_result>, head, 0x18);
};

GT_STRUCT(Object_08B65608_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08B65608_result, 0x10)
    GT_MEMBER(Ptr<Object_08B65608_result>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B65728_inline_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B65728_inline_table, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B65728, 0x6c) {
    GT_STRUCT_BEGIN(Object_08B65728, 0x6c)
    GT_MEMBER(u32, mask, 0x10);
    GT_MEMBER(u32, flags, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Object_08B65728_inline_table, inline_table, 0x24);
    GT_MEMBER(u32, capacity, 0x64);
    GT_MEMBER(Ptr<Object_08B65728_inline_table>, table, 0x68);
};

GT_STRUCT(Object_08B65728_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B65728_1, 0x0)
};

GT_STRUCT(Object_08B658FC, 0x7c) {
    GT_STRUCT_BEGIN(Object_08B658FC, 0x7c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08B5C450, reference, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08B659B4, 0x78) {
    GT_STRUCT_BEGIN(Object_08B659B4, 0x78)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, width, 0x8);
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Object_08B64C80, locale, 0x6c);
    GT_MEMBER(s8, fill_char, 0x74);
    GT_MEMBER(u8, has_fill, 0x75);
};

GT_STRUCT(Object_08B659B4_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08B659B4_1, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B659B4_6C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B659B4_6C, 0x10)
    GT_MEMBER(Ptr<Object_08C67404_slot>, fC, 0xc);
};

GT_STRUCT(Object_08B659B4_conversion_at_, 0x2) {
    GT_STRUCT_BEGIN(Object_08B659B4_conversion_at_, 0x2)
    GT_MEMBER(u8, conversion, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B65C84_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08B65C84_given, 0x4)
    GT_MEMBER(Ptr<Object_08B65C84_object>, f0, 0x0);
};

GT_STRUCT(Object_08B65C84_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B65C84_object, 0x4)
    GT_MEMBER(Ptr<Object_08B65C84_result>, exception_type, 0x0);
};

GT_STRUCT(Object_08B65C84_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B65C84_result, 0x8)
    GT_MEMBER(u32, name, 0x4);
};

GT_STRUCT(Object_08B6683C_where, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6683C_where, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B6683C_where_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6683C_where_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B66FBC_error_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B66FBC_error_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B67100_errno_address_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B67100_errno_address_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B67720_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08B67720_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B67C70_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08B67C70_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B67E04_address_load, 0x8) {
    GT_STRUCT_BEGIN(Object_08B67E04_address_load, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B685B0_address_load, 0x8) {
    GT_STRUCT_BEGIN(Object_08B685B0_address_load, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6975C_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B6975C_2, 0x10)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B6BAFC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6BAFC, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B6C518_address_load, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6C518_address_load, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6C518_high_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6C518_high_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B6C518_y, 0x18) {
    GT_STRUCT_BEGIN(Object_08B6C518_y, 0x18)
    GT_MEMBER(Object_08B6C518_address_load, f0, 0x0);
    GT_MEMBER(Object_08B6C518_address_load, f8, 0x8);
    GT_MEMBER(Object_08B6C518_address_load, f10, 0x10);
};

GT_STRUCT(Object_08B6C518_y1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B6C518_y1, 0x10)
    GT_MEMBER(Object_08B6C518_address_load, f8, 0x8);
};

}  // namespace gt::game
