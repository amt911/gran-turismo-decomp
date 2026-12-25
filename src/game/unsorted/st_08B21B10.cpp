// Structured rewrites of functions from 08B21B10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B21B10 {

using namespace gt::game::structured;

// (mode, arg): mode 1 with arg 0xFFFF calls 0x08B21CA4(0) and tail-calls 0x08B21928(0x08D68B74); mode 0 with arg 0xFFFF tail-calls
// 0x08B219D0(0x08D68B74); otherwise returns 0xFFFF for modes 0/1 and 1 for the rest.
void func_08B21B10(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    if (mode == 1u) {
        give(ctx, 0xFFFFu);
        if (arg != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08B21CA4u, {0u});
        }
        tail_call(ctx, 0x08B21928u, {0x08D68B74u});
        return;
    }
    if (mode != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0xFFFFu);
    if (arg != 0xFFFFu) return;
    {
        GuestFrame frame(ctx, 0x10u);
    }
    tail_call(ctx, 0x08B219D0u, {0x08D68B74u});
}

// (self): stores self+4 at self+0xF0, calls 0x08B21C64 with self, then stores the result at self+0xF4.
void func_08B21C74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 0xF0u, self + 4u);
    call(rt, ctx, 0x08B21C64u, {self});
    put(rt, self + 0xF4u, given(ctx));
}

// (): zero-fills the 0x08D68B7C record via 0x08B215B8(rec, 0, 0, 0, 0) and tail-calls 0x08B21C74(rec).
void func_08B21CA4(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B215B8u, {0x08D68B7Cu, 0u, 0u, 0u, 0u});
    }
    tail_call(ctx, 0x08B21C74u, {0x08D68B7Cu});
}

// (self): sets the vtable 0x08CD9538, calls 0x08B2235C(child) when word(self+0x30) is set (a1 = self), then 0x08C4FB20(self+0x40),
// 0x08B28DC4(self+4), and tail-calls 0x08B64654(self).
void func_08B22414(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 child = word(rt, self + 0x30u);
    put(rt, self, 0x08CD9538u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (child != 0u) call(rt, ctx, 0x08B2235Cu, {child, self});
        call(rt, ctx, 0x08C4FB20u, {self + 0x40u, self});
        call(rt, ctx, 0x08B28DC4u, {self + 4u, self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// (self): sets the vtable 0x08CD9538, calls 0x08B2235C(child) when word(self+0x30) is set (a1 = self), then 0x08C4FB20(self+0x40),
// and tail-calls 0x08B28DC4(self+4).
void func_08B2246C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 child = word(rt, self + 0x30u);
    put(rt, self, 0x08CD9538u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (child != 0u) call(rt, ctx, 0x08B2235Cu, {child, self});
        call(rt, ctx, 0x08C4FB20u, {self + 0x40u, self});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 4u});
}

// (self): sets the vtable 0x08CD9538, calls 0x08B2235C(child) when word(self+0x30) is set (a1 = self), then 0x08C4FB20(self+0x40),
// and tail-calls 0x08B28DC4(self+4).
void func_08B224BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 child = word(rt, self + 0x30u);
    put(rt, self, 0x08CD9538u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (child != 0u) call(rt, ctx, 0x08B2235Cu, {child, self});
        call(rt, ctx, 0x08C4FB20u, {self + 0x40u, self});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 4u});
}

// (value): locks the heap, calls 0x08B2E05C() and walks the list at word(0x08D68C90) calling 0x08B23DA8(node->obj, value, v0, v1)
// until one answers non-zero (1), otherwise 0; unlocks the heap and returns that answer.
void func_08B23E50(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {0x08D68C98u});
        call(rt, ctx, 0x08B2E05Cu, {});
        const u32 answer_v0 = given(ctx);
        const u32 answer_v1 = given_high(ctx);
        u32 answer = 0u;
        for (u32 node = word(rt, 0x08D68C90u); node != 0u; node = word(rt, node + 0x8u)) {
            call(rt, ctx, 0x08B23DA8u, {word(rt, node), value, answer_v0, answer_v1});
            if (given(ctx) != 0u) {
                answer = 1u;
                break;
            }
        }
        call(rt, ctx, guest::heap_unlock, {0x08D68C98u});
        give(ctx, answer);
    }
}

// (self): sets the vtable 0x08CD9600, calls 0x08B28BE0(self+0x70), 0x08B28BE0(self+0x44), 0x08B28DC4(self+0x1C), 0x08B24A0C(self),
// then tail-calls 0x08B64654(self).
void func_08B241E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, 0x08CD9600u);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B28BE0u, {self + 0x70u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x44u});
        call(rt, ctx, 0x08B28DC4u, {self + 0x1Cu});
        call(rt, ctx, 0x08B24A0Cu, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// (self, amount): locks self+0x1C, calls 0x08B24A60(self, amount) when amount is non-zero, unlocks, computes
// remaining = word(self+0x18) - word(self+0xC) and tail-calls 0x08B28C74(self+0x70) when remaining is non-zero.
void func_08B246F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 amount = argument(ctx, 1);
    const u32 lock = self + 0x1Cu;
    u32 remaining;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (amount != 0u) call(rt, ctx, 0x08B24A60u, {self, amount});
        const u32 total = word(rt, self + 0x18u);
        const u32 used = word(rt, self + 0xCu);
        call(rt, ctx, guest::heap_unlock, {lock});
        remaining = total - used;
    }
    if (remaining != 0u) tail_call(ctx, 0x08B28C74u, {self + 0x70u});
}

} // namespace st_08B21B10
} // namespace gt::game

GT_DECOMP(0x08B21B10u, gt::game::st_08B21B10::func_08B21B10, gt::ReturnKind::Word);
GT_DECOMP(0x08B21C74u, gt::game::st_08B21B10::func_08B21C74, gt::ReturnKind::Word);
GT_DECOMP(0x08B21CA4u, gt::game::st_08B21B10::func_08B21CA4, gt::ReturnKind::Word);
GT_DECOMP(0x08B22414u, gt::game::st_08B21B10::func_08B22414, gt::ReturnKind::Word);
GT_DECOMP(0x08B2246Cu, gt::game::st_08B21B10::func_08B2246C, gt::ReturnKind::Word);
GT_DECOMP(0x08B224BCu, gt::game::st_08B21B10::func_08B224BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B23E50u, gt::game::st_08B21B10::func_08B23E50, gt::ReturnKind::Word);
GT_DECOMP(0x08B241E8u, gt::game::st_08B21B10::func_08B241E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B246F4u, gt::game::st_08B21B10::func_08B246F4, gt::ReturnKind::Word);
