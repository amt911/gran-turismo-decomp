// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destroys every holder (one word each) in the range [first, last).
void destroy_holders(Game &game, u32 first, u32 last) {
    Frame frame(game, 0x10u);
    for (u32 holder = first; holder != last; holder += 4u) gt_core_holder_destroy(game, holder);
}

} // namespace

// When `apply` is positive, sets the replay mode of the race operator taken from the context to the value (virtual +0x30)
// of the object held at `holder`.
GT_FUNCTION(0x08824DA0u, MRaceOperator_setReplayMode, Void, (Game &game, u32, u32 context, u32 apply, u32 holder)) {
    Frame frame(game, 0x20u);
    if (signed_of(apply) <= 0) return;
    const u32 slot = frame.at(0u);
    func_088248E4(game, slot, context);
    const u32 held = word(game, slot);
    if (held == 0u) gt_core_null_object_check(game);
    const u32 operator_object = word(game, held + 0x14u);
    gt_core_holder_destroy(game, slot);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 mode = call_virtual(game, object, 0x30u, {object}).v0;
    RaceOperator_set_replay_mode(game, operator_object, mode);
}

// Passes three sums of floats of the object at self+0xC, each converted by 0x08B70F28, to 0x08B96B54 on the output under
// the keys 0x08C9F858, 0x08C9F868 and 0x08C9F878.
GT_FUNCTION(0x08871614u, func_08871614, Void, (Game &game, u32 self, u32 output)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, self + 0xCu);
    const float x = float_at(game, source + 0x1Cu) + float_at(game, source + 4u);
    const float y = float_at(game, source + 0x40u) + float_at(game, source + 0x28u);
    const float z = float_at(game, source + 0x4Cu) + float_at(game, source + 0x64u);
    const u64 first = func_08B70F28(game, x);
    func_08B96B54(game, output, 0x08C9F858u, static_cast<u32>(first), static_cast<u32>(first >> 32));
    const u64 second = func_08B70F28(game, y);
    func_08B96B54(game, output, 0x08C9F868u, static_cast<u32>(second), static_cast<u32>(second >> 32));
    const u64 third = func_08B70F28(game, z);
    frame.close();
    func_08B96B54(game, output, 0x08C9F878u, static_cast<u32>(third), static_cast<u32>(third >> 32));
}

// Clears the pointer pair at +0x14 of the object held by `self` and releases the control block that was at +0x18.
GT_FUNCTION(0x089069ACu, func_089069AC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, self);
    const u32 block = word(game, inner + 0x18u);
    put(game, inner + 0x14u, 0u);
    put(game, inner + 0x18u, 0u);
    if (block == 0u) return inner;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const u32 table = word(game, block);
    const u32 destroy = word(game, table + 0xCu);
    frame.close();
    low_word_before(game, table);
    high_word_before(game, block + 8u);
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Destructor of the object without freeing it: releases its two members and leaves the base vtable.
GT_FUNCTION(0x08BBBD1Cu, func_08BBBD1C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 list_begin = word(game, self + 0x10u);
    const u32 list_end = word(game, self + 0x14u);
    put(game, self, 0x08CC40C0u);
    func_08BBB838(game, list_begin, list_end);
    const u32 list = word(game, self + 0x10u);
    if (list != 0u) gt_libc_free(game, list);
    func_08BBBA34(game, word(game, self + 4u), word(game, self + 8u));
    const u32 buffer = word(game, self + 4u);
    if (buffer != 0u) gt_libc_free(game, buffer);
    put(game, self, 0x08CC4040u);
    return 0x08CC4040u;
}

// Destroys the holders in [first, last).
GT_FUNCTION(0x08C2AD88u, func_08C2AD88, Void, (Game &game, u32 first, u32 last, u32)) {
    destroy_holders(game, first, last);
}

// Destroys the holders in [first, last).
GT_FUNCTION(0x08C3BB10u, func_08C3BB10, Void, (Game &game, u32 first, u32 last, u32)) {
    destroy_holders(game, first, last);
}

} // namespace gt::game
