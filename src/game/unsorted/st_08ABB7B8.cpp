// Structured rewrites of functions from 08ABB7B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABB7B8 {

using namespace gt::game::structured;

namespace {

// Tail call of the virtual function at `slot` of *holder, as (object, holder, the caller's second argument, last).
// A null holder leaves v0 alone, a null object gives 0.
static void forward_to_object_605(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 last) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (holder == 0u) return;
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + slot), {object, holder, value, last});
}

} // namespace

} // namespace st_08ABB7B8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABB7B8;

// Tail call of virtual +0x30 of the object *a0; the address 0x08C905F4 when a0 or the object is null.
GT_FUNCTION(0x08ABBB60u, func_08ABBB60, Word, (Game &game, u32 holder)) {
    if (holder != 0u) {
        const u32 object = word(game, holder);
        if (object != 0u) {
            const u32 table = word(game, object);
            low_word_before(game, table);
            return call_address(game, word(game, table + 0x30u), {object}).v0;
        }
    }
    return 0x08C905F4u;
}

// Forwards to virtual +0x18 of the object *a0 as (object, a0, a1, a2, the low byte of a3).
// Returns 0 when a0 or the object is null.
GT_FUNCTION(0x08ABC990u, func_08ABC990, Word, (Game &game, u32 holder, u32 first, u32 second, u32 a3, float f0)) {
    const u32 flag = a3 & 0xFFu;
    const u32 object = holder != 0u ? word(game, holder) : 0u;
    if (object == 0u) {
        return 0u;
    }
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x18u), {object, holder, first, second, flag}, {f0}).v0;
}

// Forwards to virtual +0x30 of the object *a0 as (object, a0, a1, a2, the low byte of a3).
// Returns 0 when a0 or the object is null.
GT_FUNCTION(0x08ABC9D0u, func_08ABC9D0, Word, (Game &game, u32 holder, u32 first, u32 second, u32 a3, float f0, float f1)) {
    const u32 flag = a3 & 0xFFu;
    const u32 object = holder != 0u ? word(game, holder) : 0u;
    if (object == 0u) {
        return 0u;
    }
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x30u), {object, holder, first, second, flag}, {f0, f1}).v0;
}

} // namespace gt::game

