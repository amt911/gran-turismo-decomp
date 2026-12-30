// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The number held by the script value at `source`, read through a temporary holder at `slot`.
u32 member_number(Game &game, u32 slot, u32 source) {
    convert_to_integer_2(game, slot, source);
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 number = func_08A855E8(game, object);
    gt_core_holder_destroy(game, slot);
    return number;
}

} // namespace

// MRandom getMTInt: with fewer than 2 arguments a raw draw of the generator, else a draw between the two numbers of argv.
// The result is stored as a new script object in result_slot.
GT_FUNCTION(0x08A38540u, MRandom_getMTInt, Word, (Game &game, u32 result_slot, u32 holder, u32 argc, u32 argv)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    if (signed_of(argc) < 2) {
        mRandom_holder_from(game, &local_0, holder);  // the cast of self
        const u32 self = local_0;
        if (self == 0u) gt_core_null_object_check(game);
        // Called by address: the a1 that the draw leaves is passed on.
        const GuestResult draw = call_address(game, 0x08B1EEF0u, {self + 0x14u});
        high_word_before(game, 0u);
        new_long_holder_from_words(game, &local_4, draw.a1, draw.v0, 0u);
        if (result_slot != address_of(local_4)) gt_core_holder_reset(game, result_slot, local_4);
        gt_core_holder_destroy(game, &local_4);
        return gt_core_holder_destroy(game, &local_0);
    }
    const s32 low = signed_of(member_number(game, address_of(local_14), argv));
    const s32 high = signed_of(member_number(game, address_of(local_10), argv + 4u));
    mRandom_holder_from(game, &local_8, holder);  // the cast of self
    const Ptr<Object_08A38540_self> self = local_8;
    if (self == 0u) gt_core_null_object_check(game);
    const float mixed = get_random_float_in_range_2(game, address_of(self->f14), static_cast<float>(low), static_cast<float>(high));
    const u32 whole = truncated_word(mixed);
    float_before(game, float_of(whole));
    adhoc_new_integer_object(game, address_of(local_C), whole);
    if (result_slot != address_of(local_C)) gt_core_holder_reset(game, result_slot, local_C);
    gt_core_holder_destroy(game, &local_C);
    return gt_core_holder_destroy(game, &local_8);
}

} // namespace gt::game
