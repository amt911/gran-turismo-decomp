// Functions from 088B4000 on, in address order.
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_088B4080(this, force): when forced or dirty (+0x13), the range +0x0 .. +0x0 + +0x4 is filled with -1
// (func_08BB16EC), the bitmap +0x8 of +0xC bits cleared (func_08B36018) and +0x10..+0x13 reset.
GT_FUNCTION(0x088B4080u, func_088B4080, Void, (Game &game, u32 self, u32 a1)) {
    if ((a1 & 255u) == 0u && u8_at(game, self + 19u) == 0u) return;
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0xFFFFFFFFu);
    const u32 begin = word(game, self);
    (void)func_08BB16EC(game, begin, begin + word(game, self + 4u), frame.at(0u));
    (void)gt_libc_memset(game, word(game, self + 8u), 0u, ((word(game, self + 12u) + 31u) >> 5) << 2);
    put8(game, self + 19u, 0u);
    put16(game, self + 16u, 0u);
    put8(game, self + 18u, 0u);
}

GT_FUNCTION(0x088B40F8u, func_088B40F8, Void, (Game &game, u32 a0)) {
    func_088B4080(game, a0, 0u);
}

// func_088B4100(x): func_088B4080(x, 1) (tail call).
GT_FUNCTION(0x088B4100u, func_088B4100, Void, (Game &game, u32 a0)) {
    func_088B4080(game, a0, 1u);
}

// func_088B4108(set, i, value): value 0 clears byte i of the byte array at +0; a positive value sets
// bit i of the word mask at +8 (a negative i addresses words before it, bit 0).
GT_FUNCTION(0x088B4108u, func_088B4108, Void, (Game &game, u32 set, u32 i, u32 a2)) {
    const auto value = static_cast<s32>(a2);
    if (value == 0) {
        put8(game, word(game, set) + i, 0u);
        return;
    }
    if (value <= 0) return;
    u32 at;
    u32 bit;
    if (static_cast<s32>(i) < 0) {
        const u32 k = (~i) >> 5;
        at = word(game, set + 0x8u) - (k << 2) - 4u;
        bit = ((k << 5) + 0x20u) & 31u;
    } else {
        at = word(game, set + 0x8u) + ((i >> 5) << 2);
        bit = i & 0x1Fu;
    }
    put(game, at, word(game, at) | (1u << bit));
}

// 0x088B42C8 (a0 = object, a1 = a count): the words at +0, +4, +8 and +0xC are cleared with the halfword at +0x10 and the
// bytes at +0x12 / +0x13; a non-zero count sets it at +4 and +0xC and allocates the two tables (a1 bytes and
// ((a1 + 0x1F) >> 5) words) through 0x08B6461C. A word found at +8 after the first allocation is freed with 0x08B61FC0.
GT_FUNCTION(0x088B42C8u, func_088B42C8, Void, (Game &game, u32 self, u32 count)) {
    Frame frame(game, 0x10u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 8u, 0u);
    put16(game, self + 0x10u, 0u);
    put8(game, self + 0x12u, 0u);
    put8(game, self + 0x13u, 0u);
    if (count != 0u) {
        put(game, self + 4u, count);
        put(game, self, static_cast<u32>(func_08B6461C(game, count)));
    }
    // Read after the first allocation, as the original does.
    const u32 old_table = word(game, self + 8u);
    if (old_table != 0u) func_08B61FC0(game, old_table);
    put(game, self + 0xCu, 0u);
    put(game, self + 8u, 0u);
    if (count != 0u) {
        put(game, self + 0xCu, count);
        put(game, self + 8u, static_cast<u32>(func_08B6461C(game, ((count + 0x1Fu) >> 5) << 2)));
    }
}

// Batch 165 rows (tools.family_rows).
GT_FUNCTION(0x088B4384u, func_088B4384, Word, (Game &)) {
    return 0x08CE3034u;
}

GT_FUNCTION(0x088B4390u, func_088B4390, Word, (Game &)) {
    return 549u;
}

GT_FUNCTION(0x088B4398u, func_088B4398, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3240u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x088B43E8u, func_088B43E8, Word, (Game &game, u32 self)) {
    // Runs the virtual at +0x18 only when every part of the object is set; otherwise 0.
    Frame frame(game, 0x10u);
    const u32 first = self + 4u;
    const u32 second = self + 8u;
    if (word(game, self + 4u) == 0u || word(game, self + 8u) == 0u) return 0u;
    if (word(game, second + 4u) == 0u || word(game, second + 8u) == 0u || word(game, first + 0x14u) == 0u ||
        word(game, first + 0x18u) == 0u || word(game, first + 0x1Cu) == 0u || word(game, first + 0x24u) == 0u ||
        word(game, first + 0x28u) == 0u || word(game, first + 0x2Cu) == 0u)
        return 0u;
    const u32 object = word(game, self + 0x38u);
    return call_pointer(game, word(game, word(game, object) + 0x18u), {object, first}).v0;
}

GT_FUNCTION(0x088B448Cu, func_088B448C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 4u, value);
}

GT_FUNCTION(0x088B4494u, func_088B4494, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 32u, value);
}

GT_FUNCTION(0x088B449Cu, func_088B449C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 36u, value);
}

// func_088B44A4(this) -> -1 when func_088DD0E4(this->+0x10, this->+0x14) holds, else whether
// this->ptrC's byte at +0x69E is 4.
GT_FUNCTION(0x088B44A4u, func_088B44A4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0xFFFFFFFFu;
    if (func_088DD0E4(game, word(game, self + 0x10u), word(game, self + 0x14u)) == 0u)
        result = u8_at(game, word(game, self + 0xCu) + 0x69Eu) == 4u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088B44ECu, func_088B44EC, Word, (Game &game, u32 self)) {
    return word(game, self + 40u);
}

// func_088B19BC with other constants:
GT_FUNCTION(0x088B44F4u, func_088B44F4, Word, (Game &game, u32 other, u32 self)) {
    const u32 vtable = word(game, self);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x38u), {self, other}).v0;
}

GT_FUNCTION(0x088B450Cu, func_088B450C, Word, (Game &game, u32 a0)) {
    return func_088C4A08(game, a0 + 0x4u);
}

// func_088B4568 with other constants:
GT_FUNCTION(0x088B4514u, func_088B4514, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    u32 chain = func_08BB1814(game, frame.at(0u), self + 0x3Cu);
    chain = func_08BB1840(game, chain, self + 0xF0u);
    chain = func_08BB186C(game, chain, self + 0x1B8u);
    func_08BB0E20(game, chain, self + 0x3FCu);
}

// func_088B4568(this, a1): a chain of func_08BB1898 / 18C4 / 18F0 / 0EA4 on a frame word {a1}, with this + 0x3C, + 0xF0,
// + 0x1B8 and + 0x3FC, each on what the previous returned.
GT_FUNCTION(0x088B4568u, func_088B4568, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    u32 chain = func_08BB1898(game, frame.at(0u), self + 0x3Cu);
    chain = func_08BB18C4(game, chain, self + 0xF0u);
    chain = func_08BB18F0(game, chain, self + 0x1B8u);
    func_08BB0EA4(game, chain, self + 0x3FCu);
}

// func_088B45BC(this): unless that byte is 4, resets the state at +4 and releases this->+0x2C.
GT_FUNCTION(0x088B45BCu, func_088B45BC, Void, (Game &game, u32 self)) {
    if (static_cast<s8>(u8_at(game, word(game, self + 0xCu) + 0x3u)) == 4) return;
    {
        Frame frame(game, 0x10u);
        (void)func_088C36E4(game, self + 0x4u);
    }
    func_088B5D9C(game);
}

// Whether the object at +0xC is of type 2 or has its flag at +0xE.
GT_FUNCTION(0x088B460Cu, func_088B460C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 type = static_cast<u32>(s8_at(game, object + 0x3u));
    u32 result = 0u;
    if (type == 2u || u8_at(game, object + 0xEu) != 0u) result = 1u;
    return result;
}

GT_FUNCTION(0x088B4638u, func_088B4638, Void, (Game &)) {
}

// func_088B4640(this): adds 50 to the counter at +0x8 of +0x28 (capped at 180000), the virtual +0x14 of
// the object at +0x38, then clears the byte +0x97 of +0x28.
GT_FUNCTION(0x088B4640u, func_088B4640, Void, (Game &game, u32 self)) {
    const u32 counter = word(game, self + 0x28u);
    const u32 n = word(game, counter + 0x8u);
    put(game, counter + 0x8u, static_cast<s32>(n) > 0x2BF1F ? 0x2BF20u : n + 50u);
    const u32 object = word(game, self + 0x38u);
    {
        Frame frame(game, 0x10u);
        call_address(game, word(game, word(game, object) + 0x14u), {object, self + 0x4u});
    }
    put8(game, counter + 0x97u, 0u);
}

// func_088B46A8(this): s1 = this + 8, s2 = this + 4; func_088B5534(s2[0x2C], s1); unless the byte (s1[1]->[3]) says kind 4 (v0 = s1[1], v1 = 4): o =
// func_088DF13C(s1[2], s1[3]) is the address of a float; func_088B5670(s2[0x2C], s2[0x1C], f12 = *o), func_088C37C0(s2), and the tail call func_088B5D94(s2[0x28]).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the byte being 4 (the `beq` lands on the epilogue with v0 = s1[1], v1 = 4; its delay
// slot only restores ra).
GT_FUNCTION(0x088B46A8u, func_088B46A8, Void, (Game &game, u32 a0_given)) {
    const u32 second = a0_given + 4u;
    const u32 first = a0_given + 8u;
    u32 tail_argument;
    {
        Frame frame(game, 0x10u);
        func_088B5534(game, word(game, second + 0x2Cu), first);
        const u32 pointer = word(game, first + 4u);
        if (static_cast<s8>(u8_at(game, (pointer + 3u))) == 4) {
            return;
        }
        const u32 a1 = word(game, first + 0xCu), a0 = word(game, first + 8u);
        const u32 holder = word(game, second + 0x2Cu);
        const u32 scale = func_088DF13C(game, a0, a1);
        func_088B5670(game, holder, word(game, second + 0x1Cu), float_at(game, scale));
        func_088C37C0(game, second);
        tail_argument = word(game, second + 0x28u);
    }
    func_088B5D94(game, tail_argument);
}

// func_088B4740(this): unless this->ptrC's signed byte at +3 is 4, func_088B75D0(this->+0x2C, this->+0x30).
GT_FUNCTION(0x088B4740u, func_088B4740, Void, (Game &game, u32 self)) {
    if (static_cast<s8>(u8_at(game, word(game, self + 0xCu) + 0x3u)) == 4) return;
    func_088B75D0(game, word(game, self + 0x2Cu), word(game, self + 0x30u));
}

// func_088B476C(this, other): s1 = this + 4, s0 = other + 4. Unless the byte (this[3]->[3]) says kind 4, func_088C4754(s1, s0) runs and then
// func_088B822C(s1[0x28], s1[0x2C], s0[0x2C]). Then, unless the same byte of s0 is 4 (v0 = 4, v1 = that pointer), func_088C4754(s0, s1) runs and the tail call
// func_088B822C(s0[0x28], s0[0x2C], s1[0x2C]) ends the function.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the first byte being 4 (the `beq` lands on the load of s0[2], skipping the first
// two calls; its delay slot already computed s0) and the second byte being 4 (the `beq` lands on the epilogue with v0 = 4 from the `lb` and v1 = s0[2]).
GT_FUNCTION(0x088B476Cu, func_088B476C, Word, (Game &game, u32 a0_given, u32 a1_given)) {
    const u32 first = a0_given + 4u;
    const u32 second = a1_given + 4u;
    u32 tail_a0, tail_a1, tail_a2;
    {
        Frame frame(game, 0x10u);
        if (static_cast<s8>(u8_at(game, (word(game, first + 8u) + 3u))) != 4) {
            func_088C4754(game, first, second);
            const u32 a2 = word(game, second + 0x2Cu);
            const u32 a0 = word(game, first + 0x28u);
            const u32 a1 = word(game, first + 0x2Cu);
            func_088B822C(game, a0, a1, a2);
        }
        const u32 pointer = word(game, second + 8u);
        if (static_cast<s8>(u8_at(game, (pointer + 3u))) == 4) {
            return 4u;
        }
        func_088C4754(game, second, first);
        tail_a1 = word(game, second + 0x2Cu);
        tail_a2 = word(game, first + 0x2Cu);
        tail_a0 = word(game, second + 0x28u);
    }
    return func_088B822C(game, tail_a0, tail_a1, tail_a2);
}

// Copies the state of the object at +0x28 into the record at a1.
GT_FUNCTION(0x088B480Cu, func_088B480C, Word, (Game &game, u32 a0, u32 out)) {
    const u32 object = word(game, a0 + 0x28u);
    put(game, out, word(game, object + 0x28u));
    put(game, out + 4u, word(game, object + 0x2Cu));
    put(game, out + 8u, word(game, object + 0x24u));
    put(game, out + 0xCu, word(game, object + 0x30u));
    u32 state = 2u;
    u32 flag = u8_at(game, object + 0x3Au);
    if (flag == 0u) {
        flag = static_cast<u32>(s16_at(game, object + 0x38u));
        state = flag != 0u ? 1u : 0u;
    }
    put(game, out + 0x10u, state);
    put(game, out + 0x14u, word(game, object + 0xA8u));
    put(game, out + 0x18u, word(game, object + 0x34u));
    return 1u;
}

// Copies two floats of the object at +0x28 to the destination.
GT_FUNCTION(0x088B4860u, func_088B4860, Void, (Game &game, u32 a0, u32 out)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    const u32 source = word(game, a0 + 0x28u);
    kept_f0 = float_at(game, source + 0x3Cu);
    put_float(game, out, kept_f0);
    kept_f1 = float_at(game, source + 0x40u);
    put_float(game, out + 0x4u, kept_f1);
}

// Bits 3-5 of the flags of the object at +0x28, or 0 without one.
GT_FUNCTION(0x088B4878u, func_088B4878, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x28u);
    u32 bits = 0u;
    if (object != 0u) bits = u16_at(game, object + 0x48u) & 0x38u;
    return bits;
}

// 0x088B4894 (a0 = object): zero a0+0xF0, initialize a0+4 through 0x088C37C0, call the a0+0x38 object's +0xC virtual
// with a0+4, write 0x0002BF20 at the a0+0x28 object's +8 when the a0+0xC float is at least 13.89f, and set a0+0x120 to
// 1.0f when 0x088B19F4(a0+4) returns zero.
GT_FUNCTION(0x088B4894u, func_088B4894, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    gt_libc_memset(game, self + 0xF0u, 0u, 0xC8u);
    func_088C37C0(game, self + 4u);
    const u32 object = word(game, self + 0x38u);
    call_pointer(game, word(game, word(game, object) + 0xCu), {object, self + 4u});
    const u32 value = word(game, self + 0xCu);
    const float limit = std::bit_cast<float>(0x415E38E4u);  // 13.89f
    if (limit <= float_at(game, value + 0x6C4u)) {            // c.le.s f0, f1
        const u32 member = self + 4u;
        put(game, word(game, member + 0x24u) + 8u, 0x0002BF20u);
    }
    if ((result = func_088B19F4(game, word(game, self + 4u))) == 0u) put_float(game, self + 0x120u, 1.0f);
    return result;
}

// func_088B4A70(this, x): func_088BB3F0(+0x3C, x, the value the object +0x4 gives for the byte +0x3FC
// (virtual +0x5C), +0x8, +0x18, the byte), then the object +0x38's virtual +0x10(+0x4).
GT_FUNCTION(0x088B4A70u, func_088B4A70, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self + 4u);
        const u32 value = call_pointer(game, word(game, word(game, object) + 92u), {object, u8_at(game, self + 1020u)}).v0;
        (void)func_088BB3F0(game, self + 60u, x, value, self + 8u, word(game, self + 24u), u8_at(game, self + 1020u));
    }
    const u32 listener = word(game, self + 56u);
    call_slot(game, listener, 16u, {listener, self + 4u});
}

// func_088B4AE8(this, config): this[0x38] = func_088B4384(config[8]); the 0xB4 bytes at this + 0x3C are cleared (memset); the vectors / lists at this + 0x1B8, 0x1BC, 0x1CC, 0x1E0, 0x1EC, 0x1F8, 0x204, 0x210 and 0x21C are zeroed (three words each, this + 0x1C8, 0x1D8 and 0x1DC too) and the halfwords this[0x228..0x22C] are 0xFFFF; the record {config[0], config[4], func_088B199C(owner), config[8]}
// is kept at sp (owner = this[4]); this[0x3FC] = config[0xC]. When the record's first three words are non-zero, the virtual slot 0x5C of the owner (config[0xC]) gives p, and a non-zero p calls func_088BB44C(this + 0x3C, p, sp, func_088B19E8(owner), config[0xC]); func_088B55EC(this + 0x1B8, sp) runs in that case and when p is zero. Then func_088B6664(this + 0x260); the record
// goes to this[8], this[0xC], this[0x10] and this[0x14]; this[0x18] = func_088B19E8(owner), this[0x1C] = this + 0x3C, this[0x28] = this + 0xF0, this[0x2C] = this + 0x260, this[0x30] = this + 0x1B8 and func_088B4894(this) is the result.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (first != 0u && second != 0u && third != 0u)`; `if (found != 0u)`
GT_FUNCTION(0x088B4AE8u, func_088B4AE8, Void, (Game &game, u32 self, u32 config)) {
    Frame frame(game, 0x40u);
    const u32 lists = self + 0x3Cu, tail = self + 0x1B8u;
    const u32 owner = word(game, self + 4u);  // s6, the delay slot of the jal
    const u32 resolved = func_088B4384(game);
    put(game, self + 0x38u, resolved);
    gt_libc_memset(game, lists, 0u, 0xB4u);
    put(game, self + 0x1B8u, 0u);
    for (const u32 base : {0x1BCu, 0x1CCu, 0x1E0u, 0x1ECu, 0x1F8u, 0x204u, 0x210u, 0x21Cu}) {
        put(game, self + base + 4u, 0u);
        put(game, self + base + 8u, 0u);
        put(game, self + base, 0u);
        if (base == 0x1BCu) put(game, tail + 0x10u, 0u);
        if (base == 0x1CCu) {
            put(game, tail + 0x20u, 0u);
            put(game, tail + 0x24u, 0u);
        }
    }
    put16(game, tail + 0x74u, 0xFFFFFFFFu);
    put16(game, tail + 0x70u, 0xFFFFFFFFu);
    put16(game, tail + 0x72u, 0xFFFFFFFFu);
    const u32 first = word(game, config);
    const u32 second = word(game, config + 4u);  // s5, the delay slot of the jal
    const u32 third = func_088B199C(game, owner);
    put(game, frame.at(0u), first);
    put(game, frame.at(0xCu), word(game, config + 8u));
    put8(game, self + 0x3FCu, word(game, config + 0xCu));
    put(game, frame.at(4u), second);
    put(game, frame.at(8u), third);  // the delay slot of the beqz
    if (first != 0u && second != 0u && third != 0u) {
        const u32 found = call_pointer(game, word(game, word(game, owner) + 0x5Cu), {owner, word(game, config + 0xCu)}).v0;
        if (found != 0u) {
            const u32 counted = func_088B19E8(game, owner);
            func_088BB44C(game, lists, found, frame.at(0u), counted, word(game, config + 0xCu));
        }
        func_088B55EC(game, tail, frame.at(0u));
    }
    const u32 sink = self + 0x260u;
    func_088B6664(game, sink);
    put(game, self + 0x14u, word(game, frame.at(0xCu)));
    put(game, self + 0xCu, word(game, frame.at(4u)));
    put(game, self + 8u, word(game, frame.at(0u)));
    const u32 counted = func_088B19E8(game, owner);
    put(game, self + 0x10u, word(game, frame.at(8u)));  // the delay slot of the jal
    put(game, self + 0x30u, tail);
    put(game, self + 0x1Cu, lists);
    put(game, self + 0x2Cu, sink);
    put(game, self + 0x18u, counted);
    put(game, self + 0x28u, self + 0xF0u);  // the delay slot of the jal
    func_088B4894(game, self);
}

// 0x088B4CF4 (a0 = self): clears the object's words and the three 0x48-byte rows at +0x304 (their +0x40 word), then
// 0x088B5D24(self + 0x260) with the loop's last row in a1 and -1 in a2 and a3; v0 = its answer.
GT_FUNCTION(0x088B4CF4u, func_088B4CF4, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC31B8u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0x14u, 0xFFFFFFFFu);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    for (u32 offset = 0x18u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 0x38u, 0u);
    u32 row = self + 0x304u;
    for (u32 i = 0u; i < 3u; ++i, row += 0x48u) put(game, row + 0x40u, 0u);
    const u32 record = self + 0x260u;
    put(game, record + 0x188u, 0u);
    result = func_088B5D24(game, record);
    put(game, record + 0x198u, 0u);
    put(game, record + 0x18Cu, 0u);
    put8(game, self + 0x3FCu, 0u);
    return result;
}

// func_088B4DB4(this): constructor — vtable 0x08CC31B8, members cleared (+0x14 = -1), three entries' +0x344 cleared
// (stride 0x48 from +0x304), func_088B5D24(+0x260), more members cleared.
GT_FUNCTION(0x088B4DB4u, func_088B4DB4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC31B8u);
    put(game, self + 8u, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 20u, 0xFFFFFFFFu);
    put(game, self + 12u, 0u);
    put(game, self + 16u, 0u);
    for (const u32 offset : {52u, 24u, 28u, 32u, 36u, 40u, 44u, 48u, 56u}) put(game, self + offset, 0u);
    for (u32 k = 0u; k < 3u; ++k) put(game, self + 772u + 72u * k + 64u, 0u);
    put(game, self + 1000u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_088B5D24(game, self + 608u);
    }
    put(game, self + 1016u, 0u);
    put(game, self + 1004u, 0u);
    put8(game, self + 1020u, 0u);
}

GT_FUNCTION(0x088B4E74u, func_088B4E74, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC3240u);
    return 0x08CC3240u;
}

GT_FUNCTION(0x088B4E84u, func_088B4E84, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC3240u);
    return 0x08CC3240u;
}

// Forwards to the child's method at +0x28 once every resource is loaded; else 0.0.
GT_FUNCTION(0x088B5244u, func_088B5244, Float, (Game &game, u32 self)) {
    if (word(game, self + 0x4u) == 0u || word(game, self + 0x8u) == 0u || word(game, self + 0xCu) == 0u ||
        word(game, self + 0x10u) == 0u || word(game, self + 0x18u) == 0u || word(game, self + 0x1Cu) == 0u ||
        word(game, self + 0x20u) == 0u || word(game, self + 0x28u) == 0u || word(game, self + 0x2Cu) == 0u ||
        word(game, self + 0x30u) == 0u) {
        float_before(game, 0.0f); return 0.0f;
    }
    const u32 child = word(game, self + 0x38u);
    const u32 method = word(game, word(game, child) + 0x28u);
    low_word_before(game, method);
    return call_pointer(game, method, {child, self + 0x4u}).f0;
}

// Forwards to the child's method at +0x30 once every resource is loaded; else 0.0.
GT_FUNCTION(0x088B5378u, func_088B5378, Float, (Game &game, u32 self, u32 argument_value)) {
    if (word(game, self + 0x4u) == 0u || word(game, self + 0x8u) == 0u || word(game, self + 0xCu) == 0u ||
        word(game, self + 0x10u) == 0u || word(game, self + 0x18u) == 0u || word(game, self + 0x1Cu) == 0u ||
        word(game, self + 0x20u) == 0u || word(game, self + 0x28u) == 0u || word(game, self + 0x2Cu) == 0u ||
        word(game, self + 0x30u) == 0u) {
        float_before(game, 0.0f); return 0.0f;
    }
    const u32 child = word(game, self + 0x38u);
    const u32 method = word(game, word(game, child) + 0x30u);
    low_word_before(game, method);
    return call_pointer(game, method, {child, self + 0x4u, argument_value}).f0;
}

// Batch 164 rows (tools.family_rows).
GT_FUNCTION(0x088B5D24u, func_088B5D24, Word, (Game &game, u32 a0)) {
    return gt_libc_memset(game, a0, 0u, 0x18Cu);
}

GT_FUNCTION(0x088B5D30u, func_088B5D30, Void, (Game &game, u32 self)) {
    put(game, self + 392u, 0u);
}

// func_088B5D38(a, b) -> whether a's float at +0x44 is below b's (a sort predicate).
GT_FUNCTION(0x088B5D38u, func_088B5D38, Word, (Game &game, u32 a0, u32 a1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0x44u);
    kept_f0 = float_at(game, a1 + 0x44u);
    return kept_f1 < kept_f0 ? 1u : 0u;
}

GT_FUNCTION(0x088B5D5Cu, func_088B5D5C, Void, (Game &)) {
}

GT_FUNCTION(0x088B5D64u, func_088B5D64, Void, (Game &)) {
}

// func_088B5D6C(a, b) -> whether the halfwords *a and *b are equal.
GT_FUNCTION(0x088B5D6Cu, func_088B5D6C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 kept_v1 = 0u;
    kept_v1 = u16_at(game, a1);
    return u16_at(game, a0) == kept_v1 ? 1u : 0u;
}

GT_FUNCTION(0x088B5D80u, func_088B5D80, Word, (Game &game, u32 a0, u32 a1)) {
    u32 kept_v1 = 0u;
    kept_v1 = u16_at(game, a1);
    return (u16_at(game, a0) ^ kept_v1) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088B5D94u, func_088B5D94, Void, (Game &game, u32 a0)) {
    func_088B5D30(game, a0);
}

GT_FUNCTION(0x088B5D9Cu, func_088B5D9C, Void, (Game &)) {
}

// func_088B5DA4(this) -> 1 for state 2, -1 for state 3, 0 otherwise (the state at +0x18C).
GT_FUNCTION(0x088B5DA4u, func_088B5DA4, Word, (Game &game, u32 a0)) {
    const u32 state = word(game, a0 + 0x18Cu);
    return state == 2u ? 1u : state == 3u ? 0xFFFFFFFFu : 0u;
}

GT_FUNCTION(0x088B5DC8u, func_088B5DC8, Void, (Game &)) {
}

GT_FUNCTION(0x088B5DD0u, func_088B5DD0, Void, (Game &)) {
}

GT_FUNCTION(0x088B5DD8u, func_088B5DD8, Void, (Game &)) {
}

// func_088B5E68(float out[2], m) -> out = the 2D point (+0x190, +0x194) transformed by m (rows at +0x0,
// +0x10, +0x20 and translation +0x30) (PSP float products; the zero y column still multiplies).
GT_FUNCTION(0x088B5E68u, func_088B5E68, Void, (Game &game, u32 out, u32 m)) {
    const float a = float_at(game, m + 0x190u), b = float_at(game, m + 0x194u);
    const float x = hot::psp_mul(a, float_at(game, m)) + hot::psp_mul(float_at(game, m + 0x10u), 0.0f) + hot::psp_mul(b, float_at(game, m + 0x20u)) + float_at(game, m + 0x30u);
    const float y = hot::psp_mul(a, float_at(game, m + 0x8u)) + hot::psp_mul(float_at(game, m + 0x18u), 0.0f) + hot::psp_mul(b, float_at(game, m + 0x28u)) + float_at(game, m + 0x38u);
    put(game, out, std::bit_cast<u32>(x));
    put(game, out + 0x4u, std::bit_cast<u32>(y));
}

// --- 0x088B5ED4 (a0 = rect record of eight floats + outputs at +0x20..+0x3C, a1 = matrix-like record, f12/f13 = two scales): the rect's
// 2x2 cross and dot products pick one of eight placements (the jump table at 0x08C89D9C: 0-3 the general cases, which also store 8 at
// rect + 0x40, 4-7 the axis-aligned ones); each shifts the rect's corners by (m0, m8) and the scaled axis vectors A, B, C, D and stores
// the eight outputs. All reads happen before the stores of the same field. v0 ends as the jump-table slot address.
GT_FUNCTION(0x088B5ED4u, func_088B5ED4, Word, (Game &game, u32 rect, u32 basis, float scale_a, float scale_b)) {
    const float r0 = float_at(game, rect + 0u);
    const float r4 = float_at(game, rect + 4u);
    const float r8 = float_at(game, rect + 8u);
    const float rc = float_at(game, rect + 0xCu);
    const float basis_x = float_at(game, basis + 0x20u);
    const float basis_y = float_at(game, basis + 0x28u);
    const float dx = r0 - r8;
    const float dy = r4 - rc;
    const float cross = hot::psp_mul(dy, basis_x) - hot::psp_mul(dx, basis_y);
    const float dot = hot::psp_mul(dx, basis_x) + hot::psp_mul(dy, basis_y);
    u32 selector;
    if (cross == 0.0f) {
        selector = (0.0f < dot) ? 4u : 5u;
    } else if (dot == 0.0f) {
        selector = (0.0f < cross) ? 6u : 7u;
    } else {
        const u32 half = (0.0f < dot) ? 0u : 2u;
        const u32 side = (cross <= 0.0f) ? 1u : 0u;
        put(game, rect + 0x40u, 8u);
        selector = half | side;
    }
    const float D = hot::psp_mul(basis_y, scale_b);
    const float B = hot::psp_mul(scale_a, basis_y);
    const float C = hot::psp_mul(basis_x, scale_b);
    const float m8 = float_at(game, basis + 8u);
    const float A = hot::psp_mul(basis_x, scale_a);
    const float m0 = float_at(game, basis + 0u);
    const float r10 = float_at(game, rect + 0x10u);
    const float r14 = float_at(game, rect + 0x14u);
    const float r18 = float_at(game, rect + 0x18u);
    const float r1c = float_at(game, rect + 0x1Cu);
    switch (selector) {
    case 0: {
        put_float(game, rect + 0x30U, (r18 - m0) - C);
        put_float(game, rect + 0x38U, A + (r18 - m0));
        put_float(game, rect + 0x3CU, B + (r1c - m8));
        put_float(game, rect + 0x34U, (r1c - m8) - D);
        put_float(game, rect + 0x28U, (r10 - m0) - C);
        put_float(game, rect + 0x2CU, (r14 - m8) - D);
        put_float(game, rect + 0x20U, (m0 + r10) - C);
        put_float(game, rect + 0x24U, (m8 + r14) - D);
        put_float(game, rect + 0x18U, (m0 + r8) - C);
        put_float(game, rect + 0x1CU, (m8 + rc) - D);
        put_float(game, rect + 0x10U, A + (m0 + r8));
        put_float(game, rect + 0x14U, B + (m8 + rc));
        put_float(game, rect + 0x8U, A + (m0 + r0));
        put_float(game, rect + 0xCU, B + (m8 + r4));
        put_float(game, rect + 0x0U, A + (r0 - m0));
        put_float(game, rect + 0x4U, B + (r4 - m8));
        break;
    }
    case 1: {
        put_float(game, rect + 0x30U, A + (r18 - m0));
        put_float(game, rect + 0x38U, A + (m0 + r18));
        put_float(game, rect + 0x3CU, B + (m8 + r1c));
        put_float(game, rect + 0x34U, B + (r1c - m8));
        put_float(game, rect + 0x28U, A + (r10 - m0));
        put_float(game, rect + 0x2CU, B + (r14 - m8));
        put_float(game, rect + 0x20U, (r10 - m0) - C);
        put_float(game, rect + 0x24U, (r14 - m8) - D);
        put_float(game, rect + 0x18U, (r8 - m0) - C);
        put_float(game, rect + 0x1CU, (rc - m8) - D);
        put_float(game, rect + 0x10U, (m0 + r8) - C);
        put_float(game, rect + 0x14U, (m8 + rc) - D);
        put_float(game, rect + 0x8U, (m0 + r0) - C);
        put_float(game, rect + 0xCU, (m8 + r4) - D);
        put_float(game, rect + 0x0U, A + (m0 + r0));
        put_float(game, rect + 0x4U, B + (m8 + r4));
        break;
    }
    case 2: {
        put_float(game, rect + 0x30U, (m0 + r18) - C);
        put_float(game, rect + 0x38U, (r18 - m0) - C);
        put_float(game, rect + 0x3CU, (r1c - m8) - D);
        put_float(game, rect + 0x34U, (m8 + r1c) - D);
        put_float(game, rect + 0x28U, (m0 + r10) - C);
        put_float(game, rect + 0x2CU, (m8 + r14) - D);
        put_float(game, rect + 0x20U, A + (m0 + r10));
        put_float(game, rect + 0x24U, B + (m8 + r14));
        put_float(game, rect + 0x18U, A + (m0 + r8));
        put_float(game, rect + 0x1CU, B + (m8 + rc));
        put_float(game, rect + 0x10U, A + (r8 - m0));
        put_float(game, rect + 0x14U, B + (rc - m8));
        put_float(game, rect + 0x8U, A + (r0 - m0));
        put_float(game, rect + 0xCU, B + (r4 - m8));
        put_float(game, rect + 0x0U, (r0 - m0) - C);
        put_float(game, rect + 0x4U, (r4 - m8) - D);
        break;
    }
    case 3: {
        put_float(game, rect + 0x30U, A + (m0 + r18));
        put_float(game, rect + 0x38U, (m0 + r18) - C);
        put_float(game, rect + 0x3CU, (m8 + r1c) - D);
        put_float(game, rect + 0x34U, B + (m8 + r1c));
        put_float(game, rect + 0x28U, A + (m0 + r10));
        put_float(game, rect + 0x2CU, B + (m8 + r14));
        put_float(game, rect + 0x20U, A + (r10 - m0));
        put_float(game, rect + 0x24U, B + (r14 - m8));
        put_float(game, rect + 0x18U, A + (r8 - m0));
        put_float(game, rect + 0x1CU, B + (rc - m8));
        put_float(game, rect + 0x10U, (r8 - m0) - C);
        put_float(game, rect + 0x14U, (rc - m8) - D);
        put_float(game, rect + 0x8U, (r0 - m0) - C);
        put_float(game, rect + 0xCU, (r4 - m8) - D);
        put_float(game, rect + 0x0U, (m0 + r0) - C);
        put_float(game, rect + 0x4U, (m8 + r4) - D);
        break;
    }
    case 4: {
        put_float(game, rect + 0x0U, r0 + (m0 + A));
        put_float(game, rect + 0x4U, r4 + (m8 + B));
        put_float(game, rect + 0x8U, r8 + (m0 - C));
        put_float(game, rect + 0xCU, rc + (m8 - D));
        put_float(game, rect + 0x10U, r10 + ((-m0) - C));
        put_float(game, rect + 0x1CU, r1c + (B - m8));
        put_float(game, rect + 0x14U, r14 + ((-m8) - D));
        put_float(game, rect + 0x18U, r18 + (A - m0));
        break;
    }
    case 5: {
        put_float(game, rect + 0x0U, r0 + ((-m0) - C));
        put_float(game, rect + 0x4U, r4 + ((-m8) - D));
        put_float(game, rect + 0x8U, r8 + (A - m0));
        put_float(game, rect + 0xCU, rc + (B - m8));
        put_float(game, rect + 0x10U, r10 + (m0 + A));
        put_float(game, rect + 0x1CU, r1c + (m8 - D));
        put_float(game, rect + 0x14U, r14 + (m8 + B));
        put_float(game, rect + 0x18U, r18 + (m0 - C));
        break;
    }
    case 6: {
        put_float(game, rect + 0x0U, r0 + (A - m0));
        put_float(game, rect + 0x4U, r4 + (B - m8));
        put_float(game, rect + 0x8U, r8 + (m0 + A));
        put_float(game, rect + 0xCU, rc + (m8 + B));
        put_float(game, rect + 0x10U, r10 + (m0 - C));
        put_float(game, rect + 0x1CU, r1c + ((-m8) - D));
        put_float(game, rect + 0x14U, r14 + (m8 - D));
        put_float(game, rect + 0x18U, r18 + ((-m0) - C));
        break;
    }
    case 7: {
        put_float(game, rect + 0x0U, r0 + (m0 - C));
        put_float(game, rect + 0x4U, r4 + (m8 - D));
        put_float(game, rect + 0x8U, r8 + ((-m0) - C));
        put_float(game, rect + 0xCU, rc + ((-m8) - D));
        put_float(game, rect + 0x10U, r10 + (A - m0));
        put_float(game, rect + 0x1CU, r1c + (m8 + B));
        put_float(game, rect + 0x14U, r14 + (B - m8));
        put_float(game, rect + 0x18U, r18 + (m0 + A));
        break;
    }
    default: break;
    }
    return 0x08C89D9Cu + (selector << 2);
}

// 0x088B6600: the row of a0's 72-byte table at +0xA4 that the byte at a1 selects (row = a0 + 0xA4 + byte * 72). Byte 0xFF
// returns a0 + 0x88 when the halfword at a1 is non-zero after xor 0x1FF, else a0 + 0x90. Any other byte returns the row's slot
// (next byte + 1 when it is below the row count at +0x40 minus 1, else 0) times 8 past the row.
GT_FUNCTION(0x088B6600u, func_088B6600, Word, (Game &game, u32 self, u32 pointer)) {
    const u32 byte = u8_at(game, pointer);
    const u32 row = self + 0xA4u + (byte << 6) + (byte << 3);
    u32 result;
    if (byte != 0xFFu) {
        const u32 limit = word(game, row + 0x40u) - 1u;
        const u32 next = u8_at(game, pointer + 1u);
        const u32 slot = next < limit ? next + 1u : 0u;
        result = row + (slot << 3);
    } else {
        const bool flagged = (u16_at(game, pointer) ^ 0x1FFu) != 0u;
        result = flagged ? self + 0x88u : self + 0x90u;
    }
    return result;
}

GT_FUNCTION(0x088B6664u, func_088B6664, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088B5D24(game, self);
    for (const u32 offset : {0x198u, 0x18Cu, 0x194u, 0x190u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x088B6698u, func_088B6698, Word, (Game &game, u32 table, u32 key)) {
    const u32 first = u8_at(game, key);
    u32 result = table + 0x90u;
    if (first != 0xFFu) result = table + 0xA4u + first * 0x48u + (u8_at(game, key + 1u) << 3);
    else if ((u16_at(game, key) ^ 0x1FFu) != 0u) result = table + 0x88u;
    return result;
}

// Transforms the vector at *a1 (x, y, z) by the matrix words at a0+0x40..+0x68 (offsets 0, 4, 8, 0x10, 0x14, 0x18, 0x20, 0x24, 0x28) and writes the three results at a0+0x98, +0x9C, +0xA0.
GT_FUNCTION(0x088B6758u, func_088B6758, Void, (Game &game, u32 self, u32 vector)) {
    const u32 m = self + 0x40u;
    const float x = float_at(game, vector);
    const float y = float_at(game, vector + 0x4u);
    const float z = float_at(game, vector + 0x8u);
    const float m0 = float_at(game, self + 0x40u);
    const float m4 = float_at(game, m + 0x4u);
    const float m8 = float_at(game, m + 0x8u);
    const float m10 = float_at(game, m + 0x10u);
    const float m14 = float_at(game, m + 0x14u);
    const float m18 = float_at(game, m + 0x18u);
    const float m20 = float_at(game, m + 0x20u);
    const float m24 = float_at(game, m + 0x24u);
    const float m28 = float_at(game, m + 0x28u);
    const float row0 = x * m0 + y * m10 + z * m20;
    const float row1 = x * m4 + y * m14 + z * m24;
    const float row2 = x * m8 + y * m18 + z * m28;
    put_float(game, self + 0x98u, row0);
    put_float(game, self + 0x98u + 0x4u, row1);
    put_float(game, self + 0x98u + 0x8u, row2);
}

// Segment A->B (a0 -> a1) against the convex polygon at a2 (8-byte vertices, count at +0x40), Liang-Barsky per edge:
// den and num come from the edge's cross terms. den == 0 rejects when num <= 0. Otherwise u = num / den narrows the
// entry parameter (den < 0) or the exit parameter (den > 0); the segment is rejected when exit - entry <= 0.01.
// v0 = 1 when every edge keeps it (and for an empty polygon), else 0.
GT_FUNCTION(0x088B67DCu, func_088B67DC, Word, (Game &game, u32 seg_a, u32 seg_b, u32 polygon)) {
    const u32 count = word(game, polygon + 0x40u);
    if (count == 0u) { return 1u;  }
    const float ax = float_at(game, seg_a);
    const float ay = float_at(game, seg_a + 4u);
    const float dx = float_at(game, seg_b) - ax;
    const float dy = float_at(game, seg_b + 4u) - ay;
    float t_enter = 0.0f;
    float t_exit = 1.0f;
    for (u32 i = 0; i < count; ++i) {
        const u32 next = (i == count - 1u) ? 0u : i + 1u;
        const u32 p = polygon + i * 8u;
        const u32 q = polygon + next * 8u;
        const float px = float_at(game, p);
        const float py = float_at(game, p + 4u);
        const float qx = float_at(game, q);
        const float qy = float_at(game, q + 4u);
        const float ny = py - qy;
        const float ex = qx - px;
        const float den = dx * ny + dy * ex;
        const float num = ny * (px - ax) + ex * (py - ay);
        if (den == 0.0f) {
            if (num <= 0.0f) { return 0u;  }
            continue;
        }
        const float u = num / den;
        if (den < 0.0f) {
            if (t_enter < u) t_enter = u;
        } else {
            if (u < t_exit) t_exit = u;
        }
        if (-0.01f <= t_enter - t_exit) { return 0u;  }
    }
    return 1u;
}

// a0 = a point (x at +0, y at +4), a1 = a closed polygon: N records of two floats (x, y) with N = the word at +0x40 of a1.
// Point-in-polygon edge test: for each edge from record k to record (k + 1) mod N, the cross product of the edge with the vector
// from the edge's start to the point must not be negative. v0 = 1 when no edge fails, 0 at the first that does; N = 0 gives 1.
// Leaf: f0 = the last cross product computed.
GT_FUNCTION(0x088B6A3Cu, func_088B6A3C, Word, (Game &game, u32 a0, u32 polygon)) {
    const u32 count = word(game, polygon + 0x40u);
    if (count == 0u) {
        return 1u;
    }
    const float px = float_at(game, a0);
    const float py = float_at(game, a0 + 4u);
    for (u32 k = 0u; k < count; ++k) {
        const u32 current = polygon + 8u * k;
        const u32 next = polygon + 8u * (k + 1u == count ? 0u : k + 1u);
        const float x0 = float_at(game, current);
        const float y0 = float_at(game, current + 4u);
        const float x1 = float_at(game, next);
        const float y1 = float_at(game, next + 4u);
        const float cross = (x1 - x0) * (y0 - py) - (y1 - y0) * (x0 - px);
        if (cross < 0.0f) {
            return 0u;
        }
    }
    return 1u;
}

// func_088B6B48(const id *a, const id *b, course) -> the distance between the two points func_088B6698 finds
// (func_08B49D7C of the squared sum) plus |half the course span (+0x80 - +0x84) - a's x|.
GT_FUNCTION(0x088B6B48u, func_088B6B48, Float, (Game &game, u32 a, u32 b, u32 course)) {
    Frame frame(game, 0x20u);
    put16(game, frame.at(6u), static_cast<u16>(u16_at(game, b + 2u)));
    put8(game, frame.at(5u), static_cast<u8>(u8_at(game, b + 1u)));
    put8(game, frame.at(4u), static_cast<u8>(u8_at(game, b)));
    const u32 p = func_088B6698(game, course, frame.at(4u));
    put8(game, frame.at(0u), static_cast<u8>(u8_at(game, a)));
    put8(game, frame.at(1u), static_cast<u8>(u8_at(game, a + 1u)));
    put16(game, frame.at(2u), static_cast<u16>(u16_at(game, a + 2u)));
    const u32 q = func_088B6698(game, course, frame.at(0u));
    const float dx = float_at(game, p) - float_at(game, q), dy = float_at(game, p + 4u) - float_at(game, q + 4u);
    const float distance = func_08B49D7C(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy));
    const float offset = hot::psp_mul(float_at(game, course + 128u) - float_at(game, course + 132u), 0.5f) - float_at(game, q);
    return distance + std::bit_cast<float>(std::bit_cast<u32>(offset) & 0x7FFFFFFFu);
}

// 0x088B6C1C (self = a0, a1 = a 4-byte key, a2 = a 4-byte key, a3 = two floats): three lookups by a2's key, their midpoints
// scaled by 0.5 against the third, then the same keyed by a1 and aimed at a3; v0 = 1 when the cross products have the sign
// the original reads as a hit, else 0.
GT_FUNCTION(0x088B6C1Cu, func_088B6C1C, Word, (Game &game, u32 self, u32 key_b, u32 key_a, u32 target)) {
    Frame frame(game, 0x60u);
    const u32 a0 = u8_at(game, key_a);
    const u32 a1 = u8_at(game, key_a + 1u);
    const u32 a2 = u16_at(game, key_a + 2u);
    put8(game, frame.at(0x14u), a0);
    put8(game, frame.at(0x15u), a1);
    put16(game, frame.at(0x16u), a2);
    const u32 first = func_088B6698(game, self, frame.at(0x14u));
    put8(game, frame.at(0x10u), a0);
    put8(game, frame.at(0x11u), a1);
    put16(game, frame.at(0x12u), a2);
    const u32 second = func_088B6600(game, self, frame.at(0x10u));
    put8(game, frame.at(0xCu), a0);
    put8(game, frame.at(0xDu), a1);
    put16(game, frame.at(0xEu), a2);
    const u32 third = func_088B66E8(game, self, frame.at(0xCu));
    const float half = 0.5f;
    const float f3 = float_at(game, third + 4u);
    const float f4 = float_at(game, third);
    float f1 = float_at(game, second + 4u) + f3;
    float f0 = float_at(game, second) + f4;
    float f23 = float_at(game, first + 4u);
    float f22 = float_at(game, first);
    f1 = hot::psp_mul(f1, half);
    f0 = hot::psp_mul(f0, half);
    f23 = f23 - f1;
    f22 = f22 - f0;
    put8(game, frame.at(8u), a0);
    put8(game, frame.at(9u), a1);
    put16(game, frame.at(0xAu), a2);
    const u32 fourth = func_088B6698(game, self, frame.at(8u));
    const u32 b0 = u8_at(game, key_b);
    const u32 b1 = u8_at(game, key_b + 1u);
    const u32 b2 = u16_at(game, key_b + 2u);
    put8(game, frame.at(4u), b0);
    put8(game, frame.at(5u), b1);
    put16(game, frame.at(6u), b2);
    const u32 fifth = func_088B6698(game, self, frame.at(4u));
    float f20 = float_at(game, fourth + 4u) - float_at(game, fifth + 4u);
    float f21 = float_at(game, fourth) - float_at(game, fifth);
    put8(game, frame.at(0u), a0);
    put8(game, frame.at(1u), a1);
    put16(game, frame.at(2u), a2);
    const u32 sixth = func_088B6698(game, self, frame.at(0u));
    float f2 = hot::psp_mul(f22, f20);
    const float t1 = float_at(game, target + 4u) - float_at(game, sixth + 4u);
    const float t0 = float_at(game, target) - float_at(game, sixth);
    const float f3b = hot::psp_mul(f23, f21);
    f21 = hot::psp_mul(f21, t1);
    f20 = hot::psp_mul(f20, t0);
    f2 = f2 - f3b;
    f22 = hot::psp_mul(f22, t1);
    f23 = hot::psp_mul(f23, t0);
    f20 = f20 - f21;
    f22 = f22 - f23;
    f20 = hot::psp_mul(f2, f20);
    f2 = hot::psp_mul(f2, f22);
    const bool hit = !(0.0f <= f20) && !(f2 <= 0.0f);
    return hit ? 1u : 0u;
}

// func_088B6E08(a, b, course) -> the cost of going from cell a to cell b of the course grid: the distance
// between their positions (func_088B6698), plus 10 x the squared overshoot past the track's half-width
// (+0x80 / +0x84), times 1 - (1 - cos(turn)) / 2 for the heading change (func_088B5E24 against a's +0x2;
// 0x8000 = pi).
GT_FUNCTION(0x088B6E08u, func_088B6E08, Float, (Game &game, u32 a, u32 b, u32 course)) {
    Frame frame(game, 0x30u);
    put16(game, frame.at(6u), u16_at(game, b + 2u));
    put8(game, frame.at(5u), u8_at(game, b + 1u));
    put8(game, frame.at(4u), u8_at(game, b));
    const u32 to = func_088B6698(game, course, frame.at(4u));
    put8(game, frame.at(1u), u8_at(game, a + 1u));
    put16(game, frame.at(2u), u16_at(game, a + 2u));
    put8(game, frame.at(0u), u8_at(game, a));
    const u32 from = func_088B6698(game, course, frame.at(0u));
    const float tx = float_at(game, to), ty = float_at(game, to + 4u);
    put_float(game, frame.at(8u), tx);
    put_float(game, frame.at(12u), ty);
    put_float(game, frame.at(8u), tx - float_at(game, from));
    put_float(game, frame.at(12u), ty - float_at(game, from + 4u));
    const u32 heading = func_088B5E24(game, frame.at(8u));
    const float dx = float_at(game, frame.at(8u)), dy = float_at(game, frame.at(12u));
    const auto turn = static_cast<s16>(heading - u16_at(game, a + 2u));
    float cost = func_08B49D7C(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy));
    const float low = -float_at(game, course + 132u);
    const float x = float_at(game, to);
    if (x < low) {
        cost = cost + hot::psp_mul(hot::psp_mul(low - x, low - x), 10.0f);
    } else if (const float high = float_at(game, course + 128u); high < x) {
        cost = cost + hot::psp_mul(hot::psp_mul(x - high, x - high), 10.0f);
    }
    const float angle = hot::psp_mul(hot::psp_mul(static_cast<float>(turn), std::bit_cast<float>(0x40490FDBu)), std::bit_cast<float>(0x38000000u));
    const float cosine = func_08B499B8(game, angle);
    return hot::psp_mul(cost, hot::psp_mul(cosine - 1.0f, -0.5f) + 1.0f);
}

GT_FUNCTION(0x088B75D0u, func_088B75D0, Void, (Game &game, u32 a0, u32 a1)) {
    func_088B73D0(game, a0, a1);
}

// 0x088B7F74 (a0 = object with a plane at +0x20, a1 / a2 = two objects whose positions are at +0x28..+0x30 and their
// offset triples at +0x64..+0x6C): a culling test of the two positions against the object's plane, then
// 0x088B723C(a0, f12 = reach) finds a shared list; 0x088B75D8(found, a1+0x28, a2+0x28, a0+0x40) fills it, whose
// entries (8 bytes, count at +0x40) are rescaled and finally reversed. v0 is the address a2+0x64 on the culling exits,
// 0 after the first null answer, 0x088B75D8's result when the list is empty, and found + 8 * (count/2 - 1) after a
// reversal.
GT_FUNCTION(0x088B7F74u, func_088B7F74, Word, (Game &game, u32 self, u32 other, u32 third)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const float plane_x = float_at(game, self + 0x20u);
    const float plane_y = float_at(game, self + 0x24u);
    const float plane_z = float_at(game, self + 0x28u);
    // Third minus second: position (+0x28..+0x30) and its offset triple (+0x64..+0x6C).
    const float dx = float_at(game, third + 0x28u) - float_at(game, other + 0x28u);
    const float dy = float_at(game, third + 0x2Cu) - float_at(game, other + 0x2Cu);
    const float dz = float_at(game, third + 0x30u) - float_at(game, other + 0x30u);
    const float distance = (hot::psp_mul(dx, plane_x) + hot::psp_mul(dy, plane_y)) + hot::psp_mul(dz, plane_z);
    const float near_limit = -((float_at(game, third + 0x60u) + float_at(game, other + 0x54u)) - 0.5f);
    if (distance < near_limit) {
        return third + 0x64u;
    }
    const float far_limit =
        (float_at(game, third + 0x54u) + float_at(game, other + 0x60u)) + 10.0f;
    const float ex = float_at(game, third + 0x64u) - float_at(game, other + 0x64u);
    const float ey = float_at(game, third + 0x68u) - float_at(game, other + 0x68u);
    const float ez = float_at(game, third + 0x6Cu) - float_at(game, other + 0x6Cu);
    if (!(distance <= far_limit)) {
        const float facing = (hot::psp_mul(ex, plane_x) + hot::psp_mul(ey, plane_y)) + hot::psp_mul(ez, plane_z);
        if (0.0f <= facing) {
            return third + 0x64u;
        }
    }
    // The two weight factors the list is rescaled with: the offset triple against the object's +0x40..+0x68 rows.
    const float weight_x =
        (hot::psp_mul(ex, float_at(game, self + 0x48u)) + hot::psp_mul(ey, float_at(game, self + 0x58u))) +
        hot::psp_mul(ez, float_at(game, self + 0x68u));
    const float weight_y =
        (hot::psp_mul(ex, float_at(game, self + 0x40u)) + hot::psp_mul(ey, float_at(game, self + 0x50u))) +
        hot::psp_mul(ez, float_at(game, self + 0x60u));
    if (weight_x == 0.0f) {
        return third + 0x64u;
    }
    const float spread =
        (hot::psp_mul(dx, float_at(game, self)) + hot::psp_mul(dy, float_at(game, self + 4u))) +
        hot::psp_mul(dz, float_at(game, self + 8u));
    const float reach = std::fabs(distance) + std::fabs(spread);

    const u32 found = func_088B723C(game, self, reach);
    if (found == 0u) {
        return 0u;
    }
    result = func_088B75D8(game, found, other + 0x28u, third + 0x28u, self + 0x40u);

    const u32 count = word(game, found + 0x40u);
    if (count == 0u) {
        // v0 keeps 0x088B75D8's result.
        return result;
    }
    const float divisor = -weight_x;
    for (u32 index = 0u, slot = found;; ++index, slot += 8u) {
        const float ratio = float_at(game, slot + 4u) / divisor;
        const float offset = weight_y - float_at(game, self + 0x98u);
        put_float(game, slot, float_at(game, slot) + hot::psp_mul(ratio, offset));
        put_float(game, slot + 4u, hot::psp_mul(ratio, -float_at(game, self + 0xA0u)));
        if (!(index + 1u < word(game, found + 0x40u))) break;
    }
    result = 0u;
    if (0.0f < weight_x) {
        // Reverse the entries, swapping an 8-byte pair from both ends count/2 times.
        const u32 half = count >> 1u;
        if (half != 0u) {
            u32 low = 0u;
            u32 high = count - 1u;
            do {
                const u32 from = found + (high << 3u);
                const u32 to = found + (low << 3u);
                const float head = float_at(game, from);
                const float tail = float_at(game, to);
                put_float(game, to, head);
                ++low;
                --high;
                const float head_other = float_at(game, to + 4u);
                const float tail_other = float_at(game, from + 4u);
                put_float(game, to + 4u, tail_other);
                put_float(game, from + 4u, head_other);
                result = to;
                put_float(game, from, tail);
            } while (half != low);
        }
    }
    return result;
}

} // namespace gt::game
