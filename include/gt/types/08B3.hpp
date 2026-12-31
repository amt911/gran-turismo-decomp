// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08B30284_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08B30284_1, 0x48)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, entry_count, 0x8);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(s32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(s32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
    GT_MEMBER(u32, kilobytes, 0x44);
};

GT_STRUCT(Object_08B30538_5, 0x0) {
    GT_STRUCT_BEGIN(Object_08B30538_5, 0x0)
};

GT_STRUCT(Object_08B30538_claim, 0x414) {
    GT_STRUCT_BEGIN(Object_08B30538_claim, 0x414)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B30538_5>, f408, 0x408);
    GT_MEMBER(u32, f40C, 0x40c);
    GT_MEMBER(u32, f410, 0x410);
};

GT_STRUCT(Object_08B30538_slot, 0x41c) {
    GT_STRUCT_BEGIN(Object_08B30538_slot, 0x41c)
    GT_MEMBER(Object_08B30538_claim, f8, 0x8);
};

GT_STRUCT(Object_08B30660_message, 0x10) {
    GT_STRUCT_BEGIN(Object_08B30660_message, 0x10)
    GT_MEMBER(u32, mode, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0880D054_2, fC, 0xc);
};

GT_STRUCT(Object_08B30A6C_4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B30A6C_4, 0x10)
    GT_MEMBER(Ptr<Object_08B2F44C_base>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B2F44C_base>, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B30A6C_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08B30A6C_pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B30A6C_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08B30A6C_record, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08B31150_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B31150_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, link, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, key_high, 0xc);
};

GT_STRUCT(Object_08B3120C_cursor, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3120C_cursor, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3120C_list, 0x14) {
    GT_STRUCT_BEGIN(Object_08B3120C_list, 0x14)
    GT_MEMBER(u32, header, 0x0);
    GT_MEMBER(Object_08B3120C_cursor, f4, 0x4);
};

GT_STRUCT(Object_08B31328_entry, 0xac) {
    GT_STRUCT_BEGIN(Object_08B31328_entry, 0xac)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, has_text, 0x4);
    GT_MEMBER(u32, low, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u8, text, 0xa8);
};

GT_STRUCT(Object_08B31328_length, 0x10) {
    GT_STRUCT_BEGIN(Object_08B31328_length, 0x10)
    GT_MEMBER(Object_08B30538_5, f10, 0x10);
};

GT_STRUCT(Object_08B31600_field, 0x418) {
    GT_STRUCT_BEGIN(Object_08B31600_field, 0x418)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, f408, 0x408);
    GT_MEMBER(u32, f40C, 0x40c);
    GT_MEMBER(u32, f410, 0x410);
};

GT_STRUCT(Object_08B31600_slot, 0x420) {
    GT_STRUCT_BEGIN(Object_08B31600_slot, 0x420)
    GT_MEMBER(Object_08B31600_field[1], f8, 0x8);
};

GT_STRUCT(Object_08B31918, 0x4) {
    GT_STRUCT_BEGIN(Object_08B31918, 0x4)
    GT_MEMBER(u32, block, 0x0);
};

GT_STRUCT(Object_08B3265C_descriptor, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3265C_descriptor, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08B31950, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B31950, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B3265C_descriptor, descriptor, 0xc);
    GT_MEMBER(Object_08B31918, adhoc_stack, 0x18);
};

GT_STRUCT(Object_08B319B8, 0x15) {
    GT_STRUCT_BEGIN(Object_08B319B8, 0x15)
    GT_MEMBER(u8[9], fC, 0xc);
};

GT_STRUCT(Object_08B31FAC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B31FAC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B31FAC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B31FAC_1, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
};

GT_STRUCT(Object_08B3209C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3209C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3209C_tail, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3209C_tail, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_08B3209C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B3209C_1, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(Object_08B3209C_tail, fC, 0xc);
};

GT_STRUCT(Object_08B32138_out_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08B32138_out_second, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B32138_out_tail, 0x8) {
    GT_STRUCT_BEGIN(Object_08B32138_out_tail, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_08B32138_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B32138_1, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B32138_out_second, f4, 0x4);
    GT_MEMBER(Object_08B32138_out_tail, fC, 0xc);
};

GT_STRUCT(Object_08B32138_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08B32138_second, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B32394, 0xc) {
    GT_STRUCT_BEGIN(Object_08B32394, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, error_code, 0x8);
};

GT_STRUCT(Object_08B325E0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B325E0, 0x8)
    GT_MEMBER(u32, scan_state, 0x4);
};

GT_STRUCT(Object_08B32950, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B32950, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B31918, memory_block, 0x18);
};

GT_STRUCT(Object_08B32A98, 0x4) {
    GT_STRUCT_BEGIN(Object_08B32A98, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08B32B5C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B32B5C_1, 0xc)
    GT_MEMBER(Ptr<Object_08B32B5C_inner>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B22E94_2>, f8, 0x8);
};

GT_STRUCT(Object_08B32B5C_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_08B32B5C_inner, 0x4)
    GT_MEMBER(Ptr<Object_08B32B5C_inner_0>, method_table, 0x0);
};

GT_STRUCT(Object_08B32B5C_inner_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B32B5C_inner_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B32EC4, 0xc) {
    GT_STRUCT_BEGIN(Object_08B32EC4, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08B2C2C8, f4, 0x4);
};

GT_STRUCT(Object_08B32FDC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B32FDC_1, 0x14)
    GT_MEMBER(Object_08B2C2C8, critical_section, 0x4);
    GT_MEMBER(u32, id, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
};

GT_STRUCT(Object_08B33080, 0x14) {
    GT_STRUCT_BEGIN(Object_08B33080, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B331B0, 0x18) {
    GT_STRUCT_BEGIN(Object_08B331B0, 0x18)
    GT_MEMBER(Object_08B2C2C8, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B331E4, 0x18) {
    GT_STRUCT_BEGIN(Object_08B331E4, 0x18)
    GT_MEMBER(Object_08B2C2C8, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B33218_state, 0x10) {
    GT_STRUCT_BEGIN(Object_08B33218_state, 0x10)
    GT_MEMBER(Ptr<u32>, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B332DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B332DC, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B332DC_lock, 0x18) {
    GT_STRUCT_BEGIN(Object_08B332DC_lock, 0x18)
    GT_MEMBER(u32, low_word, 0x10);
    GT_MEMBER(u32, high_word, 0x14);
};

GT_STRUCT(Object_08B333C8, 0x18) {
    GT_STRUCT_BEGIN(Object_08B333C8, 0x18)
    GT_MEMBER(u8, is_stopped, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
};

GT_STRUCT(Object_08B333C8_globals, 0x11) {
    GT_STRUCT_BEGIN(Object_08B333C8_globals, 0x11)
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08B33624_listener, 0x10) {
    GT_STRUCT_BEGIN(Object_08B33624_listener, 0x10)
    GT_MEMBER(u32, handler, 0x8);
    GT_MEMBER(u32, context, 0xc);
};

GT_STRUCT(Object_08B33624_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B33624_node, 0x8)
    GT_MEMBER(Ptr<Object_08B33624_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B33624_listener>, listener, 0x4);
};

GT_STRUCT(Object_08B3373C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3373C, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3375C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3375C, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B33950_from, 0x4) {
    GT_STRUCT_BEGIN(Object_08B33950_from, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B33950_to, 0x4) {
    GT_STRUCT_BEGIN(Object_08B33950_to, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B33F44_6, 0x4) {
    GT_STRUCT_BEGIN(Object_08B33F44_6, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B34138, 0x10) {
    GT_STRUCT_BEGIN(Object_08B34138, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B34208, 0x10) {
    GT_STRUCT_BEGIN(Object_08B34208, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B34270_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B34270_entry, 0x10)
    GT_MEMBER(u32, handler, 0x8);
    GT_MEMBER(u32, context, 0xc);
};

GT_STRUCT(Object_08B34270_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B34270_node, 0x8)
    GT_MEMBER(Ptr<Object_08B34270_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08B34270_entry>, entry, 0x4);
};

GT_STRUCT(Object_08B3433C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3433C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B34490, 0x28) {
    GT_STRUCT_BEGIN(Object_08B34490, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B344EC, 0x28) {
    GT_STRUCT_BEGIN(Object_08B344EC, 0x28)
    GT_MEMBER(u32, owner, 0x20);
    GT_MEMBER(u32, recursion_count, 0x24);
};

GT_STRUCT(Object_08B345D8, 0x28) {
    GT_STRUCT_BEGIN(Object_08B345D8, 0x28)
    GT_MEMBER(u32, previous_priority, 0x20);
    GT_MEMBER(u32, recursion_count, 0x24);
};

GT_STRUCT(Object_08B3464C, 0x28) {
    GT_STRUCT_BEGIN(Object_08B3464C, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B346BC, 0x24) {
    GT_STRUCT_BEGIN(Object_08B346BC, 0x24)
    GT_MEMBER(Ptr<Object_08B346BC_head>, head, 0x8);
    GT_MEMBER(Ptr<Object_08B346BC_queue_tail>, tail, 0xc);
    GT_MEMBER(Ptr<Object_08B346BC_head>, queue_head, 0x10);
    GT_MEMBER(Ptr<Object_08B346BC_queue_tail>, queue_tail, 0x14);
    GT_MEMBER(u32, state, 0x20);
};

GT_STRUCT(Object_08B346BC_head, 0x8) {
    GT_STRUCT_BEGIN(Object_08B346BC_head, 0x8)
    GT_MEMBER(Ptr<Object_08B346BC_head>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B346BC_queue_tail, 0x4) {
    GT_STRUCT_BEGIN(Object_08B346BC_queue_tail, 0x4)
    GT_MEMBER(Ptr<Object_08B346BC_head>, next, 0x0);
};

GT_STRUCT(Object_08B34748_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08B34748_answer, 0x8)
    GT_MEMBER(Ptr<Object_08B34748_answer>, next, 0x0);
    GT_MEMBER(u32, owner_thread, 0x4);
};

GT_STRUCT(Object_08B34D18, 0x8) {
    GT_STRUCT_BEGIN(Object_08B34D18, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B34D24, 0x8) {
    GT_STRUCT_BEGIN(Object_08B34D24, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B34E44, 0xc) {
    GT_STRUCT_BEGIN(Object_08B34E44, 0xc)
    GT_MEMBER(Ptr<Object_08B34E44_after>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B34E44_after>, f4, 0x4);
    GT_MEMBER(u32[1], class_lists, 0x8);
};

GT_STRUCT(Object_08B34E44_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B34E44_2, 0x1c)
    GT_MEMBER(Ptr<Object_08B34E44_after>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B34E44_2>, prev, 0x4);
    GT_MEMBER(Ptr<Object_08B34E44_2>, next, 0x8);
    GT_MEMBER(u32, memory_block, 0xc);
    GT_MEMBER(Ptr<Object_08B35254_base>, base, 0x10);
    GT_MEMBER(u16, size_class, 0x14);
    GT_MEMBER(u16, capacity, 0x18);
    GT_MEMBER(u16, free_count, 0x1a);
};

GT_STRUCT(Object_08B34E44_after, 0x14) {
    GT_STRUCT_BEGIN(Object_08B34E44_after, 0x14)
    GT_MEMBER(Ptr<Object_08B34E44_after>, full_prev, 0x0);
    GT_MEMBER(Ptr<Object_08B34E44_after>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B34E44_2>, f8, 0x8);
    GT_MEMBER(u32, memory_block, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B34FD4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B34FD4, 0x4)
    GT_MEMBER(Ptr<Object_08B34FD4_table>, table, 0x0);
};

GT_STRUCT(Object_08B34FD4_1, 0x170) {
    GT_STRUCT_BEGIN(Object_08B34FD4_1, 0x170)
    GT_MEMBER(Ptr<Object_08B34FD4_table>, first_table, 0x168);
    GT_MEMBER(Ptr<Object_08B34FD4_table>, last_table, 0x16c);
};

GT_STRUCT(Object_08B34FD4_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B34FD4_entry, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08B34FD4_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08B34FD4_table, 0x10)
    GT_MEMBER(Ptr<Object_08B34FD4_table>, next, 0x4);
    GT_MEMBER(u32, count, 0xc);
};

GT_STRUCT(Object_08B350C8, 0x170) {
    GT_STRUCT_BEGIN(Object_08B350C8, 0x170)
    GT_MEMBER(u32, first_table, 0x168);
    GT_MEMBER(Ptr<Object_08B350C8_prev>, last_table, 0x16c);
};

GT_STRUCT(Object_08B350C8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B350C8_1, 0x10)
    GT_MEMBER(Ptr<Object_08B350C8_prev>, prev, 0x0);
    GT_MEMBER(Ptr<Object_08B350C8_1>, next, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, count, 0xc);
};

GT_STRUCT(Object_08B350C8_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B350C8_entry, 0x1c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B350C8_prev, 0x8) {
    GT_STRUCT_BEGIN(Object_08B350C8_prev, 0x8)
    GT_MEMBER(u32, next, 0x4);
};

GT_STRUCT(Object_08B35184_element, 0x10) {
    GT_STRUCT_BEGIN(Object_08B35184_element, 0x10)
    GT_MEMBER(u32, memory_block, 0xc);
};

GT_STRUCT(Object_08B35184_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B35184_entry, 0xc)
    GT_MEMBER(u32, element, 0x0);
};

GT_STRUCT(Object_08B35184_next, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B35184_next, 0x1c)
    GT_MEMBER(Ptr<Object_08B35184_next>, next, 0x4);
    GT_MEMBER(u32, memory_block, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B35184_entry, entry, 0x10);
};

GT_STRUCT(Object_08B35254_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08B35254_base, 0x4)
    GT_MEMBER(Ptr<Object_08B35254_base>, f0, 0x0);
};

GT_STRUCT(Object_08B35254_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08B35254_entry, 0x18)
    GT_MEMBER(Ptr<Object_08B34E44_2>, page, 0x10);
    GT_MEMBER(Ptr<Object_08B35254_base>, base, 0x14);
};

GT_STRUCT(Object_08B35254_head_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B35254_head_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B34E44_2>, f0, 0x0);
};

GT_STRUCT(Object_08B354AC, 0x28) {
    GT_STRUCT_BEGIN(Object_08B354AC, 0x28)
    GT_MEMBER(u32, low, 0x20);
    GT_MEMBER(u32, high, 0x24);
};

GT_STRUCT(Object_08B35598, 0x10) {
    GT_STRUCT_BEGIN(Object_08B35598, 0x10)
    GT_MEMBER(u32, name, 0x0);
    GT_MEMBER(u32, type, 0x4);
    GT_MEMBER(u32, size, 0x8);
    GT_MEMBER(u32, address, 0xc);
};

GT_STRUCT(Object_08B356C8, 0x170) {
    GT_STRUCT_BEGIN(Object_08B356C8, 0x170)
    GT_MEMBER(Ptr<Object_08B356C8_1>, first_table, 0x168);
    GT_MEMBER(Ptr<Object_08B356C8_1>, last_table, 0x16c);
};

GT_STRUCT(Object_08B356C8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B356C8_1, 0x10)
    GT_MEMBER(Ptr<Object_08B356C8_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B356C8_1>, next, 0x4);
    GT_MEMBER(u32, count, 0xc);
};

GT_STRUCT(Object_08B356C8_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08B356C8_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B356C8_slot, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B356C8_slot, 0x1c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B35E30, 0x380) {
    GT_STRUCT_BEGIN(Object_08B35E30, 0x380)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B78360>, first_stream, 0x4);
    GT_MEMBER(Ptr<Object_08B78360>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B78360>, last_stream, 0xc);
    GT_MEMBER(u32, initialized, 0x38);
    GT_MEMBER(u32, destroy_callback, 0x3c);
    GT_MEMBER(Ptr<Object_08B7AE14_block>, block, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(Ptr<Object_08B81630_1>, f48, 0x48);
    GT_MEMBER(Ptr<Object_08B7AE14_table>, block_table, 0x4c);
    GT_MEMBER(u32, buffer, 0x54);
    GT_MEMBER(Ptr<Object_08B7AE14_next>, ring, 0x148);
    GT_MEMBER(Object_08B783B8_result, stream_pool, 0x25c);
    GT_MEMBER(u32, key, 0x37c);
};

GT_STRUCT(Object_08B36290, 0x20) {
    GT_STRUCT_BEGIN(Object_08B36290, 0x20)
    GT_MEMBER(u32, vtable, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B362A4, 0x20) {
    GT_STRUCT_BEGIN(Object_08B362A4, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B362F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08B362F0, 0x4)
    GT_MEMBER(Ptr<s8>, f0, 0x0);
};

GT_STRUCT(Object_08B36348, 0xc) {
    GT_STRUCT_BEGIN(Object_08B36348, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B36358, 0x20) {
    GT_STRUCT_BEGIN(Object_08B36358, 0x20)
    GT_MEMBER(Ptr<Object_08B36358_0>, vtable, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B36358_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08B36358_0, 0x14)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B372D4, 0x24) {
    GT_STRUCT_BEGIN(Object_08B372D4, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer, 0x20);
};

GT_STRUCT(Object_08B37314, 0x24) {
    GT_STRUCT_BEGIN(Object_08B37314, 0x24)
    GT_MEMBER(u32, vtable, 0x0);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B3744C, 0x28) {
    GT_STRUCT_BEGIN(Object_08B3744C, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer, 0x20);
    GT_MEMBER(u32, capacity, 0x24);
};

GT_STRUCT(Object_08B3749C, 0x28) {
    GT_STRUCT_BEGIN(Object_08B3749C, 0x28)
    GT_MEMBER(u32, vtable, 0x0);
    GT_MEMBER(u32, buffer, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B376F4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B376F4, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B379E0_buckets>, buckets, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3772C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3772C, 0x10)
    GT_MEMBER(Ptr<Object_08B3772C_1>, entries, 0x4);
    GT_MEMBER(u32, count, 0xc);
};

GT_STRUCT(Object_08B3772C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3772C_1, 0x8)
    GT_MEMBER(Ptr<Object_08B3772C_child>, first_child, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B3772C_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08B3772C_2, 0x18)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(Ptr<Object_08B37954_output>, output, 0xc);
    GT_MEMBER(u32, position, 0x10);
    GT_MEMBER(u32, saved_position, 0x14);
};

GT_STRUCT(Object_08B3772C_child, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3772C_child, 0x10)
    GT_MEMBER(Ptr<Object_08B3772C_object>, f4, 0x4);
    GT_MEMBER(u32, node_index, 0x8);
    GT_MEMBER(Ptr<Object_08B3772C_child>, next, 0xc);
};

GT_STRUCT(Object_08B3772C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3772C_object, 0x4)
    GT_MEMBER(u32, offset, 0x0);
};

GT_STRUCT(Object_08B37954_output, 0x8) {
    GT_STRUCT_BEGIN(Object_08B37954_output, 0x8)
    GT_MEMBER(u32, position_offset, 0x0);
    GT_MEMBER(u32, match_offset, 0x4);
};

GT_STRUCT(Object_08B379E0_buckets, 0x8) {
    GT_STRUCT_BEGIN(Object_08B379E0_buckets, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B379E0_owner, 0x8) {
    GT_STRUCT_BEGIN(Object_08B379E0_owner, 0x8)
    GT_MEMBER(Ptr<Object_08B379E0_owner_0>, f0, 0x0);
    GT_MEMBER(u32, use_count, 0x4);
};

GT_STRUCT(Object_08B379E0_owner_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B379E0_owner_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B37B34, 0x20) {
    GT_STRUCT_BEGIN(Object_08B37B34, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B37C24_table>, entries, 0x4);
    GT_MEMBER(u32, bit_index, 0x8);
    GT_MEMBER(u32, string_bit_index, 0xc);
    GT_MEMBER(u32, count, 0x10);
    GT_MEMBER(Object_08C5086C, list, 0x14);
};

GT_STRUCT(Object_08B37B44, 0x8) {
    GT_STRUCT_BEGIN(Object_08B37B44, 0x8)
    GT_MEMBER(Ptr<Object_08B37B44_node>, node, 0x4);
};

GT_STRUCT(Object_08B37B44_node, 0x24) {
    GT_STRUCT_BEGIN(Object_08B37B44_node, 0x24)
    GT_MEMBER(u16, kind, 0x8);
    GT_MEMBER(Object_08B37B44, child_list, 0x14);
    GT_MEMBER(Object_08B37B44, f1C, 0x1c);
};

GT_STRUCT(Object_08B37B44_result, 0x0) {
    GT_STRUCT_BEGIN(Object_08B37B44_result, 0x0)
};

GT_STRUCT(Object_08B37C24_edge, 0x10) {
    GT_STRUCT_BEGIN(Object_08B37C24_edge, 0x10)
    GT_MEMBER(u32, type, 0x4);
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B37C24_edge>, fC, 0xc);
};

GT_STRUCT(Object_08B37C24_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08B37C24_table, 0x4)
    GT_MEMBER(Ptr<Object_08C5060C>, head, 0x0);
};

GT_STRUCT(Object_08B37E30_begin, 0x10) {
    GT_STRUCT_BEGIN(Object_08B37E30_begin, 0x10)
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_08B380C4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B380C4_3, 0x8)
    GT_MEMBER(Ptr<Object_08B380C4_object>, f4, 0x4);
};

GT_STRUCT(Object_08B380C4_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08B380C4_object, 0x8)
    GT_MEMBER(Ptr<Object_08C5060C_table>, table, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08B38160_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38160_1, 0x8)
    GT_MEMBER(Ptr<Object_08B38160_term>, term, 0x4);
};

GT_STRUCT(Object_08B38160_term, 0x24) {
    GT_STRUCT_BEGIN(Object_08B38160_term, 0x24)
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(Object_08B380C4_3, fC, 0xc);
    GT_MEMBER(Object_08B38160_1, node, 0x14);
    GT_MEMBER(Object_08B38160_1, f1C, 0x1c);
};

GT_STRUCT(Object_08B3883C_shared, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3883C_shared, 0x8)
    GT_MEMBER(Ptr<Object_08B3883C_table>, table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B3883C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3883C_table, 0x8)
    GT_MEMBER(u32, destroy_method, 0x4);
};

GT_STRUCT(Object_08B39484_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B39484_1, 0x8)
    GT_MEMBER(Ptr<Object_08C4F1B4>, member, 0x4);
};

GT_STRUCT(Object_08B388FC, 0x14) {
    GT_STRUCT_BEGIN(Object_08B388FC, 0x14)
    GT_MEMBER(Ptr<Object_08B1EB40>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B39804_2>, limit, 0x4);
    GT_MEMBER(Object_08A4DF6C, current, 0x8);
    GT_MEMBER(Object_08B39484_1, slot, 0xc);
};

GT_STRUCT(Object_08B38A84_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B38A84_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B38B40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B38B40_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B38B40_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B38B40_2, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_08B39804, 0x8) {
    GT_STRUCT_BEGIN(Object_08B39804, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B38C00>, owner, 0x4);
};

GT_STRUCT(Object_08B38C00, 0x24) {
    GT_STRUCT_BEGIN(Object_08B38C00, 0x24)
    GT_MEMBER(Ptr<Object_08B38C00_0>, method_table, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08C4F1B4>, buffer, 0x10);
    GT_MEMBER(Object_08B39804, f14, 0x14);
    GT_MEMBER(Object_08B39804, f1C, 0x1c);
};

GT_STRUCT(Object_08B38C00_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38C00_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B38C00_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38C00_2, 0x8)
    GT_MEMBER(Ptr<Object_08B38C00_first>, f4, 0x4);
};

GT_STRUCT(Object_08B38C00_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38C00_3, 0x8)
    GT_MEMBER(Ptr<Object_08B38C00_second>, f4, 0x4);
};

GT_STRUCT(Object_08B38C00_first, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38C00_first, 0x8)
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B38C00_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38C00_second, 0x8)
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B38C78_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38C78_2, 0x8)
    GT_MEMBER(Ptr<Object_08B38C00_first>, f4, 0x4);
};

GT_STRUCT(Object_08B38C78_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38C78_3, 0x8)
    GT_MEMBER(Ptr<Object_08B38C00_second>, f4, 0x4);
};

GT_STRUCT(Object_08B38CF0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B38CF0, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0xc);
    GT_MEMBER(Ptr<Object_08B38CF0_shared>, shared, 0x10);
    GT_MEMBER(Object_08B39804, f14, 0x14);
    GT_MEMBER(Object_08B39804, f1C, 0x1c);
};

GT_STRUCT(Object_08B38CF0_shared, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38CF0_shared, 0x8)
    GT_MEMBER(Ptr<Object_08B38CF0_vtable>, vtable, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08B38CF0_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08B38CF0_vtable, 0x8)
    GT_MEMBER(u32, destroy_method, 0x4);
};

GT_STRUCT(Object_08B39424_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B39424_1, 0x8)
    GT_MEMBER(Ptr<Object_08C4F1B4>, member, 0x4);
};

GT_STRUCT(Object_08B394E4, 0x24) {
    GT_STRUCT_BEGIN(Object_08B394E4, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u32, second_member_methods, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, initial_member_methods, 0x14);
    GT_MEMBER(Ptr<Object_08B394E4_node>, node, 0x18);
    GT_MEMBER(u32, final_member_methods, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B394E4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B394E4_3, 0x8)
    GT_MEMBER(Ptr<Object_08B394E4_node>, node, 0x4);
};

GT_STRUCT(Object_08B394E4_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B394E4_node, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B39548, 0x24) {
    GT_STRUCT_BEGIN(Object_08B39548, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u16, first_half, 0x8);
    GT_MEMBER(u16, second_half, 0xa);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, initial_member_methods, 0x14);
    GT_MEMBER(Ptr<Object_08B39548_node>, node, 0x18);
    GT_MEMBER(u32, final_member_methods, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08B39548_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B39548_3, 0x8)
    GT_MEMBER(Ptr<Object_08B39548_node>, node, 0x4);
};

GT_STRUCT(Object_08B39548_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08B39548_node, 0x8)
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08B395AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B395AC, 0x8)
    GT_MEMBER(u32, first_vtable, 0x0);
    GT_MEMBER(Ptr<Object_08B395AC_held>, held, 0x4);
};

GT_STRUCT(Object_08B395AC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08B395AC_2, 0x8)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(Ptr<Object_08B395AC_held>, held, 0x4);
};

GT_STRUCT(Object_08B395AC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08B395AC_3, 0x8)
    GT_MEMBER(Ptr<Object_08B395AC_other>, f4, 0x4);
};

GT_STRUCT(Object_08B395AC_held, 0x8) {
    GT_STRUCT_BEGIN(Object_08B395AC_held, 0x8)
    GT_MEMBER(Ptr<Object_08B395AC_vtable>, f0, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08B395AC_obj_add_ref, 0x8) {
    GT_STRUCT_BEGIN(Object_08B395AC_obj_add_ref, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B395AC_other, 0xa) {
    GT_STRUCT_BEGIN(Object_08B395AC_other, 0xa)
    GT_MEMBER(u16, kind, 0x8);
};

GT_STRUCT(Object_08B395AC_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08B395AC_vtable, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B396D4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08B396D4_2, 0x4)
    GT_MEMBER(u32, code, 0x0);
};

GT_STRUCT(Object_08B39804_2, 0x1) {
    GT_STRUCT_BEGIN(Object_08B39804_2, 0x1)
    GT_MEMBER(u8, current, 0x0);
};

GT_STRUCT(Object_08B398CC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B398CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B398CC_payload>, f4, 0x4);
};

GT_STRUCT(Object_08B398CC_payload, 0x8) {
    GT_STRUCT_BEGIN(Object_08B398CC_payload, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B39B80_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08B39B80_block, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B3A37C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3A37C, 0x4)
    GT_MEMBER(u32, state, 0x0);
};

GT_STRUCT(Object_08B3A37C_r, 0x0) {
    GT_STRUCT_BEGIN(Object_08B3A37C_r, 0x0)
};

GT_STRUCT(Object_08B3A410, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3A410, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, length, 0x4);
};

GT_STRUCT(Object_08B3A480_1, 0xa) {
    GT_STRUCT_BEGIN(Object_08B3A480_1, 0xa)
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(Object_08B215B8_2, f4, 0x4);
};

GT_STRUCT(Object_08B3A778_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B3A778_1, 0x14)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B5F174>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_088AFB3C_next>, f10, 0x10);
};

GT_STRUCT(Object_08B3A778_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3A778_node, 0x1c)
    GT_MEMBER(Ptr<Object_08B3A778_node>, next, 0x0);
    GT_MEMBER(Object_08B3A778_1, f8, 0x8);
};

GT_STRUCT(Object_08B3B900_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08B3B900_1, 0x14)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B3B900_new_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3B900_new_node, 0x1c)
    GT_MEMBER(Ptr<Object_08B3B900_new_node>, next, 0x0);
    GT_MEMBER(Object_08B3B900_1, f8, 0x8);
};

GT_STRUCT(Object_08B3B900_next_old, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3B900_next_old, 0x1c)
    GT_MEMBER(Ptr<Object_08B3B900_next_old>, f0, 0x0);
    GT_MEMBER(Object_08B3B900_1, f8, 0x8);
};

GT_STRUCT(Object_08B3CA7C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_2, 0xc)
    GT_MEMBER(Ptr<u8>, masks, 0x0);
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_08B3CA7C_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_begin, 0x8)
    GT_MEMBER(Ptr<Object_08B5F174>, low, 0x0);
    GT_MEMBER(Ptr<Object_08838DA8_1>, high, 0x4);
};

GT_STRUCT(Object_08B3CA7C_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_entry, 0x10)
    GT_MEMBER(Ptr<Object_08B3CA7C_final_owner>, owner, 0x4);
    GT_MEMBER(u32, id, 0x8);
    GT_MEMBER(Ptr<Object_08B3CA7C_entry>, fC, 0xc);
};

GT_STRUCT(Object_08B3CA7C_final_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_final_owner, 0x4)
    GT_MEMBER(Ptr<Object_08B3CA7C_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_08B3CA7C_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_node, 0x1c)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B3CA7C_node_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_node_v2, 0x1c)
    GT_MEMBER(Ptr<Object_08B3CA7C_node_v2>, f0, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B3CA7C_node_v3, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_node_v3, 0x1c)
    GT_MEMBER(Ptr<Object_08B3CA7C_node_v3>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B3CA7C_node_v4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_node_v4, 0x1c)
    GT_MEMBER(Ptr<Object_08B3CA7C_node_v4>, f0, 0x0);
    GT_MEMBER(Object_08B3B900_1, f8, 0x8);
};

GT_STRUCT(Object_08B3CA7C_node_v5, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_node_v5, 0x1c)
    GT_MEMBER(Ptr<Object_08B3CA7C_node_v5>, f0, 0x0);
    GT_MEMBER(Object_08B3A778_1, f8, 0x8);
};

GT_STRUCT(Object_08B3CA7C_other, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_other, 0x4)
    GT_MEMBER(Ptr<Object_08B3CA7C_other_0>, f0, 0x0);
};

GT_STRUCT(Object_08B3CA7C_other_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_other_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3CA7C_vtable, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3CA7C_vtable, 0x1c)
    GT_MEMBER(u32, left_getter, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B3D4B8_at_, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_at_, 0x10)
    GT_MEMBER(Ptr<Object_08B3D4B8_object>, fC, 0xc);
};

GT_STRUCT(Object_08B3D4B8_at__v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_at__v2, 0x10)
    GT_MEMBER(Ptr<Object_08B3D4B8_object_v2>, fC, 0xc);
};

GT_STRUCT(Object_08B3D4B8_held, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_held, 0x8)
    GT_MEMBER(Ptr<Object_08B3D4B8_held_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B3D4B8_held_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_held_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B3D4B8_item, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_item, 0x10)
    GT_MEMBER(Ptr<Object_08B380C4_object>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B3D4B8_item>, fC, 0xc);
};

GT_STRUCT(Object_08B3D4B8_key_text, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_key_text, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B3D4B8_pair_value, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_pair_value, 0xc)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3D4B8_text, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_text, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, length, 0x4);
};

GT_STRUCT(Object_08B3D4B8_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_node, 0x1c)
    GT_MEMBER(Ptr<Object_08B3D4B8_node>, f0, 0x0);
    GT_MEMBER(Object_08B3D4B8_pair_value, f8, 0x8);
    GT_MEMBER(Object_08B3D4B8_text, f14, 0x14);
};

GT_STRUCT(Object_08B3D4B8_object, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_object, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B3D4B8_held>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B3D4B8_object>, fC, 0xc);
};

GT_STRUCT(Object_08B3D4B8_object_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_object_v2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B380C4_object>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B3D4B8_object_v2>, fC, 0xc);
};

GT_STRUCT(Object_08B3D4B8_reference, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_reference, 0x4)
    GT_MEMBER(Ptr<Object_08B3D4B8_reference_0>, f0, 0x0);
};

GT_STRUCT(Object_08B3D4B8_reference_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_reference_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3D4B8_tree_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08B3D4B8_tree_node, 0x20)
    GT_MEMBER(Object_08B3D4B8_key_text, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B3D4B8_held>, f1C, 0x1c);
};

GT_STRUCT(Object_08B3DF88, 0x30) {
    GT_STRUCT_BEGIN(Object_08B3DF88, 0x30)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B3DFD0, 0x30) {
    GT_STRUCT_BEGIN(Object_08B3DFD0, 0x30)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B3E1A8, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B3E1A8, 0x2c)
    GT_MEMBER(u32, buffer, 0x20);
    GT_MEMBER(u32, capacity, 0x24);
    GT_MEMBER(u32, offset, 0x28);
};

GT_STRUCT(Object_08B3E280, 0x60) {
    GT_STRUCT_BEGIN(Object_08B3E280, 0x60)
    GT_MEMBER(s16, voice_id, 0x0);
    GT_MEMBER(Ptr<Object_0880D054_2>, block, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, size, 0xc);
    GT_MEMBER(u32, x, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(s16, channel_key, 0x16);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(s16, voice_group, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(Ptr<u8>, f58, 0x58);
    GT_MEMBER(u32, heap, 0x5c);
};

GT_STRUCT(Object_08B3E5A4, 0x60) {
    GT_STRUCT_BEGIN(Object_08B3E5A4, 0x60)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
};

GT_STRUCT(Object_08B3E5F8, 0x60) {
    GT_STRUCT_BEGIN(Object_08B3E5F8, 0x60)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(s16, channel, 0x16);
    GT_MEMBER(s16, pending, 0x28);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, block_pointer, 0x5c);
};

GT_STRUCT(Object_08B3E65C, 0x5c) {
    GT_STRUCT_BEGIN(Object_08B3E65C, 0x5c)
    GT_MEMBER(u16, number, 0x0);
    GT_MEMBER(Ptr<Object_08838DA8_1>, buffer, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B42850_base_high>, size, 0xc);
    GT_MEMBER(Ptr<Object_08B3E6BC_result>, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(s16, group, 0x16);
    GT_MEMBER(u32, key_low, 0x18);
    GT_MEMBER(u32, key_high, 0x1c);
    GT_MEMBER(u32, previous_key_low, 0x20);
    GT_MEMBER(u32, previous_key_high, 0x24);
    GT_MEMBER(s16, f28, 0x28);
    GT_MEMBER(Ptr<Object_0880D054_2>, copy_buffer, 0x58);
};

GT_STRUCT(Object_08B3E670, 0x20) {
    GT_STRUCT_BEGIN(Object_08B3E670, 0x20)
    GT_MEMBER(Ptr<Object_0880D054_2>, f4, 0x4);
    GT_MEMBER(u32, length, 0xc);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B3E6BC_result, 0x484) {
    GT_STRUCT_BEGIN(Object_08B3E6BC_result, 0x484)
    GT_MEMBER(Ptr<Object_08B42618_1>, item, 0x0);
    GT_MEMBER(Ptr<Object_08B3E6BC_result>, f8, 0x8);
    GT_MEMBER(u8, f400, 0x400);
    GT_MEMBER(u8[127], f401, 0x401);
    GT_MEMBER(u32, f480, 0x480);
};

GT_STRUCT(Object_08B3E714, 0x18) {
    GT_STRUCT_BEGIN(Object_08B3E714, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B3E744, 0x18) {
    GT_STRUCT_BEGIN(Object_08B3E744, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B3E744_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08B3E744_1, 0x18)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B3E778, 0x18) {
    GT_STRUCT_BEGIN(Object_08B3E778, 0x18)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, second_name, 0x10);
    GT_MEMBER(Ptr<Object_088EAA34>, f14, 0x14);
};

GT_STRUCT(Object_08B3E788, 0x50) {
    GT_STRUCT_BEGIN(Object_08B3E788, 0x50)
    GT_MEMBER(u16, id, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(Object_08B3F7CC, record, 0x12);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, stamp_low, 0x38);
    GT_MEMBER(u32, stamp_high, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, version_low, 0x48);
    GT_MEMBER(u32, version_high, 0x4c);
};

GT_STRUCT(Object_08B3E8B4, 0x648) {
    GT_STRUCT_BEGIN(Object_08B3E8B4, 0x648)
    GT_MEMBER(u8, first_block, 0x0);
    GT_MEMBER(u8, second_block, 0x320);
    GT_MEMBER(u32, f640, 0x640);
    GT_MEMBER(u32, throttle_counter, 0x644);
};

GT_STRUCT(Object_08B3EA3C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3EA3C_entry, 0x8)
    GT_MEMBER(u32, magnitude, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B3E908_320, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3E908_320, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B3E908, 0x648) {
    GT_STRUCT_BEGIN(Object_08B3E908, 0x648)
    GT_MEMBER(Object_08B3EA3C_entry[100], entries, 0x0);
    GT_MEMBER(Object_08B3E908_320[100], value_pairs, 0x320);
    GT_MEMBER(u32, insert_index, 0x640);
    GT_MEMBER(u32, entry_count, 0x644);
};

GT_STRUCT(Object_08B3E908_entries, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3E908_entries, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08B3EBFC_next, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3EBFC_next, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B3EBFC_next>, f8, 0x8);
};

GT_STRUCT(Object_08B3ED00, 0x18) {
    GT_STRUCT_BEGIN(Object_08B3ED00, 0x18)
    GT_MEMBER(u32, bank, 0x0);
    GT_MEMBER(u32, format, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, handler, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B3ED24, 0x18) {
    GT_STRUCT_BEGIN(Object_08B3ED24, 0x18)
    GT_MEMBER(u32, handler, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B3EE94_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3EE94_node, 0xc)
    GT_MEMBER(Ptr<u16>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3F098_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3F098_entry, 0xc)
    GT_MEMBER(Ptr<Object_08B42618_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B3F098_entry>, next, 0x8);
};

GT_STRUCT(Object_08B3F144_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3F144_node, 0xc)
    GT_MEMBER(Ptr<Object_08B42618_1>, record, 0x0);
    GT_MEMBER(Ptr<Object_08B3F144_node>, next, 0x8);
};

GT_STRUCT(Object_08B3F210_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3F210_node, 0xc)
    GT_MEMBER(Ptr<Object_08B42618_1>, element, 0x0);
    GT_MEMBER(Ptr<Object_08B3F210_node>, next, 0x8);
};

GT_STRUCT(Object_08B3F2B8_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3F2B8_node, 0xc)
    GT_MEMBER(Ptr<Object_08B3F2B8_result>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B3F2B8_node>, next, 0x8);
};

GT_STRUCT(Object_08B3F2B8_result, 0x5) {
    GT_STRUCT_BEGIN(Object_08B3F2B8_result, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B3F3D0_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3F3D0_node, 0xc)
    GT_MEMBER(Ptr<u16>, element, 0x0);
    GT_MEMBER(Ptr<Object_08B3F3D0_node>, next, 0x8);
};

GT_STRUCT(Object_08B3F4D0_after, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3F4D0_after, 0x8)
    GT_MEMBER(Ptr<Object_08B3F4D0_before>, f4, 0x4);
};

GT_STRUCT(Object_08B3F4D0_before, 0xc) {
    GT_STRUCT_BEGIN(Object_08B3F4D0_before, 0xc)
    GT_MEMBER(Ptr<Object_08B3F4D0_after>, next, 0x8);
};

GT_STRUCT(Object_08B3F4D0_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3F4D0_node, 0x4)
    GT_MEMBER(u32, payload, 0x0);
};

GT_STRUCT(Object_08B3F710, 0x30) {
    GT_STRUCT_BEGIN(Object_08B3F710, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B3F7A8, 0x2) {
    GT_STRUCT_BEGIN(Object_08B3F7A8, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B3F7B4, 0x8) {
    GT_STRUCT_BEGIN(Object_08B3F7B4, 0x8)
    GT_MEMBER(u16, packed_value_low, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08B3F8A0, 0x0) {
    GT_STRUCT_BEGIN(Object_08B3F8A0, 0x0)
};

GT_STRUCT(Object_08B3F8A8, 0x0) {
    GT_STRUCT_BEGIN(Object_08B3F8A8, 0x0)
};

GT_STRUCT(Object_08B3F8B0, 0xa) {
    GT_STRUCT_BEGIN(Object_08B3F8B0, 0xa)
    GT_MEMBER(u16, f8, 0x8);
};

GT_STRUCT(Object_08B3F8E8, 0x11) {
    GT_STRUCT_BEGIN(Object_08B3F8E8, 0x11)
    GT_MEMBER(u8, key, 0x10);
};

GT_STRUCT(Object_08B3F8E8_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08B3F8E8_1, 0x6)
    GT_MEMBER(u8, key_byte_0, 0x0);
    GT_MEMBER(u8, key_byte_1, 0x1);
    GT_MEMBER(u8, key_byte_2, 0x2);
    GT_MEMBER(u8, key_byte_3, 0x3);
    GT_MEMBER(u8, key_byte_4, 0x4);
    GT_MEMBER(u8, key_byte_5, 0x5);
};

GT_STRUCT(Object_08B3F964_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08B3F964_1, 0x20)
    GT_MEMBER(Object_08838DA8_1, key, 0x10);
};

GT_STRUCT(Object_08B3FA3C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3FA3C, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B3FA54, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3FA54, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B3FB80, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FB80, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3FB80_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FB80_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3FBF0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FBF0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3FBF0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FBF0_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3FC60, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FC60, 0x10)
    GT_MEMBER(u16[8], halves, 0x0);
};

GT_STRUCT(Object_08B3FCD0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FCD0, 0x10)
    GT_MEMBER(u16[8], halves, 0x0);
};

GT_STRUCT(Object_08B3FD40, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FD40, 0x10)
    GT_MEMBER(u16[8], halves, 0x0);
};

GT_STRUCT(Object_08B3FDB0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3FDB0, 0x10)
    GT_MEMBER(u16[8], halves, 0x0);
};

}  // namespace gt::game
