// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- two stack-built pieces handed to a setter (2 addresses) -------------------------------------------------
// a0 = the output holder. `first(a0 = sp)` and mGameInputButton_new_object_2(a0 = sp+4) build two handles (each checked against an
// "empty" string), then copy_sized_data_2 copies what the second holds (+0x14) from the first's name (+0x18), the
// output is released when it is not sp+4, and both temporaries are destroyed. v0 = the last destruction's answer.
u32 frame_pair_assign(Game &game, u32 out, u32 source, u32 first_maker, u32 first_text) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first_cell, 0u);
    GT_LOCAL(u32, second_cell, 4u);
    call_address(game, first_maker, {address_of(first_cell), source});
    mGameInputButton_new_object_2(game, &second_cell);
    const u32 first = first_cell;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 second = second_cell;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 name = func_08B21C64(game, first + 0x18u);
    copy_sized_data_2(game, second + 0x14u, name);
    if (out != address_of(second_cell)) gt_core_holder_reset(game, out, second_cell);
    gt_core_holder_destroy(game, &second_cell);
    return gt_core_holder_destroy(game, &first_cell);
}

enum class PairOrder { UnsignedLess, UnsignedGreater, SignedLess, SignedGreater };

u32 pair_compare_emit(Game &game, u32 pair_value, u32 out, u32 holder_ref, u32 assert_text, u32 slot, PairOrder order) {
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
    adhoc_new_bool_object(game, address_of(local_0), less ? 1u : 0u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08A3FB80u, mGameInputData_button, Word, (Game &game, u32 out, u32 source)) {
    return frame_pair_assign(game, out, source, 0x08A3F684u, text_08CADA84);
}

GT_FUNCTION(0x08A83960u, emit_pair_signed_less, Word, (Game &game, Ptr<Object_08A83960> pair_value, u32 out, u32, Ptr<Object_08A83960_3> holder_ref)) {
    return pair_compare_emit(game, pair_value, out, holder_ref, text_08CB168C, 0x40u, PairOrder::SignedLess);
}

} // namespace gt::game
