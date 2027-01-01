// Structured rewrites of functions from 08A1F7C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1F7C0 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty string is left
// alone. `scratch` is the stack byte passed to the free call.
static void release_string_r07(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Reports a null object through the release-build check and returns the object.
static u32 checked_object_r07(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Builds a string from `chars`, assigns its holder to `out` and releases the temporaries. `stack` is the frame base:
// the string is at +4, the holder at +8, the scratch bytes at +0 and +construct_scratch. v0 ends as the release leaves it.
static void assign_string_r07(Runtime &rt, AllegrexContext &ctx, u32 out, u32 stack, u32 chars, u32 construct_scratch) {
    const u32 string = stack + 4u;
    const u32 holder = stack + 8u;
    call(rt, ctx, 0x08B85EB8u, {string, chars, stack + construct_scratch});
    call(rt, ctx, 0x08A6D2D4u, {holder, string});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, &g_empty_string_sentinel);  // the empty string, compared against
    release_string_r07(rt, ctx, word(rt, string), stack);
}

} // namespace

} // namespace st_08A1F7C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1F7C0;

// (out, count, list): with count > 0, reads the second entry's virtual +0x3C (when count >= 2) and the first entry's
// virtual +0x40, formats them with 0x08ABE3A4 and assigns the text to `out` as a string.
GT_FUNCTION(0x08A1F7C0u, MAX_LAPTIME1000_GetNumberString, Void, (Game &game, u32 out, s32 count, Ptr<Object_08A1F7C0_2> list)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, local_C, 0xCu);
    if (count <= 0) return;
    u32 middle = 0u;
    if (count >= 2) {
        const Ptr<Object_08A1F7C0_second> second = checked_object_r07(game.rt, game.ctx, list->f4, text_08CAA480);
        const Ptr<Object_08A1F7C0_second_table> second_table = second->method_table;
        const u32 second_method = second_table->f3C;
        high_word_before(game, second_table);
        middle = call_pointer(game, second_method, {second}).v0;
    }
    const Ptr<Object_08A1F7C0_first> first = checked_object_r07(game.rt, game.ctx, list->f0, text_08CAA480);
    const Ptr<Object_08A1F7C0_first_table> first_table = first->method_table;
    const u32 first_method = first_table->f40;
    high_word_before(game, first_table);
    const GuestResult both = call_pointer(game, first_method, {first});
    const u32 low = both.v0;
    const u32 high = both.v1;
    format_decimal_number(game, low, high, 3u, middle, &local_C, 0x80u);
    assign_string_r07(game.rt, game.ctx, out, frame.at(0u), address_of(local_C), 1u);
}

// (out, count, slot): with count > 0, formats the slot object's 64-bit virtual +0x40 value (instance of 0x08A82A5C) or
// its sign-extended +0x3C value with 0x08ABE8B8 and assigns the text to `out` as a string.
GT_FUNCTION(0x08A1FBA0u, MAX_LAPTIME1000_GetDateTimeString, Void, (Game &game, u32 out, s32 count, Ptr<Object_08A1FBA0_2> slot)) {
    GuestResult both{};
    GT_FRAME(0xA0u);
    GT_LOCAL(u8, local_C, 0xCu);
    if (count <= 0) return;
    const u32 value = slot->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = hLong_the_class(game);
    const bool is_instance = gt_game_isInstanceOf(game, value, type) != 0u;
    const Ptr<Object_08A1FBA0_object> object = checked_object_r07(game.rt, game.ctx, slot->f0, text_08CAA480);
    const Ptr<Object_08A1FBA0_table> table = object->method_table;
    u32 low = 0u;
    u32 high = 0u;
    if (is_instance) {
        const u32 method = table->second_method;
        high_word_before(game, table);
        low = (both = call_pointer(game, method, {object})).v0;
        high = both.v1;
    } else {
        const u32 method = table->first_method;
        low = call_pointer(game, method, {object}).v0;
        high = static_cast<u32>(signed_of(low) >> 31);
    }
    format_date_time_2(game, low, high, &local_C, 0x80u);
    assign_string_r07(game.rt, game.ctx, out, frame.at(0u), address_of(local_C), 1u);
}

// (out, count, slot): with count > 0, formats the slot object's virtual +0x40 (instance of 0x08A82A5C) or +0x3C (other)
// value with 0x08ABE178 and assigns the text to `out` as a string.
GT_FUNCTION(0x08A1FCECu, MAX_LAPTIME1000_GetDiffTimeString, Void, (Game &game, u32 out, s32 count, Ptr<Object_08A1FCEC_2> slot)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u8, local_C, 0xCu);
    if (count <= 0) return;
    const u32 value = slot->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = hLong_the_class(game);
    const bool is_instance = gt_game_isInstanceOf(game, value, type) != 0u;
    const Ptr<Object_08A1FCEC_object> object = checked_object_r07(game.rt, game.ctx, slot->f0, text_08CAA480);
    const u32 table = object->method_table;
    const u32 method = word(game, table + (is_instance ? 0x40u : 0x3Cu));
    const u32 number = call_pointer(game, method, {object}).v0;
    format_signed_time(game, number, &local_C, 0x80u);
    assign_string_r07(game.rt, game.ctx, out, frame.at(0u), address_of(local_C), 1u);
}

// (out, -, count, args): opens a block from 0x08ABC2B8 filled by 0x08ABC608. With count > 0 looks up the string of
// args[0] (virtual +0xC) with 0x08B20A54 and stores a found index in the block; else assigns the block's entry name to `out`.
GT_FUNCTION(0x08A235F8u, mSoundContext_spu_effect_type, Void, (Game &game, u32 out, u32, s32 count, Ptr<u32> args)) {
    GT_FRAME(0x50u);
    const u32 block = frame.at(0x10u);
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(game, block + offset, 0u);
    const u32 handle = find_first_handler_answer(game, text_08CAAAC0);
    if (handle == 0u) return;
    if (forward_query_to_object_2(game, handle, block) == 0u) return;
    const u32 index = word(game, block);
    if (count > 0) {
        GT_LOCAL(u32, text_holder, 0xCu);
        const Ptr<Object_08A235F8_object> object = checked_object_r07(game.rt, game.ctx, *args, text_08CAAA48);
        const Ptr<Object_08A235F8_table> table = object->f0;
        const u32 method = table->method;
        low_word_before(game, table);
        call_address(game, method, {address_of(text_holder), object});
        const u32 found = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_m_sound_context_spu_effect_type_map), text_holder, 0xFFFFFFFFu);
        if (signed_of(found) >= 0) {
            put(game, block, found);
            forward_block_to_held_object(game, handle, block);
        }
        release_string_r07(game.rt, game.ctx, text_holder, frame.at(1u));
        return;
    }
    const u32 name = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_m_sound_context_spu_effect_type_map), index);
    assign_string_r07(game.rt, game.ctx, out, frame.at(0u), name, 2u);
}

// (out, count, args): builds a default text, replaced by what args[0]'s virtual +0xC writes when count > 0, turns it into
// a 64-bit number (0x08B0E9B0) and assigns a new object holding it (0x08A83160) to `out`.
GT_FUNCTION(0x08A4AAA4u, pdistd_GetFileSystemVersion, Void, (Game &game, u32 out, s32 count, Ptr<u32> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 0xCu);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), table_filesystem_version_text, frame.at(2u));
    if (count > 0) {
        const u32 source = checked_object_r07(game.rt, game.ctx, *args, text_08CAED38);
        GT_LOCAL(u32, written, 8u);
        call_virtual(game, source, 0xCu, {address_of(written), source});
        String_assign(game, &text, &written);
        release_string_r07(game.rt, game.ctx, written, frame.at(1u));
    }
    const u64 number = func_08B0E9B0(game, text);
    GT_LOCAL(u32, holder, 4u);
    new_long_holder_from_words(game, &holder, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32));
    if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
    gt_core_holder_destroy(game, &holder);
    release_string_r07(game.rt, game.ctx, text, frame.at(0u));
}

} // namespace gt::game
