// Structured rewrites of functions from 08AB9E18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB9E18 {

using namespace gt::game::structured;

// Tail-calls 0x08AB9D48 with (0, 0xFFFF).
void func_08AB9E18(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AB9D48u, {0u, 0xFFFFu});
}

// Tail-calls 0x08AB9D48 with (1, 0xFFFF).
void func_08AB9E24(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AB9D48u, {1u, 0xFFFFu});
}

// Tail-calls 0x08ABA200 with (0, 0xFFFF).
void func_08ABA24C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08ABA200u, {0u, 0xFFFFu});
}

// Tail-calls 0x08ABA200 with (1, 0xFFFF).
void func_08ABA258(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08ABA200u, {1u, 0xFFFFu});
}

// Tail-calls 0x08ABA6A4 with (1, 0xFFFF).
void func_08ABA744(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08ABA6A4u, {1u, 0xFFFFu});
}

// Tail-calls 0x08ABA6A4 with (0, 0xFFFF).
void func_08ABA750(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08ABA6A4u, {0u, 0xFFFFu});
}

// holder: if *holder is an object, tail-calls its vtable slot +0x34 with the object; otherwise returns 0.
void func_08ABB550(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    if (holder == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 vtable = word(rt, object);
    tail_call(ctx, word(rt, vtable + 0x34u), {object});
}

// Tail-calls 0x08ABB5AC with (1, 0xFFFF).
void func_08ABB5E4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08ABB5ACu, {1u, 0xFFFFu});
}

// holder: if *holder is an object, tail-calls its vtable slot +0x44 with (object, holder); otherwise returns untouched.
void func_08ABB678(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    if (holder == 0u) return;
    const u32 object = word(rt, holder);
    give(ctx, object);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    tail_call(ctx, word(rt, vtable + 0x44u), {object, holder});
}

// object: if object and *object are set, calls the virtual slot +0x18 of *object with it; returns 0 when null.
void func_08ABBAE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 inner = word(rt, object);
    if (inner == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 vtable = word(rt, inner);
    const u32 target = word(rt, vtable + 0x18u);
    give(ctx, target);
    call_pointer(rt, ctx, target, {inner});
}

// object: if object and *object are set, calls the virtual slot +0x1C of *object with it; returns 0 when null.
void func_08ABBB20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 inner = word(rt, object);
    if (inner == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 vtable = word(rt, inner);
    const u32 target = word(rt, vtable + 0x1Cu);
    give(ctx, target);
    call_pointer(rt, ctx, target, {inner});
}

// (holder, value): if *holder is an object, tail-calls its vtable slot +0x78 with (object, holder, value & 0xFF); otherwise returns untouched.
void func_08ABBEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    if (holder == 0u) return;
    const u32 object = word(rt, holder);
    give(ctx, object);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    tail_call(ctx, word(rt, vtable + 0x78u), {object, holder, value});
}

} // namespace st_08AB9E18
} // namespace gt::game

GT_DECOMP(0x08AB9E18u, gt::game::st_08AB9E18::func_08AB9E18, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9E24u, gt::game::st_08AB9E18::func_08AB9E24, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA24Cu, gt::game::st_08AB9E18::func_08ABA24C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA258u, gt::game::st_08AB9E18::func_08ABA258, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA744u, gt::game::st_08AB9E18::func_08ABA744, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA750u, gt::game::st_08AB9E18::func_08ABA750, gt::ReturnKind::Word);
GT_DECOMP(0x08ABB550u, gt::game::st_08AB9E18::func_08ABB550, gt::ReturnKind::Word);
GT_DECOMP(0x08ABB5E4u, gt::game::st_08AB9E18::func_08ABB5E4, gt::ReturnKind::Word);
GT_DECOMP(0x08ABB678u, gt::game::st_08AB9E18::func_08ABB678, gt::ReturnKind::Word);
GT_DECOMP(0x08ABBAE0u, gt::game::st_08AB9E18::func_08ABBAE0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABBB20u, gt::game::st_08AB9E18::func_08ABBB20, gt::ReturnKind::Word);
GT_DECOMP(0x08ABBEF8u, gt::game::st_08AB9E18::func_08ABBEF8, gt::ReturnKind::Word);
