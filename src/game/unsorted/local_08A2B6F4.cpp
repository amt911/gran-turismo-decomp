// Functions that share the helpers of this file.
#include "gt/types/08A6.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Stores the object held in `slot` into the holder `target` (unless they are the same holder), then destroys `slot`.
u32 assign_and_destroy(Game &game, u32 target, u32 slot) {
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// Drops one use of the string whose characters are at `data`; the shared empty string is left alone.
void release_string(Game &game, u32 data) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
}

} // namespace

// Finds the entry under key 0x08D69170 in a stack record; if there, fills the attributes of a new record and stores it in the holder `self`.
// Returns the lookup's 0 or what the last destroy leaves.
GT_FUNCTION(0x08A2B6F4u, MSystemUtility_getAdHocInfo, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 found = func_08B32138(game, 0x08D69170u, frame.at(0x1Cu));
    if (found == 0u) return found;

    const u32 key = frame.at(0x18u);
    func_08A6BA44(game, key);
    const u32 handle = func_08A6BBE8(game, key, 0x08CAC004u);

    const u32 slot = frame.at(0x14u);
    adhoc_new_integer_object(game, slot, word(game, frame.at(0x1Cu)));
    assign_and_destroy(game, handle, slot);

    const u32 second = func_08A6BBE8(game, key, 0x08CAC00Cu);
    const u32 first_slot = frame.at(0x0Cu);
    const u32 second_slot = frame.at(0x10u);
    func_08B85EB8(game, first_slot, frame.at(0x20u), frame.at(0x01u));
    func_08A6D2D4(game, second_slot, first_slot);
    assign_and_destroy(game, second, second_slot);

    release_string(game, word(game, first_slot));

    const u32 third = func_08A6BBE8(game, key, 0x08CAC018u);
    func_08A950D0(game, frame.at(0x08u), frame.at(0x28u), 6u, 0x10u);
    assign_and_destroy(game, third, frame.at(0x08u));

    const u32 fourth_slot = frame.at(0x04u);
    func_08A76ABC(game, fourth_slot, key);
    assign_and_destroy(game, self, fourth_slot);
    return gt_core_holder_destroy(game, key);
}

// (holder, source): asks *source (virtual slot 0xC) for a text, removes at most one character at the match of 0x08CB07C4 and of
// 0x08CB07C8, and stores the result in *holder.
GT_FUNCTION(0x08A6EB58u, adhoc_init_26B010_chop, Void, (Game &game, u32 holder, Ptr<Object_08A6EB58_1> source)) {
    Frame frame(game, 0x20u);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 original = frame.at(8u);
    const u32 text = frame.at(0xCu);
    call_virtual(game, object, 0xCu, {original, object});
    func_08B88F44(game, text, original);

    for (const u32 pattern : {0x08CB07C4u, 0x08CB07C8u}) {
        u32 position = func_08C008DC(game, text, pattern, 0xFFFFFFFFu, 1u);
        if (position == 0xFFFFFFFFu) continue;
        const u32 length = word(game, word(game, text) - 0xCu);
        u32 remaining = length - position;
        const bool past_end = length < position;
        if (past_end) {
            // Should the report return, its result is taken as the remaining length and the position is what it left in a1.
            const GuestResult report = call_address(game, 0x08B5AEDCu, {0x08CB0740u});
            remaining = report.v0;
            position = report.a1;
        }
        func_08B8634C(game, text, position, remaining < 2u ? remaining : 1u, 0u);
        if (past_end) break;
    }

    const u32 result = frame.at(4u);
    func_08A6D2D4(game, result, text);
    assign_and_destroy(game, holder, result);
    release_string(game, word(game, text));
    release_string(game, word(game, original));
}

} // namespace gt::game
