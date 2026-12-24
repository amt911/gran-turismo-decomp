// Structured rewrites of functions from 08ABB7B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABB7B8 {

using namespace gt::game::structured;

namespace {

// Tail call of the virtual function at `slot` of *holder, as (object, holder, the caller's second argument, last).
// A null holder leaves v0 alone, a null object gives 0.
static void forward_to_object_605(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 last) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (holder == 0u) return;
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + slot), {object, holder, value, last});
}

} // namespace

// Forwards to virtual +0x60 of the object *a0 as (object, a0, a1, a2).
void func_08ABB7B8(Runtime &rt, AllegrexContext &ctx) {
    forward_to_object_605(rt, ctx, 0x60u, argument(ctx, 2));
}

// Forwards to virtual +0x64 of the object *a0 as (object, a0, a1, a2).
void func_08ABB7F0(Runtime &rt, AllegrexContext &ctx) {
    forward_to_object_605(rt, ctx, 0x64u, argument(ctx, 2));
}

// Forwards to virtual +0x68 of the object *a0 as (object, a0, a1, a2).
void func_08ABB828(Runtime &rt, AllegrexContext &ctx) {
    forward_to_object_605(rt, ctx, 0x68u, argument(ctx, 2));
}

// Tail call of virtual +0x30 of the object *a0; the address 0x08C905F4 when a0 or the object is null.
void func_08ABBB60(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    if (holder != 0u) {
        const u32 object = word(rt, holder);
        if (object != 0u) {
            const u32 table = word(rt, object);
            give(ctx, table);
            tail_call(ctx, word(rt, table + 0x30u), {object});
            return;
        }
    }
    give(ctx, 0x08C905F4u);
}

// Forwards to virtual +0x5C of the object *a0 as (object, a0, a1, a2).
void func_08ABC064(Runtime &rt, AllegrexContext &ctx) {
    forward_to_object_605(rt, ctx, 0x5Cu, argument(ctx, 2));
}

// Forwards to virtual +0x60 of the object *a0 as (object, a0, a1, a2).
void func_08ABC09C(Runtime &rt, AllegrexContext &ctx) {
    forward_to_object_605(rt, ctx, 0x60u, argument(ctx, 2));
}

// Forwards to virtual +0x64 of the object *a0 as (object, a0, a1, a2).
void func_08ABC0D4(Runtime &rt, AllegrexContext &ctx) {
    forward_to_object_605(rt, ctx, 0x64u, argument(ctx, 2));
}

// Forwards to virtual +0x1C of the object *a0 as (object, a0, a1, the low byte of a2).
// Returns 0 when a0 or the object is null.
void func_08ABC958(Runtime &rt, AllegrexContext &ctx) {
    if (argument(ctx, 0) == 0u) {
        give(ctx, 0u);
        return;
    }
    forward_to_object_605(rt, ctx, 0x1Cu, argument(ctx, 2) & 0xFFu);
}

// Forwards to virtual +0x18 of the object *a0 as (object, a0, a1, a2, the low byte of a3).
// Returns 0 when a0 or the object is null.
void func_08ABC990(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 object = holder != 0u ? word(rt, holder) : 0u;
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x18u), {object, holder, first, second, flag});
}

// Forwards to virtual +0x30 of the object *a0 as (object, a0, a1, a2, the low byte of a3).
// Returns 0 when a0 or the object is null.
void func_08ABC9D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 object = holder != 0u ? word(rt, holder) : 0u;
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x30u), {object, holder, first, second, flag});
}

// Forwards to virtual +0x34 of the object *a0 as (object, a0, a1, the low byte of a2).
// Returns 0 when a0 or the object is null.
void func_08ABCA10(Runtime &rt, AllegrexContext &ctx) {
    if (argument(ctx, 0) == 0u) {
        give(ctx, 0u);
        return;
    }
    forward_to_object_605(rt, ctx, 0x34u, argument(ctx, 2) & 0xFFu);
}

// Forwards to virtual +0x20 of the object *a0 as (object, a0, a1, a2).
void func_08ABCBB4(Runtime &rt, AllegrexContext &ctx) {
    forward_to_object_605(rt, ctx, 0x20u, argument(ctx, 2));
}

} // namespace st_08ABB7B8
} // namespace gt::game

GT_DECOMP(0x08ABB7B8u, gt::game::st_08ABB7B8::func_08ABB7B8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABB7F0u, gt::game::st_08ABB7B8::func_08ABB7F0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABB828u, gt::game::st_08ABB7B8::func_08ABB828, gt::ReturnKind::Word);
GT_DECOMP(0x08ABBB60u, gt::game::st_08ABB7B8::func_08ABBB60, gt::ReturnKind::Word);
GT_DECOMP(0x08ABC064u, gt::game::st_08ABB7B8::func_08ABC064, gt::ReturnKind::Word);
GT_DECOMP(0x08ABC09Cu, gt::game::st_08ABB7B8::func_08ABC09C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABC0D4u, gt::game::st_08ABB7B8::func_08ABC0D4, gt::ReturnKind::Word);
GT_DECOMP(0x08ABC958u, gt::game::st_08ABB7B8::func_08ABC958, gt::ReturnKind::Word);
GT_DECOMP(0x08ABC990u, gt::game::st_08ABB7B8::func_08ABC990, gt::ReturnKind::Word);
GT_DECOMP(0x08ABC9D0u, gt::game::st_08ABB7B8::func_08ABC9D0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABCA10u, gt::game::st_08ABB7B8::func_08ABCA10, gt::ReturnKind::Word);
GT_DECOMP(0x08ABCBB4u, gt::game::st_08ABB7B8::func_08ABCBB4, gt::ReturnKind::Word);
