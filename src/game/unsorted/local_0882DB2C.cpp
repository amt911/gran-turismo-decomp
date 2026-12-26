// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared helper: when count is positive, builds an object from source, reads a member and stores the converted result.
void convert_object_and_member(Game &game, u32 target, u32 source, u32 count, u32 holder,
                               u32 build, u32 query, u32 method, u32 convert, u32 store) {
    Frame frame(game, 0x30u);
    const u32 outer = frame.at(4u);
    const u32 result = frame.at(0u);
    if (static_cast<s32>(count) <= 0) return;
    call_address(game, build, {outer, source});
    const u32 object = word(game, outer);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 object_value = call_address(game, query, {object}).v0;
    gt_core_holder_destroy(game, outer);
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    const u32 member_value = call_virtual(game, member, method, {member}).v0;
    const u32 converted = call_address(game, convert, {object_value, member_value}).v0;
    call_address(game, store, {result, converted});
    if (target != result) gt_core_holder_reset(game, target, word(game, result));
    gt_core_holder_destroy(game, result);
}

} // namespace

// Builds the riding driver object, converts its driver member and stores the boolean result into target when count is positive.
GT_FUNCTION(0x0882DB2Cu, MOrganizer_rideDriver, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885FC2Cu, 0x08A97A6Cu);
}

// Builds the riding driver object, converts its driver member and stores the integer riding driver index into target.
GT_FUNCTION(0x0882DC08u, MOrganizer_getRidingDriverIndex, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E5A0u, 0x08A85B1Cu);
}

// Builds the riding driver object, converts its driver member and stores the integer riding slot ID into target.
GT_FUNCTION(0x0882DCE4u, MOrganizer_getRidingSlotID, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E5BCu, 0x08A85B1Cu);
}

// Builds the riding driver object, converts its driver member and stores the integer driving slot ID into target.
GT_FUNCTION(0x0882DDC0u, MOrganizer_getDrivingSlotID, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E61Cu, 0x08A85B1Cu);
}

// Builds the riding driver object, converts its driver member and stores the integer account ID into target.
GT_FUNCTION(0x0882E058u, MOrganizer_getAccountID, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E570u, 0x08A85B1Cu);
}

// Builds the riding driver object, converts its driver member and stores the integer entry state into target.
GT_FUNCTION(0x0882E390u, MOrganizer_getEntryState, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E4C4u, 0x08A85B1Cu);
}

// Builds the riding driver object, converts its driver member and stores the integer running state into target.
GT_FUNCTION(0x0882E46Cu, MOrganizer_getRunningState, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E4D0u, 0x08A85B1Cu);
}

// Builds the riding driver object, converts its driver member and stores the boolean pit-work state into target.
GT_FUNCTION(0x0882E7D4u, MOrganizer_completeVehiclePitWork, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885F80Cu, 0x08A97A6Cu);
}

// Builds the riding driver object, converts its driver member and stores the integer camera target into target.
GT_FUNCTION(0x0882EA74u, MOrganizer_getCameraTarget, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E6D0u, 0x08A85B1Cu);
}

// Builds the riding driver object, converts its driver member and stores the boolean wait state into target.
GT_FUNCTION(0x0882F1B8u, MOrganizer_waitOtherEntries, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885E81Cu, 0x08A97A6Cu);
}

// Builds the riding driver object, converts its driver member and stores the boolean racer wait state into target.
GT_FUNCTION(0x0882F294u, MOrganizer_waitRegularRacers, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x3Cu, 0x0885EA28u, 0x08A97A6Cu);
}

// Builds the riding driver object, reads its reload member at 0x30 and stores the boolean reload result into target.
GT_FUNCTION(0x08830EF0u, MOrganizer_syncReloadCourse, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088297A8u, 0x088294D0u, 0x30u, 0x0885FE4Cu, 0x08A97A6Cu);
}

// Builds the race spec object, converts its prize member and stores the integer prize into target.
GT_FUNCTION(0x08839690u, MRaceSpec_getPrize, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x08838FBCu, 0x08838DC4u, 0x3Cu, 0x08931990u, 0x08A85B1Cu);
}

// Builds the race spec object, converts its launch-position member and stores the integer launch position into target.
GT_FUNCTION(0x08839968u, MRaceSpec_getLaunchPosition, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x08838FBCu, 0x08838DC4u, 0x3Cu, 0x08931AFCu, 0x08A85B1Cu);
}

// Builds the race parameter object, converts its launch-speed member and stores the integer launch speed into target.
GT_FUNCTION(0x0884B06Cu, MRaceParameter_getLaunchSpeed, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x08847008u, 0x08846E50u, 0x3Cu, 0x088D4E24u, 0x08A85B1Cu);
}

// Builds the race parameter object, converts its launch-position member and stores the integer launch position into target.
GT_FUNCTION(0x0884B148u, MRaceParameter_getLaunchPosition, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x08847008u, 0x08846E50u, 0x3Cu, 0x088D61C4u, 0x08A85B1Cu);
}

// Builds the race parameter object, converts its event-V member and stores the integer event value into target.
GT_FUNCTION(0x0884BCCCu, MRaceParameter_getEventV, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x08847008u, 0x08846E50u, 0x3Cu, 0x088D6218u, 0x08A85B1Cu);
}

// Builds the race parameter object, converts its grid-number member and stores the integer grid number into target.
GT_FUNCTION(0x0884BE84u, MRaceParameter_getGridNum, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x08847008u, 0x08846E50u, 0x3Cu, 0x088D636Cu, 0x08A85B1Cu);
}

// Builds the race parameter object, converts its grid-slot member and stores the integer grid slot ID into target.
GT_FUNCTION(0x0884BF60u, MRaceParameter_getSlotIDOnGrid, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x08847008u, 0x08846E50u, 0x3Cu, 0x088D6294u, 0x08A85B1Cu);
}

// Builds the car parameter object, converts its tire-category member and stores the boolean category result into target.
GT_FUNCTION(0x08855F30u, MCarParameter_hasTireCategory, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    convert_object_and_member(game, target, source, count, holder, 0x088547C4u, 0x08854678u, 0x3Cu, 0x088A5DB8u, 0x08A97A6Cu);
}

} // namespace gt::game
