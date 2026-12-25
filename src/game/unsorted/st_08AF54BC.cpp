// Structured rewrites of functions from 08AF54BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF54BC {

using namespace gt::game::structured;

namespace {

// Copies the 15 words at `from` to `to`: three blocks of four words, then the last three.
static void copy_fifteen_words_r354(Runtime &rt, u32 to, u32 from) {
    for (u32 block = 0u; block != 3u; ++block, to += 0x10u, from += 0x10u) {
        const u32 first = word(rt, from), second = word(rt, from + 4u);
        const u32 third = word(rt, from + 8u), fourth = word(rt, from + 0xCu);
        put(rt, to, first);
        put(rt, to + 4u, second);
        put(rt, to + 8u, third);
        put(rt, to + 0xCu, fourth);
    }
    const u32 last = word(rt, from + 8u), head = word(rt, from), middle = word(rt, from + 4u);
    put(rt, to + 8u, last);
    put(rt, to, head);
    put(rt, to + 4u, middle);
}

} // namespace

// Copies the `count` 28-byte records at `src` into the 24-byte entry `id` of `dst` and sets bit `id` in a 256-bit mask;
// then copies the 6 floats at +0x50 of every 128-byte block of the table at self+0x9C whose index is not in the mask
// into the next entry of `dst`. Does nothing when self+0x9C is null.
void func_08AF54BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 dst = argument(ctx, 1);
    const u32 src = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    if (word(rt, self + 0x9Cu) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 mask = frame.at(0u);
    call(rt, ctx, 0x08C3FBF0u, {mask, 0u});
    if (src != 0u) {
        const u32 end = src + count * 28u;
        for (u32 rec = src; rec != end; rec += 0x1Cu) {
            const u32 id = word(rt, rec);
            const u32 value_04 = unaligned_word(rt, rec + 4u);
            const u32 value_08 = unaligned_word(rt, rec + 8u);
            const u32 value_0c = unaligned_word(rt, rec + 0xCu);
            const u32 value_10 = unaligned_word(rt, rec + 0x10u);
            const u32 value_14 = unaligned_word(rt, rec + 0x14u);
            const u32 value_18 = unaligned_word(rt, rec + 0x18u);
            const u32 mask_at = mask + static_cast<u32>(signed_of(id) >> 5) * 4u;
            put(rt, mask_at, word(rt, mask_at) | (1u << (id & 31u)));
            const u32 out = dst + id * 24u;
            put(rt, out + 0x14u, value_18);
            put(rt, out, value_04);
            put(rt, out + 4u, value_08);
            put(rt, out + 8u, value_0c);
            put(rt, out + 0xCu, value_10);
            put(rt, out + 0x10u, value_14);
        }
    }
    const u32 entries = u16_at(rt, self + 0x98u);
    const u32 table = word(rt, self + 0x9Cu);
    const u32 table_end = table + entries * 128u;
    give(ctx, entries * 128u);
    if (table == table_end) return;
    u32 out = dst;
    for (u32 block = table, index = 0u; block != table_end; block += 0x80u, out += 0x18u, ++index) {
        const u32 mask_word = word(rt, mask + static_cast<u32>(signed_of(index) >> 5) * 4u);
        const u32 absent = ((mask_word >> (index & 31u)) ^ 1u) & 1u;
        give(ctx, absent);
        if (absent == 0u) continue;
        put(rt, out, word(rt, block + 0x50u));
        put(rt, out + 4u, word(rt, block + 0x54u));
        put(rt, out + 8u, word(rt, block + 0x58u));
        put(rt, out + 0xCu, word(rt, block + 0x5Cu));
        put(rt, out + 0x10u, word(rt, block + 0x60u));
        put(rt, out + 0x14u, word(rt, block + 0x64u));
    }
}

// If the handler at 0x08D47348 is set, stores the word at 0x08D47344 at a0+0x1C and tail-calls the handler with a0.
// v0 is 0x08D40000 (the address half) on both paths.
void func_08B09538(Runtime &rt, AllegrexContext &ctx) {
    const u32 handler = word(rt, 0x08D47348u);
    give(ctx, 0x08D40000u);
    if (handler == 0u) return;
    put(rt, argument(ctx, 0) + 0x1Cu, word(rt, 0x08D47344u));
    tail_call(ctx, word(rt, 0x08D47348u), {argument(ctx, 0)});
}

// (self): when the callback at +0x48 is set, clears it and calls it with (word at +0x4C, self); then, when the
// function pointer at +0x30 is set, clears it and tail-calls it with (word at +0x34, self).
void func_08B0DEB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 callback = word(rt, self + 0x48u);
        put(rt, self + 0x48u, 0u);
        if (callback != 0u) {
            call_pointer(rt, ctx, callback, {word(rt, self + 0x4Cu), self});
        } else {
            give(ctx, callback);
        }
        target = word(rt, self + 0x30u);
        put(rt, self + 0x30u, 0u);
    }
    if (target != 0u) tail_call(ctx, target, {word(rt, self + 0x34u), self});
}

// (out, a1, a2, a3, t0 = a 2-word value, t1 = mode byte): stores the pair at t0 in a 2-word option block on the frame,
// calls 0x08B0F264 with (frame + 0x10, a1, a2, a3, option block, t1 & 0xFF), copies the 15 words at frame + 0x10 to `out`
// and returns `out`.
void func_08B0F3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 4);
    const u32 mode = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = word(rt, source + 4u);
    const u32 low = word(rt, source);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B0F264u, {frame.at(0x10u), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), frame.at(0u), mode});
    copy_fifteen_words_r354(rt, out, frame.at(0x10u));
    give(ctx, out);
}

// (out, a1, a2, a3, t0, t1 = mode byte): stores the pair (a3, t0) on the frame, calls 0x08B0F920 with (frame + 0x10, a1, a2,
// frame, t1 & 0xFF), copies the 15 words at frame + 0x10 to `out` and returns `out`.
void func_08B0F9C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(rt, frame.at(0u), argument(ctx, 3));
    put(rt, frame.at(4u), argument(ctx, 4));
    call(rt, ctx, 0x08B0F920u, {frame.at(0x10u), argument(ctx, 1), argument(ctx, 2), frame.at(0u), mode});
    copy_fifteen_words_r354(rt, out, frame.at(0x10u));
    give(ctx, out);
}

// (out, a1, a2, a3 = mode byte): as 0x08B0F9C0 with the pair (0, 0) on the frame.
void func_08B0FA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B0F920u, {frame.at(0x10u), argument(ctx, 1), argument(ctx, 2), frame.at(0u), mode});
    copy_fifteen_words_r354(rt, out, frame.at(0x10u));
    give(ctx, out);
}

} // namespace st_08AF54BC
} // namespace gt::game

GT_DECOMP(0x08AF54BCu, gt::game::st_08AF54BC::func_08AF54BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B09538u, gt::game::st_08AF54BC::func_08B09538, gt::ReturnKind::Word);
GT_DECOMP(0x08B0DEB0u, gt::game::st_08AF54BC::func_08B0DEB0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F3A4u, gt::game::st_08AF54BC::func_08B0F3A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F9C0u, gt::game::st_08AF54BC::func_08B0F9C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0FA54u, gt::game::st_08AF54BC::func_08B0FA54, gt::ReturnKind::Word);
