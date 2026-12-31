// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0899.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference to the string whose characters are at `data` and frees its cell when it was the last one.
// The shared empty string is left alone.
void release_string(Game &game, u32 data) {
    const u32 cell = data - 0xCu;
    if (cell == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, cell);
}

// When `count` is at least 2: asks the two objects at `holder` for their virtual +0x3C (both checked) and passes the two
// results to `target`; `normalize` turns the second into 0 or 1. The frame is given back before that last jump.
void tail_after_two_virtuals(Game &game, u32 count, u32 holder, void (*target)(Game &, u32, u32), bool normalize) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(count) < 2) return;
    const u32 first = word(game, holder);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 left = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 second = word(game, holder + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    u32 right = call_virtual(game, second, 0x3Cu, {second}).v0;
    if (normalize) right = right != 0u ? 1u : 0u;
    frame.close();
    target(game, left, right);
}

} // namespace

// With `count` >= 2 passes the virtual +0x3C of both objects at `holder` to func_0892B904, the second one as a flag.
GT_FUNCTION(0x088375E0u, MController_setVibration, Void, (Game &game, u32, u32 count, u32 holder)) {
    tail_after_two_virtuals(game, count, holder, func_0892B904, true);
}

// With `count` >= 2 passes the virtual +0x3C of both objects at `holder` to func_0892B92C.
GT_FUNCTION(0x0883768Cu, MController_setFFBlevel, Void, (Game &game, u32, u32 count, u32 holder)) {
    tail_after_two_virtuals(game, count, holder, func_0892B92C, false);
}

// With `count` >= 2 passes the virtual +0x3C of both objects at `holder` to func_0892B954, the second one as a flag.
GT_FUNCTION(0x08837738u, MController_setFFBassist, Void, (Game &game, u32, u32 count, u32 holder)) {
    tail_after_two_virtuals(game, count, holder, func_0892B954, true);
}

// Walks the list of names that starts at push_name_list_node(0) and looks each one up in the tree of `self`.
GT_FUNCTION(0x0899A660u, register_listed_names_2, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    GT_FRAME(0x50u);
    register_singleton_instance_names(game, self);
    for (Ptr<Object_0899A660_node> node = push_name_list_node(game, 0u); node != 0u; node = node->next) {
        String_from_text(game, frame.at(4u), node->f0, frame.at(2u));
        String_copy(game, frame.at(0x10u), frame.at(4u));
        put(game, frame.at(0x14u), node);
        const u64 named = find_or_insert_string_key_3(game, self, frame.at(0x10u));
        const u32 low = static_cast<u32>(named);
        const u32 high = static_cast<u32>(named >> 32);
        put(game, frame.at(0x24u), high);
        put(game, frame.at(0x8u), low);
        put8(game, frame.at(0xCu), high);
        put(game, frame.at(0x20u), low);
        release_string(game, word(game, frame.at(0x10u)));
        release_string(game, word(game, frame.at(4u)));
    }
}

} // namespace gt::game
