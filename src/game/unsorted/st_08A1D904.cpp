// Structured rewrites of functions from 08A1D904 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1D904 {

using namespace gt::game::structured;

// Tail call to 0x08A1D728 with a0 = the word at 0x08CF6460; no arguments of its own.
void func_08A1D904(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A1D728u, {word(rt, 0x08CF6460u)});
}

// Tail call to 0x08A4D2F8 with a0 = the word at 0x08CF68E8; no arguments of its own.
void func_08A1EC0C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A4D2F8u, {word(rt, 0x08CF68E8u)});
}

// out = a0 (holder to assign), which = a1 (selector 1 or 2), source = a2 (array of object pointers). Selector 1 builds
// one value from source[0], selector 2 from source[0] and source[1] (virtual slot 0xC into temporaries, 0x08A4D2D4,
// 0x08A97A6C, assigned to out), then releases the temporaries; v0 = last release answer (2 for other selectors).
void func_08A1F5D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 which = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const auto fetch = [&](u32 pointer, u32 slot) {
        if (pointer == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
            give(ctx, 0u);
            return false;
        }
        call_virtual(rt, ctx, pointer, 0xCu, {slot, pointer});
        return true;
    };
    if (which == 1u) {
        if (!fetch(word(rt, source), frame.at(0xCu))) return;
        const u32 built = call(rt, ctx, 0x08A4D2D4u, {word(rt, 0x08CF68E8u), word(rt, frame.at(0xCu)), 0u});
        call(rt, ctx, 0x08A97A6Cu, {frame.at(8u), built});
        const u32 held = word(rt, frame.at(8u));
        if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, held});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        const u32 pointer = word(rt, frame.at(0xCu));
        const u32 block = pointer - 0xCu;
        if (block == 0x08D74FD0u) {
            give(ctx, 0x08D74FD0u);
            return;
        }
        const u32 freed = call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(freed) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {block, frame.at(2u)});
        return;
    }
    if (which != 2u) {
        give(ctx, 2u);
        return;
    }
    if (!fetch(word(rt, source), frame.at(0xCu))) return;
    if (!fetch(word(rt, source + 4u), frame.at(0x10u))) return;
    const u32 built = call(rt, ctx, 0x08A4D2D4u, {word(rt, 0x08CF68E8u), word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u))});
    call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), built});
    const u32 held = word(rt, frame.at(4u));
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, held});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    u32 pointer = word(rt, frame.at(0x10u));
    u32 last = 0x08D74FD0u;
    if (pointer - 0xCu != 0x08D74FD0u) {
        last = call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(last) <= 0) last = call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, frame.at(1u)});
    }
    pointer = word(rt, frame.at(0xCu));
    const u32 block = pointer - 0xCu;
    if (block == 0x08D74FD0u) {
        give(ctx, last);
        return;
    }
    const u32 freed = call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(freed) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
}

// Tail call to 0x08A20AE4 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A20B34(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A20AE4u, {1u, 0xFFFFu});
}

// Tail call to 0x08A21054 with a0 = the word at 0x08CF6484; no arguments of its own.
void func_08A211B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A21054u, {word(rt, 0x08CF6484u)});
}

// Constructor of self (a0): calls 0x08A76ACC(self), then stores vtable 0x08CD0808 at +0, 1.0f at +0x1C and 0 at
// +0x14 and +0x18.
void func_08A21550(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08A76ACCu, {self});
    put_float(rt, self + 0x1Cu, 1.0f);
    put(rt, self, 0x08CD0808u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    give(ctx, 0x08CD0808u);
}

// Tail call to 0x08A21634 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A21684(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A21634u, {1u, 0xFFFFu});
}

// Tail call to 0x08A21AF8 with a0 = the word at 0x08CF64A0; no arguments of its own.
void func_08A21C3C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A21AF8u, {word(rt, 0x08CF64A0u)});
}

// Tail call to 0x08A21EE4 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A21F78(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A21EE4u, {1u, 0xFFFFu});
}

// Tail call to 0x08A22E38 with a0 = the word at 0x08CF64BC; no arguments of its own.
void func_08A2310C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A22E38u, {word(rt, 0x08CF64BCu)});
}

// Tail call to 0x08A239C0 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A23A10(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A239C0u, {1u, 0xFFFFu});
}

} // namespace st_08A1D904
} // namespace gt::game

GT_DECOMP(0x08A1D904u, gt::game::st_08A1D904::func_08A1D904, gt::ReturnKind::Word);
GT_DECOMP(0x08A1EC0Cu, gt::game::st_08A1D904::func_08A1EC0C, gt::ReturnKind::Word);
GT_DECOMP(0x08A1F5D4u, gt::game::st_08A1D904::func_08A1F5D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A20B34u, gt::game::st_08A1D904::func_08A20B34, gt::ReturnKind::Word);
GT_DECOMP(0x08A211B0u, gt::game::st_08A1D904::func_08A211B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A21550u, gt::game::st_08A1D904::func_08A21550, gt::ReturnKind::Word);
GT_DECOMP(0x08A21684u, gt::game::st_08A1D904::func_08A21684, gt::ReturnKind::Word);
GT_DECOMP(0x08A21C3Cu, gt::game::st_08A1D904::func_08A21C3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A21F78u, gt::game::st_08A1D904::func_08A21F78, gt::ReturnKind::Word);
GT_DECOMP(0x08A2310Cu, gt::game::st_08A1D904::func_08A2310C, gt::ReturnKind::Word);
GT_DECOMP(0x08A23A10u, gt::game::st_08A1D904::func_08A23A10, gt::ReturnKind::Word);
