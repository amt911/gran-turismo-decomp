// Structured rewrites of functions from 088ECB44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088ECB44 {

using namespace gt::game::structured;

// Builds a 4-byte header {a1, 0, 0, 0} on the stack and sends it through the virtual +0xF4 of word(self + 0x538) as (object, 0, -1, 0xE, header, 4).
void func_088ECB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 code = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0u);
    put16(rt, frame.at(0u), code);
    const u32 object = word(rt, self + 0x538u);
    call_virtual(rt, ctx, object, 0xF4u, {object, 0u, 0xFFFFFFFFu, 0xEu, frame.at(0u), 4u});
}

// Queries vtable +0x18 for a 64-bit time, adds a1 * 1000 ticks, builds a 0x10-byte record on the stack and submits it through
// the virtual +0xF4 of word(self + 0x538).
void func_088ECBB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 delay = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, self);
    const u32 low = call_pointer(rt, ctx, word(rt, table + 0x18u), {self, 0u, second, third});
    const u32 high = given_high(ctx);
    const u32 ticks = delay * 1000u;
    const u32 sum = low + ticks;
    const u32 carry = sum < low ? 1u : 0u;
    const u32 queue = word(rt, self + 0x538u);
    put(rt, frame.at(0u), sum);
    put(rt, frame.at(4u), carry + high + static_cast<u32>(static_cast<s32>(ticks) >> 31));
    put16(rt, frame.at(0xAu), first);
    put16(rt, frame.at(0x8u), second);
    put8(rt, frame.at(0xCu), third);
    call_virtual(rt, ctx, queue, 0xF4u, {queue, 0u, 0xFFFFFFFFu, 8u, frame.at(0u), 0x10u});
}

// Packs a header {byte(a1), a2, a3, 0} plus a copy of (a3, t0) bytes at frame+4 and sends it through the virtual +0xF4 of
// word(self + 0x538) as (member, 2, byte(a1 + 2), 9, frame, 0xF4).
void func_088ECE38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 header = argument(ctx, 1);
    const u32 kind = argument(ctx, 2);
    const u32 data = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    GuestFrame frame(ctx, 0x110u);
    const u32 first = u8_at(rt, header);
    put8(rt, frame.at(1u), kind);
    put8(rt, frame.at(2u), size);
    put8(rt, frame.at(0u), first);
    put8(rt, frame.at(3u), 0u);
    call(rt, ctx, guest::memcpy, {frame.at(4u), data, size});
    const u32 member = word(rt, self + 0x538u);
    const u32 channel = u8_at(rt, header + 2u);
    call_virtual(rt, ctx, member, 0xF4u, {member, 2u, channel, 9u, frame.at(0u), 0xF4u});
}

// Writes byte(a1) into a stack byte and sends (2, byte(a1 + 2), 0xA, scratch, 4) through the virtual +0xF4 of word(self + 0x538).
void func_088ECEAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put8(rt, frame.at(0u), u8_at(rt, source));
    const u32 third = u8_at(rt, source + 2u);
    const u32 object = word(rt, self + 0x538u);
    call_virtual(rt, ctx, object, 0xF4u, {object, 2u, third, 0xAu, frame.at(0u), 4u});
}

// Stores a1 at +0x38 of the object at self + 0x114; when a1 is non-zero it also calls that object's vtable +8, then tail-jumps
// to 0x088ECB0C (non-zero) or 0x088ECB14 (zero) with (self, object).
void func_088ED6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 target = 0x088ECB14u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (value == 0u) {
            put(rt, word(rt, self + 0x114u) + 0x38u, 0u);
        } else {
            put(rt, word(rt, self + 0x114u) + 0x38u, value);
            const u32 object = word(rt, self + 0x114u);
            call_virtual(rt, ctx, object, 8u, {object});
            target = 0x088ECB0Cu;
        }
    }
    tail_call(ctx, target, {self, word(rt, self + 0x114u)});
}

// Calls 0x08B0979C then 0x08B09818 on the result; if non-zero calls 0x088EEEB8(word(self + 0x118)) and 0x088EE1EC(self) and
// returns 6, otherwise calls the vtable +0x10 of self and returns 0.
void func_088EE660(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B0979Cu, {self});
    const u32 handle = call(rt, ctx, 0x08B09818u, {given(ctx)});
    if (handle != 0u) {
        call(rt, ctx, 0x088EEEB8u, {word(rt, self + 0x118u)});
        call(rt, ctx, 0x088EE1ECu, {self});
        give(ctx, 6u);
    } else {
        const u32 table = word(rt, self);
        call_pointer(rt, ctx, word(rt, table + 0x10u), {self});
        give(ctx, 0u);
    }
}

// Locks self + 8, frees word(self + 4) through 0x08B61FC0, clears that word, releases word(self) through its vtable +4 if
// non-zero, unlocks self + 8 and tail-calls 0x08B28DC4(self + 8).
void func_088EF034(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 second = word(rt, self + 4u);
        if (second != 0u) call(rt, ctx, 0x08B61FC0u, {second});
        const u32 first = word(rt, self);
        put(rt, self + 4u, 0u);
        if (first != 0u) call_virtual(rt, ctx, first, 4u, {first});
        call(rt, ctx, guest::heap_unlock, {lock});
    }
    tail_call(ctx, 0x08B28DC4u, {lock});
}

// Initialises the object: calls 0x08B083E4(self), sets the vtable word at +0 to 0x08CC3A38, clears word +0x38 and byte +0x280,
// zeroes 0x120 bytes at +0x40 and at +0x160, and sets byte +0x40 to 0xFF.
void func_088EF210(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B083E4u, {self});
    put(rt, self, 0x08CC3A38u);
    put(rt, self + 0x38u, 0u);
    put8(rt, self + 0x280u, 0u);
    call(rt, ctx, guest::memset, {self + 0x40u, 0u, 0x120u});
    call(rt, ctx, guest::memset, {self + 0x160u, 0u, 0x120u});
    put8(rt, self + 0x40u, 0xFFu);
}

} // namespace st_088ECB44
} // namespace gt::game

GT_DECOMP(0x088ECB44u, gt::game::st_088ECB44::func_088ECB44, gt::ReturnKind::Word);
GT_DECOMP(0x088ECBB0u, gt::game::st_088ECB44::func_088ECBB0, gt::ReturnKind::Word);
GT_DECOMP(0x088ECE38u, gt::game::st_088ECB44::func_088ECE38, gt::ReturnKind::Word);
GT_DECOMP(0x088ECEACu, gt::game::st_088ECB44::func_088ECEAC, gt::ReturnKind::Word);
GT_DECOMP(0x088ED6F4u, gt::game::st_088ECB44::func_088ED6F4, gt::ReturnKind::Word);
GT_DECOMP(0x088EE660u, gt::game::st_088ECB44::func_088EE660, gt::ReturnKind::Word);
GT_DECOMP(0x088EF034u, gt::game::st_088ECB44::func_088EF034, gt::ReturnKind::Word);
GT_DECOMP(0x088EF210u, gt::game::st_088ECB44::func_088EF210, gt::ReturnKind::Word);
