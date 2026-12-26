// Structured rewrites of functions from 088ECB44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a 4-byte header {a1, 0, 0, 0} on the stack and sends it through the virtual +0xF4 of word(self + 0x538) as (object, 0, -1, 0xE, header, 4).
GT_FUNCTION(0x088ECB44u, func_088ECB44, Void, (Game &game, u32 self, u32 code)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    put16(game, frame.at(0u), code);
    const u32 object = word(game, self + 0x538u);
    call_virtual(game, object, 0xF4u, {object, 0u, 0xFFFFFFFFu, 0xEu, frame.at(0u), 4u});
}

// Queries vtable +0x18 for a 64-bit time, adds a1 * 1000 ticks, builds a 0x10-byte record on the stack and submits it through
// the virtual +0xF4 of word(self + 0x538).
GT_FUNCTION(0x088ECBB0u, func_088ECBB0, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 delay)) {
    Frame frame(game, 0x30u);
    const u32 table = word(game, self);
    const GuestResult both = call_pointer(game, word(game, table + 0x18u), {self, 0u, second, third});
    const u32 low = both.v0;
    const u32 high = both.v1;
    const u32 ticks = delay * 1000u;
    const u32 sum = low + ticks;
    const u32 carry = sum < low ? 1u : 0u;
    const u32 queue = word(game, self + 0x538u);
    put(game, frame.at(0u), sum);
    put(game, frame.at(4u), carry + high + static_cast<u32>(static_cast<s32>(ticks) >> 31));
    put16(game, frame.at(0xAu), first);
    put16(game, frame.at(0x8u), second);
    put8(game, frame.at(0xCu), third);
    return call_virtual(game, queue, 0xF4u, {queue, 0u, 0xFFFFFFFFu, 8u, frame.at(0u), 0x10u}).v0;
}

// Packs a header {byte(a1), a2, a3, 0} plus a copy of (a3, t0) bytes at frame+4 and sends it through the virtual +0xF4 of
// word(self + 0x538) as (member, 2, byte(a1 + 2), 9, frame, 0xF4).
GT_FUNCTION(0x088ECE38u, func_088ECE38, Word, (Game &game, u32 self, u32 header, u32 kind, u32 data, u32 size)) {
    Frame frame(game, 0x110u);
    const u32 first = u8_at(game, header);
    put8(game, frame.at(1u), kind);
    put8(game, frame.at(2u), size);
    put8(game, frame.at(0u), first);
    put8(game, frame.at(3u), 0u);
    gt_libc_memcpy(game, frame.at(4u), data, size);
    const u32 member = word(game, self + 0x538u);
    const u32 channel = u8_at(game, header + 2u);
    return call_virtual(game, member, 0xF4u, {member, 2u, channel, 9u, frame.at(0u), 0xF4u}).v0;
}

// Writes byte(a1) into a stack byte and sends (2, byte(a1 + 2), 0xA, scratch, 4) through the virtual +0xF4 of word(self + 0x538).
GT_FUNCTION(0x088ECEACu, func_088ECEAC, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    put8(game, frame.at(0u), u8_at(game, source));
    const u32 third = u8_at(game, source + 2u);
    const u32 object = word(game, self + 0x538u);
    return call_virtual(game, object, 0xF4u, {object, 2u, third, 0xAu, frame.at(0u), 4u}).v0;
}

// Stores a1 at +0x38 of the object at self + 0x114; when a1 is non-zero it also calls that object's vtable +8, then tail-jumps
// to 0x088ECB0C (non-zero) or 0x088ECB14 (zero) with (self, object).
GT_FUNCTION(0x088ED6F4u, func_088ED6F4, Word, (Game &game, u32 self, u32 value)) {
    u32 target = 0x088ECB14u;
    {
        Frame frame(game, 0x10u);
        if (value == 0u) {
            put(game, word(game, self + 0x114u) + 0x38u, 0u);
        } else {
            put(game, word(game, self + 0x114u) + 0x38u, value);
            const u32 object = word(game, self + 0x114u);
            call_virtual(game, object, 8u, {object});
            target = 0x088ECB0Cu;
        }
    }
    return call_address(game, target, {self, word(game, self + 0x114u)}).v0;
}

// Calls 0x08B0979C then 0x08B09818 on the result; if non-zero calls 0x088EEEB8(word(self + 0x118)) and 0x088EE1EC(self) and
// returns 6, otherwise calls the vtable +0x10 of self and returns 0.
GT_FUNCTION(0x088EE660u, func_088EE660, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_08B0979C(game);
    const u32 handle = func_08B09818(game, answer);
    if (handle != 0u) {
        func_088EEEB8(game, word(game, self + 0x118u));
        func_088EE1EC(game, self);
        return 6u;
    } else {
        const u32 table = word(game, self);
        call_pointer(game, word(game, table + 0x10u), {self});
        return 0u;
    }
}

// Locks self + 8, frees word(self + 4) through 0x08B61FC0, clears that word, releases word(self) through its vtable +4 if
// non-zero, unlocks self + 8 and tail-calls 0x08B28DC4(self + 8).
GT_FUNCTION(0x088EF034u, func_088EF034, Void, (Game &game, u32 self)) {
    const u32 lock = self + 8u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 second = word(game, self + 4u);
        if (second != 0u) func_08B61FC0(game, second);
        const u32 first = word(game, self);
        put(game, self + 4u, 0u);
        if (first != 0u) call_virtual(game, first, 4u, {first});
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    func_08B28DC4(game, lock);
}

// Initialises the object: calls 0x08B083E4(self), sets the vtable word at +0 to 0x08CC3A38, clears word +0x38 and byte +0x280,
// zeroes 0x120 bytes at +0x40 and at +0x160, and sets byte +0x40 to 0xFF.
GT_FUNCTION(0x088EF210u, func_088EF210, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B083E4(game, self);
    put(game, self, 0x08CC3A38u);
    put(game, self + 0x38u, 0u);
    put8(game, self + 0x280u, 0u);
    gt_libc_memset(game, self + 0x40u, 0u, 0x120u);
    gt_libc_memset(game, self + 0x160u, 0u, 0x120u);
    put8(game, self + 0x40u, 0xFFu);
}

} // namespace gt::game
