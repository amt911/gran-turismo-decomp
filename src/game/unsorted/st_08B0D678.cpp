// Structured rewrites of functions from 08B0D678 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0D678 {

using namespace gt::game::structured;

namespace {

// Copies a 0x3C-byte record (three 16-byte blocks, then three words) and returns its word at +0x34.
static u32 copy_record_119(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 word0 = word(rt, source + offset);
        const u32 word1 = word(rt, source + offset + 4u);
        const u32 word2 = word(rt, source + offset + 8u);
        const u32 word3 = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, word0);
        put(rt, destination + offset + 4u, word1);
        put(rt, destination + offset + 8u, word2);
        put(rt, destination + offset + 0xCu, word3);
    }
    const u32 last = word(rt, source + 0x38u);
    const u32 first = word(rt, source + 0x30u);
    const u32 middle = word(rt, source + 0x34u);
    put(rt, destination + 0x38u, last);
    put(rt, destination + 0x30u, first);
    put(rt, destination + 0x34u, middle);
    return middle;
}

// An unsigned 64-bit value as a float, through the signed conversion: a value the signed compare does not find positive is
// halved (keeping its low bit), converted and doubled.
static float unsigned_to_float_119(Runtime &rt, AllegrexContext &ctx, u64 value) {
    const u32 low = static_cast<u32>(value);
    const u32 high = static_cast<u32>(value >> 32);
    if (signed_of(call(rt, ctx, 0x08B6EE4Cu, {low, high, 0u, 0u})) > 0) return call_float(rt, ctx, 0x08B6EF68u, {low, high});
    const u64 halved = (value >> 1) | (value & 1u);
    const float half = call_float(rt, ctx, 0x08B6EF68u, {static_cast<u32>(halved), static_cast<u32>(halved >> 32)});
    return half + half;
}

} // namespace

} // namespace st_08B0D678
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0D678;

// The ratio, as a float, of the 64-bit unsigned value of 0x08B0D580 to the one of 0x08B0D5FC (taken as 1 when that one is 0).
GT_FUNCTION(0x08B0D678u, get_item_sum_ratio, Float, (Game &game)) {
    GT_FRAME(0x30u);
    const u64 whole = sum_item_values_2(game);
    const u64 part = sum_item_values(game);
    float divisor = 1.0f;
    if (whole != 0u) divisor = unsigned_to_float_119(game.rt, game.ctx, whole);
    return unsigned_to_float_119(game.rt, game.ctx, part) / divisor;
}

// Under the lock at object+4, runs the pending action chosen by the mode at +0xA4 (0, 1 or 2). If one ran and the low byte of
// the second argument is set, ends in the object's virtual +0x24.
GT_FUNCTION(0x08B0E358u, run_pending_action, Word, (Game &game, Ptr<Object_08AC0248_1> object, u32 notify_word)) {
    const u32 notify = notify_word & 0xFFu;
    u32 target = 0u;
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, address_of(object->lock));
        const u32 mode = word(game, object + 0xA4u);
        put8(game, object + 0xE9u, 1u);
        bool ran = false;
        if (mode == 1u || mode == 2u) {
            if (test_and_set_flag(game, object) != 0u) {
                ran = true;
                const Ptr<Object_08B10C74> holder = object->lock.node.f8.count;
                call_address(game, mode == 1u ? 0x08B11434u : 0x08B10CC4u, {holder, object});
                put(game, object + 0xA8u, 1u);
                call_virtual(game, object, 0x20u, {object});
                clear_flag_locked(game, object);
            }
        } else if (mode == 0u) {
            func_08B0DF0C(game, object);
            put(game, object + 0xA8u, 1u);
            ran = true;
            call_virtual(game, object, 0x20u, {object});
        }
        const u32 result = static_cast<u32>(RecursiveLock_release(game, address_of(object->lock)));
        if (!ran || notify == 0u) return result;
        const Ptr<Object_08B0E358_table> table = object->method_table;
        low_word_before(game, table);
        target = table->method;
    }
    return call_address(game, target, {object}).v0;
}

// Looks up the record of the key (a0) and, when found, sets its kind to 0xD and copies its data to a local block. Returns the
// 64-bit value at +0x10 of that block when its first word is 0, else 0.
GT_FUNCTION(0x08B0EA60u, get_disk_free_size, DoubleWord, (Game &game, u32 key)) {
    GT_FRAME(0x150u);
    const u32 data = frame.at(0u);
    const u32 lookup = frame.at(0x40u);
    reset_fields_and_records(game, data);
    Class_08CD7C38_construct_2(game, lookup);
    const Ptr<Object_08AC0248_1> record = func_08B0EA48(game, lookup, key);
    if (record != 0u) {
        put(game, record + 0x7Cu, 0xDu);
        call_slots_8_and_10(game, record);
        copy_record_119(game, data, record + 0xA8u);
        func_08B0EA58(game, record);
    }
    u32 low = 0u;
    u32 high = 0u;
    if (word(game, data) == 0u) {
        low = word(game, data + 0x10u);
        high = word(game, data + 0x14u);
    }
    Class_08CD7C38_destroy(game, lookup);
    return pair(low, high);
}

// Walks the zero-terminated list of items (a1), building a record for each with the object (a0), the flag byte (a2) and a3.
// Returns the flag pointer at the first item whose record starts with 0, else 0.
GT_FUNCTION(0x08B0ED20u, find_existing_path, Word, (Game &game, Ptr<u8> object, Ptr<u32> items, Ptr<u8> flag, u32 extra)) {
    GT_FRAME(0xB0u);
    const u32 request = frame.at(0u);
    const u32 record = frame.at(0x10u);
    const u32 built = frame.at(0x50u);
    for (Ptr<u32> cursor = items; *cursor != 0u; ++cursor) {
        *flag = 0u;
        const Ptr<u8> item = *cursor;
        put(game, request, flag);
        put(game, request + 4u, extra);
        put(game, request + 8u, 0u);
        copy_normalized_path(game, request, item);
        append_path_components(game, request, object);
        get_file_status(game, built, word(game, request));
        copy_record_119(game, record, built);
        if (word(game, record) == 0u) {
            return flag;
        }
    }
    return 0u;
}

// Looks up the records of two keys (a0, a1); with both, sets the first's kind to 7 and links the second at +0xA0. Returns the
// first's word at +0xA8 in that case, else 4.
GT_FUNCTION(0x08B0EFACu, rename_file_3, Word, (Game &game, u32 key, u32 other_key)) {
    GT_FRAME(0x210u);
    const u32 lookup = frame.at(0u);
    const u32 other_lookup = frame.at(0xF8u);
    u32 result = 4u;
    Class_08CD7C38_construct_2(game, lookup);
    Class_08CD7C38_construct_2(game, other_lookup);
    const Ptr<Object_08AC0248_1> record = func_08B0EA48(game, lookup, key);
    if (record != 0u) {
        const Ptr<Object_08AC0248_1> other = func_08B0EA48(game, other_lookup, other_key);
        if (other != 0u) {
            put(game, record + 0x7Cu, 7u);
            put(game, record + 0xA0u, other);
            call_slots_8_and_10(game, record);
            result = word(game, record + 0xA8u);
            func_08B0EA58(game, other);
        }
        func_08B0EA58(game, record);
    }
    Class_08CD7C38_destroy(game, other_lookup);
    Class_08CD7C38_destroy(game, lookup);
    return result;
}

// Looks up the record of the key (a0), sets its kind to 0xA when the low byte of option_word is 0 and to 0xB otherwise, and returns its
// word at +0xA8 (0x15 without a record).
GT_FUNCTION(0x08B0F0E8u, run_request_ten_or_eleven, Word, (Game &game, u32 key, u32 option_word)) {
    const u32 option = option_word & 0xFFu;
    GT_FRAME(0x110u);
    const u32 lookup = frame.at(0u);
    Class_08CD7C38_construct_2(game, lookup);
    const Ptr<Object_08AC0248_1> record = func_08B0EA48(game, lookup, key);
    const u32 kind = option == 0u ? 0xAu : 0xBu;
    u32 status = 0x15u;
    if (record != 0u) {
        put(game, record + 0x7Cu, kind);
        call_slots_8_and_10(game, record);
        status = word(game, record + 0xA8u);
        func_08B0EA58(game, record);
    }
    Class_08CD7C38_destroy(game, lookup);
    return status;
}

// Looks up the record of the key (a0), sets its kind to 6 and returns its word at +0xA8 (0x15 without a record).
GT_FUNCTION(0x08B0F1F4u, run_request_kind_six, Word, (Game &game, u32 key)) {
    GT_FRAME(0x110u);
    const u32 lookup = frame.at(0u);
    Class_08CD7C38_construct_2(game, lookup);
    const Ptr<Object_08AC0248_1> record = func_08B0EA48(game, lookup, key);
    u32 status = 0x15u;
    if (record != 0u) {
        put(game, record + 0x7Cu, 6u);
        call_slots_8_and_10(game, record);
        status = word(game, record + 0xA8u);
        func_08B0EA58(game, record);
    }
    Class_08CD7C38_destroy(game, lookup);
    return status;
}

// Fills the 0x3C bytes at a0 from the record of the key (a1), after setting it up with a2, the pair at a3, the two optional
// pairs at t0 and the byte t1. Returns a0.
GT_FUNCTION(0x08B0F264u, run_configured_file_request, Void, (Game &game, u32 destination, u32 key, Ptr<Object_08AC04B4_4> config, Ptr<Object_08B0F264_3> pair, Ptr<Object_08B0F264_4> ranges, u32 mode)) {
    const u32 option = mode & 0xFFu;
    GT_FRAME(0x150u);
    reset_fields_and_records(game, destination);
    GT_LOCAL(Object_08B0DC34, lookup, 0u);
    Class_08CD7C08_construct_2(game, &lookup);
    const Ptr<Object_08AC0248_1> record = func_08B0EA48(game, address_of(lookup), key);
    if (record != 0u) {
        const u32 high = pair->high;
        const u32 low = pair->low;
        lookup.file_request.f2C = high;
        lookup.file_request.f14 = option;
        lookup.file_request.f28 = low;
        lookup.file_request.f30 = 0u;
        put(game, record + 0x7Cu, 0u);
        set_optional_three_words(game, record, config);
        const u32 first = ranges->first_start;
        if (first != 0u) {
            const u32 first_end = ranges->first_end;
            put(game, record + 0x6Cu, first);
            put(game, record + 0x70u, first_end);
        }
        const u32 second = ranges->second_start;
        if (second != 0u) {
            const u32 second_end = ranges->second_end;
            put(game, record + 0x74u, second);
            put(game, record + 0x78u, second_end);
        }
        call_slots_8_and_10(game, record);
        copy_record_119(game, destination, record + 0xA8u);
        func_08B0EA58(game, record);
    }
    Class_08CD7C08_destroy(game, pointer_cast<Object_08B0DBF8>(&lookup));
}

// Runs 0x08B0F264 into a local record, with an empty pair and a1, a2, a3 and the byte t0 passed on, then copies the record to
// a0. Returns a0.
GT_FUNCTION(0x08B0F448u, request_file_with_empty_pair, Void, (Game &game, u32 destination, u32 key, Ptr<Object_08AC04B4_4> config, Ptr<Object_08B0F264_4> ranges, u32 flag)) {
    const u32 option = flag & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_3, pair, 0u);
    const u32 record = frame.at(0x10u);
    pair.low = 0u;
    pair.high = 0u;
    run_configured_file_request(game, record, key, config, &pair, ranges, option);
    copy_record_119(game, destination, record);
}

// Runs 0x08B0F264 into a local record, with 0 as its a2 and a2, a3 and the byte t0 moved up one place, then copies the record
// to a0. Returns a0.
GT_FUNCTION(0x08B0F4E0u, request_file_without_config, Void, (Game &game, u32 destination, u32 key, u32 pair, Ptr<Object_08B0F264_4> ranges, u32 option_word)) {
    const u32 option = option_word & 0xFFu;
    GT_FRAME(0x50u);
    const u32 record = frame.at(0u);
    run_configured_file_request(game, record, key, 0u, pair, ranges, option);
    copy_record_119(game, destination, record);
}

// Runs 0x08B0F4E0 into a local record, with an empty pair and a1, a2 and the byte option_word passed on, then copies the record to a0.
// Returns a0.
GT_FUNCTION(0x08B0F570u, request_file_with_ranges, Void, (Game &game, u32 destination, u32 key, Ptr<Object_08B0F264_4> ranges, u32 option_word)) {
    const u32 option = option_word & 0xFFu;
    GT_FRAME(0x60u);
    const u32 pair = frame.at(0u);
    const u32 record = frame.at(0x10u);
    put(game, pair, 0u);
    put(game, pair + 4u, 0u);
    request_file_without_config(game, record, key, pair, ranges, option);
    copy_record_119(game, destination, record);
}

} // namespace gt::game
