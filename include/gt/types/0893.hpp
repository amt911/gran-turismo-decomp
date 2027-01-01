// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089302D0, 0xc) {
    GT_STRUCT_BEGIN(Object_089302D0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08930338_2, 0x48) {
    GT_STRUCT_BEGIN(Object_08930338_2, 0x48)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_089304D0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089304D0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089306DC_primary, 0x4) {
    GT_STRUCT_BEGIN(Object_089306DC_primary, 0x4)
    GT_MEMBER(Ptr<Object_089382B0>, database, 0x0);
};

GT_STRUCT(Object_089306DC_secondary, 0x4) {
    GT_STRUCT_BEGIN(Object_089306DC_secondary, 0x4)
    GT_MEMBER(Ptr<Object_08937DE8>, database, 0x0);
};

GT_STRUCT(Object_089306DC_source, 0x0) {
    GT_STRUCT_BEGIN(Object_089306DC_source, 0x0)
};

GT_STRUCT(Object_08930888_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08930888_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08930A28_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08930A28_2, 0xc)
    GT_MEMBER(u32, name_index, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, short_name_index, 0x8);
};

GT_STRUCT(Object_08930A9C_table, 0x1f4) {
    GT_STRUCT_BEGIN(Object_08930A9C_table, 0x1f4)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1f0);
};

GT_STRUCT(Object_08930F8C, 0x8) {
    GT_STRUCT_BEGIN(Object_08930F8C, 0x8)
    GT_MEMBER(Ptr<Object_08931900_record>, record, 0x4);
};

GT_STRUCT(Object_08931044_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08931044_answer, 0x8)
    GT_MEMBER(u32, entry_count, 0x4);
};

GT_STRUCT(Object_08931044_found, 0x8) {
    GT_STRUCT_BEGIN(Object_08931044_found, 0x8)
    GT_MEMBER(Ptr<Object_08931044_answer>, f4, 0x4);
};

GT_STRUCT(Object_089310A0_record, 0x8) {
    GT_STRUCT_BEGIN(Object_089310A0_record, 0x8)
    GT_MEMBER(Ptr<Object_089310A0_table>, table, 0x4);
};

GT_STRUCT(Object_089310A0_strings, 0x8) {
    GT_STRUCT_BEGIN(Object_089310A0_strings, 0x8)
    GT_MEMBER(u8[1], string_data, 0x2);
};

GT_STRUCT(Object_089310A0_table, 0x18) {
    GT_STRUCT_BEGIN(Object_089310A0_table, 0x18)
    GT_MEMBER(u32, string_index, 0x4);
    GT_MEMBER(Object_089310A0_strings[1], f10, 0x10);
};

GT_STRUCT(Object_089311CC_answer, 0x0) {
    GT_STRUCT_BEGIN(Object_089311CC_answer, 0x0)
};

GT_STRUCT(Object_089311EC_owner, 0x1f4) {
    GT_STRUCT_BEGIN(Object_089311EC_owner, 0x1f4)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1f0);
};

GT_STRUCT(Object_089312B0_manager, 0x1f0) {
    GT_STRUCT_BEGIN(Object_089312B0_manager, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_08931350_r5, 0x1f0) {
    GT_STRUCT_BEGIN(Object_08931350_r5, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_089313D0_1, 0x50) {
    GT_STRUCT_BEGIN(Object_089313D0_1, 0x50)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(u8, f49, 0x49);
    GT_MEMBER(u8, f4A, 0x4a);
    GT_MEMBER(u8, f4B, 0x4b);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(u16, f4E, 0x4e);
};

GT_STRUCT(Object_089313D0_current, 0x1f0) {
    GT_STRUCT_BEGIN(Object_089313D0_current, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_0893156C, 0x8) {
    GT_STRUCT_BEGIN(Object_0893156C, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0893156C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0893156C_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08931694, 0x8) {
    GT_STRUCT_BEGIN(Object_08931694, 0x8)
    GT_MEMBER(Ptr<Object_08931694_inner>, inner, 0x4);
};

GT_STRUCT(Object_08931694_inner, 0x8b) {
    GT_STRUCT_BEGIN(Object_08931694_inner, 0x8b)
    GT_MEMBER(u8, f8A, 0x8a);
};

GT_STRUCT(Object_089316A0, 0x8) {
    GT_STRUCT_BEGIN(Object_089316A0, 0x8)
    GT_MEMBER(Ptr<Object_089316A0_inner>, inner, 0x4);
};

GT_STRUCT(Object_089316A0_inner, 0x8c) {
    GT_STRUCT_BEGIN(Object_089316A0_inner, 0x8c)
    GT_MEMBER(u8, f8B, 0x8b);
};

GT_STRUCT(Object_089316AC, 0x8) {
    GT_STRUCT_BEGIN(Object_089316AC, 0x8)
    GT_MEMBER(Ptr<Object_089316AC_inner>, inner, 0x4);
};

GT_STRUCT(Object_089316AC_inner, 0x8d) {
    GT_STRUCT_BEGIN(Object_089316AC_inner, 0x8d)
    GT_MEMBER(u8, f8C, 0x8c);
};

GT_STRUCT(Object_089316B8, 0x8) {
    GT_STRUCT_BEGIN(Object_089316B8, 0x8)
    GT_MEMBER(Ptr<Object_089316B8_inner>, inner, 0x4);
};

GT_STRUCT(Object_089316B8_inner, 0x8e) {
    GT_STRUCT_BEGIN(Object_089316B8_inner, 0x8e)
    GT_MEMBER(u8, f8D, 0x8d);
};

GT_STRUCT(Object_089316C4, 0x8) {
    GT_STRUCT_BEGIN(Object_089316C4, 0x8)
    GT_MEMBER(Ptr<Object_089316C4_inner>, f4, 0x4);
};

GT_STRUCT(Object_089316C4_inner, 0x8f) {
    GT_STRUCT_BEGIN(Object_089316C4_inner, 0x8f)
    GT_MEMBER(u8, f8E, 0x8e);
};

GT_STRUCT(Object_089316D0, 0x18) {
    GT_STRUCT_BEGIN(Object_089316D0, 0x18)
    GT_MEMBER(Ptr<Object_089316D0_kept_v1>, inner, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089316D0_kept_v1, 0x7a) {
    GT_STRUCT_BEGIN(Object_089316D0_kept_v1, 0x7a)
    GT_MEMBER(s16[32], f38, 0x38);
    GT_MEMBER(u8[1], f78, 0x78);
};

GT_STRUCT(Object_089316DC, 0x8) {
    GT_STRUCT_BEGIN(Object_089316DC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089316E8, 0x8) {
    GT_STRUCT_BEGIN(Object_089316E8, 0x8)
    GT_MEMBER(Ptr<Object_089316E8_inner>, f4, 0x4);
};

GT_STRUCT(Object_089316E8_inner, 0x90) {
    GT_STRUCT_BEGIN(Object_089316E8_inner, 0x90)
    GT_MEMBER(u8, f8F, 0x8f);
};

GT_STRUCT(Object_08931700, 0x8) {
    GT_STRUCT_BEGIN(Object_08931700, 0x8)
    GT_MEMBER(Ptr<Object_08931700_inner>, f4, 0x4);
};

GT_STRUCT(Object_08931700_inner, 0x92) {
    GT_STRUCT_BEGIN(Object_08931700_inner, 0x92)
    GT_MEMBER(u8, f91, 0x91);
};

GT_STRUCT(Object_08931724, 0x8) {
    GT_STRUCT_BEGIN(Object_08931724, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931730, 0x8) {
    GT_STRUCT_BEGIN(Object_08931730, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0893173C, 0x8) {
    GT_STRUCT_BEGIN(Object_0893173C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931748, 0x8) {
    GT_STRUCT_BEGIN(Object_08931748, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931754, 0x8) {
    GT_STRUCT_BEGIN(Object_08931754, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931760, 0x8) {
    GT_STRUCT_BEGIN(Object_08931760, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0893176C, 0x8) {
    GT_STRUCT_BEGIN(Object_0893176C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931778, 0x8) {
    GT_STRUCT_BEGIN(Object_08931778, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931784, 0x8) {
    GT_STRUCT_BEGIN(Object_08931784, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0893179C, 0x8) {
    GT_STRUCT_BEGIN(Object_0893179C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089317A8, 0x8) {
    GT_STRUCT_BEGIN(Object_089317A8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089317B4, 0x8) {
    GT_STRUCT_BEGIN(Object_089317B4, 0x8)
    GT_MEMBER(Ptr<Object_089317B4_inner>, f4, 0x4);
};

GT_STRUCT(Object_089317B4_inner, 0x64) {
    GT_STRUCT_BEGIN(Object_089317B4_inner, 0x64)
    GT_MEMBER(u8, f63, 0x63);
};

GT_STRUCT(Object_089317C0, 0x8) {
    GT_STRUCT_BEGIN(Object_089317C0, 0x8)
    GT_MEMBER(Ptr<Object_089317C0_inner>, f4, 0x4);
};

GT_STRUCT(Object_089317C0_inner, 0x65) {
    GT_STRUCT_BEGIN(Object_089317C0_inner, 0x65)
    GT_MEMBER(u8, f64, 0x64);
};

GT_STRUCT(Object_089317CC, 0x8) {
    GT_STRUCT_BEGIN(Object_089317CC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089317D8, 0x8) {
    GT_STRUCT_BEGIN(Object_089317D8, 0x8)
    GT_MEMBER(Ptr<Object_089317D8_inner>, f4, 0x4);
};

GT_STRUCT(Object_089317D8_inner, 0x67) {
    GT_STRUCT_BEGIN(Object_089317D8_inner, 0x67)
    GT_MEMBER(u8, f66, 0x66);
};

GT_STRUCT(Object_089317E4, 0x8) {
    GT_STRUCT_BEGIN(Object_089317E4, 0x8)
    GT_MEMBER(Ptr<Object_089317E4_inner>, f4, 0x4);
};

GT_STRUCT(Object_089317E4_inner, 0x68) {
    GT_STRUCT_BEGIN(Object_089317E4_inner, 0x68)
    GT_MEMBER(u8, f67, 0x67);
};

GT_STRUCT(Object_089317F0, 0x8) {
    GT_STRUCT_BEGIN(Object_089317F0, 0x8)
    GT_MEMBER(Ptr<Object_089317F0_inner>, f4, 0x4);
};

GT_STRUCT(Object_089317F0_inner, 0x69) {
    GT_STRUCT_BEGIN(Object_089317F0_inner, 0x69)
    GT_MEMBER(u8, f68, 0x68);
};

GT_STRUCT(Object_089317FC, 0x8) {
    GT_STRUCT_BEGIN(Object_089317FC, 0x8)
    GT_MEMBER(Ptr<Object_089317FC_inner>, f4, 0x4);
};

GT_STRUCT(Object_089317FC_inner, 0x6a) {
    GT_STRUCT_BEGIN(Object_089317FC_inner, 0x6a)
    GT_MEMBER(u8, f69, 0x69);
};

GT_STRUCT(Object_08931808, 0x8) {
    GT_STRUCT_BEGIN(Object_08931808, 0x8)
    GT_MEMBER(Ptr<Object_08931808_inner>, f4, 0x4);
};

GT_STRUCT(Object_08931808_inner, 0x6b) {
    GT_STRUCT_BEGIN(Object_08931808_inner, 0x6b)
    GT_MEMBER(u8, f6A, 0x6a);
};

GT_STRUCT(Object_08931814, 0x8) {
    GT_STRUCT_BEGIN(Object_08931814, 0x8)
    GT_MEMBER(Ptr<Object_08931814_inner>, f4, 0x4);
};

GT_STRUCT(Object_08931814_inner, 0x6c) {
    GT_STRUCT_BEGIN(Object_08931814_inner, 0x6c)
    GT_MEMBER(u8, f6B, 0x6b);
};

GT_STRUCT(Object_08931820, 0x8) {
    GT_STRUCT_BEGIN(Object_08931820, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0893182C, 0x8) {
    GT_STRUCT_BEGIN(Object_0893182C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931838, 0x8) {
    GT_STRUCT_BEGIN(Object_08931838, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931844, 0x8) {
    GT_STRUCT_BEGIN(Object_08931844, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931850, 0x8) {
    GT_STRUCT_BEGIN(Object_08931850, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0893185C, 0x8) {
    GT_STRUCT_BEGIN(Object_0893185C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08931868, 0x8) {
    GT_STRUCT_BEGIN(Object_08931868, 0x8)
    GT_MEMBER(Ptr<Object_08931868_object>, f4, 0x4);
};

GT_STRUCT(Object_08931868_object, 0x38) {
    GT_STRUCT_BEGIN(Object_08931868_object, 0x38)
    GT_MEMBER(s16, f36, 0x36);
};

GT_STRUCT(Object_08931888, 0x8) {
    GT_STRUCT_BEGIN(Object_08931888, 0x8)
    GT_MEMBER(Ptr<Object_08931888_inner>, f4, 0x4);
};

GT_STRUCT(Object_08931888_inner, 0x5d) {
    GT_STRUCT_BEGIN(Object_08931888_inner, 0x5d)
    GT_MEMBER(u8, f5C, 0x5c);
};

GT_STRUCT(Object_08931894, 0x8) {
    GT_STRUCT_BEGIN(Object_08931894, 0x8)
    GT_MEMBER(Ptr<Object_08931894_inner>, f4, 0x4);
};

GT_STRUCT(Object_08931894_inner, 0x5e) {
    GT_STRUCT_BEGIN(Object_08931894_inner, 0x5e)
    GT_MEMBER(u8, f5D, 0x5d);
};

GT_STRUCT(Object_089318A0, 0x8) {
    GT_STRUCT_BEGIN(Object_089318A0, 0x8)
    GT_MEMBER(Ptr<Object_089318A0_inner>, f4, 0x4);
};

GT_STRUCT(Object_089318A0_inner, 0x60) {
    GT_STRUCT_BEGIN(Object_089318A0_inner, 0x60)
    GT_MEMBER(u8, f5F, 0x5f);
};

GT_STRUCT(Object_089318AC, 0x8) {
    GT_STRUCT_BEGIN(Object_089318AC, 0x8)
    GT_MEMBER(Ptr<Object_089318AC_inner>, f4, 0x4);
};

GT_STRUCT(Object_089318AC_inner, 0x61) {
    GT_STRUCT_BEGIN(Object_089318AC_inner, 0x61)
    GT_MEMBER(u8, f60, 0x60);
};

GT_STRUCT(Object_089318B8, 0x8) {
    GT_STRUCT_BEGIN(Object_089318B8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089318C4, 0x8) {
    GT_STRUCT_BEGIN(Object_089318C4, 0x8)
    GT_MEMBER(Ptr<Object_089318C4_record>, f4, 0x4);
};

GT_STRUCT(Object_089318C4_record, 0x8a) {
    GT_STRUCT_BEGIN(Object_089318C4_record, 0x8a)
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_089318DC, 0x8) {
    GT_STRUCT_BEGIN(Object_089318DC, 0x8)
    GT_MEMBER(Ptr<Object_089318DC_record>, f4, 0x4);
};

GT_STRUCT(Object_089318DC_record, 0x5f) {
    GT_STRUCT_BEGIN(Object_089318DC_record, 0x5f)
    GT_MEMBER(u8, f5E, 0x5e);
};

GT_STRUCT(Object_089318F4, 0x8) {
    GT_STRUCT_BEGIN(Object_089318F4, 0x8)
    GT_MEMBER(Ptr<Object_089318F4_object>, f4, 0x4);
};

GT_STRUCT(Object_089318F4_object, 0x89) {
    GT_STRUCT_BEGIN(Object_089318F4_object, 0x89)
    GT_MEMBER(s8, f88, 0x88);
};

GT_STRUCT(Object_08931900_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08931900_record, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08931910, 0x10) {
    GT_STRUCT_BEGIN(Object_08931910, 0x10)
    GT_MEMBER(u32, second_id_low, 0x8);
    GT_MEMBER(u32, second_id_high, 0xc);
};

GT_STRUCT(Object_08931940, 0x18) {
    GT_STRUCT_BEGIN(Object_08931940, 0x18)
    GT_MEMBER(u32, third_id_low, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08931990, 0x8) {
    GT_STRUCT_BEGIN(Object_08931990, 0x8)
    GT_MEMBER(Ptr<Object_08931990_4>, f4, 0x4);
};

GT_STRUCT(Object_08931990_4, 0x18) {
    GT_STRUCT_BEGIN(Object_08931990_4, 0x18)
    GT_MEMBER(u16[1], f16, 0x16);
};

GT_STRUCT(Object_089319C8, 0x8) {
    GT_STRUCT_BEGIN(Object_089319C8, 0x8)
    GT_MEMBER(Ptr<Object_089319C8_record>, f4, 0x4);
};

GT_STRUCT(Object_089319C8_record, 0x74) {
    GT_STRUCT_BEGIN(Object_089319C8_record, 0x74)
    GT_MEMBER(u16, millis, 0x10);
    GT_MEMBER(u8, minutes, 0x72);
    GT_MEMBER(u8, seconds, 0x73);
};

GT_STRUCT(Object_08931A04, 0x8) {
    GT_STRUCT_BEGIN(Object_08931A04, 0x8)
    GT_MEMBER(Ptr<Object_08931A04_record>, f4, 0x4);
};

GT_STRUCT(Object_08931A04_record, 0x76) {
    GT_STRUCT_BEGIN(Object_08931A04_record, 0x76)
    GT_MEMBER(u16, millis, 0x12);
    GT_MEMBER(u8, minutes, 0x74);
    GT_MEMBER(u8, f75, 0x75);
};

GT_STRUCT(Object_08931A40, 0x8) {
    GT_STRUCT_BEGIN(Object_08931A40, 0x8)
    GT_MEMBER(Ptr<Object_08931A40_record>, f4, 0x4);
};

GT_STRUCT(Object_08931A40_record, 0x78) {
    GT_STRUCT_BEGIN(Object_08931A40_record, 0x78)
    GT_MEMBER(u16, millis, 0x14);
    GT_MEMBER(u8, minutes, 0x76);
    GT_MEMBER(u8, seconds, 0x77);
};

GT_STRUCT(Object_08931A7C, 0x18) {
    GT_STRUCT_BEGIN(Object_08931A7C, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08931BB8_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08931BB8_block, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08932100_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08932100_entry, 0x10)
    GT_MEMBER(u32, first_pair_low, 0x8);
    GT_MEMBER(u32, first_pair_high, 0xc);
};

GT_STRUCT(Object_08932248, 0x18) {
    GT_STRUCT_BEGIN(Object_08932248, 0x18)
    GT_MEMBER(u32, record_id_low, 0x10);
    GT_MEMBER(u32, record_id_high, 0x14);
};

GT_STRUCT(Object_08932248_again, 0x1f0) {
    GT_STRUCT_BEGIN(Object_08932248_again, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, f1EC, 0x1ec);
};

GT_STRUCT(Object_089324DC, 0x155) {
    GT_STRUCT_BEGIN(Object_089324DC, 0x155)
    GT_MEMBER(u8, f153, 0x153);
    GT_MEMBER(u8, f154, 0x154);
};

GT_STRUCT(Object_08932528, 0x8) {
    GT_STRUCT_BEGIN(Object_08932528, 0x8)
    GT_MEMBER(u32, first_id_low, 0x0);
    GT_MEMBER(u32, first_id_high, 0x4);
};

GT_STRUCT(Object_08932564, 0x10) {
    GT_STRUCT_BEGIN(Object_08932564, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08932598, 0x48) {
    GT_STRUCT_BEGIN(Object_08932598, 0x48)
    GT_MEMBER(u32, key_low, 0x40);
    GT_MEMBER(u32, key_high, 0x44);
};

GT_STRUCT(Object_089325E0, 0x48) {
    GT_STRUCT_BEGIN(Object_089325E0, 0x48)
    GT_MEMBER(u32, key_a, 0x40);
    GT_MEMBER(u32, key_b, 0x44);
};

GT_STRUCT(Object_08932644, 0x48) {
    GT_STRUCT_BEGIN(Object_08932644, 0x48)
    GT_MEMBER(u32, second_key, 0x40);
    GT_MEMBER(u32, third_key, 0x44);
};

GT_STRUCT(Object_08932688, 0x48) {
    GT_STRUCT_BEGIN(Object_08932688, 0x48)
    GT_MEMBER(u32, key_low, 0x40);
    GT_MEMBER(u32, key_high, 0x44);
};

GT_STRUCT(Object_089326F4, 0x48) {
    GT_STRUCT_BEGIN(Object_089326F4, 0x48)
    GT_MEMBER(u32, second_key, 0x40);
    GT_MEMBER(u32, third_key, 0x44);
};

GT_STRUCT(Object_08932730, 0x8) {
    GT_STRUCT_BEGIN(Object_08932730, 0x8)
    GT_MEMBER(u32, database_id_low, 0x0);
    GT_MEMBER(u32, database_id_high, 0x4);
};

GT_STRUCT(Object_0893273C, 0x8) {
    GT_STRUCT_BEGIN(Object_0893273C, 0x8)
    GT_MEMBER(u32, database_id_low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08932790, 0x11) {
    GT_STRUCT_BEGIN(Object_08932790, 0x11)
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_089327A0, 0x11) {
    GT_STRUCT_BEGIN(Object_089327A0, 0x11)
    GT_MEMBER(s8, selector, 0x10);
};

GT_STRUCT(Object_089327DC, 0x30) {
    GT_STRUCT_BEGIN(Object_089327DC, 0x30)
    GT_MEMBER(u32, first_halfword_low, 0x28);
    GT_MEMBER(u32, first_halfword_high, 0x2c);
};

GT_STRUCT(Object_08932818, 0x30) {
    GT_STRUCT_BEGIN(Object_08932818, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, second_halfword_high, 0x2c);
};

GT_STRUCT(Object_08932854, 0x80) {
    GT_STRUCT_BEGIN(Object_08932854, 0x80)
    GT_MEMBER(u32, fourth_halfword_low, 0x78);
    GT_MEMBER(u32, fourth_halfword_high, 0x7c);
};

GT_STRUCT(Object_08932890, 0x40) {
    GT_STRUCT_BEGIN(Object_08932890, 0x40)
    GT_MEMBER(u32, key_a, 0x38);
    GT_MEMBER(u32, key_b, 0x3c);
};

GT_STRUCT(Object_089328CC, 0x40) {
    GT_STRUCT_BEGIN(Object_089328CC, 0x40)
    GT_MEMBER(u32, key_low, 0x38);
    GT_MEMBER(u32, key_high, 0x3c);
};

GT_STRUCT(Object_08932908, 0x30) {
    GT_STRUCT_BEGIN(Object_08932908, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08932944, 0x40) {
    GT_STRUCT_BEGIN(Object_08932944, 0x40)
    GT_MEMBER(u32, key_a, 0x38);
    GT_MEMBER(u32, key_b, 0x3c);
};

GT_STRUCT(Object_08932988, 0x38) {
    GT_STRUCT_BEGIN(Object_08932988, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_089329E0, 0x38) {
    GT_STRUCT_BEGIN(Object_089329E0, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, key_high, 0x34);
};

GT_STRUCT(Object_08932A38, 0x30) {
    GT_STRUCT_BEGIN(Object_08932A38, 0x30)
    GT_MEMBER(u32, key_low, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08932A74, 0x30) {
    GT_STRUCT_BEGIN(Object_08932A74, 0x30)
    GT_MEMBER(u32, key_low, 0x28);
    GT_MEMBER(u32, key_high, 0x2c);
};

GT_STRUCT(Object_08932AB0, 0x80) {
    GT_STRUCT_BEGIN(Object_08932AB0, 0x80)
    GT_MEMBER(u32, key_low, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08932AEC, 0x30) {
    GT_STRUCT_BEGIN(Object_08932AEC, 0x30)
    GT_MEMBER(u32, key_low, 0x28);
    GT_MEMBER(u32, key_high, 0x2c);
};

GT_STRUCT(Object_08932B28, 0x38) {
    GT_STRUCT_BEGIN(Object_08932B28, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, key_high, 0x34);
};

GT_STRUCT(Object_08932B28_again, 0x1f0) {
    GT_STRUCT_BEGIN(Object_08932B28_again, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_08932B74, 0x48) {
    GT_STRUCT_BEGIN(Object_08932B74, 0x48)
    GT_MEMBER(u32, key_low, 0x40);
    GT_MEMBER(u32, key_high, 0x44);
};

GT_STRUCT(Object_08932B74_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08932B74_1, 0x4)
    GT_MEMBER(u32, byte_2c, 0x0);
};

GT_STRUCT(Object_08932B74_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08932B74_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089333A0, 0xb8) {
    GT_STRUCT_BEGIN(Object_089333A0, 0xb8)
    GT_MEMBER(u32, key_low, 0xb0);
    GT_MEMBER(u32, key_high, 0xb4);
};

GT_STRUCT(Object_08933580, 0x108) {
    GT_STRUCT_BEGIN(Object_08933580, 0x108)
    GT_MEMBER(u32, f100, 0x100);
    GT_MEMBER(u32, f104, 0x104);
};

GT_STRUCT(Object_089335E0, 0x15f) {
    GT_STRUCT_BEGIN(Object_089335E0, 0x15f)
    GT_MEMBER(u8, f15E, 0x15e);
};

GT_STRUCT(Object_08933844, 0xf0) {
    GT_STRUCT_BEGIN(Object_08933844, 0xf0)
    GT_MEMBER(u32, first_id_low, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
};

GT_STRUCT(Object_08933868, 0x100) {
    GT_STRUCT_BEGIN(Object_08933868, 0x100)
    GT_MEMBER(u32, second_id_low, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
};

GT_STRUCT(Object_0893388C_global, 0x4) {
    GT_STRUCT_BEGIN(Object_0893388C_global, 0x4)
    GT_MEMBER(u32, block, 0x0);
};

GT_STRUCT(Object_0893389C_session, 0xc8) {
    GT_STRUCT_BEGIN(Object_0893389C_session, 0xc8)
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_089338B0_session, 0xd0) {
    GT_STRUCT_BEGIN(Object_089338B0_session, 0xd0)
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_08934120, 0x158) {
    GT_STRUCT_BEGIN(Object_08934120, 0x158)
    GT_MEMBER(u32, key_low, 0x68);
    GT_MEMBER(u32, key_high, 0x6c);
    GT_MEMBER(u8, f155, 0x155);
};

GT_STRUCT(Object_089343A8, 0x8) {
    GT_STRUCT_BEGIN(Object_089343A8, 0x8)
    GT_MEMBER(u32, key_low, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
};

GT_STRUCT(Object_08934480, 0x48) {
    GT_STRUCT_BEGIN(Object_08934480, 0x48)
    GT_MEMBER(u32, key_low, 0x40);
    GT_MEMBER(u32, key_high, 0x44);
};

GT_STRUCT(Object_089344D8, 0x160) {
    GT_STRUCT_BEGIN(Object_089344D8, 0x160)
    GT_MEMBER(u32, key_low, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
    GT_MEMBER(u32, marker, 0xf0);
    GT_MEMBER(u8, f15E, 0x15e);
};

GT_STRUCT(Object_08934EC8, 0xf0) {
    GT_STRUCT_BEGIN(Object_08934EC8, 0xf0)
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
};

GT_STRUCT(Object_08934F68, 0x100) {
    GT_STRUCT_BEGIN(Object_08934F68, 0x100)
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
};

GT_STRUCT(Object_08935044, 0x68) {
    GT_STRUCT_BEGIN(Object_08935044, 0x68)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, key_high, 0x4);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_08935044_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_08935044_table, 0xd0)
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_08935C2C, 0x38) {
    GT_STRUCT_BEGIN(Object_08935C2C, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, key_high, 0x34);
};

GT_STRUCT(Object_08935D44_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08935D44_1, 0x0)
};

GT_STRUCT(Object_08935D44_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08935D44_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08935D44_holder, 0x1e0) {
    GT_STRUCT_BEGIN(Object_08935D44_holder, 0x1e0)
    GT_MEMBER(Ptr<Object_089382B0>, table, 0x1dc);
};

GT_STRUCT(Object_08935F44, 0x11) {
    GT_STRUCT_BEGIN(Object_08935F44, 0x11)
    GT_MEMBER(s8, f10, 0x10);
};

GT_STRUCT(Object_08935F88, 0x11) {
    GT_STRUCT_BEGIN(Object_08935F88, 0x11)
    GT_MEMBER(s8, f10, 0x10);
};

GT_STRUCT(Object_08935FC8, 0x30) {
    GT_STRUCT_BEGIN(Object_08935FC8, 0x30)
    GT_MEMBER(u32, key_low, 0x28);
    GT_MEMBER(u32, key_high, 0x2c);
};

GT_STRUCT(Object_08936154_manager, 0x1f0) {
    GT_STRUCT_BEGIN(Object_08936154_manager, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_08936238, 0x11) {
    GT_STRUCT_BEGIN(Object_08936238, 0x11)
    GT_MEMBER(s8, color_name, 0x10);
};

GT_STRUCT(Object_08936238_manager, 0x1f0) {
    GT_STRUCT_BEGIN(Object_08936238_manager, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, f1EC, 0x1ec);
};

GT_STRUCT(Object_0893628C, 0x38) {
    GT_STRUCT_BEGIN(Object_0893628C, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, key_high, 0x34);
};

GT_STRUCT(Object_0893628C_second, 0x1f0) {
    GT_STRUCT_BEGIN(Object_0893628C_second, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, f1EC, 0x1ec);
};

GT_STRUCT(Object_089362D8, 0x38) {
    GT_STRUCT_BEGIN(Object_089362D8, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, key_high, 0x34);
};

GT_STRUCT(Object_089362D8_second, 0x1f0) {
    GT_STRUCT_BEGIN(Object_089362D8_second, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_08936324, 0x38) {
    GT_STRUCT_BEGIN(Object_08936324, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08936324_second, 0x1f0) {
    GT_STRUCT_BEGIN(Object_08936324_second, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_08936370, 0x38) {
    GT_STRUCT_BEGIN(Object_08936370, 0x38)
    GT_MEMBER(u32, key_low, 0x30);
    GT_MEMBER(u32, key_high, 0x34);
};

GT_STRUCT(Object_08936370_again, 0x1f0) {
    GT_STRUCT_BEGIN(Object_08936370_again, 0x1f0)
    GT_MEMBER(Ptr<Object_08937B28>, string_table, 0x1ec);
};

GT_STRUCT(Object_089363BC_global, 0x4) {
    GT_STRUCT_BEGIN(Object_089363BC_global, 0x4)
    GT_MEMBER(Ptr<Object_0883A3D4_result>, f0, 0x0);
};

GT_STRUCT(Object_089363BC_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_089363BC_vtable, 0x8)
    GT_MEMBER(u32, destroy_method, 0x4);
};

GT_STRUCT(Object_0893641C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_0893641C_table, 0x8)
    GT_MEMBER(u32, first_key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08939F4C, 0x12c) {
    GT_STRUCT_BEGIN(Object_08939F4C, 0x12c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, entry_size, 0x4);
    GT_MEMBER(u32, entry_count, 0x8);
    GT_MEMBER(u32, entry_stride, 0xc);
    GT_MEMBER(u32, key_low, 0x10);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x14);
};

GT_STRUCT(Object_08938E50, 0x1cc) {
    GT_STRUCT_BEGIN(Object_08938E50, 0x1cc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08938F18_member>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08938EF0_answer>, entries, 0x8);
    GT_MEMBER(u32, entries_end, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, last, 0x18);
    GT_MEMBER(u32, secondary_buffer, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(Object_08939F4C, base, 0xa0);
};

GT_STRUCT(Object_089364AC, 0x3c0) {
    GT_STRUCT_BEGIN(Object_089364AC, 0x3c0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, previous_value, 0x4);
    GT_MEMBER(u32, index, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32[44], first_table, 0x8c);
    GT_MEMBER(u32[44], second_table, 0x13c);
    GT_MEMBER(Ptr<Object_08937B28>, first_extra, 0x1ec);
    GT_MEMBER(Ptr<Object_08937B28>, second_extra, 0x1f0);
    GT_MEMBER(Object_08938E50, f1F4, 0x1f4);
};

GT_STRUCT(Object_0893665C, 0x140) {
    GT_STRUCT_BEGIN(Object_0893665C, 0x140)
    GT_MEMBER(u32[1], handlers, 0x13c);
};

GT_STRUCT(Object_089366EC, 0x90) {
    GT_STRUCT_BEGIN(Object_089366EC, 0x90)
    GT_MEMBER(u32[1], f8C, 0x8c);
};

GT_STRUCT(Object_089366FC, 0xc) {
    GT_STRUCT_BEGIN(Object_089366FC, 0xc)
    GT_MEMBER(u32, table_mode_index, 0x8);
};

GT_STRUCT(Object_08936748, 0x49c) {
    GT_STRUCT_BEGIN(Object_08936748, 0x49c)
    GT_MEMBER(Object_08938E50, sub, 0x2d0);
};

GT_STRUCT(Object_08936748_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08936748_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08936748_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08936748_entry, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08936748_result_10, 0x10) {
    GT_STRUCT_BEGIN(Object_08936748_result_10, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08936748_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08936748_result, 0x20)
    GT_MEMBER(Object_08932100_entry[1], f0, 0x0);
    GT_MEMBER(Object_08936748_result_10[1], f10, 0x10);
};

GT_STRUCT(Object_08936A00, 0x1f4) {
    GT_STRUCT_BEGIN(Object_08936A00, 0x1f4)
    GT_MEMBER(u32, mode, 0x8);
    GT_MEMBER(u32[44], widgets, 0x8c);
    GT_MEMBER(u32[44], item_widgets, 0x13c);
    GT_MEMBER(Ptr<Object_08936A00_title>, title, 0x1f0);
};

GT_STRUCT(Object_08936A00_title, 0xc) {
    GT_STRUCT_BEGIN(Object_08936A00_title, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08936D20_initial, 0x8) {
    GT_STRUCT_BEGIN(Object_08936D20_initial, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08936DF4_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08936DF4_first, 0x4)
    GT_MEMBER(Ptr<Object_08936DF4_first_0>, f0, 0x0);
};

GT_STRUCT(Object_08936DF4_first_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08936DF4_first_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08936DF4_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08936DF4_second, 0x4)
    GT_MEMBER(Ptr<Object_08936DF4_second_0>, f0, 0x0);
};

GT_STRUCT(Object_08936DF4_second_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08936DF4_second_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08936ED0_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08936ED0_first, 0x4)
    GT_MEMBER(Ptr<Object_08936ED0_first_0>, f0, 0x0);
};

GT_STRUCT(Object_08936ED0_first_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08936ED0_first_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08936ED0_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08936ED0_second, 0x4)
    GT_MEMBER(Ptr<Object_08936ED0_second_0>, f0, 0x0);
};

GT_STRUCT(Object_08936ED0_second_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08936ED0_second_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08936FAC_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08936FAC_first, 0x4)
    GT_MEMBER(Ptr<Object_08936FAC_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08936FAC_first_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08936FAC_first_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08936FAC_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08936FAC_second, 0x4)
    GT_MEMBER(Ptr<Object_08936FAC_second_0>, f0, 0x0);
};

GT_STRUCT(Object_08936FAC_second_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08936FAC_second_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08937918, 0x3c0) {
    GT_STRUCT_BEGIN(Object_08937918, 0x3c0)
    GT_MEMBER(Object_08938E50, records, 0x1f4);
};

GT_STRUCT(Object_08937918_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08937918_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08937918_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08937918_record, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08937A60_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08937A60_entry, 0x8)
    GT_MEMBER(u32, name_id, 0x0);
    GT_MEMBER(u32, bit_index, 0x4);
};

GT_STRUCT(Object_08937B0C, 0x8) {
    GT_STRUCT_BEGIN(Object_08937B0C, 0x8)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08937B28, 0xc) {
    GT_STRUCT_BEGIN(Object_08937B28, 0xc)
    GT_MEMBER(Ptr<Object_08937B28_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08937B60_member>, string_table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08937B28_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08937B28_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08937B60_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08937B60_member, 0x14)
    GT_MEMBER(u32, string_count, 0x4);
    GT_MEMBER(u32[1], string_offsets, 0x10);
};

GT_STRUCT(Object_08937CA0, 0xc) {
    GT_STRUCT_BEGIN(Object_08937CA0, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08937D58, 0x8) {
    GT_STRUCT_BEGIN(Object_08937D58, 0x8)
    GT_MEMBER(Ptr<Object_08937D58_blob>, blob, 0x4);
};

GT_STRUCT(Object_08937D58_blob, 0x14) {
    GT_STRUCT_BEGIN(Object_08937D58_blob, 0x14)
    GT_MEMBER(u32, string_count, 0x4);
    GT_MEMBER(u32[1], f10, 0x10);
};

GT_STRUCT(Object_08937DCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08937DCC, 0x8)
    GT_MEMBER(Ptr<u32>, gtid_magic, 0x4);
};

GT_STRUCT(Object_08937DE8, 0xc) {
    GT_STRUCT_BEGIN(Object_08937DE8, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08937E20_member>, name_table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08937E20_member_10, 0x8) {
    GT_STRUCT_BEGIN(Object_08937E20_member_10, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08937E20_member, 0x18) {
    GT_STRUCT_BEGIN(Object_08937E20_member, 0x18)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Object_08937E20_member_10[1], entries, 0x10);
};

GT_STRUCT(Object_08937F60, 0xc) {
    GT_STRUCT_BEGIN(Object_08937F60, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08938088_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08938088_entry, 0x14)
    GT_MEMBER(u16, length_plus_one, 0x0);
};

GT_STRUCT(Object_089382B0, 0x154) {
    GT_STRUCT_BEGIN(Object_089382B0, 0x154)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08938AA4_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08938B0C_3>, records, 0x8);
    GT_MEMBER(Ptr<Object_08938AA4_base>, base, 0xc);
    GT_MEMBER(Ptr<Object_089382B0_header>, symbol_header, 0x10);
    GT_MEMBER(Ptr<Object_089383E4_entry>, entries, 0x14);
    GT_MEMBER(Ptr<Object_089382B0_row>, rows, 0x18);
    GT_MEMBER(Ptr<Object_089382B0_header>, chain, 0x1c);
    GT_MEMBER(u32, source_word, 0x20);
    GT_MEMBER(Ptr<Object_089382B0_header>, resource_base, 0x24);
    GT_MEMBER(Object_08939F4C, f28, 0x28);
};

GT_STRUCT(Object_089382B0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_089382B0_1, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, callback, 0x14);
};

GT_STRUCT(Object_089382B0_header, 0x8) {
    GT_STRUCT_BEGIN(Object_089382B0_header, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

GT_STRUCT(Object_089382B0_row, 0x8) {
    GT_STRUCT_BEGIN(Object_089382B0_row, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, symbol, 0x1);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089383E4_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_089383E4_entry, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_089386DC_result, 0x0) {
    GT_STRUCT_BEGIN(Object_089386DC_result, 0x0)
};

GT_STRUCT(Object_08938808_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08938808_1, 0x2)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(u8, bitmap, 0x1);
};

GT_STRUCT(Object_08938AA4_1_10, 0x8) {
    GT_STRUCT_BEGIN(Object_08938AA4_1_10, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08938AA4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08938AA4_1, 0x18)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u16, flags, 0x4);
    GT_MEMBER(u32, entry_count, 0x8);
    GT_MEMBER(u32, data_size, 0xc);
    GT_MEMBER(Object_08938AA4_1_10[1], entries, 0x10);
};

GT_STRUCT(Object_08938AA4_base, 0x210) {
    GT_STRUCT_BEGIN(Object_08938AA4_base, 0x210)
    GT_MEMBER(Object_089382B0_header[1], symbol_headers, 0x0);
    GT_MEMBER(Object_089383E4_entry[64], entries, 0x8);
    GT_MEMBER(Object_089382B0_row[1], rows, 0x208);
};

GT_STRUCT(Object_08938B0C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08938B0C_3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08938EF0_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08938EF0_answer, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08938F00, 0x1c) {
    GT_STRUCT_BEGIN(Object_08938F00, 0x1c)
    GT_MEMBER(Ptr<Object_08938F00_object>, f18, 0x18);
};

GT_STRUCT(Object_08938F00_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08938F00_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08938F0C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08938F0C, 0x1c)
    GT_MEMBER(Ptr<Object_08938F0C_object>, f18, 0x18);
};

GT_STRUCT(Object_08938F0C_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08938F0C_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08938F18_member, 0x28) {
    GT_STRUCT_BEGIN(Object_08938F18_member, 0x28)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, kind, 0xc);
    GT_MEMBER(u32, entry_index, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08938EF0_answer, entries, 0x20);
};

GT_STRUCT(Object_089391F4, 0x24) {
    GT_STRUCT_BEGIN(Object_089391F4, 0x24)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_0893923C, 0x14) {
    GT_STRUCT_BEGIN(Object_0893923C, 0x14)
    GT_MEMBER(Ptr<Object_08939370_entry>, byte_pair_table, 0x10);
};

GT_STRUCT(Object_08939370_entry, 0x2) {
    GT_STRUCT_BEGIN(Object_08939370_entry, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08939484, 0x24) {
    GT_STRUCT_BEGIN(Object_08939484, 0x24)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_089395C0, 0x20) {
    GT_STRUCT_BEGIN(Object_089395C0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08939898_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08939898_entry, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089398DC_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_089398DC_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08939DB8_given, 0xc) {
    GT_STRUCT_BEGIN(Object_08939DB8_given, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0893A13C_counter, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A13C_counter, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_0893A174_given, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A174_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893A174_given_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A174_given_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893A4AC_given, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A4AC_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893A4AC_given_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A4AC_given_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893A55C_given, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A55C_given, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893A6BC_record, 0xec) {
    GT_STRUCT_BEGIN(Object_0893A6BC_record, 0xec)
    GT_MEMBER(float, wheel_value, 0xe4);
    GT_MEMBER(u8, fE8, 0xe8);
    GT_MEMBER(u8, kind, 0xe9);
};

GT_STRUCT(Object_0893A764_record, 0xec) {
    GT_STRUCT_BEGIN(Object_0893A764_record, 0xec)
    GT_MEMBER(float, wheel_value, 0xd4);
    GT_MEMBER(u8, kind, 0xe9);
};

GT_STRUCT(Object_0893A854, 0x84) {
    GT_STRUCT_BEGIN(Object_0893A854, 0x84)
    GT_MEMBER(u32[4], x_values, 0x0);
    GT_MEMBER(u32[4], y_values, 0x10);
    GT_MEMBER(Object_0894161C, f20, 0x20);
    GT_MEMBER(u32[8], two_sided_x_values, 0x2c);
    GT_MEMBER(u32[8], two_sided_y_values, 0x4c);
    GT_MEMBER(Object_0894161C, f6C, 0x6c);
    GT_MEMBER(float, suspension_term_a, 0x78);
    GT_MEMBER(float, suspension_term_b, 0x7c);
    GT_MEMBER(float, suspension_term_c, 0x80);
};

GT_STRUCT(Object_0893A854_1, 0x28) {
    GT_STRUCT_BEGIN(Object_0893A854_1, 0x28)
    GT_MEMBER(u8, count, 0x1);
    GT_MEMBER(u8, first_count, 0x2);
    GT_MEMBER(u8, second_count, 0x3);
    GT_MEMBER(u8[4], x_curve, 0x4);
    GT_MEMBER(u8[12], f8, 0x8);
    GT_MEMBER(u8[4], two_sided_x_values, 0x14);
    GT_MEMBER(u8[8], two_sided_z_values, 0x18);
    GT_MEMBER(u8, suspension_a, 0x20);
    GT_MEMBER(u8, suspension_b, 0x21);
    GT_MEMBER(u8, suspension_c, 0x22);
};

GT_STRUCT(Object_0893AA4C, 0x3e) {
    GT_STRUCT_BEGIN(Object_0893AA4C, 0x3e)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f31, 0x31);
    GT_MEMBER(u8, f32, 0x32);
    GT_MEMBER(u8, f33, 0x33);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u8, f3D, 0x3d);
};

GT_STRUCT(Object_0893AD80, 0xc) {
    GT_STRUCT_BEGIN(Object_0893AD80, 0xc)
    GT_MEMBER(Ptr<Object_0893AD80_state>, f8, 0x8);
};

GT_STRUCT(Object_0893AD80_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0893AD80_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893AD80_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0893AD80_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893AD80_state, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0893AD80_state, 0x5b0)
    GT_MEMBER(float, f57C, 0x57c);
    GT_MEMBER(float, f580, 0x580);
    GT_MEMBER(float, f594, 0x594);
    GT_MEMBER(u32, f5A8, 0x5a8);
    GT_MEMBER(float, f5AC, 0x5ac);
};

GT_STRUCT(Object_0893AE60_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0893AE60_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893AF20_row, 0x1c) {
    GT_STRUCT_BEGIN(Object_0893AF20_row, 0x1c)
    GT_MEMBER(float, base_value, 0x0);
    GT_MEMBER(float, low_key, 0x4);
    GT_MEMBER(float, high_key, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, cap, 0x14);
    GT_MEMBER(float, damping, 0x18);
};

GT_STRUCT(Object_0893B058_row, 0x34) {
    GT_STRUCT_BEGIN(Object_0893B058_row, 0x34)
    GT_MEMBER(float, damping, 0x18);
    GT_MEMBER(float, base_value, 0x1c);
    GT_MEMBER(float, low_key, 0x20);
    GT_MEMBER(float, high_key, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, cap, 0x30);
};

GT_STRUCT(Object_0893B160_curve, 0x54) {
    GT_STRUCT_BEGIN(Object_0893B160_curve, 0x54)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, gain, 0x3c);
    GT_MEMBER(float, near_distance, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, cap, 0x50);
};

GT_STRUCT(Object_0893B160_entry, 0x110) {
    GT_STRUCT_BEGIN(Object_0893B160_entry, 0x110)
    GT_MEMBER(float, distance, 0x34);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_0893B494, 0x10) {
    GT_STRUCT_BEGIN(Object_0893B494, 0x10)
    GT_MEMBER(Ptr<Object_0893B494_record>, record, 0x8);
    GT_MEMBER(Ptr<Object_0893B494_source>, fC, 0xc);
};

GT_STRUCT(Object_0893B494_record, 0x738) {
    GT_STRUCT_BEGIN(Object_0893B494_record, 0x738)
    GT_MEMBER(float, f57C, 0x57c);
    GT_MEMBER(float, weight, 0x580);
    GT_MEMBER(float, f584, 0x584);
    GT_MEMBER(float, f590, 0x590);
    GT_MEMBER(float, f5A0, 0x5a0);
    GT_MEMBER(u8, f5F9, 0x5f9);
    GT_MEMBER(u8, f734, 0x734);
    GT_MEMBER(u8, f735, 0x735);
    GT_MEMBER(u8, f736, 0x736);
};

GT_STRUCT(Object_0893B494_source, 0x240) {
    GT_STRUCT_BEGIN(Object_0893B494_source, 0x240)
    GT_MEMBER(u16, level, 0x23e);
};

GT_STRUCT(Object_0893B494_table, 0x78) {
    GT_STRUCT_BEGIN(Object_0893B494_table, 0x78)
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, decay_factor, 0x70);
    GT_MEMBER(float, f74, 0x74);
};

GT_STRUCT(Object_0893BA0C_r, 0xc) {
    GT_STRUCT_BEGIN(Object_0893BA0C_r, 0xc)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_0893BB3C_tyre, 0x268) {
    GT_STRUCT_BEGIN(Object_0893BB3C_tyre, 0x268)
    GT_MEMBER(float, lateral_factor, 0x25c);
    GT_MEMBER(float, heat_factor, 0x260);
    GT_MEMBER(float, heat_reference, 0x264);
};

GT_STRUCT(Object_0893BB3C_velocity, 0x14) {
    GT_STRUCT_BEGIN(Object_0893BB3C_velocity, 0x14)
    GT_MEMBER(float, velocity_z, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0893BB3C_wheel, 0x110) {
    GT_STRUCT_BEGIN(Object_0893BB3C_wheel, 0x110)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, first_scale, 0x2c);
    GT_MEMBER(float, second_scale, 0x30);
    GT_MEMBER(float, reference, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, heat, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u8, f51, 0x51);
    GT_MEMBER(u8, f52, 0x52);
    GT_MEMBER(u8, f53, 0x53);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE0, 0xe0);
    GT_MEMBER(u8, fE8, 0xe8);
    GT_MEMBER(u8, column_index, 0xe9);
    GT_MEMBER(u8, fEA, 0xea);
    GT_MEMBER(u8, fEB, 0xeb);
    GT_MEMBER(u8, fEC, 0xec);
    GT_MEMBER(u8, fED, 0xed);
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
    GT_MEMBER(float, f100, 0x100);
    GT_MEMBER(float, f104, 0x104);
    GT_MEMBER(float, f108, 0x108);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_0893BCDC_result, 0x14) {
    GT_STRUCT_BEGIN(Object_0893BCDC_result, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, begin_speed, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, end_speed, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0893BE1C_record, 0x10d) {
    GT_STRUCT_BEGIN(Object_0893BE1C_record, 0x10d)
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_0893C2C0, 0x1cb0) {
    GT_STRUCT_BEGIN(Object_0893C2C0, 0x1cb0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, type, 0x1);
    GT_MEMBER(u8, physics_kind, 0x3);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(s8, f6, 0x6);
    GT_MEMBER(u8, engine_percent, 0x7);
    GT_MEMBER(u8, mass_percent, 0x8);
    GT_MEMBER(u8, threshold_percent, 0xa);
    GT_MEMBER(u8, engine_mode, 0xb);
    GT_MEMBER(u8, engine_kind, 0xc);
    GT_MEMBER(u16, default_width, 0x10);
    GT_MEMBER(u16, x_position, 0x12);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(s16, width, 0x16);
    GT_MEMBER(s16, height, 0x18);
    GT_MEMBER(s16, wheelbase, 0x1a);
    GT_MEMBER(s16, front_track, 0x1c);
    GT_MEMBER(s16, rear_track, 0x1e);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u8, front_share, 0x22);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u8, inertia, 0x24);
    GT_MEMBER(u8, extra_height, 0x27);
    GT_MEMBER(u8, angle_degrees, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
    GT_MEMBER(u8, f2B, 0x2b);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(s8, f2D, 0x2d);
    GT_MEMBER(s16[2], axle_widths, 0x30);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(s16, rated_mass, 0x3a);
    GT_MEMBER(u8, minimum, 0x3c);
    GT_MEMBER(s16, f40, 0x40);
    GT_MEMBER(u8, f42, 0x42);
    GT_MEMBER(u8, first_drag, 0x43);
    GT_MEMBER(u8, second_drag, 0x44);
    GT_MEMBER(u8, device, 0x4c);
    GT_MEMBER(u8, f4D, 0x4d);
    GT_MEMBER(u8, f4E, 0x4e);
    GT_MEMBER(u8, response, 0x4f);
    GT_MEMBER(u8, force, 0x50);
    GT_MEMBER(Object_08941978_1[2], axle_suspension_params, 0x58);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u8, f8D, 0x8d);
    GT_MEMBER(u8, f92, 0x92);
    GT_MEMBER(u8, f93, 0x93);
    GT_MEMBER(u8, f94, 0x94);
    GT_MEMBER(u8, f95, 0x95);
    GT_MEMBER(s8, front_track_offset, 0x96);
    GT_MEMBER(s8, rear_track_offset, 0x97);
    GT_MEMBER(u16, front_height_mm, 0x9a);
    GT_MEMBER(u16, rear_height_mm, 0x9c);
    GT_MEMBER(u8, f9E, 0x9e);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u16, period, 0xb8);
    GT_MEMBER(u16, rate, 0xba);
    GT_MEMBER(u8, wide_default, 0xbc);
    GT_MEMBER(u8, rpm_hundreds, 0xbd);
    GT_MEMBER(u8, floor_value, 0xbe);
    GT_MEMBER(u8, offset, 0xbf);
    GT_MEMBER(u8[20], curve_values, 0xc0);
    GT_MEMBER(u16[2], fD4, 0xd4);
    GT_MEMBER(s16[24], fD8, 0xd8);
    GT_MEMBER(u16, f108, 0x108);
    GT_MEMBER(u16, scale_b, 0x10a);
    GT_MEMBER(u16, scale_a, 0x10c);
    GT_MEMBER(u8, f110, 0x110);
    GT_MEMBER(u8, f111, 0x111);
    GT_MEMBER(u8, f112, 0x112);
    GT_MEMBER(u8, level, 0x113);
    GT_MEMBER(u8, first_kind, 0x114);
    GT_MEMBER(u8, second_kind, 0x115);
    GT_MEMBER(u8, f116, 0x116);
    GT_MEMBER(u8, count, 0x117);
    GT_MEMBER(u8, f118, 0x118);
    GT_MEMBER(u8, strength, 0x119);
    GT_MEMBER(u8, last_gate, 0x11a);
    GT_MEMBER(u8, extra_value, 0x11b);
    GT_MEMBER(u8, f11C, 0x11c);
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(s16, f11E, 0x11e);
    GT_MEMBER(s16, wide, 0x120);
    GT_MEMBER(u8, final_setting, 0x122);
    GT_MEMBER(u8, layout, 0x128);
    GT_MEMBER(u8, drivetrain_type, 0x129);
    GT_MEMBER(u8, factor, 0x12a);
    GT_MEMBER(u8, f12B, 0x12b);
    GT_MEMBER(u8, f12C, 0x12c);
    GT_MEMBER(u8, f12D, 0x12d);
    GT_MEMBER(s16[10], f138, 0x138);
    GT_MEMBER(s16, base_half, 0x150);
    GT_MEMBER(s16, half, 0x152);
    GT_MEMBER(u8, mode, 0x154);
    GT_MEMBER(u8, gear_count, 0x155);
    GT_MEMBER(u8, gear_flag, 0x156);
    GT_MEMBER(u8, drivetrain_flag, 0x157);
    GT_MEMBER(u8, f158, 0x158);
    GT_MEMBER(u8, f15A, 0x15a);
    GT_MEMBER(u8, f160, 0x160);
    GT_MEMBER(s16[2], weight, 0x164);
    GT_MEMBER(s8[2], f168, 0x168);
    GT_MEMBER(u8[2], x, 0x16a);
    GT_MEMBER(u8[2], y, 0x16c);
    GT_MEMBER(u8[2], z, 0x16e);
    GT_MEMBER(s16[2], f174, 0x174);
    GT_MEMBER(u8[2], slip_setting, 0x178);
    GT_MEMBER(u8, f17A, 0x17a);
    GT_MEMBER(u8, f180, 0x180);
    GT_MEMBER(u8, f181, 0x181);
    GT_MEMBER(u8, f182, 0x182);
    GT_MEMBER(u8, f184, 0x184);
    GT_MEMBER(u8, f18A, 0x18a);
    GT_MEMBER(Object_08957478_first_copy_tables, first_curve_tables, 0x190);
    GT_MEMBER(Object_08957478_first_copy_tables, second_curve_tables, 0x19c);
    GT_MEMBER(u8[2], f1A8, 0x1a8);
    GT_MEMBER(u8[2], f1AA, 0x1aa);
    GT_MEMBER(u8, f1B8, 0x1b8);
    GT_MEMBER(u8, f1BA, 0x1ba);
    GT_MEMBER(u8, f1BB, 0x1bb);
    GT_MEMBER(u8, f1BC, 0x1bc);
    GT_MEMBER(u8, f1BD, 0x1bd);
    GT_MEMBER(u8, f1BE, 0x1be);
    GT_MEMBER(u8, f1BF, 0x1bf);
    GT_MEMBER(u8, f1C0, 0x1c0);
    GT_MEMBER(u8, f1C1, 0x1c1);
    GT_MEMBER(u8, f1C2, 0x1c2);
    GT_MEMBER(u8, f1C3, 0x1c3);
    GT_MEMBER(u8[2], axle_count, 0x1ce);
    GT_MEMBER(u8[2], f1D0, 0x1d0);
    GT_MEMBER(u8[2], f1D8, 0x1d8);
    GT_MEMBER(u8, f1E0, 0x1e0);
    GT_MEMBER(u8[2], percent, 0x1e4);
    GT_MEMBER(u8[24], f1F0, 0x1f0);
    GT_MEMBER(Object_08941D74_1, front_tyre_parameters, 0x210);
    GT_MEMBER(Object_08941D74_1, rear_tyre_parameters, 0x450);
    GT_MEMBER(CarRecord, middle_record, 0x690);
    GT_MEMBER(Object_08948D04_1, last_item, 0x1b30);
    GT_MEMBER(Object_089511BC_2, power_gear_info, 0x1c30);
    GT_MEMBER(float, performance_score, 0x1cac);
};

GT_STRUCT(Object_0893C2C0_279, 0xc0) {
    GT_STRUCT_BEGIN(Object_0893C2C0_279, 0xc0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_0893C320_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0893C320_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893C320_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0893C320_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893C80C_slot, 0x38) {
    GT_STRUCT_BEGIN(Object_0893C80C_slot, 0x38)
    GT_MEMBER(float, base_value, 0x10);
    GT_MEMBER(float, scaled_value, 0x34);
};

GT_STRUCT(Object_0893C870_part, 0xcc) {
    GT_STRUCT_BEGIN(Object_0893C870_part, 0xcc)
    GT_MEMBER(float, position, 0xc8);
};

GT_STRUCT(Object_0893C91C_record, 0x14) {
    GT_STRUCT_BEGIN(Object_0893C91C_record, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, subtracted_offset, 0x10);
};

GT_STRUCT(Object_0893C91C_row, 0x334) {
    GT_STRUCT_BEGIN(Object_0893C91C_row, 0x334)
    GT_MEMBER(float, f318, 0x318);
    GT_MEMBER(float, f330, 0x330);
};

GT_STRUCT(Object_0893C968_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_0893C968_entry, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0893CBCC_entry, 0xcc) {
    GT_STRUCT_BEGIN(Object_0893CBCC_entry, 0xcc)
    GT_MEMBER(float, position, 0xc8);
};

GT_STRUCT(Object_0893CBCC_state, 0x708) {
    GT_STRUCT_BEGIN(Object_0893CBCC_state, 0x708)
    GT_MEMBER(float, accumulated_total, 0x18);
    GT_MEMBER(Vector3, x_axis, 0x1c);
    GT_MEMBER(Vector3, y_axis, 0x28);
    GT_MEMBER(Object_0893C3E4_2, z_axis, 0x34);
    GT_MEMBER(float[3], a_components, 0x4c);
    GT_MEMBER(float[3], b_components, 0x58);
    GT_MEMBER(u8, f69C, 0x69c);
    GT_MEMBER(float[3], f6CC, 0x6cc);
    GT_MEMBER(float, accumulated_a, 0x6fc);
    GT_MEMBER(float, accumulated_b, 0x700);
    GT_MEMBER(float, f704, 0x704);
};

GT_STRUCT(Object_0893CF04_normal, 0x24) {
    GT_STRUCT_BEGIN(Object_0893CF04_normal, 0x24)
    GT_MEMBER(float, x, 0x18);
    GT_MEMBER(float, y, 0x1c);
    GT_MEMBER(float, z, 0x20);
};

GT_STRUCT(Object_0893CF04_wheel, 0xd4) {
    GT_STRUCT_BEGIN(Object_0893CF04_wheel, 0xd4)
    GT_MEMBER(float, downforce_share, 0xd0);
};

GT_STRUCT(Object_0893D188_surfaces, 0x284) {
    GT_STRUCT_BEGIN(Object_0893D188_surfaces, 0x284)
    GT_MEMBER(float, grass_multiplier, 0x4c);
    GT_MEMBER(float[2], f58, 0x58);
    GT_MEMBER(float[3], f60, 0x60);
    GT_MEMBER(float, front_boost, 0x6c);
    GT_MEMBER(float, rear_boost, 0x70);
    GT_MEMBER(float[24], surface_coefficients, 0x74);
    GT_MEMBER(float[24], wear_coefficients, 0xd4);
    GT_MEMBER(float, surface_four_factor, 0x134);
    GT_MEMBER(float, surface_multiplier, 0x138);
    GT_MEMBER(float, slip_wear_factor, 0x13c);
    GT_MEMBER(float, wheel_wear_factor, 0x140);
    GT_MEMBER(float[24], grip_load_coefficients, 0x148);
    GT_MEMBER(float[24], surface_grip, 0x1a8);
    GT_MEMBER(float[30], surface_frequency, 0x208);
    GT_MEMBER(u8[1], f280, 0x280);
};

GT_STRUCT(Object_0893D188_tyre, 0xee) {
    GT_STRUCT_BEGIN(Object_0893D188_tyre, 0xee)
    GT_MEMBER(u8, fED, 0xed);
};

GT_STRUCT(Object_0893D188_wheel, 0x38) {
    GT_STRUCT_BEGIN(Object_0893D188_wheel, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0893D9AC_left, 0xd0) {
    GT_STRUCT_BEGIN(Object_0893D9AC_left, 0xd0)
    GT_MEMBER(float, suspension_value, 0xcc);
};

GT_STRUCT(Object_0893D9AC_right, 0xd0) {
    GT_STRUCT_BEGIN(Object_0893D9AC_right, 0xd0)
    GT_MEMBER(float, suspension_value, 0xcc);
};

GT_STRUCT(Object_0893D9AC_wheel, 0xe8) {
    GT_STRUCT_BEGIN(Object_0893D9AC_wheel, 0xe8)
    GT_MEMBER(float, fE4, 0xe4);
};

GT_STRUCT(Object_0893E0FC_contact, 0x8) {
    GT_STRUCT_BEGIN(Object_0893E0FC_contact, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0893E0FC_first, 0xe4) {
    GT_STRUCT_BEGIN(Object_0893E0FC_first, 0xe4)
    GT_MEMBER(float, damper, 0xe0);
};

GT_STRUCT(Object_0893E0FC_second, 0x58) {
    GT_STRUCT_BEGIN(Object_0893E0FC_second, 0x58)
    GT_MEMBER(float, damper_enabled, 0x54);
};

GT_STRUCT(Object_0893E0FC_settings, 0x187) {
    GT_STRUCT_BEGIN(Object_0893E0FC_settings, 0x187)
    GT_MEMBER(u8, push_mode, 0x160);
    GT_MEMBER(u8, f185, 0x185);
    GT_MEMBER(u8, extra_lift, 0x186);
};

GT_STRUCT(Object_0893E0FC_wheel, 0x90) {
    GT_STRUCT_BEGIN(Object_0893E0FC_wheel, 0x90)
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
};

GT_STRUCT(Object_0893E0FC_wheel_v2, 0xdc) {
    GT_STRUCT_BEGIN(Object_0893E0FC_wheel_v2, 0xdc)
    GT_MEMBER(float, fD8, 0xd8);
};

GT_STRUCT(Object_0893E0FC_wheel_v3, 0xdc) {
    GT_STRUCT_BEGIN(Object_0893E0FC_wheel_v3, 0xdc)
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(float, fD0, 0xd0);
    GT_MEMBER(float, fD8, 0xd8);
};

GT_STRUCT(Object_0893E0FC_wheel_v4, 0xd4) {
    GT_STRUCT_BEGIN(Object_0893E0FC_wheel_v4, 0xd4)
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(float, fD0, 0xd0);
};

GT_STRUCT(Object_0893E0FC_wheel_v5, 0xdc) {
    GT_STRUCT_BEGIN(Object_0893E0FC_wheel_v5, 0xdc)
    GT_MEMBER(float, fD8, 0xd8);
};

GT_STRUCT(Object_0893E0FC_wheel_v6, 0x58) {
    GT_STRUCT_BEGIN(Object_0893E0FC_wheel_v6, 0x58)
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_0893E0FC_wheel_v7, 0x58) {
    GT_STRUCT_BEGIN(Object_0893E0FC_wheel_v7, 0x58)
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_0893EB68_first, 0x38) {
    GT_STRUCT_BEGIN(Object_0893EB68_first, 0x38)
    GT_MEMBER(float, speed, 0x34);
};

GT_STRUCT(Object_0893EB68_first_again, 0x88) {
    GT_STRUCT_BEGIN(Object_0893EB68_first_again, 0x88)
    GT_MEMBER(float, load, 0x84);
};

GT_STRUCT(Object_0893EB68_second, 0x38) {
    GT_STRUCT_BEGIN(Object_0893EB68_second, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0893EB68_second_again, 0x88) {
    GT_STRUCT_BEGIN(Object_0893EB68_second_again, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_0893EEC4_record, 0x14) {
    GT_STRUCT_BEGIN(Object_0893EEC4_record, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0893F010_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0893F010_1, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_0893F088_st, 0xc) {
    GT_STRUCT_BEGIN(Object_0893F088_st, 0xc)
    GT_MEMBER(float, held_rate, 0x0);
    GT_MEMBER(float, level, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, mode, 0x9);
};

}  // namespace gt::game
