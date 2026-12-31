// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08860048, 0x4) {
    GT_STRUCT_BEGIN(Object_08860048, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08860050, 0x18) {
    GT_STRUCT_BEGIN(Object_08860050, 0x18)
    GT_MEMBER(Ptr<Object_0885DD70>, created_object, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08860058, 0x4) {
    GT_STRUCT_BEGIN(Object_08860058, 0x4)
    GT_MEMBER(Ptr<Object_08860058_object>, f0, 0x0);
};

GT_STRUCT(Object_08860058_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08860058_object, 0x4)
    GT_MEMBER(Ptr<Object_08860058_table>, table, 0x0);
};

GT_STRUCT(Object_08860058_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08860058_table, 0x20)
    GT_MEMBER(u32, target, 0x1c);
};

GT_STRUCT(Object_0886006C, 0x4) {
    GT_STRUCT_BEGIN(Object_0886006C, 0x4)
    GT_MEMBER(Ptr<Object_0886006C_object>, f0, 0x0);
};

GT_STRUCT(Object_0886006C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0886006C_object, 0x4)
    GT_MEMBER(Ptr<Object_0886006C_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_0886006C_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_0886006C_vtable, 0x24)
    GT_MEMBER(u32, target, 0x20);
};

GT_STRUCT(Object_08860080_candidate_entry, 0xa8) {
    GT_STRUCT_BEGIN(Object_08860080_candidate_entry, 0xa8)
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u32, key_first, 0x20);
    GT_MEMBER(u32, key_second, 0x24);
};

GT_STRUCT(Object_08860080_record, 0x1c38) {
    GT_STRUCT_BEGIN(Object_08860080_record, 0x1c38)
    GT_MEMBER(Object_08860080_candidate_entry[18], candidate_entries, 0x1018);
    GT_MEMBER(s16[4], indices, 0x1c20);
    GT_MEMBER(s16, preferred_count, 0x1c28);
    GT_MEMBER(s16, names, 0x1c2a);
    GT_MEMBER(s16, name_count, 0x1c32);
    GT_MEMBER(u8, f1C34, 0x1c34);
    GT_MEMBER(u8, direction, 0x1c35);
};

GT_STRUCT(Object_08860080, 0x3fdc) {
    GT_STRUCT_BEGIN(Object_08860080, 0x3fdc)
    GT_MEMBER(Ptr<Object_08865F04_2>, handle, 0x5ac);
    GT_MEMBER(Object_08860080_record[2], records, 0x608);
    GT_MEMBER(u32, side, 0x3e78);
    GT_MEMBER(s16, list, 0x3e7c);
    GT_MEMBER(u8, f3FDB, 0x3fdb);
};

GT_STRUCT(Object_08860484, 0x4) {
    GT_STRUCT_BEGIN(Object_08860484, 0x4)
    GT_MEMBER(Ptr<Object_08860080>, f0, 0x0);
};

GT_STRUCT(Object_08860500, 0x4) {
    GT_STRUCT_BEGIN(Object_08860500, 0x4)
    GT_MEMBER(Ptr<Object_08860080>, f0, 0x0);
};

GT_STRUCT(Object_0886057C, 0x4) {
    GT_STRUCT_BEGIN(Object_0886057C, 0x4)
    GT_MEMBER(Ptr<Object_0886057C_owner>, owner, 0x0);
};

GT_STRUCT(Object_0886057C_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_0886057C_entry, 0x50)
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(s16, index, 0x1e);
};

GT_STRUCT(Object_0886057C_owner, 0x4170) {
    GT_STRUCT_BEGIN(Object_0886057C_owner, 0x4170)
    GT_MEMBER(Ptr<Object_08865F04_2>, f5AC, 0x5ac);
    GT_MEMBER(Ptr<Object_0886057C_owner_3F50>, record_table, 0x3f50);
    GT_MEMBER(Object_0886057C_entry[1], entries, 0x4120);
};

GT_STRUCT(Object_0886057C_owner_3F50, 0x4) {
    GT_STRUCT_BEGIN(Object_0886057C_owner_3F50, 0x4)
    GT_MEMBER(Ptr<Object_0886057C_record>, f0, 0x0);
};

GT_STRUCT(Object_0886057C_record, 0x188) {
    GT_STRUCT_BEGIN(Object_0886057C_record, 0x188)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08860664_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_08860664_entry, 0x28)
    GT_MEMBER(u32, neighbour_offset, 0x24);
};

GT_STRUCT(Object_08860664_linked, 0x5) {
    GT_STRUCT_BEGIN(Object_08860664_linked, 0x5)
    GT_MEMBER(s8, target_index, 0x4);
};

GT_STRUCT(Object_08860664_neighbour, 0x5) {
    GT_STRUCT_BEGIN(Object_08860664_neighbour, 0x5)
    GT_MEMBER(s8, neighbour_index, 0x4);
};

GT_STRUCT(Object_08860664_rec_node_of, 0x34) {
    GT_STRUCT_BEGIN(Object_08860664_rec_node_of, 0x34)
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(s16, f1E, 0x1e);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08860890_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08860890_table, 0x4)
    GT_MEMBER(Ptr<Object_0885D478>, record_base, 0x0);
};

GT_STRUCT(Object_08860AD0, 0x4) {
    GT_STRUCT_BEGIN(Object_08860AD0, 0x4)
    GT_MEMBER(Ptr<Object_0885DD70>, owner, 0x0);
};

GT_STRUCT(Object_08860AD8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08860AD8_2, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08860B3C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08860B3C_2, 0x4)
    GT_MEMBER(Ptr<Object_08860B3C_table>, table, 0x0);
};

GT_STRUCT(Object_08860B3C_record, 0x50) {
    GT_STRUCT_BEGIN(Object_08860B3C_record, 0x50)
    GT_MEMBER(Ptr<Object_08866510>, f44, 0x44);
    GT_MEMBER(u32, key_high, 0x48);
};

GT_STRUCT(Object_08860B3C_table, 0x4170) {
    GT_STRUCT_BEGIN(Object_08860B3C_table, 0x4170)
    GT_MEMBER(Ptr<Object_08865F04_2>, handle, 0x5b4);
    GT_MEMBER(Object_08860B3C_record[1], records, 0x4120);
};

GT_STRUCT(Object_08860C2C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08860C2C_3, 0x4)
    GT_MEMBER(Ptr<Object_08860C2C_base>, base, 0x0);
};

GT_STRUCT(Object_08860C2C_result, 0x50) {
    GT_STRUCT_BEGIN(Object_08860C2C_result, 0x50)
    GT_MEMBER(s16, slot, 0x1e);
};

GT_STRUCT(Object_08860C2C_base, 0x4170) {
    GT_STRUCT_BEGIN(Object_08860C2C_base, 0x4170)
    GT_MEMBER(Ptr<Object_08860C2C_table>, table, 0x3f50);
    GT_MEMBER(Object_08860C2C_result[1], entries, 0x4120);
};

GT_STRUCT(Object_08860C2C_record, 0x188) {
    GT_STRUCT_BEGIN(Object_08860C2C_record, 0x188)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08860C2C_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08860C2C_table, 0x4)
    GT_MEMBER(Ptr<Object_08860C2C_record>, record_base, 0x0);
};

GT_STRUCT(Object_08860FD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08860FD8, 0x4)
    GT_MEMBER(Ptr<Object_0885DDD8>, f0, 0x0);
};

GT_STRUCT(Object_08860FF8, 0x4) {
    GT_STRUCT_BEGIN(Object_08860FF8, 0x4)
    GT_MEMBER(Ptr<Object_08860FF8_owner>, owner, 0x0);
};

GT_STRUCT(Object_08860FF8_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08860FF8_holder, 0x4)
    GT_MEMBER(Ptr<Object_0885D868>, cars, 0x0);
};

GT_STRUCT(Object_08860FF8_record, 0x50) {
    GT_STRUCT_BEGIN(Object_08860FF8_record, 0x50)
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(s16, car_index, 0x1e);
    GT_MEMBER(Ptr<Object_08866510>, parameters, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08860FF8_owner, 0x4170) {
    GT_STRUCT_BEGIN(Object_08860FF8_owner, 0x4170)
    GT_MEMBER(Ptr<Object_08860FF8_holder>, holder, 0x3f50);
    GT_MEMBER(Object_08860FF8_record[1], f4120, 0x4120);
};

GT_STRUCT(Object_08861168, 0x3f54) {
    GT_STRUCT_BEGIN(Object_08861168, 0x3f54)
    GT_MEMBER(Object_08895E74_2[2], bases, 0xd8);
    GT_MEMBER(Ptr<Object_08895E74_1>, sources, 0x5b8);
    GT_MEMBER(u32, f5F4, 0x5f4);
    GT_MEMBER(Ptr<Object_08861168_list>, list, 0x3f50);
};

GT_STRUCT(Object_08861168_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08861168_list, 0x8)
    GT_MEMBER(Ptr<Object_08861168_record>, records, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_08861168_record, 0x188) {
    GT_STRUCT_BEGIN(Object_08861168_record, 0x188)
    GT_MEMBER(u32, secondary, 0x1c);
    GT_MEMBER(u32, primary, 0x2c);
};

GT_STRUCT(Object_088612C0_slot, 0x50) {
    GT_STRUCT_BEGIN(Object_088612C0_slot, 0x50)
    GT_MEMBER(u8[2], f4, 0x4);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(s16, entry, 0x1e);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088612C0, 0x4170) {
    GT_STRUCT_BEGIN(Object_088612C0, 0x4170)
    GT_MEMBER(Ptr<Object_08865F04_2>, child, 0x5ac);
    GT_MEMBER(Ptr<Object_08891080_2>, mapped_records, 0x5b0);
    GT_MEMBER(Ptr<Object_08865F04_2>, member, 0x5b4);
    GT_MEMBER(u32, screen, 0x3e78);
    GT_MEMBER(Ptr<Object_088612C0_cars>, cars, 0x3f50);
    GT_MEMBER(Object_088612C0_slot[1], slots, 0x4120);
};

GT_STRUCT(Object_088612C0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088612C0_2, 0x10)
    GT_MEMBER(Ptr<Object_088612C0>, race_slot, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088612C0_car, 0x34) {
    GT_STRUCT_BEGIN(Object_088612C0_car, 0x34)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088612C0_cars, 0x8) {
    GT_STRUCT_BEGIN(Object_088612C0_cars, 0x8)
    GT_MEMBER(Ptr<Object_0885D478>, cars, 0x0);
    GT_MEMBER(u32, total, 0x4);
};

GT_STRUCT(Object_088612C0_panel, 0x12cb) {
    GT_STRUCT_BEGIN(Object_088612C0_panel, 0x12cb)
    GT_MEMBER(u8, fD89, 0xd89);
    GT_MEMBER(u8, f1029, 0x1029);
    GT_MEMBER(u8, f102A, 0x102a);
    GT_MEMBER(u8, f12C9, 0x12c9);
    GT_MEMBER(u8, f12CA, 0x12ca);
};

GT_STRUCT(Object_08861538_1, 0x1c38) {
    GT_STRUCT_BEGIN(Object_08861538_1, 0x1c38)
    GT_MEMBER(Object_0888A878[20], entries, 0x0);
    GT_MEMBER(u32, fD20, 0xd20);
    GT_MEMBER(u32, entry_index, 0xd6c);
    GT_MEMBER(u32, count, 0xd70);
    GT_MEMBER(Object_0888A878[5], rows, 0xd78);
    GT_MEMBER(Object_0888AD94_record[4], slot_records, 0x12b8);
    GT_MEMBER(u16[4], f1558, 0x1558);
    GT_MEMBER(Object_0888B88C_uses[4], counters, 0x1560);
    GT_MEMBER(u16[4], sorted_indices, 0x1c20);
    GT_MEMBER(u16, f1C28, 0x1c28);
    GT_MEMBER(u16[4], f1C2A, 0x1c2a);
    GT_MEMBER(s16, placement, 0x1c32);
    GT_MEMBER(u8, f1C34, 0x1c34);
    GT_MEMBER(u8, descending, 0x1c35);
};

GT_STRUCT(Object_08861538_1_102A, 0xa8) {
    GT_STRUCT_BEGIN(Object_08861538_1_102A, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08861538_2, 0x1c38) {
    GT_STRUCT_BEGIN(Object_08861538_2, 0x1c38)
    GT_MEMBER(Object_0888A878[20], ranked_entries, 0x0);
    GT_MEMBER(u32[20], fD20, 0xd20);
    GT_MEMBER(s32, count, 0xd70);
    GT_MEMBER(Object_0888A878, source_row, 0x1018);
    GT_MEMBER(Object_0888A878, aux_row, 0x12b8);
    GT_MEMBER(u8, f1C34, 0x1c34);
};

GT_STRUCT(Object_08861538_dst, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08861538_dst, 0x1ac)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32[100], f1C, 0x1c);
};

GT_STRUCT(Object_08861538_src, 0x1ac) {
    GT_STRUCT_BEGIN(Object_08861538_src, 0x1ac)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32[100], f1C, 0x1c);
};

GT_STRUCT(Object_08866434, 0x8) {
    GT_STRUCT_BEGIN(Object_08866434, 0x8)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(u32[1], slots, 0x4);
};

GT_STRUCT(Object_088618E8, 0x4170) {
    GT_STRUCT_BEGIN(Object_088618E8, 0x4170)
    GT_MEMBER(Ptr<Object_08865F04_2>, session, 0x5ac);
    GT_MEMBER(Ptr<Object_0888B208>, f5B8, 0x5b8);
    GT_MEMBER(Object_0888A9B8, f608, 0x608);
    GT_MEMBER(u32, f3E78, 0x3e78);
    GT_MEMBER(u16[4], f3E84, 0x3e84);
    GT_MEMBER(u8[4], f3E8C, 0x3e8c);
    GT_MEMBER(Ptr<Object_08862150_holder>, request_table, 0x3f50);
    GT_MEMBER(Object_08891534, f3F80, 0x3f80);
    GT_MEMBER(Object_08894098, first_name, 0x3f88);
    GT_MEMBER(Object_08893C40, second_name, 0x3f90);
    GT_MEMBER(u32, f3FD4, 0x3fd4);
    GT_MEMBER(u8, f3FDB, 0x3fdb);
    GT_MEMBER(Object_08866434, slot_buffer, 0x401c);
    GT_MEMBER(Object_0885E4DC_entry[1], f4120, 0x4120);
};

GT_STRUCT(Object_088619A8, 0x4) {
    GT_STRUCT_BEGIN(Object_088619A8, 0x4)
    GT_MEMBER(Ptr<Object_088618E8>, f0, 0x0);
};

GT_STRUCT(Object_08861C2C_found, 0x10) {
    GT_STRUCT_BEGIN(Object_08861C2C_found, 0x10)
    GT_MEMBER(Object_0881AFA0_1, car_parameters, 0x8);
};

GT_STRUCT(Object_08861CB0_table, 0x38) {
    GT_STRUCT_BEGIN(Object_08861CB0_table, 0x38)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_0888A9B8>, f34, 0x34);
};

GT_STRUCT(Object_08861FD0_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08861FD0_object, 0xc)
    GT_MEMBER(u8, index, 0x8);
    GT_MEMBER(u16, fA, 0xa);
};

GT_STRUCT(Object_08861FD0_target, 0x1b0) {
    GT_STRUCT_BEGIN(Object_08861FD0_target, 0x1b0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08862150_holder, 0x80) {
    GT_STRUCT_BEGIN(Object_08862150_holder, 0x80)
    GT_MEMBER(Ptr<Object_0885D4CC>, cars, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08861CB0_1>, f7C, 0x7c);
};

GT_STRUCT(Object_088622B8, 0x4) {
    GT_STRUCT_BEGIN(Object_088622B8, 0x4)
    GT_MEMBER(Ptr<Object_0882A588_result>, owner, 0x0);
};

GT_STRUCT(Object_08862438_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08862438_2, 0x1c)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(Ptr<Object_0885DDD8>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08866510>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, partner, 0x10);
    GT_MEMBER(u32, extra, 0x14);
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08862438_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08862438_table, 0x4)
    GT_MEMBER(Ptr<Object_0885DD1C>, entries, 0x0);
};

GT_STRUCT(Object_088627F4_state, 0xdc) {
    GT_STRUCT_BEGIN(Object_088627F4_state, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08862A90, 0x4) {
    GT_STRUCT_BEGIN(Object_08862A90, 0x4)
    GT_MEMBER(Ptr<Object_08862A90_base>, base, 0x0);
};

GT_STRUCT(Object_08862A90_base, 0x3f84) {
    GT_STRUCT_BEGIN(Object_08862A90_base, 0x3f84)
    GT_MEMBER(Ptr<Object_08865F04_2>, table, 0x5ac);
    GT_MEMBER(Object_08891534, group, 0x3f80);
};

GT_STRUCT(Object_08862A90_given, 0xdc) {
    GT_STRUCT_BEGIN(Object_08862A90_given, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08862BF8_found, 0xe4) {
    GT_STRUCT_BEGIN(Object_08862BF8_found, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08862C4C, 0x8) {
    GT_STRUCT_BEGIN(Object_08862C4C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08862C4C_inner>, inner, 0x4);
};

GT_STRUCT(Object_08862C4C_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_08862C4C_inner, 0x4)
    GT_MEMBER(Ptr<Object_08862C4C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08862C4C_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_08862C4C_vtable, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_08865F04_1, 0x268) {
    GT_STRUCT_BEGIN(Object_08865F04_1, 0x268)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Ptr<Object_08865F04_1_5C>, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_08865F04_1_60>, record, 0x60);
    GT_MEMBER(Ptr<Object_0892BA30_current>, state, 0x260);
};

GT_STRUCT(Object_08865F04_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08865F04_4, 0x4)
    GT_MEMBER(Ptr<Object_08893160>, f0, 0x0);
};

GT_STRUCT(Object_08865F04, 0x28) {
    GT_STRUCT_BEGIN(Object_08865F04, 0x28)
    GT_MEMBER(Ptr<Object_08865F04_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08865F04_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08865F04_4>, f10, 0x10);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_088663A0, 0x104) {
    GT_STRUCT_BEGIN(Object_088663A0, 0x104)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u32[64], indices, 0x4);
};

GT_STRUCT(Object_08862C90, 0x45dc) {
    GT_STRUCT_BEGIN(Object_08862C90, 0x45dc)
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(Ptr<Object_08869CCC_1>, f90, 0x90);
    GT_MEMBER(Ptr<Object_08869CCC_1>, second_resource, 0x94);
    GT_MEMBER(Ptr<Object_08869D04_1>, extra, 0x98);
    GT_MEMBER(u8, f9C, 0x9c);
    GT_MEMBER(Object_08865F04_1, attachment, 0xd8);
    GT_MEMBER(u32, found_value, 0x36c);
    GT_MEMBER(Ptr<Object_08865F04_2>, child, 0x5ac);
    GT_MEMBER(Ptr<Object_08891080_2>, mapped_records, 0x5b0);
    GT_MEMBER(Ptr<Object_08865F04_2>, f5B4, 0x5b4);
    GT_MEMBER(Ptr<Object_0888B1F8>, listener, 0x5b8);
    GT_MEMBER(Object_08896CC8, f5BC, 0x5bc);
    GT_MEMBER(Object_0888E77C_2, record_lists, 0x5cc);
    GT_MEMBER(Ptr<Object_0889867C_1>, f5F0, 0x5f0);
    GT_MEMBER(Ptr<Object_088984E4>, f5F4, 0x5f4);
    GT_MEMBER(Ptr<Object_088DB5CC_1>, f5F8, 0x5f8);
    GT_MEMBER(Ptr<Object_0889D8A0>, worker, 0x5fc);
    GT_MEMBER(Object_08865F04_4, f600, 0x600);
    GT_MEMBER(Object_08865F04, member_state, 0x3f58);
    GT_MEMBER(Object_0888E77C_4, member_values, 0x3f90);
    GT_MEMBER(Object_0887ACD0_1, f3FDC, 0x3fdc);
    GT_MEMBER(Object_088DAF78_1, f3FE4, 0x3fe4);
    GT_MEMBER(Object_088663A0, buffer, 0x401c);
    GT_MEMBER(Ptr<Object_08865F04_2>, final_view, 0x45d8);
};

GT_STRUCT(Object_08863094, 0x4) {
    GT_STRUCT_BEGIN(Object_08863094, 0x4)
    GT_MEMBER(Ptr<Object_08862C90>, f0, 0x0);
};

GT_STRUCT(Object_08865F30, 0x14) {
    GT_STRUCT_BEGIN(Object_08865F30, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0886309C_3FEC, 0x8) {
    GT_STRUCT_BEGIN(Object_0886309C_3FEC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088663EC, 0x4) {
    GT_STRUCT_BEGIN(Object_088663EC, 0x4)
    GT_MEMBER(u32[1], buffer, 0x0);
};

GT_STRUCT(Object_0886309C, 0x4020) {
    GT_STRUCT_BEGIN(Object_0886309C, 0x4020)
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(Ptr<Object_0886309C_first>, f90, 0x90);
    GT_MEMBER(Ptr<Object_0886309C_second>, f94, 0x94);
    GT_MEMBER(Ptr<Object_0890B3D0>, extra, 0x98);
    GT_MEMBER(u8, f9C, 0x9c);
    GT_MEMBER(Object_0892B9DC_1, slot, 0xa0);
    GT_MEMBER(Object_0892B9DC, attachment, 0xd8);
    GT_MEMBER(Ptr<Object_08865F04_2>, child, 0x5ac);
    GT_MEMBER(u32, owned_value, 0x5b0);
    GT_MEMBER(u32, listener, 0x5b8);
    GT_MEMBER(Object_08917E54, f5CC, 0x5cc);
    GT_MEMBER(Ptr<Object_088C53FC_1>, first_resource, 0x5f0);
    GT_MEMBER(Ptr<Object_088B13A4_1>, second_resource, 0x5f4);
    GT_MEMBER(Ptr<Object_088EF7EC_1>, third_resource, 0x5f8);
    GT_MEMBER(u32, worker, 0x5fc);
    GT_MEMBER(Object_08865F30, f3F58, 0x3f58);
    GT_MEMBER(Object_08891708, f3F80, 0x3f80);
    GT_MEMBER(Object_0886309C_3FEC[4], resource_entries, 0x3fec);
    GT_MEMBER(Object_088663EC, buffer, 0x401c);
};

GT_STRUCT(Object_0886309C_cached, 0x4) {
    GT_STRUCT_BEGIN(Object_0886309C_cached, 0x4)
    GT_MEMBER(Ptr<u32>, target_pointer, 0x0);
};

GT_STRUCT(Object_0886309C_first, 0x4) {
    GT_STRUCT_BEGIN(Object_0886309C_first, 0x4)
    GT_MEMBER(Ptr<Object_0886309C_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886309C_first_0, 0x34) {
    GT_STRUCT_BEGIN(Object_0886309C_first_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0886309C_object_virtual_call, 0x4) {
    GT_STRUCT_BEGIN(Object_0886309C_object_virtual_call, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886309C_second, 0x4) {
    GT_STRUCT_BEGIN(Object_0886309C_second, 0x4)
    GT_MEMBER(Ptr<Object_0886309C_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886309C_second_0, 0x34) {
    GT_STRUCT_BEGIN(Object_0886309C_second_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08863340, 0x4) {
    GT_STRUCT_BEGIN(Object_08863340, 0x4)
    GT_MEMBER(Ptr<Object_0886309C>, screen_resources, 0x0);
};

GT_STRUCT(Object_08864B60_state, 0x10) {
    GT_STRUCT_BEGIN(Object_08864B60_state, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08863348, 0x4518) {
    GT_STRUCT_BEGIN(Object_08863348, 0x4518)
    GT_MEMBER(u32, extent_a, 0x68);
    GT_MEMBER(u32, step_a, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, extent_b, 0x78);
    GT_MEMBER(u32, step_b, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(Ptr<Object_08865F04_2>, shared_object, 0x5ac);
    GT_MEMBER(Object_08891534, f3F80, 0x3f80);
    GT_MEMBER(Object_088D8F8C_1, request_buffers, 0x44a0);
    GT_MEMBER(Object_088D8B20_1, shared_fields, 0x44bc);
    GT_MEMBER(Object_08864B60_state, state, 0x44cc);
    GT_MEMBER(Object_088D8CA8_1, shared_members, 0x44dc);
};

GT_STRUCT(Object_08863348_first_ctrl, 0xc) {
    GT_STRUCT_BEGIN(Object_08863348_first_ctrl, 0xc)
    GT_MEMBER(Ptr<Object_08863348_first_ctrl_0>, method_table, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08863348_first_ctrl_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08863348_first_ctrl_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08863348_first_data, 0x15c) {
    GT_STRUCT_BEGIN(Object_08863348_first_data, 0x15c)
    GT_MEMBER(Object_08ACD404_1, f6C, 0x6c);
};

GT_STRUCT(Object_08863348_fourth, 0x4) {
    GT_STRUCT_BEGIN(Object_08863348_fourth, 0x4)
    GT_MEMBER(Ptr<Object_08863348_old>, f0, 0x0);
};

GT_STRUCT(Object_08863348_old, 0xc) {
    GT_STRUCT_BEGIN(Object_08863348_old, 0xc)
    GT_MEMBER(Ptr<Object_08863348_old_0>, method_table, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08863348_old_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08863348_old_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08863348_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08863348_second, 0x4)
    GT_MEMBER(Ptr<Object_08863348_first_ctrl>, first_ctrl, 0x0);
};

GT_STRUCT(Object_08863348_third, 0x4) {
    GT_STRUCT_BEGIN(Object_08863348_third, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08863630_state, 0x10) {
    GT_STRUCT_BEGIN(Object_08863630_state, 0x10)
    GT_MEMBER(u32, middle, 0x8);
    GT_MEMBER(u32, previous, 0xc);
};

GT_STRUCT(Object_08865DB8, 0x8) {
    GT_STRUCT_BEGIN(Object_08865DB8, 0x8)
    GT_MEMBER(Ptr<Object_0885DD70>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, slot, 0x4);
};

GT_STRUCT(Object_08865F04_1_5C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08865F04_1_5C, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08865F04_1_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_08865F04_1_60, 0xf8)
    GT_MEMBER(Object_08B21590, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B2213C_block>, fF4, 0xf4);
};

GT_STRUCT(Object_08865F04_2_58, 0x8) {
    GT_STRUCT_BEGIN(Object_08865F04_2_58, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08865F04_2, 0x808) {
    GT_STRUCT_BEGIN(Object_08865F04_2, 0x808)
    GT_MEMBER(Ptr<Object_088910E4>, replay, 0x0);
    GT_MEMBER(Object_08861CB0_1[2], course_codes, 0x4);
    GT_MEMBER(Object_088F8A20_slot[1], slot_mask, 0x2c);
    GT_MEMBER(Object_08865F04_2_58[3], entry_slots, 0x58);
    GT_MEMBER(u8[9], f77, 0x77);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, start_time_low, 0x88);
    GT_MEMBER(u32, start_time_high, 0x8c);
    GT_MEMBER(Ptr<Object_088D9C24_2>, timestamp_low, 0x90);
    GT_MEMBER(u32, timestamp_high, 0x94);
    GT_MEMBER(u32, elapsed_ticks, 0x98);
    GT_MEMBER(u32, time_scale, 0xa0);
    GT_MEMBER(u32, deadline_extra, 0xa4);
    GT_MEMBER(u32, deadline_low, 0xa8);
    GT_MEMBER(u32, deadline_high, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, frame_time_low, 0xb8);
    GT_MEMBER(u32, frame_time_high, 0xbc);
    GT_MEMBER(Ptr<Object_088D9B9C_table>, slot_table, 0xc0);
    GT_MEMBER(u32, slot_cursor, 0xc4);
    GT_MEMBER(Object_08ACD7F4_1, lock, 0xc8);
    GT_MEMBER(Ptr<Object_088DC48C_holder>, holder, 0x594);
    GT_MEMBER(Ptr<Object_088E4B6C_2>, entry_flags, 0x598);
    GT_MEMBER(u32, f59C, 0x59c);
    GT_MEMBER(u32, not_three_count, 0x5a0);
    GT_MEMBER(u32, kind_one_count, 0x5a4);
    GT_MEMBER(u32, not_three_zero, 0x5a8);
    GT_MEMBER(u32, kind_one_zero, 0x5ac);
    GT_MEMBER(u32, opened_flag, 0x5b0);
    GT_MEMBER(u8, lock_busy, 0x5b4);
    GT_MEMBER(u8, ready_flag, 0x5b5);
    GT_MEMBER(u8, first_busy_flag, 0x5b6);
    GT_MEMBER(u8, second_busy_flag, 0x5b7);
    GT_MEMBER(u8, gated_state, 0x5b8);
    GT_MEMBER(u8, race_blocked, 0x5b9);
    GT_MEMBER(u8, f5BA, 0x5ba);
    GT_MEMBER(u8, race_stopped, 0x5bb);
    GT_MEMBER(u8, online_link_ready, 0x5bc);
    GT_MEMBER(u8, f5BD, 0x5bd);
    GT_MEMBER(u8, f5BE, 0x5be);
    GT_MEMBER(u8, network_finish_enabled, 0x5bf);
    GT_MEMBER(u8, f5C0, 0x5c0);
    GT_MEMBER(u8, race_finished, 0x5c1);
    GT_MEMBER(u32, network_finish_state, 0x5c4);
    GT_MEMBER(Ptr<Object_0888E77C_2>, observer, 0x5c8);
    GT_MEMBER(Ptr<Object_088DB5CC_1>, f5CC, 0x5cc);
    GT_MEMBER(Ptr<Object_0887ACD0_1>, list_table, 0x5d0);
    GT_MEMBER(Ptr<Object_088DAF78_1>, member_table, 0x5d4);
    GT_MEMBER(u32, f5D8, 0x5d8);
    GT_MEMBER(u32, f5DC, 0x5dc);
    GT_MEMBER(u32, f5E0, 0x5e0);
    GT_MEMBER(u32, f5E4, 0x5e4);
    GT_MEMBER(Object_08ACD7F4_1, race_session, 0x5e8);
    GT_MEMBER(Object_08B19F10, f718, 0x718);
};

GT_STRUCT(Object_08865F04_2_678, 0x8) {
    GT_STRUCT_BEGIN(Object_08865F04_2_678, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08865F04_2_780, 0x8) {
    GT_STRUCT_BEGIN(Object_08865F04_2_780, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08865F54, 0x19) {
    GT_STRUCT_BEGIN(Object_08865F54, 0x19)
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08865F68, 0x1a) {
    GT_STRUCT_BEGIN(Object_08865F68, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_08865F70, 0x1a) {
    GT_STRUCT_BEGIN(Object_08865F70, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_08865F7C_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08865F7C_object, 0xc)
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_08865FF4_state, 0x2c) {
    GT_STRUCT_BEGIN(Object_08865FF4_state, 0x2c)
    GT_MEMBER(u32, state_flags, 0x20);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088661B8_2, 0x34) {
    GT_STRUCT_BEGIN(Object_088661B8_2, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8[16], block, 0x22);
};

GT_STRUCT(Object_088661B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088661B8_3, 0x4)
    GT_MEMBER(Ptr<Object_088A693C>, selected_block, 0x0);
};

GT_STRUCT(Object_08866510, 0x30) {
    GT_STRUCT_BEGIN(Object_08866510, 0x30)
    GT_MEMBER(u8, driver_parameters, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8[4], f8, 0x8);
    GT_MEMBER(u32, low, 0xc);
    GT_MEMBER(u32, high, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8[16], f18, 0x18);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
    GT_MEMBER(Object_088A71A4_1, f30, 0x30);
};

GT_STRUCT(Object_08866510_2, 0x34) {
    GT_STRUCT_BEGIN(Object_08866510_2, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8[1], f8, 0x8);
    GT_MEMBER(s8, f9, 0x9);
    GT_MEMBER(u32, low, 0x10);
    GT_MEMBER(u32, high, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8[16], f22, 0x22);
};

GT_STRUCT(Object_08866510_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08866510_3, 0x4)
    GT_MEMBER(Ptr<Object_088A5450>, serialized_data, 0x0);
};

GT_STRUCT(Object_08866654, 0x23) {
    GT_STRUCT_BEGIN(Object_08866654, 0x23)
    GT_MEMBER(u8, name, 0x22);
};

GT_STRUCT(Object_088666B4, 0x20) {
    GT_STRUCT_BEGIN(Object_088666B4, 0x20)
    GT_MEMBER(u8[4], four_char_code, 0x1c);
};

GT_STRUCT(Object_08866830_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08866830_1, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8[16], block, 0x18);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
};

GT_STRUCT(Object_08866970, 0x3fcd) {
    GT_STRUCT_BEGIN(Object_08866970, 0x3fcd)
    GT_MEMBER(u8, f3FCC, 0x3fcc);
};

GT_STRUCT(Object_08866978, 0x3fcd) {
    GT_STRUCT_BEGIN(Object_08866978, 0x3fcd)
    GT_MEMBER(u8, f3FCC, 0x3fcc);
};

GT_STRUCT(Object_08866A9C, 0x4) {
    GT_STRUCT_BEGIN(Object_08866A9C, 0x4)
    GT_MEMBER(Ptr<Object_08866A9C_answer>, answer, 0x0);
};

GT_STRUCT(Object_08866A9C_answer, 0x5b0) {
    GT_STRUCT_BEGIN(Object_08866A9C_answer, 0x5b0)
    GT_MEMBER(u32, f5AC, 0x5ac);
};

GT_STRUCT(Object_08866A9C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08866A9C_result, 0x4)
    GT_MEMBER(Ptr<Object_08866A9C_result_0>, method_table, 0x0);
};

GT_STRUCT(Object_08866A9C_result_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08866A9C_result_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08866B40_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08866B40_1, 0x8)
    GT_MEMBER(Ptr<Object_08916AC0_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08866B40_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_08866B40_listener, 0x4)
    GT_MEMBER(Ptr<Object_08866B40_listener_0>, method_table, 0x0);
};

GT_STRUCT(Object_08866B40_listener_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08866B40_listener_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08866CB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08866CB0, 0x4)
    GT_MEMBER(Ptr<Object_08866CB0_0>, f0, 0x0);
};

GT_STRUCT(Object_08866CB0_0, 0x5b0) {
    GT_STRUCT_BEGIN(Object_08866CB0_0, 0x5b0)
    GT_MEMBER(Ptr<Object_08866CB0_object>, f5AC, 0x5ac);
};

GT_STRUCT(Object_08866CB0_object, 0x5cc) {
    GT_STRUCT_BEGIN(Object_08866CB0_object, 0x5cc)
    GT_MEMBER(Ptr<Object_08866CB0_object_5C8>, f5C8, 0x5c8);
};

GT_STRUCT(Object_08866CB0_object_5C8, 0x0) {
    GT_STRUCT_BEGIN(Object_08866CB0_object_5C8, 0x0)
};

GT_STRUCT(Object_08866DF8_holder, 0x10) {
    GT_STRUCT_BEGIN(Object_08866DF8_holder, 0x10)
    GT_MEMBER(u32, callback, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08866DF8_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08866DF8_second, 0x4)
    GT_MEMBER(Ptr<Object_08866DF8_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_08866DF8_second_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08866DF8_second_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08866FBC_again, 0x4) {
    GT_STRUCT_BEGIN(Object_08866FBC_again, 0x4)
    GT_MEMBER(Ptr<Object_08866FBC_again_0>, method_table, 0x0);
};

GT_STRUCT(Object_08866FBC_again_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08866FBC_again_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08867150_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08867150_3, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0886724C, 0x4) {
    GT_STRUCT_BEGIN(Object_0886724C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088676F0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088676F0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088676F0_4, 0x4) {
    GT_STRUCT_BEGIN(Object_088676F0_4, 0x4)
    GT_MEMBER(u32, voice_count, 0x0);
};

GT_STRUCT(Object_088676F0_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_088676F0_begin, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, payload, 0x4);
};

GT_STRUCT(Object_088679D4_byte_state, 0x5c) {
    GT_STRUCT_BEGIN(Object_088679D4_byte_state, 0x5c)
    GT_MEMBER(u32, flags, 0x58);
};

GT_STRUCT(Object_088679D4_first_state, 0x8) {
    GT_STRUCT_BEGIN(Object_088679D4_first_state, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088679D4_second_state, 0x10) {
    GT_STRUCT_BEGIN(Object_088679D4_second_state, 0x10)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088679D4_state, 0x58) {
    GT_STRUCT_BEGIN(Object_088679D4_state, 0x58)
    GT_MEMBER(float, cell, 0x48);
    GT_MEMBER(float, left, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_088679D4_state_60, 0x64) {
    GT_STRUCT_BEGIN(Object_088679D4_state_60, 0x64)
    GT_MEMBER(float, f60, 0x60);
};

GT_STRUCT(Object_088679D4_third_state, 0x28) {
    GT_STRUCT_BEGIN(Object_088679D4_third_state, 0x28)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08867D0C_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08867D0C_item, 0x4)
    GT_MEMBER(Ptr<Object_08867D0C_methods>, method_table, 0x0);
};

GT_STRUCT(Object_08867D0C_methods, 0x14) {
    GT_STRUCT_BEGIN(Object_08867D0C_methods, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08867D0C_table, 0x2640) {
    GT_STRUCT_BEGIN(Object_08867D0C_table, 0x2640)
    GT_MEMBER(float[12], amounts, 0x22c4);
    GT_MEMBER(u32[6], keys, 0x22f4);
    GT_MEMBER(s8, f230C, 0x230c);
    GT_MEMBER(s32, count, 0x263c);
};

GT_STRUCT(Object_08867DE8_2_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08867DE8_2_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08867DE8_condition, 0x10) {
    GT_STRUCT_BEGIN(Object_08867DE8_condition, 0x10)
    GT_MEMBER(u32, condition_kind, 0x0);
    GT_MEMBER(u32, value_4, 0x4);
    GT_MEMBER(u32, value_8, 0x8);
    GT_MEMBER(u32, value_c, 0xc);
};

GT_STRUCT(Object_08867DE8_record, 0x144) {
    GT_STRUCT_BEGIN(Object_08867DE8_record, 0x144)
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f143, 0x143);
};

GT_STRUCT(Object_08867DE8_record_v2, 0x148) {
    GT_STRUCT_BEGIN(Object_08867DE8_record_v2, 0x148)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u8, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(u8, f134, 0x134);
    GT_MEMBER(u8, f135, 0x135);
    GT_MEMBER(u8, f137, 0x137);
    GT_MEMBER(u8, f138, 0x138);
    GT_MEMBER(u8, f13A, 0x13a);
    GT_MEMBER(u8, f13B, 0x13b);
    GT_MEMBER(u8, f13C, 0x13c);
    GT_MEMBER(u8, f13D, 0x13d);
    GT_MEMBER(u8, f13E, 0x13e);
    GT_MEMBER(u8, f13F, 0x13f);
    GT_MEMBER(u8, f140, 0x140);
    GT_MEMBER(u8, f141, 0x141);
    GT_MEMBER(u8, f142, 0x142);
    GT_MEMBER(u8, f143, 0x143);
    GT_MEMBER(u8, f144, 0x144);
    GT_MEMBER(u8, f145, 0x145);
    GT_MEMBER(u8, f146, 0x146);
    GT_MEMBER(u8, f147, 0x147);
};

GT_STRUCT(Object_08869148_last, 0x4) {
    GT_STRUCT_BEGIN(Object_08869148_last, 0x4)
    GT_MEMBER(Ptr<Object_08869148_last_0>, f0, 0x0);
};

GT_STRUCT(Object_08869148_last_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08869148_last_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886924C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0886924C_1, 0x8)
    GT_MEMBER(u32, handler, 0x0);
    GT_MEMBER(u32, self, 0x4);
};

GT_STRUCT(Object_08869D10_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08869D10_1, 0x2c)
    GT_MEMBER(Object_08B5F174, list_sentinel, 0xc);
};

GT_STRUCT(Object_08869D04_1_44, 0xc) {
    GT_STRUCT_BEGIN(Object_08869D04_1_44, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08869D04_1, 0x104) {
    GT_STRUCT_BEGIN(Object_08869D04_1, 0x104)
    GT_MEMBER(Ptr<Object_08AF1068_1>, root, 0x0);
    GT_MEMBER(u32, table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08AF11A0>, channels, 0x10);
    GT_MEMBER(u32, shared_table_1, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Object_0890B92C_target_slot, target_slot, 0x20);
    GT_MEMBER(u32, shared_table_2, 0x24);
    GT_MEMBER(Ptr<Object_08AF11A0>, secondary_channels, 0x28);
    GT_MEMBER(u32, shared_table_3, 0x2c);
    GT_MEMBER(Ptr<Object_0890B014>, count, 0x30);
    GT_MEMBER(Ptr<Object_08AF1274_1>, shared, 0x34);
    GT_MEMBER(Object_08869D04_1_44[2], entries, 0x44);
    GT_MEMBER(u32, entry_count, 0x5c);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u8, fE4, 0xe4);
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(float, fEC, 0xec);
    GT_MEMBER(u32, fFC, 0xfc);
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_08869D1C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08869D1C_1, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<u32>, begin, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08869254, 0x1c8) {
    GT_STRUCT_BEGIN(Object_08869254, 0x1c8)
    GT_MEMBER(Object_08869D10_1, f28, 0x28);
    GT_MEMBER(Object_08869D28_1, f74, 0x74);
    GT_MEMBER(Object_0887ACD0_1, f80, 0x80);
    GT_MEMBER(Object_08869D04_1, f90, 0x90);
    GT_MEMBER(Object_08869D1C_1, name, 0x1a0);
    GT_MEMBER(Object_08869D04, f1B0, 0x1b0);
    GT_MEMBER(Ptr<Object_08869CCC_1>, first_child, 0x1bc);
    GT_MEMBER(Ptr<Object_08869CCC_1>, second_child, 0x1c0);
    GT_MEMBER(u8, skip, 0x1c4);
};

GT_STRUCT(Object_08869254_table, 0x34) {
    GT_STRUCT_BEGIN(Object_08869254_table, 0x34)
    GT_MEMBER(u32, method, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, target, 0x30);
};

GT_STRUCT(Object_08869900, 0x1c8) {
    GT_STRUCT_BEGIN(Object_08869900, 0x1c8)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
    GT_MEMBER(u32, method_table, 0x1a0);
    GT_MEMBER(Object_08B8EA8C, f1A4, 0x1a4);
    GT_MEMBER(Object_08869C6C, f1B0, 0x1b0);
    GT_MEMBER(u8, f1C4, 0x1c4);
};

GT_STRUCT(Object_08869C60, 0x8) {
    GT_STRUCT_BEGIN(Object_08869C60, 0x8)
    GT_MEMBER(Ptr<Object_08869C60_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B42C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B42C, 0x8)
    GT_MEMBER(Ptr<Object_0886B42C_4>, f4, 0x4);
};

GT_STRUCT(Object_08869C60_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869C60_4, 0x4240)
    GT_MEMBER(Object_0886B42C, f4238, 0x4238);
};

GT_STRUCT(Object_08869CCC_1, 0x234) {
    GT_STRUCT_BEGIN(Object_08869CCC_1, 0x234)
    GT_MEMBER(Ptr<Object_08869254_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32[4], slots, 0xc);
    GT_MEMBER(Object_08ABEAEC_slot_base, pools, 0x1c);
};

GT_STRUCT(Object_0886B344, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B344, 0x8)
    GT_MEMBER(Ptr<Object_0886B344_object>, f4, 0x4);
};

GT_STRUCT(Object_08869CCC_object, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869CCC_object, 0x4240)
    GT_MEMBER(Ptr<Object_08869CCC_1>, first_child, 0x0);
    GT_MEMBER(Ptr<Object_08869CCC_1>, second_child, 0x4);
    GT_MEMBER(Object_0886B344, child_listeners, 0x4238);
};

GT_STRUCT(Object_08869D34, 0x8) {
    GT_STRUCT_BEGIN(Object_08869D34, 0x8)
    GT_MEMBER(Ptr<Object_08869D34_4>, f4, 0x4);
};

GT_STRUCT(Object_0886AF24, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AF24, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886AF24_inner>, inner, 0x4);
};

GT_STRUCT(Object_08869D34_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869D34_4, 0x4240)
    GT_MEMBER(Object_0886AF24, f4238, 0x4238);
};

GT_STRUCT(Object_08869D4C, 0x8) {
    GT_STRUCT_BEGIN(Object_08869D4C, 0x8)
    GT_MEMBER(Ptr<Object_08869D4C_4>, f4, 0x4);
};

GT_STRUCT(Object_0886AF54, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AF54, 0x8)
    GT_MEMBER(Ptr<Object_0886AF54_4>, f4, 0x4);
};

GT_STRUCT(Object_08869D4C_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869D4C_4, 0x4240)
    GT_MEMBER(Object_0886AF54, f4238, 0x4238);
};

GT_STRUCT(Object_08869DE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08869DE4, 0x8)
    GT_MEMBER(Ptr<Object_08869DE4_4>, f4, 0x4);
};

GT_STRUCT(Object_08869DE4_4, 0xc) {
    GT_STRUCT_BEGIN(Object_08869DE4_4, 0xc)
    GT_MEMBER(Object_088750E4, f8, 0x8);
};

GT_STRUCT(Object_08869E04, 0x8) {
    GT_STRUCT_BEGIN(Object_08869E04, 0x8)
    GT_MEMBER(Ptr<Object_08869E04_4>, f4, 0x4);
};

GT_STRUCT(Object_08869E04_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08869E04_4, 0x0)
};

GT_STRUCT(Object_08869E10, 0x8) {
    GT_STRUCT_BEGIN(Object_08869E10, 0x8)
    GT_MEMBER(Ptr<Object_08869E10_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B120, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B120, 0x8)
    GT_MEMBER(Ptr<Object_0886BAEC_inner>, inner, 0x4);
};

GT_STRUCT(Object_08869E10_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869E10_4, 0x4240)
    GT_MEMBER(Object_0886B120, f4238, 0x4238);
};

GT_STRUCT(Object_08869E6C, 0x8) {
    GT_STRUCT_BEGIN(Object_08869E6C, 0x8)
    GT_MEMBER(Ptr<Object_08869E6C_4>, f4, 0x4);
};

GT_STRUCT(Object_08869E6C_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869E6C_4, 0x4240)
    GT_MEMBER(Object_0886AF24, f4238, 0x4238);
};

GT_STRUCT(Object_08869E78, 0x8) {
    GT_STRUCT_BEGIN(Object_08869E78, 0x8)
    GT_MEMBER(Ptr<Object_08869E78_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B338, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B338, 0x8)
    GT_MEMBER(Ptr<Object_0886B338_4>, f4, 0x4);
};

GT_STRUCT(Object_08869E78_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869E78_4, 0x4240)
    GT_MEMBER(Object_0886B338, f4238, 0x4238);
};

GT_STRUCT(Object_08869EA8, 0x8) {
    GT_STRUCT_BEGIN(Object_08869EA8, 0x8)
    GT_MEMBER(Ptr<Object_08869EA8_4>, f4, 0x4);
};

GT_STRUCT(Object_08869EA8_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869EA8_4, 0x4240)
    GT_MEMBER(Object_0886AF24, f4238, 0x4238);
};

GT_STRUCT(Object_08869EB4, 0x8) {
    GT_STRUCT_BEGIN(Object_08869EB4, 0x8)
    GT_MEMBER(Ptr<Object_08869EB4_4>, f4, 0x4);
};

GT_STRUCT(Object_08869EB4_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869EB4_4, 0x4240)
    GT_MEMBER(Object_0886AF24, f4238, 0x4238);
};

GT_STRUCT(Object_08869ED8, 0x8) {
    GT_STRUCT_BEGIN(Object_08869ED8, 0x8)
    GT_MEMBER(Ptr<Object_08869ED8_4>, f4, 0x4);
};

GT_STRUCT(Object_08869ED8_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869ED8_4, 0x4240)
    GT_MEMBER(Object_0886AF24, f4238, 0x4238);
};

GT_STRUCT(Object_08869EE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08869EE4, 0x8)
    GT_MEMBER(Ptr<Object_08869EE4_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B0B0, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B0B0, 0x8)
    GT_MEMBER(Ptr<Object_0886B0B0_child>, child, 0x4);
};

GT_STRUCT(Object_08869EE4_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869EE4_4, 0x4240)
    GT_MEMBER(Object_0886B0B0, f4238, 0x4238);
};

GT_STRUCT(Object_08869EFC, 0x8) {
    GT_STRUCT_BEGIN(Object_08869EFC, 0x8)
    GT_MEMBER(Ptr<Object_08869EFC_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B35C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B35C, 0x8)
    GT_MEMBER(Ptr<Object_08869EFC_result>, inner, 0x4);
};

GT_STRUCT(Object_08869EFC_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869EFC_4, 0x4240)
    GT_MEMBER(Object_0886B35C, f4238, 0x4238);
};

GT_STRUCT(Object_08869EFC_result, 0xf0) {
    GT_STRUCT_BEGIN(Object_08869EFC_result, 0xf0)
    GT_MEMBER(u32, fEC, 0xec);
};

GT_STRUCT(Object_08869F08, 0x8) {
    GT_STRUCT_BEGIN(Object_08869F08, 0x8)
    GT_MEMBER(Ptr<Object_08869F08_4>, f4, 0x4);
};

GT_STRUCT(Object_08869F08_4, 0xc) {
    GT_STRUCT_BEGIN(Object_08869F08_4, 0xc)
    GT_MEMBER(Object_08875114, f8, 0x8);
};

GT_STRUCT(Object_08869F08_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08869F08_result, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08869F14, 0x8) {
    GT_STRUCT_BEGIN(Object_08869F14, 0x8)
    GT_MEMBER(Ptr<Object_08869F14_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B444, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B444, 0x8)
    GT_MEMBER(Ptr<Object_0886B444_object>, f4, 0x4);
};

GT_STRUCT(Object_08869F14_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869F14_4, 0x4240)
    GT_MEMBER(Object_0886B444, f4238, 0x4238);
};

GT_STRUCT(Object_08869F34, 0x8) {
    GT_STRUCT_BEGIN(Object_08869F34, 0x8)
    GT_MEMBER(Ptr<Object_08869F34_4>, f4, 0x4);
};

GT_STRUCT(Object_08869F34_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08869F34_4, 0x0)
};

GT_STRUCT(Object_08869F44, 0x8) {
    GT_STRUCT_BEGIN(Object_08869F44, 0x8)
    GT_MEMBER(Ptr<Object_08869F44_4>, f4, 0x4);
};

GT_STRUCT(Object_08869F44_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869F44_4, 0x4240)
    GT_MEMBER(Object_0886AF24, f4238, 0x4238);
};

GT_STRUCT(Object_08869F74, 0x8) {
    GT_STRUCT_BEGIN(Object_08869F74, 0x8)
    GT_MEMBER(Ptr<Object_08869F74_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B510, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B510, 0x8)
    GT_MEMBER(Ptr<Object_0886B510_4>, counter_base, 0x4);
};

GT_STRUCT(Object_08869F74_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869F74_4, 0x4240)
    GT_MEMBER(Object_0886B510, f4238, 0x4238);
};

GT_STRUCT(Object_08869F88, 0x8) {
    GT_STRUCT_BEGIN(Object_08869F88, 0x8)
    GT_MEMBER(Ptr<Object_08869F88_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B548, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B548, 0x8)
    GT_MEMBER(Ptr<Object_0886B548_4>, counter_base, 0x4);
};

GT_STRUCT(Object_08869F88_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869F88_4, 0x4240)
    GT_MEMBER(Object_0886B548, f4238, 0x4238);
};

GT_STRUCT(Object_08869F9C, 0x8) {
    GT_STRUCT_BEGIN(Object_08869F9C, 0x8)
    GT_MEMBER(Ptr<Object_08869F9C_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B0D4, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B0D4, 0x8)
    GT_MEMBER(Ptr<Object_08869F9C_result>, f4, 0x4);
};

GT_STRUCT(Object_08869F9C_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869F9C_4, 0x4240)
    GT_MEMBER(Object_0886B0D4, f4238, 0x4238);
};

GT_STRUCT(Object_08869F9C_result, 0x14d) {
    GT_STRUCT_BEGIN(Object_08869F9C_result, 0x14d)
    GT_MEMBER(u8, f14C, 0x14c);
};

GT_STRUCT(Object_08869FAC, 0x8) {
    GT_STRUCT_BEGIN(Object_08869FAC, 0x8)
    GT_MEMBER(Ptr<Object_08869FAC_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B0E0, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B0E0, 0x8)
    GT_MEMBER(Ptr<Object_0886B0E0_inner>, inner, 0x4);
};

GT_STRUCT(Object_08869FAC_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869FAC_4, 0x4240)
    GT_MEMBER(Object_0886B0E0, f4238, 0x4238);
};

GT_STRUCT(Object_08869FCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08869FCC, 0x8)
    GT_MEMBER(Ptr<Object_08869FCC_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B0EC, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B0EC, 0x8)
    GT_MEMBER(Ptr<Object_08869FCC_result>, inner, 0x4);
};

GT_STRUCT(Object_08869FCC_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869FCC_4, 0x4240)
    GT_MEMBER(Object_0886B0EC, f4238, 0x4238);
};

GT_STRUCT(Object_08869FCC_result, 0x14c) {
    GT_STRUCT_BEGIN(Object_08869FCC_result, 0x14c)
    GT_MEMBER(float, f148, 0x148);
};

GT_STRUCT(Object_08869FD8, 0x8) {
    GT_STRUCT_BEGIN(Object_08869FD8, 0x8)
    GT_MEMBER(Ptr<Object_08869FD8_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B0F8, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B0F8, 0x8)
    GT_MEMBER(Ptr<Object_0886B0F8_object>, f4, 0x4);
};

GT_STRUCT(Object_08869FD8_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869FD8_4, 0x4240)
    GT_MEMBER(Object_0886B0F8, f4238, 0x4238);
};

GT_STRUCT(Object_08869FE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08869FE4, 0x8)
    GT_MEMBER(Ptr<Object_08869FE4_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B114, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B114, 0x8)
    GT_MEMBER(Ptr<Object_0886B114_4>, f4, 0x4);
};

GT_STRUCT(Object_08869FE4_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869FE4_4, 0x4240)
    GT_MEMBER(Object_0886B114, f4238, 0x4238);
};

GT_STRUCT(Object_08869FF0, 0x8) {
    GT_STRUCT_BEGIN(Object_08869FF0, 0x8)
    GT_MEMBER(Ptr<Object_08869FF0_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B1A0, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B1A0, 0x8)
    GT_MEMBER(Ptr<Object_0886B1A0_4>, f4, 0x4);
};

GT_STRUCT(Object_08869FF0_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869FF0_4, 0x4240)
    GT_MEMBER(Object_0886B1A0, f4238, 0x4238);
};

GT_STRUCT(Object_08869FFC, 0x8) {
    GT_STRUCT_BEGIN(Object_08869FFC, 0x8)
    GT_MEMBER(Ptr<Object_08869FFC_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B580, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B580, 0x8)
    GT_MEMBER(Ptr<Object_0886B580_4>, f4, 0x4);
};

GT_STRUCT(Object_08869FFC_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_08869FFC_4, 0x4240)
    GT_MEMBER(Object_0886B580, f4238, 0x4238);
};

GT_STRUCT(Object_0886A008, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A008, 0x8)
    GT_MEMBER(Ptr<Object_0886A008_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B598, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B598, 0x8)
    GT_MEMBER(Ptr<Object_0886B598_4>, f4, 0x4);
};

GT_STRUCT(Object_0886A008_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A008_4, 0x4240)
    GT_MEMBER(Object_0886B598, f4238, 0x4238);
};

GT_STRUCT(Object_0886A014, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A014, 0x8)
    GT_MEMBER(Ptr<Object_0886A014_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B920, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B920, 0x8)
    GT_MEMBER(Ptr<Object_0886B920_4>, f4, 0x4);
};

GT_STRUCT(Object_0886A014_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A014_4, 0x4240)
    GT_MEMBER(Object_0886B920, f4238, 0x4238);
};

GT_STRUCT(Object_0886A020_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A020_4, 0x4240)
    GT_MEMBER(Object_0886B920, f4238, 0x4238);
};

GT_STRUCT(Object_0886A02C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A02C, 0x8)
    GT_MEMBER(Ptr<Object_0886A02C_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B2F4, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B2F4, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0886A02C_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A02C_4, 0x4240)
    GT_MEMBER(Object_0886B2F4, f4238, 0x4238);
};

GT_STRUCT(Object_0886A038, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A038, 0x8)
    GT_MEMBER(Ptr<Object_0886A038_4>, f4, 0x4);
};

GT_STRUCT(Object_0886A038_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A038_4, 0x4240)
    GT_MEMBER(Object_0886B2F4, f4238, 0x4238);
};

GT_STRUCT(Object_0886A044, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A044, 0x8)
    GT_MEMBER(Ptr<Object_0886A044_4>, f4, 0x4);
};

GT_STRUCT(Object_0886A044_4, 0xc) {
    GT_STRUCT_BEGIN(Object_0886A044_4, 0xc)
    GT_MEMBER(Object_08875120, f8, 0x8);
};

GT_STRUCT(Object_0886A050, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A050, 0x8)
    GT_MEMBER(Ptr<Object_0886A050_4>, f4, 0x4);
};

GT_STRUCT(Object_0886A050_4, 0xc) {
    GT_STRUCT_BEGIN(Object_0886A050_4, 0xc)
    GT_MEMBER(Object_08875128, f8, 0x8);
};

GT_STRUCT(Object_0886A05C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A05C, 0x8)
    GT_MEMBER(Ptr<Object_0886A05C_4>, f4, 0x4);
};

GT_STRUCT(Object_0886A05C_4, 0xc) {
    GT_STRUCT_BEGIN(Object_0886A05C_4, 0xc)
    GT_MEMBER(Object_08875130, f8, 0x8);
};

GT_STRUCT(Object_0886A068, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A068, 0x8)
    GT_MEMBER(Ptr<Object_0886A068_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B420, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B420, 0x8)
    GT_MEMBER(Ptr<Object_0886B420_object>, f4, 0x4);
};

GT_STRUCT(Object_0886A068_4, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A068_4, 0x4240)
    GT_MEMBER(Object_0886B420, f4238, 0x4238);
};

GT_STRUCT(Object_0886A074_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A074_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, text, 0x5);
};

GT_STRUCT(Object_0886A074_ring, 0x4204) {
    GT_STRUCT_BEGIN(Object_0886A074_ring, 0x4204)
    GT_MEMBER(u16, write_index, 0x4200);
    GT_MEMBER(u16, read_index, 0x4202);
};

GT_STRUCT(Object_0886A074_member_owner, 0x4210) {
    GT_STRUCT_BEGIN(Object_0886A074_member_owner, 0x4210)
    GT_MEMBER(Object_08875088, held_slot_source, 0x8);
    GT_MEMBER(Object_0886A074_ring, ring, 0xc);
};

GT_STRUCT(Object_0886A13C_entry, 0x84) {
    GT_STRUCT_BEGIN(Object_0886A13C_entry, 0x84)
    GT_MEMBER(Ptr<Object_08875108_1>, f0, 0x0);
    GT_MEMBER(s8, tag, 0x4);
    GT_MEMBER(u8, text, 0x5);
};

GT_STRUCT(Object_0886A13C_ring, 0x4204) {
    GT_STRUCT_BEGIN(Object_0886A13C_ring, 0x4204)
    GT_MEMBER(Object_0886A13C_entry[128], entries, 0x0);
    GT_MEMBER(u16, head, 0x4200);
    GT_MEMBER(u16, tail, 0x4202);
};

GT_STRUCT(Object_0886A13C, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A13C, 0x4240)
    GT_MEMBER(Object_08875088, channel, 0x8);
    GT_MEMBER(Object_0886A13C_ring, ring, 0xc);
    GT_MEMBER(Object_0886AF24, entry_table, 0x4238);
};

GT_STRUCT(Object_0886A288, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A288, 0x8)
    GT_MEMBER(Ptr<Object_0886A288_owner>, owner, 0x4);
};

GT_STRUCT(Object_0886A288_ring, 0x4204) {
    GT_STRUCT_BEGIN(Object_0886A288_ring, 0x4204)
    GT_MEMBER(u16, f4200, 0x4200);
    GT_MEMBER(u16, tail, 0x4202);
};

GT_STRUCT(Object_0886A288_owner, 0x4210) {
    GT_STRUCT_BEGIN(Object_0886A288_owner, 0x4210)
    GT_MEMBER(Object_0886A288_ring, ring, 0xc);
};

GT_STRUCT(Object_0886A3A4, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A3A4, 0x8)
    GT_MEMBER(Ptr<Object_0886A3A4_base>, base, 0x4);
};

GT_STRUCT(Object_0886A3A4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A3A4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, control, 0x4);
};

GT_STRUCT(Object_0886BB40, 0x8) {
    GT_STRUCT_BEGIN(Object_0886BB40, 0x8)
    GT_MEMBER(Ptr<Object_0886BB40_object>, f4, 0x4);
};

GT_STRUCT(Object_0886A3A4_base, 0x4240) {
    GT_STRUCT_BEGIN(Object_0886A3A4_base, 0x4240)
    GT_MEMBER(Object_0886BB40, held_shared_pair, 0x4238);
};

GT_STRUCT(Object_0886A464_record, 0x4204) {
    GT_STRUCT_BEGIN(Object_0886A464_record, 0x4204)
    GT_MEMBER(u16, index, 0x4200);
    GT_MEMBER(u16, f4202, 0x4202);
};

GT_STRUCT(Object_0886A464_base, 0x4210) {
    GT_STRUCT_BEGIN(Object_0886A464_base, 0x4210)
    GT_MEMBER(Object_08875088, f8, 0x8);
    GT_MEMBER(Object_0886A464_record, record, 0xc);
};

GT_STRUCT(Object_0886A464_element, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A464_element, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, kept, 0x5);
};

GT_STRUCT(Object_0886A538, 0x4290) {
    GT_STRUCT_BEGIN(Object_0886A538, 0x4290)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08875038, f8, 0x8);
};

GT_STRUCT(Object_0886A538_8F, 0x84) {
    GT_STRUCT_BEGIN(Object_0886A538_8F, 0x84)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0886A5C8_flag, 0x84) {
    GT_STRUCT_BEGIN(Object_0886A5C8_flag, 0x84)
    GT_MEMBER(u8, f83, 0x83);
};

GT_STRUCT(Object_0886A5C8, 0x4328) {
    GT_STRUCT_BEGIN(Object_0886A5C8, 0x4328)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08875038, f8, 0x8);
    GT_MEMBER(Object_0886A5C8_flag, fC, 0xc);
    GT_MEMBER(u16, f420C, 0x420c);
    GT_MEMBER(u16, f420E, 0x420e);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x4210);
};

GT_STRUCT(Object_0886A7B0, 0x4244) {
    GT_STRUCT_BEGIN(Object_0886A7B0, 0x4244)
    GT_MEMBER(Object_08875138, owner_subobject, 0x8);
    GT_MEMBER(Object_0886AF24, sub, 0x4238);
    GT_MEMBER(u32, method_table, 0x4240);
};

GT_STRUCT(Object_0886A804, 0x4244) {
    GT_STRUCT_BEGIN(Object_0886A804, 0x4244)
    GT_MEMBER(Object_08875138, owner_subobject, 0x8);
    GT_MEMBER(Object_0886AF24, f4238, 0x4238);
    GT_MEMBER(u32, method_table, 0x4240);
};

GT_STRUCT(Object_0886A8B8_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0886A8B8_result, 0x4)
    GT_MEMBER(Ptr<Object_0886A8B8_methods>, f0, 0x0);
};

GT_STRUCT(Object_0886A8B8, 0x44) {
    GT_STRUCT_BEGIN(Object_0886A8B8, 0x44)
    GT_MEMBER(Object_0886A8B8_result[4], results, 0x0);
    GT_MEMBER(u32[5], f10, 0x10);
    GT_MEMBER(u32[8], children, 0x24);
};

GT_STRUCT(Object_0886A8B8_methods, 0x18) {
    GT_STRUCT_BEGIN(Object_0886A8B8_methods, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886A9A0, 0x28) {
    GT_STRUCT_BEGIN(Object_0886A9A0, 0x28)
    GT_MEMBER(u32[1], children, 0x24);
};

GT_STRUCT(Object_0886A9C0, 0x28) {
    GT_STRUCT_BEGIN(Object_0886A9C0, 0x28)
    GT_MEMBER(u32[3], f10, 0x10);
    GT_MEMBER(Ptr<Object_0886AF24>, answer, 0x1c);
    GT_MEMBER(u32[1], children, 0x24);
};

GT_STRUCT(Object_0886A9E0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0886A9E0_1, 0x4)
    GT_MEMBER(Ptr<Object_0886A9E0_table>, table, 0x0);
};

GT_STRUCT(Object_0886AA0C, 0x28) {
    GT_STRUCT_BEGIN(Object_0886AA0C, 0x28)
    GT_MEMBER(u32[1], children, 0x24);
};

GT_STRUCT(Object_0886AAA4_table, 0x18) {
    GT_STRUCT_BEGIN(Object_0886AAA4_table, 0x18)
    GT_MEMBER(u32, slot, 0x14);
};

GT_STRUCT(Object_0886AB7C, 0x24) {
    GT_STRUCT_BEGIN(Object_0886AB7C, 0x24)
    GT_MEMBER(Ptr<Object_0886AB7C_table>, table, 0x0);
    GT_MEMBER(Object_0886B5A4, member, 0x4);
    GT_MEMBER(Ptr<Object_0886BD00>, child, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_0886AB7C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_0886AB7C_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_0886AD04_counter, 0x4) {
    GT_STRUCT_BEGIN(Object_0886AD04_counter, 0x4)
    GT_MEMBER(u32, number, 0x0);
};

GT_STRUCT(Object_0886ADEC, 0x24) {
    GT_STRUCT_BEGIN(Object_0886ADEC, 0x24)
    GT_MEMBER(Ptr<Object_0886ADEC_methods>, method_table, 0x0);
    GT_MEMBER(Object_0886B5A4, f4, 0x4);
    GT_MEMBER(Ptr<Object_0886AF70>, member, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_0886ADEC_methods, 0xc) {
    GT_STRUCT_BEGIN(Object_0886ADEC_methods, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_0886BAF8_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_0886BAF8_at_, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_0886BD50_ease, 0x24) {
    GT_STRUCT_BEGIN(Object_0886BD50_ease, 0x24)
    GT_MEMBER(float, exponent, 0x4);
    GT_MEMBER(float, from_value, 0x8);
    GT_MEMBER(float, target, 0x10);
    GT_MEMBER(float, duration, 0x14);
    GT_MEMBER(float, current_value, 0x18);
    GT_MEMBER(float, elapsed_time, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_0886AF24_inner, 0x334) {
    GT_STRUCT_BEGIN(Object_0886AF24_inner, 0x334)
    GT_MEMBER(Ptr<Object_0886BD50_child>, child, 0x0);
    GT_MEMBER(Ptr<Object_0886AF24_inner>, next, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24_inner>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0886E980>, child_list, 0x28);
    GT_MEMBER(Ptr<Object_0886DE00>, second_child, 0x2c);
    GT_MEMBER(Ptr<Object_08869D04_1>, f34, 0x34);
    GT_MEMBER(Ptr<Object_08869D1C_1>, emitter, 0x44);
    GT_MEMBER(u32[2], f48, 0x48);
    GT_MEMBER(u32[2], f50, 0x50);
    GT_MEMBER(u32[4], f58, 0x58);
    GT_MEMBER(u8, is_locked, 0x68);
    GT_MEMBER(Ptr<Object_08869D10_1>, f6C, 0x6c);
    GT_MEMBER(u32, callback, 0x74);
    GT_MEMBER(u32, callback_arg, 0x78);
    GT_MEMBER(Ptr<Object_08869D28_1>, f7C, 0x7c);
    GT_MEMBER(Object_0887D38C, f88, 0x88);
    GT_MEMBER(float, total, 0x144);
    GT_MEMBER(u8, f14C, 0x14c);
    GT_MEMBER(Object_0886BAF8_at_, f150, 0x150);
    GT_MEMBER(u32, delay, 0x158);
    GT_MEMBER(Object_0886BD50_ease, f15C, 0x15c);
    GT_MEMBER(Object_08B93AB0, string_map, 0x1c4);
    GT_MEMBER(u8, f20C, 0x20c);
    GT_MEMBER(u16[1], f330, 0x330);
};

GT_STRUCT(Object_0886AF30, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AF30, 0x8)
    GT_MEMBER(Ptr<Object_0886AF30_object>, f4, 0x4);
};

GT_STRUCT(Object_0886AF30_object, 0x38) {
    GT_STRUCT_BEGIN(Object_0886AF30_object, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0886AF54_4, 0x31) {
    GT_STRUCT_BEGIN(Object_0886AF54_4, 0x31)
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_0886AF70, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AF70, 0x8)
    GT_MEMBER(Ptr<Object_0886AF70_answer>, answer, 0x4);
};

GT_STRUCT(Object_0886AF70_answer, 0xdc) {
    GT_STRUCT_BEGIN(Object_0886AF70_answer, 0xdc)
    GT_MEMBER(u32[30], f10, 0x10);
    GT_MEMBER(Object_0887D33C, f88, 0x88);
};

GT_STRUCT(Object_0886AF84, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AF84, 0x8)
    GT_MEMBER(Ptr<Object_0886AF84_object>, f4, 0x4);
};

GT_STRUCT(Object_0886AF84_object, 0x48) {
    GT_STRUCT_BEGIN(Object_0886AF84_object, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_0886AF90, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AF90, 0x8)
    GT_MEMBER(Ptr<Object_0886AF90_object>, f4, 0x4);
};

GT_STRUCT(Object_0886AF90_object, 0x48) {
    GT_STRUCT_BEGIN(Object_0886AF90_object, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_0886AF9C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AF9C, 0x8)
    GT_MEMBER(Ptr<Object_0886AF9C_4>, f4, 0x4);
};

GT_STRUCT(Object_0886AF9C_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0886AF9C_4, 0x0)
};

GT_STRUCT(Object_0886AFA8, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AFA8, 0x8)
    GT_MEMBER(Ptr<Object_0886AFA8_4>, f4, 0x4);
};

GT_STRUCT(Object_0886AFA8_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0886AFA8_4, 0x0)
};

GT_STRUCT(Object_0886AFB4, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AFB4, 0x8)
    GT_MEMBER(Ptr<Object_0886AFB4_object>, f4, 0x4);
};

GT_STRUCT(Object_0886AFB4_object, 0x184) {
    GT_STRUCT_BEGIN(Object_0886AFB4_object, 0x184)
    GT_MEMBER(u32, f180, 0x180);
};

GT_STRUCT(Object_0886AFFC, 0x8) {
    GT_STRUCT_BEGIN(Object_0886AFFC, 0x8)
    GT_MEMBER(Ptr<Object_0886AFFC_answer>, answer, 0x4);
};

GT_STRUCT(Object_0886AFFC_answer, 0x4c) {
    GT_STRUCT_BEGIN(Object_0886AFFC_answer, 0x4c)
    GT_MEMBER(u32[1], f48, 0x48);
};

GT_STRUCT(Object_0886B024, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B024, 0x8)
    GT_MEMBER(Ptr<Object_0886B024_answer>, answer, 0x4);
};

GT_STRUCT(Object_0886B024_answer, 0x54) {
    GT_STRUCT_BEGIN(Object_0886B024_answer, 0x54)
    GT_MEMBER(u32[1], f50, 0x50);
};

GT_STRUCT(Object_0886B04C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B04C, 0x8)
    GT_MEMBER(Ptr<Object_0886B04C_answer>, answer, 0x4);
};

GT_STRUCT(Object_0886B04C_answer, 0x5c) {
    GT_STRUCT_BEGIN(Object_0886B04C_answer, 0x5c)
    GT_MEMBER(u32[1], f58, 0x58);
};

GT_STRUCT(Object_0886B08C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B08C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0886B08C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0886B08C_result, 0x4)
    GT_MEMBER(Ptr<Object_0886B08C_result_0>, f0, 0x0);
};

GT_STRUCT(Object_0886B08C_result_0, 0x38) {
    GT_STRUCT_BEGIN(Object_0886B08C_result_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0886B0B0_child, 0x74) {
    GT_STRUCT_BEGIN(Object_0886B0B0_child, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_0886B0E0_inner, 0x14d) {
    GT_STRUCT_BEGIN(Object_0886B0E0_inner, 0x14d)
    GT_MEMBER(u8, f14C, 0x14c);
};

GT_STRUCT(Object_0886B0F8_object, 0x150) {
    GT_STRUCT_BEGIN(Object_0886B0F8_object, 0x150)
    GT_MEMBER(float, f148, 0x148);
    GT_MEMBER(u8, f14C, 0x14c);
};

GT_STRUCT(Object_0886B114_4, 0x14c) {
    GT_STRUCT_BEGIN(Object_0886B114_4, 0x14c)
    GT_MEMBER(float, f148, 0x148);
};

GT_STRUCT(Object_0886B130, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B130, 0x8)
    GT_MEMBER(Ptr<Object_0886B130_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B130_base, 0x24) {
    GT_STRUCT_BEGIN(Object_0886B130_base, 0x24)
    GT_MEMBER(float, from_value, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, target_value, 0x10);
    GT_MEMBER(float, duration, 0x14);
    GT_MEMBER(float, current_value, 0x18);
    GT_MEMBER(float, elapsed_time, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_0886B130_4, 0x180) {
    GT_STRUCT_BEGIN(Object_0886B130_4, 0x180)
    GT_MEMBER(Object_0886B130_base, f15C, 0x15c);
};

GT_STRUCT(Object_0886B16C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B16C, 0x8)
    GT_MEMBER(Ptr<Object_0886B16C_inner>, inner, 0x4);
};

GT_STRUCT(Object_0886B16C_inner, 0x178) {
    GT_STRUCT_BEGIN(Object_0886B16C_inner, 0x178)
    GT_MEMBER(float, f15C, 0x15c);
    GT_MEMBER(float, f174, 0x174);
};

GT_STRUCT(Object_0886B1A0_4, 0xdc) {
    GT_STRUCT_BEGIN(Object_0886B1A0_4, 0xdc)
    GT_MEMBER(Object_0887D398, f88, 0x88);
};

GT_STRUCT(Object_0886B1A0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0886B1A0_result, 0x4)
    GT_MEMBER(Ptr<Object_0887D398_answer>, f0, 0x0);
};

GT_STRUCT(Object_0886B2E0, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B2E0, 0x8)
    GT_MEMBER(u32, list, 0x4);
};

GT_STRUCT(Object_0886B2E8, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B2E8, 0x8)
    GT_MEMBER(Ptr<Object_0886B2E8_inner>, inner, 0x4);
};

GT_STRUCT(Object_0886B2E8_inner, 0x10) {
    GT_STRUCT_BEGIN(Object_0886B2E8_inner, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0886B300, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B300, 0x8)
    GT_MEMBER(Ptr<Object_0886B300_object>, f4, 0x4);
};

GT_STRUCT(Object_0886B300_object, 0x10) {
    GT_STRUCT_BEGIN(Object_0886B300_object, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0886B328, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B328, 0x8)
    GT_MEMBER(Ptr<Object_0886B328_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B328_4, 0x30d) {
    GT_STRUCT_BEGIN(Object_0886B328_4, 0x30d)
    GT_MEMBER(u8, f30C, 0x30c);
};

GT_STRUCT(Object_0886B338_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0886B338_4, 0x0)
};

GT_STRUCT(Object_0886B344_object, 0x7c) {
    GT_STRUCT_BEGIN(Object_0886B344_object, 0x7c)
    GT_MEMBER(Ptr<Object_0886C12C_head>, head, 0x4);
    GT_MEMBER(u32[3], f10, 0x10);
    GT_MEMBER(u32[22], f1C, 0x1c);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_0886B374, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B374, 0x8)
    GT_MEMBER(Ptr<Object_0886B374_4>, f4, 0x4);
};

GT_STRUCT(Object_0886B374_4, 0xf0) {
    GT_STRUCT_BEGIN(Object_0886B374_4, 0xf0)
    GT_MEMBER(u32, fEC, 0xec);
};

GT_STRUCT(Object_0886B414, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B414, 0x8)
    GT_MEMBER(Ptr<Object_0886B414_object>, f4, 0x4);
};

GT_STRUCT(Object_0886B414_object, 0x84) {
    GT_STRUCT_BEGIN(Object_0886B414_object, 0x84)
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_0886B420_object, 0xf4) {
    GT_STRUCT_BEGIN(Object_0886B420_object, 0xf4)
    GT_MEMBER(u32, fF0, 0xf0);
};

GT_STRUCT(Object_0886B42C_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0886B42C_4, 0x0)
};

GT_STRUCT(Object_0886B444_object, 0x330) {
    GT_STRUCT_BEGIN(Object_0886B444_object, 0x330)
    GT_MEMBER(u32[1], flag_bits, 0x32c);
};

GT_STRUCT(Object_0886B47C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B47C, 0x8)
    GT_MEMBER(u32, flag_base, 0x4);
};

GT_STRUCT(Object_0886B47C_address, 0x4) {
    GT_STRUCT_BEGIN(Object_0886B47C_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886B47C_address_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0886B47C_address_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886B510_4, 0x332) {
    GT_STRUCT_BEGIN(Object_0886B510_4, 0x332)
    GT_MEMBER(u16[1], f330, 0x330);
};

GT_STRUCT(Object_0886B548_4, 0x332) {
    GT_STRUCT_BEGIN(Object_0886B548_4, 0x332)
    GT_MEMBER(u16[1], f330, 0x330);
};

GT_STRUCT(Object_0886B580_4, 0xdc) {
    GT_STRUCT_BEGIN(Object_0886B580_4, 0xdc)
    GT_MEMBER(Object_0887D310, f88, 0x88);
};

GT_STRUCT(Object_0886B58C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B58C, 0x8)
    GT_MEMBER(Ptr<Object_0886B58C_object>, f4, 0x4);
};

GT_STRUCT(Object_0886B58C_object, 0x148) {
    GT_STRUCT_BEGIN(Object_0886B58C_object, 0x148)
    GT_MEMBER(u32, f144, 0x144);
};

GT_STRUCT(Object_0886B598_4, 0x148) {
    GT_STRUCT_BEGIN(Object_0886B598_4, 0x148)
    GT_MEMBER(float, f144, 0x144);
};

GT_STRUCT(Object_0886B600_node, 0x4) {
    GT_STRUCT_BEGIN(Object_0886B600_node, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886B600_queue, 0xc) {
    GT_STRUCT_BEGIN(Object_0886B600_queue, 0xc)
    GT_MEMBER(Ptr<Object_0886B600_node>, head, 0x4);
};

GT_STRUCT(Object_0886B600_queues, 0x34) {
    GT_STRUCT_BEGIN(Object_0886B600_queues, 0x34)
    GT_MEMBER(Object_0886B600_queue[4], queues, 0x0);
    GT_MEMBER(u32, queue_index, 0x30);
};

GT_STRUCT(Object_0886B6D0, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B6D0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0886B6D0_found, 0x4) {
    GT_STRUCT_BEGIN(Object_0886B6D0_found, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886B6F0_end, 0xc) {
    GT_STRUCT_BEGIN(Object_0886B6F0_end, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886B6F0_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0886B6F0_table, 0x4)
    GT_MEMBER(u32, destroy_function, 0x0);
};

GT_STRUCT(Object_0886B7E8_found, 0x5c) {
    GT_STRUCT_BEGIN(Object_0886B7E8_found, 0x5c)
    GT_MEMBER(Object_08872548_1, target, 0xc);
};

GT_STRUCT(Object_0886B920_4, 0x8) {
    GT_STRUCT_BEGIN(Object_0886B920_4, 0x8)
    GT_MEMBER(Ptr<Object_0886B920_node>, f4, 0x4);
};

GT_STRUCT(Object_0886B920_node, 0xc) {
    GT_STRUCT_BEGIN(Object_0886B920_node, 0xc)
    GT_MEMBER(Ptr<Object_08854CAC>, item, 0x0);
    GT_MEMBER(Ptr<Object_0886B920_node>, next, 0x8);
};

GT_STRUCT(Object_0886BA50, 0x8) {
    GT_STRUCT_BEGIN(Object_0886BA50, 0x8)
    GT_MEMBER(Ptr<Object_0886BA50_owner>, owner, 0x4);
};

GT_STRUCT(Object_0886BA50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0886BA50_1, 0x4)
    GT_MEMBER(Ptr<Object_0886BA50_1_0>, f0, 0x0);
};

GT_STRUCT(Object_0886BA50_1_0, 0x28) {
    GT_STRUCT_BEGIN(Object_0886BA50_1_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0886BA50_owner, 0x6c) {
    GT_STRUCT_BEGIN(Object_0886BA50_owner, 0x6c)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_0887C900, f3C, 0x3c);
    GT_MEMBER(u8, f68, 0x68);
};

GT_STRUCT(Object_0886BA50_s, 0x8) {
    GT_STRUCT_BEGIN(Object_0886BA50_s, 0x8)
    GT_MEMBER(Ptr<Object_08AF11A0>, handle, 0x4);
};

GT_STRUCT(Object_0886BAEC_inner, 0x158) {
    GT_STRUCT_BEGIN(Object_0886BAEC_inner, 0x158)
    GT_MEMBER(u32, f150, 0x150);
    GT_MEMBER(u32, f154, 0x154);
};

GT_STRUCT(Object_0886BB40_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0886BB40_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, control, 0x4);
};

GT_STRUCT(Object_0886BB40_object, 0xf8) {
    GT_STRUCT_BEGIN(Object_0886BB40_object, 0xf8)
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, current_value, 0xf4);
};

GT_STRUCT(Object_0886BC5C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886BC5C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0886BC5C_result_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0886BC5C_result_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0886BD00, 0x8) {
    GT_STRUCT_BEGIN(Object_0886BD00, 0x8)
    GT_MEMBER(Ptr<Object_0886BD00_member>, member, 0x4);
};

GT_STRUCT(Object_0886BD00_member, 0xdc) {
    GT_STRUCT_BEGIN(Object_0886BD00_member, 0xdc)
    GT_MEMBER(Object_0887D364, f88, 0x88);
};

GT_STRUCT(Object_0886BD50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0886BD50_1, 0x4)
    GT_MEMBER(Ptr<Object_0886BD50_table>, table, 0x0);
};

GT_STRUCT(Object_0886BD50_child, 0x4) {
    GT_STRUCT_BEGIN(Object_0886BD50_child, 0x4)
    GT_MEMBER(Ptr<Object_0886BD50_child_table>, child_table, 0x0);
};

GT_STRUCT(Object_0886BD50_child_table, 0x18) {
    GT_STRUCT_BEGIN(Object_0886BD50_child_table, 0x18)
    GT_MEMBER(u32, update_function, 0x14);
};

GT_STRUCT(Object_0886BD50_table, 0x20) {
    GT_STRUCT_BEGIN(Object_0886BD50_table, 0x20)
    GT_MEMBER(u32, clock_callback, 0x1c);
};

GT_STRUCT(Object_0886BF44_next, 0xc) {
    GT_STRUCT_BEGIN(Object_0886BF44_next, 0xc)
    GT_MEMBER(Ptr<Object_0886AB7C>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886BF44_next>, next, 0x8);
};

GT_STRUCT(Object_0886C0C4, 0x8) {
    GT_STRUCT_BEGIN(Object_0886C0C4, 0x8)
    GT_MEMBER(Ptr<Object_0886C0C4_holder>, holder, 0x4);
};

GT_STRUCT(Object_0886C0C4_holder, 0x70) {
    GT_STRUCT_BEGIN(Object_0886C0C4_holder, 0x70)
    GT_MEMBER(Ptr<Object_0886C0C4_node>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088B0754>, owner, 0x6c);
};

GT_STRUCT(Object_0886C0C4_node, 0xc) {
    GT_STRUCT_BEGIN(Object_0886C0C4_node, 0xc)
    GT_MEMBER(Ptr<Object_0886C0C4_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886C0C4_node>, next, 0x8);
};

GT_STRUCT(Object_0886C0C4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C0C4_object, 0x4)
    GT_MEMBER(Ptr<Object_0886C0C4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886C0C4_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_0886C0C4_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0886C12C_child, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C12C_child, 0x4)
    GT_MEMBER(Ptr<Object_0886C12C_child_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886C12C_child_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0886C12C_child_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0886C12C_fourth, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C12C_fourth, 0x4)
    GT_MEMBER(Ptr<Object_0886C12C_fourth_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886C12C_fourth_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_0886C12C_fourth_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_0886C12C_head, 0xc) {
    GT_STRUCT_BEGIN(Object_0886C12C_head, 0xc)
    GT_MEMBER(Ptr<Object_0886C12C_listener>, listener, 0x0);
    GT_MEMBER(Ptr<Object_0886C12C_head>, next, 0x8);
};

GT_STRUCT(Object_0886C12C_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C12C_listener, 0x4)
    GT_MEMBER(Ptr<Object_0886C12C_listener_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886C12C_listener_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0886C12C_listener_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0886C12C_second, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C12C_second, 0x4)
    GT_MEMBER(Ptr<Object_0886C12C_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886C12C_second_0, 0x18) {
    GT_STRUCT_BEGIN(Object_0886C12C_second_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886C12C_third, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C12C_third, 0x4)
    GT_MEMBER(Ptr<Object_0886C12C_third_0>, method_table, 0x0);
};

GT_STRUCT(Object_0886C12C_third_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_0886C12C_third_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0886C3A4, 0x8) {
    GT_STRUCT_BEGIN(Object_0886C3A4, 0x8)
    GT_MEMBER(Ptr<Object_0886C3A4_s0>, block, 0x4);
};

GT_STRUCT(Object_0886C3A4_s0, 0x1f4) {
    GT_STRUCT_BEGIN(Object_0886C3A4_s0, 0x1f4)
    GT_MEMBER(Object_08B93D94[1], node, 0x0);
};

GT_STRUCT(Object_0886C44C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886C44C, 0x8)
    GT_MEMBER(Ptr<Object_0886C44C_owner>, owner, 0x4);
};

GT_STRUCT(Object_0886C44C_owner, 0x218) {
    GT_STRUCT_BEGIN(Object_0886C44C_owner, 0x218)
    GT_MEMBER(Object_08B93AB0, string_tree, 0x1c4);
    GT_MEMBER(Object_0896BF44, string_map, 0x1f4);
};

GT_STRUCT(Object_0886C44C_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C44C_shorter, 0x4)
    GT_MEMBER(u32, common, 0x0);
};

GT_STRUCT(Object_0886C638_inserted, 0x18) {
    GT_STRUCT_BEGIN(Object_0886C638_inserted, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886C74C, 0x8) {
    GT_STRUCT_BEGIN(Object_0886C74C, 0x8)
    GT_MEMBER(Ptr<Object_0886C74C_base>, base, 0x4);
};

GT_STRUCT(Object_0886C74C_base, 0x20c) {
    GT_STRUCT_BEGIN(Object_0886C74C_base, 0x20c)
    GT_MEMBER(Object_08B95120, block, 0x1f4);
};

GT_STRUCT(Object_0886C798, 0x4) {
    GT_STRUCT_BEGIN(Object_0886C798, 0x4)
    GT_MEMBER(u32, text, 0x0);
};

GT_STRUCT(Object_0886C92C_comma, 0x0) {
    GT_STRUCT_BEGIN(Object_0886C92C_comma, 0x0)
};

GT_STRUCT(Object_0886CB54, 0x8) {
    GT_STRUCT_BEGIN(Object_0886CB54, 0x8)
    GT_MEMBER(Ptr<Object_0886CB54_tree>, tree, 0x4);
};

GT_STRUCT(Object_0886CB54_node, 0x15) {
    GT_STRUCT_BEGIN(Object_0886CB54_node, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_0886CB54_tree, 0x1f8) {
    GT_STRUCT_BEGIN(Object_0886CB54_tree, 0x1f8)
    GT_MEMBER(Object_089BA6E8_2, owner, 0x1dc);
};

GT_STRUCT(Object_0886CBE8_dot, 0x0) {
    GT_STRUCT_BEGIN(Object_0886CBE8_dot, 0x0)
};

GT_STRUCT(Object_0886CBE8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0886CBE8_object, 0x4)
    GT_MEMBER(Ptr<Object_0886CBE8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_0886CBE8_vtable, 0x2c) {
    GT_STRUCT_BEGIN(Object_0886CBE8_vtable, 0x2c)
    GT_MEMBER(u32, method, 0x28);
};

GT_STRUCT(Object_0886CE44_text, 0xe) {
    GT_STRUCT_BEGIN(Object_0886CE44_text, 0xe)
    GT_MEMBER(u8, first_text_byte, 0x0);
    GT_MEMBER(u8, second_text_byte, 0x1);
    GT_MEMBER(u8, third_text_byte, 0x2);
    GT_MEMBER(u8, fourth_text_byte, 0x3);
    GT_MEMBER(u8, thirteenth_text_byte, 0xc);
    GT_MEMBER(u8, fourteenth_text_byte, 0xd);
};

GT_STRUCT(Object_0886D0CC_second_block, 0x0) {
    GT_STRUCT_BEGIN(Object_0886D0CC_second_block, 0x0)
};

GT_STRUCT(Object_0886DE00, 0x78) {
    GT_STRUCT_BEGIN(Object_0886DE00, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886AF24>, handler, 0x1c);
    GT_MEMBER(Object_0887C5A4, f64, 0x64);
    GT_MEMBER(Ptr<Object_08871338>, child, 0x70);
    GT_MEMBER(Ptr<Object_08B95540>, owner, 0x74);
};

GT_STRUCT(Object_0886DF90, 0x74) {
    GT_STRUCT_BEGIN(Object_0886DF90, 0x74)
    GT_MEMBER(Ptr<Object_0886DF90_70>, child, 0x70);
};

GT_STRUCT(Object_0886DF90_70, 0x3c) {
    GT_STRUCT_BEGIN(Object_0886DF90_70, 0x3c)
    GT_MEMBER(Object_0886AAA4_1, f28, 0x28);
};

GT_STRUCT(Object_0886E008, 0x74) {
    GT_STRUCT_BEGIN(Object_0886E008, 0x74)
    GT_MEMBER(Ptr<Object_0886E008_70>, child, 0x70);
};

GT_STRUCT(Object_0886E008_70, 0x3c) {
    GT_STRUCT_BEGIN(Object_0886E008_70, 0x3c)
    GT_MEMBER(Object_0886AAA4_1, f28, 0x28);
};

GT_STRUCT(Object_0886E088, 0x74) {
    GT_STRUCT_BEGIN(Object_0886E088, 0x74)
    GT_MEMBER(Ptr<Object_08871568>, child, 0x70);
};

GT_STRUCT(Object_0886E0E0_given, 0x0) {
    GT_STRUCT_BEGIN(Object_0886E0E0_given, 0x0)
};

GT_STRUCT(Object_0886E978, 0x141) {
    GT_STRUCT_BEGIN(Object_0886E978, 0x141)
    GT_MEMBER(u8, f140, 0x140);
};

GT_STRUCT(Object_0886E980, 0x78) {
    GT_STRUCT_BEGIN(Object_0886E980, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886AF24>, message_handler, 0x1c);
    GT_MEMBER(Object_0887C5A4, f64, 0x64);
    GT_MEMBER(Ptr<Object_08872150>, child, 0x70);
    GT_MEMBER(Ptr<u32>, shared, 0x74);
};

GT_STRUCT(Object_0886E9FC_vtable, 0x2c) {
    GT_STRUCT_BEGIN(Object_0886E9FC_vtable, 0x2c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_0886EBD0, 0x74) {
    GT_STRUCT_BEGIN(Object_0886EBD0, 0x74)
    GT_MEMBER(Ptr<Object_08872150>, child, 0x70);
};

GT_STRUCT(Object_0886ECD4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0886ECD4_1, 0x4)
    GT_MEMBER(Ptr<Object_0886ECD4_table>, table, 0x0);
};

GT_STRUCT(Object_0886ECD4_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0886ECD4_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_0886F0E0, 0x144) {
    GT_STRUCT_BEGIN(Object_0886F0E0, 0x144)
    GT_MEMBER(Object_08872834_1, view_matrix, 0xc);
    GT_MEMBER(Ptr<Object_08872834>, f5C, 0x5c);
    GT_MEMBER(Ptr<u8>, f130, 0x130);
    GT_MEMBER(u8, f140, 0x140);
};

GT_STRUCT(Object_0886F1B4, 0x74) {
    GT_STRUCT_BEGIN(Object_0886F1B4, 0x74)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_0886F0E0>, f70, 0x70);
};

GT_STRUCT(Object_0886F450, 0x74) {
    GT_STRUCT_BEGIN(Object_0886F450, 0x74)
    GT_MEMBER(Ptr<Object_0886F450_70>, owner, 0x70);
};

GT_STRUCT(Object_0886F450_70, 0x140) {
    GT_STRUCT_BEGIN(Object_0886F450_70, 0x140)
    GT_MEMBER(Object_08AF322C, f90, 0x90);
    GT_MEMBER(Object_089F09EC_1, f130, 0x130);
    GT_MEMBER(float, f13C, 0x13c);
};

GT_STRUCT(Object_0886F824, 0x14) {
    GT_STRUCT_BEGIN(Object_0886F824, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

}  // namespace gt::game
