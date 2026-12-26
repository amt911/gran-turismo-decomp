// Functions from 08868000 on, in address order.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08869220(object = a0, b = a1): the tail jump func_0886A464(object + 0x1B0, b, 1, 0).
GT_FUNCTION(0x08869220u, func_08869220, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886A464(game, a0 + 0x1B0u, a1, 1u, 0u);
}

// 0x08869230: tail call 0x0886A074(a0 + 0x1B0, a1, 1).
GT_FUNCTION(0x08869230u, func_08869230, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886A074(game, a0 + 0x1B0u, a1, 1u);
}

GT_FUNCTION(0x0886923Cu, func_0886923C, Void, (Game &)) {
}

GT_FUNCTION(0x08869244u, func_08869244, Void, (Game &game, u32 a0, u32 a1)) {
    func_08869E60(game, a0 + 432u, a1);
}

// forward_add rows
GT_FUNCTION(0x0886924Cu, func_0886924C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08869EF0(game, a0 + 432u, a1);
}

// 0x220 (0x088692E8, a0 = object): sets a 0x1000-byte allocation up around the object's +0x74 / +0x1B0 halves through
// the 0x0886xxxx helpers and goes on in 0x08869D58 with +0x1B0.
GT_FUNCTION(0x088692E8u, func_088692E8, Word, (Game &game, u32 self)) {
    const u32 target = self + 0x1B0u;
    {
        Frame frame(game, 0x10u);
        func_0887BD88(game, 0x1000u);
        func_08869254(game, self);
        func_08869D40(game, target);
        func_08869F64(game, target, 2u, 1u);
        func_0887ACB0(game, self + 0x74u, 1u, 0u, 0u);
        func_0887ACD0(game, self + 0x74u, self + 0x80u);
        func_08869D04(game, target, self + 0x90u);
        func_08869D10(game, target, self + 0x28u);
        func_08869D1C(game, target, self + 0x1A0u);
        func_08869CCC(game, target, word(game, self + 0x1BCu));
        func_08869CE8(game, target, word(game, self + 0x1C0u));
        func_08869D28(game, target, self + 0x74u);
        func_08869E60(game, target, 0x08C9F630u);
    }
    return func_08869D58(game, target);
}

// func_088693C4(object = a0, value = a1): the low byte of a1 goes to object[0x1C4]. v0 untouched.
GT_FUNCTION(0x088693C4u, func_088693C4, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, a0 + 0x1C4u, a1);
}

GT_FUNCTION(0x08869C48u, func_08869C48, Void, (Game &)) {
}

GT_FUNCTION(0x08869C50u, func_08869C50, Void, (Game &)) {
}

GT_FUNCTION(0x08869C58u, func_08869C58, Void, (Game &)) {
}

GT_FUNCTION(0x08869C60u, func_08869C60, Word, (Game &game, u32 a0)) {
    return func_0886B42C(game, word(game, a0 + 4u) + 0x4238u);
}

// 0x08C76328 (a0 = base, a1 = from, a2 = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// a2 = a2 - a1 and a1 = a1 - *a0 (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (a0 = holder, a1 = value): store a1 at +0 of the object the word at a0+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
GT_FUNCTION(0x08869CCCu, func_08869CCC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 4u);  // lw v0, 4(a0)
    put(game, object, a1);                    // sw a1, 0(v0)
    // lw a0, 4(a0) runs after the store, so the holder's +4 is read again: the store may alias it.
    const u32 target = word(game, a0 + 4u);
    const u32 value = word(game, target);  // lw a2, 0(a0): reads back what was just stored
    func_0886C12C(game, target + 0x4238u, 0u, value);
}

// 0x08C76328 (a0 = base, a1 = from, a2 = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// a2 = a2 - a1 and a1 = a1 - *a0 (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (a0 = holder, a1 = value): store a1 at +0 of the object the word at a0+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
// 0x08869CE8: the same with the store and the value at +4 of that object and a1 = 1. The asm reloads
// a0 from the holder (`lw a0, 4(a0)` after the store, in the same order), so when the store lands on
// the holder's own +4 word the callee gets the stored value's object, not the first one.
GT_FUNCTION(0x08869CE8u, func_08869CE8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 first = word(game, a0 + 4u);
    put(game, first + 4u, a1);
    const u32 object = word(game, a0 + 4u);  // reloaded after the store, as the asm does
    const u32 value = word(game, object + 4u);
    func_0886C12C(game, object + 0x4238u, 1u, value);
}

GT_FUNCTION(0x08869D04u, func_08869D04, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886AF24(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869D10u, func_08869D10, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886B098(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869D1Cu, func_08869D1C, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886AF3C(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869D28u, func_08869D28, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886B074(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869D34u, func_08869D34, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886AF48(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869D40u, func_08869D40, Void, (Game &game, u32 a0)) {
    func_0886B7E8(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869D4Cu, func_08869D4C, Word, (Game &game, u32 a0)) {
    return func_0886AF54(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869DD8u, func_08869DD8, Void, (Game &game, u32)) {
    func_0886AFC0(game);
}

// func_0886B180 with other constants:
GT_FUNCTION(0x08869DE4u, func_08869DE4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_088750E4(game, word(game, a0 + 4u) + 0x8u);
}

GT_FUNCTION(0x08869E04u, func_08869E04, Word, (Game &game, u32 a0)) {
    return func_08875100(game, word(game, a0 + 4u) + 0x8u);
}

// True when either of the two checks on the member at +0x4238 succeeds.
GT_FUNCTION(0x08869E10u, func_08869E10, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 1u;
    if (func_0886BAEC(game, word(game, self + 4u) + 0x4238u) == 0u)
        result = func_0886B120(game, word(game, self + 4u) + 0x4238u) != 0u ? 1u : 0u;
    return result;
}

// 0x08869E60: tail call 0x0886B30C(*(a0 + 4) + 0x4238).
GT_FUNCTION(0x08869E60u, func_08869E60, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886B30C(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869E6Cu, func_08869E6C, Word, (Game &game, u32 a0)) {
    return func_0886B31C(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869E78u, func_08869E78, Word, (Game &game, u32 a0)) {
    return func_0886B338(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869EA8u, func_08869EA8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886B010(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869EB4u, func_08869EB4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886B010(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869EC0u, func_08869EC0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886B038(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869ECCu, func_08869ECC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886B060(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869ED8u, func_08869ED8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886B060(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869EE4u, func_08869EE4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_0886B0B0(game, word(game, a0 + 4u) + 0x4238u, a1, a2);
}

GT_FUNCTION(0x08869EF0u, func_08869EF0, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886B344(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869EFCu, func_08869EFC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886B35C(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869F08u, func_08869F08, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08875114(game, word(game, a0 + 4u) + 0x8u, a1);
}

GT_FUNCTION(0x08869F14u, func_08869F14, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0886B444(game, word(game, a0 + 4u) + 0x4238u, a1);
}

GT_FUNCTION(0x08869F44u, func_08869F44, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0886B4E8(game, word(game, a0 + 4u) + 0x4238u, a1);
}

// Forwards to 0886B510 on the member at +0x4238 of the object's field 4.
GT_FUNCTION(0x08869F74u, func_08869F74, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 member = word(game, a0 + 0x4u) + 0x4238u;
    return func_0886B510(game, member, a1, a2 & 0xFFFFu, a3 & 0xFFu);
}

// Tail-calls 0x0886B548 with a0 = *(self+4) + 0x4238, a2 = a2 & 0xFFFF, a3 = a3 & 0xFF.
GT_FUNCTION(0x08869F88u, func_08869F88, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, a0 + 0x4u) + 0x4238u;
    return func_0886B548(game, object, a1, a2 & 0xFFFFu, a3 & 0xFFu);
}

// Forwards to 0886B0D4 on the member at +0x4238 of the object's field 4.
GT_FUNCTION(0x08869F9Cu, func_08869F9C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = word(game, a0 + 0x4u) + 0x4238u;
    return func_0886B0D4(game, member, a1 & 0xFFu);
}

GT_FUNCTION(0x08869FACu, func_08869FAC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_0886B0E0(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869FCCu, func_08869FCC, Word, (Game &game, u32 a0, float f0)) {
    return func_0886B0EC(game, word(game, a0 + 4u) + 0x4238u, f0);
}

GT_FUNCTION(0x08869FD8u, func_08869FD8, Float, (Game &game, u32 a0)) {
    return func_0886B0F8(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869FE4u, func_08869FE4, Float, (Game &game, u32 a0)) {
    return func_0886B114(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869FF0u, func_08869FF0, Word, (Game &game, u32 a0)) {
    return func_0886BC7C(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x08869FFCu, func_08869FFC, Float, (Game &game, u32 a0)) {
    return func_0886B580(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x0886A008u, func_0886A008, Float, (Game &game, u32 a0)) {
    return func_0886B598(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x0886A014u, func_0886A014, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0886B9A4(game, word(game, a0 + 4u) + 0x4238u, a1, a2);
}

// 0x0886A020: a0 = *(a0 + 4) + 0x4238; j 0x0886B9A4 (the add is the delay slot, applied to the loaded member).
GT_FUNCTION(0x0886A020u, func_0886A020, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0886B9A4(game, word(game, a0 + 4u) + 0x4238u, a1, a2);
}

GT_FUNCTION(0x0886A02Cu, func_0886A02C, Word, (Game &game, u32 a0)) {
    return func_0886B2F4(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x0886A038u, func_0886A038, Word, (Game &game, u32 a0)) {
    return func_0886B2F4(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x0886A044u, func_0886A044, Word, (Game &game, u32 a0)) {
    return func_08875120(game, word(game, a0 + 4u) + 0x8u);
}

GT_FUNCTION(0x0886A050u, func_0886A050, Word, (Game &game, u32 a0)) {
    return func_08875128(game, word(game, a0 + 4u) + 0x8u);
}

GT_FUNCTION(0x0886A05Cu, func_0886A05C, Word, (Game &game, u32 a0)) {
    return func_08875130(game, word(game, a0 + 4u) + 0x8u);
}

GT_FUNCTION(0x0886A068u, func_0886A068, Word, (Game &game, u32 a0)) {
    return func_0886B420(game, word(game, a0 + 4u) + 0x4238u);
}

GT_FUNCTION(0x0886A280u, func_0886A280, Void, (Game &game, u32 self, float f0)) {
    func_0886A13C(game, word(game, self + 4u), f0);
}

// Under the lock, whether the 128-entry ring is not full.
GT_FUNCTION(0x0886A288u, func_0886A288, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self + 0x4u);
    const u32 lock = owner + 0x4210u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 ring = owner + 0xCu;
    const u32 next = (u16_at(game, ring + 0x4200u) + 1u) & 0x7Fu;
    const u32 pending = u16_at(game, ring + 0x4202u) ^ next;
    gt_libc_page_heap_heap_unlock(game, lock);
    return pending != 0u ? 1u : 0u;
}

// 0x0886A464 (a0 = self, a1 = an argument kept for 0x08B7C830, a2 = a flag byte, a3 = a value): with a zero flag the function
// is a tail call to 0x088750AC(self[4] + 8). Otherwise it locks self[4]+0x4210 through 0x08B344E0, takes the 16-bit index at
// self[4]+0x420C and the tag at +0x420E, picks element self[4]+0xC+index*0x84: when the tag differs from (index+1)&0x7F its
// byte +4 is cleared, 0x08B7C830(byte +5, a1, 0x7E) runs, a3 goes to its first word and the index advances; then it tail calls
// 0x08B3457C(lock).
GT_FUNCTION(0x0886A464u, func_0886A464, Void, (Game &game, u32 self, u32 kept, u32 a2, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 flag = a2 & 0xFFu;
    if (flag == 0u) {
        frame.close();
        func_088750AC(game, word(game, self + 4u) + 8u, kept);
        return;
    }
    const u32 base = word(game, self + 4u);
    const u32 lock = base + 0x4210u;
    const u32 record = base + 0xCu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 index = u16_at(game, record + 0x4200u);
    const u32 tag = u16_at(game, record + 0x4202u);
    const u32 element = record + (index << 7) + (index << 2);
    const u32 next = (index + 1u) & 0x7Fu;
    if (tag != next) {
        put8(game, element + 4u, 0u);
        func_08B7C830(game, element + 5u, kept, 0x7Eu);
        put(game, element, value);
        put16(game, record + 0x4200u, next);
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

// 0886A538: clears the object's header, zeroes 0x80 records of 0x84 bytes (byte +0x83), runs the two setup calls and tail-calls 0886AF48.
GT_FUNCTION(0x0886A538u, func_0886A538, Word, (Game &game, u32 self)) {
    const u32 inner = self + 0x4238u;
    {
        Frame frame(game, 0x10u);
        put(game, self, 0u);
        put(game, self + 4u, 0u);
        func_08875038(game, self + 8u, inner);
        put16(game, self + 0x420Cu, 0u);
        put16(game, self + 0x420Eu, 0u);
        func_08B28DCC(game, self + 0x4210u);
        for (u32 k = 0; k < 0x80u; ++k) put8(game, self + 0xCu + k * 0x84u + 0x83u, 0u);
        func_0886CE44(game, inner);
        put(game, self + 0x4240u, 0x08CBF6C0u);
    }
    return func_0886AF48(game, inner, self + 0x4240u);
}

// Constructor of the object at a0: clears its head words and the 0x80 flags at +0x83 (stride 0x84), calls 0x08875038 and 0x08B28DCC on its
// parts, sets the vtable 0x08CBF6C0 at +0x4240, then tail calls 0x0886AF48(+0x4238, +0x4240).
GT_FUNCTION(0x0886A5C8u, func_0886A5C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0u);
        put(game, self + 4u, 0u);
        func_08875038(game, self + 8u, self + 0x4238u);
        put16(game, self + 0x420Cu, 0u);
        put16(game, self + 0x420Eu, 0u);
        func_08B28DCC(game, self + 0x4210u);
        u32 flag = self + 0xCu;
        for (u32 i = 0u; i < 0x80u; ++i) {
            put8(game, flag + 0x83u, 0u);
            flag += 0x84u;
        }
        func_0886CE44(game, self + 0x4238u);
        put(game, self + 0x4240u, 0x08CBF6C0u);
    }
    func_0886AF48(game, self + 0x4238u, self + 0x4240u);
}

// 0x0886A7B0 (a0 = object): sub = object + 0x4238; 0x0886BFC0(sub); word +0x4240 = 0x08CBF6E8; 0x0886D88C(sub); 0x08B28DC4(object + 0x4210);
// tail call 0x08875138(object + 8).
GT_FUNCTION(0x0886A7B0u, func_0886A7B0, Void, (Game &game, u32 self)) {
    const u32 sub = self + 0x4238u;
    {
        Frame frame(game, 0x10u);
        func_0886BFC0(game, sub);
        put(game, self + 0x4240u, 0x08CBF6E8u);
        func_0886D88C(game, sub);
        func_08B28DC4(game, self + 0x4210u);
    }
    func_08875138(game, self + 8u);
}

// vtable_tail rows
GT_FUNCTION(0x0886A858u, func_0886A858, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF710u);
    return func_0887C644(game, a0 + 100u);
}

// func_0887D080 with other constants:
GT_FUNCTION(0x0886A86Cu, func_0886A86C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF710u);
    return func_0887C644(game, a0 + 100u);
}

GT_FUNCTION(0x0886A880u, func_0886A880, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF710u);
    {
        Frame frame(game, 0x10u);
        func_0887C644(game, self + 0x64u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x0886A948u, func_0886A948, Word, (Game &, u32 self)) {
    return self + 68u;
}

// func_0886A9A0(this, i) -> this->slot[i] (words from +0x24) for i < 8, else 0.
GT_FUNCTION(0x0886A9A0u, func_0886A9A0, Word, (Game &game, u32 a0, u32 a1)) {
    return a1 < 8u ? word(game, a0 + a1 * 4u + 36u) : 0u;
}

// func_0886AAA4(self = a0, item = a1): item null: nothing. Otherwise item->vtable[0x10](item) < 8 (unsigned) is required (else nothing more); then func_0886AA0C(self, item->vtable[0x10](item)) (a second call of the same slot), self[0x24 + 4 * item->vtable[0x10](item)] = item (a third call),
// func_0887E1C8(item, self) and three calls item->vtable[0x14](item, i, self[0x10 + 4 i]) for i = 0, 1, 2. v0 is the last call's.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (item == 0u) return;`; `if (!(kind < 8u)) {`.
GT_FUNCTION(0x0886AAA4u, func_0886AAA4, Void, (Game &game, u32 self, u32 item)) {
    const Frame original_frame(game, 0x20u);
    if (item == 0u) return;
    const u32 kind = call_virtual(game, item, 0x10u, {item}).v0;
    if (!(kind < 8u)) {
        return;
    }
    const u32 again = call_virtual(game, item, 0x10u, {item}).v0;
    func_0886AA0C(game, self, again);
    const u32 third = call_virtual(game, item, 0x10u, {item}).v0;
    put(game, self + (third << 2) + 0x24u, item);
    func_0887E1C8(game, item, self);
    u32 at = self;
    for (u32 i = 0u; i != 3u; ++i) {
        const u32 table = word(game, item);
        const u32 slot = word(game, table + 0x14u);
        const u32 argument = word(game, at + 0x10u);
          // v0 = the vtable, v1 = the slot's function (jalr v1)
        call_address(game, slot, {item, i, argument});
        at += 4u;
    }
}

GT_FUNCTION(0x0886AC14u, func_0886AC14, Word, (Game &)) {
    return 0u;
}

// 0x0886AC1C (a0 = self, a1 = text, a2 = value): vtable 0x08CBF710 at +0, 0x08B93A24(self+4, self), the value at +0x1C,
// 0x0887C7A0(self+0x64, self), byte +0x20 = 0, three zero words from +0x10 and eight from +0x24; a non-empty text goes to
// 0x08B7C830(self+0x44, text, 0x1F) with byte +0x63 = 0, else 0x08B37640(self+0x44, 0x08C9F65C, the global at 0x08CE2E28)
// runs and that global counts up.
GT_FUNCTION(0x0886AC1Cu, func_0886AC1C, Word, (Game &game, u32 self, u32 text, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF710u);
    func_08B93A24(game, self + 4u, self);
    put(game, self + 0x1Cu, value);
    put8(game, self + 0x20u, 0u);
    func_0887C7A0(game, self + 0x64u, self);
    for (u32 i = 0u; i < 3u; ++i) put(game, self + 0x10u + i * 4u, 0u);
    for (u32 i = 0u; i < 8u; ++i) put(game, self + 0x24u + i * 4u, 0u);
    if (text != 0u && s8_at(game, text) != 0) {
        result = static_cast<u32>(func_08B7C830(game, self + 0x44u, text, 0x1Fu));
        put8(game, self + 0x63u, 0u);
    } else {
        result = gt_libc_sprintf(game, self + 0x44u, 0x08C9F65Cu, word(game, 0x08CE2E28u));
        put(game, 0x08CE2E28u, word(game, 0x08CE2E28u) + 1u);
    }
    return result;
}

GT_FUNCTION(0x0886AEDCu, func_0886AEDC, Word, (Game &game, u32 a0, u32 argument_value)) {
    Frame frame(game, 0x10u);
    u32 matched = 0u;
    if (argument_value != 0u) {
        const u32 found = func_0886A948(game, a0);
        matched = static_cast<u32>(func_08B7B8C4(game, found, argument_value)) == 0u ? 1u : 0u;
    }
    return matched;
}

GT_FUNCTION(0x0886AF24u, func_0886AF24, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 52u, value);
}

// Field 0x34u of the object at +0x4.
GT_FUNCTION(0x0886AF30u, func_0886AF30, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x34u);
}

GT_FUNCTION(0x0886AF3Cu, func_0886AF3C, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 68u, value);
}

GT_FUNCTION(0x0886AF48u, func_0886AF48, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 128u, value);
    return word(game, self + 4u);
}

GT_FUNCTION(0x0886AF64u, func_0886AF64, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return u8_at(game, kept_v1 + 48u);
}

GT_FUNCTION(0x0886AF70u, func_0886AF70, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    const u32 next_a1 = (a1 << 2) + answer;
    return word(game, next_a1 + 0x10u);
}

// Field 0x44u of the object at +0x4.
GT_FUNCTION(0x0886AF84u, func_0886AF84, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x44u);
}

// Field 0x44u of the object at +0x4.
GT_FUNCTION(0x0886AF90u, func_0886AF90, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x44u);
}

GT_FUNCTION(0x0886AF9Cu, func_0886AF9C, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + static_cast<std::uint32_t>(56);
}

GT_FUNCTION(0x0886AFA8u, func_0886AFA8, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + 56u;
}

// Field 0x180u of the object at +0x4.
GT_FUNCTION(0x0886AFB4u, func_0886AFB4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x180u);
}

GT_FUNCTION(0x0886AFC0u, func_0886AFC0, Void, (Game &)) {
}

// func_0886AF70 with other constants:
GT_FUNCTION(0x0886AFFCu, func_0886AFFC, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    const u32 next_a1 = (a1 << 2) + answer;
    return word(game, next_a1 + 0x48u);
}

GT_FUNCTION(0x0886B010u, func_0886B010, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    const u32 next_a1 = (a1 << 2) + answer;
    return word(game, next_a1 + 0x48u);
}

GT_FUNCTION(0x0886B024u, func_0886B024, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    const u32 next_a1 = (a1 << 2) + answer;
    return word(game, next_a1 + 0x50u);
}

GT_FUNCTION(0x0886B038u, func_0886B038, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    const u32 next_a1 = (a1 << 2) + answer;
    return word(game, next_a1 + 0x50u);
}

GT_FUNCTION(0x0886B04Cu, func_0886B04C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    const u32 next_a1 = (a1 << 2) + answer;
    return word(game, next_a1 + 0x58u);
}

// func_0886B060(this, i) -> the word 0x58 + 4 * i of the object at +4.
GT_FUNCTION(0x0886B060u, func_0886B060, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, word(game, a0 + 4u) + a1 * 4u + 88u);
}

GT_FUNCTION(0x0886B074u, func_0886B074, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 124u, value);
}

GT_FUNCTION(0x0886B080u, func_0886B080, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return word(game, inner + 124u);
}

// Batch 153 rows (tools.family_rows).
GT_FUNCTION(0x0886B08Cu, func_0886B08C, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return word(game, kept_v1 + 124u);
}

GT_FUNCTION(0x0886B098u, func_0886B098, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 108u, value);
}

GT_FUNCTION(0x0886B0A4u, func_0886B0A4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return word(game, kept_v1 + 108u);
}

// Stores a2 in the child object unless a1 is set.
GT_FUNCTION(0x0886B0B0u, func_0886B0B0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    if (a1 == 0u) {
        const u32 child = word(game, a0 + 0x4u);
        put(game, child + 0x70u, a2);
    }
}

GT_FUNCTION(0x0886B0C8u, func_0886B0C8, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return word(game, kept_v1 + 112u);
}

// Sets the byte at +0x14C of the object at +4.
GT_FUNCTION(0x0886B0D4u, func_0886B0D4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x4u);
    put8(game, object + 0x14Cu, static_cast<u8>(a1));
    return object;
}

GT_FUNCTION(0x0886B0E0u, func_0886B0E0, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 332u);
}

GT_FUNCTION(0x0886B0ECu, func_0886B0EC, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self + 4u);
    put_float(game, inner + 328u, value);
    return word(game, self + 4u);
}

// func_0886B0F8(this) -> the float at +0x148 of the object at +4 when its byte +0x14C is clear, else 0.0.
GT_FUNCTION(0x0886B0F8u, func_0886B0F8, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 object = word(game, a0 + 4u);
    answer = u8_at(game, object + 332u);
    return answer == 0u ? float_at(game, object + 328u) : 0.0f;
}

GT_FUNCTION(0x0886B114u, func_0886B114, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 4u) + static_cast<std::uint32_t>(328));
}

// func_0886B120(this) -> whether the word +0x154 of the object at +4 is nonzero.
GT_FUNCTION(0x0886B120u, func_0886B120, Word, (Game &game, u32 a0)) {
    return word(game, word(game, a0 + 4u) + 340u) != 0u ? 1u : 0u;
}

// 0x0886B130: fills the record at self->[4] + 0x15C (the base): clears +0xC, stores f0 (its old +0x18) at +8, f14 at +0x1C,
// f12 at +0x10 and f13 at +0x14; when f13 <= f14 the +0x18 word becomes f12. Then bit 1 and bit 0 of +0x20 are set.
GT_FUNCTION(0x0886B130u, func_0886B130, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    float kept_f0 = 0.0f;
    const u32 base = word(game, a0 + 4u) + 0x15Cu;
    kept_f0 = float_at(game, base + 0x18u);
    put(game, base + 0xCu, 0u);
    put_float(game, base + 0x8u, kept_f0);
    put_float(game, base + 0x1Cu, f2);
    put_float(game, base + 0x10u, f0);
    put_float(game, base + 0x14u, f1);
    if (f1 <= f2) put_float(game, base + 0x18u, f0);
    const u32 flags = word(game, base + 0x20u) | 3u;
    put(game, base + 0x20u, flags);
}

// Sum of two floats of the inner object.
GT_FUNCTION(0x0886B16Cu, func_0886B16C, Float, (Game &game, u32 a0)) {
    const u32 inner = word(game, a0 + 0x4u);
    const float first = float_at(game, inner + 0x174u);
    const float second = float_at(game, inner + 0x15Cu);
    return second + first;
}

GT_FUNCTION(0x0886B180u, func_0886B180, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    func_0887DF4C(game, word(game, a0 + 4u) + 0x88u, a1);
}

GT_FUNCTION(0x0886B1A0u, func_0886B1A0, Word, (Game &game, u32 a0)) {
    return func_0887D398(game, word(game, a0 + 4u) + 0x88u);
}

GT_FUNCTION(0x0886B2BCu, func_0886B2BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886B2C4u, func_0886B2C4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// func_08929A8C with other constants:
GT_FUNCTION(0x0886B2CCu, func_0886B2CC, Word, (Game &)) {
    return 0x08C9F668u;
}

GT_FUNCTION(0x0886B2D8u, func_0886B2D8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886B2E0u, func_0886B2E0, Word, (Game &game, u32 self)) {
    return func_08B1FDB0(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x0886B2E8u, func_0886B2E8, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 12u, value);
}

GT_FUNCTION(0x0886B2F4u, func_0886B2F4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return word(game, kept_v1 + 12u);
}

// Field 0xCu of the object at +0x4.
GT_FUNCTION(0x0886B300u, func_0886B300, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0xCu);
}

GT_FUNCTION(0x0886B31Cu, func_0886B31C, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + static_cast<std::uint32_t>(524);
}

GT_FUNCTION(0x0886B338u, func_0886B338, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + static_cast<std::uint32_t>(780);
}

GT_FUNCTION(0x0886B35Cu, func_0886B35C, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 236u, value);
    return word(game, self + 4u);
}

// func_08AC0B50 with other constants:
GT_FUNCTION(0x0886B368u, func_0886B368, Void, (Game &game)) {
    func_0887C030(game);
}

// The 68-byte record at an index, or the static default one (built on first use).
GT_FUNCTION(0x0886B374u, func_0886B374, Word, (Game &game, u32 self, u32 index)) {
    const Frame frame(game, 0x10u);
    if (u8_at(game, 0x08CE2E90u) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, 0x08CE2E90u)) != 0u) {
            func_0887C020(game, 0x08CE2E98u);
            func_08B64494(game, 0x08CE2E90u);
            func_08B77B1C(game, 0x0886B368u);
        }
    }
    const u32 records = word(game, word(game, self + 0x4u) + 0xECu);
    return records != 0u ? records + index * 68u : 0x08CE2E98u;
}

// Field 0x80u of the object at +0x4.
GT_FUNCTION(0x0886B414u, func_0886B414, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x80u);
}

// Field 0xF0u of the object at +0x4.
GT_FUNCTION(0x0886B420u, func_0886B420, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0xF0u);
}

GT_FUNCTION(0x0886B42Cu, func_0886B42C, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + static_cast<std::uint32_t>(248);
}

GT_FUNCTION(0x0886B438u, func_0886B438, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + 136u;
}

// func_0886B444(this, i) -> bit i of the mask at the word +0x32C of the object at +4, for 0 <= i < 14; else 0.
// Branches the routes do not take (checked against the asm by hand): a negative index (0), an index >= 14 (0).
GT_FUNCTION(0x0886B444u, func_0886B444, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 4u);
    const auto i = static_cast<s32>(a1);
    if (i < 0) {
        return 0u;
    }
    if (i >= 14) {
        return 0u;
    }
    const u32 mask = word(game, object + 812u + static_cast<u32>((i >> 5) << 2));
    return (static_cast<s32>(mask) >> (i & 31)) & 1;
}

GT_FUNCTION(0x0886B4E8u, func_0886B4E8, Word, (Game &game, u32 a0, u32 a1)) {
    return u16_at(game, word(game, a0 + 4u) + a1 * 2u + 0x330u);
}

GT_FUNCTION(0x0886B4FCu, func_0886B4FC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 table = word(game, a0 + 4u);
    put16(game, table + a1 * 2u + 0x330u, a2);
}

// Counts a half-word counter up to the limit, wrapping to 0 if asked.
GT_FUNCTION(0x0886B510u, func_0886B510, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 slot = word(game, a0 + 0x4u) + (a1 << 1);
    const u32 limit = a2 & 0xFFFFu;
    const u32 wrap = a3 & 0xFFu;
    const u32 count = u16_at(game, slot + 0x330u);
    if (count != limit) put16(game, slot + 0x330u, static_cast<u16>(count + 1u));
    else if (wrap != 0u) put16(game, slot + 0x330u, 0u);
    return count;
}

// Counts a half-word counter down to 0, wrapping to the limit if asked.
GT_FUNCTION(0x0886B548u, func_0886B548, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 slot = word(game, a0 + 0x4u) + (a1 << 1);
    const u32 limit = a2 & 0xFFFFu;
    const u32 wrap = a3 & 0xFFu;
    const u32 count = u16_at(game, slot + 0x330u);
    if (count != 0u) put16(game, slot + 0x330u, static_cast<u16>(count - 1u));
    else if (wrap != 0u) put16(game, slot + 0x330u, static_cast<u16>(limit));
    return count - 1u;
}

GT_FUNCTION(0x0886B580u, func_0886B580, Float, (Game &game, u32 a0)) {
    return func_0887D310(game, word(game, a0 + 4u) + 0x88u);
}

// Clears the word at +0x144 of the object at +4.
GT_FUNCTION(0x0886B58Cu, func_0886B58C, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    put(game, object + 0x144u, 0u);
}

GT_FUNCTION(0x0886B598u, func_0886B598, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 4u) + static_cast<std::uint32_t>(324));
}

// 0x089C6760: the frame base goes in a3 (addu in the jal delay slot); v0 = func_089C6610(a0, a1, a2, sp).
// 0x0886B6D0 (a0 = object): v0 = the word at +0 of func_08B1FE38(the word at +4).
GT_FUNCTION(0x0886B6D0u, func_0886B6D0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08B1FE38(game, word(game, a0 + 4u), a1);
    return word(game, found);
}

GT_FUNCTION(0x0886B9A4u, func_0886B9A4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0886B920(game, a0, a1, a2);
}

// func_0886BA50(this, other): this[1]->[0x68] = 1 (a byte); s = other's slot 0x24 (called on other); p = this[1]; when p[0xB] (0x2C) and s are both set:
// o = func_0887C900(p + 0x3C) is the address of three floats, func_08AF12EC(s[1], o[0], o[1], o[2]) (floats in f12-f14), then the tail call
// func_08AF12D0(s[1], 1, 1, 1). Otherwise v0 = p[0xB] (the loaded word) and nothing else runs.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a zero flag word (the `beqz` lands on the epilogue with v0 = 0) or a zero s (the
// `beqz` lands there with v0 = the flag word); the compared cases take neither.
GT_FUNCTION(0x0886BA50u, func_0886BA50, Word, (Game &game, u32 self, u32 other)) {
    u32 target;
    {
        Frame frame(game, 0x10u);
        const u32 owner = word(game, self + 4u);
        put8(game, owner + 0x68u, 1u);
        const u32 slot = word(game, word(game, other) + 0x24u);
        const u32 s = call_pointer(game, slot, {other}).v0;
        const u32 p = word(game, self + 4u);
        const u32 flag = word(game, p + 0x2Cu);
        if (flag == 0u || s == 0u) {
            return flag;
        }
        const u32 vector = func_0887C900(game, p + 0x3Cu);
        const float z = float_at(game, vector + 8u);
        const u32 handle = word(game, s + 4u);
        const float x = float_at(game, vector);
        const float y = float_at(game, vector + 4u);
        func_08AF12EC(game, handle, x, y, z);
        target = word(game, s + 4u);
    }
    return func_08AF12D0(game, target, 1u, 1u, 1u);
}

GT_FUNCTION(0x0886BAECu, func_0886BAEC, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return word(game, inner + 336u);
}

// func_0886BAF8 / func_0886BC14(this): the word at this[1] + 0x150 decremented / incremented (an ll/sc loop that succeeds: v0 = 1).
GT_FUNCTION(0x0886BAF8u, func_0886BAF8, Word, (Game &game, u32 a0)) {
    const u32 at = word(game, a0 + 4u) + 0x150u;
    put(game, at, word(game, at) - 1u);
    return 1u;
}

GT_FUNCTION(0x0886BB1Cu, func_0886BB1C, Void, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0 + 4u);
    kept_v1 = answer + 0x154u;
    answer_2 = word(game, kept_v1) - 1u;
    put(game, kept_v1, answer_2);
}

GT_FUNCTION(0x0886BC14u, func_0886BC14, Void, (Game &game, u32 a0)) {
    const u32 at = word(game, a0 + 4u) + 0x150u;
    put(game, at, word(game, at) + 1u);
}

GT_FUNCTION(0x0886BC38u, func_0886BC38, Void, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0 + 4u);
    kept_v1 = answer + 0x154u;
    answer_2 = word(game, kept_v1) + 1u;
    put(game, kept_v1, answer_2);
}

// 0x0886BD00 (a0 = object, a1 = record): 0x0887D364(word(a0+4) + 0x88, word(a1) + 0x64), then a tail call of
// 0x08B1FC48 with the reloaded word(a0+4) and a1. v0 is the tail call's.
GT_FUNCTION(0x0886BD00u, func_0886BD00, Void, (Game &game, u32 self, u32 record)) {
    const u32 member = word(game, self + 4u);
    {
        Frame frame(game, 0x10u);
        func_0887D364(game, member + 0x88u, word(game, record) + 0x64u);
    }
    func_08B1FC48(game, word(game, self + 4u), record);
}

GT_FUNCTION(0x0886BD48u, func_0886BD48, Void, (Game &game, u32 self, u32 a1)) {
    func_08B1FBEC(game, word(game, self + 4u), a1);
}

// Per-frame update of a controller: counts down a delay, accumulates time, eases a value and updates the children.
GT_FUNCTION(0x0886BD50u, func_0886BD50, Void, (Game &game, u32 self, u32 clock)) {
    const Frame frame(game, 0x20u);
    u32 state = word(game, self + 0x4u);
    const s32 delay = static_cast<s32>(word(game, state + 0x158u));
    if (delay > 0) {
        put(game, state + 0x158u, static_cast<u32>(delay - 1));
        state = word(game, self + 0x4u);
        if (word(game, state + 0x158u) == 0u) {
            func_0886BAF8(game, self);
            state = word(game, self + 0x4u);
        }
    }
    put8(game, state + 0x68u, 0u);
    u32 table = word(game, clock);
    const float answer = call_pointer(game, word(game, table + 0x1Cu), {clock}).f0;
    const float elapsed = answer;
    const float factor = func_0886B0F8(game, self);
    state = word(game, self + 0x4u);
    const float speed = hot::psp_mul(elapsed, factor);
    if (u8_at(game, state + 0x14Cu) == 0u) {
        table = word(game, clock);
        float total = float_at(game, state + 0x144u);
        const float answer_2 = call_pointer(game, word(game, table + 0x1Cu), {clock}).f0;
        total = total + answer_2;
        put_float(game, state + 0x144u, total);
        state = word(game, self + 0x4u);
    }
    func_0887D990(game, state + 0x88u, speed);
    const u32 ease = word(game, self + 0x4u) + 0x15Cu;
    const float step = hot::psp_mul(speed, 60.0f);
    const float time = float_at(game, ease + 0x1Cu);
    const float duration = float_at(game, ease + 0x14u);
    if (duration <= time) {
        const u32 flags = word(game, ease + 0x20u);
        const float target = float_at(game, ease + 0x10u);
        const u32 updated = ((flags & ~2u) | ((flags & 1u) << 1u)) & ~1u;
        put_float(game, ease + 0x18u, target);
        put(game, ease + 0x20u, updated);
    } else {
        const u32 flags = word(game, ease + 0x20u);
        float progress = time / duration;
        if (((flags >> 2u) & 1u) != 0u) {
            const float shifted = progress - 0.5f;
            const float angle = hot::psp_mul(shifted, std::bit_cast<float>(0x40490FDBu));
            const float wave = func_08B66524(game, angle);
            progress = hot::psp_mul(wave + 1.0f, 0.5f);
        }
        const float exponent = float_at(game, ease + 0x4u);
        const float from = float_at(game, ease + 0x8u);
        const float power = func_08B67720(game, progress, exponent);
        const float target = float_at(game, ease + 0x10u);
        const u32 running = flags | 2u;
        const float range = target - from;
        put(game, ease + 0x20u, running);
        put_float(game, ease + 0x18u, from + hot::psp_mul(power, range));
        if ((running & 1u) != 0u) {
            put(game, ease + 0x20u, running & ~1u);
        } else {
            put_float(game, ease + 0x1Cu, step + time);
        }
    }
    state = word(game, self + 0x4u);
    const u32 emitter = word(game, state + 0x44u);
    if (emitter != 0u) {
        func_08AF2654(game, emitter, state + 0x38u);
        state = word(game, self + 0x4u);
        state = word(game, state + 0x4u);
    } else {
        state = word(game, state + 0x4u);
    }
    while (state != 0u) {
        const u32 child = word(game, state);
        const u32 child_table = word(game, child);
        call_address(game, word(game, child_table + 0x14u), {child}, {speed});
        state = word(game, state + 0x8u);
    }
}

} // namespace gt::game
