// Structured rewrites of functions from 08840390 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0884.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08840390 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `text` and frees it through `scratch` after the last one. The
// shared empty string is left alone, and then v0 is its header.
static void release_string_014(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, header);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Copies the 15 words (0x3C bytes) of a record.
static void copy_record_014(Runtime &rt, u32 from, u32 to) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

} // namespace st_08840390
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08840390;

// Builds one entry per tuner into the list of a new table and assigns the table to the holder `object`.
GT_FUNCTION(0x08840390u, MSpecDB_getTunerLabelList, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 flag = frame.at(1u);
    const u32 name = frame.at(4u);
    const u32 entry = frame.at(8u);
    const u32 count = frame.at(0xCu);
    const u32 table = frame.at(0x10u);
    put(game, count, 0u);
    Ptr<Object_08840390_cursor> cursor = SpecDB_get_tuner_size(game, count);
    func_08A98C1C(game, table, word(game, count));
    if (word(game, count) != 0u) {
        u32 index = 0u;
        do {
            const u32 id = cursor->f0;
            ++cursor;
            const Ptr<u8> record = func_0892C8B8(game, id);
            const Ptr<Object_08840390_list> list = word(game, table);
            if (list == 0u) gt_core_null_object_check(game);
            func_08B85EB8(game, name, record, flag);
            func_08A6D2D4(game, entry, name);
            const u32 slot = list->f14 + index * 4u;
            ++index;
            if (slot != entry) gt_core_holder_reset(game, slot, word(game, entry));
            gt_core_holder_destroy(game, entry);
            release_string_014(game.rt, game.ctx, word(game, name), scratch);
        } while (index < word(game, count));
    }
    if (object != table) gt_core_holder_reset(game, object, word(game, table));
    return gt_core_holder_destroy(game, table);
}

// Like 0x08840390, but each entry of the new list is a pair: the tuner's name and its id. The list goes to the holder `object`.
GT_FUNCTION(0x088404F4u, MSpecDB_getTunerLabelListPair, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 flag = frame.at(1u);
    const u32 id_value = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 label = frame.at(0xCu);
    const u32 count = frame.at(0x10u);
    const u32 table = frame.at(0x14u);
    const u32 pair = frame.at(0x18u);
    put(game, count, 0u);
    Ptr<Object_088404F4_cursor> cursor = SpecDB_get_tuner_size(game, count);
    func_08A98C1C(game, table, word(game, count));
    if (word(game, count) != 0u) {
        u32 index = 0u;
        do {
            const Ptr<u8> record = func_0892C8B8(game, cursor->f0);
            func_08A98C1C(game, pair, 2u);
            const u32 label_slot = word(game, word(game, pair) + 0x14u);
            func_08B85EB8(game, name, record, flag);
            func_08A6D2D4(game, label, name);
            if (label_slot != label) gt_core_holder_reset(game, label_slot, word(game, label));
            gt_core_holder_destroy(game, label);
            release_string_014(game.rt, game.ctx, word(game, name), scratch);
            const u32 id_slot = word(game, word(game, pair) + 0x14u) + 4u;
            adhoc_new_integer_object(game, id_value, cursor->f0);
            if (id_slot != id_value) gt_core_holder_reset(game, id_slot, word(game, id_value));
            gt_core_holder_destroy(game, id_value);
            const Ptr<Object_088404F4_list> list = word(game, table);
            if (list == 0u) gt_core_null_object_check(game);
            const u32 slot = list->f14 + index * 4u;
            if (slot != pair) gt_core_holder_reset(game, slot, word(game, pair));
            gt_core_holder_destroy(game, pair);
            ++index;
            ++cursor;
        } while (index < word(game, count));
    }
    if (object != table) gt_core_holder_reset(game, object, word(game, table));
    return gt_core_holder_destroy(game, table);
}

// With `count` above 0, loads the two records named after the number of `value` and assigns to the holder `destination` an
// integer object taken from the second one (0 when either record reports an error).
GT_FUNCTION(0x08840A0Cu, MSpecDB_getCourseLayoutCount, Void, (Game &game, u32 destination, s32 count, u32 value)) {
    Frame frame(game, 0x230u);
    if (count <= 0) return;
    const u64 key = func_0883B950(game, value);
    const u32 number = func_089312DC(game, static_cast<u32>(key), static_cast<u32>(key >> 32));
    const u32 small = frame.at(0x88u);
    const u32 text = frame.at(0xC8u);
    const u32 first = frame.at(0x108u);
    const u32 second = frame.at(0x148u);
    gt_libc_snprintf(game, small, 0x40u, 0x08C9C478u, number);
    gt_libc_sprintf(game, text, 0x08C9C4ECu, small);
    func_08B0CE58(game, first);
    func_08B0CE58(game, second);
    const u32 first_built = frame.at(0x190u);
    const u32 first_copy = frame.at(0x48u);
    func_08B0EC60(game, first_built, text);
    copy_record_014(game, first_built, first_copy);
    copy_record_014(game, first_copy, first);
    u32 result = 0u;
    if (word(game, first) == 0u) {
        const u32 second_built = frame.at(0x1D0u);
        const u32 second_copy = frame.at(0x8u);
        func_08B10204(game, second_built, text, 1u);
        copy_record_014(game, second_built, second_copy);
        copy_record_014(game, second_copy, second);
        if (word(game, second) == 0u) {
            const Ptr<Object_088FDA54> data = word(game, second + 0x20u);
            func_088FDDF8(game, data);
            result = func_088FDA54(game, data);
            gt_libc_free(game, data);
        }
    }
    const u32 holder = frame.at(0u);
    adhoc_new_integer_object(game, holder, result);
    if (destination != holder) gt_core_holder_reset(game, destination, word(game, holder));
    gt_core_holder_destroy(game, holder);
}

// With `count` above 0, counts the car labels that equal the name the object in `*source` gives, and assigns that number to
// the holder `object`.
GT_FUNCTION(0x08840D84u, MSpecDB_getTunerCarLabelCount, Void, (Game &game, u32 object, s32 count, Ptr<Object_08840D84_2> source)) {
    Frame frame(game, 0x80u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    const u32 result = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 list = frame.at(0xCu);
    const u32 value = frame.at(0x10u);
    const u32 key = frame.at(0x14u);
    const u32 provider = source->f0;
    if (provider == 0u) gt_core_null_object_check(game);
    call_virtual(game, provider, 0xCu, {name, provider});
    const u32 labels = SpecDB_get_car_label_count(game);
    func_08A98C1C(game, list, labels);
    u32 matches = 0u;
    if (signed_of(labels) > 0) {
        u32 index = 0u;
        do {
            const s32 found = signed_of(func_0893119C(game, index, key, 0x40u));
            ++index;
            if (found >= 0) {
                const u64 id = func_08930170(game, key);
                adhoc_new_long_object(game, value, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
                const Ptr<u8> label = func_0883B7F8(game, 1u, value);
                if (gt_libc_strcmp(game, word(game, name), label) == 0u) ++matches;
                gt_core_holder_destroy(game, value);
            }
        } while (labels != index);
    }
    adhoc_new_integer_object(game, result, matches);
    if (object != result) gt_core_holder_reset(game, object, word(game, result));
    gt_core_holder_destroy(game, result);
    gt_core_holder_destroy(game, list);
    release_string_014(game.rt, game.ctx, word(game, name), scratch);
}

// With `count` above 0, combines a key made from `request` with what the first one or two objects of `items` answer, and
// assigns what 0x08857EE4 makes of it to the holder `output`.
GT_FUNCTION(0x088423B8u, MReplayInfo_getCarParameter, Void, (Game &game, u32 output, u32 request, s32 count, Ptr<Object_088423B8_3> items)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    const u32 source = frame.at(4u);
    func_088418B4(game, source, request);
    const Ptr<Object_0881B068> handle = word(game, source);
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CCDC_2> key = func_0884177C(game, handle);
    gt_core_holder_destroy(game, source);
    const u32 first = items->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first}).v0;
    const Ptr<Object_08857B24_1> combined = func_0888EBE0(game, key, first_value);
    u32 second_value = 0u;
    if (count < 2) {
    } else {
        const u32 second = items->f4;
        if (second == 0u) gt_core_null_object_check(game);
        second_value = call_virtual(game, second, 0x30u, {second}).v0;
    }
    if (combined == 0u) return;
    func_08857EE4(game, holder, combined, second_value);
    if (output != holder) gt_core_holder_reset(game, output, word(game, holder));
    gt_core_holder_destroy(game, holder);
}

// With `count` above 0, looks `key` up and assigns to the holder `result` a bool object: true only when the match was
// absent from the key's data and `name` was applied to it.
GT_FUNCTION(0x08843BD0u, MRaceBuildParameter_addClientCandidate, Void, (Game &game, u32 result, u32 name, s32 count, u32 key)) {
    Frame frame(game, 0x60u);
    if (count <= 0) return;
    const u32 holder = frame.at(0x10u);
    const u32 table = frame.at(0x14u);
    func_08A2D338(game, holder, key);
    const Ptr<Object_08A2D1B8> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D45D8_1> data = func_08A2D1B8(game, object);
    func_08B09F98(game, table);
    func_08B0979C(game);
    const u32 found = func_08B09438(game);
    u32 answer;
    u32 flag = 0u;
    if (found == 0u) {
        answer = frame.at(0xCu);
    } else if (func_08B096DC(game, pointer_cast<Object_08838DA8_1>(data), table) != 0u) {
        answer = frame.at(8u);
    } else {
        const u32 source = frame.at(4u);
        func_088435A8(game, source, name);
        const Ptr<Object_08843404> entry = word(game, source);
        if (entry == 0u) gt_core_null_object_check(game);
        const Ptr<Object_088D45D8> target = func_08843404(game, entry);
        func_088D45D8(game, target, data);
        gt_core_holder_destroy(game, source);
        answer = frame.at(0u);
        flag = 1u;
    }
    adhoc_new_bool_object(game, answer, flag);
    if (result != answer) gt_core_holder_reset(game, result, Ptr<Object_08808608>(answer)->f0[0u]);
    gt_core_holder_destroy(game, answer);
    func_08B09290(game);
    gt_core_holder_destroy(game, holder);
}

// Makes a 0x1C-byte object from `value` with 0x08844478 and hands it to the holder `output` through 0x08A76AB4.
GT_FUNCTION(0x08844530u, func_08844530, Void, (Game &game, Ptr<Object_08808608> output, Ptr<Object_08844478_1> value)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08843B00> block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08844478(game, block, value);
    put(game, frame.at(0u), block);
    func_08A76AB4(game, output, frame.at(0u));
}

} // namespace gt::game
