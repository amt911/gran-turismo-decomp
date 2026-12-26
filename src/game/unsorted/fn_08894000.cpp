// Functions from 08894000 on, in address order.
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08894020u, func_08894020, Word, (Game &)) {
    return 48u;
}

GT_FUNCTION(0x08894028u, func_08894028, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 4u);
    if (object == 0u) return;
    call_pointer(game, word(game, word(game, object) + 0u), {object, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

GT_FUNCTION(0x088940E4u, func_088940E4, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x088940ECu, func_088940EC, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08894100u, func_08894100, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 4u;
}

GT_FUNCTION(0x0889410Cu, func_0889410C, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0x4u;
}

// Copies four words of a1 into the object behind a0.
GT_FUNCTION(0x08894118u, func_08894118, Word, (Game &game, u32 a0, u32 source)) {
    const u32 object = word(game, a0);
    const u32 last = word(game, source + 0xCu);
    const u32 first = word(game, source);
    const u32 second = word(game, source + 0x4u);
    const u32 third = word(game, source + 0x8u);
    put(game, object + 0x10u, last);
    put(game, object + 0x4u, first);
    put(game, object + 0x8u, second);
    put(game, object + 0xCu, third);
    return object;
}

GT_FUNCTION(0x08894140u, func_08894140, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(20);
}

// func_0889414C(this) -> the object at +0x0, plus 0x14.
GT_FUNCTION(0x0889414Cu, func_0889414C, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0x14u;
}

// Copies a pair into the target object.
GT_FUNCTION(0x08894158u, func_08894158, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 target = word(game, a0);
    const u32 second = word(game, a1 + 0x4u);
    const u32 first = word(game, a1);
    put(game, target + 0x18u, second);
    put(game, target + 0x14u, first);
    return second;
}

GT_FUNCTION(0x08894170u, func_08894170, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(28);
}

// Object member addresses: func_0889417C (+0x1C), func_08894100 (+0x4) of the object +0x0; func_08829314 (+0xC) of the
// object +0x18; organizer::func_0885EE70 (+0x3F80), the handler of Organizer::get_game_condition, itself unregistered (+0x3F88), func_0885E710 (+0x5CC) of the object +0x0.
GT_FUNCTION(0x0889417Cu, func_0889417C, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 28u;
}

// Copies a pair into the target object.
GT_FUNCTION(0x08894188u, func_08894188, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 target = word(game, a0);
    const u32 second = word(game, a1 + 0x4u);
    const u32 first = word(game, a1);
    put(game, target + 0x20u, second);
    put(game, target + 0x1Cu, first);
    return second;
}

// ---- 0x08894328: byte-identical body to 0x08862C4C. ----
GT_FUNCTION(0x08894328u, func_08894328, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, self + 4u);
    if (inner == 0u) return;
    const u32 vtable = word(game, inner);
    const u32 target = word(game, vtable);
    call_pointer(game, target, {inner, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

// 0x0889464C: 0x08898EE8(a0), the vtable 0x08CC1E08 at +0, and the word at +0x54 cleared; v0 keeps the vtable.
GT_FUNCTION(0x0889464Cu, func_0889464C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08898EE8(game, self);
    put(game, self, 0x08CC1E08u);
    put(game, self + 0x54u, 0u);
    return 0x08CC1E08u;
}

GT_FUNCTION(0x08894680u, func_08894680, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08898EE8(game, self);
        put(game, self, 0x08CC1E08u);
    }
    put(game, self + 0x54u, 0u);
}

GT_FUNCTION(0x088946B4u, func_088946B4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1E08u);
    return func_08898F78(game, self);
}

GT_FUNCTION(0x088946C4u, func_088946C4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1E08u);
    return func_08898F78(game, self);
}

GT_FUNCTION(0x088946D4u, func_088946D4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1E08u);
    {
        Frame frame(game, 0x10u);
        func_08898F78(game, self);
    }
    func_08B64654(game, self);
}

// Writes a "/", 2 header and advances the object's counter, filling the amount for its current stage.
GT_FUNCTION(0x08894708u, func_08894708, Word, (Game &game, u32 self, u32 out)) {
    put8(game, out, 0x2Fu);
    put8(game, out + 0x1u, 0x2u);
    const s32 count = static_cast<s32>(word(game, self + 0x54u) + 1u);
    put(game, self + 0x54u, static_cast<u32>(count));
    if (count < 0x12C) {
        put16(game, out + 0x8u, 0x400u);
    } else if (count < 0x258) {
        put16(game, out + 0xAu, 0x1000u);
    } else if (count < 0x384) {
        put16(game, out + 0xCu, 0x800u);
    } else if (count < 0x4B0) {
        put16(game, out + 0xAu, 0x1000u);
    } else {
        put(game, self + 0x54u, 0u);
    }
    return 1u;
}

GT_FUNCTION(0x08894770u, func_08894770, Word, (Game &game, u32 self, u32, u32 destination)) {
    Frame frame(game, 0x10u);
    const u32 size = func_08898230(game);
    gt_libc_memset(game, destination, 0u, size);
    const u32 value = word(game, self + 0x54u);
    for (u32 byte = 0u; byte < 4u; ++byte) put8(game, destination + byte, value >> (8u * byte));
    return destination + func_08898230(game);
}

// func_088947F8 (a0 = object, a1 -> +0x54, a2 -> +0x58): func_08898EE8(object) builds the base and 0x08CC1EA0 replaces
// the vtable; v0 ends as that vtable.
GT_FUNCTION(0x088947F8u, func_088947F8, Word, (Game &game, u32 self, u32 at_54, u32 at_58)) {
    Frame frame(game, 0x10u);
    func_08898EE8(game, self);
    put(game, self + 0x58u, at_58);
    put(game, self, 0x08CC1EA0u);
    put(game, self + 0x54u, at_54);
    return 0x08CC1EA0u;
}

// func_08894848(this, a, b): func_08898EE8(this, a, b), +0x58 = b, vtable 0x08CC1EA0, +0x54 = a.
GT_FUNCTION(0x08894848u, func_08894848, Void, (Game &game, u32 self, u32 a, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08898EE8(game, self);
    }
    put(game, self + 88u, b);
    put(game, self, 0x08CC1EA0u);
    put(game, self + 84u, a);
}

GT_FUNCTION(0x08894898u, func_08894898, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1EA0u);
    return func_08898F78(game, self);
}

GT_FUNCTION(0x088948A8u, func_088948A8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1EA0u);
    return func_08898F78(game, self);
}

GT_FUNCTION(0x088948B8u, func_088948B8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1EA0u);
    {
        Frame frame(game, 0x10u);
        func_08898F78(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088948ECu, func_088948EC, Word, (Game &)) {
    return 1u;
}

// func_088948F4(this, _, n) -> n + func_08898230(), after the virtual +0x4C of the object +0x54.
GT_FUNCTION(0x088948F4u, func_088948F4, Word, (Game &game, u32 a0, u32 a1, u32 n)) {
    const u32 object = word(game, a0 + 84u);
    Frame frame(game, 0x10u);
    call_pointer(game, word(game, word(game, object) + 76u), {object, a1, n});
    return n + func_08898230(game);
}

// func_08894930(this, a1, base) -> base + func_08898230() after this->+0x54's virtual +0x50.
GT_FUNCTION(0x08894930u, func_08894930, Word, (Game &game, u32 a0, u32 a1, u32 base)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, a0 + 0x54u);
    call_virtual(game, object, 0x50u, {object, a1});
    return base + func_08898230(game);
}

// func_08894998(this, flag): func_088F88E4(this, flag), then the kind-1 message (func_088B1468) to this's pair
// +0x54 / +0x58.
GT_FUNCTION(0x08894998u, func_08894998, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    (void)func_088F88E4(game, self, flag);
    put(game, frame.at(0u), word(game, self + 84u));
    put(game, frame.at(4u), word(game, self + 88u));
    func_088B1468(game, frame.at(0u), flag);
}

// func_088949E8(this, flag): func_088F88FC(this, flag), then func_088B14B4 of the 64-bit +0x54 and flag.
GT_FUNCTION(0x088949E8u, func_088949E8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    (void)func_088F88FC(game, self, flag);
    put(game, frame.at(0u), word(game, self + 84u));
    put(game, frame.at(4u), word(game, self + 88u));
    func_088B14B4(game, frame.at(0u), flag);
}

GT_FUNCTION(0x08894A38u, func_08894A38, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 flag = a1 & 0xFFu;
    const u32 pair_value = frame.at(0x0u);
    func_088F8914(game);
    put(game, pair_value, word(game, self + 0x54u));
    put(game, pair_value + 4u, word(game, self + 0x58u));
    return func_088B13CC(game, pair_value, flag);
}

// func_08894A88(self, flag, value): send_pair over self+0x54.
GT_FUNCTION(0x08894A88u, func_08894A88, Word, (Game &game, u32 self, u32 a1, u32 value)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    func_088F891C(game);
    const u32 copy = frame.at(0u);
    put(game, copy, word(game, self + 0x54u));
    put(game, copy + 4u, word(game, self + 0x54u + 4u));
    if (flag != 0u && signed_of(value) < 0) {
        return func_088B1418(game, copy);
    }
    return func_088B1658(game, copy, flag != 0u ? value : 0u);
}

// func_08894B04 / func_08896724(this, _, a, b): func_088F8940(...), then func_088B1500(&{this's words +0x54/+0x58 (+0x58/+0x5C)}, ., a, b).
GT_FUNCTION(0x08894B04u, func_08894B04, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    (void)func_088F8940(game);
    put(game, frame.at(0u), word(game, self + 84u));
    put(game, frame.at(4u), word(game, self + 88u));
    (void)func_088B1500(game, frame.at(0u), a1, a2, a3);
}

GT_FUNCTION(0x08894B60u, func_08894B60, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08894B68u, func_08894B68, Word, (Game &, u32 first)) {
    return first;
}

// func_08894D88(self) -> a signed halfword from three reads of the bit reader at self + 0x28 (func_08B1C958(reader, bits)):
// k = 3 bits, sign = 1 bit, then table[k] + (2k + 1 bits), with table the halfwords at 0x08CDD07C; negated when sign.
GT_FUNCTION(0x08894D88u, func_08894D88, Word, (Game &game, u32 a0)) {
    constexpr u32 kTable = 0x08CDD07Cu;
    const u32 reader = a0 + 0x28u;
    Frame frame(game, 0x20u);
    const u32 twice = static_cast<u32>(func_08B1C958(game, reader, 3u)) << 1;
    const u32 negative = static_cast<u32>(func_08B1C958(game, reader, 1u));
    const u32 low = static_cast<u32>(func_08B1C958(game, reader, twice + 1u));
    u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>((low + u16_at(game, kTable + twice)))));
    if (negative != 0u) value = static_cast<u32>(static_cast<s32>(static_cast<s16>((0u - value))));
    return value;
}

// func_088F0F9C with other constants:
GT_FUNCTION(0x08894E10u, func_08894E10, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x18u, static_cast<u8>(1u));
    return 1u;
}

GT_FUNCTION(0x08894E1Cu, func_08894E1C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 20u, value);
}

GT_FUNCTION(0x08895074u, func_08895074, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08894B68(game, a0);
    return __builtin_bswap32(word(game, object + 0x18u));
}

GT_FUNCTION(0x08895098u, func_08895098, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08894B68(game, a0);
    return __builtin_bswap32(word(game, object + 0xCu));
}

GT_FUNCTION(0x088950BCu, func_088950BC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08894B68(game, a0);
    return __builtin_bswap32(word(game, object + 8u));
}

GT_FUNCTION(0x08895544u, func_08895544, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    return call_address(game, word(game, self + 0x14u) == 1u ? 0x088950E0u : 0x088951FCu, {self, a1}).v0;
}

GT_FUNCTION(0x08895A88u, func_08895A88, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    return call_address(game, word(game, self + 0x14u) == 1u ? 0x08894F64u : 0x088955D4u, {self, a1}).v0;
}

// 0x08895BFC(self): zeroes the func_08B36018 range word(self) + 0x20 .. word(self + 4), then fills the record
// func_08894B60 returns with zeros (and the byte-swapped word at +0x14), resets the object's counters and zeroes the
// two func_0892B440 blocks.
GT_FUNCTION(0x08895BFCu, func_08895BFC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_memset(game, word(game, self) + 0x20u, 0u, word(game, self + 4u) - 0x20u);
    const u32 record = func_08894B60(game, word(game, self));
    put(game, record + 8u, 0u);
    put(game, record + 0xCu, 0u);
    put(game, record + 0x10u, 0u);
    put(game, record + 0x1Cu, 0u);
    put(game, record + 0x14u, __builtin_bswap32(word(game, self + 0x14u)));
    put(game, record + 0x18u, 0u);
    put(game, self + 0xCu, 0x20u);
    const u32 block = word(game, self + 0x1Cu);
    put(game, self + 8u, 0u);
    put(game, self + 0x10u, 0u);
    func_0892B440(game, block);
    func_0892B440(game, block + 0x20u);
    put(game, block + 0x40u, 0u);
    put8(game, self + 0x18u, 0u);
    put(game, self + 0x24u, 0u);
}

// 0x08895C9C (a0 = self): a 0x44-byte block with 0x0892B440(block) and 0x0892B440(block+0x20), +0x40 = 0, stored at
// +0x1C; the guarded global 0x08D75ED8 / 0x08D75EE0 (vtable 0x08CC1F30) goes to +0x20; 0x08B1C920(self+0x28) runs and then
// +0x14 / +4 / +0 / +8 / +0xC / +0x24 / byte +0x18 zero; word(self+0x28) is copied to self+0x2C, +0x34 = 0, byte +0x30 = 0.
// v0 = word(self+0x28).
GT_FUNCTION(0x08895C9Cu, func_08895C9C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x44u));
    func_0892B440(game, block);
    func_0892B440(game, block + 0x20u);
    put(game, block + 0x40u, 0u);
    put(game, self + 0x1Cu, block);
    if (s8_at(game, 0x08D75ED8u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D75ED8u)) != 0u) {
            put(game, 0x08D75EE0u, 0x08CC1F30u);
            func_08B64494(game, 0x08D75ED8u);
        }
    }
    put(game, self + 0x20u, 0x08D75EE0u);
    func_08B1C920(game, self + 0x28u);
    const u32 head = word(game, self + 0x28u);
    put(game, self + 0x14u, 0u);
    put(game, self + 4u, 0u);
    put(game, self, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x24u, 0u);
    put8(game, self + 0x18u, 0u);
    put(game, self + 0x2Cu, head);
    put(game, self + 0x34u, 0u);
    put8(game, self + 0x30u, 0u);
    return head;
}

// func_08895E74(this, a, b, c): +0x60 = a, with b: +0x6C = b and the byte +0xF8 = 1, else the byte +0xF8 = 0; +0x68 = c, flags
// cleared, the virtual +0x1C(this, 1), +0xFC = 0.
GT_FUNCTION(0x08895E74u, func_08895E74, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self + 96u, a1);
    if (a2 != 0u) {
        put(game, self + 108u, a2);
        put8(game, self + 248u, 1u);
    } else {
        put8(game, self + 248u, 0u);
    }
    const u32 target = word(game, word(game, self) + 28u);
    put(game, self + 104u, a3);
    put8(game, self + 168u, 0u);
    put8(game, self + 169u, 0u);
    put(game, self + 236u, 0u);
    put8(game, self + 240u, 0u);
    put8(game, self + 241u, 0u);
    put(game, self + 244u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)call_pointer(game, target, {self, 1u});
    }
    put(game, self + 252u, 0u);
}

// Clears the fields of a sub-state.
GT_FUNCTION(0x08895EE4u, func_08895EE4, Void, (Game &game, u32 self)) {
    put8(game, self + 0xF0u, 0u);
    put(game, self + 0x6Cu, 0u);
    put8(game, self + 0xA8u, 0u);
    put8(game, self + 0xA9u, 0u);
    put(game, self + 0xECu, 0u);
}

// func_08895EFC(this) -> 1 when func_0889717C(&this->member20) is clear and the byte at +0xF8 is 1.
GT_FUNCTION(0x08895EFCu, func_08895EFC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const bool busy = func_0889717C(game, self + 0x20u) != 0u;
    return (!busy && u8_at(game, self + 0xF8u) == 1u) ? 1u : 0u;
}

// Whether the word at a0+0x68 equals a1.
GT_FUNCTION(0x08895F44u, func_08895F44, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 0x68u);
    return value == a1 ? 1u : 0u;
}

// func_08895F54(this): when the virtual +0x24(this) is non-zero: func_08895BFC / func_08894E24(this + 0x70) by the byte +0xA8,
// then +0xB0 = +0xAC = 0 and the byte +0xA9 = 1.
GT_FUNCTION(0x08895F54u, func_08895F54, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    if (call_pointer(game, word(game, word(game, self) + 36u), {self}).v0 == 0u) return;
    if (u8_at(game, self + 168u) == 0u)
        (void)func_08895BFC(game, self + 112u);
    else
        (void)func_08894E24(game, self + 112u);
    put(game, self + 176u, 0u);
    put8(game, self + 169u, 1u);
    put(game, self + 172u, 0u);
}

// func_08895FBC(self): nothing unless self's virtual slot 0x24 answers nonzero; then self->+0xA9 (byte) = 0 and, with
// part = self + 0x70: a tail jump to func_08894E10(part) when self->+0xA8 is set, otherwise func_08894EC4(part) and a
// tail jump to func_08894E8C(part, self->+0xAC).
GT_FUNCTION(0x08895FBCu, func_08895FBC, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 part = self + 0x70u;
    Frame frame(game, 0x10u);
    if ((result = call_virtual(game, self, 0x24u, {self}).v0) == 0u) return result;
    answer = u8_at(game, self + 0xA8u);
    put8(game, self + 0xA9u, 0u);
    if (answer != 0u) { frame.close();
                        return func_08894E10(game, part);  }
    func_08894EC4(game, part);
    frame.close();
    return func_08894E8C(game, part, word(game, self + 0xACu));
}

// func_08896040(this): byte +0xA8 = 0, then func_08895AC4(this + 0x70) (tail call).
GT_FUNCTION(0x08896040u, func_08896040, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put8(game, a0 + 168u, 0u);
    func_08895AC4(game, a0 + 112u, a1, a2);
}

// func_0889604C(this): the byte at +0xA8 = 1, then func_08895B80(this + 0x70).
GT_FUNCTION(0x0889604Cu, func_0889604C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put8(game, a0 + 0xA8u, 1u);
    func_08895B80(game, a0 + 0x70u, a1, a2);
}

// Clears the word +0xEC and the byte +0xF0, then tail-jumps to func_08895AC4(self + 0xB4); v0 = self.
GT_FUNCTION(0x0889605Cu, func_0889605C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put(game, self + 0xECu, 0u);
    put8(game, self + 0xF0u, 0u);
    func_08895AC4(game, self + 0xB4u, a1, a2);
}

GT_FUNCTION(0x08896070u, func_08896070, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 answer = 0u;
    answer = a0;
    put(game, a0 + 0xECu, 1u);
    const u32 next_a0 = a0 + (0xB4u);
    put8(game, answer + 0xF0u, 0u);
    put8(game, answer + 0xF1u, 0u);
    func_08895B80(game, next_a0, a1, a2);
}

// func_0889617C(this, x): func_0892BB1C(+0x6C, x) when there is a +0x6C object, x, the byte +0xA8 clear,
// func_0889717C(this + 0x20) false and the bytes +0xB / +0x8 clear.
GT_FUNCTION(0x0889617Cu, func_0889617C, Void, (Game &game, u32 self, u32 x)) {
    // v0 at every return is the last value tested.
    u32 tested = word(game, self + 0x6Cu);
    if (tested != 0u && x != 0u) {
        tested = u8_at(game, self + 0xA8u);
        if (tested == 0u) {
            {
                Frame frame(game, 0x10u);
                tested = func_0889717C(game, self + 0x20u);
            }
            if (tested == 0u) tested = u8_at(game, self + 0xBu);
            if (tested == 0u) tested = u8_at(game, self + 0x8u);
            if (tested == 0u) {
                func_0892BB1C(game, word(game, self + 0x6Cu), x);
                return;
            }
        }
    }
}

// True when the flag at +0xA8 is set and the one at +0xA9 is not.
GT_FUNCTION(0x08896204u, func_08896204, Word, (Game &game, u32 self)) {
    const u32 result = u8_at(game, self + 0xA8u) != 0u && u8_at(game, self + 0xA9u) == 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x08896350u, func_08896350, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    put(game, a1, func_0892B918(game, word(game, self + 0x68u)));
    put8(game, a2, func_0892B940(game, word(game, self + 0x68u)));
    return 1u;
}

// func_088DAAA4 with other constants:
GT_FUNCTION(0x088963A4u, func_088963A4, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 108u);
    if (member == 0u) return 0u;
    return func_0892BB84(game, member);
}

// func_08896524(_, _, buffer) -> buffer + func_08898230(): the func_08898230() bytes of buffer cleared (func_08B36018).
GT_FUNCTION(0x08896524u, func_08896524, Word, (Game &game, u32, u32, u32 buffer)) {
    Frame frame(game, 0x10u);
    const u32 size = func_08898230(game);
    (void)gt_libc_memset(game, buffer, 0u, size);
    return buffer + func_08898230(game);
}

// func_08896564(a0, a1, base) -> base + func_08898230(a0, a1, base).
GT_FUNCTION(0x08896564u, func_08896564, Word, (Game &game, u32, u32, u32 base)) {
    Frame frame(game, 0x10u);
    return base + func_08898230(game);
}

// func_088965B8(this, flag): pair_flag with func_088F88E4 and func_088B1468.
GT_FUNCTION(0x088965B8u, func_088965B8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    (void)func_088F88E4(game, self, flag);
    put(game, frame.at(0u), word(game, self + 88u));
    put(game, frame.at(4u), word(game, self + 92u));
    return func_088B1468(game, frame.at(0u), flag);
}

// func_08896608(this, flag): pair_flag with func_088F88FC and func_088B14B4.
GT_FUNCTION(0x08896608u, func_08896608, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    (void)func_088F88FC(game, self, flag);
    put(game, frame.at(0u), word(game, self + 88u));
    put(game, frame.at(4u), word(game, self + 92u));
    return func_088B14B4(game, frame.at(0u), flag);
}

// func_08896658(this, flag): func_088F8914(this, flag's low byte), then func_088B13CC(&pair, that byte) with pair the
// words at this + 0x58 / + 0x5C.
GT_FUNCTION(0x08896658u, func_08896658, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    const u32 low = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    func_088F8914(game);
    answer = word(game, self + 0x58u);
    kept_v1 = word(game, self + 0x5Cu);
    put(game, frame.at(0u), answer);
    put(game, frame.at(4u), kept_v1);
    return func_088B13CC(game, frame.at(0u), low);
}

// func_088966A8(self, flag, value): send_pair over self+0x58.
GT_FUNCTION(0x088966A8u, func_088966A8, Word, (Game &game, u32 self, u32 a1, u32 value)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    func_088F891C(game);
    const u32 copy = frame.at(0u);
    put(game, copy, word(game, self + 0x58u));
    put(game, copy + 4u, word(game, self + 0x58u + 4u));
    if (flag != 0u && signed_of(value) < 0) {
        return func_088B1418(game, copy);
    }
    return func_088B1658(game, copy, flag != 0u ? value : 0u);
}

GT_FUNCTION(0x08896724u, func_08896724, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    (void)func_088F8940(game);
    put(game, frame.at(0u), word(game, self + 88u));
    put(game, frame.at(4u), word(game, self + 92u));
    (void)func_088B1500(game, frame.at(0u), a1, a2, a3);
}

// func_08896780(this, state, extra): with this[0x6C] non-zero and this[0xA8] set, a set byte this[0xA9] is cleared when func_08895544(this + 0x70) answers 0 (mode 0); with this[0xA8] clear, this[0xC] clear picks func_0892BB10() -> func_0892B4B0(state, ..), func_0892B440(state) and state[0xE] = 1 (mode 0); this[0xC] set and this[0xB] set the same with state[0xA] = 1
// (mode 0); this[0xC] set and this[0xB] clear only func_0892B4B0(state, func_0892BB10()) (mode 1); then a set this[0xA9] with func_08895A88(this + 0x70, state) == 0 clears it, func_08894E8C(this + 0x70, this[0xAC]) runs and this[0xB0] = this[0xAC]. func_0889608C(this, state) follows; this[0xFC] is -1 unless the mode is 1: then func_08896228(this) == 0 sets
// it to 0 and otherwise increments it. With this[0x60] and this[0x6C] non-zero and this[0xB] clear, the 8 entries of func_0892B968() (when its [4] is non-zero) each ask func_0892B428(o, i) and call the virtual slot 0xC4 of this[0x60] with (extra, i) for those answered. v0 = 1.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, self + 0x6Cu) != 0u)`; `if (byte_u(rt, self + 0xA8u) != 0u)`; `if (byte_u(rt, self + 0xA9u) != 0u)`; `if (call_set(rt, ctx, 0x08895544u, {sink}) == 0u) put8(rt, self + 0xA9u, 0u);`; `if (byte_u(rt, self + 0xCu) == 0u || byte_u(rt, self + 0xBu) != 0u)`; `put16(rt, state + (byte_u(rt, self + 0xCu) == 0u ? 0xEu : 0xAu), 1u);`; `if (byte_u(rt, self + 0xA9u) != 0u && call_set(rt, ctx, 0x08895A88u, {sink, state}) == 0u)`; `if (mode != 1u)`; `} else if (call_set(rt, ctx, 0x08896228u, {self}) == 0u)`; `if (word(rt, self + 0x60u) != 0u && word(rt, self + 0x6Cu) != 0u && byte_u(rt, self + 0xBu) == 0u)`; `if (word(rt, table + 4u) != 0u)`; `for (u32 i = 0u; i != 8u;)`; `if (asked != 0u)`
GT_FUNCTION(0x08896780u, func_08896780, Word, (Game &game, u32 self, u32 state, u32 extra)) {
    Frame frame(game, 0x20u);
    u32 mode = 0u;  // s3
    const u32 sink = self + 0x70u;
    if (word(game, self + 0x6Cu) != 0u) {
        if (u8_at(game, self + 0xA8u) != 0u) {
            if (u8_at(game, self + 0xA9u) != 0u) {
                if (func_08895544(game, sink, state) == 0u) put8(game, self + 0xA9u, 0u);
            }
        } else {
            if (u8_at(game, self + 0xCu) == 0u || u8_at(game, self + 0xBu) != 0u) {
                const u32 level = func_0892BB10(game, word(game, self + 0x6Cu));
                func_0892B4B0(game, state, level);
                func_0892B440(game, state);
                put16(game, state + (u8_at(game, self + 0xCu) == 0u ? 0xEu : 0xAu), 1u);
            } else {
                mode = 1u;
                const u32 level = func_0892BB10(game, word(game, self + 0x6Cu));
                func_0892B4B0(game, state, level);
            }
            if (u8_at(game, self + 0xA9u) != 0u && func_08895A88(game, sink, state) == 0u) {
                put8(game, self + 0xA9u, 0u);
                func_08894E8C(game, sink, word(game, self + 0xACu));
                put(game, self + 0xB0u, word(game, self + 0xACu));  // the delay slot of the j
            }
        }
    }
    func_0889608C(game, self, state);
    if (mode != 1u) {
        put(game, self + 0xFCu, 0xFFFFFFFFu);
    } else if (func_08896228(game, self) == 0u) {
        put(game, self + 0xFCu, 0u);  // the delay slot of the beql
    } else {
        put(game, self + 0xFCu, word(game, self + 0xFCu) + 1u);
    }
    if (word(game, self + 0x60u) != 0u && word(game, self + 0x6Cu) != 0u && u8_at(game, self + 0xBu) == 0u) {
        const u32 table = func_0892B968(game, word(game, self + 0x6Cu));
        if (word(game, table + 4u) != 0u) {
            for (u32 i = 0u; i != 8u;) {
                const u32 asked = func_0892B428(game, table, i);
                const u32 entry = i;
                ++i;  // the delay slot of the beqz
                if (asked != 0u) {
                    const u32 owner = word(game, self + 0x60u);
                    call_pointer(game, word(game, word(game, owner) + 0xC4u), {owner, extra, entry});
                }
            }
        }
    }
    return 1u;
}

// func_08896A08(this, a, b): func_08898EE8(this), vtable 0x08CC1F60, +0x68 = -1, +0x58 = a, +0x5C = b, +0x60 = +0x6C = 0,
// func_08895D88(this + 0x70), flags and words cleared, func_08895D88(this + 0xB4), byte +0xF8 = 1, more words cleared.
GT_FUNCTION(0x08896A08u, func_08896A08, Void, (Game &game, u32 self, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    (void)func_08898EE8(game, self);
    put(game, self, 0x08CC1F60u);
    put(game, self + 104u, 0xFFFFFFFFu);
    put(game, self + 88u, a);
    put(game, self + 92u, b);
    put(game, self + 96u, 0u);
    put(game, self + 108u, 0u);
    (void)func_08895D88(game, self + 112u);
    put8(game, self + 168u, 0u);
    put8(game, self + 169u, 0u);
    put(game, self + 172u, 0u);
    put(game, self + 176u, 0u);
    (void)func_08895D88(game, self + 180u);
    put8(game, self + 248u, 1u);
    put(game, self + 252u, 0u);
    put(game, self + 236u, 0u);
    put8(game, self + 240u, 0u);
    put(game, self + 244u, 0u);
}

GT_FUNCTION(0x08896AA0u, func_08896AA0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC1F60u);
        func_08B1C950(game);
        const u32 first = word(game, self + 0xD4u);
        if (first != 0u) {
            const u32 fn = word(game, word(game, first));
            call_pointer(game, fn, {first, word(game, self + 0xD0u)});
            put(game, self + 0xD4u, 0u);
            put(game, self + 0xD0u, 0u);
        }
        func_08B1C950(game);
        const u32 second = word(game, self + 0x90u);
        if (second != 0u) {
            const u32 fn = word(game, word(game, second));
            call_pointer(game, fn, {second, word(game, self + 0x8Cu)});
            put(game, self + 0x90u, 0u);
            put(game, self + 0x8Cu, 0u);
        }
    }
    return func_08898F78(game, self);
}

// 0x08896B40 (a0 = object): store the vtable, release a0+0xDC, then release the two member blocks at +0xD0 / +0x8C
// through their vtable's first slot, and tail-call 0x08898F78.
GT_FUNCTION(0x08896B40u, func_08896B40, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 block1 = self + 0x8Cu;  // s2
    const u32 block2 = self + 0xD0u;  // s1
    put(game, self, 0x08CC1F60u);
    func_08B1C950(game);
    const u32 holder1 = word(game, block2 + 4u);
    if (holder1 != 0u) {
        const u32 argument_value = word(game, block2);
        call_pointer(game, word(game, word(game, holder1)), {holder1, argument_value});
        put(game, block2 + 4u, 0u);
        put(game, block2, 0u);
    }
    func_08B1C950(game);
    const u32 holder2 = word(game, block1 + 4u);
    if (holder2 != 0u) {
        const u32 argument_value = word(game, block1);
        call_pointer(game, word(game, word(game, holder2)), {holder2, argument_value});
        put(game, block1 + 4u, 0u);
        put(game, block1, 0u);
    }
    frame.close();
    return func_08898F78(game, self);
}

// 0x08896BE0 (a0 = object): the destructor. Store the vtable 0x08CC1F60, run func_08B1C950 on +0xDC, release the
// member at +0xD0 through the virtual at its vtable +0 (a1 = the word at +0xD0) when +0xD4 holds one, run
// func_08B1C950 on +0x98 and release the member at +0x8C the same way, then func_08898F78(a0) and continue in the
// tail call func_08B64654(a0).
GT_FUNCTION(0x08896BE0u, func_08896BE0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC1F60u);
    func_08B1C950(game);
    const u32 first = word(game, self + 0xD0u + 4u);
    if (first != 0u) {
        call_pointer(game, word(game, word(game, first)), {first, word(game, self + 0xD0u)});
        put(game, self + 0xD0u + 4u, 0u);
        put(game, self + 0xD0u, 0u);
    }
    func_08B1C950(game);
    const u32 second = word(game, self + 0x8Cu + 4u);
    if (second != 0u) {
        call_pointer(game, word(game, word(game, second)), {second, word(game, self + 0x8Cu)});
        put(game, self + 0x8Cu + 4u, 0u);
        put(game, self + 0x8Cu, 0u);
    }
    func_08898F78(game, self);
    frame.close();
    func_08B64654(game, self);
}

// Clears the three words at +4.
GT_FUNCTION(0x08896C88u, func_08896C88, Word, (Game &game, u32 entry)) {
    for (u32 index = 0u; index != 3u; ++index, entry += 0x4u) put(game, entry + 0x4u, 0u);
    return 3u;
}

// func_089099F4 with other constants:
GT_FUNCTION(0x08896CA8u, func_08896CA8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0u);
    return func_08896C88(game, a0);
}

// func_08896CB0(this): +0x0 = 0, then func_08896C88(this) (tail call).
GT_FUNCTION(0x08896CB0u, func_08896CB0, Void, (Game &game, u32 a0)) {
    put(game, a0, 0u);
    func_08896C88(game, a0);
}

GT_FUNCTION(0x08896CB8u, func_08896CB8, Void, (Game &)) {
}

GT_FUNCTION(0x08896CC0u, func_08896CC0, Void, (Game &)) {
}

// func_08896CC8(this, i, v): the word i of the array at +0x4 = v.
GT_FUNCTION(0x08896CC8u, func_08896CC8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, a0 + (a1 << 2) + 4u, a2);
}

GT_FUNCTION(0x08896D7Cu, func_08896D7C, Word, (Game &game, u32 a0)) {
    put8(game, a0, 0xFFu);
    put8(game, a0 + 3u, 0u);
    put8(game, a0 + 1u, 0u);
    put8(game, a0 + 2u, 0u);
    return 0xFFFFFFFFu;
}

// Fills the 0x20-byte block at a0 with a fixed header: zero words at +0 and +4, zero bytes at +8..+0xB and +0x1C..+0x1F,
// the byte pattern 'd' (0x64) +0xC, "0011" +0xD, 'm' (0x6D) +0x10, "001b0012" +0x11 (0x30 '0', 0x31 '1', 0x32 '2', 0x62 'b');
// then 0x08896D7C runs with a0 = block + 0x20.
GT_FUNCTION(0x08896D94u, func_08896D94, Word, (Game &game, u32 block)) {
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put8(game, block + 0x8u, 0u);
    put8(game, block + 0x9u, 0u);
    put8(game, block + 0xAu, 0u);
    put8(game, block + 0xBu, 0u);
    put8(game, block + 0xCu, 0x64u);
    put8(game, block + 0xDu, 0x30u);
    put8(game, block + 0xEu, 0x30u);
    put8(game, block + 0xFu, 0x31u);
    put8(game, block + 0x10u, 0x6Du);
    put8(game, block + 0x11u, 0x30u);
    put8(game, block + 0x12u, 0x30u);
    put8(game, block + 0x13u, 0x31u);
    put8(game, block + 0x14u, 0x62u);
    put8(game, block + 0x15u, 0x30u);
    put8(game, block + 0x16u, 0x30u);
    put8(game, block + 0x17u, 0x31u);
    put8(game, block + 0x18u, 0x62u);
    put8(game, block + 0x19u, 0x30u);
    put8(game, block + 0x1Au, 0x30u);
    put8(game, block + 0x1Bu, 0x32u);
    put8(game, block + 0x1Cu, 0u);
    put8(game, block + 0x1Du, 0u);
    put8(game, block + 0x1Eu, 0u);
    put8(game, block + 0x1Fu, 0u);
    return func_08896D7C(game, block + 0x20u);
}

GT_FUNCTION(0x08896E28u, func_08896E28, Word, (Game &game, u32 a0)) {
    return func_08896D94(game, a0);
}

GT_FUNCTION(0x08896E30u, func_08896E30, Word, (Game &game, u32 a0)) {
    return func_08896D94(game, a0);
}

GT_FUNCTION(0x08896EC8u, func_08896EC8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08896E38(game, a0, a1);
}

GT_FUNCTION(0x08896ED0u, func_08896ED0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08896E38(game, a0, a1);
}

GT_FUNCTION(0x08896ED8u, func_08896ED8, Void, (Game &game, u32 a0)) {
    func_08896D94(game, a0);
}

// Stores a byte-swapped 1 at +0x9C.
GT_FUNCTION(0x08896EE8u, func_08896EE8, Word, (Game &game, u32 a0)) {
    const u32 inner = word(game, a0);
    const u32 swapped = __builtin_bswap32(1u);
    put(game, inner + 0x9Cu, swapped);
    return swapped;
}

GT_FUNCTION(0x08896FB0u, func_08896FB0, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08896FB8u, func_08896FB8, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08896FDCu, CarDriverParameter_assist_tcs, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return u8_at(game, kept_v1 + 142u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08897030u, CarDriverParameter_steering_assist_type, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return static_cast<u32>(s8_at(game, kept_v1 + 144u));
}

GT_FUNCTION(0x0889703Cu, CarDriverParameter_set_steering_assist_type, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 144u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x08897060u, CarDriverParameter_assist_4was, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return u8_at(game, kept_v1 + 151u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08897070u, CarDriverParameter_set_assist_4was, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 151u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0889707Cu, CarDriverParameter_active_brake_level, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return static_cast<u32>(s8_at(game, kept_v1 + 147u));
}

GT_FUNCTION(0x08897088u, CarDriverParameter_set_active_brake_level, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 147u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x08897094u, CarDriverParameter_rta_unadjustable, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0u);
    return u8_at(game, kept_v1 + 153u);
}

// 0x088970A0 (a0 = object, a1 = flags): v0 = word(a0) + 0x8C; sets its +0xD byte to the old one ORed with a1.
GT_FUNCTION(0x088970A0u, CarDriverParameter_set_rta_unadjustable, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 block = word(game, a0) + 0x8Cu;
    const u32 flags = a1 | u8_at(game, block + 0xDu);
    put8(game, block + 0xDu, static_cast<u8>(flags));
}

GT_FUNCTION(0x088970B8u, CarDriverParameter_academy_flag, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return u8_at(game, kept_v1 + 149u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088970C8u, CarDriverParameter_set_academy_flag, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 149u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x088970D4u, func_088970D4, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0x8Cu;
}

GT_FUNCTION(0x088970E0u, func_088970E0, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(168);
}

// 0x08897118 (a0 = object): v0 = the signed byte at +0xB1 of word(a0) when positive, else the one at +0xB0
// (`blezl`: the delayed byte load runs only on the taken path).
GT_FUNCTION(0x08897118u, CarDriverParameter_special_driver_model_identity, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const s32 flag = s8_at(game, object + 0xB1u);
    return flag > 0 ? static_cast<u32>(flag) : static_cast<u32>(s8_at(game, object + 0xB0u));
}

// 0x08897130: a1 < 7 (signed) goes to +0xB0 of the object, otherwise to +0xB1; the other byte is cleared.
GT_FUNCTION(0x08897130u, CarDriverParameter_set_special_driver_model_identity, Word, (Game &game, u32 self, s32 value)) {
    const u32 object = word(game, self);
    if (value >= 7) {
        put8(game, object + 0xB1u, static_cast<u32>(value));
        const u32 again = word(game, self);
        put8(game, again + 0xB0u, 0u);
    } else {
        put8(game, object + 0xB1u, 0u);
        const u32 again = word(game, self);
        put8(game, again + 0xB0u, static_cast<u32>(value));
    }
    return object;
}

// True when the byte at +0xB2 of the first word is zero.
GT_FUNCTION(0x0889716Cu, func_0889716C, Word, (Game &game, u32 a0)) {
    const u32 inner = word(game, a0);
    const u32 value = static_cast<u32>(s8_at(game, inner + 0xB2u));
    return value < 1u ? 1u : 0u;
}

// 0x0889722C (a0 = holder, a1 and a2 = two values): a1 lands at word(a0) + 0xAB and a2 at +0xA8, each 10 below 10, its low
// byte below 201 and 200 from 201 on (the `movn` pair); the six bytes between the two are cleared.
GT_FUNCTION(0x0889722Cu, CarDriverParameter_set_ai_skill, Void, (Game &game, u32 a0, s32 first, s32 second)) {
    const u32 first_byte = static_cast<u32>(first) & 0xFFu;
    const u32 second_byte = static_cast<u32>(second) & 0xFFu;
    u32 at_offset_3;
    if (first < 10) {
        at_offset_3 = 10u;
    } else {
        at_offset_3 = 200u;
        if (first < 201) at_offset_3 = first_byte;  // `movn a3, a1 & 0xFF, (a1 < 201)`
    }
    u32 at_offset_0;
    if (second < 10) {
        at_offset_0 = 10u;
    } else {
        at_offset_0 = 200u;
        if (second < 201) at_offset_0 = second_byte;  // `movn a1, a2 & 0xFF, (a2 < 201)`
    }
    const u32 base = word(game, a0);
    const u32 record = base + 0xA8u;
    put8(game, record + 3u, at_offset_3);
    put8(game, record, at_offset_0);
    put8(game, record + 7u, 0u);
    put8(game, record + 1u, 0u);
    put8(game, record + 2u, 0u);
    put8(game, record + 4u, 0u);
    put8(game, record + 5u, 0u);
    put8(game, record + 6u, 0u);
}

// func_08897470(dest_ref = a0, source_ref = a1): both point at a block pointer. 0xB8 bytes of the source block go to the destination block: [0, 0x80) in 16-byte turns (four loads, then four stores), [0x80, 0x8C) (loads of +8, +0, +4 then stores), then the words +0x8C..+0x98, +0x9C, +0xA0..+0xB4 (all
// loaded first, stored with +0xB4 first and +0xB0 in the delay slot of the call). Then func_08896E38(dest_ref + 8, source_ref + 8). v0 = dest_ref.
GT_FUNCTION(0x08897470u, func_08897470, Void, (Game &game, u32 dest_ref, u32 source_ref)) {
    const Frame original_frame(game, 0x10u);
    const u32 source = word(game, source_ref);
    const u32 dest = word(game, dest_ref);
    for (u32 offset = 0u; offset < 0x80u; offset += 0x10u) {
        const u32 w0 = word(game, source + offset), w1 = word(game, source + offset + 4u), w2 = word(game, source + offset + 8u), w3 = word(game, source + offset + 0xCu);
        put(game, dest + offset, w0);
        put(game, dest + offset + 4u, w1);
        put(game, dest + offset + 8u, w2);
        put(game, dest + offset + 0xCu, w3);
    }
    {
        const u32 w88 = word(game, source + 0x88u), w80 = word(game, source + 0x80u), w84 = word(game, source + 0x84u);
        put(game, dest + 0x88u, w88);
        put(game, dest + 0x80u, w80);
        put(game, dest + 0x84u, w84);
    }
    u32 w[0xB8u / 4u] = {};
    for (u32 offset = 0x8Cu; offset <= 0xB4u; offset += 4u) w[offset / 4u] = word(game, source + offset);
    put(game, dest + 0xB4u, w[0xB4u / 4u]);
    for (u32 offset = 0x8Cu; offset <= 0xB0u; offset += 4u) put(game, dest + offset, w[offset / 4u]);  // 0xB0 is the delay slot of the jal
    func_08896E38(game, dest_ref + 8u, source_ref + 8u);
}

GT_FUNCTION(0x088975C8u, func_088975C8, Word, (Game &)) {
    return 192u;
}

// func_088975D0(this, record *out): out (192 bytes) cleared, then the 184-byte record this points at
// (+0x0) copied in.
GT_FUNCTION(0x088975D0u, func_088975D0, Word, (Game &game, u32 a0, u32 out)) {
    const u32 source = word(game, a0);
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_memset(game, out, 0u, 192u);
    }
    for (u32 k = 0u; k < 184u; ++k) put8(game, out + k, u8_at(game, source + k));
    return out + 192u;  // the original's copy code leaves the end of the 192-byte record in v0
}

// func_088978B4(this): the virtual +0x0 of the object at +0x4 with (object, +0x0), then clears both.
GT_FUNCTION(0x088978B4u, func_088978B4, Void, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x4u);
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        call_pointer(game, word(game, word(game, object)), {object, word(game, self)});
    }
    put(game, self, 0u);
    put(game, self + 0x4u, 0u);
}

// ---- 0x088978F8: byte-identical body to 0x08862C4C. ----
GT_FUNCTION(0x088978F8u, func_088978F8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, self + 4u);
    if (inner == 0u) return;
    const u32 vtable = word(game, inner);
    const u32 target = word(game, vtable);
    call_pointer(game, target, {inner, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

// Writes a 0x8C-byte object, guards two static inits, copies a 0xB5-byte record and tail-calls 08896E38.
GT_FUNCTION(0x088979C8u, func_088979C8, Word, (Game &game, u32 out, u32 src)) {
    Frame frame(game, 0x20u);
    const u32 obj = static_cast<u32>(func_08B62344(game, 0xB8u));
    const u32 s1 = obj + 0x8Cu;
    func_0894BF50(game, s1);
    gt_libc_memset(game, obj, 0u, 0x8Cu);
    func_0894BEFC(game, s1);
    put(game, obj + 0x9Cu, 0xFFFFFFFFu);
    put(game, obj + 0xA0u, 0u);
    put(game, obj + 0xA4u, 0u);
    put(game, obj + 0xA8u, 0u);
    put(game, obj + 0xACu, 0u);
    for (u32 i = 0; i <= 7u; ++i) {
        put8(game, obj + 0xB0u + i, 0u);
    }
    put(game, out, obj);

    // Static guard for 0x08D75EE8; the object's slot 0x08D75EF0 is set in the acquire path.
    if (u8_at(game, 0x08D75EE8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D75EE8u)) != 0u) {
        put(game, 0x08D75EF0u, 0x08CC1FF0u);
        func_08B64494(game, 0x08D75EE8u);
    }
    const u32 slot = 0x08D75EF0u;

    const u32 s1b = out + 0x8u;
    put(game, out + 0x4u, slot);
    func_08896E30(game, s1b);

    const u32 copy_src = word(game, src);
    const u32 copy_dst = word(game, out);
    for (u32 off = 0; off <= 0xB4u; off += 4u) {
        put(game, copy_dst + off, word(game, copy_src + off));
    }
    frame.close();
    return func_08896E38(game, s1b, src + 0x8u);
}

// func_08897B8C(holder *out): out = a new 184-byte object (func_0894BF50 / func_0894BEFC on +0x8C, the
// first 140 bytes cleared, +0x9C = -1, +0xA0..+0xB7 cleared) with the shared static 0x08D75EF0 (vtable
// 0x08CC1FF0) beside it; then func_08896E30(out + 8).
GT_FUNCTION(0x08897B8Cu, func_08897B8C, Void, (Game &game, u32 out)) {
    constexpr u32 kGuard = 0x08D75EE8u, kStatic = 0x08D75EF0u;
    {
        Frame frame(game, 0x20u);
        const u32 object = static_cast<u32>(func_08B62344(game, 184u));
        (void)func_0894BF50(game, object + 140u);
        (void)gt_libc_memset(game, object, 0u, 140u);
        (void)func_0894BEFC(game, object + 140u);
        put(game, object + 156u, 0xFFFFFFFFu);
        put8(game, object + 176u, 0u);
        put(game, object + 160u, 0u);
        put8(game, object + 183u, 0u);
        put(game, object + 172u, 0u);
        put(game, object + 164u, 0u);
        put(game, object + 168u, 0u);
        for (u32 offset = 177u; offset <= 182u; ++offset) put8(game, object + offset, 0u);
        put(game, out, object);
        if (u8_at(game, kGuard) == 0u && static_cast<u32>(func_08B6441C(game, kGuard)) != 0u) {
            put(game, kStatic, 0x08CC1FF0u);
            (void)func_08B64494(game, kGuard);
        }
        put(game, out + 4u, kStatic);
    }
    func_08896E30(game, out + 8u);
}

// 0x08897C94 (a0 = this): 0x08B62344(0xB8) allocates the object, 0x0894BF50 / 0x08B36018(0, 0x8C) /
// 0x0894BEFC initialise the block at +0x8C (the two 0x0894Bxxx calls bracket the clear), then the fields at
// +0x9C..+0xB7 are set (-1 at +0x9C, zero down to +0xB7), *this = the object and +4 gets the lazily-initialised
// static 0x08D75EF0 (guard byte 0x08D75EE8, 0x08B6441C / 0x08B64494, vtable word 0x08CC1FF0). The work then goes on
// in 0x08896E30(this + 8).
GT_FUNCTION(0x08897C94u, func_08897C94, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0xB8u));
        const u32 block = object + 0x8Cu;
        func_0894BF50(game, block);
        gt_libc_memset(game, object, 0u, 0x8Cu);
        func_0894BEFC(game, block);
        put(game, object + 0x9Cu, 0xFFFFFFFFu);
        put(game, object + 0xA0u, 0u);
        put(game, object + 0xA4u, 0u);
        put(game, object + 0xA8u, 0u);
        put(game, object + 0xACu, 0u);
        for (u32 offset = 0xB0u; offset < 0xB8u; ++offset) put8(game, object + offset, 0u);
        put(game, self, object);
        if (u8_at(game, 0x08D75EE8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D75EE8u)) != 0u) {
            put(game, 0x08D75EF0u, 0x08CC1FF0u);
            func_08B64494(game, 0x08D75EE8u);
        }
        put(game, self + 4u, 0x08D75EF0u);
    }
    return func_08896E30(game, self + 8u);
}

// func_08897D9C(holder *out, const holder *source): out built as func_08897B8C does, then the source's
// 184-byte record copied into out's and the member +0x8 assigned (func_08896E38).
GT_FUNCTION(0x08897D9Cu, func_08897D9C, Void, (Game &game, u32 out, u32 source)) {
    {
        Frame frame(game, 0x20u);
        (void)func_08897B8C(game, out);
    }
    const u32 from = word(game, source), to = word(game, out);
    for (u32 k = 0u; k < 184u; k += 4u) put(game, to + k, word(game, from + k));
    func_08896E38(game, out + 8u, source + 8u);
}

// func_08897F60(this, const record *source): func_08896EE0(this), then the 184-byte record copied into the
// one this points at (+0x0).
GT_FUNCTION(0x08897F60u, func_08897F60, Word, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08896EE0(game, self);
    }
    const u32 target = word(game, self);
    for (u32 k = 0u; k < 184u; ++k) put8(game, target + k, u8_at(game, source + k));
    return source + 192u;  // the original's copy code leaves source + 192 in v0
}

} // namespace gt::game
