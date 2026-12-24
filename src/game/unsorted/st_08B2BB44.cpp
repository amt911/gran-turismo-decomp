// Structured rewrites of functions from 08B2BB44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2BB44 {

using namespace gt::game::structured;

// If self+0x40 is non-zero, clears it and tail-calls 0x08B7A3BC(word(self+0x44), word(self+0x48), 8, 0x08B2B8D0);
// returns the word that was at self+0x40.
void func_08B2BB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give(ctx, word(rt, self + 0x40u));
    if (given(ctx) == 0u) return;
    const u32 arg0 = word(rt, self + 0x44u);
    const u32 arg1 = word(rt, self + 0x48u);
    put(rt, self + 0x40u, 0u);
    tail_call(ctx, 0x08B7A3BCu, {arg0, arg1, 8u, 0x08B2B8D0u});
}

// Calls 0x08C7A930(0x08CB5490, (a1 & 0xFF) ^ 1, a0, 0) and returns the result clamped to at least 0 (v1 = 0).
void func_08B2F17C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08C7A930u, {0x08CB5490u, (flag & 0xFFu) ^ 1u, value, 0u});
    give_pair(ctx, signed_of(result) < 0 ? 0u : result, 0u);
}

// Under the lock at self+0x8FC, takes the first free of the 15 slots at self+0x9B8 (stride 0x98; free when the words at
// +8 and +0xC are zero), fills its header from the 6-byte record at a1 and the index+1, runs 0x08C7AF00 into a stack
// buffer and, when non-negative, copies 0x80 bytes to the slot's data through 0x08B7C830. v0 = unlock result.
void func_08B2FA04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);
    const u32 lock = self + 0x8FCu;
    call(rt, ctx, guest::heap_lock, {lock});
    for (u32 index = 0u; index < 15u; ++index) {
        const u32 slot = self + 0x9B8u + index * 0x98u;
        if ((word(rt, slot + 8u) | word(rt, slot + 0xCu)) == 0u) {
            put(rt, slot + 8u, unaligned_word(rt, record));
            put8(rt, slot + 0xCu, u8_at(rt, record + 4u));
            const u32 last_byte = u8_at(rt, record + 5u);
            put(rt, slot + 0x10u, index + 1u);
            put8(rt, slot + 0xDu, last_byte);
            const u32 status = call(rt, ctx, 0x08C7AF00u, {record, frame.at(0u), slot, index + 1u});
            if (signed_of(status) >= 0) {
                call(rt, ctx, 0x08B7C830u, {self + 0x9D0u + index * 0x98u, frame.at(0u), 0x80u});
            }
            break;
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
}

// Object constructor: sets vtable 0x08CDA720 at self, clears 0x08D69160, under the lock from 0x08B35214
// inits self+0x964C (0x08B2F1B4) and calls 0x08B35238(0), then tail-calls 0x08B28DC4(self+0x8FC).
void func_08B2FF20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDA720u);
        put(rt, 0x08D69160u, 0u);
        const u32 lock = call(rt, ctx, 0x08B35214u);
        call(rt, ctx, guest::heap_lock, {lock});
        call(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
        call(rt, ctx, 0x08B35238u, {0u});
        call(rt, ctx, guest::heap_unlock, {lock});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 0x8FCu});
}

// Object constructor: same init as 0x08B2FF20 (vtable 0x08CDA720, clear 0x08D69160, lock, init self+0x964C and 0,
// unlock, 0x08B28DC4(self+0x8FC)), then tail-calls 0x08B64654(self).
void func_08B2FF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDA720u);
        put(rt, 0x08D69160u, 0u);
        const u32 lock = call(rt, ctx, 0x08B35214u);
        call(rt, ctx, guest::heap_lock, {lock});
        call(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
        call(rt, ctx, 0x08B35238u, {0u});
        call(rt, ctx, guest::heap_unlock, {lock});
        call(rt, ctx, 0x08B28DC4u, {self + 0x8FCu});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Sets up the object (a0) with the pool (a1) unless its byte +4 is already set (then returns 1). When every setup step
// succeeds and 0x08C7AE70(pool+0x1000) is non-negative, sets the byte and returns 1; on that last failure stores
// 0x08B2F17C's result at 0x08D69164. Any failure returns 0.
void func_08B30000(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 pool = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, object + 4u) != 0u) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08B2F468u, {object, pool});
    if (call(rt, ctx, 0x08B2ED6Cu, {1u, object + 0x1Cu, 0x80u}) != 0u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08B31C14u, {0x08D69170u, object + 0xA0u, 8u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 first = call(rt, ctx, 0x08B2E0B0u);
    const u32 lock = call(rt, ctx, 0x08B35214u);
    call(rt, ctx, guest::heap_lock, {lock});
    call(rt, ctx, 0x08B2F1B4u, {0x08D69164u});
    const s32 status = signed_of(call(rt, ctx, 0x08C7AE70u, {pool + 0x1000u}));
    if (status < 0) {
        const u32 error = call(rt, ctx, 0x08B2F17Cu, {0x1800u, 1u});
        put(rt, 0x08D69164u, error);
        call(rt, ctx, guest::heap_unlock, {lock});
        call(rt, ctx, 0x08B2E0A4u, {first});
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, 0x08B2E0A4u, {first});
    put8(rt, object + 4u, 1u);
    give(ctx, 1u);
}

} // namespace st_08B2BB44
} // namespace gt::game

GT_DECOMP(0x08B2BB44u, gt::game::st_08B2BB44::func_08B2BB44, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F17Cu, gt::game::st_08B2BB44::func_08B2F17C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FA04u, gt::game::st_08B2BB44::func_08B2FA04, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FF20u, gt::game::st_08B2BB44::func_08B2FF20, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FF8Cu, gt::game::st_08B2BB44::func_08B2FF8C, gt::ReturnKind::Word);
GT_DECOMP(0x08B30000u, gt::game::st_08B2BB44::func_08B30000, gt::ReturnKind::Word);
