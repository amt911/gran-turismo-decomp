// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08AE0BAC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE0BAC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE0BAC_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE0BAC_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE1D6C_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE1D6C_3, 0xc)
    GT_MEMBER(s32, f4, 0x4);
};

GT_STRUCT(Object_08AE1EE4_state, 0x34) {
    GT_STRUCT_BEGIN(Object_08AE1EE4_state, 0x34)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08AE2160_entry, 0x3e) {
    GT_STRUCT_BEGIN(Object_08AE2160_entry, 0x3e)
    GT_MEMBER(s16, f3C, 0x3c);
};

GT_STRUCT(Object_08AE21E8_state_134, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE21E8_state_134, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE21E8_state, 0x13c) {
    GT_STRUCT_BEGIN(Object_08AE21E8_state, 0x13c)
    GT_MEMBER(u32, category_count, 0x28);
    GT_MEMBER(Object_08AE21E8_state_134[1], categories, 0x134);
};

GT_STRUCT(Object_08AE22E8_settings_34, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE22E8_settings_34, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE22E8_settings, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE22E8_settings, 0x3c)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_08AE22E8_settings_34[1], categories, 0x34);
};

GT_STRUCT(Object_08AE25BC_head, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE25BC_head, 0xc)
    GT_MEMBER(Ptr<Object_08AE25BC_head>, next, 0x4);
    GT_MEMBER(u32, is_valid, 0x8);
};

GT_STRUCT(Object_08AE2670, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2670, 0x9c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(s16, pan, 0x12);
    GT_MEMBER(u32, range, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(s16, sound, 0x22);
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08AE28A4, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE28A4, 0x9c)
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08AE28E0, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE28E0, 0x9c)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08AE2980, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2980, 0x9c)
    GT_MEMBER(u32, target, 0x98);
};

GT_STRUCT(Object_08AE29B0, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE29B0, 0x9c)
    GT_MEMBER(u32, handle, 0x98);
};

GT_STRUCT(Object_08AE29E4, 0x18) {
    GT_STRUCT_BEGIN(Object_08AE29E4, 0x18)
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AE29E4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE29E4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE2A6C, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2A6C, 0x9c)
    GT_MEMBER(s16, pan, 0x12);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08AE2B40, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2B40, 0x9c)
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08AE2B7C, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2B7C, 0x9c)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, handle, 0x98);
};

GT_STRUCT(Object_08AE2C08, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2C08, 0x9c)
    GT_MEMBER(u32, f98, 0x98);
};

GT_STRUCT(Object_08AE2C38, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2C38, 0x9c)
    GT_MEMBER(u32, handle, 0x98);
};

GT_STRUCT(Object_08AE2C68, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE2C68, 0x9c)
    GT_MEMBER(u32, handle, 0x98);
};

GT_STRUCT(Object_08AE2C98_result, 0x24) {
    GT_STRUCT_BEGIN(Object_08AE2C98_result, 0x24)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE2C98_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AE2C98_table, 0x2c)
    GT_MEMBER(Ptr<Object_08AE2C98_result>, records, 0x24);
    GT_MEMBER(u32, count, 0x28);
};

GT_STRUCT(Object_08AE2D38_manager, 0x44) {
    GT_STRUCT_BEGIN(Object_08AE2D38_manager, 0x44)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08AD8C18, f14, 0x14);
    GT_MEMBER(u32, records, 0x24);
    GT_MEMBER(Object_08AD8960_2, first_string, 0x28);
    GT_MEMBER(Object_08AD8C18, f2C, 0x2c);
    GT_MEMBER(u32, voices, 0x3c);
    GT_MEMBER(Object_08AD8960_2, second_string, 0x40);
};

GT_STRUCT(Object_08AE2EB4_object, 0x40) {
    GT_STRUCT_BEGIN(Object_08AE2EB4_object, 0x40)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, first_hook, 0x24);
    GT_MEMBER(u32, second_hook, 0x3c);
};

GT_STRUCT(Object_08AE2F08_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE2F08_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AE2F08_record>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE2F08_back, 0x24) {
    GT_STRUCT_BEGIN(Object_08AE2F08_back, 0x24)
    GT_MEMBER(Ptr<Object_08AE2F08_back>, next, 0x0);
    GT_MEMBER(Ptr<Object_08AE2F08_back>, prev, 0x4);
    GT_MEMBER(u32, is_valid, 0x8);
    GT_MEMBER(u32, in_use, 0xc);
    GT_MEMBER(Ptr<Object_08AE2A6C>, f10, 0x10);
    GT_MEMBER(Object_08AE2F08_record, f14, 0x14);
};

GT_STRUCT(Object_08AE2F08_source_head, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE2F08_source_head, 0x8)
    GT_MEMBER(Ptr<Object_08AE2F08_back>, f4, 0x4);
};

GT_STRUCT(Object_08AE2FE8_after, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE2FE8_after, 0x10)
    GT_MEMBER(Ptr<Object_08AE2FE8_after>, next, 0x0);
    GT_MEMBER(Ptr<Object_08AE2FE8_after>, after, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE3078, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AE3078, 0x4c)
    GT_MEMBER(Ptr<u8>, f48, 0x48);
};

GT_STRUCT(Object_08AE3084, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AE3084, 0x4c)
    GT_MEMBER(u32, base_offset, 0x48);
};

GT_STRUCT(Object_08AE3094, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AE3094, 0x4c)
    GT_MEMBER(Ptr<Object_08AE3094_cursor>, f48, 0x48);
};

GT_STRUCT(Object_08AE3094_cursor, 0x1) {
    GT_STRUCT_BEGIN(Object_08AE3094_cursor, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08AE30A8, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AE30A8, 0x4c)
    GT_MEMBER(u32, start_offset, 0x40);
    GT_MEMBER(u32, capacity, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08AE30C0, 0x1e) {
    GT_STRUCT_BEGIN(Object_08AE30C0, 0x1e)
    GT_MEMBER(s16, record_index, 0x1c);
};

GT_STRUCT(Object_08AE30E0, 0x1e) {
    GT_STRUCT_BEGIN(Object_08AE30E0, 0x1e)
    GT_MEMBER(s16, read_index, 0x1c);
};

GT_STRUCT(Object_08AE3110, 0x1e) {
    GT_STRUCT_BEGIN(Object_08AE3110, 0x1e)
    GT_MEMBER(s16, buffer_index, 0x1c);
};

GT_STRUCT(Object_08AE313C, 0x1e) {
    GT_STRUCT_BEGIN(Object_08AE313C, 0x1e)
    GT_MEMBER(s16, f1C, 0x1c);
};

GT_STRUCT(Object_08AE3158_result, 0x8c) {
    GT_STRUCT_BEGIN(Object_08AE3158_result, 0x8c)
    GT_MEMBER(Ptr<Object_08AE3158_result>, previous, 0x0);
    GT_MEMBER(Ptr<Object_08AE3158_result>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08AE3158>, owner, 0x10);
    GT_MEMBER(Ptr<Object_08AE3828_sound>, sound, 0x14);
    GT_MEMBER(u16, handle, 0x18);
    GT_MEMBER(u16, slot, 0x1a);
    GT_MEMBER(u16, tag, 0x1c);
    GT_MEMBER(u16, f1E, 0x1e);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u8, column, 0x3c);
    GT_MEMBER(u8, mode, 0x3d);
    GT_MEMBER(u16, count, 0x3e);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, length, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(float, scale, 0x50);
    GT_MEMBER(u8, f54, 0x54);
    GT_MEMBER(u8, f55, 0x55);
    GT_MEMBER(u16, f56, 0x56);
    GT_MEMBER(u16, f58, 0x58);
    GT_MEMBER(u8, f5A, 0x5a);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u8, f84, 0x84);
    GT_MEMBER(u8, f85, 0x85);
    GT_MEMBER(u8, f86, 0x86);
    GT_MEMBER(u8, f87, 0x87);
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_08AE3158, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AE3158, 0xa0)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08AE3914_owner>, owner, 0x10);
    GT_MEMBER(Object_08AE3158_result, owner_list, 0x14);
};

GT_STRUCT(Object_08AE3158_free_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE3158_free_list, 0x8)
    GT_MEMBER(Ptr<Object_08AE3158_result>, head, 0x4);
};

GT_STRUCT(Object_08AE3158_mode_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE3158_mode_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE34A8, 0x8c) {
    GT_STRUCT_BEGIN(Object_08AE34A8, 0x8c)
    GT_MEMBER(Ptr<Object_08AE34A8>, next, 0x0);
    GT_MEMBER(Ptr<Object_08AE34A8>, link, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(s16, record_reference, 0x18);
    GT_MEMBER(s16, record_id, 0x1a);
    GT_MEMBER(s16, entry_reference, 0x1c);
    GT_MEMBER(u32, callback, 0x28);
    GT_MEMBER(u32, count, 0x4c);
    GT_MEMBER(u8, busy_flag, 0x55);
    GT_MEMBER(u8, f84, 0x84);
    GT_MEMBER(u8, f85, 0x85);
    GT_MEMBER(u8, f86, 0x86);
    GT_MEMBER(u8, f87, 0x87);
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_08AE34A8_system, 0xb8) {
    GT_STRUCT_BEGIN(Object_08AE34A8_system, 0xb8)
    GT_MEMBER(Object_08AE34A8, f2C, 0x2c);
};

GT_STRUCT(Object_08AE3568, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE3568, 0x1c)
    GT_MEMBER(Ptr<Object_08AE34A8>, first_voice, 0x18);
};

GT_STRUCT(Object_08AE3678, 0x8c) {
    GT_STRUCT_BEGIN(Object_08AE3678, 0x8c)
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(Ptr<Object_08AE3708_current_entry>, current_entry, 0x10);
    GT_MEMBER(s16, f18, 0x18);
    GT_MEMBER(s16, message_id, 0x1a);
    GT_MEMBER(s16, buffer_id, 0x1c);
    GT_MEMBER(Ptr<s16>, id_pointer, 0x24);
    GT_MEMBER(u32, read_method, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, handler, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(s16, divisor, 0x3e);
    GT_MEMBER(u32, start_position, 0x40);
    GT_MEMBER(u32, length, 0x44);
    GT_MEMBER(u32, current_position, 0x48);
    GT_MEMBER(u32, clock, 0x4c);
    GT_MEMBER(float, time_scale, 0x50);
    GT_MEMBER(u8, f54, 0x54);
    GT_MEMBER(u8, stop_flag, 0x55);
    GT_MEMBER(u16, channel_mask, 0x56);
    GT_MEMBER(u16, held_mask, 0x58);
    GT_MEMBER(s8, f5A, 0x5a);
    GT_MEMBER(u32, loop_count, 0x6c);
    GT_MEMBER(u8[4], loop_counts, 0x70);
    GT_MEMBER(u32[4], f74, 0x74);
    GT_MEMBER(u8, command_min, 0x84);
    GT_MEMBER(u8, command_max, 0x85);
    GT_MEMBER(u8, operand_min, 0x86);
    GT_MEMBER(u8, operand_max, 0x87);
    GT_MEMBER(s8, first_min, 0x88);
    GT_MEMBER(s8, first_max, 0x89);
};

GT_STRUCT(Object_08AE3708_cell, 0x71) {
    GT_STRUCT_BEGIN(Object_08AE3708_cell, 0x71)
    GT_MEMBER(u8, f70, 0x70);
};

GT_STRUCT(Object_08AE3708_current_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE3708_current_entry, 0x14)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Ptr<Object_08AE3708_slots>, slots, 0x10);
};

GT_STRUCT(Object_08AE3708_slots, 0xf4) {
    GT_STRUCT_BEGIN(Object_08AE3708_slots, 0xf4)
    GT_MEMBER(u32, queue_id, 0x8);
    GT_MEMBER(s16, id, 0x12);
    GT_MEMBER(u32[46], f30, 0x30);
    GT_MEMBER(s16, index, 0xea);
    GT_MEMBER(s32, limit, 0xec);
    GT_MEMBER(float, share, 0xf0);
};

GT_STRUCT(Object_08AE3828_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE3828_1, 0x14)
    GT_MEMBER(u32, owner, 0x4);
    GT_MEMBER(u32, handle, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AE3828_sound, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE3828_sound, 0x14)
    GT_MEMBER(s16, f8, 0x8);
    GT_MEMBER(s16, fA, 0xa);
    GT_MEMBER(u32, length, 0x10);
};

GT_STRUCT(Object_08AE3914_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE3914_1, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, frames, 0xc);
};

GT_STRUCT(Object_08AE3914_owner, 0x24) {
    GT_STRUCT_BEGIN(Object_08AE3914_owner, 0x24)
    GT_MEMBER(s16, tag, 0x22);
};

GT_STRUCT(Object_08AE39C4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE39C4_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE3A64, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE3A64, 0x1c)
    GT_MEMBER(Ptr<Object_08AE3A64_head>, head, 0x18);
};

GT_STRUCT(Object_08AE3A64_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE3A64_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE3A64_head, 0x58) {
    GT_STRUCT_BEGIN(Object_08AE3A64_head, 0x58)
    GT_MEMBER(Ptr<Object_08AE3A64_head>, f4, 0x4);
    GT_MEMBER(u32, flags, 0x8);
    GT_MEMBER(s16, record_id, 0x1a);
    GT_MEMBER(u8, f55, 0x55);
};

GT_STRUCT(Object_08AE3AEC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE3AEC_1, 0x8)
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08AE3B24, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE3B24, 0x1c)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Ptr<Object_08AE3B24_next>, next, 0x18);
};

GT_STRUCT(Object_08AE3B24_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE3B24_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE3B24_next, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE3B24_next, 0x1c)
    GT_MEMBER(Ptr<Object_08AE3B24_next>, next, 0x4);
    GT_MEMBER(s32, flags, 0x8);
    GT_MEMBER(s16, record_id, 0x1a);
};

GT_STRUCT(Object_08AE3BBC, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE3BBC, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08AE3BBC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE3BBC_1, 0x8)
    GT_MEMBER(u32, enable_flag, 0x4);
};

GT_STRUCT(Object_08AE3BE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE3BE8_1, 0x4)
    GT_MEMBER(u32, code, 0x0);
};

GT_STRUCT(Object_08AE3C58_found, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE3C58_found, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE4230_entry, 0x5c) {
    GT_STRUCT_BEGIN(Object_08AE4230_entry, 0x5c)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(s16, f18, 0x18);
    GT_MEMBER(s16, key, 0x1e);
    GT_MEMBER(s16, extra, 0x20);
    GT_MEMBER(u8, f5A, 0x5a);
};

GT_STRUCT(Object_08AE4230_head, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE4230_head, 0x1c)
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(u32, key, 0x14);
    GT_MEMBER(u32, extra, 0x18);
};

GT_STRUCT(Object_08AE4230_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE4230_node, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AE4230_head>, head, 0x10);
    GT_MEMBER(u32, first_entry, 0x18);
};

GT_STRUCT(Object_08AE430C_group, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE430C_group, 0x1c)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(Ptr<Object_08AE430C_header>, header, 0x10);
    GT_MEMBER(u32, first_voice, 0x18);
};

GT_STRUCT(Object_08AE430C_header, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE430C_header, 0x1c)
    GT_MEMBER(s16, id, 0x12);
    GT_MEMBER(u32, first_key, 0x14);
    GT_MEMBER(u32, second_key, 0x18);
};

GT_STRUCT(Object_08AE430C_voice, 0x58) {
    GT_STRUCT_BEGIN(Object_08AE430C_voice, 0x58)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(s16, id, 0x18);
    GT_MEMBER(s16, record_id, 0x1a);
    GT_MEMBER(s16, first_key, 0x1e);
    GT_MEMBER(s16, second_key, 0x20);
    GT_MEMBER(u8, f55, 0x55);
};

GT_STRUCT(Object_08AE4568_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE4568_1, 0x4)
    GT_MEMBER(u32, kind, 0x0);
};

GT_STRUCT(Object_08AE4568_group, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE4568_group, 0x1c)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(Ptr<Object_08AE4568_group_10>, f10, 0x10);
    GT_MEMBER(u32, first_voice, 0x18);
};

GT_STRUCT(Object_08AE4568_group_10, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE4568_group_10, 0x14)
    GT_MEMBER(s16, f12, 0x12);
};

GT_STRUCT(Object_08AE4568_voice, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE4568_voice, 0x1c)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(s16, record_id, 0x1a);
};

GT_STRUCT(Object_08AE4994_child, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE4994_child, 0x1c)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(s16, f1A, 0x1a);
};

GT_STRUCT(Object_08AE4994_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE4994_node, 0x1c)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(Ptr<Object_08AE4994_node_10>, header, 0x10);
    GT_MEMBER(u32, first_child, 0x18);
};

GT_STRUCT(Object_08AE4994_node_10, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE4994_node_10, 0x14)
    GT_MEMBER(s16, f12, 0x12);
};

GT_STRUCT(Object_08AE6268, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AE6268, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Ptr<Object_08AE6268_live>, state, 0x10);
    GT_MEMBER(Ptr<Object_08AE34A8>, first_voice, 0x18);
};

GT_STRUCT(Object_08AE63E0_sound, 0x16) {
    GT_STRUCT_BEGIN(Object_08AE63E0_sound, 0x16)
    GT_MEMBER(u16, flags, 0x2);
    GT_MEMBER(s16, volume, 0x14);
};

GT_STRUCT(Object_08AE6268_live, 0x100) {
    GT_STRUCT_BEGIN(Object_08AE6268_live, 0x100)
    GT_MEMBER(Object_08AE63E0_sound, f70, 0x70);
    GT_MEMBER(u8, fE4, 0xe4);
    GT_MEMBER(u8, fE5, 0xe5);
    GT_MEMBER(u8, fE6, 0xe6);
    GT_MEMBER(u8, fE7, 0xe7);
    GT_MEMBER(float, volume, 0xfc);
};

GT_STRUCT(Object_08AE63E0_node_live, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE63E0_node_live, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE655C_result, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AE655C_result, 0xa0)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08AE655C_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AE655C_table, 0x2c)
    GT_MEMBER(Ptr<Object_08AE655C_result>, f24, 0x24);
    GT_MEMBER(u32, record_count, 0x28);
};

GT_STRUCT(Object_08AE65FC, 0x6) {
    GT_STRUCT_BEGIN(Object_08AE65FC, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_08AE6620_first_head, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE6620_first_head, 0x10)
    GT_MEMBER(Ptr<Object_08AE6620_first_head>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE6620_table, 0xc0) {
    GT_STRUCT_BEGIN(Object_08AE6620_table, 0xc0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08AE6620_first_head, first_head, 0x4);
    GT_MEMBER(Object_08AD8C18, f14, 0x14);
    GT_MEMBER(u32, first_pool, 0x24);
    GT_MEMBER(Object_08AD8960_2, first_string, 0x28);
    GT_MEMBER(Object_08AD8C18, f2C, 0x2c);
    GT_MEMBER(u32, second_pool, 0x3c);
    GT_MEMBER(Object_08AD8960_2, second_string, 0x40);
    GT_MEMBER(Object_08AD8C18, fourth_head, 0x44);
    GT_MEMBER(u32, third_pool, 0x54);
    GT_MEMBER(Object_08AD8960_2, third_string, 0x58);
    GT_MEMBER(Object_08AD8960_2, fourth_string, 0xbc);
};

GT_STRUCT(Object_08AE687C_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08AE687C_table, 0x58)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, hook_b, 0x3c);
    GT_MEMBER(u32, hook_c, 0x54);
};

GT_STRUCT(Object_08AE68D8, 0x2e) {
    GT_STRUCT_BEGIN(Object_08AE68D8, 0x2e)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f1A, 0x1a);
};

GT_STRUCT(Object_08AE68D8_22, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE68D8_22, 0xc)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08AE69F4_head_a, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE69F4_head_a, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AE69F4_head_a>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE69F4_head_b, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE69F4_head_b, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AE69F4_head_b>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE69F4_to, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE69F4_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE69F4_again, 0x48) {
    GT_STRUCT_BEGIN(Object_08AE69F4_again, 0x48)
    GT_MEMBER(Ptr<Object_08AE69F4_again>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AE69F4_again>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, is_used, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08AE69F4_head_a, f18, 0x18);
    GT_MEMBER(Object_08AE69F4_head_b, head_b, 0x28);
    GT_MEMBER(Object_08AE69F4_to, to, 0x38);
};

GT_STRUCT(Object_08AE69F4_from, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE69F4_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE6DCC, 0x28) {
    GT_STRUCT_BEGIN(Object_08AE6DCC, 0x28)
    GT_MEMBER(Ptr<Object_08AE6DCC>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<s16>, f10, 0x10);
    GT_MEMBER(s16, key, 0x14);
    GT_MEMBER(s16, end, 0x16);
    GT_MEMBER(s16, start, 0x18);
    GT_MEMBER(float, current_value, 0x1c);
    GT_MEMBER(float, limit, 0x20);
    GT_MEMBER(float, factor, 0x24);
};

GT_STRUCT(Object_08AE6B34_head, 0x50) {
    GT_STRUCT_BEGIN(Object_08AE6B34_head, 0x50)
    GT_MEMBER(Ptr<Object_08AE6B34_head>, next, 0x0);
    GT_MEMBER(Ptr<Object_08AE6B34_head>, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08AE6DCC, fade_nodes, 0x28);
};

GT_STRUCT(Object_08AE6BCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE6BCC, 0x8)
    GT_MEMBER(Ptr<Object_08AE6DCC>, f4, 0x4);
};

GT_STRUCT(Object_08AE6BCC_head, 0x28) {
    GT_STRUCT_BEGIN(Object_08AE6BCC_head, 0x28)
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(Ptr<u16>, f10, 0x10);
    GT_MEMBER(u16, kind, 0x14);
    GT_MEMBER(u16, limit, 0x16);
    GT_MEMBER(u16, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, duration, 0x20);
    GT_MEMBER(float, rate, 0x24);
};

GT_STRUCT(Object_08AE6F58_slot, 0xa) {
    GT_STRUCT_BEGIN(Object_08AE6F58_slot, 0xa)
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(s16[1], f8, 0x8);
};

GT_STRUCT(Object_08AE6F58_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE6F58_1, 0x3c)
    GT_MEMBER(u32, group_id, 0x8);
    GT_MEMBER(Ptr<Object_08AE6F58_table>, table, 0x10);
    GT_MEMBER(Object_08AE6F58_slot, slot, 0x30);
};

GT_STRUCT(Object_08AE6F58_slot_v2, 0xa) {
    GT_STRUCT_BEGIN(Object_08AE6F58_slot_v2, 0xa)
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(s16[1], f8, 0x8);
};

GT_STRUCT(Object_08AE6F58_next, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE6F58_next, 0x3c)
    GT_MEMBER(Ptr<Object_08AE6F58_next>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08AE6F58_slot_v2, f30, 0x30);
};

GT_STRUCT(Object_08AE6F58_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE6F58_table, 0x20)
    GT_MEMBER(Ptr<Object_08AE6F58_next>, root, 0x1c);
};

GT_STRUCT(Object_08AE740C, 0xb8) {
    GT_STRUCT_BEGIN(Object_08AE740C, 0xb8)
    GT_MEMBER(Ptr<Object_08AE740C>, next, 0x0);
    GT_MEMBER(Ptr<Object_08AE740C>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08AE70C0>, owner, 0x10);
    GT_MEMBER(Object_08AE6DCC, fade_node, 0x14);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u16, f40, 0x40);
    GT_MEMBER(u16, f42, 0x42);
    GT_MEMBER(u16, f44, 0x44);
    GT_MEMBER(u16, f46, 0x46);
    GT_MEMBER(s16, f48, 0x48);
    GT_MEMBER(s16, f4A, 0x4a);
    GT_MEMBER(s16, f4C, 0x4c);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(u8, f51, 0x51);
    GT_MEMBER(u8, f52, 0x52);
    GT_MEMBER(u8, f53, 0x53);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(Object_08AE68D8, header_and_entries, 0x5c);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_08AE70C0, 0xd0) {
    GT_STRUCT_BEGIN(Object_08AE70C0, 0xd0)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Object_08AE740C, group_list, 0x18);
};

GT_STRUCT(Object_08AE70C0_4, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AE70C0_4, 0x4c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08AE70C0_4_48>, kind_record, 0x48);
};

GT_STRUCT(Object_08AE70C0_4_48, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE70C0_4_48, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE74F4_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE74F4_list, 0x8)
    GT_MEMBER(Ptr<Object_08AE740C>, f4, 0x4);
};

GT_STRUCT(Object_08AE74F4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE74F4, 0x20)
    GT_MEMBER(Object_08AE74F4_list, voice_groups, 0x18);
};

GT_STRUCT(Object_08AE753C_38, 0x2) {
    GT_STRUCT_BEGIN(Object_08AE753C_38, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AE753C, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE753C, 0x3c)
    GT_MEMBER(Ptr<Object_08AE7DBC_bank>, bank, 0x10);
    GT_MEMBER(Ptr<Object_08AE740C>, link, 0x1c);
    GT_MEMBER(Object_08AE753C_38[1], programs, 0x38);
};

GT_STRUCT(Object_08AE7618_node, 0x24) {
    GT_STRUCT_BEGIN(Object_08AE7618_node, 0x24)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(s16, f20, 0x20);
    GT_MEMBER(s16, f22, 0x22);
};

GT_STRUCT(Object_08AE78E8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AE78E8_1, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, level, 0x10);
    GT_MEMBER(u32, scale, 0x14);
};

GT_STRUCT(Object_08AE78E8_r, 0x33) {
    GT_STRUCT_BEGIN(Object_08AE78E8_r, 0x33)
    GT_MEMBER(s8[1], fC, 0xc);
    GT_MEMBER(u8[1], fD, 0xd);
    GT_MEMBER(s8[10], fE, 0xe);
    GT_MEMBER(s8[4], f18, 0x18);
    GT_MEMBER(u8[1], f1C, 0x1c);
    GT_MEMBER(s8[19], f1D, 0x1d);
    GT_MEMBER(u8[2], f30, 0x30);
    GT_MEMBER(u8[1], f32, 0x32);
};

GT_STRUCT(Object_08AE7BD8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08AE7BD8_1, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, key, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08AE7CD8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08AE7CD8_1, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, kind, 0x8);
    GT_MEMBER(u32, mode_code, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, count, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08AE7DBC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE7DBC_1, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, extra, 0xc);
};

GT_STRUCT(Object_08AE7DBC_bank, 0xaa) {
    GT_STRUCT_BEGIN(Object_08AE7DBC_bank, 0xaa)
    GT_MEMBER(u16[1], fA8, 0xa8);
};

GT_STRUCT(Object_08AE7E28, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE7E28, 0x20)
    GT_MEMBER(Ptr<Object_08AE7E28_candidate>, candidate, 0x1c);
};

GT_STRUCT(Object_08AE7E28_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE7E28_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, key, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE7E28_candidate, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE7E28_candidate, 0xc)
    GT_MEMBER(s32, f8, 0x8);
};

GT_STRUCT(Object_08AE7E28_node, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE7E28_node, 0x3c)
    GT_MEMBER(Ptr<Object_08AE7E28_candidate>, candidate, 0x4);
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(s8, count, 0x36);
    GT_MEMBER(s16[1], slots, 0x38);
};

GT_STRUCT(Object_08AE7F3C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE7F3C, 0x20)
    GT_MEMBER(Ptr<Object_08AE7F3C_head>, head, 0x1c);
};

GT_STRUCT(Object_08AE7F3C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE7F3C_1, 0x8)
    GT_MEMBER(u32, release, 0x4);
};

GT_STRUCT(Object_08AE7F3C_slot, 0xa) {
    GT_STRUCT_BEGIN(Object_08AE7F3C_slot, 0xa)
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(s16[1], f8, 0x8);
};

GT_STRUCT(Object_08AE7F3C_head, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE7F3C_head, 0x3c)
    GT_MEMBER(Ptr<Object_08AE7F3C_head>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08AE7F3C_slot, f30, 0x30);
};

GT_STRUCT(Object_08AE8018_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE8018_1, 0x8)
    GT_MEMBER(u32, type, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE8060, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE8060, 0x20)
    GT_MEMBER(Ptr<Object_08AE8060_head>, head, 0x1c);
};

GT_STRUCT(Object_08AE8060_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AE8060_1, 0x18)
    GT_MEMBER(u32, id, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AE8060_head, 0x60) {
    GT_STRUCT_BEGIN(Object_08AE8060_head, 0x60)
    GT_MEMBER(Ptr<Object_08AE8060_head>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08AE6BCC, f14, 0x14);
    GT_MEMBER(u16, f5C, 0x5c);
};

GT_STRUCT(Object_08AE8118, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AE8118, 0xa0)
    GT_MEMBER(u32, bitmask_first, 0x98);
    GT_MEMBER(u32, bitmask_second, 0x9c);
};

GT_STRUCT(Object_08AE8118_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE8118_1, 0x10)
    GT_MEMBER(u32, row, 0x4);
    GT_MEMBER(u32, kind, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE8118_result, 0x39) {
    GT_STRUCT_BEGIN(Object_08AE8118_result, 0x39)
    GT_MEMBER(u8, f38, 0x38);
};

GT_STRUCT(Object_08AE81D4, 0x3e) {
    GT_STRUCT_BEGIN(Object_08AE81D4, 0x3e)
    GT_MEMBER(Object_08AE65FC[1], elements, 0x38);
};

GT_STRUCT(Object_08AE81D4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE81D4_1, 0x8)
    GT_MEMBER(u32, index, 0x4);
};

GT_STRUCT(Object_08AE8204, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE8204, 0x20)
    GT_MEMBER(Ptr<Object_08AE8204_10>, kind_record, 0x10);
    GT_MEMBER(u32, candidate_head, 0x1c);
};

GT_STRUCT(Object_08AE8204_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE8204_1, 0xc)
    GT_MEMBER(u32, group, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE8204_10, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE8204_10, 0x14)
    GT_MEMBER(s16, f12, 0x12);
};

GT_STRUCT(Object_08AE8204_node, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE8204_node, 0x3c)
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(u32, group, 0x8);
    GT_MEMBER(s8, f36, 0x36);
    GT_MEMBER(s16[1], voices, 0x38);
};

GT_STRUCT(Object_08AE832C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE832C, 0x20)
    GT_MEMBER(Ptr<Object_08AE832C_head>, head, 0x1c);
};

GT_STRUCT(Object_08AE832C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE832C_1, 0x10)
    GT_MEMBER(u32, kind, 0x4);
    GT_MEMBER(Ptr<Object_08AEDBF8_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE832C_head, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE832C_head, 0x3c)
    GT_MEMBER(Ptr<Object_08AE832C_head>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, f36, 0x36);
    GT_MEMBER(s16, f38, 0x38);
};

GT_STRUCT(Object_08AE840C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE840C, 0x20)
    GT_MEMBER(Ptr<Object_08AE840C_head>, head, 0x1c);
};

GT_STRUCT(Object_08AE840C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE840C_1, 0x10)
    GT_MEMBER(u32, id, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE840C_head, 0x54) {
    GT_STRUCT_BEGIN(Object_08AE840C_head, 0x54)
    GT_MEMBER(Ptr<Object_08AE840C_head>, next, 0x4);
    GT_MEMBER(u32, key, 0x8);
    GT_MEMBER(u8, f52, 0x52);
    GT_MEMBER(u8, f53, 0x53);
};

GT_STRUCT(Object_08AE8464, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE8464, 0x20)
    GT_MEMBER(Ptr<Object_08AE8464_node>, head, 0x1c);
};

GT_STRUCT(Object_08AE8464_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE8464_node, 0xc)
    GT_MEMBER(Ptr<Object_08AE8464_node>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE849C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE849C, 0x20)
    GT_MEMBER(Ptr<Object_08AE849C_node>, head, 0x1c);
};

GT_STRUCT(Object_08AE849C_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE849C_node, 0xc)
    GT_MEMBER(Ptr<Object_08AE849C_node>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE84D4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE84D4, 0x20)
    GT_MEMBER(Ptr<Object_08AE84D4_node>, head, 0x1c);
};

GT_STRUCT(Object_08AE84D4_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE84D4_node, 0xc)
    GT_MEMBER(Ptr<Object_08AE84D4_node>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE850C, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE850C, 0x20)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Ptr<Object_08AE850C_candidate>, candidate_head, 0x1c);
};

GT_STRUCT(Object_08AE850C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE850C_1, 0x8)
    GT_MEMBER(Ptr<Object_08AEDBF8_1>, f4, 0x4);
};

GT_STRUCT(Object_08AE850C_candidate, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE850C_candidate, 0xc)
    GT_MEMBER(s32, f8, 0x8);
};

GT_STRUCT(Object_08AE850C_node, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AE850C_node, 0x3c)
    GT_MEMBER(Ptr<Object_08AE850C_candidate>, next, 0x4);
    GT_MEMBER(s8, voice_count, 0x36);
    GT_MEMBER(s16[1], voices, 0x38);
};

GT_STRUCT(Object_08AE8658_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE8658_record, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE8684_next, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE8684_next, 0xc)
    GT_MEMBER(Ptr<Object_08AE8684_next>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE8684_owner, 0x20) {
    GT_STRUCT_BEGIN(Object_08AE8684_owner, 0x20)
    GT_MEMBER(Ptr<Object_08AE8684_next>, head, 0x1c);
};

GT_STRUCT(Object_08AE86F8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE86F8, 0x8)
    GT_MEMBER(Ptr<Object_08AE6DCC>, f4, 0x4);
};

GT_STRUCT(Object_08AE87C4, 0x4c) {
    GT_STRUCT_BEGIN(Object_08AE87C4, 0x4c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AE87C4_address, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE87C4_address, 0xc)
    GT_MEMBER(s16, f0, 0x0);
};

GT_STRUCT(Object_08AE87F8_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE87F8_record, 0xc)
    GT_MEMBER(s16, key, 0x0);
    GT_MEMBER(s16, row, 0x2);
    GT_MEMBER(s16, sum, 0x4);
    GT_MEMBER(s16, weight, 0x6);
    GT_MEMBER(s16, numerator, 0x8);
    GT_MEMBER(s16, denominator, 0xa);
};

GT_STRUCT(Object_08AE8874_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE8874_entry, 0x4)
    GT_MEMBER(s16, low, 0x0);
    GT_MEMBER(s16, high, 0x2);
};

GT_STRUCT(Object_08AE8A1C_cell, 0xa) {
    GT_STRUCT_BEGIN(Object_08AE8A1C_cell, 0xa)
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(s16[1], f8, 0x8);
};

GT_STRUCT(Object_08AE8A1C, 0x54) {
    GT_STRUCT_BEGIN(Object_08AE8A1C, 0x54)
    GT_MEMBER(s8, variant, 0xb);
    GT_MEMBER(Ptr<Object_08AE8A1C_table>, table, 0x10);
    GT_MEMBER(Object_08AE8A1C_cell, cell, 0x30);
    GT_MEMBER(s16, scale, 0x40);
    GT_MEMBER(s16, position, 0x42);
    GT_MEMBER(s16, f44, 0x44);
    GT_MEMBER(s16, f46, 0x46);
    GT_MEMBER(s16, factor_x, 0x48);
    GT_MEMBER(s16, factor_y, 0x4a);
    GT_MEMBER(s8, f50, 0x50);
};

GT_STRUCT(Object_08AE8A1C_1, 0x1a) {
    GT_STRUCT_BEGIN(Object_08AE8A1C_1, 0x1a)
    GT_MEMBER(s16, flags, 0x2);
    GT_MEMBER(s16, scale_x_factor, 0x4);
    GT_MEMBER(s16, scale_y_factor, 0x6);
    GT_MEMBER(s16, f8, 0x8);
    GT_MEMBER(s16, fA, 0xa);
    GT_MEMBER(s16, fC, 0xc);
    GT_MEMBER(s16, second_factor, 0xe);
    GT_MEMBER(s16, f18, 0x18);
};

GT_STRUCT(Object_08AE8A1C_extra, 0xd6) {
    GT_STRUCT_BEGIN(Object_08AE8A1C_extra, 0xd6)
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u16, base, 0x70);
    GT_MEMBER(u8[1], variant_scales, 0xd4);
};

GT_STRUCT(Object_08AE8A1C_table_3A, 0x6) {
    GT_STRUCT_BEGIN(Object_08AE8A1C_table_3A, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08AE8A1C_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08AE8A1C_table, 0x40)
    GT_MEMBER(Ptr<Object_08AE8A1C_extra>, extra, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08AE8A1C_table_3A[1], variant_scales, 0x3a);
};

GT_STRUCT(Object_08AE8D50, 0x54) {
    GT_STRUCT_BEGIN(Object_08AE8D50, 0x54)
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(Ptr<Object_08AE8D50_10>, f10, 0x10);
    GT_MEMBER(u8, f36, 0x36);
    GT_MEMBER(s16, f38, 0x38);
    GT_MEMBER(u16, f4C, 0x4c);
    GT_MEMBER(u8, f52, 0x52);
    GT_MEMBER(u8, f53, 0x53);
};

GT_STRUCT(Object_08AE8D50_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08AE8D50_1, 0x18)
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, f16, 0x16);
};

GT_STRUCT(Object_08AE8D50_10, 0x44) {
    GT_STRUCT_BEGIN(Object_08AE8D50_10, 0x44)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AE8D50_10_3D, 0x6) {
    GT_STRUCT_BEGIN(Object_08AE8D50_10_3D, 0x6)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08AE8EAC, 0xac) {
    GT_STRUCT_BEGIN(Object_08AE8EAC, 0xac)
    GT_MEMBER(Ptr<Object_08AE8EAC>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08AE8EAC_link>, link, 0x10);
    GT_MEMBER(Object_08AE86F8, fade_node, 0x14);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Ptr<Object_08AE1D6C_3>, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(s8, f36, 0x36);
    GT_MEMBER(s16, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(Object_08AE87C4, record, 0x5c);
    GT_MEMBER(float, fA8, 0xa8);
};

GT_STRUCT(Object_08AE8EAC_link, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE8EAC_link, 0x14)
    GT_MEMBER(Ptr<Object_08AE8EAC_owner>, owner, 0x10);
};

GT_STRUCT(Object_08AE8EAC_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE8EAC_owner, 0xc)
    GT_MEMBER(u32, context, 0x8);
};

GT_STRUCT(Object_08AE8FAC, 0xa0) {
    GT_STRUCT_BEGIN(Object_08AE8FAC, 0xa0)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(Ptr<Object_08AE91CC_source>, source, 0x10);
    GT_MEMBER(Ptr<Object_08AE8EAC>, head, 0x1c);
    GT_MEMBER(u32, mask, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08AE8FAC_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE8FAC_table, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE91CC_source, 0x74) {
    GT_STRUCT_BEGIN(Object_08AE91CC_source, 0x74)
    GT_MEMBER(Object_08AE8FAC_table, f70, 0x70);
};

GT_STRUCT(Object_08AE9250_node_live, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE9250_node_live, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE9250_sound, 0x16) {
    GT_STRUCT_BEGIN(Object_08AE9250_sound, 0x16)
    GT_MEMBER(u16, flags, 0x2);
    GT_MEMBER(s16, f14, 0x14);
};

GT_STRUCT(Object_08AE942C_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08AE942C_record, 0xc)
    GT_MEMBER(u32, allocated, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, index, 0x8);
};

GT_STRUCT(Object_08AE9540_record_C, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE9540_record_C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE9540_record, 0x200) {
    GT_STRUCT_BEGIN(Object_08AE9540_record, 0x200)
    GT_MEMBER(Object_08AE9540_record_C[1], fC, 0xc);
};

GT_STRUCT(Object_08AE9540_table_C, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE9540_table_C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE9540_table, 0x280) {
    GT_STRUCT_BEGIN(Object_08AE9540_table, 0x280)
    GT_MEMBER(Object_08AE9540_table_C[7], entries, 0xc);
    GT_MEMBER(Object_08AE9540_record[1], f80, 0x80);
};

GT_STRUCT(Object_08AE9630_base, 0x9c) {
    GT_STRUCT_BEGIN(Object_08AE9630_base, 0x9c)
    GT_MEMBER(u32, sum_a2, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, range_count, 0x94);
    GT_MEMBER(u32, sum_a2_copy, 0x98);
};

GT_STRUCT(Object_08AE9630_row, 0x14) {
    GT_STRUCT_BEGIN(Object_08AE9630_row, 0x14)
    GT_MEMBER(u32, low_word, 0xc);
    GT_MEMBER(u32, high_word, 0x10);
};

GT_STRUCT(Object_08AE9798, 0x10) {
    GT_STRUCT_BEGIN(Object_08AE9798, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, last, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AE991C_record, 0x38) {
    GT_STRUCT_BEGIN(Object_08AE991C_record, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(s32, fC, 0xc);
};

GT_STRUCT(Object_08AE991C_record_v2, 0x38) {
    GT_STRUCT_BEGIN(Object_08AE991C_record_v2, 0x38)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE991C_record_v3, 0x38) {
    GT_STRUCT_BEGIN(Object_08AE991C_record_v3, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AE9CD8_table_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table_0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08AE9CD8_table_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE9CD8_table_10, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table_10, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE9CD8_table_18, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table_18, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE9CD8_table_20, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table_20, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08AE9CD8_table_28, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table_28, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE9CD8_table_30, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table_30, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE9CD8_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08AE9CD8_table, 0x38)
    GT_MEMBER(Object_08AE9CD8_table_0[1], f0, 0x0);
    GT_MEMBER(Object_08AE9CD8_table_8[1], f8, 0x8);
    GT_MEMBER(Object_08AE9CD8_table_10[1], f10, 0x10);
    GT_MEMBER(Object_08AE9CD8_table_18[1], f18, 0x18);
    GT_MEMBER(Object_08AE9CD8_table_20[1], f20, 0x20);
    GT_MEMBER(Object_08AE9CD8_table_28[1], f28, 0x28);
    GT_MEMBER(Object_08AE9CD8_table_30[1], f30, 0x30);
};

GT_STRUCT(Object_08AE9E94_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08AE9E94_record, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, context, 0x14);
};

GT_STRUCT(Object_08AE9EB8_record, 0x5) {
    GT_STRUCT_BEGIN(Object_08AE9EB8_record, 0x5)
    GT_MEMBER(s8, signed_byte, 0x4);
};

GT_STRUCT(Object_08AE9ED8_record, 0x30) {
    GT_STRUCT_BEGIN(Object_08AE9ED8_record, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08AE9EFC_base_28, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9EFC_base_28, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE9EFC_base_30, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9EFC_base_30, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AE9EFC_base, 0x38) {
    GT_STRUCT_BEGIN(Object_08AE9EFC_base, 0x38)
    GT_MEMBER(Object_08AE9EFC_base_28[1], minuends, 0x28);
    GT_MEMBER(Object_08AE9EFC_base_30[1], subtrahends, 0x30);
};

GT_STRUCT(Object_08AE9F38_record, 0x38) {
    GT_STRUCT_BEGIN(Object_08AE9F38_record, 0x38)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AE9F78, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE9F78, 0x4)
    GT_MEMBER(Ptr<u8>, key_string, 0x0);
};

GT_STRUCT(Object_08AE9F78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AE9F78_1, 0x4)
    GT_MEMBER(Ptr<u8>, key_string, 0x0);
};

GT_STRUCT(Object_08AE9F98_destination, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9F98_destination, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AE9F98_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08AE9F98_entry, 0x8)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_08AEA0A4_slot, 0xc) {
    GT_STRUCT_BEGIN(Object_08AEA0A4_slot, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, hook, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AEA204_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEA204_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEA27C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEA27C_1, 0x4)
    GT_MEMBER(u32, fallback_value, 0x0);
};

GT_STRUCT(Object_08AEA378_found, 0x8) {
    GT_STRUCT_BEGIN(Object_08AEA378_found, 0x8)
    GT_MEMBER(u32, command, 0x4);
};

GT_STRUCT(Object_08AEAD38_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEAD38_entry, 0x20)
    GT_MEMBER(u32, index, 0x1c);
};

GT_STRUCT(Object_08AEB320_entry, 0x39) {
    GT_STRUCT_BEGIN(Object_08AEB320_entry, 0x39)
    GT_MEMBER(u8, is_active, 0x38);
};

GT_STRUCT(Object_08AEB320_table, 0x480) {
    GT_STRUCT_BEGIN(Object_08AEB320_table, 0x480)
    GT_MEMBER(u32, entries, 0x478);
    GT_MEMBER(u32, count, 0x47c);
};

GT_STRUCT(Object_08AEB4CC_G, 0x4d8) {
    GT_STRUCT_BEGIN(Object_08AEB4CC_G, 0x4d8)
    GT_MEMBER(u32, records, 0x9c);
    GT_MEMBER(u32, record_count, 0xa0);
    GT_MEMBER(u32, kind2_enabled, 0x468);
    GT_MEMBER(u32, kind1_enabled, 0x498);
    GT_MEMBER(Ptr<Object_08AEB4CC_entry>, entries, 0x4b0);
    GT_MEMBER(u32, kind1_threshold, 0x4b8);
    GT_MEMBER(u32, kind1_value, 0x4c0);
    GT_MEMBER(u32, f4C8, 0x4c8);
    GT_MEMBER(u32, f4CC, 0x4cc);
    GT_MEMBER(u32, start_low, 0x4d0);
    GT_MEMBER(u32, start_high, 0x4d4);
};

GT_STRUCT(Object_08AEB4CC_entry, 0x6c) {
    GT_STRUCT_BEGIN(Object_08AEB4CC_entry, 0x6c)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08AEB4CC_r, 0x38) {
    GT_STRUCT_BEGIN(Object_08AEB4CC_r, 0x38)
    GT_MEMBER(u8, flags, 0x4);
    GT_MEMBER(u8, countdown, 0x5);
    GT_MEMBER(u32, counter, 0xc);
    GT_MEMBER(u32, kind, 0x18);
    GT_MEMBER(u32, entry_index, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, saved_low, 0x30);
    GT_MEMBER(u32, saved_high, 0x34);
};

GT_STRUCT(Object_08AEB850_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEB850_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEB8C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEB8C8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEB9A8_record, 0x28) {
    GT_STRUCT_BEGIN(Object_08AEB9A8_record, 0x28)
    GT_MEMBER(u32, thread_id, 0x0);
};

GT_STRUCT(Object_08AEBA64_source, 0x28) {
    GT_STRUCT_BEGIN(Object_08AEBA64_source, 0x28)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEBB0C, 0x28) {
    GT_STRUCT_BEGIN(Object_08AEBB0C, 0x28)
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
};

GT_STRUCT(Object_08AEBCB8, 0x28) {
    GT_STRUCT_BEGIN(Object_08AEBCB8, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, thread_id, 0xc);
    GT_MEMBER(u32, hook, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08AEBD10_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08AEBD10_1, 0x28)
    GT_MEMBER(u32, kind, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, channel, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, delay, 0x1c);
    GT_MEMBER(Ptr<Object_08AEC210>, buffer_base, 0x24);
};

GT_STRUCT(Object_08AEC01C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEC01C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEC030_handle_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEC030_handle_address, 0x4)
    GT_MEMBER(u32, semaphore, 0x0);
};

GT_STRUCT(Object_08AEC030_records_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEC030_records_address, 0x4)
    GT_MEMBER(u32, hook, 0x0);
};

GT_STRUCT(Object_08AEC210, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEC210, 0x4)
    GT_MEMBER(s16, left, 0x0);
    GT_MEMBER(s16, right, 0x2);
};

GT_STRUCT(Object_08AEC210_g, 0x4c4) {
    GT_STRUCT_BEGIN(Object_08AEC210_g, 0x4c4)
    GT_MEMBER(u32, semaphore, 0x49c);
    GT_MEMBER(u32, records, 0x4b0);
    GT_MEMBER(u32, total, 0x4b4);
    GT_MEMBER(u32, counter, 0x4bc);
    GT_MEMBER(u32, saved_counter, 0x4c0);
};

GT_STRUCT(Object_08AEC210_state, 0x34) {
    GT_STRUCT_BEGIN(Object_08AEC210_state, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, mode, 0x4);
    GT_MEMBER(u32, sample_start, 0x8);
    GT_MEMBER(u32, sample_end, 0xc);
    GT_MEMBER(u32, noise, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, pitch, 0x28);
    GT_MEMBER(u32, low, 0x2c);
    GT_MEMBER(u32, high, 0x30);
};

GT_STRUCT(Object_08AEC210_record, 0x6c) {
    GT_STRUCT_BEGIN(Object_08AEC210_record, 0x6c)
    GT_MEMBER(s8, key_off_flag, 0x0);
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(Object_08AEC210_state, state, 0x38);
};

GT_STRUCT(Object_08AEC61C_record, 0x3c) {
    GT_STRUCT_BEGIN(Object_08AEC61C_record, 0x3c)
    GT_MEMBER(u32, flags, 0x4);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08AEC6F8, 0x60a4) {
    GT_STRUCT_BEGIN(Object_08AEC6F8, 0x60a4)
    GT_MEMBER(u32, key, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, stream_semaphore, 0x18);
    GT_MEMBER(u32, write_semaphore, 0x1c);
    GT_MEMBER(Ptr<u8>, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(s16, atrac_code, 0x30);
    GT_MEMBER(u8, slot, 0x34);
    GT_MEMBER(u8, f36, 0x36);
    GT_MEMBER(u8, f37, 0x37);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u8, f3D, 0x3d);
    GT_MEMBER(u8, f3E, 0x3e);
    GT_MEMBER(u8, f3F, 0x3f);
    GT_MEMBER(Ptr<Object_0880D054_2>, f2084, 0x2084);
    GT_MEMBER(u32, f2088, 0x2088);
    GT_MEMBER(u32, f208C, 0x208c);
    GT_MEMBER(u32, write_position, 0x2090);
    GT_MEMBER(u32, ring_size, 0x2098);
    GT_MEMBER(u32, filled_count, 0x209c);
    GT_MEMBER(u32, f60A0, 0x60a0);
};

GT_STRUCT(Object_08AEC6F8_pool, 0x490) {
    GT_STRUCT_BEGIN(Object_08AEC6F8_pool, 0x490)
    GT_MEMBER(u32, semaphore, 0x474);
    GT_MEMBER(s32, limit_1001, 0x480);
    GT_MEMBER(s32, f484, 0x484);
    GT_MEMBER(u32, count_1001, 0x488);
    GT_MEMBER(u32, count_1000, 0x48c);
};

GT_STRUCT(Object_08AEC800_base, 0x490) {
    GT_STRUCT_BEGIN(Object_08AEC800_base, 0x490)
    GT_MEMBER(u32, f474, 0x474);
    GT_MEMBER(u32, count_1001, 0x488);
    GT_MEMBER(u32, f48C, 0x48c);
};

GT_STRUCT(Object_08AEC8C0_current, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEC8C0_current, 0x20)
    GT_MEMBER(u32, second_semaphore, 0x1c);
};

GT_STRUCT(Object_08AEC8C0_record, 0x30) {
    GT_STRUCT_BEGIN(Object_08AEC8C0_record, 0x30)
    GT_MEMBER(u32, index, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08AEC8C0_worker, 0x18) {
    GT_STRUCT_BEGIN(Object_08AEC8C0_worker, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AECFD4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08AECFD4_result, 0x4)
    GT_MEMBER(s16, left, 0x0);
    GT_MEMBER(s16, right, 0x2);
};

GT_STRUCT(Object_08AECF9C, 0x60b0) {
    GT_STRUCT_BEGIN(Object_08AECF9C, 0x60b0)
    GT_MEMBER(u32, entry_id, 0x8);
    GT_MEMBER(u32, semaphore, 0x1c);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(s8, f3B, 0x3b);
    GT_MEMBER(s16, left, 0x40);
    GT_MEMBER(s16, right, 0x42);
    GT_MEMBER(u32, read_position, 0x2094);
    GT_MEMBER(u32, ring_size, 0x2098);
    GT_MEMBER(u32, filled_count, 0x209c);
    GT_MEMBER(Object_08AECFD4_result, f20A0, 0x20a0);
    GT_MEMBER(u32, f60A4, 0x60a4);
    GT_MEMBER(u32, total_low, 0x60a8);
    GT_MEMBER(u32, total_high, 0x60ac);
};

GT_STRUCT(Object_08AED0AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AED0AC_1, 0x4)
    GT_MEMBER(Ptr<Object_08AEC6F8>, player, 0x0);
};

GT_STRUCT(Object_08AED688_entry, 0x60b0) {
    GT_STRUCT_BEGIN(Object_08AED688_entry, 0x60b0)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, owner, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u16, frame_word0, 0x30);
    GT_MEMBER(u16, mode, 0x32);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, slot, 0x35);
    GT_MEMBER(u8, kind, 0x36);
    GT_MEMBER(u8, f37, 0x37);
    GT_MEMBER(u8, occupied, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u8, f3B, 0x3b);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u8, f3D, 0x3d);
    GT_MEMBER(u8, f3E, 0x3e);
    GT_MEMBER(u16, f40, 0x40);
    GT_MEMBER(u16, f42, 0x42);
    GT_MEMBER(u32, aligned_pointer, 0x2084);
    GT_MEMBER(u32, f2088, 0x2088);
    GT_MEMBER(u32, f208C, 0x208c);
    GT_MEMBER(u32, f2090, 0x2090);
    GT_MEMBER(u32, f2094, 0x2094);
    GT_MEMBER(u32, frame_word1, 0x2098);
    GT_MEMBER(u32, f209C, 0x209c);
    GT_MEMBER(u16, f60A4, 0x60a4);
    GT_MEMBER(u16, f60A6, 0x60a6);
    GT_MEMBER(u32, f60A8, 0x60a8);
    GT_MEMBER(u32, f60AC, 0x60ac);
};

GT_STRUCT(Object_08AEDA20_result, 0x60b0) {
    GT_STRUCT_BEGIN(Object_08AEDA20_result, 0x60b0)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(u8, in_use, 0x3a);
    GT_MEMBER(u8, option, 0x3b);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u8, f3D, 0x3d);
    GT_MEMBER(u16, x, 0x40);
    GT_MEMBER(u16, y, 0x42);
    GT_MEMBER(u16, clamped_value, 0x60a4);
    GT_MEMBER(u32, long_value_low, 0x60a8);
    GT_MEMBER(u32, long_value_high, 0x60ac);
};

GT_STRUCT(Object_08AEDAF4_result, 0x480) {
    GT_STRUCT_BEGIN(Object_08AEDAF4_result, 0x480)
    GT_MEMBER(u32, record_count, 0x47c);
};

GT_STRUCT(Object_08AEDBF8_1, 0x50) {
    GT_STRUCT_BEGIN(Object_08AEDBF8_1, 0x50)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, member, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(s32, f38, 0x38);
    GT_MEMBER(u32, high, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(Ptr<Object_08AEF484_holder>, holder, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08AEDD28_at_, 0x8) {
    GT_STRUCT_BEGIN(Object_08AEDD28_at_, 0x8)
    GT_MEMBER(s16, near_left, 0x0);
    GT_MEMBER(s16, f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(s16, far_right, 0x6);
};

GT_STRUCT(Object_08AEE130_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEE130_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEE144_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEE144_record, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AEE490_cleared, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEE490_cleared, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AEE6E0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEE6E0, 0x4)
    GT_MEMBER(u32, stop_flag, 0x0);
};

GT_STRUCT(Object_08AEE744_state, 0x538) {
    GT_STRUCT_BEGIN(Object_08AEE744_state, 0x538)
    GT_MEMBER(u32, flags, 0x534);
};

GT_STRUCT(Object_08AEE934_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEE934_1, 0x4)
    GT_MEMBER(u32, handle, 0x0);
};

GT_STRUCT(Object_08AEEB08_base, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEEB08_base, 0x20)
    GT_MEMBER(u32[8], f0, 0x0);
};

GT_STRUCT(Object_08AEEB08_self, 0x534) {
    GT_STRUCT_BEGIN(Object_08AEEB08_self, 0x534)
    GT_MEMBER(u32, f4E4, 0x4e4);
    GT_MEMBER(u32, f4E8, 0x4e8);
    GT_MEMBER(u32, wait_semaphore_1, 0x4f0);
    GT_MEMBER(u32, signal_semaphore, 0x4f4);
    GT_MEMBER(u32, wait_semaphore_2, 0x4f8);
    GT_MEMBER(u32, f4FC, 0x4fc);
    GT_MEMBER(Ptr<Object_08AEEB08_base>, base, 0x500);
    GT_MEMBER(u32, f504, 0x504);
    GT_MEMBER(u32, index, 0x50c);
    GT_MEMBER(u32, pending, 0x510);
    GT_MEMBER(u32[3], f514, 0x514);
    GT_MEMBER(Object_08AEE934_1, f520, 0x520);
    GT_MEMBER(Ptr<u32>, f524, 0x524);
    GT_MEMBER(u32, f528, 0x528);
    GT_MEMBER(u32, f52C, 0x52c);
    GT_MEMBER(Object_08AEE6E0, state, 0x530);
};

GT_STRUCT(Object_08AEED10_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEED10_entry, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<u8>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_0880D054_2>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AEED10_queue, 0x514) {
    GT_STRUCT_BEGIN(Object_08AEED10_queue, 0x514)
    GT_MEMBER(u32, signal_semaphore, 0x4f0);
    GT_MEMBER(u32, wait_semaphore_1, 0x4f4);
    GT_MEMBER(u32, wait_semaphore_2, 0x4f8);
    GT_MEMBER(Ptr<Object_08AEED10_entry>, entries, 0x500);
    GT_MEMBER(s32, length, 0x504);
    GT_MEMBER(u32, f508, 0x508);
    GT_MEMBER(u32, f510, 0x510);
};

GT_STRUCT(Object_08AEEE1C_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08AEEE1C_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AEEEF4_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08AEEEF4_slot, 0x8)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AEEFD4_slot, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEEFD4_slot, 0x20)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_08AEF1A8_entry, 0x5) {
    GT_STRUCT_BEGIN(Object_08AEF1A8_entry, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08AEF1D0, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEF1D0, 0x20)
    GT_MEMBER(u8, flags, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, selector, 0x18);
    GT_MEMBER(u32, handle, 0x1c);
};

GT_STRUCT(Object_08AEF1D0_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08AEF1D0_entry, 0x8)
    GT_MEMBER(u32, value_b, 0x0);
    GT_MEMBER(u32, value_a, 0x4);
};

GT_STRUCT(Object_08AEF1D0_row, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08AEF1D0_row, 0x1ac)
    GT_MEMBER(u16, f1A4, 0x1a4);
    GT_MEMBER(u16, f1A6, 0x1a6);
    GT_MEMBER(u16, f1A8, 0x1a8);
    GT_MEMBER(u16, f1AA, 0x1aa);
};

GT_STRUCT(Object_08AEF1D0_row_v2, 0x2a8) {
    GT_STRUCT_BEGIN(Object_08AEF1D0_row_v2, 0x2a8)
    GT_MEMBER(u16, f2A4, 0x2a4);
    GT_MEMBER(u16, f2A6, 0x2a6);
};

GT_STRUCT(Object_08AEF1D0_state, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AEF1D0_state, 0x2c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, first_scaled_b, 0x1c);
    GT_MEMBER(u32, first_scaled_a, 0x20);
    GT_MEMBER(u32, second_scaled_b, 0x24);
    GT_MEMBER(u32, second_scaled_a, 0x28);
};

GT_STRUCT(Object_08AEF484_at_, 0x18) {
    GT_STRUCT_BEGIN(Object_08AEF484_at_, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AEF484_at__v2, 0x38) {
    GT_STRUCT_BEGIN(Object_08AEF484_at__v2, 0x38)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AEF484_at__v3, 0xc) {
    GT_STRUCT_BEGIN(Object_08AEF484_at__v3, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AEF484_at__v4, 0xc) {
    GT_STRUCT_BEGIN(Object_08AEF484_at__v4, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AEF484_at__v5, 0x30) {
    GT_STRUCT_BEGIN(Object_08AEF484_at__v5, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AEDBF8_1>, f2C, 0x2c);
};

GT_STRUCT(Object_08AEF484_at__v6, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AEF484_at__v6, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AEDBF8_1>, f18, 0x18);
};

GT_STRUCT(Object_08AEF484_at__v7, 0x38) {
    GT_STRUCT_BEGIN(Object_08AEF484_at__v7, 0x38)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AEDBF8_1>, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AEF484_holder, 0xc) {
    GT_STRUCT_BEGIN(Object_08AEF484_holder, 0xc)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, offset, 0x8);
};

GT_STRUCT(Object_08AEF8E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEF8E4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEF8E4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AEF8E4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AEF8E4_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08AEF8E4_record, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08AEFA5C_entry, 0x3a6) {
    GT_STRUCT_BEGIN(Object_08AEFA5C_entry, 0x3a6)
    GT_MEMBER(u16, unscaled_value, 0x3a4);
};

GT_STRUCT(Object_08AEFAD8_entry, 0x60b0) {
    GT_STRUCT_BEGIN(Object_08AEFAD8_entry, 0x60b0)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, f38, 0x38);
};

GT_STRUCT(Object_08AEFAD8_manager, 0x480) {
    GT_STRUCT_BEGIN(Object_08AEFAD8_manager, 0x480)
    GT_MEMBER(Ptr<Object_08AEFAD8_entry>, entries, 0x478);
    GT_MEMBER(u32, entry_count, 0x47c);
};

GT_STRUCT(Object_08AEFB40_presets, 0x4b0) {
    GT_STRUCT_BEGIN(Object_08AEFB40_presets, 0x4b0)
    GT_MEMBER(u32, echo_volume_1, 0x4a0);
    GT_MEMBER(u32, echo_volume_2, 0x4a4);
    GT_MEMBER(u32, echo_delay_1, 0x4a8);
    GT_MEMBER(u32, echo_delay_2, 0x4ac);
};

GT_STRUCT(Object_08AEFC74_kPair, 0x8) {
    GT_STRUCT_BEGIN(Object_08AEFC74_kPair, 0x8)
    GT_MEMBER(u32[2], channel_levels, 0x0);
};

GT_STRUCT(Object_08AEFCF0, 0x40) {
    GT_STRUCT_BEGIN(Object_08AEFCF0, 0x40)
    GT_MEMBER(Ptr<Object_08AEFCF0>, next, 0x0);
    GT_MEMBER(Ptr<Object_08AEFCF0>, prev, 0x4);
    GT_MEMBER(u32, event_flag_index, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(s8, start_flag, 0x11);
    GT_MEMBER(u16, volume_high, 0x14);
    GT_MEMBER(u16, volume_low, 0x16);
    GT_MEMBER(u32, hook, 0x18);
    GT_MEMBER(u32, buffer, 0x1c);
    GT_MEMBER(u32, buffer_size, 0x20);
    GT_MEMBER(u32, used_size, 0x24);
    GT_MEMBER(u32, head, 0x28);
    GT_MEMBER(u32, stop_flag, 0x38);
    GT_MEMBER(u32, use_count, 0x3c);
};

GT_STRUCT(Object_08AEFD90_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08AEFD90_result, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08AEFFE0_next, 0xc) {
    GT_STRUCT_BEGIN(Object_08AEFFE0_next, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AEFFE0_voice, 0x38) {
    GT_STRUCT_BEGIN(Object_08AEFFE0_voice, 0x38)
    GT_MEMBER(Ptr<Object_08AEFFE0_next>, next, 0x4);
    GT_MEMBER(u32, bit_index, 0x8);
    GT_MEMBER(s8, channels, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(s16, f14, 0x14);
    GT_MEMBER(s16, f16, 0x16);
    GT_MEMBER(u32, base_offset, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, queued, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, played_low, 0x30);
    GT_MEMBER(u32, played_high, 0x34);
};

}  // namespace gt::game
