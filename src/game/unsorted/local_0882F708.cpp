// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a value at frame +4 with `build`, reports a null one through the null check, unwraps it with `unwrap`,
// destroys the temporary, makes a long object from `produce` at frame +0, assigns it to `target` and destroys it.
u32 value_from_pair(Game &game, u32 target, u32 build, u32 unwrap, u32 produce) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    call_address(game, build, {address_of(temporary)});
    u32 value = temporary;
    if (value == 0u) gt_core_null_object_check(game);
    value = call_address(game, unwrap, {value}).v0;
    gt_core_holder_destroy(game, &temporary);
    const GuestResult produced = call_address(game, produce, {value});
    adhoc_new_long_object(game, &local_0, produced.a1, produced.v0, produced.v1);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// 0x0882F708(target): a value object at frame +4 gives func_088294D0, is destroyed, func_0885EBD0's 64-bit
// answer (and its a1) goes into adhoc_new_long_object at frame +0, which is assigned to the target and destroyed.
GT_FUNCTION(0x0882F708u, MOrganizer_getNetworkCourseCode, Word, (Game &game, u32 target, u32)) {
    return value_from_pair(game, target, 0x088297A8u, 0x088294D0u, 0x0885EBD0u);
}

// 0x0883916C(target): the value object at frame +4 is unwrapped, destroyed, and func_08931970's 64-bit answer
// goes into adhoc_new_long_object at frame +0, which is assigned to the target and destroyed.
GT_FUNCTION(0x0883916Cu, mRaceSpec_course, Word, (Game &game, u32 target, u32)) {
    return value_from_pair(game, target, 0x08838FBCu, 0x08838DC4u, 0x08931970u);
}

// Validates a replay header (record = record, or 0; big-endian words, magic "RPLY"): 1 when its stored values match
// the ones the game computes now, 0 otherwise or for a null record.
GT_FUNCTION(0x0888FC28u, is_replay_header_valid, Word, (Game &game, u32 record)) {
    Frame frame(game, 0x40u);
    Game &entry_game = game;
    Saved saved(entry_game.rt, entry_game.ctx, frame,
                {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                 {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    if (record == 0u) return 0u;
    const u32 value_98 = func_088D4800(game);
    const u32 value_9C = get_total_size(game);
    const u32 value_A8 = func_08894020(game);
    const u32 value_B8 = func_088A1978(game);
    const u32 value_C0 = func_088A6C78(game);
    const u32 value_C4 = get_size_aligned_to_sixteen(game);
    const u32 value_E4 = func_088D06A4(game);
    const u32 value_C8 = compute_aligned_total_size(game);
    const u32 value_D0 = func_088975C8(game);
    put(game, frame.at(4u), value_D0);
    const u32 value_D4 = get_aligned_size(game);
    put(game, frame.at(0u), value_D4);
    const auto field = [&](u32 offset) { return __builtin_bswap32(word(game, record + offset)); };
    u32 valid = 0u;
    if (field(0u) == 0x52504C59u && func_0888FC14(game, record) != 0u &&
        signed_of(func_088A364C(game)) >= signed_of(field(0x10u)) &&
        value_98 == field(0x98u) && value_9C == field(0x9Cu) && value_A8 == field(0xA8u) &&
        value_B8 == field(0xB8u) && value_C0 == field(0xC0u) && value_C4 == field(0xC4u)) {
        const u32 optional = field(0xE4u);
        if ((optional == 0u || value_E4 == optional) && value_C8 == field(0xC8u) &&
            word(game, frame.at(4u)) == field(0xD0u) && word(game, frame.at(0u)) == field(0xD4u)) {
            valid = 1u;
        }
    }
    return valid;
}

} // namespace gt::game
