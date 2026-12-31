// Structured rewrites of functions from 089B7A08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"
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
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA59E4});
    return object;
}

// Drops one reference to the string whose characters are at `text` (its header is 0xC bytes before, the count 4 before;
// the shared empty string 0x08D74FD0 is never counted); v0 keeps the empty header when nothing is freed.
static void release_text_r62(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyHeader = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyHeader);
    if (header == kEmptyHeader) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_089B7A08_r62
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B7A08_r62;

// (object, count, holder): for count > 0 calls 0x08AC32A4(object), reads the object at the holder (null check
// 0x08CAA6B4), calls its virtual +0x54, and tail-calls 0x08AC337C with the first result and f0 as f12.
GT_FUNCTION(0x08A1FF94u, MSystemBGM_setVolume, Void, (Game &game, u32 object_arg, s32 count, Ptr<Object_08A1FF94_2> holder)) {
    u32 kept = 0u;
    float level = 0.0f;
    {
        GT_FRAME(0x10u);
        if (count <= 0) return;
        kept = func_08AC32A4(game);
        const Ptr<Object_08A1FF94_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->f0->f54;
        low_word_before(game, method);
        level = call_pointer(game, method, {object}).f0;
    }
    func_08AC337C(game, kept, level);
}

} // namespace gt::game
