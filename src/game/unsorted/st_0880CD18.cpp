// Structured rewrites of functions from 0880CD18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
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
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_0880CD18
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0880CD18;

// Script native (out, -, argc, args): turns the first argument into a text, asks `lookup` whether the object's member at +0xE8
// knows it, and stores that answer (0 or 1, also 0 without arguments) in `out` as an integer object.
static u32 text_query_native_002(Game &game, u32 out, u32 source, s32 count, u32 args, u32 lookup) {
    GT_FRAME(0x30u);
    u32 flag = 0u;
    if (count > 0) {
        GT_LOCAL(u32, object_holder, 0xCu);
        mSceneFace_holder_from_2(game, address_of(object_holder), source);
        const u32 object = object_holder;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = word(game, args);
        const u32 member = word(game, object + 0xE8u);
        if (value == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 8u);
        call_virtual(game, value, 0xCu, {address_of(text), value});
        const u32 found = call_address(game, lookup, {member, address_of(text)}).v0;
        release_text_002(game.rt, game.ctx, text, frame.at(0u));
        gt_core_holder_destroy(game, &object_holder);
        flag = found != 0u ? 1u : 0u;
    }
    GT_LOCAL(u32, result, 4u);
    adhoc_new_integer_object(game, address_of(result), flag);
    const u32 made = result;
    if (out != address_of(result)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &result);
}

// Script native (out, -, argc, args): stores in `out` whether 0x0880B638 finds the first argument's text in the object.
GT_FUNCTION(0x0880CD18u, MSceneFace_loadSkyModel, Word, (Game &game, u32 out, u32 source, s32 count, u32 args)) {
    return text_query_native_002(game, out, source, count, args, 0x0880B638u);
}

// Script native (out, -, argc, args): stores in `out` whether 0x0880B750 finds the first argument's text in the object.
GT_FUNCTION(0x0880CE2Cu, MSceneFace_execCommand, Word, (Game &game, u32 out, u32 source, s32 count, u32 args)) {
    return text_query_native_002(game, out, source, count, args, 0x0880B750u);
}

// Script native (out, -, argc, args): stores in `out` whether 0x0880B72C finds the first argument's text in the object.
GT_FUNCTION(0x0880CF40u, MSceneFace_loadCommandFile, Word, (Game &game, u32 out, u32 source, s32 count, u32 args)) {
    return text_query_native_002(game, out, source, count, args, 0x0880B72Cu);
}

// (self, index): for index below 10, unless the first widget of the index's triple answers its method +0x1A4, turns on its two
// widgets through method +0x1A8 (argument 1), passing each to 0x08A0F0CC afterwards.
GT_FUNCTION(0x0880DBCCu, show_indexed_widget_pair, Void, (Game &game, Ptr<Object_0880DBCC> self, u32 index)) {
    u32 last_widget;
    {
        GT_FRAME(0x10u);
        if (signed_of(index) >= 10) {
            return;
        }
        const u32 triple = signed_of(index) < 0 ? 0u : index * 3u;
        const Ptr<Object_0880DBCC_first_slot> first_slot = address_of(self->slots[triple + 5u]);
        const Ptr<Object_089D83F4> widget = first_slot->f0;
        if (call_virtual(game, widget, 0x1A4u, {widget, index}).v0 != 0u) return;
        const Ptr<Object_089D83F4> shown = first_slot->f0;
        call_virtual(game, shown, 0x1A8u, {shown, 1u});
        mActor_restart(game, first_slot->f0);
        const Ptr<Object_0880DBCC_first_slot> second_slot = address_of(self->slots[triple + 6u]);
        const Ptr<Object_089D83F4> second = second_slot->f0;
        call_virtual(game, second, 0x1A8u, {second, 1u});
        last_widget = second_slot->f0;
    }
    mActor_restart(game, last_widget);
}

// Script native (out, -, argc, args) for the float at +0x2D4 of the object's member at +0xE8: with an argument it sets it,
// otherwise it stores it in `out` as a float object.
GT_FUNCTION(0x0880F470u, mRaceDisplayFace_se_volume, Word, (Game &game, u32 out, u32 source, s32 count, Ptr<Object_0880F470_3> args)) {
    GT_FRAME(0x20u);
    if (count > 0) {
        GT_LOCAL(Object_0880F0C0, object_holder, 8u);
        mRaceDisplayFace_holder_from_2(game, &object_holder, source);
        const Ptr<Object_0880F470_object> object = object_holder.f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0880F470_value> value = args->f0;
        const Ptr<Object_0880F470_member> member = object->fE8;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 to_float = value->f0->f54;
        low_word_before(game, to_float);
        const float number = call_pointer(game, to_float, {value}).f0;
        member->f2D4 = number;
        return gt_core_holder_destroy(game, &object_holder.f0);
    }
    GT_LOCAL(Object_0880F0C0, object_holder, 0u);
    mRaceDisplayFace_holder_from_2(game, &object_holder, source);
    const Ptr<Object_0880F470_object_v2> object = object_holder.f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880F470_member_v2> member = object->fE8;
    GT_LOCAL(u32, result, 4u);
    adhoc_new_float_object(game, address_of(result), member->f2D4);
    const u32 made = result;
    if (out != address_of(result)) gt_core_holder_reset(game, out, made);
    gt_core_holder_destroy(game, &result);
    return gt_core_holder_destroy(game, &object_holder.f0);
}

// (source, destination): unrolls a ring of 100 records of 0x94 bytes (first index at +0xC, count at +0x10) into a flat list
// behind the two header words; the destination may be unaligned. Returns the end of the 100-record area.
GT_FUNCTION(0x08817B10u, unroll_record_ring, Void, (Game &game, Ptr<Object_08817B10> source, u32 destination)) {
    put_unaligned(game, destination, source->f0);
    const u32 count = source->count;
    put_unaligned(game, destination + 4u, count);
    u32 output = destination + 8u;
    for (s32 i = 0; i != 100; ++i, output += 0x94u) {
        if (i >= signed_of(count)) continue;
        u32 index = static_cast<u32>(i) + source->base_index;
        if (index >= 100u) index -= 100u;
        const Ptr<Object_08817B10_record> record = source + 0x14u + index * 0x94u;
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
        put_unaligned(game, output + 0x90u, record->f90);
    }
}

} // namespace gt::game

