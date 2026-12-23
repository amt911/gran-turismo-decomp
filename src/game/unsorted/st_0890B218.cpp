// Structured rewrites of functions from 0890B218 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890B218 {

using namespace gt::game::structured;

namespace {

// Builds the 0x18-byte settings object and writes it to out[0]; out[1] gets the address of the guarded static at 0x08D769D8,
// which the first caller through the guard byte at 0x08D769D0 initialises.
static void make_settings_746(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D769D0u, shared_static = 0x08D769D8u;
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 settings = call(rt, ctx, 0x08B62344u, {0x18u});
    put8(rt, settings + 4u, 1u);
    put(rt, settings, 0u);
    put(rt, settings + 0x14u, 0x3CBF258Cu);
    put(rt, settings + 8u, 0x08CC57B0u);
    put(rt, settings + 0xCu, 0x40333333u);   // 2.8f
    put(rt, settings + 0x10u, 0x461C4000u);  // 10000.0f
    put(rt, out, settings);
    const s32 initialised = s8_at(rt, guard);
    give(ctx, static_cast<u32>(initialised));
    if (initialised == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, shared_static, 0x08CC5660u);
        give(ctx, 0x08CC5660u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, out + 4u, shared_static);
}

// Runs 0x08910C84 on the object, then releases the shared pointers of its 8-byte slots from +0x18 down to +0x10
// (control block at +4 of each slot).
static void release_slots_746(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = object + 0x10u;
    u32 slot = object + 0x18u;
    call(rt, ctx, 0x08910C84u, {object});
    if (first == 0u) return;
    while (slot != first) {
        slot -= 8u;
        release_block(rt, ctx, word(rt, slot + 4u));
    }
}

} // namespace

// Creates the default settings object for out (a0): out[0] = the object, out[1] = the address of the guarded static.
void func_0890B218(Runtime &rt, AllegrexContext &ctx) {
    make_settings_746(rt, ctx);
}

// Creates the default settings object for out (a0): out[0] = the object, out[1] = the address of the guarded static.
void func_0890B2F4(Runtime &rt, AllegrexContext &ctx) {
    make_settings_746(rt, ctx);
}

// Forwards to 0x0890B504 with (1, 0xFFFF).
void func_0890B554(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0890B504u, {1u, 0xFFFFu});
}

// Forwards to 0x0890B504 with (0, 0xFFFF).
void func_0890B560(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0890B504u, {0u, 0xFFFFu});
}

// Forwards its two arguments to 0x0890E41C with a third argument of 0.
void func_0890E75C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0890E41Cu, {argument(ctx, 0), argument(ctx, 1), 0u});
}

// Forwards to 0x0890E764 with (1, 0xFFFF).
void func_0890E7D0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0890E764u, {1u, 0xFFFFu});
}

// If object (a0) holds something at +8, passes it to 0x08ABC584, clears the shared pointer at +0/+4 and releases it;
// the final destroy (virtual +0xC) is a tail call.
void func_0890EFC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 held = word(rt, object + 8u);
        if (held == 0u) return;
        put(rt, object + 8u, 0u);
        call(rt, ctx, 0x08ABC584u, {held});
        block = word(rt, object + 4u);
        put(rt, object, 0u);
        put(rt, object + 4u, 0u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 vtable = word(rt, block);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0xCu), {block});
}

// Empties the object (a0) through 0x08910C84 and releases the shared pointers of its slots.
void func_08910D2C(Runtime &rt, AllegrexContext &ctx) {
    release_slots_746(rt, ctx);
}

// Empties the object (a0) through 0x08910C84 and releases the shared pointers of its slots.
void func_08910DF4(Runtime &rt, AllegrexContext &ctx) {
    release_slots_746(rt, ctx);
}

// Smoother step on a0: {value, last, output, previous output, factor, step count}. The first two steps copy the value;
// later ones blend from the last value by the factor. The step count saturates at 2.
void func_08911044(Runtime &rt, AllegrexContext &ctx) {
    const u32 smoother = argument(ctx, 0);
    const u32 steps = u8_at(rt, smoother + 0x14u);
    const u32 value = word(rt, smoother);
    if (steps < 2u) {
        put(rt, smoother + 8u, value);
        put(rt, smoother + 0xCu, value);
    } else {
        const float last = float_at(rt, smoother + 4u);
        const float factor = float_at(rt, smoother + 0x10u);
        const u32 output = word(rt, smoother + 8u);
        put(rt, smoother + 0xCu, output);
        put_float(rt, smoother + 8u, last + psp_mul(float_of(value) - last, factor));
    }
    put(rt, smoother + 4u, value);
    const u32 next = steps + 1u;
    put8(rt, smoother + 0x14u, next < 3u ? next : 2u);
}

// Forwards to 0x089112C8 with (0, 0xFFFF).
void func_0891152C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089112C8u, {0u, 0xFFFFu});
}

// Forwards to 0x089112C8 with (1, 0xFFFF).
void func_08911538(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089112C8u, {1u, 0xFFFFu});
}

} // namespace st_0890B218
} // namespace gt::game

GT_DECOMP(0x0890B218u, gt::game::st_0890B218::func_0890B218, gt::ReturnKind::Word);
GT_DECOMP(0x0890B2F4u, gt::game::st_0890B218::func_0890B2F4, gt::ReturnKind::Word);
GT_DECOMP(0x0890B554u, gt::game::st_0890B218::func_0890B554, gt::ReturnKind::Word);
GT_DECOMP(0x0890B560u, gt::game::st_0890B218::func_0890B560, gt::ReturnKind::Word);
GT_DECOMP(0x0890E75Cu, gt::game::st_0890B218::func_0890E75C, gt::ReturnKind::Word);
GT_DECOMP(0x0890E7D0u, gt::game::st_0890B218::func_0890E7D0, gt::ReturnKind::Word);
GT_DECOMP(0x0890EFC0u, gt::game::st_0890B218::func_0890EFC0, gt::ReturnKind::Word);
GT_DECOMP(0x08910D2Cu, gt::game::st_0890B218::func_08910D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08910DF4u, gt::game::st_0890B218::func_08910DF4, gt::ReturnKind::Word);
GT_DECOMP(0x08911044u, gt::game::st_0890B218::func_08911044, gt::ReturnKind::Void);
GT_DECOMP(0x0891152Cu, gt::game::st_0890B218::func_0891152C, gt::ReturnKind::Word);
GT_DECOMP(0x08911538u, gt::game::st_0890B218::func_08911538, gt::ReturnKind::Word);
