// Functions that share the helpers of this file.
#include "gt/globals/08C9B.hpp"
#include "gt/functions/0883.hpp"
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
// 0x0882FCF4: the same plan, convert 0x0885EBDC.
// 0x0882FD88: convert 0x0885EBFC.
// 0x08833AFC: convert 0x08862A90.
// 0x08839204: create 0x08838FBC, lookup 0x08838DC4, convert 0x08931784, insert 0x08A85B1C, text 0x08C9BBF8.
// 0x08839298: convert 0x0893205C.
// 0x08839440: convert 0x08931790.
// 0x088394D4: convert 0x0893170C.
// 0x08839568: convert 0x089318B8.
GT_FUNCTION(0x08839568u, mRaceSpec_need_tire, Word, (Game &game, u32 destination, u32 key_source)) {
    return insert_converted(game, destination, key_source, {0x08838FBCu, 0x08838DC4u, 0x089318B8u, 0x08A85B1Cu, text_08C9BBF8});
}

} // namespace gt::game
