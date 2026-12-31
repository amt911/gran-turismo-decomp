// Functions that share the helpers of this file.
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

enum class QueryUse { kRaw, kNonZero, kFloat };

void bound_member_with_query(Game &game, u32 source, u32 count, u32 argument, u32 holder,
                             bool first_build, QueryUse use) {
    const u32 pointer = word(game, holder);
    const u32 adjustment = word(game, holder + 4u);
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, outer, 4u);
    u32 member = pointer;
    if (first_build) mMovieFace_holder_from(game, address_of(outer), source);
    else mGraphFace_holder_from(game, address_of(outer), source);
    const u32 self = outer + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) member = word(game, word(game, self) + pointer);
    GT_LOCAL(u32, slot, 0u);
    if (use == QueryUse::kFloat) construct_entry_and_assign(game, &slot, argument);
    else convert_to_integer_2(game, &slot, argument);
    const u32 object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    if (use == QueryUse::kFloat) {
        const float result = func_08A87824(game, object);
        call_address(game, member, {self}, {result});
    } else {
        const u32 result = func_08A855E8(game, object);
        low_word_before(game, result);
        if (use == QueryUse::kRaw) call_address(game, member, {self, result});
        else call_address(game, member, {self, result != 0u ? 1u : 0u});
    }
    gt_core_holder_destroy(game, &slot);
    gt_core_holder_destroy(game, &outer);
}

} // namespace

// Calls a bound member of an object built through 0x089BEE4C, with the query's truth value.
// Parameters are the unused first argument, source, count, argument and holder pointer.
GT_FUNCTION(0x08BFFAFCu, call_member_with_query, Void, (Game &game, u32, u32 source, u32 count, u32 argument, u32 holder)) {
    bound_member_with_query(game, source, count, argument, holder, true, QueryUse::kNonZero);
}

// Calls a bound member of an object built through 0x089EE140, with the query's truth value.
// Parameters are the unused first argument, source, count, argument and holder pointer.
GT_FUNCTION(0x08C0AAE0u, call_member_with_truth_value, Void, (Game &game, u32, u32 source, u32 count, u32 argument, u32 holder)) {
    bound_member_with_query(game, source, count, argument, holder, false, QueryUse::kNonZero);
}

// Calls a bound member with the float query result in f12, built through 0x089EE140.
// Parameters are the unused first argument, source, count, argument and holder pointer.
GT_FUNCTION(0x08C0AC4Cu, call_member_with_float_query, Void, (Game &game, u32, u32 source, u32 count, u32 argument, u32 holder)) {
    bound_member_with_query(game, source, count, argument, holder, false, QueryUse::kFloat);
}

// Calls a bound member with the raw query result, built through 0x089EE140.
// Parameters are the unused first argument, source, count, argument and holder pointer.
GT_FUNCTION(0x08C0AE20u, call_member_with_raw_query, Void, (Game &game, u32, u32 source, u32 count, u32 argument, u32 holder)) {
    bound_member_with_query(game, source, count, argument, holder, false, QueryUse::kRaw);
}

} // namespace gt::game
