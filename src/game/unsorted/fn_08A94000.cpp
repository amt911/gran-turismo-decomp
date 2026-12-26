// Functions from 08A94000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08A94074 (72 B): vtable, two sub-objects, zero +0x24, then tail-calls 0x08A93DD4(a0).
GT_FUNCTION(0x08A94074u, func_08A94074, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A719F0(game, self);
    put(game, self, 0x08CD3B28u);
    func_08A76AA0(game, self + 0x1Cu);
    func_08A94CE8(game, self + 0x20u);
    put(game, self + 0x24u, 0u);
    frame.close();
    return func_08A93DD4(game, self);
}

// A new 0x28-byte object (func_08A5BC20(0x28, 4), constructed by func_08A93D24(it, a1)) handed to
// func_08A71E10(self, &it).
GT_FUNCTION(0x08A9411Cu, func_08A9411C, Void, (Game &game, u32 self, u32 argument)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x28u, 4u);
    func_08A93D24(game, object, argument);
    put(game, frame.at(0u), object);
    func_08A71E10(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A9417Cu, func_08A9417C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x28u, 4u);
    func_08A9402C(game, block);
    put(game, frame.at(0u), block);
    const u32 result = func_08A71E10(game, self, frame.at(0u));
    return result;
}

GT_FUNCTION(0x08A941CCu, func_08A941CC, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x28u, 0x4u);
    func_08A9402C(game, object);
    put(game, frame.at(0u), object);
    func_08A71E10(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A9421Cu, func_08A9421C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A941CC(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// func_08A942E4(this): vtable 0x08CD3B28, func_08A93704(this), the holders +0x20 and +0x1C released (func_08A5B9EC),
// func_08A72308(this), then func_08A5BC54(this, 40, 4) (tail call).
GT_FUNCTION(0x08A942E4u, func_08A942E4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3B28u);
    {
        Frame frame(game, 0x10u);
        (void)func_08A93704(game, self);
        (void)gt_core_holder_destroy(game, self + 32u);
        (void)gt_core_holder_destroy(game, self + 28u);
        (void)func_08A72308(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A94454u, func_08A94454, Word, (Game &game)) {
    return word(game, 0x08CFF664u);
}

GT_FUNCTION(0x08A94460u, func_08A94460, Word, (Game &game)) {
    return func_08A94454(game);
}

GT_FUNCTION(0x08A94468u, func_08A94468, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF664u, answer);
    return result;
}

GT_FUNCTION(0x08A9448Cu, func_08A9448C, Word, (Game &game)) {
    put(game, 0x08CFF664u, 0u);
    return ((0x08CFF664u + 0x8000u) & 0xFFFF0000u);
}

// func_08A94498(this = a0, first = a1, count = a2, pointer = a3): 0x08A76ACC, vtable 0x08CBE0E0, +0x14 = 0,
// +0x18 = +0x1C = count, +0x20 = pointer; nothing more when count is 0 (v0 = the vtable). Otherwise
// 0x08B35840(pointer, count) copies into +0x14 and the object tail-calls 0x08B79A88(buffer, first, count) when
// first is set, else 0x08B36018(buffer, 0, count).
GT_FUNCTION(0x08A94498u, func_08A94498, Word, (Game &game, u32 self, u32 first, u32 count, u32 pointer)) {
    u32 buffer = 0u;
    {
        Frame frame(game, 0x20u);
        func_08A76ACC(game, self);
        put(game, self, 0x08CBE0E0u);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x18u, count);
        put(game, self + 0x1Cu, count);
        put(game, self + 0x20u, pointer);
        if (count == 0u) {
            return 0x08CBE0E0u;
        }
        buffer = static_cast<u32>(gt_libc_memalign(game, pointer, count));
        put(game, self + 0x14u, buffer);
    }
    if (first != 0u) {
        return gt_libc_memcpy(game, buffer, first, count);
    }
    return gt_libc_memset(game, buffer, 0u, count);
}

// func_08A948A8(this, n): func_08A947F0(this, n), then +0x1C = n.
GT_FUNCTION(0x08A948A8u, func_08A948A8, Word, (Game &game, u32 self, u32 n)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        (void)(result = func_08A947F0(game, self, n));
    }
    put(game, self + 28u, n);
    return result;
}

// func_08A445F4 with other constants:
GT_FUNCTION(0x08A94928u, func_08A94928, Word, (Game &game, u32 self, u32 index)) {
    u32 address = 0u;
    if (index < word(game, self + 0x1Cu)) address = word(game, self + 0x14u) + index;
    return address;
}

// func_08A94948(buffer, offset, const void *data, length): grows the buffer (+0x14 storage via func_08B35840
// of +0x20, +0x18 capacity, +0x1C used; the old contents copied and freed) to offset + length, then copies
// data in.
GT_FUNCTION(0x08A94948u, func_08A94948, Void, (Game &game, u32 buffer, u32 offset, u32 data, u32 length)) {
    const u32 needed = offset + length;
    {
        Frame frame(game, 0x20u);
        if (word(game, buffer + 24u) < needed) {
            put(game, buffer + 24u, needed);
            if (needed != 0u) {
                const u32 old = word(game, buffer + 20u);
                const u32 storage = static_cast<u32>(gt_libc_memalign(game, word(game, buffer + 32u), needed));
                put(game, buffer + 20u, storage);
                if (old != 0u) {
                    u32 size = word(game, buffer + 24u);
                    if (const u32 used = word(game, buffer + 28u); !(size < used)) size = used;
                    (void)gt_libc_memcpy(game, storage, old, size);
                    (void)gt_libc_free(game, old);
                }
                put(game, buffer + 28u, word(game, buffer + 24u));
            }
        }
        if (data == 0u || length == 0u) return;
    }
    gt_libc_memcpy(game, word(game, buffer + 20u) + offset, data, length);
}

// func_08A94A28(buffer, data, length): appends `length` bytes, doubling the capacity (from 1) until
// they fit. Buffer: +0x14 bytes, +0x18 capacity, +0x1C size.
GT_FUNCTION(0x08A94A28u, func_08A94A28, Void, (Game &game, u32 buffer, u32 data, u32 length)) {
    Frame frame(game, 0x10u);
    const u32 needed = word(game, buffer + 0x1Cu) + length;
    u32 capacity = word(game, buffer + 0x18u);
    if (capacity < needed) {
        if (capacity == 0u) capacity = 1u;
        while (capacity < needed) capacity <<= 1;
        (void)func_08A947F0(game, buffer, capacity);
    }
    (void)gt_libc_memcpy(game, word(game, buffer + 0x14u) + word(game, buffer + 0x1Cu), data, length);
    put(game, buffer + 0x1Cu, length + word(game, buffer + 0x1Cu));
}

GT_FUNCTION(0x08A94AC8u, func_08A94AC8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF650u, 0x08CB2124u, 0x24u, 0x08A94468u, 0x08A95A1Cu, 0x08A9448Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A94B24u, func_08A94B24, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A94460(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

// 0x08A94B90 (a0 = a container, a1 = a byte offset, a2 = pointer to an object): stores the object's virtual getter's
// byte result at *(container + 0x14 + a1); a null object asserts with 0x08CB211C.
GT_FUNCTION(0x08A94B90u, func_08A94B90, Word, (Game &game, u32 container, u32 a1, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 target = word(game, container + 0x14u) + a1;
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    put8(game, target, result);
    return result;
}

GT_FUNCTION(0x08A94CBCu, func_08A94CBC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A94CC4u, func_08A94CC4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A94CCCu, func_08A94CCC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A94CD4u, func_08A94CD4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A94CDCu, func_08A94CDC, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A94CE8u, func_08A94CE8, Void, (Game &game, u32 a0)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u; func_08A76AB4(game, a0, kLookupTable); }

GT_FUNCTION(0x08A94CF4u, func_08A94CF4, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A94460(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A94DA0u, func_08A94DA0, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A94CF4(game, out, source);
}

// 0x08A94FAC: jal 0x08A76AB4(a0, 0x08CF6ED8); then tail 0x08A94CF4(a0, a1).
GT_FUNCTION(0x08A94FACu, func_08A94FAC, Word, (Game &game, u32 a0, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, a0, 0x08CF6ED8u);
    }
    return func_08A94CF4(game, a0, a1);
}

GT_FUNCTION(0x08A95050u, func_08A95050, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 block = func_08A5BC20(game, 0x24u, 4u);
    func_08A94564(game, block, a1, a2, a3);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A951B8u, func_08A951B8, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 36u, 4u);
    (void)func_08A94564(game, object, 0u, x, 16u);
    put(game, frame.at(0u), object);
    (void)func_08A76AB4(game, self, frame.at(0u));
}

// at vtable+0xD8 / +0xDC / +0xE0, then assigns the temporary to a1 and releases it.
GT_FUNCTION(0x08A95220u, func_08A95220, Word, (Game &game, u32 self, u32 destination, u32, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 own = call_pointer(game, word(game, word(game, self) + 0xD8u), {self}).v0;
    const u32 object = word(game, other);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 object_size = call_pointer(game, word(game, word(game, object) + 0xD8u), {object}).v0;
    // The delay slot of `jal 0x08A951B8` copies v0 (object_size) into s5 before the call; the helper's result is
    // never read, so the value passed on below is object_size.
    func_08A951B8(game, frame.at(0u), own + object_size);
    const u32 temporary = word(game, frame.at(0u));
    if (temporary == 0u) gt_core_null_object_check(game);
    const u32 holder = word(game, temporary);
    const u32 vtable = word(game, self);
    const u32 swap = word(game, holder + 0xE0u);
    const u32 value = call_pointer(game, word(game, vtable + 0xDCu), {self, 0u}).v0;
    call_pointer(game, swap, {temporary, 0u, value, own});
    const u32 again = word(game, frame.at(0u));
    if (again == 0u) gt_core_null_object_check(game);
    const u32 source = word(game, word(game, again) + 0xE0u);
    const u32 target = word(game, other);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 value2 = call_pointer(game, word(game, word(game, target) + 0xDCu), {target, 0u, value, own}).v0;
    call_pointer(game, source, {again, own, value2, object_size});
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    const u32 released = gt_core_holder_destroy(game, frame.at(0u));
    return released;
}

// func_08A954B8(this, out, a2, args): a = the virtual slot 0xD8 of this[0] called with (this); o = args[0] (null: func_08A5BB7C(D_08CB211C) first); b = the virtual slot 0xD8 of o[0] with (o). a != b: func_08A97A6C(sp, 1), the holder sp copied to `out` with func_08A5BAD8(out, sp[0]) unless it is `out`, func_08A5B9EC(sp).
// a == b: x = the slot 0xDC of this[0] with (this, 0); o again (args[0], null: func_08A5BB7C(D_08CB211C) first) with its slot 0xDC as (o, 0) gives y; z = the slot 0xD8 of this[0] with (this); r = func_08B36170(x, y, z); func_08A97A6C(sp + 4, r != 0); the holder sp + 4 is copied to `out` with func_08A5BAD8(out, sp[4]) unless it is `out`; func_08A5B9EC(sp + 4).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null checks of args[0] (0x08A954F4, 0x08A95538; D_08CB211C) and the unequal answers (0x08A95518 bne taken: func_08A97A6C(sp, 1) and the copy of sp) never occurred, `out` equal to sp + 4 (0x08A95594) never either, and func_08B36170 always returned non-zero (a1 = 1).
GT_FUNCTION(0x08A954B8u, func_08A954B8, Word, (Game &game, u32 self, u32 out, u32 a2, u32 args)) {
    Frame frame(game, 0x30u);
    const u32 p0 = frame.at(0u), p4 = frame.at(4u);
    u32 vtable = word(game, self);
    u32 slot = word(game, vtable + 0xD8u);
    const u32 first = call_pointer(game, slot, {self, out, a2}).v0;
    u32 object = word(game, args);
    if (object == 0u) (void)gt_core_null_object_check(game);
    vtable = word(game, object);
    slot = word(game, vtable + 0xD8u);
      // the delay slot of the jalr
    const u32 second = call_pointer(game, slot, {object}).v0;
      // the delay slot of the bne
    if (first != second) {
        adhoc_new_bool_object(game, p0, 1u);
          // the delay slot of the beq
        if (out != p0) (void)gt_core_holder_reset(game, out, word(game, p0));
        return gt_core_holder_destroy(game, p0);
    }
    vtable = word(game, self);
    slot = word(game, vtable + 0xDCu);
      // the delay slot of the jalr
    const u32 x = call_pointer(game, slot, {self, 0u}).v0;
    object = word(game, args);
    if (object == 0u) (void)gt_core_null_object_check(game);
    vtable = word(game, object);
    slot = word(game, vtable + 0xDCu);
    const u32 y = call_pointer(game, slot, {object, 0u}).v0;
    vtable = word(game, self);
    slot = word(game, vtable + 0xD8u);
      // the delay slot of the jalr
    const u32 z = call_pointer(game, slot, {self}).v0;
    const u32 order = gt_libc_memcmp(game, x, y, z);
      // the delay slot of the jal
    adhoc_new_bool_object(game, p4, order != 0u ? 1u : 0u);
      // the delay slot of the beq
    if (out != p4) (void)gt_core_holder_reset(game, out, word(game, p4));
    return gt_core_holder_destroy(game, p4);
}

GT_FUNCTION(0x08A955F8u, func_08A955F8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 out = a0;
        u32 slot = frame.at(0x0u);
        func_08A951B8(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// ---- 0x08A9563C: vtable 0x08CBE0E0; when this->+0x14 exists, 0x08B35254(it); tail 0x08A780B0(this). ----
GT_FUNCTION(0x08A9563Cu, func_08A9563C, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 0x14u);
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBE0E0u);
        if (inner != 0u) gt_libc_free(game, inner);
    }
    return func_08A780B0(game, self);
}

// func_08A956C4(this): deleting destructor — vtable 0x08CBE0E0, the block +0x14 freed (func_08B35254), base
// func_08A780B0, 36 bytes.
GT_FUNCTION(0x08A956C4u, func_08A956C4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE0E0u);
    {
        Frame frame(game, 0x10u);
        if (const u32 block = word(game, self + 20u); block != 0u) (void)gt_libc_free(game, block);
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A95A28u, func_08A95A28, Word, (Game &game)) {
    return word(game, 0x08CFF680u);
}

GT_FUNCTION(0x08A95A34u, func_08A95A34, Word, (Game &game)) {
    return func_08A95A28(game);
}

GT_FUNCTION(0x08A95A3Cu, func_08A95A3C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF680u, answer);
    return result;
}

GT_FUNCTION(0x08A95A60u, func_08A95A60, Word, (Game &game)) {
    put(game, 0x08CFF680u, 0u);
    return ((0x08CFF680u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A95AACu, func_08A95AAC, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
        const u32 self = a0;
        func_08A76ACC(game, self);
        if (1u == 2u) put16(game, self + 0x14u, static_cast<u16>(value));
        else put8(game, self + 0x14u, static_cast<u8>(value));
        put(game, self, 0x08CD21A8u);
    }
}

// ---- 0x08A95B74: as 0x08A5F4C0 with the unsigned byte at +0x14. ----
GT_FUNCTION(0x08A95B74u, func_08A95B74, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    if (self != other) {
        func_08A781D4(game, self, other);
        put8(game, self + 0x14u, u8_at(game, other + 0x14u));
    }
    return self;
}

GT_FUNCTION(0x08A95BB8u, func_08A95BB8, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 20u, value);
}

GT_FUNCTION(0x08A95BC0u, func_08A95BC0, Void, (Game &)) {
}

// Whether the byte at +0x14 is set.
GT_FUNCTION(0x08A95BD0u, func_08A95BD0, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x14u) != 0u ? 1u : 0u;
}

// Signed field as a 64-bit result.
GT_FUNCTION(0x08A95BF4u, func_08A95BF4, DoubleWord, (Game &game, u32 a0)) {
    const s32 value = s8_at(game, a0 + 0x14u);
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 31));
}

GT_FUNCTION(0x08A95C04u, func_08A95C04, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A95C0Cu, func_08A95C0C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A95C14u, func_08A95C14, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

// Byte field, zero-extended to 64 bits.
GT_FUNCTION(0x08A95C1Cu, func_08A95C1C, DoubleWord, (Game &game, u32 a0)) {
    const u32 value = u8_at(game, a0 + 0x14u);
    return pair(value, 0u);
}

// Integer field converted to float.
GT_FUNCTION(0x08A95C2Cu, func_08A95C2C, Float, (Game &game, u32 a0)) {
    const s32 value = s8_at(game, a0 + 0x14u);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A95C3Cu, func_08A95C3C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return static_cast<u32>(func_08B71CE0(game, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, a0 + 0x14u))))));
}

GT_FUNCTION(0x08A95C58u, func_08A95C58, Word, (Game &game, u32 self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, word(game, word(game, self) + 0xD8u), {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A95D64u, func_08A95D64, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF66Cu, 0x08CB21F0u, 0x18u, 0x08A95A3Cu, 0x08A97060u, 0x08A95A60u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A95DC0u, func_08A95DC0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A95DC8u, func_08A95DC8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A95DD0u, func_08A95DD0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A95DD8u, func_08A95DD8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A95DE0u, func_08A95DE0, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A95A34(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A95E4Cu, func_08A95E4C, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A95A34(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA2664(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A95EFCu, func_08A95EFC, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A95E4C(game, out, source);
}

GT_FUNCTION(0x08A95F3Cu, func_08A95F3C, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08A95E4C(game, self, argument_value);
}

// func_08A9600C(this, holder): the byte +0x14 = the virtual +0x34 of the object *holder (func_08A5BB7C(message) when
// null).
GT_FUNCTION(0x08A9600Cu, func_08A9600C, Void, (Game &game, u32 self, u32 a1)) {
    const u32 object = word(game, a1);
    Frame frame(game, 0x10u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, word(game, word(game, object) + 52u), {object}).v0;
    put8(game, self + 20u, result);
}

GT_FUNCTION(0x08A960C0u, func_08A960C0, Void, (Game &game, u32 self, u32 a1)) {
    const u32 x = true ? static_cast<u32>(static_cast<s32>(static_cast<s8>(a1))) : a1;
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A95AAC(game, object, x);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A96120u, func_08A96120, Word, (Game &game, u32 self, u32, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x34u), {object}).v0;
    func_08A960C0(game, frame.at(0u), value);
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

// func_08A96194(out, const source *s) -> out, given (func_08A76ABC) the value func_08A960C0 makes of the
// signed byte +0x14.
GT_FUNCTION(0x08A96194u, func_08A96194, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x20u);
    (void)func_08A960C0(game, frame.at(0u), static_cast<u32>(s8_at(game, source + 20u)));
    (void)func_08A76ABC(game, out, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

// 0x08A961D8: the same allocation shape, with 0x08A95AAC as the constructor.
GT_FUNCTION(0x08A961D8u, func_08A961D8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 allocated = func_08A5BC20(game, 0x18u, 4u);
    func_08A95AAC(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A9622Cu, func_08A9622C, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    func_08A95AAC(game, node, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08A96280u, func_08A96280, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A9622C(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A962C0u, func_08A962C0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD21A8u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A962D0u, func_08A962D0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD21A8u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A962E0u, func_08A962E0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD21A8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08A969C8(this, holder *out): out = a bool value (func_08A97A6C): whether the byte +0x14 is
// zero (sltiu 1 of the sign-extended byte).
GT_FUNCTION(0x08A969C8u, func_08A969C8, Void, (Game &game, u32 self, u32 out)) {
    const auto value = s8_at(game, self + 20u);
    Frame frame(game, 0x20u);
    (void)adhoc_new_bool_object(game, frame.at(0u), value == 0 ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A96AA0u, func_08A96AA0, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u16_at(game, self + 0x14u) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (true) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) put16(game, self + 0x14u, value);
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, slot, value);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A96AF8u, func_08A96AF8, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u16_at(game, self + 0x14u) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (true) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) put16(game, self + 0x14u, value);
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, slot, value);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A96BA4u, func_08A96BA4, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 1u == 4u ? word(game, self + 0x14u)
                  : 1u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (1u == 4u) put(game, self + 0x14u, stepped);
    else if (1u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, slot, false ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A9706Cu, func_08A9706C, Word, (Game &game, u32 result, u32 source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    Frame frame(game, 0x20u);
    const u32 stream = frame.at(4u);
    func_08AAB5DC(game, stream);
    func_08AAB760(game, stream, static_cast<u32>(s8_at(game, source + 0x14u)));
    const u32 text = func_08AAB540(game, stream);
    func_08B88F44(game, result, text);
    const u32 data = word(game, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    return result;
}

// holder_virtual56 users: func_08A971B4 (three arguments, message 0x08CB2268), func_08A9728C (two,
// 0x08CB2284).
GT_FUNCTION(0x08A971B4u, func_08A971B4, Void, (Game &game, u32 self, u32 holder, u32 x, u32 y, u32 z)) {
    Frame frame(game, 0x30u);
    (void)func_08A76AA0(game, frame.at(0u));
    const u32 build = word(game, word(game, self) + 0x38u);
    if (true) (void)call_address(game, build, {self, frame.at(0u), x, y, z});
    else (void)call_address(game, build, {self, frame.at(0u), x, y});
    const u32 target = word(game, holder);
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, target, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A97258u, func_08A97258, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86D08(game, a0, a1);
}

GT_FUNCTION(0x08A97284u, func_08A97284, Void, (Game &)) {
}

GT_FUNCTION(0x08A9728Cu, func_08A9728C, Void, (Game &game, u32 self, u32 holder, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    (void)func_08A76AA0(game, frame.at(0u));
    const u32 build = word(game, word(game, self) + 0x38u);
    if (false) (void)call_address(game, build, {self, frame.at(0u), x, y});
    else (void)call_address(game, build, {self, frame.at(0u), x, y});
    const u32 target = word(game, holder);
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, target, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A97320u, func_08A97320, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86D08(game, a0, a1);
}

GT_FUNCTION(0x08A97328u, func_08A97328, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86CF8(game, a0, a1);
}

GT_FUNCTION(0x08A97330u, func_08A97330, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86CF8(game, a0, a1);
}

GT_FUNCTION(0x08A97338u, func_08A97338, Word, (Game &game)) {
    return word(game, 0x08CFF6A4u);
}

GT_FUNCTION(0x08A97344u, func_08A97344, Word, (Game &game)) {
    return func_08A97338(game);
}

GT_FUNCTION(0x08A9734Cu, func_08A9734C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF6A4u, answer);
    return result;
}

GT_FUNCTION(0x08A97370u, func_08A97370, Word, (Game &game)) {
    put(game, 0x08CFF6A4u, 0u);
    return ((0x08CFF6A4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A974C8u, func_08A974C8, Void, (Game &)) {
}

// func_08950770 with other constants:
GT_FUNCTION(0x08A974D0u, func_08A974D0, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x14u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A974E4u, func_08A974E4, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A974ECu, func_08A974EC, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

// The byte at +0x14 as a 64-bit value.
GT_FUNCTION(0x08A974F4u, func_08A974F4, DoubleWord, (Game &game, u32 a0)) {
    return pair(u8_at(game, a0 + 0x14u), 0x0u);
}

GT_FUNCTION(0x08A97500u, func_08A97500, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A97508u, func_08A97508, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A97510u, func_08A97510, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

// func_08A974F4 with other constants:
GT_FUNCTION(0x08A97518u, func_08A97518, DoubleWord, (Game &game, u32 a0)) {
    return pair(u8_at(game, a0 + 0x14u), 0x0u);
}

// Integer field converted to float.
GT_FUNCTION(0x08A97524u, func_08A97524, Float, (Game &game, u32 a0)) {
    const s32 value = u8_at(game, a0 + 0x14u);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A97578u, func_08A97578, Word, (Game &game, u32 self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, word(game, word(game, self) + 0xD8u), {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A97684u, func_08A97684, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF690u, 0x08CB22A0u, 0x18u, 0x08A9734Cu, 0x08A98188u, 0x08A97370u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A97770u, func_08A97770, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A97778u, func_08A97778, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A97780u, func_08A97780, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A97788u, func_08A97788, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A977E4u, func_08A977E4, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A97344(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA26D8(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A97894u, func_08A97894, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A977E4(game, out, source);
}

GT_FUNCTION(0x08A97960u, func_08A97960, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A977E4(game, self, argument_value);
}

// 0x08A97A0C: allocate 0x18, construct with a1 & 0xFF, sink 0x08A76AB4.
GT_FUNCTION(0x08A97A0Cu, func_08A97A0C, Word, (Game &game, u32 self, u32 a1)) {
    u32 arg = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    adhoc_construct_bool(game, block, arg);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// 0x08A97B88: the same allocation shape, with 0x08A973BC as the constructor.
GT_FUNCTION(0x08A97B88u, func_08A97B88, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 allocated = func_08A5BC20(game, 0x18u, 4u);
    adhoc_construct_bool(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A97BDCu, func_08A97BDC, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    adhoc_construct_bool(game, node, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08A97C30u, func_08A97C30, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A97BDC(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// func_08A97C70(this, out, _, x): the holder byte flag (+0x14 > 0) xor the virtual +0x30 of the object *x (func_08A5BB7C(message) when
// null) -> whether that is 0 goes to func_08A97A6C(&local, .), the local assigned to out and released.
GT_FUNCTION(0x08A97C70u, func_08A97C70, Void, (Game &game, u32 self, u32 out, u32, u32 x)) {
    const u32 flag = u8_at(game, self + 20u) != 0u ? 1u : 0u;
    const u32 object = word(game, x);
    Frame frame(game, 0x20u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, word(game, word(game, object) + 48u), {object}).v0;
    (void)adhoc_new_bool_object(game, frame.at(0u), (flag ^ result) < 1u ? 1u : 0u);
    {
        u32 source = frame.at(0u);
        if (out != source) (void)gt_core_holder_reset(game, out, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// func_08A97CF8(this, holder *out, _, holder): out = a bool value (func_08A97A6C) of whether this's flag
// (+0x14) differs from the held object's (virtual +0x30).
GT_FUNCTION(0x08A97CF8u, func_08A97CF8, Void, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    const u32 object = word(game, a3);
    const u32 mine = u8_at(game, self + 20u) != 0u ? 1u : 0u;
    Frame frame(game, 0x20u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 theirs = call_pointer(game, word(game, word(game, object) + 48u), {object}).v0;
    (void)adhoc_new_bool_object(game, frame.at(0u), (mine ^ theirs) != 0u ? 1u : 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A97D80(this, out): builds a value with func_08A97A6C(&t, whether the byte at +0x14 is clear)
// and hands it to func_08A5BAD8(out, t).
GT_FUNCTION(0x08A97D80u, func_08A97D80, Void, (Game &game, u32 a0, u32 out)) {
    const u32 clear = u8_at(game, a0 + 0x14u) == 0u ? 1u : 0u;
    Frame frame(game, 0x20u);
    (void)adhoc_new_bool_object(game, frame.at(0u), clear);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A97F9Cu, func_08A97F9C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCC00u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A97FACu, func_08A97FAC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCC00u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A97FBCu, func_08A97FBC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCC00u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
