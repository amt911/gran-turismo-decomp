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
GT_DECOMP(0x088788A4u, gt::game::st_08875860::func_088788A4, gt::ReturnKind::Word);
GT_DECOMP(0x0887BE58u, gt::game::st_08875860::func_0887BE58, gt::ReturnKind::Word);
