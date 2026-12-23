// Structured rewrites of functions from 08B1928C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1928C {

using namespace gt::game::structured;

// Looks up the name (a1) in the scope's list at scope+0xC using strcmp; on a miss, with a2 (low byte) set, retries in the
// parent scope at scope+0x30. Returns the matching list node, or 0.
void func_08B1928C(Runtime &rt, AllegrexContext &ctx) {
    u32 recurse = argument(ctx, 2) & 0xFFu;
    u32 scope = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    for (;;) {
        GuestFrame frame(ctx, 0x20u);
        u32 entry = word(rt, scope + 0xCu);
        if (entry == 0u) {
            give(ctx, 0u);
            return;
        }
        while (entry != 0u) {
            if (call(rt, ctx, guest::strcmp, {word(rt, entry + 8u), name}) == 0u) {
                give(ctx, entry);
                return;
            }
            entry = word(rt, entry + 4u);
        }
        give(ctx, 0u);
        if (recurse == 0u) return;
        scope = word(rt, scope + 0x30u);
        if (scope == 0u) return;
        recurse = 1u;
    }
}

// out = record (a0): when *a1 is set and a2 is non-null, calls 0x08B194E0(out, *a1, *(a1+4), a2, a3); otherwise clears the record at out.
// Returns out.
void func_08B19538(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 other = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, source);
    if (value != 0u && other != 0u) {
        call(rt, ctx, 0x08B194E0u, {out, value, word(rt, source + 4u), other, extra});
    } else {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put8(rt, out + 8u, 0u);
    }
    give(ctx, out);
}

// Calls 0x08B34888(self), clears byte self+0x2C, then tail-calls 0x08B34B24(self).
void func_08B1A088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {self});
        put8(rt, self + 0x2Cu, 0u);
    }
    tail_call(ctx, 0x08B34B24u, {self});
}

// Allocates a 0x30-byte object (0x08B62344), runs 0x08B28D34(object), sets flags +0x2C = 1 and +0x2D = 0, stores it at *self,
// then allocates a 0x10-byte control block (vtable 0x08CD9310, counts 1/1, object at +0xC) stored at self+4 and
// tail-calls 0x08B8E380(self+4, object, object, 1).
void func_08B1A2AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B62344u, {0x30u});
        call(rt, ctx, 0x08B28D34u, {object});
        put8(rt, object + 0x2Cu, 1u);
        put8(rt, object + 0x2Du, 0u);
        put(rt, self, object);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, block, 0x08CD9310u);
        put(rt, block + 4u, 1u);
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, object);
        put(rt, self + 4u, block);
    }
    tail_call(ctx, 0x08B8E380u, {self + 4u, object, object, 1u});
}

// With phase (a0) 1 or 0 and priority (a1) 0xFFFF, tail-calls 0x08B1A5B4 or 0x08B1A3F4 with 0x08D6896C; returns 0xFFFF.
void func_08B1A5E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B1A5B4u, {0x08D6896Cu});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B1A3F4u, {0x08D6896Cu});
}

// With mode (a0) 1 or 0 and argument (a1) 0xFFFF, runs the startup sequence for that mode and tail-calls 0x08C19CEC or 0x08C19C60;
// otherwise returns 0xFFFF for mode 1/0 and 1 for any other mode.
void func_08B1A904(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 mode = argument(ctx, 0);
        const u32 argument_value = argument(ctx, 1);
        give(ctx, 1u);
        if (mode == 1u) {
            give(ctx, 0xFFFFu);
            if (argument_value != 0xFFFFu) return;
            call(rt, ctx, 0x08C19C20u, {0x08D68A0Cu, 0x08CB5344u});
            call(rt, ctx, 0x08B28DCCu, {0x08D689E4u});
            tail_call(ctx, 0x08C19CECu, {0x08D689D0u, 0x08CB5354u, 0u});
            return;
        }
        if (mode != 0u) return;
        give(ctx, 0xFFFFu);
        if (argument_value != 0xFFFFu) return;
        call(rt, ctx, 0x08C19DB8u, {0x08D689D0u});
        call(rt, ctx, 0x08B28DC4u, {0x08D689E4u});
        tail_call(ctx, 0x08C19C60u, {0x08D68A0Cu});
        return;
    }
}

// Copies up to count (a2) 16-bit items from the stream state seeded with source (a1) into dst (a0) via
// 0x08B1AE1C(&state, 1); a zero item is stored and ends the copy. Returns 0 when a zero item ended it, dst otherwise.
void func_08B1AEAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    s32 remaining = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), source);
    u32 at = dst;
    while (remaining > 0) {
        --remaining;
        const u32 item = call(rt, ctx, 0x08B1AE1Cu, {frame.at(0u), 1u}) & 0xFFFFu;
        put16(rt, at, item);
        at += 2u;
        if (item == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, dst);
}

// Reads a record at a0 (s16 at +0, bytes at +2 and +3) and tail-calls 0x08B1B2F4 with them.
void func_08B1B40C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    tail_call(ctx, 0x08B1B2F4u, {static_cast<u32>(s16_at(rt, record)), u8_at(rt, record + 2u), u8_at(rt, record + 3u)});
}

// Reads three bytes at a0 and tail-calls 0x08B1B5E0 with them.
void func_08B1B60C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    tail_call(ctx, 0x08B1B5E0u, {u8_at(rt, record), u8_at(rt, record + 1u), u8_at(rt, record + 2u)});
}

// Calls 0x08B1BE58(a1), then 0x08B1BAA4(self, result); returns the first result when the second is nonzero, else -1.
void func_08B1BE60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first_result = call(rt, ctx, 0x08B1BE58u, {argument(ctx, 1)});
    const u32 second_result = call(rt, ctx, 0x08B1BAA4u, {self, first_result});
    give(ctx, second_result != 0u ? first_result : 0xFFFFFFFFu);
}

// When a1 is set, stores 0x08B1BE60(self, a1) into self+8.
void func_08B1BF1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (other != 0u) {
        const u32 result = call(rt, ctx, 0x08B1BE60u, {self, other});
        put(rt, self + 8u, result);
    }
}

// Calls 0x08B28DC4(self + 0x98), then tail-calls 0x08B28DC4(self).
void func_08B1BFAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B28DC4u, {self + 0x98u});
    }
    tail_call(ctx, 0x08B28DC4u, {self});
}

} // namespace st_08B1928C
} // namespace gt::game

GT_DECOMP(0x08B1928Cu, gt::game::st_08B1928C::func_08B1928C, gt::ReturnKind::Word);
GT_DECOMP(0x08B19538u, gt::game::st_08B1928C::func_08B19538, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A088u, gt::game::st_08B1928C::func_08B1A088, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A2ACu, gt::game::st_08B1928C::func_08B1A2AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A5E8u, gt::game::st_08B1928C::func_08B1A5E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A904u, gt::game::st_08B1928C::func_08B1A904, gt::ReturnKind::Word);
GT_DECOMP(0x08B1AEACu, gt::game::st_08B1928C::func_08B1AEAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1B40Cu, gt::game::st_08B1928C::func_08B1B40C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1B60Cu, gt::game::st_08B1928C::func_08B1B60C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1BE60u, gt::game::st_08B1928C::func_08B1BE60, gt::ReturnKind::Word);
GT_DECOMP(0x08B1BF1Cu, gt::game::st_08B1928C::func_08B1BF1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1BFACu, gt::game::st_08B1928C::func_08B1BFAC, gt::ReturnKind::Word);
