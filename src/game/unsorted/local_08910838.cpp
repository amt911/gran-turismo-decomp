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

u32 tag_byte(Runtime &rt, u32 self, u32 tag) {
    put8(rt, self + 4u, tag);
    return word(rt, self + 4u) & 0xFFu;
}

u32 query_slot(Game &game, u32 self, u32 slot) {
    put(game, slot, 0u);
    return func_08A9FCD8(game, word(game, word(game, self + 0x14u) + 4u), slot);
}

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x08910838: sign-extended byte `index` (name) of row `row` (a0, 24 bytes each) of the table at 0x08CDD81C; f1 gets
// its bit pattern and f0 its value as a float.
GT_FUNCTION(0x08910838u, func_08910838, Float, (Game &game, u32 row, u32 name)) {
    const u32 value = sext(u8_at(game, data_08CDD81C + row * 24u + name), 8u);
    return static_cast<float>(static_cast<s32>(value));
}

// func_08A677E4 with other constants:
GT_FUNCTION(0x08A677B8u, func_08A677B8, Word, (Game &game, Ptr<Object_08A61820> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x2Bu);
    self->f8.f0 = value;
    self->f8.f4 = a3;
    self->f4 = tag;
    self->f0 = methods_08CD2F48;
    return methods_08CD2F48;
}

GT_FUNCTION(0x08A677E4u, func_08A677E4, Void, (Game &game, Ptr<Object_08A61820> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x2Bu);
    self->f8.f0 = value;
    self->f8.f4 = a3;
    self->f4 = tag;
    self->f0 = methods_08CD2F48;
}

// func_08A679B8 with other constants:
GT_FUNCTION(0x08A6798Cu, func_08A6798C, Word, (Game &game, Ptr<Object_08A61838> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x2Du);
    self->fC = a2;
    self->f4 = tag;
    self->f0 = methods_08CD2F98;
    self->f8.f0 = value;
    return methods_08CD2F98;
}

GT_FUNCTION(0x08A679B8u, func_08A679B8, Void, (Game &game, Ptr<Object_08A61838> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x2Du);
    self->fC = a2;
    self->f4 = tag;
    self->f0 = methods_08CD2F98;
    self->f8.f0 = value;
}

// func_08A67DB8 with other constants:
GT_FUNCTION(0x08A67D8Cu, func_08A67D8C, Word, (Game &game, Ptr<Object_08A618AC> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x31u);
    self->fC.f0 = a2;
    self->f4 = tag;
    self->f0 = methods_08CD3038;
    self->f8.f0 = value;
    return methods_08CD3038;
}

GT_FUNCTION(0x08A67DB8u, func_08A67DB8, Void, (Game &game, Ptr<Object_08A618AC> self, u32 value, u32 a2)) {
    const u32 tag = tag_byte(game, self, 0x31u);
    self->fC.f0 = a2;
    self->f4 = tag;
    self->f0 = methods_08CD3038;
    self->f8.f0 = value;
}

GT_FUNCTION(0x08A685F4u, func_08A685F4, Word, (Game &game, Ptr<Object_08A61968> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Bu);
    self->f8.f0 = value;
    self->f8.f4 = a3;
    self->f4 = tag;
    self->f0 = methods_08CD32D8;
    return methods_08CD32D8;
}

GT_FUNCTION(0x08A68620u, func_08A68620, Void, (Game &game, Ptr<Object_08A61968> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Bu);
    self->f8.f0 = value;
    self->f8.f4 = a3;
    self->f4 = tag;
    self->f0 = methods_08CD32D8;
}

GT_FUNCTION(0x08A686D4u, func_08A686D4, Word, (Game &game, Ptr<Object_08A61978> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Cu);
    self->f8.f0 = value;
    self->f8.f4 = a3;
    self->f4 = tag;
    self->f0 = methods_08CD3410;
    return methods_08CD3410;
}

GT_FUNCTION(0x08A68700u, func_08A68700, Void, (Game &game, Ptr<Object_08A61978> self, u32, u32 value, u32 a3)) {
    const u32 tag = tag_byte(game, self, 0x3Cu);
    self->f8.f0 = value;
    self->f8.f4 = a3;
    self->f4 = tag;
    self->f0 = methods_08CD3410;
}

GT_FUNCTION(0x08A6986Cu, func_08A6986C, Word, (Game &game, Ptr<Object_08A695FC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08A69898u, func_08A69898, Word, (Game &game, Ptr<Object_08A695FC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A69914u, func_08A69914, Word, (Game &game, Ptr<Object_08A695FC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A69940u, func_08A69940, Word, (Game &game, Ptr<Object_08A695FC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

} // namespace gt::game
