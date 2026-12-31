// Functions that share the helpers of this file.
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C0.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

} // namespace

// Finds the entry under key 0x08D69170 in a stack record; if there, fills the attributes of a new record and stores it in the holder `self`.
// Returns the lookup's 0 or what the last destroy leaves.
GT_FUNCTION(0x08A2B6F4u, MSystemUtility_getAdHocInfo, Word, (Game &game, u32 self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u8, local_20, 0x20u);
    GT_LOCAL(u8, local_28, 0x28u);
    const u32 found = get_adhoc_parameters(game, &g_network_manager, frame.at(0x1Cu));
    if (found == 0u) return found;

    GT_LOCAL(u32, key, 0x18u);
    func_08A6BA44(game, &key);
    const u32 handle = get_or_insert_value_by_text(game, &key, text_08CAC004);

    GT_LOCAL(u32, slot, 0x14u);
    adhoc_new_integer_object(game, address_of(slot), word(game, frame.at(0x1Cu)));
    assign_and_destroy(game, handle, address_of(slot));

    const u32 second = get_or_insert_value_by_text(game, &key, text_08CAC00C);
    GT_LOCAL(u32, first_slot, 0xCu);
    GT_LOCAL(u32, second_slot, 0x10u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&first_slot), &local_20, frame.at(0x01u));
    StringObject_make(game, &second_slot, &first_slot);
    assign_and_destroy(game, second, address_of(second_slot));

    release_string(game, first_slot);

    const u32 third = get_or_insert_value_by_text(game, &key, text_08CAC018);
    make_holder_from_source(game, address_of(local_8), &local_28, 6u, 0x10u);
    assign_and_destroy(game, third, address_of(local_8));

    GT_LOCAL(u32, fourth_slot, 4u);
    Holder_copy_3(game, address_of(fourth_slot), &key);
    assign_and_destroy(game, self, address_of(fourth_slot));
    return gt_core_holder_destroy(game, &key);
}

// (holder, source): asks *source (virtual slot 0xC) for a text, removes at most one character at the match of 0x08CB07C4 and of
// 0x08CB07C8, and stores the result in *holder.
GT_FUNCTION(0x08A6EB58u, adhoc_init_26B010_chop, Void, (Game &game, u32 holder, Ptr<Object_08A6EB58_1> source)) {
    GT_FRAME(0x20u);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, original, 8u);
    GT_LOCAL(Object_08C008DC, text, 0xCu);
    call_virtual(game, object, 0xCu, {address_of(original), object});
    String_copy(game, pointer_cast<Object_08B88F44>(&text), &original);

    for (const u32 pattern : {data_adhoc_pattern_1.address, data_adhoc_pattern_2.address}) {
        u32 position = find_last_substring(game, &text, pattern, 0xFFFFFFFFu, 1u);
        if (position == 0xFFFFFFFFu) continue;
        const u32 length = word(game, text.f0 - 0xCu);
        u32 remaining = length - position;
        const bool past_end = length < position;
        if (past_end) {
            // Should the report return, its result is taken as the remaining length and the position is what it left in a1.
            const GuestResult report = call_address(game, 0x08B5AEDCu, {text_08CB0740});
            remaining = report.v0;
            position = report.a1;
        }
        mutate_string_gap(game, pointer_cast<Object_08B8634C>(&text), position, remaining < 2u ? remaining : 1u, 0u);
        if (past_end) break;
    }

    GT_LOCAL(u32, result, 4u);
    StringObject_make(game, &result, &text.f0);
    assign_and_destroy(game, holder, address_of(result));
    release_string(game, text.f0);
    release_string(game, original);
}

} // namespace gt::game
