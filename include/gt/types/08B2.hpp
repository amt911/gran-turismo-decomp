// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B20008, 0x21c) {
    GT_STRUCT_BEGIN(Object_08B20008, 0x21c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8[260], f14, 0x14);
    GT_MEMBER(u8[256], f118, 0x118);
    GT_MEMBER(u32, table, 0x218);
};

GT_STRUCT(Object_08B2008C, 0x250) {
    GT_STRUCT_BEGIN(Object_08B2008C, 0x250)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u8, f214, 0x214);
    GT_MEMBER(u32, f234, 0x234);
    GT_MEMBER(u32, f238, 0x238);
    GT_MEMBER(u32, f23C, 0x23c);
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(u32, f24C, 0x24c);
};

GT_STRUCT(Object_08B20168_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08B20168_record, 0x4)
    GT_MEMBER(Ptr<Object_08B20168_table>, table, 0x0);
};

GT_STRUCT(Object_08B20168_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08B20168_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B20190_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B20190_object, 0x4)
    GT_MEMBER(Ptr<Object_08B20190_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B20190_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B20190_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B201B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B201B8_object, 0x4)
    GT_MEMBER(Ptr<Object_08B201B8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08B201B8_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B201B8_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B201E0, 0x250) {
    GT_STRUCT_BEGIN(Object_08B201E0, 0x250)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u8, f214, 0x214);
    GT_MEMBER(u32, f234, 0x234);
    GT_MEMBER(u32, f238, 0x238);
    GT_MEMBER(u32, f23C, 0x23c);
    GT_MEMBER(u32, f240, 0x240);
    GT_MEMBER(u32, f244, 0x244);
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(u32, f24C, 0x24c);
};

GT_STRUCT(Object_08B20330, 0x250) {
    GT_STRUCT_BEGIN(Object_08B20330, 0x250)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u8, f214, 0x214);
    GT_MEMBER(u32, f234, 0x234);
    GT_MEMBER(u32, f238, 0x238);
    GT_MEMBER(u32, f23C, 0x23c);
    GT_MEMBER(u32, f240, 0x240);
    GT_MEMBER(u32, f244, 0x244);
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(u32, f24C, 0x24c);
};

GT_STRUCT(Object_08B20480, 0x24c) {
    GT_STRUCT_BEGIN(Object_08B20480, 0x24c)
    GT_MEMBER(u32, now, 0x4);
    GT_MEMBER(u32, delta, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8[256], key_buffer, 0x10);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u8[256], f114, 0x114);
    GT_MEMBER(u8, previous_key_state, 0x214);
    GT_MEMBER(u32, delay, 0x234);
    GT_MEMBER(u32, period, 0x238);
    GT_MEMBER(u32, repeat_key, 0x23c);
    GT_MEMBER(u32, f240, 0x240);
    GT_MEMBER(u32, f244, 0x244);
    GT_MEMBER(u32, f248, 0x248);
};

GT_STRUCT(Object_08B2068C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2068C, 0x10)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u32, position, 0x4);
    GT_MEMBER(u32, end, 0x8);
    GT_MEMBER(u8, flag_a, 0xc);
    GT_MEMBER(u8, out_of_range, 0xd);
};

GT_STRUCT(Object_08B2081C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2081C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2082C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2082C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, limit, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B20878, 0x10) {
    GT_STRUCT_BEGIN(Object_08B20878, 0x10)
    GT_MEMBER(Ptr<Object_08B20878_0>, index, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B20878_0, 0x0) {
    GT_STRUCT_BEGIN(Object_08B20878_0, 0x0)
};

GT_STRUCT(Object_08B208C8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B208C8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B208F0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B208F0, 0x8)
    GT_MEMBER(u32, entries, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B20920, 0x8) {
    GT_STRUCT_BEGIN(Object_08B20920, 0x8)
    GT_MEMBER(u32, entries, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B20950, 0x8) {
    GT_STRUCT_BEGIN(Object_08B20950, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B2095C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2095C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B20968, 0x8) {
    GT_STRUCT_BEGIN(Object_08B20968, 0x8)
    GT_MEMBER(Ptr<Object_08B20968_pairs>, pairs, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B20968_pairs, 0x8) {
    GT_STRUCT_BEGIN(Object_08B20968_pairs, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B209C4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B209C4, 0x8)
    GT_MEMBER(Ptr<Object_08B209C4_entry>, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B209C4_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B209C4_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, name, 0x4);
};

GT_STRUCT(Object_08B20BD0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B20BD0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B20BE0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B20BE0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B20C00_body, 0xc) {
    GT_STRUCT_BEGIN(Object_08B20C00_body, 0xc)
    GT_MEMBER(u32, entry, 0x8);
};

GT_STRUCT(Object_08B20C00_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B20C00_node, 0x8)
    GT_MEMBER(Ptr<Object_08B20C00_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B20C00_body>, body, 0x4);
};

GT_STRUCT(Object_08B20CAC_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B20CAC_node, 0x8)
    GT_MEMBER(Ptr<Object_08B20CAC_node>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B20CAC_node_4>, f4, 0x4);
};

GT_STRUCT(Object_08B20CAC_node_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B20CAC_node_4, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B20D10, 0x10) {
    GT_STRUCT_BEGIN(Object_08B20D10, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B20DB0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B20DB0_1, 0x10)
    GT_MEMBER(u32, reader, 0x4);
    GT_MEMBER(Ptr<Object_08B22E94_2>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B20DB0_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B20DB0_entry, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, bit_index, 0x2);
};

GT_STRUCT(Object_08B21458, 0x6) {
    GT_STRUCT_BEGIN(Object_08B21458, 0x6)
    GT_MEMBER(u8, bit_count, 0x4);
    GT_MEMBER(u8[1], f5, 0x5);
};

GT_STRUCT(Object_08B215B8_at_, 0xa) {
    GT_STRUCT_BEGIN(Object_08B215B8_at_, 0xa)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B215B8, 0x12) {
    GT_STRUCT_BEGIN(Object_08B215B8, 0x12)
    GT_MEMBER(u16, total, 0x0);
    GT_MEMBER(u16, id, 0x2);
    GT_MEMBER(Object_08B215B8_at_, f8, 0x8);
};

GT_STRUCT(Object_08B215B8_3, 0x6) {
    GT_STRUCT_BEGIN(Object_08B215B8_3, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, bit_count, 0x4);
};

GT_STRUCT(Object_08B215B8_4, 0x2) {
    GT_STRUCT_BEGIN(Object_08B215B8_4, 0x2)
    GT_MEMBER(u16, f0, 0x0);
};

GT_STRUCT(Object_08B215B8_body, 0x4) {
    GT_STRUCT_BEGIN(Object_08B215B8_body, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B2171C_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08B2171C_1, 0x2)
    GT_MEMBER(u16, f0, 0x0);
};

GT_STRUCT(Object_08B21758, 0x5) {
    GT_STRUCT_BEGIN(Object_08B21758, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B21758_address, 0x6) {
    GT_STRUCT_BEGIN(Object_08B21758_address, 0x6)
    GT_MEMBER(u8, bits, 0x5);
};

GT_STRUCT(Object_08B217AC, 0x5) {
    GT_STRUCT_BEGIN(Object_08B217AC, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B21858_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08B21858_1, 0x2)
    GT_MEMBER(u16, f0, 0x0);
};

GT_STRUCT(Object_08B21894, 0x6) {
    GT_STRUCT_BEGIN(Object_08B21894, 0x6)
    GT_MEMBER(u16, size, 0x4);
};

GT_STRUCT(Object_08B218A4, 0xa) {
    GT_STRUCT_BEGIN(Object_08B218A4, 0xa)
    GT_MEMBER(u16, tag, 0x2);
    GT_MEMBER(Object_08B215B8_2, f4, 0x4);
};

GT_STRUCT(Object_08B218C8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B218C8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B218D4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B218D4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B218F0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B218F0, 0x8)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B21938_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B21938_node, 0x8)
    GT_MEMBER(Ptr<Object_08B21938_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B218F0>, f4, 0x4);
};

GT_STRUCT(Object_08B21A4C, 0x70) {
    GT_STRUCT_BEGIN(Object_08B21A4C, 0x70)
    GT_MEMBER(u32, sink, 0x2c);
    GT_MEMBER(u32, pending, 0x6c);
};

GT_STRUCT(Object_08B21AAC_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B21AAC_node, 0xc)
    GT_MEMBER(Ptr<Object_08B21AAC_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B21AAC_node>, next, 0x8);
};

GT_STRUCT(Object_08B21AAC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21AAC_object, 0x4)
    GT_MEMBER(Ptr<Object_08B21AAC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B21AAC_object_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08B21AAC_object_0, 0x18)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B21C64, 0x6) {
    GT_STRUCT_BEGIN(Object_08B21C64, 0x6)
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08B21C74, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21C74, 0xf8)
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21D04, 0x64) {
    GT_STRUCT_BEGIN(Object_08B21D04, 0x64)
    GT_MEMBER(Ptr<Object_08B21D04_5C>, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_08B21D04_60>, f60, 0x60);
};

GT_STRUCT(Object_08B21D04_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21D04_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21D04_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21D04_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B21D04_state>, fF4, 0xf4);
};

GT_STRUCT(Object_08B21D04_state, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21D04_state, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B21D90, 0x64) {
    GT_STRUCT_BEGIN(Object_08B21D90, 0x64)
    GT_MEMBER(Ptr<Object_08B21D90_5C>, bit_set_source, 0x5c);
    GT_MEMBER(Ptr<Object_08B21D90_60>, owner, 0x60);
};

GT_STRUCT(Object_08B21D90_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21D90_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21D90_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21D90_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B21D90_state>, fF4, 0xf4);
};

GT_STRUCT(Object_08B21D90_state, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21D90_state, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B21E00, 0x64) {
    GT_STRUCT_BEGIN(Object_08B21E00, 0x64)
    GT_MEMBER(Ptr<Object_08B21E00_5C>, bit_set_source, 0x5c);
    GT_MEMBER(Ptr<Object_08B21E00_60>, owner, 0x60);
};

GT_STRUCT(Object_08B21E00_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21E00_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21E00_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21E00_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B21E00_record>, fF4, 0xf4);
};

GT_STRUCT(Object_08B21E00_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21E00_record, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B21E68, 0x64) {
    GT_STRUCT_BEGIN(Object_08B21E68, 0x64)
    GT_MEMBER(Ptr<Object_08B21E68_5C>, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_08B21E68_60>, owner, 0x60);
};

GT_STRUCT(Object_08B21E68_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21E68_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21E68_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21E68_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B21E68_state>, fF4, 0xf4);
};

GT_STRUCT(Object_08B21E68_state, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21E68_state, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B21ED8, 0x64) {
    GT_STRUCT_BEGIN(Object_08B21ED8, 0x64)
    GT_MEMBER(Ptr<Object_08B21ED8_5C>, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_08B21ED8_60>, f60, 0x60);
};

GT_STRUCT(Object_08B21ED8_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21ED8_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21ED8_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21ED8_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B21ED8_state>, fF4, 0xf4);
};

GT_STRUCT(Object_08B21ED8_state, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21ED8_state, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B21F48, 0x64) {
    GT_STRUCT_BEGIN(Object_08B21F48, 0x64)
    GT_MEMBER(Ptr<Object_08B21F48_5C>, bit_set_source, 0x5c);
    GT_MEMBER(Ptr<Object_08B21F48_owner>, owner, 0x60);
};

GT_STRUCT(Object_08B21F48_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21F48_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21F48_owner, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21F48_owner, 0xf8)
    GT_MEMBER(Ptr<Object_08B21F48_record>, record, 0xf4);
};

GT_STRUCT(Object_08B21F48_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21F48_record, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B21FDC, 0x64) {
    GT_STRUCT_BEGIN(Object_08B21FDC, 0x64)
    GT_MEMBER(Ptr<Object_08B21FDC_5C>, bit_set_source, 0x5c);
    GT_MEMBER(Ptr<Object_08B21FDC_60>, owner, 0x60);
};

GT_STRUCT(Object_08B21FDC_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21FDC_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B21FDC_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B21FDC_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B21FDC_object>, fF4, 0xf4);
};

GT_STRUCT(Object_08B21FDC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B21FDC_object, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B22054, 0x64) {
    GT_STRUCT_BEGIN(Object_08B22054, 0x64)
    GT_MEMBER(Ptr<Object_08B22054_5C>, bit_set_source, 0x5c);
    GT_MEMBER(Ptr<Object_08B22054_60>, owner, 0x60);
};

GT_STRUCT(Object_08B22054_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B22054_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B22054_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B22054_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B22054_object>, fF4, 0xf4);
};

GT_STRUCT(Object_08B22054_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22054_object, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B220CC, 0x64) {
    GT_STRUCT_BEGIN(Object_08B220CC, 0x64)
    GT_MEMBER(Ptr<Object_08B220CC_5C>, bit_set_source, 0x5c);
    GT_MEMBER(Ptr<Object_08B220CC_60>, owner, 0x60);
};

GT_STRUCT(Object_08B220CC_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B220CC_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B220CC_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B220CC_60, 0xf8)
    GT_MEMBER(Ptr<Object_08B220CC_state>, fF4, 0xf4);
};

GT_STRUCT(Object_08B220CC_state, 0x4) {
    GT_STRUCT_BEGIN(Object_08B220CC_state, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B2213C_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2213C_block, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08B22204_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22204_1, 0x4)
    GT_MEMBER(Ptr<Object_08B22204_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08B22204_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B22204_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B22894, 0x174) {
    GT_STRUCT_BEGIN(Object_08B22894, 0x174)
    GT_MEMBER(Object_08B242AC, f40, 0x40);
};

GT_STRUCT(Object_08B22894_source, 0xf8) {
    GT_STRUCT_BEGIN(Object_08B22894_source, 0xf8)
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08B22B80, 0x14) {
    GT_STRUCT_BEGIN(Object_08B22B80, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B22B80_3>, out, 0x8);
    GT_MEMBER(Ptr<Object_08B22B80_4>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B22B80_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22B80_3, 0x4)
    GT_MEMBER(u16, start, 0x2);
};

GT_STRUCT(Object_08B22B80_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B22B80_4, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08B22C04, 0xc) {
    GT_STRUCT_BEGIN(Object_08B22C04, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B22D68, 0x8) {
    GT_STRUCT_BEGIN(Object_08B22D68, 0x8)
    GT_MEMBER(Ptr<Object_08B22D68_result>, f4, 0x4);
};

GT_STRUCT(Object_08B22D68_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22D68_result, 0x4)
    GT_MEMBER(Ptr<Object_08B22D68_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08B22D68_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08B22D68_vtable, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08B22D8C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B22D8C, 0x8)
    GT_MEMBER(Ptr<Object_08B22D8C_object>, f4, 0x4);
};

GT_STRUCT(Object_08B22D8C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22D8C_object, 0x4)
    GT_MEMBER(Ptr<Object_08B22D8C_table>, f0, 0x0);
};

GT_STRUCT(Object_08B22D8C_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08B22D8C_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B22E20, 0x14) {
    GT_STRUCT_BEGIN(Object_08B22E20, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B22E20_3>, out, 0x8);
    GT_MEMBER(Ptr<Object_08B22E20_4>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B22E20_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22E20_3, 0x4)
    GT_MEMBER(u16, start, 0x2);
};

GT_STRUCT(Object_08B22E20_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B22E20_4, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08B22E94_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08B22E94_2, 0x14)
    GT_MEMBER(Ptr<u32>, command, 0x0);
    GT_MEMBER(Ptr<u32>, program, 0x4);
    GT_MEMBER(Ptr<Object_08B22E94_channel>, channels, 0x8);
    GT_MEMBER(Ptr<Object_08B22E94_keys>, keys, 0xc);
    GT_MEMBER(Ptr<Object_08B22E94_ranges>, ranges, 0x10);
};

GT_STRUCT(Object_08B22E94_channel, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22E94_channel, 0x4)
    GT_MEMBER(s16, sign_bit, 0x0);
    GT_MEMBER(s16, f2, 0x2);
};

GT_STRUCT(Object_08B22E94_keys, 0x8) {
    GT_STRUCT_BEGIN(Object_08B22E94_keys, 0x8)
    GT_MEMBER(s16, x0, 0x0);
    GT_MEMBER(s16, x1, 0x2);
    GT_MEMBER(s16, y0, 0x4);
    GT_MEMBER(s16, y1, 0x6);
};

GT_STRUCT(Object_08B22E94_ranges, 0x4) {
    GT_STRUCT_BEGIN(Object_08B22E94_ranges, 0x4)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(s16, f2, 0x2);
};

GT_STRUCT(Object_08B23454_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B23454_1, 0xc)
    GT_MEMBER(u32, provider, 0x4);
    GT_MEMBER(Ptr<Object_08B22E94_2>, f8, 0x8);
};

GT_STRUCT(Object_08B23BA8, 0x11c) {
    GT_STRUCT_BEGIN(Object_08B23BA8, 0x11c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, f4, 0x4);
};

GT_STRUCT(Object_08B23DA8, 0x48) {
    GT_STRUCT_BEGIN(Object_08B23DA8, 0x48)
    GT_MEMBER(u32, entry, 0x38);
    GT_MEMBER(u32, low, 0x40);
    GT_MEMBER(s32, limit, 0x44);
};

GT_STRUCT(Object_08B23E50_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B23E50_node, 0xc)
    GT_MEMBER(Ptr<Object_08B23DA8>, container, 0x0);
    GT_MEMBER(Ptr<Object_08B23E50_node>, next, 0x8);
};

GT_STRUCT(Object_08B23EF4, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B23EF4, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B24278, 0x134) {
    GT_STRUCT_BEGIN(Object_08B24278, 0x134)
    GT_MEMBER(Object_08ACD404_1, waiter, 0x44);
};

GT_STRUCT(Object_08B2432C, 0x134) {
    GT_STRUCT_BEGIN(Object_08B2432C, 0x134)
    GT_MEMBER(u32, index, 0x8);
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Ptr<u8>, f10, 0x10);
    GT_MEMBER(u32, element_size, 0x14);
    GT_MEMBER(u32, capacity, 0x18);
    GT_MEMBER(Object_08ACD404_1, signal, 0x44);
};

GT_STRUCT(Object_08B2440C, 0x134) {
    GT_STRUCT_BEGIN(Object_08B2440C, 0x134)
    GT_MEMBER(u32, write_index, 0x4);
    GT_MEMBER(u32, used_count, 0xc);
    GT_MEMBER(Ptr<Object_0880D054_2>, f10, 0x10);
    GT_MEMBER(u32, element_size, 0x14);
    GT_MEMBER(u32, capacity, 0x18);
    GT_MEMBER(Object_08ACD404_1, waiter, 0x44);
};

GT_STRUCT(Object_08B245FC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B245FC, 0x8)
    GT_MEMBER(u32, sum, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B245FC_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B245FC_1, 0x1c)
    GT_MEMBER(u32, start, 0x8);
    GT_MEMBER(u32, length, 0xc);
    GT_MEMBER(u32, base, 0x10);
    GT_MEMBER(u32, stride, 0x14);
    GT_MEMBER(u32, position, 0x18);
};

GT_STRUCT(Object_08B24678, 0x8) {
    GT_STRUCT_BEGIN(Object_08B24678, 0x8)
    GT_MEMBER(u32, lo, 0x0);
    GT_MEMBER(u32, r, 0x4);
};

GT_STRUCT(Object_08B24678_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B24678_1, 0x1c)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, used_count, 0xc);
    GT_MEMBER(u32, base, 0x10);
    GT_MEMBER(u32, stride, 0x14);
    GT_MEMBER(u32, capacity, 0x18);
};

GT_STRUCT(Object_08B2477C, 0x134) {
    GT_STRUCT_BEGIN(Object_08B2477C, 0x134)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x1c);
};

GT_STRUCT(Object_08B248FC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B248FC, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B24928, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B24928, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B24954, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B24954, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B2497C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B2497C, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B249A4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B249A4, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B249A4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B249A4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B249D8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B249D8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B24A3C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B24A3C, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B24B14, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B24B14, 0x1c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B24D3C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B24D3C, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u8, f28, 0x28);
};

GT_STRUCT(Object_08B24D6C, 0x22) {
    GT_STRUCT_BEGIN(Object_08B24D6C, 0x22)
    GT_MEMBER(u16, f20, 0x20);
};

GT_STRUCT(Object_08B24DA4, 0x34) {
    GT_STRUCT_BEGIN(Object_08B24DA4, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, buffer, 0x4);
    GT_MEMBER(u32, ptr, 0x8);
    GT_MEMBER(u32, end, 0xc);
    GT_MEMBER(u32, window, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, output, 0x18);
    GT_MEMBER(u32, output_end, 0x1c);
    GT_MEMBER(u16, count, 0x20);
    GT_MEMBER(u16, f22, 0x22);
    GT_MEMBER(Ptr<Object_08B24DF8>, table, 0x24);
    GT_MEMBER(u8, f28, 0x28);
};

GT_STRUCT(Object_08B24DF8_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B24DF8_entry, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08B25968_clen_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B25968_clen_table, 0x4)
    GT_MEMBER(u8, length, 0x3);
};

GT_STRUCT(Object_08B24DF8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B24DF8, 0x8)
    GT_MEMBER(Object_08B24DF8_entry[1], entries, 0x0);
    GT_MEMBER(Object_08B25968_clen_table, clen_table, 0x4);
};

GT_STRUCT(Object_08B24DF8_current_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B24DF8_current_node, 0xc)
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(s16, fA, 0xa);
};

GT_STRUCT(Object_08B24DF8_left_field, 0x10) {
    GT_STRUCT_BEGIN(Object_08B24DF8_left_field, 0x10)
    GT_MEMBER(s16, f0, 0x0);
};

GT_STRUCT(Object_08B24DF8_pair, 0x4) {
    GT_STRUCT_BEGIN(Object_08B24DF8_pair, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B24DF8_parent, 0x10) {
    GT_STRUCT_BEGIN(Object_08B24DF8_parent, 0x10)
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(s16, f8, 0x8);
    GT_MEMBER(s16, fA, 0xa);
    GT_MEMBER(s16, fC, 0xc);
    GT_MEMBER(s16, fE, 0xe);
};

GT_STRUCT(Object_08B24DF8_root_node, 0xe) {
    GT_STRUCT_BEGIN(Object_08B24DF8_root_node, 0xe)
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
};

GT_STRUCT(Object_08B24DF8_run_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08B24DF8_run_record, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B24DF8_used, 0x4) {
    GT_STRUCT_BEGIN(Object_08B24DF8_used, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B24DF8_written, 0x10) {
    GT_STRUCT_BEGIN(Object_08B24DF8_written, 0x10)
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
};

GT_STRUCT(Object_08B2531C_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2531C_entry, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(u8, drop_count, 0x3);
};

GT_STRUCT(Object_08B2531C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2531C_2, 0x8)
    GT_MEMBER(s8, root_bits, 0x2);
    GT_MEMBER(Object_08B2531C_entry[1], entries, 0x4);
};

GT_STRUCT(Object_08B2531C_next_target, 0x1) {
    GT_STRUCT_BEGIN(Object_08B2531C_next_target, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08B26B28_base, 0x2) {
    GT_STRUCT_BEGIN(Object_08B26B28_base, 0x2)
    GT_MEMBER(u16, f0, 0x0);
};

GT_STRUCT(Object_08B26C84, 0x10) {
    GT_STRUCT_BEGIN(Object_08B26C84, 0x10)
    GT_MEMBER(Ptr<Object_08B26D0C_key>, key, 0x0);
    GT_MEMBER(s16, rank, 0x4);
    GT_MEMBER(s16, next, 0x6);
    GT_MEMBER(s16, first_child, 0x8);
    GT_MEMBER(s16, second_child, 0xa);
    GT_MEMBER(u16, code, 0xc);
    GT_MEMBER(u16, code_length, 0xe);
};

GT_STRUCT(Object_08B26D0C_key, 0x0) {
    GT_STRUCT_BEGIN(Object_08B26D0C_key, 0x0)
};

GT_STRUCT(Object_08B27198, 0xa4) {
    GT_STRUCT_BEGIN(Object_08B27198, 0xa4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08B272A0, 0xa8) {
    GT_STRUCT_BEGIN(Object_08B272A0, 0xa8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, compression_mode, 0x4);
    GT_MEMBER(u32, compression_state, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<u8>, window_ring, 0x10);
    GT_MEMBER(Ptr<Object_08B27F4C_1>, match_table, 0x14);
    GT_MEMBER(Ptr<Object_08B28090_1>, node_table, 0x18);
    GT_MEMBER(u16, window_position, 0x1c);
    GT_MEMBER(u16, free_count, 0x1e);
    GT_MEMBER(Ptr<Object_08B28090_1>, symbol_buffer, 0x20);
    GT_MEMBER(u32, symbol_buffer_end, 0x24);
    GT_MEMBER(u32, symbol_capacity, 0x28);
    GT_MEMBER(Ptr<Object_08B28090_1>, symbol_cursor, 0x2c);
    GT_MEMBER(u32, budget, 0x30);
    GT_MEMBER(Ptr<Object_08B27460_answer>, dynamic_cursor, 0x34);
    GT_MEMBER(Ptr<Object_08B27460_answer>, dynamic_end, 0x38);
    GT_MEMBER(u16, pending_length, 0x3c);
    GT_MEMBER(u16, pending_count, 0x3e);
    GT_MEMBER(Ptr<Object_08B26C84>, literal_tree, 0x40);
    GT_MEMBER(u16, literal_code_count, 0x44);
    GT_MEMBER(Ptr<Object_08B26C84>, distance_tree, 0x48);
    GT_MEMBER(u16, distance_code_count, 0x4c);
    GT_MEMBER(Ptr<Object_08B26C84>, code_length_tree, 0x50);
    GT_MEMBER(u16, code_length_count, 0x54);
    GT_MEMBER(u8, f56, 0x56);
    GT_MEMBER(u8, input_flag, 0x57);
    GT_MEMBER(u8, final_block_flag, 0x58);
    GT_MEMBER(Ptr<u8>, input_cursor, 0x5c);
    GT_MEMBER(Ptr<Object_08B27E80_2>, size_limit, 0x60);
    GT_MEMBER(Ptr<Object_08B27E80_2>, input_remaining, 0x64);
    GT_MEMBER(Ptr<u8>, input_start, 0x68);
    GT_MEMBER(Ptr<Object_08B27E80_2>, input_length, 0x6c);
    GT_MEMBER(u32, total_input_length, 0x70);
    GT_MEMBER(Ptr<u8>, output_base, 0x74);
    GT_MEMBER(u32, output_end, 0x78);
    GT_MEMBER(u32, output_limit, 0x7c);
    GT_MEMBER(Ptr<u8>, output_cursor, 0x80);
    GT_MEMBER(u8, bit_position, 0x84);
    GT_MEMBER(Ptr<u8>, buffer_start, 0x88);
    GT_MEMBER(u32, buffer_length, 0x8c);
    GT_MEMBER(u8, bit_flags, 0x90);
    GT_MEMBER(u32, compressed_size, 0x94);
    GT_MEMBER(u8, f98, 0x98);
    GT_MEMBER(u32, adler32_checksum, 0x9c);
    GT_MEMBER(u32, crc32_checksum, 0xa0);
    GT_MEMBER(Ptr<Object_08B27F4C_1>, work_block, 0xa4);
};

GT_STRUCT(Object_08B27460_answer, 0x2) {
    GT_STRUCT_BEGIN(Object_08B27460_answer, 0x2)
    GT_MEMBER(u8, opcode, 0x0);
    GT_MEMBER(u8, operand, 0x1);
};

GT_STRUCT(Object_08B27AE8_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08B27AE8_record, 0x10)
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(s8, bit_count, 0xe);
};

GT_STRUCT(Object_08B27E00_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08B27E00_1, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, row, 0x1);
};

GT_STRUCT(Object_08B27E00_row, 0x0) {
    GT_STRUCT_BEGIN(Object_08B27E00_row, 0x0)
};

GT_STRUCT(Object_08B27E80_2, 0x0) {
    GT_STRUCT_BEGIN(Object_08B27E80_2, 0x0)
};

GT_STRUCT(Object_08B28090_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B28090_1, 0x4)
    GT_MEMBER(u16, index, 0x0);
    GT_MEMBER(u16, link, 0x2);
};

GT_STRUCT(Object_08B27F4C_1, 0x2d20) {
    GT_STRUCT_BEGIN(Object_08B27F4C_1, 0x2d20)
    GT_MEMBER(u16[256], head_table, 0x0);
    GT_MEMBER(Object_08B27460_answer, f200, 0x200);
    GT_MEMBER(Object_08B26C84, f33C, 0x33c);
    GT_MEMBER(Object_08B26C84, f26FC, 0x26fc);
    GT_MEMBER(Object_08B26C84, f2ABC, 0x2abc);
    GT_MEMBER(Object_08B28090_1, f2D1C, 0x2d1c);
};

GT_STRUCT(Object_08B2811C_length_class, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2811C_length_class, 0x0)
};

GT_STRUCT(Object_08B2811C_range, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2811C_range, 0x4)
    GT_MEMBER(u16, first_limit, 0x0);
    GT_MEMBER(u16, second_limit, 0x2);
};

GT_STRUCT(Object_08B286BC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B286BC_1, 0x8)
    GT_MEMBER(u8, tag_byte_0, 0x0);
    GT_MEMBER(u8, tag_byte_1, 0x1);
    GT_MEMBER(u8, tag_byte_2, 0x2);
    GT_MEMBER(u8, tag_byte_3, 0x3);
    GT_MEMBER(u8, value_byte_0, 0x4);
    GT_MEMBER(u8, value_byte_1, 0x5);
    GT_MEMBER(u8, value_byte_2, 0x6);
    GT_MEMBER(u8, value_byte_3, 0x7);
};

GT_STRUCT(Object_08B28704_1, 0xa) {
    GT_STRUCT_BEGIN(Object_08B28704_1, 0xa)
    GT_MEMBER(u8, magic_byte_0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, flags, 0x3);
    GT_MEMBER(u8, value_byte_0, 0x4);
    GT_MEMBER(u8, value_byte_1, 0x5);
    GT_MEMBER(u8, value_byte_2, 0x6);
    GT_MEMBER(u8, value_byte_3, 0x7);
    GT_MEMBER(u8, kind, 0x8);
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_08B28DE4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B28DE4, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, compared, 0x8);
};

GT_STRUCT(Object_08B28E38, 0xc) {
    GT_STRUCT_BEGIN(Object_08B28E38, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, base, 0x8);
};

GT_STRUCT(Object_08B28EA0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B28EA0, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08B28ED4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B28ED4, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08B28F34, 0x8) {
    GT_STRUCT_BEGIN(Object_08B28F34, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, rate, 0x4);
};

GT_STRUCT(Object_08B29070_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08B29070_result, 0x0)
};

GT_STRUCT(Object_08B29070_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08B29070_table, 0x28)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, threshold_9, 0x24);
};

GT_STRUCT(Object_08B292B0, 0x28) {
    GT_STRUCT_BEGIN(Object_08B292B0, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B29320, 0x28) {
    GT_STRUCT_BEGIN(Object_08B29320, 0x28)
    GT_MEMBER(u32, low, 0x20);
    GT_MEMBER(u32, high, 0x24);
};

GT_STRUCT(Object_08B2933C, 0x28) {
    GT_STRUCT_BEGIN(Object_08B2933C, 0x28)
    GT_MEMBER(u32, salsa20_state, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, counter_high, 0x24);
};

GT_STRUCT(Object_08B29930, 0x40) {
    GT_STRUCT_BEGIN(Object_08B29930, 0x40)
    GT_MEMBER(u32, key_word_0, 0x0);
    GT_MEMBER(u32, key_word_1, 0x4);
    GT_MEMBER(u32, key_word_2, 0x8);
    GT_MEMBER(u32, key_word_3, 0xc);
    GT_MEMBER(u32, key_word_4, 0x10);
    GT_MEMBER(u32, key_word_5, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, key_word_11, 0x2c);
    GT_MEMBER(u32, key_word_12, 0x30);
    GT_MEMBER(u32, key_word_13, 0x34);
    GT_MEMBER(u32, key_word_14, 0x38);
    GT_MEMBER(u32, key_word_15, 0x3c);
};

GT_STRUCT(Object_08B29930_constants, 0x10) {
    GT_STRUCT_BEGIN(Object_08B29930_constants, 0x10)
    GT_MEMBER(u32, constant_word_0, 0x0);
    GT_MEMBER(u32, constant_word_1, 0x4);
    GT_MEMBER(u32, constant_word_2, 0x8);
    GT_MEMBER(u32, constant_word_3, 0xc);
};

GT_STRUCT(Object_08B29930_finger, 0x10) {
    GT_STRUCT_BEGIN(Object_08B29930_finger, 0x10)
    GT_MEMBER(u32, finger_word_0, 0x0);
    GT_MEMBER(u32, finger_word_1, 0x4);
    GT_MEMBER(u32, finger_word_2, 0x8);
    GT_MEMBER(u32, finger_word_3, 0xc);
};

GT_STRUCT(Object_08B29D9C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B29D9C_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B2A3B8, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2A3B8, 0x0)
};

GT_STRUCT(Object_08B2A438, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2A438, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0880D054_2, f8, 0x8);
};

GT_STRUCT(Object_08B2A634, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2A634, 0x4)
    GT_MEMBER(u32, checksum, 0x0);
};

GT_STRUCT(Object_08B2A680, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2A680, 0xc)
    GT_MEMBER(u32, encrypted_key, 0x0);
    GT_MEMBER(Object_08B2A634, checksum, 0x4);
    GT_MEMBER(u8, body, 0x8);
};

GT_STRUCT(Object_08B2A868, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2A868, 0x8)
    GT_MEMBER(u32, bit_count, 0x0);
    GT_MEMBER(Ptr<u32>, bit_words, 0x4);
};

GT_STRUCT(Object_08B2A8E0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2A8E0, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08B2A908_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2A908_1, 0x0)
};

GT_STRUCT(Object_08B2A934_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2A934_address, 0x4)
    GT_MEMBER(u32[1], bits, 0x0);
};

GT_STRUCT(Object_08B2A974, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2A974, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2A9A4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2A9A4, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2A9D0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2A9D0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2A9D0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2A9D0_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08B2AABC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AABC, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08B2AABC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AABC_1, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2AB4C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AB4C_1, 0xc)
    GT_MEMBER(Ptr<u32>, bits, 0x4);
    GT_MEMBER(u32, bits_end, 0x8);
};

GT_STRUCT(Object_08B2AC60, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AC60, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, bits_end, 0x8);
};

GT_STRUCT(Object_08B2AC60_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AC60_1, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, bits_end, 0x8);
};

GT_STRUCT(Object_08B2ACDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2ACDC, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, bits_end, 0x8);
};

GT_STRUCT(Object_08B2ACDC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2ACDC_1, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, bits_end, 0x8);
};

GT_STRUCT(Object_08B2AD5C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2AD5C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2AEC4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2AEC4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2AEC4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AEC4_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2B3F8_link, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B3F8_link, 0x8)
    GT_MEMBER(u32, next, 0x0);
    GT_MEMBER(Ptr<Object_08B2B080>, f4, 0x4);
};

GT_STRUCT(Object_08B2B080, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2B080, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B2B3F8_link, link, 0x4);
};

GT_STRUCT(Object_08B2B118_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B118_node, 0x8)
    GT_MEMBER(Ptr<Object_08B2B118_node>, next, 0x0);
    GT_MEMBER(u32, item, 0x4);
};

GT_STRUCT(Object_08B2B188_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B188_object, 0x4)
    GT_MEMBER(Ptr<Object_08B2B188_table>, f0, 0x0);
};

GT_STRUCT(Object_08B2B188_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B2B188_table, 0x1c)
    GT_MEMBER(u32, callback, 0x18);
};

GT_STRUCT(Object_08B2B1D0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B1D0_object, 0x4)
    GT_MEMBER(Ptr<Object_08B2B1D0_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B2B1D0_vtable, 0x20) {
    GT_STRUCT_BEGIN(Object_08B2B1D0_vtable, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08B2B288_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B288_object, 0x4)
    GT_MEMBER(Ptr<Object_08B2B288_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08B2B288_vtable, 0x28) {
    GT_STRUCT_BEGIN(Object_08B2B288_vtable, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08B2B2E4_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B2E4_node, 0x8)
    GT_MEMBER(Ptr<Object_08B2B2E4_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B2B2E4_object>, f4, 0x4);
};

GT_STRUCT(Object_08B2B2E4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B2E4_object, 0x4)
    GT_MEMBER(Ptr<Object_08B2B2E4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B2B2E4_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2B2E4_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2B330_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B330_node, 0x8)
    GT_MEMBER(Ptr<Object_08B2B330_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B2B330_object>, f4, 0x4);
};

GT_STRUCT(Object_08B2B330_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B330_object, 0x4)
    GT_MEMBER(Ptr<Object_08B2B330_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B2B330_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2B330_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2B37C_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B37C_node, 0x8)
    GT_MEMBER(Ptr<Object_08B2B37C_node>, next, 0x0);
    GT_MEMBER(u32, item, 0x4);
};

GT_STRUCT(Object_08B2B800_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B800_1, 0x4)
    GT_MEMBER(Ptr<Object_08B2B800_1>, next, 0x0);
};

GT_STRUCT(Object_08B2B828, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B2B828, 0x1c)
    GT_MEMBER(Ptr<Object_08B2B828_node>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B2B828_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B828_node, 0x4)
    GT_MEMBER(Ptr<Object_08B2B828_node>, next, 0x0);
};

GT_STRUCT(Object_08B2B8D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B8D0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2B8D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2B8D0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2B8EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B8EC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B2B8EC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B8EC_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B2B918, 0x118) {
    GT_STRUCT_BEGIN(Object_08B2B918, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, allocator, 0x0);
};

GT_STRUCT(Object_08B2B918_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2B918_1, 0x8)
    GT_MEMBER(u32, start, 0x0);
    GT_MEMBER(u32, length, 0x4);
};

GT_STRUCT(Object_08B2B97C, 0x118) {
    GT_STRUCT_BEGIN(Object_08B2B97C, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
};

GT_STRUCT(Object_08B2BA34_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2BA34_1, 0x8)
    GT_MEMBER(u32, id, 0x0);
    GT_MEMBER(Ptr<Object_08B2BEE0_1>, f4, 0x4);
};

GT_STRUCT(Object_08B2B9BC_entries, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2B9BC_entries, 0xc)
    GT_MEMBER(Object_08B2BA34_1[1], entries, 0x0);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B2BB10, 0x4c) {
    GT_STRUCT_BEGIN(Object_08B2BB10, 0x4c)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, arg0, 0x44);
    GT_MEMBER(u32, arg1, 0x48);
};

GT_STRUCT(Object_08B2BCD0, 0x118) {
    GT_STRUCT_BEGIN(Object_08B2BCD0, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
};

GT_STRUCT(Object_08B2BD78, 0x118) {
    GT_STRUCT_BEGIN(Object_08B2BD78, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
};

GT_STRUCT(Object_08B2BDB8_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2BDB8_1, 0x0)
};

GT_STRUCT(Object_08B2BEE0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2BEE0_1, 0x8)
    GT_MEMBER(Ptr<Object_08B2BDB8_1>, block_size, 0x0);
    GT_MEMBER(Ptr<Object_08B2BEE0_1>, next, 0x4);
};

GT_STRUCT(Object_08B2BEE0_next, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2BEE0_next, 0x8)
    GT_MEMBER(u32, size, 0x0);
    GT_MEMBER(Ptr<Object_08B2BEE0_1>, next_link, 0x4);
};

GT_STRUCT(Object_08B2C1C0_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2C1C0_entry, 0x4)
    GT_MEMBER(u32, reference_count, 0x0);
};

GT_STRUCT(Object_08B2C248_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2C248_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2C42C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2C42C_1, 0x10)
    GT_MEMBER(Ptr<Object_08B2C42C_1>, previous, 0x0);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, next, 0x4);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, previous_free, 0x8);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, next_free, 0xc);
};

GT_STRUCT(Object_08B2C484_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2C484_2, 0x8)
    GT_MEMBER(Ptr<Object_08B2C42C_1>, f4, 0x4);
};

GT_STRUCT(Object_08B2C7E8, 0x60) {
    GT_STRUCT_BEGIN(Object_08B2C7E8, 0x60)
    GT_MEMBER(u32, begin, 0x4);
    GT_MEMBER(u32, end, 0x8);
    GT_MEMBER(Ptr<Object_08B2C7E8_node>, head, 0xc);
    GT_MEMBER(Object_08B2C2C8, critical_section, 0x58);
};

GT_STRUCT(Object_08B2C7E8_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2C7E8_node, 0x10)
    GT_MEMBER(Ptr<Object_08B2C7E8_node>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2CABC, 0x58) {
    GT_STRUCT_BEGIN(Object_08B2CABC, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08B2CB18_rounded, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2CB18_rounded, 0x0)
};

GT_STRUCT(Object_08B2CF88_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2CF88_1, 0xc)
    GT_MEMBER(u8, payload, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2CF88_rounded, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2CF88_rounded, 0x0)
};

GT_STRUCT(Object_08B2D1A8_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2D1A8_block, 0x10)
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(Ptr<Object_08B2D1A8_block>, next, 0xc);
};

GT_STRUCT(Object_08B2D234, 0x50) {
    GT_STRUCT_BEGIN(Object_08B2D234, 0x50)
    GT_MEMBER(u32[16], list_heads, 0x10);
};

GT_STRUCT(Object_08B2D234_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2D234_node, 0x10)
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(Ptr<Object_08B2D234_node>, next, 0xc);
};

GT_STRUCT(Object_08B2D314_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2D314_1, 0x8)
    GT_MEMBER(u32, events, 0x4);
};

GT_STRUCT(Object_08B2D314_handle_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2D314_handle_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2D314_state_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2D314_state_address, 0x4)
    GT_MEMBER(u32, state, 0x0);
};

GT_STRUCT(Object_08B2D45C_state_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2D45C_state_address, 0x4)
    GT_MEMBER(u32, state, 0x0);
};

GT_STRUCT(Object_08B2D61C_state, 0x5c) {
    GT_STRUCT_BEGIN(Object_08B2D61C_state, 0x5c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Ptr<Object_08B2EDD4>, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_08B2D824_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2D824_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2DC98_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2DC98_entry, 0x8)
    GT_MEMBER(Ptr<Object_08B2DC98_entry>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B2DC98_object>, f4, 0x4);
};

GT_STRUCT(Object_08B2DC98_object, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2DC98_object, 0x10)
    GT_MEMBER(u32, callback, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2DE18, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2DE18, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2DE94, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2DE94, 0xc)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, last, 0xa);
};

GT_STRUCT(Object_08B2E13C_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2E13C_entry, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2E13C_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2E13C_result, 0x0)
};

GT_STRUCT(Object_08B2E1AC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2E1AC, 0x4)
    GT_MEMBER(u32, thread, 0x0);
};

GT_STRUCT(Object_08B2E2E4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2E2E4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2E434_from, 0x18) {
    GT_STRUCT_BEGIN(Object_08B2E434_from, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B2E434_row, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2E434_row, 0xc)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08B2E55C_count_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2E55C_count_address, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_08B2E55C_table, 0x0) {
    GT_STRUCT_BEGIN(Object_08B2E55C_table, 0x0)
};

GT_STRUCT(Object_08B2E758_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2E758_entry, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2E7DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2E7DC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B1039C>, f4, 0x4);
};

GT_STRUCT(Object_08B2E7DC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2E7DC_1, 0x8)
    GT_MEMBER(u32, requested, 0x4);
};

GT_STRUCT(Object_08B2E930, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2E930, 0x10)
    GT_MEMBER(u32, callback_result, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B2EAC8_next, 0xf4) {
    GT_STRUCT_BEGIN(Object_08B2EAC8_next, 0xf4)
    GT_MEMBER(Ptr<Object_08B2EAC8_next>, next, 0x0);
    GT_MEMBER(Object_08ACD404_1, f4, 0x4);
};

GT_STRUCT(Object_08B2ED7C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2ED7C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B2ED98, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2ED98, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B2EDB4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2EDB4, 0x14)
    GT_MEMBER(u32, type, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B2EDF4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2EDF4, 0x14)
    GT_MEMBER(u32, type, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B2F5D0_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08B2F5D0_1, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, key_byte, 0x4);
    GT_MEMBER(u8, last_key_byte, 0x5);
};

GT_STRUCT(Object_08B2FA04_slot, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2FA04_slot, 0x14)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B2F5D0_entry, 0xa4) {
    GT_STRUCT_BEGIN(Object_08B2F5D0_entry, 0xa4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B2FA04_slot, f90, 0x90);
};

GT_STRUCT(Object_08B2F8A4_2, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08B2F8A4_2, 0x1a8)
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
};

GT_STRUCT(Object_08B2F8A4_piece, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08B2F8A4_piece, 0x1a8)
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
};

GT_STRUCT(Object_08B2F950_1, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08B2F950_1, 0x1a8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, tail_low, 0x1a0);
    GT_MEMBER(u32, tail_high, 0x1a4);
};

GT_STRUCT(Object_08B2F950_piece, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08B2F950_piece, 0x1a8)
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
};

GT_STRUCT(Object_08B2FAD0_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2FAD0_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2FAD0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2FAD0_1, 0x14)
    GT_MEMBER(s32, f0, 0x0);
    GT_MEMBER(Object_08B2FAD0_record, records, 0x4);
};

GT_STRUCT(Object_08B2FC48_1, 0x98) {
    GT_STRUCT_BEGIN(Object_08B2FC48_1, 0x98)
    GT_MEMBER(u32, key_low, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, name, 0x10);
    GT_MEMBER(u8, matched, 0x90);
};

GT_STRUCT(Object_08B2FC48_node, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2FC48_node, 0x14)
    GT_MEMBER(Ptr<Object_08B2FC48_node>, next, 0x0);
    GT_MEMBER(Object_08838DA8_1, key, 0x4);
};

}  // namespace gt::game
