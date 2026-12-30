// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

void release_flagged_members(Game &game, u32 self, u32 vtable) {
    put(game, self, vtable);
    if (u8_at(game, self + 0x64u) == 0u) return;
    for (const u32 offset : {8u, 0x14u, 0x1Cu}) {
        const u32 member = word(game, self + offset);
        if (member != 0u) operator_delete_array(game, member);
    }
}

} // namespace

// 0x088EFC00: bit a1 of the word at +0xE8 of the object at a0. The flag is the signed byte at (word(self + 0xD4) + a1). For a1 < 31
// the bit 1 << (a1 & 31) is set when the flag is nonzero and cleared otherwise; for a1 >= 31 bit 31 is set when the flag is nonzero
// and nothing is stored otherwise. v0 is the word stored (or, without a store, the byte's address); v1 is the address and 0x80000000.
GT_FUNCTION(0x088EFC00u, update_flag_bit, Void, (Game &game, Ptr<Object_088DB5CC_1> self, u32 index)) {
    const Ptr<u8> address = word(game, self + 0xD4u) + index;
    const bool flag = sext(*address, 8u) != 0u;
    if (static_cast<s32>(index) < 0x1F) {
        const u32 mask = 1u << (index & 31u);
        const u32 bits = self->flags;
        const u32 value = flag ? (bits | mask) : (bits & ~mask);
        self->flags = value;
        return;
    }
    if (flag) {
        const u32 value = self->flags | 0x80000000u;
        self->flags = value;
    }
}

GT_FUNCTION(0x08C595BCu, destroy_releasing_flagged_members, Word, (Game &game, Ptr<Object_08C595BC> self)) {
    {
        GT_FRAME(0x10u);
        release_flagged_members(game, self, methods_08CDBAD8);
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C59630u, NumpunctCache_destroy, Word, (Game &game, Ptr<Object_08C595BC> self)) {
    {
        GT_FRAME(0x10u);
        release_flagged_members(game, self, methods_08CDBAD8);
    }
    return func_08B5C280(game, address_of(self->method_table));
}

} // namespace gt::game
