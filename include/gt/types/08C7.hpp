// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C70034, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70034, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C70034_base, 0x10) {
    GT_STRUCT_BEGIN(Object_08C70034_base, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C70054_base, 0x10) {
    GT_STRUCT_BEGIN(Object_08C70054_base, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C70078, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70078, 0x4)
    GT_MEMBER(u32, info_offset, 0x0);
};

GT_STRUCT(Object_08C70078_bad, 0x18) {
    GT_STRUCT_BEGIN(Object_08C70078_bad, 0x18)
    GT_MEMBER(u32, state, 0x14);
};

GT_STRUCT(Object_08C70078_info, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C70078_info, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C70444, 0x8) {
    GT_STRUCT_BEGIN(Object_08C70444, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C70444_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70444_1, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C70444_info, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C70444_info, 0x7c)
    GT_MEMBER(u32, flags, 0x14);
    GT_MEMBER(u32, sink, 0x78);
};

GT_STRUCT(Object_08C7089C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7089C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7089C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C7089C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C70988, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70988, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C70988_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C70988_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C709A4, 0x88) {
    GT_STRUCT_BEGIN(Object_08C709A4, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08C70A34, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70A34, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C70A34_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C70A34_1, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C70A50, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70A50, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C70A50_base_object, 0x84) {
    GT_STRUCT_BEGIN(Object_08C70A50_base_object, 0x84)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(s8, fill_char, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, position, 0x78);
    GT_MEMBER(Ptr<Object_08C70A50_holder>, f80, 0x80);
};

GT_STRUCT(Object_08C70A50_copy, 0x8) {
    GT_STRUCT_BEGIN(Object_08C70A50_copy, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C70A50_head, 0x10) {
    GT_STRUCT_BEGIN(Object_08C70A50_head, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C70A50_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70A50_holder, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C70A50_ios, 0x18) {
    GT_STRUCT_BEGIN(Object_08C70A50_ios, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C70A50_scratch, 0x8) {
    GT_STRUCT_BEGIN(Object_08C70A50_scratch, 0x8)
    GT_MEMBER(u32, position, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C70A50_sub, 0x18) {
    GT_STRUCT_BEGIN(Object_08C70A50_sub, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C70A50_sub_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C70A50_sub_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C70A50_sub_v3, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C70A50_sub_v3, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C70D2C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C70D2C, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C70D2C_base, 0x10) {
    GT_STRUCT_BEGIN(Object_08C70D2C_base, 0x10)
    GT_MEMBER(u32, flags, 0xc);
};

GT_STRUCT(Object_08C70FE8_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C70FE8_base, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C70FE8_derived, 0x84) {
    GT_STRUCT_BEGIN(Object_08C70FE8_derived, 0x84)
    GT_MEMBER(s8, fill_char, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, host, 0x80);
};

GT_STRUCT(Object_08C70FE8_inner, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C70FE8_inner, 0x7c)
    GT_MEMBER(u32, held, 0x78);
};

GT_STRUCT(Object_08C70FE8_owner, 0x18) {
    GT_STRUCT_BEGIN(Object_08C70FE8_owner, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C70FE8_stream, 0x10) {
    GT_STRUCT_BEGIN(Object_08C70FE8_stream, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C7125C_facet, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7125C_facet, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C7125C_fill_ios, 0x76) {
    GT_STRUCT_BEGIN(Object_08C7125C_fill_ios, 0x76)
    GT_MEMBER(s8, fill_char, 0x74);
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_08C7125C_given, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C7125C_given, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C7125C_given_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C7125C_given_v2, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C7125C_given_v3, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C7125C_given_v3, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C7125C_ios, 0x84) {
    GT_STRUCT_BEGIN(Object_08C7125C_ios, 0x84)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(Ptr<Object_08C7125C_facet>, facet, 0x80);
};

GT_STRUCT(Object_08C7125C_last, 0x18) {
    GT_STRUCT_BEGIN(Object_08C7125C_last, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C7125C_state_ios, 0x18) {
    GT_STRUCT_BEGIN(Object_08C7125C_state_ios, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C7125C_state_ios_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C7125C_state_ios_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C7125C_state_ios_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_08C7125C_state_ios_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C71D00_failed, 0x18) {
    GT_STRUCT_BEGIN(Object_08C71D00_failed, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C71D00_head, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C71D00_head, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C71D00_head_v2, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C71D00_head_v2, 0x7c)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C71D00_ios, 0x84) {
    GT_STRUCT_BEGIN(Object_08C71D00_ios, 0x84)
    GT_MEMBER(s8, fill_char, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, position, 0x78);
    GT_MEMBER(u32, facet, 0x80);
};

GT_STRUCT(Object_08C71D00_state_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08C71D00_state_object, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C71D00_state_object_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C71D00_state_object_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C71D00_state_object_v3, 0x18) {
    GT_STRUCT_BEGIN(Object_08C71D00_state_object_v3, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C71F74_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C71F74_base, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C71F74_base_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C71F74_base_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C71F74_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C71F74_target, 0x4)
    GT_MEMBER(Ptr<Object_08C71F74_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C71F74_target_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C71F74_target_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C72194_buffer, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C72194_buffer, 0x1c)
    GT_MEMBER(Ptr<Object_08C72194_put_pointer>, put_pointer, 0x14);
    GT_MEMBER(u32, end_pointer, 0x18);
};

GT_STRUCT(Object_08C72194_part, 0x10) {
    GT_STRUCT_BEGIN(Object_08C72194_part, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C72194_part_set_error, 0x18) {
    GT_STRUCT_BEGIN(Object_08C72194_part_set_error, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C72194_put_pointer, 0x1) {
    GT_STRUCT_BEGIN(Object_08C72194_put_pointer, 0x1)
    GT_MEMBER(u8, character, 0x0);
};

GT_STRUCT(Object_08C723C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C723C8, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C7240C_p_set_error, 0x18) {
    GT_STRUCT_BEGIN(Object_08C7240C_p_set_error, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C72614_p_set_error, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C72614_p_set_error, 0x7c)
    GT_MEMBER(u32, flags, 0x14);
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C728CC_given, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C728CC_given, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C728CC_given_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C728CC_given_v2, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C728CC_given_v3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C728CC_given_v3, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C728CC_ios, 0x7c) {
    GT_STRUCT_BEGIN(Object_08C728CC_ios, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08C72C44_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C72C44_1, 0x20)
    GT_MEMBER(Object_08B5C450, f1C, 0x1c);
};

GT_STRUCT(Object_08C72C70, 0x4) {
    GT_STRUCT_BEGIN(Object_08C72C70, 0x4)
    GT_MEMBER(Ptr<Object_08C72C70_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C72C70_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08C72C70_vtable, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08C72CF8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C72CF8_1, 0x4)
    GT_MEMBER(Ptr<Object_08C72CF8_object>, f0, 0x0);
};

GT_STRUCT(Object_08C72CF8_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08C72CF8_object, 0x18)
    GT_MEMBER(u32, function_address, 0x14);
};

GT_STRUCT(Object_08C72DB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C72DB0, 0x4)
    GT_MEMBER(Ptr<Object_08C72DB0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C72DB0_vtable, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C72DB0_vtable, 0x1c)
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_08C72DC4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C72DC4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C72DCC, 0x10) {
    GT_STRUCT_BEGIN(Object_08C72DCC, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C72DD4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C72DD4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C72DE4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C72DE4, 0x4)
    GT_MEMBER(Ptr<Object_08C72DE4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C72DE4_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08C72DE4_vtable, 0x24)
    GT_MEMBER(u32, method, 0x20);
};

GT_STRUCT(Object_08C72DF8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C72DF8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C72E00, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C72E00, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C72E08, 0x18) {
    GT_STRUCT_BEGIN(Object_08C72E08, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C72E10, 0x18) {
    GT_STRUCT_BEGIN(Object_08C72E10, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C72E20, 0x4) {
    GT_STRUCT_BEGIN(Object_08C72E20, 0x4)
    GT_MEMBER(Ptr<Object_08C72E20_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C72E20_vtable, 0x34) {
    GT_STRUCT_BEGIN(Object_08C72E20_vtable, 0x34)
    GT_MEMBER(u32, method, 0x30);
};

GT_STRUCT(Object_08C72E94, 0x10) {
    GT_STRUCT_BEGIN(Object_08C72E94, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C72EA4, 0x14) {
    GT_STRUCT_BEGIN(Object_08C72EA4, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C72EAC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C72EAC, 0x1c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C72F14_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C72F14_1, 0x20)
    GT_MEMBER(Ptr<Object_0880D054_2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0880D054_2>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0880D054_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_0880D054_2>, f10, 0x10);
    GT_MEMBER(Ptr<Object_0880D054_2>, f14, 0x14);
    GT_MEMBER(Object_08B5C450, f1C, 0x1c);
};

GT_STRUCT(Object_08C72F60_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C72F60_1, 0x20)
    GT_MEMBER(Ptr<Object_0880D054_2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0880D054_2>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0880D054_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_0880D054_2>, f10, 0x10);
    GT_MEMBER(Ptr<Object_0880D054_2>, last, 0x14);
    GT_MEMBER(Object_08B5C450, f1C, 0x1c);
};

GT_STRUCT(Object_08C72FC4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C72FC4, 0xc)
    GT_MEMBER(Ptr<Object_08C72FC4_next>, next, 0x8);
};

GT_STRUCT(Object_08C72FC4_next, 0x1) {
    GT_STRUCT_BEGIN(Object_08C72FC4_next, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C73010, 0x10) {
    GT_STRUCT_BEGIN(Object_08C73010, 0x10)
    GT_MEMBER(Ptr<Object_08C73010_table>, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C73010_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08C73010_table, 0x20)
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_08C7303C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C7303C, 0x10)
    GT_MEMBER(Ptr<Object_08C7303C_vtable>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08C7303C_cursor>, f8, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C7303C_cursor, 0x1) {
    GT_STRUCT_BEGIN(Object_08C7303C_cursor, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C7303C_vtable, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C7303C_vtable, 0x2c)
    GT_MEMBER(u32, method, 0x28);
};

GT_STRUCT(Object_08C73070, 0x10) {
    GT_STRUCT_BEGIN(Object_08C73070, 0x10)
    GT_MEMBER(Ptr<Object_08C73070_table>, f0, 0x0);
    GT_MEMBER(Ptr<u8>, cursor, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C73070_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08C73070_table, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08C7309C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C7309C, 0xc)
    GT_MEMBER(Ptr<Object_08C7309C_table>, f0, 0x0);
    GT_MEMBER(u32, begin, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08C7309C_table, 0x30) {
    GT_STRUCT_BEGIN(Object_08C7309C_table, 0x30)
    GT_MEMBER(u32, method, 0x2c);
};

GT_STRUCT(Object_08C730E4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C730E4, 0xc)
    GT_MEMBER(Ptr<Object_08C730E4_vtable>, method_table, 0x0);
    GT_MEMBER(u32, bottom, 0x4);
    GT_MEMBER(u32, top, 0x8);
};

GT_STRUCT(Object_08C730E4_vtable, 0x30) {
    GT_STRUCT_BEGIN(Object_08C730E4_vtable, 0x30)
    GT_MEMBER(u32, method, 0x2c);
};

GT_STRUCT(Object_08C7311C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C7311C, 0x1c)
    GT_MEMBER(Ptr<Object_08C7311C_vtable>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08C7311C_at_>, cursor, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08C7311C_at_, 0x1) {
    GT_STRUCT_BEGIN(Object_08C7311C_at_, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C7311C_vtable, 0x38) {
    GT_STRUCT_BEGIN(Object_08C7311C_vtable, 0x38)
    GT_MEMBER(u32, method, 0x34);
};

GT_STRUCT(Object_08C73160_smaller, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73160_smaller, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7327C_smaller, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7327C_smaller, 0x4)
    GT_MEMBER(u32, chunk_size, 0x0);
};

GT_STRUCT(Object_08C73368_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C73368_1, 0x20)
    GT_MEMBER(Object_08B5C450, f1C, 0x1c);
};

GT_STRUCT(Object_08C733EC, 0x10) {
    GT_STRUCT_BEGIN(Object_08C733EC, 0x10)
    GT_MEMBER(Ptr<Object_08C733EC_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08C733EC_next>, next, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C733EC_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08C733EC_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C733EC_next, 0x1) {
    GT_STRUCT_BEGIN(Object_08C733EC_next, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C73484, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73484, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7348C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7348C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73498, 0xc) {
    GT_STRUCT_BEGIN(Object_08C73498, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C734B0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C734B0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C734BC, 0x0) {
    GT_STRUCT_BEGIN(Object_08C734BC, 0x0)
};

GT_STRUCT(Object_08C734C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C734C4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C734DC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C734DC, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C734E4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C734E4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C734F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C734F0, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C734FC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C734FC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73504, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73504, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7350C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7350C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73518, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73518, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73524, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73524, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73564, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73564, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7357C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7357C, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08C7358C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7358C, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08C735D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C735D0, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C73718_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73718_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73724_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73724_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C73730, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73730, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73730_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73730_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73744, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73744, 0x4)
    GT_MEMBER(u32, left, 0x0);
};

GT_STRUCT(Object_08C73744_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73744_1, 0x4)
    GT_MEMBER(u32, right, 0x0);
};

GT_STRUCT(Object_08C737B8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C737B8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C737C0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C737C0, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C737D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C737D0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C737D0_2, 0x0) {
    GT_STRUCT_BEGIN(Object_08C737D0_2, 0x0)
};

GT_STRUCT(Object_08C73830, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73830, 0x4)
    GT_MEMBER(u32, text, 0x0);
};

GT_STRUCT(Object_08C7388C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7388C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C738E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C738E8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73918, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73918, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73920, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73920, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C739C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C739C4_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08C739D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C739D0, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, left, 0x0);
};

GT_STRUCT(Object_08C739D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C739D0_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, right, 0x0);
};

GT_STRUCT(Object_08C739D0_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08C739D0_shorter, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73A28, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73A28, 0x4)
    GT_MEMBER(u32, buffer, 0x0);
};

GT_STRUCT(Object_08C73A98, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73A98, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73B34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73B34_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C73BF4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73BF4_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C73C00, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73C00, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73C98_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73C98_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C73E84, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73E84, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08C73EFC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73EFC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73F3C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73F3C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73F3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73F3C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73F4C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73F4C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73F4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C73F4C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C73F64, 0xc) {
    GT_STRUCT_BEGIN(Object_08C73F64, 0xc)
    GT_MEMBER(u32, length, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C73F64_result, 0xd) {
    GT_STRUCT_BEGIN(Object_08C73F64_result, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08C73F80, 0xc) {
    GT_STRUCT_BEGIN(Object_08C73F80, 0xc)
    GT_MEMBER(Object_08B60804, reference_count, 0x8);
};

GT_STRUCT(Object_08C74068, 0x4) {
    GT_STRUCT_BEGIN(Object_08C74068, 0x4)
    GT_MEMBER(u32, left, 0x0);
};

GT_STRUCT(Object_08C74068_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C74068_3, 0x4)
    GT_MEMBER(u32, right, 0x0);
};

GT_STRUCT(Object_08C74240, 0x4) {
    GT_STRUCT_BEGIN(Object_08C74240, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C74360, 0x4) {
    GT_STRUCT_BEGIN(Object_08C74360, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C74458, 0x10) {
    GT_STRUCT_BEGIN(Object_08C74458, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, length, 0x4);
    GT_MEMBER(Object_08B60804, share_state, 0x8);
    GT_MEMBER(Object_0880D054_2, inline_buffer, 0xc);
};

GT_STRUCT(Object_08C74458_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08C74458_block, 0x10)
    GT_MEMBER(u32, length, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0880D054_2, area, 0xc);
};

GT_STRUCT(Object_08C746F0_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08C746F0_block, 0x10)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, chars, 0xc);
};

GT_STRUCT(Object_08C74B00, 0xc) {
    GT_STRUCT_BEGIN(Object_08C74B00, 0xc)
    GT_MEMBER(Object_08B60804, reference_count, 0x8);
};

GT_STRUCT(Object_08C74B68, 0x4) {
    GT_STRUCT_BEGIN(Object_08C74B68, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08C74B68_block, 0x10) {
    GT_STRUCT_BEGIN(Object_08C74B68_block, 0x10)
    GT_MEMBER(Object_0880D054_2, buffer, 0xc);
};

GT_STRUCT(Object_08C74D38, 0x4) {
    GT_STRUCT_BEGIN(Object_08C74D38, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7506C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7506C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C750C0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C750C0, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C75170, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75170, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C751B0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C751B0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C751C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C751C8, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C75218, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75218, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C752BC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C752BC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C754BC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C754BC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C75504_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75504_2, 0x4)
    GT_MEMBER(Ptr<u8>, source, 0x0);
};

GT_STRUCT(Object_08C75510, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75510, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C75524, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75524, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C75580, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75580, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C755A0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C755A0, 0x4)
    GT_MEMBER(u32, total, 0x0);
};

GT_STRUCT(Object_08C755A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C755A0_1, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08C755F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C755F8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C75648, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75648, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C75684, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75684, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C756C4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C756C4, 0x4)
    GT_MEMBER(u32, char_address, 0x0);
};

GT_STRUCT(Object_08C75770, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75770, 0x4)
    GT_MEMBER(u32, characters, 0x0);
};

GT_STRUCT(Object_08C757D8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C757D8, 0x4)
    GT_MEMBER(u32, characters, 0x0);
};

GT_STRUCT(Object_08C75840, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75840, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08C75840_header, 0xc) {
    GT_STRUCT_BEGIN(Object_08C75840_header, 0xc)
    GT_MEMBER(Object_08B60804, reference_count, 0x8);
};

GT_STRUCT(Object_08C758FC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C758FC, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C758FC_length, 0x0) {
    GT_STRUCT_BEGIN(Object_08C758FC_length, 0x0)
};

GT_STRUCT(Object_08C75C94, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75C94, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C75C94_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75C94_1, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08C75D90, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75D90, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C75D90_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75D90_1, 0x4)
    GT_MEMBER(Ptr<u8>, text, 0x0);
};

GT_STRUCT(Object_08C75E68, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75E68, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C75E68_length, 0x0) {
    GT_STRUCT_BEGIN(Object_08C75E68_length, 0x0)
};

GT_STRUCT(Object_08C75EFC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75EFC, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08C75EFC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75EFC_1, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08C75FF8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C75FF8, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C76214, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76214, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C76228, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76228, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7623C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7623C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C76250, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76250, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C76264, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76264, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7631C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7631C_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08C76328, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76328, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C76328_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76328_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C765E8_storage, 0x10) {
    GT_STRUCT_BEGIN(Object_08C765E8_storage, 0x10)
    GT_MEMBER(u32, length, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0880D054_2, chars, 0xc);
};

GT_STRUCT(Object_08C766B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C766B4, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08C766E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C766E8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C766E8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C766E8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C76978_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76978_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C76A6C, 0x28) {
    GT_STRUCT_BEGIN(Object_08C76A6C, 0x28)
    GT_MEMBER(u32, member_object, 0x24);
};

GT_STRUCT(Object_08C76AFC, 0xa4) {
    GT_STRUCT_BEGIN(Object_08C76AFC, 0xa4)
    GT_MEMBER(Ptr<Object_08C76AFC_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08B61674, stream, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[6], f30, 0x30);
    GT_MEMBER(u32[6], f48, 0x48);
    GT_MEMBER(u32[6], f60, 0x60);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u8, has_buffers, 0x80);
    GT_MEMBER(u8, is_buffered, 0x81);
    GT_MEMBER(u8, f82, 0x82);
    GT_MEMBER(u8, needs_cursor_rotation, 0x8c);
    GT_MEMBER(Ptr<Object_08C76B7C_current>, host, 0x90);
    GT_MEMBER(Ptr<u8>, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(Ptr<u8>, f9C, 0x9c);
    GT_MEMBER(Ptr<u8>, fA0, 0xa0);
};

GT_STRUCT(Object_08C76AFC_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08C76AFC_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08C76B64, 0x0) {
    GT_STRUCT_BEGIN(Object_08C76B64, 0x0)
};

GT_STRUCT(Object_08C76B6C, 0x0) {
    GT_STRUCT_BEGIN(Object_08C76B6C, 0x0)
};

GT_STRUCT(Object_08C76B74, 0x0) {
    GT_STRUCT_BEGIN(Object_08C76B74, 0x0)
};

GT_STRUCT(Object_08C76B7C_current, 0x4) {
    GT_STRUCT_BEGIN(Object_08C76B7C_current, 0x4)
    GT_MEMBER(Ptr<Object_08C76B7C_current_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C76B7C_current_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C76B7C_current_0, 0x1c)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C76D1C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C76D1C, 0x18)
    GT_MEMBER(Ptr<Object_08C76D1C_0>, method_table, 0x0);
    GT_MEMBER(u32, next, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C76D1C_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08C76D1C_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08C76D70, 0x90) {
    GT_STRUCT_BEGIN(Object_08C76D70, 0x90)
    GT_MEMBER(u32, putback_buffer, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u8, done, 0x8c);
};

GT_STRUCT(Object_08C76DB0, 0x90) {
    GT_STRUCT_BEGIN(Object_08C76DB0, 0x90)
    GT_MEMBER(u32, start, 0x4);
    GT_MEMBER(u32, current, 0x8);
    GT_MEMBER(u32, limit, 0xc);
    GT_MEMBER(u32, source, 0x78);
    GT_MEMBER(u32, base, 0x84);
    GT_MEMBER(u32, saved_limit, 0x88);
    GT_MEMBER(u8, pending, 0x8c);
};

GT_STRUCT(Object_08C76DF8, 0x80) {
    GT_STRUCT_BEGIN(Object_08C76DF8, 0x80)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, limit, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, last, 0x18);
    GT_MEMBER(u32, flags, 0x2c);
    GT_MEMBER(u32, base, 0x78);
    GT_MEMBER(u32, size, 0x7c);
};

GT_STRUCT(Object_08C76E74, 0x90) {
    GT_STRUCT_BEGIN(Object_08C76E74, 0x90)
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(Ptr<u8>, position, 0x8);
    GT_MEMBER(u32, limit, 0xc);
    GT_MEMBER(u32, flags, 0x2c);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u8, f82, 0x82);
    GT_MEMBER(u8, buffer, 0x83);
    GT_MEMBER(Ptr<u8>, read_position, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u8, pushback_active, 0x8c);
};

GT_STRUCT(Object_08C779C8, 0x84) {
    GT_STRUCT_BEGIN(Object_08C779C8, 0x84)
    GT_MEMBER(Ptr<Object_08C779C8_area>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C779C8_area>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C779C8_area>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08C779C8_area>, next, 0x10);
    GT_MEMBER(Ptr<Object_08C779C8_area>, end, 0x14);
    GT_MEMBER(u32, last, 0x18);
    GT_MEMBER(u32, flags, 0x2c);
    GT_MEMBER(Ptr<Object_08C779C8_area>, area, 0x78);
    GT_MEMBER(u32, size, 0x7c);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u8, f82, 0x82);
};

GT_STRUCT(Object_08C779C8_area, 0x1) {
    GT_STRUCT_BEGIN(Object_08C779C8_area, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08C77B74, 0xc) {
    GT_STRUCT_BEGIN(Object_08C77B74, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08C77D1C_filter, 0x4) {
    GT_STRUCT_BEGIN(Object_08C77D1C_filter, 0x4)
    GT_MEMBER(Ptr<Object_08C77D1C_filter_0>, method_table, 0x0);
};

GT_STRUCT(Object_08C77D1C_filter_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C77D1C_filter_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C78278, 0x4) {
    GT_STRUCT_BEGIN(Object_08C78278, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C78278_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C78278_base, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C782C4_whole, 0x18) {
    GT_STRUCT_BEGIN(Object_08C782C4_whole, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C78310, 0x4) {
    GT_STRUCT_BEGIN(Object_08C78310, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08C78310_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C78310_base, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C78514, 0x90) {
    GT_STRUCT_BEGIN(Object_08C78514, 0x90)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08C53F94, file_buffer, 0xc);
};

GT_STRUCT(Object_08C78514_target, 0x18) {
    GT_STRUCT_BEGIN(Object_08C78514_target, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C78574, 0x88) {
    GT_STRUCT_BEGIN(Object_08C78574, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08C53F94, f4, 0x4);
};

GT_STRUCT(Object_08C78574_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08C78574_object, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C785D8, 0x8c) {
    GT_STRUCT_BEGIN(Object_08C785D8, 0x8c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08C53F94, file_buffer, 0x8);
};

GT_STRUCT(Object_08C785D8_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08C785D8_object, 0x18)
    GT_MEMBER(u32, flags, 0x14);
};

GT_STRUCT(Object_08C7863C_1C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C7863C_1C, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C78960, 0x80) {
    GT_STRUCT_BEGIN(Object_08C78960, 0x80)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, area, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08C78E68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C78E68_1, 0x4)
    GT_MEMBER(Ptr<Object_08C78E68_table>, f0, 0x0);
};

GT_STRUCT(Object_08C78E68_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C78E68_table, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08C79184, 0x30) {
    GT_STRUCT_BEGIN(Object_08C79184, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08C791C0, 0x30) {
    GT_STRUCT_BEGIN(Object_08C791C0, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08C791FC, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C791FC, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C79238, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C79238, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C79274, 0x34) {
    GT_STRUCT_BEGIN(Object_08C79274, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08C792B0, 0x34) {
    GT_STRUCT_BEGIN(Object_08C792B0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08C792EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C792EC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C792EC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C792EC_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C793C0, 0x134) {
    GT_STRUCT_BEGIN(Object_08C793C0, 0x134)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B6534C, fAC, 0xac);
};

GT_STRUCT(Object_08C794CC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C794CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C794CC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C794CC_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C79610, 0x134) {
    GT_STRUCT_BEGIN(Object_08C79610, 0x134)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B6534C, fAC, 0xac);
};

GT_STRUCT(Object_08C7978C, 0xac) {
    GT_STRUCT_BEGIN(Object_08C7978C, 0xac)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08C7863C, file_buffer, 0x8);
};

GT_STRUCT(Object_08C7978C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C7978C_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C79828, 0x134) {
    GT_STRUCT_BEGIN(Object_08C79828, 0x134)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08C7863C, filebuf, 0x8);
    GT_MEMBER(Object_08B6534C, fAC, 0xac);
};

GT_STRUCT(Object_08C79828_second_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C79828_second_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C79828_word_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C79828_word_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C798FC_base, 0xc) {
    GT_STRUCT_BEGIN(Object_08C798FC_base, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C799C4, 0x88) {
    GT_STRUCT_BEGIN(Object_08C799C4, 0x88)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08C53F94, f4, 0x4);
};

GT_STRUCT(Object_08C799C4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C799C4_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C799C4_first_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C799C4_first_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C799C4_second_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C799C4_second_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C79A90, 0x130) {
    GT_STRUCT_BEGIN(Object_08C79A90, 0x130)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08C7863C, filebuf, 0x4);
    GT_MEMBER(Object_08B6534C, fA8, 0xa8);
};

GT_STRUCT(Object_08C79A90_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C79A90_table, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C79B94, 0x4) {
    GT_STRUCT_BEGIN(Object_08C79B94, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C79B94_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C79B94_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C79CD0, 0x130) {
    GT_STRUCT_BEGIN(Object_08C79CD0, 0x130)
    GT_MEMBER(Object_08B6534C, fA8, 0xa8);
};

GT_STRUCT(Object_08C79E44, 0xa8) {
    GT_STRUCT_BEGIN(Object_08C79E44, 0xa8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08C7863C, file_buffer, 0x4);
};

GT_STRUCT(Object_08C79E44_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C79E44_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C79FA4_base, 0xc) {
    GT_STRUCT_BEGIN(Object_08C79FA4_base, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C7A064, 0x90) {
    GT_STRUCT_BEGIN(Object_08C7A064, 0x90)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08C53F94, fC, 0xc);
};

GT_STRUCT(Object_08C7A064_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08C7A064_1, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C7A14C_slot_a, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A14C_slot_a, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7A14C_slot_b, 0xc) {
    GT_STRUCT_BEGIN(Object_08C7A14C_slot_b, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C7A14C_slot_c, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A14C_slot_c, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7A14C_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C7A14C_table, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C7A274, 0x90) {
    GT_STRUCT_BEGIN(Object_08C7A274, 0x90)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, member_vtable, 0x8);
    GT_MEMBER(Object_08C53F94, fC, 0xc);
};

GT_STRUCT(Object_08C7A274_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08C7A274_1, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, vtable_for_a, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, vtable_for_b, 0x14);
    GT_MEMBER(u32, vtable_for_c, 0x18);
    GT_MEMBER(u32, member_vtable, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08C7A274_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C7A274_base, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C7A274_dst_a, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A274_dst_a, 0x4)
    GT_MEMBER(u32, vtable_for_a, 0x0);
};

GT_STRUCT(Object_08C7A274_dst_b, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A274_dst_b, 0x4)
    GT_MEMBER(u32, vtable_for_b, 0x0);
};

GT_STRUCT(Object_08C7A274_dst_c, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A274_dst_c, 0x4)
    GT_MEMBER(u32, vtable_for_c, 0x0);
};

GT_STRUCT(Object_08C7A274_dst_e, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A274_dst_e, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C7A470_first_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A470_first_base, 0x4)
    GT_MEMBER(u32, first_virtual, 0x0);
};

GT_STRUCT(Object_08C7A470_second_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A470_second_base, 0x4)
    GT_MEMBER(u32, second_virtual, 0x0);
};

GT_STRUCT(Object_08C7A470_state_base, 0x18) {
    GT_STRUCT_BEGIN(Object_08C7A470_state_base, 0x18)
    GT_MEMBER(u32, state, 0x14);
};

GT_STRUCT(Object_08C7A470_third_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C7A470_third_base, 0x4)
    GT_MEMBER(u32, third_virtual, 0x0);
};

GT_STRUCT(Object_08C7A470_vtables, 0x20) {
    GT_STRUCT_BEGIN(Object_08C7A470_vtables, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, first_virtual, 0x18);
    GT_MEMBER(u32, output_vtable, 0x1c);
};

GT_STRUCT(Object_08C7A688_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08C7A688_1, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08C553B0_1, f4, 0x4);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

}  // namespace gt::game
