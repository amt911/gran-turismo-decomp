// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C100A0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C100A0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C100F8, 0x0) {
    GT_STRUCT_BEGIN(Object_08C100F8, 0x0)
};

GT_STRUCT(Object_08C10100, 0x34) {
    GT_STRUCT_BEGIN(Object_08C10100, 0x34)
    GT_MEMBER(Object_08A0AF00, f20, 0x20);
};

GT_STRUCT(Object_08C10108, 0x0) {
    GT_STRUCT_BEGIN(Object_08C10108, 0x0)
};

GT_STRUCT(Object_08C10110, 0x34) {
    GT_STRUCT_BEGIN(Object_08C10110, 0x34)
    GT_MEMBER(Object_08A0AF00, f20, 0x20);
};

GT_STRUCT(Object_08C10118, 0x0) {
    GT_STRUCT_BEGIN(Object_08C10118, 0x0)
};

GT_STRUCT(Object_08C10120, 0x34) {
    GT_STRUCT_BEGIN(Object_08C10120, 0x34)
    GT_MEMBER(Object_08A0AF00, f20, 0x20);
};

GT_STRUCT(Object_08C10128, 0x0) {
    GT_STRUCT_BEGIN(Object_08C10128, 0x0)
};

GT_STRUCT(Object_08C101F4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C101F4, 0x24)
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08C101FC, 0x28) {
    GT_STRUCT_BEGIN(Object_08C101FC, 0x28)
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08C10204, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C10204, 0x2c)
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08C1020C, 0x30) {
    GT_STRUCT_BEGIN(Object_08C1020C, 0x30)
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08C10214_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08C10214_member, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C10214, 0x34) {
    GT_STRUCT_BEGIN(Object_08C10214, 0x34)
    GT_MEMBER(Object_08C10214_member, f20, 0x20);
};

GT_STRUCT(Object_08C10228, 0x34) {
    GT_STRUCT_BEGIN(Object_08C10228, 0x34)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08C10238_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08C10238_member, 0x14)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C10238, 0x34) {
    GT_STRUCT_BEGIN(Object_08C10238, 0x34)
    GT_MEMBER(Object_08C10238_member, f20, 0x20);
};

GT_STRUCT(Object_08C1024C_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1024C_member, 0x14)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C1024C, 0x34) {
    GT_STRUCT_BEGIN(Object_08C1024C, 0x34)
    GT_MEMBER(Object_08C1024C_member, f20, 0x20);
};

GT_STRUCT(Object_08C10260, 0x8) {
    GT_STRUCT_BEGIN(Object_08C10260, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C10644_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10644_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C108DC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C108DC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C10974, 0x10) {
    GT_STRUCT_BEGIN(Object_08C10974, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C10998_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C10998_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C109B4, 0x10) {
    GT_STRUCT_BEGIN(Object_08C109B4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C109D0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C109D0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C10A58, 0x24) {
    GT_STRUCT_BEGIN(Object_08C10A58, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C10A58_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10A58_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C10A58_answer, 0x14) {
    GT_STRUCT_BEGIN(Object_08C10A58_answer, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C10A58_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10A58_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C10A58_first_this, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10A58_first_this, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C10A58_second_this, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10A58_second_this, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C10B60, 0x24) {
    GT_STRUCT_BEGIN(Object_08C10B60, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C10B60_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10B60_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C10B60_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C10B60_4, 0x8)
    GT_MEMBER(Object_08A03ED8_1, f4, 0x4);
};

GT_STRUCT(Object_08C10B60_at1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10B60_at1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C10B60_at2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C10B60_at2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C10C38, 0x8) {
    GT_STRUCT_BEGIN(Object_08C10C38, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C10D98_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C10D98_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C11318_source_assign_part, 0x60) {
    GT_STRUCT_BEGIN(Object_08C11318_source_assign_part, 0x60)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C10EE8, 0x80) {
    GT_STRUCT_BEGIN(Object_08C10EE8, 0x80)
    GT_MEMBER(u32[7], f4, 0x4);
    GT_MEMBER(Object_08C11318_source_assign_part, f20, 0x20);
};

GT_STRUCT(Object_08C11A30_result, 0x60) {
    GT_STRUCT_BEGIN(Object_08C11A30_result, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[7], f4, 0x4);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08C10EE8_2, 0x60) {
    GT_STRUCT_BEGIN(Object_08C10EE8_2, 0x60)
    GT_MEMBER(Object_08C11A30_result[1], f0, 0x0);
};

GT_STRUCT(Object_08C11138_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C11138_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C111CC_1_4, 0x60) {
    GT_STRUCT_BEGIN(Object_08C111CC_1_4, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08C111CC_1, 0x64) {
    GT_STRUCT_BEGIN(Object_08C111CC_1, 0x64)
    GT_MEMBER(Object_08C111CC_1_4[1], f4, 0x4);
};

GT_STRUCT(Object_08C111CC_from, 0x14) {
    GT_STRUCT_BEGIN(Object_08C111CC_from, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C111CC_source, 0x60) {
    GT_STRUCT_BEGIN(Object_08C111CC_source, 0x60)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08C111CC_to, 0x14) {
    GT_STRUCT_BEGIN(Object_08C111CC_to, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C11600_from, 0x60) {
    GT_STRUCT_BEGIN(Object_08C11600_from, 0x60)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08C11600_source, 0x54) {
    GT_STRUCT_BEGIN(Object_08C11600_source, 0x54)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08C11600_to, 0x60) {
    GT_STRUCT_BEGIN(Object_08C11600_to, 0x60)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08C11D08, 0x10) {
    GT_STRUCT_BEGIN(Object_08C11D08, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE6244>, fC, 0xc);
};

GT_STRUCT(Object_08C12008, 0x0) {
    GT_STRUCT_BEGIN(Object_08C12008, 0x0)
};

GT_STRUCT(Object_08C12010, 0x0) {
    GT_STRUCT_BEGIN(Object_08C12010, 0x0)
};

GT_STRUCT(Object_08C12018, 0x0) {
    GT_STRUCT_BEGIN(Object_08C12018, 0x0)
};

GT_STRUCT(Object_08C1227C, 0x140) {
    GT_STRUCT_BEGIN(Object_08C1227C, 0x140)
    GT_MEMBER(float, f13C, 0x13c);
};

GT_STRUCT(Object_08C12584_1, 0x5) {
    GT_STRUCT_BEGIN(Object_08C12584_1, 0x5)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C125E0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C125E0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C13080, 0x24) {
    GT_STRUCT_BEGIN(Object_08C13080, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C13080_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13080_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13080_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13080_second_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13080_selected, 0x14) {
    GT_STRUCT_BEGIN(Object_08C13080_selected, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C13080_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13080_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13170, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C13170, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C13170_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13170_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13230, 0x14) {
    GT_STRUCT_BEGIN(Object_08C13230, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C13230_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C13230_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1344C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1344C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13628, 0x24) {
    GT_STRUCT_BEGIN(Object_08C13628, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C13628_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13628_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13628_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13628_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13628_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13628_second, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1370C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C1370C, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C1370C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1370C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C137D4_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C137D4_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C137D4_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C137D4_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C13880_gap, 0x8) {
    GT_STRUCT_BEGIN(Object_08C13880_gap, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Object_08BEF140, f4, 0x4);
};

GT_STRUCT(Object_08C13A68, 0x10) {
    GT_STRUCT_BEGIN(Object_08C13A68, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089E8408_current>, fC, 0xc);
};

GT_STRUCT(Object_08C13D88, 0x28) {
    GT_STRUCT_BEGIN(Object_08C13D88, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C13D90, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C13D90, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C13D98, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C13D98, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C13DA4, 0x30) {
    GT_STRUCT_BEGIN(Object_08C13DA4, 0x30)
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08C13DAC, 0x34) {
    GT_STRUCT_BEGIN(Object_08C13DAC, 0x34)
    GT_MEMBER(float, f30, 0x30);
};

GT_STRUCT(Object_08C13E78, 0x8) {
    GT_STRUCT_BEGIN(Object_08C13E78, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C13EC0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C13EC0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1433C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1433C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C14490_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C14490_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C145E4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C145E4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C147EC, 0x64) {
    GT_STRUCT_BEGIN(Object_08C147EC, 0x64)
    GT_MEMBER(u16, f62, 0x62);
};

GT_STRUCT(Object_08C147F8, 0x64) {
    GT_STRUCT_BEGIN(Object_08C147F8, 0x64)
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08C1480C, 0x64) {
    GT_STRUCT_BEGIN(Object_08C1480C, 0x64)
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08C14818, 0x64) {
    GT_STRUCT_BEGIN(Object_08C14818, 0x64)
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08C1482C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1482C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C14850_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C14850_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1486C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1486C, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C14964, 0x8) {
    GT_STRUCT_BEGIN(Object_08C14964, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C150A4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C150A4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C151A8_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08C151A8_adjusted, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C151A8_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C151A8_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C151A8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C151A8_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1530C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C1530C, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(s32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(s32, f28, 0x28);
};

GT_STRUCT(Object_08C153C8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C153C8, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C154EC, 0x24) {
    GT_STRUCT_BEGIN(Object_08C154EC, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C155C4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C155C4, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C155C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C155C4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C155C4_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C155C4_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C159E4_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C159E4_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C15B68_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C15B68_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C15B68_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C15B68_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C15C70_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C15C70_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C15E8C_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C15E8C_1, 0x2c)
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
};

GT_STRUCT(Object_08C15E8C_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C15E8C_2, 0x2c)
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
};

GT_STRUCT(Object_08C15F9C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C15F9C, 0x10)
    GT_MEMBER(u32[1], f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08C15FE4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C15FE4, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C15FE4_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C15FE4_2, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C160CC_prefix_end, 0x58) {
    GT_STRUCT_BEGIN(Object_08C160CC_prefix_end, 0x58)
    GT_MEMBER(Object_08C15FE4_2, f2C, 0x2c);
};

GT_STRUCT(Object_08C16984_e, 0x20) {
    GT_STRUCT_BEGIN(Object_08C16984_e, 0x20)
    GT_MEMBER(Object_08C15F9C, f10, 0x10);
};

GT_STRUCT(Object_08C16B9C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C16B9C, 0x2c)
    GT_MEMBER(Object_08A15800_1, f0, 0x0);
};

GT_STRUCT(Object_08C174D4_vector_copy, 0xc) {
    GT_STRUCT_BEGIN(Object_08C174D4_vector_copy, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C178B0_2, 0x4c) {
    GT_STRUCT_BEGIN(Object_08C178B0_2, 0x4c)
    GT_MEMBER(Ptr<Object_08C15F9C>, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08C178B0_last_word, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C178B0_last_word, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C18CE4, 0x12c) {
    GT_STRUCT_BEGIN(Object_08C18CE4, 0x12c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u8, f10C, 0x10c);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(u8, f128, 0x128);
};

GT_STRUCT(Object_08C18D28, 0x4) {
    GT_STRUCT_BEGIN(Object_08C18D28, 0x4)
    GT_MEMBER(Ptr<Object_08C18D28_following>, f0, 0x0);
};

GT_STRUCT(Object_08C18D28_following, 0x10) {
    GT_STRUCT_BEGIN(Object_08C18D28_following, 0x10)
    GT_MEMBER(Ptr<Object_08C18D28_following>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C18DDC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C18DDC_1, 0x10)
    GT_MEMBER(Ptr<Object_08C18DDC_1>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C1919C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1919C, 0x4)
    GT_MEMBER(Ptr<Object_08C1919C_0>, f0, 0x0);
};

GT_STRUCT(Object_08C1919C_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1919C_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1926C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1926C, 0x4)
    GT_MEMBER(Ptr<Object_08C1926C_0>, f0, 0x0);
};

GT_STRUCT(Object_08C1926C_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1926C_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C19348_rep, 0x10) {
    GT_STRUCT_BEGIN(Object_08C19348_rep, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08C193EC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C193EC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C194B8_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C194B8_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C194B8_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C194B8_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C194B8_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C194B8_self, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1984C_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1984C_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C19A58_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C19A58_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C19A58_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C19A58_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C19A58_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C19A58_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C19BEC, 0x18) {
    GT_STRUCT_BEGIN(Object_08C19BEC, 0x18)
    GT_MEMBER(Ptr<Object_08C19BEC_object>, f14, 0x14);
};

GT_STRUCT(Object_08C19BEC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C19BEC_object, 0x4)
    GT_MEMBER(Ptr<Object_08C19BEC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08C19BEC_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C19BEC_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C19C20, 0x18) {
    GT_STRUCT_BEGIN(Object_08C19C20, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C19CA4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C19CA4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C19CEC, 0x14) {
    GT_STRUCT_BEGIN(Object_08C19CEC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08C1A0C4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A0C4, 0x18)
    GT_MEMBER(Ptr<Object_08C1A0C4_member>, f14, 0x14);
};

GT_STRUCT(Object_08C1A0C4_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1A0C4_member, 0x4)
    GT_MEMBER(Ptr<Object_08C1A0C4_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08C1A0C4_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1A0C4_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1A0F0, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A0F0, 0x18)
    GT_MEMBER(Ptr<Object_08C1A0F0_object>, f14, 0x14);
};

GT_STRUCT(Object_08C1A0F0_answer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1A0F0_answer, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C1A0F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1A0F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08C1A0F0_answer>, f0, 0x0);
};

GT_STRUCT(Object_08C1A114, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A114, 0x18)
    GT_MEMBER(Ptr<Object_08C1A114_object>, f14, 0x14);
};

GT_STRUCT(Object_08C1A114_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1A114_object, 0x4)
    GT_MEMBER(Ptr<Object_08C1A114_table>, f0, 0x0);
};

GT_STRUCT(Object_08C1A114_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1A114_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C1A13C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A13C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A168, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A168, 0x18)
    GT_MEMBER(Ptr<Object_08C1A168_object>, f14, 0x14);
};

GT_STRUCT(Object_08C1A168_answer, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1A168_answer, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C1A168_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1A168_object, 0x4)
    GT_MEMBER(Ptr<Object_08C1A168_answer>, f0, 0x0);
};

GT_STRUCT(Object_08C1A18C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A18C, 0x18)
    GT_MEMBER(Ptr<Object_08C1A18C_object>, f14, 0x14);
};

GT_STRUCT(Object_08C1A18C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1A18C_object, 0x4)
    GT_MEMBER(Ptr<Object_08C1A18C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08C1A18C_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1A18C_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1A1B8, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A1B8, 0x18)
    GT_MEMBER(Ptr<Object_08C1A1B8_member>, f14, 0x14);
};

GT_STRUCT(Object_08C1A1B8_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1A1B8_member, 0x4)
    GT_MEMBER(Ptr<Object_08C1A1B8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08C1A1B8_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1A1B8_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1A1E4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A1E4, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A21C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A21C, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A254, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A254, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A28C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A28C, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A348, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C1A348, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08C1A39C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C1A39C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08C1A58C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A58C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A59C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A59C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A5A4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1A5A4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1A5EC, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1A5EC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08C1ABE0_slot, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1ABE0_slot, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1ADA0, 0x16) {
    GT_STRUCT_BEGIN(Object_08C1ADA0, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08C1ADA8, 0x16) {
    GT_STRUCT_BEGIN(Object_08C1ADA8, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08C1ADB0, 0x17) {
    GT_STRUCT_BEGIN(Object_08C1ADB0, 0x17)
    GT_MEMBER(u8, f16, 0x16);
};

GT_STRUCT(Object_08C1ADB8, 0x17) {
    GT_STRUCT_BEGIN(Object_08C1ADB8, 0x17)
    GT_MEMBER(u8, f16, 0x16);
};

GT_STRUCT(Object_08C1ADC0, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1ADC0, 0x18)
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_08C1ADC8, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1ADC8, 0x18)
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_08C1ADD0, 0x19) {
    GT_STRUCT_BEGIN(Object_08C1ADD0, 0x19)
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08C1ADD8, 0x19) {
    GT_STRUCT_BEGIN(Object_08C1ADD8, 0x19)
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08C1ADE0, 0x1a) {
    GT_STRUCT_BEGIN(Object_08C1ADE0, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_08C1ADE8, 0x1a) {
    GT_STRUCT_BEGIN(Object_08C1ADE8, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_08C1ADF0, 0x1b) {
    GT_STRUCT_BEGIN(Object_08C1ADF0, 0x1b)
    GT_MEMBER(u8, f1A, 0x1a);
};

GT_STRUCT(Object_08C1ADF8, 0x1b) {
    GT_STRUCT_BEGIN(Object_08C1ADF8, 0x1b)
    GT_MEMBER(u8, f1A, 0x1a);
};

GT_STRUCT(Object_08C1B394, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1B394, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08C1B6D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1B6D0, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08C1BE44, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1BE44, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1BE44_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1BE44_2, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
};

GT_STRUCT(Object_08C1C0A4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1C0A4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1C0A4_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1C0A4_2, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
};

GT_STRUCT(Object_08C1C0A4_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08C1C0A4_result, 0x0)
};

GT_STRUCT(Object_08C1C680, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1C680, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1C854_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1C854_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1C89C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1C89C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1C8F0_2, 0x3) {
    GT_STRUCT_BEGIN(Object_08C1C8F0_2, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08C1CA2C_1, 0x3) {
    GT_STRUCT_BEGIN(Object_08C1CA2C_1, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08C1CA2C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1CA2C_2, 0x4)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
};

GT_STRUCT(Object_08C1CC2C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1CC2C_1, 0x10)
    GT_MEMBER(Ptr<Object_08C1CC2C_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C1CE44_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1CE44_1, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08C1CE44_first, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1CE44_first, 0x8)
    GT_MEMBER(Ptr<Object_08B5F174>, f4, 0x4);
};

GT_STRUCT(Object_08C1CF0C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1CF0C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A4FC60>, f0, 0x0);
};

GT_STRUCT(Object_08C1D0C8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C1D0C8, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1D0DC, 0x59) {
    GT_STRUCT_BEGIN(Object_08C1D0DC, 0x59)
    GT_MEMBER(u8, f58, 0x58);
};

GT_STRUCT(Object_08C1D0E4, 0x59) {
    GT_STRUCT_BEGIN(Object_08C1D0E4, 0x59)
    GT_MEMBER(u8, f58, 0x58);
};

GT_STRUCT(Object_08C1D198, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1D198, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C1D204, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1D204, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1D6E0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1D6E0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1D728_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C1D728_1, 0x20)
    GT_MEMBER(Ptr<Object_08C1D728_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C1D728_1>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C1D7F8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1D7F8, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1D7F8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1D7F8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1D7F8_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1D7F8_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1DA0C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1DA0C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1DA98, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1DA98, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1DD98_current, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1DD98_current, 0x18)
    GT_MEMBER(Ptr<Object_08C1DD98_current_14>, f14, 0x14);
};

GT_STRUCT(Object_08C1DD98_current_14, 0x0) {
    GT_STRUCT_BEGIN(Object_08C1DD98_current_14, 0x0)
};

GT_STRUCT(Object_08C1DD98_head, 0x28) {
    GT_STRUCT_BEGIN(Object_08C1DD98_head, 0x28)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C1E04C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1E04C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1E108, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1E108, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1E150, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1E150, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1E150_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1E150_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1E150_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1E150_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1E370_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1E370_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1E458_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1E458_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1E4D8, 0x41) {
    GT_STRUCT_BEGIN(Object_08C1E4D8, 0x41)
    GT_MEMBER(u8, f40, 0x40);
};

GT_STRUCT(Object_08C1E4E0, 0x41) {
    GT_STRUCT_BEGIN(Object_08C1E4E0, 0x41)
    GT_MEMBER(u8, f40, 0x40);
};

GT_STRUCT(Object_08C1E594, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1E594, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C1E594_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1E594_object, 0x4)
    GT_MEMBER(Ptr<Object_08C1E594_table>, f0, 0x0);
};

GT_STRUCT(Object_08C1E594_table, 0x88) {
    GT_STRUCT_BEGIN(Object_08C1E594_table, 0x88)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08C1E5EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1E5EC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1E634_elements, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1E634_elements, 0x18)
    GT_MEMBER(Ptr<Object_08C1E634_elements_14>, f14, 0x14);
};

GT_STRUCT(Object_08C1E634_elements_14, 0x0) {
    GT_STRUCT_BEGIN(Object_08C1E634_elements_14, 0x0)
};

GT_STRUCT(Object_08C1E78C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1E78C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1E858_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1E858_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1E914, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1E914, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1EC60_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1EC60_1, 0x10)
    GT_MEMBER(Ptr<Object_08C1EC60_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C1EC60_1>, fC, 0xc);
};

GT_STRUCT(Object_08C1ECC0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1ECC0, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08C1ED4C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1ED4C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1ED4C_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1ED4C_2, 0x14)
    GT_MEMBER(s32, f10, 0x10);
};

GT_STRUCT(Object_08C1ED4C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1ED4C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1ED4C_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1ED4C_result, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1EEEC_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1EEEC_result, 0x18)
    GT_MEMBER(Ptr<Object_08A5D460>, f14, 0x14);
};

GT_STRUCT(Object_08C1F0C4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1F0C4, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1F298_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1F298_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1F4C8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1F4C8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1F510, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1F510, 0x8)
    GT_MEMBER(Ptr<Object_08C1F510_next>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C1F510>, f4, 0x4);
};

GT_STRUCT(Object_08C1F510_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1F510_next, 0x18)
    GT_MEMBER(Ptr<Object_08C1F510_next>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1F5E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1F5E8, 0x4)
    GT_MEMBER(Ptr<Object_08C1F5E8_table>, f0, 0x0);
};

GT_STRUCT(Object_08C1F5E8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1F5E8_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C1F624, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1F624, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1F634, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1F634, 0x4)
    GT_MEMBER(Ptr<Object_08C1F634_table>, f0, 0x0);
};

GT_STRUCT(Object_08C1F634_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1F634_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1F654, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1F654, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A905B4>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08A61DD4_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A726B0>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C1F65C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C1F65C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C1F664_1, 0x34) {
    GT_STRUCT_BEGIN(Object_08C1F664_1, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08C1F670, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1F670, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1F678_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08C1F678_1, 0x40)
    GT_MEMBER(Ptr<Object_08C1F678_target>, f3C, 0x3c);
};

GT_STRUCT(Object_08C1F678_target, 0x20) {
    GT_STRUCT_BEGIN(Object_08C1F678_target, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C1FB04_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1FB04_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C1FC00_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1FC00_1, 0x4)
    GT_MEMBER(Ptr<Object_08C1F654>, f0, 0x0);
};

GT_STRUCT(Object_08C1FC50_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1FC50_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1FC40, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1FC40, 0xc)
    GT_MEMBER(Object_08C1FC50_result[1], f0, 0x0);
};

GT_STRUCT(Object_08C1FC90_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1FC90_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1FC90_destination, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1FC90_destination, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C1FC90_slot, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1FC90_slot, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08C1FC40, fC, 0xc);
};

GT_STRUCT(Object_08C1FE90_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1FE90_object, 0x4)
    GT_MEMBER(Ptr<Object_08C1FE90_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08C1FE90_object_0, 0x74) {
    GT_STRUCT_BEGIN(Object_08C1FE90_object_0, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08C1FE90_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1FE90_second, 0x4)
    GT_MEMBER(Ptr<Object_08C1FE90_object>, f0, 0x0);
};

GT_STRUCT(Object_08C1FF70_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1FF70_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C1FFDC_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1FFDC_holder, 0x4)
    GT_MEMBER(Ptr<Object_08C1FFDC_object>, f0, 0x0);
};

GT_STRUCT(Object_08C1FFDC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C1FFDC_object, 0x4)
    GT_MEMBER(Ptr<Object_08C1FFDC_table>, f0, 0x0);
};

GT_STRUCT(Object_08C1FFDC_table, 0xec) {
    GT_STRUCT_BEGIN(Object_08C1FFDC_table, 0xec)
    GT_MEMBER(u32, fE8, 0xe8);
};

GT_STRUCT(mMenuGameObjectManager, 0x1b0) {
    GT_STRUCT_BEGIN(mMenuGameObjectManager, 0x1b0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A1A8C0>, f14, 0x14);
    GT_MEMBER(Object_08A1A8C0, f18, 0x18);
};

}  // namespace gt::game
