// Functions that share the helpers of this file.
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct Plan {
    u32 create;     // (holder, key source): builds the key holder from the caller's a1
    u32 lookup;     // (object) → the record the member works on
    u32 convert;    // (record) → the value inserted
    u32 insert;     // (holder, value): builds the value holder at the frame's first word
    u32 null_text;  // the assert's text when the created holder's object is null
};

// The body. v0 ends as the last release's result, as the original's `jr $ra` does.
u32 insert_converted(Game &game, u32 destination, u32 key_source, const Plan &plan) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 4u);
    GT_LOCAL(u32, result, 0u);
    call_address(game, plan.create, {address_of(temporary), key_source});
    const u32 object = temporary;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 found = call_address(game, plan.lookup, {object}).v0;
    gt_core_holder_destroy(game, &temporary);
    const u32 value = call_address(game, plan.convert, {found}).v0;
    call_address(game, plan.insert, {address_of(result), value});
    if (destination != address_of(result)) (void)gt_core_holder_reset(game, destination, result);
    return gt_core_holder_destroy(game, &result);
}

} // namespace

// 0x0882F674: create 0x088297A8, lookup 0x088294D0 (`*(object + 0x18)`), convert 0x0885EA5C, insert 0x08A97A6C.
GT_FUNCTION(0x0882F674u, MOrganizer_checkReadySession, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088297A8u, 0x088294D0u, 0x0885EA5Cu, 0x08A97A6Cu, text_08C9A2F8});
}

// 0x0882FCF4: the same plan, convert 0x0885EBDC.
GT_FUNCTION(0x0882FCF4u, MOrganizer_inSession, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088297A8u, 0x088294D0u, 0x0885EBDCu, 0x08A97A6Cu, text_08C9A2F8});
}

// 0x0882FD88: convert 0x0885EBFC.
// 0x08833AFC: convert 0x08862A90.
// 0x08839204: create 0x08838FBC, lookup 0x08838DC4, convert 0x08931784, insert 0x08A85B1C, text 0x08C9BBF8.
GT_FUNCTION(0x08839204u, mRaceSpec_entry_num, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x08838FBCu, 0x08838DC4u, 0x08931784u, 0x08A85B1Cu, text_08C9BBF8});
}

// 0x08839298: convert 0x0893205C.
GT_FUNCTION(0x08839298u, mRaceSpec_registerd_num, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x08838FBCu, 0x08838DC4u, 0x0893205Cu, 0x08A85B1Cu, text_08C9BBF8});
}

// 0x08839440: convert 0x08931790.
// 0x088394D4: convert 0x0893170C.
GT_FUNCTION(0x088394D4u, mRaceSpec_penalty_level, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x08838FBCu, 0x08838DC4u, 0x0893170Cu, 0x08A85B1Cu, text_08C9BBF8});
}

// 0x08839568: convert 0x089318B8.
// 0x088395FC: convert 0x089318C4.
GT_FUNCTION(0x088395FCu, mRaceSpec_weight_limit, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x08838FBCu, 0x08838DC4u, 0x089318C4u, 0x08A85B1Cu, text_08C9BBF8});
}

// 0x088398D4: convert 0x089316DC.
GT_FUNCTION(0x088398D4u, MRaceSpec_getInitialSlotID, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x08838FBCu, 0x08838DC4u, 0x089316DCu, 0x08A85B1Cu, text_08C9BBF8});
}

// 0x08841C70: create 0x088418B4, lookup 0x0884177C, convert 0x0888EB90, insert 0x08A5FA8C, text 0x08C9C584.
GT_FUNCTION(0x08841C70u, mReplayInfo_buffer_size, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088418B4u, 0x0884177Cu, 0x0888EB90u, 0x08A5FA8Cu, text_08C9C584});
}

// 0x088421FC: convert 0x0888EBBC, insert 0x08848DB8.
GT_FUNCTION(0x088421FCu, MReplayInfo_getRaceParameter, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088418B4u, 0x0884177Cu, 0x0888EBBCu, 0x08848DB8u, text_08C9C584});
}

// 0x08842290: convert 0x0888EBC8, insert 0x0884642C.
// 0x08842324: convert 0x0888EBD4, insert 0x08845694.
GT_FUNCTION(0x08842324u, MReplayInfo_getGadgetCondition, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088418B4u, 0x0884177Cu, 0x0888EBD4u, 0x08845694u, text_08C9C584});
}

// 0x08844C88: create 0x088447E8, lookup 0x08844634, convert 0x08893D14, insert 0x08A85B1C, text 0x08C9C948.
GT_FUNCTION(0x08844C88u, MGadgetCondition_getUnitNum, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088447E8u, 0x08844634u, 0x08893D14u, 0x08A85B1Cu, text_08C9C948});
}

// 0x0884DD14: create 0x0884D660, lookup 0x0884D3D8, convert 0x0889779C, insert 0x08A85B1C, text 0x08C9D198.
GT_FUNCTION(0x0884DD14u, MCarDriverParameter_getControllerPort, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x0884D660u, 0x0884D3D8u, 0x0889779Cu, 0x08A85B1Cu, text_08C9D198});
}

// 0x0884E468: convert 0x08897094.
// 0x088556D8: create 0x088547C4, lookup 0x08854678, convert 0x088A6028, insert 0x08A85B1C, text 0x08C9E188.
GT_FUNCTION(0x088556D8u, MCarParameter_isVacant, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088547C4u, 0x08854678u, 0x088A6028u, 0x08A85B1Cu, text_08C9E188});
}

// 0x088564B0: convert 0x088A6144.
GT_FUNCTION(0x088564B0u, MCarParameter_getColorMax, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088547C4u, 0x08854678u, 0x088A6144u, 0x08A85B1Cu, text_08C9E188});
}

// 0x08856544: convert 0x088A5984.
// 0x088574F0: convert 0x088A5804.
// 0x08857704: convert 0x088A7618.
GT_FUNCTION(0x08857704u, MCarParameter_getPP1000Scratch, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x088547C4u, 0x08854678u, 0x088A7618u, 0x08A85B1Cu, text_08C9E188});
}

// 0x08A1B720: create 0x08A1B570, lookup 0x08A1B3CC, convert 0x08A1B388, insert 0x08A85B1C, text 0x08CAA104.
// 0x08A1B7B4: convert 0x08A1B390.
// 0x08A1B848: convert 0x08A1B398.
GT_FUNCTION(0x08A1B848u, MVoucher_buildIndex, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x08A1B570u, 0x08A1B3CCu, 0x08A1B398u, 0x08A85B1Cu, text_08CAA104});
}

} // namespace gt::game
