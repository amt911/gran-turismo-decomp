// Structured rewrites of functions from 08824DA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08824DA0 {

using namespace gt::game::structured;

namespace {

// Fills the holder at `slot` through 0x088248E4 (which also gets the caller's second argument), reads the word at +0x14 of the
// held object and releases the holder.
static u32 take_context_field_007(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    call(rt, ctx, 0x088248E4u, {slot, argument(ctx, 1)});
    const u32 held = word(rt, slot);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B4Cu});
    const u32 field = word(rt, held + 0x14u);
    call(rt, ctx, guest::holder_destroy, {slot});
    return field;
}

// The answer of the virtual function +0x3C of the object the holder at `holder` points to.
static u32 holder_value_007(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

// Assigns the temporary holder to `destination` (unless they are the same one) and releases the temporary.
static void move_holder_007(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_08824DA0
} // namespace gt::game

