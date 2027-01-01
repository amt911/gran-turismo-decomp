// Structured rewrites of functions from 08A0AE38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08A0.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0AE38 {

using namespace gt::game::structured;

namespace {

// Builds the string `literal` in the caller's slot `text`, hands it to the object's virtual +0x108 and releases it.
// `allocator` and `scratch` are the two one-byte stack slots the string constructor and its release take.
static void apply_text_356(Runtime &rt, AllegrexContext &ctx, u32 object, u32 literal, u32 text, u32 allocator, u32 scratch) {
    const u32 handler = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, literal, allocator});
    call(rt, ctx, handler, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;  // the shared empty string
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Takes a weak reference on the resource `getter` returns and stores it at object+0x38 in place of the old one.
static void replace_resource_356(Runtime &rt, AllegrexContext &ctx, u32 object, u32 getter) {
    const u32 resource = call(rt, ctx, getter);
    if (resource != 0u) call(rt, ctx, guest::object_retain_weak, {resource});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, resource);
}

} // namespace

} // namespace st_08A0AE38
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A0AE38;

// Returns the third of the floats 0x08A0AD9C writes for the object in color.
GT_FUNCTION(0x08A0AE38u, get_brightness_value, Float, (Game &game, u32 color)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_color_to_hsv(game, color, &local_0, &local_4, &local_8);
    return local_8;
}

// Reads the object's three floats (0x08A0AD9C) and writes them back (0x08A0AF00) with the third replaced by f12.
GT_FUNCTION(0x08A0AF60u, set_brightness_value, Word, (Game &game, Ptr<Object_08A0AF00> object, float replacement)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_color_to_hsv(game, object, &local_0, &local_4, &local_8);
    const float first = local_0;
    const float second = local_4;
    return set_color_from_hsv(game, object, first, second, replacement);
}

// Reads the object's three floats (0x08A0AD9C) and writes them back (0x08A0AF00) with the second replaced by f12.
GT_FUNCTION(0x08A0AFB0u, set_saturation, Word, (Game &game, Ptr<Object_08A0AF00> object, float replacement)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_color_to_hsv(game, object, &local_0, &local_4, &local_8);
    const float first = local_0;
    const float third = local_8;
    return set_color_from_hsv(game, object, first, replacement, third);
}

// Reads the object's three floats (0x08A0AD9C) and writes them back (0x08A0AF00) with the first replaced by f12.
GT_FUNCTION(0x08A0B000u, set_hue, Word, (Game &game, Ptr<Object_08A0AF00> object, float replacement)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_color_to_hsv(game, object, &local_0, &local_4, &local_8);
    const float second = local_4;
    const float third = local_8;
    return set_color_from_hsv(game, object, replacement, second, third);
}

// Converts key with 0x089F9F7C and passes the result with the object in a0 on to 0x08A0B050.
GT_FUNCTION(0x08A0B09Cu, select_entry_by_key, Void, (Game &game, Ptr<Object_08A0B050> object, u32 key)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_keyed_tree_node_word(game, key);
    }
    set_index_and_load_entry(game, object, value);
}

// Allocates a 0x24-byte block, fills it from a1 and a2 (0x08A0BA2C) and hands a pointer to it to 0x08965854 on the object in a0.
GT_FUNCTION(0x08A0BE48u, send_new_event, Void, (Game &game, u32 object, Ptr<Object_08809BB0_1> first, u32 second)) {
    GT_FRAME(0x30u);
    const Ptr<mCancelEvent> block = allocate_memory(game, 0x24u, 4u);
    mCancelEvent_construct(game, block, first, second);
    put(game, frame.at(0u), block);
    func_08965854(game, object, frame.at(0u));
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38 and registers two handlers.
GT_FUNCTION(0x08A0BF5Cu, mCancelEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    apply_text_356(game.rt, game.ctx, object, text_08CA92DC, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(game.rt, game.ctx, object, 0x08965418u);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A0BEB8u);
    return register_value_member_with_pair(game, object, table_member_registrations, 0x08A0BC44u);
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38, registers a handler and then
// five named entries, each with a copy of its 8-byte value on the stack.
GT_FUNCTION(0x08A0CDA4u, mButtonEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x40u);
    apply_text_356(game.rt, game.ctx, object, text_08CA9454, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(game.rt, game.ctx, object, 0x08965418u);
    u32 result = register_value_member_with_pair(game, object, table_member_registrations, 0x08A0CBA4u);

    struct Entry {
        u32 source;
        u32 name;
        u32 slot;
        u32 add;
    };
    const Entry entries[] = {
        {method_08C8DF94, data_button_event_member_28, 0x28u, 0x08C145E4u},
        {method_08C8DF8C, data_button_event_member_20, 0x20u, 0x08C145E4u},
        {method_08C8DF84, text_08CA946C, 0x18u, 0x08C1433Cu},
        {method_08C8DF7C, text_08CA9474, 0x10u, 0x08C14490u},
        {method_08C8DF74, text_08CA947C, 0x8u, 0x08C1433Cu},
    };
    for (const Entry &entry : entries) {
        const u32 low = word(game, entry.source);
        const u32 high = word(game, entry.source + 4u);
        put(game, frame.at(entry.slot), low);
        put(game, frame.at(entry.slot + 4u), high);
        low_word_before(game, entry.source);
        result = call_address(game, entry.add, {object, entry.name, frame.at(entry.slot), 0u, low, high}).v0;
    }
    return result;
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38 and registers its handlers.
GT_FUNCTION(0x08A0DDC0u, mBox_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    apply_text_356(game.rt, game.ctx, object, text_08CA9574, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(game.rt, game.ctx, object, 0x08A003B4u);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A0DA0Cu);
    register_attribute(game, object, text_08CA9494, 0x08A0DA4Cu, 0x08A0DA4Cu);
    register_attribute(game, object, text_08CA94A4, 0x08A0DB48u, 0x08A0DB48u);
    register_attribute(game, object, text_08CA94B4, 0x08A0DC44u, 0x08A0DC44u);
    return register_attribute(game, object, text_08CA94C4, 0x08A0D870u, 0x08A0D870u);
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38 and registers two handlers.
GT_FUNCTION(0x08A0EF38u, mAdjustment_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    apply_text_356(game.rt, game.ctx, object, text_08CA95E0, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(game.rt, game.ctx, object, 0x08A76A94u);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A0EE9Cu);
    return register_native_method(game, object, text_08CA95EC, 0x08A0EBF4u);
}

// Constructs the string at a0 (returned) from the text 0x08B20968 gives for the low nibble of the byte at a1+0x63,
// or as the empty string when there is none.
GT_FUNCTION(0x08A0F990u, mActor_get_focus_leave_action_name, Word, (Game &game, Ptr<u32> result, Ptr<Object_08A0F990_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, local_4, 4u);
    set_entries_and_count_2(game, &local_4, data_focus_action_names);
    const u32 index = source->leave_action_index & 0xFu;
    const u32 text = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&local_4), index);
    if (text != 0u) {
        String_from_text(game, pointer_cast<Object_08B85EB8>(result), text, frame.at(0u));
    } else {
        *result = pointer_cast<u32>(&g_empty_string_table);
    }
    return result;
}

// Constructs the string at a0 (returned) from the text 0x08B20968 gives for bits 20..23 of the word at a1+0x60,
// or as the empty string when there is none.
GT_FUNCTION(0x08A0FA1Cu, mActor_get_focus_enter_action_name, Word, (Game &game, Ptr<u32> result, Ptr<Object_08A0FA1C_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, local_4, 4u);
    set_entries_and_count_2(game, &local_4, data_focus_action_names);
    const u32 index = bit_field(source->enter_action_index, 20u, 4u);
    const u32 text = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&local_4), index);
    if (text != 0u) {
        String_from_text(game, pointer_cast<Object_08B85EB8>(result), text, frame.at(0u));
    } else {
        *result = pointer_cast<u32>(&g_empty_string_table);
    }
    return result;
}

} // namespace gt::game
