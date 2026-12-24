// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C46A5C {

using namespace gt::game::structured;

// Releases the members of the object at a1: the handles at +0xB8, +0xBC, +0xC0 and +0xB4 through their virtual slot +4, the
// ones at +0x104, +0x108, +0x10C through 0x08B64654, then 0x08B44818(+0x9770), 0x08B2FF20(+0x120), 0x08B088AC(+0x100), and
// finishes by tail-calling 0x08B64654(object). A null object returns untouched.
void func_08C4C6A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) return;
        for (const u32 offset : {0xB8u, 0xBCu, 0xC0u, 0xB4u}) {
            const u32 handle = word(rt, object + offset);
            if (handle == 0u) continue;
            call_virtual(rt, ctx, handle, 4u, {handle});
            put(rt, object + offset, 0u);
        }
        for (const u32 offset : {0x104u, 0x108u, 0x10Cu}) {
            const u32 handle = word(rt, object + offset);
            if (handle == 0u) continue;
            call(rt, ctx, 0x08B64654u, {handle});
            put(rt, object + offset, 0u);
        }
        call(rt, ctx, 0x08B44818u, {object + 0x9770u});
        call(rt, ctx, 0x08B2FF20u, {object + 0x120u});
        call(rt, ctx, 0x08B088ACu, {object + 0x100u});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Reinitialises the object at a0: stores the 0x08CD93D8 vtable, calls 0x08C4F124(+8, +0xC, sp), frees +8 with guest::free
// when set, then stores the 0x08CD9428 vtable and returns it.
void func_08C4F9A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD93D8u);
    call(rt, ctx, 0x08C4F124u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 owned = word(rt, self + 8u);
    if (owned != 0u) call(rt, ctx, guest::free, {owned});
    put(rt, self, 0x08CD9428u);
    give(ctx, 0x08CD9428u);
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
void func_08C5068C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            const u32 count = word(rt, owner + 4u) - 1u;
            put(rt, owner + 4u, count);
            give(ctx, count);
            if (count == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
        }
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
void func_08C506E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            const u32 count = word(rt, owner + 4u) - 1u;
            put(rt, owner + 4u, count);
            give(ctx, count);
            if (count == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
        }
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
void func_08C50C70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            const u32 count = word(rt, owner + 4u) - 1u;
            put(rt, owner + 4u, count);
            give(ctx, count);
            if (count == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
        }
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Stores the vtable 0x08CDA8F8 at a0; when the +4 owner of a0 is set, decrements the owner's count at +4 and, if it reaches
// zero, tail-calls the owner's virtual slot +4 with the owner. v0 = 0x08CDA8F8 or the new count.
void func_08C50CCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = word(rt, self + 4u);
    put(rt, self, 0x08CDA8F8u);
    give(ctx, 0x08CDA8F8u);
    if (owner == 0u) return;
    const u32 count = word(rt, owner + 4u) - 1u;
    put(rt, owner + 4u, count);
    give(ctx, count);
    if (count != 0u) return;
    const u32 destructor = word(rt, word(rt, owner) + 4u);
    tail_call(ctx, destructor, {owner});
}

// Stores the vtable 0x08CDA8F8 at a0; when the +4 owner of a0 is set, decrements the owner's count at +4 and, if it reaches
// zero, tail-calls the owner's virtual slot +4 with the owner. v0 = 0x08CDA8F8 or the new count.
void func_08C50D0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = word(rt, self + 4u);
    put(rt, self, 0x08CDA8F8u);
    give(ctx, 0x08CDA8F8u);
    if (owner == 0u) return;
    const u32 count = word(rt, owner + 4u) - 1u;
    put(rt, owner + 4u, count);
    give(ctx, count);
    if (count != 0u) return;
    const u32 destructor = word(rt, word(rt, owner) + 4u);
    tail_call(ctx, destructor, {owner});
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
void func_08C50D4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 4u);
        put(rt, self, 0x08CDA8F8u);
        if (owner != 0u) {
            const u32 count = word(rt, owner + 4u) - 1u;
            put(rt, owner + 4u, count);
            give(ctx, count);
            if (count == 0u) call_virtual(rt, ctx, owner, 4u, {owner});
        }
    }
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace st_08C46A5C
} // namespace gt::game

GT_DECOMP(0x08C4C6A4u, gt::game::st_08C46A5C::func_08C4C6A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F9A8u, gt::game::st_08C46A5C::func_08C4F9A8, gt::ReturnKind::Word);
GT_DECOMP(0x08C5068Cu, gt::game::st_08C46A5C::func_08C5068C, gt::ReturnKind::Word);
GT_DECOMP(0x08C506E8u, gt::game::st_08C46A5C::func_08C506E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C50C70u, gt::game::st_08C46A5C::func_08C50C70, gt::ReturnKind::Word);
GT_DECOMP(0x08C50CCCu, gt::game::st_08C46A5C::func_08C50CCC, gt::ReturnKind::Word);
GT_DECOMP(0x08C50D0Cu, gt::game::st_08C46A5C::func_08C50D0C, gt::ReturnKind::Word);
GT_DECOMP(0x08C50D4Cu, gt::game::st_08C46A5C::func_08C50D4C, gt::ReturnKind::Word);
