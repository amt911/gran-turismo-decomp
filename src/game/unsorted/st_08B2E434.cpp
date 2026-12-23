// Structured rewrites of functions from 08B2E434 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2E434 {

using namespace gt::game::structured;

// Builds a 0x6C-byte record on the stack (header 0x6C at sp+0, handle from 0x08C7A9E8, filled by 0x08C7AA80),
// inserts it as a 12-byte row {handle, sp+0x30, sp+0x34 + sp+0x30} at the position ~0x08B2E13C(sp+0x30) in the
// table at 0x08D68DC0 (count at 0x08D68D88), shifting the later rows up, and notifies 0x08C7A8A8(s1).
void func_08B2E434(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 record = frame.at(0u);
    const u32 first_key = frame.at(0x30u);
    const u32 second_key = frame.at(0x34u);
    call(rt, ctx, guest::memset, {record, 0u, 0x6Cu});
    put(rt, record, 0x6Cu);
    const u32 handle = call(rt, ctx, 0x08C7A9E8u);
    call(rt, ctx, 0x08C7AA80u, {handle, record});
    const u32 other = call(rt, ctx, 0x08C7A888u);
    const u32 position = ~call(rt, ctx, 0x08B2E13Cu, {word(rt, first_key)});
    const u32 count = word(rt, 0x08D68D88u);
    if (signed_of(position) < signed_of(count)) {
        for (u32 i = count; signed_of(position) < signed_of(i); --i) {
            const u32 from = 0x08D68DC0u + (i - 1u) * 12u;
            put(rt, from + 12u, word(rt, from));
            put(rt, from + 16u, word(rt, from + 4u));
            put(rt, from + 20u, word(rt, from + 8u));
        }
    }
    const u32 row = 0x08D68DC0u + position * 12u;
    const u32 second = word(rt, first_key);
    const u32 third = word(rt, second_key);
    put(rt, row + 8u, third + second);
    put(rt, 0x08D68D88u, count + 1u);
    put(rt, row, handle);
    put(rt, row + 4u, second);
    give(ctx, row);
    call(rt, ctx, 0x08C7A8A8u, {other});
}

// When a0 == 1 and a1 == 0xFFFF, calls 0x08B2EE10 three times with (string, 2, slot) for 0x08D69124/0x100,
// 0x08D69110/0x101 and tail-calls it for 0x08D690FC/0x102; otherwise returns immediately.
void func_08B2ECF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 1u);
    if (mode != 1u) return;
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2EE10u, {0x08D69124u, 2u, 0x100u});
        call(rt, ctx, 0x08B2EE10u, {0x08D69110u, 2u, 0x101u});
    }
    tail_call(ctx, 0x08B2EE10u, {0x08D690FCu, 2u, 0x102u});
}

// Calls 0x08C7A930(0x08CB5490, (a1 & 0xFF) ^ 1, a0, 0) and returns the result clamped to at least 0 (v1 = 0).
void func_08B2F17C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 result = call(rt, ctx, 0x08C7A930u, {0x08CB5490u, (flag & 0xFFu) ^ 1u, value, 0u});
    give_pair(ctx, signed_of(result) < 0 ? 0u : result, 0u);
}

// Under the lock at self+0x8FC, builds a 0x18-byte descriptor on the stack (0xE, 0, 0, 0, 4, self+0x12A8) and
// calls the callback at self+0x14 with it and self+0x18 when that pointer is set, then unlocks.
void func_08B2F690(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0x8FCu;
    GuestFrame frame(ctx, 0x30u);
    const u32 descriptor = frame.at(0u);
    put(rt, frame.at(0x14u), self + 0x12A8u);
    put(rt, descriptor, 0xEu);
    put(rt, frame.at(0x10u), 4u);
    put(rt, descriptor + 4u, 0u);
    put(rt, descriptor + 8u, 0u);
    put(rt, descriptor + 0xCu, 0u);
    call(rt, ctx, guest::heap_lock, {lock, 4u});
    const u32 callback = word(rt, self + 0x14u);
    if (callback != 0u) call(rt, ctx, callback, {descriptor, word(rt, self + 0x18u)});
    call(rt, ctx, guest::heap_unlock, {lock});
}

// When the byte at self+5 is set, calls 0x08B2F44C(self) and sets the byte at self+6; v0 is 1 on the call path.
void func_08B2FE7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = u8_at(rt, self + 5u);
    give(ctx, flag);
    if (flag != 0u) {
        call(rt, ctx, 0x08B2F44Cu, {self});
        give(ctx, 1u);
        put8(rt, self + 6u, 1u);
    }
}

// Object constructor: sets vtable 0x08CDA720 at self, clears 0x08D69160, locks the object from 0x08B35214,
// inits self+0x964C (0x08B2F1B4) and 0 (0x08B35238), unlocks, and tail-calls 0x08B28DC4(self+0x8FC).
void func_08B2FF20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CDA720u);
    const u32 lock = call(rt, ctx, 0x08B35214u);
    put(rt, 0x08D69160u, 0u);
    call(rt, ctx, guest::heap_lock, {lock});
    call(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
    call(rt, ctx, 0x08B35238u, {0u});
    call(rt, ctx, guest::heap_unlock, {lock});
    tail_call(ctx, 0x08B28DC4u, {self + 0x8FCu});
}

// Object constructor: same init as 0x08B2FF20 (vtable 0x08CDA720, clear 0x08D69160, lock, init self+0x964C and 0,
// unlock, 0x08B28DC4(self+0x8FC)), then tail-calls 0x08B64654(self).
void func_08B2FF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CDA720u);
    const u32 lock = call(rt, ctx, 0x08B35214u);
    put(rt, 0x08D69160u, 0u);
    call(rt, ctx, guest::heap_lock, {lock});
    call(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
    call(rt, ctx, 0x08B35238u, {0u});
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, 0x08B28DC4u, {self + 0x8FCu});
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace st_08B2E434
} // namespace gt::game

GT_DECOMP(0x08B2E434u, gt::game::st_08B2E434::func_08B2E434, gt::ReturnKind::Word);
GT_DECOMP(0x08B2ECF0u, gt::game::st_08B2E434::func_08B2ECF0, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F17Cu, gt::game::st_08B2E434::func_08B2F17C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F690u, gt::game::st_08B2E434::func_08B2F690, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FE7Cu, gt::game::st_08B2E434::func_08B2FE7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FF20u, gt::game::st_08B2E434::func_08B2FF20, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FF8Cu, gt::game::st_08B2E434::func_08B2FF8C, gt::ReturnKind::Word);
