// Structured rewrites of functions from 0880CD18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880CD18 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text` (its header is 0xC bytes before it); the shared empty string is
// never counted. v0 is the empty string's header address when nothing was called.
static void release_text_002(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Script native (-, -, argc, args): with arguments, stores a new handle in the object's member at +0xE8, records which of its
// nodes carry the two known names (+0xCC, +0xC8), sets its flag at +0xE and stamps the 64-bit result of 0x08C7AFF8 at +0x18.
void func_0880F364(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 object_holder = frame.at(4u);
    call(rt, ctx, 0x0880F0C0u, {object_holder});
    const u32 object = word(rt, object_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C986F4u});
    const u32 member = word(rt, object + 0xE8u);
    const u32 handle_holder = frame.at(0u);
    call(rt, ctx, 0x08969244u, {handle_holder, args});
    const u32 handle = word(rt, handle_holder);
    put(rt, member + 0xC4u, handle);
    give(ctx, handle);
    call(rt, ctx, guest::holder_destroy, {handle_holder});
    u32 node = call(rt, ctx, 0x08968A38u, {word(rt, member + 0xC4u)});
    while (node != 0u) {
        const u32 name = call(rt, ctx, 0x08A7BDB0u, {node});
        if (call(rt, ctx, guest::strcmp, {name, 0x08C98714u}) == 0u) {
            put(rt, member + 0xCCu, node);
        } else {
            const u32 other_name = call(rt, ctx, 0x08A7BDB0u, {node});
            if (call(rt, ctx, guest::strcmp, {other_name, 0x08C9871Cu}) == 0u) put(rt, member + 0xC8u, node);
        }
        node = call(rt, ctx, 0x08968A38u, {node});
    }
    put8(rt, member + 0xEu, 1u);
    give(ctx, 1u);
    const u64 stamp = call_wide(rt, ctx, 0x08C7AFF8u);
    put(rt, member + 0x18u, static_cast<u32>(stamp));
    put(rt, member + 0x1Cu, static_cast<u32>(stamp >> 32));
    call(rt, ctx, guest::holder_destroy, {object_holder});
}

} // namespace st_0880CD18
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0880CD18;

// Script native (out, -, argc, args): turns the first argument into a text, asks `lookup` whether the object's member at +0xE8
// knows it, and stores that answer (0 or 1, also 0 without arguments) in `out` as an integer object.
static u32 text_query_native_002(Game &game, u32 out, u32 a1, s32 count, u32 args, u32 lookup) {
    Frame frame(game, 0x30u);
    u32 flag = 0u;
    if (count > 0) {
        const u32 object_holder = frame.at(0xCu);
        func_0880B8F8(game, object_holder, a1);
        const u32 object = word(game, object_holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = word(game, args);
        const u32 member = word(game, object + 0xE8u);
        if (value == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(8u);
        call_virtual(game, value, 0xCu, {text, value});
        const u32 found = call_address(game, lookup, {member, text}).v0;
        release_text_002(game.rt, game.ctx, word(game, text), frame.at(0u));
        gt_core_holder_destroy(game, object_holder);
        flag = found != 0u ? 1u : 0u;
    }
    const u32 result = frame.at(4u);
    adhoc_new_integer_object(game, result, flag);
    const u32 made = word(game, result);
    if (out != result) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, result);
}

// Script native (out, -, argc, args): stores in `out` whether 0x0880B638 finds the first argument's text in the object.
GT_FUNCTION(0x0880CD18u, MSceneFace_loadSkyModel, Word, (Game &game, u32 out, u32 a1, s32 count, u32 args)) {
    return text_query_native_002(game, out, a1, count, args, 0x0880B638u);
}

// Script native (out, -, argc, args): stores in `out` whether 0x0880B750 finds the first argument's text in the object.
GT_FUNCTION(0x0880CE2Cu, MSceneFace_execCommand, Word, (Game &game, u32 out, u32 a1, s32 count, u32 args)) {
    return text_query_native_002(game, out, a1, count, args, 0x0880B750u);
}

// Script native (out, -, argc, args): stores in `out` whether 0x0880B72C finds the first argument's text in the object.
GT_FUNCTION(0x0880CF40u, MSceneFace_loadCommandFile, Word, (Game &game, u32 out, u32 a1, s32 count, u32 args)) {
    return text_query_native_002(game, out, a1, count, args, 0x0880B72Cu);
}

// (self, index): for index below 10, unless the first widget of the index's triple answers its method +0x1A4, turns on its two
// widgets through method +0x1A8 (argument 1), passing each to 0x08A0F0CC afterwards.
GT_FUNCTION(0x0880DBCCu, func_0880DBCC, Void, (Game &game, u32 self, u32 index)) {
    u32 last_widget;
    {
        Frame frame(game, 0x10u);
        if (signed_of(index) >= 10) {
            return;
        }
        const u32 triple = signed_of(index) < 0 ? 0u : index * 3u;
        const u32 first_slot = self + 0x180u + (triple + 5u) * 4u;
        const u32 widget = word(game, first_slot);
        if (call_virtual(game, widget, 0x1A4u, {widget, index}).v0 != 0u) return;
        const u32 shown = word(game, first_slot);
        call_virtual(game, shown, 0x1A8u, {shown, 1u});
        func_08A0F0CC(game, word(game, first_slot));
        const u32 second_slot = self + 0x180u + (triple + 6u) * 4u;
        const u32 second = word(game, second_slot);
        call_virtual(game, second, 0x1A8u, {second, 1u});
        last_widget = word(game, second_slot);
    }
    func_08A0F0CC(game, last_widget);
}

// Script native (out, -, argc, args) for the float at +0x2D4 of the object's member at +0xE8: with an argument it sets it,
// otherwise it stores it in `out` as a float object.
GT_FUNCTION(0x0880F470u, func_0880F470, Word, (Game &game, u32 out, u32 a1, s32 count, u32 args)) {
    Frame frame(game, 0x20u);
    if (count > 0) {
        const u32 object_holder = frame.at(8u);
        func_0880F0C0(game, object_holder, a1);
        const u32 object = word(game, object_holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = word(game, args);
        const u32 member = word(game, object + 0xE8u);
        if (value == 0u) gt_core_null_object_check(game);
        const u32 to_float = word(game, word(game, value) + 0x54u);
        low_word_before(game, to_float);
        const float number = call_pointer(game, to_float, {value}).f0;
        put_float(game, member + 0x2D4u, number);
        return gt_core_holder_destroy(game, object_holder);
    }
    const u32 object_holder = frame.at(0u);
    func_0880F0C0(game, object_holder, a1);
    const u32 object = word(game, object_holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, object + 0xE8u);
    const u32 result = frame.at(4u);
    adhoc_new_float_object(game, result, float_at(game, member + 0x2D4u));
    const u32 made = word(game, result);
    if (out != result) gt_core_holder_reset(game, out, made);
    gt_core_holder_destroy(game, result);
    return gt_core_holder_destroy(game, object_holder);
}

// (source, destination): unrolls a ring of 100 records of 0x94 bytes (first index at +0xC, count at +0x10) into a flat list
// behind the two header words; the destination may be unaligned. Returns the end of the 100-record area.
GT_FUNCTION(0x08817B10u, func_08817B10, Void, (Game &game, u32 source, u32 destination)) {
    put_unaligned(game, destination, word(game, source));
    const u32 count = word(game, source + 0x10u);
    put_unaligned(game, destination + 4u, count);
    u32 output = destination + 8u;
    for (s32 i = 0; i != 100; ++i, output += 0x94u) {
        if (i >= signed_of(count)) continue;
        u32 index = static_cast<u32>(i) + word(game, source + 0xCu);
        if (index >= 100u) index -= 100u;
        const u32 record = source + 0x14u + index * 0x94u;
        // Four words are read before the four are written.
        for (u32 offset = 0u; offset < 0x90u; offset += 0x10u) {
            const u32 first = word(game, record + offset);
            const u32 second = word(game, record + offset + 4u);
            const u32 third = word(game, record + offset + 8u);
            const u32 fourth = word(game, record + offset + 0xCu);
            put_unaligned(game, output + offset, first);
            put_unaligned(game, output + offset + 4u, second);
            put_unaligned(game, output + offset + 8u, third);
            put_unaligned(game, output + offset + 0xCu, fourth);
        }
        put_unaligned(game, output + 0x90u, word(game, record + 0x90u));
    }
}

} // namespace gt::game

GT_DECOMP(0x0880F364u, gt::game::st_0880CD18::func_0880F364, gt::ReturnKind::Word);
