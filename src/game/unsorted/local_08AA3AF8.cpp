// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

float to_float(Game &game, u32 argv, u32 index) {
    constexpr u32 kToFloatSlot = 0x54u;
    const u32 object = word(game, argv + 4u * index);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float answer = call_pointer(game, word(game, word(game, object) + kToFloatSlot), {object}).f0;
    return answer;
}

} // namespace

GT_FUNCTION(0x08AA3AF8u, Math_lerp, Word, (Game &game, u32 out, u32, Ptr<u32> argv)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(0u);
    const float first = to_float(game, argv, 0u);
    const float second = to_float(game, argv, 1u);
    const float third = to_float(game, argv, 2u);
    (void)adhoc_new_float_object(game, text, first + hot::psp_mul(third, second - first));
    if (out != text) (void)gt_core_holder_reset(game, out, word(game, text));
    return gt_core_holder_destroy(game, text);
}

} // namespace gt::game
