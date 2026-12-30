// Structured rewrites of functions from 08A6CB30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6CB30 {

using namespace gt::game::structured;

namespace {

// Calls the null-object error 0x08A5BB7C with `message` when `object` is null; the caller goes on either way.
static void require_object_r512(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}
// Assigns the temporary holder to `out` (unless they are the same one) and then destroys the temporary.
static void move_holder_r512(Runtime &rt, AllegrexContext &ctx, u32 out, u32 temporary) {
    const u32 value = word(rt, temporary);
    if (out != temporary) call(rt, ctx, 0x08A5BAD8u, {out, value});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

} // namespace

} // namespace st_08A6CB30
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A6CB30;

// Builds a value into the holder `out` from virtual +0x3C of an object. Mode 0 uses the object in `source`; mode 1 first
// runs 0x08A6C228 on what 0x08A6C410 returns and the value of the object in `operand`. Other modes do nothing.
GT_FUNCTION(0x08A6CB30u, adhoc_init_26B010_toInt, Void, (Game &game, u32 out, Ptr<u32> source, u32 mode, Ptr<Object_08A6CB30_3> operand)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        const Ptr<Object_0897783C_object> object = *source;
        require_object_r512(game.rt, game.ctx, object, text_08CB06B8);
        const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
        const u32 temporary = frame.at(8u);
        adhoc_new_integer_object(game, temporary, value);
        move_holder_r512(game.rt, game.ctx, out, temporary);
        return;
    }
    if (mode != 1u) {
        return;
    }
    GT_LOCAL(u32, base_holder, 0u);
    convert_to_string(game, &base_holder, source);
    const Ptr<Object_08A6C228> base = base_holder;
    if (base == 0u) gt_core_null_object_check(game);
    const u32 object = operand->f0;
    require_object_r512(game.rt, game.ctx, object, text_08CB06B8);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 temporary = frame.at(4u);
    const u32 combined = func_08A6C228(game, base, value);
    adhoc_new_integer_object(game, temporary, combined);
    move_holder_r512(game.rt, game.ctx, out, temporary);
    gt_core_holder_destroy(game, &base_holder);
}

// Into the holder `out`: the word at self+0x14 plus virtual +0x3C of the object in `operand`.
GT_FUNCTION(0x08A85D78u, add_values, Void, (Game &game, Ptr<Object_08A85D78> self, u32 out, u32, Ptr<Object_08A85D78_3> operand)) {
    GT_FRAME(0x20u);
    const u32 object = operand->f0;
    const u32 own = self->f14;
    require_object_r512(game.rt, game.ctx, object, text_08CB181C);
    const u32 other = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 temporary = frame.at(0u);
    adhoc_new_integer_object(game, temporary, own + other);
    move_holder_r512(game.rt, game.ctx, out, temporary);
}

} // namespace gt::game

