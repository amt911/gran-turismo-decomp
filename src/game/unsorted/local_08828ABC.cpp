// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Script property "window_max" of the race operator found through `source`: with arguments, sets it from the first one;
// without, stores a new integer object with its value into the holder `out`.
GT_FUNCTION(0x08828ABCu, MRaceOperator_window_max, Word, (Game &game, u32 out, u32 source, u32 argc, Ptr<Object_08828ABC_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    mRaceOperator_holder_from(game, &holder, source);
    const Ptr<Object_08828ABC_object> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885BBB0> store = object->store;
    gt_core_holder_destroy(game, &holder);
    if (signed_of(argc) > 0) {
        const u32 argument = args->f0;
        if (argument == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, argument, 0x3Cu, {argument}).v0;
        return RaceOperator_set_window_max(game, store, value);
    }
    const u32 current = RaceOperator_window_max(game, store);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), current);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    return gt_core_holder_destroy(game, &result);
}

// Sets the owner's selector (+0x4C) from the source, blends the two selected slots at the source's weight into a temporary,
// copies the temporary into the owner's block at +0x3698 and destroys its entries, last first.
GT_FUNCTION(0x0889E534u, Class_08CC2460_apply_blended_slot_values, Word, (Game &game, Ptr<Object_0889DD7C> owner, Ptr<Object_0889E534_1> source)) {
    GT_FRAME(0x100u);
    const Ptr<Object_08B1BE30> selector = address_of(owner->requested_slot_list);
    cache_value_for_key(game, selector, source->f10);
    const s32 first_index = signed_of(selector->first_index);
    const s32 second_index = signed_of(selector->second_index);
    const Ptr<Object_0888233C_1> first_slot = first_index < 0 ? nullptr : address_of(owner->slots[first_index]);
    const Ptr<Object_0888233C_1> second_slot = second_index < 0 ? nullptr : address_of(owner->slots[second_index]);
    const Ptr<Object_0886FA90> block = address_of(owner->block);
    const float weight = source->weight;
    const u32 blended = frame.at(0u);
    reset_blend_from_source(game, blended, first_slot, second_slot, weight);

    const Ptr<Object_0886AF24> field_8 = word(game, blended + 8u);
    const Ptr<Object_08870FBC_second_obj> field_10 = word(game, blended + 0x10u);
    const u32 field_14 = word(game, blended + 0x14u);
    block->content = field_8;
    block->record_holder = word(game, blended + 0xCu);
    block->second_obj = field_10;
    block->f14 = field_14;

    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0889E534_from> from = blended + 0x18u + i * 0x1Cu;
        const Ptr<Object_088845A0_second_array> to = address_of(block->second_array[i]);
        const u32 value_18 = from->f18;
        const u32 value_4 = from->f4;
        const u32 value_8 = from->f8;
        const u32 value_c = from->fC;
        const u32 value_10 = from->f10;
        to->f4 = value_4;
        to->f8 = value_8;
        to->fC = value_c;
        to->f10 = value_10;
        to->f18 = value_18;
    }
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0889E534_from_v2> from = blended + 0x88u + i * 0x14u;
        const Ptr<Object_088845A0_element_v2> to = address_of(block->f88[i]);
        const u32 value_10 = from->f10;
        const u32 value_4 = from->f4;
        const u32 value_8 = from->f8;
        const u32 value_c = from->fC;
        to->f4 = value_4;
        to->f8 = value_8;
        to->fC = value_c;
        to->f10 = value_10;
    }

    put(game, blended, methods_08CC2590);
    put(game, blended + 4u, methods_08CC26B4);
    // Virtual slot 0 of each entry; v0 holds the table and v1 the method when the callee starts.
    const auto destroy = [&](Ptr<Object_0889E534_entry_destroy> entry) {
        const Ptr<Object_0889E534_table> table = entry->f0;
        const u32 method = table->method;
        low_word_before(game, table);
        high_word_before(game, method);
        return call_address(game, method, {entry}).v0;
    };
    for (u32 i = 4u; i != 0u; --i) destroy(blended + 0x88u + (i - 1u) * 0x14u);
    u32 left = 0u;
    for (u32 i = 4u; i != 0u; --i) left = destroy(blended + 0x18u + (i - 1u) * 0x1Cu);
    return left;
}

} // namespace gt::game
