// Structured rewrites of functions from 0883E6B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883E6B0 {

using namespace gt::game::structured;

namespace {

// Releases a library string by its text pointer: the header is 0xC below, the use count 4 below; the shared empty one stays.
static void release_string_013(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Asks an object through its virtual +0x3C, after the release build's null check.
static u32 ask_object_013(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

} // namespace st_0883E6B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883E6B0;

// Fills the holder `target` with a new list of long objects, one for each of the 0x08931098() entries that has a name.
GT_FUNCTION(0x0883E6B0u, MSpecDB_getCourseCodeList, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x80u);
    const u32 holder = frame.at(0u);
    const u32 list = frame.at(4u);
    const u32 name = frame.at(8u);
    const s32 count = signed_of(func_08931098(game));
    func_08A98C1C(game, list, static_cast<u32>(count));
    for (s32 index = 0; index < count; ++index) {
        if (signed_of(func_089311B4(game, static_cast<u32>(index), name, 0x40u)) < 0) continue;
        const u64 value = func_08931014(game, name);
        const u32 entries = word(game, list);
        if (entries == 0u) gt_core_null_object_check(game);
        adhoc_new_long_object(game, holder, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
        const u32 entry = word(game, entries + 0x14u) + static_cast<u32>(index) * 4u;
        if (entry != holder) gt_core_holder_reset(game, entry, word(game, holder));
        gt_core_holder_destroy(game, holder);
    }
    if (target != list) gt_core_holder_reset(game, target, word(game, list));
    return gt_core_holder_destroy(game, list);
}

// With a positive count, builds an object from `source` (its key and the two objects at +4 / +8) and assigns it to the holder `target`.
GT_FUNCTION(0x0883EC3Cu, MSpecDB_getRaceSpec, Void, (Game &game, u32 target, s32 count, u32 source)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    const u64 key = func_0883B848(game, source);
    const u32 first = ask_object_013(game.rt, game.ctx, word(game, source + 4u));
    const u32 second = ask_object_013(game.rt, game.ctx, word(game, source + 8u));
    const u64 id = func_0883A3DC(game, static_cast<u32>(key), static_cast<u32>(key >> 32), first, second);
    func_0883A2F4(game, holder);
    const u32 factory = word(game, holder);
    if (factory == 0u) gt_core_null_object_check(game);
    if (func_08838E68(game, factory, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)) != 0u) {
        if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
    }
    gt_core_holder_destroy(game, holder);
}

// With a positive count, looks up the name given by the object in `*slot`; if found, puts its long value in the holder `target`.
GT_FUNCTION(0x0883F10Cu, MSpecDB_getCourseInRaceSet, Void, (Game &game, u32 target, s32 count, u32 slot)) {
    Frame frame(game, 0x40u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 lookup = frame.at(0x10u);
    func_08931B74(game, lookup);
    const u32 source = word(game, slot);
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {name, source});
    if (func_08931E54(game, lookup, word(game, name)) != 0u) {
        const u64 value = func_08931970(game, lookup);
        adhoc_new_long_object(game, holder, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
        if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
        gt_core_holder_destroy(game, holder);
    }
    release_string_013(game.rt, game.ctx, word(game, name), scratch);
    func_08931C38(game, lookup);
}

// With a positive count, looks up the name given by the object in `*slot`; if found, puts its integer value in the holder `target`.
GT_FUNCTION(0x0883F1FCu, MSpecDB_getNumberOfLapsInRaceSet, Void, (Game &game, u32 target, s32 count, u32 slot)) {
    Frame frame(game, 0x40u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 lookup = frame.at(0x10u);
    func_08931B74(game, lookup);
    const u32 source = word(game, slot);
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {name, source});
    if (func_08931E54(game, lookup, word(game, name)) != 0u) {
        const u32 value = func_08931790(game, lookup);
        adhoc_new_integer_object(game, holder, value);
        if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
        gt_core_holder_destroy(game, holder);
    }
    release_string_013(game.rt, game.ctx, word(game, name), scratch);
    func_08931C38(game, lookup);
}

// With two or more arguments in `slots`, looks up the name from the first and puts in `target` the integer found for the second.
GT_FUNCTION(0x0883F2E8u, MSpecDB_getPrizeInRaceSet, Void, (Game &game, u32 target, s32 count, u32 slots)) {
    Frame frame(game, 0x50u);
    if (count < 2) return;
    const u32 scratch = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 lookup = frame.at(0x10u);
    func_08931B74(game, lookup);
    const u32 source = word(game, slots);
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {name, source});
    if (func_08931E54(game, lookup, word(game, name)) != 0u) {
        const u32 key = ask_object_013(game.rt, game.ctx, word(game, slots + 4u));
        const u32 value = func_08931990(game, lookup, key);
        adhoc_new_integer_object(game, holder, value);
        if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
        gt_core_holder_destroy(game, holder);
    }
    release_string_013(game.rt, game.ctx, word(game, name), scratch);
    func_08931C38(game, lookup);
}

// From level 3 on, finds the long id for `source` (its key and the two objects at +4 / +8) and, unless -1, boxes it into `target`.
GT_FUNCTION(0x0883F40Cu, MSpecDB_getRaceCodeFromCar, Void, (Game &game, u32 target, s32 level, u32 source)) {
    Frame frame(game, 0x30u);
    if (level < 3) return;
    const u32 holder = frame.at(0u);
    const u64 key = func_0883B848(game, source);
    const u32 first = ask_object_013(game.rt, game.ctx, word(game, source + 4u));
    const u32 second = ask_object_013(game.rt, game.ctx, word(game, source + 8u));
    const u64 id = func_0883A3DC(game, static_cast<u32>(key), static_cast<u32>(key >> 32), first, second);
    if (id == ~u64{0}) return;
    adhoc_new_long_object(game, holder, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
    if (target != holder) gt_core_holder_reset(game, target, word(game, holder));
    gt_core_holder_destroy(game, holder);
}

// Puts in the holder `target` a new list with one string object for each maker record.
GT_FUNCTION(0x0883FF50u, MSpecDB_getMakerLabelList, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    const u32 name = frame.at(4u);
    const u32 item = frame.at(8u);
    const u32 count = frame.at(0xCu);
    const u32 list = frame.at(0x10u);
    put(game, count, 0u);
    const u32 records = SpecDB_get_maker_size(game, count);
    func_08A98C1C(game, list, word(game, count));
    for (u32 index = 0u; index < word(game, count); ++index) {
        const u32 text = func_0892C880(game, word(game, records + index * 8u));
        const u32 entries = word(game, list);
        if (entries == 0u) gt_core_null_object_check(game);
        func_08B85EB8(game, name, text, allocator);
        func_08A6D2D4(game, item, name);
        const u32 entry = word(game, entries + 0x14u) + index * 4u;
        if (entry != item) gt_core_holder_reset(game, entry, word(game, item));
        gt_core_holder_destroy(game, item);
        release_string_013(game.rt, game.ctx, word(game, name), scratch);
    }
      // the failed `index < count` test
    if (target != list) gt_core_holder_reset(game, target, word(game, list));
    return gt_core_holder_destroy(game, list);
}

// Puts in the holder `target` a new list with one (name, number) pair for each maker record.
GT_FUNCTION(0x088400B4u, MSpecDB_getMakerLabelListPair, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    const u32 number = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 string_item = frame.at(0xCu);
    const u32 count = frame.at(0x10u);
    const u32 list = frame.at(0x14u);
    const u32 pair = frame.at(0x18u);
    put(game, count, 0u);
    const u32 records = SpecDB_get_maker_size(game, count);
    func_08A98C1C(game, list, word(game, count));
    for (u32 index = 0u; index < word(game, count); ++index) {
        const u32 record = records + index * 8u;
        const u32 text = func_0892C880(game, word(game, record));
        func_08A98C1C(game, pair, 2u);
        const u32 first = word(game, word(game, pair) + 0x14u);
        func_08B85EB8(game, name, text, allocator);
        func_08A6D2D4(game, string_item, name);
        if (first != string_item) gt_core_holder_reset(game, first, word(game, string_item));
        gt_core_holder_destroy(game, string_item);
        release_string_013(game.rt, game.ctx, word(game, name), scratch);
        const u32 second = word(game, word(game, pair) + 0x14u) + 4u;
        adhoc_new_integer_object(game, number, word(game, record));
        if (second != number) gt_core_holder_reset(game, second, word(game, number));
        gt_core_holder_destroy(game, number);
        const u32 entries = word(game, list);
        if (entries == 0u) gt_core_null_object_check(game);
        const u32 entry = word(game, entries + 0x14u) + index * 4u;
        if (entry != pair) gt_core_holder_reset(game, entry, word(game, pair));
        gt_core_holder_destroy(game, pair);
    }
      // the failed `index < count` test
    if (target != list) gt_core_holder_reset(game, target, word(game, list));
    return gt_core_holder_destroy(game, list);
}

} // namespace gt::game
