// Structured rewrites of functions from 0892A424 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets up an object: word +0 cleared, the member at +4 built by 0x0892A414, then tail call to 0x0892A3E4 with the member at +0x10.
static void init_two_members_334(Game &game, u32 object) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0u);
        func_0892A414(game, object + 4u);
    }
    func_0892A3E4(game, object + 0x10u);
}

// Constructor of the object in a0: word +0 cleared, then its members at +4 and +0x10 are set up.
GT_FUNCTION(0x0892A424u, func_0892A424, Void, (Game &game, u32 object)) {
    init_two_members_334(game, object);
}

// Constructor of the object in a0: word +0 cleared, then its members at +4 and +0x10 are set up.
GT_FUNCTION(0x0892A5B4u, func_0892A5B4, Void, (Game &game, u32 object)) {
    init_two_members_334(game, object);
}

// a0 = range {begin, end} of byte pairs (key, id), a1 = lookup source, a2 = destination: for every pair, what 0x08B21410
// finds for the id is stored under the key with 0x0892AB78.
GT_FUNCTION(0x0892AD90u, func_0892AD90, Void, (Game &game, u32 range, u32 source, u32 destination)) {
    Frame frame(game, 0x20u);
    u32 cursor = word(game, range);
    u32 end = word(game, range + 4u);
    while (cursor != end) {
        const u32 id = u8_at(game, cursor + 1u);
        const u32 key = u8_at(game, cursor);
        const u32 value = func_08B21410(game, source, id);
        func_0892AB78(game, destination, key, value);
        end = word(game, range + 4u);
        cursor += 2u;
    }
}

// a0 = range {begin, end} of 2-byte entries, a1 = lookup source: returns the answer for id 0x35, with bit 3 for id 0x38,
// bit 1 if an entry of type 6 finds id 0x36 and bit 2 if an entry of type 0xB finds id 0x39.
GT_FUNCTION(0x0892B0A0u, func_0892B0A0, Word, (Game &game, u32 range, u32 source)) {
    Frame frame(game, 0x20u);
    u32 flags = func_08B21410(game, source, 0x35u);
    const u32 extra = func_08B21410(game, source, 0x38u);
    u32 cursor = word(game, range);
    u32 end = word(game, range + 4u);
    if (extra != 0u) flags |= 0x8u;
    while (end != cursor) {
        const u32 type = u8_at(game, cursor);
        if (type == 6u) {
            const u32 found = func_08B21410(game, source, 0x36u);
            end = word(game, range + 4u);
            if (found != 0u) flags |= 0x2u;
        } else if (type == 0xBu) {
            const u32 found = func_08B21410(game, source, 0x39u);
            end = word(game, range + 4u);
            if (found != 0u) flags |= 0x4u;
        }
        cursor += 2u;
    }
    return flags;
}

// a0 = object, a1 = value, a2 = input record: reacts to the newly set button bits (record +0x24) and, when the repeat
// count (record +0x34, plus bit 7, minus bit 8) is not zero, ends in 0x0892B558(value, 0x0892B7E0(object), count).
GT_FUNCTION(0x0892B7E8u, func_0892B7E8, Void, (Game &game, u32 object, u32 value, u32 input)) {
    u32 kind, count;
    {
        Frame frame(game, 0x20u);
        const u32 previous = word(game, object);
        const u32 held = word(game, input + 0x24u);
        const u32 pressed = held & ~previous;
        const u32 toggle = bit_field(pressed, 4u, 1u);
        put8(game, object + 0x15u, bit_field(pressed, 5u, 1u));
        put8(game, object + 0x16u, bit_field(pressed, 6u, 1u));
        put(game, object, held);
        put8(game, object + 0x14u, toggle);
        if (toggle != 0u) func_0892B778(game, object, 0xFFFFFFFFu);
        if (u8_at(game, object + 0x15u) != 0u) func_0892B778(game, object, 1u);
        if (u8_at(game, object + 0x16u) != 0u) func_0892B7D0(game, object);
        count = word(game, input + 0x34u) + bit_field(pressed, 7u, 1u) - bit_field(pressed, 8u, 1u);
        const bool moved = count != 0u;
        put8(game, object + 0x17u, moved ? 1u : 0u);
        if (func_0892B768(game, object) == 0u || !moved) return;
        kind = func_0892B7E0(game, object);
    }
    func_0892B558(game, value, kind, count);
}

// a0 = object, a1 = count (signed byte): stores the count at +0, allocates blocks of count * 576 bytes (+4, +8) and of
// count bytes (+0xC, +0x10) with 0x08B6461C, and fills the two byte blocks with 0xFF.
GT_FUNCTION(0x0892BF7Cu, func_0892BF7C, Void, (Game &game, u32 object, u32 a1)) {
    const s32 count = static_cast<s8>(a1);
    Frame frame(game, 0x10u);
    put8(game, object, static_cast<u32>(count));
    u32 block = static_cast<u32>(func_08B6461C(game, static_cast<u32>(count) * 576u));
    s32 stored = s8_at(game, object);
    put(game, object + 4u, block);
    block = static_cast<u32>(func_08B6461C(game, static_cast<u32>(stored) * 576u));
    stored = s8_at(game, object);
    put(game, object + 8u, block);
    block = static_cast<u32>(func_08B6461C(game, static_cast<u32>(stored)));
    stored = s8_at(game, object);
    put(game, object + 0xCu, block);
    block = static_cast<u32>(func_08B6461C(game, static_cast<u32>(stored)));
    stored = s8_at(game, object);
    put(game, object + 0x10u, block);
    if (stored <= 0) return;
    s32 index = 0;
    do {
        put8(game, word(game, object + 0xCu) + static_cast<u32>(index), 0xFFu);
        put8(game, word(game, object + 0x10u) + static_cast<u32>(index), 0xFFu);
        ++index;
    } while (index < s8_at(game, object));
}

// a0 = table, a1 = key: counts the entries whose value (from their 64-bit id) equals the key, stopping at the first
// larger one (unsigned).
GT_FUNCTION(0x0892F8A4u, func_0892F8A4, Word, (Game &game, u32 table, u32 key)) {
    Frame frame(game, 0x20u);
    u32 matches = 0u;
    const s32 total = signed_of(func_0892F868(game, table));
    if (total > 0) {
        s32 index = 0;
        do {
            const u64 id = func_0892F878(game, table, static_cast<u32>(index));
            const u32 database = func_089363FC(game);
            const u32 value = func_0893656C(game, database, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
            if (value == key) {
                ++matches;
            } else if (key < value) {
                break;
            }
            ++index;
        } while (index != total);
    }
    return matches;
}

// a0, a1 = the low and high words of a 64-bit id: asks 0x08936578 of the object from 0x089363FC about it. Leaves 0x28 in v1.
GT_FUNCTION(0x08930244u, func_08930244, DoubleWord, (Game &game, u32 id_low, u32 id_high)) {
    Frame frame(game, 0x10u);
    const u32 database = func_089363FC(game);
    const u32 answer = func_08936578(game, database, 0u, id_low, id_high);
    return pair(answer, 0x28u);
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x23 in front.
GT_FUNCTION(0x0893116Cu, func_0893116C, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return func_089310A0(game, 0x23u, first, second, third);
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x26 in front.
GT_FUNCTION(0x08931184u, func_08931184, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return func_089310A0(game, 0x26u, first, second, third);
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x22 in front.
GT_FUNCTION(0x089311B4u, func_089311B4, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return func_089310A0(game, 0x22u, first, second, third);
}

} // namespace gt::game
