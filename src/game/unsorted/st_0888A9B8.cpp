// Structured rewrites of functions from 0888A9B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888A9B8 {

using namespace gt::game::structured;

namespace {

// A big-endian word read into host order, or the reverse (`wsbw`).
static u32 swapped_028(u32 value) { return __builtin_bswap32(value); }

} // namespace

} // namespace st_0888A9B8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888A9B8;

// Sets up entry `index` of the object from 16 bytes at `source`, two words and 16 colour-like values (chosen by the byte at
// +0x1C35). With a non-zero flag byte it also hands the entry to two lists and refills the 100 values of the index's block.
GT_FUNCTION(0x0888A9B8u, func_0888A9B8, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32 a4, u32 a5, u32 a6)) {
    const u32 object = a0, index = a1, source = a2;
    const u32 field_18 = a4, field_1C = a5, flag = a6 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 entry = object + 168u * index + 0xD78u;
    func_08B7C830(game, entry, source, 0x10u);
    put(game, entry + 0x18u, field_18);
    put(game, entry + 0x1Cu, field_1C);
    put16(game, entry + 0x14u, 0xFFFFu);
    put8(game, entry + 0x11u, 0u);
    put8(game, entry + 0x12u, 0u);
    put8(game, entry + 0x13u, 0u);
    const auto current_value = [&] { return u8_at(game, object + 0x1C35u) == 0u ? 0x481907FFu : 0xFFFFFFFFu; };
    const u32 head_value = current_value();
    put(game, entry + 0x24u, 0u);
    put(game, entry + 0x20u, head_value);
    u32 value = 0u;
    for (u32 i = 0u; i < 16u; ++i) {
        value = current_value();
        put(game, entry + 0x28u + i * 4u, value);
        put(game, entry + 0x68u + i * 4u, 0u);
    }
    if (flag != 0u) {
        const u32 row = object + 168u * index;
        func_0888A878(game, row + 0x1018u, entry);
        func_0888A878(game, row + 0x12B8u, entry);
        const u32 block = object + 432u * index + 0x1560u;
        put16(game, block, 0u);
        put16(game, block + 2u, 0u);
        put16(game, block + 4u, 0u);
        for (u32 i = 0u; i < 100u; ++i) {
            value = current_value();
            put(game, block + 0x1Cu + i * 4u, value);
        }
    }
    return value;
}

// For each of the `count` halfword ids in `table`: passes the start type of `base` to the id's slot and refreshes the id's
// entry. Then sends one message of type 9 per id to the object at +0x18.
GT_FUNCTION(0x0888B4E0u, func_0888B4E0, Void, (Game &game, u32 a0, u32 a1, u32 a2, s32 count)) {
    const u32 object = a0, base = a1, table = a2;
    Frame frame(game, 0xD0u);
    if (count <= 0) return;
    u32 cursor = table;
    s32 done = 0;
    do {
        const u32 pool = word(game, object + 4u);
        const u32 id = u16_at(game, cursor);
        const u32 slot_object = word(game, pool + 0x620u);
        const u32 type = RaceParameter_start_type(game, base);
        func_088D2E78(game, slot_object, id, type);
        const u32 found = func_088DA788(game, word(game, object + 4u), id);
        ++done;
        cursor += 2u;
        func_088D089C(game, found);
    } while (count != done);

    cursor = table;
    done = 0;
    do {
        const u32 id = u16_at(game, cursor);
        const u32 target = word(game, object + 0x18u);
        put(game, frame.at(8u), id);
        put(game, frame.at(0u), 9u);
        ++done;
        cursor += 2u;
        func_088936A4(game, target, frame.at(0u));
    } while (count != done);
}

// Runs the optional callback at +0x2C with (first, second, the word at +0x30), then sends message 0x1D carrying the three
// arguments to the object at +0x18.
GT_FUNCTION(0x0888C03Cu, func_0888C03C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 object = a0, first = a1, second = a2, third = a3;
    Frame frame(game, 0xC0u);
    const u32 callback = word(game, object + 0x2Cu);
    if (callback != 0u) call_pointer(game, callback, {first, second, word(game, object + 0x30u), third});
    const u32 target = word(game, object + 0x18u);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x10u), third);
    put(game, frame.at(0u), 0x1Du);
    return func_088936A4(game, target, frame.at(0u));
}

// Collects those of the two ids whose entries qualify (flags clear, and for record flag 8 far enough from the other id's
// position and longer than it) and passes the list to the object's +0x70 virtual. v0 is 0 without record flags 0x18.
GT_FUNCTION(0x0888E81Cu, func_0888E81C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = a0, first = a1, second = a2;
    Frame frame(game, 0x70u);
    const u32 record = func_0889417C(game, word(game, object + 0xCu));
    const u32 flags = word(game, record);
    const u32 enabled_byte = word(game, word(game, object + 4u) + 0x618u);
    if ((flags & 0x18u) == 0u) {
        return 0u;
    }
    const u32 ids = frame.at(4u);
    put(game, ids + 4u, 0xFFFFFFFFu);
    put(game, ids, 0xFFFFFFFFu);
    const u32 first_valid = func_088DB2C8(game, word(game, object + 4u), first);
    put(game, ids, first_valid != 0u ? first : word(game, ids));
    const u32 second_valid = func_088DB2C8(game, word(game, object + 4u), second);
    put(game, ids + 4u, second_valid != 0u ? second : word(game, ids + 4u));

    s32 collected = 0;
    for (u32 which = 0u; which != 2u; ++which) {
        const u32 id = word(game, ids + which * 4u);
        if (signed_of(id) < 0) continue;
        const u32 entry = func_088DA788(game, word(game, object + 4u), id);
        if (u8_at(game, entry + 0x25u) != 0u) continue;
        if (u8_at(game, entry + 0x27u) != 0u) continue;
        if (u8_at(game, entry + 0x26u) != 0u) continue;
        if (u8_at(game, enabled_byte) == 0u) continue;
        if ((word(game, record) & 8u) == 0u) {
            ++collected;  // counted without storing the id
            continue;
        }
        const u32 position = entry + 0x1BCu;
        put(game, frame.at(0x20u), position);
        const u32 other = func_088DA788(game, word(game, object + 4u), which != 0u ? first : second);
        const u32 difference = frame.at(0xCu);
        const u32 other_position = other + 0x1BCu;
        const u32 x = word(game, other_position);
        put(game, frame.at(0x24u), other_position);
        put(game, difference, x);
        const u32 y = word(game, other_position + 4u);
        const u32 own_position = word(game, frame.at(0x20u));
        put(game, difference + 4u, y);
        put(game, difference + 8u, word(game, other_position + 8u));
        put(game, difference + 0xCu, word(game, other_position + 0xCu));
        func_08B4A8D4(game, difference, difference, own_position);
        const float distance = std::sqrt(func_08B4A744(game, difference)) * 216.0f;
        if (distance <= 30.0f) continue;
        const float own_length = std::sqrt(func_08B4A744(game, word(game, frame.at(0x20u))));
        const float other_length = std::sqrt(func_08B4A744(game, word(game, frame.at(0x24u))));
        if (own_length <= other_length) continue;
        put16(game, frame.at(0u) + static_cast<u32>(collected) * 2u, id);
        ++collected;
    }
    if (collected <= 0) return 2u;
    put8(game, word(game, word(game, object + 4u) + 0x618u), 0u);
    return call_virtual(game, object, 0x70u, {object, word(game, object + 4u) + 4u, frame.at(0u), static_cast<u32>(collected), 0u, 0u}).v0;
}

// Teardown, only when the byte at +0x1D4 is set: destroys and frees the 4 objects at +0x1A0 and the 4 x 2 objects at
// +0x1B0, releases the block at +0x184 and clears the byte.
GT_FUNCTION(0x0888EA68u, func_0888EA68, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 active = u8_at(game, object + 0x1D4u);
    if (active == 0u) return;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 slot = object + 0x1A0u + i * 4u;
        const u32 held = word(game, slot);
        if (held == 0u) continue;
        func_088A7548(game, held);
        func_08B64654(game, held);
        put(game, slot, 0u);
    }
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = 0u; column < 2u; ++column) {
            const u32 slot = object + 0x1B0u + row * 8u + column * 4u;
            const u32 held = word(game, slot);
            if (held == 0u) continue;
            func_088978B4(game, held);
            func_08B64654(game, held);
            put(game, slot, 0u);
        }
    }
    const u32 block = word(game, object + 0x184u);
    if (block != 0u) {
        func_08B61FC0(game, block);
        put(game, object + 0x184u, 0u);
    }
    put8(game, object + 0x1D4u, 0u);
}

// Looks up item `item` of the record found for (object, key) and hands its id and car code to `target`; returns 1 on
// success and 0 otherwise.
GT_FUNCTION(0x08890330u, func_08890330, Void, (Game &game, u32 a0, u32 a1, s32 item, u32 target)) {
    const u32 object = a0, key = a1;
    Frame frame(game, 0x30u);
    const u32 selection = frame.at(0u);
    func_088A79AC(game, selection, 0u);
    const auto apply = [&] {
        if (func_088902EC(game, object, key, selection) == 0u) return false;
        const u32 record = func_0888FEF0(game, object, key);
        if (record == 0u) return false;
        if (item >= signed_of(func_0888FE78(game, object, key))) return false;
        const u32 items = swapped_028(word(game, record + 0x14u));
        const u32 id = word(game, items + static_cast<u32>(item) * 16u);
        CarParameter_car_code(game, selection);
        func_08897F60(game, target, swapped_028(id));
        return true;
    };
    const u32 success = apply() ? 1u : 0u;
    func_088A7548(game, selection);
}

// Compacts the data of the two record tables (+0xE8 and +0xF0) of the object's big-endian header so that each block
// follows the previous one, and takes the consumed bytes off the size at +0xC. A header with +4 zero is set up and
// finished around it.
GT_FUNCTION(0x08890788u, func_08890788, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 header = word(game, object);
    const bool fresh = word(game, header + 4u) == 0u;
    if (fresh) func_08890068(game, object);

    u32 total = 0u;
    u32 end = 0u;  // where the previous record's routine stopped
    const auto compact = [&](u32 table, u32 stride, u32 routine) {
        const s32 first_count = signed_of(swapped_028(word(game, table)));
        u32 record = swapped_028(word(game, table + 4u));
        if (first_count <= 0) return;
        s32 index = 0;
        do {
            if (index > 0 || end != 0u) {
                const u32 source = swapped_028(word(game, record + 8u));
                const u32 size = swapped_028(word(game, record + 0xCu));
                gt_libc_memmove(game, end, source, size);
                put(game, record + 8u, swapped_028(end));
            }
            end = call_address(game, routine, {record, frame.at(0u)}).v0;
            total += word(game, frame.at(0u));
            record += stride;
            ++index;
        } while (index < signed_of(swapped_028(word(game, table))));
    };
    compact(header + 0xE8u, 0x20u, 0x0888FE08u);
    compact(header + 0xF0u, 0x10u, 0x0888FE40u);

    const u32 size = swapped_028(swapped_028(word(game, header + 0xCu)) - total);
    put(game, header + 0xCu, size);
    if (fresh) func_08890554(game, object);
}

// Fills the big-endian structure of the object: `value` at +0xE0, the byte `option` at +0x64, a 64-bit value at +0x18,
// and copies 17 words of the record chosen by (group, item). Returns that record's +0x7C word byte-reversed.
GT_FUNCTION(0x08890D80u, func_08890D80, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 option)) {
    const u32 object = a0, value = a1, group = a2, item = a3;
    Frame frame(game, 0x20u);
    func_08890CC8(game, object);
    const u32 structure = func_0888F548(game, object);
    put(game, structure + 0x64u, swapped_028(option & 0xFFu));
    put(game, structure + 0xE0u, swapped_028(value));
    const u64 stamp = func_08B2DEE4(game);
    put(game, structure + 0x18u, swapped_028(static_cast<u32>(stamp >> 32)));
    put(game, structure + 0x1Cu, swapped_028(static_cast<u32>(stamp)));
    func_08890068(game, object);
    const u32 header = func_0889095C(game, object, 0u);
    const u32 stored_destination = word(game, header + 0xCu);
    const u32 record = func_088DF13C(game, group, item);
    const u32 field_7C = word(game, record + 0x7Cu);
    const u32 destination = swapped_028(stored_destination);
    put(game, destination + 0x7Cu, field_7C);
    for (u32 i = 0u; i < 16u; ++i) put(game, destination + 0x80u + i * 4u, word(game, record + 0x80u + i * 4u));
    // +0x7C is read again after the store to +0x78: the two may overlap.
    const u32 first = swapped_028(word(game, record + 0x7Cu));
    put(game, structure + 0x78u, first);
    const u32 second = swapped_028(word(game, record + 0x7Cu));
    put16(game, structure + 0x70u, 0xFFFFu);
    put(game, structure + 0x88u, second);
}

} // namespace gt::game
