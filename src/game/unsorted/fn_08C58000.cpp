// Functions from 08C58000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// The second argument sign-extended from a byte.
GT_FUNCTION(0x08C58894u, func_08C58894, Word, (Game &, u32, u32 a1)) {
    const auto value = static_cast<s8>(a1);
    return static_cast<u32>(static_cast<s32>(value));
}

// func_08C58894 with other constants:
GT_FUNCTION(0x08C588CCu, func_08C588CC, Word, (Game &, u32, u32 a1)) {
    const auto value = static_cast<s8>(a1);
    return static_cast<u32>(static_cast<s32>(value));
}

GT_FUNCTION(0x08C58904u, func_08C58904, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    Frame frame(game, 0x10u);
    const u32 result = call_pointer(game, word(game, table + 8u), {self}).v0;
    return result;
}

GT_FUNCTION(0x08C58928u, func_08C58928, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    Frame frame(game, 0x10u);
    const u32 result = call_pointer(game, word(game, table + 12u), {self}).v0;
    return result;
}

GT_FUNCTION(0x08C5894Cu, func_08C5894C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x10u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C5897Cu, func_08C5897C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x14u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C589ACu, func_08C589AC, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x18u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C589DCu, func_08C589DC, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x1Cu);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

// func_088FBAEC with other constants:
GT_FUNCTION(0x08C58A0Cu, func_08C58A0C, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x20u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C58A20u, func_08C58A20, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        const u32 packed = call_pointer(game, word(game, word(game, self) + 0x24u), {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

GT_FUNCTION(0x08C58A90u, func_08C58A90, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        const u32 packed = call_pointer(game, word(game, word(game, self) + 0x28u), {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58B00u, func_08C58B00, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, owner + 0x11u));
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58B0Cu, func_08C58B0C, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, owner + 0x12u));
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58B18u, func_08C58B18, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return word(game, owner + 0x2Cu);
}

// Reads the word at *(self+8) + 0x30 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58B24u, func_08C58B24, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, a0 + 8u);
    put(game, frame.at(0u), word(game, inner + 0x30u));
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

// Reads the word at *(self+8) + 0x34 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58B60u, func_08C58B60, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, a0 + 8u);
    put(game, frame.at(0u), word(game, inner + 0x34u));
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

GT_FUNCTION(0x08C58B9Cu, func_08C58B9C, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    Frame frame(game, 0x10u);
    const u32 result = call_pointer(game, word(game, table + 8u), {self}).v0;
    return result;
}

GT_FUNCTION(0x08C58BC0u, func_08C58BC0, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    Frame frame(game, 0x10u);
    const u32 result = call_pointer(game, word(game, table + 12u), {self}).v0;
    return result;
}

GT_FUNCTION(0x08C58BE4u, func_08C58BE4, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x10u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58C14u, func_08C58C14, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x14u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58C44u, func_08C58C44, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x18u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58C74u, func_08C58C74, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x1Cu);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58CA4u, func_08C58CA4, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x20u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C58CB8u, func_08C58CB8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        const u32 packed = call_pointer(game, word(game, word(game, self) + 0x24u), {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

GT_FUNCTION(0x08C58D28u, func_08C58D28, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        const u32 packed = call_pointer(game, word(game, word(game, self) + 0x28u), {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58D98u, func_08C58D98, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, owner + 0x11u));
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58DA4u, func_08C58DA4, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, owner + 0x12u));
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58DB0u, func_08C58DB0, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return word(game, owner + 0x2Cu);
}

// Reads the word at *(self+8) + 0x30 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58DBCu, func_08C58DBC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, a0 + 8u);
    put(game, frame.at(0u), word(game, inner + 0x30u));
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

// Reads the word at *(self+8) + 0x34 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58DF8u, func_08C58DF8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, a0 + 8u);
    put(game, frame.at(0u), word(game, inner + 0x34u));
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

GT_FUNCTION(0x08C59174u, func_08C59174, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB890u);
    return func_08B60B64(game, self);
}

GT_FUNCTION(0x08C59184u, func_08C59184, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB890u);
    return func_08B60B64(game, self);
}

GT_FUNCTION(0x08C59194u, func_08C59194, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB890u);
    {
        Frame frame(game, 0x10u);
        func_08B60B64(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C591C8u, func_08C591C8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB8C8u);
    return func_08B60A30(game, self);
}

GT_FUNCTION(0x08C591D8u, func_08C591D8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB8C8u);
    return func_08B60A30(game, self);
}

GT_FUNCTION(0x08C591E8u, func_08C591E8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB8C8u);
    {
        Frame frame(game, 0x10u);
        func_08B60A30(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C592D4u, func_08C592D4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB900u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C592E4u, func_08C592E4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB900u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C592F4u, func_08C592F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB900u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C593D8u, func_08C593D8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB918u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C593E8u, func_08C593E8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB918u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C593F8u, func_08C593F8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB918u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C594CCu, func_08C594CC, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    Frame frame(game, 0x10u);
    const u32 result = call_pointer(game, word(game, table + 8u), {self}).v0;
    return result;
}

GT_FUNCTION(0x08C594F0u, func_08C594F0, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    Frame frame(game, 0x10u);
    const u32 result = call_pointer(game, word(game, table + 12u), {self}).v0;
    return result;
}

GT_FUNCTION(0x08C59514u, func_08C59514, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x10u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C59544u, func_08C59544, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x14u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C59574u, func_08C59574, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x18u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C595A4u, func_08C595A4, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, owner + 0x24u));
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C595B0u, func_08C595B0, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    return static_cast<u32>(s8_at(game, owner + 0x25u));
}

GT_FUNCTION(0x08C59720u, func_08C59720, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB930u);
    return func_08B60EDC(game, self);
}

GT_FUNCTION(0x08C59730u, func_08C59730, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB930u);
    return func_08B60EDC(game, self);
}

GT_FUNCTION(0x08C59740u, func_08C59740, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB930u);
    {
        Frame frame(game, 0x10u);
        func_08B60EDC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C59B3Cu, func_08C59B3C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB958u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C59B4Cu, func_08C59B4C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB958u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C59B5Cu, func_08C59B5C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB958u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C59E90u, func_08C59E90, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB998u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C59EA0u, func_08C59EA0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB998u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C59EB0u, func_08C59EB0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB998u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

// Copies a pair out of the object.
GT_FUNCTION(0x08C59EE4u, func_08C59EE4, Void, (Game &game, u32 a0, u32 out)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    const u32 source = word(game, a0 + 0x8u);
    answer = word(game, source + 0x8u);
    put(game, out, answer);
    kept_v1 = word(game, source + 0xCu);
    put(game, out + 0x4u, kept_v1);
}

// Copies the two words at +10/+14 of the object at *(a0+8) into a1.
GT_FUNCTION(0x08C59EFCu, func_08C59EFC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 obj = word(game, a0 + 0x8u);
    const u32 first = word(game, obj + 0x10u);
    put(game, a1, first);
    const u32 second = word(game, obj + 0x14u);
    put(game, a1 + 0x4u, second);
    return first;
}

// Copies the two words at +18/+1C of the object at *(a0+8) into a1.
GT_FUNCTION(0x08C59F14u, func_08C59F14, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 obj = word(game, a0 + 0x8u);
    const u32 first = word(game, obj + 0x18u);
    put(game, a1, first);
    const u32 second = word(game, obj + 0x1Cu);
    put(game, a1 + 0x4u, second);
    return first;
}

GT_FUNCTION(0x08C59F2Cu, func_08C59F2C, Void, (Game &)) {
}

// Copies the two words at +20/+24 of the object at *(a0+8) into a1.
GT_FUNCTION(0x08C59F34u, func_08C59F34, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 obj = word(game, a0 + 0x8u);
    const u32 first = word(game, obj + 0x20u);
    put(game, a1, first);
    const u32 second = word(game, obj + 0x24u);
    put(game, a1 + 0x4u, second);
    return first;
}

// Copies the seven words at +0x2C of the attached object out.
GT_FUNCTION(0x08C59F4Cu, func_08C59F4C, Void, (Game &game, u32 a0, u32 out)) {
    u32 answer = 0u;
    const u32 source = word(game, a0 + 0x8u);
    for (u32 i = 0; i != 0x7u; ++i) {
        answer = word(game, source + 0x2Cu + i * 4u);
        put(game, out + i * 4u, answer);
    }
}

// Copies seven words (0x48..0x60) from this[8] into a1.
GT_FUNCTION(0x08C59F8Cu, func_08C59F8C, Void, (Game &game, u32 a0, u32 dest)) {
    const u32 source = word(game, a0 + 8u);
    put(game, dest, word(game, source + 0x48u));
    put(game, dest + 4u, word(game, source + 0x4Cu));
    put(game, dest + 8u, word(game, source + 0x50u));
    put(game, dest + 0xCu, word(game, source + 0x54u));
    put(game, dest + 0x10u, word(game, source + 0x58u));
    put(game, dest + 0x14u, word(game, source + 0x5Cu));
    put(game, dest + 0x18u, word(game, source + 0x60u));
}

// Copies 12 words from the object's +0x94 field block into the output.
GT_FUNCTION(0x08C5A034u, func_08C5A034, Void, (Game &game, u32 a0, u32 out)) {
    const u32 source = word(game, a0 + 0x8u);
    for (u32 offset = 0x0u; offset <= 0x2Cu; offset += 0x4u) put(game, out + offset, word(game, source + 0x94u + offset));
}

GT_FUNCTION(0x08C5A260u, func_08C5A260, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB7E0u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A270u, func_08C5A270, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB7E0u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A280u, func_08C5A280, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB7E0u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5A310u, func_08C5A310, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9C8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A320u, func_08C5A320, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9C8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A330u, func_08C5A330, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9C8u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5A364u, func_08C5A364, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x8u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C5A530u, func_08C5A530, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9F8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A540u, func_08C5A540, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9F8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A550u, func_08C5A550, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9F8u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5A584u, func_08C5A584, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5A58Cu, func_08C5A58C, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x8u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C5A5A0u, func_08C5A5A0, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x8u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C5A5B4u, func_08C5A5B4, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0xCu);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C5A5F4u, func_08C5A5F4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB870u);
    {
        Frame frame(game, 0x10u);
        func_08B61BC8(game, self + 8u);
    }
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A648u, func_08C5A648, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB870u);
    {
        Frame frame(game, 0x10u);
        func_08B61BC8(game, self + 8u);
    }
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5A69Cu, func_08C5A69C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CDB870u);
            func_08B61BC8(game, self + 8u);
            func_08B5C280(game, self);
        }
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5A6F8u, func_08C5A6F8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5A700u, func_08C5A700, Void, (Game &)) {
}

GT_FUNCTION(0x08C5A708u, func_08C5A708, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDBA48u);
    return func_08C5A5F4(game, self);
}

GT_FUNCTION(0x08C5A718u, func_08C5A718, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDBA48u);
    return func_08C5A5F4(game, self);
}

GT_FUNCTION(0x08C5A728u, func_08C5A728, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDBA48u);
    {
        Frame frame(game, 0x10u);
        func_08C5A5F4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5A75Cu, func_08C5A75C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB738u);
    return func_08B64FC4(game, self);
}

GT_FUNCTION(0x08C5A76Cu, func_08C5A76C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB738u);
    return func_08B64FC4(game, self);
}

GT_FUNCTION(0x08C5A77Cu, func_08C5A77C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB738u);
    {
        Frame frame(game, 0x10u);
        func_08B64FC4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5A7B0u, func_08C5A7B0, Word, (Game &game, u32 self, u32 flag, u32 name)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08B6475C(game, self, name);
    put(game, self, 0x08CDBA68u);
    if ((result = gt_libc_strcmp(game, flag, 0x08CB57E4u)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, 0x08CB57E8u)) != 0u) {
            func_08B61BC8(game, self + 8u);
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5A86Cu, func_08C5A86C, Word, (Game &game, u32 self, u32 flag, u32 name)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08B6475C(game, self, name);
    put(game, self, 0x08CDBA68u);
    if ((result = gt_libc_strcmp(game, flag, 0x08CB57E4u)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, 0x08CB57E8u)) != 0u) {
            func_08B61BC8(game, self + 8u);
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5A928u, func_08C5A928, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDBA68u);
    return func_08B648FC(game, self);
}

GT_FUNCTION(0x08C5A938u, func_08C5A938, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDBA68u);
    return func_08B648FC(game, self);
}

GT_FUNCTION(0x08C5A948u, func_08C5A948, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDBA68u);
    {
        Frame frame(game, 0x10u);
        func_08B648FC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5A97Cu, func_08C5A97C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        put(game, self + 4u, a2 != 0u ? 1u : 0u);
        put(game, self, 0x08CDB7C0u);
        put(game, slot, a1);
        put(game, self + 8u, (result = func_08B61BD0(game)));
    }
    return result;
}

// Virtual call through the object's first word: calls slot +8 of *(*a0) with a0.
GT_FUNCTION(0x08C5A9DCu, func_08C5A9DC, Void, (Game &game, u32 self)) {
    const u32 vtable = word(game, self);
    const u32 fn = word(game, vtable + 0x8u);
    call_address(game, fn, {self});
}

GT_FUNCTION(0x08C5A9F0u, func_08C5A9F0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0xCu);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C5AA20u, func_08C5AA20, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x10u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C5AA34u, func_08C5AA34, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB7C0u);
    {
        Frame frame(game, 0x10u);
        func_08B61BC8(game, self + 8u);
    }
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5AA88u, func_08C5AA88, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB7C0u);
    {
        Frame frame(game, 0x10u);
        func_08B61BC8(game, self + 8u);
    }
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5AADCu, func_08C5AADC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CDB7C0u);
            func_08B61BC8(game, self + 8u);
            func_08B5C280(game, self);
        }
    }
    func_08B64654(game, self);
}

// Rotate-and-add hash of the signed bytes from a1 to a2; 0 for an empty range.
GT_FUNCTION(0x08C5AB38u, func_08C5AB38, Word, (Game &game, u32, u32 at, u32 end)) {
    u32 hash = 0u;
    if (at < end) {
        do {
            const u32 byte = static_cast<u32>(s8_at(game, at));
            hash = std::rotr(hash, 25);
            ++at;
            hash = byte + hash;
        } while (at != end);
    }
    return hash;
}

GT_FUNCTION(0x08C5AB68u, func_08C5AB68, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77478u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5ABC4u, func_08C5ABC4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77494u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AC20u, func_08C5AC20, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77490u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AC7Cu, func_08C5AC7C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77484u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5ACD8u, func_08C5ACD8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D721C8u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AD34u, func_08C5AD34, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77468u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AD90u, func_08C5AD90, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D7747Cu);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5ADECu, func_08C5ADEC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77480u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AE48u, func_08C5AE48, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77488u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AEA4u, func_08C5AEA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D7748Cu);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AF00u, func_08C5AF00, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77474u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AF5Cu, func_08C5AF5C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77470u);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5AFB8u, func_08C5AFB8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D7746Cu);
    const u32 table = word(game, self);
    const u32 entries = word(game, table + 4u);
    if (index < word(game, table + 8u)) {
        const u32 entry = word(game, entries + index * 4u);
        if (entry != 0u) return entry;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

GT_FUNCTION(0x08C5B014u, func_08C5B014, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D721D4u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B09Cu, func_08C5B09C, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D721C8u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B124u, func_08C5B124, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77468u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B1ACu, func_08C5B1AC, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77484u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B234u, func_08C5B234, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D7747Cu);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B2BCu, func_08C5B2BC, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77480u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B344u, func_08C5B344, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77494u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B3CCu, func_08C5B3CC, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77488u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B454u, func_08C5B454, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D7748Cu);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B4DCu, func_08C5B4DC, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77478u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B564u, func_08C5B564, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77474u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B5ECu, func_08C5B5EC, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D77470u);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B674u, func_08C5B674, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D7746Cu);
    const u32 table = word(game, self);
    kept_v1 = word(game, table + 4u);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    kept_v1 = word(game, kept_v1 + index * 4u);
    return kept_v1 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B6FCu, func_08C5B6FC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB768u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5B70Cu, func_08C5B70C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB768u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5B740u, func_08C5B740, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDBAE8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5B750u, func_08C5B750, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDBAE8u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

// 0x08C5B784: writes a1 into the buffer that ends at a0, back to front, and returns how many characters it wrote.
// The base comes from a3 & 0x4A: 0x40 is octal (digits from a2 + 4, three bits at a time), 8 is hexadecimal (digits
// from a2 + 4, or a2 + 0x14 when a3 has bit 14, four bits at a time), anything else decimal (digits from a2 + 4,
// divided by ten through 0xCCCCCCCD).
GT_FUNCTION(0x08C5B784u, func_08C5B784, Word, (Game &game, u32 buffer, u32 value, u32 table, u32 flags)) {
    const u32 base = flags & 0x4Au;
    u32 cursor = buffer;
    if (base == 0x40u) {
        do {
            const u32 digit = value & 7u;
            cursor -= 1u;
            put8(game, cursor, u8_at(game, table + 4u + digit));
            value >>= 3;
        } while (value != 0u);
    } else if (base == 8u) {
        const u32 offset = (flags & 0x4000u) == 0u ? 4u : 0x14u;
        do {
            const u32 digit = value & 0xFu;
            cursor -= 1u;
            put8(game, cursor, u8_at(game, table + offset + digit));
            value >>= 4;
        } while (value != 0u);
    } else {
        do {
            const u64 product = static_cast<u64>(value) * 0xCCCCCCCDu;
            const u32 quotient = static_cast<u32>(product >> 32) >> 3;
            const u32 digit = value - quotient * 10u;
            cursor -= 1u;
            put8(game, cursor, u8_at(game, table + 4u + digit));
            value = quotient;
        } while (value != 0u);
    }
    return buffer - cursor;
}

// func_08B1284C with other constants:
GT_FUNCTION(0x08C5B99Cu, func_08C5B99C, Word, (Game &game, u32, u32 a1)) {
    return word(game, a1 + 0x0u);
}

GT_FUNCTION(0x08C5BCC4u, func_08C5BCC4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9C8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5BCD4u, func_08C5BCD4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9C8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5BCE4u, func_08C5BCE4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9C8u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C5BD18u, func_08C5BD18, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9F8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5BD28u, func_08C5BD28, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9F8u);
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5BD38u, func_08C5BD38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB9F8u);
    {
        Frame frame(game, 0x10u);
        func_08B5C280(game, self);
    }
    func_08B64654(game, self);
}

} // namespace gt::game
