// Functions from 08B24000 on, in address order.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B240C0: base constructor, vtable at +0, three sub-objects reset at +0x1C/+0x44/+0x70 and the byte at +0x9C cleared;
// v0 is the last sub-object reset's result.
GT_FUNCTION(0x08B240C0u, func_08B240C0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B248FC(game, self);
    put(game, self, 0x08CD9600u);
    func_08B28DCC(game, self + 0x1Cu);
    func_08B28D34(game, self + 0x44u);
    const u32 result = func_08B28D34(game, self + 0x70u);
    put8(game, self + 0x9Cu, 0u);
    return result;
}

// func_08B2410C(this): func_08B248FC(this), vtable 0x08CD9600, func_08B28DCC(this + 0x1C), func_08B28D34(this + 0x44),
// func_08B28D34(this + 0x70), byte +0x9C = 0.
GT_FUNCTION(0x08B2410Cu, func_08B2410C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_08B248FC(game, self);
    put(game, self, 0x08CD9600u);
    (void)func_08B28DCC(game, self + 28u);
    (void)func_08B28D34(game, self + 68u);
    (void)func_08B28D34(game, self + 112u);
    put8(game, self + 156u, 0u);
}

// func_08B241A0(this): vtable 0x08CD9600, func_08B28BE0(this + 0x70), func_08B28BE0(this + 0x44),
// func_08B28DC4(this + 0x1C), then func_08B24A0C(this) (tail call).
GT_FUNCTION(0x08B241A0u, func_08B241A0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9600u);
    {
        Frame frame(game, 0x10u);
        (void)func_08B28BE0(game);
        (void)func_08B28BE0(game);
        (void)func_08B28DC4(game, self + 28u);
    }
    func_08B24A0C(game, self);
}

// func_08B24238(this): +0x4, +0x8, +0xC = 0, func_08B28D94(this + 0x44), func_08B28D94(this + 0x70), byte +0x9C = 0.
GT_FUNCTION(0x08B24238u, func_08B24238, Void, (Game &game, u32 self)) {
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 12u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_08B28D94(game, self + 68u);
        (void)func_08B28D94(game, self + 112u);
    }
    put8(game, self + 156u, 0u);
}

// func_08B24278(this): byte +0x9C = 1, func_08B28C74(this + 0x44), then func_08B28C74(this + 0x70) (tail call).
GT_FUNCTION(0x08B24278u, func_08B24278, Void, (Game &game, u32 self)) {
    put8(game, self + 156u, 1u);
    {
        Frame frame(game, 0x10u);
        (void)func_08B28C74(game, self + 68u);
    }
    func_08B28C74(game, self + 112u);
}

// 0x08B242AC: calls 0x08B344E0(a0+0x1C); when a1 != 0 calls 0x08B24A8C(a0, a1); calls 0x08B3457C(a0+0x1C); when *(a0+0xC) != 0
// tail-calls 0x08B28C74(a0+0x44).
GT_FUNCTION(0x08B242ACu, func_08B242AC, Word, (Game &game, u32 self, u32 a1)) {
    u32 result = 0u;
    bool tail = false;
    {
        Frame frame(game, 0x10u);
        const u32 lock = self + 0x1Cu;
        gt_libc_page_heap_heap_lock(game, lock);
        if (a1 != 0u) func_08B24A8C(game, self, a1);
        const u32 next = word(game, self + 0xCu);
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        tail = next != 0u;
    }
    if (tail) return func_08B28C74(game, self + 0x44u);
    return result;
}

// func_08B2432C(this, buffer, length): drains a buffer source. Each round locks (func_08B344E0(this + 0x1C)); this[0x9C] (a stop flag) set or length == 0 ends it. Otherwise
// n = func_08B24B4C(this, buffer, length) is taken: length -= n, total += n, buffer += n * this[0x14] (the byte stride); with the stop flag set after the call or n == 0 the
// func_08B28C74(this + 0x70) wake-up runs; func_08B3457C(this + 0x1C) unlocks and func_08B28C44(this + 0x44) signals before the next round. v0 = the total.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): everything after the first round: every compared case drains the whole length at once (remaining == 0 after func_08B24B4C, the `beqz` to the unlock) or sees the stop flag. The continuing round is read from the asm only: buffer += n * this[0x14] (mtlo / madd / mflo, the low 32 bits), the stop flag re-read after the call (set: the wake-up only when n == 0), func_08B3457C, func_08B28C74(this + 0x70) and func_08B28C44(this + 0x44), then the jump back.
GT_FUNCTION(0x08B2432Cu, func_08B2432C, Void, (Game &game, u32 self, u32 cursor, u32 remaining)) {
    u32 total = 0u;
    const u32 lock = self + 0x1Cu;
    Frame frame(game, 0x20u);
    for (;;) {
        gt_libc_page_heap_heap_lock(game, lock);
        u32 stopped = u8_at(game, self + 0x9Cu);
        u32 wake = 1u;
        if (stopped != 0u) break;
        const u32 taken = func_08B24B4C(game, self, cursor, remaining);
        remaining -= taken;
        total += taken;
        if (remaining == 0u) break;
        const u32 stride = word(game, self + 0x14u);
        stopped = u8_at(game, self + 0x9Cu);
        cursor += taken * stride;
        if (stopped != 0u) wake = taken == 0u ? 1u : 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        if (wake != 0u) (void)func_08B28C74(game, self + 0x70u);
        func_08B28C44(game, self + 0x44u);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_08B2450C(this) -> -1 when the byte +0x9C is set, else 0, after func_08B28C44(this + 0x44) when +0xC
// is zero (read under the mutex at +0x1C).
GT_FUNCTION(0x08B2450Cu, func_08B2450C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x1Cu);
    const u32 closed = u8_at(game, self + 0x9Cu);
    const bool empty = closed == 0u && word(game, self + 0xCu) == 0u;
    (void)gt_libc_page_heap_heap_unlock(game, self + 0x1Cu);
    if (empty) (void)func_08B28C44(game, self + 0x44u);
    return closed != 0u ? 0xFFFFFFFFu : 0u;
}

// func_08B24580(this) -> -1 when the byte +0x9C is set, else 0, after func_08B28C44(this + 0x70) when
// +0x18 caught up with +0xC (read under the mutex at +0x1C).
GT_FUNCTION(0x08B24580u, func_08B24580, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x1Cu);
    const u32 closed = u8_at(game, self + 0x9Cu);
    const bool caught_up = closed == 0u && word(game, self + 0x18u) == word(game, self + 0xCu);
    (void)gt_libc_page_heap_heap_unlock(game, self + 0x1Cu);
    if (caught_up) (void)func_08B28C44(game, self + 0x70u);
    return closed != 0u ? 0xFFFFFFFFu : 0u;
}

// 0x08B245FC: sets *a0 = 64-bit-low sum of a1+0x10 and a1+8*a1+0x14 (mult-add, low word), calls 0x08B24AE8 for the high word; v0 = a0.
GT_FUNCTION(0x08B245FCu, func_08B245FC, Word, (Game &game, u32 dest, u32 src)) {
    Frame frame(game, 0x20u);
    const u32 lock = src + 0x1Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 sum = word(game, src + 0x10u) + word(game, src + 0x8u) * word(game, src + 0x14u);
    const u32 high = func_08B24AE8(game, src);
    put(game, dest + 4u, high);
    put(game, dest, sum);
    gt_libc_page_heap_heap_unlock(game, lock);
    return dest;
}

// 0x08B24678 (a0 = dst, a1 = src): as 0x08B245FC, reading src+4 and calling 0x08B24CF0.
GT_FUNCTION(0x08B24678u, func_08B24678, Word, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x20u);
    const u32 field = src + 0x1Cu;
    gt_libc_page_heap_heap_lock(game, field);
    const u32 lo = word(game, src + 0x10u) + word(game, src + 0x4u) * word(game, src + 0x14u);
    const u32 r = func_08B24CF0(game, src);
    put(game, dst + 4u, r);
    put(game, dst, lo);
    gt_libc_page_heap_heap_unlock(game, field);
    return dst;
}

// func_08B2477C(this): func_08B248FC(this), vtable 0x08CD9610, func_08B28DCC(this + 0x1C) (tail call).
GT_FUNCTION(0x08B2477Cu, func_08B2477C, Void, (Game &game, u32 self)) {
    {
        {
            Frame frame(game, 0x10u);
            (void)func_08B248FC(game, self);
        }
        put(game, self, 0x08CD9610u);
        if (0u != 0u) call_address(game, 0u, {self});
    }
    func_08B28DCC(game, self + 28u);
}

GT_FUNCTION(0x08B247B0u, func_08B247B0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B248FC(game, self);
        put(game, self, 0x08CD9610u);
    }
    return func_08B28DCC(game, self + 0x1Cu);
}

GT_FUNCTION(0x08B247E4u, func_08B247E4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        func_08B24954(game, self, a1, a2, a3);
        put(game, self, 0x08CD9610u);
    }
    return func_08B28DCC(game, self + 0x1Cu);
}

GT_FUNCTION(0x08B24818u, func_08B24818, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        func_08B24954(game, self, a1, a2, a3);
        put(game, self, 0x08CD9610u);
    }
    return func_08B28DCC(game, self + 0x1Cu);
}

GT_FUNCTION(0x08B2484Cu, func_08B2484C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9610u);
    {
        Frame frame(game, 0x10u);
        func_08B28DC4(game, self + 0x1Cu);
    }
    return func_08B24A0C(game, self);
}

GT_FUNCTION(0x08B24884u, func_08B24884, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9610u);
    {
        Frame frame(game, 0x10u);
        func_08B28DC4(game, self + 0x1Cu);
    }
    return func_08B24A0C(game, self);
}

// ---- 0x08B248BC: vtable 0x08CD9610; member 0x08B28DC4(this + 0x1C); 0x08B24A0C(this); tail 0x08B64654(this). ----
GT_FUNCTION(0x08B248BCu, func_08B248BC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD9610u);
        func_08B28DC4(game, self + 0x1Cu);
        func_08B24A0C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B248FCu, func_08B248FC, Void, (Game &game, u32 a0)) {
    constexpr u32 kVtable9620 = 0x08CD9620u;
    {
        const u32 self = a0;
        put(game, self, kVtable9620);
        put(game, self + 0x14u, 1u);
        put(game, self + 0x18u, 0u);
        put(game, self + 0x4u, 0u);
        put(game, self + 0x8u, 0u);
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
    }
}

// func_08B248FC with other constants:
GT_FUNCTION(0x08B24928u, func_08B24928, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtable9620 = 0x08CD9620u;
    {
        const u32 self = a0;
        put(game, self, kVtable9620);
        put(game, self + 0x14u, 1u);
        put(game, self + 0x18u, 0u);
        put(game, self + 0x4u, 0u);
        put(game, self + 0x8u, 0u);
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
        return kVtable9620;
    }
}

// Constructors: func_08B24954(this, a, b, c) and func_08B248FC (vtable 0x08CD9620, six fields),
// func_08B2B654 (vtable, six cleared words), func_0892F820 (vtable, two -1 words, two cleared),
// func_088F8884 (vtable, flags), func_08B2EDD4(this, x) (no vtable).
GT_FUNCTION(0x08B24954u, func_08B24954, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    constexpr u32 kVtable9620 = 0x08CD9620u;
    put(game, self + 0x18u, a3);
    put(game, self, kVtable9620);
    put(game, self + 0x10u, a1);
    put(game, self + 0x14u, a2);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
}

// func_08B24954 with other constants:
GT_FUNCTION(0x08B2497Cu, func_08B2497C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    constexpr u32 kVtable9620 = 0x08CD9620u;
    put(game, self + 0x18u, a3);
    put(game, self, kVtable9620);
    put(game, self + 0x10u, a1);
    put(game, self + 0x14u, a2);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    return kVtable9620;
}

// Constructor from a pair of words.
GT_FUNCTION(0x08B249A4u, func_08B249A4, Word, (Game &game, u32 self, u32 source)) {
    put(game, self, 0x08CD9620u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    const u32 first = word(game, source);
    put(game, self + 0x14u, 1u);
    put(game, self + 0x10u, first);
    const u32 second = word(game, source + 0x4u);
    put(game, self + 0x18u, second);
    return second;
}

// func_08B249A4 with other constants:
GT_FUNCTION(0x08B249D8u, func_08B249D8, Word, (Game &game, u32 self, u32 source)) {
    put(game, self, 0x08CD9620u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    const u32 first = word(game, source);
    put(game, self + 0x14u, 1u);
    put(game, self + 0x10u, first);
    const u32 second = word(game, source + 0x4u);
    put(game, self + 0x18u, second);
    return second;
}

GT_FUNCTION(0x08B24A0Cu, func_08B24A0C, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtable9620 = 0x08CD9620u;
    put(game, a0, kVtable9620);
    return kVtable9620;
}

// func_08B24A0C with other constants:
GT_FUNCTION(0x08B24A1Cu, func_08B24A1C, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtable9620 = 0x08CD9620u;
    put(game, a0, kVtable9620);
    return kVtable9620;
}

GT_FUNCTION(0x08B24A2Cu, func_08B24A2C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9620u);
    func_08B64654(game, self);
}

// Resets the state fields; the field at +0x14 becomes 1.
GT_FUNCTION(0x08B24A3Cu, func_08B24A3C, DoubleWord, (Game &game, u32 self)) {
    u64 result = 0u;
    result = pair(word(game, self + 0x10u), 1u);
    put(game, self + 0x14u, 1u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    return result;
}

GT_FUNCTION(0x08B24A60u, func_08B24A60, Void, (Game &game, u32 ring, u32 n)) {
    u32 position = word(game, ring + 0x8u) + n;
    const u32 capacity = word(game, ring + 0x18u);
    if (!(position < capacity)) position -= capacity;
    const u32 used = word(game, ring + 0xCu) - n;
    put(game, ring + 0x8u, position);
    put(game, ring + 0xCu, used);
}

// A ring buffer: +4 read, +8 write, +0xC used, +0x18 capacity.
// func_08B24A8C(ring, n): advances the read position by n (wrapping) and adds n to the used count;
// func_08B24A60(ring, n): advances the write position by n and subtracts n from it.
GT_FUNCTION(0x08B24A8Cu, func_08B24A8C, Void, (Game &game, u32 ring, u32 n)) {
    u32 position = word(game, ring + 0x4u) + n;
    const u32 capacity = word(game, ring + 0x18u);
    if (!(position < capacity)) position -= capacity;
    const u32 used = word(game, ring + 0xCu) + n;
    put(game, ring + 0x4u, position);
    put(game, ring + 0xCu, used);
}

// func_08B24AB8(ring, n) -> the address of the item n past the read position (wrapping): items of +0x14
// bytes at +0x10, read position +0x8, capacity +0x18.
GT_FUNCTION(0x08B24AB8u, func_08B24AB8, Word, (Game &game, u32 ring, u32 a1)) {
    const u32 capacity = word(game, ring + 0x18u);
    u32 position = word(game, ring + 0x8u) + a1;
    if (position >= capacity) position -= capacity;
    return word(game, ring + 0x10u) + position * word(game, ring + 0x14u);
}

// Takes up to a1 bytes from a ring buffer's read position and returns how many.
GT_FUNCTION(0x08B24B14u, func_08B24B14, Word, (Game &game, u32 self, u32 amount)) {
    const u32 limit = word(game, self + 0xCu);
    u32 position = word(game, self + 0x8u);
    if (limit < amount) amount = limit;
    if (position < amount) position += word(game, self + 0x18u);
    put(game, self + 0x8u, position - amount);
    return amount;
}

GT_FUNCTION(0x08B24D20u, func_08B24D20, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self + 0x10u, a1);
    put(game, self + 0x14u, a2);
    put(game, self + 0x18u, a3);
    for (const u32 offset : {0xCu, 0x4u, 0x8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B24D3Cu, func_08B24D3C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9630u);
    return 0x08CD9630u;
}

GT_FUNCTION(0x08B24D4Cu, func_08B24D4C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9630u);
    return 0x08CD9630u;
}

GT_FUNCTION(0x08B24D5Cu, func_08B24D5C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9630u);
    func_08B64654(game, self);
}

// Initialisers: func_08B24D6C(this) (the halfword at +0x20 = 0xFFF0, three cleared words),
// func_089582F8(this) (zeroed, then the byte at +0x14 = 1).
GT_FUNCTION(0x08B24D6Cu, func_08B24D6C, Void, (Game &game, u32 a0)) {
    put16(game, a0 + 0x20u, 0xFFF0u);
    for (const u32 offset : {0xCu, 0x4u, 0x8u}) put(game, a0 + offset, 0u);
}

GT_FUNCTION(0x08B24D84u, func_08B24D84, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 next_a2 = a2 + (a1);
    put(game, a0 + 0xCu, next_a2);
    put(game, a0 + 0x8u, a1);
}

GT_FUNCTION(0x08B24D94u, func_08B24D94, Void, (Game &)) {
}

GT_FUNCTION(0x08B24D9Cu, func_08B24D9C, Void, (Game &)) {
}

GT_FUNCTION(0x08B24DA4u, func_08B24DA4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9648u);
    return func_08B24D3C(game, self);
}

GT_FUNCTION(0x08B24DB4u, func_08B24DB4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9648u);
    return func_08B24D3C(game, self);
}

GT_FUNCTION(0x08B24DC4u, func_08B24DC4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9648u);
    {
        Frame frame(game, 0x10u);
        func_08B24D3C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B26A80u, func_08B26A80, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9630u);
    put(game, a0 + 0x10u, 0u);
    put8(game, a0 + 0x28u, 0u);
    put(game, a0 + 0x24u, 0u);
}

// 0x08B26A9C: base 0x08B26A80(this); +0x24 = this + 0x2A; vtable at this; v0 = vtable.
GT_FUNCTION(0x08B26A9Cu, func_08B26A9C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B26A80(game, self);
    put(game, self + 0x24u, self + 0x2Au);
    put(game, self, 0x08CD9648u);
    return 0x08CD9648u;
}

// func_08B26AD4(this): func_08B26A80(this), +0x24 = this + 0x2A, vtable 0x08CD9648.
GT_FUNCTION(0x08B26AD4u, func_08B26AD4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B26A80(game, self);
    }
    put(game, self + 36u, self + 42u);
    put(game, self, 0x08CD9648u);
}

// func_08B26A80 with other constants:
GT_FUNCTION(0x08B26B0Cu, func_08B26B0C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9630u);
    put(game, a0 + 0x10u, 0u);
    put8(game, a0 + 0x28u, 0u);
    put(game, a0 + 0x24u, 0u);
    return 0x08CD9630u;
}

// func_08B26B74(this, n, x, flag): func_08B26A80(this), vtable 0x08CD9648, byte +0x28 = flag, func_08B26B28(this, x, -1), +0x1C =
// n - 1, +0x24 = this + 0x2A, +0x14 = +0x18 = n, +0x10 = 0, then func_08B25968(this) (tail call).
GT_FUNCTION(0x08B26B74u, func_08B26B74, Void, (Game &game, u32 self, u32 n, u32 x, u32 a3)) {
    {
        Frame frame(game, 0x20u);
        (void)func_08B26A80(game, self);
        put(game, self, 0x08CD9648u);
        put8(game, self + 40u, a3 & 255u);
        (void)func_08B26B28(game, self, x, 0xFFFFFFFFu);
    }
    put(game, self + 28u, n - 1u);
    put(game, self + 36u, self + 42u);
    put(game, self + 20u, n);
    put(game, self + 24u, n);
    put(game, self + 16u, 0u);
    func_08B25968(game, self);
}

// func_08B26BFC: the object at a0 takes the vtable, the byte a3, a call with a2 and -1, the counts, then a tail call.
GT_FUNCTION(0x08B26BFCu, func_08B26BFC, Word, (Game &game, u32 self, u32 count, u32 source, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    {
        Frame frame(game, 0x20u);
        func_08B26A80(game, self);
        put(game, self, 0x08CD9648u);
        put8(game, self + 0x28u, flag);
        func_08B26B28(game, self, source, 0xFFFFFFFFu);
        put(game, self + 0x1Cu, count - 1u);
        put(game, self + 0x24u, self + 0x2Au);
        put(game, self + 0x14u, count);
        put(game, self + 0x18u, count);
        put(game, self + 0x10u, 0u);
    }
    return func_08B25968(game, self);
}

// 0x08B26D0C(base, first, index, link) → index, or `first` on the one path where the `bltzl` skips its delay: the
// insert of node `index` (16-byte nodes, key at +0 compared unsigned, signed 16-bit link at +6) into the tree rooted at
// `first`. `first` < 0 is the empty tree; otherwise the walk starts at node[first] and follows the links while the key
// does not sort before a node's, then the parent's link is rewritten with `index` and node[index] inherits the link it
// displaced. v0 is `first` on the normal path (a1 is still `first`: the bltzl delay slot is annulled), and `index` only on the unreachable negative-parent path.
GT_FUNCTION(0x08B26D0Cu, func_08B26D0C, Word, (Game &game, u32 base, s32 first, u32 index)) {
    const u32 node = base + index * 16u;
    const u32 key = word(game, node);
    if (first < 0) {
        put16(game, node + 6u, static_cast<u16>(static_cast<u32>(first)));
        return index;
    }
    u32 current = base + static_cast<u32>(first) * 16u;
    if (key < word(game, current)) {
        put16(game, node + 6u, static_cast<u16>(static_cast<u32>(first)));
        return index;
    }
    s32 parent = first;
    s32 link = s16_at(game, current + 6u);
    while (link >= 0) {
        current = base + static_cast<u32>(link) * 16u;
        if (key < word(game, current)) break;
        parent = link;
        link = s16_at(game, current + 6u);
    }
    if (parent < 0) {
        // Unreachable from a non-negative first: parent only takes values >= 0. Kept as the asm's bltzl path:
        // its delay slot (a1 = index) runs only when taken, so v0 = index here.
        put16(game, node + 6u, static_cast<u16>(static_cast<u32>(link)));
        return index;
    }
    put16(game, base + static_cast<u32>(parent) * 16u + 6u, static_cast<u16>(index));
    put16(game, node + 6u, static_cast<u16>(static_cast<u32>(link)));
    return static_cast<u32>(first);
}

// 0x08B26D94 (a0 = array of 0x10-byte entries, a1 = count): for each entry of the first `count` whose first word is set,
// 0x08B26D0C(object, previous result, index) runs and its answer becomes the next previous; v0 = the last answer, -1 when
// none ran. The loop's `bnel` compares the count with the index it just stepped.
GT_FUNCTION(0x08B26D94u, func_08B26D94, Word, (Game &game, u32 object, u32 count)) {
    Frame frame(game, 0x20u);
    u32 result = 0xFFFFFFFFu;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 entry = object;
        for (;;) {
            const u32 filled = word(game, entry);
            entry = entry + 0x10u;
            if (filled != 0u) result = func_08B26D0C(game, object, result, index);
            index = index + 1u;
            if (count == index) break;
        }
    }
    return result;
}

GT_FUNCTION(0x08B27198u, func_08B27198, Word, (Game &game, u32 self)) {
    // Resets the object to its initial state (kind 9).
    auto &memory = game.rt.memory();
    put(game, self + 4u, 9u);
    memory.store8(self + 0x57u, 1u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    memory.store16(self + 0x1Cu, 0u);
    memory.store16(self + 0x1Eu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    memory.store16(self + 0x3Cu, 0u);
    memory.store16(self + 0x3Eu, 0u);
    put(game, self + 0x40u, 0u);
    memory.store16(self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    memory.store16(self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    memory.store16(self + 0x54u, 0u);
    memory.store8(self + 0x56u, 1u);
    memory.store8(self + 0x58u, 0u);
    put(game, self + 0x5Cu, 0u);
    put(game, self + 0x60u, 0u);
    put(game, self + 0x64u, 0u);
    put(game, self + 0x68u, 0u);
    put(game, self + 0x6Cu, 0u);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x74u, 0u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x80u, 0u);
    put(game, self + 0x9Cu, 1u);
    put(game, self + 0xA0u, 0u);
    memory.store8(self + 0x84u, 0u);
    put(game, self + 0x88u, 0u);
    put(game, self + 0x8Cu, 0u);
    memory.store8(self + 0x90u, 0u);
    put(game, self + 0x94u, 0u);
    memory.store8(self + 0x98u, 0u);
    return 1u;
}

GT_FUNCTION(0x08B27250u, func_08B27250, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9660u);
    func_08B27198(game, a0);
}

GT_FUNCTION(0x08B27260u, func_08B27260, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9660u);
    return func_08B27198(game, self);
}

GT_FUNCTION(0x08B27270u, func_08B27270, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9660u);
    return 0x08CD9660u;
}

GT_FUNCTION(0x08B27280u, func_08B27280, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD9660u);
    return 0x08CD9660u;
}

GT_FUNCTION(0x08B27290u, func_08B27290, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9660u);
    func_08B64654(game, self);
}

// Fills 0x100 half-words starting at word(a0+0x14) with 0xFFFF, then sets a0+0x1E = 0x8000 and
// a0+0x1C = 0x7FFF; v0 = 0xFFFF8000, v1 = 0x7FFF.
GT_FUNCTION(0x08B272A0u, func_08B272A0, Void, (Game &game, u32 a0)) {
    for (u32 offset = 0u; offset != 0x200u; offset += 2u) {
        put16(game, word(game, a0 + 0x14u) + offset, 0xFFFFFFFFu);
    }
    put16(game, a0 + 0x1Eu, 0xFFFF8000u);
    put16(game, a0 + 0x1Cu, 0x7FFFu);
}

GT_FUNCTION(0x08B273CCu, func_08B273CC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B26CA8(game, word(game, self + 0x40u), 0x11Eu);
        func_08B26CA8(game, word(game, self + 0x48u), 0x1Eu);
    }
    func_08B26CA8(game, word(game, self + 0x50u), 0x13u);
}

GT_FUNCTION(0x08B2740Cu, func_08B2740C, Void, (Game &game, u32 a0, u32 a1)) {
    u32 kept_v1 = 0u;
    const u32 entry = word(game, a0 + 0x40u) + a1 * 16u;
    kept_v1 = word(game, entry) + 1u;
    put(game, entry, kept_v1);
}

GT_FUNCTION(0x08B27428u, func_08B27428, Void, (Game &game, u32 a0, u32 a1)) {
    u32 kept_v1 = 0u;
    const u32 entry = word(game, a0 + 0x48u) + a1 * 16u;
    kept_v1 = word(game, entry) + 1u;
    put(game, entry, kept_v1);
}

GT_FUNCTION(0x08B27444u, func_08B27444, Void, (Game &game, u32 a0, u32 a1)) {
    u32 kept_v1 = 0u;
    const u32 entry = word(game, a0 + 0x50u) + a1 * 16u;
    kept_v1 = word(game, entry) + 1u;
    put(game, entry, kept_v1);
}

GT_FUNCTION(0x08B27460u, func_08B27460, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x34u);
    put16(game, a0 + 0x3Eu, 0u);
    put(game, a0 + 0x38u, answer);
    put16(game, a0 + 0x3Cu, 0u);
}

GT_FUNCTION(0x08B27474u, func_08B27474, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0 + 0x38u);
    kept_v1 = answer + 1u;
    put8(game, answer, a1);
    put(game, a0 + 0x38u, kept_v1);
}

GT_FUNCTION(0x08B27684u, func_08B27684, Void, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = u16_at(game, a0 + 0x3Eu);
    if (answer == 0u) return;
    answer_2 = u16_at(game, a0 + 0x3Cu);
    call_address(game, answer_2 != 0u ? 0x08B275A4u : 0x08B27488u, {a0});
}

GT_FUNCTION(0x08B276B4u, func_08B276B4, Void, (Game &game, u32 a0)) {
    func_08B27684(game, a0);
}

// 0x08B27874: advance the cursor: `count` (a1) of 0 means all of the limit at +0x7C, then cap it at that limit;
// +0x78 = base (+0x74) + count, +0x80 = base, byte +0x84 = byte(+0x90).
GT_FUNCTION(0x08B27874u, func_08B27874, Void, (Game &game, u32 self, u32 requested)) {
    const u32 limit = word(game, self + 0x7Cu);
    const u32 base = word(game, self + 0x74u);
    const u32 flags = u8_at(game, self + 0x90u);
    u32 count = requested;
    if (count == 0u) count = limit;
    if (limit < count) count = limit;
    put8(game, self + 0x84u, flags);
    put(game, self + 0x78u, base + count);
    put(game, self + 0x80u, base);
}

// 0x08B279BC (a0 = a bit-stream object; v0 = 1 when the header was accepted, 0 when one of its fields was refused):
// 0x08B27874 opens the object at timestamp 0, then the object's byte +0x58, the constant 0, 0x08B2797C, the word +0x64 and
// its complement (both halves of each) and finally every byte behind +0x5C up to that word are checked through 0x08B278A0.
GT_FUNCTION(0x08B279BCu, func_08B279BC, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08B27874(game, object, 0u);
    if (func_08B278A0(game, object, u8_at(game, object + 0x58u), 1u) == 0u) {
        return 0u;
    }
    if (func_08B278A0(game, object, 0u, 2u) == 0u) {
        return 0u;
    }
    if (func_08B2797C(game, object) == 0u) {
        return 0u;
    }
    const u32 length = word(game, object + 0x64u);
    const u32 complement = ~length;
    if (func_08B278A0(game, object, length, 8u) == 0u
        || func_08B278A0(game, object, length >> 8, 8u) == 0u
        || func_08B278A0(game, object, complement, 8u) == 0u
        || func_08B278A0(game, object, complement >> 8, 8u) == 0u) {
        return 0u;
    }
    result = 1u;
    for (u32 index = 0u; index != length; ++index) {
        const u32 byte = u8_at(game, word(game, object + 0x5Cu) + index);
        if ((result = func_08B278A0(game, object, byte, 8u)) == 0u) {
            return 0u;
        }
    }
    return result;
}

// Writes the 2-byte header of the object at a0 into a1: byte 0 = 0x78, byte 1 = the row code from
// *(a0+4) (0x40 below 6, 0x80 below 9, 0xC0 from 9, 0 when 0) plus the position within the 31-slot row.
GT_FUNCTION(0x08B27E00u, func_08B27E00, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 4u);
    u32 row = 0u;
    if (value != 0u) {
        if (static_cast<s32>(value) < 6) {
            row = 0x40u;
        } else if (static_cast<s32>(value) < 9) {
            row = 0x80u;
        } else {
            row = 0xC0u;
        }
    }
    const u32 span = row + 0x7800u;
    const u32 high = static_cast<u32>((static_cast<u64>(span) * 0x08421085u) >> 32);
    const u32 quotient = (high + ((span - high) >> 1)) >> 4;
    const u32 remainder = (span - quotient * 31u) & 0xFFu;
    const u32 column = 0x1Fu - remainder;
    if (remainder != 0u) row = (column | row) & 0xFFu;
    put8(game, a1 + 1u, row);
    put8(game, a1, 0x78u);
}

// True when all eight resources of the object are present.
GT_FUNCTION(0x08B27ED8u, func_08B27ED8, Word, (Game &game, u32 self)) {
    const bool ready = word(game, self + 0x14u) != 0u && word(game, self + 0x34u) != 0u && word(game, self + 0x40u) != 0u &&
                       word(game, self + 0x48u) != 0u && word(game, self + 0x50u) != 0u && word(game, self + 0x18u) != 0u &&
                       word(game, self + 0x2Cu) != 0u && word(game, self + 0x10u) != 0u;
    return ready ? 1u : 0u;
}

GT_FUNCTION(0x08B27F44u, func_08B27F44, Void, (Game &)) {
}

// 0x08B27F4C: points four fields of self at base + fixed offsets and stores base at +0x14
// (v0 = base + 0x2ABC, v1 = base + 0x200).
GT_FUNCTION(0x08B27F4Cu, func_08B27F4C, Void, (Game &game, u32 self, u32 base)) {
    const u32 field50 = base + 0x2ABCu;
    const u32 field34 = base + 0x200u;
    const u32 field40 = base + 0x33Cu;
    const u32 field48 = base + 0x26FCu;
    put(game, self + 0x50u, field50);
    put(game, self + 0x34u, field34);
    put(game, self + 0x40u, field40);
    put(game, self + 0x48u, field48);
    put(game, self + 0x14u, base);
}

// func_08B27FA8(this) -> the vtable: constructor — base func_08B27250, vtable 0x08CD9678, +0xA4 cleared.
GT_FUNCTION(0x08B27FA8u, func_08B27FA8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B27250(game, self);
    }
    put(game, self, 0x08CD9678u);
    put(game, self + 164u, 0u);
}

GT_FUNCTION(0x08B27FDCu, func_08B27FDC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9678u);
    return func_08B27270(game, self);
}

GT_FUNCTION(0x08B27FECu, func_08B27FEC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9678u);
    return func_08B27270(game, self);
}

GT_FUNCTION(0x08B27FFCu, func_08B27FFC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9678u);
    {
        Frame frame(game, 0x10u);
        func_08B27270(game, self);
    }
    func_08B64654(game, self);
}

} // namespace gt::game
