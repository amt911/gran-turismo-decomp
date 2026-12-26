// Structured rewrites of functions from 08A1F174 on, in address order (each was a register-style body before; same address, same behaviour).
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
    constexpr u32 kEmptyString = 0x08D74FD0u;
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

// (out, a1, level, ref): with level > 0, stores the float that virtual +0x54 of the object at *ref returns into +0x1C of
// the object of 0x08A20CC8's holder and destroys it; otherwise copies that object's +0x1C float into `out` as a float object.
GT_FUNCTION(0x08A20EC0u, func_08A20EC0, Word, (Game &game, u32 out, u32 a1, s32 level, u32 reference)) {
    Frame frame(game, 0x20u);
    if (level > 0) {
        const u32 holder = frame.at(8u);
        func_08A20CC8(game, holder, a1);
        const u32 object = checked_object_086(game.rt, game.ctx, word(game, holder), 0x08CAA7F4u);
        const u32 source = checked_object_086(game.rt, game.ctx, word(game, reference), 0x08CAA7ECu);
        const u32 table = word(game, source);
        const u32 method = word(game, table + 0x54u);
        low_word_before(game, method);
        const float value = call_pointer(game, method, {source}).f0;
        put_float(game, object + 0x1Cu, value);
        return gt_core_holder_destroy(game, holder);
    }
    const u32 holder = frame.at(0u);
    func_08A20CC8(game, holder, a1);
    const u32 object = checked_object_086(game.rt, game.ctx, word(game, holder), 0x08CAA7F4u);
    const u32 result = frame.at(4u);
    adhoc_new_float_object(game, result, float_at(game, object + 0x1Cu));
    move_holder_086(game.rt, game.ctx, out, result);
    return gt_core_holder_destroy(game, holder);
}

// (out, a1, argc, args): with argc > 0, reads a string (virtual +0xC) from args[0], looks the string up in the object of
// 0x08A20CC8(a1), stores the boolean answer as an object in `out` and releases the string.
GT_FUNCTION(0x08A213C0u, MStreamPlayer_load, Void, (Game &game, u32 out, u32 key, s32 argc, u32 args)) {
    Frame frame(game, 0x30u);
    if (argc <= 0) return;
    const u32 text_holder = frame.at(0xCu), lookup_holder = frame.at(4u), result_holder = frame.at(8u);
    const u32 argument = checked_object_086(game.rt, game.ctx, word(game, args), 0x08CAA7ECu);
    const u32 table = word(game, argument);
    const u32 method = word(game, table + 0xCu);
    call_pointer(game, method, {text_holder, argument});
    func_08A20CC8(game, lookup_holder, key);
    const u32 lookup = checked_object_086(game.rt, game.ctx, word(game, lookup_holder), 0x08CAA7F4u);
    const u32 answer = func_08A20AA4(game, lookup, word(game, text_holder));
    adhoc_new_bool_object(game, result_holder, answer);
    move_holder_086(game.rt, game.ctx, out, result_holder);
    gt_core_holder_destroy(game, lookup_holder);
    release_string_086(game.rt, game.ctx, word(game, text_holder), frame.at(0u));
}

// (out, a1, count, source): builds a temporary holder at 0x08A21818; with count > 0 stores virtual +0x54 of the object at
// *source into its object's +0x1C, otherwise makes a float object from +0x1C and assigns it to `out`; destroys both.
GT_FUNCTION(0x08A21928u, func_08A21928, Word, (Game &game, u32 out, u32 a1, s32 count, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 result = frame.at(0u), holder = frame.at(4u);
    func_08A21818(game, holder, a1);
    const u32 temporary = word(game, holder);
    if (count > 0) {
        const u32 object = checked_object_086(game.rt, game.ctx, word(game, source), 0x08CAA8B4u);
        const u32 table = word(game, object);
        const u32 method = word(game, table + 0x54u);
        low_word_before(game, method);
        const float value = call_pointer(game, method, {object}).f0;
        put_float(game, temporary + 0x1Cu, value);
    } else {
        if (temporary == 0u) gt_core_null_object_check(game);
        adhoc_new_float_object(game, result, float_at(game, temporary + 0x1Cu));
        move_holder_086(game.rt, game.ctx, out, result);
    }
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
