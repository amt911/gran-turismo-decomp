// Structured rewrites of functions from 08AC2910 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC2910 {

using namespace gt::game::structured;

// Stores the byte value at *out, calls 0x08AC287C(owner, out); when that returns 0, calls 0x08AC2894(owner) and stores its
// byte at *out. Returns 1 when the second call ran, else 0.
void func_08AC2910(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, out, value);
    if (call(rt, ctx, 0x08AC287Cu, {owner, out}) == 0u) {
        call(rt, ctx, 0x08AC2894u, {owner});
        put8(rt, out, given(ctx));
        give(ctx, 1u);
    } else {
        give(ctx, 0u);
    }
}

// Stores the halfword value at *out, calls 0x08AC287C(owner, out); when that returns 1, calls 0x08AC28B8(owner, 0) and
// stores the halfword at *out. Returns 1 when the second call ran, else 0.
void func_08AC29DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put16(rt, out, value);
    if (call(rt, ctx, 0x08AC287Cu, {owner, out}) == 1u) {
        call(rt, ctx, 0x08AC28B8u, {owner, 0u});
        put16(rt, out, given(ctx));
        give(ctx, 1u);
    } else {
        give(ctx, 0u);
    }
}

// Stores the float f12 at *out, calls 0x08AC287C(owner, out); when that returns 3, calls 0x08AC28E8(owner, 0) and stores
// its float result at *out. Returns 1 when the second call ran, else 0.
void func_08AC2A34(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put_float(rt, out, value);
    if (call(rt, ctx, 0x08AC287Cu, {owner, out}) == 3u) {
        put_float(rt, out, call_float(rt, ctx, 0x08AC28E8u, {owner, 0u}));
        give(ctx, 1u);
    } else {
        give(ctx, 0u);
    }
}

// Calls slot 0x5C of the singleton object's vtable with (singleton, argument). Returns 0 when the singleton word is null.
void func_08AC2BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 instance = word(rt, 0x08CFFCA0u);
    give(ctx, instance);
    if (instance == 0u) return;
    const u32 table = word(rt, instance);
    tail_call(ctx, word(rt, table + 0x5Cu), {instance, value});
}

// Initialises the 12-byte header at object (words -1, -1, 0) and tail-calls guest::memset(object + 12, 0, 0x180).
void func_08AC2C94(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, object);
    put(rt, object, 0xFFFFFFFFu);
    put(rt, object + 4u, 0xFFFFFFFFu);
    put(rt, object + 8u, 0u);
    tail_call(ctx, 0x08B36018u, {object + 0xCu, 0u, 0x180u});
}

// Initialises the 12-byte header at object (words -1, -1, 0) and tail-calls guest::memset(object + 12, 0, 0x180).
void func_08AC2CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, object);
    put(rt, object, 0xFFFFFFFFu);
    put(rt, object + 4u, 0xFFFFFFFFu);
    put(rt, object + 8u, 0u);
    tail_call(ctx, 0x08B36018u, {object + 0xCu, 0u, 0x180u});
}

// Takes the s32 handle at *holder: a negative one is returned unchanged; otherwise it is cleared to -1 and
// 0x08C7A860(handle) is tail-called.
void func_08AC2CDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 handle = word(rt, holder);
    give(ctx, handle);
    if (s32_at(rt, holder) < 0) return;
    put(rt, holder, 0xFFFFFFFFu);
    tail_call(ctx, 0x08C7A860u, {handle});
}

// When holder+4 is null returns it; otherwise tail-calls slot 0x34 of holder[0]'s vtable with (holder[0], holder[4]).
void func_08AC2F90(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 child = word(rt, holder + 4u);
    give(ctx, child);
    if (child == 0u) return;
    const u32 object = word(rt, holder);
    const u32 table = word(rt, object);
    tail_call(ctx, word(rt, table + 0x34u), {object, child});
}

// Copies the 0x120-byte block at base + 0xC94 to destination when length >= 0x118, word-wise when both are aligned, else
// byte-wise. Returns 1 when copied, else 0.
void func_08AC3490(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    if (signed_of(argument(ctx, 2)) < 0x118) {
        give(ctx, 0u);
        return;
    }
    const u32 end = base + 0xDA4u;
    u32 in = base + 0xC94u;
    u32 out = destination;
    if (((in | out) & 3u) == 0u) {
        do {
            const u32 w0 = word(rt, in);
            const u32 w1 = word(rt, in + 4u);
            const u32 w2 = word(rt, in + 8u);
            const u32 w3 = word(rt, in + 0xCu);
            put(rt, out, w0);
            put(rt, out + 4u, w1);
            put(rt, out + 8u, w2);
            put(rt, out + 0xCu, w3);
            in += 0x10u;
            out += 0x10u;
        } while (in != end);
        put(rt, out, word(rt, end));
        put(rt, out + 4u, word(rt, end + 4u));
    } else {
        do {
            const u32 w0 = word(rt, in);
            const u32 w1 = word(rt, in + 4u);
            const u32 w2 = word(rt, in + 8u);
            const u32 w3 = word(rt, in + 0xCu);
            put_unaligned(rt, out, w0);
            put_unaligned(rt, out + 4u, w1);
            put_unaligned(rt, out + 8u, w2);
            put_unaligned(rt, out + 0xCu, w3);
            in += 0x10u;
            out += 0x10u;
        } while (in != end);
        put_unaligned(rt, out, word(rt, end));
        put_unaligned(rt, out + 4u, word(rt, end + 4u));
    }
    give(ctx, 1u);
}

// Tail-calls 0x08AC46B8(1, 0xFFFF).
void func_08AC476C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AC46B8u, {1u, 0xFFFFu});
}

// Tail-calls 0x08AC46B8(0, 0xFFFF).
void func_08AC4778(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AC46B8u, {0u, 0xFFFFu});
}

// Updates the float state at object+0x2598..0x25B2 with delta f12 (an up/down accumulator clamped to [0, 1]) and returns
// the product of the four floats at +0x2598, +0x259C, +0x25A0 and +0x25A4.
void func_08AC4B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float delta = float_argument(ctx, 0);
    float level = float_at(rt, object + 0x25A0u);
    const float up_rate = float_at(rt, object + 0x25A8u);
    if (0.0f < up_rate) {
        level = level + psp_mul(up_rate, delta);
        put_float(rt, object + 0x25A0u, level);
        if (!(1.0f <= level)) {
            // level below 1: keep it
        } else {
            put_float(rt, object + 0x25A8u, 0.0f);
            put_float(rt, object + 0x25A0u, 1.0f);
            level = 1.0f;
        }
    } else {
        const float down_rate = float_at(rt, object + 0x25ACu);
        if (0.0f < down_rate) {
            level = level - psp_mul(down_rate, delta);
            put_float(rt, object + 0x25A0u, level);
            if (!(level <= 0.0f)) {
                // level above 0: keep it
            } else {
                put_float(rt, object + 0x25ACu, 0.0f);
                put_float(rt, object + 0x25A0u, 0.0f);
                put8(rt, object + 0x25B2u, 0u);
                level = 0.0f;
            }
        }
    }
    const float a = float_at(rt, object + 0x2598u);
    const float b = float_at(rt, object + 0x259Cu);
    const float d = float_at(rt, object + 0x25A4u);
    give_float(ctx, psp_mul(psp_mul(psp_mul(a, b), level), d));
}

} // namespace st_08AC2910
} // namespace gt::game

GT_DECOMP(0x08AC2910u, gt::game::st_08AC2910::func_08AC2910, gt::ReturnKind::Word);
GT_DECOMP(0x08AC29DCu, gt::game::st_08AC2910::func_08AC29DC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2A34u, gt::game::st_08AC2910::func_08AC2A34, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2BACu, gt::game::st_08AC2910::func_08AC2BAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2C94u, gt::game::st_08AC2910::func_08AC2C94, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2CB8u, gt::game::st_08AC2910::func_08AC2CB8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2CDCu, gt::game::st_08AC2910::func_08AC2CDC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2F90u, gt::game::st_08AC2910::func_08AC2F90, gt::ReturnKind::Word);
GT_DECOMP(0x08AC3490u, gt::game::st_08AC2910::func_08AC3490, gt::ReturnKind::Word);
GT_DECOMP(0x08AC476Cu, gt::game::st_08AC2910::func_08AC476C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4778u, gt::game::st_08AC2910::func_08AC4778, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4B78u, gt::game::st_08AC2910::func_08AC4B78, gt::ReturnKind::Float);
