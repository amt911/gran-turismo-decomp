// Functions that share the helpers of this file.
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

float component(Game &game, u32 object) {
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x54u, {object}).f0;
}

} // namespace

// a0 is unused, a1 is handed on to the temporary builder, count is 3 or 4 (how many components), pointers is an array of
// that many object pointers: builds a temporary, asserts each pointer non-null and reads its float through vtable slot 0x54,
// then hands the temporary and the components to func_08A0E918 and destroys the temporary.
GT_FUNCTION(0x08A0EBF4u, MAdjustment_adjust, Void, (Game &game, u32 unused, u32 source, u32 count, u32 pointers)) {
    Frame frame(game, 0x40u);
    if (count == 3u) {
        const u32 temporary = frame.at(0x04u);
        func_08A0EBB4(game, temporary, source);
        const u32 object = word(game, frame.at(0x04u));
        if (object == 0u) gt_core_null_object_check(game);
        const float first = component(game, word(game, pointers));
        const float second = component(game, word(game, pointers + 4u));
        const float third = component(game, word(game, pointers + 8u));
        func_08A0E918(game, object, first, second, third, 0.0f);
        gt_core_holder_destroy(game, temporary);
        return;
    }
    if (count == 4u) {
        const u32 temporary = frame.at(0x00u);
        func_08A0EBB4(game, temporary, source);
        const u32 object = word(game, frame.at(0x00u));
        if (object == 0u) gt_core_null_object_check(game);
        const float first = component(game, word(game, pointers));
        const float second = component(game, word(game, pointers + 4u));
        const float third = component(game, word(game, pointers + 8u));
        const float fourth = component(game, word(game, pointers + 0xCu));
        func_08A0E918(game, object, first, second, third, fourth);
        gt_core_holder_destroy(game, temporary);
        return;
    }
}

} // namespace gt::game
