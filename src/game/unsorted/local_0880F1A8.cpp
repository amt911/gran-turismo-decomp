// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 held_object(Game &game, u32 source, u32 holder) {
    mRaceDisplayFace_holder_from_2(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    return object;
}

} // namespace

// mRaceDisplayFace_end(): func_0880DE40(object->+0xE8) on the held object.
GT_FUNCTION(0x0880F1A8u, mRaceDisplayFace_end, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_0880F1A8_object> object = held_object(game, source, address_of(local_0));
    func_0880DE40(game, object->fE8);
    return gt_core_holder_destroy(game, &local_0);
}

// mRaceDisplayFace_toStop(): clears the byte at (object->+0xE8)+8 on the held object.
GT_FUNCTION(0x0880F27Cu, mRaceDisplayFace_toStop, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_0880F27C_object> object = held_object(game, source, address_of(local_0));
    const Ptr<Object_0880F27C_answer> answer = object->answer;
    answer->f8 = 0u;
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
