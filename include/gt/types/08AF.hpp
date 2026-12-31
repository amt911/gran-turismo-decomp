// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08AF0508_anchor, 0x40) {
    GT_STRUCT_BEGIN(Object_08AF0508_anchor, 0x40)
    GT_MEMBER(Ptr<Object_08AF0508_anchor>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AF0508_anchor>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u16, f16, 0x16);
    GT_MEMBER(Ptr<u8>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08AF0978_object, 0x28) {
    GT_STRUCT_BEGIN(Object_08AF0978_object, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08AF0B78_globals, 0x540) {
    GT_STRUCT_BEGIN(Object_08AF0B78_globals, 0x540)
    GT_MEMBER(u32, f538, 0x538);
    GT_MEMBER(u32, event_flag, 0x53c);
};

GT_STRUCT(Object_08AF0E20_found, 0x38) {
    GT_STRUCT_BEGIN(Object_08AF0E20_found, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, value_high, 0x34);
};

GT_STRUCT(Object_08AF1068, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1068, 0x8)
    GT_MEMBER(Ptr<Object_08C3EB78>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF1068_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1068_1, 0x8)
    GT_MEMBER(Ptr<Object_08AF29B8_answer>, state, 0x0);
    GT_MEMBER(u32, instance, 0x4);
};

GT_STRUCT(Object_08AF10C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF10C4, 0xc)
    GT_MEMBER(Ptr<Object_08C3E8DC>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C3E840_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08AF11A0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF11A0, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08AF12D0_result>, draw_data, 0x4);
    GT_MEMBER(u32, owner, 0x8);
};

GT_STRUCT(Object_08AF11AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF11AC, 0x8)
    GT_MEMBER(Ptr<Object_08AF11AC_result>, f4, 0x4);
};

GT_STRUCT(Object_08AF11AC_result, 0x2ac) {
    GT_STRUCT_BEGIN(Object_08AF11AC_result, 0x2ac)
    GT_MEMBER(u32, f298, 0x298);
    GT_MEMBER(u32, f29C, 0x29c);
    GT_MEMBER(u32, f2A0, 0x2a0);
    GT_MEMBER(u32, f2A4, 0x2a4);
    GT_MEMBER(u32, f2A8, 0x2a8);
};

GT_STRUCT(Object_08AF11C8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF11C8, 0x8)
    GT_MEMBER(Ptr<Object_08AF11C8_first>, f4, 0x4);
};

GT_STRUCT(Object_08AF11C8_first_18, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF11C8_first_18, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF11C8_first, 0x29c) {
    GT_STRUCT_BEGIN(Object_08AF11C8_first, 0x29c)
    GT_MEMBER(Object_08AF11C8_first_18[32], entries, 0x18);
    GT_MEMBER(u32, entry_count, 0x298);
};

GT_STRUCT(Object_08AF1248_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF1248_result, 0x4)
    GT_MEMBER(Ptr<Object_08AF1248_result_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AF1248_result_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF1248_result_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF1268, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1268, 0x8)
    GT_MEMBER(Ptr<Object_08AF1268_object>, f4, 0x4);
};

GT_STRUCT(Object_08AF1268_object, 0x2b8) {
    GT_STRUCT_BEGIN(Object_08AF1268_object, 0x2b8)
    GT_MEMBER(u32, f2B4, 0x2b4);
};

GT_STRUCT(Object_08AF1274_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF1274_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF1280, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1280, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF128C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF128C, 0x8)
    GT_MEMBER(Ptr<Object_08AF128C_inner>, inner, 0x4);
};

GT_STRUCT(Object_08AF128C_inner, 0x2bc) {
    GT_STRUCT_BEGIN(Object_08AF128C_inner, 0x2bc)
    GT_MEMBER(u32, f2B8, 0x2b8);
};

GT_STRUCT(Object_08AF1298, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1298, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF188C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF188C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF1524_r, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF1524_r, 0x14)
    GT_MEMBER(Ptr<Object_08AF1524_object>, f0, 0x0);
    GT_MEMBER(Object_08AF188C_slot, slot, 0x4);
    GT_MEMBER(u32, mask, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, overlay_flag, 0x10);
    GT_MEMBER(u8, camera_flag, 0x11);
};

GT_STRUCT(Object_08AF12D0_result, 0x324) {
    GT_STRUCT_BEGIN(Object_08AF12D0_result, 0x324)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08AF1524_r[32], layers, 0x18);
    GT_MEMBER(u32, layer_count, 0x298);
    GT_MEMBER(u32, f29C, 0x29c);
    GT_MEMBER(u32, f2A0, 0x2a0);
    GT_MEMBER(u32, f2A4, 0x2a4);
    GT_MEMBER(u32, f2A8, 0x2a8);
    GT_MEMBER(u32, shared_mask, 0x2ac);
    GT_MEMBER(u32, f2B0, 0x2b0);
    GT_MEMBER(Ptr<Object_08AF1274_1>, shared_object, 0x2b4);
    GT_MEMBER(u32, f2B8, 0x2b8);
    GT_MEMBER(u32, f2BC, 0x2bc);
    GT_MEMBER(u8, f310, 0x310);
    GT_MEMBER(u8, f311, 0x311);
    GT_MEMBER(u8, f312, 0x312);
    GT_MEMBER(u8, f313, 0x313);
    GT_MEMBER(float[3], colour, 0x314);
    GT_MEMBER(u32, text, 0x320);
};

GT_STRUCT(Object_08AF1330, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1330, 0x8)
    GT_MEMBER(Ptr<Object_08AF1330_inner>, inner, 0x4);
};

GT_STRUCT(Object_08AF1330_inner, 0x312) {
    GT_STRUCT_BEGIN(Object_08AF1330_inner, 0x312)
    GT_MEMBER(u8, f311, 0x311);
};

GT_STRUCT(Object_08AF133C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF133C, 0x8)
    GT_MEMBER(Ptr<Object_08AF133C_inner>, inner, 0x4);
};

GT_STRUCT(Object_08AF133C_inner, 0x313) {
    GT_STRUCT_BEGIN(Object_08AF133C_inner, 0x313)
    GT_MEMBER(u8, f312, 0x312);
};

GT_STRUCT(Object_08AF1348, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1348, 0x8)
    GT_MEMBER(Ptr<Object_08AF1348_inner>, f4, 0x4);
};

GT_STRUCT(Object_08AF1348_inner, 0x314) {
    GT_STRUCT_BEGIN(Object_08AF1348_inner, 0x314)
    GT_MEMBER(u8, f313, 0x313);
};

GT_STRUCT(Object_08AF1354, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1354, 0x8)
    GT_MEMBER(Ptr<Object_08AF1354_object>, f4, 0x4);
};

GT_STRUCT(Object_08AF1354_object, 0x2ac) {
    GT_STRUCT_BEGIN(Object_08AF1354_object, 0x2ac)
    GT_MEMBER(u32, f2A8, 0x2a8);
};

GT_STRUCT(Object_08AF1360, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1360, 0x8)
    GT_MEMBER(Ptr<Object_08AF1360_result>, inner, 0x4);
};

GT_STRUCT(Object_08AF1360_result, 0x2b0) {
    GT_STRUCT_BEGIN(Object_08AF1360_result, 0x2b0)
    GT_MEMBER(u32, f2AC, 0x2ac);
};

GT_STRUCT(Object_08AF136C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF136C, 0x8)
    GT_MEMBER(Ptr<Object_08AF136C_object>, f4, 0x4);
};

GT_STRUCT(Object_08AF136C_object, 0x2b0) {
    GT_STRUCT_BEGIN(Object_08AF136C_object, 0x2b0)
    GT_MEMBER(u32, f2AC, 0x2ac);
};

GT_STRUCT(Object_08AF1378, 0x37c) {
    GT_STRUCT_BEGIN(Object_08AF1378, 0x37c)
    GT_MEMBER(u32, f2B0, 0x2b0);
    GT_MEMBER(Object_0886CBE8_1, block, 0x2c0);
};

GT_STRUCT(Object_08AF1430, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1430, 0x8)
    GT_MEMBER(Ptr<Object_08AF1378>, f4, 0x4);
};

GT_STRUCT(Object_08AF1460, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1460, 0x8)
    GT_MEMBER(Ptr<Object_08AF1378>, f4, 0x4);
};

GT_STRUCT(Object_08AF1490_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF1490_holder, 0x4)
    GT_MEMBER(Ptr<Object_08AF1490_object>, f0, 0x0);
};

GT_STRUCT(Object_08AF1490, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1490, 0x8)
    GT_MEMBER(Object_08AF1490_holder, holder, 0x4);
};

GT_STRUCT(Object_08AF1490_channel, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF1490_channel, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF1490_object_18, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF1490_object_18, 0x14)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF1490_object, 0x29c) {
    GT_STRUCT_BEGIN(Object_08AF1490_object, 0x29c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08AF1490_object_18[32], channels, 0x18);
    GT_MEMBER(u32, channel_count, 0x298);
};

GT_STRUCT(Object_08AF1500, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1500, 0x8)
    GT_MEMBER(Ptr<Object_08AF1500_owner>, owner, 0x4);
};

GT_STRUCT(Object_08AF1500_owner, 0x29c) {
    GT_STRUCT_BEGIN(Object_08AF1500_owner, 0x29c)
    GT_MEMBER(u32, count, 0x298);
};

GT_STRUCT(Object_08AF1524_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF1524_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF1524_result>, inner, 0x0);
};

GT_STRUCT(Object_08AF1524_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF1524_object, 0x4)
    GT_MEMBER(Ptr<Object_08AF1524_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AF1524_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF1524_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF1524_result, 0x40) {
    GT_STRUCT_BEGIN(Object_08AF1524_result, 0x40)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08AF188C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF188C_1, 0x8)
    GT_MEMBER(Ptr<Object_08AF1524_object>, f0, 0x0);
    GT_MEMBER(u32, shared_value, 0x4);
};

GT_STRUCT(Object_08AF1B78_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1B78_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AF1B78_control>, control, 0x4);
};

GT_STRUCT(Object_08AF1B78_control, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1B78_control, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF1C40_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF1C40_entry, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AF1C40_list>, list, 0x8);
    GT_MEMBER(u32, hash, 0x10);
};

GT_STRUCT(Object_08AF1C40, 0x2c0) {
    GT_STRUCT_BEGIN(Object_08AF1C40, 0x2c0)
    GT_MEMBER(Ptr<Object_08AF1C40_advanced>, first_block, 0x4);
    GT_MEMBER(Ptr<Object_08AF1C40_advanced>, cursor, 0x8);
    GT_MEMBER(Ptr<Object_08AF1C40_advanced>, block, 0xc);
    GT_MEMBER(Object_08AF1C40_entry[32], entries, 0x10);
    GT_MEMBER(s32, bucket_count, 0x298);
    GT_MEMBER(u32, f2A0, 0x2a0);
    GT_MEMBER(u32, f2A4, 0x2a4);
    GT_MEMBER(u32, f2BC, 0x2bc);
};

GT_STRUCT(Object_08AF1C40_added, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF1C40_added, 0x4)
    GT_MEMBER(Ptr<Object_08AF1C40_added>, next, 0x0);
};

GT_STRUCT(Object_08AF1C40_advanced, 0x88) {
    GT_STRUCT_BEGIN(Object_08AF1C40_advanced, 0x88)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AF1C40_added, f78, 0x78);
    GT_MEMBER(Ptr<Object_08AF1C40_advanced>, f80, 0x80);
    GT_MEMBER(Ptr<Object_08AF1C40_advanced>, f84, 0x84);
};

GT_STRUCT(Object_08AF1C40_header, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF1C40_header, 0xc)
    GT_MEMBER(Ptr<Object_08AF1C40_added>, tail, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF1C40_list, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF1C40_list, 0x10)
    GT_MEMBER(Object_08AF1C40_header, header, 0x4);
};

GT_STRUCT(Object_08AF1DD0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1DD0, 0x8)
    GT_MEMBER(Ptr<Object_08AF1C40>, state, 0x4);
};

GT_STRUCT(Object_08AF1DE0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1DE0, 0x8)
    GT_MEMBER(Ptr<Object_08AF1C40>, f4, 0x4);
};

GT_STRUCT(Object_08AF1DF0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1DF0, 0x8)
    GT_MEMBER(Ptr<Object_08AF1DF0_block>, block, 0x4);
};

GT_STRUCT(Object_08AF1DF0_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF1DF0_block, 0x8)
    GT_MEMBER(Ptr<Object_08AF1DF0_next>, f4, 0x4);
};

GT_STRUCT(Object_08AF1DF0_link, 0x84) {
    GT_STRUCT_BEGIN(Object_08AF1DF0_link, 0x84)
    GT_MEMBER(Ptr<Object_08AF1DF0_link>, next, 0x80);
};

GT_STRUCT(Object_08AF1DF0_next, 0x88) {
    GT_STRUCT_BEGIN(Object_08AF1DF0_next, 0x88)
    GT_MEMBER(Ptr<Object_08AF1DF0_link>, f80, 0x80);
    GT_MEMBER(Ptr<Object_08AF1DF0_next>, next, 0x84);
};

GT_STRUCT(Object_08AF212C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF212C_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF213C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF213C, 0x4)
    GT_MEMBER(Ptr<Object_08AF213C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AF213C_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF213C_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AF219C, 0x28) {
    GT_STRUCT_BEGIN(Object_08AF219C, 0x28)
    GT_MEMBER(Ptr<Object_08BDB214_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, scale, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08AF2238, 0x24) {
    GT_STRUCT_BEGIN(Object_08AF2238, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08AF22A4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF22A4, 0x20)
    GT_MEMBER(Ptr<Object_08BDB238_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(float, depth_min, 0x18);
    GT_MEMBER(float, depth_max, 0x1c);
};

GT_STRUCT(Object_08AF23B4, 0x16) {
    GT_STRUCT_BEGIN(Object_08AF23B4, 0x16)
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_08AF23C0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF23C0, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF23FC, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF23FC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_08AF2640, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF2640, 0xc)
    GT_MEMBER(Object_08C3F598, word_range, 0x4);
};

GT_STRUCT(Object_08AF26B0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF26B0, 0x4)
    GT_MEMBER(Ptr<Object_08AF26B0_table>, table, 0x0);
};

GT_STRUCT(Object_08AF26B0_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF26B0_table, 0xc)
    GT_MEMBER(u32, target, 0x8);
};

GT_STRUCT(Object_08AF26C0_object, 0xa8) {
    GT_STRUCT_BEGIN(Object_08AF26C0_object, 0xa8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u8, f54, 0x54);
    GT_MEMBER(u8, f55, 0x55);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08AF26CC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF26CC, 0x4)
    GT_MEMBER(Ptr<Object_08AF26CC_inner>, f0, 0x0);
};

GT_STRUCT(Object_08AF26CC_inner, 0x55) {
    GT_STRUCT_BEGIN(Object_08AF26CC_inner, 0x55)
    GT_MEMBER(u8, f54, 0x54);
};

GT_STRUCT(Object_08AF26D8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF26D8, 0x4)
    GT_MEMBER(Ptr<Object_08AF26D8_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF26D8_result, 0x55) {
    GT_STRUCT_BEGIN(Object_08AF26D8_result, 0x55)
    GT_MEMBER(u8, f54, 0x54);
};

GT_STRUCT(Object_08AF26E4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF26E4, 0x4)
    GT_MEMBER(Ptr<Object_08AF26E4_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF26E4_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF26E4_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AF27B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF27B4, 0x4)
    GT_MEMBER(Ptr<Object_08AF27B4_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF27B4_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF27B4_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AF2834, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2834, 0x4)
    GT_MEMBER(Ptr<Object_08AF2834_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2834_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2834_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF2840, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2840, 0x4)
    GT_MEMBER(Ptr<Object_08AF2840_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2840_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF2840_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF284C_object, 0x38) {
    GT_STRUCT_BEGIN(Object_08AF284C_object, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AF2864, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2864, 0x4)
    GT_MEMBER(Ptr<Object_08AF2864_sources>, sources, 0x0);
};

GT_STRUCT(Object_08AF2864_sources, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF2864_sources, 0x8)
    GT_MEMBER(u32, first_source, 0x0);
    GT_MEMBER(u32, second_source, 0x4);
};

GT_STRUCT(Object_08AF28F4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF28F4, 0x4)
    GT_MEMBER(Ptr<Object_08AF28F4_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF28F4_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF28F4_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF2900, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2900, 0x4)
    GT_MEMBER(Ptr<Object_08AF2900_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF2900_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF2900_result, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF290C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF290C, 0x4)
    GT_MEMBER(Ptr<Object_08AF290C_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF290C_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF290C_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF2918, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2918, 0x4)
    GT_MEMBER(Ptr<Object_08AF2918_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF2918_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF2918_result, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF2924, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2924, 0x4)
    GT_MEMBER(Ptr<Object_08AF2924_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2924_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08AF2924_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AF293C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF293C, 0x4)
    GT_MEMBER(Ptr<Object_08AF293C_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF293C_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AF293C_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08AF2954, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2954, 0x4)
    GT_MEMBER(Ptr<Object_08AF2954_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2954_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08AF2954_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08AF29B8_answer, 0x64) {
    GT_STRUCT_BEGIN(Object_08AF29B8_answer, 0x64)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_0890B92C_1>, source, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(u8, f55, 0x55);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08AF29D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF29D0, 0x4)
    GT_MEMBER(Ptr<Object_08AF29D0_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF29D0_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF29D0_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AF29DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF29DC, 0x4)
    GT_MEMBER(Ptr<Object_08AF29DC_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF29DC_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF29DC_result, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AF29E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF29E8, 0x4)
    GT_MEMBER(Ptr<Object_08AF29E8_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF29E8_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF29E8_0, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08AF29F4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF29F4, 0x4)
    GT_MEMBER(Ptr<Object_08AF29F4_result>, inner, 0x0);
};

GT_STRUCT(Object_08AF29F4_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF29F4_result, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08AF2A00, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A00, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A00_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2A00_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF2A00_0, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08AF2A0C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A0C, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A0C_result>, inner, 0x0);
};

GT_STRUCT(Object_08AF2A0C_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF2A0C_result, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08AF2A18, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A18, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A18_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2A18_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08AF2A18_0, 0x24)
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08AF2A24, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A24, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A24_result>, inner, 0x0);
};

GT_STRUCT(Object_08AF2A24_result, 0x24) {
    GT_STRUCT_BEGIN(Object_08AF2A24_result, 0x24)
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08AF2A30, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A30, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A30_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2A30_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08AF2A30_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08AF2A3C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A3C, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A3C_result>, inner, 0x0);
};

GT_STRUCT(Object_08AF2A3C_result, 0x28) {
    GT_STRUCT_BEGIN(Object_08AF2A3C_result, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08AF2A48, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A48, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A48_object>, f0, 0x0);
};

GT_STRUCT(Object_08AF2A48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A48_1, 0x4)
    GT_MEMBER(u32, x, 0x0);
};

GT_STRUCT(Object_08AF2A48_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A48_2, 0x4)
    GT_MEMBER(u32, y, 0x0);
};

GT_STRUCT(Object_08AF2A48_object, 0x34) {
    GT_STRUCT_BEGIN(Object_08AF2A48_object, 0x34)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, z, 0x30);
};

GT_STRUCT(Object_08AF2A70, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A70, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A70_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF2A70_result, 0x34) {
    GT_STRUCT_BEGIN(Object_08AF2A70_result, 0x34)
    GT_MEMBER(float, x, 0x28);
    GT_MEMBER(float, y, 0x2c);
    GT_MEMBER(float, z, 0x30);
};

GT_STRUCT(Object_08AF2A8C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2A8C, 0x4)
    GT_MEMBER(Ptr<Object_08AF2A8C_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF2A8C_result, 0x56) {
    GT_STRUCT_BEGIN(Object_08AF2A8C_result, 0x56)
    GT_MEMBER(u8, f55, 0x55);
};

GT_STRUCT(Object_08AF2AA4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2AA4, 0x4)
    GT_MEMBER(Ptr<Object_08AF2AA4_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2AA4_0, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AF2AA4_0, 0x5c)
    GT_MEMBER(float, f58, 0x58);
};

GT_STRUCT(Object_08AF2AB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2AB0, 0x4)
    GT_MEMBER(Ptr<Object_08AF2AB0_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF2AB0_result, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AF2AB0_result, 0x5c)
    GT_MEMBER(float, f58, 0x58);
};

GT_STRUCT(Object_08AF2ABC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2ABC, 0x4)
    GT_MEMBER(Ptr<Object_08AF2ABC_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2ABC_0, 0x60) {
    GT_STRUCT_BEGIN(Object_08AF2ABC_0, 0x60)
    GT_MEMBER(float, f5C, 0x5c);
};

GT_STRUCT(Object_08AF2AC8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2AC8, 0x4)
    GT_MEMBER(Ptr<Object_08AF2AC8_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF2AC8_result, 0x60) {
    GT_STRUCT_BEGIN(Object_08AF2AC8_result, 0x60)
    GT_MEMBER(float, f5C, 0x5c);
};

GT_STRUCT(Object_08AF2AD4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2AD4, 0x4)
    GT_MEMBER(Ptr<Object_08AF2AD4_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF2AD4_0, 0x64) {
    GT_STRUCT_BEGIN(Object_08AF2AD4_0, 0x64)
    GT_MEMBER(float, f60, 0x60);
};

GT_STRUCT(Object_08AF2AE0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2AE0, 0x4)
    GT_MEMBER(Ptr<Object_08AF2AE0_result>, f0, 0x0);
};

GT_STRUCT(Object_08AF2AE0_result, 0x64) {
    GT_STRUCT_BEGIN(Object_08AF2AE0_result, 0x64)
    GT_MEMBER(float, f60, 0x60);
};

GT_STRUCT(Object_08AF2AEC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2AEC, 0x4)
    GT_MEMBER(Ptr<Object_08AF2AEC_stack>, stack, 0x0);
};

GT_STRUCT(Object_08AF2AEC_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF2AEC_result, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF2AEC_stack_70, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF2AEC_stack_70, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF2AEC_stack, 0xa8) {
    GT_STRUCT_BEGIN(Object_08AF2AEC_stack, 0xa8)
    GT_MEMBER(Object_08AF2AEC_result[1], f60, 0x60);
    GT_MEMBER(Object_08AF2AEC_stack_70[3], f70, 0x70);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08AF2B20, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2B20, 0x4)
    GT_MEMBER(Ptr<Object_08AF2B20_stack>, stack, 0x0);
};

GT_STRUCT(Object_08AF2B20_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2B20_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF2B20_stack_64, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF2B20_stack_64, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF2B20_stack, 0xa8) {
    GT_STRUCT_BEGIN(Object_08AF2B20_stack, 0xa8)
    GT_MEMBER(Object_08AF2B20_stack_64[4], entries, 0x64);
    GT_MEMBER(u32, count, 0xa4);
};

GT_STRUCT(Object_08AF2B64_object, 0x54) {
    GT_STRUCT_BEGIN(Object_08AF2B64_object, 0x54)
    GT_MEMBER(float, f50, 0x50);
};

GT_STRUCT(Object_08AF2B70, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2B70, 0x4)
    GT_MEMBER(Ptr<Object_08AF1068_1>, target, 0x0);
};

GT_STRUCT(Object_08AF2B70_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF2B70_record, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF2B9C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2B9C, 0x4)
    GT_MEMBER(Ptr<Object_08AF2B9C_result>, state, 0x0);
};

GT_STRUCT(Object_08AF2B9C_result, 0xa8) {
    GT_STRUCT_BEGIN(Object_08AF2B9C_result, 0xa8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(u8, f55, 0x55);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08AF2CF4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2CF4, 0x4)
    GT_MEMBER(Ptr<Object_08AF1068_1>, target, 0x0);
};

GT_STRUCT(Object_08AF2CF4_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF2CF4_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF2D20_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF2D20_record, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF2D98, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF2D98, 0x8)
    GT_MEMBER(Ptr<Object_08AF2D98_block>, block, 0x0);
    GT_MEMBER(u32, kind, 0x4);
};

GT_STRUCT(Object_08AF2D98_block, 0xa8) {
    GT_STRUCT_BEGIN(Object_08AF2D98_block, 0xa8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u8, f54, 0x54);
    GT_MEMBER(u8, f55, 0x55);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08AF3000_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF3000_1, 0x10)
    GT_MEMBER(Ptr<Object_08AF3000_handler>, handler, 0x4);
    GT_MEMBER(Ptr<Object_08AF3000_handler>, fallback_handler, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08AF3000_handler, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF3000_handler, 0x4)
    GT_MEMBER(Ptr<Object_08AF3000_handler_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF3000_handler_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF3000_handler_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF3084_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF3084_1, 0x1c)
    GT_MEMBER(Ptr<Object_08AF3084_object>, primary_object, 0x4);
    GT_MEMBER(Ptr<Object_08AF3084_object>, fallback_object, 0x8);
    GT_MEMBER(float, x, 0xc);
    GT_MEMBER(float, y, 0x10);
    GT_MEMBER(float, angle, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08AF3084_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF3084_object, 0x4)
    GT_MEMBER(Ptr<Object_08AF3084_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AF3084_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF3084_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF3300, 0x11c) {
    GT_STRUCT_BEGIN(Object_08AF3300, 0x11c)
    GT_MEMBER(float[2], window_low, 0x4);
    GT_MEMBER(float[2], window_high, 0xc);
    GT_MEMBER(float, width, 0x20);
    GT_MEMBER(float, height, 0x34);
    GT_MEMBER(Object_0886CBE8_1, look_at_matrix, 0x60);
};

GT_STRUCT(Object_08AF3300_minimum, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF3300_minimum, 0xc)
    GT_MEMBER(float, minimum_ratio, 0x0);
    GT_MEMBER(float, maximum_ratio, 0x8);
};

GT_STRUCT(Object_08AF3870_high_record_8, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF3870_high_record_8, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08AF3870_high_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF3870_high_record, 0x14)
    GT_MEMBER(Object_08AF3870_high_record_8[1], f8, 0x8);
};

GT_STRUCT(Object_08AF4010, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4010, 0xc)
    GT_MEMBER(Ptr<Object_08AF4010_child>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AF4010_child>, second_child, 0x8);
};

GT_STRUCT(Object_08AF4010_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF4010_child, 0x4)
    GT_MEMBER(Ptr<Object_08AF4010_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AF4010_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AF4010_table, 0x2c)
    GT_MEMBER(u32, method, 0x28);
};

GT_STRUCT(Object_08AF4054, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4054, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF4060, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4060, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AF4060_object>, f8, 0x8);
};

GT_STRUCT(Object_08AF4060_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF4060_object, 0x4)
    GT_MEMBER(Ptr<Object_08AF4060_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AF4060_table, 0x34) {
    GT_STRUCT_BEGIN(Object_08AF4060_table, 0x34)
    GT_MEMBER(u32, method, 0x30);
};

GT_STRUCT(Object_08AF40F0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF40F0, 0xc)
    GT_MEMBER(Ptr<Object_08AF40F0_child>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AF40F0_child>, second_child, 0x8);
};

GT_STRUCT(Object_08AF40F0_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF40F0_child, 0x4)
    GT_MEMBER(Ptr<Object_08AF40F0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AF40F0_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF40F0_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AF4130, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4130, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF4130_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4130_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fallback_object, 0x8);
};

GT_STRUCT(Object_08AF418C, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF418C, 0xc)
    GT_MEMBER(Ptr<Object_08AF418C_child>, first_child, 0x4);
    GT_MEMBER(Ptr<Object_08AF418C_child>, f8, 0x8);
};

GT_STRUCT(Object_08AF418C_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF418C_child, 0x4)
    GT_MEMBER(Ptr<Object_08AF418C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08AF418C_vtable, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF418C_vtable, 0x1c)
    GT_MEMBER(u32, target, 0x18);
};

GT_STRUCT(Object_08AF41CC, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF41CC, 0xc)
    GT_MEMBER(Ptr<Object_08AF41CC_child>, first_child, 0x4);
    GT_MEMBER(Ptr<Object_08AF41CC_child>, second_child, 0x8);
};

GT_STRUCT(Object_08AF41CC_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF41CC_child, 0x4)
    GT_MEMBER(Ptr<Object_08AF41CC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AF41CC_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF41CC_table, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08AF4210, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4210, 0xc)
    GT_MEMBER(Ptr<Object_08AF4210_child>, first_child, 0x4);
    GT_MEMBER(Ptr<Object_08AF4210_child>, f8, 0x8);
};

GT_STRUCT(Object_08AF4210_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF4210_child, 0x4)
    GT_MEMBER(Ptr<Object_08AF4210_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AF4210_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08AF4210_table, 0x24)
    GT_MEMBER(u32, method, 0x20);
};

GT_STRUCT(Object_08AF4254, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4254, 0xc)
    GT_MEMBER(Ptr<Object_08AF4254_child>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AF4254_child>, f8, 0x8);
};

GT_STRUCT(Object_08AF4254_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF4254_child, 0x4)
    GT_MEMBER(Ptr<Object_08AF4254_table>, method_table, 0x0);
};

GT_STRUCT(Object_08AF4254_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08AF4254_table, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08AF437C, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AF437C, 0x3c)
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_08AF4384, 0x40) {
    GT_STRUCT_BEGIN(Object_08AF4384, 0x40)
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_08AF438C, 0x44) {
    GT_STRUCT_BEGIN(Object_08AF438C, 0x44)
    GT_MEMBER(float, f40, 0x40);
};

GT_STRUCT(Object_08AF4394, 0x48) {
    GT_STRUCT_BEGIN(Object_08AF4394, 0x48)
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_08AF43AC, 0x50) {
    GT_STRUCT_BEGIN(Object_08AF43AC, 0x50)
    GT_MEMBER(float, f4C, 0x4c);
};

GT_STRUCT(Object_08AF4504_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AF4504_1, 0x3c)
    GT_MEMBER(float, horizontal_divisor, 0x0);
    GT_MEMBER(float, vertical_divisor, 0x14);
    GT_MEMBER(float, horizontal_offset, 0x20);
    GT_MEMBER(float, vertical_offset, 0x24);
    GT_MEMBER(float, depth_ratio, 0x28);
    GT_MEMBER(float, depth_term, 0x38);
};

GT_STRUCT(Object_08AF4930, 0x28) {
    GT_STRUCT_BEGIN(Object_08AF4930, 0x28)
    GT_MEMBER(float, scale, 0x14);
    GT_MEMBER(float, center, 0x24);
};

GT_STRUCT(Object_08AF4B0C, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF4B0C, 0x18)
    GT_MEMBER(float, inverse_x, 0x0);
    GT_MEMBER(float, inverse_y, 0x14);
};

GT_STRUCT(Object_08AF4BF8_matrix, 0x40) {
    GT_STRUCT_BEGIN(Object_08AF4BF8_matrix, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, diagonal_1, 0x14);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_08AF4CBC, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF4CBC, 0x4)
    GT_MEMBER(Ptr<Object_08AF4CBC_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF4CBC_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4CBC_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF4CEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF4CEC_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF4CEC_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08AF4CEC_1_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF4CEC_1_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AF4DF4, 0x34) {
    GT_STRUCT_BEGIN(Object_08AF4DF4, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08AF4E9C, 0x428) {
    GT_STRUCT_BEGIN(Object_08AF4E9C, 0x428)
    GT_MEMBER(Object_08AFA5C0[5], pictures, 0x0);
    GT_MEMBER(u8[2], channel_shown, 0x424);
    GT_MEMBER(u8, f426, 0x426);
    GT_MEMBER(u8, f427, 0x427);
};

GT_STRUCT(Object_08AF52E4_2, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AF52E4_2, 0x3c)
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_08AF5394, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF5394, 0x10)
    GT_MEMBER(float, projection_00, 0x0);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08AF54BC, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AF54BC, 0xa0)
    GT_MEMBER(u16, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08AF54BC_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF54BC_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AF54BC_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF54BC_2, 0x1c)
    GT_MEMBER(u32, id, 0x0);
};

GT_STRUCT(Object_08AF5630, 0xa4) {
    GT_STRUCT_BEGIN(Object_08AF5630, 0xa4)
    GT_MEMBER(u16, half, 0x9a);
    GT_MEMBER(u32, table, 0xa0);
};

GT_STRUCT(Object_08AF5830_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF5830_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, position_z, 0x8);
};

GT_STRUCT(Object_08AF5830_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF5830_2, 0x10)
    GT_MEMBER(u32, vector_x, 0x0);
    GT_MEMBER(u32, vector_y, 0x4);
    GT_MEMBER(u32, vector_z, 0x8);
    GT_MEMBER(u32, vector_w, 0xc);
};

GT_STRUCT(Object_08AF5A4C, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AF5A4C, 0xa0)
    GT_MEMBER(u16, count, 0x8c);
    GT_MEMBER(Ptr<Object_08AF5A4C_node>, nodes, 0x9c);
};

GT_STRUCT(Object_08AF5A4C_3, 0x40) {
    GT_STRUCT_BEGIN(Object_08AF5A4C_3, 0x40)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08AF5A4C_node, 0x80) {
    GT_STRUCT_BEGIN(Object_08AF5A4C_node, 0x80)
    GT_MEMBER(s16, second_child, 0x6);
    GT_MEMBER(s16, first_child, 0x8);
    GT_MEMBER(u8, rotation_order, 0xc);
    GT_MEMBER(Object_08AF5830_2, vector, 0x40);
};

GT_STRUCT(Object_08AF5BF0_entry, 0x48) {
    GT_STRUCT_BEGIN(Object_08AF5BF0_entry, 0x48)
    GT_MEMBER(u8, matrix, 0x0);
};

GT_STRUCT(Object_08AF5BF0_node, 0x80) {
    GT_STRUCT_BEGIN(Object_08AF5BF0_node, 0x80)
    GT_MEMBER(s16, second_child, 0x6);
    GT_MEMBER(s16, first_child, 0x8);
    GT_MEMBER(s16, slot, 0xa);
    GT_MEMBER(u8, rotation_order, 0xc);
    GT_MEMBER(Object_08AF5830_2, f40, 0x40);
    GT_MEMBER(Object_08AF5830_1, position, 0x50);
};

GT_STRUCT(Object_08AF5CE4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF5CE4, 0x20)
    GT_MEMBER(float, rotation_w, 0x0);
    GT_MEMBER(float, rotation_x, 0x4);
    GT_MEMBER(float, rotation_y, 0x8);
    GT_MEMBER(float, rotation_z, 0xc);
    GT_MEMBER(float, position_x, 0x10);
    GT_MEMBER(float, position_y, 0x14);
    GT_MEMBER(float, position_z, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_08AF5CE4_1, 0x80) {
    GT_STRUCT_BEGIN(Object_08AF5CE4_1, 0x80)
    GT_MEMBER(u8, rotation_order, 0xc);
    GT_MEMBER(Vector4, rotation, 0x40);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, position_z, 0x58);
    GT_MEMBER(Vector3, vector, 0x5c);
};

GT_STRUCT(Object_08AF5CE4_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF5CE4_2, 0x18)
    GT_MEMBER(float, first_offset, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, third_offset, 0x8);
    GT_MEMBER(Vector3, offset_vector, 0xc);
};

GT_STRUCT(Object_08AF5D60, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AF5D60, 0xa0)
    GT_MEMBER(u16, f8C, 0x8c);
    GT_MEMBER(Ptr<Object_08AF5D60_node>, f9C, 0x9c);
};

GT_STRUCT(Object_08AF5D60_4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF5D60_4, 0x20)
    GT_MEMBER(Vector4, f0, 0x0);
    GT_MEMBER(Vector3, vector, 0x10);
    GT_MEMBER(u8, accepted, 0x1c);
};

GT_STRUCT(Object_08AF5D60_node, 0x80) {
    GT_STRUCT_BEGIN(Object_08AF5D60_node, 0x80)
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(s16, first_child, 0x8);
};

GT_STRUCT(Object_08AF5F54_1, 0x60) {
    GT_STRUCT_BEGIN(Object_08AF5F54_1, 0x60)
    GT_MEMBER(u8, axis_mask, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(float[3], f10, 0x10);
    GT_MEMBER(float[3], f1C, 0x1c);
    GT_MEMBER(float[3], f28, 0x28);
    GT_MEMBER(float[7], f34, 0x34);
    GT_MEMBER(float[3], f50, 0x50);
    GT_MEMBER(float[1], f5C, 0x5c);
};

GT_STRUCT(Object_08AF6084_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08AF6084_1, 0x40)
    GT_MEMBER(u8, axis_mask, 0xd);
    GT_MEMBER(u8, flags, 0xe);
    GT_MEMBER(u8, side_flags, 0xf);
    GT_MEMBER(float[3], first_bounds, 0x10);
    GT_MEMBER(float[3], flagged_first_bounds, 0x1c);
    GT_MEMBER(float[3], f28, 0x28);
    GT_MEMBER(float[3], flagged_second_bounds, 0x34);
};

GT_STRUCT(Object_08AF623C, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AF623C, 0xa0)
    GT_MEMBER(u16, f98, 0x98);
    GT_MEMBER(Ptr<Object_08AF5CE4_1>, f9C, 0x9c);
};

GT_STRUCT(Object_08AF623C_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF623C_2, 0x1c)
    GT_MEMBER(u32, id, 0x0);
    GT_MEMBER(Object_08AF5CE4_2, offsets, 0x4);
};

GT_STRUCT(Object_08AF639C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF639C_2, 0xc)
    GT_MEMBER(u32, vector_x, 0x0);
    GT_MEMBER(u32, vector_y, 0x4);
    GT_MEMBER(u32, vector_z, 0x8);
};

GT_STRUCT(Object_08AF6474, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF6474, 0x8)
    GT_MEMBER(u32, bytecode, 0x0);
    GT_MEMBER(u32[1], table, 0x4);
};

GT_STRUCT(Object_08AF6474_address_half_le, 0x2) {
    GT_STRUCT_BEGIN(Object_08AF6474_address_half_le, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AF6474_old_frame, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF6474_old_frame, 0x8)
    GT_MEMBER(u32, frame_base, 0x0);
    GT_MEMBER(Ptr<u8>, ip, 0x4);
};

GT_STRUCT(Object_08AF6474_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF6474_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF6CE0, 0x98) {
    GT_STRUCT_BEGIN(Object_08AF6CE0, 0x98)
    GT_MEMBER(u32, reference, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, scale_v, 0xc);
    GT_MEMBER(u32, offset_u, 0x10);
    GT_MEMBER(u32, offset_v, 0x14);
    GT_MEMBER(Object_08B52578_params, params, 0x18);
    GT_MEMBER(Object_08B52578_row, palette_row, 0x40);
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_08AF6CE8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF6CE8, 0x4)
    GT_MEMBER(u32, tag, 0x0);
};

GT_STRUCT(Object_08AF6D14, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF6D14, 0x4)
    GT_MEMBER(u32, magic, 0x0);
};

GT_STRUCT(Object_08AF6D2C_1_4E, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF6D2C_1_4E, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AF6D2C_row, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF6D2C_row, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AF6D2C_rows, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF6D2C_rows, 0x10)
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
};

GT_STRUCT(Object_08AF6F1C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF6F1C, 0x1c)
    GT_MEMBER(u16, count, 0x14);
    GT_MEMBER(Ptr<Object_08AF6F1C_result>, entries, 0x18);
};

GT_STRUCT(Object_08AF6F1C_result, 0x98) {
    GT_STRUCT_BEGIN(Object_08AF6F1C_result, 0x98)
    GT_MEMBER(u16, id, 0x8c);
};

GT_STRUCT(Object_08AF6F6C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF6F6C, 0x20)
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(Ptr<Object_08AF6F6C_record>, records, 0x18);
    GT_MEMBER(Ptr<Object_08AF6F6C_slot>, table, 0x1c);
};

GT_STRUCT(Object_08AF6F6C_record, 0x98) {
    GT_STRUCT_BEGIN(Object_08AF6F6C_record, 0x98)
    GT_MEMBER(s16, slot_index, 0x8e);
};

GT_STRUCT(Object_08AF6F6C_slot, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF6F6C_slot, 0x20)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF6FE0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF6FE0, 0x1c)
    GT_MEMBER(u8, record_kind, 0x0);
    GT_MEMBER(u16, count, 0x2);
    GT_MEMBER(u16, kind, 0x4);
    GT_MEMBER(u16, index, 0x6);
    GT_MEMBER(Ptr<Object_08AF6FE0_source>, source, 0x8);
    GT_MEMBER(u16, source_index, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(float, ratio, 0x10);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_08AF6FE0_source, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF6FE0_source, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, source, 0x4);
};

GT_STRUCT(Object_08AF70B4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF70B4, 0x1c)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08AF70C4, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AF70C4, 0x3c)
    GT_MEMBER(u16, entry_count, 0x34);
    GT_MEMBER(Ptr<Object_08AF70B4>, entries, 0x38);
};

GT_STRUCT(Object_08AF7148_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF7148_1, 0xc)
    GT_MEMBER(u32, destination, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF7290, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF7290, 0xc)
    GT_MEMBER(s8, f8, 0x8);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_08AF72A4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF72A4, 0x20)
    GT_MEMBER(Ptr<u8>, source, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(Ptr<Object_0880D054_2>, f1C, 0x1c);
};

GT_STRUCT(Object_08AF7320, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF7320, 0x20)
    GT_MEMBER(u8, flags, 0x8);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AF7374, 0x9) {
    GT_STRUCT_BEGIN(Object_08AF7374, 0x9)
    GT_MEMBER(u8, flags, 0x8);
};

GT_STRUCT(Object_08AF7398_out, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF7398_out, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF7398, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF7398, 0xc)
    GT_MEMBER(u8, flags, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AF7398_out, output, 0x8);
};

GT_STRUCT(Object_08AF7420, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF7420, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF7460, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF7460, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF7460_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF7460_1, 0x10)
    GT_MEMBER(u32, self_delta, 0x0);
    GT_MEMBER(u32, base_delta, 0x4);
    GT_MEMBER(u32, old_self, 0x8);
    GT_MEMBER(u32, old_base, 0xc);
};

GT_STRUCT(Object_08AF74AC, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF74AC, 0x20)
    GT_MEMBER(u16, count, 0x16);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AF75DC, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF75DC, 0x20)
    GT_MEMBER(u16, index, 0x16);
    GT_MEMBER(u32, base, 0x1c);
};

GT_STRUCT(Object_08AF7684, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF7684, 0x20)
    GT_MEMBER(u8, is_nonempty, 0xb);
};

GT_STRUCT(Object_08AF7618, 0x24) {
    GT_STRUCT_BEGIN(Object_08AF7618, 0x24)
    GT_MEMBER(u8, flags, 0x0);
    GT_MEMBER(Object_08AF7684, f4, 0x4);
};

GT_STRUCT(Object_08AF76E8, 0x0) {
    GT_STRUCT_BEGIN(Object_08AF76E8, 0x0)
};

GT_STRUCT(Object_08AF76F8, 0x6) {
    GT_STRUCT_BEGIN(Object_08AF76F8, 0x6)
    GT_MEMBER(u16, count, 0x4);
};

GT_STRUCT(Object_08AF770C, 0x0) {
    GT_STRUCT_BEGIN(Object_08AF770C, 0x0)
};

GT_STRUCT(Object_08AF77DC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF77DC, 0x1c)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(u8, mode, 0x1);
    GT_MEMBER(u16, segment_count, 0x4);
    GT_MEMBER(Ptr<Object_08AF77DC_table>, table, 0x8);
    GT_MEMBER(u16, current_index, 0xc);
    GT_MEMBER(u16, start_index, 0xe);
    GT_MEMBER(float, last_value, 0x10);
    GT_MEMBER(s16, settle, 0x14);
    GT_MEMBER(s8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_08AF77DC_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF77DC_table, 0x8)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08AF7A70, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AF7A70, 0x3c)
    GT_MEMBER(u16, entry_count, 0x34);
    GT_MEMBER(Ptr<Object_08AF77DC>, f38, 0x38);
};

GT_STRUCT(Object_08AF7C8C_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF7C8C_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF7CC4_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF7CC4_entry, 0x10)
    GT_MEMBER(u32, texture_id, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, height, 0x8);
    GT_MEMBER(u32, texture_format, 0xc);
};

GT_STRUCT(Object_08AF7CC4_owner, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF7CC4_owner, 0x1c)
    GT_MEMBER(Ptr<Object_08AF6CE0>, f18, 0x18);
};

GT_STRUCT(Object_08AF7FD4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF7FD4, 0x4)
    GT_MEMBER(u32, magic_value, 0x0);
};

GT_STRUCT(Object_08AF802C_entries, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF802C_entries, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, count, 0x4);
    GT_MEMBER(u16, offset, 0x6);
};

GT_STRUCT(Object_08AF80A8, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF80A8, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<u8>, f8, 0x8);
};

GT_STRUCT(Object_08AF82C4, 0x38) {
    GT_STRUCT_BEGIN(Object_08AF82C4, 0x38)
    GT_MEMBER(u16, count, 0x12);
    GT_MEMBER(Ptr<Object_08AF82C4_table>, table, 0x34);
};

GT_STRUCT(Object_08AF82C4_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF82C4_table, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF8328, 0x54) {
    GT_STRUCT_BEGIN(Object_08AF8328, 0x54)
    GT_MEMBER(u16, record_count, 0x1a);
    GT_MEMBER(Ptr<Object_08AF8328_result>, records, 0x50);
};

GT_STRUCT(Object_08AF8328_result, 0x48) {
    GT_STRUCT_BEGIN(Object_08AF8328_result, 0x48)
    GT_MEMBER(u32, name, 0x40);
};

GT_STRUCT(Object_08AF8490_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF8490_object, 0x4)
    GT_MEMBER(Ptr<Object_088853F0_1>, pending_object, 0x0);
};

GT_STRUCT(Object_08AF84B0, 0x30) {
    GT_STRUCT_BEGIN(Object_08AF84B0, 0x30)
    GT_MEMBER(u16, index, 0x2);
    GT_MEMBER(Ptr<Object_08AF84B0_owner>, owner, 0x2c);
};

GT_STRUCT(Object_08AF84B0_owner, 0x34) {
    GT_STRUCT_BEGIN(Object_08AF84B0_owner, 0x34)
    GT_MEMBER(Ptr<Object_08B53258>, mesh, 0x30);
};

GT_STRUCT(Object_08AF84C4, 0x98) {
    GT_STRUCT_BEGIN(Object_08AF84C4, 0x98)
    GT_MEMBER(Ptr<Object_08AF84B0>, f38, 0x38);
    GT_MEMBER(u32, table, 0x40);
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_08AF8500_bounds, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF8500_bounds, 0x8)
    GT_MEMBER(s32, min_index, 0x0);
    GT_MEMBER(s32, f4, 0x4);
};

GT_STRUCT(Object_08AF8590_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF8590_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF8590, 0x98) {
    GT_STRUCT_BEGIN(Object_08AF8590, 0x98)
    GT_MEMBER(Ptr<Object_08BA5EEC_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, second_node_index, 0x8);
    GT_MEMBER(Object_08AF8590_14[2], back_buffers, 0x14);
    GT_MEMBER(u32, flags, 0x24);
    GT_MEMBER(Ptr<Object_08AF8750>, entries, 0x38);
    GT_MEMBER(Ptr<Object_0890153C>, group, 0x48);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, target, 0x68);
    GT_MEMBER(Ptr<Object_08AF923C_first>, f84, 0x84);
    GT_MEMBER(u32, cached_value, 0x94);
};

GT_STRUCT(Object_08AF8624, 0x30) {
    GT_STRUCT_BEGIN(Object_08AF8624, 0x30)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(u8, extra, 0x6);
    GT_MEMBER(u8, count, 0x7);
    GT_MEMBER(u32, first_video_copy, 0x10);
    GT_MEMBER(u32, second_video_copy, 0x1c);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08AF8668, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AF8668, 0xa0)
    GT_MEMBER(u16, entry_count, 0x98);
    GT_MEMBER(Ptr<Object_08AF8668_entries>, entries, 0x9c);
};

GT_STRUCT(Object_08AF8668_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF8668_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF8668_entries, 0x80) {
    GT_STRUCT_BEGIN(Object_08AF8668_entries, 0x80)
    GT_MEMBER(s16, fA, 0xa);
};

GT_STRUCT(Object_08AF86BC, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AF86BC, 0x2c)
    GT_MEMBER(u16, count, 0x2a);
};

GT_STRUCT(Object_08AF8750, 0x30) {
    GT_STRUCT_BEGIN(Object_08AF8750, 0x30)
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Ptr<Object_08AF8750_sub>, sub_object, 0x2c);
};

GT_STRUCT(Object_08AF8750_sub, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AF8750_sub, 0x1c)
    GT_MEMBER(float, position_x, 0x0);
    GT_MEMBER(float, position_y, 0x4);
    GT_MEMBER(float, position_z, 0x8);
    GT_MEMBER(float, direction_x, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, direction_z, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08AF8840, 0x0) {
    GT_STRUCT_BEGIN(Object_08AF8840, 0x0)
};

GT_STRUCT(Object_08AF8850, 0x22) {
    GT_STRUCT_BEGIN(Object_08AF8850, 0x22)
    GT_MEMBER(u16, f20, 0x20);
};

GT_STRUCT(Object_08AF8858, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF8858, 0xc)
    GT_MEMBER(Ptr<Object_08AF6CE0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF8888, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF8888, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF88C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF88C4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF89B4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF89B4, 0x20)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, first_part, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, index_count, 0x14);
    GT_MEMBER(u32, second_part, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AF89B4_1, 0x1a) {
    GT_STRUCT_BEGIN(Object_08AF89B4_1, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_08AF8BE4, 0x58) {
    GT_STRUCT_BEGIN(Object_08AF8BE4, 0x58)
    GT_MEMBER(u16, count, 0x2a);
    GT_MEMBER(Ptr<u32>, f54, 0x54);
};

GT_STRUCT(Object_08AF8BE4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF8BE4_result, 0x4)
    GT_MEMBER(Ptr<u8>, name, 0x0);
};

GT_STRUCT(Object_08AF8CAC, 0x30) {
    GT_STRUCT_BEGIN(Object_08AF8CAC, 0x30)
    GT_MEMBER(float, scale, 0x0);
    GT_MEMBER(Object_08885790_position, position, 0x4);
    GT_MEMBER(u8, count, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(s32[3], script_ids, 0x20);
    GT_MEMBER(u16, flags, 0x2e);
};

GT_STRUCT(Object_08AF9010_seed, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF9010_seed, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF923C_first, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF923C_first, 0x8)
    GT_MEMBER(u16, count, 0x6);
};

GT_STRUCT(Object_08AF9298, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF9298, 0x20)
    GT_MEMBER(u16, count, 0x1e);
};

GT_STRUCT(Object_08AF92BC_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF92BC_0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF92BC, 0xc0) {
    GT_STRUCT_BEGIN(Object_08AF92BC, 0xc0)
    GT_MEMBER(Object_08AF92BC_0[16], f0, 0x0);
};

GT_STRUCT(Object_08AF92E8_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF92E8_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF92E8_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF92E8_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08AF92E8_cursor, f8, 0x8);
};

GT_STRUCT(Object_08AF92E8_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF92E8_table, 0x4)
    GT_MEMBER(u32[1], entries, 0x0);
};

GT_STRUCT(Object_08AF9544, 0x6c) {
    GT_STRUCT_BEGIN(Object_08AF9544, 0x6c)
    GT_MEMBER(u16, f1E, 0x1e);
    GT_MEMBER(u32, entries, 0x58);
    GT_MEMBER(Ptr<Object_08AF9544_3>, table, 0x68);
};

GT_STRUCT(Object_08AF9544_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF9544_3, 0x14)
    GT_MEMBER(Ptr<Object_08AF9544_result>, entries, 0x10);
};

GT_STRUCT(Object_08AF9544_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF9544_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AF9744, 0x0) {
    GT_STRUCT_BEGIN(Object_08AF9744, 0x0)
};

GT_STRUCT(Object_08AF9784, 0x34) {
    GT_STRUCT_BEGIN(Object_08AF9784, 0x34)
    GT_MEMBER(Ptr<Object_08B53258>, mesh, 0x30);
};

GT_STRUCT(Object_08AF9818, 0x30) {
    GT_STRUCT_BEGIN(Object_08AF9818, 0x30)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(Ptr<Object_08AF9784>, member, 0x2c);
};

GT_STRUCT(Object_08AF98E0, 0x0) {
    GT_STRUCT_BEGIN(Object_08AF98E0, 0x0)
};

GT_STRUCT(Object_08AF9BBC, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF9BBC, 0x18)
    GT_MEMBER(float, radius, 0x0);
    GT_MEMBER(float[3], center, 0x4);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u32, face_count, 0x14);
};

GT_STRUCT(Object_08AF9BBC_corner, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF9BBC_corner, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF9CB0, 0x6c) {
    GT_STRUCT_BEGIN(Object_08AF9CB0, 0x6c)
    GT_MEMBER(u16, entry_count, 0x10);
    GT_MEMBER(Ptr<Object_08AF9CB0_entry>, f30, 0x30);
    GT_MEMBER(Ptr<Object_08AF9CB0_3>, default_filter, 0x68);
};

GT_STRUCT(Object_08AF9CB0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF9CB0_1, 0x8)
    GT_MEMBER(Ptr<Object_08C41D90_pair_skip_pair>, start, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF9CB0_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF9CB0_3, 0x10)
    GT_MEMBER(u32, provider, 0x4);
    GT_MEMBER(Ptr<s32>, table, 0xc);
};

GT_STRUCT(Object_08AF9CB0_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_08AF9CB0_entry, 0x30)
    GT_MEMBER(Ptr<Object_08C41D90_pair_skip_pair>, f18, 0x18);
};

GT_STRUCT(Object_08AF9D84, 0x58) {
    GT_STRUCT_BEGIN(Object_08AF9D84, 0x58)
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(Ptr<u32>, f54, 0x54);
};

GT_STRUCT(Object_08AF9D84_result, 0x6) {
    GT_STRUCT_BEGIN(Object_08AF9D84_result, 0x6)
    GT_MEMBER(u16, key, 0x4);
};

GT_STRUCT(Object_08AF9E30, 0x58) {
    GT_STRUCT_BEGIN(Object_08AF9E30, 0x58)
    GT_MEMBER(u16, table_index, 0x2a);
    GT_MEMBER(u32, table, 0x54);
};

GT_STRUCT(Object_08AF9FB0_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF9FB0_begin, 0x8)
    GT_MEMBER(u32, mode, 0x4);
};

GT_STRUCT(Object_08AFA2BC_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFA2BC_entry, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AFA364_1, 0x7338) {
    GT_STRUCT_BEGIN(Object_08AFA364_1, 0x7338)
    GT_MEMBER(u32, f7334, 0x7334);
};

GT_STRUCT(Object_08AFA3F0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFA3F0, 0xe4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, lower_raw, 0x4);
    GT_MEMBER(float, upper_raw, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, depth_start, 0x20);
    GT_MEMBER(float, depth_end, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_08B5284C, picture, 0x2c);
};

GT_STRUCT(Object_08AFA404, 0x28) {
    GT_STRUCT_BEGIN(Object_08AFA404, 0x28)
    GT_MEMBER(float, x, 0x20);
    GT_MEMBER(float, y, 0x24);
};

GT_STRUCT(Object_08AFA590_1, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AFA590_1, 0x4c)
    GT_MEMBER(Object_08B52A64, f2C, 0x2c);
};

GT_STRUCT(Object_08AFA5C0_0, 0x44) {
    GT_STRUCT_BEGIN(Object_08AFA5C0_0, 0x44)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08AFA674, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFA674, 0xe4)
    GT_MEMBER(float, near_depth, 0x20);
    GT_MEMBER(float, far_depth, 0x24);
    GT_MEMBER(Object_08B5284C, depth_picture, 0x2c);
};

GT_STRUCT(Object_08AFA6AC, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFA6AC, 0xe4)
    GT_MEMBER(Object_08B5284C, f2C, 0x2c);
};

GT_STRUCT(Object_08AFA788, 0x71) {
    GT_STRUCT_BEGIN(Object_08AFA788, 0x71)
    GT_MEMBER(Object_08B52C8C, picture, 0x2c);
};

GT_STRUCT(Object_08AFA790_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFA790_1, 0x4)
    GT_MEMBER(Ptr<Object_08AFA790_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08AFA790_1_0, 0x44) {
    GT_STRUCT_BEGIN(Object_08AFA790_1_0, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08AFA7E0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFA7E0, 0xe4)
    GT_MEMBER(Object_08B5284C, picture, 0x2c);
};

GT_STRUCT(Object_08AFA7E8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFA7E8, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08AFA7E8>, f4, 0x4);
};

GT_STRUCT(Object_08AFA874, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFA874, 0xe4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08AFA874>, width, 0x4);
    GT_MEMBER(u32, height, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, area_first, 0x10);
    GT_MEMBER(u32, area_second, 0x14);
    GT_MEMBER(u32, area_third, 0x18);
    GT_MEMBER(u32, area_fourth, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_08B5284C, part, 0x2c);
};

GT_STRUCT(Object_08AFA88C, 0xe0) {
    GT_STRUCT_BEGIN(Object_08AFA88C, 0xe0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, x, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08AFA974_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08AFA974_1, 0x14)
    GT_MEMBER(u32, block, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, x, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08AFAA28, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFAA28, 0xe4)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, height, 0x8);
    GT_MEMBER(Object_08B5284C, picture, 0x2c);
};

GT_STRUCT(Object_08AFAAAC, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFAAAC, 0xc)
    GT_MEMBER(u32, width, 0x4);
    GT_MEMBER(u32, height, 0x8);
};

GT_STRUCT(Object_08AFAB1C, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFAB1C, 0xe4)
    GT_MEMBER(u32, area_x, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, area_width, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Object_08B5284C, picture, 0x2c);
};

GT_STRUCT(Object_08AFABF4_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08AFABF4_1, 0x14)
    GT_MEMBER(Ptr<Object_08B5284C>, picture, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, lower, 0xc);
    GT_MEMBER(u32, upper, 0x10);
};

GT_STRUCT(Object_08AFAC58, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFAC58, 0xc)
    GT_MEMBER(Ptr<Object_08AFAC58_table>, table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AFAC58_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08AFAC58_table, 0x38)
    GT_MEMBER(u32, callback, 0x34);
};

GT_STRUCT(Object_08AFAC7C, 0x0) {
    GT_STRUCT_BEGIN(Object_08AFAC7C, 0x0)
};

GT_STRUCT(Object_08AFACCC, 0xe4) {
    GT_STRUCT_BEGIN(Object_08AFACCC, 0xe4)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B5284C, f2C, 0x2c);
};

GT_STRUCT(Object_08AFB068, 0x28) {
    GT_STRUCT_BEGIN(Object_08AFB068, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08AFBCD8, 0x51) {
    GT_STRUCT_BEGIN(Object_08AFBCD8, 0x51)
    GT_MEMBER(u8, identity_loaded, 0x50);
};

GT_STRUCT(Object_08AFBD10, 0x51) {
    GT_STRUCT_BEGIN(Object_08AFBD10, 0x51)
    GT_MEMBER(u8, identity_loaded, 0x50);
};

GT_STRUCT(Object_08AFBDB0, 0x20) {
    GT_STRUCT_BEGIN(Object_08AFBDB0, 0x20)
    GT_MEMBER(u16, record_count, 0x16);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AFBDB0_a, 0x10) {
    GT_STRUCT_BEGIN(Object_08AFBDB0_a, 0x10)
    GT_MEMBER(u16, fE, 0xe);
};

GT_STRUCT(Object_08AFBDB0_a_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08AFBDB0_a_v2, 0x10)
    GT_MEMBER(u16, fE, 0xe);
};

GT_STRUCT(Object_08AFBDB0_b, 0x10) {
    GT_STRUCT_BEGIN(Object_08AFBDB0_b, 0x10)
    GT_MEMBER(u16, fE, 0xe);
};

GT_STRUCT(Object_08AFBDB0_b_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08AFBDB0_b_v2, 0x10)
    GT_MEMBER(u16, fE, 0xe);
};

GT_STRUCT(Object_08AFBDB0_entry, 0xe) {
    GT_STRUCT_BEGIN(Object_08AFBDB0_entry, 0xe)
    GT_MEMBER(u8, flags, 0xd);
};

GT_STRUCT(Object_08AFBDB0_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFBDB0_record, 0x4)
    GT_MEMBER(Ptr<u8>, name, 0x0);
};

GT_STRUCT(Object_08AFC484, 0x20) {
    GT_STRUCT_BEGIN(Object_08AFC484, 0x20)
    GT_MEMBER(Ptr<Object_08AFC484_vtable>, method_table, 0x0);
    GT_MEMBER(u32, width, 0x18);
    GT_MEMBER(u32, height, 0x1c);
};

GT_STRUCT(Object_08AFC484_vtable, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AFC484_vtable, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AFC784, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFC784, 0x4)
    GT_MEMBER(u8, byte0, 0x0);
    GT_MEMBER(u8, byte1, 0x1);
    GT_MEMBER(u8, byte2, 0x2);
    GT_MEMBER(u8, byte3, 0x3);
};

GT_STRUCT(Object_08AFC7C8, 0x20) {
    GT_STRUCT_BEGIN(Object_08AFC7C8, 0x20)
    GT_MEMBER(u16, entry_count, 0x16);
    GT_MEMBER(u32, entries, 0x1c);
};

GT_STRUCT(Object_08AFC7C8_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFC7C8_entry, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08AFC7C8_target, 0xe) {
    GT_STRUCT_BEGIN(Object_08AFC7C8_target, 0xe)
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08AFC88C, 0x50) {
    GT_STRUCT_BEGIN(Object_08AFC88C, 0x50)
    GT_MEMBER(Ptr<Object_08AFC7C8>, child, 0x4c);
};

GT_STRUCT(Object_08AFC8D0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFC8D0, 0x8)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AFC8D0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFC8D0_1, 0x8)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AFC92C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFC92C, 0x8)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AFC92C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFC92C_1, 0x8)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AFC970, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFC970, 0x4)
    GT_MEMBER(u32, tag, 0x0);
};

GT_STRUCT(Object_08AFC99C, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFC99C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AFCC7C_0, 0x1c8) {
    GT_STRUCT_BEGIN(Object_08AFCC7C_0, 0x1c8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AFCC7C_first_clear_entries, 0x1c8) {
    GT_STRUCT_BEGIN(Object_08AFCC7C_first_clear_entries, 0x1c8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, fF0, 0xf0);
};

GT_STRUCT(Object_08AFCC7C_group, 0x4c8) {
    GT_STRUCT_BEGIN(Object_08AFCC7C_group, 0x4c8)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Object_08AFCC7C_first_clear_entries, f38, 0x38);
    GT_MEMBER(Object_08AFCC7C_first_clear_entries, f200, 0x200);
};

GT_STRUCT(Object_08AFCC7C, 0x7ea8) {
    GT_STRUCT_BEGIN(Object_08AFCC7C, 0x7ea8)
    GT_MEMBER(Object_08AFCC7C_0[64], f0, 0x0);
    GT_MEMBER(u8, f7330, 0x7330);
    GT_MEMBER(Object_08AFCC7C_group, group, 0x7338);
    GT_MEMBER(u32, f7CC8, 0x7cc8);
    GT_MEMBER(u32, f7CCC, 0x7ccc);
    GT_MEMBER(u32, f7CD0, 0x7cd0);
    GT_MEMBER(u32, f7CD8, 0x7cd8);
    GT_MEMBER(Object_08AFCC7C_first_clear_entries, f7CE0, 0x7ce0);
};

GT_STRUCT(Object_08AFCD58_0, 0x1c8) {
    GT_STRUCT_BEGIN(Object_08AFCD58_0, 0x1c8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AFCD58_first_clear_entries, 0x1c8) {
    GT_STRUCT_BEGIN(Object_08AFCD58_first_clear_entries, 0x1c8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, fF0, 0xf0);
};

GT_STRUCT(Object_08AFCD58_group, 0x4c8) {
    GT_STRUCT_BEGIN(Object_08AFCD58_group, 0x4c8)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Object_08AFCD58_first_clear_entries, f38, 0x38);
    GT_MEMBER(Object_08AFCD58_first_clear_entries, f200, 0x200);
};

GT_STRUCT(Object_08AFCD58, 0x7ea8) {
    GT_STRUCT_BEGIN(Object_08AFCD58, 0x7ea8)
    GT_MEMBER(Object_08AFCD58_0[64], f0, 0x0);
    GT_MEMBER(u8, f7330, 0x7330);
    GT_MEMBER(Object_08AFCD58_group, group, 0x7338);
    GT_MEMBER(u32, f7CC8, 0x7cc8);
    GT_MEMBER(u32, f7CCC, 0x7ccc);
    GT_MEMBER(u32, f7CD0, 0x7cd0);
    GT_MEMBER(u32, f7CD8, 0x7cd8);
    GT_MEMBER(Object_08AFCD58_first_clear_entries, f7CE0, 0x7ce0);
};

GT_STRUCT(Object_08AFCE6C, 0x18) {
    GT_STRUCT_BEGIN(Object_08AFCE6C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AFCE94, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AFCE94, 0x1c)
    GT_MEMBER(Ptr<Object_08AFCE94_1>, source, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, left, 0xc);
    GT_MEMBER(u32, top, 0x10);
    GT_MEMBER(float, width, 0x14);
    GT_MEMBER(float, height, 0x18);
};

GT_STRUCT(Object_08AFCE94_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08AFCE94_1, 0x20)
    GT_MEMBER(Ptr<Object_08AFCED4_table>, table, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, x, 0x8);
    GT_MEMBER(u32, left, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, width, 0x18);
    GT_MEMBER(u32, height, 0x1c);
};

GT_STRUCT(Object_08AFCED4_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08AFCED4_table, 0x38)
    GT_MEMBER(u32, callback, 0x34);
};

GT_STRUCT(Object_08AFCFAC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AFCFAC, 0x1c)
    GT_MEMBER(Ptr<Object_08AFCFAC_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AFCFAC_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08AFCFAC_1, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AFCFEC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AFCFEC, 0x1c)
    GT_MEMBER(Ptr<Object_08AFCFEC_first_object>, f0, 0x0);
    GT_MEMBER(u32, width, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AFCFEC_first_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFCFEC_first_object, 0xc)
    GT_MEMBER(Ptr<Object_08AFCFEC_table>, table, 0x0);
    GT_MEMBER(u32, width, 0x4);
    GT_MEMBER(u32, height, 0x8);
};

GT_STRUCT(Object_08AFCFEC_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08AFCFEC_table, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AFD06C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AFD06C, 0x1c)
    GT_MEMBER(Ptr<Object_08AFD06C_again>, f0, 0x0);
    GT_MEMBER(u32, width, 0x4);
    GT_MEMBER(u32, height, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AFD06C_again, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFD06C_again, 0xc)
    GT_MEMBER(Ptr<Object_08AFD06C_answer>, answer, 0x0);
    GT_MEMBER(u32, width, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AFD06C_answer, 0x38) {
    GT_STRUCT_BEGIN(Object_08AFD06C_answer, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AFD0EC, 0x74) {
    GT_STRUCT_BEGIN(Object_08AFD0EC, 0x74)
    GT_MEMBER(u8, is_non_identity, 0x0);
    GT_MEMBER(Object_08AFCE94, first_source, 0x4);
    GT_MEMBER(Object_08AFCE94, second_source, 0x20);
    GT_MEMBER(Object_08AFCE94, third_source, 0x3c);
    GT_MEMBER(Object_08AFCE94, fourth_source, 0x58);
};

GT_STRUCT(Object_08AFD2A4, 0x74) {
    GT_STRUCT_BEGIN(Object_08AFD2A4, 0x74)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_08AFCE94, f4, 0x4);
    GT_MEMBER(Object_08AFCE94, f20, 0x20);
    GT_MEMBER(Object_08AFCE94, f3C, 0x3c);
    GT_MEMBER(Object_08AFCE94, f58, 0x58);
};

GT_STRUCT(Object_08AFD45C, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFD45C, 0x8)
    GT_MEMBER(Ptr<Object_08B52730>, cells, 0x0);
    GT_MEMBER(u16, column_count, 0x4);
    GT_MEMBER(u16, row_count, 0x6);
};

GT_STRUCT(Object_08AFD524_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08AFD524_1, 0x0)
};

GT_STRUCT(Object_08AFD67C, 0xf0) {
    GT_STRUCT_BEGIN(Object_08AFD67C, 0xf0)
    GT_MEMBER(u32, rotation_x, 0x0);
    GT_MEMBER(u32, rotation_y, 0x4);
    GT_MEMBER(u32, rotation_z, 0x8);
    GT_MEMBER(u32, rotation_w, 0xc);
    GT_MEMBER(u32, previous_rotation_x, 0x10);
    GT_MEMBER(u32, previous_rotation_y, 0x14);
    GT_MEMBER(u32, previous_rotation_z, 0x18);
    GT_MEMBER(u32, previous_rotation_w, 0x1c);
    GT_MEMBER(Object_08BAE2B0, position, 0x20);
    GT_MEMBER(u32, position_x, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, delta_x, 0x50);
    GT_MEMBER(float, delta_y, 0x54);
    GT_MEMBER(float, delta_z, 0x58);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(Object_08C45E6C, box_min, 0x98);
    GT_MEMBER(Object_08C45E58, box_max, 0xa4);
    GT_MEMBER(Vector4, fB0, 0xb0);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(Ptr<Object_08B00484_1>, pool, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u16, fE0, 0xe0);
    GT_MEMBER(u16, flags, 0xe2);
    GT_MEMBER(u16, fE6, 0xe6);
    GT_MEMBER(s16, fE8, 0xe8);
    GT_MEMBER(u16, fEA, 0xea);
    GT_MEMBER(u16, fEC, 0xec);
};

GT_STRUCT(Object_08AFD67C_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08AFD67C_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AFD67C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFD67C_entry, 0x8)
    GT_MEMBER(Ptr<Vector4>, low, 0x0);
    GT_MEMBER(Ptr<Vector3>, high, 0x4);
};

GT_STRUCT(Object_08AFD748_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFD748_1, 0x4)
    GT_MEMBER(Ptr<Object_08AFD748_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08AFD748_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFD748_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AFD7B0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08AFD7B0, 0xdc)
    GT_MEMBER(Object_08BAE2B0, f80, 0x80);
    GT_MEMBER(Ptr<Object_08AFD7B0_points>, points, 0xd8);
};

GT_STRUCT(Object_08AFD7B0_points, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AFD7B0_points, 0x1c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, y0, 0x4);
    GT_MEMBER(float, z0, 0x8);
    GT_MEMBER(float, x1, 0x10);
    GT_MEMBER(float, y1, 0x14);
    GT_MEMBER(float, z1, 0x18);
};

GT_STRUCT(Object_08AFD994_1, 0x120) {
    GT_STRUCT_BEGIN(Object_08AFD994_1, 0x120)
    GT_MEMBER(Object_089AFA10_2, record_array, 0x0);
    GT_MEMBER(Object_089AFA10_2, node_array, 0x60);
    GT_MEMBER(Object_089AFA10_2, constraints, 0xc8);
};

GT_STRUCT(Object_08AFD994_1_14, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFD994_1_14, 0x4)
    GT_MEMBER(Ptr<Object_08AFD67C>, f0, 0x0);
};

GT_STRUCT(Object_08AFD994_1_74, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFD994_1_74, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AFD994_1_90, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFD994_1_90, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AFDA58_source, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFDA58_source, 0x8)
    GT_MEMBER(Ptr<Vector4>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_08AFDCD8_extent, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFDCD8_extent, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08AFDCD8_placed, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFDCD8_placed, 0x8)
    GT_MEMBER(Ptr<Vector4>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_08AFE0C4_group, 0x200) {
    GT_STRUCT_BEGIN(Object_08AFE0C4_group, 0x200)
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_08AFE0C4_object, 0x34) {
    GT_STRUCT_BEGIN(Object_08AFE0C4_object, 0x34)
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
};

GT_STRUCT(Object_08AFE0C4_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFE0C4_record, 0x4)
    GT_MEMBER(Ptr<Vector4>, normal, 0x0);
};

GT_STRUCT(Object_08AFE3F8_a, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AFE3F8_a, 0x1c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08AFEA94_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AFEA94_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AFEAB8_result_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFEAB8_result_high, 0x8)
    GT_MEMBER(Ptr<Vector4>, pair_low, 0x0);
    GT_MEMBER(Ptr<Vector3>, pair_high, 0x4);
};

GT_STRUCT(Object_08AFEB98_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFEB98_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, angular_velocity_z, 0x8);
};

GT_STRUCT(Object_08AFEC54_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AFEC54_1, 0x18)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
    GT_MEMBER(Object_08BAE2B0, fC, 0xc);
};

GT_STRUCT(Object_08AFED50_first_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_first_high, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AFED50_fourth_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_fourth_high, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AFED50_level1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_level1, 0x8)
    GT_MEMBER(float, scale, 0x0);
    GT_MEMBER(Ptr<Object_08AFED50_level2>, next, 0x4);
};

GT_STRUCT(Object_08AFED50_level2, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_level2, 0x8)
    GT_MEMBER(Ptr<Object_08AFED50_level3>, next, 0x0);
    GT_MEMBER(Ptr<float>, vector, 0x4);
};

GT_STRUCT(Object_08AFED50_level3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_level3, 0x8)
    GT_MEMBER(Ptr<Object_08AFED50_level4>, next, 0x0);
    GT_MEMBER(Ptr<Object_08AFED50_level3_4>, scale_vector_pair, 0x4);
};

GT_STRUCT(Object_08AFED50_level3_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_level3_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08AFED50_level4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_level4, 0x8)
    GT_MEMBER(Ptr<float>, vector, 0x0);
    GT_MEMBER(Ptr<Object_08AFED50_level4_4>, scale_vector_pair, 0x4);
};

GT_STRUCT(Object_08AFED50_level4_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_level4_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08AFED50_made1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_made1, 0x8)
    GT_MEMBER(Ptr<float>, vector, 0x0);
    GT_MEMBER(Ptr<Object_08AFED50_made1_4>, scale_vector_pair, 0x4);
};

GT_STRUCT(Object_08AFED50_made1_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_made1_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08AFED50_made2, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_made2, 0x8)
    GT_MEMBER(Ptr<float>, vector, 0x0);
    GT_MEMBER(Ptr<Object_08AFED50_made2_4>, scale_vector_pair, 0x4);
};

GT_STRUCT(Object_08AFED50_made2_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_made2_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08AFED50_made3, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_made3, 0x8)
    GT_MEMBER(Ptr<float>, vector, 0x0);
    GT_MEMBER(Ptr<Object_08AFED50_made3_4>, scale_vector_pair, 0x4);
};

GT_STRUCT(Object_08AFED50_made3_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_made3_4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08AFED50_rel_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_rel_high, 0x8)
    GT_MEMBER(float, scale, 0x0);
    GT_MEMBER(Ptr<float>, vector, 0x4);
};

GT_STRUCT(Object_08AFED50_second_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_second_high, 0x8)
    GT_MEMBER(u32, first_quaternion, 0x0);
    GT_MEMBER(u32, second_quaternion, 0x4);
};

GT_STRUCT(Object_08AFED50_third_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFED50_third_high, 0x8)
    GT_MEMBER(u32, first_quaternion, 0x0);
    GT_MEMBER(u32, second_quaternion, 0x4);
};

GT_STRUCT(Object_08AFF62C, 0xec) {
    GT_STRUCT_BEGIN(Object_08AFF62C, 0xec)
    GT_MEMBER(Object_08BAE2B0, f38, 0x38);
    GT_MEMBER(Object_08BAE2B0, f44, 0x44);
    GT_MEMBER(Object_08BAE2B0, f50, 0x50);
    GT_MEMBER(Ptr<Object_08AFF62C_holder>, fD8, 0xd8);
    GT_MEMBER(u16, fE2, 0xe2);
    GT_MEMBER(s16, fE8, 0xe8);
};

GT_STRUCT(Object_08AFF62C_first, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFF62C_first, 0x8)
    GT_MEMBER(float, scale, 0x0);
    GT_MEMBER(Ptr<float>, vector, 0x4);
};

GT_STRUCT(Object_08AFF62C_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFF62C_high, 0x8)
    GT_MEMBER(Ptr<Object_08AFF62C_first>, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
};

GT_STRUCT(Object_08AFF62C_holder, 0x64) {
    GT_STRUCT_BEGIN(Object_08AFF62C_holder, 0x64)
    GT_MEMBER(float, scale, 0x60);
};

GT_STRUCT(Object_08AFF7E0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AFF7E0_1, 0x10)
    GT_MEMBER(float, transformed_vector, 0x0);
};

GT_STRUCT(Object_08AFF7E0_5, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFF7E0_5, 0xc)
    GT_MEMBER(u32, pos_x, 0x0);
    GT_MEMBER(u32, pos_y, 0x4);
    GT_MEMBER(u32, pos_z, 0x8);
};

GT_STRUCT(Object_08AFF7E0_block, 0x200) {
    GT_STRUCT_BEGIN(Object_08AFF7E0_block, 0x200)
    GT_MEMBER(u32, size, 0x1fc);
};

GT_STRUCT(Object_08AFF7E0_factors_low, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFF7E0_factors_low, 0x8)
    GT_MEMBER(Ptr<Vector4>, f0, 0x0);
    GT_MEMBER(Ptr<Vector4>, right, 0x4);
};

GT_STRUCT(Object_08AFF7E0_turned_high, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFF7E0_turned_high, 0x8)
    GT_MEMBER(Ptr<float>, first_vector, 0x0);
    GT_MEMBER(Ptr<float>, second_vector, 0x4);
};

GT_STRUCT(Object_08AFFA70_second_entry, 0x200) {
    GT_STRUCT_BEGIN(Object_08AFFA70_second_entry, 0x200)
    GT_MEMBER(u32, kind, 0x0);
};

GT_STRUCT(Object_08AFFA70_table, 0x47c) {
    GT_STRUCT_BEGIN(Object_08AFFA70_table, 0x47c)
    GT_MEMBER(u16, second_count, 0x7e);
    GT_MEMBER(Object_08AFFA70_second_entry, second_entry, 0x27c);
};

GT_STRUCT(Object_08AFFA70_table_of_first, 0x80) {
    GT_STRUCT_BEGIN(Object_08AFFA70_table_of_first, 0x80)
    GT_MEMBER(u16, first_count, 0x7e);
};

GT_STRUCT(Object_08AFFCF4_source, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFFCF4_source, 0x8)
    GT_MEMBER(Ptr<float>, input_vector, 0x0);
    GT_MEMBER(Ptr<Vector4>, output_vector, 0x4);
};

GT_STRUCT(Object_08AFFECC_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFFECC_holder, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AFFECC_vector>, vector, 0x4);
};

GT_STRUCT(Object_08AFFECC_previous, 0x8) {
    GT_STRUCT_BEGIN(Object_08AFFECC_previous, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08AFFECC_vector, 0x4) {
    GT_STRUCT_BEGIN(Object_08AFFECC_vector, 0x4)
    GT_MEMBER(Ptr<Vector3>, source_vector, 0x0);
};

}  // namespace gt::game
