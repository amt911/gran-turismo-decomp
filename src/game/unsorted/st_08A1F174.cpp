// Structured rewrites of functions from 08A1F174 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A2.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1F174 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty string is left
// alone. `scratch` is the stack slot passed to the final free call.
static void release_string_086(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Reports a null object through the release-build check and returns the object.
static u32 checked_object_086(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Assigns the holder at `source` to `destination` unless they are the same address, then destroys the source holder.
static void move_holder_086(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    if (destination != source) call(rt, ctx, guest::holder_reset, {destination, word(rt, source)});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Calls virtual slot 0xDC of the object held by `holder` with (object, 0), reporting a null object first.
static u32 get_slot_dc_086(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 class_name) {
    const u32 object = checked_object_086(rt, ctx, word(rt, holder), class_name);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xDCu);
    give_pair(ctx, method, table);
    return call(rt, ctx, method, {object, 0u});
}

} // namespace

} // namespace st_08A1F174
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1F174;

// (out, object_reference, level, ref): with level > 0, stores the float that virtual +0x54 of the object at *ref returns into +0x1C of
// the object of 0x08A20CC8's holder and destroys it; otherwise copies that object's +0x1C float into `out` as a float object.
GT_FUNCTION(0x08A20EC0u, mStreamPlayer_delay, Word, (Game &game, u32 out, u32 object_reference, s32 level, Ptr<u32> reference)) {
    GT_FRAME(0x20u);
    if (level > 0) {
        GT_LOCAL(u32, holder, 8u);
        mStreamPlayer_holder_from(game, &holder, object_reference);
        const Ptr<Object_08A20EC0_object> object = checked_object_086(game.rt, game.ctx, holder, text_08CAA7F4);
        const Ptr<Object_08A20EC0_source> source = checked_object_086(game.rt, game.ctx, *reference, text_08CAA7EC);
        const Ptr<Object_08A20EC0_table> table = source->method_table;
        const u32 method = table->method;
        low_word_before(game, method);
        const float value = call_pointer(game, method, {source}).f0;
        object->f1C = value;
        return gt_core_holder_destroy(game, &holder);
    }
    GT_LOCAL(u32, holder, 0u);
    mStreamPlayer_holder_from(game, &holder, object_reference);
    const Ptr<Object_08A20EC0_object_v2> object = checked_object_086(game.rt, game.ctx, holder, text_08CAA7F4);
    const u32 result = frame.at(4u);
    adhoc_new_float_object(game, result, object->f1C);
    move_holder_086(game.rt, game.ctx, out, result);
    return gt_core_holder_destroy(game, &holder);
}

// (out, a1, argc, args): with argc > 0, reads a string (virtual +0xC) from args[0], looks the string up in the object of
// 0x08A20CC8(a1), stores the boolean answer as an object in `out` and releases the string.
GT_FUNCTION(0x08A213C0u, MStreamPlayer_load, Void, (Game &game, u32 out, u32 key, s32 argc, Ptr<u32> args)) {
    GT_FRAME(0x30u);
    if (argc <= 0) return;
    const u32 text_holder = frame.at(0xCu);
    GT_LOCAL(u32, lookup_holder, 4u);
    const u32 result_holder = frame.at(8u);
    const Ptr<Object_08A213C0_argument> argument = checked_object_086(game.rt, game.ctx, *args, text_08CAA7EC);
    const Ptr<Object_08A213C0_table> table = argument->method_table;
    const u32 method = table->fC;
    call_pointer(game, method, {text_holder, argument});
    mStreamPlayer_holder_from(game, &lookup_holder, key);
    const Ptr<mStreamPlayer> lookup = checked_object_086(game.rt, game.ctx, lookup_holder, text_08CAA7F4);
    const u32 answer = load_from_source(game, lookup, word(game, text_holder));
    adhoc_new_bool_object(game, result_holder, answer);
    move_holder_086(game.rt, game.ctx, out, result_holder);
    gt_core_holder_destroy(game, &lookup_holder);
    release_string_086(game.rt, game.ctx, word(game, text_holder), frame.at(0u));
}

// (out, object_reference, count, source): builds a temporary holder at 0x08A21818; with count > 0 stores virtual +0x54 of the object at
// *source into its object's +0x1C, otherwise makes a float object from +0x1C and assigns it to `out`; destroys both.
GT_FUNCTION(0x08A21928u, mSoundEffect_default_volume, Word, (Game &game, u32 out, u32 object_reference, s32 count, Ptr<u32> source)) {
    GT_FRAME(0x30u);
    const u32 result = frame.at(0u);
    GT_LOCAL(u32, holder, 4u);
    mSoundEffect_holder_from(game, &holder, object_reference);
    const Ptr<Object_08A21928_temporary> temporary = holder;
    if (count > 0) {
        const Ptr<Object_08A21928_object> object = checked_object_086(game.rt, game.ctx, *source, text_08CAA8B4);
        const Ptr<Object_08A21928_table> table = object->f0;
        const u32 method = table->method;
        low_word_before(game, method);
        const float value = call_pointer(game, method, {object}).f0;
        temporary->f1C = value;
    } else {
        if (temporary == 0u) gt_core_null_object_check(game);
        adhoc_new_float_object(game, result, temporary->f1C);
        move_holder_086(game.rt, game.ctx, out, result);
    }
    return gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
