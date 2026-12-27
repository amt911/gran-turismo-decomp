// Structured rewrites of functions from 0888A9B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x0888A9B8u, func_0888A9B8, Word, (Game &game, Ptr<Object_0888A9B8> a0, u32 a1, Ptr<u8> a2, u32, u32 a4, u32 a5, u32 a6)) {
    const Ptr<Object_0888A9B8> object = a0;
    const u32 index = a1;
    const Ptr<u8> source = a2;
    const u32 field_18 = a4;
    const u32 field_1C = a5;
    const u32 flag = a6 & 0xFFu;
    Frame frame(game, 0x30u);
    const Ptr<Object_0888A878> entry = address_of(object->fD78[index]);
    func_08B7C830(game, address_of(entry->f0[0u]), source, 0x10u);
    entry->f18 = field_18;
    entry->f1C = field_1C;
    entry->f14 = 0xFFFFu;
    entry->f11 = 0u;
    entry->f12 = 0u;
    entry->f13 = 0u;
    const auto current_value = [&] { return object->f1C35 == 0u ? 0x481907FFu : 0xFFFFFFFFu; };
    const u32 head_value = current_value();
    entry->f24 = 0u;
    entry->f20 = head_value;
    u32 value = 0u;
    for (u32 i = 0u; i < 16u; ++i) {
        value = current_value();
        entry->f28[i] = value;
        entry->f68[i] = 0u;
    }
    if (flag != 0u) {
        func_0888A878(game, address_of(object->fD78[index + 4u]), entry);
        func_0888A878(game, address_of(object->fD78[index + 8u]), entry);
        const Ptr<Object_08867DE8_extra> block = address_of(object->f1560[index]);
        block->f0 = 0u;
        block->f2 = 0u;
        block->f4 = 0u;
        for (u32 i = 0u; i < 100u; ++i) {
            value = current_value();
            block->f1C[i] = value;
        }
    }
    return value;
}

// For each of the `count` halfword ids in `table`: passes the start type of `base` to the id's slot and refreshes the id's
// entry. Then sends one message of type 9 per id to the object at +0x18.
GT_FUNCTION(0x0888B4E0u, func_0888B4E0, Void, (Game &game, Ptr<Object_0888B1F8> a0, u32 a1, Ptr<u16> a2, s32 count)) {
    const Ptr<Object_0888B1F8> object = a0;
    const u32 base = a1;
    const Ptr<u16> table = a2;
    Frame frame(game, 0xD0u);
    if (count <= 0) return;
    Ptr<u16> cursor = table;
    s32 done = 0;
    do {
        const Ptr<Object_08865F04_2> pool = object->f4;
        const u32 id = *cursor;
        const Ptr<Object_088D2A74> slot_object = pointer_cast<Object_088D2A74>(pool->f5E8.f28.f10);
        const u32 type = RaceParameter_start_type(game, base);
        func_088D2E78(game, slot_object, id, type);
        const Ptr<Object_088D089C> found = func_088DA788(game, object->f4, id);
        ++done;
        ++cursor;
        func_088D089C(game, found);
    } while (count != done);

    cursor = table;
    done = 0;
    do {
        const u32 id = *cursor;
        const Ptr<Object_08865F04_4> target = object->f18;
        put(game, frame.at(8u), id);
        put(game, frame.at(0u), 9u);
        ++done;
        ++cursor;
        func_088936A4(game, pointer_cast<Object_088936A4>(target), frame.at(0u));
    } while (count != done);
}

// Runs the optional callback at +0x2C with (first, second, the word at +0x30), then sends message 0x1D carrying the three
// arguments to the object at +0x18.
GT_FUNCTION(0x0888C03Cu, func_0888C03C, Word, (Game &game, Ptr<Object_0888B1F8> a0, u32 a1, u32 a2, u32 a3)) {
    const Ptr<Object_0888B1F8> object = a0;
    const u32 first = a1;
    const u32 second = a2;
    const u32 third = a3;
    Frame frame(game, 0xC0u);
    const u32 callback = object->f2C;
    if (callback != 0u) call_pointer(game, callback, {first, second, object->f30, third});
    const Ptr<Object_08865F04_4> target = object->f18;
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x10u), third);
    put(game, frame.at(0u), 0x1Du);
    return func_088936A4(game, pointer_cast<Object_088936A4>(target), frame.at(0u));
}

// Collects those of the two ids whose entries qualify (flags clear, and for record flag 8 far enough from the other id's
// position and longer than it) and passes the list to the object's +0x70 virtual. v0 is 0 without record flags 0x18.
GT_FUNCTION(0x0888E81Cu, func_0888E81C, Word, (Game &game, Ptr<Object_0888B1F8> a0, u32 a1, u32 a2)) {
    const Ptr<Object_0888B1F8> object = a0;
    const u32 first = a1;
    const u32 second = a2;
    Frame frame(game, 0x70u);
    const Ptr<Object_0888E81C_record> record = func_0889417C(game, object->fC);
    const u32 flags = record->f0;
    const Ptr<Object_088D1858_2> enabled_byte = pointer_cast<Object_088D1858_2>(object->f4->f5E8.f28.f8);
    if ((flags & 0x18u) == 0u) {
        return 0u;
    }
    const u32 ids = frame.at(4u);
    put(game, ids + 4u, 0xFFFFFFFFu);
    put(game, ids, 0xFFFFFFFFu);
    const u32 first_valid = func_088DB2C8(game, object->f4, first);
    put(game, ids, first_valid != 0u ? first : word(game, ids));
    const u32 second_valid = func_088DB2C8(game, object->f4, second);
    put(game, ids + 4u, second_valid != 0u ? second : word(game, ids + 4u));

    s32 collected = 0;
    for (u32 which = 0u; which != 2u; ++which) {
        const u32 id = word(game, ids + which * 4u);
        if (signed_of(id) < 0) continue;
        const Ptr<Object_0888E81C_entry> entry = func_088DA788(game, object->f4, id);
        if (entry->f25 != 0u) continue;
        if (entry->f27 != 0u) continue;
        if (entry->f26 != 0u) continue;
        if (enabled_byte->f0[0u].f0 == 0u) continue;
        if ((record->f0 & 8u) == 0u) {
            ++collected;  // counted without storing the id
            continue;
        }
        const u32 position = entry + 0x1BCu;
        put(game, frame.at(0x20u), position);
        const Ptr<Object_0888E81C_other> other = func_088DA788(game, object->f4, which != 0u ? first : second);
        const u32 difference = frame.at(0xCu);
        const Ptr<Object_0888E81C_other_position> other_position = address_of(other->f1BC);
        const u32 x = other_position->f0;
        put(game, frame.at(0x24u), other_position);
        put(game, difference, x);
        const u32 y = other_position->f4;
        const Ptr<float> own_position = word(game, frame.at(0x20u));
        put(game, difference + 4u, y);
        put(game, difference + 8u, other_position->f8);
        put(game, difference + 0xCu, other_position->fC);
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
    put8(game, object->f4->f5E8.f28.f8, 0u);
    return call_slot(game, object, 0x70u, {object, object->f4 + 4u, frame.at(0u), static_cast<u32>(collected), 0u, 0u}).v0;
}

// Teardown, only when the byte at +0x1D4 is set: destroys and frees the 4 objects at +0x1A0 and the 4 x 2 objects at
// +0x1B0, releases the block at +0x184 and clears the byte.
GT_FUNCTION(0x0888EA68u, func_0888EA68, Void, (Game &game, Ptr<Object_0888EA68> object)) {
    Frame frame(game, 0x30u);
    const u32 active = object->f1D4;
    if (active == 0u) return;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0888EA68_slot> slot = address_of(object->f1A0[i]);
        const Ptr<Object_0881AFA0_1> held = slot->f0;
        if (held == 0u) continue;
        func_088A7548(game, held);
        func_08B64654(game, held);
        slot->f0 = 0u;
    }
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = 0u; column < 2u; ++column) {
            const Ptr<Object_0888EA68_slot_v2> slot = object + 0x1B0u + row * 8u + column * 4u;
            const Ptr<Object_08866510_4> held = slot->f0;
            if (held == 0u) continue;
            func_088978B4(game, held);
            func_08B64654(game, held);
            slot->f0 = 0u;
        }
    }
    const Ptr<Object_0888EA68_block> block = object->f184;
    if (block != 0u) {
        func_08B61FC0(game, block);
        object->f184 = 0u;
    }
    object->f1D4 = 0u;
}

// Looks up item `item` of the record found for (object, key) and hands its id and car code to `target`; returns 1 on
// success and 0 otherwise.
GT_FUNCTION(0x08890330u, func_08890330, Void, (Game &game, u32 a0, u32 a1, s32 item, Ptr<Object_08866510_4> target)) {
    const u32 object = a0;
    const u32 key = a1;
    Frame frame(game, 0x30u);
    const u32 selection = frame.at(0u);
    func_088A79AC(game, selection, 0u);
    const auto apply = [&] {
        if (func_088902EC(game, object, key, selection) == 0u) return false;
        const Ptr<Object_08890330_record> record = func_0888FEF0(game, object, key);
        if (record == 0u) return false;
        if (item >= signed_of(func_0888FE78(game, object, key))) return false;
        const Ptr<Object_08890330_items> items = swapped_028(record->f14);
        const u32 id = items[item].f0;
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
GT_FUNCTION(0x08890788u, func_08890788, Void, (Game &game, Ptr<Object_0888F53C> object)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_0888F53C_1> header = object->f0;
    const bool fresh = header->f4 == 0u;
    if (fresh) func_08890068(game, object);

    u32 total = 0u;
    Ptr<u8> end = 0u;  // where the previous record's routine stopped
    const auto compact = [&](Ptr<Object_08890788_table_compact> table, u32 stride, u32 routine) {
        const s32 first_count = signed_of(swapped_028(table->f0));
        u32 record = swapped_028(table->f4);
        if (first_count <= 0) return;
        s32 index = 0;
        do {
            if (index > 0 || end != 0u) {
                const Ptr<u8> source = swapped_028(word(game, record + 8u));
                const u32 size = swapped_028(word(game, record + 0xCu));
                gt_libc_memmove(game, end, source, size);
                put(game, record + 8u, swapped_028(end));
            }
            end = call_address(game, routine, {record, frame.at(0u)}).v0;
            total += word(game, frame.at(0u));
            record += stride;
            ++index;
        } while (index < signed_of(swapped_028(table->f0)));
    };
    compact(address_of(header->fE8), 0x20u, 0x0888FE08u);
    compact(address_of(header->fF0), 0x10u, 0x0888FE40u);

    const u32 size = swapped_028(swapped_028(header->fC) - total);
    header->fC = size;
    if (fresh) func_08890554(game, object);
}

// Fills the big-endian structure of the object: `value` at +0xE0, the byte `option` at +0x64, a 64-bit value at +0x18,
// and copies 17 words of the record chosen by (group, item). Returns that record's +0x7C word byte-reversed.
GT_FUNCTION(0x08890D80u, func_08890D80, Void, (Game &game, Ptr<u32> a0, u32 a1, Ptr<Object_08865F04_2> a2, u32 a3, u32 option)) {
    const Ptr<u32> object = a0;
    const u32 value = a1;
    const Ptr<Object_08865F04_2> group = a2;
    const u32 item = a3;
    Frame frame(game, 0x20u);
    func_08890CC8(game, object);
    const Ptr<Object_08890D80_structure> structure = func_0888F548(game, pointer_cast<Object_0888F53C>(object));
    structure->f64 = swapped_028(option & 0xFFu);
    structure->fE0 = swapped_028(value);
    const u64 stamp = func_08B2DEE4(game);
    structure->f18 = swapped_028(static_cast<u32>(stamp >> 32));
    structure->f1C = swapped_028(static_cast<u32>(stamp));
    func_08890068(game, pointer_cast<Object_0888F53C>(object));
    const Ptr<Object_08890D80_header> header = func_0889095C(game, object, 0u);
    const u32 stored_destination = header->fC;
    const Ptr<Object_08890D80_record> record = func_088DF13C(game, group, item);
    const u32 field_7C = record->f7C;
    const Ptr<Object_08890D80_destination> destination = swapped_028(stored_destination);
    destination->f7C = field_7C;
    for (u32 i = 0u; i < 16u; ++i) destination->f80[i] = record->f80[i];
    // +0x7C is read again after the store to +0x78: the two may overlap.
    const u32 first = swapped_028(record->f7C);
    structure->f78[0u] = first;
    const u32 second = swapped_028(record->f7C);
    structure->f70[0u] = 0xFFFFu;
    structure->f88[0u] = second;
}

} // namespace gt::game
