// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08A3FAD8 / 0x08A3FCB0 (a0 = destination): two temporaries are built (0x08A3F684/0x08A3F848 or 0x08A3F76C), each must be
// non-null (0x08A5BB7C), the words at +0x14 of the second and +0x1C of the first go to 0x08B2171C, the destination takes the
// second temporary's word, and both temporaries are released. v0 = the last release's answer.
u32 pair_apply(Game &game, u32 destination, u32 source, u32 first_build, u32 first_null_message) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first_slot, 0u);
    GT_LOCAL(u32, second_slot, 4u);
    call_address(game, first_build, {address_of(first_slot), source});
    mGameInputAnalog_new_object_2(game, &second_slot);
    const u32 first = first_slot;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 second = second_slot;
    if (second == 0u) gt_core_null_object_check(game);
    copy_sized_data(game, second + 0x14u, first + 0x1Cu);
    if (destination != address_of(second_slot)) gt_core_holder_reset(game, destination, second_slot);
    gt_core_holder_destroy(game, &second_slot);
    return gt_core_holder_destroy(game, &first_slot);
}

} // namespace

GT_FUNCTION(0x08A3FCB0u, mGamePort_analog, Word, (Game &game, u32 destination, u32 source)) {
    return pair_apply(game, destination, source, 0x08A3F76Cu, text_08CADA50);
}

} // namespace gt::game
