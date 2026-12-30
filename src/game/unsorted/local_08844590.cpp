// Functions that share the helpers of this file.
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 build_and_assign(Game &game, u32 owner, u32 argument, u32 size, u32 constructor, u32 insert, bool narrow_argument) {
    GT_FRAME(0x20u);
    const u32 argument_value = narrow_argument ? (argument & 0xFFu) : argument;
    const u32 object = allocate_memory(game, size, 4u);
    call_address(game, constructor, {object, argument_value});
    put(game, frame.at(0u), object);
    return call_address(game, insert, {owner, frame.at(0u)}).v0;
}

} // namespace

GT_FUNCTION(0x08844590u, mRaceBuildParameter_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08844478u, 0x08A76AB4u, false);
}

GT_FUNCTION(0x088456F4u, mGadgetCondition_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x088455D4u, 0x08A76AB4u, false);
}

GT_FUNCTION(0x0884648Cu, mGameCondition_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08846374u, 0x08A76AB4u, false);
}

GT_FUNCTION(0x08848E18u, mRaceParameter_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08848D00u, 0x08A76AB4u, false);
}

GT_FUNCTION(0x0884F6D4u, mCarDriverParameter_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x0884F5BCu, 0x08A76AB4u, false);
}

GT_FUNCTION(0x08857CA4u, assign_new_car_parameter, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08857BECu, 0x08A76AB4u, true);
}

GT_FUNCTION(0x08857D04u, assign_new_car_parameter_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08857BECu, 0x08A76AB4u, true);
}

// mTransform_new_object_for_2 with other constants:
GT_FUNCTION(0x0897D870u, mTransform_new_object_for, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x38u, 0x0897D76Cu, 0x08A76AB4u, false);
}

GT_FUNCTION(0x0897E04Cu, mTransform_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x38u, 0x0897D76Cu, 0x08A76AB4u, false);
}

GT_FUNCTION(0x089A75E4u, mRootTransition_new_object_for, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x3Cu, 0x089A6D70u, 0x08A76AB4u, false);
}

GT_FUNCTION(0x089E4CB8u, build_and_assign_object, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x28u, 0x08A12534u, 0x089FE2D8u, false);
}

GT_FUNCTION(0x089F5380u, Class_08CCFB80_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x24u, 0x089F51E4u, 0x089E4C0Cu, false);
}

GT_FUNCTION(0x089FCED0u, mExternalNode_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x6Cu, 0x089FCD60u, 0x089BAC44u, false);
}

GT_FUNCTION(0x08A04294u, mColorObject_new_object_for, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x40u, 0x08A03BB8u, 0x08A76AB4u, false);
}

GT_FUNCTION(0x08A19064u, build_and_assign_object_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x18u, 0x08A18EB8u, 0x08A5D40Cu, false);
}

GT_FUNCTION(0x08A2DD40u, mPDINetworkUserId_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08A2DC28u, 0x08A76AB4u, false);
}

GT_FUNCTION(0x08A3E8C0u, mGpb_new_object_for, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08A3E7FCu, 0x08A76AB4u, false);
}

GT_FUNCTION(0x08A3E920u, mGpb_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x1Cu, 0x08A3E7FCu, 0x08A76AB4u, false);
}

GT_FUNCTION(0x08A55F30u, Class_08CD20C0_new_object_for_2, Word, (Game &game, u32 owner, u32 a1)) {
    return build_and_assign(game, owner, a1, 0x14u, 0x08A55D70u, 0x08A7263Cu, false);
}

} // namespace gt::game
