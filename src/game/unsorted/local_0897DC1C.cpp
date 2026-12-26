// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Combines the two member values of a holder when mode is 2 and calls finish with them.
// source goes to func_0897DB50, mode is the selector, holder points at the two member pointers.
u32 combine_member_floats(Game &game, u32 source, u32 mode, u32 holder, u32 finish) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(0u);
    if (mode != 2u) return 2u;
    func_0897DB50(game, slot, source);
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = word(game, holder);
    if (first == 0u) gt_core_null_object_check(game);
    const float first_value = call_virtual(game, first, 0x54u, {first}).f0;
    const u32 second = word(game, holder + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    const float second_value = call_virtual(game, second, 0x54u, {second}).f0;
    call_address(game, finish, {object}, {first_value, second_value});
    return gt_core_holder_destroy(game, slot);
}

} // namespace

// Scales the holder's two members and applies the transform when mode is 2.
GT_FUNCTION(0x0897DC1Cu, MTransform_scale, Word, (Game &game, u32, u32 source, u32 mode, u32 holder)) {
    return combine_member_floats(game, source, mode, holder, 0x0897D704u);
}

// Translates by the holder's two member values when mode is 2.
GT_FUNCTION(0x0897DCECu, MTransform_translate, Word, (Game &game, u32, u32 source, u32 mode, u32 holder)) {
    return combine_member_floats(game, source, mode, holder, 0x0897D7F4u);
}

} // namespace gt::game
