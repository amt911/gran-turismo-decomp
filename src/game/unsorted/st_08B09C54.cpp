// Structured rewrites of functions from 08B09C54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B09C54 {

using namespace gt::game::structured;

// Tail-calls 0x08B1F7B4(0x08D47414, self + 0x2C) when self is non-null; returns self (v0) otherwise.
void func_08B09C54(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 self = argument(ctx, 0);
    give(ctx, self);
    if (self == 0u) return;
    tail_call(ctx, 0x08B1F7B4u, {0x08D47414u, self + 0x2Cu});
}

// Calls 0x08B09264(self, value), then tail-calls 0x08B09298(self, value).
void func_08B0A0CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B09264u, {self, value});
    }
    tail_call(ctx, 0x08B09298u, {self, value});
}

// Tail-calls 0x08B1F9B4(0x08D47414, self + 0x2C) when self is non-null; returns self (v0) otherwise.
void func_08B0A1CC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 self = argument(ctx, 0);
    give(ctx, self);
    if (self == 0u) return;
    tail_call(ctx, 0x08B1F9B4u, {0x08D47414u, self + 0x2Cu});
}

// Under the mutex at self+0x48 (guest::heap_lock / guest::heap_unlock), walks the 16-slot ring at self from index +4 toward
// head +0 for steps steps; returns the +8 word of the slot reached when the steps run out, 0 otherwise.
void func_08B0AA7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0x48u;
    s32 remaining = static_cast<s32>(argument(ctx, 1));
    call(rt, ctx, guest::heap_lock, {lock});
    u32 index = word(rt, self + 4u);
    const u32 head = word(rt, self);
    u32 result = 0u;
    if (index != head && remaining >= 0) {
        for (;;) {
            const u32 entry = self + index * 4u;
            index = (index + 1u) & 0xFu;
            if (remaining == 0) result = word(rt, entry + 8u);
            remaining -= 1;
            if (index == head) break;
            if (remaining < 0) break;
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// Tail-calls 0x08B0AC14(0, 0xFFFF).
void func_08B0ACC4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B0AC14u, {0u, 0xFFFFu});
}

// Tail-calls 0x08B0AC14(1, 0xFFFF).
void func_08B0ACD0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B0AC14u, {1u, 0xFFFFu});
}

// Frees word(self+0xC) through guest::free, clears the byte at self+8 and zeroes self+0x10 and self+0xC.
void func_08B0B120(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 0xCu);
    put8(rt, self + 8u, 0u);
    call(rt, ctx, guest::free, {block});
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0xCu, 0u);
}

// Counts up from 0 while the counter is below the byte-swapped word at self+0xC (signed compare); returns v0 = 0, v1 = the
// count (limit + 1 when the limit is positive, else 1).
void func_08B0B1B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 limit = __builtin_bswap32(word(rt, argument(ctx, 0) + 0xCu));
    const s32 signed_limit = static_cast<s32>(limit);
    give_pair(ctx, 0u, signed_limit > 0 ? limit + 1u : 1u);
}

// Forwards to the object at self+4 (tail-calls 0x08B0B748(object, flag)) when flag is set and the object is non-null.
void func_08B0B7B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    if (flag == 0u) return;
    const u32 object = word(rt, self + 4u);
    give(ctx, object);
    if (object == 0u) return;
    tail_call(ctx, 0x08B0B748u, {object, flag});
}

// Forwards to the object at self+4 (tail-calls 0x08B0B7DC(object, flag)) when flag is set and the object is non-null.
void func_08B0B84C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    if (flag == 0u) return;
    const u32 object = word(rt, self + 4u);
    give(ctx, object);
    if (object == 0u) return;
    tail_call(ctx, 0x08B0B7DCu, {object, flag});
}

} // namespace st_08B09C54
} // namespace gt::game

GT_DECOMP(0x08B09C54u, gt::game::st_08B09C54::func_08B09C54, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A0CCu, gt::game::st_08B09C54::func_08B0A0CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A1CCu, gt::game::st_08B09C54::func_08B0A1CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0AA7Cu, gt::game::st_08B09C54::func_08B0AA7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0ACC4u, gt::game::st_08B09C54::func_08B0ACC4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0ACD0u, gt::game::st_08B09C54::func_08B0ACD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B120u, gt::game::st_08B09C54::func_08B0B120, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B1B8u, gt::game::st_08B09C54::func_08B0B1B8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B0B7B8u, gt::game::st_08B09C54::func_08B0B7B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B84Cu, gt::game::st_08B09C54::func_08B0B84C, gt::ReturnKind::Word);
