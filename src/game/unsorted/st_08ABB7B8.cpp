// Structured rewrites of functions from 08ABB7B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/types/08AB.hpp"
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
GT_FUNCTION(0x08ABBB60u, get_object_value_or_default, Word, (Game &game, Ptr<Object_08ABBB60> holder)) {
    if (holder != 0u) {
        const Ptr<Object_08ABBB60_object> object = holder->f0;
        if (object != 0u) {
            const Ptr<Object_08ABBB60_table> table = object->method_table;
            low_word_before(game, table);
            return call_address(game, table->f30, {object}).v0;
        }
    }
    return data_default_object_value;
}

// Forwards to virtual +0x18 of the object *a0 as (object, a0, a1, a2, the low byte of flag_word).
// Returns 0 when a0 or the object is null.
GT_FUNCTION(0x08ABC990u, forward_values_flag_and_scale, Word, (Game &game, Ptr<Object_08ABC990> holder, u32 first, u32 second, u32 flag_word, float scale)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08ABC990_object> object = holder != 0u ? Ptr<Object_08ABC990_object>(holder->f0) : nullptr;
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABC990_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->f18, {object, holder, first, second, flag}, {scale}).v0;
}

// Forwards to virtual +0x30 of the object *holder as (object, holder, first, second, the low byte of `flags`).
// Returns 0 when the holder or the object is null.
GT_FUNCTION(0x08ABC9D0u, forward_values_flag_and_floats, Word, (Game &game, Ptr<Object_08ABC9D0> holder, u32 first, u32 second, u32 flags, float first_float, float second_float)) {
    const u32 flag = flags & 0xFFu;
    const Ptr<Object_08ABC9D0_object> object = holder != 0u ? Ptr<Object_08ABC9D0_object>(holder->f0) : nullptr;
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABC9D0_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object, holder, first, second, flag}, {first_float, second_float}).v0;
}

} // namespace gt::game

