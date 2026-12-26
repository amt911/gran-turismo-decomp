// Structured rewrites of functions from 08A85810 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A85810 {

using namespace gt::game::structured;

namespace {

// Moves the freshly built holder at `temporary` into `target` (unless they are the same) and destroys the temporary.
static void hand_over_817(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}
// Calls the virtual function at slot 0x120 of `self`, with the table in v0 and the target in v1 as the original has them.
static void call_slot_120_817(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x120u);
    give_pair(ctx, table, method);
    call(rt, ctx, method, {self});
}

} // namespace

// 0x08A86078(holder, target, -, other): 0x08B67720 gets holder+0x14 and the result of other's virtual slot 0x3C, both as
// floats; its answer, truncated, becomes a new integer object that goes to target.
void func_08A86078(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float first = static_cast<float>(s32_at(rt, holder + 0x14u));
    const u32 object = word(rt, other);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB181Cu});
    const s32 second = signed_of(call_virtual(rt, ctx, object, 0x3Cu, {object}));
    const float answer = call_float(rt, ctx, 0x08B67720u, {}, {first, static_cast<float>(second)});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), static_cast<u32>(gt::trunc_word(answer))});
    hand_over_817(rt, ctx, target, frame.at(0u));
}

// 0x08A885A8(self, target, -, other): makes a bool object telling whether other's virtual slot 0x54 (a float) is <= the
// float at self+0x14, and hands it to target.
void func_08A885A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, other);
    const float limit = float_at(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB195Cu});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {object});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), value <= limit ? 1u : 0u});
    hand_over_817(rt, ctx, target, frame.at(0u));
}

} // namespace st_08A85810
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A85810;

// Tail-calls 0x08A857C0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A85810u, func_08A85810, Word, (Game &game)) {
    return func_08A857C0(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A86910 with the global word at 0x08CFF51C.
GT_FUNCTION(0x08A86AB0u, func_08A86AB0, Word, (Game &game)) {
    return func_08A86910(game, word(game, 0x08CFF51Cu));
}

// Tail-calls 0x08A86DC4 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A86E14u, func_08A86E14, Word, (Game &game)) {
    return func_08A86DC4(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A87558 with the global word at 0x08CFF53C.
GT_FUNCTION(0x08A87678u, func_08A87678, Word, (Game &game)) {
    return func_08A87558(game, word(game, 0x08CFF53Cu));
}

// Tail-calls 0x08A87AF4 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A87B44u, func_08A87B44, Word, (Game &game)) {
    return func_08A87AF4(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A889E4 with the global word at 0x08CFF558.
GT_FUNCTION(0x08A88B74u, func_08A88B74, Word, (Game &game)) {
    return func_08A889E4(game, word(game, 0x08CFF558u));
}

// Calls self's virtual slot 0x120, then returns the result of 0x08B0C56C(self+0x20) minus (field_13C - field_140).
GT_FUNCTION(0x08A88D0Cu, func_08A88D0C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    call_slot_120_817(game.rt, game.ctx, self);
    const u32 total = static_cast<u32>(func_08B0C56C(game, self + 0x20u));
    const u32 used = word(game, self + 0x13Cu) - word(game, self + 0x140u);
    return total - used;
}

// Calls self's virtual slot 0x120 and 0x08B0C778(self+0x20), then sets field_14 to 2 and clears field_13C and field_140.
GT_FUNCTION(0x08A88DA4u, func_08A88DA4, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    call_slot_120_817(game.rt, game.ctx, self);
    result = func_08B0C778(game, self + 0x20u);
    put(game, self + 0x14u, 2u);
    put(game, self + 0x140u, 0u);
    put(game, self + 0x13Cu, 0u);
    return result;
}

// Tail-calls 0x08A88DF0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A88E40u, func_08A88E40, Word, (Game &game)) {
    return func_08A88DF0(game, 1u, 0xFFFFu);
}

// Destructor of self: stops it (0x08A88DA4), frees the object at +0x138 when the byte at +0x144 says so, destroys the
// member at +0x20, releases the reference-counted block behind +0x1C and ends with 0x08A72308.
GT_FUNCTION(0x08A893A8u, func_08A893A8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCF110u);
    func_08A88DA4(game, self);
    if (u8_at(game, self + 0x144u) != 0u) {
        const u32 owned = word(game, self + 0x138u);
        if (owned != 0u) func_08B61FC0(game, owned);
    }
    func_08B0C808(game, self + 0x20u);
    const u32 data = word(game, self + 0x1Cu);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {  // not the shared empty one
        const s32 count = signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (count <= 0) func_08B8542C(game, header);
    }
    return func_08A72308(game, self);
}

} // namespace gt::game

GT_DECOMP(0x08A86078u, gt::game::st_08A85810::func_08A86078, gt::ReturnKind::Word);
GT_DECOMP(0x08A885A8u, gt::game::st_08A85810::func_08A885A8, gt::ReturnKind::Word);
