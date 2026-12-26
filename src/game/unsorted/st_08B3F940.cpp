// Structured rewrites of functions from 08B3F940 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Compares the 6 bytes at self + 0x10 with zero via guest::memcmp; returns 1 when all are zero, else 0.
GT_FUNCTION(0x08B3F940u, func_08B3F940, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 mismatch = gt_libc_memcmp(game, self + 0x10u, a1, 6u);
    return mismatch < 1u ? 1u : 0u;
}

// Stores the byte-swapped low half of value at halfword [self + 2].
GT_FUNCTION(0x08B3FA3Cu, func_08B3FA3C, Void, (Game &game, u32 self, u32 value)) {
    put16(game, self + 2u, (value & 0xFFFFu) >> 8 | (value & 0xFFu) << 8);
}

// While the word at 0x08D69500 is non-zero: calls 0x08B40148 on self, then 0x08B2E2B8(0x3E80). v0 ends as that word.
GT_FUNCTION(0x08B40860u, func_08B40860, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 pending = word(game, 0x08D69500u);
    while (pending != 0u) {
        func_08B40148(game, self);
        func_08B2E2B8(game, 0x3E80u);
        pending = word(game, 0x08D69500u);
    }
    return pending;
}

// Builds a 4-byte descriptor at frame+0, fills [out + 8] with the (v0, v1) pair from the object's vtable slot 0x3C,
// then calls the object's vtable slot 0x64(self, out, descriptor, flag).
GT_FUNCTION(0x08B42618u, func_08B42618, Word, (Game &game, u32 self, u32 value, u32 out, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 member = word(game, self + 0xB0u);
    const GuestResult both = call_virtual(game, member, 0x3Cu, {member});
    put(game, out + 8u, both.v0);
    put(game, out + 0xCu, both.v1);
    const u32 descriptor = frame.at(0u);
    func_08B3FF90(game, descriptor, value + 0x12u);
    func_08B3FA3C(game, descriptor, 0x4E9Du);
    const u32 member_again = word(game, self + 0xB0u);
    return call_virtual(game, member_again, 0x64u, {member_again, out, descriptor, flag}).v0;
}

// 64-bit difference: the (v1:v0) that 0x08B2E05C(self) returns, minus the 64-bit value at self + 0x4890, borrow included.
GT_FUNCTION(0x08B462B8u, func_08B462B8, DoubleWord, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u64 time = func_08B2E05C(game);
    const u64 base = word(game, self + 0x4890u) | static_cast<u64>(word(game, self + 0x4894u)) << 32;
    const u64 diff = time - base;
    return pair(static_cast<u32>(diff), static_cast<u32>(diff >> 32));
}

// Virtual call through the object's vtable (+0xA4) with a1 = -1, then continues at 08B1FDA4 with a0 = object + 0x2C.
GT_FUNCTION(0x08B46628u, func_08B46628, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        call_virtual(game, self, 0xA4u, {self, 0xFFFFFFFFu});
    }
    func_08B1FDA4(game, self + 0x2Cu);
}

// When the word at +0x4898 of self is not negative: calls 0x08C7AEE8 with that word as a0, then stores -1 there.
GT_FUNCTION(0x08B46880u, func_08B46880, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 handle = word(game, self + 0x4898u);
    if (static_cast<s32>(handle) >= 0) {
        call_address(game, 0x08C7AEE8u, {handle});
        put(game, self + 0x4898u, 0xFFFFFFFFu);
    }
}

// Calls 0x08B47AD4(self, size), then tail-calls guest::memcpy(self + 0x18, buffer, the halfword at self).
GT_FUNCTION(0x08B47AE8u, func_08B47AE8, Void, (Game &game, u32 self, u32 buffer, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        func_08B47AD4(game, self, a2);
    }
    gt_libc_memcpy(game, self + 0x18u, buffer, u16_at(game, self));
}

// Stores the vtable 0x08CDAB78 at [self], sets the subobject vtables at self+0x2C (0x08CDAC38) and self+0xC
// (0x08CDAC48) through 0x08B1FD74, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B48748u, func_08B48748, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDAB78u);
        put(game, self + 0x2Cu, 0x08CDAC38u);
        func_08B1FD74(game, self + 0x2Cu);
        put(game, self + 0xCu, 0x08CDAC48u);
        func_08B1FD74(game, self + 0xCu);
    }
    func_08B64654(game, self);
}

// When byte self[4] is set and the object self[0] is non-null, guest::free(object) runs; then byte self[4] and
// the word self[0] are cleared. v0 is 0 unless that call ran (then its result).
GT_FUNCTION(0x08B487B8u, func_08B487B8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, self + 4u) != 0u) {
        const u32 object = word(game, self);
        if (object != 0u) gt_libc_free(game, object);
    }
    put8(game, self + 4u, 0u);
    put(game, self, 0u);
}

} // namespace gt::game
