// Structured rewrites of functions from 08B5C3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5C3F0 {

using namespace gt::game::structured;

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
void func_08B5C3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, source);
    put(rt, destination, value);
    give(ctx, value);
    call(rt, ctx, 0x08B6085Cu, {value, 1u});
}

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
void func_08B5C450(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, source);
    put(rt, destination, value);
    give(ctx, value);
    call(rt, ctx, 0x08B6085Cu, {value, 1u});
}

// Releases the reference in `handle`: when 0x08B60804(*handle, -1) answers 1 and the target is not null, it is destroyed
// (0x08B5CC1C) and freed (tail call to 0x08B64654).
void func_08B5D34C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        target = word(rt, handle);
        if (call(rt, ctx, 0x08B60804u, {target, 0xFFFFFFFFu}) != 1u || target == 0u) return;
        call(rt, ctx, 0x08B5CC1Cu, {target});
    }
    tail_call(ctx, 0x08B64654u, {target});
}

// Tail call of 0x08B601D0(1, 0xFFFF).
void func_08B6055C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B601D0u, {1u, 0xFFFFu});
}

// Calls 0x08B7BB64(a1, a2) and reduces its signed result to (result >> 30) | (result != 0).
void func_08B60864(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B7BB64u, {argument(ctx, 1), argument(ctx, 2)});
    give(ctx, static_cast<u32>(signed_of(result) >> 30) | (result != 0u ? 1u : 0u));
}

// Creates the object at self +8 when missing (0x68 bytes, vtable 0x08CDBAD8), then fills it with its default separators,
// names and the two character tables. Returns 0x08CB5988.
void func_08B60DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 object = word(rt, self + 8u);
    if (object == 0u) {
        object = call(rt, ctx, 0x08B62344u, {0x68u});
        put8(rt, object + 0x24u, 0u);
        put8(rt, object + 0x25u, 0u);
        put(rt, object, 0x08CDBAD8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put8(rt, object + 0x64u, 0u);
        put(rt, self + 8u, object);
    }
    put8(rt, object + 0x24u, 0x2Eu);
    const u32 stored = word(rt, self + 8u);
    put(rt, object + 8u, 0x08C95DFCu);
    put8(rt, stored + 0x25u, 0x2Cu);
    put(rt, object + 0xCu, 0u);
    put8(rt, object + 0x10u, 0u);
    for (u32 i = 0u; i != 0x24u; ++i) {
        const u32 from = word(rt, 0x08CE0E10u) + i;
        const u32 target = word(rt, self + 8u);
        put8(rt, target + 0x26u + i, u8_at(rt, from));
    }
    for (u32 i = 0u; i != 0x1Au; ++i) {
        const u32 from = word(rt, 0x08CE0E14u) + i;
        const u32 target = word(rt, self + 8u);
        put8(rt, target + 0x4Au + i, u8_at(rt, from));
    }
    const u32 filled = word(rt, self + 8u);
    put(rt, filled + 0x14u, 0x08CB5980u);
    put(rt, filled + 0x20u, 5u);
    put(rt, filled + 0x18u, 4u);
    put(rt, filled + 0x1Cu, 0x08CB5988u);
    give(ctx, 0x08CB5988u);
}

// (state, value): when 0x08B61534(state) is idle and value is set, waits on 0x08B61974(state) (retrying while the error word
// of 0x08B77D40 reads 4) and publishes value at state +0 with a zero byte at +4. Returns state on success, else 0.
void func_08B6197C(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08B61534u, {state, value}) != 0u || value == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 error = call(rt, ctx, 0x08B77D40u);
    put(rt, error, 0u);
    while (call(rt, ctx, 0x08B61974u, {state}) != 0u) {
        if (word(rt, call(rt, ctx, 0x08B77D40u)) != 4u) {
            give(ctx, 0u);
            return;
        }
    }
    put(rt, state, value);
    put8(rt, state + 4u, 0u);
    give(ctx, state);
}

} // namespace st_08B5C3F0
} // namespace gt::game

GT_DECOMP(0x08B5C3F0u, gt::game::st_08B5C3F0::func_08B5C3F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B5C450u, gt::game::st_08B5C3F0::func_08B5C450, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D34Cu, gt::game::st_08B5C3F0::func_08B5D34C, gt::ReturnKind::Word);
GT_DECOMP(0x08B6055Cu, gt::game::st_08B5C3F0::func_08B6055C, gt::ReturnKind::Word);
GT_DECOMP(0x08B60864u, gt::game::st_08B5C3F0::func_08B60864, gt::ReturnKind::Word);
GT_DECOMP(0x08B60DB8u, gt::game::st_08B5C3F0::func_08B60DB8, gt::ReturnKind::Word);
GT_DECOMP(0x08B6197Cu, gt::game::st_08B5C3F0::func_08B6197C, gt::ReturnKind::Word);
