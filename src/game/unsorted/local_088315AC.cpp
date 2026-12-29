// Functions that share the helpers of this file.
#include "gt/globals/08C9A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 build_and_unwrap(Game &game, u32 build, u32 temporary, u32 source, u32 message) {
    call_address(game, build, {temporary, source});
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_088294D0(game, value);
    return value;
}

} // namespace

// 0x088315AC(target): the temporary at frame +4 (message 0x08C9A2F8) unwrapped and destroyed, func_0885EDEC of it
// and RaceParameter_race_limit_laps of that + 4 give the word of the value object at frame +0 that the target receives.
GT_FUNCTION(0x088315ACu, MOrganizer_getCurrentRaceLaps, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    const Ptr<Object_0885EDEC> value = build_and_unwrap(game, 0x088297A8u, temporary, source, text_08C9A2F8);
    gt_core_holder_destroy(game, temporary);
    const u32 object = func_0885EDEC(game, value);
    const u32 made = RaceParameter_race_limit_laps(game, object + 4u);
    adhoc_new_integer_object(game, frame.at(0u), made);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

} // namespace gt::game
