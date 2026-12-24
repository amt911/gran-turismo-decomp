// Structured rewrites of functions from 08B15524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B15524 {

using namespace gt::game::structured;

// Tail call to 0x08B154D4 with first = 0 and second = 0xFFFF.
void func_08B15524(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B154D4u, {0u, 0xFFFFu});
}

// Feeds `size` bytes of `self` to 0x08B0C650 in chunks of at most 0x800, each as a {0x08D50900, chunk} record on the stack.
// Stops at the first negative answer; returns that answer, or 0 when size is zero.
void func_08B158BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 remaining = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        give(ctx, 0u);
        if (remaining == 0u) return;
        while (true) {
            const u32 chunk = remaining < 0x801u ? remaining : 0x800u;
            remaining -= chunk;
            put(rt, frame.at(0u), 0x08D50900u);
            put(rt, frame.at(4u), chunk);
            const u32 answer = call(rt, ctx, 0x08B0C650u, {self, frame.at(0u)});
            if (signed_of(answer) < 0) break;
            if (remaining == 0u) break;
        }
    }
}

// Initialises the fields of the object at a0: +0x54 = a0+0xF8, two function pointers at +0x6C and +0x74, zeros at +0x70 and +0x78.
void func_08B15A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x54u, object + 0xF8u);
    put(rt, object + 0x6Cu, 0x08B10588u);
    put(rt, object + 0x74u, 0x08B10590u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x70u, 0u);
    give(ctx, 0x08B10588u);
}

// Tail call to 0x08B15B20 with first = 1 and second = 0xFFFF.
void func_08B15B80(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B15B20u, {1u, 0xFFFFu});
}

// Tail call to 0x08B15B20 with first = 0 and second = 0xFFFF.
void func_08B15B8C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B15B20u, {0u, 0xFFFFu});
}

// Builds a value from `object` (vtable slots +0xA0 and +0xB0) through 0x08B17A98, stores it at target+0xA8, then tail-calls
// 0x08B17AA8(created).
void func_08B16C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    u32 created;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        created = call_virtual(rt, ctx, object, 0xA0u, {object});
        const u32 converted = call(rt, ctx, 0x08B17A98u, {created});
        put(rt, target + 0xA8u, call_virtual(rt, ctx, object, 0xB0u, {object, converted}));
    }
    tail_call(ctx, 0x08B17AA8u, {created});
}

// Sets the vtable at +0 of `object`, resets six sub-objects at +0x18D4..+0x19B0, then tail-calls 0x08B64654(object).
void func_08B171D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(rt, object, 0x08CD91A0u);
        call(rt, ctx, 0x08B28BE0u, {object + 0x19B0u});
        call(rt, ctx, 0x08B28BE0u, {object + 0x1984u});
        call(rt, ctx, 0x08B28BE0u, {object + 0x1958u});
        call(rt, ctx, 0x08B28BE0u, {object + 0x192Cu});
        call(rt, ctx, 0x08B28BE0u, {object + 0x1900u});
        call(rt, ctx, 0x08B28BE0u, {object + 0x18D4u});
        call(rt, ctx, 0x08B17FD8u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Tail call to 0x08B17698 with first = 0 and second = 0xFFFF.
void func_08B1772C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B17698u, {0u, 0xFFFFu});
}

// Tail call to 0x08B17698 with first = 1 and second = 0xFFFF.
void func_08B17738(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B17698u, {1u, 0xFFFFu});
}

// Forwards the object at a1+0x50 to 0x08B17AB8 when there is one; returns the object (0 if absent).
void func_08B17AC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 1) + 0x50u);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x08B17AB8u, {object});
}

// Tail call to 0x08B17D00 with first = 0 and second = 0xFFFF.
void func_08B17DB4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B17D00u, {0u, 0xFFFFu});
}

// Tail call to 0x08B17D00 with first = 1 and second = 0xFFFF.
void func_08B17DC0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B17D00u, {1u, 0xFFFFu});
}

} // namespace st_08B15524
} // namespace gt::game

GT_DECOMP(0x08B15524u, gt::game::st_08B15524::func_08B15524, gt::ReturnKind::Word);
GT_DECOMP(0x08B158BCu, gt::game::st_08B15524::func_08B158BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B15A6Cu, gt::game::st_08B15524::func_08B15A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08B15B80u, gt::game::st_08B15524::func_08B15B80, gt::ReturnKind::Word);
GT_DECOMP(0x08B15B8Cu, gt::game::st_08B15524::func_08B15B8C, gt::ReturnKind::Word);
GT_DECOMP(0x08B16C5Cu, gt::game::st_08B15524::func_08B16C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08B171D8u, gt::game::st_08B15524::func_08B171D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1772Cu, gt::game::st_08B15524::func_08B1772C, gt::ReturnKind::Word);
GT_DECOMP(0x08B17738u, gt::game::st_08B15524::func_08B17738, gt::ReturnKind::Word);
GT_DECOMP(0x08B17AC8u, gt::game::st_08B15524::func_08B17AC8, gt::ReturnKind::Word);
GT_DECOMP(0x08B17DB4u, gt::game::st_08B15524::func_08B17DB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B17DC0u, gt::game::st_08B15524::func_08B17DC0, gt::ReturnKind::Word);
