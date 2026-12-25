// Structured rewrites of functions from 089B7A08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B7A08_r62 {

using namespace gt::game::structured;

namespace {

// The object held in the smart-pointer slot `slot`; a null one is reported to the release-build null check with
// `class_name` (0x08CA59E4 in this batch) and the slot is read again.
static u32 held_object_r62(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA59E4u});
    return object;
}

// Drops one reference to the string whose characters are at `text` (its header is 0xC bytes before, the count 4 before;
// the shared empty string 0x08D74FD0 is never counted); v0 keeps the empty header when nothing is freed.
static void release_text_r62(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyHeader = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyHeader);
    if (header == kEmptyHeader) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// (object, count, holder): for count > 0 calls 0x08AC32A4(object), reads the object at the holder (null check
// 0x08CAA6B4), calls its virtual +0x54, and tail-calls 0x08AC337C with the first result and f0 as f12.
void func_08A1FF94(Runtime &rt, AllegrexContext &ctx) {
    const u32 object_arg = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder = argument(ctx, 2);
    u32 kept = 0u;
    float level = 0.0f;
    {
        GuestFrame frame(ctx, 0x10u);
        if (count <= 0) return;
        kept = call(rt, ctx, 0x08AC32A4u, {object_arg});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA6B4u});
        const u32 method = word(rt, word(rt, object) + 0x54u);
        give(ctx, method);
        level = call_float(rt, ctx, method, {object});
    }
    call(rt, ctx, 0x08AC337Cu, {kept}, {level});
}

} // namespace st_089B7A08_r62
} // namespace gt::game

GT_DECOMP(0x08A1FF94u, gt::game::st_089B7A08_r62::func_08A1FF94, gt::ReturnKind::Word);
