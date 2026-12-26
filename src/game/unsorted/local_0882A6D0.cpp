// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds an object from source into a stack slot, queries it, releases it, reads two member values through
// virtual slot 0x3C and passes all three results to finish. count below 2 leaves the holder untouched.
void apply_object_and_member_pair(Game &game, u32 build, u32 query, u32 finish, u32 source, u32 count, u32 holder) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(0u);
    if (static_cast<s32>(count) < 2) return;
    call_address(game, build, {slot, source});
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 object_value = call_address(game, query, {object}).v0;
    gt_core_holder_destroy(game, slot);
    const u32 first = word(game, holder);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 second = word(game, holder + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = call_virtual(game, second, 0x3Cu, {second}).v0;
    call_address(game, finish, {object_value, first_value, second_value});
}

} // namespace

// Applies the riding driver index pair to the holder when count is at least 2.
GT_FUNCTION(0x0882A6D0u, MOrganizer_setRidingDriverIndex, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_object_and_member_pair(game, 0x088297A8u, 0x088294D0u, 0x08860AD0u, source, count, holder);
}

// Applies the camera window controller port pair to the holder when count is at least 2.
GT_FUNCTION(0x0882B240u, MOrganizer_setCameraWindowControllerPort, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_object_and_member_pair(game, 0x088297A8u, 0x088294D0u, 0x0885E740u, source, count, holder);
}

// Applies the delay start second pair to the holder when count is at least 2.
GT_FUNCTION(0x0884787Cu, MRaceParameter_setDelayStartSecond, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_object_and_member_pair(game, 0x08847008u, 0x08846E50u, 0x088D4D04u, source, count, holder);
}

} // namespace gt::game
