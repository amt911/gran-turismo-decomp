// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C301B0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08C301B0_1, 0x14)
    GT_MEMBER(Ptr<Object_08C301B0_1>, next, 0x8);
    GT_MEMBER(Ptr<Object_08C301B0_1>, subtree, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C3029C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3029C, 0x8)
    GT_MEMBER(u32, low_bits, 0x0);
    GT_MEMBER(u32, high_bits, 0x4);
};

GT_STRUCT(Object_08C303C4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C303C4, 0x4)
    GT_MEMBER(u32, remainder, 0x0);
};

GT_STRUCT(Object_08C307B4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C307B4, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, method, 0x14);
};

GT_STRUCT(Object_08C308D4_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08C308D4_block, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0880D054_2, text, 0xc);
};

GT_STRUCT(Object_08C309B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C309B4, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08C30AD0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C30AD0, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C312CC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C312CC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C312D4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C312D4, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C313BC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313BC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313C4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313C4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313CC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313CC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313D4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313D4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313DC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313E4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313E4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313EC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313F4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313F4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C313FC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C313FC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C31404, 0x8) {
    GT_STRUCT_BEGIN(Object_08C31404, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3140C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3140C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C316C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C316C8_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x0);
};

GT_STRUCT(Object_08C31FB4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C31FB4, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C31FB4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C31FB4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C32088_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C32088_1, 0x8)
    GT_MEMBER(Ptr<Object_08C32088_sink>, sink, 0x4);
};

GT_STRUCT(Object_08C32088_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32088_2, 0x4)
    GT_MEMBER(Ptr<Object_08C32088_current>, current, 0x0);
};

GT_STRUCT(Object_08C32088_buffer, 0x18) {
    GT_STRUCT_BEGIN(Object_08C32088_buffer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C32088_current, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32088_current, 0x4)
    GT_MEMBER(Ptr<Object_08C32088_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C32088_sink, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32088_sink, 0x4)
    GT_MEMBER(Ptr<Object_08C32088_table>, table, 0x0);
};

GT_STRUCT(Object_08C32088_table, 0x114) {
    GT_STRUCT_BEGIN(Object_08C32088_table, 0x114)
    GT_MEMBER(u32, callback, 0x110);
};

GT_STRUCT(Object_08C32088_vtable, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C32088_vtable, 0xf8)
    GT_MEMBER(u32, callback, 0xf4);
};

GT_STRUCT(Object_08C3216C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3216C_2, 0x4)
    GT_MEMBER(Ptr<Object_08C3216C_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3216C_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3216C_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C3216C_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3216C_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C3216C_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C32210_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32210_2, 0x4)
    GT_MEMBER(Ptr<Object_08C32210_object>, f0, 0x0);
};

GT_STRUCT(Object_08C32210_answer, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C32210_answer, 0xf8)
    GT_MEMBER(u32, slot, 0xf4);
};

GT_STRUCT(Object_08C32210_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32210_object, 0x4)
    GT_MEMBER(Ptr<Object_08C32210_answer>, answer, 0x0);
};

GT_STRUCT(Object_08C322AC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C322AC_2, 0x4)
    GT_MEMBER(Ptr<Object_08C322AC_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C322AC_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C322AC_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C322AC_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C322AC_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C322AC_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C32350_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32350_2, 0x4)
    GT_MEMBER(Ptr<Object_08C32350_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C32350_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32350_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C32350_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C32350_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C32350_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C323EC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C323EC_2, 0x4)
    GT_MEMBER(Ptr<Object_08C323EC_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C323EC_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C323EC_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C323EC_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C323EC_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C323EC_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C32494_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32494_2, 0x4)
    GT_MEMBER(Ptr<Object_08C32494_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C32494_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32494_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C32494_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C32494_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C32494_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C3253C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3253C_2, 0x4)
    GT_MEMBER(Ptr<Object_08C3253C_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3253C_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3253C_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C3253C_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3253C_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C3253C_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C3267C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3267C_2, 0x4)
    GT_MEMBER(Ptr<Object_08C3267C_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3267C_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3267C_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C3267C_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3267C_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C3267C_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C32724_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32724_2, 0x4)
    GT_MEMBER(Ptr<Object_08C32724_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08C32724_2_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32724_2_0, 0x4)
    GT_MEMBER(Ptr<Object_08C32724_2_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08C32724_2_0_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C32724_2_0_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C328B4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C328B4_1, 0x8)
    GT_MEMBER(Ptr<Object_08C328B4_object>, f4, 0x4);
};

GT_STRUCT(Object_08C328B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C328B4_object, 0x4)
    GT_MEMBER(Ptr<Object_08C328B4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C328B4_object_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08C328B4_object_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08C328B4_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08C328B4_record, 0x18)
    GT_MEMBER(u32, passed, 0x14);
};

GT_STRUCT(Object_08C32AFC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C32AFC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C32AFC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32AFC_2, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08C32D1C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C32D1C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C32D1C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C32D1C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C32FCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C32FCC, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3308C_container, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3308C_container, 0x4)
    GT_MEMBER(Ptr<Object_08C3308C_container_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C3308C_container_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08C3308C_container_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08C3308C_name_object, 0x24) {
    GT_STRUCT_BEGIN(Object_08C3308C_name_object, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, name_symbol, 0x14);
};

GT_STRUCT(Object_08C33268, 0x8) {
    GT_STRUCT_BEGIN(Object_08C33268, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C33268_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C33268_2, 0x4)
    GT_MEMBER(Ptr<Object_08C33268_object>, f0, 0x0);
};

GT_STRUCT(Object_08C33268_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C33268_object, 0x4)
    GT_MEMBER(Ptr<Object_08C33268_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C33268_object_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08C33268_object_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08C333A0, 0x18) {
    GT_STRUCT_BEGIN(Object_08C333A0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C333A0_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C333A0_2, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, node_text, 0x10);
};

GT_STRUCT(Object_08C333A0_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C333A0_3, 0x10)
    GT_MEMBER(u32, holder_text, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C333A0_part, 0x8) {
    GT_STRUCT_BEGIN(Object_08C333A0_part, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C333A0_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C333A0_result, 0x18)
    GT_MEMBER(Object_08C333A0_part, part, 0x10);
};

GT_STRUCT(Object_08C339E8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C339E8, 0x24)
    GT_MEMBER(Object_08B5F174, header, 0x4);
};

GT_STRUCT(Object_08C339E8_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C339E8_3, 0x10)
    GT_MEMBER(u32, text, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C339E8_part, 0x8) {
    GT_STRUCT_BEGIN(Object_08C339E8_part, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C33F44_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C33F44_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C34270_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C34270_2, 0x4)
    GT_MEMBER(Ptr<Object_08C34270_object>, f0, 0x0);
};

GT_STRUCT(Object_08C34270_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C34270_object, 0x4)
    GT_MEMBER(Ptr<Object_08C34270_table>, table, 0x0);
};

GT_STRUCT(Object_08C34270_table, 0x88) {
    GT_STRUCT_BEGIN(Object_08C34270_table, 0x88)
    GT_MEMBER(u32, function, 0x84);
};

GT_STRUCT(Object_08C34358_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C34358_2, 0x4)
    GT_MEMBER(Ptr<Object_08C34358_object>, f0, 0x0);
};

GT_STRUCT(Object_08C34358_cursor, 0x14) {
    GT_STRUCT_BEGIN(Object_08C34358_cursor, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C34358_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08C34358_object, 0x18)
    GT_MEMBER(Ptr<Object_08C34358_cursor>, cursor, 0x14);
};

GT_STRUCT(Object_08C34520_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C34520_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C34650_removed, 0x14) {
    GT_STRUCT_BEGIN(Object_08C34650_removed, 0x14)
    GT_MEMBER(u32, record, 0x10);
};

GT_STRUCT(Object_08C34770_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C34770_1, 0x8)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key_chars, 0x0);
    GT_MEMBER(u32, number, 0x4);
};

GT_STRUCT(Object_08C3483C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3483C_1, 0x8)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key_text, 0x0);
    GT_MEMBER(u32, number, 0x4);
};

GT_STRUCT(Object_08C34990_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C34990_3, 0x10)
    GT_MEMBER(u32, text, 0x0);
    GT_MEMBER(u32, key, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C34FE8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C34FE8_1, 0x8)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
    GT_MEMBER(u32, wanted_number, 0x4);
};

GT_STRUCT(Object_08C35198, 0x14) {
    GT_STRUCT_BEGIN(Object_08C35198, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C35198_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08C35198_1, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C356C8_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C356C8_1_0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C356C8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C356C8_1, 0x18)
    GT_MEMBER(Object_08C356C8_1_0[1], records, 0x0);
    GT_MEMBER(u32, rank, 0x14);
};

GT_STRUCT(Object_08C356C8_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C356C8_2, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C356C8_destination, 0xc) {
    GT_STRUCT_BEGIN(Object_08C356C8_destination, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C356C8_last, 0x14) {
    GT_STRUCT_BEGIN(Object_08C356C8_last, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C356C8_placed, 0x14) {
    GT_STRUCT_BEGIN(Object_08C356C8_placed, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C35920_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C35920_1, 0xc)
    GT_MEMBER(Ptr<u8>, compared, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, last_byte, 0x8);
};

GT_STRUCT(Object_08C35A60, 0xd8) {
    GT_STRUCT_BEGIN(Object_08C35A60, 0xd8)
    GT_MEMBER(Ptr<u8>, text, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Object_08C356C8_1, fC, 0xc);
    GT_MEMBER(Object_08C356C8_1, fC0, 0xc0);
};

GT_STRUCT(Object_08C35A60_given_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C35A60_given_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C35A60_given_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_08C35A60_given_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C35A60_source, 0xc) {
    GT_STRUCT_BEGIN(Object_08C35A60_source, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C35D44, 0x14) {
    GT_STRUCT_BEGIN(Object_08C35D44, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C35D44_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C35D44_2, 0x8)
    GT_MEMBER(Ptr<u8>, text, 0x0);
    GT_MEMBER(Ptr<Object_08C35D44_other>, f4, 0x4);
};

GT_STRUCT(Object_08C35D44_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08C35D44_entry, 0x18)
    GT_MEMBER(u32, rank, 0x14);
};

GT_STRUCT(Object_08C35D44_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08C35D44_node, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C35D44_node_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C35D44_node_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C35D44_other, 0x18) {
    GT_STRUCT_BEGIN(Object_08C35D44_other, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C35F34, 0x14) {
    GT_STRUCT_BEGIN(Object_08C35F34, 0x14)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, string_holder, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C35F34_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08C35F34_3, 0xc)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, last_byte, 0x8);
};

GT_STRUCT(Object_08C36114_element, 0x14) {
    GT_STRUCT_BEGIN(Object_08C36114_element, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C36114_element_again, 0x9) {
    GT_STRUCT_BEGIN(Object_08C36114_element_again, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C36114_left_again, 0x18) {
    GT_STRUCT_BEGIN(Object_08C36114_left_again, 0x18)
    GT_MEMBER(u32, length, 0x14);
};

GT_STRUCT(Object_08C36358_back, 0x14) {
    GT_STRUCT_BEGIN(Object_08C36358_back, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C36BAC, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C36BAC, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, function, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, offset, 0x1c);
    GT_MEMBER(u32, next_adjust, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C36C6C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C36C6C_1, 0x24)
    GT_MEMBER(u32, string, 0x14);
};

GT_STRUCT(Object_08C36C98, 0x8) {
    GT_STRUCT_BEGIN(Object_08C36C98, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C36CE8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C36CE8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C36CE8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C36CE8_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C36CE8_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C36CE8_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, sixth, 0x4);
};

GT_STRUCT(Object_08C37078_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37078_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C37078_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37078_receiver, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C37078_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37078_self, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C37320, 0x24) {
    GT_STRUCT_BEGIN(Object_08C37320, 0x24)
    GT_MEMBER(u32, entry, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, next_adjust, 0x20);
};

GT_STRUCT(Object_08C37320_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37320_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C37540_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C37540_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(s32, f18, 0x18);
    GT_MEMBER(u32, slot, 0x1c);
    GT_MEMBER(s32, f20, 0x20);
};

GT_STRUCT(Object_08C37540_first_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37540_first_self, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C37540_second_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37540_second_self, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C377C8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C377C8_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C37AD4_vtable, 0x10c) {
    GT_STRUCT_BEGIN(Object_08C37AD4_vtable, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08C37C38_vtable, 0x10c) {
    GT_STRUCT_BEGIN(Object_08C37C38_vtable, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08C37DC4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C37DC4, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, entry, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, second_low, 0x1c);
    GT_MEMBER(u32, next_adjust, 0x20);
};

GT_STRUCT(Object_08C37F44, 0x8) {
    GT_STRUCT_BEGIN(Object_08C37F44, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C37F8C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C37F8C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(s32, second_adjust, 0x20);
};

GT_STRUCT(Object_08C37F8C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37F8C_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C37F8C_first_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37F8C_first_self, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C37F8C_second_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37F8C_second_self, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C37F8C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C37F8C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C38048, 0x24) {
    GT_STRUCT_BEGIN(Object_08C38048, 0x24)
    GT_MEMBER(u32, entry, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, member_function, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C38048_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C38048_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C38110_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C38110_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C381C8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C381C8, 0x24)
    GT_MEMBER(u32, entry, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, member_function, 0x1c);
    GT_MEMBER(u32, next_adjust, 0x20);
};

GT_STRUCT(Object_08C381C8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C381C8_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C38290, 0x24) {
    GT_STRUCT_BEGIN(Object_08C38290, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C384B8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C384B8, 0x24)
    GT_MEMBER(u32, entry, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C384B8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C384B8_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C388FC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C388FC_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C38A98_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C38A98_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C38B2C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C38B2C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C38B2C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C38B2C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C38C34_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C38C34_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C38DD0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C38DD0_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C38F6C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C38F6C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C39108_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C39108_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C392A4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C392A4_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C39440_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C39440_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C395DC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C395DC_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C39778_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C39778_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C39914_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C39914_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C39AB0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C39AB0_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3A060, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3A060, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3A0A8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C3A0A8, 0x24)
    GT_MEMBER(u32, slot, 0x14);
    GT_MEMBER(u32, member, 0x18);
    GT_MEMBER(u32, next_slot, 0x1c);
    GT_MEMBER(u32, next_member, 0x20);
};

GT_STRUCT(Object_08C3A0A8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A0A8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3A0A8_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A0A8_adjusted, 0x4)
    GT_MEMBER(u32, entry_base, 0x0);
};

GT_STRUCT(Object_08C3A0A8_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A0A8_entry, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_08C3A0A8_next_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A0A8_next_adjusted, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C3A1A4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C3A1A4, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, inner2, 0x1c);
    GT_MEMBER(u32, size2, 0x20);
};

GT_STRUCT(Object_08C3A1A4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A1A4_2, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C3A1A4_at1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A1A4_at1, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C3A1A4_at2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A1A4_at2, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C3A410, 0x24) {
    GT_STRUCT_BEGIN(Object_08C3A410, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, member_function, 0x1c);
    GT_MEMBER(u32, adjust2, 0x20);
};

GT_STRUCT(Object_08C3A410_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A410_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3A410_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A410_receiver, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C3A4DC, 0x24) {
    GT_STRUCT_BEGIN(Object_08C3A4DC, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, second_adjust, 0x20);
};

GT_STRUCT(Object_08C3A4DC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A4DC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3A4DC_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A4DC_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3A744, 0x24) {
    GT_STRUCT_BEGIN(Object_08C3A744, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, second_adjust, 0x20);
};

GT_STRUCT(Object_08C3A744_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A744_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3A744_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A744_receiver, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C3A810, 0x24) {
    GT_STRUCT_BEGIN(Object_08C3A810, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, adjust, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, second_adjust, 0x20);
};

GT_STRUCT(Object_08C3A810_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A810_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3A810_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3A810_receiver, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C3AA30_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3AA30_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3ABCC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3ABCC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3AD68_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3AD68_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3AF04_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3AF04_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3B0A0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3B0A0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3B23C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3B23C_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3B3D8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3B3D8_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3B574_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3B574_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3B710_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3B710_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3B8AC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3B8AC_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3BA48_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3BA48_2, 0x8)
    GT_MEMBER(u32, arg_lo, 0x0);
    GT_MEMBER(u32, arg_hi, 0x4);
};

GT_STRUCT(Object_08C3BBB8_middle, 0x14) {
    GT_STRUCT_BEGIN(Object_08C3BBB8_middle, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3BDF8_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3BDF8_list, 0x8)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08C3C1B4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C3C1B4, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, base_address, 0x4);
    GT_MEMBER(u32, area_size, 0x8);
    GT_MEMBER(u32, entry_size, 0xc);
    GT_MEMBER(Ptr<Object_08C3C350_after>, free_list_head, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C3C230, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C3C230, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, extra, 0x18);
};

GT_STRUCT(Object_08C3C350_after, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3C350_after, 0x4)
    GT_MEMBER(Ptr<Object_08C3C350_after>, previous, 0x0);
};

GT_STRUCT(Object_08C3C55C, 0x148) {
    GT_STRUCT_BEGIN(Object_08C3C55C, 0x148)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f144, 0x144);
};

GT_STRUCT(Object_08C3C800_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3C800_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C3C7F0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3C7F0, 0xc)
    GT_MEMBER(Object_08C3C800_result[1], records, 0x0);
};

GT_STRUCT(Object_08C3C7F0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3C7F0_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C3C850, 0x10) {
    GT_STRUCT_BEGIN(Object_08C3C850, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_0887D38C>, child, 0xc);
};

GT_STRUCT(Object_08C3C850_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3C850_vtable, 0x8)
    GT_MEMBER(u32, first_method, 0x0);
    GT_MEMBER(u32, second_method, 0x4);
};

GT_STRUCT(Object_08C3C874, 0x10) {
    GT_STRUCT_BEGIN(Object_08C3C874, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_0887D38C>, child, 0xc);
};

GT_STRUCT(Object_08C3C898, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3C898, 0xc)
    GT_MEMBER(Ptr<Object_08C3C7F0>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C3C7F0_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C3C898_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3C898_2, 0xc)
    GT_MEMBER(u32, first_string, 0x0);
    GT_MEMBER(u32, second_string, 0x4);
    GT_MEMBER(u32, record, 0x8);
};

GT_STRUCT(Object_08C3C898_last, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3C898_last, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C3C898_slot, 0x18) {
    GT_STRUCT_BEGIN(Object_08C3C898_slot, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08C3C7F0, fC, 0xc);
};

GT_STRUCT(Object_08C3CAFC, 0x28) {
    GT_STRUCT_BEGIN(Object_08C3CAFC, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C3CB04, 0x28) {
    GT_STRUCT_BEGIN(Object_08C3CB04, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C3CB2C_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08C3CB2C_1, 0x0)
};

GT_STRUCT(Object_08C3CC4C_result, 0xc0) {
    GT_STRUCT_BEGIN(Object_08C3CC4C_result, 0xc0)
    GT_MEMBER(u32, size_low, 0xb8);
    GT_MEMBER(u32, size_high, 0xbc);
};

GT_STRUCT(Object_08C3CD4C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C3CD4C, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, base_address, 0x4);
    GT_MEMBER(u32, area_size, 0x8);
    GT_MEMBER(u32, entry_size, 0xc);
    GT_MEMBER(Ptr<Object_08C3CDC0_after>, free_list_head, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C3CDC0_after, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3CDC0_after, 0x4)
    GT_MEMBER(Ptr<Object_08C3CDC0_after>, previous, 0x0);
};

GT_STRUCT(Object_08C3CEDC, 0x18) {
    GT_STRUCT_BEGIN(Object_08C3CEDC, 0x18)
    GT_MEMBER(Ptr<Object_08C3CEDC_child>, f14, 0x14);
};

GT_STRUCT(Object_08C3CEDC_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3CEDC_child, 0x4)
    GT_MEMBER(Ptr<Object_08C3CEDC_table>, f0, 0x0);
};

GT_STRUCT(Object_08C3CEDC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3CEDC_table, 0xc)
    GT_MEMBER(u32, third_method, 0x8);
};

GT_STRUCT(Object_08C3CF04, 0x18) {
    GT_STRUCT_BEGIN(Object_08C3CF04, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, source, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C3CF6C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3CF6C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3D074_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3D074_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3D0A4_1, 0x1) {
    GT_STRUCT_BEGIN(Object_08C3D0A4_1, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C3D0A4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3D0A4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3D12C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3D12C_2, 0x4)
    GT_MEMBER(Ptr<Object_08AD5358>, f0, 0x0);
};

GT_STRUCT(Object_08C3D12C_cursor, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3D12C_cursor, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08C3DB14, 0x14) {
    GT_STRUCT_BEGIN(Object_08C3DB14, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08AD230C>, fC, 0xc);
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_08C3DBEC, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C3DBEC, 0x7c)
    GT_MEMBER(s16, head, 0x6);
    GT_MEMBER(u16, f18, 0x18);
};

GT_STRUCT(Object_08C3DF88, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C3DF88, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, extra, 0x18);
};

GT_STRUCT(Object_08C3E19C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E19C, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C3E19C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E19C_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C3E4E8_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E4E8_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3E628, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E628, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, key, 0x4);
};

GT_STRUCT(Object_08C3E628_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E628_3, 0x8)
    GT_MEMBER(u32, payload, 0x0);
    GT_MEMBER(float, key, 0x4);
};

GT_STRUCT(Object_08C3E6F0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E6F0_3, 0x8)
    GT_MEMBER(u32, payload, 0x0);
    GT_MEMBER(float, key, 0x4);
};

GT_STRUCT(Object_08C3E7E0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E7E0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, key, 0x4);
};

GT_STRUCT(Object_08C3E7E0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E7E0_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, inserted_key, 0x4);
};

GT_STRUCT(Object_08C3E7E0_compare, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E7E0_compare, 0x8)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08C3E840, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E840, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, key, 0x4);
};

GT_STRUCT(Object_08C3E840_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E840_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, key, 0x4);
};

GT_STRUCT(Object_08C3E9B0_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3E9B0_cursor, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C3E8DC, 0x88) {
    GT_STRUCT_BEGIN(Object_08C3E8DC, 0x88)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(Object_08C3E9B0_cursor, f80, 0x80);
};

GT_STRUCT(Object_08C3EA44, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3EA44, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(float, low_key, 0x4);
};

GT_STRUCT(Object_08C3EA44_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3EA44_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08C3EA44_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3EA44_2, 0x8)
    GT_MEMBER(float, pivot, 0x4);
};

GT_STRUCT(Object_08C3EACC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3EACC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3EACC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3EACC_object, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08C3EB40_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3EB40_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, weight, 0x4);
};

GT_STRUCT(Object_08C3EB78, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3EB78, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3EBD8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3EBD8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, weight, 0x4);
};

GT_STRUCT(Object_08C3EBD8_from, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3EBD8_from, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3EBD8_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_08C3EBD8_slot, 0x10)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(Object_08BD319C, f8, 0x8);
};

GT_STRUCT(Object_08C3ED78_pivot, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3ED78_pivot, 0x8)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08C3F200_cursor, 0x14) {
    GT_STRUCT_BEGIN(Object_08C3F200_cursor, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C3F200_1, 0x2ac) {
    GT_STRUCT_BEGIN(Object_08C3F200_1, 0x2ac)
    GT_MEMBER(Ptr<Object_08C3F200_next>, root, 0x4);
    GT_MEMBER(u32, spare, 0x8);
    GT_MEMBER(Ptr<Object_08C3F200_next>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08C3F200_cursor, f298, 0x298);
};

GT_STRUCT(Object_08C3F200_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F200_block, 0x4)
    GT_MEMBER(Ptr<Object_08C3F200_block_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C3F200_block_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C3F200_block_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C3F200_next, 0x88) {
    GT_STRUCT_BEGIN(Object_08C3F200_next, 0x88)
    GT_MEMBER(Ptr<Object_08C3F200_next>, node, 0x80);
    GT_MEMBER(Ptr<Object_08C3F200_next>, next, 0x84);
};

GT_STRUCT(Object_08C3F42C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F42C, 0x4)
    GT_MEMBER(Ptr<Object_08C3F42C_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3F42C_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3F42C_0, 0x8)
    GT_MEMBER(Ptr<Object_08C3F42C_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C3F42C_0_4>, f4, 0x4);
};

GT_STRUCT(Object_08C3F42C_0_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F42C_0_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3F42C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F42C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3F490, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F490, 0x4)
    GT_MEMBER(Ptr<Object_08C3F490_0>, f0, 0x0);
};

GT_STRUCT(Object_08C3F490_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3F490_0, 0x8)
    GT_MEMBER(Ptr<Object_08C3F490_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C3F490_0_4>, f4, 0x4);
};

GT_STRUCT(Object_08C3F490_0_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F490_0_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3F490_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F490_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3F648, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3F648, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C3F648_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3F648_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3F8EC_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08C3F8EC_1, 0x48)
    GT_MEMBER(u32, child, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08C3FB94_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3FB94_1, 0x4)
    GT_MEMBER(Ptr<Vector3>, vector, 0x0);
};

GT_STRUCT(Object_08C3FBBC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3FBBC_1, 0x4)
    GT_MEMBER(u32, rotation, 0x0);
};

GT_STRUCT(Object_08C3FC14_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3FC14_2, 0x8)
    GT_MEMBER(u32, wanted_value, 0x0);
    GT_MEMBER(u32, offset, 0x4);
};

GT_STRUCT(Object_08C3FC14_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08C3FC14_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C3FE50_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3FE50_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

}  // namespace gt::game
