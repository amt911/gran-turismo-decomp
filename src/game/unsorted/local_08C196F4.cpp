// Functions that share the helpers of this file.
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// For a count above zero: builds an object from `source` in a frame slot, resolves the bound member in `holder` {pointer or table offset,
// adjustment} against it, makes a second object from `argument`, asks it through `query` and calls the member with (self, answer).
void call_bound_with_query(Game &game, u32 source, u32 count, u32 argument, u32 holder, void (*build)(Game &, u32, u32),
                           void (*make)(Game &, u32, u32), u32 (*query)(Game &, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, outer, 4u);
    const u32 pointer = word(game, holder);
    const u32 adjustment = word(game, holder + 4u);
    if (static_cast<s32>(count) <= 0) return;
    u32 member = pointer;
    build(game, address_of(outer), source);
    const u32 self = outer + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) member = word(game, word(game, self) + pointer);
    make(game, address_of(local_0), argument);
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = query(game, object);
    call_address(game, member, {self, answer});
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &outer);
}

} // namespace

// Calls the bound member in `holder` on the object built from `source`, with what func_08A6BF80 answers for the object made from `argument`.
GT_FUNCTION(0x08C196F4u, call_bound_with_string_query, Void, (Game &game, u32, u32 source, u32 count, u32 argument, u32 holder)) {
    call_bound_with_query(game, source, count, argument, holder, with_words<mEngineSound_holder_from>, with_words<convert_to_string>, func_08A6BF80);
}

// Calls the bound member in `holder` on the object built from `source`, with what func_08A855E8 answers for the object made from `argument`.
GT_FUNCTION(0x08C1AE00u, call_bound_with_integer_query, Void, (Game &game, u32, u32 source, u32 count, u32 argument, u32 holder)) {
    call_bound_with_query(game, source, count, argument, holder, with_words<mTime_holder_from>, with_words<convert_to_integer_2>, with_words<func_08A855E8>);
}

} // namespace gt::game
