// Structured rewrites of functions from 08BABCB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BABCB0 {

using namespace gt::game::structured;

// Tail-calls 0x08894CC8 with a1 = sign-extended 16-bit (a2 - a1); a0 and a2 pass through unchanged.
void func_08BABCB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 delta = argument(ctx, 2) - argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    tail_call(ctx, 0x08894CC8u, {first, static_cast<u32>(static_cast<s32>(static_cast<s16>(delta))), third});
}

// Sets the vtable word at self+0 to 0x08CC2020, calls 0x088978B4(self+0x20), stores 0x08CC3E60 at self+0, then tail-calls 0x08B64654(self).
void func_08BABEFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC2020u);
        call(rt, ctx, 0x088978B4u, {self + 0x20u});
        put(rt, self, 0x08CC3E60u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Returns the constant -1.0f.
void func_08BAC038(Runtime &rt, AllegrexContext &ctx) {
    give_float(ctx, float_of(0xBF800000u));
}

// Copies three floats from a1 (f0, f1, f2 = at +0, +4, +8) and 1.0f into a 16-byte stack block, then calls 0x08B5A7F0 with a1 = that block.
void func_08BAC1E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0x0u), float_at(rt, source));
    put_float(rt, frame.at(0x4u), float_at(rt, source + 4u));
    put_float(rt, frame.at(0x8u), float_at(rt, source + 8u));
    put_float(rt, frame.at(0xCu), 1.0f);
    call(rt, ctx, 0x08B5A7F0u, {argument(ctx, 0), frame.at(0x0u)});
}

// Copies the words of [a0, a1) that differ from *a3 into a2, advancing a2 for each; returns the final a2 (or the initial a2 when a0 == a1).
void func_08BB0DF4(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 dest = argument(ctx, 2);
    const u32 filter = argument(ctx, 3);
    if (source == end) {
        give(ctx, dest);
        return;
    }
    for (;;) {
        const u32 value = word(rt, source);
        const u32 expected = word(rt, filter);
        source += 4u;
        if (value != expected) {
            put(rt, dest, value);
            dest += 4u;
        }
        if (source == end) {
            give(ctx, dest);
            return;
        }
    }
}

// One-time setup of the static object at 0x08D75F9C guarded by byte 0x08D75F90: initialises its fields,
// calls 0x08B64494(guard, 0x20), then 0x08B77B1C(0x088B82DC); returns the object address.
void func_08BB1F48(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D75F90u;
    constexpr u32 object = 0x08D75F9Cu;
    GuestFrame frame(ctx, 0x10u);
    if (u8_at(rt, guard) == 0u) {
        if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, object + 0x38u, 0x20u);
            put(rt, object + 0x10u, 0x24u);
            put(rt, object + 0x4u, 0u);
            put(rt, object + 0x8u, 0u);
            put(rt, object + 0xCu, 0u);
            put(rt, object + 0x14u, 0x20u);
            put(rt, object + 0x18u, 0u);
            put(rt, object + 0x1Cu, 0u);
            put(rt, object + 0x20u, 0u);
            put(rt, object + 0x24u, 0u);
            put(rt, object + 0x28u, 0u);
            put(rt, object + 0x2Cu, 0u);
            put(rt, object + 0x30u, 0u);
            put(rt, object + 0x34u, 0u);
            put(rt, object, 0u);
            call(rt, ctx, 0x08B64494u, {guard, 0x20u});
            call(rt, ctx, 0x08B77B1Cu, {0x088B82DCu});
        }
    }
    give(ctx, object);
}

// If a1 (the object) is non-null, calls 0x088D1E0C(a1) and then tail-calls 0x08B64654(a1).
void func_08BB85E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088D1E0Cu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Fills bytes [a0, a1) with the low byte of the word at a2 (re-read every iteration); v0 holds the last loaded word, untouched when empty.
void func_08BB88FC(Runtime &rt, AllegrexContext &ctx) {
    u32 position = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    while (position != end) {
        const u32 value = word(rt, source);
        give(ctx, value);
        put8(rt, position, value);
        ++position;
    }
}

// Copies the 16-bit words of [a0, a1) that differ from *a3 (loaded as a word) into a2, advancing a2 for each; returns the final a2.
void func_08BB8A38(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 dest = argument(ctx, 2);
    const u32 filter = argument(ctx, 3);
    if (source == end) {
        give(ctx, dest);
        return;
    }
    for (;;) {
        const s32 value = s16_at(rt, source);
        const u32 expected = word(rt, filter);
        source += 2u;
        if (static_cast<u32>(value) != expected) {
            put16(rt, dest, static_cast<u32>(value));
            dest += 2u;
        }
        if (source == end) {
            give(ctx, dest);
            return;
        }
    }
}

// Linearly interpolates between f12 (start) and f13 (end): calls 0x08B1ED60(start, end), passes its v0 to
// 0x08B1EFF8 as a0, returns start + factor * (end - start).
void func_08BB9130(Runtime &rt, AllegrexContext &ctx) {
    const float start = float_argument(ctx, 0);
    const float end = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 factor_index = call(rt, ctx, 0x08B1ED60u, {}, {start, end});
    const float factor = call_float(rt, ctx, 0x08B1EFF8u, {factor_index});
    give_float(ctx, start + psp_mul(factor, end - start));
}

// If a1 (the object) is non-null, calls 0x088F40CC(a1) and then tail-calls 0x08B64654(a1).
void func_08BB9298(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088F40CCu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Decrements the reference count at a1+4; when it becomes -1, tail-calls 0x08B64654(a1). v0 is the new count otherwise.
void func_08BB941C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4u) - 1u;
    give(ctx, count);
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_08BABCB0
} // namespace gt::game

GT_DECOMP(0x08BABCB0u, gt::game::st_08BABCB0::func_08BABCB0, gt::ReturnKind::Word);
GT_DECOMP(0x08BABEFCu, gt::game::st_08BABCB0::func_08BABEFC, gt::ReturnKind::Word);
GT_DECOMP(0x08BAC038u, gt::game::st_08BABCB0::func_08BAC038, gt::ReturnKind::Float);
GT_DECOMP(0x08BAC1E8u, gt::game::st_08BABCB0::func_08BAC1E8, gt::ReturnKind::Word);
GT_DECOMP(0x08BB0DF4u, gt::game::st_08BABCB0::func_08BB0DF4, gt::ReturnKind::Word);
GT_DECOMP(0x08BB1F48u, gt::game::st_08BABCB0::func_08BB1F48, gt::ReturnKind::Word);
GT_DECOMP(0x08BB85E0u, gt::game::st_08BABCB0::func_08BB85E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BB88FCu, gt::game::st_08BABCB0::func_08BB88FC, gt::ReturnKind::Word);
GT_DECOMP(0x08BB8A38u, gt::game::st_08BABCB0::func_08BB8A38, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9130u, gt::game::st_08BABCB0::func_08BB9130, gt::ReturnKind::Float);
GT_DECOMP(0x08BB9298u, gt::game::st_08BABCB0::func_08BB9298, gt::ReturnKind::Word);
GT_DECOMP(0x08BB941Cu, gt::game::st_08BABCB0::func_08BB941C, gt::ReturnKind::Word);
