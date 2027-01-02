// Functions that share the helpers of this file.
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 tag_byte(Game &game, u32 self, u32 tag) {
    put8(game, self + 4u, tag);
    return word(game, self + 4u) & 0xFFu;
}

u32 query_slot(Game &game, u32 self, u32 slot) {
    put(game, slot, 0u);
    return parse_unsigned_with_radix(game, word(game, word(game, self + 0x14u) + 4u), slot);
}

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x08910838: sign-extended byte `index` (name) of row `row` (a0, 24 bytes each) of the table at 0x08CDD81C; f1 gets
// its bit pattern and f0 its value as a float.
GT_FUNCTION(0x08910838u, get_table_byte_as_float, Float, (Game &game, u32 row, u32 name)) {
    const u32 value = sext(u8_at(game, data_decibel_gain_table + row * 24u + name), 8u);
    return static_cast<float>(static_cast<s32>(value));
}

// Class_08CD2F48_construct_2 with other constants:
GT_FUNCTION(0x08A677B8u, Class_08CD2F48_construct, Word, (Game &game, Ptr<Object_08A61820> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x2Bu);
    self->f8.low_word = value;
    self->f8.f4 = a3;
    self->tag = tag;
    self->method_table = methods_08CD2F48;
    return methods_08CD2F48;
}

GT_FUNCTION(0x08A677E4u, Class_08CD2F48_construct_2, Void, (Game &game, Ptr<Object_08A61820> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x2Bu);
    self->f8.low_word = value;
    self->f8.f4 = a3;
    self->tag = tag;
    self->method_table = methods_08CD2F48;
}

// Class_08CD2F98_construct_2 with other constants:
GT_FUNCTION(0x08A6798Cu, Class_08CD2F98_construct, Word, (Game &game, Ptr<Object_08A61838> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x2Du);
    self->versioned_flag = a2;
    self->tag = tag;
    self->method_table = methods_08CD2F98;
    self->target_index.count = value;
    return methods_08CD2F98;
}

GT_FUNCTION(0x08A679B8u, Class_08CD2F98_construct_2, Void, (Game &game, Ptr<Object_08A61838> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x2Du);
    self->versioned_flag = a2;
    self->tag = tag;
    self->method_table = methods_08CD2F98;
    self->target_index.count = value;
}

// Class_08CD3038_construct_2 with other constants:
GT_FUNCTION(0x08A67D8Cu, Class_08CD3038_construct, Word, (Game &game, Ptr<Object_08A618AC> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x31u);
    self->fC.count = a2;
    self->tag = tag;
    self->method_table = methods_08CD3038;
    self->kept_count.count = value;
    return methods_08CD3038;
}

GT_FUNCTION(0x08A67DB8u, Class_08CD3038_construct_2, Void, (Game &game, Ptr<Object_08A618AC> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x31u);
    self->fC.count = a2;
    self->tag = tag;
    self->method_table = methods_08CD3038;
    self->kept_count.count = value;
}

GT_FUNCTION(0x08A685F4u, Class_08CD32D8_construct, Word, (Game &game, Ptr<Object_08A61968> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Bu);
    self->long_value.f0 = value;
    self->long_value.f4 = a3;
    self->tag = tag;
    self->method_table = methods_08CD32D8;
    return methods_08CD32D8;
}

GT_FUNCTION(0x08A68620u, Class_08CD32D8_construct_2, Void, (Game &game, Ptr<Object_08A61968> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Bu);
    self->long_value.f0 = value;
    self->long_value.f4 = a3;
    self->tag = tag;
    self->method_table = methods_08CD32D8;
}

GT_FUNCTION(0x08A686D4u, Class_08CD3410_construct, Word, (Game &game, Ptr<Object_08A61978> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Cu);
    self->double_value.low_word = value;
    self->double_value.high_word = a3;
    self->tag = tag;
    self->method_table = methods_08CD3410;
    return methods_08CD3410;
}

GT_FUNCTION(0x08A68700u, Class_08CD3410_construct_2, Void, (Game &game, Ptr<Object_08A61978> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Cu);
    self->double_value.low_word = value;
    self->double_value.high_word = a3;
    self->tag = tag;
    self->method_table = methods_08CD3410;
}

GT_FUNCTION(0x08A6986Cu, hSymbol_to_uint16, Word, (Game &game, Ptr<hSymbol> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08A69898u, hSymbol_to_uint8, Word, (Game &game, Ptr<hSymbol> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A69914u, hSymbol_to_int16, Word, (Game &game, Ptr<hSymbol> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A69940u, hSymbol_to_int8, Word, (Game &game, Ptr<hSymbol> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

} // namespace gt::game
