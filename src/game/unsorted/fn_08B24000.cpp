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
GT_FUNCTION(0x08B240C0u, Class_08CD9600_construct, Word, (Game &game, Ptr<Object_08B240C0> self)) {
    GT_FRAME(0x10u);
    Class_08CD9620_construct(game, pointer_cast<Object_08B248FC>(self));
    self->method_table = methods_08CD9600;
    LightMutex_create(game, address_of(self->lock));
    RecursiveLock_reset(game, address_of(self->lock.channel));
    const u32 result = RecursiveLock_reset(game, self + 0x70u);
    put8(game, self + 0x9Cu, 0u);
    return result;
}

// Class_08CD9600_construct_2(this): Class_08CD9620_construct(this), vtable 0x08CD9600, LightMutex_create(this + 0x1C), RecursiveLock_reset(this + 0x44),
// RecursiveLock_reset(this + 0x70), byte +0x9C = 0.
GT_FUNCTION(0x08B2410Cu, Class_08CD9600_construct_2, Void, (Game &game, Ptr<Object_08B240C0> self)) {
    GT_FRAME(0x10u);
    (void)Class_08CD9620_construct(game, pointer_cast<Object_08B248FC>(self));
    self->method_table = methods_08CD9600;
    (void)LightMutex_create(game, address_of(self->lock));
    (void)RecursiveLock_reset(game, address_of(self->lock.channel));
    (void)RecursiveLock_reset(game, self + 112u);
    put8(game, self + 156u, 0u);
}

// Class_08CD9600_destroy(this): vtable 0x08CD9600, func_08B28BE0(this + 0x70), func_08B28BE0(this + 0x44),
// LightMutex_delete_mutex(this + 0x1C), then func_08B24A0C(this) (tail call).
GT_FUNCTION(0x08B241A0u, Class_08CD9600_destroy, Void, (Game &game, Ptr<Object_08B240C0> self)) {
    self->method_table = methods_08CD9600;
    {
        GT_FRAME(0x10u);
        (void)func_08B28BE0(game);
        (void)func_08B28BE0(game);
        (void)LightMutex_delete_mutex(game, self + 28u);
    }
    func_08B24A0C(game, address_of(self->method_table));
}

// reset_fields_and_flags(this): +0x4, +0x8, +0xC = 0, clear_flags_locked(this + 0x44), clear_flags_locked(this + 0x70), byte +0x9C = 0.
GT_FUNCTION(0x08B24238u, reset_fields_and_flags, Void, (Game &game, Ptr<Object_08ACEB40_2> self)) {
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    {
        GT_FRAME(0x10u);
        (void)clear_flags_locked(game, address_of(self->flags));
        (void)clear_flags_locked(game, self + 112u);
    }
    put8(game, self + 156u, 0u);
}

// set_flag_and_signal_waiters(this): byte +0x9C = 1, signal_waiter_locked(this + 0x44), then signal_waiter_locked(this + 0x70) (tail call).
GT_FUNCTION(0x08B24278u, set_flag_and_signal_waiters, Void, (Game &game, Ptr<Object_08B24278> self)) {
    put8(game, self + 156u, 1u);
    {
        GT_FRAME(0x10u);
        (void)signal_waiter_locked(game, address_of(self->waiter));
    }
    signal_waiter_locked(game, self + 112u);
}

// 0x08B242AC: calls 0x08B344E0(a0+0x1C); when a1 != 0 calls 0x08B24A8C(a0, a1); calls 0x08B3457C(a0+0x1C); when *(a0+0xC) != 0
// tail-calls 0x08B28C74(a0+0x44).
GT_FUNCTION(0x08B242ACu, advance_write_and_signal, Word, (Game &game, Ptr<Object_08B242AC> self, u32 a1)) {
    u32 result = 0u;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const u32 lock = self + 0x1Cu;
        gt_libc_page_heap_heap_lock(game, lock);
        if (a1 != 0u) advance_write_position(game, self, a1);
        const u32 next = self->count;
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        tail = next != 0u;
    }
    if (tail) return signal_waiter_locked(game, address_of(self->waiter));
    return result;
}

// read_elements_blocking(this, buffer, length): drains a buffer source. Each round locks (gt_libc_page_heap_heap_lock(this + 0x1C)); this[0x9C] (a stop flag) set or length == 0 ends it. Otherwise
// n = read_elements(this, buffer, length) is taken: length -= n, total += n, buffer += n * this[0x14] (the byte stride); with the stop flag set after the call or n == 0 the
// signal_waiter_locked(this + 0x70) wake-up runs; gt_libc_page_heap_heap_unlock(this + 0x1C) unlocks and wait_for_signal_locked(this + 0x44) signals before the next round. v0 = the total.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): everything after the first round: every compared case drains the whole length at once (remaining == 0 after read_elements, the `beqz` to the unlock) or sees the stop flag. The continuing round is read from the asm only: buffer += n * this[0x14] (mtlo / madd / mflo, the low 32 bits), the stop flag re-read after the call (set: the wake-up only when n == 0), gt_libc_page_heap_heap_unlock, signal_waiter_locked(this + 0x70) and wait_for_signal_locked(this + 0x44), then the jump back.
GT_FUNCTION(0x08B2432Cu, read_elements_blocking, Void, (Game &game, Ptr<Object_08B2432C> self, u32 cursor, u32 remaining)) {
    u32 total = 0u;
    const u32 lock = self + 0x1Cu;
    GT_FRAME(0x20u);
    for (;;) {
        gt_libc_page_heap_heap_lock(game, lock);
        u32 stopped = u8_at(game, self + 0x9Cu);
        u32 wake = 1u;
        if (stopped != 0u) break;
        const u32 taken = read_elements(game, self, cursor, remaining);
        remaining -= taken;
        total += taken;
        if (remaining == 0u) break;
        const u32 stride = self->element_size;
        stopped = u8_at(game, self + 0x9Cu);
        cursor += taken * stride;
        if (stopped != 0u) wake = taken == 0u ? 1u : 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        if (wake != 0u) (void)signal_waiter_locked(game, self + 0x70u);
        wait_for_signal_locked(game, address_of(self->signal));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// wait_until_readable(this) -> -1 when the byte +0x9C is set, else 0, after wait_for_signal_locked(this + 0x44) when +0xC
// is zero (read under the mutex at +0x1C).
GT_FUNCTION(0x08B2450Cu, wait_until_readable, Word, (Game &game, Ptr<Object_08B2432C> self)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x1Cu);
    const u32 closed = u8_at(game, self + 0x9Cu);
    const bool empty = closed == 0u && self->count == 0u;
    (void)gt_libc_page_heap_heap_unlock(game, self + 0x1Cu);
    if (empty) (void)wait_for_signal_locked(game, address_of(self->signal));
    return closed != 0u ? 0xFFFFFFFFu : 0u;
}

// wait_until_writable(this) -> -1 when the byte +0x9C is set, else 0, after wait_for_signal_locked(this + 0x70) when
// +0x18 caught up with +0xC (read under the mutex at +0x1C).
GT_FUNCTION(0x08B24580u, wait_until_writable, Word, (Game &game, Ptr<Object_08B2440C> self)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x1Cu);
    const u32 closed = u8_at(game, self + 0x9Cu);
    const bool caught_up = closed == 0u && self->capacity == self->used_count;
    (void)gt_libc_page_heap_heap_unlock(game, self + 0x1Cu);
    if (caught_up) (void)wait_for_signal_locked(game, self + 0x70u);
    return closed != 0u ? 0xFFFFFFFFu : 0u;
}

// 0x08B245FC: sets *a0 = 64-bit-low sum of a1+0x10 and a1+8*a1+0x14 (mult-add, low word), calls 0x08B24AE8 for the high word; v0 = a0.
GT_FUNCTION(0x08B245FCu, get_readable_span, Word, (Game &game, Ptr<Object_08B245FC> dest, Ptr<Object_08B245FC_1> src)) {
    GT_FRAME(0x20u);
    const u32 lock = src + 0x1Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 sum = src->base + src->start * src->stride;
    const u32 high = get_clamped_range_offset(game, src);
    dest->high = high;
    dest->sum = sum;
    gt_libc_page_heap_heap_unlock(game, lock);
    return dest;
}

// 0x08B24678 (a0 = dst, a1 = src): as 0x08B245FC, reading src+4 and calling 0x08B24CF0.
GT_FUNCTION(0x08B24678u, get_writable_span, Word, (Game &game, Ptr<Object_08B24678> dst, Ptr<Object_08B24678_1> src)) {
    GT_FRAME(0x20u);
    const u32 field = src + 0x1Cu;
    gt_libc_page_heap_heap_lock(game, field);
    const u32 lo = src->base + src->offset * src->stride;
    const u32 r = get_contiguous_free_count(game, src);
    dst->r = r;
    dst->lo = lo;
    gt_libc_page_heap_heap_unlock(game, field);
    return dst;
}

// Class_08CD9610_construct(this): Class_08CD9620_construct(this), vtable 0x08CD9610, LightMutex_create(this + 0x1C) (tail call).
GT_FUNCTION(0x08B2477Cu, Class_08CD9610_construct, Void, (Game &game, Ptr<Object_08B2477C> self)) {
    {
        {
            GT_FRAME(0x10u);
            (void)Class_08CD9620_construct(game, pointer_cast<Object_08B248FC>(self));
        }
        self->method_table = methods_08CD9610;
        if (0u != 0u) call_address(game, 0u, {self});
    }
    LightMutex_create(game, address_of(self->light_mutex));
}

GT_FUNCTION(0x08B247B0u, Class_08CD9610_construct_2, Word, (Game &game, Ptr<Object_08B2477C> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9620_construct(game, pointer_cast<Object_08B248FC>(self));
        self->method_table = methods_08CD9610;
    }
    return LightMutex_create(game, address_of(self->light_mutex));
}

GT_FUNCTION(0x08B247E4u, Class_08CD9610_construct_3, Word, (Game &game, Ptr<Object_08B2477C> self, u32 first, u32 second, u32 third)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9620_construct_3(game, pointer_cast<Object_08B24954>(self), first, second, third);
        self->method_table = methods_08CD9610;
    }
    return LightMutex_create(game, address_of(self->light_mutex));
}

GT_FUNCTION(0x08B24818u, Class_08CD9610_construct_4, Word, (Game &game, Ptr<Object_08B2477C> self, u32 first, u32 second, u32 third)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9620_construct_3(game, pointer_cast<Object_08B24954>(self), first, second, third);
        self->method_table = methods_08CD9610;
    }
    return LightMutex_create(game, address_of(self->light_mutex));
}

GT_FUNCTION(0x08B2484Cu, destroy_base_for_class_08, Word, (Game &game, Ptr<Object_08B2477C> self)) {
    self->method_table = methods_08CD9610;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x1Cu);
    }
    return func_08B24A0C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B24884u, Class_08CD9610_destroy, Word, (Game &game, Ptr<Object_08B2477C> self)) {
    self->method_table = methods_08CD9610;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x1Cu);
    }
    return func_08B24A0C(game, address_of(self->method_table));
}

// ---- 0x08B248BC: vtable 0x08CD9610; member 0x08B28DC4(this + 0x1C); 0x08B24A0C(this); tail 0x08B64654(this). ----
GT_FUNCTION(0x08B248BCu, Class_08CD9610_destroy_and_free, Void, (Game &game, Ptr<Object_08B2477C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD9610;
        LightMutex_delete_mutex(game, self + 0x1Cu);
        func_08B24A0C(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B248FCu, Class_08CD9620_construct, Void, (Game &game, Ptr<Object_08B248FC> value)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    {
        const Ptr<Object_08B248FC> self = value;
        self->method_table = kVtable9620;
        self->f14 = 1u;
        self->f18 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        self->fC = 0u;
        self->f10 = 0u;
    }
}

// Class_08CD9620_construct with other constants:
GT_FUNCTION(0x08B24928u, Class_08CD9620_construct_2, Word, (Game &game, Ptr<Object_08B24928> value)) {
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

// Constructors: Class_08CD9620_construct_3(this, a, b, c) and Class_08CD9620_construct (vtable 0x08CD9620, six fields),
// Class_08CDA6F0_construct (vtable, six cleared words), Class_08CC6798_construct_2 (vtable, two -1 words, two cleared),
// Class_08CC3E60_construct (vtable, flags), init_module_from_path(this, x) (no vtable).
GT_FUNCTION(0x08B24954u, Class_08CD9620_construct_3, Void, (Game &game, Ptr<Object_08B24954> self, u32 first, u32 second, u32 third)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    self->f18 = third;
    self->method_table = kVtable9620;
    self->f10 = first;
    self->f14 = second;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

// Class_08CD9620_construct_3 with other constants:
GT_FUNCTION(0x08B2497Cu, Class_08CD9620_construct_4, Word, (Game &game, Ptr<Object_08B2497C> self, u32 first, u32 second, u32 third)) {
    constexpr u32 kVtable9620 = methods_08CD9620;
    self->f18 = third;
    self->method_table = kVtable9620;
    self->f10 = first;
    self->f14 = second;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return kVtable9620;
}

// Constructor from a pair of words.
GT_FUNCTION(0x08B249A4u, func_08B249A4, Word, (Game &game, Ptr<Object_08B249A4> self, Ptr<Object_08B249A4_1> source)) {
    self->method_table = methods_08CD9620;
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
    self->method_table = methods_08CD9620;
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
    self->method_table = kVtable9620;
    return kVtable9620;
}

GT_FUNCTION(0x08B24A2Cu, Class_08CD9620_destroy_and_free, Void, (Game &game, Ptr<Object_08B249A4> self)) {
    self->method_table = methods_08CD9620;
    operator_delete(game, self);
}

// Resets the state fields; the field at +0x14 becomes 1.
GT_FUNCTION(0x08B24A3Cu, reset_state_returning_old_f10, DoubleWord, (Game &game, Ptr<Object_08B24A3C> self)) {
    const u64 result = pair(self->f10, 1u);
    self->f14 = 1u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f18 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    return result;
}

GT_FUNCTION(0x08B24A60u, advance_read_position, Void, (Game &game, Ptr<Object_08B242AC> ring, u32 n)) {
    u32 position = ring->read_index + n;
    const u32 capacity = ring->capacity;
    if (!(position < capacity)) position -= capacity;
    const u32 used = ring->count - n;
    ring->read_index = position;
    ring->count = used;
}

// A ring buffer: +4 read, +8 write, +0xC used, +0x18 capacity.
// advance_write_position(ring, n): advances the read position by n (wrapping) and adds n to the used count;
// advance_read_position(ring, n): advances the write position by n and subtracts n from it.
GT_FUNCTION(0x08B24A8Cu, advance_write_position, Void, (Game &game, Ptr<Object_08B242AC> ring, u32 n)) {
    u32 position = ring->write_index + n;
    const u32 capacity = ring->capacity;
    if (!(position < capacity)) position -= capacity;
    const u32 used = ring->count + n;
    ring->write_index = position;
    ring->count = used;
}

// get_item_address(ring, n) -> the address of the item n past the read position (wrapping): items of +0x14
// bytes at +0x10, read position +0x8, capacity +0x18.
GT_FUNCTION(0x08B24AB8u, get_item_address, Word, (Game &game, Ptr<Object_08B242AC> ring, u32 offset)) {
    const u32 capacity = ring->capacity;
    u32 position = ring->read_index + offset;
    if (position >= capacity) position -= capacity;
    return ring->f10 + position * ring->stride;
}

// Takes up to a1 bytes from a ring buffer's read position and returns how many.
GT_FUNCTION(0x08B24B14u, rewind_read_position, Word, (Game &game, Ptr<Object_08B24B14> self, u32 amount)) {
    const u32 limit = self->fC;
    u32 position = self->f8;
    if (limit < amount) amount = limit;
    if (position < amount) position += self->f18;
    self->f8 = position - amount;
    return amount;
}

GT_FUNCTION(0x08B24D20u, set_buffer, Void, (Game &game, Ptr<Object_08B240C0> self, u32 buffer, u32 size, u32 count)) {
    self->buffer = buffer;
    self->size = size;
    self->count = count;
    for (const u32 offset : {0xCu, 0x4u, 0x8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B24D3Cu, func_08B24D3C, Word, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->method_table = methods_08CD9630;
    return methods_08CD9630;
}

GT_FUNCTION(0x08B24D4Cu, Class_08CD9630_destroy, Word, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->method_table = methods_08CD9630;
    return methods_08CD9630;
}

GT_FUNCTION(0x08B24D5Cu, Class_08CD9630_destroy_and_free, Void, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->method_table = methods_08CD9630;
    operator_delete(game, self);
}

// Initialisers: func_08B24D6C(this) (the halfword at +0x20 = 0xFFF0, three cleared words),
// reset_block(this) (zeroed, then the byte at +0x14 = 1).
GT_FUNCTION(0x08B24D6Cu, func_08B24D6C, Void, (Game &game, Ptr<Object_08B24D6C> self)) {
    self->f20 = 0xFFF0u;
    for (const u32 offset : {0xCu, 0x4u, 0x8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B24D84u, func_08B24D84, Void, (Game &game, Ptr<Object_08B180F4> self, u32 start, u32 length)) {
    const u32 end = start + length;
    self->end = end;
    self->start = start;
}

GT_FUNCTION(0x08B24D94u, func_08B24D94, Void, (Game &)) {
}

GT_FUNCTION(0x08B24D9Cu, func_08B24D9C, Void, (Game &)) {
}

GT_FUNCTION(0x08B24DA4u, func_08B24DA4, Word, (Game &game, Ptr<Object_08B24DA4> self)) {
    self->method_table = methods_08CD9648;
    return func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
}

GT_FUNCTION(0x08B24DB4u, Class_08CD9648_destroy, Word, (Game &game, Ptr<Object_08B24DA4> self)) {
    self->method_table = methods_08CD9648;
    return func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
}

GT_FUNCTION(0x08B24DC4u, Class_08CD9648_destroy_and_free, Void, (Game &game, Ptr<Object_08B24DA4> self)) {
    self->method_table = methods_08CD9648;
    {
        GT_FRAME(0x10u);
        func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B26A80u, Class_08CD9630_construct, Void, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->method_table = methods_08CD9630;
    self->f10 = 0u;
    self->f28 = 0u;
    self->f24 = 0u;
}

// 0x08B26A9C: base 0x08B26A80(this); +0x24 = this + 0x2A; vtable at this; v0 = vtable.
GT_FUNCTION(0x08B26A9Cu, Class_08CD9648_construct, Word, (Game &game, Ptr<Object_08B24DA4> self)) {
    GT_FRAME(0x10u);
    Class_08CD9630_construct(game, pointer_cast<Object_08B24D3C>(self));
    self->table = self + 0x2Au;
    self->method_table = methods_08CD9648;
    return methods_08CD9648;
}

// Class_08CD9648_construct_2(this): Class_08CD9630_construct(this), +0x24 = this + 0x2A, vtable 0x08CD9648.
GT_FUNCTION(0x08B26AD4u, Class_08CD9648_construct_2, Void, (Game &game, Ptr<Object_08B24DA4> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9630_construct(game, pointer_cast<Object_08B24D3C>(self));
    }
    self->table = self + 42u;
    self->method_table = methods_08CD9648;
}

// Class_08CD9630_construct with other constants:
GT_FUNCTION(0x08B26B0Cu, Class_08CD9630_construct_2, Word, (Game &game, Ptr<Object_08B24D3C> self)) {
    self->method_table = methods_08CD9630;
    self->f10 = 0u;
    self->f28 = 0u;
    self->f24 = 0u;
    return methods_08CD9630;
}

// Class_08CD9648_construct_3(this, n, x, flag): Class_08CD9630_construct(this), vtable 0x08CD9648, byte +0x28 = flag, init_halfword_reader(this, x, -1), +0x1C =
// n - 1, +0x24 = this + 0x2A, +0x14 = +0x18 = n, +0x10 = 0, then inflate_compressed_stream(this) (tail call).
GT_FUNCTION(0x08B26B74u, Class_08CD9648_construct_3, Void, (Game &game, Ptr<Object_08B24DA4> self, u32 n, u32 x, u32 flag)) {
    {
        GT_FRAME(0x20u);
        (void)Class_08CD9630_construct(game, pointer_cast<Object_08B24D3C>(self));
        self->method_table = methods_08CD9648;
        self->f28 = flag & 255u;
        (void)init_halfword_reader(game, self, x, 0xFFFFFFFFu);
    }
    self->output_end = n - 1u;
    self->table = self + 42u;
    self->f14 = n;
    self->output = n;
    self->window = 0u;
    inflate_compressed_stream(game, self);
}

// Class_08CD9648_construct_4: the object at a0 takes the vtable, the byte flag_word, a call with a2 and -1, the counts, then a tail call.
GT_FUNCTION(0x08B26BFCu, Class_08CD9648_construct_4, Word, (Game &game, Ptr<Object_08B24DA4> self, u32 count, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        Class_08CD9630_construct(game, pointer_cast<Object_08B24D3C>(self));
        self->method_table = methods_08CD9648;
        self->f28 = flag;
        init_halfword_reader(game, self, source, 0xFFFFFFFFu);
        self->output_end = count - 1u;
        self->table = self + 0x2Au;
        self->f14 = count;
        self->output = count;
        self->window = 0u;
    }
    return inflate_compressed_stream(game, self);
}

// 0x08B26D0C(base, first, index, link) → index, or `first` on the one path where the `bltzl` skips its delay: the
// insert of node `index` (16-byte nodes, key at +0 compared unsigned, signed 16-bit link at +6) into the tree rooted at
// `first`. `first` < 0 is the empty tree; otherwise the walk starts at node[first] and follows the links while the key
// does not sort before a node's, then the parent's link is rewritten with `index` and node[index] inherits the link it
// displaced. v0 is `first` on the normal path (a1 is still `first`: the bltzl delay slot is annulled), and `index` only on the unreachable negative-parent path.
GT_FUNCTION(0x08B26D0Cu, insert_node_sorted, Word, (Game &game, Ptr<Object_08B26C84> base, s32 first, u32 index)) {
    const Ptr<Object_08B26C84> node = base + index * 16u;
    const u32 key = node->key;
    if (first < 0) {
        node->next = static_cast<u16>(static_cast<u32>(first));
        return index;
    }
    Ptr<Object_08B26C84> current = base + static_cast<u32>(first) * 16u;
    if (key < current->key) {
        node->next = static_cast<u16>(static_cast<u32>(first));
        return index;
    }
    s32 parent = first;
    s32 link = current->next;
    while (link >= 0) {
        current = base + static_cast<u32>(link) * 16u;
        if (key < current->key) break;
        parent = link;
        link = current->next;
    }
    if (parent < 0) {
        // Unreachable from a non-negative first: parent only takes values >= 0. Kept as the asm's bltzl path:
        // its delay slot (a1 = index) runs only when taken, so v0 = index here.
        node->next = static_cast<u16>(static_cast<u32>(link));
        return index;
    }
    base[parent].next = static_cast<u16>(index);
    node->next = static_cast<u16>(static_cast<u32>(link));
    return static_cast<u32>(first);
}

// 0x08B26D94 (a0 = array of 0x10-byte entries, a1 = count): for each entry of the first `count` whose first word is set,
// 0x08B26D0C(object, previous result, index) runs and its answer becomes the next previous; v0 = the last answer, -1 when
// none ran. The loop's `bnel` compares the count with the index it just stepped.
GT_FUNCTION(0x08B26D94u, build_sorted_node_list, Word, (Game &game, Ptr<Object_08B26C84> object, u32 count)) {
    GT_FRAME(0x20u);
    u32 result = 0xFFFFFFFFu;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        Ptr<Object_08B26C84> entry = object;
        for (;;) {
            const u32 filled = entry->key;
            entry = entry + 0x10u;
            if (filled != 0u) result = insert_node_sorted(game, object, result, index);
            index = index + 1u;
            if (count == index) break;
        }
    }
    return result;
}

GT_FUNCTION(0x08B27198u, reset_object_to_initial_state_kind_9, Word, (Game &game, Ptr<Object_08B27198> self)) {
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
    self->method_table = methods_08CD9660;
    reset_object_to_initial_state_kind_9(game, self);
}

GT_FUNCTION(0x08B27260u, func_08B27260, Word, (Game &game, Ptr<Object_08B27198> self)) {
    self->method_table = methods_08CD9660;
    return reset_object_to_initial_state_kind_9(game, self);
}

GT_FUNCTION(0x08B27270u, func_08B27270, Word, (Game &game, Ptr<Object_08B27198> self)) {
    self->method_table = methods_08CD9660;
    return methods_08CD9660;
}

GT_FUNCTION(0x08B27280u, Class_08CD9660_destroy, Word, (Game &game, Ptr<Object_08B27198> self)) {
    self->method_table = methods_08CD9660;
    return methods_08CD9660;
}

GT_FUNCTION(0x08B27290u, Class_08CD9660_destroy_and_free, Void, (Game &game, Ptr<Object_08B27198> self)) {
    self->method_table = methods_08CD9660;
    operator_delete(game, self);
}

// Fills 0x100 half-words starting at word(self+0x14) with 0xFFFF, then sets self+0x1E = 0x8000 and
// self+0x1C = 0x7FFF; v0 = 0xFFFF8000, v1 = 0x7FFF.
GT_FUNCTION(0x08B272A0u, reset_match_table, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    for (u32 offset = 0u; offset != 0x200u; offset += 2u) {
        put16(game, self->match_table + offset, 0xFFFFFFFFu);
    }
    self->free_count = 0xFFFF8000u;
    self->window_position = 0x7FFFu;
}

GT_FUNCTION(0x08B273CCu, init_all_tree_nodes, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    {
        GT_FRAME(0x10u);
        init_tree_nodes(game, self->literal_tree, 0x11Eu);
        init_tree_nodes(game, self->distance_tree, 0x1Eu);
    }
    init_tree_nodes(game, self->code_length_tree, 0x13u);
}

GT_FUNCTION(0x08B2740Cu, count_literal_symbol, Void, (Game &game, Ptr<Object_08B272A0> compressor, u32 index)) {
    const Ptr<Object_08B26C84> entry = compressor->literal_tree + index * 16u;
    const u32 value = entry->key + 1u;
    entry->key = value;
}

GT_FUNCTION(0x08B27428u, count_distance_code, Void, (Game &game, Ptr<Object_08B272A0> compressor, u32 distance_class)) {
    const Ptr<Object_08B26C84> entry = compressor->distance_tree + distance_class * 16u;
    const u32 value = entry->key + 1u;
    entry->key = value;
}

GT_FUNCTION(0x08B27444u, count_code_length_symbol, Void, (Game &game, Ptr<Object_08B272A0> self, u32 index)) {
    const Ptr<Object_08B26C84> entry = self->code_length_tree + index * 16u;
    const u32 value = entry->key + 1u;
    entry->key = value;
}

GT_FUNCTION(0x08B27460u, func_08B27460, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    const Ptr<Object_08B27460_answer> answer = self->dynamic_cursor;
    self->pending_count = 0u;
    self->dynamic_end = answer;
    self->pending_length = 0u;
}

GT_FUNCTION(0x08B27474u, func_08B27474, Void, (Game &game, Ptr<Object_08B272A0> self, u32 value)) {
    const Ptr<Object_08B27460_answer> answer = self->dynamic_end;
    const Ptr<Object_08B27460_answer> inner = answer + 1u;
    answer->opcode = value;
    self->dynamic_end = inner;
}

GT_FUNCTION(0x08B27684u, flush_pending_run, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    const u32 answer = self->pending_count;
    if (answer == 0u) return;
    const u32 answer_2 = self->pending_length;
    call_address(game, answer_2 != 0u ? 0x08B275A4u : 0x08B27488u, {self});
}

GT_FUNCTION(0x08B276B4u, func_08B276B4, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    flush_pending_run(game, self);
}

// 0x08B27874: advance the cursor: `count` (a1) of 0 means all of the limit at +0x7C, then cap it at that limit;
// +0x78 = base (+0x74) + count, +0x80 = base, byte +0x84 = byte(+0x90).
GT_FUNCTION(0x08B27874u, set_output_window, Void, (Game &game, Ptr<Object_08B272A0> self, u32 requested)) {
    const u32 limit = self->output_limit;
    const Ptr<u8> base = self->output_base;
    const u32 flags = self->bit_flags;
    u32 count = requested;
    if (count == 0u) count = limit;
    if (limit < count) count = limit;
    self->bit_position = flags;
    self->output_end = base + count;
    self->output_cursor = base;
}

// 0x08B279BC (a0 = a bit-stream object; v0 = 1 when the header was accepted, 0 when one of its fields was refused):
// 0x08B27874 opens the object at timestamp 0, then the object's byte +0x58, the constant 0, 0x08B2797C, the word +0x64 and
// its complement (both halves of each) and finally every byte behind +0x5C up to that word are checked through 0x08B278A0.
GT_FUNCTION(0x08B279BCu, write_stored_block, Word, (Game &game, Ptr<Object_08B272A0> object)) {
    GT_FRAME(0x10u);
    set_output_window(game, object, 0u);
    if (write_bits_2(game, object, object->final_block_flag, 1u) == 0u) {
        return 0u;
    }
    if (write_bits_2(game, object, 0u, 2u) == 0u) {
        return 0u;
    }
    if (pad_to_byte_boundary(game, object) == 0u) {
        return 0u;
    }
    const u32 length = object->input_remaining;
    const u32 complement = ~length;
    if (write_bits_2(game, object, length, 8u) == 0u
        || write_bits_2(game, object, length >> 8, 8u) == 0u
        || write_bits_2(game, object, complement, 8u) == 0u
        || write_bits_2(game, object, complement >> 8, 8u) == 0u) {
        return 0u;
    }
    for (u32 index = 0u; index != length; ++index) {
        const u32 byte = object->input_cursor[index];
        if (write_bits_2(game, object, byte, 8u) == 0u) {
            return 0u;
        }
    }
    return 1u;
}

// Writes the 2-byte header of the object at self into at: byte 0 = 0x78, byte 1 = the row code from
// *(self+4) (0x40 below 6, 0x80 below 9, 0xC0 from 9, 0 when 0) plus the position within the 31-slot row.
GT_FUNCTION(0x08B27E00u, write_zlib_header, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B27E00_1> at)) {
    const u32 value = self->compression_mode;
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
    at->row = row;
    at->f0 = 0x78u;
}

// True when all eight resources of the object are present.
GT_FUNCTION(0x08B27ED8u, Class_08CD9660_has_all_resources, Word, (Game &game, Ptr<Object_08B27198> self)) {
    const bool ready = self->f14 != 0u && self->f34 != 0u && self->f40 != 0u &&
                       self->f48 != 0u && self->f50 != 0u && self->f18 != 0u &&
                       self->f2C != 0u && self->f10 != 0u;
    return ready ? 1u : 0u;
}

GT_FUNCTION(0x08B27F44u, func_08B27F44, Void, (Game &)) {
}

// 0x08B27F4C: points four fields of self at base + fixed offsets and stores base at +0x14
// (v0 = base + 0x2ABC, v1 = base + 0x200).
GT_FUNCTION(0x08B27F4Cu, set_work_buffers, Void, (Game &game, Ptr<Object_08B272A0> self, Ptr<Object_08B27F4C_1> base)) {
    const Ptr<Object_08B26C84> field50 = address_of(base->f2ABC);
    const Ptr<Object_08B27460_answer> field34 = address_of(base->f200);
    const Ptr<Object_08B26C84> field40 = address_of(base->f33C);
    const Ptr<Object_08B26C84> field48 = address_of(base->f26FC);
    self->code_length_tree = field50;
    self->dynamic_cursor = field34;
    self->literal_tree = field40;
    self->distance_tree = field48;
    self->match_table = base;
}

// Class_08CD9678_construct_2(this) -> the vtable: constructor — base func_08B27250, vtable 0x08CD9678, +0xA4 cleared.
GT_FUNCTION(0x08B27FA8u, Class_08CD9678_construct_2, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B27250(game, pointer_cast<Object_08B27198>(self));
    }
    self->method_table = methods_08CD9678;
    self->work_block = 0u;
}

GT_FUNCTION(0x08B27FDCu, func_08B27FDC, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    self->method_table = methods_08CD9678;
    return func_08B27270(game, pointer_cast<Object_08B27198>(self));
}

GT_FUNCTION(0x08B27FECu, Class_08CD9678_destroy, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    self->method_table = methods_08CD9678;
    return func_08B27270(game, pointer_cast<Object_08B27198>(self));
}

GT_FUNCTION(0x08B27FFCu, Class_08CD9678_destroy_and_free, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    self->method_table = methods_08CD9678;
    {
        GT_FRAME(0x10u);
        func_08B27270(game, pointer_cast<Object_08B27198>(self));
    }
    operator_delete(game, self);
}

} // namespace gt::game
