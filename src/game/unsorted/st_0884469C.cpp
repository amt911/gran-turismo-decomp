// Structured rewrites of functions from 0884469C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884469C {

using namespace gt::game::structured;

namespace {

// Drops the frame's reference to a reference-counted string (text - 0xC is its header); the shared empty string is left alone.
static void release_string_708(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_string = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, empty_string);
    if (header == empty_string) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_0884469C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0884469C;

// Calls 0x0884464C with the arguments (1, 0xFFFF).
GT_FUNCTION(0x0884469Cu, mGadgetCondition_enlist_at_start, Word, (Game &game)) {
    return mGadgetCondition_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08844EF0 on the object held in the global at 0x08CE2C70.
GT_FUNCTION(0x08845090u, mGadgetCondition_fill_class, Word, (Game &game)) {
    return mGadgetCondition_register_members(game, g_mgadgetcondition_class);
}

// Calls 0x088457A0 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x088457F0u, mGameCondition_enlist_at_start, Word, (Game &game)) {
    return mGameCondition_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08845F08 on the object held in the global at 0x08CE2C8C.
GT_FUNCTION(0x08846070u, mGameCondition_fill_class, Word, (Game &game)) {
    return mGameCondition_register_members(game, g_mgamecondition_class);
}

// Calls 0x08846E6C with the arguments (1, 0xFFFF).
GT_FUNCTION(0x08846EBCu, mRaceParameter_enlist_at_start, Word, (Game &game)) {
    return mRaceParameter_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08847C90 on the object held in the global at 0x08CE2CA8.
GT_FUNCTION(0x0884838Cu, mRaceParameter_fill_class, Word, (Game &game)) {
    return mRaceParameter_register_members(game, g_mraceparameter_class);
}

// Calls 0x0884C6D4 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x0884C724u, mCarThin_enlist_at_start, Word, (Game &game)) {
    return mCarThin_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x0884CDB8 on the object held in the global at 0x08CE2CC4.
GT_FUNCTION(0x0884CF6Cu, mCarThin_fill_class, Word, (Game &game)) {
    return mCarThin_register_members(game, g_mcarthin_class);
}

// Script access (destination, key, count, values) to the settings record 0x0884C868 finds by key. Without values it reads
// the record's 64-bit number into destination; else values[0] (text or number) sets that number and values[1], if given,
// the halfword at +0x20.
GT_FUNCTION(0x0884CF78u, MCarThin_getCarCode, Word, (Game &game, u32 destination, u32 key, s32 count, Ptr<Object_0884CF78_3> values)) {
    GT_FRAME(0x40u);
    if (count <= 0) {
        GT_LOCAL(u32, holder, 4u);
        mCarThin_holder_from(game, &holder, key);
        const Ptr<Object_0884CF78_record> record = holder;
        if (record == 0u) gt_core_null_object_check(game);
        const u32 low = record->f18;
        const u32 high = record->f1C;
        GT_LOCAL(u32, result, 8u);
        adhoc_new_long_object(game, &result, 0u, low, high);
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &holder);
    }
    u32 value = values->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 kind = hString_the_class(game);
    if (gt_game_isInstanceOf(game, value, kind) != 0u) {
        value = values->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 string = frame.at(0x18u);
        call_virtual(game, value, 0xCu, {string, value});
        GT_LOCAL(u32, holder, 0x14u);
        mCarThin_holder_from(game, &holder, key);
        const Ptr<Object_0884CF78_record_v2> record = holder;
        if (record == 0u) gt_core_null_object_check(game);
        const u64 number = find_value_with_fallback(game, word(game, string));
        record->f18 = static_cast<u32>(number);
        record->f1C = static_cast<u32>(number >> 32);
        gt_core_holder_destroy(game, &holder);
        release_string_708(game.rt, game.ctx, word(game, string), frame.at(0u));
    } else {
        GT_LOCAL(u32, holder, 0x10u);
        mCarThin_holder_from(game, &holder, key);
        const Ptr<Object_0884CF78_record_v3> record = holder;
        if (record == 0u) gt_core_null_object_check(game);
        value = values->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, value, 0x50u, {value});
        const u32 low = both.v0;
        const u32 high = both.v1;
        record->f18 = low;
        record->f1C = high;
        gt_core_holder_destroy(game, &holder);
    }
    if (count < 2) {
        return 1u;
    }
    GT_LOCAL(u32, holder, 0xCu);
    mCarThin_holder_from(game, &holder, key);
    const Ptr<Object_0884CF78_record_v4> record = holder;
    if (record == 0u) gt_core_null_object_check(game);
    value = values->f4;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 flags = call_virtual(game, value, 0x3Cu, {value}).v0;
    record->f20 = flags;
    return gt_core_holder_destroy(game, &holder);
}

// Calls 0x0884D3EC with the arguments (1, 0xFFFF).
GT_FUNCTION(0x0884D43Cu, mCarDriverParameter_enlist_at_start, Word, (Game &game)) {
    return mCarDriverParameter_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
