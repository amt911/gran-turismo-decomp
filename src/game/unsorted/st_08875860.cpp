// Structured rewrites of functions from 08875860 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08875860 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_717(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D75298u);
    if (header == 0x08D75298u) return;
    const u32 uses = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
    if (signed_of(uses) <= 0) call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

// Forwards to 0x088756F0 with the first argument and 0x08C9FF6C in place of the second; the original second argument moves to a2.
void func_08875860(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088756F0u, {argument(ctx, 0), 0x08C9FF6Cu, argument(ctx, 1)});
}

// Looks up the object held at *self through 0x0886B010 and, when found, tail-calls 0x0886B060 on it.
void func_08875878(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        target = call(rt, ctx, 0x0886B010u, {word(rt, self), 0u});
    }
    if (target == 0u) return;
    tail_call(ctx, 0x0886B060u, {word(rt, self), 0u});
}

// Copies the extent (start at +8, length at +4) of the entry selected by byte +0x25 into self+0x28 / self+0x2C; v0 is the end, 0 if no entry.
void func_088758C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = self + 0x10u + u8_at(rt, self + 0x25u) * 8u;
    const u32 entry = word(rt, slot + 4u);
    if (entry == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 start = word(rt, entry + 8u);
    const u32 length = word(rt, entry + 4u);
    put(rt, self + 0x28u, start);
    const u32 end = start + length;
    put(rt, self + 0x2Cu, end);
    give(ctx, end);
}

// Tail-calls 0x08876188 with the caller's first two arguments and flags (1, 0).
void func_08876B50(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08876188u, {argument(ctx, 0), argument(ctx, 1), 1u, 0u});
}

// Tail-calls 0x08876188 with the caller's first two arguments and flags (0, 0).
void func_08876B5C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08876188u, {argument(ctx, 0), argument(ctx, 1), 0u, 0u});
}

// Tail-calls 0x08876188 with the caller's first two arguments and flags (0, 1).
void func_08876B68(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08876188u, {argument(ctx, 0), argument(ctx, 1), 0u, 1u});
}

// Builds a temporary text, converts it to a float and a string, and when the frame count at +0xC is positive looks up an
// entry (0x088756F0 with 0x08CA0088), takes its part 2 and calls 0x08881A5C with the float; then releases the text.
void func_0887871C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {text});
    const u32 value = call(rt, ctx, 0x08AB856Cu, {text});
    const u32 low = call(rt, ctx, 0x08B77BF4u, {value});
    call(rt, ctx, 0x08B71EC8u, {low, given_high(ctx)});
    const u32 again = call(rt, ctx, 0x08AB856Cu, {text});
    const float number = call_float(rt, ctx, 0x08AB856Cu, {text});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 entry = call(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, again});
        if (entry != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {entry, 2u});
            if (part != 0u) call(rt, ctx, 0x08881A5Cu, {part}, {number});
        }
    }
    release_string_717(rt, ctx, word(rt, text), frame.at(0u));
}

// Builds a text and its number through 0x08B77BFC; when the count at frame+0xC is positive passes it to owner->[0] through
// 0x0886D3AC, then releases the text.
void func_088788A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {text});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {text});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {text});
    const u32 number = call(rt, ctx, 0x08B77BFCu, {second});
    if (s32_at(rt, frame.at(0xCu)) > 0) call(rt, ctx, 0x0886D3ACu, {word(rt, owner), number, first});
    release_string_717(rt, ctx, word(rt, text), frame.at(0u));
}

// Reserves the first free slot (below the pool's count at +0xC) of the pool at a0 for the argument a1, builds its handle
// through 0x088A26E0, marks the bit, bumps the pool's +0x24 counter and notifies the pool's virtuals (0x24, 0x30) and 0x088A1854.
// Returns the slot index, or -1 when the pool is full or the handle failed.
void func_0887B768(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const s32 count = s32_at(rt, pool + 0xCu);
    if (count <= 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 bitmap = pool + 0x28u;
    u32 slot = 0u;
    for (;;) {
        if (slot == 0x18u) break;
        if ((word(rt, bitmap + static_cast<u32>(slot >> 5) * 4u) & (1u << (slot & 31u))) == 0u) break;
        slot += 1u;
        if (slot == static_cast<u32>(count)) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    const u32 scratch = frame.at(0xCu);
    call(rt, ctx, 0x088A79ACu, {scratch, 0u});
    call(rt, ctx, 0x088A5820u, {scratch, source});
    put(rt, frame.at(0u), 0u);
    put8(rt, frame.at(8u), 0u);
    put8(rt, frame.at(9u), 1u);
    put(rt, frame.at(4u), scratch);
    const u32 handle = call(rt, ctx, 0x088A26E0u, {word(rt, pool), slot, frame.at(0u)});
    const u32 record = pool + slot * 0x38u;
    put(rt, record + 0x60u, handle);
    call(rt, ctx, 0x088A7548u, {scratch});
    if (word(rt, record + 0x60u) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (slot < 0x18u) {
        const u32 cell = bitmap + static_cast<u32>(slot >> 5) * 4u;
        put(rt, cell, word(rt, cell) | (1u << (slot & 31u)));
    }
    const u32 counter = word(rt, pool + 0x24u);
    put(rt, pool + 0x24u, with_bit_field(counter, (counter << 2 >> 2) + 1u, 0u, 30u));
    call(rt, ctx, 0x0887B40Cu, {record + 0x2Cu, 0u, 0u});
    put(rt, frame.at(0u), word(rt, 0x08C89830u));
    put(rt, frame.at(4u), word(rt, 0x08C89830u + 4u));
    put(rt, frame.at(8u), word(rt, 0x08C89830u + 8u));
    put(rt, frame.at(0xCu), word(rt, 0x08C89824u));
    put(rt, frame.at(0x10u), word(rt, 0x08C89824u + 4u));
    put(rt, frame.at(0x14u), word(rt, 0x08C89824u + 8u));
    const u32 owner = word(rt, pool);
    call_virtual(rt, ctx, owner, 0x24u, {owner, slot, word(rt, 0x08C89830u)});
    call_virtual(rt, ctx, owner, 0x30u, {owner, slot, frame.at(0u), scratch, 0u, 0u, 0u, word(rt, pool + 8u)});
    call(rt, ctx, 0x088A1854u, {word(rt, pool), slot, frame.at(0u)}, {float_at(rt, frame.at(0x10u))});
    give(ctx, slot);
}

// Tail-calls 0x0887BDBC with (1, 0xFFFF).
void func_0887BE58(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0887BDBCu, {1u, 0xFFFFu});
}

} // namespace st_08875860
} // namespace gt::game

GT_DECOMP(0x08875860u, gt::game::st_08875860::func_08875860, gt::ReturnKind::Word);
GT_DECOMP(0x08875878u, gt::game::st_08875860::func_08875878, gt::ReturnKind::Word);
GT_DECOMP(0x088758C0u, gt::game::st_08875860::func_088758C0, gt::ReturnKind::Word);
GT_DECOMP(0x08876B50u, gt::game::st_08875860::func_08876B50, gt::ReturnKind::Word);
GT_DECOMP(0x08876B5Cu, gt::game::st_08875860::func_08876B5C, gt::ReturnKind::Word);
GT_DECOMP(0x08876B68u, gt::game::st_08875860::func_08876B68, gt::ReturnKind::Word);
GT_DECOMP(0x0887871Cu, gt::game::st_08875860::func_0887871C, gt::ReturnKind::Word);
GT_DECOMP(0x088788A4u, gt::game::st_08875860::func_088788A4, gt::ReturnKind::Word);
GT_DECOMP(0x0887B768u, gt::game::st_08875860::func_0887B768, gt::ReturnKind::Word);
GT_DECOMP(0x0887BE58u, gt::game::st_08875860::func_0887BE58, gt::ReturnKind::Word);
