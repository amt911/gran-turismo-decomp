// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class PairOrder { UnsignedLess, UnsignedGreater, SignedLess, SignedGreater };

// `inverted`: the asm's bool is 0 when the comparison holds and 1 otherwise (a1 = 0 on the `less` branch).
u32 pair_compare_emit(Game &game, u32 pair_value, u32 out, u32 holder_ref, u32 assert_text, u32 slot, PairOrder order, bool inverted = false) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = word(game, pair_value + 0x18u);
    const u32 high = word(game, pair_value + 0x1Cu);
    const u32 object = word(game, holder_ref);
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, word(game, object));  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult loaded = call_pointer(game, word(game, word(game, object) + slot), {object});
    bool less = false;
    switch (order) {
    case PairOrder::UnsignedLess:
        less = loaded.v1 < high || (loaded.v1 == high && loaded.v0 < low);
        break;
    case PairOrder::UnsignedGreater:
        less = high < loaded.v1 || (loaded.v1 == high && low < loaded.v0);
        break;
    case PairOrder::SignedLess:
        less = static_cast<s32>(loaded.v1) < static_cast<s32>(high) || (loaded.v1 == high && loaded.v0 < low);
        break;
    case PairOrder::SignedGreater:
        less = static_cast<s32>(high) < static_cast<s32>(loaded.v1) || (loaded.v1 == high && low < loaded.v0);
        break;
    }
    adhoc_new_bool_object(game, address_of(local_0), (less != inverted) ? 1u : 0u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08A5E9CCu, compare_greater, Word, (Game &game, Ptr<Object_08A5E9CC> pair_value, u32 out, u32, Ptr<Object_08A5E9CC_3> holder_ref)) {
    return pair_compare_emit(game, pair_value, out, holder_ref, text_08CB0080, 0x50u, PairOrder::UnsignedLess, true);
}

} // namespace gt::game
