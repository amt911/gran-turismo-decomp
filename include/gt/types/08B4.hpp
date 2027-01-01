// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B400F0_table, 0xb4) {
    GT_STRUCT_BEGIN(Object_08B400F0_table, 0xb4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, service_callback, 0x18);
    GT_MEMBER(u32, adjusted_time_getter, 0x1c);
    GT_MEMBER(u32, start_handler, 0x38);
    GT_MEMBER(u32, add_request_handler, 0x3c);
    GT_MEMBER(u32, clear_flag_handler, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, stream_message_handler, 0xb0);
};

GT_STRUCT(Object_08B40148, 0x4) {
    GT_STRUCT_BEGIN(Object_08B40148, 0x4)
    GT_MEMBER(Ptr<Object_08B40148_table>, method_table, 0x0);
};

GT_STRUCT(Object_08B40148_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08B40148_table, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B40514_1, 0x230) {
    GT_STRUCT_BEGIN(Object_08B40514_1, 0x230)
    GT_MEMBER(u32, search_flag, 0x0);
    GT_MEMBER(u8, reload_flag, 0x4);
    GT_MEMBER(u8, string, 0x5);
    GT_MEMBER(u16, f22C, 0x22c);
};

GT_STRUCT(Object_08B4080C, 0x94c) {
    GT_STRUCT_BEGIN(Object_08B4080C, 0x94c)
    GT_MEMBER(Ptr<Object_08B4080C_table>, method_table, 0x0);
    GT_MEMBER(u16[1], reported_values, 0x948);
};

GT_STRUCT(Object_08B4080C_table, 0x94) {
    GT_STRUCT_BEGIN(Object_08B4080C_table, 0x94)
    GT_MEMBER(u32, report_callback, 0x90);
};

GT_STRUCT(Object_08B40950_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B40950_1, 0xc)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u32, limit, 0x8);
};

GT_STRUCT(Object_08B40A40_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08B40A40_1, 0x48)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, previous_low, 0x30);
    GT_MEMBER(u32, previous_high, 0x34);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, last_high, 0x44);
};

GT_STRUCT(Object_08B40A74_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B40A74_3, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B40B7C, 0x990) {
    GT_STRUCT_BEGIN(Object_08B40B7C, 0x990)
    GT_MEMBER(u32, f988, 0x988);
    GT_MEMBER(u32, handler, 0x98c);
};

GT_STRUCT(Object_08B40BA8, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B40BA8, 0x2c)
    GT_MEMBER(u32, handler, 0x24);
    GT_MEMBER(u32, handler_argument, 0x28);
};

GT_STRUCT(Object_08B40BA8_pair, 0x4) {
    GT_STRUCT_BEGIN(Object_08B40BA8_pair, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, high_half, 0x2);
};

GT_STRUCT(Object_08B40BA8_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08B40BA8_3, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B40BA8_pair, pair, 0x10);
};

GT_STRUCT(Object_08B40BE0_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B40BE0_3, 0xc)
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(s16, fA, 0xa);
};

GT_STRUCT(Object_08B40C18, 0x948) {
    GT_STRUCT_BEGIN(Object_08B40C18, 0x948)
    GT_MEMBER(u32, f944, 0x944);
};

GT_STRUCT(Object_08B40C18_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B40C18_3, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B40C48, 0x928) {
    GT_STRUCT_BEGIN(Object_08B40C48, 0x928)
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u8, fB9, 0xb9);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, f920, 0x920);
    GT_MEMBER(u32, time_offset_high, 0x924);
};

GT_STRUCT(Object_08B40C48_3, 0x24) {
    GT_STRUCT_BEGIN(Object_08B40C48_3, 0x24)
    GT_MEMBER(u32, stamp_low, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, extra_low, 0x18);
    GT_MEMBER(u32, extra_high, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08B40D54_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B40D54_3, 0xc)
    GT_MEMBER(u16, fA, 0xa);
};

GT_STRUCT(Object_08B40D54_object, 0x5) {
    GT_STRUCT_BEGIN(Object_08B40D54_object, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B40DD8_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B40DD8_node, 0xc)
    GT_MEMBER(Ptr<Object_08B40DD8_record>, record, 0x0);
    GT_MEMBER(Ptr<Object_08B40DD8_node>, f8, 0x8);
};

GT_STRUCT(Object_08B40DD8_record, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B40DD8_record, 0x2c)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, state, 0x28);
};

GT_STRUCT(Object_08B40F28, 0x90c) {
    GT_STRUCT_BEGIN(Object_08B40F28, 0x90c)
    GT_MEMBER(u32, source, 0xb0);
    GT_MEMBER(Object_08B3EBF4, f8DC, 0x8dc);
};

GT_STRUCT(Object_08B40F28_entry, 0x40) {
    GT_STRUCT_BEGIN(Object_08B40F28_entry, 0x40)
    GT_MEMBER(u32, key_low, 0x38);
    GT_MEMBER(u32, key_high, 0x3c);
};

GT_STRUCT(Object_08B40F28_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B40F28_node, 0xc)
    GT_MEMBER(Ptr<Object_08B40F28_entry>, entry, 0x0);
    GT_MEMBER(Ptr<Object_08B40F28_node>, f8, 0x8);
};

GT_STRUCT(Object_08B41084_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B41084_2, 0x4)
    GT_MEMBER(Ptr<Object_08B089A8>, record, 0x0);
};

GT_STRUCT(Object_08B4115C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B4115C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B41288_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B41288_1, 0x4)
    GT_MEMBER(Ptr<Object_08B089A8>, record, 0x0);
};

GT_STRUCT(Object_08B41320, 0x0) {
    GT_STRUCT_BEGIN(Object_08B41320, 0x0)
};

GT_STRUCT(Object_08B41320_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B41320_3, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B413F0, 0x934) {
    GT_STRUCT_BEGIN(Object_08B413F0, 0x934)
    GT_MEMBER(u32, handle, 0xb0);
    GT_MEMBER(Object_08B3EBF4, element_list, 0x8dc);
    GT_MEMBER(u32, time_offset_low, 0x920);
    GT_MEMBER(u32, time_offset_high, 0x924);
    GT_MEMBER(Ptr<Object_08B3E908>, entry_list, 0x930);
};

GT_STRUCT(Object_08B41560_inner, 0x8) {
    GT_STRUCT_BEGIN(Object_08B41560_inner, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B41560_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B41560_object, 0x4)
    GT_MEMBER(Ptr<Object_08B41560_inner>, f0, 0x0);
};

GT_STRUCT(Object_08B41560_table, 0x488) {
    GT_STRUCT_BEGIN(Object_08B41560_table, 0x488)
    GT_MEMBER(u32[128], entries, 0x0);
    GT_MEMBER(u32[128], keys, 0x200);
    GT_MEMBER(u8[128], used_flags, 0x400);
    GT_MEMBER(u32, capacity, 0x480);
    GT_MEMBER(u32, used_count, 0x484);
};

GT_STRUCT(Object_08B415E4_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B415E4_entry, 0x4)
    GT_MEMBER(Ptr<Object_08B415E4_record>, f0, 0x0);
};

GT_STRUCT(Object_08B415E4_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08B415E4_record, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B416B0_base, 0x484) {
    GT_STRUCT_BEGIN(Object_08B416B0_base, 0x484)
    GT_MEMBER(u32[128], pointer_table, 0x0);
    GT_MEMBER(u32[128], candidates, 0x200);
    GT_MEMBER(u8[128], flags, 0x400);
    GT_MEMBER(u32, count, 0x480);
};

GT_STRUCT(Object_08B416B0, 0x8d8) {
    GT_STRUCT_BEGIN(Object_08B416B0, 0x8d8)
    GT_MEMBER(Object_08B416B0_base, base, 0x454);
};

GT_STRUCT(Object_08B416B0_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B416B0_3, 0xc)
    GT_MEMBER(s16, key, 0x8);
    GT_MEMBER(s16, fA, 0xa);
};

GT_STRUCT(Object_08B416B0_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08B416B0_object, 0x18)
    GT_MEMBER(u16, group_number, 0x16);
};

GT_STRUCT(Object_08B416B0_pointer, 0x4) {
    GT_STRUCT_BEGIN(Object_08B416B0_pointer, 0x4)
    GT_MEMBER(Ptr<Object_08B416B0_object>, f0, 0x0);
};

GT_STRUCT(Object_08B4173C_3, 0xa) {
    GT_STRUCT_BEGIN(Object_08B4173C_3, 0xa)
    GT_MEMBER(s16, f8, 0x8);
};

GT_STRUCT(Object_08B4173C_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08B4173C_entry, 0x18)
    GT_MEMBER(s16, f16, 0x16);
};

GT_STRUCT(Object_08B4173C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B4173C_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B4173C_entry>, f0, 0x0);
};

GT_STRUCT(Object_08B41834_table, 0x484) {
    GT_STRUCT_BEGIN(Object_08B41834_table, 0x484)
    GT_MEMBER(u32[128], f0, 0x0);
    GT_MEMBER(u32[128], f200, 0x200);
    GT_MEMBER(u8[128], last_read_flag, 0x400);
    GT_MEMBER(u32, f480, 0x480);
};

GT_STRUCT(Object_08B41834, 0x8d8) {
    GT_STRUCT_BEGIN(Object_08B41834, 0x8d8)
    GT_MEMBER(Object_08B41834_table, table, 0x454);
};

GT_STRUCT(Object_08B41834_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B41834_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B41834_3, 0x18) {
    GT_STRUCT_BEGIN(Object_08B41834_3, 0x18)
    GT_MEMBER(u16, id, 0x8);
    GT_MEMBER(u32, payload_length, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, sequence_high, 0x14);
};

GT_STRUCT(Object_08B41834_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B41834_entry, 0x4)
    GT_MEMBER(Ptr<Object_08B3E670>, record, 0x0);
};

GT_STRUCT(Object_08B41954_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08B41954_1, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B3F7CC, name, 0x1a);
};

GT_STRUCT(Object_08B41954_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B41954_node, 0xc)
    GT_MEMBER(Ptr<Object_08B41954_record_v2>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B41954_node>, next, 0x8);
};

GT_STRUCT(Object_08B41954_record, 0x50) {
    GT_STRUCT_BEGIN(Object_08B41954_record, 0x50)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08B41954_record_v2, 0x28) {
    GT_STRUCT_BEGIN(Object_08B41954_record_v2, 0x28)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B3F7CC, f12, 0x12);
};

GT_STRUCT(Object_08B41AF4_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B41AF4_entry, 0xc)
    GT_MEMBER(Ptr<Object_08B3E5F8>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B41AF4_entry>, next, 0x8);
};

GT_STRUCT(Object_08B41AF4_next, 0x8) {
    GT_STRUCT_BEGIN(Object_08B41AF4_next, 0x8)
    GT_MEMBER(Ptr<Object_08B41AF4_previous>, previous, 0x4);
};

GT_STRUCT(Object_08B41AF4_previous, 0xc) {
    GT_STRUCT_BEGIN(Object_08B41AF4_previous, 0xc)
    GT_MEMBER(Ptr<Object_08B41AF4_next>, f8, 0x8);
};

GT_STRUCT(Object_08B41E58_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B41E58_entry, 0xc)
    GT_MEMBER(Ptr<Object_08B41E58_record>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B41E58_entry>, next, 0x8);
};

GT_STRUCT(Object_08B41E58_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08B41E58_record, 0x18)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u8, is_flagged, 0x8);
    GT_MEMBER(s16, group, 0x16);
};

GT_STRUCT(Object_08B41FAC_current, 0xc) {
    GT_STRUCT_BEGIN(Object_08B41FAC_current, 0xc)
    GT_MEMBER(Ptr<Object_08B41FAC_record>, record, 0x0);
    GT_MEMBER(Ptr<Object_08B41FAC_current>, next, 0x8);
};

GT_STRUCT(Object_08B41FAC_record, 0x24) {
    GT_STRUCT_BEGIN(Object_08B41FAC_record, 0x24)
    GT_MEMBER(u16, f0, 0x0);
};

GT_STRUCT(Object_08B42060_3, 0xa) {
    GT_STRUCT_BEGIN(Object_08B42060_3, 0xa)
    GT_MEMBER(u16, f8, 0x8);
};

GT_STRUCT(Object_08B42100_3, 0xa) {
    GT_STRUCT_BEGIN(Object_08B42100_3, 0xa)
    GT_MEMBER(s16, id, 0x8);
};

GT_STRUCT(Object_08B42204_item, 0x18) {
    GT_STRUCT_BEGIN(Object_08B42204_item, 0x18)
    GT_MEMBER(s16, number, 0x0);
    GT_MEMBER(s16, f16, 0x16);
};

GT_STRUCT(Object_08B42204_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B42204_node, 0xc)
    GT_MEMBER(Ptr<Object_08B42204_item>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B42204_node>, next, 0x8);
};

GT_STRUCT(Object_08B4235C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B4235C_1, 0x18)
    GT_MEMBER(u16, timeout, 0x0);
    GT_MEMBER(u16, limit, 0x2);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B4257C, 0xb4) {
    GT_STRUCT_BEGIN(Object_08B4257C, 0xb4)
    GT_MEMBER(u32, fB0, 0xb0);
};

GT_STRUCT(Object_08B42618_1, 0x50) {
    GT_STRUCT_BEGIN(Object_08B42618_1, 0x50)
    GT_MEMBER(u16, id, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(Ptr<Object_08B42618_1>, next, 0x8);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, low_part, 0x48);
    GT_MEMBER(u32, high_part, 0x4c);
};

GT_STRUCT(Object_08B42618_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B42618_2, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B42710_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08B42710_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, stamp_low, 0x8);
    GT_MEMBER(u32, stamp_high, 0xc);
};

GT_STRUCT(Object_08B42850_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B42850_3, 0x10)
    GT_MEMBER(u32, start_low, 0x8);
    GT_MEMBER(Ptr<Object_08B42850_base_high>, start_high, 0xc);
};

GT_STRUCT(Object_08B42850_base_high, 0x0) {
    GT_STRUCT_BEGIN(Object_08B42850_base_high, 0x0)
};

GT_STRUCT(Object_08B42850_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08B42850_record, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B42850_base_high>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_0880D054_2, buffer, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B42A90_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B42A90_node, 0xc)
    GT_MEMBER(Ptr<Object_08B42618_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B42A90_node>, f8, 0x8);
};

GT_STRUCT(Object_08B42D80_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B42D80_entry, 0x4)
    GT_MEMBER(Ptr<Object_08B42D80_record>, record, 0x0);
};

GT_STRUCT(Object_08B42D80_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08B42D80_record, 0x18)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f16, 0x16);
};

GT_STRUCT(Object_08B42E74_block, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B42E74_block, 0x1c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_0880D054_2, f18, 0x18);
};

GT_STRUCT(Object_08B42E74_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08B42E74_record, 0x4)
    GT_MEMBER(Ptr<Object_08B42E74_record_0>, f0, 0x0);
};

GT_STRUCT(Object_08B42E74_record_0, 0x0) {
    GT_STRUCT_BEGIN(Object_08B42E74_record_0, 0x0)
};

GT_STRUCT(Object_08B43014_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B43014_entry, 0xc)
    GT_MEMBER(Ptr<Object_08B43014_node>, f8, 0x8);
};

GT_STRUCT(Object_08B43014_entry_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B43014_entry_v2, 0x8)
    GT_MEMBER(Ptr<Object_08B43014_node>, f4, 0x4);
};

GT_STRUCT(Object_08B43014_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B43014_node, 0xc)
    GT_MEMBER(Ptr<Object_08B3E280>, voice, 0x0);
    GT_MEMBER(Ptr<Object_08B43014_entry>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B43014_entry_v2>, f8, 0x8);
};

GT_STRUCT(Object_08B4341C_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B4341C_3, 0xc)
    GT_MEMBER(u16, index, 0x8);
    GT_MEMBER(s16, requested, 0xa);
};

GT_STRUCT(Object_08B434D0_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B434D0_3, 0xc)
    GT_MEMBER(u16, index, 0x8);
    GT_MEMBER(s16, length, 0xa);
};

GT_STRUCT(Object_08B435E0_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08B435E0_object, 0x18)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, wanted, 0x16);
};

GT_STRUCT(Object_08B435E0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B435E0_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B435E0_object>, f0, 0x0);
};

GT_STRUCT(Object_08B436DC_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B436DC_3, 0xc)
    GT_MEMBER(s16, wanted, 0x8);
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_08B436DC_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08B436DC_entry, 0x18)
    GT_MEMBER(s16, id, 0x0);
    GT_MEMBER(u16, produced, 0x16);
};

GT_STRUCT(Object_08B436DC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B436DC_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B436DC_entry>, entry, 0x0);
};

GT_STRUCT(Object_08B437C0_base, 0x484) {
    GT_STRUCT_BEGIN(Object_08B437C0_base, 0x484)
    GT_MEMBER(u32[256], entries, 0x0);
    GT_MEMBER(u8[128], f400, 0x400);
    GT_MEMBER(u32, count, 0x480);
};

GT_STRUCT(Object_08B437C0_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_08B437C0_cursor, 0xc)
    GT_MEMBER(Ptr<Object_08B437C0_node>, node, 0x0);
    GT_MEMBER(Ptr<Object_08B437C0_cursor>, next, 0x8);
};

GT_STRUCT(Object_08B437C0_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B437C0_entry, 0xc)
    GT_MEMBER(Ptr<Object_08B437C0_item>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B437C0_entry>, next, 0x8);
};

GT_STRUCT(Object_08B437C0_item, 0x18) {
    GT_STRUCT_BEGIN(Object_08B437C0_item, 0x18)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(s16, previous, 0x16);
};

GT_STRUCT(Object_08B437C0_node, 0x38) {
    GT_STRUCT_BEGIN(Object_08B437C0_node, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08B437C0_table, 0x5) {
    GT_STRUCT_BEGIN(Object_08B437C0_table, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B439A4_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08B439A4_item, 0x4)
    GT_MEMBER(u16, candidate, 0x0);
    GT_MEMBER(u16, key, 0x2);
};

GT_STRUCT(Object_08B439A4_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B439A4_node, 0xc)
    GT_MEMBER(Ptr<Object_08B439A4_item>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B439A4_node>, next, 0x8);
};

GT_STRUCT(Object_08B43E44_5, 0x0) {
    GT_STRUCT_BEGIN(Object_08B43E44_5, 0x0)
};

GT_STRUCT(Object_08B43FC8_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08B43FC8_3, 0x10)
    GT_MEMBER(u32, sent_low, 0x8);
    GT_MEMBER(u32, sent_high, 0xc);
};

GT_STRUCT(Object_08B43FC8_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B43FC8_node, 0xc)
    GT_MEMBER(Ptr<Object_08B3E65C>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B43FC8_node>, next, 0x8);
};

GT_STRUCT(Object_08B441C4_3, 0xa) {
    GT_STRUCT_BEGIN(Object_08B441C4_3, 0xa)
    GT_MEMBER(u16, f8, 0x8);
};

GT_STRUCT(Object_08B44528_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B44528_entry, 0x4)
    GT_MEMBER(Ptr<Object_08B44528_record>, record, 0x0);
};

GT_STRUCT(Object_08B44528_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08B44528_record, 0x18)
    GT_MEMBER(s16, stored, 0x16);
};

GT_STRUCT(Object_08B44698_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B44698_1, 0x2c)
    GT_MEMBER(u32, primary_key, 0x0);
};

GT_STRUCT(Object_08B44948_link, 0xc) {
    GT_STRUCT_BEGIN(Object_08B44948_link, 0xc)
    GT_MEMBER(Ptr<Object_08B40A40_1>, entry, 0x0);
    GT_MEMBER(Ptr<Object_08B44948_link>, next, 0x8);
};

GT_STRUCT(Object_08B44948_since_low, 0x0) {
    GT_STRUCT_BEGIN(Object_08B44948_since_low, 0x0)
};

GT_STRUCT(Object_08B44C10_3, 0x58) {
    GT_STRUCT_BEGIN(Object_08B44C10_3, 0x58)
    GT_MEMBER(Object_08B3E7FC_1, f8, 0x8);
};

GT_STRUCT(Object_08B452EC_3, 0x18) {
    GT_STRUCT_BEGIN(Object_08B452EC_3, 0x18)
    GT_MEMBER(s16, sound, 0x8);
    GT_MEMBER(s16, index, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B452EC_following, 0x8) {
    GT_STRUCT_BEGIN(Object_08B452EC_following, 0x8)
    GT_MEMBER(Ptr<Object_08B452EC_node>, previous, 0x4);
};

GT_STRUCT(Object_08B452EC_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B452EC_node, 0xc)
    GT_MEMBER(Ptr<Object_08B3E280>, voice, 0x0);
    GT_MEMBER(Ptr<Object_08B452EC_previous>, previous, 0x4);
    GT_MEMBER(Ptr<Object_08B452EC_following>, following, 0x8);
};

GT_STRUCT(Object_08B452EC_previous, 0xc) {
    GT_STRUCT_BEGIN(Object_08B452EC_previous, 0xc)
    GT_MEMBER(Ptr<Object_08B452EC_node>, following, 0x8);
};

GT_STRUCT(Object_08B452EC_table, 0x488) {
    GT_STRUCT_BEGIN(Object_08B452EC_table, 0x488)
    GT_MEMBER(u32[128], f0, 0x0);
    GT_MEMBER(u32[128], sound_ids, 0x200);
    GT_MEMBER(u8[128], f400, 0x400);
    GT_MEMBER(u32, used_count, 0x480);
    GT_MEMBER(u32, total_count, 0x484);
};

GT_STRUCT(Object_08B456D0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B456D0_1, 0x14)
    GT_MEMBER(u32, context, 0xc);
    GT_MEMBER(Ptr<Object_08B47B28>, f10, 0x10);
};

GT_STRUCT(Object_08B456D0_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B456D0_entry, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B46270, 0x48a0) {
    GT_STRUCT_BEGIN(Object_08B46270, 0x48a0)
    GT_MEMBER(Ptr<Object_08B400F0_table>, method_table, 0x0);
    GT_MEMBER(u32, listening, 0x4);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, cookie, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_08B1F928, record_map, 0x2c);
    GT_MEMBER(Ptr<Object_08B46270_38>, socket_holder, 0x38);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x48);
    GT_MEMBER(u32, base_time_low, 0x4890);
    GT_MEMBER(u32, base_time_high, 0x4894);
    GT_MEMBER(u32, handler_handle, 0x4898);
    GT_MEMBER(u8, f489C, 0x489c);
};

GT_STRUCT(Object_08B46270_38, 0x4) {
    GT_STRUCT_BEGIN(Object_08B46270_38, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B46444_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08B46444_1, 0x30)
    GT_MEMBER(Object_08B3F7CC, name, 0x1a);
};

GT_STRUCT(Object_08B464E0_item, 0x30) {
    GT_STRUCT_BEGIN(Object_08B464E0_item, 0x30)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(Object_08B3F7CC, first_context, 0x4);
    GT_MEMBER(Object_08B3F7CC, second_context, 0x1a);
};

GT_STRUCT(Object_08B464E0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B464E0_node, 0xc)
    GT_MEMBER(Ptr<Object_08B464E0_item>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B464E0_node>, next, 0x8);
};

GT_STRUCT(Object_08B4665C_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08B4665C_1, 0x30)
    GT_MEMBER(u32, socket, 0x0);
    GT_MEMBER(Object_08B3F7CC, name, 0x1a);
};

GT_STRUCT(Object_08B4665C_message, 0x2) {
    GT_STRUCT_BEGIN(Object_08B4665C_message, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B467DC_1, 0x34) {
    GT_STRUCT_BEGIN(Object_08B467DC_1, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f32, 0x32);
};

GT_STRUCT(Object_08B46800, 0x4) {
    GT_STRUCT_BEGIN(Object_08B46800, 0x4)
    GT_MEMBER(Ptr<Object_08B46800_again>, f0, 0x0);
};

GT_STRUCT(Object_08B46800_again, 0x50) {
    GT_STRUCT_BEGIN(Object_08B46800_again, 0x50)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, callback, 0x4c);
};

GT_STRUCT(Object_08B46AA0_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_08B46AA0_entry, 0x30)
    GT_MEMBER(u32, received, 0x0);
    GT_MEMBER(Object_08B3F7CC, key, 0x4);
    GT_MEMBER(Object_08B3F7CC, name, 0x1a);
};

GT_STRUCT(Object_08B46C78_record, 0x34) {
    GT_STRUCT_BEGIN(Object_08B46C78_record, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B3F7CC, f4, 0x4);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f31, 0x31);
};

GT_STRUCT(Object_08B46D9C_object, 0x30) {
    GT_STRUCT_BEGIN(Object_08B46D9C_object, 0x30)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(Object_08B3F7CC, key, 0x4);
    GT_MEMBER(Object_08B3F7CC, record, 0x1a);
};

GT_STRUCT(Object_08B46ED8_record, 0x34) {
    GT_STRUCT_BEGIN(Object_08B46ED8_record, 0x34)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f32, 0x32);
};

GT_STRUCT(Object_08B472AC_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08B472AC_record, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B47AE8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B47AE8, 0x1c)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(Object_0880D054_2, f18, 0x18);
};

GT_STRUCT(Object_08B47B28, 0x18) {
    GT_STRUCT_BEGIN(Object_08B47B28, 0x18)
    GT_MEMBER(u16, answer, 0x0);
    GT_MEMBER(u32, answered, 0x8);
    GT_MEMBER(u32, tag, 0xc);
    GT_MEMBER(u32, message_type, 0x14);
};

GT_STRUCT(Object_08B47B28_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B47B28_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B47B5C, 0x1a) {
    GT_STRUCT_BEGIN(Object_08B47B5C, 0x1a)
    GT_MEMBER(u16, payload_size, 0x0);
    GT_MEMBER(u8, payload_buffer, 0x18);
};

GT_STRUCT(Object_08B47B7C, 0x1a) {
    GT_STRUCT_BEGIN(Object_08B47B7C, 0x1a)
    GT_MEMBER(u16, payload_size, 0x0);
    GT_MEMBER(u8[1], payload_buffer, 0x18);
};

GT_STRUCT(Object_08B47BC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B47BC0_1, 0x4)
    GT_MEMBER(u32, size, 0x0);
};

GT_STRUCT(Object_08B47C50, 0x48) {
    GT_STRUCT_BEGIN(Object_08B47C50, 0x48)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B1F928, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, callback, 0x20);
    GT_MEMBER(u32, callback_arg, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_08B1F928, f2C, 0x2c);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08B47CBC, 0xc) {
    GT_STRUCT_BEGIN(Object_08B47CBC, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B47CC8, 0x20) {
    GT_STRUCT_BEGIN(Object_08B47CC8, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B47CD4, 0x28) {
    GT_STRUCT_BEGIN(Object_08B47CD4, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B47DCC, 0x48) {
    GT_STRUCT_BEGIN(Object_08B47DCC, 0x48)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08B47DD8, 0x34) {
    GT_STRUCT_BEGIN(Object_08B47DD8, 0x34)
    GT_MEMBER(Ptr<Object_08B47DD8_node>, head, 0x30);
};

GT_STRUCT(Object_08B47DD8_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B47DD8_node, 0xc)
    GT_MEMBER(Ptr<Object_08B47DD8_result>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B47DD8_node>, next, 0x8);
};

GT_STRUCT(Object_08B47DD8_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08B47DD8_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B47E20, 0x4) {
    GT_STRUCT_BEGIN(Object_08B47E20, 0x4)
    GT_MEMBER(Ptr<Object_08B47E20_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08B47E20_vtable, 0x80) {
    GT_STRUCT_BEGIN(Object_08B47E20_vtable, 0x80)
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08B47E34, 0x14) {
    GT_STRUCT_BEGIN(Object_08B47E34, 0x14)
    GT_MEMBER(Ptr<Object_08B47E34_owner>, owner, 0x10);
};

GT_STRUCT(Object_08B47E34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B47E34_1, 0x4)
    GT_MEMBER(Ptr<Object_08B47E34_table>, f0, 0x0);
};

GT_STRUCT(Object_08B47E34_owner, 0x18) {
    GT_STRUCT_BEGIN(Object_08B47E34_owner, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B47E34_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08B47E34_result, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B47E34_table, 0xa0) {
    GT_STRUCT_BEGIN(Object_08B47E34_table, 0xa0)
    GT_MEMBER(u32, method, 0x9c);
};

GT_STRUCT(Object_08B47E90, 0x48) {
    GT_STRUCT_BEGIN(Object_08B47E90, 0x48)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08B47E9C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B47E9C, 0x4)
    GT_MEMBER(Ptr<Object_08B47E9C_0>, f0, 0x0);
};

GT_STRUCT(Object_08B47E9C_0, 0xac) {
    GT_STRUCT_BEGIN(Object_08B47E9C_0, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08B47F3C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B47F3C, 0xc)
    GT_MEMBER(u32, function, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B47FD8, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B47FD8, 0x2c)
    GT_MEMBER(Object_08B1F928, list_node, 0xc);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B48078, 0x14) {
    GT_STRUCT_BEGIN(Object_08B48078, 0x14)
    GT_MEMBER(Ptr<Object_08B48078_node>, head, 0x10);
};

GT_STRUCT(Object_08B48078_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B48078_node, 0xc)
    GT_MEMBER(Ptr<Object_08B48078_result>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B48078_node>, next, 0x8);
};

GT_STRUCT(Object_08B48078_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48078_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B480C0, 0x34) {
    GT_STRUCT_BEGIN(Object_08B480C0, 0x34)
    GT_MEMBER(Ptr<Object_08B480C0_node>, head, 0x30);
};

GT_STRUCT(Object_08B480C0_entry, 0x34) {
    GT_STRUCT_BEGIN(Object_08B480C0_entry, 0x34)
    GT_MEMBER(u32, id, 0x0);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B480C0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B480C0_node, 0xc)
    GT_MEMBER(Ptr<Object_08B480C0_entry>, entry, 0x0);
    GT_MEMBER(Ptr<Object_08B480C0_node>, next, 0x8);
};

GT_STRUCT(Object_08B48258, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48258, 0x4)
    GT_MEMBER(Ptr<Object_08B48258_table>, f0, 0x0);
};

GT_STRUCT(Object_08B48258_table, 0xb4) {
    GT_STRUCT_BEGIN(Object_08B48258_table, 0xb4)
    GT_MEMBER(u32, method, 0xb0);
};

GT_STRUCT(Object_08B48308, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B48308, 0x3c)
    GT_MEMBER(u32, handle, 0x38);
};

GT_STRUCT(Object_08B48398, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B48398, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B48398_result, 0x30) {
    GT_STRUCT_BEGIN(Object_08B48398_result, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B3F7CC, f4, 0x4);
    GT_MEMBER(Object_08B3F7CC, f1A, 0x1a);
};

GT_STRUCT(Object_08B4845C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B4845C, 0x2c)
    GT_MEMBER(Ptr<Object_08B4845C_table>, f0, 0x0);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B4845C_1, 0x44) {
    GT_STRUCT_BEGIN(Object_08B4845C_1, 0x44)
    GT_MEMBER(u32, index, 0x0);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08B4845C_table, 0xa8) {
    GT_STRUCT_BEGIN(Object_08B4845C_table, 0xa8)
    GT_MEMBER(u32, handler, 0xa4);
};

GT_STRUCT(Object_08B484CC_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08B484CC_list, 0x8)
    GT_MEMBER(Ptr<Object_08B484CC_next>, f4, 0x4);
};

GT_STRUCT(Object_08B484CC, 0x34) {
    GT_STRUCT_BEGIN(Object_08B484CC, 0x34)
    GT_MEMBER(Ptr<Object_08B484CC_0>, method_table, 0x0);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_08B484CC_list, list, 0x2c);
};

GT_STRUCT(Object_08B484CC_0, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B484CC_0, 0xb0)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_08B484CC_item, 0x44) {
    GT_STRUCT_BEGIN(Object_08B484CC_item, 0x44)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, extra, 0x40);
};

GT_STRUCT(Object_08B484CC_next, 0xc) {
    GT_STRUCT_BEGIN(Object_08B484CC_next, 0xc)
    GT_MEMBER(Ptr<Object_08B484CC_item>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B484CC_next>, next, 0x8);
};

GT_STRUCT(Object_08B487A0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B487A0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B4880C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B4880C_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08B48840_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48840_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08B48848, 0xc) {
    GT_STRUCT_BEGIN(Object_08B48848, 0xc)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, entries, 0x8);
};

GT_STRUCT(Object_08B48848_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B48848_entry, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B4891C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4891C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B48944, 0x10) {
    GT_STRUCT_BEGIN(Object_08B48944, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(s32, count, 0x4);
    GT_MEMBER(Ptr<Object_08B4891C>, f8, 0x8);
};

GT_STRUCT(Object_08B489D0, 0x20) {
    GT_STRUCT_BEGIN(Object_08B489D0, 0x20)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, old_base, 0x4);
    GT_MEMBER(u32, count, 0xc);
    GT_MEMBER(Object_08B48944[1], records, 0x10);
};

GT_STRUCT(Object_08B48BFC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48BFC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B48C30, 0x10) {
    GT_STRUCT_BEGIN(Object_08B48C30, 0x10)
    GT_MEMBER(u32, state, 0xc);
};

GT_STRUCT(Object_08B48CB8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B48CB8, 0xc)
    GT_MEMBER(u32, torque_unit, 0x8);
};

GT_STRUCT(Object_08B48D68, 0x14) {
    GT_STRUCT_BEGIN(Object_08B48D68, 0x14)
    GT_MEMBER(u32, fuel_unit_code, 0x10);
};

GT_STRUCT(Object_08B48DCC, 0x18) {
    GT_STRUCT_BEGIN(Object_08B48DCC, 0x18)
    GT_MEMBER(u32, temperature_unit, 0x14);
};

GT_STRUCT(Object_08B48E10, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48E10, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B48E44, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48E44, 0x4)
    GT_MEMBER(u32, state, 0x0);
};

GT_STRUCT(Object_08B48E78, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48E78, 0x4)
    GT_MEMBER(u32, state, 0x0);
};

GT_STRUCT(Object_08B48EAC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B48EAC, 0x4)
    GT_MEMBER(u32, unit_mode, 0x0);
};

GT_STRUCT(Object_08B48FA0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B48FA0, 0x14)
    GT_MEMBER(u32, mode, 0x10);
};

GT_STRUCT(Object_08B49150, 0x4) {
    GT_STRUCT_BEGIN(Object_08B49150, 0x4)
    GT_MEMBER(u32, mode, 0x0);
};

GT_STRUCT(Object_08B4956C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4956C_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B4956C_triple, 0xc) {
    GT_STRUCT_BEGIN(Object_08B4956C_triple, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B495C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B495C8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B495D8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B495D8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B49814, 0x4) {
    GT_STRUCT_BEGIN(Object_08B49814, 0x4)
    GT_MEMBER(u32, language_index, 0x0);
};

GT_STRUCT(Object_08B49858, 0x4) {
    GT_STRUCT_BEGIN(Object_08B49858, 0x4)
    GT_MEMBER(u32, language_index, 0x0);
};

GT_STRUCT(Object_08B4A528, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4A528, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4A544, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4A544, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4A57C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4A57C, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4A7A4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4A7A4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B4AB04_row_address, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B4AB04_row_address, 0x1c)
    GT_MEMBER(float, x_coefficient, 0x0);
    GT_MEMBER(float, y_coefficient, 0xc);
    GT_MEMBER(float, z_coefficient, 0x18);
};

GT_STRUCT(Object_08B4AB98_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B4AB98_2, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08B4ABCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4ABCC, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4ABCC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4ABCC_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AC54, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AC54, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AC54_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AC54_2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AC78, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AC78, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AC78_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AC78_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B4AC78_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AC78_2, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B4AC9C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AC9C_2, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AD10, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AD10, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AD10_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AD10_2, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AE1C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AE1C, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AE1C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AE1C_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4AE1C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4AE1C_2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4B074_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4B074_1, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, m10, 0xc);
    GT_MEMBER(float, m11, 0x10);
    GT_MEMBER(float, m12, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, m22, 0x20);
};

GT_STRUCT(Object_08B4B1D0_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4B1D0_1, 0x40)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, m03, 0xc);
    GT_MEMBER(float, m10, 0x10);
    GT_MEMBER(float, m11, 0x14);
    GT_MEMBER(float, m12, 0x18);
    GT_MEMBER(u32, m13, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, m21, 0x24);
    GT_MEMBER(float, m22, 0x28);
    GT_MEMBER(u32, m23, 0x2c);
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
    GT_MEMBER(float, m33, 0x3c);
};

GT_STRUCT(Object_08B4B28C_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4B28C_1, 0x40)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, translation_x, 0xc);
    GT_MEMBER(float, m10, 0x10);
    GT_MEMBER(float, m11, 0x14);
    GT_MEMBER(float, m12, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, m21, 0x24);
    GT_MEMBER(float, m22, 0x28);
    GT_MEMBER(float, translation_z, 0x2c);
    GT_MEMBER(u32, m30, 0x30);
    GT_MEMBER(u32, m31, 0x34);
    GT_MEMBER(u32, m32, 0x38);
    GT_MEMBER(float, m33, 0x3c);
};

GT_STRUCT(Object_08B4B348_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08B4B348_1, 0x30)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, m11, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, m22, 0x20);
    GT_MEMBER(float, translation_x, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, translation_z, 0x2c);
};

GT_STRUCT(Object_08B4B3F4_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08B4B3F4_1, 0x30)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, translation_x, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, m11, 0x14);
    GT_MEMBER(float, m12, 0x18);
    GT_MEMBER(float, translation_y, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, m21, 0x24);
    GT_MEMBER(float, m22, 0x28);
    GT_MEMBER(float, translation_z, 0x2c);
};

GT_STRUCT(Object_08B4BAB0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4BAB0_1, 0x10)
    GT_MEMBER(Vector4, position, 0x0);
};

GT_STRUCT(Object_08B4CE6C, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4CE6C, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, matrix_element_2, 0x8);
    GT_MEMBER(float, matrix_element_3, 0xc);
    GT_MEMBER(float, matrix_element_4, 0x10);
    GT_MEMBER(float, matrix_element_5, 0x14);
    GT_MEMBER(float, matrix_element_6, 0x18);
    GT_MEMBER(float, matrix_element_7, 0x1c);
    GT_MEMBER(float, matrix_element_8, 0x20);
};

GT_STRUCT(Object_08B4CE6C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4CE6C_1, 0x24)
    GT_MEMBER(float, matrix_element_0, 0x0);
    GT_MEMBER(float, matrix_element_1, 0x4);
    GT_MEMBER(float, matrix_element_2, 0x8);
    GT_MEMBER(float, matrix_element_3, 0xc);
    GT_MEMBER(float, matrix_element_4, 0x10);
    GT_MEMBER(float, matrix_element_5, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, matrix_element_7, 0x1c);
    GT_MEMBER(float, matrix_element_8, 0x20);
};

GT_STRUCT(Object_08B4CF50, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4CF50, 0x10)
    GT_MEMBER(u32, x_component, 0x0);
    GT_MEMBER(u32, y_component, 0x4);
    GT_MEMBER(u32, z_component, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B4CF50_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4CF50_1, 0x10)
    GT_MEMBER(u32, x_component, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, z_component, 0x8);
    GT_MEMBER(u32, w_component, 0xc);
};

GT_STRUCT(Object_08B4CF80, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4CF80, 0x24)
    GT_MEMBER(u32, matrix_element_0, 0x0);
    GT_MEMBER(u32, matrix_element_1, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, matrix_element_3, 0xc);
    GT_MEMBER(u32, matrix_element_4, 0x10);
    GT_MEMBER(u32, matrix_element_5, 0x14);
    GT_MEMBER(u32, matrix_element_6, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, matrix_element_8, 0x20);
};

GT_STRUCT(Object_08B4CF80_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4CF80_1, 0x24)
    GT_MEMBER(u32, matrix_element_0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, matrix_element_2, 0x8);
    GT_MEMBER(u32, matrix_element_3, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, matrix_element_5, 0x14);
    GT_MEMBER(u32, matrix_element_6, 0x18);
    GT_MEMBER(u32, matrix_element_7, 0x1c);
    GT_MEMBER(u32, matrix_element_8, 0x20);
};

GT_STRUCT(Object_08B4D05C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4D05C, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, z, 0x4);
    GT_MEMBER(u32, y, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08B4D080, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4D080, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, matrix_element_1, 0x4);
    GT_MEMBER(u32, matrix_element_2, 0x8);
    GT_MEMBER(u32, matrix_element_3, 0xc);
};

GT_STRUCT(Object_08B4D0C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08B4D0C8, 0xc)
    GT_MEMBER(float, lower_value, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08B4D11C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4D11C, 0x8)
    GT_MEMBER(float, addend, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B4D18C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4D18C, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B4D204, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4D204, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B4D400, 0x20) {
    GT_STRUCT_BEGIN(Object_08B4D400, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, matrix_element_2, 0x8);
    GT_MEMBER(u32, matrix_element_3, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, matrix_element_6, 0x18);
    GT_MEMBER(u32, matrix_element_7, 0x1c);
};

GT_STRUCT(Object_08B4D994, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4D994, 0x40)
    GT_MEMBER(float, x0, 0x0);
    GT_MEMBER(float, y0, 0x4);
    GT_MEMBER(float, z0, 0x8);
    GT_MEMBER(float, w0, 0xc);
    GT_MEMBER(float, x1, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, z1, 0x18);
    GT_MEMBER(float, w1, 0x1c);
    GT_MEMBER(float, x2, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, w2, 0x2c);
    GT_MEMBER(float, x3, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, z3, 0x38);
    GT_MEMBER(float, w3, 0x3c);
};

GT_STRUCT(Object_08B4D994_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4D994_1, 0x40)
    GT_MEMBER(float, x0, 0x0);
    GT_MEMBER(float, y0, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, w0, 0xc);
    GT_MEMBER(float, x1, 0x10);
    GT_MEMBER(float, y1, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, w1, 0x1c);
    GT_MEMBER(float, x2, 0x20);
    GT_MEMBER(float, y2, 0x24);
    GT_MEMBER(float, z2, 0x28);
    GT_MEMBER(float, w2, 0x2c);
    GT_MEMBER(float, x3, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, w3, 0x3c);
};

GT_STRUCT(Object_08B4D994_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B4D994_2, 0x2c)
    GT_MEMBER(float, x0, 0x0);
    GT_MEMBER(float, y0, 0x4);
    GT_MEMBER(float, z0, 0x8);
    GT_MEMBER(float, x1, 0x10);
    GT_MEMBER(float, y1, 0x14);
    GT_MEMBER(float, z1, 0x18);
    GT_MEMBER(float, x2, 0x20);
    GT_MEMBER(float, y2, 0x24);
    GT_MEMBER(float, z2, 0x28);
};

GT_STRUCT(Object_08B4DBC4, 0x88) {
    GT_STRUCT_BEGIN(Object_08B4DBC4, 0x88)
    GT_MEMBER(float, pending_rotation, 0x84);
};

GT_STRUCT(Object_08B4DDD4, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4DDD4, 0x40)
    GT_MEMBER(float, translation_0, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, translation_2, 0x38);
    GT_MEMBER(float, translation_3, 0x3c);
};

GT_STRUCT(Object_08B4DDD4_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B4DDD4_1, 0x3c)
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, translation_y, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
};

GT_STRUCT(Object_08B4DE94, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4DE94, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, trace_b, 0x14);
    GT_MEMBER(float, trace_c, 0x28);
    GT_MEMBER(float, trace_d, 0x3c);
};

GT_STRUCT(Object_08B4DFF4, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B4DFF4, 0x3c)
    GT_MEMBER(float, row0_x, 0x0);
    GT_MEMBER(float, row0_y, 0x4);
    GT_MEMBER(float, row0_z, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, row1_y, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, row2_x, 0x20);
    GT_MEMBER(float, row2_y, 0x24);
    GT_MEMBER(float, row2_z, 0x28);
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, translation_y, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
};

GT_STRUCT(Object_08B4E10C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4E10C, 0x10)
    GT_MEMBER(Vector4[1], rows, 0x0);
};

GT_STRUCT(Object_08B4E1E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B4E1E8, 0x4)
    GT_MEMBER(float[1], f0, 0x0);
};

GT_STRUCT(Object_08B4E6BC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4E6BC_1, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_08B4E6BC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B4E6BC_2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08B4E780, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4E780, 0x40)
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
    GT_MEMBER(float, w, 0x3c);
};

GT_STRUCT(Object_08B4E780_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08B4E780_1, 0x30)
    GT_MEMBER(float, m0, 0x0);
    GT_MEMBER(float, m1, 0x4);
    GT_MEMBER(float, m2, 0x8);
    GT_MEMBER(float, m3, 0xc);
    GT_MEMBER(float, m4, 0x10);
    GT_MEMBER(float, m5, 0x14);
    GT_MEMBER(float, m6, 0x18);
    GT_MEMBER(float, m7, 0x1c);
    GT_MEMBER(float, m8, 0x20);
    GT_MEMBER(float, m9, 0x24);
    GT_MEMBER(float, m10, 0x28);
    GT_MEMBER(float, m11, 0x2c);
};

GT_STRUCT(Object_08B4E780_2, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B4E780_2, 0x3c)
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
};

GT_STRUCT(Object_08B4E878, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4E878, 0x40)
    GT_MEMBER(float, translation_x, 0x30);
    GT_MEMBER(float, translation_y, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_08B4E878_2, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B4E878_2, 0x3c)
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, translation_y, 0x34);
    GT_MEMBER(float, translation_z, 0x38);
};

GT_STRUCT(Object_08B4EAD4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4EAD4, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08B4EBEC, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4EBEC, 0x10)
    GT_MEMBER(u32, upper_left, 0x0);
    GT_MEMBER(u32, upper_right, 0x4);
    GT_MEMBER(u32, lower_left, 0x8);
    GT_MEMBER(u32, lower_right, 0xc);
};

GT_STRUCT(Object_08B4ED2C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4ED2C_1, 0x10)
    GT_MEMBER(u32, upper_left, 0x0);
    GT_MEMBER(u32, upper_right, 0x4);
    GT_MEMBER(u32, lower_left, 0x8);
    GT_MEMBER(u32, lower_right, 0xc);
};

GT_STRUCT(Object_08B4EDA4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4EDA4, 0x10)
    GT_MEMBER(u32, upper_left, 0x0);
    GT_MEMBER(u32, upper_right, 0x4);
    GT_MEMBER(u32, lower_left, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B4EF04_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4EF04_1, 0x10)
    GT_MEMBER(u32, upper_left, 0x0);
    GT_MEMBER(u32, upper_right, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, lower_right, 0xc);
};

GT_STRUCT(Object_08B4EF04_below, 0x4) {
    GT_STRUCT_BEGIN(Object_08B4EF04_below, 0x4)
    GT_MEMBER(u32, lower_left, 0x0);
};

GT_STRUCT(Object_08B4EF04_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08B4EF04_cell, 0x4)
    GT_MEMBER(u32, upper_left, 0x0);
};

GT_STRUCT(Object_08B4F548_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4F548_1, 0x24)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, m10, 0xc);
    GT_MEMBER(float, m11, 0x10);
    GT_MEMBER(float, m12, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, m22, 0x20);
};

GT_STRUCT(Object_08B4F798, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4F798, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B4F798_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4F798_1, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B4F8C4_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B4F8C4_1, 0x2c)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, m21, 0x24);
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08B4F984, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4F984, 0x10)
    GT_MEMBER(u32, axis_x, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08B4F984_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B4F984_1, 0xc)
    GT_MEMBER(float, axis_x, 0x0);
    GT_MEMBER(float, axis_y, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08B4FA78, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4FA78, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08B4FC34, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4FC34, 0x10)
    GT_MEMBER(Vector4, quaternion, 0x0);
};

}  // namespace gt::game
