// Structured rewrites of functions from 0883E6B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0884.hpp"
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
    constexpr u32 empty_header = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Asks an object through its virtual +0x3C, after the release build's null check.
static u32 ask_object_013(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08C9BD48});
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
    GT_FRAME(0x80u);
    GT_LOCAL(u32, holder, 0u);
    GT_LOCAL(u32, list, 4u);
    GT_LOCAL(Object_08838DA8_1, name, 8u);
    const s32 count = signed_of(func_08931098(game));
    ArrayObject_make(game, &list, static_cast<u32>(count));
    for (s32 index = 0; index < count; ++index) {
        if (signed_of(func_089311B4(game, static_cast<u32>(index), address_of(name), 0x40u)) < 0) continue;
        const u64 value = get_specdb_slot_34_value(game, &name);
        const Ptr<Object_0883E6B0_entries> entries = list;
        if (entries == 0u) gt_core_null_object_check(game);
        adhoc_new_long_object(game, &holder, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
        const u32 entry = entries->elements + static_cast<u32>(index) * 4u;
        if (entry != address_of(holder)) gt_core_holder_reset(game, entry, holder);
        gt_core_holder_destroy(game, &holder);
    }
    if (target != address_of(list)) gt_core_holder_reset(game, target, list);
    return gt_core_holder_destroy(game, &list);
}

// With a positive count, builds an object from `source` (its key and the two objects at +4 / +8) and assigns it to the holder `target`.
GT_FUNCTION(0x0883EC3Cu, MSpecDB_getRaceSpec, Void, (Game &game, u32 target, s32 count, Ptr<Object_0883EC3C_2> source)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    GT_LOCAL(u32, holder, 0u);
    const u64 key = get_code_from_value(game, pointer_cast<Object_0883B848>(source));
    const u32 first = ask_object_013(game.rt, game.ctx, source->f4);
    const u32 second = ask_object_013(game.rt, game.ctx, source->f8);
    const u64 id = get_race_id_pair(game, static_cast<u32>(key), static_cast<u32>(key >> 32), first, second);
    mRaceSpec_new_object(game, &holder);
    const Ptr<Object_08838E68> factory = holder;
    if (factory == 0u) gt_core_null_object_check(game);
    if (forward_to_member_object(game, factory, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)) != 0u) {
        if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
    }
    gt_core_holder_destroy(game, &holder);
}

// With a positive count, looks up the name given by the object in `*slot`; if found, puts its long value in the holder `target`.
GT_FUNCTION(0x0883F10Cu, MSpecDB_getCourseInRaceSet, Void, (Game &game, u32 target, s32 count, Ptr<Object_0883F10C_2> slot)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    GT_LOCAL(u32, holder, 4u);
    const u32 name = frame.at(8u);
    GT_LOCAL(Object_08838DA8, lookup, 0x10u);
    Class_08CC67A8_construct(game, &lookup);
    const u32 source = slot->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {name, source});
    if (apply_id_found_by_name(game, &lookup, word(game, name)) != 0u) {
        const u64 value = func_08931970(game, pointer_cast<Object_089316D0>(&lookup));
        adhoc_new_long_object(game, &holder, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
        if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
        gt_core_holder_destroy(game, &holder);
    }
    release_string_013(game.rt, game.ctx, word(game, name), scratch);
    Class_08CC67A8_destroy(game, &lookup);
}

// With a positive count, looks up the name given by the object in `*slot`; if found, puts its integer value in the holder `target`.
GT_FUNCTION(0x0883F1FCu, MSpecDB_getNumberOfLapsInRaceSet, Void, (Game &game, u32 target, s32 count, Ptr<Object_0883F1FC_2> slot)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    GT_LOCAL(u32, holder, 4u);
    const u32 name = frame.at(8u);
    GT_LOCAL(Object_08838DA8, lookup, 0x10u);
    Class_08CC67A8_construct(game, &lookup);
    const u32 source = slot->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {name, source});
    if (apply_id_found_by_name(game, &lookup, word(game, name)) != 0u) {
        const u32 value = func_08931790(game, pointer_cast<Object_089316D0>(&lookup));
        adhoc_new_integer_object(game, address_of(holder), value);
        if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
        gt_core_holder_destroy(game, &holder);
    }
    release_string_013(game.rt, game.ctx, word(game, name), scratch);
    Class_08CC67A8_destroy(game, &lookup);
}

// With two or more arguments in `slots`, looks up the name from the first and puts in `target` the integer found for the second.
GT_FUNCTION(0x0883F2E8u, MSpecDB_getPrizeInRaceSet, Void, (Game &game, u32 target, s32 count, Ptr<Object_0883F2E8_2> slots)) {
    GT_FRAME(0x50u);
    if (count < 2) return;
    const u32 scratch = frame.at(0u);
    GT_LOCAL(u32, holder, 4u);
    const u32 name = frame.at(8u);
    GT_LOCAL(Object_08838DA8, lookup, 0x10u);
    Class_08CC67A8_construct(game, &lookup);
    const u32 source = slots->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {name, source});
    if (apply_id_found_by_name(game, &lookup, word(game, name)) != 0u) {
        const u32 key = ask_object_013(game.rt, game.ctx, slots->f4);
        const u32 value = get_prize_by_index(game, pointer_cast<Object_08931990>(&lookup), key);
        adhoc_new_integer_object(game, address_of(holder), value);
        if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
        gt_core_holder_destroy(game, &holder);
    }
    release_string_013(game.rt, game.ctx, word(game, name), scratch);
    Class_08CC67A8_destroy(game, &lookup);
}

// From level 3 on, finds the long id for `source` (its key and the two objects at +4 / +8) and, unless -1, boxes it into `target`.
GT_FUNCTION(0x0883F40Cu, MSpecDB_getRaceCodeFromCar, Void, (Game &game, u32 target, s32 level, Ptr<Object_0883F40C_2> source)) {
    GT_FRAME(0x30u);
    if (level < 3) return;
    GT_LOCAL(u32, holder, 0u);
    const u64 key = get_code_from_value(game, pointer_cast<Object_0883B848>(source));
    const u32 first = ask_object_013(game.rt, game.ctx, source->f4);
    const u32 second = ask_object_013(game.rt, game.ctx, source->f8);
    const u64 id = get_race_id_pair(game, static_cast<u32>(key), static_cast<u32>(key >> 32), first, second);
    if (id == ~u64{0}) return;
    adhoc_new_long_object(game, &holder, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
    if (target != address_of(holder)) gt_core_holder_reset(game, target, holder);
    gt_core_holder_destroy(game, &holder);
}

// Puts in the holder `target` a new list with one string object for each maker record.
GT_FUNCTION(0x0883FF50u, MSpecDB_getMakerLabelList, Word, (Game &game, u32 target)) {
    GT_FRAME(0x50u);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    GT_LOCAL(u32, name, 4u);
    GT_LOCAL(u32, item, 8u);
    GT_LOCAL(u32, count, 0xCu);
    GT_LOCAL(u32, list, 0x10u);
    count = 0u;
    const Ptr<Object_0883FF50_records> records = SpecDB_get_maker_size(game, &count);
    ArrayObject_make(game, &list, count);
    for (u32 index = 0u; index < count; ++index) {
        const u32 text = func_0892C880(game, records[index].f0);
        const Ptr<Object_0883FF50_entries> entries = list;
        if (entries == 0u) gt_core_null_object_check(game);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&name), text, allocator);
        StringObject_make(game, &item, &name);
        const u32 entry = entries->labels + index * 4u;
        if (entry != address_of(item)) gt_core_holder_reset(game, entry, item);
        gt_core_holder_destroy(game, &item);
        release_string_013(game.rt, game.ctx, name, scratch);
    }
      // the failed `index < count` test
    if (target != address_of(list)) gt_core_holder_reset(game, target, list);
    return gt_core_holder_destroy(game, &list);
}

// Puts in the holder `target` a new list with one (name, number) pair for each maker record.
GT_FUNCTION(0x088400B4u, MSpecDB_getMakerLabelListPair, Word, (Game &game, u32 target)) {
    GT_FRAME(0x50u);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    GT_LOCAL(u32, number, 4u);
    GT_LOCAL(u32, name, 8u);
    GT_LOCAL(u32, string_item, 0xCu);
    GT_LOCAL(u32, count, 0x10u);
    GT_LOCAL(u32, list, 0x14u);
    GT_LOCAL(u32, pair, 0x18u);
    count = 0u;
    const Ptr<Object_088400B4_record> records = SpecDB_get_maker_size(game, &count);
    ArrayObject_make(game, &list, count);
    for (u32 index = 0u; index < count; ++index) {
        const Ptr<Object_088400B4_record> record = records + index * 8u;
        const u32 text = func_0892C880(game, record->f0);
        ArrayObject_make(game, &pair, 2u);
        const u32 first = word(game, pair + 0x14u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&name), text, allocator);
        StringObject_make(game, &string_item, &name);
        if (first != address_of(string_item)) gt_core_holder_reset(game, first, string_item);
        gt_core_holder_destroy(game, &string_item);
        release_string_013(game.rt, game.ctx, name, scratch);
        const u32 second = word(game, pair + 0x14u) + 4u;
        adhoc_new_integer_object(game, address_of(number), record->f0);
        if (second != address_of(number)) gt_core_holder_reset(game, second, number);
        gt_core_holder_destroy(game, &number);
        const Ptr<Object_088400B4_entries> entries = list;
        if (entries == 0u) gt_core_null_object_check(game);
        const u32 entry = entries->labels + index * 4u;
        if (entry != address_of(pair)) gt_core_holder_reset(game, entry, pair);
        gt_core_holder_destroy(game, &pair);
    }
      // the failed `index < count` test
    if (target != address_of(list)) gt_core_holder_reset(game, target, list);
    return gt_core_holder_destroy(game, &list);
}

} // namespace gt::game
