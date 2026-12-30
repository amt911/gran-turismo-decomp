// Functions from 08B24000 on, in address order.
#include "gt/globals/08CD9.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B240C0: base constructor, vtable at +0, three sub-objects reset at +0x1C/+0x44/+0x70 and the byte at +0x9C cleared;
// v0 is the last sub-object reset's result.
GT_FUNCTION(0x08B240C0u, func_08B240C0, Word, (Game &game, Ptr<Object_08B240C0> self)) {
    GT_FRAME(0x10u);
    func_08B248FC(game, pointer_cast<Object_08B248FC>(self));
    self->f0 = methods_08CD9600;
    LightMutex_create(game, address_of(self->f1C));
    RecursiveLock_reset(game, address_of(self->f1C.f28));
    const u32 result = RecursiveLock_reset(game, self + 0x70u);
    put8(game, self + 0x9Cu, 0u);
    return result;
}

// func_08B2410C(this): func_08B248FC(this), vtable 0x08CD9600, LightMutex_create(this + 0x1C), RecursiveLock_reset(this + 0x44),
// RecursiveLock_reset(this + 0x70), byte +0x9C = 0.
GT_FUNCTION(0x08B2410Cu, func_08B2410C, Void, (Game &game, Ptr<Object_08B240C0> self)) {
    GT_FRAME(0x10u);
    (void)func_08B248FC(game, pointer_cast<Object_08B248FC>(self));
    self->f0 = methods_08CD9600;
    (void)LightMutex_create(game, address_of(self->f1C));
    (void)RecursiveLock_reset(game, address_of(self->f1C.f28));
    (void)RecursiveLock_reset(game, self + 112u);
    put8(game, self + 156u, 0u);
}

// Class_08CD9600_destroy(this): vtable 0x08CD9600, func_08B28BE0(this + 0x70), func_08B28BE0(this + 0x44),
// LightMutex_delete_mutex(this + 0x1C), then func_08B24A0C(this) (tail call).
GT_FUNCTION(0x08B241A0u, Class_08CD9600_destroy, Void, (Game &game, Ptr<Object_08B240C0> self)) {
    self->f0 = methods_08CD9600;
    {
        GT_FRAME(0x10u);
        (void)func_08B28BE0(game);
        (void)func_08B28BE0(game);
        (void)LightMutex_delete_mutex(game, self + 28u);
    }
    func_08B24A0C(game, address_of(self->f0));
}

// func_08B24238(this): +0x4, +0x8, +0xC = 0, func_08B28D94(this + 0x44), func_08B28D94(this + 0x70), byte +0x9C = 0.
GT_FUNCTION(0x08B24238u, func_08B24238, Void, (Game &game, Ptr<Object_08ACEB40_2> self)) {
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    {
        GT_FRAME(0x10u);
        (void)func_08B28D94(game, address_of(self->f44));
        (void)func_08B28D94(game, self + 112u);
    }
    put8(game, self + 156u, 0u);
}

// func_08B24278(this): byte +0x9C = 1, func_08B28C74(this + 0x44), then func_08B28C74(this + 0x70) (tail call).
GT_FUNCTION(0x08B24278u, func_08B24278, Void, (Game &game, Ptr<Object_08B24278> self)) {
    put8(game, self + 156u, 1u);
    {
        GT_FRAME(0x10u);
        (void)func_08B28C74(game, address_of(self->f44));
    }
    func_08B28C74(game, self + 112u);
}

// 0x08B242AC: calls 0x08B344E0(a0+0x1C); when a1 != 0 calls 0x08B24A8C(a0, a1); calls 0x08B3457C(a0+0x1C); when *(a0+0xC) != 0
// tail-calls 0x08B28C74(a0+0x44).
GT_FUNCTION(0x08B242ACu, func_08B242AC, Word, (Game &game, Ptr<Object_08B242AC> self, u32 a1)) {
    u32 result = 0u;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const u32 lock = self + 0x1Cu;
        gt_libc_page_heap_heap_lock(game, lock);
        if (a1 != 0u) func_08B24A8C(game, self, a1);
        const u32 next = self->fC;
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        tail = next != 0u;
    }
    if (tail) return func_08B28C74(game, address_of(self->f44));
    return result;
}

// func_08B2432C(this, buffer, length): drains a buffer source. Each round locks (gt_libc_page_heap_heap_lock(this + 0x1C)); this[0x9C] (a stop flag) set or length == 0 ends it. Otherwise
// n = func_08B24B4C(this, buffer, length) is taken: length -= n, total += n, buffer += n * this[0x14] (the byte stride); with the stop flag set after the call or n == 0 the
// func_08B28C74(this + 0x70) wake-up runs; gt_libc_page_heap_heap_unlock(this + 0x1C) unlocks and func_08B28C44(this + 0x44) signals before the next round. v0 = the total.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): everything after the first round: every compared case drains the whole length at once (remaining == 0 after func_08B24B4C, the `beqz` to the unlock) or sees the stop flag. The continuing round is read from the asm only: buffer += n * this[0x14] (mtlo / madd / mflo, the low 32 bits), the stop flag re-read after the call (set: the wake-up only when n == 0), gt_libc_page_heap_heap_unlock, func_08B28C74(this + 0x70) and func_08B28C44(this + 0x44), then the jump back.
GT_FUNCTION(0x08B2432Cu, func_08B2432C, Void, (Game &game, Ptr<Object_08B2432C> self, u32 cursor, u32 remaining)) {
    u32 total = 0u;
    const u32 lock = self + 0x1Cu;
    GT_FRAME(0x20u);
    for (;;) {
        gt_libc_page_heap_heap_lock(game, lock);
        u32 stopped = u8_at(game, self + 0x9Cu);
        u32 wake = 1u;
        if (stopped != 0u) break;
        const u32 taken = func_08B24B4C(game, self, cursor, remaining);
        remaining -= taken;
        total += taken;
        if (remaining == 0u) break;
        const u32 stride = self->f14;
        stopped = u8_at(game, self + 0x9Cu);
        cursor += taken * stride;
        if (stopped != 0u) wake = taken == 0u ? 1u : 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        if (wake != 0u) (void)func_08B28C74(game, self + 0x70u);
        func_08B28C44(game, address_of(self->f44));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_08B2450C(this) -> -1 when the byte +0x9C is set, else 0, after func_08B28C44(this + 0x44) when +0xC
// is zero (read under the mutex at +0x1C).
GT_FUNCTION(0x08B2450Cu, func_08B2450C, Word, (Game &game, Ptr<Object_08B2432C> self)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x1Cu);
    const u32 closed = u8_at(game, self + 0x9Cu);
    const bool empty = closed == 0u && self->fC == 0u;
    (void)gt_libc_page_heap_heap_unlock(game, self + 0x1Cu);
    if (empty) (void)func_08B28C44(game, address_of(self->f44));
    return closed != 0u ? 0xFFFFFFFFu : 0u;
}

// func_08B24580(this) -> -1 when the byte +0x9C is set, else 0, after func_08B28C44(this + 0x70) when
// +0x18 caught up with +0xC (read under the mutex at +0x1C).
GT_FUNCTION(0x08B24580u, func_08B24580, Word, (Game &game, Ptr<Object_08B2440C> self)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x1Cu);
    const u32 closed = u8_at(game, self + 0x9Cu);
    const bool caught_up = closed == 0u && self->f18 == self->fC;
    (void)gt_libc_page_heap_heap_unlock(game, self + 0x1Cu);
    if (caught_up) (void)func_08B28C44(game, self + 0x70u);
    return closed != 0u ? 0xFFFFFFFFu : 0u;
}

// 0x08B245FC: sets *a0 = 64-bit-low sum of a1+0x10 and a1+8*a1+0x14 (mult-add, low word), calls 0x08B24AE8 for the high word; v0 = a0.
GT_FUNCTION(0x08B245FCu, func_08B245FC, Word, (Game &game, Ptr<Object_08B245FC> dest, Ptr<Object_08B245FC_1> src)) {
    GT_FRAME(0x20u);
    const u32 lock = src + 0x1Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 sum = src->f10 + src->f8 * src->f14;
    const u32 high = func_08B24AE8(game, src);
    dest->f4 = high;
    dest->f0 = sum;
    gt_libc_page_heap_heap_unlock(game, lock);
    return dest;
}

// 0x08B24678 (a0 = dst, a1 = src): as 0x08B245FC, reading src+4 and calling 0x08B24CF0.
GT_FUNCTION(0x08B24678u, func_08B24678, Word, (Game &game, Ptr<Object_08B24678> dst, Ptr<Object_08B24678_1> src)) {
    GT_FRAME(0x20u);
    const u32 field = src + 0x1Cu;
    gt_libc_page_heap_heap_lock(game, field);
    const u32 lo = src->f10 + src->f4 * src->f14;
    const u32 r = func_08B24CF0(game, src);
    dst->f4 = r;
    dst->f0 = lo;
    gt_libc_page_heap_heap_unlock(game, field);
    return dst;
}

// func_08B2477C(this): func_08B248FC(this), vtable 0x08CD9610, LightMutex_create(this + 0x1C) (tail call).
GT_FUNCTION(0x08B2477Cu, func_08B2477C, Void, (Game &game, Ptr<Object_08B2477C> self)) {
    {
        {
            GT_FRAME(0x10u);
            (void)func_08B248FC(game, pointer_cast<Object_08B248FC>(self));
        }
        self->f0 = methods_08CD9610;
        if (0u != 0u) call_address(game, 0u, {self});
    }
    LightMutex_create(game, address_of(self->f1C));
}

GT_FUNCTION(0x08B247B0u, func_08B247B0, Word, (Game &game, Ptr<Object_08B2477C> self)) {
    {
        GT_FRAME(0x10u);
        func_08B248FC(game, pointer_cast<Object_08B248FC>(self));
        self->f0 = methods_08CD9610;
    }
    return LightMutex_create(game, address_of(self->f1C));
}

GT_FUNCTION(0x08B247E4u, func_08B247E4, Word, (Game &game, Ptr<Object_08B2477C> self, u32 first, u32 second, u32 third)) {
    {
        GT_FRAME(0x10u);
        func_08B24954(game, pointer_cast<Object_08B24954>(self), first, second, third);
        self->f0 = methods_08CD9610;
    }
    return LightMutex_create(game, address_of(self->f1C));
}

GT_FUNCTION(0x08B24818u, func_08B24818, Word, (Game &game, Ptr<Object_08B2477C> self, u32 first, u32 second, u32 third)) {
    {
        GT_FRAME(0x10u);
        func_08B24954(game, pointer_cast<Object_08B24954>(self), first, second, third);
        self->f0 = methods_08CD9610;
    }
    return LightMutex_create(game, address_of(self->f1C));
}

GT_FUNCTION(0x08B2484Cu, func_08B2484C, Word, (Game &game, Ptr<Object_08B2477C> self)) {
    self->f0 = methods_08CD9610;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x1Cu);
    }
    return func_08B24A0C(game, address_of(self->f0));
}

GT_FUNCTION(0x08B24884u, Class_08CD9610_destroy, Word, (Game &game, Ptr<Object_08B2477C> self)) {
    self->f0 = methods_08CD9610;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x1Cu);
    }
    return func_08B24A0C(game, address_of(self->f0));
}

// ---- 0x08B248BC: vtable 0x08CD9610; member 0x08B28DC4(this + 0x1C); 0x08B24A0C(this); tail 0x08B64654(this). ----
GT_FUNCTION(0x08B248BCu, Class_08CD9610_destroy_and_free, Void, (Game &game, Ptr<Object_08B2477C> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CD9610;
        LightMutex_delete_mutex(game, self + 0x1Cu);
        func_08B24A0C(game, address_of(self->f0));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B248FCu, func_08B248FC, Void, (Game &game, Ptr<Object_08B248FC> value)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    {
        const Ptr<Object_08B248FC> self = value;
        self->f0 = kVtable9620;
        self->f14 = 1u;
        self->f18 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        self->fC = 0u;
        self->f10 = 0u;
    }
}

// func_08B248FC with other constants:
GT_FUNCTION(0x08B24928u, func_08B24928, Word, (Game &game, Ptr<Object_08B24928> value)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    {
        const Ptr<Object_08B24928> self = value;
        self->f0 = kVtable9620;
        self->f14 = 1u;
        self->f18 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        self->fC = 0u;
        self->f10 = 0u;
        return kVtable9620;
    }
}

// Constructors: func_08B24954(this, a, b, c) and func_08B248FC (vtable 0x08CD9620, six fields),
// func_08B2B654 (vtable, six cleared words), func_0892F820 (vtable, two -1 words, two cleared),
// func_088F8884 (vtable, flags), func_08B2EDD4(this, x) (no vtable).
GT_FUNCTION(0x08B24954u, func_08B24954, Void, (Game &game, Ptr<Object_08B24954> self, u32 first, u32 second, u32 third)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    self->f18 = third;
    self->f0 = kVtable9620;
    self->f10 = first;
    self->f14 = second;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

// func_08B24954 with other constants:
GT_FUNCTION(0x08B2497Cu, func_08B2497C, Word, (Game &game, Ptr<Object_08B2497C> self, u32 first, u32 second, u32 third)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    self->f18 = third;
    self->f0 = kVtable9620;
    self->f10 = first;
    self->f14 = second;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return kVtable9620;
}

// Constructor from a pair of words.
GT_FUNCTION(0x08B249A4u, func_08B249A4, Word, (Game &game, Ptr<Object_08B249A4> self, Ptr<Object_08B249A4_1> source)) {
    self->f0 = methods_08CD9620;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    const u32 first = source->f0;
    self->f14 = 1u;
    self->f10 = first;
    const u32 second = source->f4;
    self->f18 = second;
    return second;
}

// func_08B249A4 with other constants:
GT_FUNCTION(0x08B249D8u, func_08B249D8, Word, (Game &game, Ptr<Object_08B249A4> self, Ptr<Object_08B249D8_1> source)) {
    self->f0 = methods_08CD9620;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    const u32 first = source->f0;
    self->f14 = 1u;
    self->f10 = first;
    const u32 second = source->f4;
    self->f18 = second;
    return second;
}

GT_FUNCTION(0x08B24A0Cu, func_08B24A0C, Word, (Game &game, Ptr<u32> object)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    *object = kVtable9620;
    return kVtable9620;
}

// func_08B24A0C with other constants:
GT_FUNCTION(0x08B24A1Cu, Class_08CD9620_destroy, Word, (Game &game, Ptr<Object_08B249A4> self)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    self->f0 = kVtable9620;
    return kVtable9620;
}

GT_FUNCTION(0x08B24A2Cu, Class_08CD9620_destroy_and_free, Void, (Game &game, Ptr<Object_08B249A4> self)) {
    self->f0 = methods_08CD9620;
    operator_delete(game, self);
}

// Resets the state fields; the field at +0x14 becomes 1.
GT_FUNCTION(0x08B24A3Cu, func_08B24A3C, DoubleWord, (Game &game, Ptr<Object_08B24A3C> self)) {
    const u64 result = pair(self->f10, 1u);
    self->f14 = 1u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f18 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    return result;
}

GT_FUNCTION(0x08B24A60u, func_08B24A60, Void, (Game &game, Ptr<Object_08B242AC> ring, u32 n)) {
    u32 position = ring->f8 + n;
    const u32 capacity = ring->f18;
    if (!(position < capacity)) position -= capacity;
    const u32 used = ring->fC - n;
    ring->f8 = position;
    ring->fC = used;
}

// A ring buffer: +4 read, +8 write, +0xC used, +0x18 capacity.
// func_08B24A8C(ring, n): advances the read position by n (wrapping) and adds n to the used count;
// func_08B24A60(ring, n): advances the write position by n and subtracts n from it.
GT_FUNCTION(0x08B24A8Cu, func_08B24A8C, Void, (Game &game, Ptr<Object_08B242AC> ring, u32 n)) {
    u32 position = ring->f4 + n;
    const u32 capacity = ring->f18;
    if (!(position < capacity)) position -= capacity;
    const u32 used = ring->fC + n;
    ring->f4 = position;
    ring->fC = used;
}

// func_08B24AB8(ring, n) -> the address of the item n past the read position (wrapping): items of +0x14
// bytes at +0x10, read position +0x8, capacity +0x18.
GT_FUNCTION(0x08B24AB8u, func_08B24AB8, Word, (Game &game, Ptr<Object_08B242AC> ring, u32 offset)) {
    const u32 capacity = ring->f18;
    u32 position = ring->f8 + offset;
    if (position >= capacity) position -= capacity;
    return ring->f10 + position * ring->f14;
}

// Takes up to a1 bytes from a ring buffer's read position and returns how many.
GT_FUNCTION(0x08B24B14u, func_08B24B14, Word, (Game &game, Ptr<Object_08B24B14> self, u32 amount)) {
    const u32 limit = self->fC;
    u32 position = self->f8;
    if (limit < amount) amount = limit;
    if (position < amount) position += self->f18;
    self->f8 = position - amount;
    return amount;
}

GT_FUNCTION(0x08B24D20u, func_08B24D20, Void, (Game &game, Ptr<Object_08B240C0> self, u32 buffer, u32 size, u32 count)) {
    self->f10 = buffer;
    self->f14 = size;
    self->f18 = count;
    for (const u32 offset : {0xCu, 0x4u, 0x8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B24D3Cu, func_08B24D3C, Word, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->f0 = methods_08CD9630;
    return methods_08CD9630;
}

GT_FUNCTION(0x08B24D4Cu, Class_08CD9630_destroy, Word, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->f0 = methods_08CD9630;
    return methods_08CD9630;
}

GT_FUNCTION(0x08B24D5Cu, Class_08CD9630_destroy_and_free, Void, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->f0 = methods_08CD9630;
    operator_delete(game, self);
}

// Initialisers: func_08B24D6C(this) (the halfword at +0x20 = 0xFFF0, three cleared words),
// func_089582F8(this) (zeroed, then the byte at +0x14 = 1).
GT_FUNCTION(0x08B24D6Cu, func_08B24D6C, Void, (Game &game, Ptr<Object_08B24D6C> self)) {
    self->f20 = 0xFFF0u;
    for (const u32 offset : {0xCu, 0x4u, 0x8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B24D84u, func_08B24D84, Void, (Game &game, Ptr<Object_08B180F4> self, u32 start, u32 length)) {
    const u32 end = start + length;
    self->fC = end;
    self->f8 = start;
}

GT_FUNCTION(0x08B24D94u, func_08B24D94, Void, (Game &)) {
}

GT_FUNCTION(0x08B24D9Cu, func_08B24D9C, Void, (Game &)) {
}

GT_FUNCTION(0x08B24DA4u, func_08B24DA4, Word, (Game &game, Ptr<Object_08B24DA4> self)) {
    self->f0 = methods_08CD9648;
    return func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
}

GT_FUNCTION(0x08B24DB4u, Class_08CD9648_destroy, Word, (Game &game, Ptr<Object_08B24DA4> self)) {
    self->f0 = methods_08CD9648;
    return func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
}

GT_FUNCTION(0x08B24DC4u, Class_08CD9648_destroy_and_free, Void, (Game &game, Ptr<Object_08B24DA4> self)) {
    self->f0 = methods_08CD9648;
    {
        GT_FRAME(0x10u);
        func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B26A80u, func_08B26A80, Void, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->f0 = methods_08CD9630;
    self->f10 = 0u;
    self->f28 = 0u;
    self->f24 = 0u;
}

// 0x08B26A9C: base 0x08B26A80(this); +0x24 = this + 0x2A; vtable at this; v0 = vtable.
GT_FUNCTION(0x08B26A9Cu, func_08B26A9C, Word, (Game &game, Ptr<Object_08B24DA4> self)) {
    GT_FRAME(0x10u);
    func_08B26A80(game, pointer_cast<Object_08B24D3C>(self));
    self->f24 = self + 0x2Au;
    self->f0 = methods_08CD9648;
    return methods_08CD9648;
}

// func_08B26AD4(this): func_08B26A80(this), +0x24 = this + 0x2A, vtable 0x08CD9648.
GT_FUNCTION(0x08B26AD4u, func_08B26AD4, Void, (Game &game, Ptr<Object_08B24DA4> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B26A80(game, pointer_cast<Object_08B24D3C>(self));
    }
    self->f24 = self + 42u;
    self->f0 = methods_08CD9648;
}

// func_08B26A80 with other constants:
GT_FUNCTION(0x08B26B0Cu, func_08B26B0C, Word, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->f0 = methods_08CD9630;
    self->f10 = 0u;
    self->f28 = 0u;
    self->f24 = 0u;
    return methods_08CD9630;
}

// func_08B26B74(this, n, x, flag): func_08B26A80(this), vtable 0x08CD9648, byte +0x28 = flag, func_08B26B28(this, x, -1), +0x1C =
// n - 1, +0x24 = this + 0x2A, +0x14 = +0x18 = n, +0x10 = 0, then func_08B25968(this) (tail call).
GT_FUNCTION(0x08B26B74u, func_08B26B74, Void, (Game &game, Ptr<Object_08B24DA4> self, u32 n, u32 x, u32 flag)) {
    {
        GT_FRAME(0x20u);
        (void)func_08B26A80(game, pointer_cast<Object_08B24D3C>(self));
        self->f0 = methods_08CD9648;
        self->f28 = flag & 255u;
        (void)func_08B26B28(game, self, x, 0xFFFFFFFFu);
    }
    self->f1C = n - 1u;
    self->f24 = self + 42u;
    self->f14 = n;
    self->f18 = n;
    self->f10 = 0u;
    func_08B25968(game, self);
}

// func_08B26BFC: the object at a0 takes the vtable, the byte flag_word, a call with a2 and -1, the counts, then a tail call.
GT_FUNCTION(0x08B26BFCu, func_08B26BFC, Word, (Game &game, Ptr<Object_08B24DA4> self, u32 count, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        func_08B26A80(game, pointer_cast<Object_08B24D3C>(self));
        self->f0 = methods_08CD9648;
        self->f28 = flag;
        func_08B26B28(game, self, source, 0xFFFFFFFFu);
        self->f1C = count - 1u;
        self->f24 = self + 0x2Au;
        self->f14 = count;
        self->f18 = count;
        self->f10 = 0u;
    }
    return func_08B25968(game, self);
}

// 0x08B26D0C(base, first, index, link) → index, or `first` on the one path where the `bltzl` skips its delay: the
// insert of node `index` (16-byte nodes, key at +0 compared unsigned, signed 16-bit link at +6) into the tree rooted at
// `first`. `first` < 0 is the empty tree; otherwise the walk starts at node[first] and follows the links while the key
// does not sort before a node's, then the parent's link is rewritten with `index` and node[index] inherits the link it
// displaced. v0 is `first` on the normal path (a1 is still `first`: the bltzl delay slot is annulled), and `index` only on the unreachable negative-parent path.
GT_FUNCTION(0x08B26D0Cu, func_08B26D0C, Word, (Game &game, Ptr<Object_08B26C84> base, s32 first, u32 index)) {
    const Ptr<Object_08B26C84> node = base + index * 16u;
    const u32 key = node->f0;
    if (first < 0) {
        node->f6 = static_cast<u16>(static_cast<u32>(first));
        return index;
    }
    Ptr<Object_08B26C84> current = base + static_cast<u32>(first) * 16u;
    if (key < current->f0) {
        node->f6 = static_cast<u16>(static_cast<u32>(first));
        return index;
    }
    s32 parent = first;
    s32 link = current->f6;
    while (link >= 0) {
        current = base + static_cast<u32>(link) * 16u;
        if (key < current->f0) break;
        parent = link;
        link = current->f6;
    }
    if (parent < 0) {
        // Unreachable from a non-negative first: parent only takes values >= 0. Kept as the asm's bltzl path:
        // its delay slot (a1 = index) runs only when taken, so v0 = index here.
        node->f6 = static_cast<u16>(static_cast<u32>(link));
        return index;
    }
    base[parent].f6 = static_cast<u16>(index);
    node->f6 = static_cast<u16>(static_cast<u32>(link));
    return static_cast<u32>(first);
}

// 0x08B26D94 (a0 = array of 0x10-byte entries, a1 = count): for each entry of the first `count` whose first word is set,
// 0x08B26D0C(object, previous result, index) runs and its answer becomes the next previous; v0 = the last answer, -1 when
// none ran. The loop's `bnel` compares the count with the index it just stepped.
GT_FUNCTION(0x08B26D94u, func_08B26D94, Word, (Game &game, Ptr<Object_08B26C84> object, u32 count)) {
    GT_FRAME(0x20u);
    u32 result = 0xFFFFFFFFu;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        Ptr<Object_08B26C84> entry = object;
        for (;;) {
            const u32 filled = entry->f0;
            entry = entry + 0x10u;
            if (filled != 0u) result = func_08B26D0C(game, object, result, index);
            index = index + 1u;
            if (count == index) break;
        }
    }
    return result;
}

GT_FUNCTION(0x08B27198u, func_08B27198, Word, (Game &game, Ptr<Object_08B27198> self)) {
    // Resets the object to its initial state (kind 9).
    auto &memory = game.rt.memory();
    self->f4 = 9u;
    memory.store8(self + 0x57u, 1u);
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    memory.store16(self + 0x1Cu, 0u);
    memory.store16(self + 0x1Eu, 0u);
    self->f20 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f30 = 0u;
    self->f34 = 0u;
    self->f38 = 0u;
    memory.store16(self + 0x3Cu, 0u);
    memory.store16(self + 0x3Eu, 0u);
    self->f40 = 0u;
    memory.store16(self + 0x44u, 0u);
    self->f48 = 0u;
    memory.store16(self + 0x4Cu, 0u);
    self->f50 = 0u;
    memory.store16(self + 0x54u, 0u);
    memory.store8(self + 0x56u, 1u);
    memory.store8(self + 0x58u, 0u);
    self->f5C = 0u;
    self->f60 = 0u;
    self->f64 = 0u;
    self->f68 = 0u;
    self->f6C = 0u;
    self->f70 = 0u;
    self->f74 = 0u;
    self->f78 = 0u;
    self->f80 = 0u;
    self->f9C = 1u;
    self->fA0 = 0u;
    memory.store8(self + 0x84u, 0u);
    self->f88 = 0u;
    self->f8C = 0u;
    memory.store8(self + 0x90u, 0u);
    self->f94 = 0u;
    memory.store8(self + 0x98u, 0u);
    return 1u;
}

GT_FUNCTION(0x08B27250u, func_08B27250, Void, (Game &game, Ptr<Object_08B27198> self)) {
    self->f0 = methods_08CD9660;
    func_08B27198(game, self);
}

GT_FUNCTION(0x08B27260u, func_08B27260, Word, (Game &game, Ptr<Object_08B27198> self)) {
    self->f0 = methods_08CD9660;
    return func_08B27198(game, self);
}

GT_FUNCTION(0x08B27270u, func_08B27270, Word, (Game &game, Ptr<Object_08B27198> self)) {
    self->f0 = methods_08CD9660;
    return methods_08CD9660;
}

GT_FUNCTION(0x08B27280u, Class_08CD9660_destroy, Word, (Game &game, Ptr<Object_08B27198> self)) {
    self->f0 = methods_08CD9660;
    return methods_08CD9660;
}

GT_FUNCTION(0x08B27290u, Class_08CD9660_destroy_and_free, Void, (Game &game, Ptr<Object_08B27198> self)) {
    self->f0 = methods_08CD9660;
    operator_delete(game, self);
}

// Fills 0x100 half-words starting at word(self+0x14) with 0xFFFF, then sets self+0x1E = 0x8000 and
// self+0x1C = 0x7FFF; v0 = 0xFFFF8000, v1 = 0x7FFF.
GT_FUNCTION(0x08B272A0u, func_08B272A0, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    for (u32 offset = 0u; offset != 0x200u; offset += 2u) {
        put16(game, self->f14 + offset, 0xFFFFFFFFu);
    }
    self->f1E = 0xFFFF8000u;
    self->f1C = 0x7FFFu;
}

GT_FUNCTION(0x08B273CCu, func_08B273CC, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    {
        GT_FRAME(0x10u);
        func_08B26CA8(game, self->f40, 0x11Eu);
        func_08B26CA8(game, self->f48, 0x1Eu);
    }
    func_08B26CA8(game, self->f50, 0x13u);
}

GT_FUNCTION(0x08B2740Cu, func_08B2740C, Void, (Game &game, Ptr<Object_08B272A0> compressor, u32 index)) {
    const Ptr<Object_08B26C84> entry = compressor->f40 + index * 16u;
    const u32 value = entry->f0 + 1u;
    entry->f0 = value;
}

GT_FUNCTION(0x08B27428u, func_08B27428, Void, (Game &game, Ptr<Object_08B272A0> compressor, u32 distance_class)) {
    const Ptr<Object_08B26C84> entry = compressor->f48 + distance_class * 16u;
    const u32 value = entry->f0 + 1u;
    entry->f0 = value;
}

GT_FUNCTION(0x08B27444u, func_08B27444, Void, (Game &game, Ptr<Object_08B272A0> self, u32 index)) {
    const Ptr<Object_08B26C84> entry = self->f50 + index * 16u;
    const u32 value = entry->f0 + 1u;
    entry->f0 = value;
}

GT_FUNCTION(0x08B27460u, func_08B27460, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    const Ptr<Object_08B27460_answer> answer = self->f34;
    self->f3E = 0u;
    self->f38 = answer;
    self->f3C = 0u;
}

GT_FUNCTION(0x08B27474u, func_08B27474, Void, (Game &game, Ptr<Object_08B272A0> self, u32 value)) {
    const Ptr<Object_08B27460_answer> answer = self->f38;
    const Ptr<Object_08B27460_answer> inner = answer + 1u;
    answer->f0 = value;
    self->f38 = inner;
}

GT_FUNCTION(0x08B27684u, func_08B27684, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    const u32 answer = self->f3E;
    if (answer == 0u) return;
    const u32 answer_2 = self->f3C;
    call_address(game, answer_2 != 0u ? 0x08B275A4u : 0x08B27488u, {self});
}

GT_FUNCTION(0x08B276B4u, func_08B276B4, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    func_08B27684(game, self);
}

// 0x08B27874: advance the cursor: `count` (a1) of 0 means all of the limit at +0x7C, then cap it at that limit;
// +0x78 = base (+0x74) + count, +0x80 = base, byte +0x84 = byte(+0x90).
GT_FUNCTION(0x08B27874u, func_08B27874, Void, (Game &game, Ptr<Object_08B272A0> self, u32 requested)) {
    const u32 limit = self->f7C;
    const Ptr<u8> base = self->f74;
    const u32 flags = self->f90;
    u32 count = requested;
    if (count == 0u) count = limit;
    if (limit < count) count = limit;
    self->f84 = flags;
    self->f78 = base + count;
    self->f80 = base;
}

// 0x08B279BC (a0 = a bit-stream object; v0 = 1 when the header was accepted, 0 when one of its fields was refused):
// 0x08B27874 opens the object at timestamp 0, then the object's byte +0x58, the constant 0, 0x08B2797C, the word +0x64 and
// its complement (both halves of each) and finally every byte behind +0x5C up to that word are checked through 0x08B278A0.
GT_FUNCTION(0x08B279BCu, func_08B279BC, Word, (Game &game, Ptr<Object_08B272A0> object)) {
    GT_FRAME(0x10u);
    func_08B27874(game, object, 0u);
    if (func_08B278A0(game, object, object->f58, 1u) == 0u) {
        return 0u;
    }
    if (func_08B278A0(game, object, 0u, 2u) == 0u) {
        return 0u;
    }
    if (func_08B2797C(game, object) == 0u) {
        return 0u;
    }
    const u32 length = object->f64;
    const u32 complement = ~length;
    if (func_08B278A0(game, object, length, 8u) == 0u
        || func_08B278A0(game, object, length >> 8, 8u) == 0u
        || func_08B278A0(game, object, complement, 8u) == 0u
        || func_08B278A0(game, object, complement >> 8, 8u) == 0u) {
        return 0u;
    }
    for (u32 index = 0u; index != length; ++index) {
        const u32 byte = object->f5C[index];
        if (func_08B278A0(game, object, byte, 8u) == 0u) {
            return 0u;
        }
    }
    return 1u;
}

// Writes the 2-byte header of the object at self into at: byte 0 = 0x78, byte 1 = the row code from
// *(self+4) (0x40 below 6, 0x80 below 9, 0xC0 from 9, 0 when 0) plus the position within the 31-slot row.
GT_FUNCTION(0x08B27E00u, func_08B27E00, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B27E00_1> at)) {
    const u32 value = self->f4;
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
    at->f1 = row;
    at->f0 = 0x78u;
}

// True when all eight resources of the object are present.
GT_FUNCTION(0x08B27ED8u, func_08B27ED8, Word, (Game &game, Ptr<Object_08B27198> self)) {
    const bool ready = self->f14 != 0u && self->f34 != 0u && self->f40 != 0u &&
                       self->f48 != 0u && self->f50 != 0u && self->f18 != 0u &&
                       self->f2C != 0u && self->f10 != 0u;
    return ready ? 1u : 0u;
}

GT_FUNCTION(0x08B27F44u, func_08B27F44, Void, (Game &)) {
}

// 0x08B27F4C: points four fields of self at base + fixed offsets and stores base at +0x14
// (v0 = base + 0x2ABC, v1 = base + 0x200).
GT_FUNCTION(0x08B27F4Cu, func_08B27F4C, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B27F4C_1> base)) {
    const Ptr<Object_08B26C84> field50 = address_of(base->f2ABC);
    const Ptr<Object_08B27460_answer> field34 = address_of(base->f200);
    const Ptr<Object_08B26C84> field40 = address_of(base->f33C);
    const Ptr<Object_08B26C84> field48 = address_of(base->f26FC);
    self->f50 = field50;
    self->f34 = field34;
    self->f40 = field40;
    self->f48 = field48;
    self->f14 = base;
}

// func_08B27FA8(this) -> the vtable: constructor — base func_08B27250, vtable 0x08CD9678, +0xA4 cleared.
GT_FUNCTION(0x08B27FA8u, func_08B27FA8, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B27250(game, pointer_cast<Object_08B27198>(self));
    }
    self->f0 = methods_08CD9678;
    self->fA4 = 0u;
}

GT_FUNCTION(0x08B27FDCu, func_08B27FDC, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    self->f0 = methods_08CD9678;
    return func_08B27270(game, pointer_cast<Object_08B27198>(self));
}

GT_FUNCTION(0x08B27FECu, Class_08CD9678_destroy, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    self->f0 = methods_08CD9678;
    return func_08B27270(game, pointer_cast<Object_08B27198>(self));
}

GT_FUNCTION(0x08B27FFCu, Class_08CD9678_destroy_and_free, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    self->f0 = methods_08CD9678;
    {
        GT_FRAME(0x10u);
        func_08B27270(game, pointer_cast<Object_08B27198>(self));
    }
    operator_delete(game, self);
}

} // namespace gt::game
