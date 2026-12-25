// Structured rewrites of functions from 08B3F940 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3F940 {

using namespace gt::game::structured;

// Compares the 6 bytes at self + 0x10 with zero via guest::memcmp; returns 1 when all are zero, else 0.
void func_08B3F940(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 mismatch = call(rt, ctx, 0x08B36170u, {self + 0x10u, argument(ctx, 1), 6u});
    give(ctx, mismatch < 1u ? 1u : 0u);
}

// Stores the byte-swapped low half of value at halfword [self + 2].
void func_08B3FA3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    put16(rt, self + 2u, (value & 0xFFFFu) >> 8 | (value & 0xFFu) << 8);
}

// While the word at 0x08D69500 is non-zero: calls 0x08B40148 on self, then 0x08B2E2B8(0x3E80). v0 ends as that word.
void func_08B40860(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 pending = word(rt, 0x08D69500u);
    while (pending != 0u) {
        call(rt, ctx, 0x08B40148u, {self});
        call(rt, ctx, 0x08B2E2B8u, {0x3E80u});
        pending = word(rt, 0x08D69500u);
    }
    give(ctx, pending);
}

// Builds a 4-byte descriptor at frame+0, fills [out + 8] with the (v0, v1) pair from the object's vtable slot 0x3C,
// then calls the object's vtable slot 0x64(self, out, descriptor, flag).
void func_08B42618(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 member = word(rt, self + 0xB0u);
    call_virtual(rt, ctx, member, 0x3Cu, {member});
    put(rt, out + 8u, given(ctx));
    put(rt, out + 0xCu, given_high(ctx));
    const u32 descriptor = frame.at(0u);
    call(rt, ctx, 0x08B3FF90u, {descriptor, value + 0x12u});
    call(rt, ctx, 0x08B3FA3Cu, {descriptor, 0x4E9Du});
    const u32 member_again = word(rt, self + 0xB0u);
    call_virtual(rt, ctx, member_again, 0x64u, {member_again, out, descriptor, flag});
}

// 64-bit difference: the (v1:v0) that 0x08B2E05C(self) returns, minus the 64-bit value at self + 0x4890, borrow included.
void func_08B462B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u64 time = call_wide(rt, ctx, 0x08B2E05Cu, {self});
    const u64 base = word(rt, self + 0x4890u) | static_cast<u64>(word(rt, self + 0x4894u)) << 32;
    const u64 diff = time - base;
    give_pair(ctx, static_cast<u32>(diff), static_cast<u32>(diff >> 32));
}

// Virtual call through the object's vtable (+0xA4) with a1 = -1, then continues at 08B1FDA4 with a0 = object + 0x2C.
void func_08B46628(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 0xA4u, {self, 0xFFFFFFFFu});
    }
    tail_call(ctx, 0x08B1FDA4u, {self + 0x2Cu});
}

// When the word at +0x4898 of self is not negative: calls 0x08C7AEE8 with that word as a0, then stores -1 there.
void func_08B46880(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = word(rt, self + 0x4898u);
    give(ctx, handle);
    if (static_cast<s32>(handle) >= 0) {
        call(rt, ctx, 0x08C7AEE8u, {handle});
        put(rt, self + 0x4898u, 0xFFFFFFFFu);
    }
}

// Calls 0x08B47AD4(self, size), then tail-calls guest::memcpy(self + 0x18, buffer, the halfword at self).
void func_08B47AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B47AD4u, {self, argument(ctx, 2)});
    }
    tail_call(ctx, 0x08B79A88u, {self + 0x18u, buffer, u16_at(rt, self)});
}

// Stores the vtable 0x08CDAB78 at [self], sets the subobject vtables at self+0x2C (0x08CDAC38) and self+0xC
// (0x08CDAC48) through 0x08B1FD74, then tail-calls 0x08B64654(self).
void func_08B48748(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDAB78u);
        put(rt, self + 0x2Cu, 0x08CDAC38u);
        call(rt, ctx, 0x08B1FD74u, {self + 0x2Cu});
        put(rt, self + 0xCu, 0x08CDAC48u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xCu});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// When byte self[4] is set and the object self[0] is non-null, guest::free(object) runs; then byte self[4] and
// the word self[0] are cleared. v0 is 0 unless that call ran (then its result).
void func_08B487B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, u8_at(rt, self + 4u));
    if (u8_at(rt, self + 4u) != 0u) {
        const u32 object = word(rt, self);
        give(ctx, object);
        if (object != 0u) call(rt, ctx, 0x08B35254u, {object});
    }
    put8(rt, self + 4u, 0u);
    put(rt, self, 0u);
}

} // namespace st_08B3F940
} // namespace gt::game

GT_DECOMP(0x08B3F940u, gt::game::st_08B3F940::func_08B3F940, gt::ReturnKind::Word);
GT_DECOMP(0x08B3FA3Cu, gt::game::st_08B3F940::func_08B3FA3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B40860u, gt::game::st_08B3F940::func_08B40860, gt::ReturnKind::Word);
GT_DECOMP(0x08B42618u, gt::game::st_08B3F940::func_08B42618, gt::ReturnKind::Word);
GT_DECOMP(0x08B462B8u, gt::game::st_08B3F940::func_08B462B8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B46628u, gt::game::st_08B3F940::func_08B46628, gt::ReturnKind::Word);
GT_DECOMP(0x08B46880u, gt::game::st_08B3F940::func_08B46880, gt::ReturnKind::Word);
GT_DECOMP(0x08B47AE8u, gt::game::st_08B3F940::func_08B47AE8, gt::ReturnKind::Word);
GT_DECOMP(0x08B48748u, gt::game::st_08B3F940::func_08B48748, gt::ReturnKind::Word);
GT_DECOMP(0x08B487B8u, gt::game::st_08B3F940::func_08B487B8, gt::ReturnKind::Word);
