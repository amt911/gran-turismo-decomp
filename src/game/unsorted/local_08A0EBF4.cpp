// Functions that share the helpers of this file.
#include "gt/types/08A0.hpp"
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
// then hands the temporary and the components to set_fade_window and destroys the temporary.
GT_FUNCTION(0x08A0EBF4u, MAdjustment_adjust, Void, (Game &game, u32 unused, u32 source, u32 count, Ptr<Object_08A0EBF4_3> pointers)) {
    GT_FRAME(0x40u);
    if (count == 3u) {
        GT_LOCAL(u32, temporary, 4u);
        mAdjustment_holder_from_2(game, &temporary, source);
        const Ptr<Object_08A0E918> object = temporary;
        if (object == 0u) gt_core_null_object_check(game);
        const float first = component(game, pointers->first_component);
        const float second = component(game, pointers->second_component);
        const float third = component(game, pointers->third_component);
        set_fade_window(game, object, first, second, third, 0.0f);
        gt_core_holder_destroy(game, &temporary);
        return;
    }
    if (count == 4u) {
        GT_LOCAL(u32, temporary, 0u);
        mAdjustment_holder_from_2(game, &temporary, source);
        const Ptr<Object_08A0E918> object = temporary;
        if (object == 0u) gt_core_null_object_check(game);
        const float first = component(game, pointers->first_component);
        const float second = component(game, pointers->second_component);
        const float third = component(game, pointers->third_component);
        const float fourth = component(game, pointers->fourth_component);
        set_fade_window(game, object, first, second, third, fourth);
        gt_core_holder_destroy(game, &temporary);
        return;
    }
}

} // namespace gt::game
