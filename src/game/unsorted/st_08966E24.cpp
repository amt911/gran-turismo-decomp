// Structured rewrites of functions from 08966E24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08966E24 {

using namespace gt::game::structured;

// Copies the float at *first into object+0 and the float at *second into object+4 (object = this[0x80]) when each differs from
// what is there (NaN differs), setting bit 2 of this[0xE4]; a null pointer skips its float. Returns 0 when func_08966174(this) is 0,
// else the object pointer or the last flag word.
void func_08966E24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    if (call(rt, ctx, 0x08966174u, {self}) == 0u) return;
    if (first != 0u) {
        const u32 object = word(rt, self + 0x80u);
        give(ctx, object);
        const float value = float_at(rt, first);
        if (!(float_at(rt, object) == value)) {
            put_float(rt, object, value);
            const u32 flags = word(rt, self + 0xE4u) | 4u;
            give(ctx, flags);
            put(rt, self + 0xE4u, flags);
        }
    }
    if (second == 0u) return;
    const u32 object = word(rt, self + 0x80u);
    give(ctx, object);
    const float value = float_at(rt, second);
    if (float_at(rt, object + 4u) == value) return;
    put_float(rt, object + 4u, value);
    const u32 flags = word(rt, self + 0xE4u) | 4u;
    give(ctx, flags);
    put(rt, self + 0xE4u, flags);
}

// Returns 1 when func_08966174(this) is non-zero and the word at word(this+0x80)+0x30 has bit 0x400 set; else 0.
void func_0896716C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}});
    if (call(rt, ctx, 0x08966174u, {self}) != 0u) {
        const u32 object = word(rt, self + 0x80u);
        if ((word(rt, object + 0x30u) & 0x400u) != 0u) {
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Returns 1 when func_08966174(this) is non-zero and the word at word(this+0x80)+0x30 has bit 0x800 set; else 0.
void func_089671B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}});
    if (call(rt, ctx, 0x08966174u, {self}) != 0u) {
        const u32 object = word(rt, self + 0x80u);
        if ((word(rt, object + 0x30u) & 0x800u) != 0u) {
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Tail call to 0x089675C8(1, 0xFFFF).
void func_0896852C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089675C8u, {1u, 0xFFFFu});
}

// Tail call to 0x089675C8(0, 0xFFFF).
void func_08968538(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089675C8u, {0u, 0xFFFFu});
}

// Calls func_08965DDC(this, flag & 0xFF) (twice when bit 12 of this[0xE0] is set), then follows the chain func_08965CE0 returns while non-null.
void func_089687D8(Runtime &rt, AllegrexContext &ctx) {
    u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    for (;;) {
        u32 next = 0u;
        {
            GuestFrame frame(ctx, 0x10u);
            Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
            call(rt, ctx, 0x08965DDCu, {self, flag});
            if ((word(rt, self + 0xE0u) & 0x1000u) == 0u) return;
            call(rt, ctx, 0x08965DDCu, {self, flag});
            next = call(rt, ctx, 0x08965CE0u, {self});
        }
        if (next == 0u) return;
        self = next;
    }
}

// Calls func_08966050(this, flag & 0xFF), then follows the chain func_08965CE0 returns while bit 12 of this[0xE0] is set.
void func_08968850(Runtime &rt, AllegrexContext &ctx) {
    u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    for (;;) {
        u32 next = 0u;
        {
            GuestFrame frame(ctx, 0x10u);
            Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
            call(rt, ctx, 0x08966050u, {self, flag});
            if ((word(rt, self + 0xE0u) & 0x1000u) == 0u) return;
            next = call(rt, ctx, 0x08965CE0u, {self});
        }
        if (next == 0u) return;
        self = next;
    }
}

// count 1: fetches a block at sp+4 (0x08969244), calls 0x08A0FD80(sp, holder), calls block->vtable[0x1C8/4](block, 0, sp), destroys both slots.
// count 2: fills three slots (0x08969244; 0x089AB370(holder); 0x08A0FD80(holder+4)) and calls the virtual with
// (block, slot1, slot2), destroying them in reverse.
// Any other count does nothing and returns 2.
void func_08969658(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    if (count == 1u) {
        call(rt, ctx, 0x08969244u, {frame.at(0x4u)});
        call(rt, ctx, 0x08A0FD80u, {frame.at(0x0u), holder});
        const u32 block = word(rt, frame.at(0x4u));
        if (block == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
        call_virtual(rt, ctx, block, 0x1C8u, {block, 0u, word(rt, frame.at(0x0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x4u)});
        return;
    }
    give(ctx, 2u);
    if (count != 2u) return;
    call(rt, ctx, 0x08969244u, {frame.at(0x0u)});
    call(rt, ctx, 0x089AB370u, {frame.at(0x4u), holder});
    call(rt, ctx, 0x08A0FD80u, {frame.at(0x8u), holder + 4u});
    const u32 block = word(rt, frame.at(0x0u));
    if (block == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
    call_virtual(rt, ctx, block, 0x1C8u, {block, word(rt, frame.at(0x4u)), word(rt, frame.at(0x8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x8u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x0u)});
}

// Returns when the word at 0x08BE9C08()->+0x14 is non-zero; otherwise tail-calls 0x089BCC58(this).
void func_0896BA38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}});
        const u32 object = call(rt, ctx, 0x08BE9C08u);
        if (word(rt, object + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089BCC58u, {self});
}

// Tail call to 0x0896C088(word at 0x08CF3A78), leaving v0 = 0x08CF0000 for the callee.
void func_0896D650(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    (void)rt;
    tail_call(ctx, 0x0896C088u, {word(rt, 0x08CF3A78u)});
}

// Tail call to 0x08973CD0(1, 0xFFFF).
void func_08973D20(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08973CD0u, {1u, 0xFFFFu});
}

} // namespace st_08966E24
} // namespace gt::game

GT_DECOMP(0x08966E24u, gt::game::st_08966E24::func_08966E24, gt::ReturnKind::Word);
GT_DECOMP(0x0896716Cu, gt::game::st_08966E24::func_0896716C, gt::ReturnKind::Word);
GT_DECOMP(0x089671B4u, gt::game::st_08966E24::func_089671B4, gt::ReturnKind::Word);
GT_DECOMP(0x0896852Cu, gt::game::st_08966E24::func_0896852C, gt::ReturnKind::Word);
GT_DECOMP(0x08968538u, gt::game::st_08966E24::func_08968538, gt::ReturnKind::Word);
GT_DECOMP(0x089687D8u, gt::game::st_08966E24::func_089687D8, gt::ReturnKind::Void);
GT_DECOMP(0x08968850u, gt::game::st_08966E24::func_08968850, gt::ReturnKind::Void);
GT_DECOMP(0x08969658u, gt::game::st_08966E24::func_08969658, gt::ReturnKind::Word);
GT_DECOMP(0x0896BA38u, gt::game::st_08966E24::func_0896BA38, gt::ReturnKind::Word);
GT_DECOMP(0x0896D650u, gt::game::st_08966E24::func_0896D650, gt::ReturnKind::Word);
GT_DECOMP(0x08973D20u, gt::game::st_08966E24::func_08973D20, gt::ReturnKind::Word);
