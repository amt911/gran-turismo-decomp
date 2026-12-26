// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08828ABCu, MRaceOperator_window_max, Word, (Game &game, u32 out, u32 source, u32 argc, u32 args)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    func_088248E4(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 store = word(game, object + 0x14u);
    gt_core_holder_destroy(game, holder);
    if (signed_of(argc) > 0) {
        const u32 argument = word(game, args);
        if (argument == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, argument, 0x3Cu, {argument}).v0;
        return RaceOperator_set_window_max(game, store, value);
    }
    const u32 current = RaceOperator_window_max(game, store);
    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, current);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    return gt_core_holder_destroy(game, result);
}

// Sets the owner's selector (+0x4C) from the source, blends the two selected slots at the source's weight into a temporary,
// copies the temporary into the owner's block at +0x3698 and destroys its entries, last first.
GT_FUNCTION(0x0889E534u, func_0889E534, Word, (Game &game, u32 owner, u32 source)) {
    Frame frame(game, 0x100u);
    const u32 selector = owner + 0x4Cu;
    func_08B1C218(game, selector, word(game, source + 0x10u));
    const s32 first_index = s32_at(game, selector + 8u);
    const s32 second_index = s32_at(game, selector + 0xCu);
    const u32 first_slot = first_index < 0 ? 0u : owner + static_cast<u32>(first_index) * 0xAD8u + 0x60u;
    const u32 second_slot = second_index < 0 ? 0u : owner + static_cast<u32>(second_index) * 0xAD8u + 0x60u;
    const u32 block = owner + 0x3698u;
    const float weight = float_at(game, source + 0x20u);
    const u32 blended = frame.at(0u);
    func_088A0BD8(game, blended, first_slot, second_slot, weight);

    const u32 field_8 = word(game, blended + 8u);
    const u32 field_10 = word(game, blended + 0x10u);
    const u32 field_14 = word(game, blended + 0x14u);
    put(game, block + 8u, field_8);
    put(game, block + 0xCu, word(game, blended + 0xCu));
    put(game, block + 0x10u, field_10);
    put(game, block + 0x14u, field_14);

    for (u32 i = 0u; i < 4u; ++i) {
        const u32 from = blended + 0x18u + i * 0x1Cu, to = block + 0x18u + i * 0x1Cu;
        const u32 value_18 = word(game, from + 0x18u);
        const u32 value_4 = word(game, from + 4u), value_8 = word(game, from + 8u);
        const u32 value_c = word(game, from + 0xCu), value_10 = word(game, from + 0x10u);
        put(game, to + 4u, value_4);
        put(game, to + 8u, value_8);
        put(game, to + 0xCu, value_c);
        put(game, to + 0x10u, value_10);
        put(game, to + 0x18u, value_18);
    }
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 from = blended + 0x88u + i * 0x14u, to = block + 0x88u + i * 0x14u;
        const u32 value_10 = word(game, from + 0x10u);
        const u32 value_4 = word(game, from + 4u), value_8 = word(game, from + 8u);
        const u32 value_c = word(game, from + 0xCu);
        put(game, to + 4u, value_4);
        put(game, to + 8u, value_8);
        put(game, to + 0xCu, value_c);
        put(game, to + 0x10u, value_10);
    }

    put(game, blended, 0x08CC2590u);
    put(game, blended + 4u, 0x08CC26B4u);
    // Virtual slot 0 of each entry; v0 holds the table and v1 the method when the callee starts.
    const auto destroy = [&](u32 entry) {
        const u32 table = word(game, entry);
        const u32 method = word(game, table);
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
