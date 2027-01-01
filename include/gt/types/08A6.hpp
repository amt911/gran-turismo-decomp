// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A600E4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A600E4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A600E4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A600E4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A60168, 0x18) {
    GT_STRUCT_BEGIN(Object_08A60168, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A60168_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A60168_3, 0x4)
    GT_MEMBER(u32, object_ref, 0x0);
};

GT_STRUCT(Object_08A601EC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A601EC_3, 0x4)
    GT_MEMBER(Ptr<Object_08A601EC_box>, box, 0x0);
};

GT_STRUCT(Object_08A601EC_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A601EC_box, 0x4)
    GT_MEMBER(Ptr<Object_08A601EC_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A601EC_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A601EC_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A602F0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A602F0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A602F0_box>, box, 0x0);
};

GT_STRUCT(Object_08A602F0_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A602F0_box, 0x4)
    GT_MEMBER(Ptr<Object_08A602F0_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A602F0_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A602F0_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A603F4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A603F4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6043C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6043C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A60484, 0x18) {
    GT_STRUCT_BEGIN(Object_08A60484, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A604CC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A604CC, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A60520, 0x18) {
    GT_STRUCT_BEGIN(Object_08A60520, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A60574, 0x18) {
    GT_STRUCT_BEGIN(Object_08A60574, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A605C8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A605C8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6071C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6071C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6071C_box>, box, 0x0);
};

GT_STRUCT(Object_08A6071C_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6071C_box, 0x4)
    GT_MEMBER(Ptr<Object_08A6071C_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6071C_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A6071C_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A6079C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6079C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6079C_box>, box, 0x0);
};

GT_STRUCT(Object_08A6079C_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6079C_box, 0x4)
    GT_MEMBER(Ptr<Object_08A6079C_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6079C_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A6079C_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A6081C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6081C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6089C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6089C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A60A90_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A60A90_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A60B2C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A60B2C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A60B2C_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08A60B2C_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A60B2C_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A60BF4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A60BF4_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A60BF4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A60BF4, 0x18)
    GT_MEMBER(Object_08A60BF4_result, f14, 0x14);
};

GT_STRUCT(Object_08A60C58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A60C58_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A60CE4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A60CE4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A61018_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08A61018_1, 0x30)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_089613A8, sentinel_node, 0x18);
};

GT_STRUCT(Object_08A61018_fresh, 0x0) {
    GT_STRUCT_BEGIN(Object_08A61018_fresh, 0x0)
};

GT_STRUCT(Object_08A61018_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A61018_node, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A61018_text, 0x4) {
    GT_STRUCT_BEGIN(Object_08A61018_text, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A61444, 0x30) {
    GT_STRUCT_BEGIN(Object_08A61444, 0x30)
    GT_MEMBER(Object_089613A8, entry_node, 0x18);
};

GT_STRUCT(Object_08A61444_entry, 0x0) {
    GT_STRUCT_BEGIN(Object_08A61444_entry, 0x0)
};

GT_STRUCT(Object_08A61E3C_mine, 0x4) {
    GT_STRUCT_BEGIN(Object_08A61E3C_mine, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A61584, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A61584, 0x5c)
    GT_MEMBER(u32, text, 0x14);
    GT_MEMBER(u32, tag, 0x18);
    GT_MEMBER(Ptr<Object_08A61584>, previous, 0x1c);
    GT_MEMBER(Ptr<Object_08A63F1C_slot>, slot, 0x20);
    GT_MEMBER(Object_08C22ED8, stack, 0x24);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Ptr<Object_08A905B4>, holder, 0x34);
    GT_MEMBER(Ptr<Object_08A61DD4_result>, cursor, 0x38);
    GT_MEMBER(Ptr<Object_08A726B0>, value_stack, 0x3c);
    GT_MEMBER(u32, call_count, 0x40);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(Object_08A61E3C_mine, pending_result, 0x4c);
    GT_MEMBER(Ptr<Object_08A61584>, state, 0x50);
    GT_MEMBER(u32, guard, 0x54);
    GT_MEMBER(u8, f58, 0x58);
};

GT_STRUCT(Object_08A61584_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A61584_1, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08A615B4, 0x4c) {
    GT_STRUCT_BEGIN(Object_08A615B4, 0x4c)
    GT_MEMBER(u32, stack_base, 0x24);
    GT_MEMBER(u32, stack_top, 0x28);
    GT_MEMBER(Ptr<Object_08A726B0>, frame, 0x3c);
    GT_MEMBER(u32, entry_limit, 0x48);
};

GT_STRUCT(Object_08A615C4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A615C4_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A615C4, 0x50) {
    GT_STRUCT_BEGIN(Object_08A615C4, 0x50)
    GT_MEMBER(Object_08A615C4_result, f4C, 0x4c);
};

GT_STRUCT(Object_08A615CC, 0x54) {
    GT_STRUCT_BEGIN(Object_08A615CC, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A6162C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6162C, 0xc)
    GT_MEMBER(Object_08AA6404_1, f8, 0x8);
};

GT_STRUCT(Object_08A61644, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61644, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, f8, 0x8);
};

GT_STRUCT(Object_08A6165C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6165C, 0xc)
    GT_MEMBER(Object_08AA6394_1, f8, 0x8);
};

GT_STRUCT(Object_08A6166C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6166C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, integer_value, 0x8);
};

GT_STRUCT(Object_08A6167C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6167C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, f8, 0x8);
};

GT_STRUCT(Object_08A6168C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6168C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, f8, 0x8);
};

GT_STRUCT(Object_08A6169C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6169C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, target_index, 0x8);
};

GT_STRUCT(Object_08A616AC, 0xc) {
    GT_STRUCT_BEGIN(Object_08A616AC, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, f8, 0x8);
};

GT_STRUCT(Object_08A616BC, 0xc) {
    GT_STRUCT_BEGIN(Object_08A616BC, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, f8, 0x8);
};

GT_STRUCT(Object_08A616CC, 0xc) {
    GT_STRUCT_BEGIN(Object_08A616CC, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, f8, 0x8);
};

GT_STRUCT(Object_08A616DC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A616DC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A616DC_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A616DC_1, 0x2c)
    GT_MEMBER(Ptr<u32>, string_table, 0x1c);
    GT_MEMBER(u32, version, 0x28);
};

GT_STRUCT(Object_08A616FC, 0xc) {
    GT_STRUCT_BEGIN(Object_08A616FC, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, count, 0x8);
};

GT_STRUCT(Object_08A61714, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61714, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A61740, 0x18) {
    GT_STRUCT_BEGIN(Object_08A61740, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, string, 0x8);
};

GT_STRUCT(Object_08A61750, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61750, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, count, 0x8);
};

GT_STRUCT(Object_08A61768, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61768, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, f8, 0x8);
};

GT_STRUCT(Object_08A61778, 0x18) {
    GT_STRUCT_BEGIN(Object_08A61778, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol_vector, 0x8);
};

GT_STRUCT(Object_08A617BC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A617BC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A61800, 0x18) {
    GT_STRUCT_BEGIN(Object_08A61800, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, string, 0x8);
};

GT_STRUCT(Object_08A61810, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61810, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, f8, 0x8);
};

GT_STRUCT(Object_08A61820, 0x10) {
    GT_STRUCT_BEGIN(Object_08A61820, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(Object_08AA6310_1, f8, 0x8);
};

GT_STRUCT(Object_08A61838, 0x10) {
    GT_STRUCT_BEGIN(Object_08A61838, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(Object_08AA6404_1, target_index, 0x8);
    GT_MEMBER(u8, versioned_flag, 0xc);
};

GT_STRUCT(Object_08A61838_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A61838_1, 0x2c)
    GT_MEMBER(u32, version, 0x28);
};

GT_STRUCT(Object_08A61894, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61894, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, f8, 0x8);
};

GT_STRUCT(Object_08A618AC, 0x10) {
    GT_STRUCT_BEGIN(Object_08A618AC, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(Object_08AA6404_1, kept_count, 0x8);
    GT_MEMBER(Object_08AA6404_1, fC, 0xc);
};

GT_STRUCT(Object_08A618EC, 0xc) {
    GT_STRUCT_BEGIN(Object_08A618EC, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA6404_1, capacity, 0x8);
};

GT_STRUCT(Object_08A6191C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6191C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, kind, 0x8);
};

GT_STRUCT(Object_08A61958, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61958, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, unsigned_value, 0x8);
};

GT_STRUCT(Object_08A61968, 0x10) {
    GT_STRUCT_BEGIN(Object_08A61968, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(Object_08AA62D4_1, long_value, 0x8);
};

GT_STRUCT(Object_08A61978, 0x10) {
    GT_STRUCT_BEGIN(Object_08A61978, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(Object_08AA6298_1, double_value, 0x8);
};

GT_STRUCT(Object_08A61998, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61998, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, target_index, 0x8);
};

GT_STRUCT(Object_08A619A8, 0xc) {
    GT_STRUCT_BEGIN(Object_08A619A8, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AA63CC_1, target_index, 0x8);
};

GT_STRUCT(Object_08A619B8, 0x9) {
    GT_STRUCT_BEGIN(Object_08A619B8, 0x9)
    GT_MEMBER(u8, bool_value, 0x8);
};

GT_STRUCT(Object_08A619C8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A619C8, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A619E4, 0x34) {
    GT_STRUCT_BEGIN(Object_08A619E4, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A61A84, 0x40) {
    GT_STRUCT_BEGIN(Object_08A61A84, 0x40)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A61A84_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61A84_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A61AA0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A61AA0_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A61B0C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A61B0C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A61C58, 0x40) {
    GT_STRUCT_BEGIN(Object_08A61C58, 0x40)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, begin, 0x24);
    GT_MEMBER(Ptr<u32>, slot, 0x28);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A61C58_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A61C58_1, 0xc)
    GT_MEMBER(Ptr<Object_08C1FC40>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C1FC40>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08A61D78, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A61D78, 0x3c)
    GT_MEMBER(Ptr<Object_08A61D78_table>, f34, 0x34);
    GT_MEMBER(u32, end, 0x38);
};

GT_STRUCT(Object_08A61D78_owner, 0x20) {
    GT_STRUCT_BEGIN(Object_08A61D78_owner, 0x20)
    GT_MEMBER(u32, base, 0x1c);
};

GT_STRUCT(Object_08A61D78_table, 0x34) {
    GT_STRUCT_BEGIN(Object_08A61D78_table, 0x34)
    GT_MEMBER(Ptr<Object_08A61D78_owner>, owner, 0x30);
};

GT_STRUCT(Object_08A61DD4_object, 0x38) {
    GT_STRUCT_BEGIN(Object_08A61DD4_object, 0x38)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A61DD4_result>, slots, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A61DD4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A61DD4_result, 0x4)
    GT_MEMBER(Ptr<Object_08A63C5C_item>, item, 0x0);
};

GT_STRUCT(Object_08A61E3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A61E3C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A61E58_object, 0x54) {
    GT_STRUCT_BEGIN(Object_08A61E58_object, 0x54)
    GT_MEMBER(u32, is_alive, 0x50);
};

GT_STRUCT(Object_08A61EDC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A61EDC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, owner, 0x8);
};

GT_STRUCT(Object_08A6217C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6217C, 0x18)
    GT_MEMBER(u32, key, 0x8);
};

GT_STRUCT(Object_08A6222C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6222C_1, 0xc)
    GT_MEMBER(Ptr<Object_08A6222C_field_8>, converted_string, 0x8);
};

GT_STRUCT(Object_08A6222C_field_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08A6222C_field_8, 0x8)
    GT_MEMBER(u32, text, 0x4);
};

GT_STRUCT(Object_08A622CC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A622CC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A623B8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A623B8, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A62468, 0x18) {
    GT_STRUCT_BEGIN(Object_08A62468, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A62518, 0x28) {
    GT_STRUCT_BEGIN(Object_08A62518, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
    GT_MEMBER(u32, core_holder, 0x18);
};

GT_STRUCT(Object_08A62518_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08A62518_8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A625E8, 0x20) {
    GT_STRUCT_BEGIN(Object_08A625E8, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbols, 0x8);
};

GT_STRUCT(Object_08A626F8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A626F8, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A627A8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A627A8, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, header, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A62858, 0x18) {
    GT_STRUCT_BEGIN(Object_08A62858, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A62908, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A62908, 0x2c)
    GT_MEMBER(u32, label, 0x14);
    GT_MEMBER(u32, number, 0x18);
    GT_MEMBER(u32, begin, 0x24);
    GT_MEMBER(Ptr<u32>, end, 0x28);
};

GT_STRUCT(Object_08A62908_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A62908_1, 0xc)
    GT_MEMBER(Ptr<Object_08A62908_1_0>, indent_level, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A7677C_owner>, owner, 0x8);
};

GT_STRUCT(Object_08A62908_1_0, 0x0) {
    GT_STRUCT_BEGIN(Object_08A62908_1_0, 0x0)
};

GT_STRUCT(Object_08A62908_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08A62908_element, 0x4)
    GT_MEMBER(Ptr<Object_08A62908_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A62908_vtable, 0x18) {
    GT_STRUCT_BEGIN(Object_08A62908_vtable, 0x18)
    GT_MEMBER(u32, method, 0x14);
};

GT_STRUCT(Object_08A62C54_end, 0x4) {
    GT_STRUCT_BEGIN(Object_08A62C54_end, 0x4)
    GT_MEMBER(Ptr<Object_08C1F65C>, f0, 0x0);
};

GT_STRUCT(Object_08A62DC8_captures, 0x8) {
    GT_STRUCT_BEGIN(Object_08A62DC8_captures, 0x8)
    GT_MEMBER(Ptr<Object_08A84910_1>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A62DC8_code_a, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A62DC8_code_a, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A62DC8_code_b, 0x18) {
    GT_STRUCT_BEGIN(Object_08A62DC8_code_b, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A62DC8_code_c, 0x14) {
    GT_STRUCT_BEGIN(Object_08A62DC8_code_c, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A62DC8_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08A62DC8_entry, 0x8)
    GT_MEMBER(u32, is_valid, 0x4);
};

GT_STRUCT(Object_08A62DC8_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A62DC8_source, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A635E0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A635E0, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, core_holder, 0xc);
};

GT_STRUCT(Object_08A63714, 0x18) {
    GT_STRUCT_BEGIN(Object_08A63714, 0x18)
    GT_MEMBER(Ptr<Object_08A68C18_vtable>, method_table, 0x0);
    GT_MEMBER(u32, tag, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A63848, 0x18) {
    GT_STRUCT_BEGIN(Object_08A63848, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, source_holder, 0x8);
};

GT_STRUCT(Object_08A63C5C_item, 0x8) {
    GT_STRUCT_BEGIN(Object_08A63C5C_item, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A63C5C_state_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A63C5C_state_table, 0x10)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A63F1C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A63F1C_slot, 0x4)
    GT_MEMBER(Ptr<Object_08A61584>, f0, 0x0);
};

GT_STRUCT(Object_08A64008_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A64008_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A641F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A641F4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A641F4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A641F4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A641F4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A641F4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A641F4_object_0, 0xd4) {
    GT_STRUCT_BEGIN(Object_08A641F4_object_0, 0xd4)
    GT_MEMBER(u32, fD0, 0xd0);
};

GT_STRUCT(Object_08A643B8_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08A643B8_first, 0x4)
    GT_MEMBER(Ptr<Object_08A643B8_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A643B8_first_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08A643B8_first_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A643B8_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08A643B8_node, 0x4)
    GT_MEMBER(Ptr<Object_08A643B8_node_0>, f0, 0x0);
};

GT_STRUCT(Object_08A643B8_node_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A643B8_node_0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A643B8_node_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A643B8_node_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A643B8_node_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A643B8_node_v2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A643B8_node_v2_0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A643B8_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_08A643B8_obj, 0x4)
    GT_MEMBER(Ptr<Object_08A643B8_obj_0>, f0, 0x0);
};

GT_STRUCT(Object_08A643B8_obj_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08A643B8_obj_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A644FC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A644FC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, header, 0x4);
    GT_MEMBER(u32, symbol, 0x8);
};

GT_STRUCT(Object_08A64594, 0x4) {
    GT_STRUCT_BEGIN(Object_08A64594, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08A64AEC, 0x4) {
    GT_STRUCT_BEGIN(Object_08A64AEC, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08A65444, 0x28) {
    GT_STRUCT_BEGIN(Object_08A65444, 0x28)
    GT_MEMBER(u32, symbol, 0x8);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A65844, 0x20) {
    GT_STRUCT_BEGIN(Object_08A65844, 0x20)
    GT_MEMBER(u32, symbol_vector, 0x8);
};

GT_STRUCT(Object_08A66D6C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A66D6C, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, flags, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A67074, 0x18) {
    GT_STRUCT_BEGIN(Object_08A67074, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, flags, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A68B2C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A68B2C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A68C18_vtable, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A68C18_vtable, 0x1c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A68D78, 0x4) {
    GT_STRUCT_BEGIN(Object_08A68D78, 0x4)
    GT_MEMBER(Ptr<Object_08A68D78_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A68D78_vtable, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A68D78_vtable, 0x10c)
    GT_MEMBER(u32, method, 0x108);
};

GT_STRUCT(Object_08A68E00_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A68E00_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A68E3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A68E3C_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A68EA8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A68EA8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6933C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6933C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6933C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6933C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6933C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6933C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A6933C_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6933C_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A69420_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69420_3, 0x4)
    GT_MEMBER(Ptr<Object_08A69420_object>, f0, 0x0);
};

GT_STRUCT(Object_08A69420_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69420_object, 0x4)
    GT_MEMBER(Ptr<Object_08A69420_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A69420_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A69420_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08A69528, 0x14) {
    GT_STRUCT_BEGIN(Object_08A69528, 0x14)
    GT_MEMBER(u32, reference_count, 0x0);
    GT_MEMBER(u32, name_buffer, 0x4);
};

GT_STRUCT(Object_08A695FC_field, 0x8) {
    GT_STRUCT_BEGIN(Object_08A695FC_field, 0x8)
    GT_MEMBER(Ptr<Object_08838DA8_1>, string, 0x4);
};

GT_STRUCT(Object_08A69608_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A69608_1, 0x18)
    GT_MEMBER(Ptr<Object_08A69608_1_14>, string_object, 0x14);
};

GT_STRUCT(Object_08A69608_1_14, 0x14) {
    GT_STRUCT_BEGIN(Object_08A69608_1_14, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A69638, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69638, 0x4)
    GT_MEMBER(u32, reference_count, 0x0);
};

GT_STRUCT(Object_08A69654, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69654, 0x4)
    GT_MEMBER(u32, name, 0x0);
};

GT_STRUCT(Object_08A6969C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6969C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A69708, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69708, 0x4)
    GT_MEMBER(u32, root, 0x0);
};

GT_STRUCT(Object_08A6974C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A6974C_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A69778, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69778, 0x4)
    GT_MEMBER(u32, node, 0x0);
};

GT_STRUCT(Object_08A69778_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69778_1, 0x4)
    GT_MEMBER(u32, node, 0x0);
};

GT_STRUCT(Object_08A69798, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69798, 0x4)
    GT_MEMBER(Ptr<Object_08A69798_1>, node, 0x0);
};

GT_STRUCT(Object_08A69798_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A69798_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, record_index, 0x8);
};

GT_STRUCT(Object_08A697B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A697B4, 0x4)
    GT_MEMBER(u32, node, 0x0);
};

GT_STRUCT(Object_08A69994, 0x18) {
    GT_STRUCT_BEGIN(Object_08A69994, 0x18)
    GT_MEMBER(Ptr<Object_08A69994_object>, f14, 0x14);
};

GT_STRUCT(Object_08A69994_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08A69994_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A69A0C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69A0C_1, 0x4)
    GT_MEMBER(u32, symbol, 0x0);
};

GT_STRUCT(Object_08A69B3C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69B3C, 0x4)
    GT_MEMBER(u32, symbol, 0x0);
};

GT_STRUCT(Object_08A69BFC, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69BFC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A69D84_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69D84_2, 0x4)
    GT_MEMBER(Ptr<Object_08A69D84_object>, f0, 0x0);
};

GT_STRUCT(Object_08A69D84_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69D84_object, 0x4)
    GT_MEMBER(Ptr<Object_08A69D84_table>, f0, 0x0);
};

GT_STRUCT(Object_08A69D84_table, 0x60) {
    GT_STRUCT_BEGIN(Object_08A69D84_table, 0x60)
    GT_MEMBER(u32, method, 0x5c);
};

GT_STRUCT(Object_08A69E50, 0x18) {
    GT_STRUCT_BEGIN(Object_08A69E50, 0x18)
    GT_MEMBER(u32, bound, 0x14);
};

GT_STRUCT(Object_08A69E50_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69E50_3, 0x4)
    GT_MEMBER(Ptr<Object_08A69E50_callable>, callable, 0x0);
};

GT_STRUCT(Object_08A69E50_callable, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69E50_callable, 0x4)
    GT_MEMBER(Ptr<Object_08A69E50_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A69E50_vtable, 0x60) {
    GT_STRUCT_BEGIN(Object_08A69E50_vtable, 0x60)
    GT_MEMBER(u32, method, 0x5c);
};

GT_STRUCT(Object_08A69EF4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A69EF4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A69EF4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69EF4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A69EF4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A69EF4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69EF4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A69EF4_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A69EF4_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A69EF4_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A69F94, 0x18) {
    GT_STRUCT_BEGIN(Object_08A69F94, 0x18)
    GT_MEMBER(u32, bound, 0x14);
};

GT_STRUCT(Object_08A69F94_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69F94_3, 0x4)
    GT_MEMBER(Ptr<Object_08A69F94_callable>, f0, 0x0);
};

GT_STRUCT(Object_08A69F94_callable, 0x4) {
    GT_STRUCT_BEGIN(Object_08A69F94_callable, 0x4)
    GT_MEMBER(Ptr<Object_08A69F94_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A69F94_vtable, 0x60) {
    GT_STRUCT_BEGIN(Object_08A69F94_vtable, 0x60)
    GT_MEMBER(u32, method, 0x5c);
};

GT_STRUCT(Object_08A6A038, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6A038, 0x18)
    GT_MEMBER(u32, limit, 0x14);
};

GT_STRUCT(Object_08A6A038_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A038_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6A038_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6A038_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A038_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6A038_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A6A038_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A6A038_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A6A0D8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6A0D8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6A0D8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A0D8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6A0D8_callable>, callable, 0x0);
};

GT_STRUCT(Object_08A6A0D8_callable, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A0D8_callable, 0x4)
    GT_MEMBER(Ptr<Object_08A6A0D8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A6A0D8_vtable, 0x60) {
    GT_STRUCT_BEGIN(Object_08A6A0D8_vtable, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A6A17C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6A17C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6A17C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A17C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6A17C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6A17C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A17C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6A17C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A6A17C_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A6A17C_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A6A220, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A220, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6A2A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A2A0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A6A2A0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6A2A0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A2A0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6A2A0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6A2A0_object_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08A6A2A0_object_0, 0x60)
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08A6A308_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A308_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6A308_source>, f0, 0x0);
};

GT_STRUCT(Object_08A6A308_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6A308_source, 0x4)
    GT_MEMBER(Ptr<Object_08A6A308_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6A308_source_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6A308_source_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A6A308_target, 0x24) {
    GT_STRUCT_BEGIN(Object_08A6A308_target, 0x24)
    GT_MEMBER(u32, key, 0x14);
};

GT_STRUCT(Object_08A6A40C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A6A40C_1, 0x8)
    GT_MEMBER(Ptr<u8>, text, 0x4);
};

GT_STRUCT(Object_08A6A40C_current, 0x0) {
    GT_STRUCT_BEGIN(Object_08A6A40C_current, 0x0)
};

GT_STRUCT(Object_08A6A6F0_header, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6A6F0_header, 0xc)
    GT_MEMBER(u32, capacity, 0x4);
    GT_MEMBER(s32, f8, 0x8);
};

GT_STRUCT(Object_08A6AC10_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A6AC10_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6AD7C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A6AD7C, 0x2c)
    GT_MEMBER(Ptr<Object_08A6AD7C_0>, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, string, 0x1c);
};

GT_STRUCT(Object_08A6AD7C_0, 0x120) {
    GT_STRUCT_BEGIN(Object_08A6AD7C_0, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_08A6ADD0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6ADD0_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A6AE3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6AE3C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6B9EC, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6B9EC, 0x4)
    GT_MEMBER(Ptr<Object_08A80F84>, f0, 0x0);
};

GT_STRUCT(Object_08A6BA54_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BA54_1, 0x4)
    GT_MEMBER(Ptr<Object_08A80F84>, f0, 0x0);
};

GT_STRUCT(Object_08A6BB28, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BB28, 0x4)
    GT_MEMBER(Ptr<Object_08A80F84>, f0, 0x0);
};

GT_STRUCT(Object_08A6BCB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BCB0, 0x4)
    GT_MEMBER(Ptr<Object_08A6BCB0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6BCB0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BCB0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6BCB0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A6BCB0_object_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08A6BCB0_object_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08A6BD88_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BD88_1, 0x4)
    GT_MEMBER(Ptr<Object_08A6BD88_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6BD88_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BD88_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6BD88_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6BD88_object_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_08A6BD88_object_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08A6BE64, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BE64, 0x4)
    GT_MEMBER(Ptr<Object_08A6BE64_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6BE64_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6BE64_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6BE64_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6BE64_object_0, 0x9c) {
    GT_STRUCT_BEGIN(Object_08A6BE64_object_0, 0x9c)
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08A6BF80, 0x0) {
    GT_STRUCT_BEGIN(Object_08A6BF80, 0x0)
};

GT_STRUCT(Object_08A6BF88_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08A6BF88_1, 0x0)
};

GT_STRUCT(Object_08A6BFB4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6BFB4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6BFBC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6BFBC, 0x18)
    GT_MEMBER(Ptr<s8>, text, 0x14);
};

GT_STRUCT(Object_08A6BFCC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6BFCC, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6BFFC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6BFFC, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6C188, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6C188, 0x18)
    GT_MEMBER(Ptr<s8>, f14, 0x14);
};

GT_STRUCT(Object_08A6C228, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6C228, 0x18)
    GT_MEMBER(Ptr<s8>, text, 0x14);
};

GT_STRUCT(Object_08A6C238, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6C238, 0x18)
    GT_MEMBER(Ptr<s8>, f14, 0x14);
};

GT_STRUCT(Object_08A6C248, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6C248, 0x18)
    GT_MEMBER(Ptr<s8>, text, 0x14);
};

GT_STRUCT(Object_08A6C360_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6C360_1, 0x4)
    GT_MEMBER(u32, string, 0x0);
};

GT_STRUCT(Object_08A6C490_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6C490_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6C4FC_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A6C4FC_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6C5C8, 0x24) {
    GT_STRUCT_BEGIN(Object_08A6C5C8, 0x24)
    GT_MEMBER(u32, text, 0x14);
};

GT_STRUCT(Object_08A6CB30_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6CB30_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6CD70_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6CD70_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6CE98_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6CE98_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6D58C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6D58C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6D698, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6D698, 0x18)
    GT_MEMBER(Object_08B8D750, text, 0x14);
};

GT_STRUCT(Object_08A6D698_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6D698_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6D698_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6D698_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6D698_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6D698_table>, f0, 0x0);
};

GT_STRUCT(Object_08A6D698_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6D698_table, 0x10)
    GT_MEMBER(u32, method_slot, 0xc);
};

GT_STRUCT(Object_08A6DA50, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6DA50, 0x18)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f14, 0x14);
};

GT_STRUCT(Object_08A6DB54, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6DB54, 0x18)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f14, 0x14);
};

GT_STRUCT(Object_08A6DB54_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6DB54_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6DB54_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6DB54_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08A6DE64_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6DE64_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6DE64_source>, source, 0x0);
};

GT_STRUCT(Object_08A6DE64_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6DE64_source, 0x4)
    GT_MEMBER(Ptr<Object_08A6DE64_source_0>, f0, 0x0);
};

GT_STRUCT(Object_08A6DE64_source_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6DE64_source_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A6DF48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6DF48_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6DF48_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6DF48_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6E0DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E0DC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6E0DC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A6E0DC_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A6E3D0_holder_string_of, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E3D0_holder_string_of, 0x4)
    GT_MEMBER(Ptr<Object_08A6E3D0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6E3D0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E3D0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6E3D0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6E3D0_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6E3D0_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A6E5B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E5B0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A6E5B0_x>, f0, 0x0);
};

GT_STRUCT(Object_08A6E5B0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E5B0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6E5B0_y>, f0, 0x0);
};

GT_STRUCT(Object_08A6E5B0_x, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E5B0_x, 0x4)
    GT_MEMBER(Ptr<Object_08A6E5B0_x_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6E5B0_x_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6E5B0_x_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A6E5B0_y, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E5B0_y, 0x4)
    GT_MEMBER(Ptr<Object_08A6E5B0_y_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A6E5B0_y_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6E5B0_y_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A6E7B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E7B8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A6E7B8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6E7B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E7B8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6E7B8_object_v2>, f0, 0x0);
};

GT_STRUCT(Object_08A6E7B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E7B8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6E7B8_table>, f0, 0x0);
};

GT_STRUCT(Object_08A6E7B8_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E7B8_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A6E7B8_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_08A6E7B8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6E7B8_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A6E7B8_table_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6E7B8_table_v2, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A6E974_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6E974_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6EB58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6EB58_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A6F010_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08A6F010_value, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08A6F4D8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6F4D8_2, 0x4)
    GT_MEMBER(Ptr<s8>, separator, 0x0);
};

GT_STRUCT(Object_08A6F704_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6F704_3, 0x4)
    GT_MEMBER(Ptr<Object_08A6F704_object>, f0, 0x0);
};

GT_STRUCT(Object_08A6F704_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6F704_object, 0x4)
    GT_MEMBER(Ptr<Object_08A6F704_table>, f0, 0x0);
};

GT_STRUCT(Object_08A6F704_object_v2, 0x28) {
    GT_STRUCT_BEGIN(Object_08A6F704_object_v2, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_08A6F704_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A6F704_table, 0x10)
    GT_MEMBER(u32, split_function, 0xc);
};

GT_STRUCT(Object_08A6FC50_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A6FC50_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A6FD00_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A6FD00_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(hString, 0x18) {
    GT_STRUCT_BEGIN(hString, 0x18)
    GT_MEMBER(Ptr<u8>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, string_data, 0x14);
};

GT_STRUCT(hStringStream, 0x24) {
    GT_STRUCT_BEGIN(hStringStream, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, is_reading, 0x14);
    GT_MEMBER(u32, buffer, 0x1c);
    GT_MEMBER(u32, position, 0x20);
};

GT_STRUCT(hSymbol, 0x18) {
    GT_STRUCT_BEGIN(hSymbol, 0x18)
    GT_MEMBER(Ptr<u8>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, symbol_value, 0x14);
};

GT_STRUCT(hTextWriter, 0x1c) {
    GT_STRUCT_BEGIN(hTextWriter, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(hThread, 0x5c) {
    GT_STRUCT_BEGIN(hThread, 0x5c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, current_thread, 0x20);
    GT_MEMBER(Object_08C22DDC, f24, 0x24);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_08A726B0>, group, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u8, f58, 0x58);
};

GT_STRUCT(hThreadGroup, 0x20) {
    GT_STRUCT_BEGIN(hThreadGroup, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, holder, 0x14);
    GT_MEMBER(u32, list_head, 0x18);
};

}  // namespace gt::game
