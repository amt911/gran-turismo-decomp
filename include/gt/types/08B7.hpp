// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B70F70, 0x18) {
    GT_STRUCT_BEGIN(Object_08B70F70, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, sign, 0x4);
    GT_MEMBER(u32, exponent, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, low, 0x10);
    GT_MEMBER(u32, high, 0x14);
};

GT_STRUCT(Object_08B71394_high_low, 0x0) {
    GT_STRUCT_BEGIN(Object_08B71394_high_low, 0x0)
};

GT_STRUCT(Object_08B71720_quotient_low, 0x0) {
    GT_STRUCT_BEGIN(Object_08B71720_quotient_low, 0x0)
};

GT_STRUCT(Object_08B71F2C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B71F2C, 0x4)
    GT_MEMBER(u32, bits, 0x0);
};

GT_STRUCT(Object_08B71F2C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B71F2C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, sign, 0x4);
    GT_MEMBER(u32, exponent, 0x8);
    GT_MEMBER(u32, mantissa, 0xc);
};

GT_STRUCT(Object_08B72314, 0x8) {
    GT_STRUCT_BEGIN(Object_08B72314, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08B72314_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B72314_1, 0x18)
    GT_MEMBER(u32, value_class, 0x0);
    GT_MEMBER(u32, sign, 0x4);
    GT_MEMBER(u32, exponent, 0x8);
    GT_MEMBER(u32, mantissa_low, 0x10);
    GT_MEMBER(u32, mantissa_high, 0x14);
};

GT_STRUCT(Object_08B72440, 0x18) {
    GT_STRUCT_BEGIN(Object_08B72440, 0x18)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B72440_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B72440_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s32, major, 0x8);
    GT_MEMBER(u32, low, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B72564, 0x10) {
    GT_STRUCT_BEGIN(Object_08B72564, 0x10)
    GT_MEMBER(u32, first_part, 0x0);
    GT_MEMBER(u32, second_part, 0x4);
    GT_MEMBER(u32, third_part, 0x8);
    GT_MEMBER(u32, fourth_part, 0xc);
};

GT_STRUCT(Object_08B727D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B727D8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B729BC, 0x4d0) {
    GT_STRUCT_BEGIN(Object_08B729BC, 0x4d0)
    GT_MEMBER(u32, f4CC, 0x4cc);
};

GT_STRUCT(Object_08B72A14, 0x4d4) {
    GT_STRUCT_BEGIN(Object_08B72A14, 0x4d4)
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_08B72A1C, 0x4d4) {
    GT_STRUCT_BEGIN(Object_08B72A1C, 0x4d4)
    GT_MEMBER(u32, f4D0, 0x4d0);
};

GT_STRUCT(Object_08B72A24, 0x4d8) {
    GT_STRUCT_BEGIN(Object_08B72A24, 0x4d8)
    GT_MEMBER(u32, f4D4, 0x4d4);
};

GT_STRUCT(Object_08B73410, 0x2) {
    GT_STRUCT_BEGIN(Object_08B73410, 0x2)
    GT_MEMBER(u8, opcode, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B73410_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B73410_entry, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B73410_3, 0x9c8) {
    GT_STRUCT_BEGIN(Object_08B73410_3, 0x9c8)
    GT_MEMBER(Object_08B73410_entry[32], locals, 0x0);
    GT_MEMBER(Ptr<Object_08B73410_block>, f998, 0x998);
    GT_MEMBER(Object_08B727D8_1, f99C, 0x99c);
    GT_MEMBER(Ptr<Object_08B73410>, next, 0x9a4);
    GT_MEMBER(u32, f9A8, 0x9a8);
    GT_MEMBER(u32, clock, 0x9ac);
    GT_MEMBER(Object_08B727D8_1, operand, 0x9b4);
    GT_MEMBER(u32, clock_scale, 0x9b8);
    GT_MEMBER(u32, f9BC, 0x9bc);
    GT_MEMBER(u8, mode, 0x9c0);
    GT_MEMBER(u8, f9C1, 0x9c1);
    GT_MEMBER(u8, f9C2, 0x9c2);
    GT_MEMBER(u32, f9C4, 0x9c4);
};

GT_STRUCT(Object_08B73410_block, 0x99c) {
    GT_STRUCT_BEGIN(Object_08B73410_block, 0x99c)
    GT_MEMBER(Ptr<Object_08B73410_block>, f998, 0x998);
};

GT_STRUCT(Object_08B7394C_base, 0xc) {
    GT_STRUCT_BEGIN(Object_08B7394C_base, 0xc)
    GT_MEMBER(u32, bytecode_offset, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_08B7394C_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08B7394C_record, 0x8)
    GT_MEMBER(u32, bytecode_offset, 0x0);
    GT_MEMBER(u32, base_offset, 0x4);
};

GT_STRUCT(Object_08B7394C_second, 0x2) {
    GT_STRUCT_BEGIN(Object_08B7394C_second, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B73CB8_1, 0x4e4) {
    GT_STRUCT_BEGIN(Object_08B73CB8_1, 0x4e4)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32[307], f10, 0x10);
    GT_MEMBER(u16, f4DC, 0x4dc);
    GT_MEMBER(u16, f4DE, 0x4de);
    GT_MEMBER(u8[1], f4E0, 0x4e0);
};

GT_STRUCT(Object_08B73D9C, 0x4d0) {
    GT_STRUCT_BEGIN(Object_08B73D9C, 0x4d0)
    GT_MEMBER(u32[1], f0, 0x0);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f4CC, 0x4cc);
};

GT_STRUCT(Object_08B73D9C_1, 0x4e8) {
    GT_STRUCT_BEGIN(Object_08B73D9C_1, 0x4e8)
    GT_MEMBER(u32[29], f0, 0x0);
    GT_MEMBER(Ptr<u32>, unwind_context, 0x74);
    GT_MEMBER(u32, f4CC, 0x4cc);
    GT_MEMBER(u32, f4E4, 0x4e4);
};

GT_STRUCT(Object_08B73ED0_address, 0x2) {
    GT_STRUCT_BEGIN(Object_08B73ED0_address, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B7450C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B7450C_entry, 0x8)
    GT_MEMBER(Ptr<u8>, slot, 0x0);
    GT_MEMBER(u32, tag, 0x4);
};

GT_STRUCT(Object_08B7450C_1, 0x9c0) {
    GT_STRUCT_BEGIN(Object_08B7450C_1, 0x9c0)
    GT_MEMBER(Object_08B7450C_entry[307], entries, 0x0);
    GT_MEMBER(u32, base, 0x99c);
    GT_MEMBER(u32, entry_index, 0x9a0);
    GT_MEMBER(Ptr<u8>, source, 0x9a4);
    GT_MEMBER(u32, kind, 0x9a8);
    GT_MEMBER(u32, return_index, 0x9bc);
};

GT_STRUCT(Object_08B75204_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08B75204_record, 0x4)
    GT_MEMBER(u32, return_address, 0x0);
};

GT_STRUCT(Object_08B753BC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B753BC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, step, 0xc);
    GT_MEMBER(u32, step_data, 0x10);
};

GT_STRUCT(Object_08B7564C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B7564C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, index, 0x10);
};

GT_STRUCT(Object_08B75D48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B75D48_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B75F68, 0xa) {
    GT_STRUCT_BEGIN(Object_08B75F68, 0xa)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, header, 0x9);
};

GT_STRUCT(Object_08B76080_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B76080_1, 0xc)
    GT_MEMBER(u32, key, 0x8);
};

GT_STRUCT(Object_08B76080_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B76080_2, 0xc)
    GT_MEMBER(u32, key, 0x8);
};

GT_STRUCT(Object_08B760A8, 0x14) {
    GT_STRUCT_BEGIN(Object_08B760A8, 0x14)
    GT_MEMBER(u32, encoding, 0x10);
};

GT_STRUCT(Object_08B760A8_1, 0x9) {
    GT_STRUCT_BEGIN(Object_08B760A8_1, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B760A8_2, 0x9) {
    GT_STRUCT_BEGIN(Object_08B760A8_2, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B7721C_link, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7721C_link, 0x4)
    GT_MEMBER(Ptr<Object_08B76150>, next, 0x0);
};

GT_STRUCT(Object_08B76150, 0x18) {
    GT_STRUCT_BEGIN(Object_08B76150, 0x18)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B7634C_1>, table, 0xc);
    GT_MEMBER(u32, flags, 0x10);
    GT_MEMBER(Object_08B7721C_link, link, 0x14);
};

GT_STRUCT(Object_08B76150_child_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76150_child_slot, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08B76150_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76150_2, 0x8)
    GT_MEMBER(Object_08B76150_child_slot[1], child_slots, 0x0);
    GT_MEMBER(u32[1], f4, 0x4);
};

GT_STRUCT(Object_08B76274_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B76274_2, 0x10)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Object_08B76150_2, items, 0x8);
};

GT_STRUCT(Object_08B7634C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B7634C_1, 0x10)
    GT_MEMBER(u32[2], offsets, 0x0);
    GT_MEMBER(u32[2], entries, 0x8);
};

GT_STRUCT(Object_08B76638_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76638_1, 0x4)
    GT_MEMBER(Ptr<Object_08B76638_list>, list, 0x0);
};

GT_STRUCT(Object_08B76638_list, 0xc) {
    GT_STRUCT_BEGIN(Object_08B76638_list, 0xc)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32[1], records, 0x8);
};

GT_STRUCT(Object_08B76638_next, 0x14) {
    GT_STRUCT_BEGIN(Object_08B76638_next, 0x14)
    GT_MEMBER(Object_08B7634C_1, f4, 0x4);
};

GT_STRUCT(Object_08B76638_offset, 0x0) {
    GT_STRUCT_BEGIN(Object_08B76638_offset, 0x0)
};

GT_STRUCT(Object_08B768A4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B768A4_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B76940_lock_word, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76940_lock_word, 0x4)
    GT_MEMBER(u32, token, 0x0);
};

GT_STRUCT(Object_08B76940_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76940_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B76940_next>, f0, 0x0);
};

GT_STRUCT(Object_08B76940_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08B76940_next, 0x18)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B76940_slot, f14, 0x14);
};

GT_STRUCT(Object_08B76940_slot_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76940_slot_v2, 0x4)
    GT_MEMBER(Ptr<Object_08B76940_next_v2>, f0, 0x0);
};

GT_STRUCT(Object_08B76940_next_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08B76940_next_v2, 0x18)
    GT_MEMBER(Ptr<u32>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08B76940_slot_v2, f14, 0x14);
};

GT_STRUCT(Object_08B76A8C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76A8C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B76AC0_chain, 0xc) {
    GT_STRUCT_BEGIN(Object_08B76AC0_chain, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08B76AC0_chain_new, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_chain_new, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B76AC0_first, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_first, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B76AC0_merged_initial, 0xc) {
    GT_STRUCT_BEGIN(Object_08B76AC0_merged_initial, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08B76AC0_merged_new, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_merged_new, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B76AC0_merged_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_merged_second, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B76AC0_merged_second_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_merged_second_v2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B76AC0_position, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76AC0_position, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B76AC0_position_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B76AC0_position_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B76AC0_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_second, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B76AC0_target, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_target, 0x8)
    GT_MEMBER(u32[1], f4, 0x4);
};

GT_STRUCT(Object_08B76AC0_target_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B76AC0_target_v2, 0x8)
    GT_MEMBER(u32[1], f4, 0x4);
};

GT_STRUCT(Object_08B773C0_string_decode, 0xc) {
    GT_STRUCT_BEGIN(Object_08B773C0_string_decode, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B779D8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B779D8_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B77A54_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08B77A54_holder, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B77B1C_block, 0x10c) {
    GT_STRUCT_BEGIN(Object_08B77B1C_block, 0x10c)
    GT_MEMBER(Ptr<Object_08B77B1C_block>, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32[64], f8, 0x8);
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08B77B1C_record, 0x258) {
    GT_STRUCT_BEGIN(Object_08B77B1C_record, 0x258)
    GT_MEMBER(Ptr<Object_08B77B1C_block>, block_pointer, 0x148);
    GT_MEMBER(Object_08B77B1C_block, inline_block, 0x14c);
};

GT_STRUCT(Object_08B77C14_2, 0x0) {
    GT_STRUCT_BEGIN(Object_08B77C14_2, 0x0)
};

GT_STRUCT(Object_08B77D5C_block, 0x8c) {
    GT_STRUCT_BEGIN(Object_08B77D5C_block, 0x8c)
    GT_MEMBER(Ptr<Object_08B77D5C_block>, next, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32[32], f8, 0x8);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08B77D5C_reent, 0x14c) {
    GT_STRUCT_BEGIN(Object_08B77D5C_reent, 0x14c)
    GT_MEMBER(Ptr<Object_08B77D5C_block>, f148, 0x148);
};

GT_STRUCT(Object_08B77F84_2, 0x3) {
    GT_STRUCT_BEGIN(Object_08B77F84_2, 0x3)
    GT_MEMBER(u8, mode, 0x0);
    GT_MEMBER(u8, second_char, 0x1);
    GT_MEMBER(u8, third_char, 0x2);
};

GT_STRUCT(Object_08B7807C_state, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B7807C_state, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B7831C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B7831C, 0x10)
    GT_MEMBER(u16, file_descriptor, 0xe);
};

GT_STRUCT(Object_08B7831C_given, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B7831C_given, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B78360, 0x30) {
    GT_STRUCT_BEGIN(Object_08B78360, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08B78360>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B784B0_global, 0x4) {
    GT_STRUCT_BEGIN(Object_08B784B0_global, 0x4)
    GT_MEMBER(Ptr<Object_08B35E30>, f0, 0x0);
};

GT_STRUCT(Object_08B7865C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7865C, 0x4)
    GT_MEMBER(u32, error_number, 0x0);
};

GT_STRUCT(Object_08B789A4_given, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B789A4_given, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B78EC8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B78EC8, 0x4)
    GT_MEMBER(u32, error_code, 0x0);
};

GT_STRUCT(Object_08B78F3C_state, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B78F3C_state, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B79074_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B79074_1, 0xc)
    GT_MEMBER(Ptr<Object_08B79074_block>, block, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B79074_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08B79074_block, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, length, 0x4);
};

GT_STRUCT(Object_08B796C4_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08B796C4_block, 0x8)
    GT_MEMBER(u32, thread, 0x4);
};

GT_STRUCT(Object_08B796E8, 0x38) {
    GT_STRUCT_BEGIN(Object_08B796E8, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Ptr<u8>, f34, 0x34);
};

GT_STRUCT(Object_08B797F0_owner_again, 0x40) {
    GT_STRUCT_BEGIN(Object_08B797F0_owner_again, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08B79E68_chain, 0x4) {
    GT_STRUCT_BEGIN(Object_08B79E68_chain, 0x4)
    GT_MEMBER(Ptr<Object_08B79E68_chain>, next, 0x0);
};

GT_STRUCT(Object_08B79E68_entry, 0x88) {
    GT_STRUCT_BEGIN(Object_08B79E68_entry, 0x88)
    GT_MEMBER(u32, record, 0x4);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08B79E68_kernel, 0x8) {
    GT_STRUCT_BEGIN(Object_08B79E68_kernel, 0x8)
    GT_MEMBER(Ptr<Object_08B79E68_thread>, thread, 0x4);
};

GT_STRUCT(Object_08B79E68_thread, 0x380) {
    GT_STRUCT_BEGIN(Object_08B79E68_thread, 0x380)
    GT_MEMBER(u32, key, 0x37c);
};

GT_STRUCT(Object_08B79F58_1, 0x380) {
    GT_STRUCT_BEGIN(Object_08B79F58_1, 0x380)
    GT_MEMBER(u32, key, 0x37c);
};

GT_STRUCT(Object_08B79F58_cell, 0x4) {
    GT_STRUCT_BEGIN(Object_08B79F58_cell, 0x4)
    GT_MEMBER(Ptr<Object_08B79F58_cell>, next, 0x0);
};

GT_STRUCT(Object_08B79F58_entry, 0x88) {
    GT_STRUCT_BEGIN(Object_08B79F58_entry, 0x88)
    GT_MEMBER(Ptr<Object_08B79F58_1>, f4, 0x4);
    GT_MEMBER(u32, key, 0x84);
};

GT_STRUCT(Object_08B7A0A8_entry, 0x88) {
    GT_STRUCT_BEGIN(Object_08B7A0A8_entry, 0x88)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, key, 0x84);
};

GT_STRUCT(Object_08B7A0A8_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7A0A8_table, 0x4)
    GT_MEMBER(Ptr<Object_08B7A0A8_table>, next, 0x0);
};

GT_STRUCT(Object_08B7A13C, 0x380) {
    GT_STRUCT_BEGIN(Object_08B7A13C, 0x380)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8[25], f14, 0x14);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u8, f60, 0x60);
    GT_MEMBER(u8[36], f7C, 0x7c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u16, fB0, 0xb0);
    GT_MEMBER(u16, fB2, 0xb2);
    GT_MEMBER(u16, fB4, 0xb4);
    GT_MEMBER(u16, fB6, 0xb6);
    GT_MEMBER(u16, fB8, 0xb8);
    GT_MEMBER(u16, fBA, 0xba);
    GT_MEMBER(u16, fBC, 0xbc);
    GT_MEMBER(u8, fD8, 0xd8);
    GT_MEMBER(u8, fE0, 0xe0);
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, f1D4, 0x1d4);
    GT_MEMBER(u32, f254, 0x254);
    GT_MEMBER(u8, f268, 0x268);
    GT_MEMBER(u32, f37C, 0x37c);
};

GT_STRUCT(Object_08B7AD14_result, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B7AD14_result, 0xb0)
    GT_MEMBER(u32, owner, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_08B7AD4C_again, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B7AD4C_again, 0xb0)
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_08B7AD4C_destination, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B7AD4C_destination, 0xb0)
    GT_MEMBER(u32, random_low, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_08B7AD4C_product_low, 0x0) {
    GT_STRUCT_BEGIN(Object_08B7AD4C_product_low, 0x0)
};

GT_STRUCT(Object_08B7AD4C_source, 0xb0) {
    GT_STRUCT_BEGIN(Object_08B7AD4C_source, 0xb0)
    GT_MEMBER(u32, random_low, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_08B7ADCC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7ADCC_1, 0x4)
    GT_MEMBER(u32, next, 0x0);
};

GT_STRUCT(Object_08B7AE14_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08B7AE14_block, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B7AE14_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7AE14_entry, 0x4)
    GT_MEMBER(Ptr<Object_08B7AE14_entry>, f0, 0x0);
};

GT_STRUCT(Object_08B7AE14_next, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7AE14_next, 0x4)
    GT_MEMBER(Ptr<Object_08B7AE14_next>, next, 0x0);
};

GT_STRUCT(Object_08B7AE14_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7AE14_table, 0x4)
    GT_MEMBER(Ptr<Object_08B82318_1>, head, 0x0);
};

GT_STRUCT(Object_08B7AFDC, 0x14c) {
    GT_STRUCT_BEGIN(Object_08B7AFDC, 0x14c)
    GT_MEMBER(u32, tail, 0x3c);
    GT_MEMBER(Ptr<Object_08B7AFDC_node>, callback_list, 0x148);
};

GT_STRUCT(Object_08B7AFDC_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B7AFDC_node, 0xc)
    GT_MEMBER(Ptr<Object_08B7AFDC_node>, next, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08B7B0CC_reent, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B7B0CC_reent, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B7B3C0_globals, 0x40) {
    GT_STRUCT_BEGIN(Object_08B7B3C0_globals, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08B7B6F0, 0x54) {
    GT_STRUCT_BEGIN(Object_08B7B6F0, 0x54)
    GT_MEMBER(u16, flags, 0xc);
    GT_MEMBER(s16, descriptor, 0xe);
    GT_MEMBER(u32, position, 0x50);
};

GT_STRUCT(Object_08B7B780, 0x10) {
    GT_STRUCT_BEGIN(Object_08B7B780, 0x10)
    GT_MEMBER(u16, flags, 0xc);
    GT_MEMBER(u16, fE, 0xe);
};

GT_STRUCT(Object_08B7B804, 0x54) {
    GT_STRUCT_BEGIN(Object_08B7B804, 0x54)
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(s16, fE, 0xe);
    GT_MEMBER(u32, position, 0x50);
};

GT_STRUCT(Object_08B7B898, 0x10) {
    GT_STRUCT_BEGIN(Object_08B7B898, 0x10)
    GT_MEMBER(s16, descriptor, 0xe);
};

GT_STRUCT(Object_08B7BBF4_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08B7BBF4_given, 0x0)
};

GT_STRUCT(Object_08B7C830_2, 0x0) {
    GT_STRUCT_BEGIN(Object_08B7C830_2, 0x0)
};

GT_STRUCT(Object_08B7C9E4_found, 0x2) {
    GT_STRUCT_BEGIN(Object_08B7C9E4_found, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B7DCA4, 0x2) {
    GT_STRUCT_BEGIN(Object_08B7DCA4, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(s8, f1, 0x1);
};

GT_STRUCT(Object_08B7DCA4_state, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7DCA4_state, 0x4)
    GT_MEMBER(Ptr<Object_08B7DCA4>, f0, 0x0);
};

GT_STRUCT(Object_08B7DCA4_given, 0x60) {
    GT_STRUCT_BEGIN(Object_08B7DCA4_given, 0x60)
    GT_MEMBER(Object_08B7DCA4_state, f5C, 0x5c);
};

GT_STRUCT(Object_08B7E8D8_given, 0x0) {
    GT_STRUCT_BEGIN(Object_08B7E8D8_given, 0x0)
};

GT_STRUCT(Object_08B7E8D8_rule, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B7E8D8_rule, 0x1c)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(u32, month, 0x4);
    GT_MEMBER(u32, week, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, seconds, 0x10);
};

GT_STRUCT(Object_08B7EF8C_reent, 0x3c) {
    GT_STRUCT_BEGIN(Object_08B7EF8C_reent, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08B7F148_1, 0x3) {
    GT_STRUCT_BEGIN(Object_08B7F148_1, 0x3)
    GT_MEMBER(s8, f0, 0x0);
};

GT_STRUCT(Object_08B7F148_result, 0x2) {
    GT_STRUCT_BEGIN(Object_08B7F148_result, 0x2)
    GT_MEMBER(u8, next_char, 0x0);
    GT_MEMBER(u8, last_char, 0x1);
};

}  // namespace gt::game
