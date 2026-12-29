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

// 0x08833FCC / 0x08834068(target): func_0885EDF8 of the value, the temporary destroyed, then 0x088D698C / 0x088D699C
// of that word gives the value object at frame +0 (adhoc_new_integer_object) that the target receives.
GT_FUNCTION(0x08834068u, MOrganizer_getCrowdDebugFlag, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    const Ptr<Object_0881B068> value = build_and_unwrap(game, 0x088297A8u, temporary, source, text_08C9A2F8);
    gt_core_holder_destroy(game, temporary);
    func_0885EDF8(game, value);
    const u32 made = func_088D699C(game);
    adhoc_new_integer_object(game, frame.at(0u), made);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

} // namespace gt::game
