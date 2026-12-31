// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A3013C_record, 0x94) {
    GT_STRUCT_BEGIN(Object_08A3013C_record, 0x94)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, boolean_value, 0x90);
};

GT_STRUCT(Object_08A3013C_text, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3013C_text, 0x4)
    GT_MEMBER(u32, character_count, 0x0);
};

GT_STRUCT(Object_08A30418_jobs, 0x12ac) {
    GT_STRUCT_BEGIN(Object_08A30418_jobs, 0x12ac)
    GT_MEMBER(u32, my_index, 0x12a8);
};

GT_STRUCT(Object_08A30468_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A30468_3, 0x4)
    GT_MEMBER(u32, shared_object, 0x0);
};

GT_STRUCT(Object_08A30594_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A30594_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A30870_jobs, 0x6) {
    GT_STRUCT_BEGIN(Object_08A30870_jobs, 0x6)
    GT_MEMBER(u8, is_host, 0x5);
};

GT_STRUCT(Object_08A308C0_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08A308C0_record, 0x10)
    GT_MEMBER(u32, stopped, 0xc);
};

GT_STRUCT(Object_08A30918_record, 0x7) {
    GT_STRUCT_BEGIN(Object_08A30918_record, 0x7)
    GT_MEMBER(u8, is_open, 0x6);
};

GT_STRUCT(Object_08A30F24_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08A30F24_record, 0x18)
    GT_MEMBER(Ptr<Object_08A30F24_record_14>, proxy, 0x14);
};

GT_STRUCT(Object_08A30F24_record_14, 0x0) {
    GT_STRUCT_BEGIN(Object_08A30F24_record_14, 0x0)
};

GT_STRUCT(Object_08A31244_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A31244_2, 0x4)
    GT_MEMBER(u32, mac_address, 0x0);
};

GT_STRUCT(Object_08A31690_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A31690_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A31DC4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A31DC4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A322A8, 0x410) {
    GT_STRUCT_BEGIN(Object_08A322A8, 0x410)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, used_length, 0x4);
    GT_MEMBER(u8[1023], text, 0x8);
    GT_MEMBER(u8, null_terminator, 0x407);
    GT_MEMBER(u32, f40C, 0x40c);
};

GT_STRUCT(Object_08A32F9C_end_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A32F9C_end_slot, 0x4)
    GT_MEMBER(Ptr<u32>, end, 0x0);
};

GT_STRUCT(Object_08A3233C, 0x410) {
    GT_STRUCT_BEGIN(Object_08A3233C, 0x410)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Object_08A32F9C_end_slot, end_slot, 0x40c);
};

GT_STRUCT(Object_08A32350, 0x430) {
    GT_STRUCT_BEGIN(Object_08A32350, 0x430)
    GT_MEMBER(Ptr<Object_08B51508>, f42C, 0x42c);
};

GT_STRUCT(Object_08A32460_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A32460_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A32678_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A32678_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A327A4_object, 0x24) {
    GT_STRUCT_BEGIN(Object_08A327A4_object, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A32824_owned, 0x4) {
    GT_STRUCT_BEGIN(Object_08A32824_owned, 0x4)
    GT_MEMBER(Ptr<Object_08A328D4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A328D4_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08A328D4_vtable, 0x8)
    GT_MEMBER(u32, destroy_method, 0x4);
};

GT_STRUCT(Object_08A32974_array, 0x8) {
    GT_STRUCT_BEGIN(Object_08A32974_array, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A32A14, 0x414) {
    GT_STRUCT_BEGIN(Object_08A32A14, 0x414)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08C1ABE0, member, 0x408);
};

GT_STRUCT(Object_08A32B74, 0x430) {
    GT_STRUCT_BEGIN(Object_08A32B74, 0x430)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, dom_node, 0x14);
    GT_MEMBER(u32, f42C, 0x42c);
};

GT_STRUCT(Object_08A32BC8, 0x414) {
    GT_STRUCT_BEGIN(Object_08A32BC8, 0x414)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08C1ABE0, member, 0x408);
};

GT_STRUCT(Object_08A32D14_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08A32D14_list, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A32D14, 0x410) {
    GT_STRUCT_BEGIN(Object_08A32D14, 0x410)
    GT_MEMBER(Object_08A32D14_list, name_value_list, 0x408);
};

GT_STRUCT(Object_08A32D14_done, 0xc) {
    GT_STRUCT_BEGIN(Object_08A32D14_done, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A32D14_entry, 0x54) {
    GT_STRUCT_BEGIN(Object_08A32D14_entry, 0x54)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A32D14_holder_release, 0x4) {
    GT_STRUCT_BEGIN(Object_08A32D14_holder_release, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A32D14_owner, 0x410) {
    GT_STRUCT_BEGIN(Object_08A32D14_owner, 0x410)
    GT_MEMBER(u32, holder_vector, 0x40c);
};

GT_STRUCT(Object_08A32D14_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08A32D14_vector, 0xc)
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A32F9C_element, 0x54) {
    GT_STRUCT_BEGIN(Object_08A32F9C_element, 0x54)
    GT_MEMBER(u32, text, 0x44);
};

GT_STRUCT(Object_08A330E0_tail, 0x8) {
    GT_STRUCT_BEGIN(Object_08A330E0_tail, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08A33148, 0x20) {
    GT_STRUCT_BEGIN(Object_08A33148, 0x20)
    GT_MEMBER(u8, day, 0x17);
    GT_MEMBER(u8, hour, 0x18);
    GT_MEMBER(u8, minute, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u32, millisecond, 0x1c);
};

GT_STRUCT(Object_08A331D4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A331D4, 0x1c)
    GT_MEMBER(Object_08B1B40C, date_time, 0x14);
};

GT_STRUCT(Object_08A33228, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A33228, 0x1c)
    GT_MEMBER(Object_08B1B40C, time, 0x14);
};

GT_STRUCT(Object_08A33228_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08A33228_given, 0x0)
};

GT_STRUCT(Object_08A332D0_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08A332D0_given, 0x0)
};

GT_STRUCT(Object_08A33330, 0x20) {
    GT_STRUCT_BEGIN(Object_08A33330, 0x20)
    GT_MEMBER(u16, year, 0x14);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, hour, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u32, millisecond, 0x1c);
};

GT_STRUCT(Object_08A33410, 0x20) {
    GT_STRUCT_BEGIN(Object_08A33410, 0x20)
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, day, 0x17);
    GT_MEMBER(u8, hour, 0x18);
    GT_MEMBER(u8, minute, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u32, millisecond, 0x1c);
};

GT_STRUCT(Object_08A33430, 0x20) {
    GT_STRUCT_BEGIN(Object_08A33430, 0x20)
    GT_MEMBER(s16, year, 0x14);
    GT_MEMBER(u8, month, 0x16);
    GT_MEMBER(u8, day, 0x17);
    GT_MEMBER(u8, hour, 0x18);
    GT_MEMBER(u8, minute, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u32, millisecond, 0x1c);
};

GT_STRUCT(Object_08A33430_7, 0x4) {
    GT_STRUCT_BEGIN(Object_08A33430_7, 0x4)
    GT_MEMBER(u32, millisecond, 0x0);
};

GT_STRUCT(Object_08A3346C_high, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3346C_high, 0x4)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08A33558_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A33558_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A33644_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A33644_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A33644_made, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A33644_made, 0x1c)
    GT_MEMBER(u32, seconds_low, 0x14);
    GT_MEMBER(u32, seconds_high, 0x18);
};

GT_STRUCT(Object_08A3397C_holder, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3397C_holder, 0x1c)
    GT_MEMBER(Object_08B1B40C, time, 0x14);
};

GT_STRUCT(Object_08A3397C_target, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3397C_target, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A33AA8_holder, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A33AA8_holder, 0x1c)
    GT_MEMBER(Object_08B1B40C, f14, 0x14);
};

GT_STRUCT(Object_08A33AA8_target, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A33AA8_target, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, seconds_high, 0x18);
};

GT_STRUCT(Object_08A33BD4_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A33BD4_object, 0x1c)
    GT_MEMBER(Object_08B1B40C, time, 0x14);
};

GT_STRUCT(Object_08A33C70_holder, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A33C70_holder, 0x1c)
    GT_MEMBER(u32, seconds_low, 0x14);
    GT_MEMBER(u32, seconds_high, 0x18);
};

GT_STRUCT(Object_08A340CC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A340CC, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A340D4, 0x24) {
    GT_STRUCT_BEGIN(Object_08A340D4, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A340DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08A340DC, 0x4)
    GT_MEMBER(Ptr<Object_08A340DC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A340DC_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_08A340DC_table, 0xd0)
    GT_MEMBER(u32, method, 0xcc);
};

GT_STRUCT(Object_08A3412C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3412C, 0x18)
    GT_MEMBER(Ptr<u32>, thread, 0x14);
};

GT_STRUCT(Object_08A341A4, 0x24) {
    GT_STRUCT_BEGIN(Object_08A341A4, 0x24)
    GT_MEMBER(Ptr<Object_08B1BA0C>, previous_thread, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, size, 0x1c);
    GT_MEMBER(u32, extra, 0x20);
};

GT_STRUCT(Object_08A34244, 0x0) {
    GT_STRUCT_BEGIN(Object_08A34244, 0x0)
};

GT_STRUCT(Object_08A34244_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A34244_1, 0x4)
    GT_MEMBER(u32, member, 0x0);
};

GT_STRUCT(Object_08A34280, 0x24) {
    GT_STRUCT_BEGIN(Object_08A34280, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A34318_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A34318_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3471C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3471C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A347FC_owner, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A347FC_owner, 0x1c)
    GT_MEMBER(u32, thread, 0x18);
};

GT_STRUCT(Object_08A348C0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A348C0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A348C0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A348C0_handle, 0x20) {
    GT_STRUCT_BEGIN(Object_08A348C0_handle, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A348C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A348C0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A348C0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A348C0_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A348C0_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A349BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A349BC_3, 0x4)
    GT_MEMBER(Ptr<Object_08A349BC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A349BC_handle, 0x24) {
    GT_STRUCT_BEGIN(Object_08A349BC_handle, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A349BC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A349BC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A349BC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A349BC_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A349BC_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A34DA8, 0x28) {
    GT_STRUCT_BEGIN(Object_08A34DA8, 0x28)
    GT_MEMBER(float, next_value, 0x24);
};

GT_STRUCT(Object_08A34F08, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A34F08, 0x1c)
    GT_MEMBER(Ptr<Object_08A3A788>, f18, 0x18);
};

GT_STRUCT(Object_08A34F44, 0x20) {
    GT_STRUCT_BEGIN(Object_08A34F44, 0x20)
    GT_MEMBER(Ptr<Object_08A3A348>, f1C, 0x1c);
};

GT_STRUCT(Object_08A34FB8, 0x20) {
    GT_STRUCT_BEGIN(Object_08A34FB8, 0x20)
    GT_MEMBER(Ptr<Object_08A3A3E4>, f1C, 0x1c);
};

GT_STRUCT(Object_08A35040, 0x20) {
    GT_STRUCT_BEGIN(Object_08A35040, 0x20)
    GT_MEMBER(Ptr<mMusic>, music, 0x1c);
};

GT_STRUCT(Object_08A351B4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A351B4, 0x1c)
    GT_MEMBER(Ptr<mMusic>, f18, 0x18);
};

GT_STRUCT(Object_08A3523C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3523C, 0x1c)
    GT_MEMBER(Ptr<mMusic>, music, 0x18);
};

GT_STRUCT(Object_08A3523C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3523C_4, 0x4)
    GT_MEMBER(Ptr<Object_08A368A4_second_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A3533C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3533C, 0x1c)
    GT_MEMBER(Ptr<mMusic>, music, 0x18);
};

GT_STRUCT(Object_08A353E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A353E0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A356E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A356E0_3, 0x4)
    GT_MEMBER(u32, provider, 0x0);
};

GT_STRUCT(Object_08A35978_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A35978_object, 0x18)
    GT_MEMBER(u32, midi, 0x14);
};

GT_STRUCT(Object_08A359DC_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A359DC_object, 0x1c)
    GT_MEMBER(u32, stream, 0x18);
};

GT_STRUCT(Object_08A35A40_object, 0x20) {
    GT_STRUCT_BEGIN(Object_08A35A40_object, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A35AA4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A35AA4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A35AA4_held>, f0, 0x0);
};

GT_STRUCT(Object_08A35AA4_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A35AA4_held, 0x4)
    GT_MEMBER(Ptr<Object_08A35AA4_held_0>, f0, 0x0);
};

GT_STRUCT(Object_08A35AA4_held_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A35AA4_held_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A35AA4_target, 0x28) {
    GT_STRUCT_BEGIN(Object_08A35AA4_target, 0x28)
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08A35AA4_target_v2, 0x28) {
    GT_STRUCT_BEGIN(Object_08A35AA4_target_v2, 0x28)
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08A35EEC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A35EEC_3, 0x4)
    GT_MEMBER(Ptr<Object_08A35EEC_item>, item, 0x0);
};

GT_STRUCT(Object_08A35EEC_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A35EEC_item, 0x4)
    GT_MEMBER(Ptr<Object_08A35EEC_item_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A35EEC_item_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A35EEC_item_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A35EEC_list, 0x28) {
    GT_STRUCT_BEGIN(Object_08A35EEC_list, 0x28)
    GT_MEMBER(Object_08B8A03C, vector, 0x14);
};

GT_STRUCT(Object_08A36104_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A36104_3, 0x8)
    GT_MEMBER(Ptr<Object_08A36104_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A36104_second>, f4, 0x4);
};

GT_STRUCT(Object_08A36104_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08A36104_first, 0x4)
    GT_MEMBER(Ptr<Object_08A36104_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A36104_first_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A36104_first_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A36104_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08A36104_second, 0x4)
    GT_MEMBER(Ptr<Object_08A36104_second_0>, f0, 0x0);
};

GT_STRUCT(Object_08A36104_second_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A36104_second_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A36240_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A36240_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A3650C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3650C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A3650C_entry>, f0, 0x0);
};

GT_STRUCT(Object_08A3650C_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3650C_entry, 0x4)
    GT_MEMBER(Ptr<Object_08A3650C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A3650C_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3650C_vtable, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A3676C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3676C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A368A4_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08A368A4_3, 0x14)
    GT_MEMBER(Ptr<Object_08A3523C_4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A3523C_4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A368A4_s0>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08A368A4_s0>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A368A4_s0>, f10, 0x10);
};

GT_STRUCT(Object_08A368A4_s0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A368A4_s0, 0x4)
    GT_MEMBER(Ptr<Object_08A368A4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A368A4_second_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08A368A4_second_vtable, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08A368A4_vtable, 0x58) {
    GT_STRUCT_BEGIN(Object_08A368A4_vtable, 0x58)
    GT_MEMBER(u32, byte_method, 0x30);
    GT_MEMBER(u32, value_method, 0x3c);
    GT_MEMBER(u32, scale_method, 0x54);
};

GT_STRUCT(Object_08A36DE0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A36DE0, 0x1c)
    GT_MEMBER(Object_08B487AC, owned_buffer, 0x14);
};

GT_STRUCT(Object_08A36E44, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A36E44, 0x1c)
    GT_MEMBER(Object_08B487AC, file_buffer, 0x14);
};

GT_STRUCT(Object_08A36E44_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A36E44_1, 0x4)
    GT_MEMBER(u32, string, 0x0);
};

GT_STRUCT(Object_08A36E58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A36E58_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3713C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3713C_1, 0x1c)
    GT_MEMBER(Object_08B487AC, lookup_table, 0x14);
};

GT_STRUCT(Object_08A3713C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3713C_2, 0x4)
    GT_MEMBER(u32, left_key, 0x0);
};

GT_STRUCT(Object_08A3713C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3713C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A37510_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A37510_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A37F8C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A37F8C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A38170_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08A38170_2, 0xc)
    GT_MEMBER(u32, seed, 0x8);
};

GT_STRUCT(Object_08A38304_3, 0x0) {
    GT_STRUCT_BEGIN(Object_08A38304_3, 0x0)
};

GT_STRUCT(Object_08A38418_element, 0x9dc) {
    GT_STRUCT_BEGIN(Object_08A38418_element, 0x9dc)
    GT_MEMBER(Object_08B1ED7C, f14, 0x14);
};

GT_STRUCT(Object_08A38418_element_v2, 0x9dc) {
    GT_STRUCT_BEGIN(Object_08A38418_element_v2, 0x9dc)
    GT_MEMBER(u32, f9D8, 0x9d8);
};

GT_STRUCT(Object_08A38540_self, 0x9d8) {
    GT_STRUCT_BEGIN(Object_08A38540_self, 0x9d8)
    GT_MEMBER(Object_08B1EDE8, f14, 0x14);
};

GT_STRUCT(Object_08A386E8_3, 0x0) {
    GT_STRUCT_BEGIN(Object_08A386E8_3, 0x0)
};

GT_STRUCT(Object_08A386E8_curve, 0x9d8) {
    GT_STRUCT_BEGIN(Object_08A386E8_curve, 0x9d8)
    GT_MEMBER(Object_08B1EDE8, f14, 0x14);
};

GT_STRUCT(Object_08A386E8_curve_v2, 0x9d8) {
    GT_STRUCT_BEGIN(Object_08A386E8_curve_v2, 0x9d8)
    GT_MEMBER(Object_08B1EDE8, f14, 0x14);
};

GT_STRUCT(Object_08A38B14, 0x44) {
    GT_STRUCT_BEGIN(Object_08A38B14, 0x44)
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, difference_bits, 0x20);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08A38B2C, 0x44) {
    GT_STRUCT_BEGIN(Object_08A38B2C, 0x44)
    GT_MEMBER(float, remaining_seconds, 0x40);
};

GT_STRUCT(Object_08A38BD4, 0x30) {
    GT_STRUCT_BEGIN(Object_08A38BD4, 0x30)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, value_bits, 0x2c);
};

GT_STRUCT(Object_08A38BE0, 0xd8) {
    GT_STRUCT_BEGIN(Object_08A38BE0, 0xd8)
    GT_MEMBER(float, base, 0x14);
    GT_MEMBER(float, span, 0x18);
    GT_MEMBER(float, offset, 0x1c);
    GT_MEMBER(float, top, 0x20);
    GT_MEMBER(Object_08B29034, displayed_progress, 0x24);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(float[32], f50, 0x50);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(float, fD4, 0xd4);
};

GT_STRUCT(Object_08A390E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A390E4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A392C8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A392C8_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A394CC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A394CC_3, 0x4)
    GT_MEMBER(Ptr<Object_08A394CC_node>, node, 0x0);
};

GT_STRUCT(Object_08A394CC_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08A394CC_node, 0x4)
    GT_MEMBER(Ptr<Object_08A394CC_node_0>, f0, 0x0);
};

GT_STRUCT(Object_08A394CC_node_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A394CC_node_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A394CC_object, 0x20) {
    GT_STRUCT_BEGIN(Object_08A394CC_object, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08A394CC_object_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A394CC_object_v2, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08A395B4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A395B4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A395B4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A395B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A395B4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A395B4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A395B4_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A395B4_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A395B4_target, 0x24) {
    GT_STRUCT_BEGIN(Object_08A395B4_target, 0x24)
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08A398F4, 0x23c) {
    GT_STRUCT_BEGIN(Object_08A398F4, 0x23c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08C1B4A0, f14, 0x14);
};

GT_STRUCT(Object_08A399D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A399D8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A39A44_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A39A44_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A39B70_object, 0x24) {
    GT_STRUCT_BEGIN(Object_08A39B70_object, 0x24)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A39BE0, 0x24) {
    GT_STRUCT_BEGIN(Object_08A39BE0, 0x24)
    GT_MEMBER(Object_08C1B56C, ring_buffer, 0x14);
};

GT_STRUCT(Object_08A39E64, 0x28) {
    GT_STRUCT_BEGIN(Object_08A39E64, 0x28)
    GT_MEMBER(Object_08C1B60C, string_buffer, 0x14);
};

GT_STRUCT(Object_08A3A310, 0x28) {
    GT_STRUCT_BEGIN(Object_08A3A310, 0x28)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08A3A328, 0x2d) {
    GT_STRUCT_BEGIN(Object_08A3A328, 0x2d)
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08A3A330, 0x24) {
    GT_STRUCT_BEGIN(Object_08A3A330, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A3A338, 0x25) {
    GT_STRUCT_BEGIN(Object_08A3A338, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08A3A340, 0x20) {
    GT_STRUCT_BEGIN(Object_08A3A340, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A3A348, 0x30) {
    GT_STRUCT_BEGIN(Object_08A3A348, 0x30)
    GT_MEMBER(u32, owner, 0x14);
    GT_MEMBER(u32, existing_handle, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, scale, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08A3A398, 0x30) {
    GT_STRUCT_BEGIN(Object_08A3A398, 0x30)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, handle, 0x18);
    GT_MEMBER(float, scale, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08A3A3E4, 0x30) {
    GT_STRUCT_BEGIN(Object_08A3A3E4, 0x30)
    GT_MEMBER(u32, owner, 0x14);
    GT_MEMBER(u32, handle, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, scale, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08A3A434, 0x30) {
    GT_STRUCT_BEGIN(Object_08A3A434, 0x30)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, handle, 0x18);
    GT_MEMBER(float, scale, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08A3A4A0, 0x30) {
    GT_STRUCT_BEGIN(Object_08A3A4A0, 0x30)
    GT_MEMBER(Ptr<Object_08ABCBEC>, f18, 0x18);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_08A3A788, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3A788, 0x1c)
    GT_MEMBER(Ptr<Object_08ABC8B4>, f18, 0x18);
};

GT_STRUCT(Object_08A3A7C8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3A7C8, 0x1c)
    GT_MEMBER(Ptr<Object_08ABCCA0>, f18, 0x18);
};

GT_STRUCT(Object_08A3A7E4_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08A3A7E4_1, 0x40)
    GT_MEMBER(u32, member_holder, 0x30);
};

GT_STRUCT(Object_08A3A810_1, 0x44) {
    GT_STRUCT_BEGIN(Object_08A3A810_1, 0x44)
    GT_MEMBER(u32, second_member_holder, 0x34);
};

GT_STRUCT(Object_08A3A898_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3A898_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3A924_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3A924_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3AB70_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3AB70_3, 0x4)
    GT_MEMBER(Ptr<Object_08A3AB70_object>, f0, 0x0);
};

GT_STRUCT(Object_08A3AB70_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3AB70_object, 0x4)
    GT_MEMBER(Ptr<Object_08A3AB70_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A3AB70_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A3AB70_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A3AB70_record, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A3AB70_record, 0x2c)
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08A3AC40_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3AC40_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3ACDC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3ACDC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3AD70_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3AD70_3, 0x4)
    GT_MEMBER(Ptr<Object_08A3AD70_object>, f0, 0x0);
};

GT_STRUCT(Object_08A3AD70_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3AD70_object, 0x4)
    GT_MEMBER(Ptr<Object_08A3AD70_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A3AD70_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A3AD70_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A3AF3C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3AF3C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A3AF3C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A3AF3C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3AF3C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A3AF3C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A3AF3C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A3AF3C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A3B330, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3B330, 0x1c)
    GT_MEMBER(u32, link, 0x18);
};

GT_STRUCT(Object_08A3B330_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3B330_3, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08A3B330_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3B330_4, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08A3B4B4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3B4B4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A3B4B4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A3B4B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3B4B4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A3B4B4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A3B4B4_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A3B4B4_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A3B8C4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A3B8C4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A3B8C4_3_4>, f4, 0x4);
};

GT_STRUCT(Object_08A3B8C4_3_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3B8C4_3_4, 0x4)
    GT_MEMBER(Ptr<Object_08A3B8C4_3_4_0>, f0, 0x0);
};

GT_STRUCT(Object_08A3B8C4_3_4_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A3B8C4_3_4_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A3BD88_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3BD88_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3BE8C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3BE8C_3, 0x4)
    GT_MEMBER(u32, held_value, 0x0);
};

GT_STRUCT(Object_08A3BE8C_map, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3BE8C_map, 0x4)
    GT_MEMBER(Ptr<Object_08A3BE8C_map_0>, f0, 0x0);
};

GT_STRUCT(Object_08A3BE8C_map_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08A3BE8C_map_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08A3BE8C_music, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3BE8C_music, 0x18)
    GT_MEMBER(u32, table, 0x14);
};

GT_STRUCT(Object_08A3C544_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3C544_object, 0x18)
    GT_MEMBER(Ptr<Object_08ABCA48>, source, 0x14);
};

GT_STRUCT(Object_08A3C544_vector, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3C544_vector, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A3C6B8_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3C6B8_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08A3C6B8_source>, fC, 0xc);
};

GT_STRUCT(Object_08A3C6B8_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3C6B8_source, 0x4)
    GT_MEMBER(Ptr<Object_08A3C6B8_table>, table, 0x0);
};

GT_STRUCT(Object_08A3C6B8_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A3C6B8_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A3C930_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A3C930_3, 0xc)
    GT_MEMBER(Ptr<Object_08A3C930_text>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A3C930_arg1>, arg1, 0x4);
    GT_MEMBER(Ptr<Object_08A3C930_arg2>, arg2, 0x8);
};

GT_STRUCT(Object_08A3C930_arg1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3C930_arg1, 0x4)
    GT_MEMBER(Ptr<Object_08A3C930_arg1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A3C930_arg1_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A3C930_arg1_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A3C930_arg2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3C930_arg2, 0x4)
    GT_MEMBER(Ptr<Object_08A3C930_arg2_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A3C930_arg2_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A3C930_arg2_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A3C930_text, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3C930_text, 0x4)
    GT_MEMBER(Ptr<Object_08A3C930_text_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A3C930_text_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3C930_text_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A3CB7C, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CB7C, 0x104)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x14);
};

GT_STRUCT(Object_08A3CC60_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3CC60_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3CCCC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3CCCC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3CDB8_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CDB8_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, f14, 0x14);
};

GT_STRUCT(Object_08A3CE04_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CE04_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, signal, 0x14);
};

GT_STRUCT(Object_08A3CE50_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CE50_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, flags, 0x14);
};

GT_STRUCT(Object_08A3CE9C_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CE9C_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, pending_nodes, 0x14);
};

GT_STRUCT(Object_08A3CEE8_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CEE8_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, f14, 0x14);
};

GT_STRUCT(Object_08A3CF34_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CF34_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, lock, 0x14);
};

GT_STRUCT(Object_08A3CF80_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3CF80_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, lock, 0x14);
};

GT_STRUCT(Object_08A3CFCC_object, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A3CFCC_object, 0x3c)
    GT_MEMBER(Object_08B34890, lock, 0x14);
};

GT_STRUCT(Object_08A3D018_object, 0x104) {
    GT_STRUCT_BEGIN(Object_08A3D018_object, 0x104)
    GT_MEMBER(Object_08ACD404_1, lock, 0x14);
};

GT_STRUCT(Object_08A3D494_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3D494_2, 0x4)
    GT_MEMBER(u32, ordinal, 0x0);
};

GT_STRUCT(Object_08A3D588_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3D588_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3D804_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3D804_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3D8F0_guard, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3D8F0_guard, 0x18)
    GT_MEMBER(Ptr<Object_08B0B120>, f14, 0x14);
};

GT_STRUCT(Object_08A3D940_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3D940_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3D940_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3D940_record, 0x18)
    GT_MEMBER(Ptr<Object_08B0B154>, target, 0x14);
};

GT_STRUCT(Object_08A3DA14_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3DA14_object, 0x18)
    GT_MEMBER(Ptr<Object_08A3D710>, f14, 0x14);
};

GT_STRUCT(Object_08A3DAA0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3DAA0_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A3DC54, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A3DC54, 0x3c)
    GT_MEMBER(Ptr<Object_08A3DC54_0>, f0, 0x0);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A3DC54_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A3DC54_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A3DE1C_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_3, 0x10)
    GT_MEMBER(Ptr<Object_08A3DE1C_item>, item, 0x0);
    GT_MEMBER(Ptr<Object_08A3DE1C_item_v2>, item_v2, 0x4);
    GT_MEMBER(Ptr<Object_08A3DE1C_item_v3>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08A3DE1C_item_v3>, fC, 0xc);
};

GT_STRUCT(Object_08A3DE1C_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_item, 0x4)
    GT_MEMBER(Ptr<Object_08A3DE1C_item_0>, f0, 0x0);
};

GT_STRUCT(Object_08A3DE1C_item_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_item_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A3DE1C_item_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_item_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A3DE1C_item_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A3DE1C_item_v2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_item_v2_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A3DE1C_item_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_item_v3, 0x4)
    GT_MEMBER(Ptr<Object_08A3DE1C_table>, f0, 0x0);
};

GT_STRUCT(Object_08A3DE1C_owner, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_owner, 0x18)
    GT_MEMBER(Ptr<Object_08B0B294>, key, 0x14);
};

GT_STRUCT(Object_08A3DE1C_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08A3DE1C_table, 0x40)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A3E02C_native_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3E02C_native_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A3E02C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08A3E02C_table, 0x8)
    GT_MEMBER(Ptr<Object_08A3E02C_native_table>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A3E02C_table_4>, swapped_table, 0x4);
};

GT_STRUCT(Object_08A3E02C_table_4, 0x10) {
    GT_STRUCT_BEGIN(Object_08A3E02C_table_4, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A3E250_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3E250_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3E250_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A3E250_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A3EC10_destination, 0xed) {
    GT_STRUCT_BEGIN(Object_08A3EC10_destination, 0xed)
    GT_MEMBER(u8, last_byte, 0xec);
};

GT_STRUCT(Object_08A3EC10, 0x118) {
    GT_STRUCT_BEGIN(Object_08A3EC10, 0x118)
    GT_MEMBER(u32, resource_id, 0x14);
    GT_MEMBER(Object_08A3EC10_destination, destination, 0x18);
    GT_MEMBER(u32, string, 0x108);
};

GT_STRUCT(Object_08A3ED74, 0x1a) {
    GT_STRUCT_BEGIN(Object_08A3ED74, 0x1a)
    GT_MEMBER(Object_08B21590, entry_table, 0x14);
};

GT_STRUCT(Object_08A3ED7C, 0x0) {
    GT_STRUCT_BEGIN(Object_08A3ED7C, 0x0)
};

GT_STRUCT(Object_08A3EF10_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3EF10_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3EF7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3EF7C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3F028_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F028_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A3F094_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F094_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3F140_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F140_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A3F1AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F1AC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3F258_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F258_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3F2B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F2B4_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A3F320_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F320_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3F3CC_1, 0x19) {
    GT_STRUCT_BEGIN(Object_08A3F3CC_1, 0x19)
    GT_MEMBER(Object_08B21410, f14, 0x14);
};

GT_STRUCT(Object_08A3F3CC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F3CC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3F458_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08A3F458_1, 0x0)
};

GT_STRUCT(Object_08A3F458_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F458_2, 0x4)
    GT_MEMBER(Ptr<Object_08A3F458_object>, f0, 0x0);
};

GT_STRUCT(Object_08A3F458_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A3F458_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A3FE08_to, 0xd) {
    GT_STRUCT_BEGIN(Object_08A3FE08_to, 0xd)
    GT_MEMBER(u8[8], f4, 0x4);
    GT_MEMBER(u8[1], fC, 0xc);
};

GT_STRUCT(Object_08A3FE08_clone, 0x28) {
    GT_STRUCT_BEGIN(Object_08A3FE08_clone, 0x28)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08A3FE08_to, f18, 0x18);
};

GT_STRUCT(Object_08A3FE08_from, 0xd) {
    GT_STRUCT_BEGIN(Object_08A3FE08_from, 0xd)
    GT_MEMBER(u8[8], f4, 0x4);
    GT_MEMBER(u8[1], fC, 0xc);
};

GT_STRUCT(Object_08A3FE08_source, 0x28) {
    GT_STRUCT_BEGIN(Object_08A3FE08_source, 0x28)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08A3FE08_from, f18, 0x18);
};

GT_STRUCT(mGameInputAnalog, 0x98) {
    GT_STRUCT_BEGIN(mGameInputAnalog, 0x98)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(mGameInputButton, 0x38) {
    GT_STRUCT_BEGIN(mGameInputButton, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(mGameInputData, 0x108) {
    GT_STRUCT_BEGIN(mGameInputData, 0x108)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mGpb, 0x1c) {
    GT_STRUCT_BEGIN(mGpb, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08A3E4F8_inner, inner, 0x14);
};

GT_STRUCT(mHttp3, 0x1c) {
    GT_STRUCT_BEGIN(mHttp3, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(mMusic, 0x38) {
    GT_STRUCT_BEGIN(mMusic, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_08ABC92C>, source, 0x14);
    GT_MEMBER(Ptr<Object_08ABCC1C>, playback_handle, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(float, fade_time, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u32, core_holder, 0x30);
};

GT_STRUCT(mNetworkPlatform, 0x14) {
    GT_STRUCT_BEGIN(mNetworkPlatform, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mProgress, 0xd8) {
    GT_STRUCT_BEGIN(mProgress, 0xd8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32[32], f50, 0x50);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(u32, fD4, 0xd4);
};

GT_STRUCT(mRText, 0x1c) {
    GT_STRUCT_BEGIN(mRText, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08B487AC, f14, 0x14);
};

GT_STRUCT(mRandom, 0x9dc) {
    GT_STRUCT_BEGIN(mRandom, 0x9dc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mRecorder, 0x1c) {
    GT_STRUCT_BEGIN(mRecorder, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08C1B394>, f18, 0x18);
};

GT_STRUCT(mSound, 0x28) {
    GT_STRUCT_BEGIN(mSound, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, music, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(mThread, 0x24) {
    GT_STRUCT_BEGIN(mThread, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, core_holder, 0x18);
};

GT_STRUCT(mTime, 0x20) {
    GT_STRUCT_BEGIN(mTime, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08A330E0_tail, tail, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(mXml, 0x430) {
    GT_STRUCT_BEGIN(mXml, 0x430)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, dom_node, 0x14);
    GT_MEMBER(Object_08A32974_array, array, 0x420);
    GT_MEMBER(Ptr<Object_08A32824_owned>, owned_object, 0x42c);
};

}  // namespace gt::game
