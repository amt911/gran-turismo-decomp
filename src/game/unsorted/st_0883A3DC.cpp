// Structured rewrites of functions from 0883A3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883A3DC {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` (header 0xC bytes before, count at data - 4);
// the shared empty string is left alone, and `scratch` is the stack byte handed to the deallocator.
static void release_string_707(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 empty_header = &g_empty_string_sentinel;
    const u32 header = data - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Takes the object out of the temporary holder, converts it with 0x0884177C and destroys the holder.
static u32 unwrap_707(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 value = word(rt, holder);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {text_08C9C584});
    const u32 result = call(rt, ctx, 0x0884177Cu, {value});
    call(rt, ctx, guest::holder_destroy, {holder});
    return result;
}

// Stores the temporary holder's object in `target`, then destroys the temporary.
static void move_to_holder_707(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// The four bytes of a word in reverse order.
static u32 reverse_bytes_707(u32 value) {
    return value << 24 | (value & 0x0000FF00u) << 8 | (value >> 8 & 0x0000FF00u) | value >> 24;
}

} // namespace

} // namespace st_0883A3DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883A3DC;

// Fills a table of 8-byte pairs with 0x08930338 and returns the pair of entry `index` (a3): the one at +0 for selector
// (a2) 0, the one at +0x18 for selector 1 or 2; -1 / -1 for any other selector or when the call fails.
GT_FUNCTION(0x0883A3DCu, get_race_id_pair, DoubleWord, (Game &game, u32 name_low, u32 name_high, s32 selector, u32 index)) {
    GT_FRAME(0x60u);
    if (load_record_by_ids(game, name_low, name_high, frame.at(0u)) != 0u) {
        const u32 entry = frame.at(0u) + index * 8u;
        if (selector == 0) {
            return pair(word(game, entry), word(game, entry + 4u));
        }
        if (selector > 0 && selector < 3) {
            return pair(word(game, entry + 0x18u), word(game, entry + 0x1Cu));
        }
    }
    return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
}

// With a positive count (a1), assigns the first entry of the list (a2) to the holder `object` (a0): as it is when it is
// an instance of the 0x08A6BF34 class, otherwise through a new object built from its virtual +0x50 value.
GT_FUNCTION(0x0883EB00u, MSpecDB_getRaceLabel, Void, (Game &game, u32 object, s32 count, Ptr<Object_0883EB00_2> list)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u8, local_C, 0xCu);
    if (count <= 0) return;
    const u32 first = list->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 wanted_class = hString_the_class(game);
    if (gt_game_isInstanceOf(game, first, wanted_class) != 0u) {
        if (list != object) gt_core_holder_reset(game, object, list->f0);
        return;
    }
    const u32 element = list->f0;
    if (element == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, element, 0x50u, {element});
    copy_string_by_ids(game, both.v0, both.v1, &local_C, 0x80u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), &local_C, frame.at(1u));
    StringObject_make(game, &local_8, &local_4);
    const u32 made = local_8;
    if (object != address_of(local_8)) gt_core_holder_reset(game, object, made);
    gt_core_holder_destroy(game, &local_8);
    release_string_707(game.rt, game.ctx, local_4, frame.at(0u));
}

// With count (argument_count) of 2 or more: looks up the value of the first holder of the pair `holders` (a2) and, when found, puts
// into `destination` (a0) the string 0x0883F508 formats with the second holder's virtual +0x3C result.
GT_FUNCTION(0x0883F73Cu, MSpecDB_getOpponentCars, Void, (Game &game, u32 destination, u32 argument_count, Ptr<Object_0883F73C_2> holders)) {
    GuestResult both{};
    const bool too_few = signed_of(argument_count) < 2;
    GT_FRAME(0x50u);
    if (too_few) return;
    u32 first = holders->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 wanted_class = hString_the_class(game);
    const bool is_instance = gt_game_isInstanceOf(game, first, wanted_class) != 0u;
    first = holders->f0;
    if (first == 0u) gt_core_null_object_check(game);
    u32 key_low;
    u32 key_high;
    if (is_instance) {
        call_virtual(game, first, 0xCu, {frame.at(8u), first});
        const u64 key = find_race_code(game, word(game, frame.at(8u)));
        key_low = static_cast<u32>(key);
        key_high = static_cast<u32>(key >> 32);
        release_string_707(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
    } else {
        key_low = (both = call_virtual(game, first, 0x50u, {first})).v0;
        key_high = both.v1;
    }
    GT_LOCAL(Object_08838DA8, state, 0x10u);
    Class_08CC67A8_construct(game, &state);
    if (update_pair_state_for_key(game, &state, 0u, key_low, key_high) != 0u) {
        const u32 second = holders->f4;
        if (second == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, second, 0x3Cu, {second}).v0;
        GT_LOCAL(u32, text, 4u);
        fill_with_random_cars(game, &text, &state, value);
        if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
        gt_core_holder_destroy(game, &text);
    }
    Class_08CC67A8_destroy(game, &state);
}

// Calls 0x08841784 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x088417D4u, mReplayInfo_enlist_at_start, Word, (Game &game)) {
    return mReplayInfo_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x088429A0 on the object held in the global at 0x08CE2C38.
GT_FUNCTION(0x08842CACu, mReplayInfo_fill_class, Word, (Game &game)) {
    return mReplayInfo_register_members(game, g_mreplayinfo_class);
}

// Calls 0x08843414 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08843464u, mRaceBuildParameter_enlist_at_start, Word, (Game &game)) {
    return mRaceBuildParameter_enlist_class(game, 1u, 0xFFFFu);
}

// Registers the script class `self` (a0): names it through its virtual +0x108, takes a weak reference of the
// 0x08A76A94 object into +0x38 and registers its constants, methods and attributes.
GT_FUNCTION(0x08843F8Cu, mRaceBuildParameter_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 name = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 set_name = table->registration_method;
    String_from_text(game, name, text_08C9C7CC, frame.at(1u));
    call_pointer(game, set_name, {self, name});
    release_string_707(game.rt, game.ctx, word(game, name), frame.at(0u));
    const Ptr<Object_08808D54> made = hObject_the_class(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, made);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08844338u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x0884340Cu);
    register_native_method(game, self, text_08C9C820, 0x08843978u);
    register_native_method(game, self, text_08C9C82C, 0x08843924u);
    register_native_method(game, self, text_08C9C838, 0x088438D0u);
    register_native_method(game, self, text_08C9C850, 0x08843BD0u);
    register_attribute(game, self, text_08C9C864, 0x08843D64u, 0x08843D64u);
    register_attribute(game, self, text_08C9C878, 0x08843DF4u, 0x08843838u);
    register_attribute(game, self, text_08C9C890, 0x08843E7Cu, 0x088437A0u);
    register_attribute(game, self, text_08C9C8A0, 0x08843F04u, 0x08843708u);
    return register_attribute(game, self, text_08C9C8B4, 0x08843680u, 0x088435E8u);
}

// Registers (0x08843F8C) the class object held in the global at 0x08CE2C54.
GT_FUNCTION(0x08844174u, mRaceBuildParameter_fill_class, Word, (Game &game)) {
    return mRaceBuildParameter_register_members(game, g_mracebuildparameter_class);
}

} // namespace gt::game

